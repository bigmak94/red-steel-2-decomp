# main.dol library map (Red Steel 2, RD2E41)

Stage 1 output for the VR port (see `docs/VR_PORT_PLAN.md`). Scope: everything in `main.dol` that is not LyN
engine/game code, plus library code found inside the engine range. Generated 2026-12-04 from the auto split
(`build/RD2E41/asm`, `config/RD2E41/symbols.txt`) and public reference decompilations. Nothing in `config/` was
changed; proposed names are in `build/tmp/sdk/renames.txt` (see "Function names" below).

## 1. Summary

- **Nintendo RVL SDK, build `0x4302_145` (Feb 27 2009)**, the same SDK build as Xenoblade Chronicles (JP); a few
  modules are newer patch builds (SC Mar 19 2009, WPAD Mar 25 2009, KPAD May 18 2009 with MotionPlus (KMPLS) support).
  Home Button Menu: `0x4201_142`, Mar 3 2009 (Xenoblade JP uses the same HBM, `HBM_VERSION=20090303`).
- **CodeWarrior runtime + MSL C** (Runtime.PPCEABI.H / MSL_C.PPCEABI.bare.H, Wii/1.1 builds, byte-identical to
  Xenoblade's), **MetroTRK** (`TRK_Hollywood_Revolution`, Wii/1.0a build) and **NdevExi2A** (debugger EXI driver).
- **IJG libjpeg 7** (27-Jun-2009) at **0x80041C2C-0x8006558C, inside the engine range** (compiled with the engine
  flags, see 4.2).
- **RAD Bink 1** (BIKf/g/h/i, Wii AX sound output) at 0x80373B80-0x80385988; the Ubisoft Bink player that drives it
  is engine code at 0x8026F1BC-0x802739B4.
- After the libraries come three **Ubisoft** blocks that are game code, not libraries, and are outside the engine
  agent's range: the **Wii system layer** (HOME menu, reset/power, DVD error screens, NAND saves, "required_" TRC
  checks), the **Magma** UI middleware (`[MaGMa]` / `MGM_*`, C++ with MSL C++ STL; 577 KB, the largest single block)
  and a small **edgeAnim** animation decompressor (`edgeAnim: unexpected animation tag`).
- No NW4R (only HBM's private `nw4hbm` copy), no CRI, no Havok/physics middleware, no zlib/Vorbis/PNG decoders
  (the `OggS`, `vorbis`, PNG strings in `.sdata2` are file-type magic constants only), no network libraries
  (NWC24/DWC only as OS shutdown hooks).
- **Names:** 2,931 library functions named (1,430 exact, 111 near, 1,390 inferred) plus 11 existing names confirmed.
- **Porting surface:** the engine, the script RSO and the Ubisoft upper blocks reference **521 library functions**
  (5,546 call sites / address references). Graphics dominates: **GX 122 functions / 2,504 sites**, then OS 72,
  MTX 13, VI 15, audio (AX 25 + MIX 27 + AXFX 31), input (KPAD 51, WPAD 11), NAND 20, SC 8, DVD 8, Bink 21.
  The scripts (`Ai2CppWiiFinal.rso`) call only `OSReport`, `OSFatal`, `OSGetStackPointer` and `__save_gpr/__restore_gpr`.

## 2. Versions

| Library | Version evidence |
|---|---|
| RVL SDK NAND, OS, SI, VI, AI, AX, DSP, DVD, ENC, EXI, GX | `<< RVL_SDK - X release build: Feb 27 2009 10:0x:xx (0x4302_145) >>` |
| RVL SDK SC | Mar 19 2009 15:00:40 (0x4302_145) (Xenoblade has Feb 27; 6 SC functions differ, see renames) |
| RVL SDK WPAD | Mar 25 2009 11:10:23 (0x4302_145); WPAD/WUD sizes differ from Xenoblade in ~70 functions |
| RVL SDK KPAD | May 18 2009 17:49:38 (0x4302_145); has KMPLS MotionPlus code (matches `sdk_2009-12-11` KPAD/KMPLS closely) |
| HBM | Mar 3 2009 14:00:03 (0x4201_142); homebutton + nw4hbm lyt/ut + HBM synth (HBMMIX/HBMSYN/HBMSEQ) |
| MSL C / Runtime | byte-identical to Xenoblade's MSL_C.PPCEABI.bare.H / Runtime.PPCEABI.H.a compiled with Wii/1.1 |
| MetroTRK | "Metrowerks Target Resident Kernel for PowerPC"; matches Xenoblade's TRK_Hollywood_Revolution (Wii/1.0a) |
| libjpeg | "Copyright (C) 2009, Thomas G. Lane, Guido Vollbeding", "27-Jun-2009" = IJG release 7 |
| Bink | header check accepts `BIKf`,`BIKg`,`BIKh`,`BIKi` (addis immediates 0x99B5/0x98B5/0x97B5/0x96B5 in the decoder) = Bink 1 |
| Compilers | SDK: Wii/1.1 `-O4,p -ipa file -func_align 16` (GXBump: Wii/1.0); HBM: Wii/1.0a; libjpeg: Wii/1.1 with the engine flags |

## 3. Address map

Ranges are from the first to the last function of each block (`gap_`/`pad_` alignment fillers excluded from counts).
"named" = has a proposed or existing real name.

### 3.1 Library code inside the engine range (0x80004000-0x802A6120)

| Block | Range | Notes |
|---|---|---|
| libjpeg 7 | 0x80041C2C-0x8006558C (~142 KB incl. small gaps) | 284 functions identified (269 exact, 15 near); ~50 large functions unmatched (version/inlining differences) |
| Ubisoft JPEG front-end | 0x8005F5C0, 0x8005F684, 0x8005F83C | the only functions in the jpeg block called from outside it (callers 0x80026ECC, 0x800DC280, 0x801A9B70, 0x801AA150); probably a custom source/memory manager (`JPEGMEM` getenv in 0x8005F3A8) |
| Runtime (tail of engine range) | 0x802A57E4-0x802A6120 | `strlen` (TRK string), `__va_arg`, `__register_global_object`, `__destroy_global_chain`, `New.cp` (`__dl__FPv` at 0x802A5A10), `NMWException.cp` (`__construct_new_array`, `__destroy_arr`, ...), `MWRTTI.cp` |
| Ubisoft Bink player | 0x8026F1BC-0x802739B4 | engine code (strings `[Bink]ERR...`) calling the Bink API below |
| tiny SDK duplicates | e.g. 0x800068C0, 0x8002B354, 0x80083024 | 0x50-byte vprintf stubs identical to `DBPrintf`/`DEBUGPrint`; engine functions, not SDK copies |

### 3.2 Libraries (0x802A57E4-0x80422180)

| Module | Range | KB | fns | named | exact | near | inferred | existing name |
|---|---|---|---|---|---|---|---|---|
| Runtime | 0x802A57E4-0x802A8504 | 11.3 | 57 | 45 (78%) | 37 | 3 | 5 | 0 |
| MSL_C | 0x802A8504-0x802B8460 | 63.8 | 143 | 114 (79%) | 82 | 2 | 30 | 0 |
| TRK (MetroTRK) | 0x802B8460-0x802BD5C4 | 20.3 | 143 | 135 (94%) | 124 | 0 | 11 | 0 |
| NdevExi2A | 0x802BD5C4-0x802BE094 | 2.7 | 17 | 15 | 13 | 0 | 2 | 0 |
| NAND | 0x802BE0A0-0x802C1124 | 11.7 | 61 | 58 | 44 | 0 | 14 | 0 |
| OS (+2 NWC24 shutdown helpers at 0x802CDFF0, 0x80332910) | 0x802C1130-0x802CF20C | 54.5 | 263 | 257 | 215 | 8 | 33 | 1 |
| PAD | 0x802CF210-0x802CF26C | 0.1 | 1 | 1 | 1 | 0 | 0 | 0 |
| RSO (module loader) | 0x802CF26C-0x802D07E0 | 5.4 | 18 | 10 | 7 | 2 | 0 | 1 |
| SC | 0x802D07E0-0x802D2A44 | 8.3 | 45 | 43 | 37 | 0 | 6 | 0 |
| SI | 0x802D2A50-0x802D3B78 | 4.2 | 11 | 11 | 11 | 0 | 0 | 0 |
| TPL | 0x802D3B80-0x802D3DA0 | 0.5 | 3 | 3 | 3 | 0 | 0 | 0 |
| USB | 0x802D3DA0-0x802D52EC | 5.2 | 14 | 14 | 12 | 0 | 2 | 0 |
| VI | 0x802D52F0-0x802D9D9C | 18.4 | 46 | 44 | 32 | 2 | 10 | 0 |
| WENC | 0x802D9D9C-0x802DA074 | 0.7 | 1 | 1 | 1 | 0 | 0 | 0 |
| WPAD | 0x802DA080-0x802EB1AC | 67.4 | 130 | 120 | 53 | 42 | 25 | 0 |
| WUD | 0x802EB1B0-0x802F1BF0 | 26.0 | 92 | 91 | 43 | 6 | 42 | 0 |
| AI | 0x802F1BF0-0x802F21BC | 1.4 | 12 | 12 | 12 | 0 | 0 | 0 |
| ARC | 0x802F21C0-0x802F2B98 | 2.4 | 12 | 12 | 9 | 0 | 3 | 0 |
| AX | 0x802F2BA0-0x802F6600 | 14.1 | 91 | 80 | 49 | 0 | 31 | 0 |
| AXFX | 0x802F6600-0x802FB384 | 19.0 | 53 | 29 | 11 | 0 | 18 | 0 |
| BASE (PPCArch) | 0x802FB390-0x802FB5B0 | 0.4 | 24 | 24 | 24 | 0 | 0 | 0 |
| BTE (Broadcom Bluetooth stack under WUD) | 0x802FB5B0-0x80328D74 | 181.4 | 731 | 722 | 0 | 0 | 722 | 0 |
| CX | 0x80328D80-0x80328F0C | 0.4 | 2 | 2 | 2 | 0 | 0 | 0 |
| DB | 0x80328F10-0x80329010 | 0.2 | 5 | 5 | 4 | 0 | 1 | 0 |
| DSP | 0x80329010-0x80329B98 | 2.8 | 15 | 15 | 14 | 0 | 1 | 0 |
| DVD | 0x80329BA0-0x80332908 | 34.6 | 118 | 116 | 111 | 0 | 5 | 0 |
| ENC | 0x80332950-0x80335828 | 11.5 | 35 | 6 | 6 | 0 | 0 | 0 |
| ESP | 0x80335830-0x80335E50 | 1.5 | 9 | 9 | 9 | 0 | 0 | 0 |
| EUART | 0x80335E50-0x803361D0 | 0.9 | 3 | 3 | 3 | 0 | 0 | 0 |
| EXI | 0x803361D0-0x80337F98 | 7.3 | 22 | 22 | 4 | 0 | 18 | 0 |
| FS (ISFS) | 0x80337FA0-0x80339480 | 5.0 | 25 | 24 | 19 | 0 | 5 | 0 |
| GX | 0x80339480-0x80341650 | 31.3 | 193 | 193 (100%) | 179 | 0 | 14 | 0 |
| HBM (homebutton, nw4hbm, HBM synth) | 0x80341650-0x803649A8 | 137.7 | 540 | 530 | 170 | 9 | 351 | 0 |
| IPC (IOS) | 0x803649B0-0x80366B9C | 8.3 | 37 | 37 | 35 | 0 | 2 | 0 |
| KPAD (+KMPLS) | 0x80366BA0-0x8036EF68 | 32.3 | 134 | 117 | 44 | 26 | 47 | 0 |
| MEM | 0x8036EF70-0x8036FB00 | 2.8 | 17 | 17 | 12 | 0 | 5 | 0 |
| MIX | 0x8036FB00-0x80373458 | 14.1 | 31 | 24 | 0 | 0 | 24 | 0 |
| MTX | 0x80373460-0x80373B74 | 1.7 | 17 | 15 | 15 | 0 | 0 | 0 |
| **Bink 1** | 0x80373B80-0x80385988 | 70.8 | 126 | 18 (API only) | 0 | 0 | 18 | 0 |
| *Ubisoft Wii system layer* | 0x80385988-~0x8038DCE4 | 32.8 | 192 | - | | | | |
| *Ubisoft Magma UI* | ~0x8038DCE4-0x8041E2D0 | 577.5 | 4505 | - | | | | |
| *edgeAnim* | 0x8041E2D0-0x8042216C | 15.7 | 26 | - | | | | |

Boundary notes: the Bink/Wii-layer boundary is exact (0x80385988 is the first function called from engine and
Wii-layer code); the Wii-layer/Magma boundary is approximate (±0x100, the first `MGM` callers start near
0x8038DD34). SDK modules are in the RS2 link order (not alphabetical as in Xenoblade).

### 3.3 What the Ubisoft blocks are

- **Wii system layer (0x80385988-0x8038DCE4)**: HOME button menu host (`/homeBtn.arc`, `HBMCreate/HBMInit/HBMCalc`,
  draws with GX), reset/power callbacks (`OSSetResetCallback`, `OSReturnToMenu`, `OSShutdownSystem`, `OSRestart`),
  DVD error screens (`DvdErrorSema`, `DVDGetDriveStatus`), NAND save system (`%s/banner.bin`, `slt_%d_%d.sav`,
  `NANDCreate/Open/Read/Write/Delete/Check*Async`, `nand/nand.tpl`), "required_" TRC message screens, Shift-JIS text
  (`ENC`), CX-compressed TPL loading. 58 entry points are called from the engine. For the port this block is
  replaced wholesale by the platform layer (host saves, no HOME menu, no disc errors).
- **Magma (0x8038DCE4-0x8041E2D0)**: Ubisoft menu/HUD middleware ("MaGMa", `MGM_Manager`, `MGM_Render`, widgets:
  Button, CheckBox, ListBox, Slider, Page, Area, Keyframe, Texture, FontFamily, Material ...). Only 5 entry points are
  called directly from the engine (the rest via vtables). It renders through GX (72 GX references) and needs to be
  decompiled like engine code; no public replacement exists.
- **edgeAnim (0x8041E2D0-0x8042216C)**: animation-stream decompressor, called from engine 0x801A5D38/0x801A5DCC. No
  public source; small enough to decompile.

## 4. Function names

`build/tmp/sdk/renames.txt` - one line per function whose current name is an auto name (`fn_`/`dtor_`):
`address<TAB>current<TAB>new<TAB>size<TAB>confidence<TAB>source [detail] [NOTE]`. Lines starting with `# keep` list 11
existing symbols (from the `.sel`) whose reference name differs (`TRKNubMainLoop` vs Xenoblade's `TRK_NubMainLoop`,
identical-code pairs `OSInitThreadQueue`/`OSInitMutexQueue`, `IPCSetBufferLo`/`Hi`); the existing names stay.
32 lines carry a NOTE: static names used by several TUs (libjpeg `start_pass` etc. - apply as `scope:local`) or a
name that already exists elsewhere (`__dl__FPv`).

| Confidence | Count | Meaning |
|---|---|---|
| exact | 1,430 | byte-identical to a reference object compiled with our `mwcceppc` (relocation fields masked) |
| near | 111 | same function, ≤10% differing words or ≥0.75 instruction-sequence similarity next to exact neighbours |
| inferred | 1,390 | size-sequence alignment with Xenoblade (JP) `symbols.txt` (same SDK build; 4-function size n-grams unique on both sides, extended between anchors), one-instruction wrappers (KPAD→KMPLS, MSL `w_*`→`__ieee754_*`), or code semantics (GX getters, OS semaphores/thread-specific, MIX, Bink API) |

By source: Xenoblade 1,104 exact / 17 near / 1,343 inferred; Garigari (SMG2) 239 exact / 16 near; sdk_2009-12-11
106 exact / 67 near / 32 inferred; IJG libjpeg 7 269 exact / 15 near; code semantics / one-instruction wrappers 70 (incl. 18 Bink API names, 15 MSL math wrappers).

Method (scripts in `build/tmp/sdk/`, rerunnable): `xb_parse.py` reads Xenoblade's `configure.py` as text and
`xb_compile.py` / `ext_compile.py` / `jpeg_compile.py` compile the reference sources with our compilers (2 jobs);
`elfo.py` extracts functions + relocations; `name_all.py` (exact/near by masked bytes, locality-checked; 4-gram
size seeding and anchor alignment against Xenoblade's symbols), `name_pass2.py` (similarity), `jpeg_pass2.py`,
`finalize.py` (manual names, `renames.txt`), `ranges.py`, `surface.py`, `surface_md.py`.

Weak spots: Bink internals (108 of 126 unnamed - RAD ships no symbols), ENC (Shift-JIS converters unnamed), AXFX
(non-matching Xenoblade objects), MIX remote-speaker helpers, ~50 large libjpeg functions, 18 Bink API names are
"low" (argument patterns at the call sites: `BinkOpen(name, flags)`, `BinkSetSoundTrack(n, tracks)`,
`BinkGetFrameBuffersInfo`/`BinkRegisterFrameBuffers`, `BinkDoFrame`/`BinkNextFrame`/`BinkWait`, `BinkGoto`, `BinkPause`,
`BinkClose`, `BinkSetMemory(alloc, free)`, `BinkSetSoundSystem(BinkOpenAX, ...)`, `BinkSetError/GetError`).

## 5. Porting surface

Every library function referenced from engine code (0x80004000-0x802A57E4 minus the libjpeg block), from the
script RSO, or from the Ubisoft upper blocks (Wii layer, Magma, edgeAnim). "References" = direct `bl`/`b` call
sites plus address-taken uses (callbacks). Full list: `build/tmp/sdk/surface.md` (copied in the appendix).

| Module | Functions | References | engine | RSO | Ubisoft upper | aurora defines | Main engine callers (64 KB blocks) |
|---|---|---|---|---|---|---|---|
| GX | 122 | 2,504 | 2,432 | 0 | 72 | 114 | 0x8023, 0x8029, 0x8028, 0x8020, 0x8021, 0x8027 (renderer) |
| Runtime (compiler helpers) | 22 | 1,361 | 365 | 38 | 958 | n/a | everywhere (`__save_gpr`, `__cvt_*`, `__ptmf_*`, `__register_global_object`, `__dl__FPv`) |
| MSL C | 46 | 553 | 349 | 0 | 204 | n/a (host CRT) | everywhere (math, string, printf family, `fn_802AB9F8` memmove fast path) |
| OS | 72 | 384 | 342 | 6 | 36 | 17 | 0x8002, 0x8029, 0x8003, 0x8000 (`OSGetThreadSpecific` 115 refs, time, cache, alarms, mutex/semaphores, threads, `OSGetFontTexture`) |
| MTX | 13 | 284 | 279 | 0 | 5 | C_ equivalents | 0x8029, 0x800A, 0x8020 |
| VI | 15 | 65 | 45 | 0 | 20 | 4 | 0x8029 (frame/present) |
| KPAD | 51 | 59 | 58 | 0 | 1 | 10 | 0x8002 (input; 40 are MotionPlus `KPAD*Mpls*` calls) |
| AX | 25 | 57 | 55 | 0 | 2 | 0 | 0x801E (sound driver) |
| NAND | 20 | 46 | 23 | 0 | 23 | 0 | 0x8006 (saves) + Wii layer |
| MIX | 27 | 44 | 44 | 0 | 0 | 0 | 0x801E |
| AXFX | 31 | 37 | 37 | 0 | 0 | 0 | 0x801E (reverb/chorus/delay) |
| Bink | 21 | 35 | 35 | 0 | 0 | 0 | 0x8026-0x8027 (Bink player) |
| WPAD | 11 | 32 | 19 | 0 | 13 | 11 | 0x8002 |
| SC | 8 | 22 | 13 | 0 | 9 | 0 | language, aspect ratio, sound mode |
| DVD | 8 | 14 | 11 | 0 | 3 | 8 | 0x8003 (file system) |
| TRK | 4 | 12 | 3 | 0 | 9 | - | debugger init only - drop |
| HBM | 9 | 10 | 0 | 0 | 10 | - | Wii layer only - drop |
| ENC | 3 | 8 | 0 | 0 | 8 | - | Wii layer Shift-JIS |
| RSO | 5 | 5 | 5 | 0 | 0 | - | 0x8003 (loads `Ai2CppWiiFinal.rso`; replace by static linking) |
| TPL, CX, BASE, AI, DB, WENC | 8 | 14 | | | | | misc |

Not referenced at all from game code (pure SDK internals, nothing to reimplement): BTE, WUD, USB, IPC, ESP, FS,
EXI, EUART, SI, DSP, ARC, MEM, NdevExi2A, PAD, and most of HBM.

## 6. Reference sources and reuse

All clones sit in a folder `rs2_refs/` outside the repo (read-only use; nothing of theirs was executed).

| Library | Best reference | Match quality for RS2 |
|---|---|---|
| RVL SDK (OS, DVD, GX core files, AX, AI, DSP, EXI, IPC, NAND, SC, SI, MTX, MEM, ESP, FS, USB, ARC, TPL, base, db) | **xbret/xenoblade** `libs/RVL_SDK` (same build 0x4302_145), `config/jp/symbols.txt` for names of non-decompiled objects | 1,104 functions byte-identical; OS 215/263, DVD 111/118, GX 179/193 exact (GX files missing in xenoblade come from Garigari) |
| GX (GXInit, GXFifo, GXMisc, GXFrameBuf, GXTexture, GXTev), VI, NAND, NWC24 bits | **SMGCommunity/Garigari** `src/RVL_SDK` (SMG2; SDK 2007-08 but GX/VI code unchanged) | 239 exact |
| KPAD + KMPLS, WPAD/WUD, TPL, WENC, RSO | **robojumper/sdk_2009-12-11** `source/` (Dec 2009 SDK decomp) | 106 exact, 67 near (RS2 KPAD/WPAD are older patch builds) |
| HBM (homebutton, nw4hbm) | xenoblade `libs/RVL_SDK/src/revolution/hbm` (JP = same HBM build) | 170 exact, rest by alignment; sdk_2009-12-11 has the Feb 2010 HBM |
| MSL C, Runtime, MetroTRK, NdevExi2A | xenoblade `libs/PowerPC_EABI_Support`, `libs/NdevExi2A` | 82/143, 37/57, 124/143 exact |
| libjpeg | IJG `jpegsrc.v7.tar.gz` (ijg.org) | 269 exact with `-DHAVE_BOOLEAN`, `typedef unsigned char boolean` and the engine flags (Wii/1.1 `-O4,s -opt nopeephole -use_lmw_stmw on -inline auto -pragma "pool_data off"`); with `int boolean` struct offsets are 16 bytes off |
| MIX | doldecomp/melee `libs/dolphin/src/dolphin/mix/mix.c` (GC version; Wii adds AuxC) | names by semantics |
| Also cloned, not needed | kiwi515/ogws, kiwi515/open_rvl (2006 SDK), zeldaret/ss, DarkRTA/rb3 (Dec 2009 SDK, few matching objects; has `OSSemaphore.c`), doldecomp/mkw, NSMBW-Decomp, doldecomp/brawl, TheLastStoryDecomp | |

For a PC build none of these need to be byte-matched: the SDK is replaced, so the references matter only for names,
signatures and behaviour (headers: `xenoblade/libs/RVL_SDK/include`, `sdk_2009-12-11/include`).

## 7. PC replacements (checked)

| Component | Replacement | Check |
|---|---|---|
| GX, VI, OS (time/cache/alloc/arena), MTX, DVD, PAD, WPAD, KPAD | **encounter/aurora** (MIT, "source-level GameCube & Wii compatibility layer"; SDL3; GX over WebGPU/Dawn → D3D12/Vulkan/Metal; DVD via nod incl. RVZ) | cloned 2026-11-05 head: defines 114/122 GX, 8/8 DVD, 11/11 WPAD, 4/15 VI, 17/72 OS, 10/51 KPAD functions of the surface (`lib/dolphin/gx`, `lib/revolution/kpad.cpp`, `wpad/`). Missing: OS threads/alarms/mutexes/semaphores/thread-specific (map to std::thread etc.), `OSGetFontTexture`, `GXSetFogColor`/`GXSetCurrentGXThread`-style extras, KMPLS MotionPlus (irrelevant for VR: input comes from OpenXR) |
| AX, AXFX, MIX, AI, DSP | none in aurora | write a small mixer (SDL3 audio / miniaudio) implementing the 83 AX/MIX/AXFX functions; AXFX reverb/chorus/delay need ports of the effect math (Xenoblade has `AXFXReverbHi` matching source) |
| NAND, SC, ENC, CX, TPL, HBM, Ubisoft Wii layer | host files / constants | NAND→save directory; SC→config (language, aspect, sound mode); HBM and TRC screens dropped; CX LZ and TPL are trivial or in aurora-based ports |
| libjpeg 7 | real libjpeg / libjpeg-turbo (jpeg7 API) | the engine only calls 3 Ubisoft front-end functions; recompile that front-end against host libjpeg. Note the Wii build uses `boolean` = `unsigned char` |
| Bink 1 | **FFmpeg** `bink` video + `binkaudio_rdft/dct` decoders (libavcodec, LGPL) | RS2's decoder accepts only BIKf/g/h/i headers = Bink 1, which FFmpeg decodes (Bink 2 `KB2` is not supported by FFmpeg and not used here); replace the 21 Bink API calls in the engine player (0x8026F1BC-0x802739B4) |
| MSL C / Runtime | host C/C++ runtime | `__save_gpr`/`__cvt_*`/`__ptmf_*` disappear with a native compiler |
| TRK, NdevExi2A, DB | drop | debugger only |
| Magma, edgeAnim | decompile | Ubisoft / no public source |

## 8. Open questions

1. Bink internals (108 functions) and the 18 Bink API names are unverified; only needed if the Wii Bink is kept
   (it should be replaced by FFmpeg).
2. Exact Wii-layer/Magma boundary (~0x8038DCE4) and whether `edgeAnim` is Sony's Edge library or a Ubisoft port
   of it (only one string; no version info).
3. libjpeg: ~50 larger functions did not match (likely compiler inlining or Ubisoft edits; the 3 front-end
   functions at 0x8005F5C0/0x8005F684/0x8005F83C need decompiling with the engine).
4. KPAD/WPAD/SC are newer than Xenoblade's: 42 WPAD and 26 KPAD functions are only "near"; the RS2-specific
   patches (Mar-May 2009) are not in any public decomp.
5. `fn_802AB9F8` (MSL, 54 engine calls) is a block-copy routine not present in Xenoblade's MSL (memmove/memcpy fast
   path); confirm its exact MSL name before renaming.
6. MIX remote-speaker helpers (0x80372D80-0x80372F10) and AXFX `*Exp` functions remain unnamed.
7. The engine-region `memcpy`/`memset` (0x8003F964/0x8003FC7C) are engine copies, not MSL - left to the engine pass.

## Appendix: porting surface by module

Columns: references from engine / scripts / Ubisoft upper blocks; number of distinct caller functions; the 64 KB
blocks containing the engine callers (to map onto engine subsystems once `docs/MAIN_DOL_ENGINE_MAP.md` exists);
whether aurora defines a function of that name.


#### GX - 122 functions, 2504 references (aurora defines 114 of them)

| address | function | engine | scripts (RSO) | Ubisoft Wii layer / Magma / edgeAnim | caller fns | engine caller blocks (64 KB) [hints] | aurora |
|---|---|---|---|---|---|---|---|
| 8033F860 | `GXSetTevAlphaIn` | 271 |  |  | 35 | 8023xxxx(16), 8028xxxx(9), 8021xxxx(4), 8020xxxx(3) | yes |
| 8033F820 | `GXSetTevColorIn` | 243 |  |  | 35 | 8023xxxx(16), 8028xxxx(9), 8021xxxx(4), 8020xxxx(3) | yes |
| 8033FCC0 | `GXSetTevOrder` | 225 |  | 4 (WiiSys 4) | 44 | 8023xxxx(17), 8028xxxx(12), 8029xxxx(4), 8020xxxx(3) | yes |
| 8033F8A0 | `GXSetTevColorOp` | 224 |  |  | 35 | 8023xxxx(16), 8028xxxx(9), 8021xxxx(4), 8020xxxx(3) | yes |
| 8033F900 | `GXSetTevAlphaOp` | 222 |  |  | 35 | 8023xxxx(16), 8028xxxx(9), 8021xxxx(4), 8020xxxx(3) | yes |
| 8033EA40 | `GXLoadTexObj` | 75 |  | 2 (WiiSys 2) | 30 | 8028xxxx(14), 8023xxxx(5), 8029xxxx(4), 8021xxxx(3) | yes |
| 8033FA90 | `GXSetTevKColorSel` | 72 |  |  | 23 | 8023xxxx(12), 8028xxxx(5), 8021xxxx(3), 8027xxxx(2) | yes |
| 8033FAE0 | `GXSetTevKAlphaSel` | 60 |  |  | 22 | 8023xxxx(11), 8028xxxx(6), 8021xxxx(2), 8027xxxx(2) | yes |
| 8033E060 | `GXSetChanCtrl` | 57 |  | 2 (WiiSys 2) | 23 | 8028xxxx(8), 8023xxxx(6), 8029xxxx(4), 8020xxxx(2) | yes |
| 8033BBF0 | `GXSetVtxAttrFmt` | 52 |  | 5 (WiiSys 5) | 9 | 8029xxxx(4), 8021xxxx(2), 8020xxxx | yes |
| 8033C030 | `GXSetTexCoordGen2` | 47 |  | 1 (WiiSys 1) | 29 | 8028xxxx(10), 8029xxxx(5), 8020xxxx(4), 8023xxxx(4) | yes |
| 8033FA30 | `GXSetTevKColor` | 46 |  |  | 19 | 8023xxxx(8), 8028xxxx(4), 8021xxxx(3), 8027xxxx(2) | yes |
| 8033C280 | `GXSetNumTexGens` | 41 |  | 5 (WiiSys 5) | 36 | 8028xxxx(11), 8023xxxx(10), 8029xxxx(6), 8021xxxx(3) | yes |
| 80340320 | `GXSetBlendMode` | 33 |  |  | 6 | 8023xxxx(2), 8029xxxx(2), 8020xxxx, 8021xxxx | yes |
| 8033F780 | `GXSetTevOp` | 29 |  | 4 (WiiSys 4) | 18 | 8023xxxx(7), 8028xxxx(5), 8029xxxx(3) | yes |
| 80340A80 | `GXLoadTexMtxImm` | 32 |  |  | 12 | 8020xxxx(3), 8028xxxx(3), 8029xxxx(3), 8027xxxx(2) | yes |
| 80340840 | `GXSetProjection` | 24 |  | 3 (WiiSys 3) | 24 | 8028xxxx(8), 8020xxxx(5), 8029xxxx(5), 8021xxxx(3) | yes |
| 8033D890 | `GXSetCopyFilter` | 27 |  |  | 16 | 8028xxxx(9), 8021xxxx(4), 8029xxxx(2), 8022xxxx | yes |
| 8033DF50 | `GXSetChanMatColor` | 27 |  |  | 15 | 8028xxxx(6), 8023xxxx(5), 8020xxxx(2), 8029xxxx(2) | yes |
| 80340940 | `GXLoadPosMtxImm` | 24 |  | 2 (WiiSys 2) | 24 | 8028xxxx(8), 8029xxxx(6), 8020xxxx(5), 8021xxxx(2) | yes |
| 8033CF50 | `GXBegin` | 24 |  | 1 (WiiSys 1) | 17 | 8028xxxx(7), 8021xxxx(3), 8029xxxx(3), 8020xxxx(2) | yes |
| 8033BBB0 | `GXClearVtxDesc` | 20 |  | 2 (WiiSys 2) | 20 | 8028xxxx(8), 8029xxxx(4), 8021xxxx(3), 8020xxxx(2) | yes |
| 8033F660 | `GXSetTevDirect` | 20 |  | 1 (WiiSys 1) | 9 | 8023xxxx(3), 8028xxxx(2), 8029xxxx(2), 8026xxxx | yes |
| 8033E560 | `GXInitTexObjLOD` | 19 |  | 1 (WiiSys 1) | 13 | 8029xxxx(5), 8027xxxx(3), 8021xxxx(2), 8020xxxx | yes |
| 8033FB30 | `GXSetTevSwapMode` | 18 |  | 1 (WiiSys 1) | 11 | 8020xxxx(3), 8023xxxx(3), 8021xxxx(2), 8029xxxx(2) | yes |
| 8033FBF0 | `GXSetAlphaCompare` | 18 |  | 1 (WiiSys 1) | 12 | 8020xxxx(4), 8029xxxx(4), 8023xxxx(2), 8021xxxx | yes |
| 8033E030 | `GXSetNumChans` | 16 |  | 2 (WiiSys 2) | 9 | 8029xxxx(3), 8020xxxx(2), 8023xxxx(2) | yes |
| 8033E300 | `GXInitTexObj` | 17 |  | 1 (WiiSys 1) | 13 | 8029xxxx(5), 8027xxxx(3), 8020xxxx, 8021xxxx | yes |
| 80340410 | `GXSetZCompLoc` | 17 |  | 1 (WiiSys 1) | 11 | 8020xxxx(4), 8029xxxx(3), 8023xxxx(2), 8021xxxx | yes |
| 8033DE70 | `GXSetChanAmbColor` | 18 |  |  | 11 | 8023xxxx(8), 8020xxxx(2), 8021xxxx | yes |
| 80340080 | `GXSetFogColor` | 17 |  |  | 13 | 8020xxxx(5), 8023xxxx(4), 8029xxxx(2), 8021xxxx | yes |
| 803403A0 | `GXSetAlphaUpdate` | 15 |  | 1 (WiiSys 1) | 15 | 8020xxxx(6), 8029xxxx(4), 8023xxxx(3), 8027xxxx | yes |
| 8033E110 | `GXGetTexBufferSize` | 15 |  |  | 10 | 8029xxxx(5), 8027xxxx(2), 8020xxxx, 8023xxxx [K3D] | yes |
| 8033F330 | `GXSetIndTexMtx` | 15 |  |  | 11 | 8023xxxx(5), 8028xxxx(3), 8027xxxx(2), 8029xxxx | yes |
| 803403D0 | `GXSetZMode` | 15 |  |  | 8 | 8023xxxx(2), 8029xxxx(2), 8020xxxx, 8021xxxx | yes |
| 8033F2C0 | `GXSetTevIndirect` | 14 |  |  | 7 | 8023xxxx(5), 8027xxxx(2) | yes |
| 80340370 | `GXSetColorUpdate` | 13 |  | 1 (WiiSys 1) | 13 | 8020xxxx(5), 8023xxxx(3), 8029xxxx(2), 8021xxxx | yes |
| 8033F570 | `GXSetIndTexOrder` | 14 |  |  | 11 | 8023xxxx(5), 8028xxxx(3), 8027xxxx(2), 8029xxxx | yes |
| 8033C330 | `GXFlush` | 11 |  | 2 (WiiSys 2) | 12 | 8029xxxx(6), 8028xxxx(3), 8007xxxx [WII] | yes |
| 8033D240 | `GXSetCullMode` | 11 |  | 1 (WiiSys 1) | 11 | 8020xxxx(4), 8029xxxx(3), 8021xxxx, 8026xxxx | yes |
| 8033FB70 | `GXSetTevSwapModeTable` | 12 |  |  | 6 | 8023xxxx(4), 8028xxxx(2) | yes |
| 8033D3B0 | `GXSetTexCopyDst` | 12 |  |  | 7 | 8028xxxx(3), 8021xxxx, 8022xxxx, 8027xxxx | yes |
| 8033FC30 | `GXSetZTexture` | 11 |  | 1 (WiiSys 1) | 11 | 8020xxxx(7), 8029xxxx(2), 8021xxxx | yes |
| 8033FE20 | `GXSetNumTevStages` | 10 |  | 2 (WiiSys 2) | 11 | 8023xxxx(4), 8029xxxx(3), 8020xxxx, 8021xxxx | yes |
| 8033F470 | `GXSetIndTexCoordScale` | 11 |  |  | 9 | 8023xxxx(6), 8028xxxx(2), 8029xxxx | yes |
| 8033DBE0 | `GXCopyTex` | 10 |  |  | 7 | 8028xxxx(3), 8021xxxx, 8022xxxx, 8027xxxx | yes |
| 8033D340 | `GXSetTexCopySrc` | 9 |  |  | 7 | 8028xxxx(3), 8021xxxx, 8022xxxx, 8027xxxx | yes |
| 80340C60 | `GXSetViewport` | 6 |  | 3 (WiiSys 3) | 7 | 8029xxxx(3), 8021xxxx(2) | yes |
| 8033EC60 | `GXInvalidateTexAll` | 8 |  | 1 (WiiSys 1) | 9 | 8028xxxx(4), 8029xxxx(2), 8021xxxx, 8022xxxx | yes |
| 8033C950 | `GXPixModeSync` | 8 |  |  | 8 | 8028xxxx(3), 8029xxxx(2), 8021xxxx, 8022xxxx | yes |
| 80340A60 | `GXSetCurrentMtx` | 7 |  | 1 (WiiSys 1) | 7 | 8029xxxx(3), 8021xxxx(2), 8020xxxx | yes |
| 8033F960 | `GXSetTevColor` | 7 |  |  | 6 | 8023xxxx(6) | yes |
| 8033ECF0 | `GXSetTexCoordScaleManually` | 7 |  |  | 6 | 8023xxxx(6) | yes |
| 8033F640 | `GXSetNumIndStages` | 7 |  |  | 6 | 8023xxxx(4), 8026xxxx, 8029xxxx | yes |
| 8033F6B0 | `GXSetTevIndWarp` | 7 |  |  | 4 | 8028xxxx(3), 8029xxxx | yes |
| 8033D810 | `GXSetCopyClear` | 5 |  | 1 (WiiSys 1) | 5 | 8029xxxx(2), 8021xxxx, 8027xxxx | yes |
| 8033C880 | `GXDrawDone` | 4 |  | 2 (WiiSys 2) | 6 | 8007xxxx, 801Axxxx, 8028xxxx, 8029xxxx [WII] | yes |
| 80340900 | `GXGetProjectionv` | 4 |  | 2 (WiiSys 2) | 6 | 8029xxxx(2), 8020xxxx, 8026xxxx | yes |
| 8033B2B0 | `GXSetCurrentGXThread` | 4 |  | 2 (WiiSys 2) | 6 | 8029xxxx(3), 8007xxxx [WII] |  |
| 80340CB0 | `GXSetScissor` | 4 |  | 2 (WiiSys 2) | 6 | 8029xxxx(3), 8021xxxx | yes |
| 8033DDF0 | `GXLoadLightObjImm` | 6 |  |  | 5 | 8023xxxx(3), 8020xxxx, 8026xxxx | yes |
| 8033C700 | `GXSetDrawSync` | 6 |  |  | 3 | 8029xxxx(3) | yes |
| 803408B0 | `GXSetProjectionv` | 3 |  | 2 (WiiSys 2) | 5 | 8029xxxx(2), 8026xxxx | yes |
| 8033DDD0 | `GXInitLightColor` | 5 |  |  | 5 | 8023xxxx(3), 8020xxxx, 8026xxxx | yes |
| 8033FE50 | `GXSetFog` | 4 |  | 1 (WiiSys 1) | 5 | 8000xxxx, 8021xxxx, 8023xxxx, 8029xxxx [~main] | yes |
| 8033E750 | `GXGetTexObjData` | 5 |  |  | 5 | 8027xxxx(2), 8020xxxx, 8021xxxx, 8029xxxx | yes |
| 8033DAA0 | `GXCopyDisp` | 4 |  |  | 2 | 8029xxxx(2) | yes |
| 8033C020 | `GXInvalidateVtxCache` | 2 |  | 1 (WiiSys 1) | 3 | 8020xxxx, 8029xxxx | yes |
| 8033CAB0 | `GXSetDrawSyncCallback` | 3 |  |  | 2 | 8029xxxx(2) |  |
| 8033B300 | `GXSetVtxDesc` | 3 |  |  | 2 | 8020xxxx, 8029xxxx | yes |
| 803404F0 | `GXSetDither` | 3 |  |  | 2 | 8020xxxx, 8029xxxx | yes |
| 80340600 | `GXBeginDisplayList` | 3 |  |  | 2 | 8020xxxx(2) | yes |
| 8033E6A0 | `GXInitTexObjFilter` | 3 |  |  | 1 | 8021xxxx | yes |
| 803406C0 | `GXEndDisplayList` | 3 |  |  | 2 | 8020xxxx(2) | yes |
| 8033AF50 | `GXSetBreakPtCallback` | 3 |  |  | 2 | 8029xxxx(2) |  |
| 80340770 | `GXCallDisplayList` | 3 |  |  | 2 | 8020xxxx(2) | yes |
| 8033B040 | `GXDisableBreakPt` | 2 |  |  | 2 | 8029xxxx(2) | yes |
| 8033F9C0 | `GXSetTevColorS10` | 2 |  |  | 2 | 8027xxxx(2) | yes |
| 803409C0 | `GXLoadNrmMtxImm` | 2 |  |  | 2 | 8029xxxx(2) | yes |
| 80340210 | `GXSetFogRangeAdj` | 2 |  |  | 2 | 8021xxxx, 8029xxxx | yes |
| 80340A20 | `GXLoadNrmMtxIndx3x3` | 2 |  |  | 1 | 8020xxxx | yes |
| 8033EAF0 | `GXLoadTlut` | 1 |  | 1 (WiiSys 1) | 2 | 8029xxxx | yes |
| 8033CB90 | `GXSetDrawDoneCallback` | 2 |  |  | 1 | 8029xxxx | yes |
| 80340C90 | `GXGetViewportv` | 1 |  | 1 (WiiSys 1) | 2 | 8020xxxx | yes |
| 8033E510 | `GXInitTexObjCI` | 1 |  | 1 (WiiSys 1) | 2 | 8029xxxx | yes |
| 80340520 | `GXSetDstAlpha` | 2 |  |  | 2 | 8021xxxx, 8029xxxx | yes |
| 80340D20 | `GXSetScissorBoxOffset` | 2 |  |  | 2 | 8029xxxx(2) | yes |
| 8033DD80 | `GXInitLightAttn` | 2 |  |  | 2 | 8026xxxx(2) | yes |
| 8033DDA0 | `GXInitLightPos` | 2 |  |  | 2 | 8020xxxx, 8026xxxx | yes |
| 8033DDB0 | `GXInitLightDir` | 2 |  |  | 2 | 8020xxxx, 8026xxxx | yes |
| 8033DDE0 | `GXGetLightColor` | 2 |  |  | 2 | 8023xxxx(2) | yes |
| 8033E670 | `GXInitTexObjWrapMode` | 2 |  |  | 2 | 8029xxxx(2) | yes |
| 8033E6F0 | `GXGetTexObjAll` | 2 |  |  | 2 | 8029xxxx(2) | yes |
| 8033AFA0 | `GXEnableBreakPt` | 2 |  |  | 2 | 8029xxxx(2) | yes |
| 8033E7B0 | `GXGetTexObjWrapS` | 2 |  |  | 2 | 8029xxxx(2) | yes |
| 8033C7C0 | `GXReadDrawSync` | 2 |  |  | 2 | 8029xxxx(2) | yes |
| 8033E7C0 | `GXGetTexObjWrapT` | 2 |  |  | 2 | 8029xxxx(2) | yes |
| 8033BFE0 | `GXSetArray` | 2 |  |  | 2 | 8020xxxx, 8029xxxx | yes |
| 8033E7E0 | `GXGetTexObjLODAll` | 2 |  |  | 1 | 8021xxxx | yes |
| 80339840 | `GXInit` | 1 |  |  | 1 | 8029xxxx | yes |
| 803400B0 | `GXInitFogAdjTable` | 1 |  |  | 1 | 8029xxxx |  |
| 8033E8C0 | `GXGetTexObjTlut` | 1 |  |  | 1 | 8029xxxx | yes |
| 80340990 | `GXLoadPosMtxIndx` | 1 |  |  | 1 | 8020xxxx | yes |
| 8033D270 | `GXGetCullMode` |  |  | 1 (WiiSys 1) | 1 |  | yes |
| 8033DA80 | `GXSetDispCopyGamma` | 1 |  |  | 1 | 8029xxxx | yes |
| 8033EAA0 | `GXInitTlutObj` |  |  | 1 (WiiSys 1) | 1 |  | yes |
| 8033EAD0 | `GXGetTlutObjData` | 1 |  |  | 1 | 8027xxxx |  |
| 8033EAE0 | `GXGetTlutObjNumEntries` | 1 |  |  | 1 | 8029xxxx |  |
| 8033D300 | `GXSetDispCopySrc` | 1 |  |  | 1 | 8029xxxx | yes |
| 8033BB20 | `GXGetVtxDescv` |  |  | 1 (WiiSys 1) | 1 |  | yes |
| 80340B40 | `GXLoadTexMtxIndx` | 1 |  |  | 1 | 8020xxxx |  |
| 8033D380 | `GXSetDispCopyDst` | 1 |  |  | 1 | 8029xxxx | yes |
| 80340C20 | `GXSetViewportJitter` | 1 |  |  | 1 | 8029xxxx | yes |
| 80340440 | `GXSetPixelFmt` | 1 |  |  | 1 | 8021xxxx | yes |
| 8033D510 | `GXGetYScaleFactor` | 1 |  |  | 1 | 8029xxxx | yes |
| 8033C540 | `GXAbortFrame` | 1 |  |  | 1 | 8029xxxx |  |
| 80340D60 | `GXSetClipMode` | 1 |  |  | 1 | 8029xxxx | yes |
| 8033B570 | `GXSetVtxDescv` |  |  | 1 (WiiSys 1) | 1 |  | yes |
| 8033AE80 | `GXGetCPUFifo` | 1 |  |  | 1 | 8029xxxx | yes |
| 8033AF10 | `GXGetFifoPtrs` | 1 |  |  | 1 | 8029xxxx | yes |
| 8033D740 | `GXSetDispCopyYScale` | 1 |  |  | 1 | 8029xxxx | yes |
| 8033C7D0 | `GXSetDrawDone` | 1 |  |  | 1 | 8029xxxx | yes |

#### Runtime - 22 functions, 1361 references (aurora defines 0 of them)

| address | function | engine | scripts (RSO) | Ubisoft Wii layer / Magma / edgeAnim | caller fns | engine caller blocks (64 KB) [hints] | aurora |
|---|---|---|---|---|---|---|---|
| 802A58C8 | `__register_global_object` | 35 |  | 391 (Magma 391) | 118 | 8002xxxx(2), 8003xxxx(2), 8007xxxx(2), 801Cxxxx(2) [~LOA, ~main] |  |
| 802A5A10 | `__dl__FPv` | 30 |  | 211 (WiiSys 5, Magma 206) | 241 | 8002xxxx(3), 801Axxxx(3), 801Bxxxx(3), 8003xxxx(2) [~memset, ~main] |  |
| 802A57E4 | `strlen` | 3 |  | 130 (Magma 130) | 18 | 8003xxxx(3) |  |
| 802A61DC | `__cvt_fp2unsigned` | 81 |  | 15 (WiiSys 1, Magma 13, edgeAnim 1) | 54 | 801Exxxx(6), 8029xxxx(5), 8019xxxx(4), 8023xxxx(4) [~K] |  |
| 802A62D0 | `__save_gpr` | 60 | 19 | 8 (WiiSys 1, Magma 3, edgeAnim 4) | 68 | 8014xxxx(9), 8015xxxx(6), 801Fxxxx(6), 8024xxxx(5) [GRI] |  |
| 802A631C | `__restore_gpr` | 60 | 19 | 8 (WiiSys 1, Magma 3, edgeAnim 4) | 68 | 8014xxxx(9), 8015xxxx(6), 801Fxxxx(6), 8024xxxx(5) [GRI] |  |
| 802A6120 | `__ptmf_test` |  |  | 82 (Magma 80, edgeAnim 2) | 42 |  |  |
| 802A618C | `__ptmf_scall` | 4 |  | 57 (Magma 56, edgeAnim 1) | 59 | 801Axxxx(2), 8007xxxx, 8012xxxx [~MDF] |  |
| 802A61B4 | `__ptmf_scall4` |  |  | 39 (Magma 38, edgeAnim 1) | 39 |  |  |
| 802A5D34 | `__construct_new_array` | 30 |  | 2 (Magma 2) | 24 | 801Dxxxx(10), 801Exxxx(5), 801Cxxxx(3), 8002xxxx |  |
| 802A6064 | `fn_802A6064 - Runtime NMWException (array dtor helper)` | 19 |  | 1 (Magma 1) | 6 | 8024xxxx(2), 8028xxxx(2), 801Cxxxx |  |
| 802A5EF4 | `__construct_array` | 10 |  | 1 (Magma 1) | 7 | 8003xxxx(2), 8006xxxx, 800Cxxxx, 801Cxxxx [~memset] |  |
| 802A67C8 | `__cvt_sll_dbl` | 9 |  | 2 (WiiSys 2) | 10 | 8002xxxx(3), 8006xxxx, 8007xxxx, 8014xxxx [~SUB] |  |
| 802A6150 | `__ptmf_cmpr` | 4 |  | 6 (Magma 6) | 8 | 8007xxxx(2) |  |
| 802A5FEC | `__destroy_arr` | 8 |  | 1 (Magma 1) | 6 | 800Cxxxx(2), 8003xxxx, 8006xxxx, 801Cxxxx [~memset] |  |
| 802A5800 | `__va_arg` | 6 |  |  | 1 | 8003xxxx |  |
| 802A677C | `__shl2i` |  |  | 4 (edgeAnim 4) | 1 |  |  |
| 802A67A0 | `__shr2i` | 2 |  |  | 1 | 801Fxxxx |  |
| 802A6878 | `__cvt_dbl_usll` | 1 |  |  | 1 | 8002xxxx |  |
| 802A5928 | `fn_802A5928` | 1 |  |  | 1 | 801Axxxx |  |
| 802A5A20 | `fn_802A5A20` | 1 |  |  | 1 | 8027xxxx |  |
| 802A6454 | `__div2i` | 1 |  |  | 1 | 801Fxxxx |  |

#### MSL_C - 46 functions, 553 references (aurora defines 0 of them)

| address | function | engine | scripts (RSO) | Ubisoft Wii layer / Magma / edgeAnim | caller fns | engine caller blocks (64 KB) [hints] | aurora |
|---|---|---|---|---|---|---|---|
| 802AB9F8 | `fn_802AB9F8 - MSL block copy (memmove/memcpy fast path; dispatches to __copy_longs_*)` | 54 |  |  | 43 | 8002xxxx(11), 8021xxxx(6), 8003xxxx(5), 8027xxxx(5) |  |
| 802B844C | `exp` | 44 |  |  | 18 | 8001xxxx(6), 8009xxxx(3), 800Axxxx(2), 800Exxxx(2) [MTH, ~MTH] |  |
| 802A8504 | `abort` |  |  | 37 (Magma 37) | 34 |  |  |
| 802ADEE0 | `fprintf` |  |  | 37 (Magma 37) | 34 |  |  |
| 802AE224 | `sprintf` | 7 |  | 29 (WiiSys 29) | 15 | 800Cxxxx(2), 8002xxxx, 8003xxxx, 8007xxxx |  |
| 802AB888 | `memmove` | 4 |  | 26 (Magma 26) | 24 | 801Exxxx(2) |  |
| 802B8448 | `atan2` | 24 |  |  | 5 | 800Exxxx(2), 8000xxxx, 8001xxxx, 8003xxxx [MTH, ~MTH] |  |
| 802B8454 | `log` | 23 |  |  | 10 | 8001xxxx(3), 800Exxxx(2), 801Exxxx(2), 8000xxxx [MTH, ~MTH] |  |
| 802B7D58 | `floor` | 23 |  |  | 12 | 8001xxxx(2), 8003xxxx(2), 801Fxxxx(2), 8000xxxx |  |
| 802B8204 | `sin` | 8 |  | 13 (Magma 7, edgeAnim 6) | 12 | 801Fxxxx(2), 8000xxxx, 8001xxxx, 801Bxxxx |  |
| 802B845C | `pow` | 21 |  |  | 14 | 801Bxxxx(4), 800Exxxx(2), 801Fxxxx(2), 8000xxxx [MTH, ~MTH] |  |
| 802B77F4 | `ceil` | 12 |  | 8 (WiiSys 8) | 11 | 8001xxxx(2), 8000xxxx, 801Exxxx, 802Axxxx |  |
| 802AFA10 | `strcpy` | 5 |  | 12 (WiiSys 12) | 13 | 8003xxxx(2), 8000xxxx, 8007xxxx [WII, main] |  |
| 802B796C | `cos` | 8 |  | 6 (Magma 6) | 9 | 801Fxxxx(2), 8000xxxx, 8001xxxx, 801Bxxxx |  |
| 802AFB14 | `strcat` | 2 |  | 12 (WiiSys 12) | 3 | 8000xxxx [main] |  |
| 802B8440 | `acos` | 12 |  | 2 (edgeAnim 2) | 12 | 800Exxxx(3), 8003xxxx(2), 8022xxxx(2), 8000xxxx [MTH, ~MTH] |  |
| 802B75C4 | `atan` | 14 |  |  | 6 | 8000xxxx(2), 800Exxxx(2), 801Exxxx, 801Fxxxx [MTH, ~MTH] |  |
| 802B82D0 | `tan` | 13 |  |  | 12 | 8027xxxx(3), 8010xxxx(2), 802Axxxx(2), 8000xxxx [~MTH] |  |
| 802B809C | `fn_802B809C` | 12 |  |  | 7 | 801Fxxxx(5), 801Exxxx, 8020xxxx |  |
| 802AE468 | `rand` | 12 |  |  | 12 | 8000xxxx(3), 8017xxxx(2), 8019xxxx(2), 8003xxxx [MTH, ~GRID] |  |
| 802B8444 | `asin` | 10 |  |  | 5 | 8003xxxx(2), 8000xxxx, 800Exxxx, 8011xxxx [~MTH, ~OBJ] |  |
| 802AE2F8 | `fn_802AE2F8` | 8 |  |  | 7 | 801Fxxxx(4), 8003xxxx, 8007xxxx, 8021xxxx |  |
| 802AAD7C | `fn_802AAD7C` | 8 |  |  | 1 | 8016xxxx [GRI] |  |
| 802AF838 | `sscanf` |  |  | 6 (WiiSys 6) | 6 |  |  |
| 802AE0AC | `vsprintf` | 3 |  | 1 (WiiSys 1) | 4 | 8017xxxx(2), 8003xxxx |  |
| 802AB9AC | `memcmp` | 3 |  | 1 (Magma 1) | 3 | 801Exxxx, 8020xxxx |  |
| 802AFB8C | `strcmp` | 2 |  | 2 (Magma 2) | 3 | 8000xxxx [main] |  |
| 802AE488 | `srand` | 4 |  |  | 4 | 8000xxxx(3), 8006xxxx |  |
| 802AAD6C | `fn_802AAD6C` | 1 |  | 2 (Magma 2) | 2 | 8022xxxx |  |
| 802B1934 | `atoi` | 1 |  | 1 (Magma 1) | 2 | 8006xxxx |  |
| 802B19F8 | `fn_802B19F8` |  |  | 2 (Magma 2) | 1 |  |  |
| 802B1A00 | `wmemcpy` |  |  | 2 (Magma 2) | 1 |  |  |
| 802B3BF8 | `vswprintf` | 2 |  |  | 2 | 8003xxxx(2) |  |
| 802B3C84 | `wcslen` |  |  | 2 (Magma 2) | 2 |  |  |
| 802AE024 | `vsnprintf` |  |  | 1 (Magma 1) | 1 |  |  |
| 802AB954 | `memchr` | 1 |  |  | 1 | 801Exxxx |  |
| 802B1A30 | `fn_802B1A30` |  |  | 1 (Magma 1) | 1 |  |  |
| 802AFAD0 | `strncpy` | 1 |  |  | 1 | 8003xxxx |  |
| 802AFB40 | `strncat` | 1 |  |  | 1 | 8003xxxx |  |
| 802B8348 | `fn_802B8348` | 1 |  |  | 1 | 800Exxxx [~MTH] |  |
| 802B8450 | `fmod` | 1 |  |  | 1 | 8000xxxx |  |
| 802AFCE8 | `strchr` | 1 |  |  | 1 | 8003xxxx |  |
| 802AFD18 | `fn_802AFD18` | 1 |  |  | 1 | 8003xxxx |  |
| 802ADE14 | `fn_802ADE14` |  |  | 1 (edgeAnim 1) | 1 |  |  |
| 802B7EA8 | `frexp` | 1 |  |  | 1 | 8020xxxx |  |
| 802B7F30 | `fn_802B7F30` | 1 |  |  | 1 | 801Fxxxx |  |

#### OS - 72 functions, 384 references (aurora defines 17 of them)

| address | function | engine | scripts (RSO) | Ubisoft Wii layer / Magma / edgeAnim | caller fns | engine caller blocks (64 KB) [hints] | aurora |
|---|---|---|---|---|---|---|---|
| 802CC540 | `OSGetThreadSpecific` | 115 |  | 4 (WiiSys 1, Magma 3) | 118 | 801Dxxxx(9), 800Bxxxx(8), 801Cxxxx(8), 8022xxxx(8) [~OBJ, ~main] |  |
| 802CC6B0 | `OSGetTime` | 19 |  | 5 (WiiSys 5) | 21 | 8003xxxx(6), 8002xxxx(5), 8000xxxx, 8006xxxx [main, ~SUB] | yes |
| 802CC6D0 | `OSGetTick` | 12 |  | 7 (WiiSys 7) | 10 | 8029xxxx(4), 8000xxxx(2), 8027xxxx [~main] | yes |
| 802C3940 | `DCStoreRangeNoSync` | 15 |  |  | 7 | 8024xxxx(2), 8029xxxx(2), 8025xxxx, 8026xxxx | yes |
| 802C38B0 | `DCFlushRange` | 12 |  | 1 (WiiSys 1) | 11 | 801Exxxx(6), 8027xxxx(2), 8028xxxx, 8029xxxx | yes |
| 802C84B0 | `OSDisableInterrupts` | 11 |  | 1 (WiiSys 1) | 12 | 8029xxxx(5), 8003xxxx(4), 8002xxxx(2) |  |
| 802C84F0 | `OSRestoreInterrupts` | 11 |  | 1 (WiiSys 1) | 12 | 8029xxxx(5), 8003xxxx(4), 8002xxxx(2) |  |
| 802C3880 | `DCInvalidateRange` | 10 |  |  | 8 | 801Axxxx(2), 8028xxxx(2), 8029xxxx(2), 8020xxxx | yes |
| 802C38E0 | `DCStoreRange` | 9 |  |  | 7 | 8029xxxx(3), 8020xxxx(2), 8027xxxx(2) | yes |
| 802C2930 | `OSSetAlarm` | 7 |  | 2 (WiiSys 2) | 6 | 8003xxxx(2), 8002xxxx, 801Exxxx |  |
| 802C3910 | `DCFlushRangeNoSync` | 8 |  |  | 7 | 8024xxxx(2), 8029xxxx(2), 8026xxxx, 8027xxxx | yes |
| 802C8350 | `OSGetFontTexture` | 8 |  |  | 2 | 8029xxxx(2) |  |
| 802C2A30 | `OSCancelAlarm` | 6 |  | 1 (WiiSys 1) | 7 | 8002xxxx(3), 801Exxxx(2), 8003xxxx |  |
| 802C2E60 | `OSSetAlarmUserData` | 6 |  |  | 2 | 8002xxxx(2) |  |
| 802C4710 | `OSReport` | 1 | 4 | 1 (WiiSys 1) | 2 | 801Bxxxx [SUB] | yes |
| 802CC7B0 | `OSTicksToCalendarTime` | 6 |  |  | 6 | 8003xxxx(6) | yes |
| 802C9840 | `OSUnlockMutex` | 5 |  |  | 4 | 8002xxxx(4) |  |
| 802CAE60 | `OSWaitSemaphore` | 4 |  | 1 (WiiSys 1) | 4 | 8003xxxx, 8006xxxx, 801Exxxx |  |
| 802C26D0 | `OSCreateAlarm` | 4 |  | 1 (WiiSys 1) | 5 | 8002xxxx(2), 8003xxxx, 801Exxxx |  |
| 802CAED0 | `OSSignalSemaphore` | 4 |  | 1 (WiiSys 1) | 5 | 801Exxxx(2), 8003xxxx, 8006xxxx |  |
| 802C9760 | `OSLockMutex` | 5 |  |  | 4 | 8002xxxx(4) |  |
| 802CC410 | `OSWakeupThread` | 4 |  |  | 2 | 8029xxxx(2) |  |
| 802CB820 | `OSYieldThread` | 3 |  |  | 3 | 8012xxxx(3) [~MDF] |  |
| 802C3970 | `DCZeroRange` | 3 |  |  | 2 | 8024xxxx, 8029xxxx | yes |
| 802CA300 | `OSGetResetCode` | 3 |  |  | 2 | 8000xxxx, 8007xxxx [main, ~SCR] |  |
| 802CC320 | `OSSleepThread` | 2 |  | 1 (WiiSys 1) | 3 | 8029xxxx(2) |  |
| 802C2E70 | `OSGetAlarmUserData` | 3 |  |  | 2 | 8002xxxx(2) |  |
| 802C4790 | `OSPanic` | 3 |  |  | 3 | 8029xxxx(3) | yes |
| 802CF1C0 | `exit` | 2 |  |  | 2 | 8000xxxx, 801Fxxxx |  |
| 802C69E0 | `OSFatal` | 1 | 1 |  | 1 | 8000xxxx [~main] | yes |
| 802CB250 | `OSInitMutexQueue` | 1 |  | 1 (WiiSys 1) | 2 | 8029xxxx |  |
| 802CB260 | `OSGetCurrentThread` | 2 |  |  | 2 | 8002xxxx, 8003xxxx [~memcpy] |  |
| 802C3B50 | `LCLoadBlocks` | 2 |  |  | 1 | 8029xxxx | yes |
| 802C3B80 | `LCQueueWait` | 2 |  |  | 1 | 8029xxxx | yes |
| 802C6430 | `fn_802C6430` | 2 |  |  | 2 | 8000xxxx, 8007xxxx [main, WII] |  |
| 802C84D0 | `OSEnableInterrupts` | 2 |  |  | 2 | 8000xxxx, 8029xxxx [main] |  |
| 802CAE00 | `OSInitSemaphore` | 2 |  |  | 2 | 8002xxxx, 801Exxxx |  |
| 802C9720 | `OSInitMutex` | 2 |  |  | 2 | 8002xxxx(2) |  |
| 802CB860 | `OSCreateThread` | 1 |  |  | 1 | 8002xxxx |  |
| 802C1130 | `__OSFPRInit` | 1 |  |  | 1 | 8000xxxx |  |
| 802CF150 | `__init_user` | 1 |  |  | 1 | 8000xxxx |  |
| 802C8170 | `OSInitFont` | 1 |  |  | 1 | 8029xxxx |  |
| 802CA170 | `OSReturnToMenu` |  |  | 1 (WiiSys 1) | 1 |  |  |
| 802C29A0 | `OSSetPeriodicAlarm` | 1 |  |  | 1 | 8002xxxx |  |
| 802CA1B0 | `OSReturnToDataManager` |  |  | 1 (WiiSys 1) | 1 |  |  |
| 802C99F0 | `fn_802C99F0` |  |  | 1 (WiiSys 1) | 1 |  |  |
| 802C3260 | `OSGetMEM1ArenaHi` | 1 |  |  | 1 | 8003xxxx [~memset] |  |
| 802CB270 | `OSIsThreadTerminated` | 1 |  |  | 1 | 8002xxxx |  |
| 802C3270 | `OSGetMEM2ArenaHi` | 1 |  |  | 1 | 8003xxxx [~memset] |  |
| 802C4270 | `OSGetStackPointer` |  | 1 |  | 0 |  |  |
| 802C3290 | `OSGetMEM1ArenaLo` | 1 |  |  | 1 | 8003xxxx [~memset] |  |
| 802C32A0 | `OSGetMEM2ArenaLo` | 1 |  |  | 1 | 8003xxxx [~memset] |  |
| 802C3AE0 | `LCEnable` | 1 |  |  | 1 | 8000xxxx [main] | yes |
| 802C3320 | `OSAllocFromMEM1ArenaLo` | 1 |  |  | 1 | 8003xxxx [~memset] |  |
| 802CA330 | `OSResetSystem` | 1 |  |  | 1 | 8000xxxx |  |
| 802C3360 | `OSAllocFromMEM1ArenaLo` | 1 |  |  | 1 | 8003xxxx [~memset] |  |
| 802CBBC0 | `OSCancelThread` | 1 |  |  | 1 | 8002xxxx |  |
| 802C1BF0 | `OSInit` | 1 |  |  | 1 | 8000xxxx | yes |
| 802C84A0 | `fn_802C84A0` | 1 |  |  | 1 | 8029xxxx |  |
| 802C74B0 | `OSGetFontEncode` | 1 |  |  | 1 | 8029xxxx |  |
| 802C9CE0 | `OSShutdownSystem` |  |  | 1 (WiiSys 1) | 1 |  |  |
| 802C3CF0 | `__OSCacheInit` | 1 |  |  | 1 | 8000xxxx | yes |
| 802CC510 | `OSSetThreadSpecific` | 1 |  |  | 1 | 8000xxxx [~main] |  |
| 802C2540 | `__OSPSInit` | 1 |  |  | 1 | 8000xxxx |  |
| 802CCD70 | `OSSetResetCallback` |  |  | 1 (WiiSys 1) | 1 |  |  |
| 802CBDA0 | `OSJoinThread` | 1 |  |  | 1 | 8002xxxx |  |
| 802C25C0 | `OSGetAppGamename` | 1 |  |  | 1 | 8007xxxx [~SCR] |  |
| 802CC600 | `OSSleepTicks` | 1 |  |  | 1 | 8027xxxx |  |
| 802C9E00 | `OSRestart` |  |  | 1 (WiiSys 1) | 1 |  |  |
| 802CCE60 | `OSSetPowerCallback` |  |  | 1 (WiiSys 1) | 1 |  |  |
| 802CBEF0 | `OSResumeThread` | 1 |  |  | 1 | 8002xxxx |  |
| 802CCF50 | `fn_802CCF50` |  |  | 1 (WiiSys 1) | 1 |  |  |

#### MTX - 13 functions, 284 references (aurora defines 2 of them)

| address | function | engine | scripts (RSO) | Ubisoft Wii layer / Magma / edgeAnim | caller fns | engine caller blocks (64 KB) [hints] | aurora |
|---|---|---|---|---|---|---|---|
| 80373B30 | `PSVECMag` | 225 |  |  | 116 | 800Axxxx(11), 8001xxxx(9), 8003xxxx(7), 8015xxxx(7) [GRI, ~COB] | yes |
| 80373460 | `PSMTXIdentity` | 10 |  | 2 (WiiSys 2) | 12 | 8029xxxx(5), 8021xxxx(2), 8020xxxx, 8023xxxx |  |
| 80373A20 | `C_MTXOrtho` | 8 |  | 3 (WiiSys 3) | 10 | 8029xxxx(5), 8021xxxx(3) | yes |
| 803738A0 | `PSMTXTrans` | 10 |  |  | 4 | 8028xxxx(4) |  |
| 803734D0 | `PSMTXConcat` | 8 |  |  | 3 | 8020xxxx, 8028xxxx, 8029xxxx |  |
| 80373930 | `PSMTXScale` | 4 |  |  | 4 | 8028xxxx(2), 8029xxxx(2) |  |
| 80373960 | `PSMTXMultVec` | 3 |  |  | 3 | 8020xxxx(2), 8026xxxx |  |
| 80373770 | `PSMTXRotRad` | 3 |  |  | 1 | 8028xxxx |  |
| 803739C0 | `PSMTXMultVecSR` | 2 |  |  | 2 | 8020xxxx, 8026xxxx |  |
| 80373B10 | `fn_80373B10` | 2 |  |  | 2 | 8003xxxx, 8027xxxx |  |
| 803736A0 | `fn_803736A0` | 2 |  |  | 2 | 8029xxxx(2) |  |
| 80373AC0 | `PSVECAdd` | 1 |  |  | 1 | 8020xxxx |  |
| 80373AF0 | `PSVECScale` | 1 |  |  | 1 | 8020xxxx |  |

#### VI - 15 functions, 65 references (aurora defines 4 of them)

| address | function | engine | scripts (RSO) | Ubisoft Wii layer / Magma / edgeAnim | caller fns | engine caller blocks (64 KB) [hints] | aurora |
|---|---|---|---|---|---|---|---|
| 802D65B0 | `VIWaitForRetrace` | 14 |  | 10 (WiiSys 10) | 14 | 8029xxxx(5), 8007xxxx, 8027xxxx [WII] |  |
| 802D7570 | `VIFlush` | 5 |  | 4 (WiiSys 4) | 7 | 8029xxxx(2), 8000xxxx, 8007xxxx [main, WII] | yes |
| 802D7700 | `VISetBlack` | 6 |  | 3 (WiiSys 3) | 8 | 8029xxxx(3), 8000xxxx, 8007xxxx [main, WII] |  |
| 802D78C0 | `VIGetTvFormat` | 1 |  | 2 (WiiSys 2) | 3 | 8029xxxx | yes |
| 802D7BD0 | `VIGetDimmingCount` | 3 |  |  | 3 | 801Exxxx(3) |  |
| 802D5CA0 | `VISetPreRetraceCallback` | 3 |  |  | 2 | 8029xxxx(2) |  |
| 802D5CF0 | `VISetPostRetraceCallback` | 3 |  |  | 2 | 8029xxxx(2) |  |
| 802D7690 | `VISetNextFrameBuffer` | 2 |  | 1 (WiiSys 1) | 3 | 8029xxxx(2) |  |
| 802D9780 | `VISetRGBOverDrive` | 2 |  |  | 1 | 8029xxxx |  |
| 802D6060 | `VIInit` | 1 |  |  | 1 | 8000xxxx [main] | yes |
| 802D7920 | `VIGetDTVStatus` | 1 |  |  | 1 | 8029xxxx |  |
| 802D6B40 | `VIConfigure` | 1 |  |  | 1 | 8029xxxx | yes |
| 802D7BA0 | `fn_802D7BA0` | 1 |  |  | 1 | 8029xxxx |  |
| 802D7BB0 | `fn_802D7BB0` | 1 |  |  | 1 | 8029xxxx |  |
| 802D7790 | `VIGetNextField` | 1 |  |  | 1 | 8029xxxx |  |

#### KPAD - 51 functions, 59 references (aurora defines 10 of them)

| address | function | engine | scripts (RSO) | Ubisoft Wii layer / Magma / edgeAnim | caller fns | engine caller blocks (64 KB) [hints] | aurora |
|---|---|---|---|---|---|---|---|
| 8036ABE0 | `fn_8036ABE0` | 3 |  |  | 3 | 8002xxxx(3) |  |
| 8036AA10 | `KPADSetConnectCallback` | 2 |  |  | 2 | 8002xxxx(2) |  |
| 80369B00 | `KPADRead` | 1 |  | 1 (WiiSys 1) | 2 | 8002xxxx | yes |
| 80369B10 | `KPADReadEx` | 2 |  |  | 1 | 8002xxxx |  |
| 8036AC10 | `fn_8036AC10` | 2 |  |  | 1 | 8002xxxx |  |
| 8036AD80 | `KPADGetMplsWorkSize` | 2 |  |  | 1 | 8002xxxx |  |
| 8036AD90 | `KPADSetMplsWorkarea` | 2 |  |  | 1 | 8002xxxx |  |
| 8036B960 | `KPADGetUnifiedWpadStatus` | 1 |  |  | 1 | 8002xxxx | yes |
| 8036AAB0 | `KPADDisableDPD` | 1 |  |  | 1 | 8002xxxx | yes |
| 8036AAD0 | `KPADEnableDPD` | 1 |  |  | 1 | 8002xxxx | yes |
| 8036AAF0 | `fn_8036AAF0` | 1 |  |  | 1 | 8002xxxx |  |
| 8036A380 | `KPADInit` | 1 |  |  | 1 | 8002xxxx | yes |
| 80366BA0 | `KPADSetPosParam` | 1 |  |  | 1 | 8002xxxx | yes |
| 80366BC0 | `KPADSetHoriParam` | 1 |  |  | 1 | 8002xxxx | yes |
| 80366BE0 | `KPADSetDistParam` | 1 |  |  | 1 | 8002xxxx | yes |
| 80366C00 | `KPADSetAccParam` | 1 |  |  | 1 | 8002xxxx | yes |
| 8036AC40 | `KPADGetMplsStatus` | 1 |  |  | 1 | 8002xxxx |  |
| 8036AC50 | `fn_8036AC50` | 1 |  |  | 1 | 8002xxxx |  |
| 8036ADA0 | `KPADSetMplsAngle` | 1 |  |  | 1 | 8002xxxx |  |
| 8036ADB0 | `KPADSetMplsDirection` | 1 |  |  | 1 | 8002xxxx |  |
| 8036ADC0 | `KPADStartMplsCalibration` | 1 |  |  | 1 | 8002xxxx |  |
| 8036ADD0 | `KPADWorkMplsCalibration` | 1 |  |  | 1 | 8002xxxx |  |
| 80366DE0 | `KPADEnableAimingMode` | 1 |  |  | 1 | 8002xxxx |  |
| 8036ADE0 | `KPADStopMplsCalibration` | 1 |  |  | 1 | 8002xxxx |  |
| 8036ADF0 | `KPADEnableMplsZeroPlay` | 1 |  |  | 1 | 8002xxxx |  |
| 80366E00 | `KPADDisableAimingMode` | 1 |  |  | 1 | 8002xxxx | yes |
| 8036AE00 | `KPADEnableMplsDirRevise` | 1 |  |  | 1 | 8002xxxx |  |
| 8036AE10 | `KPADEnableMplsAccRevise` | 1 |  |  | 1 | 8002xxxx |  |
| 8036AE20 | `KPADEnableMplsDpdRevise` | 1 |  |  | 1 | 8002xxxx |  |
| 8036AE30 | `KPADDisableMplsZeroPlay` | 1 |  |  | 1 | 8002xxxx |  |
| 8036AE40 | `KPADDisableMplsDirRevise` | 1 |  |  | 1 | 8002xxxx |  |
| 8036AE50 | `KPADDisableMplsAccRevise` | 1 |  |  | 1 | 8002xxxx |  |
| 8036AE60 | `KPADDisableMplsDpdRevise` | 1 |  |  | 1 | 8002xxxx |  |
| 8036AE70 | `KPADIsEnableMplsZeroPlay` | 1 |  |  | 1 | 8002xxxx |  |
| 8036AE80 | `KPADIsEnableMplsDirRevise` | 1 |  |  | 1 | 8002xxxx |  |
| 8036AE90 | `KPADIsEnableMplsAccRevise` | 1 |  |  | 1 | 8002xxxx |  |
| 8036AEA0 | `KPADIsEnableMplsDpdRevise` | 1 |  |  | 1 | 8002xxxx |  |
| 8036AEB0 | `KPADSetMplsZeroPlayParam` | 1 |  |  | 1 | 8002xxxx |  |
| 8036AEC0 | `KPADSetMplsDirReviseParam` | 1 |  |  | 1 | 8002xxxx |  |
| 8036AED0 | `KPADSetMplsAccReviseParam` | 1 |  |  | 1 | 8002xxxx |  |
| 8036AEE0 | `KPADSetMplsDpdReviseParam` | 1 |  |  | 1 | 8002xxxx |  |
| 8036AEF0 | `KPADSetMplsDirReviseBase` | 1 |  |  | 1 | 8002xxxx |  |
| 8036AF00 | `KPADGetMplsZeroPlayParam` | 1 |  |  | 1 | 8002xxxx |  |
| 8036AF10 | `KPADGetMplsDirReviseParam` | 1 |  |  | 1 | 8002xxxx |  |
| 8036AF20 | `KPADGetMplsAccReviseParam` | 1 |  |  | 1 | 8002xxxx |  |
| 8036AF30 | `KPADGetMplsDpdReviseParam` | 1 |  |  | 1 | 8002xxxx |  |
| 8036AF40 | `KPADInitMplsZeroPlayParam` | 1 |  |  | 1 | 8002xxxx |  |
| 8036AF50 | `KPADInitMplsDirReviseParam` | 1 |  |  | 1 | 8002xxxx |  |
| 8036AF60 | `KPADInitMplsAccReviseParam` | 1 |  |  | 1 | 8002xxxx |  |
| 8036AF70 | `KPADInitMplsDpdReviseParam` | 1 |  |  | 1 | 8002xxxx |  |
| 8036AF80 | `KPADResetMpls` | 1 |  |  | 1 | 8002xxxx |  |

#### AX - 25 functions, 57 references (aurora defines 0 of them)

| address | function | engine | scripts (RSO) | Ubisoft Wii layer / Magma / edgeAnim | caller fns | engine caller blocks (64 KB) [hints] | aurora |
|---|---|---|---|---|---|---|---|
| 802F5DF0 | `AXSetVoiceState` | 10 |  |  | 8 | 801Exxxx(8) |  |
| 802F6200 | `fn_802F6200` | 5 |  |  | 4 | 801Exxxx(4) |  |
| 802F6370 | `AXSetVoiceRmtOn` | 4 |  |  | 3 | 801Exxxx(3) |  |
| 802F63D0 | `fn_802F63D0` | 4 |  |  | 3 | 801Exxxx(3) |  |
| 802F2C00 | `AXQuit` | 2 |  | 2 (WiiSys 2) | 4 | 8007xxxx, 801Exxxx [WII] |  |
| 802F4450 | `AXGetMode` | 4 |  |  | 4 | 801Exxxx(4) |  |
| 802F4440 | `AXSetMode` | 3 |  |  | 1 | 801Exxxx |  |
| 802F5FF0 | `fn_802F5FF0` | 3 |  |  | 3 | 801Exxxx(3) |  |
| 802F6180 | `fn_802F6180` | 2 |  |  | 2 | 801Exxxx(2) |  |
| 802F6260 | `fn_802F6260` | 2 |  |  | 2 | 801Exxxx(2) |  |
| 802F6470 | `fn_802F6470` | 2 |  |  | 2 | 801Exxxx(2) |  |
| 802F6050 | `fn_802F6050` | 1 |  |  | 1 | 801Exxxx |  |
| 802F60F0 | `AXSetVoiceSrc` | 1 |  |  | 1 | 801Exxxx |  |
| 802F6300 | `fn_802F6300` | 1 |  |  | 1 | 801Exxxx |  |
| 802F2BA0 | `AXInit` | 1 |  |  | 1 | 801Exxxx |  |
| 802F4BD0 | `AXRegisterCallback` | 1 |  |  | 1 | 801Exxxx |  |
| 802F4C20 | `AXRmtGetSamples` | 1 |  |  | 1 | 8002xxxx |  |
| 802F4460 | `AXGetAuxAReturnVolume` | 1 |  |  | 1 | 801Exxxx |  |
| 802F4CF0 | `AXRmtAdvancePtr` | 1 |  |  | 1 | 8002xxxx |  |
| 802F5D30 | `AXSetVoiceSrcType` | 1 |  |  | 1 | 801Exxxx |  |
| 802F5E60 | `fn_802F5E60` | 1 |  |  | 1 | 801Exxxx |  |
| 802F5EB0 | `AXSetVoiceAddr` | 1 |  |  | 1 | 801Exxxx |  |
| 802F2F50 | `AXFreeVoice` | 1 |  |  | 1 | 801Exxxx |  |
| 802F5FA0 | `fn_802F5FA0` | 1 |  |  | 1 | 801Exxxx |  |
| 802F2FD0 | `AXAcquireVoice` | 1 |  |  | 1 | 801Exxxx |  |

#### NAND - 20 functions, 46 references (aurora defines 0 of them)

| address | function | engine | scripts (RSO) | Ubisoft Wii layer / Magma / edgeAnim | caller fns | engine caller blocks (64 KB) [hints] | aurora |
|---|---|---|---|---|---|---|---|
| 802BF5C0 | `NANDClose` | 3 |  | 5 (WiiSys 5) | 3 | 8006xxxx |  |
| 802BF630 | `NANDCloseAsync` | 4 |  | 3 (WiiSys 3) | 7 | 8006xxxx(4) |  |
| 802BF440 | `NANDOpenAsync` | 2 |  | 3 (WiiSys 3) | 5 | 8006xxxx(2) |  |
| 802BE920 | `NANDSeekAsync` | 1 |  | 2 (WiiSys 2) | 3 | 8006xxxx |  |
| 802C0220 | `NANDChangeDirAsync` | 3 |  |  | 3 | 8006xxxx(3) |  |
| 802BE500 | `NANDDeleteAsync` | 2 |  | 1 (WiiSys 1) | 3 | 8006xxxx(2) |  |
| 802BE800 | `NANDWriteAsync` | 1 |  | 1 (WiiSys 1) | 2 | 8006xxxx |  |
| 802BE190 | `NANDCreateAsync` | 1 |  | 1 (WiiSys 1) | 2 | 8006xxxx |  |
| 802BE710 | `NANDReadAsync` | 1 |  | 1 (WiiSys 1) | 2 | 8006xxxx |  |
| 802C0850 | `NANDCheckAsync` |  |  | 1 (WiiSys 1) | 1 |  |  |
| 802BE880 | `NANDSeek` | 1 |  |  | 1 | 8006xxxx |  |
| 802BF1B0 | `fn_802BF1B0` | 1 |  |  | 1 | 8006xxxx |  |
| 802C01D0 | `fn_802C01D0` | 1 |  |  | 1 | 8006xxxx |  |
| 802BE9D0 | `NANDReadDirAsync` |  |  | 1 (WiiSys 1) | 1 |  |  |
| 802BEAB0 | `fn_802BEAB0` |  |  | 1 (WiiSys 1) | 1 |  |  |
| 802C02F0 | `NANDGetCurrentDir` |  |  | 1 (WiiSys 1) | 1 |  |  |
| 802BF320 | `NANDOpen` | 1 |  |  | 1 | 8006xxxx |  |
| 802BED50 | `NANDGetLengthAsync` |  |  | 1 (WiiSys 1) | 1 |  |  |
| 802BE6A0 | `NANDRead` | 1 |  |  | 1 | 8006xxxx |  |
| 802C0770 | `NANDInitBanner` |  |  | 1 (WiiSys 1) | 1 |  |  |

#### MIX - 27 functions, 44 references (aurora defines 0 of them)

| address | function | engine | scripts (RSO) | Ubisoft Wii layer / Magma / edgeAnim | caller fns | engine caller blocks (64 KB) [hints] | aurora |
|---|---|---|---|---|---|---|---|
| 80371470 | `MIXSetAuxA` | 3 |  |  | 3 | 801Exxxx(3) |  |
| 803714C0 | `MIXSetAuxB` | 3 |  |  | 3 | 801Exxxx(3) |  |
| 80371510 | `MIXSetAuxC` | 3 |  |  | 3 | 801Exxxx(3) |  |
| 8036FD40 | `MIXSetSoundMode` | 3 |  |  | 1 | 801Exxxx |  |
| 80372D80 | `fn_80372D80` | 3 |  |  | 3 | 801Exxxx(3) |  |
| 80371690 | `MIXSetFader` | 3 |  |  | 3 | 801Exxxx(3) |  |
| 80371420 | `MIXSetInput` | 2 |  |  | 2 | 801Exxxx(2) |  |
| 80371570 | `MIXSetPan` | 2 |  |  | 2 | 801Exxxx(2) |  |
| 80371600 | `MIXSetSPan` | 2 |  |  | 2 | 801Exxxx(2) |  |
| 80372E60 | `fn_80372E60` | 2 |  |  | 2 | 801Exxxx(2) |  |
| 80372F10 | `fn_80372F10` | 2 |  |  | 2 | 801Exxxx(2) |  |
| 8036FC00 | `MIXInit` | 1 |  |  | 1 | 801Exxxx |  |
| 80371450 | `MIXGetInput` | 1 |  |  | 1 | 801Exxxx |  |
| 803714A0 | `MIXGetAuxA` | 1 |  |  | 1 | 801Exxxx |  |
| 803714F0 | `MIXGetAuxB` | 1 |  |  | 1 | 801Exxxx |  |
| 8036FD20 | `MIXQuit` | 1 |  |  | 1 | 801Exxxx |  |
| 80371540 | `MIXGetAuxC` | 1 |  |  | 1 | 801Exxxx |  |
| 8036FD50 | `MIXInitChannel` | 1 |  |  | 1 | 801Exxxx |  |
| 80372DD0 | `fn_80372DD0` | 1 |  |  | 1 | 801Exxxx |  |
| 803715E0 | `MIXGetPan` | 1 |  |  | 1 | 801Exxxx |  |
| 80372E00 | `fn_80372E00` | 1 |  |  | 1 | 801Exxxx |  |
| 80372E30 | `fn_80372E30` | 1 |  |  | 1 | 801Exxxx |  |
| 80371670 | `MIXGetSPan` | 1 |  |  | 1 | 801Exxxx |  |
| 803716C0 | `MIXGetFader` | 1 |  |  | 1 | 801Exxxx |  |
| 80372EC0 | `fn_80372EC0` | 1 |  |  | 1 | 801Exxxx |  |
| 803716E0 | `MIXUpdateSettings` | 1 |  |  | 1 | 801Exxxx |  |
| 80372F70 | `MIXRmtSetVolumes` | 1 |  |  | 1 | 801Exxxx |  |

#### AXFX - 31 functions, 37 references (aurora defines 0 of them)

| address | function | engine | scripts (RSO) | Ubisoft Wii layer / Magma / edgeAnim | caller fns | engine caller blocks (64 KB) [hints] | aurora |
|---|---|---|---|---|---|---|---|
| 802FA000 | `AXFXChorusExpCallback` (addr taken 2) | 2 |  |  | 1 | 801Exxxx |  |
| 802F7A20 | `fn_802F7A20` (addr taken 2) | 2 |  |  | 1 | 801Exxxx |  |
| 802F6A40 | `AXFXReverbHiExpCallback` (addr taken 2) | 2 |  |  | 1 | 801Exxxx |  |
| 802FAC60 | `AXFXChorusExpCallbackDpl2` (addr taken 2) | 2 |  |  | 1 | 801Exxxx |  |
| 802F8D10 | `AXFXDelayExpCallback` (addr taken 2) | 2 |  |  | 1 | 801Exxxx |  |
| 802F9650 | `AXFXDelayExpCallbackDpl2` (addr taken 2) | 2 |  |  | 1 | 801Exxxx |  |
| 802F7830 | `fn_802F7830` | 1 |  |  | 1 | 801Exxxx |  |
| 802F6850 | `fn_802F6850` | 1 |  |  | 1 | 801Exxxx |  |
| 802FA8F0 | `fn_802FA8F0` | 1 |  |  | 1 | 801Exxxx |  |
| 802F7900 | `fn_802F7900` | 1 |  |  | 1 | 801Exxxx |  |
| 802F6920 | `fn_802F6920` | 1 |  |  | 1 | 801Exxxx |  |
| 802F9190 | `AXFXDelayExpInitDpl2` | 1 |  |  | 1 | 801Exxxx |  |
| 802F79C0 | `fn_802F79C0` | 1 |  |  | 1 | 801Exxxx |  |
| 802F89C0 | `AXFXDelayExpSettings` | 1 |  |  | 1 | 801Exxxx |  |
| 802F69E0 | `AXFXReverbHiExpShutdown` | 1 |  |  | 1 | 801Exxxx |  |
| 802FAA20 | `AXFXChorusExpSettingsUpdateDpl2` | 1 |  |  | 1 | 801Exxxx |  |
| 802F9A30 | `fn_802F9A30` | 1 |  |  | 1 | 801Exxxx |  |
| 802F8B50 | `AXFXDelayExpSettingsUpdate` | 1 |  |  | 1 | 801Exxxx |  |
| 802FB360 | `fn_802FB360` | 1 |  |  | 1 | 801Exxxx |  |
| 802F93C0 | `AXFXDelayExpSettingsDpl2` | 1 |  |  | 1 | 801Exxxx |  |
| 802FABD0 | `AXFXChorusExpShutdownDpl2` | 1 |  |  | 1 | 801Exxxx |  |
| 802F8C60 | `AXFXDelayExpShutdown` | 1 |  |  | 1 | 801Exxxx |  |
| 802F9C90 | `fn_802F9C90` | 1 |  |  | 1 | 801Exxxx |  |
| 802F94F0 | `AXFXDelayExpSettingsUpdateDpl2` | 1 |  |  | 1 | 801Exxxx |  |
| 802F95C0 | `AXFXDelayExpShutdownDpl2` | 1 |  |  | 1 | 801Exxxx |  |
| 802F9DC0 | `AXFXChorusExpSettingsUpdate` | 1 |  |  | 1 | 801Exxxx |  |
| 802F7670 | `fn_802F7670` | 1 |  |  | 1 | 801Exxxx |  |
| 802FA670 | `fn_802FA670` | 1 |  |  | 1 | 801Exxxx |  |
| 802F66B0 | `AXFXReverbHiExpInit` | 1 |  |  | 1 | 801Exxxx |  |
| 802F86F0 | `AXFXDelayExpInit` | 1 |  |  | 1 | 801Exxxx |  |
| 802F9F70 | `AXFXChorusExpShutdown` | 1 |  |  | 1 | 801Exxxx |  |

#### Bink - 21 functions, 35 references (aurora defines 0 of them)

| address | function | engine | scripts (RSO) | Ubisoft Wii layer / Magma / edgeAnim | caller fns | engine caller blocks (64 KB) [hints] | aurora |
|---|---|---|---|---|---|---|---|
| 80373DD0 | `BinkSetError` | 5 |  |  | 4 | 8026xxxx(4) |  |
| 803764A0 | `BinkNextFrame` | 3 |  |  | 1 | 8027xxxx |  |
| 80373E20 | `BinkGetError` | 3 |  |  | 3 | 8027xxxx(3) [Bink] |  |
| 80376810 | `BinkGoto` | 2 |  |  | 1 | 8027xxxx |  |
| 80374930 | `BinkOpen` | 2 |  |  | 1 | 8026xxxx |  |
| 80376BF0 | `BinkWait` | 2 |  |  | 2 | 8027xxxx(2) |  |
| 80376DB0 | `BinkPause` | 2 |  |  | 2 | 8027xxxx(2) |  |
| 803785D0 | `BinkOpenAX` (addr taken 2) | 2 |  |  | 1 | 8026xxxx |  |
| 8037EFC0 | `fn_8037EFC0` | 2 |  |  | 1 | 8027xxxx |  |
| 80374810 | `BinkGetFrameBuffersInfo` | 1 |  |  | 1 | 8026xxxx |  |
| 8037F080 | `fn_8037F080` | 1 |  |  | 1 | 8027xxxx |  |
| 80374910 | `BinkRegisterFrameBuffers` | 1 |  |  | 1 | 8026xxxx |  |
| 80376A60 | `BinkClose` | 1 |  |  | 1 | 8026xxxx |  |
| 80377270 | `BinkSetMemory` | 1 |  |  | 1 | 8026xxxx |  |
| 803764B0 | `BinkDoFrame` | 1 |  |  | 1 | 8027xxxx |  |
| 80374540 | `fn_80374540` | 1 |  |  | 1 | 8027xxxx [Bink] |  |
| 80374550 | `BinkSetIOSize` | 1 |  |  | 1 | 8026xxxx |  |
| 80374560 | `BinkSetIO` | 1 |  |  | 1 | 8026xxxx |  |
| 80374570 | `BinkSetSoundTrack` | 1 |  |  | 1 | 8026xxxx |  |
| 80373E30 | `BinkSetSoundSystem` | 1 |  |  | 1 | 8026xxxx |  |
| 80376F00 | `BinkGetRealtime` | 1 |  |  | 1 | 8027xxxx [Bink] |  |

#### WPAD - 11 functions, 32 references (aurora defines 11 of them)

| address | function | engine | scripts (RSO) | Ubisoft Wii layer / Magma / edgeAnim | caller fns | engine caller blocks (64 KB) [hints] | aurora |
|---|---|---|---|---|---|---|---|
| 802DDF30 | `WPADControlMotor` | 2 |  | 12 (WiiSys 12) | 5 | 8002xxxx(2) | yes |
| 802DE790 | `WPADControlSpeaker` | 6 |  |  | 5 | 8002xxxx(5) | yes |
| 802DD980 | `WPADProbe` | 1 |  | 1 (WiiSys 1) | 2 | 8002xxxx | yes |
| 802E0240 | `WPADIsDpdEnabled` | 2 |  |  | 2 | 8002xxxx(2) | yes |
| 802DDB30 | `WPADSetExtensionCallback` | 2 |  |  | 1 | 8002xxxx | yes |
| 802DD8C0 | `WPADDisconnect` | 1 |  |  | 1 | 8002xxxx | yes |
| 802DDD10 | `WPADGetInfoAsync` | 1 |  |  | 1 | 8002xxxx | yes |
| 802DC6A0 | `WPADRegisterAllocator` | 1 |  |  | 1 | 8002xxxx | yes |
| 802DC710 | `WPADGetSensorBarPosition` | 1 |  |  | 1 | 8002xxxx | yes |
| 802DFF60 | `WPADCanSendStreamData` | 1 |  |  | 1 | 8002xxxx | yes |
| 802DFFF0 | `WPADSendStreamData` | 1 |  |  | 1 | 8002xxxx | yes |

#### SC - 8 functions, 22 references (aurora defines 0 of them)

| address | function | engine | scripts (RSO) | Ubisoft Wii layer / Magma / edgeAnim | caller fns | engine caller blocks (64 KB) [hints] | aurora |
|---|---|---|---|---|---|---|---|
| 802D2270 | `SCGetAspectRatio` | 6 |  | 4 (WiiSys 4) | 6 | 8029xxxx(2) |  |
| 802D23C0 | `SCGetLanguage` | 1 |  | 5 (WiiSys 5) | 6 | 800Fxxxx |  |
| 802D0880 | `SCCheckStatus` | 1 |  |  | 1 | 8000xxxx [main] |  |
| 802D2350 | `SCGetEuRgb60Mode` | 1 |  |  | 1 | 8029xxxx |  |
| 802D2430 | `SCGetProgressiveMode` | 1 |  |  | 1 | 8029xxxx |  |
| 802D24F0 | `SCGetSoundMode` | 1 |  |  | 1 | 801Exxxx |  |
| 802D2640 | `fn_802D2640` | 1 |  |  | 1 | 8000xxxx [main] |  |
| 802D07E0 | `SCInit` | 1 |  |  | 1 | 8000xxxx [main] |  |

#### DVD - 8 functions, 14 references (aurora defines 8 of them)

| address | function | engine | scripts (RSO) | Ubisoft Wii layer / Magma / edgeAnim | caller fns | engine caller blocks (64 KB) [hints] | aurora |
|---|---|---|---|---|---|---|---|
| 8032E800 | `DVDGetDriveStatus` | 1 |  | 3 (WiiSys 3) | 2 | 8006xxxx | yes |
| 8032E730 | `DVDGetCommandBlockStatus` | 3 |  |  | 2 | 8003xxxx(2) | yes |
| 80329EE0 | `DVDFastOpen` | 2 |  |  | 2 | 8003xxxx(2) | yes |
| 8032A210 | `DVDClose` | 1 |  |  | 1 | 8003xxxx | yes |
| 80329BD0 | `DVDConvertPathToEntrynum` | 1 |  |  | 1 | 8003xxxx | yes |
| 8032A410 | `DVDReadAsyncPrio` | 1 |  |  | 1 | 8003xxxx | yes |
| 8032A5D0 | `DVDInit` | 1 |  |  | 1 | 8003xxxx | yes |
| 8032FF30 | `DVDSetAutoFatalMessaging` | 1 |  |  | 1 | 8000xxxx [main] | yes |

#### TRK - 4 functions, 12 references (aurora defines 0 of them)

| address | function | engine | scripts (RSO) | Ubisoft Wii layer / Magma / edgeAnim | caller fns | engine caller blocks (64 KB) [hints] | aurora |
|---|---|---|---|---|---|---|---|
| 802B8468 | `fn_802B8468` |  |  | 7 (Magma 7) | 3 |  |  |
| 802B8508 | `fn_802B8508` |  |  | 2 (Magma 2) | 1 |  |  |
| 802B8F00 | `InitMetroTRK` (addr taken 2) | 2 |  |  | 1 | 8000xxxx |  |
| 802B8F98 | `InitMetroTRK_BBA` | 1 |  |  | 1 | 8000xxxx |  |

#### HBM - 9 functions, 10 references (aurora defines 0 of them)

| address | function | engine | scripts (RSO) | Ubisoft Wii layer / Magma / edgeAnim | caller fns | engine caller blocks (64 KB) [hints] | aurora |
|---|---|---|---|---|---|---|---|
| 803452F0 | `HBMSetAdjustFlag` |  |  | 2 (WiiSys 2) | 1 |  |  |
| 80345130 | `HBMCreate` |  |  | 1 (WiiSys 1) | 1 |  |  |
| 80345250 | `HBMInit` |  |  | 1 (WiiSys 1) | 1 |  |  |
| 80345280 | `HBMCalc` |  |  | 1 (WiiSys 1) | 1 |  |  |
| 803452C0 | `HBMDraw` |  |  | 1 (WiiSys 1) | 1 |  |  |
| 80345330 | `fn_80345330` |  |  | 1 (WiiSys 1) | 1 |  |  |
| 80345360 | `HBMCreateSound` |  |  | 1 (WiiSys 1) | 1 |  |  |
| 803453C0 | `HBMDeleteSound` |  |  | 1 (WiiSys 1) | 1 |  |  |
| 803453D0 | `HBMUpdateSound` |  |  | 1 (WiiSys 1) | 1 |  |  |

#### ENC - 3 functions, 8 references (aurora defines 0 of them)

| address | function | engine | scripts (RSO) | Ubisoft Wii layer / Magma / edgeAnim | caller fns | engine caller blocks (64 KB) [hints] | aurora |
|---|---|---|---|---|---|---|---|
| 80334620 | `fn_80334620` |  |  | 4 (WiiSys 4) | 1 |  |  |
| 80334740 | `fn_80334740` |  |  | 3 (WiiSys 3) | 1 |  |  |
| 803345C0 | `fn_803345C0` |  |  | 1 (WiiSys 1) | 1 |  |  |

#### RSO - 5 functions, 5 references (aurora defines 0 of them)

| address | function | engine | scripts (RSO) | Ubisoft Wii layer / Magma / edgeAnim | caller fns | engine caller blocks (64 KB) [hints] | aurora |
|---|---|---|---|---|---|---|---|
| 802D0104 | `RSOFindExportSymbolAddr` | 1 |  |  | 1 | 8003xxxx [~memcpy] |  |
| 802D0580 | `RSOListInit` | 1 |  |  | 1 | 8003xxxx [~memcpy] |  |
| 802D06CC | `RSOLinkListFixed` | 1 |  |  | 1 | 8003xxxx [~memcpy] |  |
| 802D06E4 | `fn_802D06E4` | 1 |  |  | 1 | 8003xxxx [~memcpy] |  |
| 802D079C | `RSOGetFixedSize` | 1 |  |  | 1 | 8003xxxx [~memcpy] |  |

#### TPL - 2 functions, 5 references (aurora defines 0 of them)

| address | function | engine | scripts (RSO) | Ubisoft Wii layer / Magma / edgeAnim | caller fns | engine caller blocks (64 KB) [hints] | aurora |
|---|---|---|---|---|---|---|---|
| 802D3CA0 | `TPLGet` |  |  | 3 (WiiSys 3) | 2 |  |  |
| 802D3CC0 | `TPLGetGXTexObjFromPalette` | 1 |  | 1 (WiiSys 1) | 2 | 8027xxxx |  |

#### BASE(PPC) - 1 functions, 4 references (aurora defines 0 of them)

| address | function | engine | scripts (RSO) | Ubisoft Wii layer / Magma / edgeAnim | caller fns | engine caller blocks (64 KB) [hints] | aurora |
|---|---|---|---|---|---|---|---|
| 802FB400 | `PPCSync` | 4 |  |  | 3 | 8029xxxx(2), 8020xxxx |  |

#### CX - 2 functions, 2 references (aurora defines 0 of them)

| address | function | engine | scripts (RSO) | Ubisoft Wii layer / Magma / edgeAnim | caller fns | engine caller blocks (64 KB) [hints] | aurora |
|---|---|---|---|---|---|---|---|
| 80328D80 | `CXGetUncompressedSize` |  |  | 1 (WiiSys 1) | 1 |  |  |
| 80328DC0 | `CXUncompressLZ` |  |  | 1 (WiiSys 1) | 1 |  |  |

#### AI - 1 functions, 1 references (aurora defines 0 of them)

| address | function | engine | scripts (RSO) | Ubisoft Wii layer / Magma / edgeAnim | caller fns | engine caller blocks (64 KB) [hints] | aurora |
|---|---|---|---|---|---|---|---|
| 802F1D50 | `AIInit` | 1 |  |  | 1 | 801Exxxx |  |

#### DB - 1 functions, 1 references (aurora defines 0 of them)

| address | function | engine | scripts (RSO) | Ubisoft Wii layer / Magma / edgeAnim | caller fns | engine caller blocks (64 KB) [hints] | aurora |
|---|---|---|---|---|---|---|---|
| 80328F10 | `DBInit` | 1 |  |  | 1 | 8000xxxx |  |

#### WENC - 1 functions, 1 references (aurora defines 0 of them)

| address | function | engine | scripts (RSO) | Ubisoft Wii layer / Magma / edgeAnim | caller fns | engine caller blocks (64 KB) [hints] | aurora |
|---|---|---|---|---|---|---|---|
| 802D9D9C | `WENCGetEncodeData` | 1 |  |  | 1 | 8002xxxx |  |
