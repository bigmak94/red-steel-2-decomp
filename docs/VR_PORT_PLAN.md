# Red Steel 2 native VR port - roadmap

Goal: a native PC / standalone-headset build of Red Steel 2 with OpenXR stereo rendering, 6DoF head
tracking and tracked controllers driving the sword and gun, running from the player's own game files.

## What the binary contains

| Part | Range / file | Size | Port strategy |
|---|---|---|---|
| Game scripts (SCR2CPP) | `files/Ai2CppWiiFinal.rso` | 16,173 fns, 2.67 MB | decompiled (see PROGRESS.md); recompile for PC; VR input/camera changes go here |
| LyN engine + game core | main.dol 0x80004000-0x802A57E4 (minus libjpeg) | ~2.5 MB | decompile (behaviour-verified against asm; byte-match where cheap) |
| libjpeg 7 | 0x80041C2C-0x8006558C | | use real libjpeg / libjpeg-turbo (engine calls 3 Ubisoft wrappers) |
| Runtime, MSL C, MetroTRK | 0x802A57E4-0x802BE094 | | host C/C++ runtime; drop TRK |
| Nintendo RVL SDK 0x4302_145 (Feb 2009) + HBM, IPC, KPAD, MEM, MIX, MTX | 0x802BE0A0-0x80373B74 | | platform layer: 521 functions called (GX 122, OS 72, AX/MIX/AXFX 83, KPAD 51, ...); aurora covers most of GX + DVD + WPAD |
| Bink 1 | 0x80373B80-0x80385988 | | FFmpeg Bink decoder |
| Ubisoft Wii system layer (HOME, reset, disc errors, saves) | 0x80385988-~0x8038DCE4 | | replace in the platform layer |
| Ubisoft "Magma" UI middleware | ~0x8038DCE4-0x8041E2D0 | 578 KB | decompile (no public source) |
| edgeAnim animation decompressor | 0x8041E2D0-0x8042216C | 16 KB | decompile |

Details: `docs/MAIN_DOL_ENGINE_MAP.md`, `docs/MAIN_DOL_LIBS_MAP.md` (written by the stage 1 agents).

## Stages

The stage list below is the original working plan. The public version, with current status and the remaining
work per stage, is [ROADMAP.md](ROADMAP.md).

1. **Infrastructure** (done)
   - engine compiler/flags, `src/LyN/` layout, fmatch for DOL functions, Haiku guide `docs/MAIN_DOL_GUIDE.md`,
     work packets `build/packets_dol.json`
   - SDK / library identification against public Wii decomps (Super Mario Galaxy, Wii Sports, Mario Kart Wii),
     porting surface = SDK functions called by the engine
   - RSO relink from source with TU splits (`relink` branch, `docs/RELINK.md`)
   - script module round 7: logic fixes on the weakest (< 80%) and missing functions
2. **Engine decompilation** (first pass done, follow-ups in progress): Haiku agents on easy packets, Opus on hard ones; VR-relevant subsystems first
   (main loop/timing, renderer, camera, input, 2D/HUD), then the rest. Periodic symbol-renaming passes into config/.
3. **Source owns its data**: strings, tables, vtables and statics defined in source (relink proves it),
   for both the RSO and the engine.
4. **Platform layer**: reimplement the SDK porting surface on PC: graphics (GX on a modern API), file system
   (DVD/NAND on host files), audio (AX), input (WPAD/KPAD from OpenXR controllers), OS (threads, time, heaps).
   Archives and stream-read values are little-endian (the Wii code swaps on load); raw blocks in console
   formats need a check per loader (docs/FILE_FORMATS.md).
5. **Native build**: compile engine + scripts for x86-64 / ARM64 with a modern compiler; fix PowerPC-isms
   (paired-single intrinsics, 32-bit pointer assumptions in data structures, alignment, endianness).
6. **VR**: OpenXR session and stereo rendering in the renderer; per-eye projection from the headset;
   head pose decoupled from aim in the camera scripts; controller poses fed into the Wiimote/MotionPlus script
   layer (`RS2_Input_Wiimote_libs`, slash recognition) or replacing it with 1:1 sword tracking; world-space HUD;
   comfort options; frame timing at 72-120 Hz.

## Engine facts found while decompiling (VR-relevant)

- Main loop (`main`, src/LyN/main/main_800068C0.cpp): never-returning `for(;;)`: universe step `fn_8006CD08`,
  `RVL_Home::ProcessHomeMenu`, `fn_80385F80`, input-state poll `fn_80006C7C`, K3D callback flush `fn_80006D0C`;
  K3D frame calls `Render_BeginNonEngineScene`, `BeforeNonEngineFrame`, vtable slot 6 (frame).
- Timing (src/LyN/time/time_800065A0.cpp): TIME tick = timebase/4 per 1000 ms (60.75 MHz). `fn_800065A0` gates
  a frame step on elapsed OSGetTick (66.8 ms threshold, first call forced); `fn_800066B8` is a 250 ms stall
  watchdog. A VR build must drive frames from the OpenXR frame loop (72-120 Hz) instead.
- Render context: `K3D_RenderContext::SetProj(Matrix44, Matrix44)` / `SetView(Matrix44)` / `SetScissor` are where
  per-eye projection and view matrices get injected; 22 GXSetProjection callers at 0x8020BC80-0x8021E3C0.
- Disc I/O: `STD_b_IOReadFile` spin-waits on DVDGetCommandBlockStatus calling an idle callback (lbl_8054DCE0);
  64 KB ring cache; the platform layer needs a non-blocking host equivalent.
- Fog: K3D fog mode = 2 unless end - start <= 0 (then 0).

## Matching workarounds the native build must undo

Some functions only byte-match through constructs that are wrong or fragile on another compiler / 64-bit target:
dummy classes with filler virtuals to hit a vtable slot, `void*` parameters standing in for by-value structs,
`volatile` loads, `#pragma` tricks, macros aliasing statics, 32-bit pointer/`long` casts. `docs/FOLLOWUPS.txt`
lines marked PORT NOTE list known cases; before the native build, grep for these patterns and replace them with
the natural form (usually given in a comment next to the function).

## Rules that carry over

- `docs/AGENT_GUIDE.md`, `docs/FIXER_GUIDE.md`, `docs/DISCOVERIES.md` hold the matching knowledge.
- Behaviour changes found while matching go to `docs/FOLLOWUPS.txt`.
- Up to ~10 concurrent agents; `autoperm.py --jobs 2`; checkpoint commit after each wave; never change
  config/ or run ninja in the main tree while fixer agents are running.
