# Virtua Tennis decomp

![decomp progress](badges/progress.svg?p=100.0&b=100.0&a=71&s=11)

**Explore this decomp project with [Shuriken Explorer](https://consolesplayingconsoles.github.io/dc-shuriken-explorer/) and see the game's models, skeletons, animations, textures, images, sounds, text and side-by-side C and assembly code directly in your browser.**

**A complete [dc-decomp-kickoff](https://github.com/consolesplayingconsoles/dc-decomp-kickoff)-based decompilation of the Dreamcast Virtua Tennis**. It builds and plays, in emulators and on a Dreamcast. No issues are known, please report any.

_**This is not a traditional, human-idiomatic decompilation.** It is structured and documented for AI consumption,
and its tooling is built for the automation and scale of that paradigm.
If needed, a human-idiomatic rewrite can start from it, as a fork or a new project.
This project constitutes a solid stepping stone for such a target: it contains equivalent C, the asset maps,
the Shuriken Explorer code and asset views, the build pipeline and the author's notes in [docs/engine.md](docs/engine.md)._

**This repository contains no game code or data.** You supply your own disc; [`setup.sh`](setup.sh) generates
everything game-derived on your machine, and `.gitignore` keeps it out of git.

## Build and run

This builds the game for the Dreamcast; the native Linux port is under [Ports](#ports).

You need: your own copy of the disc as a `.gdi` with its track files, Python 3 and Docker. **No Katana SDK is needed:** the build uses Hitachi's compiler, assembler and linker, which a script fetches (step 1). Your own SDK works too.
Docker must be running: the first build makes a small tools image and assembles every file (a few minutes). On Linux
x86_64 without Docker, `DC_LOCAL=1` runs the tools through `wibo` instead.

1. Get the compilers (once). The script checks each download and writes `SDK_PATH` into `.env`:

   ```
   python3 get_compilers.py ../compilers .
   ```

   To use your own Katana SDK instead, run `cp .env.sample .env` and set `SDK_PATH` in it.

2. Get the tools (once):

   ```
   git clone --branch "$(cat KICKOFF)" --depth 1 https://github.com/consolesplayingconsoles/dc-decomp-kickoff ../dc-decomp-kickoff
   ```

   ```
   mkdir -p tools && cp -R ../dc-decomp-kickoff/scripts/tools/. tools/
   ```

3. Read your disc and split the executable (once):

   ```
   make setup GDI="path/to/your disc.gdi"
   ```

4. Check the split rebuilds the original byte for byte (ends with `MATCH`):

   ```
   make
   ```

5. Build the game from the C into a copy of your disc:

   ```
   make disc GDI="path/to/your disc.gdi"
   ```

6. Play the `.gdi` in `build/disc-cbuild/` in a Dreamcast emulator, or on the console from an optical drive emulator (ODE), such as a GDEMU, from its SD card.

## Tools

They come from [dc-decomp-kickoff](https://github.com/consolesplayingconsoles/dc-decomp-kickoff), at the version in [`KICKOFF`](KICKOFF): step 2 of
[Build and run](#build-and-run) fetches them.

| To | Use |
|---|---|
| Build the game from the C | `make c`, `make disc` (`tools/8-build/`) |
| Check a change to the C | `python3 tools/sim/equiv.py src/<file>.c` |
| Trace a crash on the running game | `tools/9-runtime/` |
| Build the native port | `tools/10-port/` |
| Name a function | `python3 tools/common/rename.py` |
| Name a model, sound or picture | [`models.txt`](models.txt), then `tools/3-assets/model_map.py` |
| Read the progress | `make progress` |

## Ports

The game also runs natively on x86-64 Linux, and ports to other platforms are welcome: macOS, Windows, Android, the web or another console. The Linux one is the template, and a setup that other games can reuse belongs in [dc-decomp-kickoff](https://github.com/consolesplayingconsoles/dc-decomp-kickoff).

| Port | Platform | By |
|---|---|---|
| This repository | Linux (x86-64) | [consolesplayingconsoles](port/) |

## How it's built

The executable rebuilds byte for byte, one assembly file per function. Each function then has C that behaves like the original's code:
[`tools/sim/equiv.py`](tools/sim/equiv.py) runs both on test cases and compares every register and memory write the original makes.
[`docs/equivalent.md`](docs/equivalent.md) lists the evidence per function. The game is built from that C (`make c`), laid out where the
original code was, keeping the original's data and library code at their addresses. Names come from signature matching against the SDK's
libraries and from reading the code.

It was made with [dc-decomp-kickoff](https://github.com/consolesplayingconsoles/dc-decomp-kickoff), whose skill describes the steps and how equivalence is checked. [`AGENTS.md`](AGENTS.md) has
this repo's own rules.

[![A Dev Used Claude to Rebuild Crazy Taxi. No Source Code. A video by Claudius Papirus on how a decomp like this one works](https://img.youtube.com/vi/dyJl3t4HluM/hqdefault.jpg)](https://www.youtube.com/watch?v=dyJl3t4HluM&t=108s)

A video on how a decomp like this one works, by Claudius Papirus. It covers the Crazy Taxi decomp, made the same way. The link starts at 1:48, where it reaches Crazy Taxi.

## Supported version

| | |
|---|---|
| Release | Virtua Tennis (USA), MK-51054, V1.001, 2000-06-08, NTSC-U |
| `1ST_READ.BIN` | 2,084,052 bytes, SHA-1 `a89bfbe56503d6fce48f56615eb5a8565a0c61fb` |
| Linked at | `0x8C010000` |
| SDK era | Katana R10.1 (Release 11) libraries, built 1999 to Mar 2000 (Shinobi 1.68, 25 of 30 library builds match R10.1/R11b; ADXT 5.66 is R9 only) |

Other releases are different builds: [`setup.sh`](setup.sh) refuses them rather than produce a broken split.

## Progress

<!-- progress -->
```
TOTAL TEST COVERAGE           71.1%  the instructions the cases ran, of all instructions, over the 3914 functions that can be C; the 3913 functions that reached the check are measured, the others count 0
FUNCTIONS LEFT  (100.0% complete) 1  of the 3914 functions that can be C (1 with no C form are counted apart)
BYTES LEFT    (100.0% complete) 454  of 1033102 bytes of code that can be C
FUNCTIONS                            
  unnamed                       592  functions still called FUN_... (592 of 4084)
  Not written C                   0  0 bytes
  Written C with errors           0  0 bytes
  Not drawn                       1  454 bytes
  Drawn with errors               0  0 bytes
  Checked with errors             0  0 bytes
  No C form                    0.0%  an instruction or a register convention with no C form
  documented                  81.8%  3341 named functions in docs/*.md
SDK                                  
  with C                      94.3%  1980 of 2099
  object code only             5.6%  118 of 2099
  not done                     0.0%  1 of 2099
  no C form                    0.6%  an instruction or a register convention with no C form
  hardware (from total)       28.6%  603 of 2111
GAME ASSETS (EXTRA)                  
  models named                23.3%  874 of 3745 models: a name, or a named table or collection
  characters named           100.0%  18 of 18 characters (note rules)
  sounds named                 3.2%  49 of 1546 sounds (sound rules)
  tables named                 2.5%  20 of 801 model tables (table rules)
```
<!-- /progress -->

Updated on every commit by `tools/hooks/pre-commit` (enable once per clone:
`git config core.hooksPath tools/hooks`).

## What is here

**Instructions for agents and people working on the decomp**

| path           | what                                                                                                                                               |
|----------------|----------------------------------------------------------------------------------------------------------------------------------------------------|
| [AGENTS.md](AGENTS.md)    | The steps this decomp follows, and the per-function loop: Equivalent first, Matching as the bonus. The tools to try at step 6 are listed there |
| [KICKOFF](KICKOFF)      | The version of dc-decomp-kickoff this repo follows                                                                                                 |
| [.recomp.json](.recomp.json) | The project's metadata (game, version, status, approach) in the recomp.fyi format                                                                  |

**Documentation**

| path                             | what                                                                                                                                                   |
|----------------------------------|--------------------------------------------------------------------------------------------------------------------------------------------------------|
| [README.md](README.md)                      | This file                                                                                                                                              |
| [docs/engine.md](docs/engine.md) | The author's notes: the particularities of this game's code and data, and what was learned                                                             |
| [docs/equivalent.md](docs/equivalent.md)             | The evidence for each Equivalent function (written by `tools/sim/equiv.py`)                                                                                |
| text-map/                      | (generated) The executable's strings, how much text each disc file holds, and every image file (`images.tsv`): counts and lists to read, not a verdict |

**The functions and their names**

| path                       | what                                                                                                                                    |
|----------------------------|-----------------------------------------------------------------------------------------------------------------------------------------|
| [functions.txt](functions.txt)            | Every function: address, size, name (`FUN_<addr>` = not named yet). The source of truth for boundaries; [asm/](asm/) is generated from it     |
| [globals.txt](globals.txt)              | Named globals: address and the original name                                                                                            |
| [symbols.txt](symbols.txt)              | Addresses the C units use that no file defines yet (RAM, data inside asm)                                                               |
| [sdk.txt](sdk.txt)                  | The bundled Sega SDK's code (for `tools/progress.py`)                                                                                   |
| [models.txt](models.txt), [model-map/](model-map/) | What is known about the game's 3D models: tables whose layout is understood (read by `tools/3-assets/model_map.py`), and the map built from them |
| [BASE](BASE)                     | Link address                                                                                                                            |

**The C**

| path | what |
|---|---|
| [src/](src/) | The game's C: Equivalent files (checked by `tools/sim/equiv.py` and built by `make c`, not by `make`; the `gen_*.c` files were written by `tools/5-generated/gen_equiv`) and matching C units (built by both) |
| [sdk/](sdk/) | The library functions' C, one folder per library |
| [partial/](partial/) | Drafts: C that was written but did not pass the check, counted apart from done |
| [sdk-verified.txt](sdk-verified.txt) | Library functions whose bytes the SDK source you supplied reproduces (written by `tools/5-generated/sdk_source.py`) |
| [sdk-headers/](sdk-headers/), [sdk-patches.txt](sdk-patches.txt) | The SDK headers and the changes to the supplied sources that `tools/5-generated/sdk_source.py` needs |

**The proof**

| path | what |
|---|---|
| [tests/<file>/<function>.json](tests/) | The test cases of each function |
| [tests/equivalent.txt](tests/equivalent.txt) | The functions found Equivalent |
| [badges/](badges) | The progress badge, written by `tools/progress.py`: `progress.svg`. It also shows the statuses of [status.txt](status.txt) that have three marks (BUILDS FROM C, BOOTS TO MENU, PLAYABLE, STABLE) as a grid, Flycast, Dreamcast and Native (a column once its BUILDS FROM C is ticked), ticked, crossed, or a question mark where not tested yet (`[?]`); each needs the ones above it in its column |

**Scripts and tools**

| path | what |
|---|---|
| [get_compilers.py](get_compilers.py) | Fetch Hitachi's compilers, checked by hash, so no SDK is needed |
| [setup.sh](setup.sh) | Extract and verify your executable, generate [asm/](asm/), [text-map/](text-map/) and [model-map/](model-map/) |
| [Makefile](Makefile) | The build commands: `make setup`, `make`, `make c`, `make disc`, `make progress` |
| [build.sh](build.sh) | Assemble, link, convert, compare with your original |
| [disc.sh](disc.sh) | Build a playable disc image of your version (files you put under `disc/`) |
| [textures.sh](textures.sh) | Optional: every standard texture on one page, to look through |

What the build writes locally (`tools/`, `asm/`, `build/`, `state/`, `sdk-source/`, your executable) is git-ignored: [Build and run](#build-and-run) makes it.

## Model map

[`model-map/game.dcgs`](model-map/game.dcgs) lists every model, sound and picture the tools recognise in the disc, by name and address. [`models.txt`](models.txt) holds what is known about the game's models. How the map is made is in the kickoff's [3-assets tools](https://github.com/consolesplayingconsoles/dc-decomp-kickoff/blob/main/scripts/tools/3-assets/README.md).

## Legal

A fan project: Virtua Tennis taken apart, function by function, to understand how a much loved game works.

- **What was made here.** The tools, the test cases that check the C, and the documentation are the work of consolesplayingconsoles.
- **Credit, never profit.** If you use this decomp, please say where it came from and link to this repository and to [dc-decomp-kickoff](https://github.com/consolesplayingconsoles/dc-decomp-kickoff), whose tools it was made with, and don't make money from
  it or from anything built on it.
- **Your own decomps are yours to share.** Made one of another game with
  [dc-decomp-kickoff](https://github.com/consolesplayingconsoles/dc-decomp-kickoff)? Share it, as long as it holds none of the game's data.
- **The game is not here.** No executable, disc image or assets: the build reads them from your own disc. Please don't post or ask for them.
- **Not the original source.** The C was reverse engineered from the executable and contains none of the developer's code.
- **No SDK is in this repository.** The build fetches the compilers, or uses your own Katana SDK.

All credit for the game goes to the team that made it. Virtua Tennis and its publisher's trademarks belong to their owners, and this project
is not affiliated with or endorsed by them.

## Acknowledgements

| Who | For |
|---|---|
| **MatyMeatBoy** | Reported that the player select cursor's C was wrong where it steps over cells another player holds (`selCursorInput`, `selCursorInputB`), with the cause and a correct fix ([#3](https://github.com/consolesplayingconsoles/virtua-tennis-decomp/pull/3)). |

## About the author

📸 **Instagram:** [@consolesplayingconsoles](https://www.instagram.com/consolesplayingconsoles/)

🔗 **Everything else:** [consolesplayingconsoles.com](https://consolesplayingconsoles.com)

### Related projects

| Project | What it is |
|---|---|
| 🔍 **[Shuriken Explorer](https://consolesplayingconsoles.github.io/dc-shuriken-explorer/)** | See the game's models, animations, textures, sounds, text and code in your browser |
| 📚 **[SDK decomp guide](https://github.com/consolesplayingconsoles/dc-sdk-decomp-guide)** | An index of work on the SDK code Dreamcast games link, with a guide |
| 🌐 **[consolesplayingconsoles.com](https://consolesplayingconsoles.com)** | News, mods and patches |

### Sibling decompilations

Other Dreamcast games decompiled with [dc-decomp-kickoff](https://github.com/consolesplayingconsoles/dc-decomp-kickoff), the same way as this one.

| Game | Status |
|---|---|
| [Crazy Taxi](https://github.com/consolesplayingconsoles/crazy-taxi-decomp) | Complete |
| [Jet Set Radio](https://github.com/consolesplayingconsoles/jet-set-radio-decomp) | Complete |
| [Zombie Revenge](https://github.com/consolesplayingconsoles/zombie-revenge-decomp) | Complete |
