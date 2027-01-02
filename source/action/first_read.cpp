// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/first_read.hpp"

#include <chrono>
#include <mutex>
#include <optional>
#include <vector>

#include <aurore.hpp>

#include "action/game_icons.hpp"
#include "util/klog.hpp"

using namespace aurore::literals;

namespace first_read
{

namespace
{
using Clock = std::chrono::steady_clock;

// A new picture at most this often: reading one takes a moment, and the
// screen shows each for longer than that.
constexpr auto ART_EVERY = std::chrono::milliseconds(700);

struct State
{
    bool                     active = false;
    task_progress::Progress  at;
    std::optional<Clock::time_point> first_step;
    Clock::time_point        art_at;
    task_screen::Art         art;
};

std::mutex s_lock;
State      s_states[2];
int        s_shown = -1;   // the one that says where it is

State& state(Read read) { return s_states[static_cast<int>(read)]; }
}   // namespace

void begin(Read read, size_t known)
{
    std::lock_guard<std::mutex> lock(s_lock);
    State& s   = state(read);
    s          = State{};
    s.active   = true;
    s.at.known = known;
}

void step(Read read, size_t done, size_t total, uint64_t app_id, const std::string& name)
{
    const Clock::time_point now = Clock::now();
    bool picture = false;
    {
        std::lock_guard<std::mutex> lock(s_lock);
        State& s = state(read);
        if (!s.active) return;
        if (!s.first_step) s.first_step = now;
        s.at.done  = done;
        s.at.total = total;
        s.at.name  = name;
        if (s_shown < 0) s_shown = static_cast<int>(read);
        // Only once the read is slow enough to be shown.
        picture = now - *s.first_step >= ART_EVERY && now - s.art_at >= ART_EVERY && game_icons::wanted();
        if (picture) s.art_at = now;
    }
    if (!picture) return;
    auto bytes = std::make_shared<const std::vector<uint8_t>>(game_icons::own_bytes(app_id));
    if (bytes->empty()) return;
    std::lock_guard<std::mutex> lock(s_lock);
    state(read).art = { app_id, std::move(bytes) };
}

void end(Read read)
{
    std::lock_guard<std::mutex> lock(s_lock);
    State& s = state(read);
    if (!s.active) return;
    s.active = false;
    s.at.done = s.at.total;   // the ring closes
    if (s_shown != static_cast<int>(read)) return;
    s_shown = -1;
    for (int i = 0; i < 2; i++)
        if (s_states[i].active && s_states[i].first_step) s_shown = i;
}

task_progress::Progress progress(Read read)
{
    std::lock_guard<std::mutex> lock(s_lock);
    const State& s = state(read);
    task_progress::Progress p = s.at;
    p.running = s.active && s_shown == static_cast<int>(read);
    if (s.first_step)
        p.elapsed_ms = std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now() - *s.first_step).count();
    return p;
}

Watches watch(aurore::Activity* screen)
{
    // The whole screen is offered once a run, to whichever read needs it first.
    static const auto offered = std::make_shared<bool>(false);
    const auto make = [screen](Read read, std::string title) {
        task_screen::Task task;
        task.title    = std::move(title);
        task.note     = "playguard/first_read/note"_i18n;
        task.progress = [read]() { return progress(read); };
        task.art      = [read]() {
            std::lock_guard<std::mutex> lock(s_lock);
            return state(read).art;
        };
        return std::make_unique<TaskWatch>(screen, std::move(task), offered);
    };
    return { make(Read::PLAY, "playguard/first_read/play"_i18n), make(Read::GAMES, "playguard/first_read/games"_i18n) };
}

}   // namespace first_read
