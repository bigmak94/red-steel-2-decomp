# Relinking Ai2CppWiiFinal.rso from source

Goal: prove the decompiled game scripts (`src/Ai2CppWiiFinal/*.cpp`) rebuild the original RSO
byte-for-byte, with every string, table, vtable and static owned by the source (needed for the
PC/VR port, where nothing can point into the original binary).

Status (2026-12-04, branch `relink`):

| | |
|---|---|
| RSO links entirely from our objects (`--non-matching`) | yes: 717 units, 0 link errors; `dtk rso make --allow-missing-exports` (62 original exports missing) |
| Units byte-identical incl. data + relocations (`tools/relink/compare.py`) | **154 / 717** |
| Same 154 units linked from source in the normal build | RSO sha1 `6797d5de...` = original (proof) |
| objdiff per unit (ignores placement/order) | code 100 %: 516 units (446 with strict reloc names); code+data 100 %: 240 |
| Functions matching (objdiff, strict) | 15 546 / 16 173 |
| Whole relinked module | differs: .text -0x5AEC, .ctors -0x114, .rodata -0x2630, .data +0x1988, .bss -0x2F0 |
| Unresolved in the full relink | 320 extern `lbl_1_*` labels, 1 007 names that exist nowhere (wrong class in mangled name) |

## Build

Prerequisites (git-ignored): `orig/`, `build/compilers/`, `build/tools/` (objdiff-cli) and the patched
`tools_bin/dtk.exe` (pass.rs `_ctors` fix + `tools/relink/dtk_allow_missing_exports.patch`):

```
cd tools_src/decomp-toolkit && git apply ../../tools/relink/dtk_allow_missing_exports.patch
cargo build --release -j 4 && cp target/release/dtk.exe ../../tools_bin/dtk.exe
```

Matching build (what CI should run): extracted asm objects for every unit, source objects for the
units listed in `config/RD2E41/Ai2CppWiiFinal/matching_units.txt`. Must hash to `build.sha1`.

```
python configure.py --dtk tools_bin/dtk.exe && ninja -j 4
cp build/RD2E41/Ai2CppWiiFinal/Ai2CppWiiFinal.plf build/relink/orig.plf   # reference for compare.py
```

Full relink from source + comparison:

```
python configure.py --dtk tools_bin/dtk.exe --non-matching --map && ninja -j 4
python tools/relink/compare.py [--matching-out config/RD2E41/Ai2CppWiiFinal/matching_units.txt]
python tools/relink/worklist.py          # -> docs/RELINK_WORKLIST.md, build/relink/categories.json
python tools/relink/unitdiff.py P0083_RS2_MultiTrigger.cpp   # side-by-side layout of one unit
```

Adding/removing source files (re-generate the splits):

```
python tools/relink/compile_all.py       # every file -> build/relink/obj (what each file defines)
python tools/relink/gen_splits.py --write --asmdir <asm of a split of the ORIGINAL module>
```

`gen_splits.py` needs the original asm (any consistent split: the `auto_*.s` of a split without TU
splits, or `build/RD2E41/Ai2CppWiiFinal/asm/` of the current matching build).

## What was set up

* `config/RD2E41/Ai2CppWiiFinal/splits.txt`: one split per source file (717; 10 nested and 6
  code-less files have none), `.text` from what each object defines (strong symbols anchor a file,
  leading weak functions are pulled in), `.ctors/.rodata/.data/.bss` from which unit's code first
  references each original object. The matching build with these splits is still byte-identical.
* `configure.py`: library `Ai2CppWiiFinal` (Wii/1.1, `cflags_rso`, no sjiswrap: literals hold raw
  Latin-1 bytes such as `0xB0`). Units are `Equivalent`; units in `matching_units.txt` are `Matching`.
* `tools/project.py`: `--allow-missing-exports` for non-matching RSO builds.
* `tools/fmatch.py`, `tools/classgen.py`: read the per-unit asm/obj (`asm/Ai2CppWiiFinal/*.s`) that
  dtk now writes, ignoring stale `auto_*.s`. `fmatch check` works unchanged.

### New compiler flags (layout only; verified: no function's code changes in any of the 733 files)

| flag | why |
|---|---|
| `-func_align 4` | original functions are packed at 4 bytes (default 16) |
| `-pragma "merge_float_consts on"` | float/double literals become weak `@F_xxxxxxxx` / `@D_...` symbols merged by the linker; this is why the original `.rodata` holds each value once and why the symbols are named `@F_...` |
| `-pragma "readonly_strings on"` | literals in `.rodata` as separate objects (`-str readonly` would pool them and change code) |

`tools/fmatch_flags.json` is unchanged (per-function code is identical either way).

## The original translation units

The original module has about **1 254** TUs, not 717 files or 550 classes. SCR2CPP wrote one .cpp per
script *function group* plus one per class core (`tools/relink/infer_tus.py`, table in
`docs/RELINK_TUS.md`). A TU ends

* after a group's `<Group>_StaticInit` + `<Group>_Init` pair (unless the unit's static initializer
  follows, which then ends it),
* after a static initializer `fn_1_XXXX` (166 of them, `.ctors` order = text order),
* where the code switches to another script class (ctor/dtor/StaticInit/Init/Cast_* = class core).

Evidence: with these boundaries no TU-local object (string literal, file static, jump table) is used
by two TUs (file splits: 90 are), and of 2 442 calls to tiny functions defined earlier only 1 stays
inside a TU (file splits: 998). Our compiler inlines such calls, the original did not: e.g.
`RS2_TutorialManager_libs::StaticInit` calls the empty `..._Tutorials_StaticInit` defined before it
because they were different files. This is also why agents had to define callees after callers.
Only 248 of our files are exactly one original TU; 206 hold several whole TUs, 263 cut through one.

## Problem categories (current counts, from `build/relink/categories.json`)

Units = non-identical units with the problem. Fix patterns that were proven on real files are marked.

| | Category | Units | Items | Fix |
|---|---|---|---|---|
| S1 | file holds several original TUs | 354 | 1024 TUs | split into one file per TU (`docs/RELINK_TUS.md`) |
| S4 | file boundary cuts an original TU | 239 | 296 | re-cut with the neighbour files (same table) |
| S2 | file is nested inside another unit (struct helpers) | 10 | | make the function inline (weak) in the enclosing unit's class, delete the file |
| S3 | file defines no linked code | 6 | | delete / merge |
| T1 | helper functions not in the original (`*ForEmit`, `force_emit`, ...) | 27 | 61 | delete (proven: `Geea_DBG_StaticMine.cpp`) |
| T2 | weak function emitted in the wrong unit | 13 | 30 | define it inline only where the original first emits it |
| T3/T5 | virtual-base thunks emitted elsewhere / missing | 18/22 | 143/173 | class layout or override set wrong (classgen) |
| T4 | missing static initializer | 55 | | the unit's `object` statics must be defined in it |
| T6 | functions not decompiled | 10 | 15 | |
| T7a | `Cast_*_LIB` order | 103 | | `tools/relink/fix_cast_order.py FILE` (proven: `P0004_RS2_SlowMotionBullet.cpp`; on all files: +62 identical units) |
| T7c | `SCR2CPP_BaseModel::Cast_*` emission order | 1 | | open problem (below) |
| T7b | other definition order | 362 | | original address order (`unitdiff.py`); only safe together with S1/S4, see inlining above |
| T8 | non-matching function code | 201 | 345 | normal fixer work |
| R2 | data owned by another unit | 54 | 203 | consequence of S1/S4 (statics of a split TU) |
| R3 | string/float/static order inside the unit | 123 | 1308 | mostly follows T7b; statics: declaration order = `.bss` order (proven: `P0083`) |
| R4 | reference to a symbol that exists nowhere | 71 | 1160 | methods declared in the wrong class (mostly vtable slots naming `X` instead of `X_libs`) |
| D1 | extern label instead of owned data | 128 | 358 | `static` definition / string literal in the owning unit (proven: `P0050`, `P0083`) |
| D2 | vtable lacks the virtual-dtor slot | 2 | | declare the dtor `virtual` (proven: `Geea_DBG_StaticMine_libs.h`) |
| D3/D4 | vtable slot names another function / slot count | 7/3 | 631 | class declarations (classgen) |
| D5 | vtable points at reordered functions | 342 | | follows T7a/T7b |
| D6 | section size differs (.bss 178, .rodata 106, .data 83, .ctors 56) | | | follows D1/S*/T4 |
| D7 | data bytes differ | 20 | | string text / tables |

Tool-level/systematic fixes already done: splits, flags, link order, `_ctors$99` (Wii linker, patched
dtk), Latin-1 sources, missing-export tolerance, per-unit asm in fmatch/classgen, duplicate
definitions (`P0025_RS2_EnemyPuppet.cpp` defined 10 base-class dtors; `P0035_RS2_Enemy_libs.cpp`
emitted the `RS2_Enemy_libs` vtable because its partial class made another method the key function).

## Open problems

* `SCR2CPP_BaseModel::Cast_*` weak copies: the original emits them Quest-first (reverse vtable
  order), every Wii compiler emits them in declaration (= vtable) order. Only affects the first unit
  (`Geea_DBG_StaticMine_libs.cpp`), because weak copies are deduplicated.
* Inlining across original TUs: our files mix several original TUs, so calls the original made
  across TUs get inlined if the callee is defined first. Re-cutting files per TU (S1/S4) is the fix;
  `-inline off` / `-inline noauto` / `-ipa` variants do not reproduce it.
* `-inline deferred` emits functions in reverse source order (not used; noted in case other weak
  emission orders show up).

## Plan to a byte-identical RSO with source-owned data

1. **Re-cut the files to the original TUs** (S1/S4/S2/S3): one file per row of `docs/RELINK_TUS.md`,
   each with its own class declarations (classgen output) and its functions in address order.
   Mechanical; do it class by class while no other agent edits those files, then
   `compile_all.py` + `gen_splits.py --write` (1 split per TU) and `compare.py`.
   This removes most T7b/R2/R3/D5/D6 and the cross-TU inlining that blocks matching.
2. **Run `fix_cast_order.py`** on all files (T7a), regenerate.
3. **Own the data** (D1, T4): replace every `extern ... lbl_1_*` with a `static` definition (bss),
   a string literal (rodata) or the real table, in the unit that owns it (`compare.py` names the
   unit). Statics are laid out in declaration order.
4. **Fix symbol names** (R4, D3/D4, T3/T5): declare methods in the class that owns them; the
   relocation diff in `compare.json` gives the original name for each wrong one.
5. Remove helpers (T1) and fix the remaining non-matching functions (T8, T6).
6. After each batch: `compare.py --matching-out ...` then the matching build must still hash to
   the original; units that pass become `Matching` automatically. When all 1 254 units are
   identical the `--non-matching` RSO equals the original and `--allow-missing-exports` can go.
