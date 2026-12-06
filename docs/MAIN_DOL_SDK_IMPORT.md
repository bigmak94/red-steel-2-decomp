# main.dol library import (src/sdk)

Import of the public reference decompilations of the libraries inside Red Steel 2's `main.dol` (see
`docs/MAIN_DOL_LIBS_MAP.md`, sections 2 and 6) into the repo, one source file per original object, with the compiler
flags that reproduce RS2's code. Nothing in `config/`, `src/LyN/`, `configure.py` or other tools was touched.

## 1. Result

- **344 source files** in `src/sdk/` (`.c`/`.cpp`/`.cp`; 5,241 functions) plus 11 headers that sit beside the
  `sdk_2009-12-11` sources, **846 reference header files** in `include/sdk/`, 31 flag profiles (`sdk*` keys of
  `tools/fmatch_flags.json`), `src/sdk/MANIFEST.tsv` (file -> reference source, profile, compiler, counts) and
  `src/sdk/validated_names.tsv` (see 7.1).
- **2,716 of the 3,508 library functions of main.dol (77%)** are now reproduced byte-for-byte (instruction words equal
  outside relocation fields, same relocation layout, same call targets). 2,793 of the 3,177 functions of these
  sources that exist in main.dol under a name match (the count is higher than 2,716 because inline/weak copies and
  duplicate names match the same original function more than once).
- All 344 files compile with the profile that `fmatch.py` selects from their folder, with zero compile errors.
- Skipped on purpose: Bink (no source exists), MIX (see 5), everything above 0x80385988 (Ubisoft code).

## 2. How a function is judged "OK"

Two checkers were used.

1. **Official**: `python tools/fmatch.py check FILE -q` (objdiff based). Run on a sample of 51 files (section 6), all
   of which compile. It is *strict*, and it under-counts these files for three reasons that have nothing to do with
   the code:
   - Function names: 75 exact/near names of `build/tmp/sdk/renames.txt` are still `fn_XXXX` in `config/RD2E41/symbols.txt`
     (e.g. `OSCreateThread`, `OSResumeThread`, `DVDClose`, `GXFlush`, `GXSetTevColorIn`, `VIFlush`), and every BTE,
     KPAD-patch, HBM-synth and libjpeg-static function is unnamed or "inferred" only. fmatch prints `[??]` for those.
   - Data symbols: the original names static/bss data `RunQueueBits_8054E3C8` (dtk adds the address) while the
     source has `RunQueueBits`; `fmatch` only accepts that for `lbl_1_bss_*`, so otherwise identical functions show
     99.x% (instruction `A` mismatch on the sda21 operand).
   - Pooled constants: ours are `@123`, the original `lbl_805506xx` (fmatch accepts this only when the bytes can be
     compared).
2. **Relaxed** (`build/tmp/sdk_import/chk.py`, same flags, same compiler call as `fmatch`): finds the original
   function by name, or through `renames.txt` for the pending names, or (functions >= 40 bytes) by identical masked
   bytes in the library part of the target objects; requires identical instruction words outside relocation fields,
   identical relocation positions/types and identical call/branch targets (names canonicalised through
   `renames.txt`). Data symbol names are not compared. 73 of the OK functions were found by content (name differs or
   is unknown), 23 have a callee that is still unnamed in the original (counted OK, callee unverifiable), 387 are
   tiny (<= 16 bytes). All numbers below are from this checker unless stated otherwise.

## 3. Layout, profiles, compilers

`src/sdk/<dir>/` is compiled with the profile `sdk_<dir>` if it exists in `tools/fmatch_flags.json`, else `sdk`.
Per-file compiler/flag differences are therefore separate folders (this is also the table to use for `configure.py`;
every file is listed in `src/sdk/MANIFEST.tsv` with its reference path).

| folder(s) | files | reference | compiler / flags (besides `-proc gekko -align powerpc -enum int -fp hardware -nosyspath`) |
|---|---|---|---|
| ai arc ax axfx base db dsp dvd enc esp euart exi fs gx ipc mem mtx os pad si tpl usb wud_xb | 85 | Xenoblade `libs/RVL_SDK` | Wii/1.1 `-O4,p -inline auto -ipa file -lang=c -fp_contract off -func_align 16 -str reuse -enc SJIS`, headers `include/sdk/{xb,pes,rvl}` (profile `sdk`) |
| sc | 3 | Xenoblade | same but **Wii/1.0** (SC Mar 2009 patch build) |
| gx_bump | 1 | Xenoblade GXBump.c | **Wii/1.0** (as in Xenoblade) |
| os_utf, wenc | 2 | Xenoblade | **GC/3.0a5.2**; wenc `-func_align 4` |
| enc_jp | 1 | Xenoblade encjapanese.c | as `sdk` plus `-enc UTF8` |
| msl | 46 | Xenoblade `PowerPC_EABI_Support/MSL_C` | Wii/1.1 `-O4,p -use_lmw_stmw on -str reuse,pool,readonly -fp_contract off -inline on -ipa file -func_align 4` |
| runtime / runtime_eh / runtime_rtti | 7 / 2 / 1 | Xenoblade Runtime | Wii/1.1 `-use_lmw_stmw on -str reuse,pool,readonly -gccinc -common off -inline on -func_align 4`; `_eh` adds `-Cpp_exceptions on`, `_rtti` adds `-Cpp_exceptions on -RTTI on` (New.cp, MWRTTI.cp) |
| trk / trk_pool / trk_nopool | 18 / 3 / 1 | Xenoblade MetroTRK | **Wii/1.0a** `-use_lmw_stmw on -inline on -func_align 4`; `_pool` adds `-str pool` (dolphin_trk_glue, support, msghndlr); `_nopool` adds `-inline auto -pool off` (targimpl) |
| ndev | 2 | Xenoblade NdevExi2A | GC/3.0a5.2 `-lang=c99 -inline auto -ipa file -func_align 4` |
| hbm | 30 | Xenoblade `hbm` (nw4hbm, homebutton) | Wii/1.0a `-lang=c++ -inline auto -ipa file -fp_contract off -func_align 16 -sdata 0 -sdata2 0 -RTTI on -DHBM_VERSION=20090303 -enc UTF-8` (UTF-8 is needed for HBMBase.cpp's `L'？'`) |
| gx_gari (7), vi_gari (2), nand_gari (4), os_gari (4), si_gari (1), ipc_gari (1), axfx_gari (1), nwc24_gari (3) | 23 | Garigari (SMG2) `src/RVL_SDK` | **Wii/1.0** `-lang=c -ipa file -fp_contract off -func_align 16 -str reuse -DVERSION=0 -DREVOLUTION`, headers `include/sdk/gari/*` (Garigari's own header set, incompatible with the Xenoblade one) |
| bte | 56 | Garigari `src/RVL_SDK/bte` | **GC/3.0a5.2** `-O4,p -inline auto,level=3 -ipa file -sdata 8 -sdata2 8 -str reuse` (Garigari's `RVLLibGC` flags), headers `include/sdk/gari/{bte_src,shim,...}` |
| bte_wii | 8 | Garigari | **Wii/1.0** `-ipa file -func_align 16` (gki_buffer, gki_ppc, gki_time, hcisu_h2, bte_logmsg, uusb_ppc, bte_main, btu_task1) |
| kpad, wpad, rso, cx | 3, 6, 1, 1 | robojumper `sdk_2009-12-11` | **Wii/1.0** `-lang c99 -cwd include -enc sjis -trigraphs on -flag no-cats -O4,p -ipa file -DNDEBUG`, headers `include/sdk/{r09,r09src}` (kpad and wpad also see `src/sdk/wud`) |
| wud | 2 | sdk_2009-12-11 `wpad/WUD.c` | as above but **without `-DNDEBUG`** (the original keeps the `WUD_DEBUGPrint` stub calls) |
| jpeg | 42 | IJG libjpeg 7 (`libjpeg7/jpeg-7`) | Wii/1.1 `-O4,s -opt nopeephole -use_lmw_stmw on -inline auto -pragma "pool_data off" -lang c -prefix include/sdk/jpeg/prefix.h` (prefix: `typedef unsigned char boolean`, `HAVE_BOOLEAN`, `getenv`; run from the repo root because `-prefix` is relative) |

Findings worth knowing for the build: the patch builds (SC Mar 19, WPAD Mar 25, KPAD May 18, RSO, CX) are Wii/1.0, not 1.1;
BTE is built by the *GC* compiler 3.0a5.2 with `-sdata 8 -sdata2 8` (this took BTE from 55% to 99% of its functions);
WUD keeps its debug-print stubs (no `-DNDEBUG`); Garigari's SDK 2007 sources match RS2 slightly better with Wii/1.0 than with 1.1
(GXTexture, vi, OSAudioSystem, OSRtc, scsystem).

## 4. Per module

"in main.dol" = functions in the module's address range (`docs/MAIN_DOL_LIBS_MAP.md` 3.2, libjpeg 0x80041C2C-0x8006558C);
"matched" = distinct main.dol functions reproduced; "OK / known" = functions of our files that match / that exist in
main.dol under a name (known includes inferred names from renames.txt).

| module | files | in main.dol | matched | OK / known |
|---|---|---|---|---|
| Runtime | 10 | 57 | 39 (68%) | 41 / 53 |
| MSL C | 46 | 143 | 97 (68%) | 99 / 121 |
| MetroTRK | 22 | 143 | 125 (87%) | 125 / 129 |
| NdevExi2A | 2 | 17 | 15 (88%) | 15 / 15 |
| NAND | 4 | 61 | 48 (79%) | 48 / 49 |
| OS | 33 | 264 | 232 (88%) | 242 / 266 |
| PAD | 1 | 1 | 1 (100%) | 1 / 2 |
| RSO | 1 | 18 | 7 (39%) | 7 / 13 |
| SC | 3 | 45 | 43 (96%) | 45 / 46 |
| SI | 2 | 11 | 11 (100%) | 11 / 11 |
| TPL | 1 | 3 | 3 (100%) | 3 / 3 |
| USB | 1 | 14 | 14 (100%) | 14 / 14 |
| VI | 2 | 46 | 34 (74%) | 35 / 40 |
| WENC | 1 | 1 | 1 (100%) | 1 / 1 |
| WPAD | 6 | 130 | 107 (82%) | 108 / 128 |
| WUD | 3 | 92 | 41 (45%) | 42 / 80 |
| AI | 1 | 12 | 12 (100%) | 12 / 12 |
| ARC | 1 | 12 | 12 (100%) | 12 / 12 |
| AX | 8 | 91 | 79 (87%) | 80 / 81 |
| AXFX | 5 | 53 | 16 (30%) | 16 / 16 |
| BASE | 1 | 24 | 24 (100%) | 24 / 24 |
| BTE | 64 | 731 | 722 (99%) | 723 / 731 |
| CX | 1 | 2 | 2 (100%) | 2 / 2 |
| DB | 1 | 5 | 5 (100%) | 5 / 5 |
| DSP | 3 | 15 | 15 (100%) | 15 / 15 |
| DVD | 8 | 118 | 117 (99%) | 117 / 119 |
| ENC | 3 | 35 | 6 (17%) | 6 / 11 |
| ESP | 1 | 9 | 9 (100%) | 9 / 9 |
| EUART | 1 | 3 | 3 (100%) | 3 / 3 |
| EXI | 3 | 22 | 4 (18%) | 4 / 22 |
| FS | 1 | 25 | 23 (92%) | 23 / 24 |
| GX | 14 | 193 | 178 (92%) | 178 / 186 |
| HBM | 30 | 540 | 239 (44%) | 291 / 432 |
| IPC | 4 | 37 | 35 (95%) | 35 / 37 |
| KPAD (+KMPLS) | 3 | 134 | 105 (78%) | 105 / 134 |
| MEM | 4 | 17 | 12 (71%) | 13 / 16 |
| MIX | 0 | 31 | 0 | - |
| MTX | 4 | 17 | 14 (82%) | 14 / 16 |
| NWC24 (shutdown helpers) | 3 | - | - | 2 / 3 |
| libjpeg 7 | 42 | 336 | 266 (79%) | 267 / 296 |
| **total** | **344** | **3,508** | **2,716 (77%)** | **2,793 / 3,177** |

(The "files" column counts the variant folders of a module: OS = os 28 + os_gari 4 + os_utf 1, GX = gx 6 + gx_bump 1 +
gx_gari 7, WUD = wud 2 + wud_xb 1, and so on; `src/sdk/MANIFEST.tsv` has the per-file numbers.)

## 5. What is left and why

- **MIX (31 functions)**: not imported. The only reference is doldecomp/melee's GameCube `mix.c`; the Wii MIX has the
  AuxC bus, remote-speaker code and different function sizes (e.g. `MIXInitChannel` 0x16C4, `MIXUpdateSettings` 0x1694),
  so it is a rewrite, not a small edit. HBM's private HBMMIX/HBMSYN/HBMSEQ have no source either.
- **Bink**: no source exists (skipped as instructed).
- **AXFX 16/53**: Xenoblade/Garigari only have Hooks, LfoTable, SrcCoef, ReverbHi and ReverbHiExp; chorus, delay and
  ReverbStd (and their Exp variants) have no reference source.
- **HBM 239/540**: Xenoblade's hbm tree is partly NonMatching (lyt_window, lyt_textBox, lyt_picture, ut_TextWriterBase,
  HBMBase...) and has no HBMSyn/Mix/Seq/Audio sources. A struct-layout shift of 24 bytes shows in `Layout::BuildPaneObj`
  (the RS2 build differs from the Xenoblade one there).
- **WUD 41/92, ENC 6/35, EXI 4/22, RSO 7/18**: the Dec 2009 `WUD.c`/`RSOLink.c` are newer than RS2's Mar 2009 patch
  build (size differences of a few instructions, missing Wii Fit/patch-download code paths, the `WUD_DEBUGPrint` stub
  calls); `EXIBios.c` differs in the source expression of `Ecb[chan]` (RS2 saves r25-r31 where Xenoblade/Garigari save
  r23-r31), NonMatching in both references; ENC's Shift-JIS converters are unnamed and `encjapanese` is a JP-only file.
- **KPAD 105/134, KMPLS**: remaining differences are single instruction-scheduling swaps (e.g. `cmpwi`/`add` order),
  not struct layout; `read_kpad_ext` (RS2: 2840 bytes, source: 4040) and `KPADInitEx`/`KPADiSamplingCallback` differ in
  code (newer extension handling in the Dec 2009 source).
- **WPAD 107/130**: the rest is extension parsing (`__parse_ext_data`, `__wpadGetExtType`, `__parse_cl_data`,
  `__parse_vs_data`), `__wpadInitSub`, `WPADiSendSetReportType`, `__wpadFmt2Size` etc. (Dec 2009 has more extension types).
- **MSL 97/143, Runtime 39/57**: fdlibm (`e_*`, `k_*`, `s_*` files) is in the 91-99% range with 1-2 swapped instructions
  or different sizes (e.g. `__ieee754_acos` 700 vs 716 bytes: no flag/compiler variant tried (Wii/1.0-1.7, GC/3.0a5.2,
  `-O3/-O2/-O4,s`, `-fp_contract on`, `-ipa off`) changes this), `alloc.c` pool functions differ, `__mem.c`
  memcpy/memset are engine-side copies; many other functions of these files are not linked (dead-stripped) in main.dol.
- **libjpeg 266/336**: the ~50 big unmatched functions are `jdhuff.c` `decode_mcu_*` (RS2 is 14-53% smaller), `jcmaster`/
  `jcparam`/`jcprepct`/`jdmainct`/`jdmaster`/`jdapimin`/`jquant1` init functions (inlining), plus the Ubisoft memory
  back end (`jpeg_get_small/large`, `jpeg_mem_*`) and source manager, which are not IJG code (`jmemnobs.c` was never imported;
  `jdatasrc.c`, `jdatadst.c`, `jdtrans.c` were dropped, no counterpart in main.dol).
- **OS 232/264, NAND/VI**: the Garigari files are the 2007 SDK, so a few functions differ (`OSNet`, `OSReset`
  `__OSReturnToMenu`, `OSExec` boot functions, `vi3in1`); `OSThread` `OSSetThreadSpecific`/`OSGetThreadSpecific` and
  `OSSleepTicks`, `SleepAlarmHandler` have a different body in RS2.
- **Not linked / not in main.dol**: 2,064 functions of our objects have no counterpart in main.dol (the original linker
  dropped unreferenced functions, e.g. 10 of the 12 functions of CXUncompression.c, BTE's optional profile code, `GDBase`). They are
  harmless for checking, but a re-link needs dead-stripping or dropping them.

## 6. Official `fmatch` run (sample)

Run on 51 files chosen to cover every module (`python tools/fmatch.py check FILE -q`; a full run of the 344 files needs 1-7 s per
function (the machine was shared with other agents), so only a sample was done). Columns: strict `[OK]`, `[xx.x%]`, `[??]` (name not known to fmatch), and the relaxed
OK / known for the same file.

| file | strict OK | strict <100% | `[??]` | relaxed OK / known |
|---|---|---|---|---|
| ai/ai.c | 6 | 6 | 5 | 12 / 12 |
| arc/arc.c | 9 | 0 | 6 | 12 / 12 |
| ax/AXAux.c | 0 | 6 | 17 | 21 / 21 |
| axfx_gari/AXFXReverbHiExp.c | 2 | 1 | 4 | 7 / 7 |
| base/PPCArch.c | 24 | 0 | 21 | 24 / 24 |
| bte/bta_dm_act.c | 0 | 0 | 57 | 56 / 56 |
| bte/bta_dm_pm.c | 0 | 0 | 8 | 8 / 8 |
| bte/hcicmds.c | 0 | 0 | 125 | 59 / 59 |
| cx/CXUncompression.c | 2 | 0 | 10 | 2 / 2 |
| db/db.c | 5 | 0 | 3 | 5 / 5 |
| dsp/dsp.c | 5 | 4 | 6 | 9 / 9 |
| dvd/dvd.c | 6 | 44 | 41 | 49 / 50 |
| dvd/dvd_broadway.c | 5 | 25 | 32 | 32 / 32 |
| enc/encunicode.c | 2 | 4 | 20 | 2 / 6 |
| esp/esp.c | 9 | 0 | 33 | 9 / 9 |
| euart/euart.c | 0 | 3 | 5 | 3 / 3 |
| exi/EXIBios.c | 1 | 15 | 12 | 1 / 19 |
| fs/fs.c | 0 | 19 | 21 | 23 / 24 |
| gx_gari/GXMisc.c | 12 | 5 | 9 | 20 / 22 |
| gx_gari/GXTexture.c | 31 | 0 | 1 | 31 / 31 |
| hbm/HBMBase.cpp | 4 | 1 | 76 | 16 / 36 |
| hbm/HBMGUIManager.cpp | 31 | 8 | 15 | 53 / 53 |
| ipc/ipcclt.c | 17 | 5 | 4 | 20 / 22 |
| jpeg/jdhuff.c | 3 | 4 | 4 | 5 / 10 |
| jpeg/jfdctint.c | 32 | 0 | 0 | 32 / 32 |
| jpeg/jidctint.c | 32 | 0 | 0 | 32 / 32 |
| kpad/KMPLS.c | 1 | 49 | 20 | 34 / 50 |
| kpad/KPAD.c | 9 | 18 | 88 | 67 / 78 |
| mem/mem_allocator.c | 4 | 1 | 3 | 5 / 5 |
| msl/ansi_fp.c | 8 | 2 | 0 | 8 / 10 |
| msl/printf.c | 11 | 3 | 11 | 13 / 16 |
| mtx/mtx.c | 9 | 0 | 27 | 9 / 9 |
| nand_gari/nand.c | 15 | 1 | 14 | 20 / 20 |
| ndev/DebuggerDriver.c | 1 | 6 | 2 | 9 / 9 |
| nwc24_gari/NWC24Manage.c | 0 | 1 | 10 | 1 / 1 |
| os/OS.c | 12 | 8 | 5 | 19 / 20 |
| os/OSThread.c | 5 | 14 | 20 | 22 / 26 |
| pad/Pad.c | 1 | 0 | 27 | 1 / 2 |
| rso/RSOLink.c | 5 | 8 | 29 | 7 / 13 |
| runtime_eh/Gecko_ExceptionPPC.cp | 6 | 8 | 16 | 8 / 15 |
| sc/scsystem.c | 2 | 18 | 24 | 23 / 24 |
| si_gari/SIBios.c | 2 | 7 | 2 | 9 / 9 |
| tpl/TPL.c | 3 | 0 | 1 | 3 / 3 |
| trk/msgbuf.c | 7 | 7 | 14 | 14 / 14 |
| trk_nopool/targimpl.c | 33 | 0 | 44 | 34 / 34 |
| usb/usb.c | 10 | 2 | 41 | 14 / 14 |
| vi_gari/vi.c | 1 | 15 | 17 | 23 / 26 |
| wenc/wenc.c | 1 | 0 | 0 | 1 / 1 |
| wpad/WPAD.c | 32 | 29 | 104 | 76 / 85 |
| wud/WUD.c | 10 | 25 | 83 | 37 / 75 |
| wud_xb/WUDHidHost.c | 1 | 1 | 3 | 4 / 4 |
| **sum** | **427** | **373** | **1,140** | **1,004 / 1,159** |

All 51 compile; where the strict count is far below the relaxed one the difference is the naming issue of section 2
(`[??]` and data symbol names), e.g. the `[xx.x%]` results of `fs.c` (`ISFS_OpenLib`: `__fsInitialized_8054E930@sda21` vs `__fsInitialized@sda21`,
`@1687_8048FEB8` vs `@1301`) or `OSThread.c` (`RunQueueBits_8054E3C8`) differ only by operand names.

## 7. Source edits to the references

Everything is a verbatim copy except:

- `src/sdk/wpad/WPAD.h` (struct `wpad_cb_st`): RS2's Mar 2009 build has no `vsmCallback` and no `at_0xae4` before 0xb74,
  and a different tail order. The fields were reordered from the code of `__wpadClearControlBlock`
  (`parseMPBuf 0xb9c, certProbeByte, mplsCBState, mplsUptimeMs 0xb9f, dpdBusy 0xba0, interleaveFlags, at_0xba2,
  noParseExtCount 0xba3, certMayVerifyByCalibBlock 0xba4, mplsCBReadAddress 0xba8, lastMplsCalibCRC, lastMplsCalibID,
  certProbeStartingValue, pendingPwmDuty, vsmCallback, at_0xae4, currPwmDuty 0xbbc, extErr 0xbbd, extDataLength,
  extDevType, extDataBuf 0xbc0`). WPAD.c 52 -> 76 OK, WPADHIDParser.c 12 -> 22, WPADMem.c 1 -> 2.
- `include/sdk/r09/revolution/kpad.h`: `WPADBKStatus bk` removed from the `KPADUnifiedWpadStatus` union (RS2's union is
  0x3e bytes, `sizeof` 0x40 instead of 0x42), and `src/sdk/kpad/KPAD.c`: `u32 at_0x660` before `controlMplsCb`.
  KPAD.c 38 -> 67 OK.
- `src/sdk/wpad/debug_msg.c`, `src/sdk/wud/debug_msg.c`: the `#include` of a Xenoblade header removed (the stubs need none).
- `include/sdk/gari/shim/{string,stdio,stdlib}.h`: minimal C prototypes (Garigari's MSL has only `cstring` style headers)
  needed by the BTE sources.
- Reference headers were copied unchanged (Xenoblade `include/`, `libs/RVL_SDK/include`, `libs/PowerPC_EABI_Support/include`,
  `libs/NdevExi2A/include`, `hbm/include`; Garigari `libs/{RVL_SDK,MSL_C,MSL_C++,Runtime}/include` and `src/RVL_SDK/bte/*.h`;
  sdk_2009-12-11 `include/` and `source/buildstamp.h`; libjpeg 7 `*.h` plus the existing `jconfig.h`/`prefix.h`).

### 7.1 By-products

- `src/sdk/validated_names.tsv`: **1,024 functions that are still `fn_XXXX` in `config/RD2E41/symbols.txt`** but are
  byte-matched by a function of `src/sdk` (columns: address, current name, matched name, source file). It includes
  713 BTE functions that were only "inferred" from Xenoblade's symbol sizes and are now confirmed by code, the 75 pending
  exact/near names, libjpeg statics with duplicate names (`emit_byte`, `start_pass`... need `scope:local`) and the KPAD /
  WPAD / HBM names. Not applied (config is not mine); applying them would also make the official `fmatch` see them.
- `build/tmp/sdk_import/` (scratch, not committed): `chk.py` (relaxed checker, `-v`, `worddiff()` helper), `runall.py`,
  `offpairs.py` (finds struct offset shifts between a source and the original: this is what fixed WPAD/KPAD),
  `select.py`/`compare.py` (candidate choice between Xenoblade/Garigari/sdk_2009), `coverage.py`, `setprof.py`
  (regenerates the `sdk*` keys of `tools/fmatch_flags.json`; re-reads the file before writing), `manifest.py`,
  candidate sets `cand_xb/`, `cand_gari/`, `cand_r09/`, result JSONs and the official run logs `fm/`.

## 8. Decisions for the lead

1. **Apply `src/sdk/validated_names.tsv` to symbols.txt?** (1,024 names; then the official fmatch numbers rise a lot.)
2. **fmatch strictness**: treating a target data name `X_<8 hex>` as equal to the source name `X` (and anonymous pooled
   constants) in `const_equivalent` would remove most strict `[99.x%]` results on these files.
3. **Per-object flags in the real build**: the variant folders in section 3 are the exceptions (Wii/1.0 for SC, WPAD, KPAD,
   RSO, CX, GXBump, the Garigari folders and 8 BTE files; GC/3.0a5.2 for BTE, OSUtf, wenc, NdevExi2A; Wii/1.0a for TRK and
   HBM; WUD without NDEBUG). Do you want these as `configure.py` units with the same names?
4. **Size/provenance**: `src/sdk` is 5.7 MB and `include/sdk` 5.0 MB (third-party reference code: Nintendo SDK
   decompilations, Broadcom BTE, IJG libjpeg). Commit all, or keep BTE/HBM/jpeg out?
5. **Dead code**: 2,064 functions in our objects are not in main.dol; a byte-identical relink needs the original
   dead-stripping or dropping them (e.g. a `-opt dead`-style link or source `#if 0`).
6. MIX has no usable reference; Bink none. They stay as asm.
