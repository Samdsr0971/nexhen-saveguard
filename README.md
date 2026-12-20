# nexHEN SaveGuard

SaveGuard is a modification of [nexHEN](https://github.com/ItsJokerZz/nexHEN) that adds a **SaveGuard** button to the nexHEN toolbox menu on PS5.

## What it does

**SaveGuard by Samdsr0971.** The toolbox SaveGuard page lists games that
have saves (game name, title ID, the game's own icon) with a toggle per
game: back up only the selected games, or all games.

- Copies `/user/home/<user>/savedata_prospero`, `savedata_prospero_meta`,
  `savedata` and `savedata_meta` for every user. Reading saves uses the
  save-data authid, like other save backup payloads; without it
  `/user/home` is unreadable and nothing copies.
- Destination: a new timestamped folder `/data/nexHEN/SaveGuard/<YYYYMMDD-HHMMSS>/`
  with a detailed `saveguard.log` (every scanned folder, file copied/failed)
- **Copy only** — originals are never deleted or overwritten
- A notification reports how many files were backed up / failed

## Updates

Self-update downloads **only** from this repository
(`Samdsr0971/nexhen-saveguard` releases, assets `nexHEN-PS5.elf` /
`nexHEN-PS4.elf`), never from upstream. Fork build numbers start at 1101,
above upstream, so a stored upstream `latest.elf` is discarded instead of
replacing this build. Note: builds before v1.1 still had the upstream
updater, so updating from one of those fetched plain upstream nexHEN
(without SaveGuard/credits) — install a current release manually once.

Each press creates a new timestamped backup folder, so old backups accumulate until you delete them yourself (e.g. via FTP). Restore is a manual copy back via FTP.

## Source in this repo

This repository contains the complete upstream nexHEN source
([ItsJokerZz/nexHEN](https://github.com/ItsJokerZz/nexHEN), commit `b27d091`)
with the SaveGuard changes applied on top. Binary image assets (PNG icons)
are not included in this snapshot; take them from upstream if building.

Files changed from upstream:

- `source/shellui/toolbox/headers/toolbox_internal.h` — SaveGuard toolbox button
- `source/shellui/toolbox/source/row_detours.cpp`, `items.cpp` — button handler
- `source/common/headers/ipc.h` — `ACTION_SAVEGUARD_BACKUP`
- `source/daemon/source/ipc_server.cpp` — copy-only backup implementation
- `tools/prerequisites.sh` — build fixes for renamed upstream artifacts
- `source/common/source/version.cpp` — build number (auto-incremented)

## Build

Build with the ps-payload-dev SDK following the upstream build instructions
(add the PNG icon assets from upstream first). The PS5 build produces
`nexHEN-PS5.elf`; send it to the ELF loader on port 9021. A prebuilt ELF is
attached to the GitHub Release.

## Status

Built successfully via GitHub Actions. Console-tested by Samdsr0971: v1.0 found no saves, v1.1 created an empty folder (missing save authid, fixed after).
First run is the real test. Use at your own risk; keep a separate backup of
important saves.
