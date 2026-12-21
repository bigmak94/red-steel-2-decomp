# Native build: inventory of 32-bit and PowerPC assumptions

Deliverable of issue #16 (roadmap stage 5). The sources are written to compile with CodeWarrior for a 32-bit
big-endian PowerPC and to give the original machine code. This document lists every construct found in
`src/` and `include/` that breaks, or changes meaning, on x86-64 or ARM64 with clang, gcc or MSVC: what it is,
how to find it, how often it occurs, real examples and the replacement.

All counts come from `tools/port_scan.py`, run on 2026-12-19 on the tree after commit `7caf992`, without the
third-party reference trees `src/sdk` and `include/sdk`. Re-run it to refresh them:

```
python tools/port_scan.py                  # summary table
python tools/port_scan.py --md             # the table below
python tools/port_scan.py --list ID        # every hit of one pattern as path:line: text
python tools/port_scan.py --list ID --sample 30
python tools/port_scan.py --distinct ID    # the different matched texts with counts (symbols, mnemonics)
python tools/port_scan.py --pragmas        # every #pragma that occurs, classified
python tools/port_scan.py --patterns       # description, replacement and regex of every pattern
python tools/port_scan.py --json [--hits]  # machine-readable
python tools/port_scan.py --sdk            # include src/sdk and include/sdk
```

A hit is one source line. Code patterns ignore comments and the contents of string literals; the two marker
patterns look only at comments. The tool is a grep: it does not preprocess, does not know types, and sees a
statement that spans several lines one line at a time. Each section says where that matters.

## Summary

| Pattern id | What | Hits | Files | Scripts | Engine | Magma | Include | Other |
|---|---|--:|--:|--:|--:|--:|--:|--:|
| `port-note` | port markers in comments | 20 | 14 | 1 | 15 | 0 | 0 | 4 |
| `workaround-note` | comments naming a matching workaround | 113 | 90 | 41 | 49 | 21 | 2 | 0 |
| `asm-func` | functions written in assembly | 10 | 5 | 0 | 10 | 0 | 0 | 0 |
| `asm-block` | `asm { }` blocks | 612 | 197 | 0 | 595 | 16 | 1 | 0 |
| `ps-insn` | paired-single instruction lines | 3,805 | 180 | 0 | 3,766 | 38 | 1 | 0 |
| `vec-copy-macro` | `MTH_M_VecCopy` uses | 440 | 121 | 0 | 439 | 0 | 1 | 0 |
| `register-var` | `register` variables | 1,625 | 196 | 0 | 1,591 | 33 | 1 | 0 |
| `gqr-spr` | GQR / special register access | 34 | 7 | 0 | 24 | 10 | 0 | 0 |
| `hw-address` | literal hardware addresses | 164 | 22 | 0 | 140 | 24 | 0 | 0 |
| `cw-fp-intrinsic` | `__fsel`, `__fres`, `__fabs` ... | 226 | 90 | 0 | 214 | 12 | 0 | 0 |
| `cw-int-intrinsic` | `__cntlzw`, `__rlwimi`, `__dcbz` ... | 8 | 3 | 0 | 8 | 0 | 0 | 0 |
| `cw-byte-reverse` | `__lwbrx`, `__lhbrx`, `__stwbrx` | 27 | 9 | 0 | 27 | 0 | 0 | 0 |
| `cw-runtime` | CodeWarrior runtime helpers by name | 778 | 146 | 0 | 148 | 630 | 0 | 0 |
| `mangled-name` | mangled symbols as identifiers | 3,994 | 260 | 28 | 3,887 | 79 | 0 | 0 |
| `cw-attribute` | `__attribute__` / `__declspec` | 121 | 71 | 77 | 41 | 3 | 0 | 0 |
| `operator-new-ul` | `operator new(unsigned long)` | 53 | 38 | 1 | 47 | 5 | 0 | 0 |
| `pragma-codegen` | code generation pragmas | 846 | 283 | 577 | 119 | 150 | 0 | 0 |
| `pragma-scope` | `#pragma push` / `pop` | 386 | 157 | 350 | 32 | 2 | 2 | 0 |
| `pragma-layout` | layout pragmas (`pack`) | 6 | 3 | 0 | 6 | 0 | 0 | 0 |
| `pragma-diag` | warning / language pragmas | 183 | 133 | 177 | 5 | 0 | 1 | 0 |
| `pragma-unknown` | unclassified pragmas | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| `volatile` | `volatile` loads | 397 | 134 | 96 | 228 | 73 | 0 | 0 |
| `filler-virtual` | placeholder virtual declarations | 11,372 | 509 | 4,548 | 3,581 | 3,243 | 0 | 0 |
| `filler-virtual-macro` | filler-virtual macros | 45 | 16 | 40 | 4 | 1 | 0 | 0 |
| `dummy-vtable-class` | vtable-view classes | 764 | 474 | 83 | 370 | 311 | 0 | 0 |
| `fnptr-cast` | casts to function-pointer types | 1,264 | 162 | 9 | 1,112 | 143 | 0 | 0 |
| `pod-by-pointer` | by-value struct passed as POD pointer | 56 | 10 | 56 | 0 | 0 | 0 | 0 |
| `missing-return` | non-void function, empty body | 1,074 | 256 | 1,069 | 0 | 0 | 5 | 0 |
| `static-alias-macro` | macros re-typing a static | 222 | 122 | 222 | 0 | 0 | 0 | 0 |
| `orig-label` | `lbl_` data labels | 32,430 | 1,126 | 3,375 | 17,175 | 11,880 | 0 | 0 |
| `orig-fn` | `fn_` address-named functions | 62,432 | 865 | 0 | 47,306 | 15,126 | 0 | 0 |
| `ptr-to-int` | pointer cast to `long` / `int` | 439 | 156 | 361 | 63 | 15 | 0 | 0 |
| `int-to-ptr` | integer cast to pointer | 156 | 67 | 127 | 25 | 4 | 0 | 0 |
| `handle-as-long` | `m_handle` read or written as `long` | 481 | 245 | 481 | 0 | 0 | 0 | 0 |
| `raw-offset` | field access by byte offset | 63,720 | 1,133 | 42,854 | 17,494 | 3,372 | 0 | 0 |
| `raw-offset-ptr` | pointer field at a hard offset | 15,227 | 842 | 8,806 | 5,642 | 779 | 0 | 0 |
| `offset-macro` | offset accessor macro definitions | 1,448 | 536 | 935 | 434 | 79 | 0 | 0 |
| `script-var-block` | script variable block access by offset | 37,091 | 479 | 37,091 | 0 | 0 | 0 | 0 |
| `this-offset` | `this` + byte offset | 2,441 | 153 | 1,427 | 1,010 | 4 | 0 | 0 |
| `pad-member` | `char pad[...]` filler members | 2,917 | 938 | 986 | 1,681 | 249 | 1 | 0 |
| `stride-4` | literal 4-byte strides | 1,371 | 266 | 1,165 | 168 | 38 | 0 | 0 |
| `literal-size-copy` | literal-size block copies | 2,803 | 289 | 0 | 2,762 | 41 | 0 | 0 |
| `alloc-literal` | allocations with a literal size | 730 | 238 | 0 | 723 | 7 | 0 | 0 |
| `loader-io` | file-data readers and load callbacks | 3,850 | 182 | 0 | 3,830 | 20 | 0 | 0 |
| `loader-ref` | loader key -> pointer references | 1,817 | 400 | 878 | 928 | 11 | 0 | 0 |
| `vm-cell` | script VM stack and bytecode cells | 7,910 | 200 | 0 | 7,906 | 4 | 0 | 0 |
| `long-type` | `long` as the 32-bit type | 158,541 | 1,563 | 107,850 | 40,991 | 9,641 | 59 | 0 |
| `long-deref` | memory viewed as `long` | 17,107 | 1,038 | 12,133 | 4,001 | 973 | 0 | 0 |
| `wchar` | `wchar_t` and `L""` literals | 210 | 19 | 180 | 28 | 2 | 0 | 0 |
| `float-pun` | float/int pointer punning | 43 | 18 | 2 | 29 | 12 | 0 | 0 |
| `bitfield` | bit-field members | 209 | 73 | 0 | 107 | 102 | 0 | 0 |
| `union` | unions | 56 | 44 | 0 | 31 | 25 | 0 | 0 |
| `narrow-view` | wide object through a narrow pointer | 50 | 23 | 0 | 23 | 27 | 0 | 0 |

1,620 files scanned, without `src/sdk` and `include/sdk`. Hits are matching lines; Other is `docs/FOLLOWUPS.txt`.

Areas: Scripts = `src/Ai2CppWiiFinal` (734 files), Engine = `src/LyN` (618), Magma = `src/Magma` (263),
Include = `include/LyN` and `include/ai2cpp` (5).

### Reading the numbers

- The large numbers are not independent. `raw-offset`, `raw-offset-ptr`, `script-var-block`, `long-deref`
  and `stride-4` count the same lines from different sides: a line such as
  `*(long*)((char*)m_vars + i * 4 + 0x14)` is in all five.
- Four things carry most of the work: structures that are known only as byte offsets (`raw-offset`, 63,720
  lines), `long` as the 32-bit type (`long-type`, 158,541 lines), classes known only as vtable views
  (`filler-virtual`, 11,372 lines) and symbols still named by address (`orig-label`, `orig-fn`). The first
  two can be converted mechanically once the target types exist. The last two shrink as roadmap stage 3
  proceeds.
- The PowerPC-only code is small and local: 10 assembly functions, 612 asm blocks (most are vector copies),
  226 lines with float intrinsics, 8 with integer intrinsics.
- The script module has no assembly and no intrinsics. Its problems are the variable blocks, object handles
  stored in 4-byte cells, and the matching constructs.

### Data model of the three targets

| | Wii (CodeWarrior) | Linux, macOS, Android 64-bit | Windows 64-bit |
|---|---|---|---|
| `int` | 4 | 4 | 4 |
| `long` | 4 | 8 | 4 |
| pointer, `size_t` | 4 | 8 | 8 |
| `wchar_t` | 2 | 4 | 2 |
| plain `char` | signed | signed on x86-64, unsigned on ARM64 Linux and Android | signed |
| byte order | big | little | little |
| bit-fields | from the most significant bit | from the least significant bit | from the least significant bit |

Windows keeps `long` and `wchar_t` at their Wii sizes. A first native build on Windows therefore hides every
`long-type`, `long-deref` and `wchar` problem. They appear when the same code is built for Linux or for a
standalone headset (ARM64 Android). Fix them by type, not by testing on one platform.

## 1. Markers left in the source

### `port-note`

Comments written for the port. The literal marker `PORT NOTE` that the roadmap and `VR_PORT_PLAN.md` mention
exists only in `docs/FOLLOWUPS.txt` (lines 342 and 356). In `src/` and `include/` it has **no** hit; the
source comments use other words, which the pattern also accepts: "NOTE for the port", "VR port", "native
port", "PC port", "open for the port", "port must / should", "portable".

- Count: 20 lines (16 in source, 4 in `docs/FOLLOWUPS.txt`).
- Examples: `src/Ai2CppWiiFinal/P0367_GEEA_Mover_libs.cpp:36` (statics D84/D88 are written through the D80
  block and must be one object), `src/LyN/render/render_80228218.cpp:484` (replace a paired-single sin/cos
  block by `sinf`/`cosf`), `src/LyN/MTH/MTH_800ED5C4.cpp:102` (gives the portable form of an `__fsel`).
- Use: read all of them. Nine are "VR port" notes about the renderer and belong to stage 6, not to this list.
- Recommendation: from now on write `PORT NOTE:` in the source comment itself, so that one grep finds all.

### `workaround-note`

Comments that call a construct a workaround, a dummy class / vtable / view, a filler, or mention a by-value
argument. These are the de facto markers of matching-only code.

- Count: 113 lines in 90 files.
- Examples: `src/Ai2CppWiiFinal/P0117_RS2_SliceVolumeFake_libs.cpp:437` ("Matches with a workaround ...
  emulated with a POD word copy"), `src/Ai2CppWiiFinal/P0213_RS2_Pawn_Player.cpp:1150` ("Dummy view of the
  enemy's vtable: slot 329"), `src/LyN/render/render_8020B628.cpp:4` (virtual calls through dummy classes,
  slot offset = 8 + 4 * index).
- False positives: "by value" also matches ordinary prose (`src/LyN/math/math_801C31DC.cpp:537`). About a
  quarter of the hits are `NONMATCHING` remarks about a by-value copy, which are useful all the same: they
  name places where the calling convention of a struct argument was studied.

## 2. PowerPC code

### `asm-func`

Whole functions in PowerPC assembly (`asm void f(...) { nofralloc ... }`). They do not compile anywhere else.

- Count: 10 functions in 5 files, all engine math.
- Examples: `src/LyN/MTH/MTH_80037498.cpp:101` (`MTH_Matrix44Transp33`), `src/LyN/MTH/MTH_80037498.cpp:125`
  (`MTH_Matrix44RealMul`), `src/LyN/SAV/SAV_8001B800.cpp:140` (`BV_Sphere::ToOOBox`; the comment above it
  gives the C form).
- Replace with: C. `MTH_80037498.cpp:3-7` states that the comments of each routine give the exact math. Three
  of the ten are polynomial sin / cos / atan style functions (`fn_80037CE0`, `fn_8003834C`, `fn_80038438`):
  use the polynomial if results must stay close to the original, `sinf`/`cosf` otherwise.

### `asm-block`, `ps-insn`, `vec-copy-macro`, `register-var`

`asm { ... }` blocks inside C++ functions hold the paired-single (Gekko SIMD: two floats per FP register)
code that the original wrote by hand. `register` variables bind C values to the block's operands.

- Count: 612 asm blocks in 197 files; 3,805 lines with paired-single mnemonics (26 different ones; `psq_l`
  1,738 and `psq_st` 1,309 uses lead, then `ps_mul`, `ps_muls0`, `ps_merge00`, `ps_sub`, `ps_add`,
  `ps_madds0`); 1,625 `register` declarations. `asm-block` sees the vector copy macro once, at its
  definition; its 439 uses in the engine are `vec-copy-macro`.
- Examples: `include/LyN/lyn.h:18` (`MTH_M_VecCopy`: two `psq_l` / `psq_st` pairs copy 12 bytes),
  `src/LyN/ACT/ACT_8008FBE8.cpp:112-116` (two `register` variables, then `ps_merge00` and `psq_st` to zero a
  vector), `src/LyN/MTH/MTH_80037498.cpp:103-107` (matrix transpose with `psq_l` and `ps_merge00`).
- Replace with: scalar C first. A vector copy is `*dst = *src;` (make `MTH_M_VecCopy` an inline function in
  `lyn.h` and the 439 uses need no edit). `ps_madd`, `ps_sum0` and friends become plain float expressions on
  two lanes. SSE / NEON versions can come later behind one math header; nothing in the game needs them to
  be correct.
- Watch: a `psq_l` / `psq_st` with a non-zero GQR index (last operand) converts quantised integers; see
  `gqr-spr`.
- False positives: `register-var` also counts the few `register` used only to steer register allocation.
  Both kinds are deleted, so the count is still the work list.

### `gqr-spr`

Writes to the Gekko quantisation registers (`mtspr GQR2..GQR6`) and other special registers.

- Count: 34 lines in 7 files.
- Examples: `src/LyN/main/main_800068C0.cpp:304-306` (`main` sets GQR2 with scale 4 for load and store),
  `src/LyN/MTH/MTH_8003578C.cpp:167`, `src/Magma/wii/WII_80387D94.cpp:146`.
- Replace with: nothing. The values document the fixed-point formats: a quantised load through GQR n is
  `(float)integer / (1 << scale)`. Write that conversion where a `psq_l ..., n` with n >= 2 is replaced.

### `hw-address`

Literal Wii addresses.

- Count: 164 lines in 22 files. 143 are writes to the GX FIFO at `0xCC008000`; the other 21 read the bus
  clock at `0x800000F8` or use a fixed save region at `0x80D00000`.
- Examples: `src/LyN/render/render_8021CE6C.cpp:856` (`*(volatile short*)0xCC008000 = -1;`),
  `src/LyN/render/render_80273754.cpp:398` (`volatile WGPipe_ GXWGFifo_ : 0xCC008000;`, CodeWarrior's
  syntax for a variable at a fixed address), `src/LyN/TIME/time_800065A0.cpp:85` (bus clock),
  `src/Magma/wii/WII_80385D5C.cpp:92` (save region).
- Replace with: platform-layer calls (roadmap stage 4). FIFO writes are the inline forms of `GXPosition*`,
  `GXColor*`, `GXTexCoord*`: one `GX_WRITE_F32(x)` style inline that appends to the vertex stream of the GX
  replacement. The bus clock becomes `OS_TIMER_CLOCK` of the host timer. The save region goes away with the
  Wii system layer.

## 3. CodeWarrior intrinsics, runtime and extensions

### `cw-fp-intrinsic`

- Count: 226 lines in 90 files. Uses: `__fsel` 174, `__fabs` 35, `__fabsf` 12, `__fres` 11, `__abs` 3.
  `__frsqrte`, `__fnabs` and the `__fmadd` family are in the regex and have no hit today.
- Examples: `src/LyN/DYN/DYN_8009F660.cpp:1668` (`#define DYN_M_Min(a, b) ((float)__fsel((b) - (a), (a),
  (b)))`), `src/LyN/math/math_80247C4C.cpp:1157` (clamp to 1), `src/LyN/_/__8000FA54.cpp:97`
  (`__fabs` in `Wml::Math<float>::FAbs`).
- Replace with, in one header:

| Intrinsic | Native form | Note |
|---|---|---|
| `__fsel(a, b, c)` | `(a) >= 0.0 ? (b) : (c)` | `fsel` picks `c` when `a` is NaN; the ternary does the same |
| `__fabs(x)`, `__fabsf(x)` | `fabs(x)`, `fabsf(x)` | |
| `__abs(x)` | `abs(x)` | |
| `__fres(x)` | `1.0f / (x)` | the PowerPC instruction is an estimate, the division is exact |
| `__frsqrte(x)` | `1.0 / sqrt(x)` | same remark; no use in the tree today |

  The min / max macros built on `__fsel` (`MTH_M_f32_Max` is defined again in several files, for example
  `src/LyN/SAV/SAV_8001B800.cpp:49` and `src/LyN/render/render_8021267C.cpp:28`) should become one inline
  function.

### `cw-int-intrinsic`

- Count: 8 lines in 3 files: `__dcbz` 4, `__cntlzw` 2, `__rlwimi` 1, `__rlwnm` 1.
- Examples: `src/LyN/SCR/SCR_80041390.cpp:253` (`__cntlzw` finds the first non-empty heap bin),
  `src/LyN/TIME/time_8003EF90.cpp:483` (`__dcbz` zeroes a cache line inside a block copy),
  `src/LyN/render/render_80295754.cpp:353` (`__rlwimi` inserts a mode into the top byte of a word).
- Replace with: `__cntlzw(x)` -> `std::countl_zero((uint32_t)x)` (returns 32 for 0, like the instruction;
  `__builtin_clz(0)` is undefined). `__rlwimi(dst, src, sh, mb, me)` -> `(dst & ~mask) | (rotl(src, sh) &
  mask)` with PowerPC bit numbering (bit 0 is the most significant). `__rlwnm` -> `std::rotl` and a mask.
  `__dcbz` -> delete; the routine around it (`time_8003EF90.cpp:470-580`) is a hand-tuned memory copy and
  becomes `memcpy`.

### `cw-byte-reverse`

`__lwbrx`, `__lhbrx`, `__stwbrx` load or store with the bytes reversed. On a big-endian machine that reads
little-endian data.

- Count: 27 lines in 9 files (`__lwbrx` 20, `__lhbrx` 6, `__stwbrx` 1).
- Examples: `src/LyN/IO/IO_8002CC1C.cpp:41` and `:67` (the 16-bit and 32-bit stream readers return
  `__lhbrx(&tmp, 0)` / `__lwbrx(&tmp, 0)`), `src/LyN/audio/audio_801E291C.cpp:462` (`SLibSwap32`),
  `src/LyN/SCR/SCR_800D78B8.cpp:359` (script loading).
- Why it matters: this is the opposite of the usual expectation. The data that goes through these readers
  is **little-endian on disc** and the Wii swaps it. On x86-64 and ARM64 these 27 sites become plain loads.
  See `loader-io` and the endianness item in the last section before writing any byte-swap code.
- Replace with: `read_le16(p)`, `read_le32(p)`, `write_le32(p, v)` helpers (a `memcpy` on a little-endian
  host).

### `cw-runtime`

Calls to CodeWarrior's C++ runtime by name. The decompiled code spells out what the compiler normally emits.

- Count: 778 lines in 146 files (630 in Magma). Uses: `__register_global_object` 522, `__ptmf_test` 114,
  `__alloca` 37, `__construct_new_array` 37, `__construct_array` 16, `__destroy_arr` 12, `__ptmf_cmpr` 10,
  `__ptmf_scall` 8, `__builtin_va_info` 8, `__va_arg` 7, `__destroy_new_array3` 7.
- Examples: `src/Magma/Action/ACTION_803A0E64.cpp:242` (`__register_global_object(obj, destructor, link)`
  after a hand-made construction of a static), `src/LyN/SCR/SCR_8003FCEC.cpp:87` (`__construct_array(
  (char*)this + 0x38C, ctor, __dt__8MEM_HeapFv, 0x14F4, 2)`: a member array of two heaps),
  `src/Magma/Font/FONT_803F7C08.cpp:250` (`__ptmf_test(self + 0x18)`: is a pointer-to-member null).
- Replace with: the C++ that the helper implements. A static object with a constructor and destructor
  instead of `__register_global_object`. A real array member, `new T[n]`, `delete[]` instead of the
  `__construct*` / `__destroy*` calls (they carry the element size and count as literals: `0x14F4, 2`).
  A real pointer-to-member (`if (obj->*pm)`, `(obj->*pm)(args)`) instead of `__ptmf_*`. `alloca` or a
  small vector for `__alloca`. `<cstdarg>` for `__builtin_va_info` / `__va_arg`.
- Watch: CodeWarrior's pointer-to-member is a 12-byte record of three words, and Magma stores tables of
  them (`src/Magma/Font/FONT_803F33EC.cpp:8`: `struct Tri { unsigned long a, b, c; }`, a 256-entry dispatch
  table). The record is 16 bytes in the Itanium C++ ABI and has another shape in MSVC. Those tables must be
  declared as arrays of a real pointer-to-member type and built by the native compiler.

### `mangled-name`

CodeWarrior-mangled symbol names used as C identifiers: a C++ function declared `extern "C"` under its
mangled name with `this` as an explicit first parameter, constructors and destructors called as functions,
vtables referenced by symbol.

- Count: 3,994 lines in 260 files, 1,031 different names. Most used: `__as__14MTH_tt_Vector3FRC14MTH_tt_
  Vector3` (the vector assignment operator, 159), `f32_RandInter__Fff` (112), `LOA_AddRefToAddress__FPvl`
  (76).
- Examples: `src/LyN/OBJ/OBJ_8011341C.cpp:464` (`obj = (OBJ*)__ct__3OBJFv(elem);`: constructor call on raw
  memory), `src/LyN/EVE/EVE_8019E318.cpp:1515` (`f32_RandInter__Fff(-1.0f, 1.0f)`),
  `src/Ai2CppWiiFinal/P0040_RS2_Enemy_libs.cpp:1177` (`extern "C" void Actor_TakeDamage__23RS2_Actor_
  Enhanced_libsF15S_DamageContext(void*, DC_POD*);`: a virtual method called as a C function, with its
  by-value struct argument declared as a pointer).
- Why it breaks: the names exist only in CodeWarrior's mangling, so nothing links. The `extern "C"`
  declarations also bypass the type check, and several pass `this` or a struct in a way that is only right
  for the PowerPC calling convention.
- Replace with: the C++ entity. `new (mem) OBJ` for `__ct__3OBJFv(mem)`, `a = b` for `__as__...`,
  `f32_RandInter(a, b)` for the mangled free function, a method call on the real class for
  `Method__5ClassF...(self, ...)`. `python tools/demangle.py <name>` prints the declaration.
- False positives: none seen in a sample of the 1,031 names. A plain identifier of the form `Word__Fxxx`
  would match.

### `cw-attribute`

- Count: 121 lines in 71 files: `always_inline` 105, `const` / `pure` 12, `aligned` 3, `__declspec` 4.
- Examples: `src/Ai2CppWiiFinal/P0001_RS2_TutorialManager_libs.cpp:117` (`inline __attribute__((always_
  inline)) vector VSub(...)`, a helper that exists to reproduce inlining), `src/LyN/render/
  render_80237398.cpp:1134` (`nfo __attribute__((aligned(32)))` on a local), `src/Magma/Widget/
  WIDGET_803C54EC.cpp:36` (`__declspec(section ".sdata2")`).
- Replace with: delete `always_inline`, `const`, `pure`, `noinline` and `section`; they only shape the
  PowerPC code. `aligned(n)` -> `alignas(n)`, and check why the alignment is needed (the 32-byte ones feed
  the cache-line `dcbz` path and can go).

### `operator-new-ul`

- Count: 53 lines in 38 files.
- Examples: `src/LyN/CAM/CAM_800AC808.cpp:66` (`void* operator new(unsigned long size) { return
  fn_8001CBD8(lbl_804A807C, size); }`), `src/LyN/IO/IO_800238F8.cpp:132` (a local placement new),
  `src/Ai2CppWiiFinal/P0133_RS2_Action_Template.cpp:82`.
- Why it breaks: the first parameter of `operator new` must be `size_t`. That is `unsigned long` on the
  Wii and on LP64, but `unsigned long long` on 64-bit Windows, where these declarations are errors. The local
  placement-new definitions also collide with `<new>`.
- Replace with: `size_t`, and `#include <new>` instead of the local placement new.

### `pragma-codegen`, `pragma-scope`, `pragma-layout`, `pragma-diag`

`python tools/port_scan.py --pragmas` lists every pragma. The table groups them.

| Class | Pragmas and uses | Native build |
|---|---|---|
| codegen (846) | `dont_inline on/off/reset` 436, `pool_data` 88, `use_lmw_stmw` 55, `opt_propagation off` 52, `readonly_strings` 44, `merge_float_consts on` 42, `always_inline` 42, `function_align 4` 23, `optimize_for_size` 19, `scheduling` 14, `optimization_level` 7, `peephole` 6, `opt_common_subs` 5, `fp_contract off` 3, eight others once or twice | delete |
| scope (386) | `push` 193, `pop` 193 | delete with the pragma they bracket |
| diag (183) | `warning off (10184)` and other `warning` 178, `cplusplus off` 2, `dollar_identifiers` 2, `c99 on` 1 | delete; see `missing-return` |
| layout (6) | `pack(2)` twice, `pack(4)` once, each with its `pack()` | keep, in portable spelling |

- Examples: `src/Ai2CppWiiFinal/P0311_RS2_ShopManager_libs.cpp:147` (`#pragma dont_inline on` around one
  function), `src/Ai2CppWiiFinal/P0194_RS2_PlrPower_Earthquake_libs.cpp:313` (`opt_propagation off`),
  `src/Magma/Handler/HANDLER_80400974.cpp:8` (`use_lmw_stmw off`), `include/ai2cpp/scr2cpp.h:85-86`
  (`push`, `warning off (10184)`).
- Codegen pragmas are matching tricks or records of how a unit was built. None changes behaviour, with one
  class of exception: `fp_contract off` (3 uses) and the global `-fp_contract on` decide whether `a * b + c`
  is fused. See the float item in the last section.
- Layout: the three `pack` pairs are in the Vorbis decoder (`src/LyN/render/render_801EC244.cpp:34`,
  `render_801F5804.cpp:677`, `render_801F9934.cpp:37`, the last one with the comment that the game built
  libvorbis with a 4-byte aligned 64-bit type). They go away if the native build links upstream libvorbis.
  Otherwise write `#pragma pack(push, n)` / `#pragma pack(pop)`.
- `pragma-unknown` is empty. A new pragma name shows up there until it is added to `PRAGMA_CLASSES` in the
  script.

## 4. Matching-only constructs

These exist to make CodeWarrior emit the original instructions. Each has a natural form.

### `volatile`

- Count: 397 lines in 134 files. 143 of them are the GX FIFO writes of `hw-address`. The other 254 are
  matching devices: 51 re-read an object handle, the rest force a reload of a field or of a vtable pointer.
- Examples: `src/Ai2CppWiiFinal/P0001_RS2_TutorialManager_libs.cpp:326-327` (`void* h = f.m_handle; if
  (*(void* volatile*)&f.m_handle)`: the handle is loaded twice because the original did),
  `src/Ai2CppWiiFinal/P0291_Damage_LIB.cpp:23` (`long tw00 = *(volatile long*)&s->w00;` in a hand-made
  struct copy), `src/Magma/Handler/HANDLER_804090A0.cpp:341` (a `volatile` view of a constant table).
- Replace with: the plain member access, and remove the duplicate local (`if (f.m_handle)`).
- Not a trick: `src/LyN/IO/IO_80027090.cpp:298` busy-waits on a state that another context clears. That one
  needs `std::atomic` or a real wait, not deletion. Review the engine hits one by one; there are few.

### `filler-virtual`, `filler-virtual-macro`, `dummy-vtable-class`

A file that calls a virtual function of a class it does not define declares its own class with placeholder
virtuals up to the slot it needs. The slot number is CodeWarrior's layout: the engine comments give "slot
offset = 8 + 4 * index" (`src/LyN/render/render_80223EBC.cpp:52`), the script classes have the vptr at
offset 4 behind a virtual-base pointer.

- Count: 11,372 lines with placeholder virtuals in 509 files; 764 class definitions that are such views
  (560 different class names; `K3D_S` is declared 15 times, `SLib_instance` 14, `MDF` 8); 45 lines of
  macros that generate fillers by the dozen.
- Examples: `src/LyN/render/render_80223EBC.cpp:53-59` (`K3D_Root`: `v00` .. `v24`, then the one real slot
  `vf6c`), `src/Ai2CppWiiFinal/P0137_RS2_Tutorial_Dummy_libs.cpp:200-203` (`TD_VF4` / `TD_VF16` build a
  46-slot view of the player pawn to call `Pawn_ProcessMyMeleeAttackParried`),
  `src/Ai2CppWiiFinal/P0154_RS2_Targetting_Manager_libs.cpp:86-90` (`TM_VF64`),
  `src/Magma/Handler/HANDLER_80409E30.cpp:153`.
- Why it breaks: a view works only while it has the same number of slots before the target as the real
  class in the same compiler's layout. That is not a property of the source. In the Itanium C++ ABI (clang,
  gcc) a virtual destructor takes two slots and the vtable has no two-word header in front of slot 0; MSVC
  orders overloads differently and handles virtual bases through a separate table. A view of a script class
  (329 fillers in `src/Ai2CppWiiFinal/P0213_RS2_Pawn_Player.cpp:1150`) will call the wrong function. The
  parameter types of the placeholder slots are guesses too. Different definitions of one class name in
  different files are also a violation of the one-definition rule that a modern linker may merge.
- Replace with: one definition per class in a shared header, with every virtual named (script classes:
  `tools/classgen.py` already prints the full class; engine and Magma classes: as they are identified),
  and a normal call `obj->Method(args)`.
- Limits of the scan: `dummy-vtable-class` needs at least 3 placeholders that are half or more of the
  class's virtuals, or a filler macro. Small views fall below that, for example `DV_DamageIf` at
  `src/Ai2CppWiiFinal/P0185_RS2_DamagingVolume_libs.cpp:272` (one filler, one target). `filler-virtual` finds
  those lines. A placeholder is recognised by its name (`v12`, `s3`, `vt_slot7`, `vf6c`, `fx`); a filler with
  an invented long name is missed, a real two-letter method name is counted.

### `fnptr-cast`

Casts to a function-pointer type. Three uses share the syntax.

- Count: 1,264 lines in 162 files (9 in scripts).
- Hand-made virtual calls: `src/Ai2CppWiiFinal/P0130_RS2_EnemyEnforcerCommander_libs.cpp:775`
  (`((long (*)(void*))((*(void***)((char*)p + 4))[off / 4]))(p)`: vptr at +4, 4-byte slots),
  `src/LyN/GRID/GRID_80172654.cpp:122` (`((void (*)(void*, long))(*(void***)self)[2])(self, 1)`).
- Calls that restate the PowerPC calling convention: `src/Ai2CppWiiFinal/P0166_RS2_SafePlaceManager_
  Sheriff.cpp:316` (`SCR_CreateSignal` returns a struct; the cast adds the hidden result pointer as a first
  argument), `src/Ai2CppWiiFinal/P0052_RS2_SafePlaceManager_Dojo_libs.cpp:365` (an `object` argument passed
  as `object*`).
- Callback tables with one generic signature: `src/LyN/ACT/ACT_80088E04.cpp:481` (`n9.fn = (void (*)())
  (fn_8008C87C);`), about 280 lines per script-API registration file.
- Replace with: a virtual call on the real class; the real prototype (`SCR_tt_Signal_ SCR_CreateSignal(...)`
  returning by value, `Global_IsInChallenge(SCR*, object)`); one typed function pointer per table. Calling
  through a pointer of the wrong type is undefined in C++ and does fail when the hidden-pointer convention
  differs, which it does on every target.

### `pod-by-pointer`

The PowerPC EABI passes a struct argument as a pointer to a copy made by the caller. Where the original
inlined that copy in an unusual order, the source declares a plain-data twin of the struct (`..._POD`),
copies it word by word, and calls the virtual through a view that takes a pointer.

- Count: 56 lines in 10 files, all scripts; 9 twin structs of `S_DamageContext` and 2 of `object`.
- Examples: `src/Ai2CppWiiFinal/P0291_Damage_LIB.cpp:17-23` (comment, `DL_DC_POD`, the view class
  `DL_TakeDamageV` with `Actor_TakeDamagePOD(DL_DC_POD*)`), `src/Ai2CppWiiFinal/P0185_RS2_DamagingVolume_
  libs.cpp:272-280` (the case of FOLLOWUPS line 342; the comment gives the source form
  `...->Cast_Damage_LIB()->Actor_TakeDamage(s);`), `src/Ai2CppWiiFinal/P0262_RS2_Cam_FPS_libs.cpp:322`
  (`SlashObjPOD`).
- Replace with: the by-value call on the real virtual. x86-64 System V passes a 0x74-byte struct on the
  stack, AArch64 passes a pointer, Windows x64 passes a pointer; only the by-value declaration is right on
  all of them.
- This is what remains of the "`void*` standing in for a by-value struct" item of the issue. The one case
  named in FOLLOWUPS (P0222 `VF39` / `VF40`) is already fixed: `src/Ai2CppWiiFinal/P0222_RS2_SwingerShaker.
  cpp:58-59` now declare `vector` parameters. Other cases, if any, cannot be told from an honest `void*`
  parameter by text; see the last section.

### `missing-return`

Functions with a non-void return type and an empty body. The original is a single `blr`; whatever is in r3
comes back.

- Count: 1,074 lines in 256 files. All are the `Cast_Quest_LIB` / `Cast_Ingredient_LIB` / `Cast_Message_LIB`
  / `Cast_CheckPoint_LIB` / `Cast_Damage_LIB` methods of the script classes.
- Examples: `include/ai2cpp/scr2cpp.h:92-96` (the five base versions, under `#pragma warning off (10184)`),
  `src/Ai2CppWiiFinal/Geea_DBG_StaticMine.cpp:21`, `src/Ai2CppWiiFinal/P0082_RS2_PathKey.cpp:76`.
- Why it breaks: flowing off the end of a non-void function is undefined behaviour. clang and gcc at `-O1`
  and above emit no `ret` at all for such a function and execution runs into the next one.
- Replace with: `return 0;`. That is a decision, not a transcription: on the Wii the caller receives the
  `this` it passed in r3. Callers that test the result for null before use
  (`((SCR2CPP_BaseModel*)native)->Cast_Damage_LIB()->Actor_TakeDamage(s)` does not) must be read once to
  confirm that null is what the script compiler meant. The 150 `warning off (10184)` pragmas mark the same
  places.
- Limits: the pattern needs the whole definition on one line.

### `static-alias-macro`

`object lbl_1_bss_0;` followed by `#define lbl_1_bss_0 (*(void**)&lbl_1_bss_0)`: the static is defined with
the type that gives the right static initialiser and every use sees another type.

- Count: 222 macros in 122 script files.
- Examples: `src/Ai2CppWiiFinal/P0001_RS2_Tutorial_Slash_Directional.cpp:7-8`, `src/Ai2CppWiiFinal/
  P0218_RS2_Tutorial_Parry_Directional_libs.cpp:57` (`unsigned long` view), `src/Ai2CppWiiFinal/
  P0325_RS2_MsgManager_libs.cpp:96` (`OBJ**` view).
- Replace with: one declaration with the real type and a real name, uses through the member
  (`g_tutorial.m_handle`). The views assume `sizeof(object) == sizeof(void*) == sizeof(long)`.

## 5. Data and code still owned by the original binary

### `orig-label`, `orig-fn`

- Count: `lbl_` labels on 32,430 lines, 4,360 different ones; `fn_8XXXXXXX` names on 62,432 lines, 11,353
  different ones. Most used functions: `fn_8007E2C0` (script VM pop, 2,192), `fn_80025B18` (2,124),
  `fn_800403C4` (heap free, 1,602), `fn_8002CCDC` (32-bit stream read, 1,511).
- Examples: `src/Ai2CppWiiFinal/P0185_RS2_DamagingVolume_libs.cpp:378` (`unsigned long* t = (unsigned
  long*)&lbl_1_bss_640;`), `src/LyN/IO/IO_8002CC1C.cpp:12` (`extern unsigned long lbl_8054DC34;`, the reader
  mode), `src/Magma/Action/ACTION_803A0E64.cpp:244` (`*(void**)lbl_8053F710 = lbl_80498114;`: a vtable
  pointer stored by hand, the vtable itself is a label).
- Why it matters for the port: an `extern` label has no definition outside the original binary, and its
  declared type was chosen to get the right addressing mode (small data or not; 71 comment lines say
  "sda21"), not because it is the real type. A `fn_` prototype is repeated in every file that calls it and
  the copies need not agree (see the last section).
- Replace with: definitions in source with real names and types (roadmap stage 3), prototypes in shared
  headers. These two counts are the progress meter of that stage.

## 6. 32-bit pointers, layouts, loaded data and the script VM

### `ptr-to-int`, `int-to-ptr`, `handle-as-long`

The script API passes engine objects as `long`, and `object` (the script handle class,
`include/ai2cpp/scr2cpp.h:38-45`) wraps a `void*` that is documented as 4 bytes.

- Count: 439 lines cast a pointer to `long` / `int`, 156 cast an integer to a pointer, 481 convert
  `m_handle` to or from `long`. The three sets overlap little.
- Examples: `src/Ai2CppWiiFinal/P0185_RS2_DamagingVolume_libs.cpp:351` (`ObjFromHandle((long)m_obj)`),
  `src/Ai2CppWiiFinal/P0003_RS2_SlowMotionBullet_libs.cpp:8` (`struct ObjFromHandle : object {
  ObjFromHandle(long h) { m_handle = (void*)h; } };`, repeated in many files), `src/Ai2CppWiiFinal/
  P0237_RS2_EnemyEnforcerHeavy_libs.cpp:1492` (`(SCR*)*(long*)((char*)m_vars + 0x59c)`),
  `src/LyN/SKL/SKL_800FB588.cpp:129` (`fn_8007E434((long)SKL_ObjGetByChannel_C(cur, ch));`: a pointer
  pushed on the script VM stack as a long), `src/LyN/OBJ/OBJ_8011FE8C.cpp:378`.
- Why it breaks: a 64-bit pointer does not fit a 32-bit integer. With `long` left as it is, LP64 happens to
  survive the casts and Windows truncates; with `long` turned into `int32_t` (required, see `long-type`)
  every one of these truncates.
- Replace with: this needs one project decision. The script variable blocks and the VM stack have 4-byte
  cells whose offsets are fixed by the script compiler (see `script-var-block`), so a script-visible
  reference to an engine object must stay 32 bits wide. Two workable forms: (a) a handle that is an offset
  from the base of one arena in which all script-visible engine objects are allocated, converted by two
  inline functions; (b) an index into a handle table. Either way `object` gets a 32-bit `m_handle` of a
  distinct type, the `_C` API takes and returns that type instead of `long`, and these three patterns
  become the list of conversion points.
- False positives: the `ptr-to-int` regex cannot see types. It accepts `(long)` before `&x`, `this`, a
  pointer cast, `m_obj` / `m_scr` / `m_vars`, and before a call whose name contains Get, Create, Alloc,
  Find, New or Duplicate. In a sample of the last group about one in ten returns a number
  (`(long)TIME_Get_C()`). Casts of a plain pointer variable (`(long)p`) are missed: a compiler warning
  (`-Wpointer-to-int-cast`, MSVC C4311) finds them once the code compiles.

### `raw-offset`, `raw-offset-ptr`, `offset-macro`

Fields reached as `*(T*)((char*)p + 0xNN)`, directly or through a macro such as `FLD(T, p, off)`, `IVF(off)`,
`U32(p, o)`, `PTR(p, o)`. The scanner collects the accessor macros each file defines and counts their uses.

- Count: 63,720 lines in 1,133 files; 15,227 of them load or store a pointer; 1,448 macro definitions in 536
  files.
- Examples: `src/Ai2CppWiiFinal/P0039_RS2_Enemy_libs.cpp:3` (`#define FLD(T, p, off) (*(T*)((char*)(p) +
  (off)))`) and `:1371` (two nested uses), `src/LyN/ViD/ViD_80130A30.cpp:674` (`*(unsigned long*)(k + 0x428)
  = mat ? *(unsigned char*)((char*)mat + 0xCC) : 0;`), `src/LyN/render/render_80279ABC.cpp:255` (`return
  *(K3D_material**)((char*)lbl_8054E168 + 0x1c);`), `src/LyN/PAR/PAR_800CC730.cpp:8` (`U32`),
  `src/LyN/DYN/DYN_800AB23C.cpp:6` (`PTRAT`).
- Why it breaks: the offsets are those of the 32-bit layout. In a structure the native compiler lays out,
  every member after the first pointer moves, and the alignment of pointer members changes the padding.
  Code that mixes named members and raw offsets on the same object is wrong as soon as one of them moves.
- Replace with: a struct with named members, per engine type, and member access. This is the largest single
  job of the native build and it is the same job as identifying the engine's data structures. Until a type
  is identified its accessors can stay, but then **the whole object must keep the 32-bit layout**: that is
  only possible for structures without native pointers in them.
- `raw-offset-ptr` is the part to do first: each hit is a pointer stored in a 4-byte slot at a fixed offset.
- Limits: an access through a `char*` local (`char* iv = (char*)m_initVars; ... *(long*)(iv + 0xf10)`) is
  found only when the offset is a hex literal. An accessor macro defined in a header would be missed; today
  there is none, every file defines its own.

### `script-var-block`

Each script instance has variable blocks (`m_vars`, `m_initVars`, `m_staticVars`) and the universe script
has one large block (`SCR_go_GetUniverseInit()`). The generated C++ indexes them by byte offset, and the
script VM indexes the same blocks from bytecode.

- Count: 37,091 lines in 479 of the 734 script files.
- Examples: `src/Ai2CppWiiFinal/P0185_RS2_DamagingVolume_libs.cpp:287` (`long kind = *(long*)((char*)m_vars
  + a * 4 + 0x14);`), `src/Ai2CppWiiFinal/P0001_RS2_Tutorial_Slash_Directional.cpp:224`
  (`(SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)`: the HUD script, a pointer cell in the
  universe block), `src/Ai2CppWiiFinal/P0425_RS2_InputManager_libs.cpp:1056` (`IVL(0x264) = 1;`).
- Why it matters: these are the "structures indexed by the script VM that store 32-bit pointers" of the
  issue. The offsets are not ours to change: they are in the script data and the bytecode. A cell is 4
  bytes whether it holds an int, a float or an object reference (`stride-4`: 1,165 script lines step such
  tables by a literal 4).
- Replace with: keep the layout, change the cell types. One generated struct per script with `int32_t`,
  `float` and 32-bit handle members at the known offsets (a `static_assert` on each offset costs nothing),
  and the handle type of the previous section for the object cells. The access type at each use tells the
  cell type: `*(OBJ**)`, `*(SCR**)`, `*(object*)`, `*(void**)` mark handle cells (8,806 script lines in
  `raw-offset-ptr`).

### `this-offset`

- Count: 2,441 lines in 153 files (1,427 scripts, 1,010 engine).
- Examples: `src/Ai2CppWiiFinal/P0039_RS2_Enemy_libs.cpp:1361` (`FLD(long, FLD(void*, this, 0x7c), 0xb0)`:
  `this + 0x7c` is a `m_vars` pointer of a base class), `src/LyN/EVE/EVE_8019E318.cpp:2165`
  (`*(unsigned long*)((char*)this + 0x1F0) = 0;`), `src/LyN/SCR/SCR_8003FCEC.cpp:87`.
- Why it breaks: the offset of a member depends on the object layout of the compiler: where the vptr is,
  how virtual bases are reached (CodeWarrior stores a pointer to the virtual base at offset 0 and the vptr
  at 4), pointer size. None of that carries over.
- Replace with: the member's name. For the script classes `tools/classgen.py` knows which member each
  offset is.

### `pad-member`

- Count: 2,917 lines in 938 files.
- Examples: `include/ai2cpp/scr2cpp.h:49` (`struct SCR_tt_MemoContext_ { char pad[0xC]; };`),
  `src/Ai2CppWiiFinal/P0001_RS2_Tutorial_Slash_Directional.cpp:48` (`char m_pad18[0x14];   // unknown members
  up to 0x2C`), `src/LyN/IO/IO_80027090.cpp:6` (`struct OSAlarm { char pad[0x30]; };`).
- Why it matters: padding states a 32-bit offset for what follows. It is harmless in a structure that only
  our code lays out and that has no pointers before the pad. It is wrong when the hidden members include
  pointers (the pad is then too small natively), and an opaque blob like `SCR_tt_MemoContext_` is a buffer
  that engine code fills: if the real structure holds three pointers, 12 bytes overflow.
- Replace with: real members. Where the content is still unknown, size the pad from the members it stands
  for (`sizeof(void*) * n`), not from the Wii offset.

### `stride-4`, `literal-size-copy`, `alloc-literal`

Sizes written as numbers.

- Count: 1,371 lines step a byte pointer by a literal 4; 2,803 `memcpy` / `memset` / `memmove` / `memcmp`
  calls have a literal byte count; 730 allocations are sized by a literal or by `n * 4`.
- Examples: `src/Ai2CppWiiFinal/P0004_RS2_Mover_libs.cpp:62` (`#define KEY(i) (*(OBJ**)((char*)m_initVars +
  (i) * 4 + 0x454))`: a table of object references with stride 4), `src/LyN/_/__801CF26C.cpp:218`
  (`self->arr14 = (SLib_group**)fn_8001CBD8(lbl_804A807C, self->n10 * 4);`: an array of pointers allocated
  with 4 bytes per element), `src/LyN/EVE/EVE_800ADFE0.cpp:130` (`e = (EVE*)fn_8001CBD8(lbl_804A807C,
  0x5c);`), `src/LyN/MTH/MTH_800110E4.cpp:94` (`memcpy(this, &rkV, 12);`), `src/LyN/SNL/SNL_801626E0.cpp:809`
  (`memcpy(&T, ri, 0x90)`).
- Why it breaks: `n * 4` bytes hold `n / 2` native pointers; an object with pointer members is larger than
  its literal allocation; a literal copy stops short of the grown struct.
- Replace with: `sizeof(T)`, `n * sizeof(T*)`, typed arrays, struct assignment. A literal stays only where
  it is the size of a file format record. Most `memset(&r, 0, 0xC)` hits (the script-API registration
  records, for example `src/LyN/SCR/SCR_800DE4A4.cpp:853`) become `r = {}`.
- Limits: sizes inside a multiplication with another stride (`idx * 0x2c + 0x3c`), sizes passed to the
  `__construct_array` helpers, and class-specific `operator new` are not in these counts.
  `literal-size-copy` also counts harmless copies of float vectors (12, 16, 0x24 bytes).

### `loader-io`, `loader-ref`

Where bytes from disc become engine structures.

- Count: 3,850 lines call the stream readers or are loader entry points; 1,817 lines use the loader's
  reference system.
- Readers: `fn_8002C964` (8-bit), `fn_8002CC1C` (16-bit), `fn_8002CCDC` (32-bit unsigned), `fn_8002CD98`
  (32-bit signed), `fn_8002CE54` (float), defined in `src/LyN/IO/IO_8002CC1C.cpp:18-99`, and the
  `Priv_ReadDOE*` family built on them. Typical loader: `src/LyN/K3D/K3D_802702D4.cpp:180-196`
  (`K3D_texpro_perlin::pu32_LoadFromBuffer`, thirteen fields read one by one), `src/LyN/K3D/
  K3D_8026CA28.cpp:806` (`K3D_texture::pu32_LoadFromBuffer`, versioned).
- References: `src/LyN/ACT/ACT_80088E04.cpp:269` (`fn_800312A4(h, (void**)(obj + 0x20), callback, 0, 0);`:
  a 32-bit resource key read from the stream is registered together with the address of a slot, and the
  loader later stores the loaded object's pointer in that slot), `src/Ai2CppWiiFinal/P0012_RS2_Weapon_libs.
  cpp:206` (`lbl_1_bss_3C.m_handle = LOA_pt_KeySearchRealAddress(0x84303226, 0);`), `src/Ai2CppWiiFinal/
  P0013_RS2_PlrPower_Shockwave_libs.cpp:143` (the same result stored in an `unsigned long` array).
- Why it matters: these are the "structures loaded from disk that store 32-bit pointers" of the issue, and
  the news is mostly good. The engine does not map file images onto structs; it reads field by field
  through five functions. Values in the stream are little-endian and the readers swap them
  (`cw-byte-reverse`), so on a little-endian host the readers get simpler and the loaders need no change
  for byte order. What remains per loader: (1) the destination of each read is today a raw offset or a
  `long` member; (2) reference slots are pointer-sized in memory and are never read from the file as
  pointers, so they grow without a format problem, but the structure around them grows too; (3) bulk
  copies that bypass the readers (see the last section).
- Replace with: readers returning fixed-width types; loaders writing to named members.
- Limits: five of the names in the regex are address-based (`fn_8002CCDC` ...) and `fn_800312A4` too. When
  the symbol-renaming pass names them, update the two patterns in the script.

### `vm-cell`

The script VM: bytecode is an array of 32-bit words, the operand stack is an array of pointers to 4-byte
values, and every script-API function has a native wrapper that pops arguments and pushes a result.

- Count: 7,910 lines in 200 engine files.
- Examples: `src/LyN/SCR/SCR_800D41D4.cpp:14-20` (`unsigned long* SCR_eval_KEYWORD_srightaffect_cst(unsigned
  long* pc) { long v = (long)pc[1]; long* dst = (long*)lbl_8054DE1C[lbl_8054DE24 - 1]; ... return pc + 2; }`),
  `src/LyN/IO/IO_8007ECEC.cpp:45-50` (a native: two `fn_8007E2C0()` pops, one `fn_8007E434` push, `return
  pc + 4` on a `char* pc`), `src/LyN/ACT/ACT_8008FBE8.cpp:389` (`raw = *(unsigned long*)lbl_8054DE1C[raw];`),
  `src/LyN/SKL/SKL_800FB588.cpp:129` (pushes a pointer).
- Why it breaks: with an 8-byte `long`, `pc[1]` reads the wrong word and `pc + 2` skips four cells; the
  natives that step a `char* pc` by 4 stay right, so the two halves of the VM disagree. Pointers pushed as
  `long` are covered above. `fn_80090490` pops an `OBJ*`.
- Replace with: `typedef uint32_t SCR_Cell;` for bytecode and stack values, `const SCR_Cell* pc` in every
  handler and native, object references as the 32-bit handle type. `float` operands read with a bit cast
  (`float-pun`: `src/LyN/SCR/SCR_800D41D4.cpp:47`).
- Limits: the pattern knows the VM by today's names: the stack globals `lbl_8054DE18` / `1C` / `20` / `24`,
  the seven pop / push helpers listed in `docs/MAIN_DOL_GUIDE.md`, `SCR_eval_KEYWORD_*`, `SCR_Push*`,
  `pc[n]` and `return pc + n`. Update it after renames.

## 7. `long` and other type-size assumptions

### `long-type`, `long-deref`

`long` is the 32-bit integer of the whole code base, because CodeWarrior mangles `long` and `int`
differently and the original used `long` (`CAM_ViewFocalSet_C__Flf`).

- Count: 158,541 lines in 1,563 of 1,620 files (59 in the shared headers); 17,107 lines view memory through
  a `long*` cast.
- Examples: `include/ai2cpp/interfaces.h:18` (`virtual void MSGLIB_ParseMessage(SCR_tt_StringID_ id, long
  arg);`), `include/ai2cpp/damage.h:11` (`long w04, w08, ...` in the 0x74-byte `S_DamageContext`),
  `include/ai2cpp/interfaces.h:9` (`struct SCR_tt_StringID_ { unsigned long id; unsigned long id2; };   // 8
  bytes`), `src/Ai2CppWiiFinal/P0185_RS2_DamagingVolume_libs.cpp:283` (`*(long*)&s = 0;`).
- Why it breaks: on LP64 (Linux, macOS, Android) `long` is 8 bytes. Struct layouts double, `*(long*)p` reads
  two cells, VM handlers step twice as far, and arithmetic that relies on 32-bit behaviour changes: a
  right shift or a comparison of a value with the top bit set (`(*d & 0x80000000) != 0` on a `long*` at
  `src/Ai2CppWiiFinal/P0005_RS2_Mover_libs.cpp:607` still works; `x < 0` on the same value does not),
  `== 0xFFFFFFFF` tests, wrap-around in hashes and random generators. On 64-bit Windows `long` stays 4 bytes
  and all of this stays hidden.
- Replace with: fixed-width types under names that keep the Wii build unchanged:
  `typedef long s32; typedef unsigned long u32;` when compiling with CodeWarrior (same mangled names, same
  code), `typedef int32_t s32; typedef uint32_t u32;` otherwise. Then `long` -> `s32`, `unsigned long` ->
  `u32` in one mechanical pass per area. `unsigned long` that means a size (`operator-new-ul`, allocation
  wrappers) becomes `size_t` instead.
- Check after the pass: overload sets and `printf` formats (`%d` / `%ld`), and the few true 64-bit values
  (`long long`, the `i64_` file position struct of `src/LyN/render/render_8027B918.cpp:26`).

### `wchar`

Game text is UTF-16 in `unsigned short*`; literals are written `L"..."` and cast.

- Count: 210 lines in 19 files (193 with a wide literal, 21 with `wchar_t`).
- Examples: `src/Ai2CppWiiFinal/P0027_RS2_Enemy_libs.cpp:798` (`STR_Display_W_C((unsigned short*)L"/S0.8/
  /jxcyc//C000000/", ...)`), `src/LyN/SAV/SAV_80020AC4.cpp:118` (`return (unsigned short*)L"Empty";`),
  `src/LyN/STR/STR_8012A0E0.cpp:75` (`fn_8003C61C(buf, L"<Invalid Key>")`, the wide `sprintf`).
- Why it breaks: `wchar_t` is 4 bytes on Linux, macOS and Android, so the cast literal is read as UTF-16
  with a zero after every character and ends after one. Windows is unaffected.
- Replace with: `char16_t` and `u"..."`; `swprintf`-style formatting through an own UTF-16 formatter (the
  engine has one: `fn_8003C61C`).

### `float-pun`

- Count: 43 lines in 18 files.
- Examples: `src/LyN/IO/IO_8002CC1C.cpp:98` (`return *(float*)&v;`, the float reader), `src/LyN/SCR/
  SCR_800D41D4.cpp:47` (`float v = *(float*)&pc[1];`, a float operand in bytecode), `src/LyN/_/
  __8000FE10.cpp:210`.
- Why it matters: reading an integer object through a `float*` breaks strict aliasing; gcc and clang at
  `-O2` may reorder it. It also relies on the integer being 4 bytes.
- Replace with: `memcpy` or `std::bit_cast<float>(u32)`. Until done, build with `-fno-strict-aliasing`. The
  reverse direction (`*(long*)&f`) is inside `long-deref` and cannot be separated by text.

## 8. Endianness

### `bitfield`

- Count: 209 lines in 73 files (engine 107, Magma 102).
- Examples: `src/LyN/render/render_80226EA4.cpp:56` (`unsigned long b11 : 1;               // 0x00100000`),
  `src/Magma/Widget/WIDGET_803A8E90.cpp:34` (`struct WFlags { unsigned char f7 : 1, f6 : 1, f5 : 1, rest :
  5; };   // first field = MSB`), `src/LyN/SCR/SCR_80041390.cpp:21`.
- Why it breaks: CodeWarrior for PowerPC gives the first bit-field the most significant bits; the native
  compilers give it the least significant. A bit-field struct is safe only if no code reads the same
  storage as a whole word, a mask, a file field or a saved value. Many of these structs were introduced to
  reproduce `rlwimi` on a flags word that other code tests with masks (the comments give the mask value),
  so most are not safe.
- Replace with: a `u32` (or `u8`) and named mask constants. The comments already hold the masks.

### `union`

- Count: 56 lines in 44 files.
- Examples: `src/LyN/render/render_80273754.cpp:397` (`union WGPipe_ { unsigned char u8; unsigned short u16;
  unsigned long u32; float f32; };`, the GX FIFO), `src/Magma/Handler/HANDLER_8040867C.cpp:34` (`union {
  unsigned long w8; unsigned char b8; short s8[2]; };`), `src/LyN/audio/audio_801E291C.cpp:529` (`union {
  unsigned long long v; unsigned long w[2]; } u;`).
- Why it breaks: a float / word overlay is byte-order neutral. A word / byte or word / halves overlay is
  not: `b8` is the top byte of `w8` on the Wii and the bottom byte natively; `w[0]` is the high half of `v`
  on the Wii.
- Replace with: shifts and masks on the wide member. Review all 56; it is a short list.

### `narrow-view`

- Count: 50 lines in 23 files.
- Examples: `src/LyN/render/render_80230964.cpp:1882` (`((unsigned char*)&d)[1] = 0xFF;`: one channel of a
  packed colour), `src/Magma/Widget/WIDGET_803B08E4.cpp:485` (`((unsigned char*)&self->w18)[0] & 0x7f`: the
  top byte of a word), `src/LyN/render/render_8027D688.cpp:256` (`*(unsigned short*)&tex->index = freeIdx;`).
- Replace with: `(w >> 24) & 0x7f`, `d = (d & ~0x00FF0000u) | 0x00FF0000u`, and so on. Element 0 is the high
  part only on a big-endian target.
- Limits: only the address-of forms are found. A byte pointer into a word array that is advanced in a loop
  is not.

## 9. Checked and not made a pattern

| Candidate | Finding |
|---|---|
| Literal `PORT NOTE` in source | no hit in `src/` or `include/`; two in `docs/FOLLOWUPS.txt`. `port-note` accepts the wording that is really used |
| `void*` parameter standing in for a by-value struct | the documented case is fixed; the surviving form is `pod-by-pointer`; anything else is not greppable |
| `-enum int` | set in `tools/fmatch_flags.json`; enums are 4 bytes, which is also the native default. No pattern |
| `@sda21` / small-data assumptions | only in comments (71 lines) that explain the declared size of a label; part of `orig-label` |
| `#pragma section`, `force_active`, `options align` | no use; `pack` is the only layout pragma (6 lines) |
| `__frsqrte`, `__fnabs`, `__rlwinm`, `__sthbrx`, `__mulhw`, `__dcbf` | in the regexes, no hit today |
| Big-endian byte composition `(a << 24) \| (b << 16) ...` | 9 lines, all colour packing or correct on any host; dropped |
| Pointer range checks against `0x80000000` | no hit; the `& 0x80000000` lines are flag tests |

## 10. Not covered by grep

These need a person, a compiler or the game data. They are listed so that nobody takes a clean scan for a
finished port.

1. **Struct sizes used through arithmetic.** A struct with pointer members grows, and the code that knows
   its size as a number does not say which struct it means: element strides (`idx * 0x2c + 0x3c`,
   `id * 0x44 + 0x3E10` in `src/Ai2CppWiiFinal/P0336_RS2_SfxManager_libs.cpp:891`), pool element sizes,
   `__construct_array(..., 0x14F4, 2)`. Method: add `static_assert(sizeof(T) == 0xNN)` and
   `offsetof` asserts to the Wii build while the types are being named, then let the native compiler show
   every assert that fails.
2. **Opaque fixed-size buffers that the engine fills.** `SCR_tt_MemoContext_` is 12 bytes of `char`
   (`include/ai2cpp/scr2cpp.h:49`) on the stack of nearly every script method, written by
   `SCR2CPP_PushContext`. `SCR_tt_Signal_` is declared as 0x54 bytes
   (`src/Ai2CppWiiFinal/P0397_RS2_CheckPointMgr_libs.cpp:33`). Whether these hold pointers is known only
   from the engine side.
3. **Which script cells hold object references.** The scan finds the accesses, not the cell map. It must be
   derived per script from the access types, and checked against the script data, because a cell that the
   C++ reads as `long` may still be written as an object by bytecode.
4. **Pointers that travel in integer variables without a cast on the line.** `long D[10]; long E[10];` at
   `src/Ai2CppWiiFinal/P0185_RS2_DamagingVolume_libs.cpp:334-335` receive modifier pointers and are cast
   back at `:365` and `:370`. Arguments of the `_C` API typed `long` that are objects are the same case.
   The handle type makes these type errors; grep cannot.
5. **Local prototypes that disagree.** Every file declares the functions it calls. `fn_800312A4` is `void
   (unsigned long, void**, void (*)(LOA_tt_Ref*), OBJ*, long)` in `src/LyN/ACT/ACT_80088E04.cpp:45` and
   `long (void*, void*, void*, unsigned long, unsigned long)` in `src/LyN/ACT/ACT_801801E4.cpp:42`. The
   allocator `fn_800400DC` has a third parameter that is `void*` in some files and `unsigned long` in
   others. On PowerPC every variant puts the same bits in the same registers. With 64-bit pointers they do
   not. Moving the prototypes to shared headers makes the compiler report each conflict.
6. **Wrong parameter types in vtable views.** A placeholder or guessed slot may declare `void*` where the
   real method takes an `object` or a `vector` by value, or `long` where it takes a pointer. Only the real
   class definition shows it. The same holds for the return type (`object` and `vector` come back through
   a hidden pointer on the Wii).
7. **Byte order of the data.** The stream readers swap from little-endian (`src/LyN/IO/IO_8002CC1C.cpp:41`,
   `:67`, `:93`), which contradicts the sentence "all game data is big-endian" in `docs/ROADMAP.md` for
   everything read through them. What grep cannot tell is which data bypasses the readers: blocks copied
   in bulk and handed to the hardware in Wii format (vertex and index buffers, display lists, textures,
   ADPCM audio, Bink, save files, the `0xB3620`-byte copy at `src/Magma/wii/WII_80385D5C.cpp:92`) are
   big-endian or have their own format. Each loader must be read once with a sample file next to it.
8. **Bit-fields and unions over loaded or saved words.** The patterns list all of them; which ones overlay
   data that also exists as a whole word elsewhere (file, save, hardware register, mask test in another
   file) needs reading.
9. **Signedness of `char`.** CodeWarrior's `char` is signed here (`docs/AGENT_GUIDE.md`: `extsb` marks a
   `char`). ARM64 Linux and Android default to unsigned. Build with `-fsigned-char` rather than audit
   every `char` used as a small number.
10. **Floating-point results.** The original is built with fused multiply-add (`-fp_contract on`, `fmadds`
    in the code) and uses reciprocal estimates and hand-written polynomial sin / cos. x86-64 fuses only
    with `-mfma`; ARM64 fuses by default. Small differences are harmless for rendering and may matter for
    anything that compares floats for equality or replays recorded input. That is a test question.
11. **Arithmetic that needs 32-bit `long`.** `long-type` lists the declarations, not the expressions whose
    result changes at 64 bits. The typedef pass removes the question; a partial pass does not.
12. **Behaviour that is undefined but stable under CodeWarrior.** Right-to-left evaluation of call
    arguments (pattern 5 of `docs/MAIN_DOL_GUIDE.md`) when two arguments have side effects such as VM pops;
    uninitialised stack bytes that are copied (`src/Magma/Handler/HANDLER_803FF630.cpp:15`); an
    out-of-range store kept as in the binary (`src/LyN/render/render_80235220.cpp:912`); statics that the
    original never initialises (FOLLOWUPS line 333). Sanitizer builds (ASan, UBSan, MSan) find these; text
    search does not.
13. **Hand-stored vtable pointers and vtables as labels** (`*(void**)lbl_8053F710 = lbl_80498114;` at
    `src/Magma/Action/ACTION_803A0E64.cpp:244`). They are inside `orig-label` and look like any other
    store.
14. **Third-party code inside the engine range.** The Vorbis decoder (`src/LyN/render/render_801F5804.cpp:2`
    names libvorbis `smallft.c`) and the Wild Magic math classes (`Wml::` in `src/LyN/_/__8000FA54.cpp:97`)
    are decompiled copies of public libraries. Linking the upstream versions removes their hits from every
    count above; the scan does not know which files they are.
15. **The SDK surface.** Calls into GX, OS, AX, KPAD, DVD and NAND are the platform layer of roadmap stage 4
    and are not part of this inventory, apart from the literal addresses of `hw-address`.


## Found while verifying the logic (2026-12-21)

- Magma strings: the long flag is tested as bit 31 of the first word, the short length lives in byte 0. These do not line up on little-endian: one shared definition needed.
- __builtin_va_info / CodeWarrior va_list in WIDGET_803E11DC, BVO_80176688, MTH_8003C1EC, time_8003CE48: need va_start versions.
- fn_80388720 busy-waits on a non-volatile global; fn_80387F30 (disc error screen) is a blocking loop that renders by itself.
- edgeAnim key table is a big-endian bit stream (do not swap); header, index arrays, floats, 6-byte rotation keys must be swapped.
- edgeAnim context: edgeAnimSpuInitialize keeps pointers in unsigned long, fn_801A5DCC reserves 0x58 bytes for it.
- HUD coordinate space: shorts at lbl_8054EB28 +0x9C/+0x9E (640x480 by default); frame-part depth at +0x13C/+0x140.
- 32-bit assumptions: much of the source stores pointers in `long`/`unsigned long` and uses fixed byte offsets into objects (Wii layout). A 64-bit build
  needs either a 32-bit address arrangement or a systematic pass; only the sites reported during the declaration audit were given pointer types.
- Per-eye rendering: do not run fn_8006CA1C, fn_80245C48 (wind) or SPGUpdate twice per frame, they advance state.
- Engine maths: row-major matrices, row vectors, translation in row 3; `Mul(out, a, b)` applies `a` first. sin/cos helpers are only valid for |angle| < 2*pi.
- Assembly-only routines have a C++ version under `#ifdef RS2_NATIVE`; use it for any non-PowerPC build.
