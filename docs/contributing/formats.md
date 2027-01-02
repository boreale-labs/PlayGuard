# File and message formats

Part of the [contributor's guide](../../CONTRIBUTING.md).

Every format one version of PlayGuard (or the agent, the gate, the recovery
sysmodule, the Home Assistant integration) writes and another reads carries a
version: a rollback, a development build, the simulator or an agent left
behind all meet files from another version. The rule:

1. **A `schema` integer**, one named constant per format (`schema` in a JSON
   document, `schema=N` in a `key=value` file, magic + version + size in a
   binary, the protocol number of the IPC with the size of each structure
   checked at build time). Never a repeated literal.
2. **Adding a field keeps the schema; a field that changes meaning bumps it.**
3. **A reader skips what it does not know**: an unknown field is ignored, a
   newer `schema` is read as absent (defaults, the previous copy), never as an
   error. A missing `schema` counts as 1 for the files that existed before it.
   JSON readers use `json_util::newer_schema`.
4. **A file of a newer `schema` is never written over**: the app works in
   memory, or leaves the change unsaved.
5. **A rewrite keeps the keys it does not know**, so a rollback loses nothing.
6. **A document served to installed versions keeps its old schema
   published** next to the new one (`compat.json` and `compat-<N>.json`).
7. **Each reader is tested** with `schema` missing, newer (ignored, the file
   left as it is) and an unknown field (kept on rewrite).

## The formats

| Format | Written by → read by | Version | Newer | Unknown fields | Tests |
|---|---|---|---|---|---|
| `config.json` | `util/config.cpp` → itself; `core/gate.c` (language and theme only), the web simulator | `config::SCHEMA` 1 (the gate's copy: `GATE_CONFIG_SCHEMA`) | defaults in memory, never written; the gate reads it as absent | kept on save | `tests/config/`, `tests/gate/` |
| `nand/<system>/state.json` | `util/config.cpp` | `config::SCHEMA` 1 | defaults in memory, never written | kept on save | `tests/config/` |
| `nand/<system>/history.json` | `util/history.cpp` | `history::SCHEMA` 1 | read as empty, not put aside, never written (changes not recorded) | an entry's skipped | `tests/history/` |
| `nand/<system>/watch.json` | `action/outside_change_logic.cpp` | `outside_change_logic::SCHEMA` 1 | a fresh record, never saved | kept on save | `tests/outside_change_logic/` |
| `activity-daily` (a play-time history to exchange: a file to import, the *Journal par jour* export, the archive `nand/<system>/activity/<year>.json`) | `util/activity_log.cpp` → itself, a spreadsheet, another tool | `activity_log::SCHEMA` 1 (JSON; none before: 1; a CSV has none) | read as absent (`Status::Newer`, no row, the reason shown), never written over | skipped on read, kept on rewrite (the file's and each row's) | `tests/activity_log/` |
| `nand/<system>/homebrew_owners.json` (`{"schema":1,"titles":{"<title ID>":{"account":"<user account ID>"}},"since":"YYYY-MM-DD"}`: which account plays each homebrew, as chosen in *Activity › Who plays the homebrews*, and the day from which the finished days the link to Home Assistant publishes count them; the agent reads it too) | `action/homebrews.cpp` → `util/play_owners.cpp` | `play_owners::SCHEMA` 1 | read as none, never written over | kept on save (the file's and each title's) | `tests/play_owners/` |
| `nand/<system>/play_journal.json` (`{"schema":1,"from":"<date>","through":"<date>"}`: up to which day the console's whole play log was read for the archive, and from which day the archive then misses none; without `from`, all of it is read again) | `action/play_journal_flow.cpp` → `util/play_journal.cpp` | `play_journal::SCHEMA` 1 | read as none (the log is read again, nothing is added twice), never written over | kept on save | `tests/play_journal/` |
| `nand/<system>/game_names.json` (`{"schema":1,"titles":{"<title ID>":{"name":"<chosen>","original":"<its own>"}}}`: the names a parent gave to games and homebrews, shown by PlayGuard alone. Self-contained, so a full backup takes it as it is and brings back each title on its own; `original` also finds a homebrew whose forwarder was made again under another ID) | `action/game_rename.cpp` → `util/game_names.cpp` | `game_names::SCHEMA` 1 | read as none, never written over | kept on save (the file's and each title's) | `tests/game_names/` |
| `nand/<system>/game_covers.json` (`{"schema":1,"titles":{"<title ID>":{"picture":"sdmc:/…","x":50,"original":"<its own name>"}}}`: the pictures a parent chose in place of the icons, shown by PlayGuard alone; `x`, 0 to 100, is where the square kept sits along the longer side). The screens read only the copies beside it, `nand/<system>/covers/<title ID>.jpg` (256 × 256, 256 KB at most, not in `cache/`: clearing the cache keeps them); `picture` only says where a copy came from. A full backup takes both as they are, each title on its own; an entry without its copy shows the title's icon | `action/game_cover.cpp` → `util/game_covers.cpp` | `game_covers::SCHEMA` 1 | read as none, never written over | kept on save (the file's and each title's) | `tests/game_covers/` |
| `nand/<system>/forwarders.json` | `util/forwarders.cpp` | `forwarders::SCHEMA` 1 (none before: 1) | read as none, never written | kept on save (the file's and each entry's) | `tests/forwarders/` |
| web simulator's kept folder (IndexedDB, `keep=1`), file `web_schema` | `library/boreale-kit/web/simulator.js` | `SimLogic.KEPT_SCHEMA` 1 (none before: 1) | read as empty, nothing saved | the files inside keep their own schema | `tests/web_page/` |
| `sd:/config/boreale/github.json` (`{"schema":1,"token":"v1:…"}` or `{"schema":1,"signed_out":true}`: the GitHub sign-in, sealed for this console, one for every Boréale app) | boreale-kit's `util/github_auth` | the kit's `SCHEMA` 1, and the `v1:` prefix of `util/secret_box` | read as signed out, never written over; so is another console's box | kept on save | the kit's `tests/`; an app's own `github_token` is moved there on the first reading, then removed |
| `sd:/config/boreale/developer.json` (`{"schema":1,"on":true}`: the developer mode, one for every Boréale app) | boreale-kit's `util/developer_mode` | `developer_mode::SCHEMA` 1 | left alone, the app's own `dev_mode` followed | kept on save | the kit's `tests/developer_mode/`; `dev_mode` of `config.json` is handed over at the first start, then removed |
| `migrations.json` | `util/migrations.cpp` | `migrations::SCHEMA` 1 + `level` | a higher `level` brought back, nothing runs | skipped | `tests/migrations/` |
| `nand/<system>/backups/*.json` | `util/backup.cpp` | `backup::SCHEMA` 1 (`schema`; a file from before it has `"format": 1`, read as schema 1) | read as absent | skipped (a snapshot is never rewritten) | `tests/backup/` |
| `config/boreale/playguard/full_backups/*.zip` (*Backups › Full backup*): `manifest.json` (`{"schema":1,"kind":"full-backup","app":"playguard","version":…,"created":…,"about":{…},"files":[{"name","size","sha256"}]}`) and the files it names, each kept in its own format | boreale-kit's `util/backup_pack.cpp` (the container, nothing of PlayGuard in it), `util/full_backup.cpp` (what goes in; `about.linked` is `"1"` when the console was linked, so that a restore says how to link again: `group.json` is never in the file). The encrypted backup on a Lantern server is the same file holding only the parts the parent left ticked (`full_backup::part_ids`, told to a server that asks, never renamed); a part left out is simply absent, `accounts.json` going with the play history and the homebrews' accounts | `backup_pack::SCHEMA` 1 | refused as made by a newer version, nothing restored; a part whose own file is newer is left out | skipped (a backup is never rewritten) | the kit's `tests/backup_pack/`, `tests/full_backup/` |
| `sd:/config/boreale/servers.json`, `lantern.json`, `lantern-leaving.json` and `companions.json` (every Boréale app's), `config/boreale/playguard/backups.json`, `sd:/config/boreale/backup_key.json` and `sd:/config/boreale/messages.json` (*Connections › Lantern server*: the server, the agreement and the last backup sent, the access, the one a server in maintenance is still to be told is given back, the sealed key of the backups, how messages show) | boreale-kit's `lantern_kit/` (`servers`, `backup_choice`, `credential_store`, `leaving`, `key_vault`, `shared_servers`, `companions`) and `util/message_settings` | the kit's | the kit's: a newer one is left alone | the kit's | the kit's `tests/` |
| `config/boreale/playguard/accesses.json` (which access to each server PlayGuard last saw, to forget what was agreed for one another app removed or replaced) | boreale-kit's `lantern_kit/shared_servers` | 1 | read as none, never written over | kept on save | the kit's `tests/shared_servers/` |
| `config/boreale/playguard/server_in_use.json` (`{"schema":1,"server":"<uid>"}`: the one of the shared list PlayGuard talks to) | `action/server_in_use` | `server_in_use::SCHEMA` 1 | read as none, never written over | kept on save | `tests/server_in_use/` |
| `config/boreale/playguard/seen_messages.json` (the messages of the Lantern server seen on this console and not said to it yet, only while the account agreed) | boreale-kit's `util/seen_messages` | the kit's `seen_messages::SCHEMA`, 2 | read as none, never written nor removed | kept on save | the kit's `tests/seen_messages/` |
| `config/boreale/playguard/sharing.json` and `sd:/config/boreale/console_ids.json` (*Connections › Sharing with the server*: what was agreed to for each server, refused, or stopped and not told to it yet; the random id this console has on each, shared by the Boréale homebrews) | boreale-kit's `lantern_kit/sharing` | the kit's `SHARING_SCHEMA` and `CONSOLE_IDS_SCHEMA`, 1 | nothing asked nor sent, never written over | kept on save | the kit's `tests/lantern_sharing/` |
| The document of a Lantern server's telemetry (its specification, § 5.10): the sections `system` and `play` alone, `apps` and `homebrew` being another app's | `util/console_telemetry.cpp`, sent by the kit → the server | the SDK's | — | — | `tests/console_telemetry/` |
| `nand/<system>/carried_play.json` (`{"schema":1,"rows":[{"title_id","name","account","seconds","source"}]}`: the time played on another console, or before a reset, that no day can be given to; `source` is the import batch it came with) | `util/carried_play.cpp` | `carried_play::SCHEMA` 1 | read as none, never written | kept on save | `tests/carried_play/` |
| `config/boreale/playguard/profiles/*.json` | `util/profiles.cpp` | `profiles::SCHEMA` 1 (none before: 1) | skipped in the list, never written over (saving it is refused) | kept on save | `tests/profiles/` |
| `nand/<system>/gate_tally.json` | `action/forwarder_rules.cpp` → `util/gate_tally.cpp` | `gate_tally::SCHEMA` 1 (none before: 1) | read as empty, never written | kept on save (the file's and each forwarder's entry) | `tests/gate_tally/` |
| `play_timer/block.json` (the reference block of *Developer*) | `util/pt_block.cpp` | `pt_block::SCHEMA` 1 (none before: 1; `format` names the file's kind) | read as absent, never written over | kept on save | `tests/pt_block/` |
| `cache/atlas_covers.json` (Atlas' `platforms/switch/covers.json` as published: `{"schema":1,"generated":"…","games":{"<title ID>":"<IGDB's name of the cover>"}}`, read again when a parent asks for the covers in a forwarder's *Change the icon* and it is over a week old) and the covers downloaded, `cache/atlas_covers/<name>.jpg` (256 × 256, 256 KB at most each, 32 MB in all, the oldest removed at the next reading of the list; clearing the cache removes them, but not the ones chosen for a forwarder, copied to `sd:/config/boreale/playguard/icons/atlas/<name>.jpg`, which `forwarders.json` names) | `action/atlas_cover_flow.cpp` → `util/atlas_covers.cpp` | `atlas_covers::SCHEMA` 1 | read as absent (no cover offered), never written over | — (kept as downloaded) | `tests/atlas_covers/` |
| `cache/sys_notes.json` (release notes) | `util/sys_notes.cpp` | `sys_notes::CACHE_SCHEMA` 1 (none before: 1) | read as absent, fetched again | — | `tests/sys_notes/` |
| `nand/<system>/cache/account_totals.json` (`{"schema":1,"accounts":"<uid>=<name>…","games":{"<title ID>":{"seconds","launches","last","by":[{"account","seconds","launches"}]}}}`: each account's figures per game as a complete backup read them, asked again only for a game whose own totals moved, or for every game when the accounts change) | `action/full_backup_flow.cpp` → `util/account_totals.cpp` | `account_totals::SCHEMA` 1 | not used, never written over | kept on save (the file's and each game's) | `tests/account_totals/` |
| `compat.json`, `compat-<N>.json` (release assets) | `tools/gen_compat.py` → `util/update.cpp` | `update::COMPAT_SCHEMA` 1; `compat.json` stays 1 forever | `compat-<COMPAT_SCHEMA>.json` fetched first, `compat.json` when missing or unreadable | skipped | `tests/update/` |
| `sync.conf` | `sync/sync_conf.c` (PlayGuard and the agent) | `SYNC_CONF_SCHEMA` 3 (none in the file: the current one, not 1) | read for the keys known (not the broker's: `link.conf`'s alone, a broker key left here is ignored and dropped by PlayGuard's next save), never written over (by either) | kept by `bl_kv` (up to `SYNC_EXTRA_MAX`; beyond that, or with a line too long to read, the file is not written) | `tests/sync_core/`, `tests/sync_files/` |
| `nand/<system>/sync/agent_events.log` | agent `main.c` → `util/sync_files.cpp` | the number of fields (10 or 11) | a line with more fields read for the known ones | an unreadable line kept in `agent_events.log.rejected` | `tests/sync_files/` |
| `nand/<system>/sync/titles.txt` | `util/titles.cpp` → `sync/sync_titles.c` (the agent) | none (one word per title) | an unknown kind read as `homebrew`: never published by its ID | — | `tests/sync_core/`, `tests/titles/` |
| `nand/<system>/sync/integration.json` | the agent or PlayGuard, as the integration sent it → `util/sync_files.cpp` | `sync_files::INTEGRATION_SCHEMA` 1 | kept, not read | skipped | `tests/sync_files/` |
| `nand/<system>/group.json` (the linked consoles) | `util/group_store.cpp` ↔ the agent (boreale-link's `sync/sync_group.c`, which reads and rewrites it for both) | `SYNC_GROUP_SCHEMA` 1 | read as no group, never written over (the screen says so) | kept on rewrite, members included | `tests/group_store/`, boreale-link's `tests/group/` |
| `nand/<system>/people.json` (who plays on them) | `util/people_store.cpp` ↔ the agent (boreale-link's `sync/sync_people.c`, which reads and rewrites it for both) | `SYNC_PEOPLE_SCHEMA` 1 | read as no table, never written over (the screen says so) | kept on rewrite | `tests/people_store/`, `tests/people_logic/`, boreale-link's `tests/people/` |
| `nand/<system>/group_history.json` (how far back the linked consoles' play time is kept) | `util/group_history_store.cpp` → the agent (boreale-link's `sync/sync_group_activity.c`, which only reads it) | 1 (`schema`) | read as no choice, never written over | kept on rewrite | `tests/group_activity_logic/`, boreale-link's `tests/group_activity/` |
| `nand/<system>/sync/peers/<console>/` (year files, `index.json`) | the agent → `action/group_activity_logic.cpp` | 1 each (`schema`) | read as nothing held | skipped | `tests/group_activity_logic/` |
| `nand/<system>/sync/group_view.json`, `nand/<system>/sync/common.json` | the agent → `action/linked_logic.cpp` | 1 each (`schema`) | read as absent | skipped | `tests/linked_logic/` |
| `nand/<system>/rules.json` (`breaks`: `{"interval":30,"pause":5}`, minutes; the agent rewrites it on an order from Home Assistant, as it does `week_budget_min`, `nominal` for the limits an order gives and `active`, so PlayGuard reads it again before each write, `action/breaks_flow`; `week_budget_min` and `week_first_day`, 0 = Sunday, absent = Monday for the agent, written by `action/week_budget_flow`, which reads it again before each write too) | `util/rules_file.cpp`, `util/rules_store.cpp` → the agent (`library/boreale-link`, `sync_rules`) | `rules_file::SCHEMA` 1 | read as no rules, never written over | kept on rewrite | `tests/rules_file/` |
| `nand/<system>/sync/rules_state.txt` (the days the rules lowered, for the agent to raise them again) | the agent (`library/boreale-link`, `sync_rules`) and `util/rules_store.cpp` | `SYNC_RULES_STATE_SCHEMA` 1 (`schema=1`) | read as empty, never written over | kept on rewrite | `tests/rules_store/` |
| `nand/<system>/sync/week_ledger.txt` | the agent → `action/week_budget_logic.cpp` | `week_budget_logic::LEDGER_SCHEMA` 1 (`schema=1`) | read as empty, never written over | kept on rewrite | `tests/week_budget_logic/` |
| `nand/<system>/sync/nro_state.txt`, `agent_state.txt` | `sync/sync_records.c` | none | a missing `read_only` writes nothing | skipped | `tests/sync_files/`, `tests/agent/` |
| IPC `pg:agent` | `sync/agent_ipc.h` (PlayGuard ↔ agent) | `AGENT_PROTOCOL` 3; each structure's size checked at build time (`AGENT_SIZE_*`) | `AgentHello` / `AgentHelloReply` never change: the reply says the protocol, no session | — | `tests/agent/` |
| MQTT documents (`state`, `system`, `games`, `activity`, `names`, `week`, `event`) | `library/boreale-link/modules/playguard/sync/` → the Home Assistant integration | `SYNC_SCHEMA` 1 | the integration's repair issue | skipped | `tests/sync_core/`, `tools/check_sync_json.py` |
| MQTT orders (`<entity>/set`) | the integration → `sync/sync_engine.c` | `state`'s `schema` (the console announces what it accepts) | an unknown entity refused (`unknown_entity`), the order cleared | — | `tests/sync_engine/` |
| `gate_log.txt` | the gate (`core/gate_nx.c`) → `action/forwarder_rules_logic.cpp` | none | an unknown result kept as `other` (history: *Other change*) | — | `tests/gate/`, `tests/forwarder_rules_logic/` |
| Game and play-time caches (`cache/*.bin`) | `util/game_cache.cpp`, `util/play_cache.cpp` | magic + `VERSION` + structure size; the values the screens index with or add up are bounded on read | made again (a value out of range counts as damaged). Another version's layout (a rollback, an update) is told from damage (`game_cache::Status::Other`): said once in the journal at Info, not as a warning, and the file is replaced after the next check: the cache can be made again, so it is the one exception to "never written over" | — | `tests/game_cache/`, `tests/play_cache/` |
| `play_timer/log.csv` | `util/pt_log.cpp` | its header | rotated | — | `tests/pt_log/` |
| Recovery reports and proof | `sysmodule/rescue` → `core/rescue.c` | label `playguard-rescue/2` | an older proof read as none | — | `tests/rescue/` |
| `playguard-rescue.json` (the recovery sysmodule's manifest) | `tools/rescue_manifest.py` → the app's update of the module (to come) | `schema` 1; `protocol` is the proof's format | read as no manifest | skipped | `tools/test_rescue_manifest.py` |
| `validated-firmware.json` on `main` (`{"schema":1,"validated":[{"console":"switch"\|"switch2","firmware":"X.Y.Z","min_app":"X.Y.Z"}]}`, see [below](#validated-firmware)) | `tools/validated_firmware.py`, merged by the maintainer → the app (to come) | `schema` 1 | nothing validated; never written over | kept on rewrite (the file's and each entry's) | `tools/test_validated_firmware.py` |
| boreale.dev's `versions.json` (the site's menu of Boréale's sites) | `boreale-labs/boreale` → boreale-site's `read_versions()` (`library/boreale-site`) | `VERSIONS_SCHEMA` (1) | another schema or shape: no versions in the menu | — | boreale-site's `tests/` |

A format that changes meaning: bump its constant, keep reading the previous
schema where installed versions still write it, and update this table and the
format's own page ([`config.md`](../config.md),
[`sync-protocol.md`](../sync-protocol.md)).

## Validated firmware

`validated-firmware.json` lists the firmwares above `PCTL_FW_TESTED_MAX` that
players' reports and the maintainer have validated, one exact version an
entry. The app reads it (`source/util/validated_fw`), at each start on such a
firmware and keeping no copy, from
`https://raw.githubusercontent.com/boreale-labs/PlayGuard/main/validated-firmware.json`:
an entry applies when the console model and the firmware match and the app is
at least `min_app`. A file that is absent, unreadable or of a newer `schema`
validates nothing (nor does one without `"schema": 1`); an entry or a key that
is not understood is skipped. It lifts the firmware screen and read-only mode,
unless the user had a choice remembered.

Reports only propose. Once a day, and at each console report,
`.github/workflows/console-reports.yml` runs `tools/validated_firmware.py`:

- five accounts that changed a parental control setting and answered "It
  works", and no "It does not work", open a draft pull request adding the
  entry (`min_app`: the oldest version among them; "with problems" answers are
  listed in it);
- a failure on a listed firmware opens one removing it;
- closing a pull request refuses it: it is not proposed again (a removal is,
  after a newer failure).

A pull request that changes the entries, opened by the workflow or by hand,
keeps the required status `release-ready` pending until the maintainer adds
the `firmware-approved` label (`release-gate.yml`). It is never merged by
auto-merge nor by anyone else.
