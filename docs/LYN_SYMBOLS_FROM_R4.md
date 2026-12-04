# LyN engine names from Rabbids: Travel in Time (SR4P41)

Generated 2026-12-05. This page explains how function names (and some data names) were moved from the
Raving Rabbids: Travel in Time symbol file (Wii, SR4P41, LyN engine, 2011) to Red Steel 2 (RD2E41).

* Function proposals: `build/tmp/r4names/renames.txt` (8 026 rows). Columns: our address, our current
  name, proposed R4 mangled name, our size, R4 size, confidence, evidence, our engine-map subsystem,
  demangled signature.
* Data and global proposals: `build/tmp/r4names/data_renames.txt` (701 rows: 258 vtables, 443 objects).
* Scripts (run them again after `config/RD2E41/symbols.txt` changes, in this order): `parse_asm.py`,
  `vtables.py`, `natives.py`, `align2.py`, `align2.py --names`, `build_renames.py`
  (`--validate` gives the precision table), `align_data.py <.bss|.sdata|.data|.rodata>`,
  `build_data_renames.py`, `stats.py`. `demangle.py NAME...` prints a readable C++ signature.
* Input: `rs2_refs/rabbids4_syms/symbols.txt` + `splits.txt`, copied to `build/tmp/r4names/r4_*.txt`.
  These are from the community repo `Sblorgotech/rabbids4`. They are names, addresses and sizes
  only. We do not have the R4 binary.

Nothing in `config/`, `src/` or `include/` was changed.

## 1. Method

We do not have the R4 binary, so we cannot compare instruction bytes. The match uses the
**function size sequence**, which is the same in both games when the code is the same. The
**link order** is mostly the same in both games, and our own binary supplies the checks.

1. **Seeds.** We take k-mers of consecutive function sizes (k = 3, 4 or 5, with a minimum total size)
   that occur exactly once in our `.text` and once in R4's `.text`. Large unique sizes (>= 0x300) are also
   seeds. This gives 8 121 seed pairs (8 536 when the ~720 already-shared names, `_C` script API and SDK,
   are added as extra seeds for the production run).
2. **Chaining.** A sparse dynamic program joins seeds that are colinear: both indices increase and the gaps
   are similar, with a window of 300 functions. Each chain is scored in bits: the sum over equal-size pairs
   of -log2(frequency of that size in R4). A chain is accepted if it has 60 bits or more. A chain with
   22 bits or more is accepted only if it continues the extrapolated position of an accepted neighbour
   (within 400 functions). This step removed all the false chains that had first matched Quazal, AiLive
   and Flash code.
3. **Filling.** Inside each chain, and between consecutive accepted pairs when the two gaps have similar
   lengths, a Needleman-Wunsch alignment on sizes is run. Scores: equal +3, within 8% or 0x10 +1, within
   25% -0.5, otherwise -2, gap -1.5. Chain ends are extended with banded X-drop alignment.
4. **Checks on our side** (`argcheck.py`, `build_renames.py`):
   * **Argument registers.** In our asm, find the registers r3-r10 and f1-f8 that are read before they
     are written (linear scan up to the first call). Compare with the parameter list in the R4 mangled
     name, counting `this`, the hidden `short` argument of CW destructors, and a pair of registers for
     `long long`. If our function reads more registers than the signature allows, that is a
     contradiction (`ARGS-CONTRA`). If the counts are equal, the row says `args match`.
   * **Strings.** Bracket tags such as `[K3D]`, `[WORld]`, `[ACT]` or `[TOOdynpool]` are compared with the
     prefix of the class or function name. Class-name strings and identifiers in assert text are compared
     with the name as well (`strings match` / `string tag differs`).
   * **Vtables.** `vtables.py` found 797 vtables in our `.data` (shape `[rtti|0][0][fn...]`). The class of
     each vtable comes from its mapped destructor or from most of its entries. An entry whose proposed
     class agrees gets `vtable class agrees`.
   * **Static initializers.** Our `.ctors` table (131 entries) is compared with R4's `__sinit_\File_cpp`
     list. Both are in link order. A `__sinit_` name for a function that is not in `.ctors` is rejected,
     and so is any other name for a function that is in `.ctors`.
   * **Script-VM natives.** 1 907 of our functions have the shape `char* native(char* pc)`: they pop or
     push the VM stack and return `pc + 4`. R4 keeps only about 230 natives as separate functions, named
     `X__FPUl`. Any other R4 name proposed for one of our natives is rejected.
   * **Negative control.** Names from libraries that RS2 does not contain (Quazal, AiLive/`lm`, `fire`
     Flash player, NHTTP, VF, curl) are always rejected. None of them is left in the exact, near or
     inferred rows.
5. **Manual additions.** These were checked by hand:
   * The weak SCR VM helpers `SCR_Pop_i32`, `SCR_Push_CSTi32`, `SCR_Pop_vectorptr`, `SCR_Pop_vector`,
     `SCR_Pop_OBJ` and `SCR_Push_vector`. Their size and behaviour match the documented VM stack
     operations.
   * 16 static initializers, matched by `.ctors` order and size.
   * The edgeAnim block, which is in a different order. It was matched by size and call graph: for
     example, `edgeAnimBlendPose` calls the four Blend* functions, and `edgeAnimProcessCommandList` holds
     the string "edgeAnim: unexpected animation tag".

### Grades

| Grade | Rule |
|---|---|
| exact | Equal size, and the pair is a seed or at least 3 of its 4 neighbours (±2) also match with equal size. Not tiny (> 8 bytes). No argument contradiction. Also used for the manual entries that have equal size and structural proof. |
| near | Equal size with 1-2 equal neighbours. Or size within 10% inside a run. Or equal size with no equal neighbours but supported by `args match` or `strings match`. An exact-shaped pair with an argument contradiction is moved down to near. |
| inferred | Size within 25%, or a larger difference, between matched neighbours, inside a fully aligned run. Also: equal-size tiny functions (<= 8 bytes, whose order inside runs of identical stubs cannot be proven), and position-only pairs supported by a string or by the vtable class. |
| rejected | Kept for reference only; **do not apply**. Position-only pairs (H bucket, about 40% precision), argument contradictions, natives, R4-only libraries, static-initializer mismatches. |

### Measured precision

Leave-names-out run: the alignment is built without name seeds, and each proposal is then checked
against names we already have. Those are our config names and `build/tmp/sdk/renames.txt`.

| Grade | Engine range (mostly `_C` script API) | SDK/runtime range (same pipeline) |
|---|---|---|
| exact | 293 / 296 = **99.0%** | 2 436 / 2 445 = **99.6%** |
| near | 5 / 5 | 114 / 115 = **99.1%** |
| inferred | 9 / 12 (75%, tiny 4-byte `_C` stubs) | 302 / 322 = **93.8%** |
| rejected | 218 / 267 (82%) | 11 / 17 (65%) |

The engine sample is small and biased toward script-API stubs, so the SDK column is the better estimate
for near and inferred. Three independent checks on engine proposals:
* Argument check: 1 683 of the 4 090 exact engine rows have `args match`. 9 rows that had exact shape
  contradicted their signature and were moved down to near (`ARGS-CONTRA`). 174 weaker candidates were
  rejected for this reason.
* Strings: on exact rows, 73 agree and 6 have a different tag. All 6 can be explained by inlined calls,
  for example the `[TOOdynpool]` free inlined in destructors, or `[ConFiG]` used in `CFG_Load`.
* Vtables: an entry whose class appears only once in a vtable is suspect (it may also be a legitimate
  inherited method). Rate: exact 17/1 432 (1.2%), near 11/330, inferred 83/3 113.
* Data names: 45 of 46 already-named data objects get the same name back from the data alignment.

## 2. Coverage

The engine range 0x800065A0-0x802A57E4 has 12 242 functions. **11 315** of them are unnamed: not
`_C`/SCR2CPP, not in the SDK renames, and not in libjpeg.

| Grade | Engine functions | Share of the 11 315 |
|---|---|---|
| exact | **4 060** | 35.9% |
| near | **1 201** | 10.6% |
| inferred | **1 290** | 11.4% |
| **named in total** | **6 551** | **57.9%** |
| rejected (candidate kept, do not apply) | 1 074 | 9.5% |
| no candidate | 3 690 | 32.6% |

About 1 398 of the unnamed functions are script-VM natives in the API files. R4 does not have most of
them as functions. Without them, coverage is 6 551 / 9 917 = **66%**.

Totals in `renames.txt`, including the non-engine ranges: exact 4 360, near 1 235, inferred 1 348,
rejected 1 083. In total 510 distinct classes and 6 943 names were accepted; 6 626 of them are mangled
C++ names that include their parameter types.

Per subsystem, using our engine-map regions and only unnamed functions:

| Subsystem (engine map region) | unnamed fns | exact | near | inferred | rejected | no candidate | named % |
|---|---|---|---|---|---|---|---|
| script API files (non-native part ~1 640 is 50% named) | 3037 | 390 | 228 | 213 | 391 | 1815 | 27% |
| render (K3D scene, materials, Wii back-end, AFX) | 2500 | 1158 | 234 | 330 | 109 | 669 | 69% |
| math-heavy blocks (COB, GOM, PAR, SLib parts) | 1664 | 694 | 249 | 233 | 92 | 396 | 71% |
| audio (SLib) | 534 | 182 | 55 | 104 | 144 | 49 | 64% |
| SCR (VM, keyword handlers) | 419 | 251 | 44 | 52 | 30 | 42 | 83% |
| EVE | 394 | 152 | 86 | 45 | 48 | 63 | 72% |
| IO | 335 | 139 | 44 | 47 | 45 | 60 | 69% |
| MTH | 281 | 168 | 39 | 44 | 12 | 18 | 89% |
| ViD | 275 | 153 | 37 | 27 | 10 | 48 | 79% |
| ? (core containers / Wml, 0x80007488) | 215 | 149 | 4 | 33 | 24 | 5 | 87% |
| TOO | 189 | 86 | 7 | 22 | 2 | 72 | 61% |
| SAV | 184 | 64 | 11 | 13 | 10 | 86 | 48% |
| BVO | 161 | 56 | 34 | 14 | 13 | 44 | 65% |
| GRID (RS2-only) | 135 | 0 | 0 | 3 | 59 | 73 | 2% |
| PAR | 126 | 59 | 16 | 15 | 20 | 16 | 71% |
| CAM | 113 | 69 | 15 | 13 | 5 | 11 | 86% |
| LOO | 108 | 10 | 4 | 4 | 14 | 76 | 17% |
| WOR | 106 | 49 | 32 | 11 | 5 | 9 | 87% |
| file / NAND | 104 | 28 | 19 | 9 | 10 | 38 | 54% |
| K3D core | 98 | 32 | 7 | 17 | 17 | 25 | 57% |
| time / DVD | 89 | 40 | 10 | 26 | 2 | 11 | 85% |
| CFG | 88 | 70 | 9 | 7 | 0 | 2 | 98% |
| ACT | 66 | 41 | 3 | 8 | 0 | 14 | 79% |
| SUB | 48 | 8 | 14 | 0 | 6 | 20 | 46% |
| SND | 28 | 11 | 0 | 0 | 6 | 11 | 39% |
| main | 18 | 1 | 0 | 0 | 0 | 17 | 6% |

By name prefix (accepted engine names: total / exact / near / inferred, then the R4 engine-range count):
K3D 1625/1053/250/322 (R4 1901), SLib 793/439/132/222 (1278), SCR 349/260/46/43 (460), Wml 195/141/7/47 (195),
ViD 183/100/61/22 (226), MTH 181/135/37/9 (308), GOM 176/107/16/53 (177), EVE 166/68/65/33 (228),
AFX 146/97/11/38 (147), BV 144/110/8/26 (146), COB 138/82/49/7 (148), TOOvector 115 (245), OBJ 110 (205),
PAR 98 (125), TRG 93 (101), STD 83 (101), EFF 80 (85), BIG 70 (87), SNF 70 (74), MDF 66 (84), WGL 65 (73),
MEM 59 (65), ACT 59 (399, R4's animation was rewritten), DYN 53 (106), LOA 51 (62), TXT 48 (53), IO 42 (133),
LIG 41, NET 41, SnP 39, TOOhash 36, VIF 36, SNK 35, CFG 34 (all), VIS 34, ZDE 31, GRP 30, SNL 26, ...

### Static initializers (translation-unit names)

Our `.ctors` table gives real source-file names for 16 of the 23 sinit translation units:
`LyNmainWii.cpp` (0x8000744C), `WmlMath.cpp`, `WmlVector3.cpp`, `BIG_read_buffer.cpp`, `LOAding.cpp`,
`MEM_opt_init.cpp`, `ViD_init.cpp`, `ViD_mdf_reg.cpp`, `SCR_com.cpp`, `SCR_init.cpp`, `SCR_specflag.cpp`,
`TXT_dialog.cpp`, `SNF_init.cpp`, `SLib_wave_load.cpp`, `SLib_tools.cpp`, `K3D_material_template_instantiate.cpp`.
These have no R4 counterpart: 0x800212B4, 0x80022550, 0x8006A83C, 0x8016ED14 (GRID), 0x801CF20C, 0x801EC1FC and
0x8022C540.

### Other ranges

* **UBI-WiiSys 0x80385988-0x8038DCE4 (192 fns): partial.** The first 43 functions line up 1:1 with R4's
  `RVL_*` layer (R4 0x8039BC04-): `RVL_Tpl`, `RVL_Reset`, `RVL_Screen`, `RVL_Home` (HOME menu), `RVL_Messages`,
  `RVL_GameName`, `RVL_DvdError`. Result: 21 exact, 11 near, 9 inferred, 2 rejected. The other 149 functions
  (0x80387F30-) do not match. R4 continues with `RVL_SplashScreen`, `RVL_WaitScreen` and `RVL_IconManager`,
  while RS2 has different modules there (save / NAND / memory code). One weak lead: `RVL_DvdError::DvdErrorCheck`
  is 0x49C in R4 against our 0x80387F30 at 0x4BC.
* **MaGMa UI middleware 0x8038DCE4-0x8041E2D0 (4 505 fns): no alignment at all.** R4 contains no MaGMa. Its UI
  is a Flash Lite player (`fire::`, `FIR_*`, `CorePlayer`, `ScriptThread`, `RichEdit`, ...), and no seeds
  were found. Even the STL instantiations differ, because R4's use Quazal/AiLive allocators. MaGMa has to be
  named from its own strings (`[MaGMa]`, `MGM_*`) and from the `API:MGM` script layer.
* **edgeAnim 0x8041E2D0-0x8042216C (26 fns): 17 named** (12 exact, 3 near, 2 inferred, all manual). It is the
  same Sony Edge animation runtime as R4 (0x803618F8-), linked in a different order:
  `edgeAnimBlendJoints{Linear,Relative}`, `edgeAnimBlendUser{Linear,Relative}`, `_edgeAnimMirrorJoints`,
  `_edgeAnimDecompressRotation`, `_edgeAnimEvaluate` (ours 0xC64 against 0x8A8), `edgeAnimSpuInitialize`,
  `edgeAnimPoseStack{Push,GetPose}`, `_edgeAnimCopyQuadwords`, `edgeAnimBlendPose`, `edgeAnimProcessCommandList`,
  `_edgeAnimRecursiveProcessBlendTree`, `edgeAnimProcessBlendTree`, `SIMD::Quaternion::slerp`. 0x80421F14 is a
  static initializer (in `.ctors`) and is not `edgeAnimPpuInitialize`. The small helpers at
  0x8041E2D0-0x8041E424 and 0x8041FC80 (a sibling of `_edgeAnimGetBracketingKeyframes32`) are not in R4.
  Engine-side glue in R4 (`EDG::PlayAnim/PlayLeaf/PlayBranch`, `ACT_Node_*::generateEdgeTree`) shows how
  LyN drives it.
* **SDK range:** only functions that are not in `build/tmp/sdk/renames.txt` were proposed (286 accepted). The
  13 collisions/duplicates in the table are all MSL/SDK file-local statics (`parse_format`, `long2str`,
  `__InitParams` x5, `OnShutdown` x2). See section 4.

### Data names (`data_renames.txt`)

* **Vtables:** 258 proposals (148 exact, 82 near, 28 inferred). Each comes from the class of the vtable's
  mapped destructor or entries, where R4 has a `__vt__<class>` of that class. Exact means the same vtable
  size and at least 2 entries of that class. Examples: `__vt__20K3D_material_WiiGlow` 0x8045F410,
  `__vt__9GOM_morph` 0x804700B0, `__vt__30K3D_renderer_BasicTransparency` 0x8045ECD0.
* **Objects:** 443 proposals from aligning object sizes in `.bss`, `.sdata`, `.data` and `.rodata`.
  Examples: `ABGR_gau32_ExponantTable` / `ABGR_gau32_LinearTable` 0x804A16F8 / 0x804A1AF8, `CFG_apst_Target`,
  `MTH_gt_Matrix44Identity`, `ViD_go_Modifiers`, `gs_Ray`, `gs_MeshReaper`, `mat_AllGoms__3GOM` 0x804C16F8,
  `LIG_gt_LP`, plus many SDK globals.
* Our data sizes are inferred by dtk, so check object boundaries before applying. `@LOCAL@func@var` names
  are function-local statics.
* `.sbss` and `.sdata2` cannot be aligned this way: they are 4-byte objects, and the float constants are
  pooled.

## 3. What R4 tells us about the source tree and subsystems

* Source tree: `LyN/Contrib/Ambre/Sources/<MODULE>/<file>.cpp` (from R4 `splits.txt`:
  `LyN/Contrib/Ambre/Sources/ConFiG/ConFiG.cpp`). R4 file names (from `__sinit_\X_cpp`, `@unnamed@X_cpp@`,
  `Local$NNNNfile_cpp`) include `LyNmainWii.cpp`, `Engine.cpp`, `EngineConfig.cpp`, `ErrorHandler.cpp`,
  `ACT_init.cpp`, `BIG_read_buffer.cpp`, `EVE_script.cpp`, `GRD_ShaderList_Struct.cpp`, `IO_joystick_WII.cpp`,
  `K3D_material_template_instantiate.cpp`, `K3D_texpro_bink.cpp`, `K3D_texpro_photo.cpp`, `LOAding.cpp`,
  `MDF_init.cpp`, `MEM_opt_init.cpp`, `MTH_matrix44_WII.cpp`, `OBJ_init.cpp`, `SAV_handle.cpp`, `SAV_slot.cpp`,
  `SCR_com.cpp`, `SCR_init.cpp`, `SCR_specflag.cpp`, `SLib_*.cpp`, `SNF_init.cpp`, `STD_io_WII.cpp`,
  `TXT_dialog.cpp`, `VIS_init.cpp`, `ViD_init.cpp`, `ViD_mdf_reg.cpp`, `WOR_load.cpp`, `WmlMath.cpp`,
  `WmlVector3.cpp`. Our own binary also has `K3D_init_WII.cpp` (assert text).
* The engine is C++. Module prefixes are 2-5 uppercase letters, and the case pattern is part of the name
  (`ViD`, `WORld`, `ConFiG`, `LOAding`, `ROPe`). Method names use Hungarian return-type prefixes: `b_` = bool,
  `u8_/u16_/u32_/i32_/f32_` = integers or floats of that width, `p_/pt_/po_/pu32_/psz_/pz_` = pointers,
  `spo_` = static factory returning an object pointer, `e_` = enum, `sz_` = string, `x_` = by-value or
  reference. Types are `XXX_tt_Name` (for example `MTH_tt_Vector3`, `SCR_tt_Trigger_`). Globals are
  `XXX_gt_` / `XXX_gau32_` / `gs_` / `ms_`.
* **Modifiers (MDF).** Most of the engine is "modifiers" attached to `OBJ`. Each one is a class named after
  its prefix (`DYN`, `CAM`, `GG`, `GZ`, `LG`, `LIG`, `LIP`, `LOO`, `MSSG`, `OCC`, `GBV`, `SP`, `DST`, `VP`,
  `WRG`, `WTR`, `TRG`, `EFF`, `AFX`, `SNK`, `SNL`, `SNF`, `SDP`, `PNP`, `RDP`, `LRP`, `NOX`, `CON`, `ZDE`,
  `NET`, `GRP`, `TBO`, `VIS`, `VIF`, `PAR`, `SKL`, `ACT`, `TXT`, `BVO`, `SCR`, ...). They share one virtual
  interface: `__ct`, `__dt`, `Load(OBJ*, ulong, void**)`, `p_Callback_Load<X>(LOA_tt_Ref*)`,
  `AfterLoading`, `AfterLoadingPass2`, `AfterReinitPass`, `Apply`, `ApplyAlways`, `ChangeControlApply`,
  `ChangeReference(OBJ*, OBJ*)`, `Reinit`, `Destroy`, `RegisterScript`, `po_Duplicate(OBJ*, ulong, MDF*)`,
  `po_GetNewInstance(OBJ*, MDF*)`, `spo_GetNew<X>Instance(OBJ*, MDF*)`, `u32_GetAbleFlags`,
  `UpdateRenderState`, `UpdateDisplayMatrix`, and the script "interface variables"
  `IFVGet{i,f,v}` / `IFVSet{i,f,v}(long, ...)`. The vtable data confirms this. For example, the `GG` vtable
  (0x8044AE08) has 47 inherited `MDF::` entries and 9 `GG::` overrides.

Prefixes and what they are. Meanings come from R4 method names and are partly guesses.

| Prefix | What it is |
|---|---|
| ViD | Engine core / world database: object lists, modifier registration, callbacks, ray-cast optimisation, render parameters, sectors (`ViD_LoadMaskDB`) |
| WOR / WOG / WOL | World: sector loading, object lists; world groups and lists |
| OBJ / MDF | Game object (hierarchy, matrices, control flags) / modifier base class |
| SCR, SCR2CPP | Script VM (`SCR_eval_KEYWORD_*` opcode handlers, triggers, tasks, data sets) and AI-to-C++ glue |
| K3D (+ K3D_S, K3D_*) | Renderer: scene, sectors and visibility, render lists, materials (`K3D_material_Wii*`), UV modifiers, geometry, LOD, textures, `texpro` (procedural, Bink, photo), lights, Wii back-end |
| WGL | Wii GX wrapper (TEV and material setup, viewports, texture coordinate generation) |
| GRD | Graphics driver state objects (blend, depth, sampler) |
| AFX / AFX_S | Post effects (glow, blur, remanence, old movie, radial blur, occlusion silhouette) |
| GOM | Geometry modifiers (morph, spring, FFD) |
| EFF / TRG | Effects (flare, line, lasso) / trails (skidmarks, rectangles, profiler ribbons, X-Men) |
| PAR | Particles (`PAR_subsystem`, marching cubes / metaballs) |
| COB / DYN / SnP / INT / BV | Collision objects and navigation zones / dynamics / sweep-and-prune broadphase / intersection tests / bounding volumes |
| NET | **Navigation network** (path nodes and boxes), not networking |
| ZDE / ZON | Detection zones / sound zones |
| ACT / ANI / SKL / LIP / EDG | Actions and animation (morph kits, blend trees) / animation / skeleton / lip-sync / Edge animation glue |
| CAM, CAMOrder_* | Camera modifier and camera orders (shake, rumble, orient) |
| EVE | Events and cinematic tracks (AFX, Action, Interp, Morphing events, signals, Bezier paths) |
| SLib | Ubisoft sound library (instances, inserts and DSP, aux reverb, codecs, routing, smx/smp, prefetch) |
| SNK / SNL / SNF / SDP / SUB | Sound modifiers / sound zones and effects / sound data prefetch / subtitles |
| TXT / TXG / STR / STR2 | Texts and dialogs (languages) / text groups / string rendering |
| BIG / LOA / CFG / MEM / TOO / STD / THR / BAS | Bigfile I/O / loader (refs, NAND preloading) / ConFiG / heaps / containers (`TOOvector`, `TOOhash`, `TOOdynpool`, `TOOkdtree`, `TOOarray`, `TOOsarray`, `TOObitfield`) / C library wrappers / threads / base (errors, `BAS_Swap`) |
| MTH / Wml | Math / Wild Magic geometry library (`Wml::Vector3<f>`, `Box3`, `Capsule3`, `Triangle3`, `Ray3`, `Math<f>`) |
| GDK / ABGR | Image decoding (JPEG / TGA) / colour tables |
| GRP, SP, DST, VP, MSSG, LOO, GG, GZ, LG, OCC, GBV, WRG, WTR, VEG, CON, ROPe, PNP, RDP, LRP, NOX, BVO | Groups, save list, design structs, viewpoints, messages, loops, (G)ravity/(G)Zone forces, LG models, occluders, graphic BV, wires, water, vegetation, constraints, ropes, paint, render-param modifiers, background (Bink) video |
| RVL_* | Ubisoft Wii system layer (WiiSys) |

**Only in R4** (never use these names): Quazal networking (6 616 functions: `Quazal::`, DDL, RMC, NAT,
`LOB_*` lobby, `ONL_*`, `REP`/`ReplicatedOBJ`, `NetZ*`, `NWK`, `TRK_tracking`, `News*`), AiLive LiveMove
(`AiLive::`, `lm::`, `LMK`, `LVMoveManager`), the Flash UI (`fire::`, `FIR_*`, `CorePlayer`, `ScriptThread`,
`RichEdit`, `PartitionReader`, ...), NHTTP / NWC24 / SO / VF file system / curl, plus `MDK` (MIDI songs),
`INL`, `FLD`, `SPH`, `MUE`, `SknModel` / `AnimPlayer` (R4's new animation path).
**Only in RS2:** MaGMa, GRID (`[GRI]`), most of LOO, and the RS2 WiiSys modules after `RVL_DvdError`.

## 4. Problems found

1. **Swapped same-size siblings.** If two adjacent functions have the same size and their order changed
   between the two builds, both get each other's names, even with grade exact. Seen in the SDK validation:
   `homebutton::RemoteSpk::SpeakerOff/SpeakerPlayCallback`, `OSAllocFromMEM1/MEM2ArenaLo`,
   `MIXRmtSetVolumes/GetFader`, `BinkNextFrame/DoFrame`. When you decompile, check the behaviour
   (callees, strings, register use) and not only the name.
2. **Tiny stubs.** Functions of 4-8 bytes in runs of identical stubs (for example
   `KPAD*MplsRevise*`, `AXGetAux*ReturnVolume`, `DBG_*_C`) cannot be ordered by size. They are always
   graded inferred at best. The xenoblade-derived SDK names for the KPAD Mpls stubs disagree with R4,
   and R4 is probably right.
3. **libjpeg.** R4 compiles libjpeg as C++ (mangled names such as
   `jpeg_make_c_derived_tbl__FP20jpeg_compress_struct...`). Three RS2 SDK names disagree with R4's order:
   `jpeg_stdio_dest`/`jpeg_stdio_src`, `master_selection`/`jinit_master_decompress`, and
   `build_ycc_rgb_table`/`jinit_merged_upsampler`. These pairs have equal sizes, so the masked byte
   comparison of the SDK pass cannot tell them apart. Check them by behaviour.
4. **Script API files.** RS2 keeps a separate native after every `_C` function. R4 keeps almost none of
   them (about 230 natives, named `X__FPUl` after the `X_C` function they wrap). Aligning sizes in these
   files gives wrong names, so the natives were rejected (199 rows) and so were `_C` names on unnamed
   API-file functions (63 rows). By R4's convention, the native for `Foo_C` would be called `Foo__FPUl`.
5. **R4 has Quazal code inside the engine range** (`NET`/`REP` interleaved). Short chains first matched
   it, and that is why the chain-significance filter and the R4-only-library filter exist.
6. **Function boundaries differ in a few places.** For example `_edgeAnimEvaluate` (ours 0xC64, R4 0x8A8)
   and the extra sibling at 0x8041FC80. Treat a near or inferred row with more than 10% size difference
   as "same function, changed between versions".
7. **Name collisions.** 13 accepted rows use a name that already exists or that is proposed twice. All
   are SDK/MSL file-local statics: `parse_format` x2, `long2str`, `longlong2str`, `double2hex`,
   `float2str`, `OnShutdown` x2, `__InitParams` x5. They need `scope:local` in symbols.txt. No engine name
   collides. R4 itself has 75 duplicate names (libjpeg statics, `process_restart`, ...).
8. **CW mangling does not mark static member functions.** `spo_` / `s_`-prefixed methods are usually
   static. Destructors take an extra `short` (delete flag) after `this`.
9. **Unusual characters in names.** Names may contain `<`, `>`, `,`, `\`, `@` and `$`. R4's own dtk file
   uses them, but test that our patched dtk accepts them before a bulk apply.

## 5. Recommendations

**How to apply names safely.** Other agents are working in `src/`, and about 900 different `fn_XXXXXXXX`
names are referenced from `src/`, mostly in `Ai2CppWiiFinal`. Renaming a function in symbols.txt breaks
every file that declares it as `extern "C" ... fn_XXXXXXXX(...)`.

1. **Phase 0 (now): hints only.** Attach the R4 name and the demangled signature (columns 3 and 9) to the
   work packets, and tell agents to declare the function with that C++ signature when they decompile it.
   No config change is needed.
2. **Phase 1: functions that are not referenced yet.** In one quiet commit by one owner, apply `exact`
   rows (then `near` rows) whose current name is still the `fn_` in column 2 and that are not referenced
   anywhere in `src/`, `include/` or the RSO splits. Use a small script that replaces only the name token
   of the `fn_X = .text:0xX; ...` line and keeps size, scope and the other flags. Skip rows marked
   `COLLISION` or `DUP`, or give them `scope:local`. Then rebuild and compare with objdiff.
3. **Phase 2: functions that are already referenced.** Rename together with the source change: replace
   the `extern "C" T fn_X(...)` declaration with the real C++ declaration (class method or free function
   with the mangled parameter types), so that CodeWarrior emits the R4 mangled name. Do this per module
   so that the changes stay reviewable.
4. **`inferred`:** apply only after someone has checked the function while decompiling it. Never apply
   `rejected` rows.
5. **Data:** apply vtable names graded exact. For objects, first check that our dtk object boundaries
   are right (the sizes must agree).

**Using the mangled names when decompiling:**
* Run `python build/tmp/r4names/demangle.py <name>`, or read column 9. Example:
  `AddVisibleSector__21K3D_VisibilityManagerFP10K3D_SectorP16BV_GraphicRegion` gives
  `K3D_VisibilityManager::AddVisibleSector(K3D_Sector*, BV_GraphicRegion*)`, which puts `this` in r3 and
  the two pointers in r4 and r5.
* CW codes: `v` void, `c` char, `s` short, `i` int, `l` long (32-bit), `x` long long, `f` float, `d` double,
  `b` bool, `w` wchar_t, `U`/`S` unsigned/signed, `C` const (a `C` before `F` marks a const method),
  `P` pointer, `R` reference, `A<n>_` array, `Q<n>` nested names, `F...` function. `_T` after the
  parameters of a template function is its return type. `e` means varargs.
* The parameter types tell you the struct types the engine uses (`MTH_tt_Vector3`, `MTH_tt_Matrix44`,
  `MTH_tt_TrMatrix`, `OBJ*`, `MDF*`, `LOA_tt_Ref*`, `BIG_S*`, `K3D_*`) and whether a value is `long` or
  `int`: CW mangles these differently, and the RS2 scripts use `long`. Use the same `long` / `int`
  choice, or the mangled names will not match.
* Return types are not in the name. Use the Hungarian prefix (`b_`, `u32_`, `f32_`, `po_`, ...) and the
  asm (r3 or f1 set before `blr`).
* All methods of a class are listed together in `renames.txt` (address order follows source order). Use
  them to rebuild the class layout and the vtable order (`data_renames.txt` gives the vtable addresses).
* If the evidence column says `ARGS-CONTRA` or `string tag differs`, or the sizes differ by more than 10%,
  treat the name as a hint and verify it.
