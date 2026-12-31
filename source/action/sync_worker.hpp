// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
// sync_worker — the thread that owns PlayGuard's own remote-link session
// (sync_flow, "autonomous mode"; with the agent, none runs).
#pragma once

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <deque>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

#include "action/sync_orders.hpp"
#include "sync/sync_ask.h"
#include "sync/sync_engine.h"

namespace sync_worker
{

using Clock = std::chrono::steady_clock;

// `text` with the broker's name as "<broker>" (the reports are public).
std::string without_broker(std::string text, const char* host);

// What the UI thread and the worker share. The worker never calls into
// Aurore but aurore::sync() and the logger; the UI never calls the engine.
struct Shared
{
    std::mutex m;
    std::condition_variable cv;
    bool stop = false, wake = false, finished = false;

    // UI -> worker
    bool reconf = false;
    SyncConf conf{};
    bool sync_now = false, state_changed = false, activity_changed = false, discovery_changed = false;
    std::string state, activity, system;    // the documents the engine publishes
    SyncDevice device{};                    // the console, for the discovery's device
    Clock::time_point state_at{};
    std::vector<std::string> profiles;
    std::map<std::string, std::pair<std::string, bool>> pubs;   // sub -> payload, retained (sent once online)
    std::deque<std::pair<uint32_t, SyncOutcome>> done;
    std::atomic<bool> read_only{ false };
    uint64_t posix_base = 0;
    Clock::time_point posix_at{};
    std::string ask_path;            // sync/time_request.txt, set before the worker starts
    std::string today;               // "YYYY-MM-DD": a time request does not outlive it
    uint16_t ask_minutes = 0;        // the child asks (0: nothing)
    bool ask_limited = false;        // today has a limit
    uint16_t given_minutes = 0;      // extra time given on the console itself (0: none)

    // worker -> UI
    std::deque<sync_orders::Order> orders;
    bool conf_saved = false;
    SyncConf saved{};
    bool integration_got = false;
    std::string integration;   // the Home Assistant integration's document ("" cleared)
    bool state_wanted = false;
    SyncStatus status{};
    bool guarded = false;   // the broker is public and without TLS (sync_engine_guarded)
    size_t pending = 0;
    std::deque<std::string> log;
    SyncAsk ask{};                          // the time request as the engine has it (for its values alone)
    SyncAskBlock ask_block = SyncAskBlock_None;   // why none can be made now, today taken as limited

    // The UI thread's pump, queued through aurore::sync when the worker has
    // something for it (an order, a saved conf, the integration).
    void (*pump)() = nullptr;

    const SyncEngine* engine = nullptr;   // the worker's own, read on its thread only
};

// Wakes the worker (the caller holds sh.m).
inline void wake(Shared& sh)
{
    sh.wake = true;
    sh.cv.notify_all();
}

// The worker's body: runs until sh->stop, then says "offline" and sets
// sh->finished.
void run(std::shared_ptr<Shared> sh, SyncConf conf, std::string version);

}   // namespace sync_worker
