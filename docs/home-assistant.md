# PlayGuard and Home Assistant

**English** · [Français](home-assistant.fr.md)

PlayGuard can publish the console's parental-control state and play time to an
MQTT broker, and take orders from it. Home Assistant then shows the console as
a device (limits, time left, play time per game, bedtime, restrictions) and
can change the limits, add extra time or lock the console from a dashboard or
an automation. The link is **optional and off by default**, stays on your
local network, and works with any MQTT broker; the Mosquitto app of Home
Assistant is the easy path.

> [!NOTE]
> On its own the link runs **while PlayGuard is open** on the console: orders
> sent while it is closed or the console sleeps wait on the broker and are
> carried out the next time PlayGuard opens. The optional **agent** keeps it up
> all the time ([below](#keep-the-link-up-when-playguard-is-closed)).

## What you need

- Home Assistant **2026.5 or later** (the bedtime's `time` entities: an older
  one refuses the whole device), with the **MQTT** integration set up, and a broker: the
  **Mosquitto broker** app (Settings › Apps; an add-on in older Home Assistant) or any other MQTT broker,
  in version 5.0 or 3.1.1 (EMQX, HiveMQ, NanoMQ, VerneMQ …): *Advanced ›
  MQTT version* is automatic (5.0, else 3.1.1).
- A broker user for PlayGuard. With the Mosquitto app, any Home Assistant
  user can log in: create one named `playguard` (Settings › People › Users,
  "can only log in from the local network"), or add a login in the app's
  configuration.
- The console on the same network as the broker, with a PlayGuard that has
  *Connections › Home Assistant*.

## Set it up on the console

1. Open PlayGuard › **Connections › Home Assistant › Connect this console**: the
   screen is shared with the other Boréale homebrews, which read the same
   settings.
2. **Broker address**: the IP address or name of the machine running the
   broker (Home Assistant's, for the app). **Port**: 1883, or 8883 for TLS
   (entering 8883 turns *Secure connection (TLS)* on).
3. **User** and **Password**: the broker user created above. A broker
   that accepts anonymous clients: *User › Connect without a user name*.
4. **Console name**: the device's name in Home Assistant (*Living room*,
   *Léa's Switch* …). Left empty, it is the console's nickname (System
   Settings › System › Console Nickname), or *Nintendo Switch* when
   *Versions and hardware* is off.
5. Turn **Connect to the broker** on. The console gets a random id (8
   characters, never the serial number), and **Connection** (back on *Home
   Assistant*) reads *Online* within a few seconds.

Changing any of these asks for the PIN when *Protection › PIN › Protect PlayGuard with the PIN* is
set to *Before a change*: the link can change the console.

## Keep the link up when PlayGuard is closed

The **agent** is a small optional background module (an Atmosphère
sysmodule, [`sysmodule/agent`](https://github.com/boreale-labs/boreale-link/blob/main/agent/README.md)) that holds the
same link while PlayGuard is closed, with the same settings:

1. PlayGuard › **Connections › Components › Boréale agent › Install**
   (PlayGuard carries it; or extract `boreale-link.zip` from the release at
   the SD card's root). It starts at once, and at every boot.
2. Nothing else to set up: it reads the same settings. **Connection** then reads
   *Online · through the agent*.
3. When a newer agent is there (the one an update of PlayGuard carries, or a
   release on GitHub), *Connections › Components* offers it when it goes with this
   PlayGuard, or says which PlayGuard it needs; the previous agent is put back
   if the new one does not answer.

While PlayGuard is open, the agent stays the console's only MQTT client
(Home Assistant never sees it go offline); PlayGuard passes it what it reads
and carries out the orders, with its confirmation, PIN check and history as
usual. While PlayGuard is closed, the agent reads the console itself every
`poll_s` seconds and carries out orders **only under *Carry them out at
once***: under *Ask on the console* they wait for PlayGuard. It changes
nothing when PlayGuard was in read-only mode or after a system update
PlayGuard has not checked yet. What it changed shows up in PlayGuard's change
history, with its time, the next time PlayGuard opens.

## What appears in Home Assistant

Settings › Devices & services › MQTT: a device with the console's name,
created by MQTT discovery (turn *Create the device in Home Assistant* off to
handle the topics yourself; with the Home Assistant integration it is greyed,
the integration's option *Replace the console's own Home Assistant device*
decides). It is the console as Nintendo names it, its model
(*Nintendo Switch – OLED Model*, HEG-001) and its system as its firmware
(*23.0.1 · Atmosphère 1.12.1*); PlayGuard is where it comes from. A Switch 2
says so (*Nintendo Switch 2*, BEE-001), with kaiHEN's release in place of
Atmosphère's and the fork it comes from when it can be told
(*23.0.1 · kaiHEN 1.0.0 · unknown fork*), and no hekate version.

| Kind | Entities |
|---|---|
| Sensors | Play time today (the play log: every game, with or without a limit), Used screen time (the play timer's count, off), Screen time remaining, Extended screen time, Now playing (unknown while PlayGuard is open: nobody plays then), Age rating, Firmware, Atmosphère, Last order |
| Binary sensors | Parental controls set up, PIN set, Companion app linked, Play timer, Playing blocked (its *reason*: `limit` or `bedtime`), Network clock accurate |
| Lock | Parental controls: locked while they are in effect; unlock it to unlock them for now (with *Orders may change the play timer* on), lock it to turn them back on |
| Numbers | Limit Sunday … Saturday (off), Limit every day, Max screentime today (0 to 1440 minutes; 1440 means no limit) |
| Time | Bedtime, Wake-up time |
| Switches | Block all games, Time's up alarm, Bedtime alarm, VR mode restricted, Posting to social media restricted, Communication restricted |
| Selects | Restriction level (*unrestricted*, young child, child, teen, custom), Profile (your saved profiles) |
| Buttons | Sync now, Extra time +15 / +30 min / +1 h, No more play today, Remove the limit, Export a diagnostic report |
| Event | Events: every order applied, refused (with the reason) or kept waiting for the console; and, from the agent, what the console does on its own: a game started or stopped, 10 minutes left of today's limit, games blocked (the limit or bedtime) |
| The console | Model, Console nickname, Region, hekate, System (sysMMC / emuMMC), PRODINFO blanked, Serial number (off, see below), SD card free space and size, Internal storage free space and size, Battery, Charging, Docked, Temperature, Connection, IP address, Wi-Fi signal, Wi-Fi network (off), Last started |
| Games | Games installed, Play time (all time), User accounts; the integration below lists every game on *Games installed*, with its play time, and keeps each game's history in a long-term statistic |

What a dashboard needs is on; the rest is off in Home Assistant until you turn
it on, on the device's page (*entities not shown*): Used screen time (the
play timer's), each day's limit, Age rating, Firmware and Atmosphère (the
device's info shows both), Last order, Network clock accurate, Export a diagnostic
report, User accounts, and the console's own but the free space, Battery,
Charging and Docked.

**Published data** (*Home Assistant › Published data*, behind the PIN):
the parental controls and the play timer always are; the play time, the
games, the games' icons, the console's state (battery, storage, dock), the network (IP address,
Wi-Fi), the versions and hardware (model, firmware, Atmosphère) and the
diagnostic reports each have a switch, all on by default. The icons go with the games: turned off, they are no longer published either. What
you turn off is cleared from the broker and its entities go from Home
Assistant (the integration below follows too); turn it on again and they
come back.

The console's own entities read `boreale/<id>/system`, which the agent
keeps fresh while PlayGuard is closed; the games ones read
`boreale/<id>/playguard/games`, which PlayGuard publishes after each read of the play
log. Every game's icon (installed or played) goes to
`boreale/<id>/icon/<game id>`, each sent once by PlayGuard while it is open
and the link online; the agent adds the one of the game being played when
PlayGuard has read it but not sent it. A game installed since PlayGuard last
ran gets its icon the next time PlayGuard is opened. Only games are listed
(their names, icons, play time per game): a homebrew (a forwarder on the HOME
menu, PlayGuard's own or another) counts in the play time as one total, the
homebrews and forwarders as numbers in the games document, and the one in
front is named in *Now playing*, game or homebrew. **The serial number** is only published once *Home Assistant › Published data › Serial
number* is on (the default): it then goes to the broker, and
never into a report. On a console whose PRODINFO is blanked, it is the real
one, from Atmosphère's backup of it on the SD card. Its entity, and the
Wi-Fi network's name, are off in Home Assistant until you turn them on.

The names follow Home Assistant's own *Nintendo Switch Parental Controls*
integration where they mean the same thing. The entities that change the play
timer only appear once *Orders may change the play timer* is on (below), and
go again when it is turned off.

The play log's figures (time per game today, the last 7 days, the finished
days) are also on the broker (`boreale/<id>/playguard/activity`, `…/week`,
`…/activity/<date>`), for your own templates or the integration below.

**Homebrews and accounts.** The console opens no user account in a forwarder,
so its own figures give a homebrew's time to nobody. One you gave to an account
(*Activity › Who plays the homebrews*) counts in that account's play time,
today and this week, whether PlayGuard or the agent publishes it. A homebrew
started with *Choose a user at launch* is counted by the console for the
account picked, and never a second time. The console's play time and the limits
do not change. The finished days count the homebrews from the day PlayGuard
first publishes them this way; the days before stay as Home Assistant has them.
A forwarder made again under the same name goes on counting for the same
account, once PlayGuard has been opened; a homebrew given to an account deleted
from the console since is nobody's again.
The agent needs to be as recent as this PlayGuard: *Connections › Components*
updates it.

## The PlayGuard integration (optional)

The [PlayGuard integration](https://github.com/boreale-labs/boreale-ha), a custom
repository of Home Assistant's Marketplace, replaces the console's own MQTT device with the same
entities and adds: *Online*, *Agent running*, *Last seen*, *Play time this
week*, *Play ends*, *Activity*, *Homebrews* and *Forwarders*; the game names;
each account's play time today and this week; the play sessions as a
calendar; the icon of the game being played; a *PlayGuard* update entity (the
console's version against PlayGuard's latest release); long-term statistics;
actions; an event entity for every order handled; triggers and conditions of
its own in the automation editor; Assist (today's play time, extra time, no
more play today, by voice or chat); ready-made blueprints; repairs; in 14
languages. Its
[README](https://github.com/boreale-labs/boreale-ha#readme) has them all. It
needs Home Assistant 2026.11 or later, which has the Marketplace built in
(*Settings › Marketplace*); HACS, which it replaced, is no longer needed.

[![Open your Home Assistant instance and open a repository in the Marketplace.](https://my.home-assistant.io/badges/marketplace_repository.svg)](https://my.home-assistant.io/redirect/marketplace_repository/?owner=boreale-labs&repository=boreale-ha&category=integration)
[![Open your Home Assistant instance and start setting up a new integration.](https://my.home-assistant.io/badges/config_flow_start.svg)](https://my.home-assistant.io/redirect/config_flow_start/?domain=boreale)

From the console: **Connections › Home Assistant › Home Assistant integration ›**
shows the same two links as QR codes, for a phone where Home
Assistant opens (My Home Assistant asks once for its address). The first opens
the repository in the Marketplace: *Install*; the console then shows up by
itself in *Settings › Devices & services*. The second adds it
by hand when it does not, with the console id shown under it.

Once installed, the integration tells the console which version runs (retained
on `boreale/<id>/integration`, at each start of Home Assistant): the same
line keeps its name and shows nothing of it until a newer one exists. PlayGuard checks
the integration's latest release with its own updates (*Check for updates
every day*, or *Check for updates* in Help and about); a newer one is in the
notification bell and on that cell (*0.1.0 · 0.2.0 available*). *What's new*
shows what changed since the installed version and the QR code that opens the
integration in the Marketplace: *Update*, then restart Home Assistant. Nothing goes
online for it before the integration is installed.

## Orders

**Orders received** sets what PlayGuard does with an order:

- **Ask on the console** (the default): the console shows the order and asks
  before carrying it out. Nobody at the console, nothing happens; the order
  waits. An order for all the [linked consoles](features.md#linked-consoles)
  (extra time, the offline buffer) is asked with the parental PIN on the console
  that receives it; accepted, the agent applies it to every one of them, and
  refused, nothing changes anywhere.
- **Carry them out at once**: no question, and no PIN prompt for the order
  (the broker already checked who sent it).
- **Refuse them**: Home Assistant only watches.

With a broker on the Internet without TLS, *Carry them out at once* works as
*Ask on the console* (above, *Security*).

**Orders may change the play timer** (not shown while orders are refused) is on by default. Without it (turned off), the link
can watch, lock the console again and change the restrictions, but not the
limits, bedtime or extra time. With it, an order goes exactly like a change
made on the console: when the timer counts down, PlayGuard unlocks parental
controls for a moment with the stored PIN, writes, and locks again.

With *Protection › PIN › Pause parental controls while I'm in PlayGuard* on, parental
controls are paused while you are in PlayGuard: Home Assistant still sees the
console as it is for the child. *Unlocked* turned on then keeps that unlock
once PlayGuard is left; *Turn parental controls back on* ends the pause, as on
the console.

Every order is in the change history (*Backups › Change history*, "Remote
link"). Some things are **never** possible through the link: deleting
parental controls, unlinking the phone app, and reading, setting or changing
the PIN. Read-only mode (a firmware PlayGuard does not know yet) refuses every
order.

**Time requests** (off by default) lets your child ask for more time from
PlayGuard's child screen. Turn it on first, behind the parental PIN
(*Connections › Home Assistant › Orders received*): it is a prerequisite, and
until then the child's button only says so. The request then shows in Home
Assistant, where you grant or decline it. Your answer is applied **with no
question on the console**, even with *Ask on the console*; with a broker on
the Internet without TLS, it is still confirmed there.

## Examples

A button on a dashboard that gives 30 minutes more:

```yaml
type: button
name: +30 min
icon: mdi:timer-plus-outline
tap_action:
  action: perform-action
  perform_action: button.press
  target:
    entity_id: button.living_room_extra_time_30_min
```

The weekend limits on Friday evening:

```yaml
alias: Weekend limits
triggers:
  - trigger: time
    at: "18:00:00"
conditions:
  - condition: time
    weekday: [fri]
actions:
  - action: number.set_value
    target:
      entity_id: [number.living_room_limit_saturday, number.living_room_limit_sunday]
    data:
      value: 180
```

A notification when an order is refused:

```yaml
alias: PlayGuard order refused
triggers:
  - trigger: state
    entity_id: event.living_room_events
conditions:
  - condition: template
    value_template: "{{ trigger.to_state.attributes.event_type == 'command_rejected' }}"
actions:
  - action: notify.notify
    data:
      message: "PlayGuard refused {{ trigger.to_state.attributes.entity }}: {{ trigger.to_state.attributes.reason }}"
```

A notification 10 minutes before the end of today's limit, with a button
that adds a quarter of an hour (the agent sends `time_warning` while a game
is played; *Orders may change the play timer* on for the button):

```yaml
alias: PlayGuard 10 minutes left
triggers:
  - trigger: state
    entity_id: event.living_room_events
conditions:
  - condition: template
    value_template: "{{ trigger.to_state.attributes.event_type == 'time_warning' }}"
actions:
  - action: notify.mobile_app_my_phone
    data:
      message: "{{ trigger.to_state.attributes.minutes_left }} minutes of play left"
      data:
        actions:
          - action: PLAYGUARD_EXTRA_15
            title: +15 min
  - wait_for_trigger:
      - trigger: event
        event_type: mobile_app_notification_action
        event_data:
          action: PLAYGUARD_EXTRA_15
    timeout: "00:10:00"
    continue_on_timeout: false
  - action: button.press
    target:
      entity_id: button.living_room_extra_time_15_min
```

Entity ids depend on the console's name; check them on the device's page.

## Security

- Give PlayGuard **a broker user of its own**. With a plain Mosquitto, an
  access list can keep it to its topics:

  ```
  user playguard
  topic readwrite boreale/#
  topic readwrite homeassistant/device/#
  topic read homeassistant/status
  ```

  The topics were under `playguard/` before Boréale's shared tree: an
  access list written then needs `boreale/#`, and keeps `playguard/#` and
  `homeassistant/device/#` until the console has cleared its old topics
  (at its first connection after the update).

- Anyone who can publish on `boreale/<id>/playguard/…/set` can send orders. Keep the
  broker on your local network, and leave *Orders may change the play timer*
  off unless you need it.
- The broker's settings, password included, are in
  `sd:/config/boreale/link.conf` (shared with the other Boréale homebrews),
  PlayGuard's own in `sd:/config/boreale/playguard/sync.conf`, in plain text, but for
  the broker's password: it is **sealed for the console** once every Boréale
  app and the agent on it can open it, so that a copy of the SD card holds no
  password. A password you type in the file by hand is sealed at PlayGuard's
  next start. It stays in plain text while one of them is too old, and on a
  Switch 2. Sealing does not protect it from a program written to open it on
  that console, and another author's app can no longer read it. Neither
  file is ever in a diagnostic report or an online upload; the report's *Remote link* section only has the switches and the
  counters.
- **TLS**: entering port 8883 turns *Secure connection (TLS)* on. The console checks the
  broker's certificate against its own certificate store; for a private
  certificate authority, put its PEM file on the SD card and set
  `ca_file=/config/boreale/playguard/sync/ca.pem` in `link.conf`. TLS has not been
  tried on a console yet.
- **Without TLS**, the broker's password goes unencrypted at each connection,
  and whoever reads it can send orders. PlayGuard asks before saving such a
  broker (*Refuse* or *Always*) and reminds it with *Not encrypted*; a setting
  already in place keeps working. When the broker is **on the Internet**, every
  order is confirmed on the console, even with *Carry them out at once*, and
  linked consoles no longer synchronise. The console's agent must be up to date
  to hold orders back this way
  ([details](features.md#without-encryption)).

- **sysMMC and emuMMC**: both use the same settings (set up once), but
  each has its own parental controls, so each is a device of its own in Home
  Assistant: the emuMMC's id differs from the console id by its first digit
  (*Home Assistant › Advanced › Console id* shows the one in use) and its name ends in
  *(emuMMC)*. An order reaches only the system it was sent to, when that
  system next runs.

## When it does not connect

*Home Assistant › Connection* says why; under *Advanced*, *Status* says it in full and *Log* opens a screen with the last lines, newest first (each with its time; filter by app, link or loop; a line in amber is a stop of the agent's loop; export to the SD card):

| Status | What to check |
|---|---|
| *Incomplete: the broker's address is missing* | Fill in *Broker address* (*Home Assistant › Connection*). |
| *Not connected: cannot find …* | The name does not resolve: use the IP address. |
| *Not connected: connect: Connection refused* / *no answer from the broker* | Wrong address or port, the broker is stopped, or a firewall is in the way. |
| *Not connected: the broker refused the connection: bad user name or password* | The user name or password. |
| *Not connected: the broker refused a subscription* | The user's access list (above). |
| *Not connected: the broker does not speak this MQTT version* | *Advanced › MQTT version* is set to one the broker does not take: set it back to *Automatic*. |
| *Not connected: the broker does not keep retained messages* | The broker (5.0) says it does not keep them; the link needs them: turn them on in its settings. |

The console retries on its own: after 5 seconds, then twice as long each time,
up to 5 minutes. *Sync now* publishes everything again at once.

The console's id (the 8 hex digits in its topics) is made from the console
itself, not from a random draw kept on the SD card: a new SD card, a wiped
`config/` or a new Atmosphère keeps the same device in Home Assistant. A
console set up with a random id keeps its topics' form; the id it had is
published as `identity.former_id` in the system document, so that the
integration can attach the console it already knew. `link.conf` is not
rewritten. If the console's id cannot be read, the stored one is used.
PlayGuard and the agent use the same id, which *Home Assistant › Advanced* shows. The
first time PlayGuard is opened after the change, it sends the games' icons
again under the new id and clears what the broker kept under the old one,
but for its `offline`. Nothing is removed from Home Assistant.

## Under the hood

The topics, documents, orders and their bounds, and every key of `sync.conf`
are in [`sync-protocol.md`](sync-protocol.md); the design and its reasons in
[`sync-design.md`](sync-design.md).
