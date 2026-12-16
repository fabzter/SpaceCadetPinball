<!-- markdownlint-disable-file MD033 -->

# SpaceCadetPinball

![Space Cadet pinball table in SpaceCadetPinball](Screenshots/screenshot-1.jpg)

Remember the Space Cadet table that came with Windows? This project brings it to modern desktops — and goes beyond the Windows pack-in. It is a cross-platform C++/SDL3 port of [k4zmu2a's reverse-engineered game](https://github.com/k4zmu2a/SpaceCadetPinball), built on [simonsteiner's fork](https://github.com/simonsteiner/SpaceCadetPinball). Bring your own original game data; the project does not distribute it.

## Three tables, two ways to play

- **Space Cadet:** play with data from either *3D Pinball for Windows* (`PINBALL.DAT`) or the original *Full Tilt! Pinball* (`CADET.DAT`), including Full Tilt!'s higher-resolution artwork.
- **Dragon's Keep and Skulduggery:** the other two *Full Tilt!* tables are playable too, using `DRAGON.DAT` and `PIRATES.DAT` from your own copy. Their in-game text is currently English.
- **Choose your edition:** switch between **Space Cadet 2026**, with a modernized presentation and HUD, and **Classic**. Both use the same table physics and rules.
- **Make it your own:** choose a table in-game; each has its own high scores and statistics. The project also offers configurable controls, gamepad support and rumble, high-refresh rendering, optional upscaled art and visual effects, and music playback. See the [setup guide](docs/setup.md) for options and platform requirements.

The macOS package below is experimental: it has been smoke-tested on Apple Silicon, not exhaustively tested across every table, controller, and graphics option. Full Tilt! support should not be read as a claim that every original feature has been perfectly reproduced.

## macOS build (experimental)

This fork publishes a packaged macOS build: **[Space Cadet Pinball 2.1.1 DEV — macOS universal](https://github.com/fabzter/SpaceCadetPinball/releases/tag/v2.1.1-dev-macos.1)**.

* Experimental developer build (`2.1.1 DEV`), not an official upstream release.
* Universal app for Apple Silicon and Intel Macs; requires macOS 13.3 or newer.
* Built from source, checked for game data, and smoke-tested on Apple Silicon only — it has not been tested on an Intel Mac.
* Ad-hoc signed but **not notarized**, so macOS may show a security warning when you open it.
* Third-party licenses are included in the disk image.

**No game data is included.** Supply the data for the tables you want to play from a copy you own: Windows Space Cadet's `PINBALL.DAT` **or** Full Tilt!'s `CADET.DAT`, plus `DRAGON.DAT` and/or `PIRATES.DAT` for the other tables, with their accompanying sound and music files. `PINBALL.EXE` is optional and supplies the original Windows table-message font. See [game data and folder layout](docs/setup.md#game-data), including the Full Tilt! `SOUND` folders.

## About this fork

This is [fabzter's fork](https://github.com/fabzter/SpaceCadetPinball) of [simonsteiner's fork](https://github.com/simonsteiner/SpaceCadetPinball), which is itself a fork of [k4zmu2a/SpaceCadetPinball](https://github.com/k4zmu2a/SpaceCadetPinball). The default branch here is `master`; dated work plans are in [`docs/plan/`](docs/plan/), and the newest is current.

## Quickstart (Linux)

```bash
sudo apt install cmake build-essential ninja-build libsdl3-dev libsdl3-mixer-dev  # Debian testing; Ubuntu has no SDL3_mixer yet
cmake --preset linux && cmake --build --preset linux
cp -r /path/to/original-game/. bin/  # PINBALL.DAT with its .WAV and .MID files, and PINBALL.EXE for the message font
./bin/SpaceCadetPinball
```

Game data is not included: use files from a Windows or Full Tilt! copy you own ([where to find and place them](docs/setup.md#game-data)). Ubuntu, Fedora and other platforms, data search paths and troubleshooting are in [docs/setup.md](docs/setup.md).

## Docs

* [docs/setup.md](docs/setup.md): building on each platform, game data, command-line options, troubleshooting
* [docs/deployment.md](docs/deployment.md): producing release builds
* [docs/reference/](docs/reference/): DAT file format, DAT and PDB dumps, per-function decompilation status sheet
* [docs/plan/](docs/plan/): dated work plans
* [GLOSSARY.md](GLOSSARY.md): game and data terms
* [CONTRIBUTING.md](CONTRIBUTING.md): upstream's issue and pull request policy
* [AGENTS.md](AGENTS.md): rules for coding agents

## Source

* `pinball.exe` from `Windows XP` (SHA-1 `2A5B525E0F631BB6107639E2A69DF15986FB0D05`) and its public PDB
* `CADET.EXE` 32bit version from `Full Tilt! Pinball` (SHA-1 `3F7B5699074B83FD713657CD94671F2156DBEDC4`)

## Tools used

`Ghidra`, `Ida`, `Visual Studio`

## What was done

* All structures were populated, globals and locals named.
* All subs were decompiled, C pseudo code was converted to compilable C++. Loose (namespace?) subs were assigned to classes.

## Known source ports

| Platform           | Author          | URL                                                                                                        |
| ------------------ | --------------- | ---------------------------------------------------------------------------------------------------------- |
| PS Vita            | Axiom           | <https://github.com/suicvne/SpaceCadetPinball_Vita>                                                        |
| Emscripten         | alula           | <https://github.com/alula/SpaceCadetPinball> <br> Play online: <https://alula.github.io/SpaceCadetPinball> |
| Nintendo Switch    | averne          | <https://github.com/averne/SpaceCadetPinball-NX>                                                           |
| webOS TV           | mariotaku       | <https://github.com/webosbrew/SpaceCadetPinball>                                                           |
| Android (WIP)      | Iscle           | https://github.com/Iscle/SpaceCadetPinball                                                                 |
| Nintendo Wii       | MaikelChan      | https://github.com/MaikelChan/SpaceCadetPinball                                                            |
| Nintendo 3DS       | MaikelChan      | https://github.com/MaikelChan/SpaceCadetPinball/tree/3ds                                                   |
| Nintendo DS        | Headshotnoby    | https://github.com/headshot2017/3dpinball-nds                                                              |
| Nintendo Wii U     | IntriguingTiles | https://github.com/IntriguingTiles/SpaceCadetPinball-WiiU                                                  |
| PlayStation 2      | Headshotnoby    | https://github.com/headshot2017/3dpinball-ps2                                                              |
| Sega Dreamcast     | Headshotnoby    | https://github.com/headshot2017/3dpinball-dc                                                               |
| MorphOS            | BeWorld         | https://www.morphos-storage.net/?id=1688897                                                                |
| AmigaOS 4          | rjd324          | http://aminet.net/package/game/actio/spacecadetpinball-aos4                                                |
| Android (WIP)      | fexed           | https://github.com/fexed/Pinball-on-Android                                                                |

Platforms covered by this project: desktop Windows, Linux and macOS.

[![Packaging status](https://repology.org/badge/tiny-repos/spacecadetpinball.svg)](https://repology.org/project/spacecadetpinball/versions)

## Plans

* ~~Decompile original game~~
* ~~Resizable window, scaled graphics~~
* ~~Loader for high-res sprites from CADET.DAT~~
* ~~Cross-platform port using SDL2, SDL2_mixer, ImGui~~ (now SDL3 and SDL3_mixer)
* Full Tilt Cadet features
* Localization support
* ~~Maybe: Support for the other two tables - Dragon and Pirate~~ (done in this fork: Dragon's Keep and Skulduggery)
* Maybe: Game data editor

## On 64-bit bug that killed the game

I did not find it, decompiled game worked in x64 mode on the first try.\
It was either lost in decompilation or introduced in x64 port/not present in x86 build.\
Based on public description of the bug (no ball collision), I guess that the bug was in `TEdgeManager::TestGridBox`

## License

The source code is available under the [MIT License](LICENSE), Copyright (c) 2020-2021 Andrey Muzychenko. The original game's data files — `PINBALL.DAT`, its sound and music files, `PINBALL.EXE`, Full Tilt!'s `.DAT` files and related assets — are not included or distributed by this project; use only files from a copy you own.
