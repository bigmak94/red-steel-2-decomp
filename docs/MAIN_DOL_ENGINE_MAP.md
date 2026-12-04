# main.dol engine map (LyN + game core, 0x800065A0-0x802A57E4)

Generated 2026-12-04 by `tools/dol_map.py` (machine-readable: `build/dol_map.json`, per function: estimated TU,
subsystem, callees, SDK calls, strings, float / paired-single counts). Library ranges come from
`docs/MAIN_DOL_LIBS_MAP.md` (SDK agent). All addresses are main.dol virtual addresses.

## 1. What is in the range

| Part | Range | Functions | Notes |
|---|---|---|---|
| `.init` (startup, `__start`, memcpy/memset of the boot code) | 0x80004000-0x800062A4 | - | runtime, not engine |
| **LyN engine + game core** | 0x800065A0-0x802A57E4 | 11 906 | this map; work packets in `build/packets_dol.json` |
| libjpeg 7 (inside the engine range) | 0x80041C2C-0x8006558C | 336 | compiled with the engine flags; use the real libjpeg, no packets |
| Runtime (strlen, __va_arg, global dtors, new/delete, exceptions) | 0x802A57E4-0x802A6120 | 23 | not engine (it is the only code with exception tables) |

Outside the scope of this map but Ubisoft code that the port also needs (see MAIN_DOL_LIBS_MAP.md):
**UBI-WiiSys** 0x80385988-0x8038DCE4 (192 fns, called from `main`), **MaGMa** menu/HUD middleware
0x8038DCE4-0x8041E2D0 (4 505 fns, C++ with STL, renders through GX; `[MaGMa]` strings, `MGM_*`), **edgeAnim**
0x8041E2D0-0x8042216C. They are linked after the SDK, use the same compiler flags as the engine
(they share the engine's pooled `.sdata2` constants), and are NOT covered by the current packets.

## 2. How the engine is organised

* Only ~460 engine functions have real names: the **script API** (`XXX_..._C`, exported to the RSO through
  `LynWiiRetail.sel`) and the SCR2CPP glue (`SCR_go_*`, `SCR2CPP_*`). Everything else is `fn_XXXXXXXX`.
* The script API lives in per-module "API files" (`0x8007762C-0x80187400`): each `_C` function is followed by
  its **script-VM native** (`char* native(char* pc)`: pops its arguments, calls the `_C` function, pushes the
  result, returns `pc + 4`). Small `_C` functions are inlined into the native. The VM stack is
  `lbl_8054DE18` (data), `lbl_8054DE1C` (slot pointers), `lbl_8054DE20` (byte top), `lbl_8054DE24` (slot count);
  pop: `fn_8007E2C0` (long), `fn_8007F238` (float), `fn_8007E678` (vector*), `fn_80090490` (OBJ*);
  push: `fn_8007E434` (long), `fn_8007F298` (float), `fn_8007F080` (vector).
* The implementation behind the `_C` functions is in the module ranges below (the API layer calls into it).
* Engine globals: `lbl_8054DD84` = the "universe" (big world object: camera views at +0x77B4 stride 0xA4,
  `fn_800829C0(universe, id)` returns a view); many subsystems hang off it.
* Translation units: only 23 TUs have a static initializer (dtk split the code at those), the rest is one block
  per dtk object. `dol_map.py` estimates **221 TUs** from: sinit positions, duplicated string literals (a TU stores
  each literal once), gaps that no nearby call crosses (TU-local helpers are only called from their TU),
  script-API family changes, and library ranges. Float constants are NOT usable: the engine, WiiSys and MaGMa
  share ONE pooled copy of every float/double constant in `.sdata2` (0x8054F040-0x80550100; e.g. 0.0f is
  `lbl_8054F060`, the int->float magic is `lbl_8054F068`), while each SDK TU has its own. TU estimates are
  approximate: treat them as "files", not as proven object boundaries.

## 3. Subsystems by address (coarse, from `build/dol_map.json` regions)

`API:X` = script-API file of module X (`_C` functions + natives). Counts are functions.

| Range | Subsystem | Fns | Evidence / contents |
|---|---|---|---|
| 0x800065A0-0x800068C0 | timing helpers | 4 | `OSGetTick` -> ms (0x800065A0, 0x800066B8) |
| 0x800068C0-0x80007488 | **main** | 19 | `main` 0x80006D40 (VIInit, SCInit, DVD, boot, main loop, reset); sinit 0x8000744C |
| 0x80007488-0x80010AF8 | ? (core containers/utilities) | 137 | many tiny accessors; asm vector code (`_savegpr`) |
| 0x80010AF8-0x80011680 | MTH core (vector / matrix) | 72 | `fn_80010CE0` vec sub, `fn_80015FD4` scale ... |
| 0x80011680-0x800198FC | TOO (tools, `[TOOdynpool]` memory pools) | 185 | pool allocators |
| 0x800198FC-0x80022608 | SAV / save data | 184 | `[SAV]`, `slt_%d_%d.sav` |
| 0x80022608-0x8002E0D0 | **IO** (input + OS threads/mutex wrappers) | 335 | KPAD/WPAD callers, input thread |
| 0x8002E0D0-0x8003249C | CFG / loading (`[ConFiG]`, `[Loading]`, `[BIGfile]`) | 89 | `LOA_pt_KeySearchRealAddress` 0x800321D0 |
| 0x8003249C-0x8003CE48 | MTH (float/vector library) + string/sprintf wrappers (0x8003C0FC strlen, 0x8003C590 sprintf, 0x8003C61C swprintf) | 209 | |
| 0x8003CE48-0x8003FCEC | TIME + DVD file layer, `memcpy`/`memset` 0x8003F964 | 88 | OSGetTime, DVDFastOpen/DVDReadAsyncPrio |
| 0x8003FCEC-0x80041C2C | **memory** (heaps) + SCR VM start | ~30 | arena init 0x8003FE20, alloc `fn_800400DC`, free `fn_800403C4` |
| 0x80041C2C-0x8006558C | libjpeg 7 (library) | 336 | excluded |
| 0x8006558C-0x8006A8B8 | file / NAND | 104 | NANDOpen/Read 0x80066734 |
| 0x8006A8B8-0x8007123C | ViD (engine core, `[ViD]`) | 99 | |
| 0x8007123C-0x8007762C | WOR (world) | 106 | `[WORld]` |
| 0x8007762C-0x80187400 | **script API files** | ~3 300 | ViD, SCR, IO, K3D, RAY, COB, ACT, SND, TBL, DYN, EVE, OBJ, CAM, COLOR, DBG, MTH, SAV, TIME, SKL, TXG, TXT, VIS, ZDE, WOR, MDF, LIG, STR, SNL, SCR2CPP glue, VIF, GRID, MGM, MAT/MATANIM, GBV (interleaved with module code: LOO 0x800BA918, PAR 0x800C4B18, GRID 0x8016AF30, BVO 0x801755C8) |
| 0x80139810-0x8015D890 | math-heavy module (collision / physics?) | 389 | PSMTX/PSVEC callers |
| 0x80187400-0x801A7C78 | EVE (events / cut-scenes, `[EVE]`, `[SDP]`) | 402 | |
| 0x801A7CF0-0x801B5298 | render (scene) | 383 | |
| 0x801B5298-0x801B7AF0 | SUB (subtitles) + SND | 64 | `[SUB]` |
| 0x801B7AF0-0x801CF26C | math-heavy module (animation / particles?) | 517 | |
| 0x801D2F3C-0x801EC244 | **audio** (SND / AX layer) | 551 | `AXInit` 0x801E43F8, alarms |
| 0x801EC244-0x8022C364 | **renderer** (K3D scene, materials, GX emission) | 1 016 | GXSetProjection/GXLoadPosMtxImm callers |
| 0x8022C5A0-0x80265A6C | renderer + math (shaders, lights, mesh) | 700 | |
| 0x80265A6C-0x80271370 | K3D core | 182 | `[K3D]` |
| 0x8026F1BC-0x802739B4 | Ubisoft Bink player (`[Bink]`) | | calls the Bink library at 0x80373B80 |
| 0x80271370-0x802A57E4 | **K3D Wii back-end** (video, frame buffers, GX init, 2D) | 850 | `K3D_init_WII.cpp` |

The `math` label means "calls the SDK MTX/VEC library a lot"; those blocks still need a real name.

## 4. VR-relevant locations

| Topic | Where | What |
|---|---|---|
| Entry / main loop | `main` 0x80006D40 | VIInit, SCInit, DVD auto-fatal, engine init (0x8003DDE0, 0x80385D5C WiiSys), loop with state switch (`fn_800073C0`, `fn_800073FC`), reset/return-to-menu (`OSGetResetCode`) |
| Frame timing | 0x800065A0 / 0x800066B8 (OSGetTick ms clock); TIME module 0x8003CE48 (OSGetTime 0x8003DDF0, 0x8003DE20); script `TIME_*_C` 0x800F4AC0; real-time clock `fn_800279B0` | dt/factor globals `lbl_8054DBAC` (`TIME_Get_C`), `lbl_8054DBB8` (`TIME_GetDT_C`) |
| Video mode | 0x80297510 (SCGetAspectRatio, progressive, EuRgb60, VIGetDTVStatus -> GXRenderModeObj), 0x802974AC (VIConfigure) | |
| GX init / present | 0x802979A4 (GXInit, GXCopyDisp, VISetNextFrameBuffer), 0x802988C8 (end of frame: GXCopyDisp, VIWaitForRetrace), **0x802986F0** (VI post-retrace callback: frame-buffer swap, decompiled), 0x802955F4 / 0x80295B40 (draw-sync, retrace callbacks, K3D init) | replace with the OpenXR swapchain submit |
| Projection / viewport | GXSetProjection callers 0x8020BC80-0x8021E3C0 (22) and 0x80294xxx-0x80299214; GXSetViewport 0x80217F84, 0x8021DEB0, 0x80296FC0, 0x80297C28, 0x80299214; 2D ortho (C_MTXOrtho) 0x8021839C, 0x8021DEB0, 0x8021E3C0, 0x80294794, 0x80295754, 0x80295B40, 0x80296CC0, 0x80299214 | per-eye projection goes here |
| Camera | script API `CAM_*_C` 0x800E872C-0x800E9188 (decompiled); views = `fn_800829C0(lbl_8054DD84, id)`; camera accessors `fn_802A2B20` (pos), `fn_802A2B34` (sight), `fn_802A2B2C` (banking), `fn_802A2B3C/44` (focal get/set, clamped), matrix set `fn_802A2920`; CAM module code 0x800828F0, 0x800ABED4, 0x800B048C, 0x800B4938 | head pose must be applied after the game camera |
| 2D / HUD text | `STR_*_C` 0x80124BF4-0x8012DD24 (wide strings -> `fn_80279F00`), `TXG_*`/`TXT_*` 0x800FDF50-0x80109354, SUB 0x801B5298, MaGMa (outside) | world-space HUD quad |
| Input | IO 0x80022608-0x8002E0D0: input thread 0x80024AE0 (OSCreateThread), KPADInit 0x8002803C, per-frame read **0x80028138** (KPADRead/ReadEx, MotionPlus, 2 184 bytes), rumble 0x80027D44, DPD 0x80027DAC; joystick query layer `fn_80028A20` (here), `fn_80028AC4` (pressed), `fn_80028B1C/B98` (just pressed/released), `fn_80028C24` (stick); script `IO_*_C` 0x8007ECEC-0x80080D58 | feed OpenXR controller poses here |
| Audio | 0x801D2F3C-0x801EC244 (AXInit/AIInit 0x801E43F8, voice alarms 0x801E72BC/0x801E778C); `SND_*_C` 0x80091928 | |
| Files | DVD layer 0x8003D0F0 / 0x8003D1B4 / 0x8003D3BC; NAND 0x80066734; bigfile/loader 0x8002E0D0 (`LOA_*`, `[BIGfile]`); save 0x800198FC | host file system |
| Memory | arena setup 0x8003FE20 (MEM1/MEM2 arenas); heap alloc `fn_800400DC(mgr, size, flags)` / free `fn_800403C4(mgr, p)` (heaps of 0x14F4 bytes at mgr+0x38C, locked by `fn_80024D20`/`fn_80024D24`); pools `[TOOdynpool]` 0x80011680 | |

## 5. Numbers

* 12 242 functions in 0x800065A0-0x802A57E4, of which 336 libjpeg -> **11 906 engine functions** in
  **549 packets** (`python tools/packets_dol.py --stats`).
* Named: ~460 (`_C` API + SCR2CPP glue + `main`/`memcpy`/`memset`).
* 528 distinct SDK functions are called from the engine (porting surface: see MAIN_DOL_LIBS_MAP.md).
* Pilot: 57 functions byte-matched, 2 equivalent (see MAIN_DOL_GUIDE.md).
