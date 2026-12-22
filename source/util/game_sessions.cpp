// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "util/game_sessions.hpp"

#include <algorithm>

#include "util/klog.hpp"

namespace game_sessions
{

namespace
{
// The Switch came out in 2017: an earlier date is a clock never set, and says
// nothing of how far back the log goes.
constexpr uint64_t FIRST_YEAR = 1483228800;   // 2017-01-01
}   // namespace

Reader::Reader(Setup setup) : m(std::move(setup)) {}

Who Reader::bit_of(const uint64_t uid[2]) const
{
    if (!uid[0] && !uid[1]) return 0;
    for (size_t i = 0; i < m.accounts.size() && i < 31; i++)
        if (m.accounts[i][0] == uid[0] && m.accounts[i][1] == uid[1]) return 1u << i;
    return UNKNOWN;
}

// The game has the focus, played by whom it is asked for.
bool Reader::counts() const
{
    if (!m_focused || !m.titles.contains(m_focused)) return false;
    return m.only < 0 || m.given || (m_open & (1u << m.only));
}

void Reader::begin(const Moment& at)
{
    m_playing = true;
    m_start   = at;
    m_who     = m.only < 0 ? m_open : 0;   // one account's: the others are not said
}

void Reader::end(const Moment& at)
{
    if (!m_playing) return;
    m_playing = false;
    // As playlog: the steady clock when both have it, else the user's.
    uint64_t seconds = 0;
    if (m_start.steady && at.steady && at.steady >= m_start.steady) seconds = at.steady - m_start.steady;
    else if (at.user >= m_start.user) seconds = at.user - m_start.user;
    if (!seconds || seconds > PLAYLOG_MAX_SESSION_S || at.user < seconds) return;
    stretch({ at.user - seconds, at.steady > seconds ? at.steady - seconds : 0 }, at, seconds);
}

void Reader::stretch(const Moment& from, const Moment& to, uint64_t seconds)
{
    if (m_has) {
        // The steady clock again: the console's clock set back or forward in
        // between neither joins two sessions nor parts one.
        const bool steady = m_last.steady && from.steady >= m_last.steady;
        const uint64_t before = steady ? m_last.steady : m_last.user, after = steady ? from.steady : from.user;
        const uint64_t gap = after > before ? after - before : before - after;
        // An account chosen once the game runs: the same session as before it.
        const bool same = m_session.who == m_who || !m_session.who || !m_who;
        if (same && gap <= PLAYLOG_SESSION_GAP_S) {
            m_session.to = to.user;
            m_session.seconds += seconds + (after > before ? gap : 0);
            m_session.who |= m_who;
            m_last = to;
            return;
        }
        close();
    }
    m_has     = true;
    m_session = { from.user, to.user, seconds, m_who };
    m_last    = to;
}

void Reader::close()
{
    if (!m_has) return;
    m_has = false;
    m_out.count++;
    m_out.seconds += m_session.seconds;
    if (m_session.seconds >= m_out.longest.seconds) m_out.longest = m_session;
    const int day = m.weekday_of ? m.weekday_of(m_session.from) : -1;
    if (day >= 0 && day < 7) m_out.weekday_s[static_cast<size_t>(day)] += m_session.seconds;
    m_out.latest.push_front(m_session);
    if (m_out.latest.size() > SHOWN) m_out.latest.pop_back();
}

void Reader::feed(const PlayLogEvent* events, size_t n)
{
    for (size_t i = 0; i < n; i++) {
        const PlayLogEvent& e = events[i];
        const Moment at{ e.ts_user, e.ts_steady };
        if (!m_out.since && at.user >= FIRST_YEAR) m_out.since = at.user;
        switch (e.kind) {
            case PlayLogEv_Focus:
                if (m_focused == e.app_id) break;   // repeated: the first is kept
                end(at);
                m_focused = e.app_id;
                if (counts()) begin(at);
                break;
            case PlayLogEv_Unfocus:
            case PlayLogEv_Exit:
                if (m_focused != e.app_id) break;   // not the one with the focus
                end(at);
                m_focused = 0;
                break;
            case PlayLogEv_Away:
            case PlayLogEv_Launch:
                end(at);
                m_focused = 0;
                if (e.kind == PlayLogEv_Launch) m_open = 0;   // the previous one's accounts
                break;
            case PlayLogEv_AccountOpen:
                m_open |= bit_of(e.uid);
                if (m_playing) m_who |= m.only < 0 ? m_open : 0;
                else if (counts()) begin(at);
                break;
            case PlayLogEv_AccountClose:
                m_open &= ~bit_of(e.uid);
                if (m_playing && !counts()) end(at);
                break;
            default:
                break;
        }
    }
}

Sessions Reader::finish()
{
    end({ m.now, 0 });
    close();
    klog::debug("sessions", "{} session(s), {} s, {} kept", m_out.count, m_out.seconds, m_out.latest.size());
    return std::move(m_out);
}

}   // namespace game_sessions
