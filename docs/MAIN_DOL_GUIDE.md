# Agent guide: decompiling the main.dol engine (LyN) of Red Steel 2 (RD2E41)

You turn PowerPC functions of the game engine back into C++ that the original compiler turns into the same
machine code. The engine will later be compiled for PC / VR headsets, so **correct logic comes first**:
a function whose logic follows the asm exactly at a high score is useful; a 100% match is the proof.

Project root: the repository root (run everything from there).
Also useful: `docs/MAIN_DOL_ENGINE_MAP.md` (what lives where), `docs/DISCOVERIES.md` (CodeWarrior tricks
learned on the script module; most apply here too).

## Tools

```
python tools/fmatch.py asm <symbol>               # target assembly (fn_8007EDB0, CAM_ViewPosGet_C__FlP14MTH_tt_Vector3 ...)
python tools/fmatch.py check <file.cpp> -q        # compile your file, score every function in it
python tools/fmatch.py check <file.cpp> <symbol>  # one function, with a side-by-side diff
python tools/fmatch.py data <label>               # contents of a data label (string literal, table, float)
python tools/fmatch.py find <text>                # search function names
python tools/packets_dol.py --show D0041          # your packet: files and functions, in address order
python tools/dol_map.py --show 8007EDB0           # what the map knows: callers count, SDK calls, strings, TU
```

Files under `src/LyN/` are compiled automatically with the engine flags (`tools/fmatch_flags.json`, key
`"main"`). **Never change the flags, never pass `--cc`/`--flags`.** Never run `tools/dol_map.py` or
`tools/packets_dol.py` without `--show`: they would renumber packets and rename files other agents use.

`check` prints `[OK]` for a byte match, otherwise a percentage and a diff `TARGET (original) | YOURS`
(`R` replaced, `+`/`-` inserted/deleted, `A` argument differs, `O` opcode differs). A line that differs only
by a constant's NAME (`lbl_8054F060@sda21 | @31@sda21`) is fine: `check` compares the bytes behind it.

## Compiler (fixed, for reference)

Wii CodeWarrior `Wii/1.1` with `-O4,s -opt nopeephole -use_lmw_stmw on -inline auto -pragma "pool_data off"
-pragma "readonly_strings on"`, small data 8 bytes (r13 `.sdata/.sbss`, r2 `.sdata2`), `-fp_contract on`,
no exceptions, no RTTI. Evidence: 57 pilot functions + 19 probe functions match; `stmw` for 2+ saved GPRs and
`nopeephole` are required (STR_InsInt_C); `-O4,p` breaks 7/8 probes; short string literals sit in `.sdata2`
and long ones in `.rodata` with one `lis` per string (= `readonly_strings`, not `-str readonly` which pools);
vtables have a 0 RTTI word; no exception tables in the engine; Wii 1.0/1.1/1.3 and GC 3.0a3+ give identical
code on every probe (the SDK in this DOL was built with 4.3 build 145 = Wii/1.0), Wii 1.5+ differ.

## Your output

* A packet (`D0042`) lists functions in address order and the file(s) they go to, e.g.
  `src/LyN/IO/IO_8007ECEC.cpp`. Write exactly those files (create the folder with `mkdir -p`). A file may
  already exist with pilot functions in it: keep them and add yours **in address order** around them.
* Every function of your list goes in the file, in address order. Not matched: keep your best attempt with
  `// NONMATCHING: <pct>% <short reason>` above it. Not attempted: write nothing (a comment is fine).
  **Never write stub bodies** - a small function defined earlier in a file gets inlined into later callers.
* The file must compile. Scratch files go to `build/tmp/<packet>/` only.
* Only touch your packet's files. Never edit `include/`, `tools/`, `docs/`, `config/` or other files in `src/`.

## Writing a file

```cpp
// Script API: CAM (camera views) _C functions and their script-VM natives.
#include "LyN/lyn.h"                        // MTH_tt_Vector3, MTH_tt_Matrix44, opaque OBJ/SCR/..., MTH_M_VecCopy

struct CAM_View { char pad[0x9c]; unsigned long flags; };      // local struct, real offsets, char padding
extern void* lbl_8054DD84;                                     // a global: its label name, C++ declaration
extern "C" CAM_View* fn_800829C0(void* universe, long id);     // an unnamed function: extern "C" + fn_ name
extern "C" long fn_8007E2C0();                                 // (callees are only DECLARED)

inline CAM_View* CAM_ViewGet(long id) { return fn_800829C0(lbl_8054DD84, id); }   // tiny inline helper

void CAM_ViewPosGet_C(long id, MTH_tt_Vector3* out) {          // a named function: real C++ signature
    MTH_M_VecCopy(out, fn_802A2B20(CAM_ViewGet(id)));          //   (mangled name -> parameter types)
}
extern "C" char* fn_800E8830(char* pc) { ... }                  // an unnamed function you define
```

Naming rules:
* **Unnamed functions** (`fn_8XXXXXXX`): define and declare them `extern "C"` with exactly that name. Real names
  are applied later in a renaming pass; do not invent names in the symbol.
* **Named functions** keep their C++ name; the mangled name gives the parameter types
  (`CAM_ViewFocalSet_C__Flf` = `CAM_ViewFocalSet_C(long, float)`; `l` long, `Ul` unsigned long, `f` float,
  `P14MTH_tt_Vector3` pointer, `P3OBJ` OBJ*, `PUs` unsigned short* (wide string), `PPc`...). The return type is not
  in the mangled name: read it from the asm (r3 / f1 used after the call, or `li r3` / `lfs f1` before `blr`).
* **Globals**: `extern <type> lbl_XXXXXXXX;` (plain C++ name). The declared SIZE decides the addressing:
  `@sda21` in the asm = small (<= 8 bytes); `lis/addi @ha/@l` = big. Declare a struct of the real size when
  the code uses offsets from one label.
* Opaque engine types come from `lyn.h` (`OBJ`, `SCR`, `ACT`, ...). To read fields, declare a local struct
  with a trailing underscore (`struct OBJ_ { char pad[0x18]; unsigned long flags; };`) and cast.
* String literals: run `fmatch.py data lbl_...` and write the exact text (`"%d"` / `L"%d"` for `.string16` =
  wide string). Never use an extern label for a literal.

## Verified patterns (all from matched pilot code)

**1. Script-API file: `_C` function + VM native** (`src/LyN/IO/IO_8007ECEC.cpp`, `CAM/CAM_800E872C.cpp`).
The native pops arguments LAST FIRST, calls the `_C` function (inlined when small), pushes the result and
returns `pc + 4`:
```cpp
long IO_JoystickButtonPressed_C(long pad, long button) { return fn_80028AC4(pad, button, 1); }  // "b fn_..."
extern "C" char* fn_8007EDF4(char* pc) {
    long button = fn_8007E2C0();          // pop (last argument first)
    long pad = fn_8007E2C0();
    fn_8007E434(IO_JoystickButtonPressed_C(pad, button));   // push long
    return pc + 4;
}
```
VM stack helpers (declare, never define unless they are in your list): pop `fn_8007E2C0` long,
`fn_8007F238` float, `fn_8007E678` MTH_tt_Vector3*, `fn_80090490` OBJ*; push `fn_8007E434` long,
`fn_8007F298` float, `fn_8007F080` vector. If the native CALLS the `_C` function (`bl CAM_ViewPosGet_C`)
instead of inlining it, the `_C` function is too big or contains asm - just call it.

**2. Register allocation follows DECLARATION order.** Target `mr r30,r3` for the first pop but yours is
`r31`? Declare the variables first in parameter order, then assign in pop order:
```cpp
long a, b, c;  c = fn_8007E2C0();  b = fn_8007E2C0();  a = fn_8007E2C0();  fn_80028CC8(a, b, c);
```

**3. Paired-single vector copies** (`psq_l f0,0 / psq_st f0,0 / psq_l f0,8,1 / psq_st f0,8,1`) are asm in
the function body: use the macro `MTH_M_VecCopy(dst, src)` from `lyn.h`. It must stay a macro: CodeWarrior
never auto-inlines a function that contains asm (that is why natives `bl CAM_ViewPosGet_C`). Functions that
contain asm also save registers with `bl _savegpr_N` / `_restgpr_N` (r11 = frame) instead of `stmw` - that
is automatic. Other `ps_*` math (`ps_madd`, `ps_sum0` ... with `psq_l` of matrices) is hand-written asm too:
write an `asm { }` block with `register` variables (`register float a; asm { psq_l a, 0(src), 0, 0 }`);
the compiler allocates and schedules them. Harder; mark NONMATCHING if the scheduling differs.

**4. Inline helpers.** Only straight-line inline functions are inlined at `-O4,s`; an inline function with
an `if`/`?:` that returns early is NOT inlined (it becomes a weak out-of-line copy and a `bl`). If the target
shows the helper's branches inlined, write them in place (or use a macro). A one-line accessor returning a
member address makes the `addi` stick to the call (`inline MTH_tt_Vector3* OBJ_WorldPos(OBJ* o) { return
&fn_8006D108(o, 1, 1)->pos; }` matched, the expanded form did not). `check` lists such helpers as
`[??] not a known target function` - harmless.

**5. Arguments are evaluated right to left** (second call happens first in the asm). Calls nested in the
argument list reproduce that; hoisting them into locals in source order changes it.

**6. Branch layout.** `if (!v || !f(v->x) || !f(v->y)) return 0; return 1;` vs the `&&` form give different
block orders - pick the one whose `beq/bne` goes the same way. A test that jumps straight to a shared
`li r3,0; blr` is usually `if (cond_fails) return 0;` first, then the work.

**7. Float expressions.** `fmadds/fnmsubs` come from `-fp_contract on`. Operand order follows temporaries:
`float r = (float)rand() / 32767.0f; return r * (hi - lo) + lo;` matched where the one-liner did not;
`long i = a / b; return a - b * i;` gives `fctiwz` + `fnmsubs`. `a >= b` returned as a value gives
`cror` + `mfcr` (keep it as an expression). Decode float constants with `fmatch.py data`.

**8. Integers.** `clrlwi rX,rY,24` = `(unsigned char)` cast; `addis r0,rX,1 ; cmplwi r0,0xffff` = compare
with `0xFFFFFFFF` on an unsigned variable; `cmplw` = unsigned compare (use `unsigned long` counters);
`bdnz` loops come from simple counted `for` loops; a 16-bit wrap-around test like `(long)(a - b) <= 0xBFE1`
is fine as written. Build packed values statement by statement (`c = a << 24; c |= b << 16; ...`) when one
big expression orders the `or`s differently.

**9. Varargs callees** (`crclr cr1eq` before the `bl`): declare them with `...`
(`extern "C" int fn_8003C590(char*, const char*, ...);` = sprintf, `fn_8003C61C` = swprintf on `wchar_t`).

**10. Switches** with jump tables match directly (`switch` with the cases in the order of the code blocks;
`fmatch.py data jumptable_...` shows which block each value uses).

**11. Runtime helpers are not named yet**: `fn_802A61DC` = `__cvt_fp2unsigned` (float -> unsigned), and the
other `__div2i/__mod2i/__shl2i/__cvt_*` at 0x802A6120-0x802A69EC. If the only difference is
`bl fn_802A61DC | bl __cvt_fp2unsigned`, write the natural C (`u = f;`) and put
`// EQUIVALENT: runtime helper not yet named` above the function.

**12. Constants.** The engine shares one copy of every float constant (`lbl_8054F060` = 0.0f ...). Write
the literal value; `check` compares values, not labels.

## Pitfalls

* Packet files follow ESTIMATED translation units. If the target CALLS (`bl`) a small function that is
  defined earlier in your file but your build inlines it, the two were in different TUs in the original:
  define the callee AFTER its callers in your file (out of address order, with a comment) and say so in
  your report.
* Do not give a body to anything that is not in your list (it would be inlined or clash at link time).
* SDK functions keep their SDK names when known (`OSGetTick`, `VIInit`...); unnamed SDK functions are `fn_`
  too: declare them `extern "C"` like engine functions.
* `extern "C"` on a definition is required for `fn_` names, otherwise the symbol gets C++ mangling and
  `check` reports `[--] not found in your object`.
* `-O4,s` makes small differences matter: an extra local, `int` vs `long`, `signed` vs `unsigned`, the order
  of independent statements. Try a few, then move on (about 8 attempts per function).

## Report (final message)

Files written; per file `[OK]` count / total; NONMATCHING list with percentages; new verified patterns or
struct layouts (with offsets) that other agents can reuse. Behaviour you found surprising (possible engine
bug, magic numbers worth naming) goes in the report too. Do NOT spawn subagents.

## First draft with m2c

`python tools/m2c_draft.py SYMBOL` prints an m2c decompilation of the target (control flow, loops,
switches, every call and store). Types are guesses (`s32`, `u8`, `?`) and fields are raw offsets
(`unk1AE28`): rewrite it in the engine's style (local structs with real offsets, `extern "C" fn_...`
prototypes), then iterate with `fmatch.py check`. Use it for any function with branches or loops so no
statement is missed.

## Patterns learned in wave 1 (30 packets)

- Virtual-dispatch wrappers: `lwz r12,0(r3); lwz r12,off(r12); bctrl`. In this engine a vtable slot is at
  `8 + 4*index` (two header words before the first virtual): model with a dummy class of
  `virtual void fN();` fillers. Float args travel in f-registers independently of the long args.
- `lis/addi r31, lbl` before any call, then `r31+0x0/0x10/...` for strings: pooled literals. Write the real
  literals with `#pragma pool_data on` at the top of the file (not an extern char array).
- Flags words: a bitfield struct (first field = MSB) reproduces `li + rlwimi` sets and `extrwi` reads.
- Byte fields / params: type them `unsigned char` (a wider type adds `clrlwi`); a `(short)` cast adds `extsh`.
- A small function defined earlier in the file is inlined into later callers: if the target calls it
  out of line, define it AFTER its callers (and say so in a comment).
- A virtual call right after storing the vptr needs a volatile read of the vptr, or the store is forwarded.
- Fast path then shared `return 1`: write `if (fast) {...} else {...}` with one `return 1` at the end.
- Float compares: `f > key` / `f < key` (not `>=`/`<=`) when the target uses `fcmpo` + `bgt/blt` layout.
- `x == -1` on a value read from memory compiles to `addis r0,rX,1; cmplwi r0,0xffff`; keep the plain form.
- Globals re-read after calls in the target: do not cache them in a local.
- Fields above 0x7FFF are reached with `addis r,r,0x2`: write the full offset, the compiler splits it.
- Input pad slots: `fn_80028A94(&pad)` does `*pad %= 10` and returns `pad <= 3`; slot base
  `lbl_8054DBF0 + pad*0x1580` (+0x08 device handle for the Wii-remote layer, +0x19C state, +0x270 basis vectors).
- CAM views: records of stride 0xA4 at universe+0x77B4, flags at +0x9C.
Raw per-packet notes (structures, VR remarks): `build/tmp/lead/dol_notes_w1.md`.

## Real names (since 2026-12-05)

About 7,000 main.dol functions were renamed in config/RD2E41/symbols.txt: SDK names from SDK decomps and
LyN engine names from Raving Rabbids: Travel in Time (`docs/LYN_SYMBOLS_FROM_R4.md`). A named function must
be written with its exact C++ declaration so the compiler emits the same mangled symbol:
`python tools/demangle.py <mangled>` prints it. Functions referenced from our source as `fn_...` were not
renamed yet (472): rename them together with their declarations when their file is rewritten (a lead task:
config/ must be edited by one owner while no agent runs). `packets_dol.py --show` prints R4 hints per function.

## Patterns learned in wave 2 (40 packets)

- Placement new is rejected by the check compiler (error 10248): call the ctor by its exact symbol
  (`extern "C" void __ct__12K3D_rendererFUl(void*, unsigned long);`) and store vptr/fields by hand.
- Templates mangle correctly: `template<class T,class U,int N> struct TOOvector {...}` used as
  `TOOvector<K3D_Sector_Link,unsigned long,0>` gives `RemoveAt__33TOOvector<15K3D_Sector_Link,Ul,0>FUl`.
- A class `operator delete` written inline as `{ fn_800403C4(lbl_804A807C, p); }` (K3D heap free) reproduces
  deleting destructors exactly.
- Switches: <= ~6 sparse cases compile to a compare chain; with a jump table the block layout follows the
  order of the case BODIES in the source, not the labels.
- Mangled parameter types must match exactly (`Ui` unsigned int vs `Ul` unsigned long; a missing `C` = non-const).
- Bool-like arguments: `unsigned char` gives `clrlwi 24`, `bool` does not.
- K3D render root `lbl_8054E178` (K3D_S): reload it after each call as the target does; cache it in a local only
  across stores without calls.
- Script-VM pop helpers: `fn_8007E2C0` = SCR_Pop_i32; pointer stack `lbl_8054DE1C`, count `lbl_8054DE24`.
- Two pops into two locals: declaring the variable that receives the FIRST pop LAST gives the target registers.
Raw notes: `build/tmp/lead/w2_notes.md`.

## Patterns learned in the Opus follow-ups (waves 3-4)

- Script-VM handle prologue (`lbl_8054DDF0+0x2380C`, about 15 files were stuck at 84-88% on it):
  `fn_80076DE4` is R4's ViD::po_ModifierGetByType. Declare it as
  `unsigned long fn_80076DE4(void* vid, void* table, unsigned short type, unsigned long index)` (older files have
  the last two swapped) and call it with `(v & 0xffff0000) >> 17` as type and `(unsigned short)((v & 0xffff) >> 1)`
  as index. Keep a local `char* s_ = ctx + 0x20000`, read v and the +0x3804 table base through `s_`, and write the
  result back through the global in each branch. Full example: `src/LyN/render/render_801ABEE8.cpp`.
- Pointer-stack push in natural form: `*(T*)(DE18 + DE20) = v; ((void**)DE1C)[DE24++] = DE18 + DE20; DE20 += 4;`.
- Float min/max: `(float)__fsel(a - b, b, a)` (fsel + frsp).
- `psq_l f1,0(r3)` copies: use a `register float* m = src;` pointer; f-register order follows the declaration
  order of the `register float` locals.
- No-op bitfield re-store (`lwz; srwi; rlwimi; stw` right after a `|=`): `n->bits.flags &= 0x3FFFFFFF;` through a
  local node pointer. A no-op `clrrwi r0,r0,0` on a plain word = inline `f |= set; f &= ~clr;` with clr = 0.
- Size computed before the heap entry call (`fn_80007368`): write the allocation as an inline wrapper.
- TOOvector::bFindRemove = `for (p = data; p <= last; p++)` with p declared before last (ctr loop).
- `x += 0.01f` and `x = x + 0.01f` give different fadds operand order; `e[++e[8]] = v` avoids a reload.
- Struct copies: only-scalar structs get an out-of-line `__as__`; a struct with an array member copies inline.
- Virtual calls need a real class with virtual methods (a cast function pointer schedules the vtable load
  differently). `&self->sub` passed to several calls is recomputed (`addi`) each time, not kept in a register.
Raw notes: `build/tmp/lead/f2_notes.md`, `build/tmp/lead/f4_notes.md`.

## Patterns learned in the near-miss sweep (2026-12-19)

Try these first on a function whose diff is "same instructions, other registers or order":

- **Float constants: literals, not `extern float lbl_...`.** An extern is aliasable memory: its load cannot move
  above a store and is reloaded in every loop iteration. A literal (`0.0f`, `1.0f`, `255.0f`) is hoisted like in
  the target. Replace per function and compare (a few functions score higher with the extern).
- **Virtual calls: a real class.** `lwz r12,0(r3); lwz r12,off(r12); bctrl` needs a dummy class with filler
  virtuals (slot N at `8 + 4*N`); a cast function pointer loads the vptr into r4/r5. A vptr at +4 or +0xC is a
  class with a non-virtual base holding the leading data words, followed by the virtuals.
- **High or repeated member addresses: real members.** A field above 0x7FFF, or `&self->member` passed to
  several calls, is recomputed (`addis` / `addi`) at every use when it is a real data member of a struct with
  `char pad[...]` in front. `(char*)self + off`, offset macros and inline accessors get CSE'd into a saved
  register (one more GPR, larger frame).
- **Inlining.** An `inline` helper that contains an `if` is not inlined (weak copy + `bl`), early return or not.
  When the target shows it inlined (each copy has its own `fctiwz` stack slot), use
  `inline __attribute__((always_inline))`, one level only (a forced-inline helper called from another one is
  not inlined). A constructor of a class whose BASE has a destructor is never auto-inlined: put
  `#pragma push` / `#pragma always_inline on` / `#pragma pop` around the caller.
- **Registers follow declarations.** Callee-saved GPRs and FPRs are handed out in declaration order: declare all
  locals at the top in the target's order, then assign. Mirrored FPRs (f24..f31 reversed): declare the floats in
  reverse order and assign in source order. Loop with two inductions: `unsigned long off, i;` declared before,
  then `for (i = 0, off = 0; ...)`; declaration order and initialisation order each decide one thing.
- **Stack slots.** Scalars in memory go downward in declaration order (first declared = highest address);
  structs and arrays sit above all scalars. Two out-params that share a slot between the branches of an `if` are
  declared at function scope. `const long v = f;` for a value passed by `const long&` and used after the call
  keeps it in a saved register with the store at the assignment.
- **Reloads.** If the target reloads a global or a pointer after a call, write the access again instead of
  caching it; `x = f(..., p->q, ...); p->q = x;` as two statements reloads `p`. If the target shares one load
  between a store and a call, copy the global into a local first.
- **Clamps and selects.** `a <= b ? a : b` gives `bgt` (the `a > b ? b : a` form gives `ble`);
  `x >= 0 ? x : 0` on a signed long is the branchless `srwi 31; subi 1; and`; `(a - b) / 2.0f` puts the
  difference first in the `fmuls`, `(a - b) * 0.5f` the constant; swapped `fcmpu` operands: try `if (f)`,
  `f != 0.0f` and `0.0f != f`.
- **Bitfields.** `rlwimi` / `extrwi` on a flags word = bitfield members (first member = MSB); `& mask` gives
  `rlwinm` and does not match.
- **Paired-single asm blocks.** Use `register float` locals (f-registers follow declaration order) and never name
  fixed f0-f2 in a block: that keeps the compiler's own floats out of f0-f2 in the whole function. A `psq_l`
  through a `const` pointer is hoisted above earlier stores: drop the `const` when the target keeps the order.
  `MTH_M_VecCopy` hard-codes f0: write your own block when the target copies through f1.
- **Aggregates.** `float m[2][3] = {{0,0,sx},{0,sy,0}};` compiles to a zeroing loop plus the non-zero stores (a
  hand-written loop never matches). A struct with an array member is copied inline (`lwz/lwzu` loop).
- **Runtime helpers.** `bl fn_802A61DC | bl __cvt_fp2unsigned` as the only difference: the helpers are not named
  in the symbol file yet; mark the function `// EQUIVALENT` and move on.
- **Static initialisers** (`__sinit_\File_cpp`) are scored through `tools/sinit_map.json`. They come from real
  global definitions (objects with constructors, non-constant initialisers), not from a hand-written function.
- **64-bit by-value parameters.** A function that takes an `i64_` (two-word struct) by value and stores the low
  word before the high word wants the parameter declared `const i64_`; the mangled name does not change
  (`BIG::ReadFileHeader` 99.6% -> exact; the same applies to the other `i64_` takers in IO and time).
- **Scratch registers** (r4-r12) are handed out lowest-first in declaration order, like the saved ones.
- **Pool allocations.** An inlined pool allocation is `new T` with a forced-inline `T::operator new`
  (OBJ pool: `OBJ_8011341C.cpp`, `ACT_801801E4.cpp`).
- **Heap-owner lookup before `fn_800400DC`** (engine heap `lbl_804A807C`). When the target computes the heap address
  once and shares it between the `0x388` load and the `+id*0x2C+0x3C` owner load, write it in the `IO_80022608.cpp` form:
  `unsigned long* t = fn_802CC540(0); char* heap = lbl_804A807C;`
  `unsigned long k = (t != 0) ? t[*(unsigned long*)(heap + 0x388)] : 0;`
  `p = fn_800400DC(heap, size, *(void**)(heap + k * 0x2C + 0x3C));`
  An `if` with the index pre-set to 0, or an inline wrapper, stays at 81-96% (`fn_80190D94` in `EVE_8018EC5C.cpp`).
- **Float tests and updates.** `if (d)` on a float (not `d != 0.0f`) swaps the `fcmpu` operands; `x += 1.0f` puts the
  value first in `fadds`, `x = x + 1.0f` put the constant first.
- **Asm blocks naming f0-f7** push every compiler float of the function above them: use `register float` locals
  instead (not named v0-v7, which clash with the assembler's vector registers).
- **Struct locals** are laid out in declaration order, the first declared at the highest stack address.
- **Loops over records**: index an array of structs (`tab[i].field`) rather than walking a byte offset
  (`TXG_800FEBA8.cpp`).
- **Symbol-table cases, not source problems.** A function that already compiles to the target's instructions but is
  4 bytes longer than its symbol (the next symbol is a 4-byte `blr`), one that differs only by a vtable or data label
  name, or a static initialiser merged with a following inline constructor: leave the source alone and report it.
- **Script-native handle lookup.** Natives stuck at 90-92% on the prologue that reads `lbl_8054DDF0` + 0x2380C and calls
  `fn_80076DE4` need `extern void* lbl_8054DDF0, lbl_8054DD84` (not `char*`) and
  `unsigned long fn_80076DE4(void* universe, void* table, unsigned short type, unsigned long index)`; the macro body is in
  `render_801ABEE8.cpp` and `VIS_8010A178.cpp`. An `unsigned long` type parameter gives the other `addis` register and the
  other shift/mask order (`VIS_80109354.cpp`: 4 -> 22 of 22 exact from this declaration).
- **Range tests** that the target keeps as two signed compares: constant on the left (`'A' <= c && 'Z' >= c`).

Per-packet notes of this sweep: `build/tmp/lead/notes/`.
