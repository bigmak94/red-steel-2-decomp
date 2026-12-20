# Roadmap

The goal is a native PC and standalone-headset build of Red Steel 2 with stereo rendering, head tracking and tracked
controllers for the sword and the gun, running from the player's own copy of the game.

Six stages lead there. Stages 1 to 3 are decompilation work and are well under way. Stages 4 to 6 are the port and
have not started. Current counts for stages 1 and 2 are in [PROGRESS.md](PROGRESS.md); this page says what the work
is and where to start.

| Stage | State | What "done" means |
|---|---|---|
| 1. Game scripts decompiled | in progress | every function in `Ai2CppWiiFinal.rso` has source whose logic follows the original |
| 2. Engine, UI middleware and libraries decompiled | in progress | the same for the Ubisoft code in `main.dol`; libraries identified and replaced or imported |
| 3. Everything links from source | in progress | the RSO and `main.dol` rebuild byte-identical with all data defined in source |
| 4. PC platform layer | not started | the SDK functions the game calls exist on PC |
| 5. Native build | not started | the game runs flat on a PC monitor, built by a modern compiler |
| 6. VR | not started | OpenXR rendering, head and controller tracking, comfortable to play |

Stages 4 and 5 do not have to wait for stage 3 to finish. The platform layer can be built and tested against small
programs now, and the native build can start with the subsystems that already match.

## What is in the game

| Part | Where | Size | Plan |
|---|---|---|---|
| Game scripts (Ubisoft "SCR2CPP" output: player, enemies, weapons, missions) | `files/Ai2CppWiiFinal.rso` | 16,173 functions, 2.67 MB | decompile; VR input and camera changes go here |
| LyN engine and game core | `main.dol` 0x80004000-0x802A57E4 | about 11,900 functions, 2.5 MB | decompile |
| Magma UI middleware (menus and HUD) | `main.dol` 0x8038DCE4-0x8041E2D0 | about 4,500 functions, 578 KB | decompile; no public source exists |
| Ubisoft Wii system layer (HOME menu, disc errors, saves) | `main.dol` 0x80385988-0x8038DCE4 | 192 functions | understand, then replace |
| edgeAnim animation decompressor | `main.dol` 0x8041E2D0-0x8042216C | 16 KB | decompile |
| Nintendo RVL SDK, MSL C, runtime, MetroTRK | `main.dol` 0x802A57E4-0x80373B80 | about 3,500 functions | imported from public decompilations for names and behaviour; replaced on PC |
| libjpeg 7 | `main.dol` 0x80041C2C-0x8006558C | 336 functions | use libjpeg-turbo |
| Bink 1 video | `main.dol` 0x80373B80-0x80385988 | 126 functions | use FFmpeg's decoder |

Details: [MAIN_DOL_ENGINE_MAP.md](MAIN_DOL_ENGINE_MAP.md), [MAIN_DOL_LIBS_MAP.md](MAIN_DOL_LIBS_MAP.md).

## Stage 1: game scripts

Every packet has source. What remains:

- **Near misses (95 to 99%).** The logic is right and the difference is register or stack-slot order. This is the
  best place to start; [FIXER_GUIDE.md](FIXER_GUIDE.md) lists the usual causes and fixes.
- **Large functions that are approximate or missing**, such as `DebugMenu_Display`, the `RS2_Pawn_Player` movement
  and stab functions, `ShopManager_FirstInit` and the `SliceVolume` cut computation. They are listed at the top of
  [FOLLOWUPS.txt](FOLLOWUPS.txt). These matter for the port because they are gameplay.
- **Compiler-generated thunks** (`@N@12@...`) that appear by themselves once class layouts are right.
- **Logic review.** Matching uncovered real mistakes in first-pass code (inverted float comparisons, wrong
  constants, `.y` for `.z`). The ones that change behaviour are marked "Logic review" in FOLLOWUPS.txt and deserve
  a look from someone who knows the game.
- **Open compiler questions** in [DISCOVERIES.md](DISCOVERIES.md): the first debug string loading as
  `addi rX,rY,0` where the original has `mr`, the big model-table switches, and a possible inliner threshold
  difference for small vector helpers.

## Stage 2: engine, Magma and libraries

Every engine and Magma packet has had a first pass. What remains:

- **Follow-ups on functions below 90%.** The last third of the engine packets (waves 9 to 12: materials and
  textures, lights, particles, physics, script keyword tables, saves) has had the least attention. Subsystems that
  the port touches first should go first: renderer and render context (`render`, `K3D`), camera (`CAM`), input
  (`IO`), timing (`TIME`, `main`) and the 2D layer.
- **Paired-single math.** The engine's vector and matrix code uses the Wii CPU's two-float registers. Several of
  these functions are written with inline assembly to match. Each one needs a plain C equivalent beside it for
  the port.
- **Names.** About 5,450 of the 11,900 engine functions have names: the script API, plus names carried over from
  Raving Rabbids: Travel in Time, which runs on the same engine and has a public symbol map
  ([LYN_SYMBOLS_FROM_R4.md](LYN_SYMBOLS_FROM_R4.md)). The rest are still `fn_XXXXXXXX`. Checking and applying
  the remaining lower-confidence candidates is self-contained work that needs no matching skill.
- **Magma.** The Rabbids map has no Magma symbols, so names here come from strings and structure only. The big
  widgets, the handlers and the timing code are the weakest part.
- **SDK.** 344 source files were imported from public decompilations (Xenoblade, Super Mario Galaxy 2, the
  December 2009 SDK). With a relaxed checker 2,716 of 3,508 library functions match. The strict checker counts far
  fewer because data symbols and 75 function names are not applied in `config/RD2E41/symbols.txt` yet. Applying
  them is mechanical ([MAIN_DOL_SDK_IMPORT.md](MAIN_DOL_SDK_IMPORT.md)). KPAD and WPAD in this game are patch
  builds that no public decompilation has; MIX was skipped.
- **Not decompiled on purpose:** Bink (replaced by FFmpeg) and the internals of libjpeg (replaced by
  libjpeg-turbo). The three Ubisoft functions that wrap libjpeg do need decompiling.

## Stage 3: link everything from source

A function matching in isolation is not proof that the whole program is right. Linking from source is, and the port
needs it anyway because nothing may point into the original binary.

- **RSO.** The script module links completely from source. 154 of its 717 units are byte-identical including
  data and relocations, and are used in the normal matching build. The rest differ in data layout: string and
  constant order, vtable placement, statics. [RELINK.md](RELINK.md) describes the categories and
  [RELINK_WORKLIST.md](RELINK_WORKLIST.md) lists every unit with what is wrong.
- **main.dol.** Not started. The engine sources are checked function by function but are not part of the ninja
  build. This needs translation-unit boundaries in `config/RD2E41/splits.txt` (an estimate of 221 engine units
  exists in the engine map), the sources added to `configure.py` with the flag profiles from
  `tools/fmatch_flags.json`, and then the same data-ownership work as the RSO.
- **Symbols.** Remove the remaining `lbl_XXXXXXXX` externs from source by defining the data where it belongs.

## Stage 4: PC platform layer

The engine, the scripts and Magma call 521 SDK functions. That list is the porting surface; the full table is in
[MAIN_DOL_LIBS_MAP.md](MAIN_DOL_LIBS_MAP.md), section 5 and the appendix.

| Wii side | Functions | Plan on PC | Existing code to build on |
|---|--:|---|---|
| GX graphics | 122 | GX on a modern graphics API | [aurora](https://github.com/encounter/aurora) implements 114 of them over WebGPU |
| VI video | 15 | window and presentation | aurora has 4 |
| OS (threads, alarms, mutexes, time, cache, heaps, font) | 72 | host threads and timers | aurora has 17 |
| MTX | 13 | C versions | trivial |
| AX, MIX, AXFX audio | 83 | a new voice mixer with reverb, chorus and delay | none; SDL3 audio or miniaudio for output |
| KPAD, WPAD input | 62 | OpenXR actions and poses (keyboard and mouse for flat testing) | aurora has 21 |
| DVD, NAND, SC | 36 | host files, a save folder, a settings file | aurora has DVD and reads disc images |
| Bink | 21 | FFmpeg `bink` and `binkaudio` decoders | |
| libjpeg | 3 wrappers | libjpeg-turbo | |
| HBM, TRK, RSO loading, disc error screens | | dropped; the scripts are linked statically | |

Engine facts that shape this layer:

- Disc reads spin-wait on `DVDGetCommandBlockStatus` while calling an idle callback, through a 64 KB ring cache
  (`STD_b_IOReadFile`). The host version must not block the frame.
- The archives and every value the engine reads through its stream helpers are little-endian; the Wii code
  swaps them on load, so a little-endian host drops those swaps. Blocks that loaders copy as raw bytes
  (textures, vertex data, animation tracks, ADPCM sound) are in console formats and need a check per loader.
  [FILE_FORMATS.md](FILE_FORMATS.md) documents the archive container and the file layer;
  `python tools/bigfile.py` lists, verifies and extracts the archives.
- Rabbids Go Home shipped on PC with this engine, and a raw Ghidra dump of it is public. It is not matchable, but
  it shows how Ubisoft structured LyN's own PC platform layer.

Good first tasks: write the SDK surface as a set of headers the engine sources can compile against on PC; get a
single engine subsystem (math, strings, the file layer) compiling and unit-tested on x86-64.

## Stage 5: native build

- Compile engine, scripts and Magma with clang or MSVC for x86-64 and ARM64.
- Replace 32-bit pointer assumptions in structures that are loaded from disk or indexed by the script VM.
- Replace paired-single code and CodeWarrior intrinsics (`__fsel` and friends).
- Undo matching-only constructs: dummy classes with filler virtuals, `void*` parameters standing in for by-value
  structs, `volatile` loads, pragma tricks. Known cases are marked `PORT NOTE` in source and in FOLLOWUPS.txt.
- [PORT_ASSUMPTIONS.md](PORT_ASSUMPTIONS.md) is the inventory of all of the above: each pattern, how often it
  occurs, examples and the replacement. `python tools/port_scan.py` counts and lists them.
- First target: the game boots to the menu and plays a level on a monitor with keyboard, mouse or a gamepad.

## Stage 6: VR

- **Rendering.** An OpenXR session with stereo rendering. Per-eye view and projection enter through
  `K3D_RenderContext::SetProj` and `SetView`; there are 22 `GXSetProjection` call sites in the renderer to audit.
  Effects that assume one screen-space view (fog, post effects, the 2D layer) need checking per eye.
- **Frame timing.** The game gates a frame step on a 66.8 ms tick threshold and has a 250 ms stall watchdog
  (`src/LyN/TIME/`). A headset needs the simulation driven from the OpenXR frame loop at 72 to 120 Hz, which means
  finding everything that assumes a fixed step.
- **Camera.** Head pose has to be separated from aim. Today the camera scripts own both.
- **Sword and gun.** The game reads the Wiimote and MotionPlus through KPAD into a script layer
  (`RS2_Input_Wiimote_libs`) that recognises slashes and their direction. Either feed controller poses into that
  layer, or replace recognition with the tracked blade. The second is the reason to do this port, and it touches
  combat rules: parries, strong hits, finishers. [INPUT_SLASH_RECOGNITION.md](INPUT_SLASH_RECOGNITION.md)
  describes how recognition works today, who consumes it, and what a VR input layer has to supply.
- **HUD and menus.** Magma draws in screen space. It needs a world-space or head-locked surface and a pointer.
- **Comfort.** Smooth and snap turning, vignette, seated play, handedness. Dashes and finishers move the player
  and need care.
- **Targets.** PC VR first. Standalone headsets need ARM64 and a mobile-class renderer budget.

## Open questions

Worth a discussion thread each before anyone commits to an approach:

1. Port on top of aurora, or write a thinner layer aimed at this one engine?
2. Keep the game's fixed-step logic and interpolate for the headset, or re-time the simulation?
3. One-to-one sword physics, or gesture recognition from tracked poses that keeps the original combat balance?
4. How far must stage 3 go before the native build starts?
