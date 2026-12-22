// notice_sources — what PlayGuard tells the notification bell (boreale-kit's
// action/notices): Today's readings and a sweep of the main screen every
// minute (refresh_status), the start-up scan, the files that could not be
// written. The network clock check, the games, the forwarders and PlayGuard's
// own damaged files (data_notice) set theirs themselves. The entries' order,
// tabs and kinds are in action/notice_rules. UI thread only, but for
// scan_start().
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <string>
#include <vector>

#include "util/pctl_ops_c.hpp"

namespace notice_sources
{

// main(), once, before anything sets an entry: PlayGuard's rules, tabs and
// preferences given to the bell.
void start();

// What the first entry to do among `ids` is about, in a few words, said by
// its row's badge ("" when none is to do).
std::string reason_of(const std::vector<std::string>& ids);

// Today's readings, and the main screen's sweep: the state of the
// parental controls, the play timer, the clock and the system, as entries.
void refresh_status(const PctlStatus& s, const PtState& pt, const SysInfo& si, Result accuracy_rc, bool accurate);
// What timer_health said, from the screens that ask it (they show the play
// timer): the console not counting play time.
void note_timer_stalled(bool stalled);
// The PIN anyone would try first (pctl_pin_weak): read by the sweep once per
// start, and again when the PIN's length changes.
void note_pin_strength(const PctlStatus& s);
// The main screen's own sweep (a minute apart, only while it is on top and
// in focus): reads what refresh_status needs, in one pctl session.
void sweep();
// The same, unless Today gave refresh_status its readings in the last
// seconds: the main screen's minute timer.
void sweep_if_stale();

// What the start-up reads from the SD card for the bell: the newest crash
// file, and its first line when it will be told about.
struct StartScan
{
    std::string newest;       // "" when there is no crash file
    std::string crash_line;   // its first line, "" when it will not be told about
};

// MainActivity, once per start, on a task of its own (it reads the SD card):
// touches no notice and no setting. `crash_seen` is config's, read by the
// caller on the UI thread.
StartScan scan_start(const std::string& crash_seen);

// MainActivity, once per start, on the UI thread: a crash file newer than the
// last one told about (PlayGuard closed unexpectedly since). The first start
// with this only remembers the newest, so an old crash is not told as new.
void note_crash(const StartScan& found);

// A file PlayGuard could not write to the SD card (`what`: "config",
// "history"), or wrote again after that (`ok`): an entry to do until then.
void note_write(const char* what, bool ok, const std::string& error = "");
// A backup is being written: the SD card's free space is read again at the
// next refresh_status, not at most once a minute as otherwise.
void sd_written();

// Opens tab `position` (ui::tab) of the main screen, under the list, the
// focus on its line `row` when given.
void open_tab(int position, const std::string& row = "");

}   // namespace notice_sources
