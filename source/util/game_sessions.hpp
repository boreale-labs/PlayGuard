// game_sessions — when one game was played, from the console's play log fed
// in pieces, oldest first: its sessions (when, how long, on which user
// account), the longest one and the time by day of the week. Stretches of
// play less than PLAYLOG_SESSION_GAP_S apart are one session, as in the
// Activity tab's week (util/playlog.h), unless another account played; a
// session is counted on the day it starts. What is played and for how long
// follows playlog's rules: the focus, the steady clock, an account counted
// from the moment it is open in the game.
//
// Only the figures and the newest SHOWN sessions are kept, so a full log
// takes no more memory than an empty one. Pure (no console): host-tested
// (tests/game_sessions).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <functional>
#include <set>
#include <vector>

#include "util/playlog.h"

namespace game_sessions
{

constexpr size_t SHOWN = 50;

// Who had a session: a bit per account of Setup::accounts, in their order,
// and UNKNOWN for one the console has no more. None: no account was open.
using Who = uint32_t;
constexpr Who UNKNOWN = 1u << 31;

struct Session
{
    uint64_t from = 0, to = 0;   // user clock
    uint64_t seconds = 0;        // the short breaks in it counted
    Who      who = 0;
};

struct Sessions
{
    size_t   count   = 0;
    uint64_t seconds = 0;                   // of all of them
    Session  longest;                       // the newest of equals
    std::array<uint64_t, 7> weekday_s{};    // [0] Sunday
    std::deque<Session> latest;             // newest first, SHOWN at most
    uint64_t since = 0;                     // when the log starts, 0 empty
};

class Reader
{
  public:
    struct Setup
    {
        std::set<uint64_t> titles;                       // the game, or every title of a homebrew
        std::vector<std::array<uint64_t, 2>> accounts;   // 31 at most
        // One account's sessions alone (its place in `accounts`), -1 everyone's.
        int  only  = -1;
        // With `only`: the titles were given to it (action/homebrews), so
        // they are its play though no account is open in them.
        bool given = false;
        uint64_t now = 0;                                // user clock
        std::function<int(uint64_t)> weekday_of;         // the local day a time is on, 0 Sunday
    };
    explicit Reader(Setup setup);

    void feed(const PlayLogEvent* events, size_t n);
    // After the last one: what still has the focus is played until now.
    Sessions finish();

  private:
    // A moment of the log on both clocks (steady 0: unknown).
    struct Moment
    {
        uint64_t user = 0, steady = 0;
    };
    Who  bit_of(const uint64_t uid[2]) const;
    bool counts() const;
    void begin(const Moment& at);
    void end(const Moment& at);
    void stretch(const Moment& from, const Moment& to, uint64_t seconds);
    void close();

    Setup    m;
    uint64_t m_focused = 0;      // the application with the focus
    Who      m_open    = 0;      // the accounts open in the one launched last
    bool     m_playing = false;  // a stretch of the game's runs, since m_start
    Moment   m_start;
    Who      m_who = 0;          // the accounts seen in it
    bool     m_has = false;      // m_session is being put together
    Session  m_session;
    Moment   m_last;             // when its last stretch ended
    Sessions m_out;
};

}   // namespace game_sessions
