# nexHEN SaveGuard

SaveGuard is a modification of [nexHEN](https://github.com/ItsJokerZz/nexHEN) that adds a **SaveGuard** button to the nexHEN toolbox menu on PS5.

## What it does

Pressing **SaveGuard** in the toolbox backs up all game saves:

- Copies `/user/home/<user>/savedata_prospero` and `/user/home/<user>/savedata` for every user
- Destination: a new timestamped folder `/data/nexHEN/SaveGuard/<YYYYMMDD-HHMMSS>/`
- **Copy only** — originals are never deleted or overwritten
- A notification reports how many files were backed up / failed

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

Built successfully (PS5 build green) but **not yet tested on a real console**.
First run is the real test. Use at your own risk; keep a separate backup of
important saves.
