// Host tests for source/util/full_backup.cpp, one per rule of a restore: the
// same backup twice, the console's own rows after a lost SD card, an import
// for another console or after a reset, a day on both sides, the time before
// the dated history, accounts that changed, names, pictures, owners, profiles,
// rules and settings, files of a newer version left alone, and nothing secret
// in the file. The preview counts what the restore then does, everywhere.
#include "check.h"
#include "fs.hpp"
#include "temp_dir.hpp"

#include <memory>
#include <unistd.h>

#include "util/activity_archive.hpp"
#include "util/activity_history.hpp"
#include "util/app_paths.hpp"
#include "util/carried_play.hpp"
#include "util/full_backup.hpp"
#include "util/game_covers.hpp"
#include "util/game_names.hpp"
#include "util/play_owners.hpp"
#include "util/rules_file.hpp"

using namespace full_backup;
using activity_log::Row;

namespace
{
const std::string RACER = "0100abcd00010000", GARDEN = "0100abcd00020000", HOMEBREW = "05000000000000aa";
constexpr uint64_t RACER_ID = 0x0100ABCD00010000, HOMEBREW_ID = 0x05000000000000AA;
const std::string LOU = "0000000000000001000000000000000A", ZOE = "0000000000000002000000000000000B";
const std::string LOU2 = "00000000000000030000000000000C0C";
const std::string JPEG = std::string("\xFF\xD8\xFF\xE0", 4) + "picture";
const std::set<std::string> ALL = { part::ACTIVITY, part::OWNERS, part::NAMES, part::COVERS, part::PROFILES, part::RULES, part::SETTINGS };
const date::Ymd TODAY{ 2026, 12, 22 };

// An SD card: the working directory of the moment.
struct Card
{
    TempDir dir;
    explicit Card(const char* name) : dir(name, TempDir::Enter) {}
};

std::tm when(int day = 22)
{
    std::tm t{};
    t.tm_year = 126, t.tm_mon = 11, t.tm_mday = day, t.tm_hour = 18, t.tm_min = 30;
    return t;
}

std::string sys(const std::string& name, const std::string& system = "emummc") { return paths::data_dir() + "/nand/" + system + "/" + name; }

Row row(const std::string& date, const std::string& id, const std::string& account, uint64_t s, const std::string& source = "console")
{
    Row r;
    r.date = date, r.title_id = id, r.name = id == RACER ? "Star Racer" : "Pocket Garden", r.account = account, r.seconds = s, r.source = source;
    return r;
}

void archive(const std::vector<Row>& rows, const std::string& system = "emummc")
{
    for (const Row& r : rows) REQUIRE(activity_archive::record(sys("activity", system), { r }, r.source, true).refused == 0);
}

std::vector<Row> archived(const std::string& system = "emummc")
{
    std::vector<Row> out;
    activity_archive::load_all(sys("activity", system), &out);
    return out;
}

Console console(const std::string& id, uint64_t racer, uint64_t lou)
{
    Console c;
    c.id = id;
    c.system = "emummc";
    c.accounts = { { LOU, "Lou" }, { ZOE, "Zoe" } };
    c.totals = { { RACER, "Star Racer", "", racer, 12, 1700000000, 1790000000 }, { RACER, "Star Racer", "Lou", lou, 8, 0, 0 } };
    c.totals_ok = true;
    return c;
}

// The console that is saved: two days of its history, 3 h of play in all.
std::string old_console(const std::string& rules = R"({"schema":1,"active":true,"nominal":[60,60,60,60,60,60,1440],"week_budget_min":300,"week_first_day":1,"breaks":{"interval":30,"pause":5}})")
{
    archive({ row("2026-12-19", RACER, "", 3600), row("2026-12-19", RACER, "Lou", 1800), row("2026-12-20", RACER, "", 1200),
              row("2026-12-20", RACER, "Lou", 1200), row("2020-01-02", GARDEN, "", 600, "import:old.csv:2026-12-01") });
    fs::write(sys("homebrew_owners.json"), R"({"schema":1,"titles":{"05000000000000AA":{"account":")" + LOU + R"("},"05000000000000BB":{"account":"00000000000000990000000000000099"}}})");
    fs::write(sys("game_names.json"), R"({"schema":1,"titles":{"0100ABCD00010000":{"name":"The red cars","original":"Star Racer"}}})");
    fs::write(sys("game_covers.json"), R"({"schema":1,"titles":{"0100ABCD00010000":{"picture":"sdmc:/a.jpg","x":20,"original":"Star Racer"},"0100ABCD00020000":{"picture":"sdmc:/b.jpg"}}})");
    fs::write(sys("covers/0100ABCD00010000.jpg"), JPEG);
    fs::write(sys("rules.json"), rules);
    fs::write(sys("play_journal.json"), R"({"schema":1,"through":"2026-12-20"})");
    fs::write(sys("state.json"), R"({"schema":1,"console_lock":true})");
    fs::write(paths::profiles_dir() + "/School week.json", R"({"schema":1,"name":"School week","days":[60,60,60,60,60,60,60]})");
    fs::write(paths::data_dir() + "/sync/sync.conf", "password=SECRET");
    std::string error;
    const std::string bytes = make(when(), "1.5.0", console("aaaa", 10800, 7200), R"({"schema":1})",
                                   R"({"schema":1,"language":"fr","theme":"light","pin_lock":"off","advanced":true,"ntp_server":"SECRET.example.org",
                                       "github_token":"SECRET","look_extra":{"schema":1,"values":{"kit/festive":"off"}}})", false, &error);
    REQUIRE(!bytes.empty());
    return bytes;
}

Contents opened(const std::string& bytes)
{
    Contents c;
    REQUIRE(open(bytes, &c) == backup_pack::Status::Ok);
    return c;
}

Choice choose(const Contents& from, const Console& here, Origin origin)
{
    Choice c;
    c.origin = origin;
    c.accounts = match_accounts(from, here);
    c.source = activity_archive::batch_source("playguard_20261222_183000", TODAY);
    c.week = { 60, 60, 60, 60, 60, 60, 60 };
    c.shared = R"({"schema":1,"language":"en","pin_lock":"open"})";
    return c;
}

// Counted, then done: the two say the same.
Report restore_both(const Contents& from, const Console& here, const Choice& choice, const std::set<std::string>& parts = ALL)
{
    const Report before = restore(from, here, choice, parts, false);
    const Report after = restore(from, here, choice, parts, true);
    CHECK(before.size() == after.size());
    for (const auto& [id, p] : after) {
        const Part& q = before.at(id);
        if (!CHECK(p.in_backup == q.in_backup && p.changes == q.changes && p.kept == q.kept && p.skipped == q.skipped &&
                   p.overlap_days == q.overlap_days && p.carried_s == q.carried_s && p.error == q.error))
            std::fprintf(stderr, "  part %s: %zu/%zu changes, %zu/%zu kept\n", id.c_str(), q.changes, p.changes, q.kept, p.kept);
    }
    return after;
}

// "All time" as the screens add it up, for the console's total `total`.
uint64_t all_time(uint64_t total, const std::string& account, uint64_t id = RACER_ID)
{
    const auto h = activity_history::build(archived(), account, TODAY, {}, carried_play::load(sys("")).rows);
    const auto f = h.figures(id, "");
    return total + f.imported_s + f.carried_s;
}

void test_content()
{
    Card card("full_content");
    const Contents c = opened(old_console());
    CHECK(c.created == "2026-12-22 18:30" && c.system == "emummc" && c.pack.version == "1.5.0" && c.console.id == "aaaa");
    CHECK(c.console.accounts.size() == 2 && c.console.totals.size() == 2 && c.console.totals_ok && c.settings && c.controls == R"({"schema":1})");
    CHECK(c.console.totals[0].launches == 12 && c.console.totals[0].last == 1790000000);
    CHECK(c.pack.files.count("systems/emummc/activity/2026.json") && c.pack.files.count("systems/emummc/activity/2020.json"));
    CHECK(c.pack.files.count("systems/emummc/covers/0100ABCD00010000.jpg"));
    // What is for this console alone, and anything secret, is not in it.
    CHECK(!c.pack.files.count("systems/emummc/play_journal.json") && !c.pack.files.count("systems/emummc/state.json"));
    for (const auto& [name, text] : c.pack.files) {
        CHECK(text.find("SECRET") == std::string::npos);
        CHECK(text.find("pin_") == std::string::npos && text.find("\"advanced\"") == std::string::npos);
    }
}

// What the encrypted backups' screen lists: every part, its count and size.
void test_holds()
{
    Card card("full_holds");
    const std::string bytes = old_console();
    const std::vector<Held> held = holds(bytes);
    std::vector<std::string> ids;
    for (const Held& h : held) {
        ids.push_back(h.id);
        CHECK(h.bytes > 0);
    }
    CHECK((ids == std::vector<std::string>{ part::ACTIVITY, CONTROLS, part::RULES, part::PROFILES, part::SETTINGS, part::NAMES, part::COVERS, part::OWNERS }));
    REQUIRE(held.size() == 8);
    CHECK(held[0].count == 3);                        // days: 2020-01-02, 12-19, 12-20
    CHECK(held[3].count == 1 && held[5].count == 1);  // a profile, a name
    CHECK(held[6].count == 1 && held[7].count == 2);  // a picture, two owners
    CHECK(held[1].count == 0 && held[1].bytes == std::string(R"({"schema":1})").size());
    CHECK(holds("no backup").empty());
}

// The encrypted backups hold the parts chosen, and say which they are.
void test_parts()
{
    Card card("full_parts");
    old_console();
    const std::string controls = R"({"schema":1})", shared = R"({"schema":1,"language":"fr"})";
    Console here = console("aaaa", 10800, 7200);
    std::string error, print, all_print;

    std::vector<std::string> parts = part_ids();
    const std::string whole = make(when(), "1.5.0", here, controls, shared, false, &error, &all_print, &parts);
    REQUIRE(!whole.empty());
    CHECK(parts == part_ids());
    // Everything chosen is what a file on the SD card holds.
    CHECK(!make(when(), "1.5.0", here, controls, shared, false, &error, &print).empty() && print == all_print);

    // Only what is wanted, and what it had nothing for is taken out.
    parts = { part::OWNERS, part::SETTINGS, "from_later" };
    const Contents some = opened(make(when(), "1.5.0", here, "", shared, false, &error, &print, &parts));
    CHECK((parts == std::vector<std::string>{ part::OWNERS, part::SETTINGS }));
    CHECK(print != all_print);
    std::vector<std::string> names;
    for (const auto& [name, content] : some.pack.files) names.push_back(name);
    CHECK((names == std::vector<std::string>{ "accounts.json", "settings.json", "systems/emummc/homebrew_owners.json" }));
    std::vector<std::string> ids;
    for (const Held& h : holds(backup_pack::write(when(), some.pack))) ids.push_back(h.id);
    CHECK((ids == std::vector<std::string>{ part::SETTINGS, part::OWNERS }));
    CHECK(origin(some, here) == Origin::Same);   // no history to compare

    // A part wanted and not read: no backup goes short.
    parts = { CONTROLS, part::SETTINGS };
    CHECK(make(when(), "1.5.0", here, "", shared, false, &error, nullptr, &parts).empty() && !error.empty());
    parts = { part::SETTINGS };
    CHECK(make(when(), "1.5.0", here, controls, "", false, &error, nullptr, &parts).empty());
    here.totals_ok = false;
    parts = { part::ACTIVITY };
    CHECK(make(when(), "1.5.0", here, controls, shared, false, &error, nullptr, &parts).empty());
    // Left out, it does not matter.
    parts = { part::RULES };
    CHECK(!make(when(), "1.5.0", here, "", "", false, &error, nullptr, &parts).empty() && parts.size() == 1);
    // Nothing in what is wanted.
    std::remove((paths::profiles_dir() + "/School week.json").c_str());
    parts = { part::PROFILES };
    CHECK(make(when(), "1.5.0", here, controls, shared, false, &error, nullptr, &parts).empty());
}

// A backup that lacks parts puts back the others and leaves the rest here.
void test_partial_restore()
{
    std::string bytes;
    {
        Card card("full_partial_from");
        old_console();
        std::string error;
        std::vector<std::string> parts = { part::NAMES, part::RULES };
        bytes = make(when(), "1.5.0", console("aaaa", 10800, 7200), "", "", false, &error, nullptr, &parts);
    }
    Card card("full_partial_to");
    archive({ row("2026-12-21", RACER, "", 60) });
    const Contents from = opened(bytes);
    const Console here = console("aaaa", 10800, 7200);
    const Report report = restore_both(from, here, choose(from, here, origin(from, here)));
    CHECK(report.count(part::NAMES) == 1 && report.count(part::RULES) == 1 && report.size() == 2);
    CHECK(archived().size() == 1 && carried_play::load(sys("")).rows.empty());
}

void test_files()
{
    Card card("full_files");
    const std::string bytes = old_console();
    std::string error;
    const std::string path = save(bytes, when(), false, &error);
    CHECK(path == paths::full_backups_dir() + "/playguard_20261222_183000.zip" && fs::read(path) == bytes);
    CHECK(save(bytes, when(), false, &error) == paths::full_backups_dir() + "/playguard_20261222_183000_2.zip");
    for (int d = 1; d <= 5; d++) CHECK(!save(bytes, when(d), true, &error).empty());
    fs::write(paths::full_backups_dir() + "/from my computer.zip", "x");
    CHECK(prune_before() == 2);
    const auto names = list();
    CHECK(names.size() == 6 && names[1].starts_with("playguard_20261222") && names[3] == "before_restore_20261205_183000.zip" && is_before(names[3]));
}

std::string group(const char* state, int schema = 1)
{
    return R"({"schema":)" + std::to_string(schema) + R"(,"id":"7f3a9c21","rev":2,"members":[{"id":"1a2b3c4d","state":")" + state + R"("}]})";
}

std::string backed_up(const char* name, const std::string& group_json, std::string* print = nullptr)
{
    Card card(name);
    if (!group_json.empty()) fs::write(sys("group.json"), group_json);
    std::string error;
    const std::string bytes = make(when(), "1.5.0", console("aaaa", 10800, 7200), "", "{}", false, &error, print);
    REQUIRE(!bytes.empty());
    return bytes;
}

// The link between consoles is only told: never carried, never written back.
void test_linked_consoles()
{
    std::string alone, with;
    const Contents linked = opened(backed_up("full_link_a", group("linked"), &with));
    CHECK(linked.linked);
    for (const auto& [name, text] : linked.pack.files) CHECK(text.find("1a2b3c4d") == std::string::npos);
    CHECK(!opened(backed_up("full_link_b", "", &alone)).linked);
    CHECK(with != alone);   // a link made or left is something that changed
    CHECK(!opened(backed_up("full_link_c", group("asked"))).linked);        // nothing confirmed
    CHECK(!opened(backed_up("full_link_d", group("linked", 9))).linked);    // a newer version's: not read

    const Console here = console("aaaa", 10900, 7300);
    {
        Card card("full_link_e");   // a new SD card: to be linked again, by hand
        CHECK(needs_relink(linked, here));
        restore_both(linked, here, choose(linked, here, Origin::Same));
        CHECK(!fs::exists(sys("group.json")));
    }
    {
        Card card("full_link_f");   // still linked here: nothing to say, and the group stays as it is
        fs::write(sys("group.json"), group("linked"));
        CHECK(!needs_relink(linked, here));
        restore_both(linked, here, choose(linked, here, Origin::Same));
        CHECK(fs::read(sys("group.json")) == group("linked"));
    }
}

void test_same_console()
{
    std::string bytes;
    {
        Card old("full_same_a");
        bytes = old_console();
    }
    Card card("full_same_b");   // a new SD card
    const Contents from = opened(bytes);
    const Console here = console("aaaa", 10900, 7300);
    CHECK(origin(from, here) == Origin::Same);
    archive({ row("2026-12-20", RACER, "", 1500) });
    const Choice choice = choose(from, here, Origin::Same);
    Report r = restore_both(from, here, choice);
    CHECK(r[part::ACTIVITY].in_backup == 5 && r[part::ACTIVITY].changes == 4 && r[part::ACTIVITY].kept == 1 && r[part::ACTIVITY].overlap_days == 1);
    CHECK(r[part::ACTIVITY].carried_s == 0);
    // The console's rows are its own again: its total is not counted twice.
    CHECK(all_time(10900, "") == 10900 && all_time(7300, "Lou") == 7300);
    bool import_kept = false;
    for (const Row& row : archived()) {
        if (row.date == "2026-12-20" && row.account.empty()) CHECK(row.seconds == 1500);   // the one here stays
        import_kept |= row.source == "import:old.csv:2026-12-01";
    }
    CHECK(import_kept);
    // Twice: nothing more.
    r = restore_both(from, here, choice);
    for (const auto& [id, p] : r)
        if (id != part::SETTINGS) CHECK(p.changes == 0);
}

void test_other_console()
{
    std::string bytes;
    {
        Card old("full_other_a");
        bytes = old_console();
    }
    Card card("full_other_b");
    const Contents from = opened(bytes);
    const Console here = console("bbbb", 500, 500);
    CHECK(origin(from, here) == Origin::Other);
    archive({ row("2026-12-20", RACER, "", 500), row("2026-12-20", RACER, "Lou", 500) });
    const Choice choice = choose(from, here, Origin::Other);
    Report r = restore_both(from, here, choice);
    // Two consoles the same day: not added up, the one here stays.
    CHECK(r[part::ACTIVITY].changes == 3 + 2 && r[part::ACTIVITY].kept == 2 && r[part::ACTIVITY].overlap_days == 1);
    // 3 h less the 80 min of dated days; a day left out is not brought in by the back door.
    CHECK(r[part::ACTIVITY].carried_s == 10800 - 4800);
    CHECK(all_time(500, "") == 500 + 3600 + 6000);
    CHECK(all_time(500, "Lou") == 500 + 1800 + (7200 - 3000));
    // On no day: neither this year nor the history has it.
    const auto h = activity_history::build(archived(), "", TODAY, {}, carried_play::load(sys("")).rows);
    CHECK(h.figures(RACER_ID, "").seconds == 4100 && h.figures(RACER_ID, "").year_s == 4100);
    r = restore_both(from, here, choice);
    CHECK(r[part::ACTIVITY].changes == 0);
    // Another day, under another name: still nothing.
    Choice later = choice;
    later.source = activity_archive::batch_source("other", { 2026, 12, 25 });
    CHECK(restore_both(from, here, later)[part::ACTIVITY].changes == 0);
    // Taken away in one go.
    size_t removed = 0;
    activity_archive::remove_batch(sys("activity"), choice.source, &removed);
    auto carried = carried_play::load(sys(""));
    CHECK(removed == 3 && carried_play::remove(carried, choice.source) == 2);
    CHECK(archived().size() == 2);
}

void test_reset()
{
    Card card("full_reset");   // the same SD card, the console reset
    const Contents from = opened(old_console());
    const Console here = console("aaaa", 300, 300);
    CHECK(origin(from, here) == Origin::Reset);
    const Choice choice = choose(from, here, Origin::Reset);
    Report r = restore_both(from, here, choice, { part::ACTIVITY });
    // Its days are still here, but its own total started again: all of the
    // old one is brought back, once.
    CHECK(r[part::ACTIVITY].carried_s == 10800);
    CHECK(all_time(300, "") == 300 + 10800 && all_time(300, "Lou") == 300 + 7200);
    CHECK(all_time(0, "", 0x0100ABCD00020000) == 600);
}

void test_origin_unknown()
{
    Card card("full_unknown");
    const Contents from = opened(old_console());
    CHECK(origin(from, console("", 1, 1)) == Origin::Unknown);
    Console here = console("aaaa", 10800, 7200);
    here.totals_ok = false;
    CHECK(origin(from, here) == Origin::Unknown);
    here.system = "sysmmc";
    CHECK(origin(from, here) == Origin::Same);   // another system's totals say nothing
    CHECK(origin(from, console("aaaa", 10780, 7200)) == Origin::Same);   // a rounding
}

void test_accounts()
{
    std::string bytes;
    {
        Card old("full_accounts_a");
        bytes = old_console();
    }
    Card card("full_accounts_b");
    const Contents from = opened(bytes);
    Console here = console("bbbb", 0, 0);
    here.totals.clear();
    // The same account renamed, then one of the same name, then none.
    here.accounts = { { LOU, "Louise" }, { LOU2, "Zoe" } };
    Accounts a = match_accounts(from, here);
    CHECK(a.names["Lou"] == "Louise" && a.uids[LOU] == LOU && a.names["Zoe"] == "Zoe" && a.uids[ZOE] == LOU2);
    a = match_accounts(from, here, { { "Lou", "Zoe" }, { "Zoe", "" } });
    CHECK(a.names["Lou"] == "Zoe" && a.uids[LOU] == LOU2 && !a.names.count("Zoe"));
    here.accounts = { { LOU2, "Max" } };
    Choice choice = choose(from, here, Origin::Other);
    CHECK(choice.accounts.names.empty());
    Report r = restore_both(from, here, choice);
    CHECK(r[part::OWNERS].in_backup == 2 && r[part::OWNERS].changes == 0 && r[part::OWNERS].skipped == 2);
    bool lou = false;
    for (const Row& row : archived()) lou |= row.account == "Lou";
    CHECK(lou);   // no such account: the old name stays
}

void test_two_accounts_into_one()
{
    std::string bytes;
    {
        Card old("full_one_a");
        archive({ row("2026-12-19", RACER, "Lou", 100), row("2026-12-19", RACER, "Zoe", 50) });
        std::string error;
        Console c = console("aaaa", 1000, 600);
        c.totals.push_back({ RACER, "Star Racer", "Zoe", 400, 1, 0, 0 });
        bytes = make(when(), "1", c, "", "", false, &error);
    }
    Card card("full_one_b");
    const Contents from = opened(bytes);
    CHECK(!from.settings && from.controls.empty());
    const Console here = console("bbbb", 0, 0);
    Choice choice = choose(from, here, Origin::Other);
    choice.accounts = match_accounts(from, here, { { "Zoe", "Lou" } });
    Report r = restore_both(from, here, choice);
    CHECK(r[part::ACTIVITY].in_backup == 1 && archived().size() == 1 && archived()[0].seconds == 150);
    CHECK(all_time(0, "Lou") == 1000 && all_time(0, "") == 1000);
}

void test_choices()
{
    std::string bytes;
    {
        Card old("full_choices_a");
        bytes = old_console();
    }
    Card card("full_choices_b");
    fs::write(sys("game_names.json"), R"({"schema":1,"later":true,"titles":{"0100ABCD00010000":{"name":"Mine","original":"Star Racer"},"0100ABCD00020000":{"name":"The garden","original":"Pocket Garden"}}})");
    const Contents from = opened(bytes);
    const Console here = console("bbbb", 0, 0);
    Report r = restore_both(from, here, choose(from, here, Origin::Other));
    // The backup's name wins, the one it does not have stays, unknown keys too.
    CHECK(r[part::NAMES].changes == 1);
    const auto names = game_names::parse(fs::read(sys("game_names.json")));
    CHECK(names.by_title.size() == 2 && names.by_title.at(RACER_ID).chosen == "The red cars" && names.document.contains("later"));
    // A picture without its copy is left out.
    CHECK(r[part::COVERS].in_backup == 2 && r[part::COVERS].changes == 1 && r[part::COVERS].skipped == 1);
    CHECK(fs::read(sys("covers/0100ABCD00010000.jpg")) == JPEG);
    CHECK(game_covers::parse(fs::read(sys("game_covers.json"))).by_title.at(RACER_ID).x == 20);
    CHECK(r[part::OWNERS].changes == 1 && r[part::OWNERS].skipped == 1);
    CHECK(play_owners::of(play_owners::parse(fs::read(sys("homebrew_owners.json"))), HOMEBREW_ID) == LOU);
    CHECK(r[part::PROFILES].changes == 1 && fs::exists(paths::profiles_dir() + "/School week.json"));
    // The pauses and the budget over the console's own week.
    const auto rules = rules_file::parse(fs::read(sys("rules.json")));
    CHECK(r[part::RULES].changes == 1 && rules.valid && rules.breaks_interval_min == 30 && rules.week_budget_min == 300 && rules.nominal[6] == 60);
    // A damaged file on the console is put aside before the backup's takes its place.
    const char* CUT = "{\"schema\":1,\"titles\":{\"0100";
    for (const auto& [id, file] : { std::pair{ part::NAMES, "game_names.json" }, { part::COVERS, "game_covers.json" }, { part::OWNERS, "homebrew_owners.json" } }) {
        fs::write(sys(file), CUT);
        CHECK(restore_both(from, here, choose(from, here, Origin::Other))[id].error.empty());
        CHECK(fs::read(sys(file) + ".bad") == CUT && fs::read(sys(file)).find("titles") != std::string::npos && fs::read(sys(file)) != CUT);
    }
    // Only the parts asked for.
    CHECK(restore(from, here, choose(from, here, Origin::Other), { part::NAMES }, false).size() == 1);
    // The limits not read: no rules made up.
    std::remove(sys("rules.json").c_str());
    Choice blind = choose(from, here, Origin::Other);
    blind.week.clear();
    r = restore_both(from, here, blind);
    CHECK(r[part::RULES].changes == 0 && !r[part::RULES].error.empty() && !fs::exists(sys("rules.json")));
}

// The backup's rules (`kept`) restored over a console that has `mine`, whose
// limits are 60 minutes every day.
rules_file::Rules restored_rules(const char* name, const std::string& kept, const std::string& mine, size_t changes)
{
    std::string bytes;
    {
        Card old((std::string(name) + "_a").c_str());
        bytes = old_console(kept);
    }
    Card card((std::string(name) + "_b").c_str());
    fs::write(sys("rules.json"), mine);
    const Contents from = opened(bytes);
    const Console here = console("bbbb", 0, 0);
    Report r = restore_both(from, here, choose(from, here, Origin::Other));
    CHECK(r[part::RULES].changes == changes && r[part::RULES].error.empty());
    return rules_file::parse(fs::read(sys("rules.json")));
}

void test_rules_on_and_off()
{
    const std::string ON = R"({"schema":1,"active":true,"nominal":[90,90,90,90,90,90,90],"week_budget_min":300,"week_first_day":1})";
    const std::string OFF = R"({"schema":1,"active":false,"nominal":[30,30,30,30,30,30,30],"week_first_day":1})";
    const std::string LEFT = R"({"schema":1,"active":false,"nominal":[30,30,30,30,30,30,30],"week_budget_min":300,"week_first_day":1})";
    // Rules turned off since: on again, over the console's week and not the
    // one of the day they were turned off.
    for (const std::string& mine : { OFF, LEFT }) {
        const auto rules = restored_rules("full_rules_on", ON, mine, 1);
        CHECK(rules.active && rules.week_budget_min == 300 && rules.nominal[0] == 60 && rules.nominal[6] == 60);
    }
    // A backup without rules, over a console that has some: off.
    auto rules = restored_rules("full_rules_off", OFF, ON, 1);
    CHECK(!rules.active && rules.week_budget_min == 0 && rules.nominal[0] == 90);
    // On both sides: the week the parent set here stays.
    rules = restored_rules("full_rules_both", ON, R"({"schema":1,"nominal":[45,45,45,45,45,45,45],"breaks":{"interval":30,"pause":5},"week_first_day":1})", 1);
    CHECK(rules.active && rules.week_budget_min == 300 && rules.breaks_interval_min == 0 && rules.nominal[0] == 45);
    // Off on both sides: nothing to change.
    restored_rules("full_rules_none", OFF, LEFT, 0);
}

void test_newer_files()
{
    std::string bytes;
    {
        Card old("full_newer_a");
        bytes = old_console();
    }
    Card card("full_newer_b");
    const std::vector<std::string> files = { sys("game_names.json"), sys("game_covers.json"), sys("homebrew_owners.json"), sys("rules.json"),
                                             sys("carried_play.json"), sys("activity/2026.json"), paths::profiles_dir() + "/School week.json" };
    for (const std::string& f : files) fs::write(f, R"({"schema":99})");
    const Contents from = opened(bytes);
    const Console here = console("bbbb", 0, 0);
    Report r = restore(from, here, choose(from, here, Origin::Other), ALL, true);
    for (const std::string& f : files) CHECK(fs::read(f) == R"({"schema":99})");
    for (const char* id : { part::ACTIVITY, part::NAMES, part::COVERS, part::OWNERS, part::RULES, part::PROFILES }) CHECK(!r[id].error.empty());
    Choice newer = choose(from, here, Origin::Other);
    newer.shared = R"({"schema":99})";
    CHECK(!restore(from, here, newer, { part::SETTINGS }, false)[part::SETTINGS].error.empty());
}

void test_other_systems()
{
    std::string bytes;
    {
        Card old("full_systems_a");
        archive({ row("2026-12-01", GARDEN, "", 60) }, "sysmmc");
        bytes = old_console();
    }
    const Contents from = opened(bytes);
    {
        Card card("full_systems_b");   // each system's in its own folder
        const Console here = console("bbbb", 0, 0);
        restore_both(from, here, choose(from, here, Origin::Other));
        CHECK(archived("sysmmc").size() == 1 && archived().size() == 5);
    }
    // A console whose running system the backup does not have.
    Contents one = from;
    std::erase_if(one.pack.files, [](const auto& f) { return f.first.starts_with("systems/sysmmc/"); });
    Card card("full_systems_c");
    Console here = console("aaaa", 0, 0);
    here.system = "sysmmc";
    CHECK(origin(one, here) == Origin::Same);
    Report r = restore_both(one, here, choose(one, here, Origin::Same));
    CHECK(archived("sysmmc").size() == 5 && archived().empty() && r[part::ACTIVITY].carried_s == 6000);
    for (const Row& row : archived("sysmmc")) CHECK(row.source.starts_with("import:playguard_"));
}

void test_chain()
{
    // Console A saved, restored on B, B saved, restored on C: nothing lost on the way.
    std::string a, b;
    {
        Card card("full_chain_a");
        a = old_console();
    }
    {
        Card card("full_chain_b");
        const Contents from = opened(a);
        const Console here = console("bbbb", 500, 500);
        restore_both(from, here, choose(from, here, Origin::Other));
        CHECK(all_time(500, "") == 11300);
        std::string error;
        b = make(when(), "1", here, "", "", false, &error);
    }
    Card card("full_chain_c");
    const Contents from = opened(b);
    const Console here = console("cccc", 7, 0);
    restore_both(from, here, choose(from, here, Origin::Other));
    CHECK(all_time(7, "") == 11307);
}

// The controller light and the system releases are a Switch 1's: a Switch 2
// neither keeps them in its backup nor takes them from one.
void test_settings_of_one_model()
{
    const std::string shared = R"({"schema":1,"language":"fr","controller_led":true,"notices_system":false})";
    const std::string from_switch1 = settings_from(shared);
    const std::string from_switch2 = settings_from(shared, true);
    CHECK(from_switch1.find("controller_led") != std::string::npos);
    CHECK(from_switch2.find("controller_led") == std::string::npos && from_switch2.find("notices_system") == std::string::npos);
    const std::string mine = R"({"schema":1,"language":"en"})";
    size_t changes = 0;
    CHECK(settings_into(mine, from_switch1, &changes, true).find("controller_led") == std::string::npos && changes == 1);
    CHECK(settings_into(mine, from_switch1, &changes).find("controller_led") != std::string::npos && changes == 3);
}

void test_settings()
{
    Card card("full_settings");
    const Contents from = opened(old_console());
    size_t changes = 0;
    const std::string out = settings_into(R"({"schema":1,"language":"en","pin_lock":"open","later":3,"look_extra":{"schema":1,"values":{"kit/appearance":"aurore"}}})",
                                          from.pack.files.at("settings.json"), &changes);
    CHECK(changes == 3);
    CHECK(out.find(R"("language": "fr")") != std::string::npos && out.find(R"("pin_lock": "open")") != std::string::npos);
    CHECK(out.find("later") != std::string::npos && out.find("kit/appearance") != std::string::npos && out.find("kit/festive") != std::string::npos);
    CHECK(settings_into(out, from.pack.files.at("settings.json"), &changes) == out && changes == 0);
    // A backup made by hand cannot turn the PIN off.
    CHECK(settings_into(R"({"schema":1,"pin_lock":"open"})", R"({"schema":1,"pin_lock":"off","dev_mode":true})", &changes).find("off") == std::string::npos);
    CHECK(changes == 0);
    CHECK(settings_into(R"({"schema":9})", "{}", &changes).empty() && settings_into("{}", R"({"schema":9})", &changes).empty());
    CHECK(settings_from("damaged").empty());
}

void test_damaged_parts()
{
    // Whole as a file, but with parts that are not what they should be.
    Card card("full_damaged");
    backup_pack::Pack p;
    p.app = APP;
    p.about = { { "system", "../emummc" } };
    p.files = { { "accounts.json", R"({"schema":1,"accounts":[3,{"uid":"x","nickname":"Lou"}]})" }, { "totals.json", R"({"schema":2})" },
                { "settings.json", "[]" }, { "systems/emummc/activity/2026.json", "damaged" }, { "systems/emummc/game_covers.json", R"({"titles":{"0100ABCD00010000":{"picture":"a"}}})" },
                { "systems/emummc/covers/0100ABCD00010000.jpg", "no jpeg" }, { "profiles/x.json", "damaged" }, { "systems/emummc/rules.json", "damaged" } };
    const Contents c = opened(backup_pack::write(when(), p));
    CHECK(c.system.empty() && c.console.accounts.empty() && !c.console.totals_ok && !c.settings);
    const Console here = console("bbbb", 0, 0);
    Report r = restore_both(c, here, choose(c, here, Origin::Other));
    for (const auto& [id, part] : r) CHECK(part.changes == 0);
    CHECK(r[part::ACTIVITY].skipped == 1 && r[part::COVERS].skipped == 1);
    CHECK(!fs::exists(sys("activity/2026.json")) && !fs::exists(paths::profiles_dir() + "/x.json"));
}
}   // namespace

// What the backup of the day compares: the same as long as nothing changed.
void test_print()
{
    Card card("full_print");
    std::string error, first, same, other;
    std::tm     later = when();
    later.tm_mday++;
    const Console here = console("aaaa", 10800, 7200);
    const auto    made = [&](const std::tm& t, const std::string& settings, std::string* print) {
        return make(t, "1.5.0", here, R"({"schema":1,"created":")" + std::to_string(t.tm_mday) + R"("})", settings, false, &error, print);
    };
    CHECK(!made(when(), R"({"schema":1,"language":"fr"})", &first).empty());
    CHECK(!made(later, R"({"schema":1,"language":"fr"})", &same).empty());
    CHECK(!made(later, R"({"schema":1,"language":"de"})", &other).empty());
    CHECK(first.size() == 64);
    CHECK(first == same);
    CHECK(first != other);
}

int main()
{
    test_settings_of_one_model();
    paths::set_nand("emummc");
    test_content();
    test_holds();
    test_parts();
    test_partial_restore();
    test_print();
    test_files();
    test_linked_consoles();
    test_same_console();
    test_other_console();
    test_reset();
    test_origin_unknown();
    test_accounts();
    test_two_accounts_into_one();
    test_choices();
    test_rules_on_and_off();
    test_newer_files();
    test_other_systems();
    test_chain();
    test_settings();
    test_damaged_parts();
    return CHECK_DONE("full_backup: all tests passed");
}
