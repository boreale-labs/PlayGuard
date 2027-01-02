# Testing on a console: forwarders and the homebrew menu

What the desktop and web simulators cannot show: the console's own HOME menu, its PIN screen, Atmosphère reading `override_config.ini`, the recovery sysmodule at boot. Go through it on a console after a change to *Protection › Protected homebrew* (the files under `source/action/forwarder*`, `hbmenu_lock*`, `source/core/gate*`, `hbl_lock*`, `gate/`, `sysmodule/`), and note in the pull request what was checked, on which firmware and Atmosphère.

Before starting: a PIN on the console, sys-patch (or sigpatch files), sphaira in `/switch/sphaira/`, a computer with an SD card reader at hand, and preferably the recovery sysmodule installed (`playguard-rescue.zip`). Use a console you can put back as it was.

First, *Help and about › Developer › Console self-test* (developer mode, [troubleshooting](troubleshooting.md#developer-mode-investigating-a-new-firmware)): it checks what PlayGuard can by itself and writes `config/boreale/playguard/self-test.md`; paste it in the pull request. The steps below are what it cannot check: they need a hand on the console.

Each step: what to do, then what must happen. ☐ is to tick.

## 1. Forwarders

- ☐ *Forwarders › PlayGuard*: on the HOME menu with PlayGuard's icon; it starts PlayGuard.
- ☐ *Another homebrew › sphaira*: the preview shows sphaira's icon and name; once added, the HOME menu has the same icon and name, and it starts sphaira.
- ☐ A homebrew whose `.nro` has a PNG icon, or one of another size: its icon on the HOME menu (not a “?”).
- ☐ The console set to another language (System Settings › System › Language): the icons stay.
- ☐ *Change the icon* on one: the grid shows the album's screenshots at once, their thumbnails filling in, each with the game it was taken in (caps:a; *Taken outside a game* for the HOME menu's). A screenshot moved with R, then A: the HOME menu shows the square *After* showed.
- ☐ *Change the icon*, third part (*SD card pictures*): a JPEG and a PNG (one not square, one with transparency) put in `config/boreale/playguard/icons` from a PC come as a grid after the album; the empty folder says where to drop files; a WebP, a text file and a file over 8 MB are counted under the grid, not listed. One chosen with A: the HOME menu shows the square *After* showed (centre of the picture, L and R moving it along a picture that is not square). A hidden file (`._name.png` left by a Mac) is not listed nor counted.
- ☐ *Delete*, then ZR within 8 seconds: back on the HOME menu, with the same icon.
- ☐ Ⓐ on a forwarder: the sheet over the list, its icon and state at the top, its sections; a touch on the screen outside it closes it, as B does. A long list (*Pause after refused PINs*, a day's limit in *Play timer*) scrolls with the stick and with a finger, the value set checked.
- ☐ *Details* on a protected one: a line per rule with its icon; Ⓐ on *Hours without the PIN* opens its hours, on *Publisher* its keyboard.

## 2. The PIN gate

- ☐ *Ask for the PIN* switched on for sphaira, then start it from the HOME menu: the gate's screen (as PlayGuard's loading screen, *Protected by PlayGuard*, sphaira's icon and name, in PlayGuard's language and theme), then the console's PIN screen.
- ☐ PlayGuard's *Preferences* set to another language than the console's and to the light theme, then sphaira started again: the gate in that language, on the light theme's white; *Theme* on *System*, it follows the console's theme. B on the PIN screen: how it went laid out as the loading screen, in the same language and theme.
- ☐ The switch turned off, then ZR within 8 seconds: protected again (the PIN asked first when turning it off).
- ☐ The PIN entered: sphaira starts. In PlayGuard: *Backups › Change history* has *Forwarder opened with the PIN*, and sphaira's icon has a check.
- ☐ B on the PIN screen: back to the HOME menu, the gate saying *PIN not entered*, then *Refused today: 1*; once more: *Refused today: 2* while it asks.
- ☐ Refused five times in a row (the default pause): the fifth says *It asks again at …*; started again before then, it says it is paused and never shows the PIN screen. In PlayGuard: the bell has the pause; *Lift the pause* (the PIN asked) and it asks again at once.
- ☐ *Hours without the PIN* now included: it starts without the PIN, the gate saying so; the gate's screen names the hours and shows an open padlock after *Protected by PlayGuard*, sphaira's row in PlayGuard says *PIN, with its own rules*, *Details* the hours.
- ☐ *Hours it never opens* now included: the gate says *Not at this time* and the hours, even with a PIN on the console; outside them, the PIN again.
- ☐ Paused, then the console clock set a day forward in System Settings (*Synchronize Clock via Internet* off): still paused, saying when it asks again as before.
- ☐ *Hours without the PIN* now included, on a console whose network clock was never set (one never online): the PIN asked all the same, the gate saying *No free hours: the network clock cannot be read*; the network clock set (*Set the network clock to the console clock*), it starts without the PIN.
- ☐ *Pause after refused PINs › Never*: refused ten times, no pause.
- ☐ A protected forwarder from the HOME menu: the opening screen first (centred, the dial on the right, its bar filling over 0.8 s, the mark's ring turning), then the PIN screen, then the homebrew at once; Ⓐ skips the opening. *Opening screen › 5 s* then *Off*: five seconds, then the PIN screen at once.
- ☐ *Hours without the PIN › Monday to Friday, and the weekend apart*: on a weekday in its span, no PIN; at the weekend, the weekend's span.
- ☐ *Closed once today's play time is used up* switched on, a play timer with no time left today: the gate says *Today's play time is used up*, even with a PIN entered; time added (PlayGuard or the parent's app), it asks for the PIN again.
- ☐ From a computer, `config/boreale/playguard/gate_rules.txt` written with a line giving sphaira every hour: the gate still asks for the PIN (its rules are in the forwarder).
- ☐ From a computer, `config/boreale/playguard/gate-….nro` replaced by another `.nro` (hbmenu's): sphaira's forwarder ends with error 2347-0100 and does not start it; PlayGuard's next start writes the gate back.
- ☐ A forwarder protected by the previous PlayGuard: the bell says to make it again; *Make again*, then its hours without the PIN work.

## 3. Locking the homebrew menu

- ☐ *Lock the homebrew menu* before sphaira was started through its gate: the steps, the last one asking to start it from the HOME menu.
- ☐ The steps done, *Lock*: a short press on A does nothing; A held 2 seconds fills the button and locks it; a finger held on it does the same.
- ☐ The rescue sheet; on a computer, `config/boreale/playguard/rescue.html` opens and prints, its QR code readable by a phone.
- ☐ The album: it no longer opens the homebrew menu (the album itself opens). A game started while R is held: the game, not the homebrew menu. **No restart needed.**
- ☐ sphaira from the HOME menu, the PIN entered: sphaira opens, and starts any homebrew (PlayGuard among them).
- ☐ While locked, *Delete* on sphaira (the only protected menu) or PlayGuard's forwarder: refused, *Unlock first*.
- ☐ *Unlock*: the album opens the homebrew menu again at once, R on a game too.

## 4. Ways back

- ☐ Locked, sphaira's forwarder deleted in System Settings › Data Management: at the next start, the bell says a way back is missing; the lock stays.
- ☐ From a computer: `atmosphere/config/override_config.ini` deleted, the console restarted: the album opens the homebrew menu; PlayGuard's next start tells the lock was taken away (bell, history).
- ☐ With the recovery sysmodule: locked again, an empty `config/boreale/playguard/RESCUE` file, a restart: unlocked at boot, PlayGuard telling so at its next start.
- ☐ Atmosphère updated while locked (recovery sysmodule installed): unlocked at boot, PlayGuard telling so.
- ☐ The recovery sysmodule of this PlayGuard, an empty `config/boreale/playguard/RESCUE` file, a restart: the recovery screen offers its actions (the proof checked). The same with the module of an earlier PlayGuard (one that keyed the proof with the PIN alone): no actions, the recovery screen saying to update the module.
- ☐ With an emuMMC: locking from one system warns that the lock is on the SD card; booted into the other, the album no longer opens the homebrew menu there either, and that system has none of the forwarders.

## 5. Backups

- ☐ *Backups › Change history › Tries this week*: the refusals of section 2, by day.
- ☐ *Backups › Back up the settings* with forwarders made: the file (`config/boreale/playguard/backups/`) has a `forwarders` part.
- ☐ A forwarder deleted in System Settings, the backup restored: PlayGuard offers to put it back; once put back, it is on the HOME menu, protected as it was.
- ☐ *Backups › Full backup › Save everything in one file*: a `.zip` in `config/boreale/playguard/full_backups/`, which opens on a computer and holds neither the PIN nor a token.
- ☐ That file restored on the same console: nothing to change. With `config/boreale/playguard/nand/` renamed first (as after a lost SD card), the homebrews' accounts, the names, the pictures and the play history come back, and *All time* matches the console's own figures.
- ☐ That file restored on another console: PlayGuard asks which account is which, asks for the PIN, and *Activity › Import* takes the play history away in one go.
- ☐ *Connections › Lantern servers*, with a server that keeps the backups of apps: found on the network (or its address entered), the sign-in approved from a phone, *Encrypted backups* appears on its page; the recovery phrase written down and checked, the backup sent, and seen on the server's page without anything readable in it.
- ☐ Services (lantern-bridge with the *Services* page): a server's page shows *Services*; with the backups set to *Required*, the screen before the code says so and *Refuse* asks for no code; accepted, they are on. Turning them off warns, then the server reads as no longer used until they are on again. With the console already connected, setting them to *Required* blocks nothing.
- ☐ While it is sent: the progress moves and what it holds is listed; leave the screen and come back, it is still going; when it ends, the result stays until *Back*. *See what it holds* on a backup in the list. On the sign-in screen, leave and come back: the same code.
- ☐ That encrypted backup restored on the same console, then on another one with the phrase entered. The next day, PlayGuard started after some play sends one more by itself; with nothing changed, none.
- ☐ A console signed in before its server kept the backups of apps is told to sign in again; with the server off, PlayGuard starts and closes as fast as before.
- ☐ With a server that has messages: *Messages* appears on its page under *Services* and opens the conversation (＋ for its settings) (a console signed in before is told to sign in again, and the server's list then shows it once, with PlayGuard and its version). A message sent from the server's page shows as a banner on *Today* within five minutes, in the bell, and is read, answered and removed from its screen.
- ☐ *Message settings › Shown at most as › Full screen*: a message asked for on the whole screen opens once as PlayGuard starts, image and buttons included; with the PIN asked to open PlayGuard or a start on the child screen, never before the parent is in; with PlayGuard opened over a game, never.
- ☐ With a server that asks what a console may share: the question comes once after the sign-in, or as PlayGuard starts; *No thanks* and leaving it need no PIN, *Turn it all on* does. The server's page then shows the console's version and model, Atmosphère and the minutes by week, the same as *Activity* shows for a whole week, and nothing of the homebrews.
- ☐ *Sharing with the server* on its page: one thing turned off leaves the server's page, then all of it, without the PIN. Nothing is sent with PlayGuard opened over a game. *Remove this server* takes the console off the server's list; with the server off, PlayGuard removes it all the same and says that the access is still there.
- ☐ With a server that requires choices (lantern-bridge, *Required* set): the list shows before the code, the required lines locked; *Refuse* asks for no code; accepted, the pairing screen says waiting, then code entered, with the time left. A requirement added afterwards: the server's screen says it waits for your agreement, and *Messages* and *Encrypted backups* stay meanwhile, say so and lead to the agreement, then go on. A server that names another one: the question after the sign-in, and in the bell after *Later*. Refused: *No longer used by PlayGuard*, no error in the bell. On Switch 1 and Switch 2.
- ☐ Servers shared between the apps (needs a Pulka that shares them too): paired in PlayGuard, Pulka has it without signing in, and the server lists the console once; removed in either, gone from both; a console that had a list in each app keeps one entry per server after both were opened.

## Afterwards

Unlock the homebrew menu, delete the forwarders made for the test (or keep them), and say in the pull request which steps were checked and which were not.
