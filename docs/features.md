# Features

What each tab does, how PlayGuard writes safely, and what the console counts as play time. New to PlayGuard? Start with [getting started](getting-started.md). Back to the [README](../README.md).

<!-- github-only: the website shows each language's screenshots, in the page's theme -->

The screenshots show the dark theme, PlayGuard's default.

| Today | Console |
|---|---|
| ![Today](../images/screenshots/dashboard.png) | ![Console](../images/screenshots/console.png) |
| **Play timer** | **Play timer › editing a day** |
| ![Play timer](../images/screenshots/play_timer.png) | ![Editing a day](../images/screenshots/per_day.png) |
| **Activity** | **A game** |
| ![Activity](../images/screenshots/activity.png) | ![A game](../images/screenshots/activity_game.png) |
| **Protection › Age restrictions** | **Play timer › Network clock** |
| ![Age restrictions](../images/screenshots/restrictions.png) | ![Network clock](../images/screenshots/clock.png) |
| **Protection** | **Preferences** |
| ![Protection](../images/screenshots/protection.png) | ![Preferences](../images/screenshots/preferences.png) |

## Controls

| Button | What it does |
|---|---|
| ↑/↓ | Move |
| Ⓐ | Confirm |
| Ⓑ | Back or cancel (twice on the sidebar to exit) |
| Ⓧ | Refresh (on the tabs that read the console) |
| Ⓨ | Notifications, from any tab |
| **−** | *Preferences*, from any tab (in the footer, left out first when a screen's own keys need the room) |
| **L** / **R** | The tab before or after at the top, round from the last to the first |
| **L3** | Grid or list, on the games screens |
| **ZL**, **ZR** | On *All games*: what is shown, and in what order |
| **+** | Saves per-day limits (and the week edited on *Play timer*) |
| **ZL** | *Help* on a setting with a **?** beside its name |
| **ZR** | *Undo*, for a few seconds after a change is saved |

The app is organised in tabs, like System Settings; each has its section below.

- **What failed is said in a dialog, what worked in a toast.** A dialog only says what applies to this console now: that the game in progress would be suspended, only while a game is open; that the companion app could overwrite a change, only while it is linked and can sync.
- **The header** shows the state of the parental controls as an icon beside the bell: a shield while they are on, an open padlock while unlocked temporarily, a warning triangle while off, a pause sign while PlayGuard pauses them itself (the *Mosaic* look, which has no bell, says it in words). A tap on it goes where that is undone or set. A temporary unlock is not a notification. While the app is read-only, the header's pill says *Read-only*, the actions that would write greyed and refused with where to turn it off; a tap on it goes to the firmware screen or *Developer*. The footer shows the keys that open them from any tab: ⊖ for *Preferences*, Ⓨ for the notifications (with their count).
- **In read-only mode**, actions stay in place, greyed, and say why when pressed.

## The look: Cadran

PlayGuard's look is called Cadran: an icon rail for the tabs, a navy or cool-white palette (with the theme), cards instead of lists. The header shows the app's name and version, and the rail names the open tab. Each tab opens on what matters most (a ring, tiles, cards, chips), its other settings underneath.

- **The header's pill** says what the tab is about (*Parental controls on*, *Play timer on*…); while parental controls are unlocked it says so on every tab, and a tap on it opens *Today › Turn back on*; while they are paused for you (see [below](#the-pin-pauses-parental-controls-while-you-are-in-playguard)) it says *Parental controls paused*, calmly, and a tap says what that is. Secondary text is never under 15 px, to read from the couch on a TV. The footer's clock shows the hours and minutes (*16:00*).
- **Dialogs** are cards with their buttons as pills, the confirmation in teal (in coral when it removes or stops something).
  - The choices open as a card above the hints, the current one on a soft teal with its check. The teal ring is the focus's alone, everywhere: a level, an account, a choice in force keeps the soft fill.
  - A long dialog fades at its foot while more follows, and its warning (a game about to be suspended) comes first, in an amber card.
  - A failure names what failed as its title, the error code small under the reason, and offers *Send a report* when one helps.
  - Messages appear as cards under the header, with a teal check for what was done and an amber mark for what was refused.
- **The other screens** take the same look: a profile's per-day editor shows the week as on *Play timer* (edited the same way, the quick fills as tiles); *Installed games* and *All games* put their lines in cards; *Profiles* and *Help & diagnostics* give each line its icon.
- **Text size** (*Preferences*, or **AA** in the header):
  - *Automatic*, the default, makes every text 25 % bigger while the console is docked, on the TV, and puts it back in handheld mode; *Larger* keeps it bigger, *Very large* makes it 50 % bigger, *Normal* never.
  - The sidebar's tab names grow too, by 25 % as well; the header's title, pill and date and the footer's button hints and clock grow a little less (15 to 20 %), their rows being full already. A name too long for its room in a language is drawn a little smaller, never smaller than in normal size, rather than cut. The names of the restriction levels keep their size, large already.
  - It changes at once, on every screen, with no restart.
  - The 25 % come from a 55" TV in 4K: the smallest text (15 px) is then 14.6 mm high in capitals, 20′ of arc from 2.5 m, where reading is comfortable (16′ in normal size, the bare minimum).
- **Visual effects** (*Preferences › Appearance*): *Automatic: full on the TV* keeps the background glow and every movement of the look while the console is on its dock: the screens and their lines rising into place, the ring drawing itself and sweeping to a new value, the beat of the child screen's ring in its last minutes, the small answers to a press. In hand (handheld or on its stand, charging or not) it leaves all of them out, and docking the console brings them back. *Always full*, the default, keeps them in hand too. *Reduced motion* leaves out every movement for show, on the dock too, and keeps the glow: for whom motion tires.
- **Sidebar** (*Preferences*): *Automatic: open to choose a tab*, the default, keeps the sidebar on its icons while a tab has the focus, so the tab has the room; back on the sidebar (Ⓑ or ← from a tab, or a touch on an icon), it opens over the tab with the names, and folds again once a tab is entered (→, Ⓐ or a touch on the tab). The tab keeps its width either way: nothing moves under it. *Always open* keeps the names beside the icons, as before; *Icons only* keeps the icons alone, the tabs wider. Folded, a tab's amber badge sits on its icon's corner.
- **Logs and reports** (*Help and about*): *Open the app's journal* shows the journal as a terminal (the agent's or the app's: time, level, module, text; scroll, filter by level, module or search, export). *Level recorded* is Error, Warning, Info, Debug or Verbose (Debug and Verbose only while developer mode is on): Error and Warning say what failed or was refused, Info each change made to a setting, a profile, a backup or a forwarder, Debug the decisions (which games were checked, which file was kept or put aside), Verbose each read and write; *Size of a journal file* and *Older files kept* set the rotation of the app's and the agent's journal files. *Reports kept*, *Delete reports after* and *Space for reports* set how many saved reports, crash files, session logs and links of reports sent online are kept.
- **Help on a setting:** a **?** beside the name of a setting says that there is more to read. **ZL** (*Help* in the footer) or a touch on the mark opens it: what the setting does, what it changes in practice, an advice and what to know. Nothing is changed by opening it; ZL, Ⓑ or *OK* closes it. The settings whose name says it all have none.
- **Undo:** after a change is saved, **ZR** *Undo* stays in the footer for a few seconds: it opens that change in the change history, to put the previous value back. An empty change history says so in a card.

## Notifications — what needs you, from any tab

A bell in the header, left of the version, gathers what needs the parent; Ⓨ opens the list from any tab. Its badge counts every entry in the list, to do or for information (*5* for two things to do and three newer releases): amber while one is to do, grey when there is information alone. Marking an entry as read, or ignoring one, takes it off the count. The tabs' badges count only the entries to do that belong to a tab, so their sum can be lower than the bell's number: the list says so on its first line (*7 notifications, 4 of them on tabs*).

Left of the bell, the language (its code, *FR*, *EN*…) and the theme (a sun for light, a moon for dark, a half-filled circle when it follows the console), then the text size (**AA**, its large A in teal while the text is larger): a tap opens the same list as *Preferences*, and **−** opens *Preferences* from any tab. A new theme or palette takes effect at once on every screen, nothing made again; a new language too, every screen made again on the same tab with the focus on the same line, Chinese and its own font included. The theme list ends with the palette ([below](#preferences)).

### To do

Each with an amber warning sign, counted on the bell in amber; it stays until it is fixed:

- no PIN yet, or a PIN anyone would try first (0000, 1234, 1212, 2580…: judged on the console, never shown);
- a PIN on the console while PlayGuard itself opens without it (*Protect PlayGuard with the PIN* on *Never*);
- parental controls temporarily unlocked (*Turn back on*);
- extra time from an earlier day still to put back;
- the "time's up" alarm off;
- changes made outside PlayGuard;
- the console not counting play time;
- an inaccurate network clock.

### For information

Each with an "i", counted on the bell; it can be marked as read:

- a limit still lowered by *No more play today* on an earlier day (*Put back*);
- a new version installed (*What's new*; after an update in place, the previous build kept), or a newer version of PlayGuard;
- a report sent online (*Show the link*), or PlayGuard closed unexpectedly last time (*Send a report*);
- the week's play time (every 7 days until read; with how it compares with the week before, per day), and a limit passed on two or more of the last 7 days while the console only warns;
- a settings backup to make (none yet, or none for 30 days);
- all games blocked for a week;
- a new user account;
- the companion app linked;
- the network clock found off at start-up.

### Console

The entries about the console rather than the parental controls come last, on one line that Ⓐ opens (open at once when nothing else is there). They are counted on the bell like the others (the Console tab's badge counts only those to do):

- installed games that cannot start (*Check the installed games*), game patches that need a look;
- the SD card almost full (under 500 MB);
- one of PlayGuard's own files that could not be put aside or written to the SD card;
- a component with something to do: a newer agent or recovery module to put in place, or the console to restart for the recovery module, until it has (*Open* shows it in *Connections › Components*);
- a build that did not finish starting and was gone back from (*Send a report*).

Those for information: a build gone back from, a firmware not tested with this version, a newer Atmosphère, hekate or firmware (read from the agent's checks when it makes them (on by default, *Connections › Components*), else checked by PlayGuard in the background at start-up when the last check is over a day old; the firmware's entry says to wait until Atmosphère supports it), a newer release of the Home Assistant integration (once it said which version Home Assistant runs: *What's new* shows what changed since and the QR code that opens it in the Marketplace), the serial number not blanked on emuMMC, the other system's own parental controls, one of PlayGuard's own files found damaged and put aside (a toast at start-up points to it). Also there: the Boréale agent gone from the SD card without having been removed from PlayGuard (extracting Atmosphère's files again can take it away), with the last day it was seen; Ⓐ opens the *Connections* tab to install it again. If another homebrew or you removed it on purpose, mark it as read.

### The other Boréale homebrews

Below PlayGuard's own entries, each other Boréale homebrew installed on the console that has something to say gets a section under its name: what it is downloading, what failed, what waits on you there (to do or failed in amber). Ⓐ on one starts that homebrew at the screen it names once PlayGuard closes; when PlayGuard was not started from the homebrew menu, a message says to open it from there. Nothing of the other homebrew runs in PlayGuard. What is to do or failed there is counted on the bell with PlayGuard's own, read again every minute while the main screen is open; *Preferences › Notifications › The other Boréale homebrews' notifications* turns the sections and their count off. In return, PlayGuard's own entries are shown in their bells, and opening one there starts PlayGuard on the tab where it is dealt with. Once a day, the check for PlayGuard's own update also looks for a newer release of each other Boréale homebrew installed, and keeps the answer in `config/boreale/updates.conf`: a homebrew with a newer release gets a line of its own in that list (*Pulka 1.4 is available*), and Ⓐ on it opens *Help and about*. The homebrews read that file instead of asking the network each; a check that cannot reach the network leaves the last answer in place.

### How entries behave

- Each section lists its entries in a fixed order, whichever check finished first.
- **In the sidebar**, an amber badge by a tab's name counts its entries to do, where they are fixed: the Protection tab (no PIN, a weak PIN, PlayGuard without its PIN, temporarily unlocked), the Play timer (the alarm off, the console not counting, the network clock), Today (changes made outside PlayGuard, extra time to put back), the Console (its entries above). Ignored entries and those for information are not counted.
- In the tab, the same badge is on the row where each is fixed (*Network clock*, *Installed games*, *Storage*, *Game patches*; *PIN ›* (in Protection: it opens *Set or change the PIN*, *Protect PlayGuard with the PIN*); the Play timer's *Advanced* for the alarm), and the tab opens on the first of them. A row with no value of its own says what the badge is for, in amber, before it (*Easy to guess*, *Not accurate*).
- **Ⓐ** on an entry does the fix (*Turn it on*, *Set it*, *Update*…) or opens the tab where it is made. An entry goes by itself once what it says is fixed.
- **Ⓧ** marks an entry for information as read; **Ⓨ** marks them all. An entry marked as read stays read at the next start, until its text changes.
- **Ignoring:** a few entries to do can be ignored with Ⓧ, after a confirmation and the PIN: a PIN anyone would try first, PlayGuard opening without the PIN, the "time's up" alarm off, the SD card almost full (never no PIN, unlocked controls, the clock, the play timer not counting or PlayGuard's own files). An ignored entry is no longer counted, and is listed last under *Ignored*, where Ⓐ counts it again. It comes back by itself 30 days later (unless *Count ignored warnings again after 30 days* is off), once what it says is fixed and then happens again, or, for the PIN, for a new PIN of another length.
- **Recent messages**, at the end of the list: the last ten messages PlayGuard showed for a moment since it started, each with its time; Ⓐ shows one again. They are never counted, and the list is empty again at the next start.
- *Preferences › Notifications* turns off three kinds: Atmosphère, hekate and firmware releases; the week's play time; reminders (backups, the console's second system, blocked games).
- The state behind it is read when PlayGuard starts, every minute on the main screen, and every 5 s while *Today* is shown.

## Today — the day at a glance

*[Try it in the simulator ›](https://guard.boreale.dev/simulator/?utm_source=github&utm_medium=docs)*

### The ring and the line

**The time left** as a ring: a day without play says *No play*, not *0 min*; the extra time given today shows as a lighter segment at its end, and the ring moves to each new value.

Under it, what stops play first:

- before the time up or the bedtime alarm, the rest of the day as a line, now at its left, each of them a mark with its time (*16:40 time is up*, *21:00 bedtime*), teal up to the first, amber in its last 15 minutes;
- otherwise in words: the bedtime alarm once the day's time is spent, when games are allowed again; while parental controls are unlocked, today's limit on hold and why.

### The actions

- **Extra time**, its amounts in one row (+15 min, +30 min, +1 h), each one press away, then **…** for any other (a duration, another day): an amount focused moves the time up on the line (*with 15 min more*), or says on the bedtime alarm's mark that it still comes first; the first one stands out in teal once 15 min or less are left, or none. Extra time from an earlier day that was never put back is put back by the next extra time or *No more play today*, in the same write, so it does not stay raised.
- **Stop for today**, **Child view**.
- **Today's limit…**: today's limit picked there and then, written after one confirmation.
- **The profile in force**, by its name, once a profile is saved (*Profiles…* when none matches): Ⓐ lists them, the one in force ticked, to put another in force after one confirmation (the days that change), or *Manage the profiles…*.
- While parental controls are unlocked, **Turn back on** comes first and *Extra time* stays beside it: give time first, then turn parental controls back on, and the game goes on. Giving time does not lock the console again. Without a limit today, **Turn back on** takes the row's whole width.
- With no limit on any day, **Set the week's limits** opens the week on *Play timer*.

### The cards and pills

- The **bedtime alarm** (when games are allowed again, or in how long it rings when the console does not say; off, *Off* in large and Ⓐ *Set it*), **parental controls** and the **network clock**, as cards.
- The console's state as **pills**:
  - one says whether Atmosphère's DNS redirection blocks Nintendo's servers, and Ⓐ on it which ones and what that changes: no sync for the companion app, no network clock setting itself;
  - another, opened as an application, that the time spent in PlayGuard counts: as that game when opened over a game (*Opened from a game*), under its icon's name when started from a forwarder on the HOME menu (*Opened from its HOME icon*), Ⓐ saying how;
  - a game left open on the HOME menu shows as an amber pill (*still counts*, Ⓐ saying why), when the pill about PlayGuard's own time does not say it already;
  - neither while parental controls are paused for you: the time spent here then is not the child's.
- The pills put what needs the parent first (amber, with a triangle), then what is on (teal, with a check), then the rest (grey, with a dot): the shape says it as well as the colour.
- What is fine and what is only said fold into one pill after those that need the parent (*✓ 3 checks fine*); Ⓐ on it shows them, for as long as the tab is open.
- Under the pills, the extra time still to put back (Ⓐ puts it back) and the "time's up" alarm while it is off (Ⓐ turns it back on).

### The look to start with

The first start asks which look to wear: *Horizon* (chosen beforehand), *Boréale* or *Mosaic*, each with a picture of its main screen, in the theme in use. Ⓐ takes the one with the focus, then *First steps* opens; Ⓑ leaves it for later, with Horizon. The Switch's native look stays in *Preferences › Appearance*, with the three others.

After an update from a version that did not ask (1.4.0 or earlier), the same screen comes once, after *What's new*: the look in use is marked, *Horizon* is marked new, and Ⓑ keeps the look and the colours as they were. When several of these screens follow one another, a line at the top shows the steps and the one you are on.

### First steps

Until the PIN and the week's limits are set, a card above the cards lists the three steps (the PIN, a daily limit, the network clock), each ticked in teal once done or ringed in amber, with how many are done (*1 of 3*); Ⓐ on one does it there.

### Is the console counting?

PlayGuard's own time counts while it runs as an application, so with a limit today the time left should go down while it is open. When it has not moved for about 90 s on screen (timer on, a limit today, not unlocked nor paused for you, not opened from the album), an amber line under the time played says *The console is not counting play time right now*, with the likely causes:

- the clock was set back (it counts again later);
- the network clock was never set (*Play timer › Network clock*);
- a limit was just written (start a game for a minute, then check).

It goes as soon as the time left moves again. The Play timer says it too.

### Changed outside PlayGuard

Today's play time starting over on the same day (a clock change does that), the console clock moved by more than 5 minutes, limits that differ from the ones PlayGuard last saw (the phone app, another tool): an amber card above the ring until dismissed (Ⓐ) or the next day, and an entry in the change history. PlayGuard does not run in the background: it only sees what changed while it was open, or since it last was, when it reads the console again.

### Settings have moved

PlayGuard's settings are in seven sections, the same in every look: Play timer, Protection, Console, Connections, Backups, Preferences, Help and about. *Boréale* and *Native* have them in the sidebar, under *Today* and *Activity*; *Mosaic* in tiles; *Horizon* in the sheet of **＋**, each with a few words on what it holds.

After an update from a version that had them elsewhere, a screen says once where they went, after *What's new* and the choice of a look: only what moved since the version you had is listed, under the name of its section. A first install never shows it. The tab PlayGuard starts on, the tabs hidden from the sidebar and the shortcuts follow by themselves.

### At the limit

The console shows "Time's up", then suspends the game (no "continue") or only warns: *When the time is up* shows which and changes it, once a limit or a bedtime is set ([details](parental-controls.md#when-the-time-runs-out)).

### Extra time and no more play today

- **Extra time today**: +15 min, +30 min, +1 h by default.
- **No more play today**: limit 0 for today only, *now* or *in 5 minutes* when the time played is known (the limit then becomes the time played + 5 min, time to save). At the lock the console's "Time's up" comes up, and unsaved progress may be lost — the confirmation says so.
- **The next day** — at start-up, or at midnight if the app is open — PlayGuard puts the usual limit back:
  - after extra time, by itself, with no question and no PIN (it only lowers the limit, as turning parental controls back on does), unlocking for a moment if the timer is counting and locking again at once. It waits while it cannot write (read-only mode, a firmware it does not support, *Block all games* on) and, a week later on the same day, while the lower limit would stop the game in progress (then the next day). To keep more time on a day, change that day's limit;
  - after *No more play today*, it asks whether to keep 0 or put the limit back (through the PIN, as any change that raises a limit), or puts it back as any change (*Play timer › Extra time › Put the limit back by itself after "No more play today"*); "no limit" to put back is always asked.
- **Extra time on another day** (*Extra time › Another day…*, at the end of its list): tomorrow or one of the five days after, each listed with its limit, then the amount. That day's limit is raised now, for that date only, and put back by itself (it only lowers the limit) the next time PlayGuard is opened once the day is over — not on a console PlayGuard is not opened on, where the next same day keeps it too. One at a time: the list then offers to remove it (its limit back at once). A change of that day's limit meanwhile (the week, a profile…) wins: nothing is put back.
- **The console's “Time's up” screen**, with a bedtime set: after a change that gives time back, the console keeps that screen up. PlayGuard closes it by turning today's bedtime off for 5 seconds and setting it again, once parental controls are locked again (not within the bedtime's hours). The bedtime is noted on the SD card first, so it comes back even if PlayGuard is closed in between.

### The child screen

*Child view* on *Today*, to hand the console over:

- only the time left (while parental controls are unlocked, today's limit, on hold), when play ends (*Ends around 16:40*; when the bedtime alarm comes first, the ring counts down to it instead, *45 min until bedtime*, as it does in the last hour of a day without a limit), the bedtime and what happens when time is up;
- sized to be read from across the room, on the TV; its text keeps its size whatever the text size (only the title and the footer, as on every screen, follow it);
- in the last 5 minutes (of play or before the bedtime), the end turns amber and the ring pulses slowly; the bedtime turns amber in its last 30;
- Ⓐ and Ⓨ, the parent's keys, are said small at the top right, so the footer shows the child's alone;
- Ⓐ opens PlayGuard, the parent's screens, with the PIN; Ⓨ gives extra time from there, after the PIN (the amounts of *Extra time*, the child screen staying); Ⓑ quits PlayGuard, asking nothing;
- Ⓧ *Ask for more time*, the child's key: they pick one of the amounts of *Extra time* and the parent gets the request in Home Assistant, to grant or decline from anywhere. It needs *Time requests*, off by default, turned on first behind the parental PIN (*Home Assistant › Orders received*): until then the button says so and sends nothing. The screen says where the request stands (waiting, granted, declined, no answer). One request at a time, only on a day with a limit; it lapses after 30 minutes or at midnight, and a new one waits 5 minutes after a refusal or a lapse.
- while parental controls are still unlocked temporarily (*Unlock temporarily*), the screen opens by offering to turn them back on when PlayGuard closes (*Turn back on when I quit*) or to leave them unlocked: asked as the child screen comes up, not as the child leaves;
- with *Preferences › At start-up › Start on the child screen*, PlayGuard opens on it, in place of the lock screen of *To open PlayGuard* (its PIN is asked by Ⓐ and Ⓨ): the start-up checks and their screens (a new version, the firmware, the first steps) wait for the parent to come in.

In larger text, Today still fits on one screen: the line above the headline says only the day and its limit (*THURSDAY · 2 h*), the buttons and the cards are a little tighter. It refreshes every 5 s (Ⓧ refreshes now).

## Activity — who played what, and how long

*[Try it in the simulator ›](https://guard.boreale.dev/simulator/?tab=activity&utm_source=github&utm_medium=docs)*

Time per game **today**, in the **last 7 days** and **in all**, from the console's own activity log — for every account or **one user account** (the accounts as chips at the top, when the console has several). PlayGuard starts on the account shown last, or on the one set under *Account shown first* (every account, or one; at the bottom of the tab, with *All games*).

The console takes about half a second to give one game's total. PlayGuard keeps those totals on the SD card (`config/boreale/cache/playtime.txt`, shared with the other Boréale homebrews) and asks again only for the games played since, so the first read of a large library is the long one. This is for every account together: one account's times are always asked of the console.

### At the top

- The accounts as chips, the period and *Export*.
- Today, the last 7 days and all time as figures. Under the last 7 days, how they compare with the 7 before, per day: ▲ *20 min more a day than last week* in amber, ▼ less in teal, *same as last week* within 5 minutes.
- The four games most played as cards (Ⓐ opens one); over the last 7 days, the one played most more than the week before says by how much, from half an hour (▲ *2 h more than last week*).
- Nothing played over the period: a card says so, with *See all time* when there is something to see.

Then a line for each of what follows, on a screen of its own: *All games*, *Summary*, *Hours played, last 7 days*.

### Summary and hours played

- ***Summary*** opens on **a chart of the last seven days** (today on the right, a legend under it), with this week's limit for each day as a line and the time over it in amber, marked !. Under it, the figures over the chosen period, which can be changed there (today, the last 7 days, the **last 30 days** or all time), for the account shown: average per day, the most played game, the days played and the busiest one (last 7 days), the average session (all time).
- ***Hours played, last 7 days***: a square for each hour of each day, from the day the week starts on (*Preferences › Language and calendar*; Monday by default in most of Europe), the stronger the more was played (every game, the account shown); then the sessions (play with breaks under 5 minutes is one session, a game changed included) and their average length, the longest one and its day, the two busiest hours in a row, and the time played between 21:00 and 06:00.

### All games and a game's page

- **All games**, on a screen of their own: every game played over the period, most played first, as a **grid of covers** or a **list** (L3 switches, and the choice is kept), with the selected game's figures always on top: its icon and name, the period's play time, all time, launches and last play. Ⓧ picks the period (the Activity tab follows). On a computer, typing the first letters of a name goes to the game, here and in *Installed games*. A line under them opens *Console › Installed games*. **ZL** shows all, the games alone or the homebrew alone, each with its number; **ZR** orders them by most played, last played or name (a title with no name comes last). Both are said on the screen, with *Back to default* once one has changed; it always opens with everything, in the order set under *Preferences › At start-up*.
- Icons are read around the selected game (not in applet mode, to spare memory); a grey controller stands in until one arrives, and for a game without one.
- A large library shows its first 50 games, then *Show every game* (100 games at most in applet mode); the export always holds them all. PlayGuard reads 256 games at most (this week's first): beyond that, the Activity tab, All games and the export (not CSV) say that some are missing, and the all-time total leaves them out.
- **Ⓐ on a game:** last and first play, launches and age rating, today's, the last seven days' and the all-time figures, the seven days as bars. Then a line each: *Sessions*, *Month by month* and *By user account* (their lists, each on its own screen), *Name and picture*; a homebrew has *Played by* first. Deleted games keep their all-time figures, even one deleted before PlayGuard was installed as long as the console's play log still names it, and their name once PlayGuard has seen it (else *Deleted game* and its title ID). The console's own programs (the HOME menu, the Album, the eShop…) are never counted as games: should one of their title IDs show, it is called by its name rather than as an unknown game, and an applet a newer firmware adds and PlayGuard does not know yet reads *System applet* with its title ID.
- **Sessions** (Ⓐ on a game, then *Sessions*): when it was played, session by session. The number of sessions and their average length, the longest, the time by day of the week as bars, then the last 50, each with its day, its start and end times, its length and the account that played. In one account's figures, only its own sessions are there, and nobody else's name; a homebrew given to an account counts as its play. Pauses of less than 5 minutes stay in the session, unless another account takes over. It is read from the console's play log when the screen opens, a percentage saying how far it got: the console drops its oldest entries with time, so the screen says when the log starts, and imports and older days have no sessions.
- **Rename** (Ⓐ on a game, then *Name and picture › Rename*): a name of your own for a game or a homebrew, such as one deleted since that has none left. Activity, the installed games, the bell and the exports of what these screens show use it (the exports keep the title ID beside it). *Restore the original name*, which shows that name, takes it back in one press. The PIN is asked as for any change. Nothing is written to the console: the HOME menu, the forwarders, the change history, the day-by-day log and *Home Assistant* keep the original name. A homebrew keeps the name you chose when its forwarder is made again, and two homebrews given the same name show as one line.
- **Change the picture** (Ⓐ on a game, then *Name and picture › Change the picture*): a picture of your own in place of the icon of a game or a homebrew, such as one deleted since that has none left. Drop JPEG or PNG files (8 MB, 4096 pixels a side and 8 megapixels at most) in `config/boreale/playguard/icons` on the SD card, or take one of the album's screenshots; the files named after the game or its title ID come first. L and R move the square kept along a picture that is not square. Activity, the installed games and the checks use it. PlayGuard keeps a small copy (256 × 256), so a large picture slows no list and the file can be deleted; should the copy be missing or damaged, the original icon comes back by itself. *Restore the original icon* takes it back in one press. The PIN is asked as for any change. Nothing is written to the console: the HOME menu, the forwarders and *Home Assistant* keep the original icon. A homebrew keeps its picture when its forwarder is made again. Not offered in applet mode, which shows no icons.
- **Homebrews** (a forwarder on the HOME menu: PlayGuard's own, those it made, those another app made) count in the Activity as the games do, since the console's play timer counts their time: each under its homebrew's name, *PlayGuard* for its own, the name PlayGuard last saw for one deleted since, else *Homebrew* and its title ID. The link to Home Assistant publishes only the games by name; the homebrews' time goes there as one total. The console opens no user account in a forwarder, so this time is in *All accounts* but in nobody's own figures. On a console with several accounts, *Activity › Who plays the homebrews* (or *Played by* on the homebrew's own screen) gives each homebrew to the account that plays it: all of its time, past and to come, then counts in that account's Activity. Two forwarders of the same name (one made again, or made by another app) show as one line. This only changes what Activity shows: the limits, the weekly limit, the console's data and the day-by-day log stay as they are. Home Assistant follows it and shows the homebrew's time under that account too, today and this week. An account deleted from the console has no homebrew left. You can also set it when making a forwarder in *Protection › Protected homebrew* (*Who plays …?*, asked after its name) or in its sheet; a homebrew of a name already given is not asked about again. *Choose a user at launch* does it with no choice to make here: the console then records who played. Turning it on gives the homebrew back to nobody, so that no play counts twice.

### Accounts

- A game's time that no user account holds (some games never ask for one, or the account was deleted since) shows as *No account*, from a minute up.
- A user account PlayGuard never saw before is flagged in amber on the tab for 30 days (*New account since …*, a fresh account is a known way to start over) and recorded in the change history; the accounts there when PlayGuard first lists them are not flagged.

### The linked consoles

With [linked consoles](#linked-consoles), a chip **This console** appears beside the accounts. It offers *This console*, *All linked consoles*, one console, or one person (the accounts matched under *Who plays*). A console on its own sees none of this.

- The figures, the week's bars, *By console*, *Who played* and the games are those of the whole group, for the period chosen. Each figure says what part comes from each console; a game played on two consoles is one line.
- Nothing is counted twice: a console's day comes from that console alone, and time imported from a file is left out of the group's figures.
- A console that has been away is said in amber with the date of its last news: what it played up to then is counted. Days a console never sent are said missing, not counted as no play.
- Ⓐ on a console shows that console alone; again, all of them. Ⓐ on a game played on several consoles says how long on each.
- On a day read from the broker, games are not told apart by person: the totals are complete, and the screen says so.

How much of the other consoles' history is kept is chosen under [Linked consoles](#linked-consoles).

### Export

- **Export to the SD card** (*Export*) as CSV, JSON, XLSX (Excel) or PDF, one column per day, then the last 7 days, the last 30 days and all time.
- **The day-by-day log** (*Export › The day-by-day log*): every day PlayGuard has kept, one row per day, game and account, in the same four formats. PlayGuard adds the six complete days before today to its own history (on the SD card, one file per year and system) each time it reads the play data. It also reads the console's whole play log once, then once a week, and adds the older days its history lacks, for each account too: a day the app was not opened for is not lost, as long as the console still has it (it drops its oldest entries with time). CSV and JSON are the [`activity-daily` format](config.md#activity-daily-the-play-time-history-to-exchange), readable by a spreadsheet or another tool.
- **Import** (*Import*, left of *Export*): reads a day-by-day file, a JSON or a CSV in the [`activity-daily` format](config.md#activity-daily-the-play-time-history-to-exchange), from `sd:/config/boreale/playguard/import/` (a spreadsheet from another console, an earlier export, a script), or the other system's own history (*From the other system*, on a console with a sysMMC and an emuMMC). A preview says how many lines were read, the period and games they cover, how many are new, how many days already hold data and which lines are skipped and why; nothing is written until you confirm. The console's own readings always win over a file; between two imports the first stays. An import is one batch: *Imports made* lists them, and each is taken out in one step. Imported days feed the history file and its export; they never change a limit.
- **This year** and **Whole history** (in the period list, with *Last 30 days*): the same cards, summary and *All games* over the dated history PlayGuard keeps on the SD card (the console's complete days, read each time the app opens, and what you imported), today's play added. It goes back as far as the console's play log did when PlayGuard first read it. A game's own screen lists its last twelve months. *All time* stays the console's own total plus what imports added, with the part imported said apart (*including 3 h imported*): an import that covers days the console already counted in its total counts twice, so import what the console never saw. An import without an account shows under *All accounts* only. Neither period is exported or sent to Home Assistant.
- Opens at once on the last figures read (kept on the SD card between runs), refreshed in the background when over a minute old; Ⓧ reads them again now, with a spinner.
- Times are approximate if the console clock was changed.

## Play timer — the week is the editor

*[Try it in the simulator ›](https://guard.boreale.dev/simulator/?tab=play_timer&utm_source=github&utm_medium=docs)*

### Editing the week

Ⓐ on a day edits it:

| Button | In the edit |
|---|---|
| ↑/↓ | Change it by 15 min, by the hour once held |
| ←/→ | Move to the next day |
| Ⓛ | Copy it to Monday–Friday |
| Ⓡ | Copy it to the weekend |
| Ⓨ | No limit |
| Ⓧ | An exact time (*Enter a duration…*: ↑/↓ by 15 min, by the hour once held, Ⓛ/Ⓡ by 5 min, OK focused) |
| Ⓐ or Ⓑ | End the edit (Ⓐ says which day: *Done with Monday*; nothing is saved yet) |

- By touch, a day tapped is edited, then a tap on its top or bottom changes it by 15 min.
- The changes are saved together, with **+** or *Save*, as in the per-day editor (the confirmation lists the days changed, before → after); *Discard* puts them back. The changes stay while you go to another screen, the per-day editor included; quitting PlayGuard with some left asks whether to save them.
- Inside each day's bar, the time played on its last occurrence (today's included, every account). Past the limit, the bar is full and its top in coral, as much of it as the time over the limit is of the time played; a key under the week says so (*over the limit*), and the limit too is in coral. The days after today show last week's play, fainter (focused: *Last Friday: 2 h 10 played of 2 h*).
- A day changed and not saved yet has its limit in amber and its bar ringed in amber; under the week, the focused day's figures (*Thursday: 1 h 20 played of 2 h*).
- Above the week, in amber, a limit reached and what the console does then, or the console not counting play time.
- `0` minutes means *no play that day*; *Remove the play-time limit* turns the timer off.

### The rules, one line each

Each line says what is set and opens its own short screen; what has no effect now is not shown. With a sidebar (*Boréale*, *Native*) the week comes first, above the lines; the other looks have it in *Per-day limits*, and *Horizon* in its *Rules* too.

- **Per-day limits ›** the week, edited as above, with its quick fills: *Same limit every day*, *Monday to Friday…*, *Weekend…* (a quick list or an exact duration, *Enter a duration…*), and the **profiles**. Nothing is written before *Save*. While *Block all games* is on, the line says so and opens *Protection*, where it is turned off.
- **Weekly limit ›** a budget for the whole week ([below](#weekly-limit)). It and the eye-care pauses are carried out by the Boréale agent: when it is not installed, the line says *Install the agent* and opens *Connections › Components*; a limit or pauses set before are kept, and say *not applied* in amber.
- **Linked consoles ›** when this console is linked to others ([Linked consoles](#linked-consoles)): how many share these settings, today's limit, and what was played on another console. It opens *Connections › Linked consoles*.
- **Bedtime ›** the alarm, by day of the week, and when play is allowed again ([below](#bedtime-alarm)).
- **When the time is up**: suspend the software or only warn; shown once a limit or a bedtime is set. What each does is in its help. Choosing *Suspend the software* while the eye-care pauses are on says that they will stop working.
- **Eye-care pauses ›** ([below](#eye-care-pauses)): not shown while the timer suspends the software, unless they are on (in amber: they do nothing then).
- **Extra time ›** the amounts offered, and the usual limit put back.
- **Network clock ›** and whether it is accurate, as the limits count on it ([below](#network-clock)).
- **Advanced ›** the debug-class actions, and *Remove the limit* (History undoes it).

Every confirmation lists the days that change, before → after. While parental controls are temporarily unlocked, play time *may* not be counted: that is still open ([docs](parental-controls.md#still-open)).

### Eye-care pauses

*Play timer › Eye-care pauses* asks for a break after a stretch of play in a row (*Remind me after*: off, 30, 45, 60 or 90 min, or another duration from 5 min to 4 h), for a break that counts from a minimum length (*A pause lasts at least*: 5, 10 or 15 min, or another from 1 min to 1 h, always shorter than the stretch). A typical day: two hours in four blocks of 30 minutes, 5 minutes apart. In developer mode the lists add short values (2, 5 and 10 min for the stretch, 1 and 2 min for the pause) and *Other…* takes a stretch from 2 min, to try the pauses without waiting; the console holds its limits in whole minutes, so nothing under a minute.

- **How it works.** The console has one limit per day and nothing can be drawn over a game, so the reminder is the console's own *time's up* message: the Boréale agent sets the day's limit to the end of the current block, then back once a pause was taken or the game went on past it (another reminder comes one stretch later). A pause is the play time not moving for at least the pause's length, whatever the reason: the HOME menu, sleep or the console turned off. Time in sleep does not count as play, so a rest in sleep costs nothing. The day's real limit, when it comes first, is the limit as usual.
- **Needs *When the time is up › Warning only*,** or the console would stop the game at every reminder (the screen says so), and the *time's up* alarm on (*Play timer › Advanced*), or the console shows no message. The agent has to be installed (*Connections › Components*): PlayGuard does not run while the console is played.
- **The Nintendo Switch Parental Controls app sees the limit change** at each block: about one write per block, four for two hours in blocks of 30 minutes.
- **Where it is kept:** in `rules.json` of the system's folder (`breaks`, [formats](contributing/formats.md)), read again every time, so a change made from Home Assistant (*Pause interval*, *Pause length*) is the one shown. The first time, the file is started from the console's current week as the week the parent set.

### Profiles

- **Profiles** saved on the SD card: apply (a profile already in force just says so), edit, rename or delete one; save the current limits or make a new one.
- Any name, in any script (*École*, *周末*, *Выходные* …) — a name without Latin letters gets a file name of its own, and two names that would map to the same file are caught.
- **Scheduled profile** (*Profiles › Scheduled profile*): *With Home Assistant*. PlayGuard runs only while it is open, so it cannot switch a profile on the right day by itself: Home Assistant does, from a calendar or the school holidays, once *Connections › Home Assistant* links the console to it (an automation that sets its *Profile* select; [the Home Assistant guide](home-assistant.md)). A profile scheduled with an earlier version is still offered when its period begins, and the line still changes, removes or ends it.

### Bedtime alarm

- The alarm time (16:00 to 23:45, or *Off*) and when play is allowed again (05:00 to 09:00), the same every day, set with the stick: up and down a quarter of an hour, L and R an hour.
- Or, with *By day* (Ⓨ in the alarm's dialog too), Monday to Friday, the weekend or one day, the other days keeping theirs (each set of days listed with its time). When the days differ, the line gives each set of days, and the week on *Play timer* shows each day's alarm under its name.
- Its place in the play-timer settings, worked out from the companion app's settings, is verified on a console (22.0.0); PlayGuard still changes it only once the console reports what PlayGuard reads there, checks the console's answer after the change and puts the previous settings back if it differs.

### Extra time settings and Advanced

- **Extra time:** the amounts offered (+15/+30/+1 h, +10/+20/+30 min …) and putting the usual limit back without asking after *No more play today* (extra time always comes back without asking). Either is done the next time PlayGuard is opened, from the next day on: a console it is not opened on keeps the limit of that day.
- **Advanced ›**, a screen of its own: *Remove the limit*, last and apart, once a day has one; the switch for the debug-class actions and, while it is on, the "time's up" alarm on/off and pause / resume the countdown. The same switch lets a backup or the history put the alarm back. With *When the time is up › Warning only*, that alarm is all that says the time is up: it has no switch and stays on. PlayGuard turns it on when you choose *Warning only*, and by itself if it finds it off (it says so, and the history keeps it).

### Weekly limit

*Weekly limit ›*, a screen of its own, sets a budget of play time for the whole week on top of each day's limit: 1 h a day at most and 5 h in the week, for instance, with the days chosen freely. Neither limit is passed.

- The budget is *Off*, 3 h, 5 h, 7 h, 10 h or any duration; changing it asks for the PIN like any raise of a limit. The week begins on the day *Preferences › Language and calendar › The week starts on* gives when the budget is set; choosing another day there moves the budget's week too, after the PIN.
- The screen shows what was played this week (every account) against the budget, what is left, and the days the budget lowers (*Thursday: 40 min instead of 1 h*). When nothing is left, play stops until the week's first day.
- The console only keeps one limit per weekday, so the budget acts by lowering a day's limit: today's limit is the smaller of the day's own and what is left of the week, and the days to come are lowered ahead so that midnight is covered. The agent (the background module) does it, once a day and each time the budget changes; without it nothing holds the week to the budget: the screen says so, and offers to install it, to keep the budget for later or to turn it off, not to choose another.
- While a budget applies, the week on *Play timer* is the week you set, not the one the budget lowered; saving it also saves the week the budget holds for it (the limits are never above the budget). *Off* puts your week back at once. A week given any other way (*Same limit every day*, today's limit, a profile, a backup, an undo from the history, *Remove the limit*) becomes the week you set too, and the question says what the weekly limit leaves. The Nintendo Switch Parental Controls app sees the day's limit change.
- The settings live in `nand/<system>/rules.json` (`week_budget_min`, `week_first_day`), read by the agent; History lists the writes as *Weekly limit*.
- Home Assistant sets it with the *Weekly limit* number (minutes, 0 = none) and sees *Played this week* and *Left this week*. The order changes the budget only, whether PlayGuard is open or the agent takes it; the limits follow at the agent's next reading (within a minute). A daily limit, a week or a profile sent by Home Assistant becomes the week you set, as on the console, and the weekly limit still holds the days under it.

### Network clock

*Network clock ›*, a screen of its own — the clock the play timer relies on. A console that never reaches Nintendo's servers keeps this clock inaccurate, which skews the play timer.

- **Console and network clocks**, time zone, accuracy. When Atmosphère's DNS redirection (`atmosphere/hosts`) sends Nintendo's time server (`aauth-lp1.ndas.srv.nintendo.net`) elsewhere, the console can no longer set its network clock itself: this screen, the bell's entry and *Today*'s card say so and point to the measurement below.
- **Pick a public NTP server** (≈ 50 built in, by region, or your own).
- **Measure** against 3 servers (median; an amber warning when they disagree): a dialog shows the result — how far the network clock is ahead or behind, in large, the servers' time beside the network clock's, each server's answer — and sets the network clock from there. A measurement stays usable for 2 minutes, with a countdown under *Set the network clock* (not offered while the console does not follow the Internet's time, as it would refuse it). The confirmation says it: changing the clock starts today's play time over, so the whole limit is available again.
- **A network-clock check at start-up**, on by default (*Network clock › Check the network clock at start-up*): a to-do in the bell and a toast when it is a minute or more off, only an info in the bell from 5 s; it never sets the clock. *Network clock* shows that same reading on opening, with no need to measure again: under the network clock, how far it is from the time server it names (*4 s ahead compared with fr.pool.ntp.org*), amber from 5 s, and on the right that server's own time, ticking beside it (a dash until it is measured). The console clock follows the network clock while *Synchronize Clock via Internet* is on: they are then one card, *Console*. With it off, or when they differ, each has its own. *Not synced* is something else: the console's own word that its network clock was not set by Nintendo's server nor by PlayGuard, however close it is. *Play timer › Network clock* also says whether it is accurate.

#### No server answers

On a console without Internet, *Use the console clock* is offered in the result's dialog, *Set the network clock to the console clock* under the measurement (and on *Today*'s network clock card, after its measurement fails), behind the same confirmation.

- PlayGuard has nothing else to compare the console clock with: the confirmation shows its time and asks you to check it against a phone or a watch first, and a console clock before 2026 (never set) is refused.
- With *Synchronize Clock via Internet* off, the console clock stays where it is, and turning the setting on afterwards no longer makes it jump; with it on, the console clock already follows the network clock, so the confirmation says to turn it off and set the time by hand if it is wrong.
- It writes the clock only, not the parental controls, so it needs no unlock (the PIN of *Protect PlayGuard with the PIN* still applies); like any clock change, it starts today's play time over.
- Not tried on a console yet.

## Protection — age restrictions, the PIN, unlocking, homebrews

*[Try it in the simulator ›](https://guard.boreale.dev/simulator/?tab=protection&utm_source=github&utm_medium=docs)*

One line for each thing, its state at the end; each opens its own short screen, and what has no effect now is not shown.

- **Age restrictions ›** the level in force ([below](#age-restrictions)).
- **PIN ›** set or not; in amber when it needs you (none, one that is easy to guess, PlayGuard opening without it).
  - **On the PIN screen:** set or change it (system PIN screen), show it, protect PlayGuard with it, ask it again, pause parental controls while you are in PlayGuard. Without a PIN, only the way to set one.
  - **Show the PIN**: after a warning and the PIN itself, asked every time; recorded in the history, then a new PIN is offered.
- **Block all games**, a switch ([below](#block-all-games)).
- **Protected homebrew ›** the homebrew on the HOME menu, which of them ask for the PIN, and the homebrew menu's own lock ([below](#forwarders)). The line says *Menu locked* or *Menu open*; nothing without a PIN.
- **Parental Controls app ›** only while it is linked; in amber when its next sync would overwrite the limits.
- **Unlock temporarily:** lifts every restriction until you turn them back on, or until the console restarts. Not shown without a PIN, nor while unlocked.
- **Advanced ›** *Turn parental controls back on after a change* (whether PlayGuard turns parental controls back on by itself right after a change that needed the unlock, on by default; off, the line says *Stays unlocked after a change* in amber) and, last and apart, [*Delete parental controls from this console*](#delete-parental-controls-from-this-console).

### Age restrictions

*Protection › Age restrictions*, a screen of its own: what the games may be and do, whatever the time.

- **The restriction level:** Young child, Child, Teen and Custom side by side as tiles, each with what it restricts (a coral padlock for restricted, a green check otherwise, and the installed games it blocks; Ⓐ sets it; on *Custom* in force, Ⓐ opens its settings); *None* under them. The level in force says *✓ Current*; the teal ring is only where the focus is. What a level restricts (age limit, posting, communication) is said again before it is set; *None* asks in coral, as it lifts every restriction.
- **Custom settings ›** age rating, social-media posting, communication with others, on a short screen of their own; the line is there while *Custom* is the level in force (a preset's are in its tile, and only change with the level). *Custom* comes back with the settings it had: they are listed before it is set, then their screen opens.
- **Rating organisation** (PEGI, ESRB, USK, CERO …): the list says the countries each one rates for (PEGI: most of Europe, ESRB: the United States, Canada and Latin America, USK: Germany, PEGI BBFC: the United Kingdom…).
- **Installed games it blocks:** how many of the installed games the level in force blocks by their age rating (*3 of 15*), Ⓐ listing them with their rating (*PEGI 16*); each level's tile says it too (*Games blocked · 3*).
  - The ratings are each game's own (its control data, read by the check of the installed games at start-up or from *Console › Installed games*), by the organisation the console uses.
  - A game that organisation does not rate is not counted, nor the exceptions set in the companion app.
  - A game's screen in Activity shows its rating, and *blocked at the current level* when it is.
- **VR mode.** The games allowed to communicate are in the diagnostic report, raw, until their list is understood.

### Block all games

*Protection › Block all games*: one switch that sets every day's limit to 0, so a PIN is needed to start a game — a light block without age ratings or communication limits.

- It blocks starting games, not the HOME menu, and needs a PIN: without one, or before firmware 21.0.0, it is not shown.
- The previous limits come back when it is turned off.
- While it is on, *extra time* and *no more play today* are refused, and limits set another way (a profile, a backup, the history…) replace it.

### Protect PlayGuard with the PIN

The PIN in PlayGuard itself:

| Setting | Effect |
|---|---|
| *Never* | No PIN in PlayGuard (the bell flags it while the console has one) |
| *Before a change* | Anyone can look, only the parent changes something |
| *To open PlayGuard* (default on a new installation) | A lock screen at start |

- Once entered, the PIN holds until PlayGuard closes; *Ask for the PIN again after 5 minutes* (on by default) asks again after them, and brings *To open PlayGuard*'s lock screen back when PlayGuard returns after 5 min or more out of focus.
- Checked in the service layer, so no change skips it, those kept on the SD card included (the weekly limit, the eye-care pauses, the profiles and the scheduled one), and asked before anything is saved, so closing PlayGuard on the PIN screen changes nothing; locking again never asks. *Show the PIN* asks for it every time, in every mode and even right after it was entered, and a missing or damaged `config.json` counts as *To open PlayGuard*.
- The console shows the app's last image, blurred, above its PIN screen: PlayGuard draws a plain one for it, in the colours of its theme, with why the PIN is asked (*To open PlayGuard*, *To change a setting*, *To show the PIN*), so the screen being protected is not what is seen behind.
#### The PIN pauses parental controls while you are in PlayGuard

- Only with *Protection › PIN › Pause parental controls while I'm in PlayGuard* on (the default; off, entering the PIN leaves parental controls as they are, and the time spent in PlayGuard counts as play time). Turning it on asks for the PIN.
- Once the PIN is entered (the lock screen of *To open PlayGuard*, the first change with *Before a change*, the child screen's way back…), PlayGuard unlocks parental controls temporarily, so the time spent in it does not take from the child's play time; *Opened from a game* leaves Today.
- The header's pill says *Parental controls paused*, in teal; a tap says what that is, with *Turn back on now* (then not paused again until the PIN is entered again). Today shows the day as it is for the child, and the Security tile says *Parental controls paused* with no warning.
- They come back on by themselves as soon as PlayGuard is left (HOME menu, sleep) or closed, from the HOME menu too (the exit waits for it), and while the child screen or the lock screen is up. Back in PlayGuard with the PIN still holding, they pause again.
- Not from the album (the time does not count there, and a game may be left open behind), not in read-only mode, and never over an unlock made with *Unlock temporarily*, which stays as it is.
- Recorded as any unlock: should PlayGuard stop without locking, its next start locks again, and a restart of the console does it by itself. It relies on the time not counting while unlocked, inferred but not measured yet ([below](#what-counts-as-play-time)).
- **Locking the homebrew menu** is done in *Protection › Protected homebrew › Homebrew menu*, after its checks (see [Forwarders](#forwarders)); offered once a PIN is set, as the lock asks for it.
- **Quitting** while parental controls are still unlocked asks whether to lock them again (*Turn back on and quit* also closes the game PlayGuard was opened over, back to the HOME menu rather than hbmenu); closed from the HOME menu instead, PlayGuard locks them again the next time it starts, and a restart of the console locks them by itself. PlayGuard's own pause asks nothing: it ends as PlayGuard closes.

### Companion app

- On its own screen (*Protection › Parental Controls app*): whether the Nintendo Switch Parental Controls app is linked, its last sync, and **unlink** (otherwise its next sync overwrites the limits set here: while it is linked, every change PlayGuard asks to confirm says so).
- When Atmosphère's DNS redirection (`atmosphere/hosts`) sends Nintendo's parental-control server elsewhere, the app cannot synchronize: PlayGuard then says *sync blocked (DNS)* here and mentions the app nowhere else (no note in the dialogs, no bell entry, no first-steps step, no pill on *Today*, no help to decode, and unlinking asks without saying what the app would overwrite).
- While it is linked and can sync, *Before unlinking: help decode…* opens the block comparison (see [CONTRIBUTING.md](../CONTRIBUTING.md#no-code-needed)).

### Delete parental controls from this console

*Protection › Advanced*. It deletes the console's own parental controls: the PIN, every restriction and the play-time limit. Anyone can then play anything, at any time, without a code, and protected homebrew opens freely; games and saves stay. Two confirmations, irreversible; a backup of the settings (never the PIN) is saved first.

It is **not** unlinking Nintendo's Parental Controls app (*Protection › Parental Controls app*). While the app is linked and can synchronize, the confirmation says so: its next synchronization can set limits again.

The line is greyed, *Nothing to delete*, when the console has no PIN, no restriction level and no play-time limit. When one of them cannot be read and none of the others is set, it says *State not read* and stays usable.

### Forwarders

*Protection › Protected homebrew*: a homebrew on the HOME menu, with its icon and its name, started from there like a game (an NRO forwarder, as sphaira makes them), and what asks for the PIN.

- **The list by group:** PlayGuard's own, the others it made (protected or not, in one card), those another app made, those no longer on the HOME menu. A word at each line's end: *PIN*, *PIN, with its own rules* (hours, or the day's limit), *Without a PIN*, or what is to be looked at, in amber (paused, its `.nro` gone, to make again). A protected one has a padlock on its icon (a check for a menu seen working through its gate), one made here without the PIN an open padlock in amber.
- **Two lines below, a screen each:** *Homebrew menu ›* (locked or open, in amber when it is locked and something is wrong) and *Rules ›*, once a homebrew asks for the PIN. Without a PIN on the console, *Set a PIN* comes first.
- **The homebrew menu's screen** starts with a card: locked or open, its ways back (PlayGuard's forwarder, the protected menus, those never started from the HOME menu yet), what still opens it without the PIN, and whether the recovery sysmodule is installed. Ⓐ on it lists what to do about it, each a press away (the next step to a lock, protecting or deleting a forwarder that opens it without the PIN, *Install them all again*). Below: *Lock the homebrew menu*, *Protect every forwarder with the PIN* while one made here starts without it, *Check the homebrew menu* and the *Rescue sheet*.
- **Ⓨ** opens this part of the guide (a QR code). After deleting or forgetting a forwarder, or changing its hours without the PIN, *Ask for the PIN* or *Closed once today's play time is used up*, **ZR** puts it back for a few seconds (installed again with the same program ID, or the setting as it was).
- **PlayGuard** in one press, while it is not on the HOME menu: its own icon and name, the forwarder starting the `.nro` PlayGuard was opened from.
- **Another homebrew**: any `.nro` of the SD card's `/switch` folder (and one folder down), listed A to Z with its publisher, its version and its folder, those already on the HOME menu marked, its name asked first (the `.nro`'s own, to keep or change), then confirmed with what the HOME menu will show: its icon, its name and its publisher. Its icon is the `.nro`'s, made the 256 × 256 JPEG the HOME menu draws when it is another size or a PNG (a controller in its place when the `.nro` has none), as sphaira does. A path with a space is handed to the homebrew quoted. A **32-bit** `.nro` (one starting with an A32 branch, rare: the forwarder's loader starts 64-bit programs only) is refused at once, with its reason, before PlayGuard asks anything: its forwarder would sit on the HOME menu and never open. That includes the three 32-bit layouts of the Xenosphere homebrews (a `XEN0` record in the `.nro`'s MOD0: Vita32, Ctr32, Big32), which need a 32-bit loader PlayGuard's forwarder does not have. The fourth one, **Low39** (a 64-bit program in a 39-bit address space), is accepted, and its forwarder is made for it: a 39-bit address space and four cores. A homebrew set for three cores starts directly from a four-core forwarder, and the other way round: the loader starts the `.nro` in its own process and relaunches nothing.
- **The forwarders on the HOME menu**, each with its icon: those PlayGuard made (Ⓐ: details, rename, change the publisher, change the version, use the `.nro`'s own name, publisher and version again, install again, delete) and those another app made (details, delete). Ⓐ opens a sheet in sections (*This forwarder*, *At launch*, *Protection*, *Install and delete*) under its icon and its state, each line with its icon and what is set now (its hours; a switch for *Ask for the PIN*, *Closed once today's play time is used up* and each launch option), *Delete* in red; B or a touch outside it closes it. *Details* lists its rules the same way, then its publisher, version, `.nro` and program ID; Ⓐ on a rule (or the publisher) changes it, as in the sheet. One whose `.nro` is gone says so; one deleted in System Settings stays listed until it is installed again or forgotten. Installing again keeps its program ID, so the HOME menu's entry is replaced, not doubled; a forwarder another tool made for the same `.nro` is replaced too. *Change the version* sets the version the HOME menu shows for it (printable characters, 15 at most; emptied, the `.nro`'s own again), and *Use the `.nro`'s own name, publisher and version* gives back what the `.nro` says of itself after a rename; both keep the program ID, the icon, the protection and its rules, and each is traced in the journal.
- **Save as an NSP file** (Ⓐ › *Save as an NSP file*, for one PlayGuard made): the forwarder as it is now (its icon, name, publisher, protection and rules) written as an `.nsp` in `config/boreale/playguard/nsp/`, named after it and its program ID, to keep it or open it in another tool. Nothing is installed or remembered; an NSP installed elsewhere starts only with the same signature patches. Written whole, then renamed, so a file cut by a power loss is never left under its name.
- **Protected with the PIN** (Ⓐ › *Protect with the PIN*, for one PlayGuard made other than its own): started from the HOME menu, the forwarder first opens a small gate (`config/boreale/playguard/gate.nro`, a few hundred kilobytes that PlayGuard writes from its own files), which shows the console's PIN screen at once, then the homebrew once the PIN is right; B there goes back to the HOME menu. Around the PIN screen, the gate's own: the homebrew's icon and name, *Protected by PlayGuard*, and how it went (starting, in its free hours, PIN not entered), laid out as PlayGuard's loading screen, in its language and theme (*Preferences*) (`make gate-preview` draws it on a computer). It keeps its program ID and its icon, and the change history has it. Its row says *PIN*, or *PIN, with its own rules* once it has some; *Details* (Ⓐ) lists them. It needs a PIN on the console. *No longer ask for the PIN* asks for it first, whatever *Protect PlayGuard with the PIN* says, and so do deleting it and making it again without the PIN (*Add a forwarder* for the same `.nro`). It guards the HOME menu's icon only: the `.nro` still starts from the homebrew menu, unless that is locked (below). A forwarder protected by an earlier PlayGuard starts PlayGuard itself as its gate, which still works; *Install them all again* moves it to the small gate.
  - **Hours without the PIN** (Ⓐ on a protected one): every day, Monday to Friday or the weekend, from one hour to another (past midnight too), or *Monday to Friday, and the weekend apart* (a span for each); *Details* says when. Setting them asks for the PIN. They follow the console clock, which System Settings can change: once it is more than 5 minutes away from the network clock, the gate asks for the PIN in them all the same (*No free hours: the console clock differs from the network clock*), and so it does when the network clock cannot be read to check it (*No free hours: the network clock cannot be read.*); *Play timer › Network clock* sets both right, on a console without Internet too.
  - **Hours it never opens** (Ⓐ on a protected one), set the same way: then the gate says *Not at this time* and the hours, and goes back to the HOME menu, even with a PIN entered (bedtime for homebrew). They come before the hours without the PIN. With the console clock more than 5 minutes away from the network clock, it stays closed when either clock is in them, and a pause after refusals counts by the network clock and by the console's steady clock (which no setting moves), so moving the time does not get round them.
  - **Closed once today's play time is used up** (Ⓐ on a protected one): when the console's play timer has no time left today, the gate says *Today's play time is used up* and goes back to the HOME menu, PIN or not. Off unless set.
  - **The rules are in the forwarder, not on the SD card:** the hours, the day's limit and the pause after refusals go into the forwarder's own data (on the console's storage), so a computer cannot add free hours by editing a file; changing one makes the forwarder again, in a few seconds. The forwarder also keeps the gate's SHA-256 (`config/boreale/playguard/gate-<hash>.nro`): a gate changed on the SD card is not started (error 2347-0100, [troubleshooting](troubleshooting.md#a-protected-forwarder-shows-error-2347-0100)). One protected by an earlier PlayGuard reads its rules from the card: its hours without the PIN are not honoured then, and the bell offers *Make again*.
  - **A pause after refused PINs** (*Rules › Pause after refused PINs*): five refusals in a row (B on the PIN screen) and the forwarder does not ask again for 15 minutes, the gate saying until when; 3, 5 or 10 tries and 15 minutes or an hour, or never. The bell says which forwarder is paused, its row too (until when); *Lift the pause* (Ⓐ on it, the PIN asked) makes it ask again at once. Each pause and each lifted one is in the change history.
  - **Every try is in the change history**: opened with the PIN, opened in its hours, or refused (B on the PIN screen), at the time it happened; the tries of one kind on one day for one forwarder make one entry, with their times. The gate notes them on the SD card; PlayGuard reads them at its next start. *Backups › Show › Homebrew and forwarders* lists only these, the forwarders and the lock.
  - **Tries this week** (in *Backups › Change history* and under *Rules*): for the last seven days, each forwarder's openings, its refusals and on which days, and the times it did not open; kept four weeks. When this week's refusals are more than twice the week before's (five at least), the bell says so.
  - **The gate's screen says more:** its hours without the PIN while it asks, and the day's refusals so far (in amber) while it asks and once refused, under *Ask a parent to enter the PIN*. After *Protected by PlayGuard*, an icon for each rule it carries: an open padlock (hours without the PIN), a square (hours it never opens), a timer (today's play time). Once refused, Ⓐ tries again and Ⓑ goes back to the HOME menu (so does waiting 15 seconds), until the pause after refusals starts. It also says until when it opens without the PIN, when a pause ends (*in 12 min*), today's play time left (with *Closed once today's play time is used up*), and the error code when the PIN screen cannot open. The icon's frame takes the colour of how it went. Should the gate ever stop on its way to the homebrew, it ends after 10 seconds, back to the HOME menu, rather than leave the console on its screen.
  - **The opening screen** (*Rules › Opening screen*): started from the HOME menu, the gate first opens the homebrew the way PlayGuard opens itself: centred on the night blue with Cadran's dial on the right, the homebrew's icon over a soft teal glow, its name, *Protected by PlayGuard*, a bar filling and PlayGuard's mark with its ring turning at the bottom. Then the console's PIN screen, and the homebrew at once once the PIN is right (in its free hours, straight after the bar). It lasts 0.8 seconds, as the intro, unless set to 2, 3 or 5 seconds, or *Off* (the PIN screen at once); Ⓐ or Ⓑ skip the rest, and trying again after a refusal does not show it again. It is read from the SD card at each start (`config/boreale/playguard/gate_wait.txt`), so changing it does not make the forwarders again.
- **Its icon from PlayGuard's library or the album** (Ⓐ › *Change the icon*): first the `.nro`'s own and PlayGuard's 35 icons, one per kind of homebrew (emulators, games, saves, files, installers, overlays, cheats, mods, streaming, video, music…, in PlayGuard's colours, each on a small drawn landscape of the Horizon series), the one its name suggests first (*Saves* for JKSV, *Emulators* for RetroArch); then the album's newest 30 screenshots as a grid of the icons they would make, the one in use checked, X going from one part to the other; beside it, the icon the HOME menu shows now and the one it will show, the game the screenshot was taken in and when (*Today*, *Yesterday*, to the second when two were taken the same minute). L and R move the icon's square along the screenshot (five places, from its left edge to its right one), Y takes the `.nro`'s own back, A the one in focus: it becomes the HOME menu's 256 × 256 JPEG. Installing again keeps it, its square too. A forwarder protected with the PIN carries PlayGuard's shield with a keyhole in the corner of its icon, whichever it is, so the HOME menu shows which ones PlayGuard guards; the preview shows it too. The badge is a hill rising in the corner (the default) or a thin frame in the aurora's colours around the icon: *Rules › Badge on protected icons*.
- **The name on the icon** (Ⓐ › *Name on the icon*, for one PlayGuard made other than its own): the forwarder's name written under the picture, as on PlayGuard's own icon, smaller when it is long and cut with “…” when it still does not fit, beside the badge of a protected one.
- **Forwarders to make again:** after an update that draws the icons, the badge or the loader anew, or once the other badge is chosen, the bell and the homebrew menu's screen offer *Make again*. It first shows each one's icon as it is and as it will be. Each keeps its name, its program ID and its PIN rules; a picture you chose stays, and one that can no longer be read is said so.
- **Its icon from a game's cover** (Ⓐ › *Change the icon*, the part *Game covers (Atlas)*, after PlayGuard's icons): the covers [Atlas](https://atlas.boreale.dev/?utm_source=github&utm_medium=docs) knows of the games played on this console, the most played first (40 at most, one a game). Nothing is asked before *Show the covers*, which first says what is sent: PlayGuard reads the whole list of covers from jsDelivr (kept a week), without naming a game; then it asks [wsrv.nl](https://wsrv.nl/), an image service, for those covers. wsrv.nl sees the console's IP address and the covers asked for, so which games they are; no account, play time or console ID. Each cover is downloaded once and kept on the SD card (`config/boreale/playguard/cache/atlas_covers`, 32 MB at most, the oldest go first): those already there show at once the next times. The one chosen is copied to `config/boreale/playguard/icons/atlas`, so installing again keeps it even with the cache cleared. A homebrew has no cover of its own in Atlas. The covers are only offered here: Activity, the installed games and their checks keep the original icons. Data from [IGDB.com](https://www.igdb.com/).
- **Its icon from a picture on the SD card** (Ⓐ › *Change the icon*, the last part, *SD card pictures*): drop JPEG or PNG files in `config/boreale/playguard/icons` on the SD card (from a PC, or by FTP); they come as a grid after the album, by name. A picture becomes the icon with its square cut from the middle (L and R move it along one that is not square), scaled to 256 × 256 and written as the HOME menu's JPEG; the preview shows the result before A keeps it, Y gives the `.nro`'s own back. Up to 40 pictures of 8 MB and 4096 pixels a side at most are read; any other file (WebP, GIF, a document) is left out and counted under the grid, and a picture that cannot be read says so. The folder is made when the sheet opens, and the sheet says where to drop the files while it is empty.
- **Icons and languages:** an icon of another size, a PNG, or a JPEG with EXIF data or progressive coding (the HOME menu shows those as a “?”) is made a plain 256 × 256 JPEG. The forwarder's control data lists American English alone, the language of its one icon: so the icon shows on a console set to any language.
- **At launch** (Ⓐ on a forwarder, as sphaira's forwarder options): *Choose a user at launch* (off by default) asks which user plays when it starts, as a game does, so its play time is that user's in *Activity* (a parent's own profile keeps the child's statistics as they are); the console's own play-time limit still counts it, whoever plays, as it counts every game. *Screenshots* and *Video capture* (on by default) let the Capture button take them. Each switch asks for the PIN and makes the forwarder again (the same program ID), and is in the change history; *Details* lists them.
- **Protect every forwarder with the PIN** and **Install them all again** (a new `.nro`'s icon and version, the gate as this PlayGuard carries it, one deleted from the HOME menu put back): in one press each.
- **Lock the homebrew menu** (*Homebrew menu ›*): neither the album nor a game started while R is held opens the homebrew menu any more, so a homebrew starts only from its forwarder, which can ask for the PIN.
  - **Step by step:** until it can be locked, Ⓐ lists the steps, numbered, the next one in amber and a press away (*Next step*): a PIN, the signature patches, PlayGuard's forwarder, a homebrew menu protected with the PIN (sphaira found in `/switch`, else hbmenu, made protected in one go), started once from the HOME menu; the list comes back after each step that makes a forwarder.
  - It takes two ways back to PlayGuard from the HOME menu: its own forwarder, and a forwarder of a homebrew menu (sphaira or hbmenu, by the `.nro`'s name) protected with the PIN, which keeps every homebrew, a homebrew store included, a PIN away. And a PIN on the console, and the signature patches forwarders need. Until then, Ⓐ says what is missing.
  - The menu's way back counts once it has been seen working: started once from the HOME menu, the PIN entered at its gate (the gate's log says so, read when PlayGuard opens or locks). A menu protected and never started that way is listed as such.
  - Locking shows the checks as a list (a teal check for what is ready, an amber or coral triangle for what is not), and asks for Ⓐ held 2 seconds on *Lock* (or a finger held on it), a bar filling meanwhile; let go sooner, nothing changes. Then comes the **rescue sheet** (also written to `config/boreale/playguard/rescue.html`, a page to open and print on a computer, in the UI's language, with the QR code): how to undo it from a computer, or with the recovery sysmodule when it is installed, and a QR code to the help ([below](troubleshooting.md#homebrew-menu-locked)); *Check the homebrew menu* has it too.
  - On emuMMC (or a sysMMC with an emuMMC set up), it warns that the lock is on the SD card, so both systems read it, while the forwarders are each system's: the other system has none of these ways back.
  - While it is locked, deleting PlayGuard's own forwarder, or the last protected menu (or taking its PIN away), is refused: unlock first. Deleting one of several protected menus asks first, in coral, naming those that remain.
  - Before locking, it offers to protect the forwarders PlayGuard made that are not protected yet, in one go, and says which would still start homebrew without the PIN (a menu not protected, or one another app made), which write to the SD card (a file manager, an installer such as Cyberfoil or Goldleaf, an FTP server: they could change the lock's file), and when uLaunch is installed (it starts homebrew its own way, which the lock does not reach).
  - The PIN refused three times or more on one day at a forwarder's gate is told in the bell (which forwarder, the day, how many times).
  - When writing a file fails, the error says why when it can tell: the SD card full, or nothing written to it at all (its lock switch, or the archive bit hekate's *Tools* fixes). A remote link file the SD card refuses, or the version of a module just installed, is said too, and logged with its reason.
  - *Check the homebrew menu* shows what Atmosphère will read (whether the album and a game started with R open the homebrew menu), the ways back, the signature patches, the Atmosphère version it was locked on and the recovery sysmodule; the diagnostic report has the same. Not locked, it says so first and offers *Lock*, the steps still to do (the rescue sheet stays); an outdated recovery sysmodule, the PlayGuard it came with and how to replace it (*Update the module* when this build carries it). On emuMMC, or on sysMMC with an emuMMC set up, it says that the other system reads the lock too, without the forwarders installed here.
  - It is a few lines at the end of `atmosphere/config/override_config.ini`, between two of PlayGuard's comments; the rest of the file is left as it is, and kept as it was in `config/boreale/playguard/override_config.ini.backup`. Atmosphère reads the file at every start of a program: no restart. Unlocking takes the lines away, and writes back Atmosphère's own values for the keys the rest of the file does not set (Atmosphère keeps what it read until the console restarts).
  - Locking and unlocking ask for the PIN whatever *Protect PlayGuard with the PIN* says, and are in the change history. While it is locked, PlayGuard checks at every start that both ways back are still there; the bell says when one is gone. A lock taken away from the file outside PlayGuard (a computer, a homebrew) is told in the bell and the change history; PlayGuard never puts it back by itself, deleting the file being the way back from a computer. Deleting a forwarder (System Settings › Data Management, where no PIN is asked) never lifts the lock: it only takes a way back away.
  - From a computer: delete `atmosphere/config/override_config.ini` (or put the backup back), then restart the console.
  - With the recovery sysmodule installed (optional, [sysmodule/README.md](../sysmodule/README.md)), a `RESCUE` request lifts it at boot too, and so does an update of Atmosphère since it was locked (its signature patches may lag, and no forwarder starts without them): the next start of PlayGuard tells it, and offers to lock it again.
- **A forwarder deleted outside PlayGuard** (in System Settings): told once in the change history, and in the bell while it lasts, with *Install again* or *Forget* in its row.
- **Signature patches:** the console starts a forwarder only with fs and loader signature patches (sys-patch, or sigpatch files), every pattern sys-patch has for this firmware applied. When they are missing, or sys-patch left one out (an older sys-patch on a newer firmware), the screen says so above the list, naming what is not patched, and adding, making PlayGuard's own or installing them all again first says the forwarder would not start yet: add it anyway (it starts once the patches are in place), or cancel. Locking the homebrew menu waits for them too (*Console › Information › Game patches* has the details). sigpatch files left beside sys-patch are warned of, and *Console › Information › Game patches* sets them aside (moved, never deleted). Each forwarder keeps the loader it was built with, and a protected one the badge it carries: those made by an older PlayGuard with another loader or badge are offered to be made again (the bell, *Protection › Protected homebrew*). The `.nro` stays where it is; deleting a forwarder never touches it.
- **Play time:** started from its icon, a homebrew runs as a game: the play timer counts it and suspends it like any game once the time is up, and Activity lists it. PlayGuard stays at hand from the homebrew menu.
- **In the settings backups** (*Backups*): what PlayGuard made and whether the homebrew menu was locked. Restoring a backup offers, after the rest, to put back the forwarders no longer on the HOME menu (protected as they were, their hours and icon); a lock is only said, to be done again from here.
- Every change asks for the PIN when *Protect PlayGuard with the PIN* does, is refused in read-only mode, and is in the change history. What PlayGuard made is kept per system (sysMMC / emuMMC), in `forwarders.json`.

## Console — the installed games, what the console runs

*[Try it in the simulator ›](https://guard.boreale.dev/simulator/?tab=console&utm_source=github&utm_medium=docs)*

Three lines, each saying its state at the end, in amber when something needs a look:

- **System versions**: the firmware, or what has a newer release out. A screen of its own: the firmware, Atmosphère, hekate when it is on the SD card and sys-patch when it is installed; Ⓐ opens the release notes of each.
- **Installed games**: how many games the last check looked at (*208 games, all OK*), or what needs a look, with the count.
- **Information**: the storage, or what needs a look. A screen of its own: compatibility, storage, serial number and game patches.

### Installed games

A line at the end of the screen opens *All games* (every game played, all accounts, all time).

*Installed games* finds the games the HOME menu cannot start or draw — an icon that keeps loading, a "!", a dotted frame — with what is wrong and what to do, under the game's icon, and how many installed games have a problem.

**Games another tool put on the HOME menu** (Switch 2). PlayGuard recognises a game installed by SeedSwap or KaiHEN Game Installer (from the sheet the tool writes on the SD card, only while the installed version is the one it wrote), and the homebrew shortcuts these two and Home Tiles add. The game's page in *Activity*, and its details here, say *Installed with …*; its name and icon come from the tool's sheet when the console gives none. Such a game is not listed when nothing is wrong: the one key PlayGuard may not be able to read, in the file the tool rewrote, is expected. PlayGuard neither removes it nor checks its data: removed here, the tool's files would stay behind, and the check would likely call its copy corrupt. Remove it from the tool's own app.

A game whose state is only unknown stays in this list, but is no longer counted among the games that cannot start (notification and *Console* row).

**A game on a game card** whose card the console does not see is not a problem: it is not listed, and a line above the list says to insert the card (if it is already in the console, take it out and put it back). When the card is in and the console still refuses the game, or an update or add-on of it on the SD card or in the console's memory is damaged, it is listed like any other, but PlayGuard never offers to remove the whole game: at most its update or an add-on.

**What it finds:** name and icon unreadable, the game itself missing behind its update, nothing installed any more, files missing, corrupt data the console found, a newer firmware needed by the game or only by its update, keys too new for the firmware, a missing license (ticket), the console asking for an update that was removed, the SD card unreadable, a launch the console refuses. When the console refuses one of PlayGuard's own questions about a game, the game is shown as *Check incomplete* (a warning, with a check again as the only offer): a failed call is never taken for something missing, and never leads to a removal.

**The list has a section per way out**, each with its count and what to do, the games with the same problem together (two games with the same name are told apart by their version or title ID):

| Section | What it holds |
|---|---|
| **Fix here** | What PlayGuard repairs |
| **To check** | Data the console suspects: the check says whether to install the game again |
| **Reinstall** | Files gone or unusable, or data found corrupt: remove, then install again |
| **Firmware or SD card** | The game is fine, the console is not |

- **Checking data:** what the data check found is kept with the game until another version is installed: corrupt, it moves to *Reinstall* as *Corrupt (checked)*, with the date and the console's code; intact, it leaves the list. *Check these games* checks the whole of *To check* one game after the other in one dialog, their covers above it (*game 2 of 5*), then says how many are corrupt, intact or could not be checked, with removing the corrupt ones at hand.
- **Several games at once:** Ⓨ picks games (a check mark in front); from the first one picked, a line above the sections says how many, and A on it picks a whole section too, then one action for all of them: check their data, or remove them (their list saved first, one question, one PIN).
- **Removing several:** the covers float away as each game goes (a coral "!" on one that stays), the bar a segment a game (up to 20); at the end, how many were removed and what that freed, and the dialog closes by itself. Some left: their covers ringed in coral, and *Try again* for them.
- **Under *Reinstall*,** their list can be saved (JSON and text, in the exports folder: name, title ID, version, problem), and all of them removed at once after one question and one PIN: the list is saved first, then the games are removed so an installer no longer counts them as installed.
- **The actions:** when one action is the fix, it is the dialog's first button; the others follow: accept the installed version again (when the console asks for a removed update), remove only the update or an add-on, check the data for corruption (the console's own check, with its progress and Cancel), or remove the game.
- Versions are shown as the game shows them (*version 1.4.0*, *update #4*); after a repair, a toast says whether the game works again. Save data always stays; every change is in the change history.
- **When it checks:** the last check shows at once; then only the games whose entry changed are checked again (every game once a day, after a firmware update, or with Ⓧ *Check again*), each shown as soon as it is checked. Ⓧ *Check again* opens a dialog: the games' covers leafed through, a bar and the count; *Cancel* stops after the game under way, what was checked stays. With no game listed yet, the covers go by in the card while it checks.
- **All fine:** a card says how many games look fine and when they were checked, with one *Check again* (the footer does not repeat it) and, under it, *All games* (what the Activity tab lists). How long the check took goes to the diagnostic report, not to the screen.
- Several broken games at once points to the SD card or to a game installed from the other storage (sysMMC / emuMMC).
- L3 shows the games as a **list** or as **covers** (icon, name and problem; the choice is kept), as *All games* does.

### System versions and information

- **Firmware, Atmosphère, hekate** (when its `bootloader/update.bin` is on the SD card) **and sys-patch** (when it is installed; its version from its `config/sys-patch/log.ini`), each a line of *System versions* with the installed version, which turns amber when the last update check found a newer release (kept on the SD card in `cache/sys_latest.json`, so the line shows it at once when PlayGuard opens, before any new check), named after it (*23.0.1 · 23.1.0 available*, with how many versions behind when more than one); when the newest firmware needs a newer Atmosphère or hekate first, or is not supported by them yet, the firmware's release notes (Ⓐ) and the notification bell say why. On the release notes screen, the firmware's warning (why it needs a newer Atmosphère or hekate) shows only on the tab of the version that needs it, and a newer version of the firmware, Atmosphère or hekate has a button to open **AIO Switch Updater** (to download or update) and, for the firmware, **Daybreak** (to install), each only when its `.nro` is on the SD card; PlayGuard hands over to it (as *The Boréale universe* does) when it was started from the homebrew menu, else it says to open it from there.
- **Release notes:** Ⓐ on each opens them: a tab for the installed version, one for each newer one (at most five) and older ones in the tabs left (six in all; Ⓛ / Ⓡ move between them), opening on the next one, with tags (a check for the installed version, a sparkle for a newer one, the newest firmware it supports, security fixes, parental controls changed), the notes as published (in English), *See online* (a QR code) and when they were fetched. Atmosphère's, hekate's and sys-patch's come from their GitHub releases (sys-patch's from `impeeza/sys-patch`), the firmware's from switchbrew; they are kept on the SD card for offline reading, fetched again once a day (Ⓧ now).
- **Compatibility**, in *Information*: whether PlayGuard was checked on this firmware, in amber when it was not (Ⓐ says more). Then **storage** (emuMMC or sysMMC: Ⓐ says when the other system has parental controls of its own).
- The console's **real serial number**, its middle masked, on a single line (amber on emuMMC when Atmosphère does not blank it, which Ⓐ explains first): when blanked, read from the PRODINFO backup Atmosphère keeps in `atmosphere/automatic_backups/` (the one of this console, by its device ID, when the SD card holds several). Ⓐ shows it whole and where it comes from.
- **Game patches** (sys-patch or sigpatch files, recommending sys-patch when only files are used: in amber when something needs a look, which Ⓐ explains).

## Connections — Home Assistant, your server, the components, the other homebrews

*[Try it in the simulator ›](https://guard.boreale.dev/simulator/?tab=connections&utm_source=github&utm_medium=docs)*

What links this console to something else, a line each with its state at the end: *Home Assistant*, the *Linked consoles* that share one play time, your own *Lantern servers*, the *Components* PlayGuard installs, the *Linked apps* of other authors, the *Apps and companions* that go with PlayGuard and *The Boréale universe*.

### Home Assistant

*Home Assistant ›*, the first line of the *Connections* tab: an optional link to an MQTT broker and Home Assistant on your local network, set up from the app and off by default ([the Home Assistant guide](home-assistant.md)). Until it is set up, the screen only offers *Connect this console* and *Home Assistant integration* (QR codes that install the PlayGuard integration from the Marketplace and add the console; once installed, its version and its newer release). Then a line each:

- **Connection**: how the link stands, live. Behind it, the broker's address, user and password, and the console's name: the screen the other Boréale homebrews share.
- **Published data**: what goes to the broker beside the parental controls, a switch each (play time, games and their icons, the console, the network, the hardware, the serial number, the diagnostic reports).
- **Orders received**: ask on the console, carry them out, or refuse them; and whether they may change the play timer (on by default).
- **Time requests** (off by default, turned on with the parental PIN): lets the child ask for more time from the child screen. Once on, your answer from Home Assistant is applied with no question on the console, even with *Ask on the console*; only with a broker on the Internet without TLS is it still confirmed there. Refused orders refuse requests too.
- **Sync now**: everything is published again.
- **Advanced**: the status in full, the log (a screen of its own: filter, export), the console's id, the MQTT version, the topics' prefix, Home Assistant's discovery (greyed once the Home Assistant integration is there: its own option decides, A says which) and, while it is on, its prefix.

### Linked consoles

*Linked consoles ›*, on the *Connections* tab, links this console to the others the same child plays on (a Switch and a Switch 2, for instance) so that they keep **the same play-time settings** and share each day's limit: with 2 h today, 40 minutes played on the Switch leave 1 h 20 on the Switch 2. The line says what waits (*1 request to answer*, in amber), or how many consoles are linked and today's limit.

It needs the Boréale agent and the link to the broker on each console (an MQTT broker is enough; Home Assistant is optional): the screen offers *Install the agent* or *Set up the link* until both are there. Then:

- **Consoles on the network**: the other consoles of the same broker that run PlayGuard, each with what it is to this one. Ⓐ on a console *Not linked* asks for a link; on the other console the line then reads *Asks for a link*, and Ⓐ offers *Accept* (that console joins the first one's group and takes its settings) or *Refuse*; refused, the line of that console on this one reads *Refused the request*, and Ⓐ asks again. A link holds once both consoles have confirmed it, each behind its own parental PIN: a console can never put itself in a group. A request can be taken back, and Ⓐ on a linked console unlinks it: both go back to their own limits. With three consoles each pair is linked: accepting a request also asks the other consoles of that group, where it is accepted in turn. A group has eight consoles at most.
- **Who plays**: says which account of one console is the same person as which account of another. PlayGuard proposes the accounts with the same name, and nothing is matched until you confirm. For names that differ, Ⓐ on an account offers *Same person as…* or *Keep on its own*, and Ⓐ on a matched person separates them. An account no one matched keeps its own name. The accounts of another console appear once that console has sent its play time. All linked consoles keep the same table (`people.json`); it is erased when the consoles are unlinked.
- **Play time of the other consoles**, a line per linked console, says how much of its history this console keeps and where it stands (asked, *12 of 90 days*, days held and size). Ⓐ picks: *Recent days* (the default: what comes through the broker, and what was missed while this console was away), *Nothing*, the last 14, 30 or 90 days, the last year, or *Everything*. Older days are asked of the other console and come one a message, while both are connected; choosing less erases what is no longer wanted here, after a confirmation. The choice is behind the PIN and listed in History. It is kept in `nand/<system>/group_history.json`, the days in `nand/<system>/sync/peers/`; unlinking removes both.
- **The group's settings** are those of *Play timer*: daily limits, bedtime, the weekly limit and its first day, and the eye-care pauses. Change them on any linked console, or from Home Assistant: the change applies to all of them, and each time screen says so. There is no second set of times to fill in. A console that joins takes the settings of the group it accepts. The bedtime may differ from day to day, and what happens when the time is up (the software suspended, or a warning only) and the *“Time’s up” alarm* are shared too; *The group’s settings* on this screen shows all three.
- **Extra time** given on a linked console, today, is given to the group and counted once. *No more play today* stays on the console where it is chosen; extra time planned for another day is part of the week, so it applies to all. It stays on the console where it is given when that console was stopped for today or locked, or on a day without a limit.
- **Orders from Home Assistant for the whole group** (extra time, the offline buffer) are carried out at once when the console that receives them runs orders without asking. Under *ask on the console*, PlayGuard says what the order changes on every linked console and asks for the parental PIN; refused, nothing changes anywhere. Extra time sent to a single linked console and confirmed there is the group's too. The order waits until PlayGuard is open on that console.
- **Offline buffer** (15 min unless you change it): what a console that lost the others (no network, the broker down) may still play of the shared time. The others set the same time aside for it meanwhile, so the group never plays more than the shared time. A console asleep or switched off therefore costs the others its buffer until it is back; at 0 nothing is set aside, and a console on its own plays no more.
- **Part kept for a console never online**: for a console that cannot be linked and keeps its own fixed limit; that part is taken off the shared time of the others.
- **Settings changed on two consoles at once** only shows when two consoles changed the group's settings at the same moment: the lowest limit of the day holds until *Save again* on one of them.

The top of the screen says where the day stands: today's limit, what was played on another console, what this console may still play, and in amber a linked console that is away, this console on its own, or settings changed elsewhere that it takes once PlayGuard is left. *Play timer* says it in one line, **Linked consoles ›**, which opens this screen. The screen follows the other consoles as they play, within a few seconds.

- Each console's agent sets that console's limit for the day to what the group leaves it. No console writes another one's limit, and the PIN is never shared. The consoles tell each other through the broker in about a minute: playing on two consoles at once can pass the shared time by a few minutes. While PlayGuard is open on a console, the agent writes nothing there: settings changed elsewhere are taken once PlayGuard is left.
- History on each console shows the limits and bedtime received from another one, with its name.
- A console whose play timer cannot be read cannot be linked.
- The list lives in `nand/<system>/group.json`, read by the agent ([the protocol](sync-protocol.md#files-on-the-sd-card)); History lists each change as *Linked consoles*. A full backup never brings the link back, not even to the console that made it: the others drop a console as soon as it stops naming them, and old settings could replace the group's. When the backup's console was linked and this one is not, the restore says so. Link it again by asking from a console still in the group, so that the group's settings are kept; if this console replaces another one, unlink the old one there.

### On your own server

- **On your own server** (*Lantern servers ›*): with a Lantern server of your own that keeps the backups of apps (Lantern is still a draft), PlayGuard sends it this same full backup, encrypted on the console first: the server cannot read it. *Find on this network* (servers in `https://`) or *Type its address* (`https://`, or `http://` for a server of your local network, [without encryption](#without-encryption)); the sign-in is approved from a phone, or with an invitation code. Each server then has a card with its state, and a page of its own: its messages, a *Services* section, its name, its addresses, its place in the list and *Remove this server*.
  - **Services**: what that server can do with this console, each turned on or off here: *Encrypted backups*, once the server offers them, and *Sharing with the server*. A line says whether the service is on, off, proposed by the server or required by it. Only one server at a time keeps the backups, whether or not PlayGuard uses it for the rest; turning them on somewhere else moves them there. A server that requires the backups says so before asking for a code, and a console already connected is never blocked. Turning off a required service you accepted when connecting warns first: PlayGuard then no longer uses that server until it is on again. *Messages* is there too: for the server in use, its line opens the conversation (the message settings one button away); for another, those settings. *Companion servers*, when the server names others, can be turned off there as well.
  - **What they hold**: *What my backups hold*, on the *Encrypted backups* screen, lets you choose the parts that go: play history, parental controls, breaks and weekly limit, profiles, PlayGuard's settings, chosen names, chosen pictures, who plays the homebrews. All are ticked at first, and the backup is still one file. A ticked part that cannot be read stops the backup, which says so, so that no backup goes short without your knowing. A server keeps only so many backups per console: after that many new ones, the older, fuller ones are gone. Restoring one that lacks a part leaves what the console has of it.
  - **Putting back only part**: restoring a backup that holds two kinds of data or more asks first which to put back, with their sizes. Only those are downloaded; then PlayGuard shows what would change, as for a file.
  - **What the server is told**: nothing by default. A server may ask to be told the kinds of data in each backup and PlayGuard's version (never a name, a count or a size): a box says so, unticked when the server offers it, ticked when it proposes it. A server that requires it takes no new backup without it; those it has can still be restored or removed. The backups stay encrypted either way. Where it is required, PlayGuard sends by itself and leaves nothing for the console's agent to finish.
- **A suspended access:** the server's card and page say so, with the reason and the end date its owner gave, and the conversation with them stays open unless they closed it: you can read and answer, while backups and sharing wait. Pairing the console again does not lift it: this console is recognised. A server that gives no reason shows the suspension alone.
- **While a backup is sent**: how far it is, its steps, the bytes and the server's limits, and what it holds, part by part with its size. Leaving the screen does not stop it, and no second one starts; PlayGuard has to stay open, as the background agent sends no backup. The percentage appears once the sending starts. When it ends, the screen stays on the result, sent or not and why, until you press *Back*. *See what it holds* on a backup in the list shows the same contents. A code to approve on a phone stays the same when you leave its screen and come back, while it lasts, and an access the person who runs the server suspended says so.
- **One list for every Boréale app**: a server added, signed in to or removed here is so in the others (Pulka), with one access per server for this console. The server lists the console once, under one name, and signing in asks for the rights of all the apps (library and saves included). What you agree to send (backups, sharing) stays each app's own. PlayGuard talks to one server at a time, marked *Used here* in the list: with several, *Use this server here* on a server's page picks which. Signing in to another one does not change it.
- The first time, PlayGuard asks for your agreement and shows a **recovery phrase** to write on paper; three of its groups are asked for again. Without it, and without a console that still holds it, nobody can open these backups. Then one leaves a day at most, when PlayGuard starts and something changed, or at once with *Back up now*. One the server refuses is told in the bell. Restoring one goes through the same steps as a file, on another console too once the phrase is entered. With the agent installed (Switch 1), a backup still going out when PlayGuard is closed is finished by the agent, and the screen says so when you can close it. One that could not go waits on *My backups*, with *Send it now*; the next start says whether the agent sent it, and it gives up after three days. This needs a server whose certificate a public authority vouches for, not one whose key was pinned.
- A console signed in before its server kept backups of apps signs in once more to get that right: PlayGuard says so. *Stop the backups* keeps or erases those on the server; *Remove this server* removes the server, in every Boréale app of the console, which withdraws this console's access and erases what it shared; without an answer from it, PlayGuard says where to remove the access.
- **Messages** of the people who run that server, when it has them: *Messages* shows there too, behind the PIN, to read them, answer and write. PlayGuard looks for new ones as it starts, then every few minutes, and says them in the bell; one may also show as a brief notice or a banner on the main screen, or on the whole screen as PlayGuard starts once you allow it for that server. Never over a game, the lock screen, the child screen or the settings of the parental controls. *Message settings* decides all of it, and the server only learns which ones you saw if you agree. A console signed in before signs in again to get them: its old access is then withdrawn from the server. The answer to a game request stays in that list, with no alert.
- **Sharing with the server**, when the server asks for it: one screen says what the console would send, what the server does with it and for how long, then *Turn it all on*, *Choose* or *No thanks*. PlayGuard can say the system (its version, the console's model, Atmosphère and the Boréale agent), the minutes played by week and by game, all the players together, and which messages you saw. Never the day nor the hour, who played, a homebrew or the serial number. Nothing leaves before you agree; then once a day at most, and after a change. The PIN is asked to agree, never to stop, and what you turn off is erased from the server. Afterwards, on that screen, what the server requires is greyed and does not switch by itself: Ⓐ says what turning it off does.
- **What a server requires**: the people who run it may require some of the sharing, or propose it. PlayGuard then shows the list before asking for a code: what is required is locked, what is proposed starts on *Yes*, and nothing is agreed until you answer. Refuse and nothing is sent and the console does not connect. While the code waits, the screen says where it stands and how long is left. A server that starts requiring more of a connected console says so, with the date it starts to count; once it counts, its screen reads that it waits for your agreement. *Messages* and *Encrypted backups* stay: they say what waits and lead to what the server asks for, and what you were doing is then done again. *See what it asks for*, on the server's page, does the same. Refuse, or stop something it requires, and PlayGuard no longer calls that server, without reporting a fault; the same line brings it back.
- **Another server of the same person**: the people who run a server can name their other ones. PlayGuard asks once, with the name, the address and the server that names it, right after a sign-in or from the bell (*Later* leaves it there). A yes adds it without typing anything; what you share is asked again for it. A no is kept and can be changed in the list of servers.
- **In maintenance**: when the people who run the server announce one, its screen says so and until when, in their words. The bell says it too, and a brief notice comes a quarter of an hour before. Nothing is lost meanwhile: the access, the messages and the backups are kept, PlayGuard asks again by itself, and *Try again* asks at once.

#### Without encryption

PlayGuard uses `https://` and TLS wherever it can, and reaches a server or a broker without them only once you agreed.

- **A Lantern server in `http://`**: accepted for a server of your local network only, never one on the Internet. Typing its address asks first: *Refuse*, *This time* or *Always for this server*. Its card then says *Not encrypted*, and its page lets you withdraw the agreement. A server paired in `https://` is never called in `http://`, and discovery and invitations stay in `https://`. Whoever is on your network can then read what passes, the pairing code included, and change what the console downloads: compare the key shown on the console with the one the server shows when you approve it.
- **An MQTT broker without TLS**: saving one, or turning *TLS* off, asks first: *Refuse* or *Always*. The broker's password goes unencrypted at each connection, and whoever reads it can send orders. A *Not encrypted* reminder then stays on the Home Assistant line and screen; a setting already in place keeps working.
- **A broker on the Internet without TLS**: every order is confirmed on the console, even with *Carry them out at once*, and [linked consoles](#linked-consoles) no longer synchronise. The console's agent must be up to date to hold orders back this way: PlayGuard says when it is too old.

### Components

The *Components* line of the *Connections* tab names the small modules PlayGuard installed, or says in amber which one needs something. Ⓐ opens their list: the **Boréale agent**, shared by every Boréale homebrew, which keeps the connection to the broker up while PlayGuard is closed, receives orders and checks for updates; the **recovery module**, for a forgotten PIN with a 0-minute limit; and, in developer mode, Boréale's measuring tool (on a Switch 2, this screen is there in developer mode only, with that console's build of the tool, and the agent's clock check alone once it is installed). *Check now* looks for new versions, *Check every day* does it by itself. With the agent installed, *Boréale agent: network checks* sets what it looks up while PlayGuard is closed: newer versions, and the clock against a time server once a day (both on by default); the time server is the same one as *Play timer › Network clock*, and picking it in either place changes both.

Each component has its page:

- **what is installed and what is offered**: the copy PlayGuard carries (no computer and no connection needed), or a newer release from GitHub, checked against its checksum before it replaces anything;
- **whether it goes with this PlayGuard**: *Compatible*, *Compatible, not tried yet*, or the version of PlayGuard it needs. When the latest one needs a newer PlayGuard, the one that fits is offered instead, and *Update PlayGuard* is on the same page. *Versions and compatibility* lists the known ones ([the whole matrix](https://github.com/boreale-labs/boreale-link/blob/main/docs/compatibility.md));
- **going back to the previous version**, kept on the SD card after an update, starting or stopping the agent, removing.

The agent is replaced on the spot: when the new one does not answer within 10 seconds, the one before is put back. The recovery module only acts when the console starts: *Restart needed* stays until it has been restarted. Every change asks for the PIN when *Protect PlayGuard with the PIN* does. An agent that comes from a development build shows its commit (*main 2bef168*), never a release's number.

### Linked apps

*Linked apps ›* is where you decide which apps of **other authors** may use the console's link to your broker, through the Boréale agent. The parental PIN is asked before the screen opens and before every change. The line says *None*, how many are allowed, or in amber how many are waiting.

An app that asks for the first time waits. Its page shows what it calls itself, its version and how it was started; you choose what it may do (**Send information** to the broker, **Receive commands** from it), then *Allow* or *Refuse*. *Remove access* closes its connection and erases what it left on the broker. The agent applies a decision within a few seconds. The page also says what the app did with the agent: its last activity (or *No activity*), the last refusal, and its latest lines in the agent's journal with what it sent and the commands it got. An app that introduces itself differently (after some updates) asks again. The screen also shows when the agent is missing, stopped or too old to ask.

This agreement does not prove who an app is: apps started from the homebrew menu all look the same, and any app can read and change the SD card. Allow only what you installed yourself. Pulka, when installed and publishing, is let in without asking. Authors find the interface in [Boréale Link's documentation](https://github.com/boreale-labs/boreale-link/blob/main/docs/relay.md).

### Apps and companions

*Apps and companions ›* lists what goes with PlayGuard: homebrews and web pages **made by others**, each marked *not by Boréale*, and the Home Assistant integration. Each has its address as a QR code to scan; nothing is downloaded, installed or allowed from this screen. It says when an app is on the SD card or already linked; when it cannot tell, it says nothing. The list comes with PlayGuard and is refreshed from boreale.dev once a day at most.

### The Boréale universe

*The Boréale universe ›* opens the screen every Boréale homebrew shares. It lists the family's other homebrews installed on the console, as each one adds itself when it starts (`config/boreale/apps/`), with its version, then Boréale's sites, each with what it is for and, when it is not out yet, its state (*Preview*, *Draft*, *Coming soon*). Beside the list, the address of the line in focus is a QR code to scan with a phone; Ⓐ on a site enlarges it. Ⓐ on a homebrew starts it once PlayGuard closes; when PlayGuard was not started from the homebrew menu, a message says to open it from there. A homebrew deleted from the SD card leaves the list. The line names the homebrews installed.

## Backups — the copies of the settings, and what PlayGuard changed

*[Try it in the simulator ›](https://guard.boreale.dev/simulator/?tab=backups&utm_source=github&utm_medium=docs)*

Five lines: *Change history* (how many changes are recorded), *Back up the settings* (the day of the last backup, in amber when there is none or none for 30 days), *Restore a backup…*, *Full backup* and *Backups kept*.

### Change history

- The newest 500 changes PlayGuard made (limits, restriction level, PIN, unlocks, unlinking, the clock, restores, pausing or resuming the countdown …) and what it saw changed outside it, grouped by day (*Today*, *Yesterday*, then the day and date), with the time and from where; a limit changed on one day names that day.
- A change the console **refused** is listed too, in amber, with the console's error and what was tried (never put back: nothing changed).
- *Show* keeps one kind (play time, restrictions, security and app, seen outside PlayGuard, refused by the console); *Export what is shown* writes it to `exports/` as CSV, JSON, XLSX or PDF.
- Ⓐ on a change shows it and, for a value, **puts the previous one back** — through the same unlock and PIN as any change, saying if it changed since.
- Each change keeps the PlayGuard version that made it (a development build: said so, with its commit and, for a pull request's build, its number); a change recorded by a newer version of PlayGuard shows as *Other change*.

### Backups

- **Back up / restore the settings** on the SD card: restriction level, custom settings, VR mode, rating organisation, daily limits, the "time's up" alarm (with the advanced actions on), and the raw play-timer block for the record — never the PIN.
- A restore lists what the backup holds, each setting with “now → backup”, and lets you tick which ones to write back (the ones that differ start ticked; one already the same is only listed). One confirmation names what will be written; the daily limits still go through the play-timer unlock. The forwarders no longer on the HOME menu are one more item. Nothing to change: it just says so, with no unlock and nothing written. A bedtime alarm the backup had on is listed as not written back.
- **Backups kept**: how many settings backups stay on the SD card, the oldest deleted after each new one. The full backups are not counted.
- **Everything in one file** (*Full backup › Save everything in one file*): PlayGuard's settings, the parental controls, the play history of every system and account with the console's totals, the homebrews and who plays them, the names and pictures chosen, the profiles, the pauses and the weekly limit. One `.zip` in `config/boreale/playguard/full_backups/`, checked once written, to copy to a computer. Never in it: the PIN and how PlayGuard asks for it, the servers, the tokens of Home Assistant, Lantern and GitHub.
- **Restore from a file…** checks the whole file first: a damaged one, or one made by a newer PlayGuard, is refused and nothing changes. It says what would change, lets you tick the parts, asks for the PIN, and saves what is here now in the same folder before writing (the three latest are kept). On the console that made the file (a lost SD card), the play history comes back as its own; on another console, or after a reset, as an import that *Activity › Import* takes away in one go. You say which account here is which; a day already here stays, and the same file twice changes nothing.
- The time played before the dated history began comes back as one figure per game, counted in *All time* only.
- **On your own server:** the same full backup, encrypted on the console first, can leave for a Lantern server ([Connections](#on-your-own-server)).

## Preferences

*[Try it in the simulator ›](https://guard.boreale.dev/simulator/?tab=preferences&utm_source=github&utm_medium=docs)*

What sets PlayGuard itself up: a menu of a few lines, each saying what is set now and opening a short screen. A setting that does nothing with the others as they are is not shown, and keeps its value. **?** beside a name: its help (**ZL**).

- **Appearance**:
  - **Appearance**: the look PlayGuard wears, applied at once. *Horizon* is the one of a new install; an update keeps the look in use. Each look comes with its colours: *Horizon* its own landscape, *Boréale* and *Mosaic* the *Landscape* palette, unless another palette was chosen with that look before: it comes back with it. The palettes that do not go with a look are left out of the list: those with a picture, *Landscape* or a theme of yours, under *Horizon* and the system's look. Settings: `look_extra` and `theme_file` in [config.md](config.md).
    - *Boréale* has a sidebar with every tab.
    - *Mosaic* puts the day, the week and the rules in large tiles over a landscape.
    - *Horizon* shows the whole app over a landscape, at dawn on the light theme and at night on the dark one. **L** and **R** go between three places. *Today*: the day along the shore, what was played on it and when play ends, extra time previewed before it is given. *Week*: the last seven days as bars, their limit dotted, the games of the day chosen beside them. *Rules*: each day's limit as an arc on the shore, edited there with the stick and saved with ＋. **＋** opens the seven sections in a sheet, and a section closed comes back to it. On the child's screen, the light crosses the sky as the time runs out; at bedtime the house goes dark under the moon.
    - *Native* dresses it in the system's look (Switch, Windows, macOS, GNOME), where Aurore has a profile for it.
  - **The palette**: PlayGuard's own colours (*Default*), the palettes that come with it (Landscape, the night or the dawn of Boréale's websites behind every screen, high contrast dark and light, Ocean, Amethyst, Sand, one for each season and feast, and *Seasonal*, which follows the calendar) or a theme of your own copied to `config/boreale/playguard/themes/` on the SD card, applied at once: a file, or a folder with pictures (a background behind every screen, a logo, the loading screen's picture, decorations, particles that drift only when *Visual effects* allows movement). Each row of the list shows the palette's colours and its motif. How to write one: [themes.md](themes.md).
  - **Theme**: dark by default, light, or the console's; **Visual effects**: see above.
  - **Seasonal decor** (on by default): with *Horizon*, the landscape wears the feasts of the year, those of your language: snow, a town lit under the mountains, the great tree and a sleigh now and then at Christmas, then the new year, the Epiphany and the others, always behind the texts. The other looks have, from 1 to 28 December, a garland of lights along the top, firs along the bottom, snow and a sleigh. All of them have a greeting on 24, 25 and 26 December. Off, the screens stay plain whatever the day.
  - **Same look as the other Boréale homebrews** (on by default): the language, the theme, the text size and the visual effects are shared with the other Boréale homebrews on the console (`config/boreale/prefs.conf`). At start-up PlayGuard takes the ones another homebrew chose, and a change made here reaches the others when they next start. Off, PlayGuard keeps its own.
- **Language and calendar**:
  - **Language**: every console language, or the console's own.
  - **The week starts on**: the first day of the week, which the days of the play timer, the hours played over the last 7 days and the bedtime alarms by day follow. Until you choose, it is the day the language gives (Sunday for English, Canadian French, Japanese, Korean, Portuguese and Chinese; Monday for German, Spanish, French, Italian, Dutch and Russian); changing it moves the days, not the limits.
- **Text size**: automatic, normal, larger or very large.
- **At start-up**:
  - **Start on the child screen**: PlayGuard opens on the child screen (*The child screen*), off by default; the parent comes in with Ⓐ and the PIN, asked to turn this off too.
  - **Start on**: the tab PlayGuard opens on (*Today* by default; a value this version does not know falls back to *Today*). Not shown while the child screen comes first.
  - **All games: order**: the order *Activity › All games* opens in: most played (default), last played or name. Setting: `games_order` in [config.md](config.md).
  - **The intro** at start-up: the loading screen (its icon with the ring turning, the bar, Cadran's dial on the right) for 0.8 seconds (on by default; Ⓐ *Skip* ends it, Ⓑ *Quit* closes PlayGuard, both named in the hints; off, PlayGuard opens as soon as it is ready).
- **Controllers and sleep**:
  - **Controller light (HOME button)** (on by default): while something long runs (an update, a restore, an activity import) the HOME light of a right Joy-Con or a Pro Controller pulses; it flashes twice when the task ended well, blinks three times when it failed until you have seen the message, and stays lit when the console must be restarted (the recovery module was updated, sigpatch files were set aside) until it restarts. Turning the switch on shows one flash. The handheld's own controller has no HOME light. A Switch 2 refuses the light: no such setting there.
  - **Haptic feedback (controller vibration)** (on by default): a short vibration when you confirm an important choice, and when a task is done or fails. Never on navigation.
  - **Keep the console awake (uses more battery)** (off by default): the console does not go to sleep by itself while PlayGuard is open. Long tasks (an update, a restore, an import) hold it awake on their own whatever this says, and let go when they end.
- **Notifications**: the kinds of notifications (see [above](#how-entries-behave)), and:
  - **A monthly reminder to support PlayGuard** (on by default, never in the first month nor right after an update; *Don't show again* on the reminder or this switch turns it off for good, updates included).
- **Sidebar**, under a look that has one (*Boréale*, *Native*): how it folds, and:
  - **Tabs in the sidebar**: a switch for each tab but *Today* and *Preferences*, which always stay. Off, the tab leaves the sidebar at once (and the separator above it when it was the last of its group); its settings and data are kept, and the bell still counts what it holds. A tab that a notification, a shortcut on *Today* or another Boréale homebrew opens while hidden is shown until the next start or the next change of these switches; *Start on* a hidden tab opens *Today* instead. Setting: `hidden_tabs` in [config.md](config.md).

While a restore, a module update, a sigpatch clean-up or an import writes to the SD card, the HOME button is blocked and a close request waits for the end of the write, so the card is never left half written.

A setting that shapes one feature sits with it: extra time in *Play timer*, turning parental controls back on in *Protection*, the clock check in *Play timer › Network clock*. The change history and the backups have their tab, [Backups](#backups--the-copies-of-the-settings-and-what-playguard-changed); how it updates, *First steps* and *Logs and reports* are in *Help and about*; the remote link, the components and the other Boréale homebrews in *Connections*.

## Help and about

*[Try it in the simulator ›](https://guard.boreale.dev/simulator/?tab=about&utm_source=github&utm_medium=docs)*

### Version and updates

- At the top, its card: the mark, the name, the version.
- The installed PlayGuard, on the card at the top of *Help and about*: version (in amber when a newer one is out; Ⓐ on the card opens its **release notes**).
- **Updates**: when the last check was, or the newer release, in amber. Its screen has *Check for updates* now, *Check for updates every day* at start-up and, when a store is on the SD card, the two lines below.
- *Update with*: in PlayGuard, which downloads the release, checks it, replaces itself and restarts, or sphaira, Homebrew App Store or by hand (in PlayGuard by default; asked on the first update only when the setting is empty). Handing over to a store asks for the PIN as a change does (*Protect PlayGuard with the PIN › Before a change*), and always while the homebrew menu is locked: a store starts any homebrew. Installed from the Homebrew App Store or sphaira's App Store, the store is the way recommended there, so it keeps track of the version; when its catalogue does not have the new release yet (it publishes one after a review, often a few days later), PlayGuard says so and offers to update in place instead. *Entry in sphaira's GitHub menu* (on by default) keeps PlayGuard in sphaira's *GitHub* menu, which has each release as soon as it is out: with it, *Update with › sphaira* points there, without asking the store.
- *Stay in place when a pack is installed* (on by default; shown when AIO-Switch-Updater or OQB-updater is on the SD card): installing a pack with OQB-updater empties `/atmosphere/contents/` and would erase PlayGuard's modules (the agent, the recovery module). PlayGuard adds its modules, its settings and the folder the Boréale homebrews share to the list those installers keep (`/config/aio-switch-updater/preserve.txt`), at start-up and whenever a module is installed or removed. Your own lines in that file are never changed; turned off, only the lines PlayGuard added are removed. A kept module stays as it is when a pack changes Atmosphère: open PlayGuard afterwards to check that its modules are up to date.
- While a newer release is known, PlayGuard opens on **PlayGuard X.Y.Z is available** (its date and notes): *Update*, or *Later* for 1 day, 1 week or 30 days at most.
- The release notes are PlayGuard's own, on the same screen as Atmosphère's and hekate's in *Console*: from its GitHub releases, a tab per version (the installed one, the newer ones, the older ones), each with its highlights as cards and every change sorted by subject, marked new, better or fixed (the chips above, or ZL and ZR, go from one subject to another), kept on the SD card for offline reading (the installed version's are in the app too, for when nothing was fetched yet).
- After an update, PlayGuard opens once on **What's new in X.Y.Z** (the same highlights, then the QR codes).

### Help & diagnostics

*Help & diagnostics ›*, a screen of its own:

- **Send a report…** (see [Reporting a bug](troubleshooting.md#reporting-a-bug)); its help (**ZL**) says what goes.
- **First steps** opens the guide again (with an *Unlink the companion app* step while linked, a *Turn the "Time's up" alarm back on* step while it is off, a *Protect PlayGuard* step once a PIN is set — the *Protect PlayGuard with the PIN* choice —, and a switch to stop it coming up at start-up).
- **Export a diagnostic report** on the SD card.
- **GitHub account**, the one a report is sent with: shown once signed in, or in developer mode. One sign-in serves every Boréale app of the console, and signing out in one signs out of them all.

*Logs and reports ›*, under it: the journal, what is recorded and how much of it stays.

### Developer

*Developer ›*, once developer mode is on (seven presses of Ⓨ on *Help and about › Version*; the *Developer mode* switch there turns it off). The mode is one for every Boréale app of the console: the others follow at their next start. A screen of its own, in sections:

- **Developer**: *Developer mode*, *Read-only mode* and installing another build.
- **System**: the firmware, Atmosphère and PlayGuard builds, how PlayGuard was launched (an application over a game or from its HOME icon, or an applet) and its data folder.
- **Reports**: the diagnostic report, clearing the cache and deleting the log files.
- **Measures**: recording the play timer, frame statistics, the background glow, encryption and its benchmark.
- **Firmware**: the console self-test, the play-timer block comparison, the firmware screen again and the migrations again. See [Developer mode](troubleshooting.md#developer-mode-investigating-a-new-firmware).

### Credits

*Credits and license ›*: who made it, what it builds on, its license and its source as a QR code, in one dialog. Then how to **support PlayGuard** ([GitHub Sponsors](https://github.com/sponsors/JigSawFr), [Ko-fi](https://ko-fi.com/jigsawfr), shown as QR codes to scan with a phone), and a small *Made in France* 🇫🇷.

## Safety by design

**Writing the play-time limit safely.** Overwriting the timer's configuration while it counts down destabilises Atmosphère. So PlayGuard checks the state first; if the timer is active, the confirmation says parental controls will be unlocked temporarily — with the stored PIN, **you don't need to remember it**. One press then unlocks, checks that the system really reports the unlock, writes, and **locks again right away** (or offers to, if *Turn parental controls back on after a change* is off). The service layer re-checks the state just before writing, so no screen can skip the safeguard.

> [!CAUTION]
> A limit below the time already played today suspends the game as soon as parental controls are locked again. The confirmation says so when that would happen.

**No more 22.5 crashes.** `pctl:a`, the privileged parental-control service, accepts a **single session**. Older builds of the original app kept it open, so the HOME-menu PIN prompt (or the PIN applet) could not get it and Atmosphère could crash. PlayGuard opens the session for each action and releases it immediately; periodic refreshes pause while the app is in the background. *(Diagnosis by [anbingxi's fork](https://github.com/anbingxi/NX-Pctl-Manager/tree/diag/fw22-5-readonly).)*

**Nothing runs in the background.** The limit, the PIN, the warnings and the suspension are the console's own; PlayGuard only changes their settings. The optional remote link runs while PlayGuard is open, or all the time once its optional agent is installed, and carries out an order exactly like a change made on the console (the same unlock, relock, read-only mode and history); it can never delete parental controls, unlink the phone app or touch the PIN.

## What counts as play time

The play timer is the console's: PlayGuard reads it, it does not count anything itself. What is known, and how sure it is ([parental-controls.md](parental-controls.md#time-spent-and-time-left) has the measurements):

| Situation | Counts? | How sure |
|---|---|---|
| A game running | Yes | Measured (22.0.0) |
| **A game left open on the HOME menu** (suspended in the background) | **Yes**: close it, or put the console in sleep mode | Reported by parents ([Arqade](https://gaming.stackexchange.com/questions/398954/)); fits the measurements (the console counts while an application is open) |
| Sleep mode | No | Reported ([Arqade](https://gaming.stackexchange.com/questions/398954/)); not measured by PlayGuard |
| **PlayGuard opened over a game** (as an application) | **Yes**, as that game | Measured (22.0.0): open it with a parent's user, or from the album for a quick look |
| **PlayGuard started from a forwarder** (its HOME menu icon, an application too) | **Yes**, under the icon's name | Inferred: an application like any other; not measured by PlayGuard |
| PlayGuard opened from the album (applet mode) | No | Inferred: it is not an application, and time outside applications did not seem to count |
| While parental controls are temporarily unlocked (PlayGuard's pause while you are in it, too) | Maybe not | Not measured: still open |
| After the clock was changed | The day starts over; after a jump back the count stops until the clock passes the old time | Observed (22.0.0); *Today* says when the console is not counting |
