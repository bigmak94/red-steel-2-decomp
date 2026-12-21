# Red Steel 2 decompilation and VR port

A work-in-progress decompilation of **Red Steel 2** (Wii, 2010, USA version `RD2E41`), with the aim of a native
PC and VR port.

Red Steel 2 was designed around one-to-one sword tracking with Wii MotionPlus, which makes it a natural fit for
tracked VR controllers. To get there, the game's code is first turned back into C++ that compiles to the same
machine code as the original, which proves the source is right. It can then be rebuilt for other platforms.

**[Project site: progress, remaining work and the work list](https://bigmak94.github.io/red-steel-2-decomp/)**

This repository contains **no game assets and no original binaries**. You need your own copy of the game to build
or verify anything.

## Status

<!-- progress:start -->
Measured 2026-12-21 at commit `173af67`:

| Part | Functions | Written | Exact | Exact, by code size |
|---|--:|--:|--:|--:|
| Game scripts (Ai2CppWiiFinal.rso) | 16,173 | 99.9% | 98.6% | 91.9% |
| LyN engine + game core (main.dol) | 11,914 | 100.0% | 94.7% | 77.0% |
| Magma UI, Wii system layer, edgeAnim (main.dol) | 4,723 | 100.0% | 93.2% | 65.3% |
| Nintendo SDK, MSL, runtime, libjpeg (main.dol) | 3,509 | 52.7% | 31.6% | 26.4% |
| Bink 1 video (main.dol) | 126 | 0.0% | 0.0% | 0.0% |
| **Total** | **36,445** | **95.1%** | **89.9%** | **73.7%** |
<!-- progress:end -->

A function is *exact* when the code compiled from this repository is identical to the original, instruction for
instruction. *Written* means source exists and compiles. Full breakdown, including every work packet that still has
open functions: [docs/PROGRESS.md](docs/PROGRESS.md).

What that means in practice:

- **Game scripts** (player, enemies, weapons, missions): nearly all matching. The module already links entirely
  from source, and 154 of its 717 units are byte-identical including their data.
- **Engine** (LyN) and **UI middleware** (Magma): every function has had a first pass. Many are close but not
  exact, and most engine functions do not have real names yet.
- **Libraries** (Nintendo SDK, C runtime, libjpeg): imported from public decompilations for names and behaviour.
  They get replaced on PC and do not need to match.
- **The port itself**: not started. See the roadmap.

## Roadmap

| Stage | State |
|---|---|
| 1. Decompile the game scripts | in progress |
| 2. Decompile the engine, the UI middleware and the libraries | in progress |
| 3. Link everything from source, with all data defined in source | in progress (scripts link; main.dol not yet) |
| 4. PC platform layer: graphics, audio, input, files, video | not started |
| 5. Native build for x86-64 and ARM64 | not started |
| 6. VR: OpenXR rendering, head tracking, tracked sword and gun | not started |

[docs/ROADMAP.md](docs/ROADMAP.md) describes what is left in each stage and where to start.
[docs/VR_PORT_PLAN.md](docs/VR_PORT_PLAN.md) has the engine facts that matter for VR.

## Contributing

Help is welcome on both halves: matching decompilation, and the port (graphics, audio, OpenXR, build systems).
You do not need decompilation experience for the port tasks, the naming tasks or the logic review.

1. [docs/SETUP.md](docs/SETUP.md): build the project and run the per-function checker.
2. [CONTRIBUTING.md](CONTRIBUTING.md): rules, how work is divided into packets, how to claim one.
3. The [issue tracker](https://github.com/bigmak94/red-steel-2-decomp/issues): one tracking issue per area and
   one issue per port task.

Quick look at the workflow:

```sh
python configure.py --dtk tools_bin/dtk.exe && ninja      # rebuilds the original files byte for byte
python tools/packets_dol.py --show D0131                  # a unit of work: files and functions
python tools/fmatch.py asm fn_8003B650                    # original assembly of a function
python tools/fmatch.py check src/LyN/MTH/MTH_8003A620.cpp -q   # compile and score every function in a file
```

## Layout

| Path | Contents |
|---|---|
| `src/Ai2CppWiiFinal/` | game scripts, one file per class (`Ai2CppWiiFinal.rso`) |
| `src/LyN/` | LyN engine and game core, by subsystem (`main.dol`) |
| `src/Magma/` | Magma UI middleware, Ubisoft's Wii system layer, edgeAnim (`main.dol`) |
| `src/sdk/`, `include/sdk/` | Nintendo SDK, MSL, runtime, MetroTRK, libjpeg, imported from public decompilations |
| `include/` | project headers |
| `config/RD2E41/` | symbols, splits and hashes for decomp-toolkit |
| `tools/` | checker (`fmatch.py`), packet tables, progress tally, relink tools |
| `docs/` | guides, maps of the binary, roadmap, and the project site |

## Documentation

| | |
|---|---|
| [PROGRESS](docs/PROGRESS.md) | current numbers and open work packets |
| [ROADMAP](docs/ROADMAP.md) | what is left, stage by stage |
| [VR_PORT_PLAN](docs/VR_PORT_PLAN.md) | port strategy per part of the binary, engine facts for VR |
| [AGENT_GUIDE](docs/AGENT_GUIDE.md), [FIXER_GUIDE](docs/FIXER_GUIDE.md) | how to match game-script functions |
| [MAIN_DOL_GUIDE](docs/MAIN_DOL_GUIDE.md), [MAIN_DOL_ENGINE_MAP](docs/MAIN_DOL_ENGINE_MAP.md) | how to work on the engine, and what lives where |
| [MAGMA_SETUP](docs/MAGMA_SETUP.md) | the UI middleware |
| [MAIN_DOL_LIBS_MAP](docs/MAIN_DOL_LIBS_MAP.md), [MAIN_DOL_SDK_IMPORT](docs/MAIN_DOL_SDK_IMPORT.md) | libraries in the binary, the SDK porting surface, PC replacements |
| [DISCOVERIES](docs/DISCOVERIES.md) | compiler behaviour and matching recipes learned so far |
| [RELINK](docs/RELINK.md) | linking the script module from source |
| [LYN_SYMBOLS_FROM_R4](docs/LYN_SYMBOLS_FROM_R4.md) | engine names carried over from another game on the same engine |
| [FOLLOWUPS](docs/FOLLOWUPS.txt) | known gaps, logic to review, port notes |
| [FILE_FORMATS](docs/FILE_FORMATS.md) | the game's archives and the engine's file layer (`tools/bigfile.py`) |
| [PORT_ASSUMPTIONS](docs/PORT_ASSUMPTIONS.md) | what breaks on a 64-bit little-endian target (`tools/port_scan.py`) |
| [INPUT_SLASH_RECOGNITION](docs/INPUT_SLASH_RECOGNITION.md) | how a Wii Remote swing becomes a slash, stab or parry today |

## How this was made

Most of the first pass was written by AI coding agents (Claude) working packet by packet against the
per-function checker, with every result verified by compiling it and comparing it with the original. The guides in
`docs/` are the instructions those agents followed, which is why they are written as instructions. They work for
people too.

## Credits and references

- Built on [decomp-toolkit](https://github.com/encounter/decomp-toolkit) and its project template, with
  [objdiff](https://github.com/encounter/objdiff) for diffing.
- SDK and runtime sources and headers come from public decompilation projects:
  [xbret/xenoblade](https://github.com/xbret/xenoblade), SMGCommunity's Super Mario Galaxy 2 decompilation, and
  the December 2009 RVL SDK decompilation by robojumper. `src/sdk/MANIFEST.tsv` lists the origin of every file.
- libjpeg 7 is from the Independent JPEG Group. The Bluetooth stack headers are under the Apache 2.0 licence
  (see `include/sdk/rvl/revolution/bte/NOTICE`).
- Engine function names were carried over from the symbol map published by the
  [Raving Rabbids: Travel in Time decompilation](https://github.com/Sblorgotech/rabbids4).
- [aurora](https://github.com/encounter/aurora) is the planned starting point for graphics on PC.

## Legal

This is a fan project for preservation and interoperability. It is not affiliated with or endorsed by Ubisoft or
Nintendo. Red Steel is a trademark of Ubisoft. The project's own work is released under CC0 (see `LICENSE`);
imported library code keeps the licence of its source.
