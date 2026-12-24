# Dominions 6 Native Scout (Just Look At Them!)

**English** | [Русский](README.ru.md)

An **unofficial native proxy-DLL mod** for **Dominions 6.40 x64**. It adds an in-game army inspection panel using the game's own sprites, native unit-details windows, current Scout Reports, and read-only Formation views.

## How it works

Dominions 6 loads `zlib1.dll` from its game directory at startup. The mod places a proxy library under this filename and preserves the original library as `zlib1_original.dll`.

The proxy exports the same **78 zlib functions** as the original library and forwards those calls to `zlib1_original.dll`. The game therefore continues to use its original zlib implementation for normal zlib operations.

In addition to forwarding zlib calls, the proxy installs hooks for SDL input and rendering and for selected native game functions. These hooks let it:

- track the selected province and current player;
- read the current army, commander, squad, and Scout Report state;
- draw the panel directly inside the game window using the game's own OpenGL rendering and sprite resources;
- open native unit-details and read-only Formation views through the game's own interface functions.

Current independents and other file-only units are read from the running game's current-turn `ftherlnd` data, not reconstructed from WorldGen. The panel is part of the game process: it is not an external application, OCR tool, or external overlay.

Temporary viewer-only records used to display serialized units are created and removed through native game functions. The mod does not create Scout Reports, start Spying or battles, or modify real army orders, coordinates, squad composition, or provinces.

## Compatibility and warning

- Supported version: **Dominions 6.40 x64**.
- The DLL checks the executable's PE timestamp and image size before installing hooks. Other game versions are rejected.
- This is not an official Illwinter modding API. A game update can make the mod incompatible.
- Back up your files and saved games before installation.

## Features

- Displays mobile armies, current independents, Province Defence, commanders, and squads.
- Uses original unit sprites, nation names, nation flags, Prophet/Pretender icons, and commander names.
- Opens the native unit/commander details window, including equipment, experience, afflictions, Bless/effects, and mounts.
- Provides mirrored, read-only Formation views for mobile armies, independents, and the initial native PD scheme.
- Uses existing Scout/Allied Reports: no intelligence means no army view; weak intelligence shows uncertain information; high intelligence shows exact counts.

## Screenshots

### Army panel

![Army panel with mobile armies and Province Defence](docs/images/army-panel-helheim.png)

*Mobile armies and Province Defence with exact scouting data.*

![Army panel with commander groups and the Pretender God icon](docs/images/army-panel-arcoscephale.png)

*Commander groups, troop counts, nation flags, and the native Pretender God icon.*

![Army panel with low-intelligence scouting data](docs/images/army-panel-low-scouting.png)

*Low intelligence: unit types remain visible, counts are uncertain, and only an estimated total is available.*

### Read-only Formation

![Read-only Position Army Formation view](docs/images/formation-vidar.png)

*Read-only Position Army view: coordinates and orders are unchanged.*

## IMPORTANT: MULTIPLAYER

The mod has not been tested in multiplayer (I do not have friends who also play Dominions 6). However, given how the mod works, it may function in multiplayer, where using it would effectively be a form of cheating.

The modification is designed to preserve the developers' original scouting mechanics, but in reality there are no technical restrictions preventing it from reading data while bypassing scouting.

**Using this mod in multiplayer is STRONGLY discouraged, especially with players who are NOT using it themselves.**

The developer accepts no responsibility for dishonest use of the mod. Before playing, **ALWAYS reach an agreement** with your friends and fellow players before using this mod.

## Installation

1. Close Dominions 6.
2. In Steam, right-click **Dominions 6 → Manage → Browse local files**.
3. Find the game's original `zlib1.dll` and rename it to `zlib1_original.dll`. If a known-good `zlib1_original.dll` already exists, do not overwrite it.
4. Extract the release archive and copy its `zlib1.dll` into the same game directory.
5. Start Dominions 6.40 x64 through Steam.

To uninstall, close the game, remove the proxy `zlib1.dll`, and rename `zlib1_original.dll` back to `zlib1.dll`.

## Controls

- **Grave/Backtick** **"`"**, usually left of "1": open or close the army panel.
- **Esc**: close the panel or leave Formation.
- **Click a unit card**: open its native details window.
- **Formation**: open the read-only Formation view.
- Use the separate scrollbars for the two army columns.

## Build from source

The proxy DLL is linked statically. The build requires an **LLVM-MinGW** toolchain with the `x86_64-w64-mingw32-clang` and `x86_64-w64-mingw32-clang++` executables. The tested compiler version is Clang 23.1.8.

### Windows PowerShell

Extract LLVM-MinGW, for example to `C:\llvm-mingw`, then run in the repository directory:

```powershell
$env:LLVM_MINGW = "C:\llvm-mingw"
powershell -ExecutionPolicy Bypass -File .\build.ps1
```

### Linux or another Bash environment

Set `LLVM_MINGW` to the toolchain directory, or put the two cross-compilers on `PATH`:

```bash
export LLVM_MINGW=/opt/llvm-mingw
bash build.sh
```

The compiled proxy DLL is written to the `build/` directory. The PE linker timestamp can make a new build's SHA-256 differ from the published binary even when the source is identical.

## Source layout

- `src/` — proxy initialization, version checks, hooks, and shared game access.
- Army panel modules — scouting display, sprites, input, and native unit views.
- Formation modules — read-only deployment rendering and interaction.
- Serialization modules — read-only current-turn parsing and `ftherlnd` army extraction.
- Native viewer modules — temporary viewers for serialized units.
- `src/zlib1.def` — 78 exports forwarded to `zlib1_original.dll`.
- `third_party/minhook` — unmodified MinHook dependency and its license.

## Third-party components

MinHook is distributed under its included BSD-style license. See `third_party/minhook/LICENSE.txt`. Preserve that notice in source and binary distributions.

Dominions 6 and its original assets belong to their respective owners. No game executable or original asset files are included in this repository.

## Original game files

The mod does not patch, overwrite, or modify `Dominions6.exe`, game data files, or original game assets on disk. The original `zlib1.dll` is not edited: it is only renamed to `zlib1_original.dll` and preserved byte-for-byte so the proxy can forward all original zlib calls to it.

To restore the original installation, remove the proxy and rename `zlib1_original.dll` back to `zlib1.dll`.

> **Author's note:** I am not a professional programmer; my skill level is only slightly above amateur. Most of the code in this project was generated by AI.
