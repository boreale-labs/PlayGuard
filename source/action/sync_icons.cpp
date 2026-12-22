// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/sync_icons.hpp"

#include <aurore.hpp>
#include <chrono>
#include <condition_variable>
#include <cstdlib>
#include <cstring>
#include <format>
#include <memory>
#include <mutex>
#include <set>
#include <string>
#include <thread>

#include "action/game_scan.hpp"
#include "action/sync_docs.hpp"
#include "action/title_names.hpp"
#include "bl_net.h"
#include "bl_tls.h"
#include "sync/sync_entities.h"
#include "util/lingering.hpp"
#include "util/paths.hpp"
#include "util/pctl_ops_c.hpp"
#include "util/sync_files.hpp"

namespace sync_icons
{

namespace
{
using Clock = std::chrono::steady_clock;
using namespace sync_icons_logic;

constexpr int CONNECT_TIMEOUT_MS = 8000;
constexpr auto RETRY_AFTER = std::chrono::minutes(5);   // a batch that could not connect
constexpr auto EXIT_WAIT = std::chrono::seconds(4);
constexpr int FORMER_DAYS = 15;   // the broker keeps the last 14 finished days
constexpr size_t BATCH_MAX = 32;   // icons sent over one connection

// One batch: what the thread needs, and what it did.
struct Job
{
    SyncConf conf{};
    std::string base, target;
    std::string old_base, old_target;   // the tree the icons went to before, on the same broker
    // The former id's trees (sync_icons_logic::old_bases): what is retained
    // there, to clear once, and `former` to record it ("" nothing to do).
    std::vector<std::string> former_bases, former_topics;
    std::string former;
    char client_id[24] = "";
    Plan plan;

    std::mutex m;
    std::condition_variable cv;
    bool abort = false, finished = false;
    // Done: (app id, bytes; 0 none to publish), and the ones cleared.
    std::vector<std::pair<uint64_t, uint32_t>> sent;
    std::vector<uint64_t> cleared, cleared_old;
    bool former_cleared = false, former_in_use = false;
    size_t too_large = 0;
    std::string error;   // could not connect, or the connection was lost ("" neither)
    bool resend = false, last_batch = true;
};

struct
{
    std::vector<Played> played;
    bool played_known = false;   // a read of the play log came: an empty set is one
    Sent sent;
    bool sent_loaded = false;
    Sent agent;                  // what the agent published itself, not merged yet
    bool resend = false;         // Sync now: every icon of the set again, until all got through
    std::set<uint64_t> resent;   // those sent again since
    std::shared_ptr<Job> job;
    std::thread thread;
    Clock::time_point retry_at{};
    bool former_seen = false;    // the former id is another console's: left alone for this run
} s;

// The only topics subscribed to are availability ones: `user` is set when a
// console says it is online there.
void on_availability(void* user, const MqttPublish* msg)
{
    if (msg->payload_len == 6 && !std::memcmp(msg->payload, "online", 6)) *(bool*)user = true;
}

bool aborted(Job& j)
{
    std::lock_guard<std::mutex> lk(j.m);
    return j.abort || playstats_cancelled();
}

int connect(MqttClient& c, Job& j)
{
    MqttConnect o;
    std::memset(&o, 0, sizeof(o));
    o.client_id = j.client_id;
    o.username = j.conf.username[0] ? j.conf.username : nullptr;
    o.password = j.conf.username[0] && j.conf.password[0] ? j.conf.password : nullptr;
    o.keepalive_s = 30;
    o.clean_session = true;
    // As the session does ("auto": 5.0, else 3.1.1 when the broker refuses it).
    o.version = j.conf.mqtt_version == SyncMqtt_V311 ? MQTT_V311 : MQTT_V5;
    int rc = mqtt_client_connect(&c, j.conf.host, j.conf.port, &o, CONNECT_TIMEOUT_MS);
    if (rc < 0 && j.conf.mqtt_version == SyncMqtt_Auto && c.version_refused) {
        o.version = MQTT_V311;
        rc = mqtt_client_connect(&c, j.conf.host, j.conf.port, &o, CONNECT_TIMEOUT_MS);
    }
    return rc;
}

void publish(MqttClient& c, const std::string& base, const std::string& sub, const void* bytes, size_t len,
             bool& ok)
{
    const std::string topic = base + "/" + sub;
    ok = mqtt_client_publish(&c, topic.c_str(), bytes, len, true) == 0;
}

// Whether a console is online under the former id (an SD card copied to a second
// one, still on the version before): what is retained there is then its own.
bool former_in_use(MqttClient& c, Job& j, const bool& online)
{
    constexpr int WAIT_MS = 1500;   // the retained message follows the SUBACK
    for (const std::string& base : j.former_bases) {
        const std::string topic = base + "/availability";
        const char* const topics[] = { topic.c_str() };
        const uint8_t qos[] = { 0 };
        if (mqtt_client_subscribe(&c, topics, qos, 1, 0, CONNECT_TIMEOUT_MS) != 0) return true;   // refused: cannot tell
    }
    const uint64_t until = bl_now_ms() + WAIT_MS;
    while (!online && c.connected && !aborted(j) && bl_now_ms() < until)
        if (mqtt_client_poll(&c, 100) < 0) break;
    return online || !c.connected;
}

// The thread: connects, sends the new icons one read at a time, clears the
// others, disconnects.
void run(std::shared_ptr<Job> job)
{
    Job& j = *job;
    BlTcp tcp{ -1 };
    BlTls tls;
    std::memset(&tls, 0, sizeof(tls));
    tls.tcp.fd = -1;
    const BlIo io = j.conf.tls ? bl_tls_io(&tls, j.conf.ca_file) : bl_tcp_io(&tcp);
    uint8_t rx[512];   // a CONNACK, a SUBACK, "online": nothing larger is subscribed
    MqttClient c;
    bool online = false;
    mqtt_client_init(&c, io, rx, sizeof(rx), bl_now_ms, on_availability, &online);
    std::vector<std::pair<uint64_t, uint32_t>> sent;
    std::vector<uint64_t> cleared, cleared_old;
    bool former_cleared = false, in_use = false;
    size_t too_large = 0;
    std::string error;
    if (connect(c, j) < 0) {
        error = c.error[0] ? c.error : "cannot reach the broker";
        mqtt_client_close(&c, false);
    } else {
        const bool leaving = !j.former.empty() || !j.plan.clear_old.empty();
        if (leaving && !j.former_bases.empty()) in_use = former_in_use(c, j, online);
        if (!in_use && !j.former.empty()) {
            former_cleared = true;
            for (const std::string& t : j.former_topics) {
                if (!aborted(j)) mqtt_client_publish(&c, t.c_str(), "", 0, true);
                if (aborted(j) || !c.connected) {
                    former_cleared = false;   // cut short: again at the next batch
                    break;
                }
            }
        }
        // The old tree's first: those are recorded under its target, before
        // the first icon sent moves the record to the new one.
        for (const uint64_t id : j.plan.clear_old) {
            if (aborted(j) || !c.connected || in_use) break;
            bool ok = false;
            publish(c, j.old_base, topic(id), "", 0, ok);
            if (ok) cleared_old.push_back(id);
        }
        for (const uint64_t id : j.plan.send) {
            if (aborted(j) || !c.connected) break;
            PlayIcon icon{ id, nullptr, 0 };
            playstats_icons(&icon, 1);
            bool ok = true;
            const uint32_t before = c.too_large;
            const uint32_t bytes = icon.jpeg ? (uint32_t)icon.size : 0;   // 0: the game has none
            if (bytes) publish(c, j.base, topic(id), icon.jpeg, bytes, ok);
            std::free(icon.jpeg);
            if (ok) sent.push_back({ id, bytes });
            else if (c.connected && c.too_large != before) {
                too_large++;   // larger than the broker takes (5.0): not tried again
                sent.push_back({ id, 0 });
            }
        }
        for (const uint64_t id : j.plan.clear) {
            if (aborted(j) || !c.connected) break;
            bool ok = false;
            publish(c, j.base, topic(id), "", 0, ok);
            if (ok) cleared.push_back(id);
        }
        if (!c.connected) error = c.error;
        mqtt_client_close(&c, true);
    }
    std::lock_guard<std::mutex> lk(j.m);
    j.sent = std::move(sent);
    j.cleared = std::move(cleared);
    j.cleared_old = std::move(cleared_old);
    j.former_cleared = former_cleared;
    j.former_in_use = in_use && error.empty();
    j.too_large = too_large;
    j.error = error;
    j.finished = true;
    j.cv.notify_all();
}

void load_sent()
{
    if (s.sent_loaded) return;
    s.sent_loaded = true;
    std::string text;
    if (paths::read_file(sync_files::icons_file(), text)) s.sent = parse(text);
}

// A finished batch: what it did, into icons.txt.
void collect()
{
    if (!s.job) return;
    {
        std::lock_guard<std::mutex> lk(s.job->m);
        if (!s.job->finished) return;
    }
    if (s.thread.joinable()) s.thread.join();
    Job& j = *s.job;
    for (const uint64_t id : j.cleared_old) record(s.sent, j.old_target, id, 0, true);
    for (const auto& e : j.sent) record(s.sent, j.target, e.first, e.second, false);
    for (const uint64_t id : j.cleared) record(s.sent, j.target, id, 0, true);
    if (j.former_cleared) {
        s.sent.former = j.former;
        aurore::Logger::info("sync: what the broker kept under the former console id was cleared");
    }
    if (j.former_in_use) {
        s.former_seen = true;
        aurore::Logger::warning("sync: the former console id looks in use by another console: what the broker keeps under it is left alone");
    }
    if (j.former_cleared || !j.sent.empty() || !j.cleared.empty() || !j.cleared_old.empty()) sync_files::write_icons(text(s.sent));
    if (!j.error.empty()) {
        s.retry_at = Clock::now() + RETRY_AFTER;
        // The session file goes into reports, which are public: not the broker's name.
        std::string error = j.error;
        const size_t n = std::strlen(j.conf.host);
        for (size_t at; n && (at = error.find(j.conf.host)) != std::string::npos;) error.replace(at, n, "<broker>");
        aurore::Logger::warning("sync: game icons: {} (again in 5 min)", error);
    } else if (j.resend) {
        for (const auto& e : j.sent) s.resent.insert(e.first);
        if (j.last_batch) {
            s.resend = false;
            s.resent.clear();
        }
    }
    if (!j.sent.empty() || !j.cleared.empty() || j.error.empty())
        aurore::Logger::info("sync: game icons: {} published, {} cleared{}", j.sent.size(),
                             j.cleared.size() + j.cleared_old.size(),
                       j.too_large ? std::format(", {} larger than the broker takes", j.too_large) : "");
    s.job.reset();
}
}   // namespace

void set_played(const std::vector<Played>& played)
{
    s.played = played;
    // What the agent published while PlayGuard was closed (its record taken).
    const Sent taken = parse(sync_files::take_agent_icons());
    if (!taken.icons.empty()) {
        if (s.agent.target != taken.target) s.agent = Sent{ taken.target, {}, {} };
        for (const auto& t : taken.icons) s.agent.icons[t.first] = t.second;
    }
    s.played_known = true;
}

namespace
{
// What is left under the former id: once, recorded in icons.txt. Without it
// Home Assistant would find those documents at each start and offer the
// console a second time.
void plan_former(Job& job, const std::string& legacy, const char* former)
{
    if (job.former_bases.empty()) {
        // Back under that id (the NAND not read): to clear again the next time.
        if (!s.sent.former.empty()) {
            s.sent.former.clear();
            sync_files::write_icons(text(s.sent));
        }
        return;
    }
    const std::string target = target_of(job.conf.host, job.conf.port, job.former_bases.front());
    u64 posix = 0;
    LocalTime today{};
    if (s.former_seen || s.sent.former == target || !time_local_now(&posix, &today)) return;
    std::vector<std::string> orders, dates;
    size_t n = 0;
    const SyncEntity* list = sync_entities(&n);
    for (size_t i = 0; i < n; i++)
        if (list[i].write != SyncWrite_None) orders.push_back(list[i].id);
    for (int back = 0; back <= FORMER_DAYS; back++) dates.push_back(sync_docs::date_before(today, back));
    for (const std::string& base : job.former_bases)
        for (const bool flat : { false, true }) {
            if (flat && base != legacy + "/" + former) continue;
            const std::vector<std::string> topics = former_topics(base, flat, orders, dates);
            job.former_topics.insert(job.former_topics.end(), topics.begin(), topics.end());
        }
    job.former = target;
}
}   // namespace

void step(const SyncConf& conf, bool online)
{
    collect();
    if (s.job || !online || Clock::now() < s.retry_at) return;
    // Not before the play log was read once: its set unknown is not an empty one.
    if (conf.publish_icons && !s.played_known) return;
    load_sent();
    char id[SYNC_ID_LEN + 1];
    sync_conf_device_id(&conf, id);
    if (!id[0]) return;
    auto job = std::make_shared<Job>();
    job->conf = conf;
    job->base = std::string(conf.topic_prefix) + "/" + id;
    job->target = target_of(conf.host, conf.port, job->base);
    // The tree they went to before (an earlier version's, playguard/<id> or the
    // prefix sync.conf had; the one under the id link.conf held): its icons
    // are cleared there once this console publishes under the new one.
    char former[SYNC_ID_LEN + 1];
    sync_conf_id_to_device(conf.former_console_id, conf.emummc, former);
    const std::string legacy = conf.legacy_prefix[0] ? conf.legacy_prefix : "playguard";
    for (const std::string& base : old_bases(conf.topic_prefix, legacy, id, former)) {
        const std::string target = target_of(conf.host, conf.port, base);
        if (former[0] && base.ends_with(std::string("/") + former)) job->former_bases.push_back(base);
        if (target != s.sent.target) continue;
        job->old_base = base;
        job->old_target = target;
    }
    plan_former(*job, legacy, former);
    if (!s.agent.icons.empty()) {
        if (merge(s.sent, s.agent, job->target)) sync_files::write_icons(text(s.sent));
        s.agent = Sent{};
    }
    std::snprintf(job->client_id, sizeof(job->client_id), "pg-%s-icons", id);
    // The installed games: the last check of them (none yet: an icon not in
    // the set may be one of theirs, so none is cleared).
    const std::shared_ptr<const game_cache::Cache> checked = game_scan::latest();
    std::vector<uint64_t> installed;
    if (checked)
        for (const GameFacts& f : checked->games)
            if (title_names::kind(f.app_id) == SyncTitle_Game) installed.push_back(f.app_id);
    // Games only: a homebrew's icon (one sent before) is cleared.
    std::vector<Played> played;
    for (const Played& p : s.played)
        if (title_names::kind(p.app_id) == SyncTitle_Game) played.push_back(p);
    const std::vector<uint64_t> want = conf.publish_icons ? wanted(played, installed) : std::vector<uint64_t>{};
    job->plan = plan(want, s.sent, job->target, job->old_target);
    if (conf.publish_icons && !checked) job->plan.clear.clear();
    if (s.former_seen) job->plan.clear_old.clear();
    if (s.resend) {
        // Those not sent again yet: a batch at a time, as the others.
        job->plan.send.clear();
        for (const uint64_t app_id : want)
            if (!s.resent.count(app_id)) job->plan.send.push_back(app_id);
        job->resend = true;
    }
    // A large library: a batch at a time, the next one at the next step.
    job->last_batch = job->plan.send.size() <= BATCH_MAX;
    if (!job->last_batch) job->plan.send.resize(BATCH_MAX);
    if (job->plan.empty() && job->former.empty()) {
        s.resend = false;
        s.resent.clear();
        return;
    }
    try {
        s.thread = std::thread(run, job);
    } catch (const std::system_error& e) {
        aurore::Logger::error("sync: no thread for the game icons ({})", e.what());
        s.retry_at = Clock::now() + RETRY_AFTER;
        return;
    }
    s.job = job;
}

void again()
{
    s.resend = true;
    s.resent.clear();
    s.retry_at = {};
}

void stop()
{
    if (!s.job) return;
    std::shared_ptr<Job> job = s.job;
    std::unique_lock<std::mutex> lk(job->m);
    job->abort = true;
    const bool ended = job->cv.wait_for(lk, EXIT_WAIT, [&]() { return job->finished; });
    lk.unlock();
    if (s.thread.joinable()) {
        if (ended) {
            s.thread.join();
        } else {
            aurore::Logger::warning("sync: the game icons' thread did not end in time; kept to be joined later");
            lingering::keep(std::move(s.thread), [job]() {
                std::lock_guard<std::mutex> g(job->m);
                return job->finished;
            }, "game icons thread");
        }
    }
    s.job.reset();
}

}   // namespace sync_icons
