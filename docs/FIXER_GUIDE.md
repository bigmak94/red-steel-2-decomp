# Fixer agent guide (second pass over near-miss functions)

You improve functions that the first pass left `// NONMATCHING`. You are given a batch: a few source
files and, for each, the non-matching functions with their current score.

Rules:
1. Read `docs/DISCOVERIES.md` completely first. The recipes most likely to fix near-misses:
   - **stack-slot order of vector/object locals** -> inline wrapper functions for engine out-pointer calls
     (top of DISCOVERIES), or pass call results straight into the argument list.
   - **one `bne`/`beq` off after `fcmpo` + `cror`** -> the goto-polarity table in DISCOVERIES (the
     condition was inverted; this is a real logic bug, fix it).
   - **StaticInit base register computed late** -> `#pragma push / opt_propagation off / pop` around it.
   - **Action_GetNextState / MSGLIB_* / per-class templates** -> copy the matching reference version.
   - **universe table with offset > 0x7FFF** -> array index on a `long*` base.
   - **struct copy loop (lwzu/stwu)** -> real struct layout + compiler-generated copy.
   - **register allocation only** -> declaration order, uninitialised declaration then assignment,
     compound assignment (`x *= k`), re-reading a member instead of caching it.
2. Before editing a file, run `python tools/fmatch.py check <file> -q > build/tmp/fix_<name>_before.txt`
   and count the `[OK]` lines. After your edits, the `[OK]` count of the whole file must NOT go down
   (helpers moving or pragmas can break neighbours). If it does, revert that change.
3. At most ~5 attempts per function. Keep a change only if that function's score goes up and nothing
   else in the file gets worse. Update or remove its `// NONMATCHING: x%` comment.
4. Only edit the files in your batch. Scratch files go to `build/tmp/fix_<batch>/`. Never create
   stub bodies, never delete a function. Do not spawn subagents.
5. Report: per function, before% -> after%, and any new generic trick (one line each).

Additions (from the first fixer batches):
- FIRST check every diff for a different CALL TARGET name (e.g. original `COB_CrossableSet_C__FP3COBll`, ours
  `...FP3OBJll`): declare the engine function with the pointer types shown in the original's mangled name
  (forward-declare `struct COB;` etc.). This is the cheapest fix and is often the whole difference.
- Work through EVERY function in your batch (spend ~5 attempts each, cheapest recipes first), then report.
- Files from the first ~60 packets were written BEFORE classgen existed (flattened/hand-made classes). For
  those, replacing the hand class with `python tools/classgen.py <Class>` output (plus `#include
  "ai2cpp/interfaces.h"`, ctor `: Base(scr)`, renaming members to classgen's offset names) fixed several
  ctor/dtor/Create functions at once (fixer batch 0: P0001 +5, P0003 +4).
- Prefer the declaration form `vector c(x,y,z);` over declare-then-assign (removes `__as__` calls).
- Fixer batch 9: an object-returning helper `object o; o.m_handle = h; return o;` adds a default-ctor zero store;
  replacing it with the `ObjFromHandle : object` handle-ctor struct fixed FIVE functions in one file. Check
  each file's local object helpers first.
- Fixer batch 14: swapped `cmplw` operands when comparing a call result against a global -> assign the call
  result to a local first (`unsigned long t = f(); if (t == g)`). Zero store before a loop reusing the loop
  register -> declare `long off = 0;` before the store and store `off`.
- Packet P0413: `SCR_CreateSignal` returns its struct through a hidden pointer; calling it through a cast to
  `void(*)(SCR_tt_Signal_*, SCR*, char*, fn)` removes an extra copy.
- Fixer batch 12: object-producing engine calls used as arguments should stay INLINE in the call expression
  (`f(ObjMe(), ...)` with an `ObjFromHandle` helper); a named object local gave 76-90%, inline gave [OK] for
  three functions. `if (n == 0) {A} else {B}` vs `if (n != 0) {B} else {A}` changes block placement: match it.
- Fixer batch 16: two induction variables (`i`, `off`): declare `long off = 0; long i = 0;` before the loop and
  write `for (; i < n; i++, off += 4)`. Reuse a named local after a call instead of re-reading the member.
- Fixer batch 19: a debug string with its own `lbl_1_rodata_XXXX` label: `static char lbl_1_rodata_XXXX[] = "...";`.
- Fixer batch 11: when the original call mangles `P14MTH_tt_Vector3`, cast at the call site
  (`(MTH_tt_Vector3*)&v`) and declare the matching overload. Removing a `vector +=` can drop an [OK]
  `__apl__6vectorFRC6vector` entry; keep it emitted with a tiny helper that uses `+=`.
- Fixer batch 22 (+6 OK): MANY near-misses are inverted float guards (real logic bugs). With `cror eq,lt,eq` +
  `bne L`, the fall-through is the `a <= b` side: `if (!(a <= b)) goto L;`. Check every float guard against the
  goto-polarity table before anything else. A return block placed before the body:
  `if (c) goto BODY; RET: return 1; BODY: ...`.
- Fixer batch 23: several string literals addressed from one `lbl_*_rodata` base -> one `static char blob[N]`
  built from `fmatch.py data <label>` bytes (see build/tmp/fix_b023/blob.py), pass `blob + 0xNN`.
- Fixer batch 18: look for MISSING statements first (a store in a true branch that ours never emits; the
  original is larger than ours). An extra `addi r3,rN,8` before a vcall means our declaration returns `vector`
  but the callee is `void`: check the callee's asm. `x += k * y` (compound) can differ from `x = x + k*y`.
- Fixer batch 17 (+6 OK): `*(volatile float*)&x.z` / `*(volatile long*)&o` forces a reload the original
  does (stops CSE). Debug strings: raw newlines in a literal -> `\n`; backslashes need `\`. An early `return`
  inside the context guard duplicates the PopContext like the original. `goto` to a late default block makes a
  fallback return emitted first.
- Fixer batch 30: `x = x & ~bit;` -> `andc`; `x &= ~bit;` -> `nor`+`and` (pick the one the target shows).
  Fail paths as plain `return;` (not `goto END`) reproduce duplicated PopContexts. A wrong call target or
  wrong vtable slot is a correctness bug: KEEP the correct call even if the score stays flat.
- Fixer batch 21 (+4 OK): index-first address `base + (off + idx*4)` emits `add r3,r0,r3`; the original's
  `add r3,r3,r0` comes from `*(long*)((char*)m_initVars + idx*4 + 0x7a8)` (base, index, then displacement).
  Return a value from inside the guard as `{ long rv = 1; return rv; }`. A `-1` test compiled as
  `addis/cmplwi` is `(unsigned long)x != 0xffffffffUL`. Rename statics to the original's `lbl_1_bss_XXX`.
- Fixer batch 27: drop named vector intermediates when the original has no stack slot for them; assign the
  inline-wrapper result straight into the target expression.
- Fixer batch 43: `if (a == 1 || a == 2)` compiles to an unsigned range check; if the original compares each
  value separately with duplicated bodies, write `switch (a) { case 1: ...; break; case 2: ...; break; }`.
- Fixer batches 34/35/36/37: an empty `case N:` is folded away; give it a no-op body (`f = 0.0f;`) to keep its
  compare. `T x = 0; if (c) x = call();` instead of a ternary. Re-read a field after a call instead of caching
  it when the original reloads. Stack array element access as a struct array (`s->stack[i].id`) gives `lwzx`.
  Pass a named vector directly (not `vector(e)`, which adds a copy). Local `S_DamageContext` copies with
  arrays -> use `ai2cpp/damage.h` (a lead agent is migrating these).
- Fixer batch 40 (+2 OK): drop a cached `char* vv = (char*)m_vars;` and write `(char*)m_vars + off` inline when
  the base register differs. A dummy-vtable class only reproduces `lwz r12,0(rX)`; for a vptr at +4
  (`lwz r12,4(r3)`) try a wrapper `struct W { long pad; VDummy d; };` and call `((W*)p)->d.fN()` (untested).
- Batches 58/62/63: check literal VALUES (`lis 0x1a; subi 1` = 0x19FFFF, not 0x19). Negated flag
  `return !p` with p = (x != 0) -> `return 1 - p;` (subfic). `(unsigned long)` casts give `cmplw`. Locals
  assigned only in switch cases: declare uninitialised. MSGLIB_ParseMessage: use the P0343 reference shape.
- Batch 61: constants with a wrong high half (`0x1005d` where the asm has `lis 0x1000` -> `0x1000005d`) are real
  bugs; compare every `lis`/`addi` constant pair against the source literal. Rename string blobs to the
  original `lbl_1_rodata_XXXX` (helped in several files, hurt once - always measure). Batch 55: signed `x / 4`
  -> `srawi`+`addze`; merged fail-return blocks via one `goto FAIL` label.
- Batches 56/57 (+8 OK): by-value struct argument built with the out-of-line copy ctor ->
  `f(S_X(*(S_X*)(...)))` inline (a named local adds a copy). Ternary returns compile to branches in the
  target: write if/else. Check a missing `SCR2CPP_Context ctx(m_scr);` (whole function off by its push/pop).
  Re-read a handle from m_vars at each use when the original reloads it.
- Batches 66/73: loop with counter+offset: `long off; long k = 0; off = 0; for (; k < n; k++, off += s)` emits
  the counter's `li` first. Named vector locals get stack slots in REVERSE declaration order. `x * 0x10101`
  vs `(x<<16)+(x<<8)+x`: match the target's shift form. Hoist a debug-blob pointer before the context ctor.
- Batch 77: a named native-object pointer local (`mgr = (T*)SCR_go_GetNativeObject(...)`) is evaluated before
  argument copies; inline the lookup as the call's `this` expression to match the original order. Don't copy a
  Matrix44 before passing it (adds a 0x40 frame slot).
- Batch 68 (+6 OK in one file): offset MACROS like `EMI(T, 0xNN + i*4)` put the index before the base
  (`add rX,r0,rY` mismatch). Write `*(T*)((char*)m_initVars + i*4 + 0xNN)` (or base + off + 0xNN for
  stores) - check which order the target's `add` uses. `vector d = a - b;` (init form) avoids `__as__`.
- Round 2: a constant `lis rX,0xb` with NO following addi is 0xb0000 (not 0xb0001). Copy-constructed struct
  kept by pointer: `S_DamageContext* cp = &S_DamageContext(expr); f(*cp);` keeps the ctor's r3 (warning 10142
  is accepted). `if/else if` chains on a small state -> `switch` with `default`. Missing trailing `return N;`
  shows as a missing `li r3,N`. Early files: replace hand classes with `tools/classgen.py` chains (P0006 +11).
- Round 2 batch 10: `neg/andc/srwi` = signed `x > 0` (not `!= 0`, which is `subic/subfe`) - a real logic
  bug when wrong. A default-constructed struct with an `object` first member emits a zero store the original
  lacks: use `unsigned long raw[N]; S_X& s = *(S_X*)raw;`.
- Round 2 batches 14/15: check vector components (.y vs .z; Z is up) and float CONSTANT values (decode
  `@F_xxxxxxxx` - the % score ignores float-label names, so a wrong float constant does not lower the %, but
  [OK] compares the constant BYTES and stays blocked; it is also a real bug). Vector local copy-initialised from a member: declare it inside the block that uses it.
- Round 2 batch 5 (+23 OK): a hand-written class chain that skips an intermediate class (e.g. missing
  RS2_Enemy between RS2_Enemy_libs and RS2_EnemyPuppet) gives wrong vbase offsets -> every ctor/dtor/thunk
  off. Replace with `tools/classgen.py <MostDerived>` output and add `Cls::~Cls() {}` for chain classes whose
  `__dt__` is expected in this file. Missing `@N@12@...` thunks in a packet are the symptom.
- `build/tmp/lead/inversions.txt` (tools/find_branch_inversions.py) lists near-miss functions whose diff has a
  conditional branch of the OPPOSITE sense (bne vs beq, blt vs bge...). Each is either an inverted condition
  (real logic bug: fix it with the goto-polarity table) or swapped then/else block placement (layout: swap
  the bodies and negate the condition). Resolve these first; they are usually worth several %.
- Round 2 batch 27: a handle used as a native object must go through `SCR_go_GetNativeObject(h)` before the
  member call (a direct cast is a logic bug). `fmatch` may print "100.0%" without [OK] for 99.95%+ - read the
  diff markers.
- Round 2 batch 31: `a * k - c` fused into `fmsubs` where the target has `fmuls`+`fsubs` -> split into two
  statements. Empty wide string `(unsigned short*)""` addressed via a label -> `static unsigned short
  lbl_1_rodata_XXXX[2] = {0,0};` (a `char[]` gives 100% but not [OK]).
- `tools/strlabels.py` (CAUTION: re-check the file compiles after use; it mangled a preceding `// NONMATCHING` line once) (from round 2 batch 43): maps a function's string literals to the target's
  `lbl_1_rodata_XXXX` labels by order of first use; then declare `static char lbl_1_rodata_XXXX[] = "...";`.
- Never cache `CheckPoint_LIB* cp = this;` - call `((CheckPoint_LIB*)this)->M(...)` directly.
- Round 2 batch 33: check a debug blob's initializer LENGTH against `fmatch.py data <label>` (one was cut short,
  dropping a string). By-value `object` copied from a pointer member without the out-of-line copy ctor: call
  through a cast `((R(*)(SCR*, POD))Fn)(scr, *(POD*)&member)` with a same-size POD struct.
- Native object with vptr at +4 (`lwz r12,4(r3)`): call through the raw cast
  `((R(*)(void*, ...))((*(void***)((char*)o + 4))[slot/4]))(o, ...)` and VERIFY the slot against the asm; a
  dummy class gives slot (k+2)*4 only when the vptr is at +0. Never `sed -i` a CRLF file (converts to LF).
- Round 2 batch 78: `Cast_Damage_LIB` etc. are virtuals on `SCR2CPP_BaseModel` (vtable +8): an extra
  `lwz r12,8(r12)` before an interface member call = `((SCR2CPP_BaseModel*)SCR_go_GetNativeObject(p))->
  Cast_Damage_LIB()->Method(...)`.
- `tools/autoperm.py --files X.cpp --min 90 --jobs 3` (round 4): mechanical source permuter (statement swaps,
  declaration moves, single-use local inlining, const locals, if/else inversion). Writes back exact matches
  only. Cheap: run it on each of your files after your manual pass, and do not edit the file while it runs.
