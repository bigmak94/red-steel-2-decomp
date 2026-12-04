# Shared discoveries (from agent reports; not all verified project-wide)

Read this before starting: it saves you time. Declare these locally in your file as needed.

## !!! Vector/object local STACK-SLOT ORDER: use inline wrapper functions (lead-verified, fixes the 99.x% cases)
The original script code calls engine APIs that fill an out-pointer (`OBJ_PosGet_C(o, &v)`,
`MTH_VecNormalize_C(&a, &r)`, `MTH_VecAngle_C(&a, &b, &c)` ...) through small INLINE helper functions
that return by value. CodeWarrior gives the locals of inlined helpers stack slots AFTER (below) all the
caller's own named locals, in source order of the call sites. So if the original's slots look
"out of declaration order", write the out-pointer calls through inline wrappers:
```cpp
inline vector PosOf(OBJ* o) { vector r; OBJ_PosGet_C(o, &r); return r; }
inline vector Normed(vector& a) { vector r; MTH_VecNormalize_C(&a, &r); return r; }
inline float AngleOf(vector& a, vector& b, const vector& c) { return MTH_VecAngle_C(&a, &b, (MTH_tt_Vector3*)&c); }
...
    vector d = PosOf(SCR_MainActorGet_C(0)) - PosOf(m_obj);   // was: vector mine; OBJ_PosGet_C(m_obj,&mine); ...
    if (...) { d.z = 0.0f; d = Normed(d); } else { d = v; }
    float ang = AngleOf(d, v, vector(0.0f, 0.0f, 1.0f));
```
This took Enemy_SetMoveSight (P0236) from 99.0% to 100% with no other change. Rule of thumb: a named
local of the original = a variable the script declared; every vector that is only filled by an engine call
and then used once is a wrapper's return value. Define the wrappers (any names) BEFORE the functions
that use them so they inline. Try this first for every "stack slot order of local vectors" mismatch.

## Struct layouts
- `S_DamageContext` (0x74 bytes, passed by value to Actor_TakeDamage): 12 words (0x00-0x2F),
  4 floats (0x30-0x3F), `vector` at 0x40 / 0x4C / 0x58, float 0x64, words 0x68 / 0x6C, `result` 0x70.
  In RS2_Actor_libs `m_initVars`: Out context at +0x24, In context at +0x98. (P0017)
  **Use `#include "ai2cpp/damage.h"`** (lead-verified): its struct (scalar members, `object` first) makes the
  generated copy ctor `__ct__15S_DamageContextFRC15S_DamageContext` match 100%, and passing by value then
  calls it out of line exactly like the ~30 original call sites. `char raw[0x74]` or arrays do NOT match.
- `RS2_Mover_vars` (RS2_Mover_libs::m_vars): keys[16] at 0x21C, act handle 0x368, counters 0x3A0/0x3A4/0x3A8,
  0x3B0, 0x3BC, 0x3C0, float speed 0x3C8, flag 0xE4. (P0005)

## Class layouts
- Interface virtual bases can be inherited through a parent `_libs` class (e.g. Damage_LIB via
  RS2_Actor_libs for RS2_Actor_Enhanced_libs): do not redeclare them in the derived class then.
- RS2_Action_Template_libs: non-virtual part 0x28 (vptr +4, data 0x8-0x27); Action `_libs` classes add
  0x10 of fields at 0x28-0x37; model classes own fields 0x38-0x40, Root at 0x44, sizeof 0x4C. (P0015)

## Techniques
- A helper function defined EARLIER in the same file gets inlined into later callers. If the original
  calls it (`bl`), define the helper AFTER its callers in the file.
- Keep functions in packet (address) order otherwise: it affects constant numbering/pooling.
- A Cast_*_LIB override keeps the base's pointer return type even when its body is a bare `blr`.
- Do NOT re-list a virtual base that a parent class already inherits (e.g. CheckPoint_LIB in both
  RS2_Tutorial_libs and RS2_Tutorial_Door_Dynamite_libs): CodeWarrior then adds a second vbptr and
  every offset shifts. Only list interfaces the class introduces itself (check with `vtable`). (P0018)
- Inheritance chain (from vtables): RS2_Actor_libs (Damage_LIB, own size 0x30) -> RS2_Actor (Message_LIB)
  -> RS2_Trigger_Base_libs -> RS2_Trigger_Base -> RS2_Trigger_Receiver_libs (CheckPoint_LIB)
  -> RS2_Trigger_Receiver (sizeof 0xB0). Model classes usually derive from their _libs, which derive from
  another script's model class. (P0008)
- `SCR_tt_Trigger_` is a 0xE0-byte record (interfaces.h only forward-declares it). (P0008)
- vtable pointer = address of the vtable symbol; first virtual function at +8. (P0008)

## Interface return types (verified, already in interfaces.h)
- Actor_CheckpointPersistancy / Actor_GetValidKey / QuestIngredient_ManageInputTrigger return long;
  MSGLIB_ParseMessage returns void. Overrides must use the same return type.

## More techniques (wave 2)
- Virtual call `lwz r12, 0x4(r3) ; lwz r12, N(r12) ; mtctr r12 ; bctrl`: the slot is line N/4 of the
  `fmatch.py vtable <Class>` listing counting from 0 (the two header words are lines 0 and 1).
  Declare the virtual functions in that exact order so calls get the right offset.
- `SCR_CreateSignal(SCR*, char*, long(*)(void*, ViD_tt_Stock_&))` returns `SCR_tt_Signal_` through a hidden
  pointer. **SCR_tt_Signal_ is 0x54 bytes** (lead-verified, +7 matches): declare
  `struct SCR_tt_Signal_ { long a, b, c; char pad[0x54 - 12]; };`. A 12-byte struct gives a 0x30 frame
  where the original has 0x70. Matching call form (P0011):
  `SCR_tt_Signal_ sig; ((long (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(&sig, m_scr, name, &Class::TRIGGER_Func);`
- Global managers are reached via `SCR_go_GetUniverseInit()` + offset (e.g. +0x13e90 Sfx manager,
  +0x13eac gun trail manager, +0x13e74 SCR*). (P0009/P0011)
- Mangled names of helpers tell their class: EnemyManager_* -> RS2_EnemyManager_libs, PawnPlr_* ->
  RS2_Pawn_Player_libs, PC_* -> RS2_PlayerController_libs, Hud_* -> RS2_Hud_libs. Use `fmatch.py find`.
- Empty functions defined before a caller get inlined: define empty helpers (StaticInit/Init that are
  `bl`/`b` targets) AFTER their callers.
- Predicates whose asm branches to `li r3,1` / `li r3,0` need `if (cond) return 1; return 0;` — a
  branchless `return a == b;` compiles differently. (P0035)
- `SCR_ObjMe_C()` returns a scalar handle in r3 (declare `long SCR_ObjMe_C();`), not `object`. (P0021)
- Player access chain: `SCR_go_GetNativeObject(OBJ_MDFGet_C(SCR_MainActorGet_C(0),0,0))` then
  RS2_Pawn_Player_libs methods (e.g. PawnPlr_GetController). (P0035)
- Only declare a function `virtual` if it appears in `fmatch.py vtable <Class>`.
- Merged return blocks: when several branches jump to the same `li r3,N ; b end`, a plain if/return
  chain won't match; use `switch` with grouped cases, or goto labels (`g1: return 1;`). (P0036)
- Big classes (e.g. RS2_Enemy_libs, 444 vtable slots): declare ALL vtable slots in order so virtual call
  offsets are right; non-vtable methods are non-virtual. (P0036)

## Open problems (don't spend long on these; mark NONMATCHING)
- By-value `S_DamageContext` argument copies (Actor_TakeDamage & co.): the original copies it member by
  member INLINE (all lwz/lfs then all stw/stfs). Our compiler (-O4,s) emits either a block-copy loop (POD
  struct) or an out-of-line `__ct__15S_DamageContextFRC15S_DamageContext` call (struct with an `object`
  member). Lead-tested: no pragma / compiler version inlines it; only speed optimisation does, which breaks
  everything else. Don't spend attempts on this: write the logic correctly and mark NONMATCHING.
  Lead note: the inline form is exactly what `#pragma always_inline on` produces, but that pragma must stay
  on until the end of the file and then inlines every other helper too, so it is not usable. Only ~5
  functions have the inline copy (DV_DealDamage, TExec_GiveDamage, ...); the out-of-line call is the common case.
  PARTIAL FIX (P0194): for an assignment of a whole S_DamageContext into a member (e.g. `m_initVars+0x28`),
  writing every field out explicitly (`d.w0 = s.w0; ... d.f0 = s.f0; ...`) matches the unrolled copy
  (PlrPower_Earthquake_Launch 100%). A copy ctor DECLARED without a body gives the out-of-line `bl __ct__...`
  form exactly when the asm shows that call. For the by-value argument case, one quick try with an explicit
  field-by-field local copy is worth it, then move on.
- Some functions address several debug string literals through ONE base (`lis/addi lbl_1_rodata_XXX` then
  offsets). Our compiler gives each literal its own base. `-str pool`, `pool_strings` tried: no fix.
  WORKAROUND that matches (P0095): one static char blob with the strings at the exact offsets
  (`static const char sb[] = "first\0second...";` padded with `\0` so each string sits at its asm
  offset from the label) and pass `sb + 0xNN`. `fmatch.py data <label>` now ends with a RAW hex/ascii
  dump that continues past the label: dtk sometimes splits the string pool into fake `@F_` float
  objects, so read the strings from the raw dump. Gains of 75% -> 99% reported (P0095, P0119).
- Call arguments are evaluated RIGHT TO LEFT. Passing by-value `vector`/`object` temporaries inline in
  the call (e.g. `f(..., vector(0,0,0), object(), ...)`) reproduces the original temp/stack layout;
  hoisting them into named locals usually does not. (P0042, P0041, P0034)
- ctor/dtor of deep classes (RS2_Enemy_libs etc.) only match with the REAL parent chain: use
  `tools/classgen.py <Class>` instead of a flat class.
- Returning an `object` field: `return *(object*)&m_vars->field;` matches; a named `object r; r.m_handle=..;
  return r;` adds the default-ctor store. `object x;` always runs the default ctor (stores 0). (P0056)

## SOLVED: `SCR_ObjMe_C()` passed as an `object` argument (verified 100%, P0053 OnDestroy)
Symptom: target does `bl SCR_ObjMe_C ; stw r3, 0x8(r1)` immediately (store straight into the argument
slot), yours keeps r3 in a register and stores later. Fix: build the object INSIDE the call argument
with a local converting helper (do NOT add constructors to `object` in scr2cpp.h):
```cpp
long SCR_ObjMe_C();
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }
...
((RS2_PlayerController_libs*)SCR_go_GetNativeObject(...))->PC_UnregisterNearIngredient(ObjMe());
```
(Arguments are evaluated before the `this` expression, so the object pointer call comes after.)
- Float compares: `if (a <= b)` emits `cror`; to get a plain `ble`/`bge` write `if (!(a > b))` /
  `if (!(a < b))`. (P0060)
- Early `return` inside a context-guarded function: the original jumps to one shared epilogue; use
  `goto END;` ... `END: ;` (P0050)
- Decode float constants before assuming a logic difference (`@F_cdcc4c3e` = 0.2f). (P0050)

## `*_StaticInit` writing a block of statics through one base register (lead-verified, 94% vs ~60%)
Pattern: `lis rX, lbl_1_bss_NN@ha ; ... addi r30, rX, lbl_1_bss_NN@l ; stw .., 0x10(r30) ; stw .., 0xc(r30) ...`.
RULE: if the asm uses ONE label + offsets -> one aggregate (struct/array) with that label name. If the asm
references DISTINCT labels (`lbl_1_bss_508`, `lbl_1_bss_50C`...) -> separate `static` variables named exactly
like the labels (P0140). Mixing them up breaks the callers.
The statics are ONE aggregate defined in the file (not separate `extern`s, not separate statics):
```cpp
struct WeaponStatics { object o0; object o1; unsigned long k8; unsigned long kC; unsigned long k10; };
static WeaponStatics s;     // (a `static void* s[5];` array gives the same code)
void RS2_Weapon_libs::Weapon_Functions_StaticInit() {
    s.k10 = 0x7e305fea; s.kC = 0x073001d0; s.k8 = 0x100004cd;
    s.o1.m_handle = LOA_pt_KeySearchRealAddress(0x84303226, 0);
    s.o0.m_handle = LOA_pt_KeySearchRealAddress(0x8430322a, 0);
}
```
Remaining known diff: the store to offset 0 uses `s@l(rHi)` instead of `0x0(r30)` (+1 saved reg). Mark
NONMATCHING if that is all that's left.
- Copy `SCR_tt_StringID_` field by field (`id`, `id2`); struct assignment emits an `__as__` call the
  original doesn't have. Same for `vector` differences: compute componentwise when the original has no
  `__mi__` call. (P0081)
- Reload `m_vars`/`m_initVars` at each use instead of caching them in locals. (P0081, P0097)

## Float compare -> source mapping (lead-verified by compiling every form)
Read it as: `fcmpo cr0, fA, fB` then a branch that JUMPS OVER the body when the condition is FALSE.
| asm after `fcmpo fA, fB`          | write (body = the code right after the branch) |
|-----------------------------------|------------------------------------------------|
| `cror eq, lt, eq` + `bne L`       | `if (a <= b) { body }`                         |
| `cror eq, gt, eq` + `bne L`       | `if (a >= b) { body }`                         |
| `ble L`                           | `if (a > b)  { body }`                         |
| `bge L`                           | `if (a < b)  { body }`                         |
| `bne L`                           | `if (a == b) { body }`                         |
| `beq L`                           | `if (a != b) { body }`                         |
| `cror eq, lt, eq` + `beq L`       | `if (!(a <= b)) { body }`                      |
| `cror eq, gt, eq` + `beq L`       | `if (!(a >= b)) { body }`                      |
| `bgt L`                           | `if (!(a > b)) { body }`                       |
| `blt L`                           | `if (!(a < b)) { body }`                       |
**When the branch jumps TO a label you write as `goto L` (not over a body)** the condition is the branch
condition itself, NOT the table's body condition:
| asm                               | write                              |
|-----------------------------------|------------------------------------|
| `cror eq, gt, eq` + `bne L`       | `if (!(a >= b)) goto L;`           |
| `cror eq, gt, eq` + `beq L`       | `if (a >= b) goto L;`              |
| `cror eq, lt, eq` + `bne L`       | `if (!(a <= b)) goto L;`           |
| `cror eq, lt, eq` + `beq L`       | `if (a <= b) goto L;`              |
| `bgt L` / `blt L` / `bge L` / `ble L` | `if (a > b)` / `<` / `!(a < b)` / `!(a > b)` `goto L;` |
Several "one bne/beq off at 99.9%" functions were exactly this (P0394 Action_bUpdate fixed by the lead).
`a` = fA (first fcmp operand), `b` = fB. If the code right after the branch is the ELSE part (the body is
at L), write the negated condition. Several agents "found the table inverted": in every case the
fall-through was the else-part. Trust the table, then check which block falls through.

## vector operators are NOT inlined (lead-verified several times) - write what the asm shows
Our compiler, like the original, emits real calls for the vector helpers. Match the asm literally:
- `bl __ct__6vectorFfff` -> `vector(x, y, z)` temporary/initialisation
- `bl __as__6vectorFRC6vector` -> an ASSIGNMENT `a = b;` (declare `vector a;` first). `vector a = b;` (copy-init)
  emits NO call; neither does a field-by-field copy.
- `bl __mi__6vectorCFRC6vector` / `__pl__` -> `a - b` / `a + b`; `bl __ml__FRC6vectorf` -> `v * f` (vector_ops.h)
- no call, inline lfs/stfs -> write the components by hand (`a.x = b.x; ...`).
If you see a mismatch around these calls, it is the SOURCE form, not inlining. Don't use #pragma dont_inline.

- **Direct `bl` to a virtual method**: when the asm calls a (base-class) virtual with a plain `bl`
  instead of through the vtable, write the call qualified: `RS2_Enemy_libs::Enemy_GetAnimEntry(idx)`.
  Unqualified calls always go through the vtable. (P0188)
- **Debug-string blob**: `DBG_TraceString_C` takes `char*` (not `const char*`), otherwise the mangled
  name differs. (P0179)
- classgen now treats a function as `void` when nothing is moved into r3/f1 after the final
  `SCR2CPP_PopContext` call (it previously misread loop code as a `long` return).
- **Early `return` inside the context guard** duplicates the `SCR2CPP_PopContext` epilogue. If the asm
  has a single PopContext exit, use nested `if`s that fall through to one exit. (P0185)
- **Local `object X[10];`** emits a zero-init loop (default ctor); use it when the asm shows that loop.
  Taking a pointer to a static (`unsigned long* K = (unsigned long*)&lbl;`) once at the top of the
  function, before the context push, can fix base-register scheduling. (P0185)
- **Value returned from inside the context guard**: if the asm pops the context *before* moving the
  value into r3 on each path, write `{ long rv = expr; return rv; }` per path; a bare `return expr;`
  can merge into one shared epilogue. An `object` accessor matches as `return *(object*)&field;`.
- **Implicit copy-assign (`__as__`) of a plain struct** is emitted only when odr-used: declare
  `operator=` without a body in the class file that calls it, and in the struct's own file force
  emission with a tiny helper function that does `a = b;`. (P0178)
- **`vector` init forms**: `vector c = f();` / `vector c(x,y,z);` construct in place (no `__as__`);
  `c = vector(...)` on an existing local emits `__as__`. Pick the form the asm shows. (P0180)
- Static aggregate writes: `unsigned long* p = (unsigned long*)&lbl; p[3] = k;` matched where the
  struct-member form gave 81%. (P0180)
- **`long` virtual override that never sets r3** (base declares `long`): write no `return` statement and
  wrap with `#pragma warning off (10184)`; don't change the return type. (P0193)
- **Repeated identical code blocks in each branch** (the original duplicates a block instead of sharing
  it): a `#define` macro used in both branches reproduced it. (P0199)
- classgen return types were fixed again (void after PopContext, vector via hidden pointer with word stores
  at +8). If a generated type still disagrees with the asm (r3/f1 unused by callers), trust the asm.
- **`goto` over an initialised local is a compile error**: declare the local without an initialiser at
  the top (`vector v; ... v = ...` only if the asm shows `__as__`, otherwise put the initialised local
  inside its own `{ }` block that the goto does not cross). Prefer that over restructuring into if-nests,
  which changes the block layout. (P0205)
- If a classgen member has the same name as a global API (`ACT_CurPlaySpeedSet_C`), call the global as
  `::ACT_CurPlaySpeedSet_C(...)`. (P0205)
- **`MTH_tt_Matrix44` returns**: returned through a hidden pointer like `vector` (classgen now detects
  it). Declare `struct MTH_tt_Matrix44 { float m[16]; MTH_tt_Matrix44() {} MTH_tt_Matrix44(const
  MTH_tt_Matrix44&); };` (out-of-line copy ctor) to get the `__ct__15MTH_tt_Matrix44FRC...` calls. (P0238)
- An object/vector returned by a call and passed straight into another call: write it inline in the
  argument list; a named local adds an extra copy. (P0243)
- **Return slot passed straight to an engine call** (`mr r3, r31` = the hidden return pointer passed as
  the FIRST argument of e.g. `IO_JoystickAccelGet_C` / `MTH_VecBlend_C`): the engine function returns the
  struct BY VALUE. Declare it so (`MTH_tt_Vector3 IO_JoystickAccelGet_C(...)`, `vector MTH_VecBlend_C(...)`)
  and write `return IO_JoystickAccelGet_C(...);` — a named local + copy will not match. (lead, from P0241)
- `tools/asm2c.py <symbol>` drafts straight-line functions (field stores + calls) automatically.

## StaticInit base-register fix: `#pragma opt_propagation off` (lead-verified, fixes the "base computed late" pattern)
When the original computes the statics' base address ONCE before the first call and keeps it in r31
(`lis r4, lbl@ha; ...; addi r31, r4, lbl@l; ... bl ...; stw r3, 0x8(r31)`), but ours computes it after
the call or uses two registers (r30 + r31), wrap ONLY that function:
```cpp
#pragma push
#pragma opt_propagation off
void Cls::Xxx_StaticInit() {
    unsigned long* p = lbl_1_bss_7E8;           // or (unsigned long*)&lbl
    p[2] = LOA_pt_KeySearchRealAddress(0x4d317880, 0);
    p[1] = LOA_pt_KeySearchRealAddress(0x7e305cce, 0);
    p[0] = LOA_pt_KeySearchRealAddress(0x113085cd, 0);
}
#pragma pop
```
A probe over all files fixed 17 previously non-matching StaticInit functions this way. Do NOT set it for
the whole file (it breaks thousands of other functions).

## Returning a vector filled by an engine call (NRVO, lead-verified)
CodeWarrior applies NRVO when ONE named local is returned on every path: `vector r; ... IO_X(..., &r); return r;`
passes the hidden return pointer (`mr r5, r30`) straight to the call. A `return r;` on one path and
`return vector(...)` on another disables it (you get a copy). Keep a single `return r;` at the end.

## MSGLIB_* (Message_LIB per-class methods) share ONE template (lead-verified)
These methods are generated identically in every class; only the m_initVars offset of the message table
differs. Copy the structure of an already-matching one instead of inventing your own:
- `MSGLIB_RegisterMe`: P0225_RS2_MinimapBeacon_libs.cpp (also P0223 Elevator, now 100%). Key points: declare
  `SCR_tt_StringID_ ids[5]; OBJ* o;` BEFORE `SCR2CPP_Context ctx(m_scr);`, then `long i; long count = 0;`,
  a struct view `{ long arg; SCR_tt_StringID_ id; }` of the table, `SCR_tt_StringID_ tmp = table[i].id;`
  passed to `((Message_LIB*)this)->MSGLIB_IsValidID(tmp)`, copy `.id`/`.id2` field by field.
- `MSGLIB_ParseMessage`: P0081_RS2_PathKey_libs.cpp, P0117_RS2_SliceVolumeFake_libs.cpp.
- `MSGLIB_FlagMessageNotFound`: P0106_RS2_Timer_libs.cpp, P0141_RS2_AppearanceManager_libs.cpp.
- `MSGLIB_DoAction`: P0065_FightSituation_libs.cpp, P0077_RS2_Actionnable_libs.cpp.
Use `grep -n -A30 "::MSGLIB_RegisterMe()" src/Ai2CppWiiFinal/P0225_*.cpp` to see the body.
- **Indexed slot off a big base** (`addis rB,rU,1; addi rB,rB,0x3874; lwzx r3,rB,rI` in the original):
  take the base pointer first, then index: `char* b = SCR_go_GetUniverseInit() + 0x13874;
  long v = *(long*)(b + i * 0x2c);`. Writing `univ + 0x13874 + i*0x2c` in one expression gives
  `add` + `lwz 0x3874(r)` instead. (lead-verified)
- Inline-wrapper rule also applies to `SCR_tt_Signal_` (and other structs): a signal built by an inline
  `MakeSig()` that returns it by value fixed the temp/named-local stack swap in StartLoading (P0268).
- Compound assignment matters: `x *= k;` / `x += 1.0f;` on a field matched where `x = x * k;` /
  `x = x + 1.0f;` gave an extra reload or wrong float register order (P0253, P0262).
- **Keep tiny helpers in address order without inlining**: wrap their definitions in
  `#pragma dont_inline on` ... `#pragma dont_inline off` instead of moving them after their callers
  (P0283). Either works for matching; the pragma keeps the file in original address order.
- **Interface classes** (Message_LIB, CheckPoint_LIB, Damage_LIB, Quest_LIB, Ingredient_LIB): do NOT use
  classgen for them; use the declarations in `include/ai2cpp/interfaces.h` (`: public virtual SCR2CPP_Root`).
  `Quest_Lib_Ingredients_CallTrigger` takes `(SCR_tt_Trigger_, unsigned long, long)` (fixed in the header).
- **Virtual call on an undeclared native class uses r4/r5 instead of r12**: a raw function-pointer cast
  gives the wrong temp register. Declare a dummy class (`: public virtual SCR2CPP_Root` or
  `SCR2CPP_BaseModel`) with `virtual void fN()` fillers so the called slot lands at byte offset
  `(N+2)*4`, and call through it: the original's `lwz r12, 4(r3); lwz r12, off(r12); mtctr r12` comes out.
- Open: `Weapon_PlayImpactSFX` in every weapon class (~84%): the original loads all by-value arg words
  (object, vector, vector) first and then stores them; ours interleaves. Lead tried inline wrappers by
  value / by reference: no single-copy form found yet. Don't spend attempts on it; mark NONMATCHING.
- **`Action_GetNextState` template (every RS2_Action_*_libs)**: the tail matches only as
  ```cpp
  long old; long nxt;                      // declared right after the context guard
  ...
  if (VAR(0x10) != -1) { old = VAR(0x10); VAR(0x10) = -1; nxt = *(long*)((char*)m_vars + 0x1c + old * 4); return nxt; }
  ```
  (re-read VAR(0x10) instead of caching it). Fixed P0322 Hitted 99.6% -> 100%; see P0071_RS2_Action_Shoot1_libs.cpp.
- `MSGLIB_ParseMessage` reference implementation: P0343_RS2_MessageAble_libs.cpp (100%). Message records are
  accessed inline via a macro (`#define MREC(i) ((MsgRec*)((char*)m_initVars + (i)*12))`), not a cached pointer.
- **Universe table with a large offset (> 0x7FFF)** (`addis r4, rIdx, 1; subi r0, r4, C; stwx/lwzx r, rBase, r0`):
  write it as an ARRAY INDEX on a `long*` base: `((long*)SCR_go_GetUniverseInit())[i + 0x271f] = v;`
  (0x271f*4 = 0x9c7c). Byte-pointer forms (`univ + 0x9c7c + i*4`, temp offsets) give `add` + `stw -C(r)`.
  Lead-verified; fixes P0328's Universe_Copy_Raw2* / BackupCheckPointInfos family.
- **Struct copy with a `lwzu/stwu` + `bdnz` loop** (e.g. `__as__8S_SfxGrpFRC8S_SfxGrp`) is the COMPILER-GENERATED
  copy: scalar members are copied one by one, an array member becomes the 2-words-per-iteration loop.
  Declare the real layout (`long handle, mdf, type, count; long members[10];`) and let the compiler generate
  `operator=` (force emission with a helper `void X_CopyForEmit(X& a, const X& b) { a = b; }`). Hand-written
  copies never match. The same struct assigned inside other functions gives the same inline loop. (lead, P0336)
- `#pragma dont_inline on` affects EVERY call compiled inside its region (context guard ctor, vector ops...).
  Wrap ONLY the tiny helper definitions themselves, never a function that uses inline helpers. (P0340)
- `MSGLIB_FlagMessageNotFound`: some classes clear the flags with `flags &= (-2 << (i+5))` (clears the low bits
  too), not `~(1 << (i+5))`; check the asm (`slw` of -2 then `and`). (P0382)
- **`MTH_tt_Matrix44` real layout** (lead-verified via its copy ctor): 12 `float`s, then a `MTH_tt_Vector3`
  (copied as 3 words), then one `float` (0x3C). Declare
  `struct MTH_tt_Matrix44 { float m00,m01,m02,m03,m10,m11,m12,m13,m20,m21,m22,m23; MTH_tt_Vector3 t; float m33; MTH_tt_Matrix44() {} };`
  — with the empty default ctor the implicit copy ctor becomes the out-of-line `__ct__15MTH_tt_Matrix44FRC...`
  call the original uses, and its body matches P0239. Open: a few functions copy it INLINE (interleaved
  lfs/stfs + lwz/stw, e.g. InputManager_GetWiiMotionPlusOrientation) - same family as the S_DamageContext
  inline-copy problem.

## Return slot passed straight to an engine out-pointer call (NRVO through an inline wrapper)
Target: `mr r5, r30` (r30 = hidden return slot) before `bl IO_JoystickAccelGet_C`, no copy afterwards.
A named local + `return v;` copies it (78%). Fix (P0241, 78% -> 100%):
`inline vector WM_AccelGet(long j, long k) { vector r; IO_JoystickAccelGet_C(j, k, (MTH_tt_Vector3*)&r); return r; }`
then `return WM_AccelGet(...);` in the function (other paths may still `return vector(0,0,0);`).

## Open: first string of a debug blob as `addi rX, rBase, 0` (ours: `mr`)
Tried (P0335 _Breakable_Init): `base + 0`, `&lbl[0]`, a struct blob with `base->s0` member access, and real
string literals under `#pragma pool_strings on` (gives `@stringBase0` but per-use `lis/addi`, 91.5%). None
reproduce the hoisted base + `addi r5,r31,0`. Still unsolved; don't spend attempts on it.

## Out-of-line `__ct__6vectorFfff` calls (SOLVED, round 2 batch 74, P0275 RandomRotation 90.6% -> OK)
When the target CALLS `bl __ct__6vectorFfff` for `vector(a,b,c)` temporaries instead of inlining the stores,
wrap the whole function in `#pragma dont_inline on` / `#pragma dont_inline off`. That also makes the
`SCR2CPP_Context` guard's ctor/dtor out-of-line calls, so replace the guard with explicit
`SCR_tt_MemoContext_ mc; SCR2CPP_PushContext(mc, m_scr); ... SCR2CPP_PopContext(mc);` (on every return path).

## Round-3 (Opus) findings, P0309 ShopManager (file 33 -> 40/40 OK)
- Comparison operands are evaluated RIGHT side first: `if (A(G, B(i)) >= C(i))` calls C before B. Use this to
  get call order instead of named locals. Call results passed straight into arguments (`F(G(i), H(i))`, args
  evaluated right to left) fixed register allocation for a whole switch.
- Switch where out-of-range and some cases share a different return than cases that `break`: add
  `default: return X;` as the last case AND keep the trailing `return X;`. A `cmplwi cr1,k,N` before the jump
  table that is reused later comes from writing `k < 0 || k > N` in an earlier test.
- Two-word struct copied as 2 loads then 2 stores (reverse order): declare it `struct T { long w[2]; };` and
  assign `t = *(T*)src;` (scalar fields give an out-of-line `__as__` call).
- Constant pointer kept in a saved reg across PopContext (ours reloads after): per-function
  `#pragma push / #pragma optimization_level 3 / ... / #pragma pop` matched (workaround, not the original form).
- (Opus, P0030) Unwanted cached `addi rX,this,0x78` + extra saved reg when both if/else branches store through
  `FLD(void*,this,0x78)`: write one branch via a struct-member view `((View*)this)->vars`, the other via FLD.
- Float compare materialised (`mfcr`/`extrwi`) before `&&`: `if ((x <= 0.0f) != 0 && p)`.
- Handle read once then reused for compare + object copies: `object src; if ((src = dc.o0).m_handle == ...)`.
- Unrolled struct copy (no `__as__` call): per-field assignment through two typed pointers, source pointer
  declared first.
- (Sonnet r3 b4) Temp slot order for `Fn(Wrap(a) - Wrap(b))`: MWCC allocates temps in expression pre-order
  (result, left, right) while evaluating right-to-left. Pass the `a-b` result straight to a `const vector&`
  wrapper parameter so it stays a temp; a named local is allocated first and breaks the order. A local only
  assigned via `__as__` must be declared first among named locals.
- (Sonnet r3 b1) `x / 2.0f` is strength-reduced to fmuls with operands (x, 0.5); `x * 0.5f` is canonicalized
  to (0.5, x). Use `/ 2.0f` when the target shows the (x, k) order. Statics read by several functions: a
  file-static typed array (not `extern void*`) lets the compiler schedule loads above stack stores.
  Byte splat: `v + (v<<8) + (v<<16) + (v<<24)`.
- (Opus r3, P0000/P0013) Switch whose case-0 compare is first but body last: `case 0: goto S0;` + other cases,
  then `} goto END; S0: <body>; END: ...`. `vector(0,0,0)` by value: write the ctor in the argument list (copy
  from r3), not an inline `Zero()` wrapper. Records inside m_initVars: declare the init-vars struct with an array
  member (`Rec dust[7]`) to get displacement folding (`I + n*0x2c + 0x2e4`).

## By-value vector parameter forwarded by value (likely fix for the "load all words first" open family)
(Sonnet r3 b6) A by-value `vector` PARAMETER forwarded to another by-value call: declaring the parameter
`const vector v` gives the target's three-loads-then-three-stores copy (Enemy_InitSpawn). Try it on every
function whose diff is "original loads all vector words before storing" (Weapon_PlayImpactSFX family,
PC_ApplyPointerAttraction, Geea_GetZde, InputManager_AttractPointer, Weapon_ComputeShootDispersion,
PawnPlr_ShootBulletToward, Wiimote_Compute2DOrientableProjection, ...). The mangled name does not change.
- (Sonnet r3 b12, P0063 -> 35/35 OK) Loops: do NOT write explicit `off += stride` induction variables; index with
  `i * stride + disp` and let MWCC strength-reduce. This fixed every loop counter/offset register-numbering case
  in the file (supersedes the earlier "declare off first" tweaks). A plain `*(long*)(m_vars+X) = 0;` before the
  loop then shares its register with the induction init. `while (A && B && C == 0)` gives the
  jump-to-condition/body-above layout.
- (Opus r3, P0118/P0195) Inline vector built from 3 float stores (no `__ct__6vectorFfff` call): the vector ctor
  and 3-field setters are never inlined under `-inline auto`, but a struct with an init-list ctor is:
  `struct V3 { float x,y,z; V3(float a,float b,float c):x(a),y(b),z(c){} };` passed as
  `*(const vector*)&V3(a,b,c)`. Member vector operators are never inlined; free `operator*`/`/` only with a
  constant float. Stray `frsp f1,f1` before a call = reusing the just-stored float (`z = f(z,k); z = z*0.5f;`).
  Stack slots: named locals per size class first (declaration order, going down), then temps statement by
  statement; within a statement temps go UP in right-to-left evaluation order.
- (Sonnet r3 b8) Constants the first pass named as locals (`float f24=...` etc.) are usually compiler-hoisted:
  write the literals inline in the loop body. Reusing one temp across a ctor:
  `vector(-bp->x, -bp->y, -(bp = &BankingOf(o))->z)` (right-to-left argument evaluation). Range check written
  `x == 2 || x == 3` vs `(unsigned long)(x-2) > 1` changes vreg order even with the same instructions.
- (Sonnet r3 b10) Value-context compare idioms: `xori/andi./srawi/subf/srwi 31` = `flag = x < K`;
  `li/srwi/srawi/subfc/adde` = `ok = x <= K`. Replace bit hacks with the plain compare. Drop explicit
  `if ((unsigned)x <= N)` guards before a dense switch (the switch emits its own range check). Two-level table
  index: `m_vars + DISP + g*S1 + p*S2` (displacement first, then outer, then inner index).

## Round 4 findings (lead + fixers, 2026-12-03)
- **`const` on by-value `vector`/`object`/struct PARAMETERS** (lead-verified, swept over every file): the
  "original loads all argument words first, then stores" family (Weapon_PlayImpactSFX, GetBorderDistAbs,
  InputManager_AttractPointer, PawnPlr_Shoot*, Wiimote_Scale*, MSGLIB_SendMessage(S_Message),
  DoShootDirect(sHitInfo) ...) matches by declaring the forwarded parameter `const vector v` /
  `const object o` in the DEFINITION. Mangling is unchanged. Sweep: `build/tmp/const_probe/sweep_const*.py`.
- **`addi rB,rIV,K1` + `stw x, K2(rB)` with K1+K2 > 0x7FFF** (instead of `addis rB,rIV,1` + negative
  displacement): the original indexes a record array through an INLINE `operator[]`:
  `struct Arr { Rec a[N]; inline Rec& operator[](long i) { return a[i]; } };`
  `struct View { char pad[BASE]; Arr recs; };` then `((View*)m_initVars)->recs[25].f00 = 22;`.
  A plain array member (`Rec recs[N]`) folds into addis. Fixed Enemy_InitiliazeComboDescriptor in P0191,
  P0384, P0193 (for whole-record copies keep a `long w[N]` view for the copy and a field view for stores).
  The same `atk[idx] = atk[0]` through a typed base pointer fixed sAttackDescriptor copies (P0236).
- **Attack-descriptor init loops** (`li r10,0` then `mr rX,r10` copies for every zero): write
  `for (long i = 0; i < 47; i++) *(T*)((char*)m_initVars + i * 0xdc + 0x300c) = ...;` (index*stride +
  displacement, no explicit `off` variable). Fixed P0191, P0233, P0236, P0384.
- Vector stores to m_vars written `*(vector*)(...) = vector(a,b,c);` inline (not a named local then copy):
  fixed P0169 AttackDescriptor (named locals add the stack slots / `mr r4,r3` pattern).
- Long switch bodies: call results passed straight into arguments (`F(IVW(0x20), GetUpgrade(SW(0xc)))`)
  instead of `long a = GetUpgrade(...)` fixed r28/r29 swaps (P0378 MagmaCallBack, 4448 B).
- `MTH_tt_Matrix44` (P0239 fixer): offset +0x30 is a `vector t;` with `MTH_tt_Matrix44() {}` and no
  user copy ctor; that one definition matches __as__, __ct__ copy and the by-value block copy.
- **`tools/autoperm.py` (lead, mechanical permuter)**: tries statement swaps, declaration moves/splits/merges,
  compound-assignment forms, operand swaps, single-use local inlining (`inline`, `inline-all`, `inline-chain`),
  `const` class-type locals and if/else inversion on each near-miss, beam-searching on the fmatch score, and
  writes a function back only when it is an exact [OK] with no regression in the file. What it showed:
  two vector locals each filled by a call and used once in the next statement (`vector m = A(); vector b = B();
  return b - m;`) with swapped stack slots = the original had NO named locals: `return B() - A();` (temps are
  allocated in right-to-left evaluation order). Chains too: `vector r = v + m; F(r);` -> `F(v + A());`.
  Run it on a file after the manual pass: `python tools/autoperm.py --files X.cpp --min 90 --jobs 3`.

## Static initializers and data pooling (lead, 2026-12-03 evening; partly applied)
- The 166 unnamed `fn_1_XXXX` functions are the per-translation-unit static initializers (`__sinit_\FILE_cpp`):
  each only calls `__ct__6objectFv` on that unit's global `object`s and sits at the END of the original unit's
  code (so they also mark the real unit boundaries: one "libs" class is spread over several units).
  `tools/sinit_map.json` maps a source file to its target initializer and `fmatch` renames the compiled symbol.
  Recipe used for 97 files (`build/tmp/lead/pool/sinit_apply.py`, rerun it for the files it reported LATER):
  `object lbl_1_bss_XXX;` + `#define lbl_1_bss_XXX (*(void**)&lbl_1_bss_XXX)` (self-referential macro, every
  existing use keeps its old type). Left: files with 2-3 initializers (need the file split at the unit
  boundary), sized-array declarations, P0250/P0251/P0341 (98.5%), and the 27 pooled ones (3+ objects).
- **The original was built with data pooling ON and read-only strings**, not `pool_data off`:
  a function that references 3+ distinct objects of the unit's own .bss/.rodata/.data loads ONE base
  (`lis rX,lbl@ha; addi r31,rX,lbl@l`, the unit's section start) and uses `base+offset` for every reference,
  including offset 0 (`addi r5,r31,0`): this is the old "first debug string addi vs mr" open problem and the
  "`*_StaticInit` one base register" pattern. With 1-2 objects each is addressed by its own label.
  Verified: P0179 SafePlaySound/SafeStopSound become [OK] with `#pragma pool_data on` + `#pragma
  readonly_strings on` at the top of the file and the real string literals in the calls; P0012
  Weapon_Functions_StaticInit becomes [OK] with five separate statics (`static object lbl_1_bss_38, _3C;
  static unsigned long lbl_1_bss_40, _44, _48;`) and `#pragma pool_data on` at the top of the file.
  (variants in `build/tmp/lead/pool/`: P0179g.cpp, P0012b.cpp). 363 target functions use a pooled base
  (list: `build/tmp/lead/pool/pooled_fns.json`; 150 of them are not matched yet, 28 with the offset-0 addi).
- Why it is NOT switched on globally yet: with pooling on our float LITERALS are pooled too, and 523 matched
  functions break (`build/tmp/lead/pool/flagsweep.py`). The original never pools floats: all 343 float
  constants sit deduplicated at the very start of the module's .rodata (`@F_xxxxxxxx`), i.e. they were extern
  constants of another unit. To enable pooling in a file, its float literals must first become extern
  constants (e.g. `extern const float F_0000803f;` with an fmatch name rule `F_x` == `@F_x`), not done yet.
- The pragma must be at the top of the file: switching `pool_data` on only around one function gives wrong
  offsets (statics declared while it was off all get offset 0).
- A pooled function only matches if the unit's objects have the original offsets from the unit's section
  start: define ALL statics of the unit in order (labels in address order), strings as real literals in
  first-use order.
- `fmatch` now treats two address-named labels as equal when section and address+addend agree (ours
  `lbl_1_bss_48` vs target `lbl_1_bss_38`+0x10).

## Round 4 wave 2, batch 0 (P0328 Universe copy loops, 6 -> 14 of 15 OK)
- Table copy loops: no explicit induction variables (`b += 8`, `off += 4`); index with `i*stride` and let the
  compiler strength-reduce. 4-byte stride: `((long*)U)[i + K/4]`; strides 8/24: unparenthesised
  `(char*)U + i*8 + K` (`(char*)U + (i*8 + K)` gives `add` + `lwz disp` instead of `addis; subi; lwzx`).
- `addis r3,r3,1` + `lwz 0x36c4(r3)` is field 0x136C4: check small `UNIV_L()` offsets for a missing +0x10000.
- Drop scratch copies (`v = A; X = v;` -> `X = A;`) and store literal `0` (no `z` local) in loops.
- `const object o` in the definition also fixes "by-value object forwarded after a store" scheduling
  (AskForSave); `x * 0.5f` vs `x / 2.0f` decides the (x, k) operand order (ChapterScoreCompute).
- MSYS `sed -i` strips CRLF silently: edit with Python bytes only.
- `autoperm.py` picks functions from build/matched_rso.json, which is stale during a wave: use a lower `--min`.

## Round 4 wave 2, batch 1 (P0370 18 -> 23 of 25, P0366 47 -> 52 of 54)
- 99.x% with only label-name `A` lines can be a wrong constant VALUE (e.g. a hand-built int-to-float hack
  gives another `@D_` magic double: write plain `(float)longvar`). Finder: `build/tmp/fix4_b01/badconst.py`.
- `MTH_tt_Matrix44& operator=(const MTH_tt_Matrix44&);` declared with no body gives the
  `bl __as__15MTH_tt_Matrix44FRC...` call instead of an inline copy loop (UpdateFireAnim 95.7 -> 99.7).
- `unsigned long h = (unsigned long)obj.m_handle;` used for the first null test/compare makes later raw
  `obj.m_handle` uses reload from the stack like the original (`cmplw` needs unsigned).
- One function-scope `vector prev;` shares a slot across blocks; block-scope copies each get their own.
- `a += f()` loads `a` after the call; `a = a + f()` caches the m_initVars pointer across it.
- `float lim = 0.9f;` used in several compares is hoisted into one register; inline literals reload.
- `char* iv = (char*)m_initVars;` declared before the context guard changes the saved-register choice.
- Inlining limits seen: a helper taking `const vector&` + float is inlined only for a literal float and a
  member lvalue/temporary vector; never for a variable float, a local/parameter vector, or two vectors.

## Round 4 wave 2, batch 4 (P0204 27 -> 32 of 34, P0205 32 -> 38 of 39)
- An inline wrapper returning a global (`inline OBJ* G() { return (OBJ*)lbl; }`) used inside a call expression
  is loaded with the other inline wrappers, before the regular argument calls (Earthquake/Shockwave Init).
- Loop `cur = Hie(cur); mod = GetModifier(..., ObjFromHandle(cur))` with `lwz r7` where the target has `r3`:
  `OBJ* nx = Hie(cur); cur = nx; mod = GetModifier(..., nx)`.
- `object r; r = call();` makes `r` an interleaved temp; `object r = call();` takes the top stack slots first.
- `if (a) {X} else {n = 1;}` gives `b L1; L1: li`; `long n = 1; if (a) n = ...` gives `li` before the compare.
- By-value `vector` argument built from a call: pass it inline (`Shoot(PC()->GetCrosshairPos())`), named
  locals give the wrong return-temp/arg-copy slots.
- `fadds` operand order: `f = call(); f += 1.0f;` keeps (x, k); `call() + 1.0f` is canonicalised to (k, x).
- Virtual slot beyond a known class: macro-generated dummy class with N filler virtuals (`CS2_VF16`, P0205).
- An `inline` helper with an `object` parameter and an `if` body is never inlined; `always_inline` is unusable.

## Round 4 wave 2, batch 3 (P0153 Targetting Manager 21 -> 31 of 33)
- Write the aspect ratio as ONE expression `(float)K3D_WidthGet_C() / (float)K3D_HeightGet_C()` (two named
  locals rotate the float registers; four functions went OK at once).
- Declare a loop-body local at function level before the other locals to change its saved register.
- `ret.m_handle = (void*)(t = 0);` / `A = B = (t = 0);` shares one zero between a stored 0 and a flag's init.
- Flag variables reused in a second stage with other roles: give stage 2 fresh variables in role order.
- `cmplw` operand order: load both sides into `unsigned long` locals in the wanted order, or put the word on
  the right of `(unsigned long)o.m_handle == word`.
- `*(unsigned long*)((char*)m_initVars + i * 0x1c + 0x78)` (index then displacement) instead of an
  array-of-struct view fixed base/entry registers.
- A named vector inside an inline wrapper gets its slot below all caller temps; define wrappers above the
  first function that should inline them.
- Re-read after a branch: `*(volatile unsigned long*)&o.m_handle`.
- TgtMgr_AddTarget (99.0%) is another offset-0 pooled string case (see the data pooling section).

## Round 4 wave 2, batch 2 (P0263 Cam FPS 29 -> 34 of 36, P0262 flat at 45)
- Pointer to a temp: `T* p = (T*)&(call() * dt); ... p->x, p->y, p->z` = one class temp read several times,
  slot in pre-order temp position (CompensateRotationForMovement OK; also gives `mr r4,r3` + `lfs x(r4)`).
- Inline wrapper style picks the slot layout: by-value return (`vector W(){vector r;..;return r;}`) puts the
  temp in statement order; out-param (`void W(.., vector& d){vector r;..; d = r;}`) puts its local below all
  temps in call-site order (UpdateControlled / UpdateSynchro OK).
- Inlining limit: ~6+ expression nodes or 2+ stores through a reference parameter are not inlined; a void
  helper made of nested one-statement helpers (`SubX; SubY; SubZ`) is (inline component-wise `a -= b`).
- `if (q < 0.0f) q2 = 0.0f; else q2 = q;` gives `bge ELSE; b END; ELSE: fmr`; `x *= y` coalesces the product
  into the same FP register.
- WARNING: `vector(v.x*lk, v.y*lk, v.z*(lk = f()))` reads `lk` before the assignment: use a separate statement.
- P0262 has a `static void CamFPS_EmitAmi(vector&, const vector&)` at the end only to keep the
  `__ami__6vectorFRC6vector` instance emitted in that unit (shows as `[??]` in fmatch, harmless).

## Round 4 wave 3, batch 8 (P0380 Minimap 41 -> 55 of 55)
- Loops: index with `i * 12 + disp` instead of explicit `off += 12` induction variables (7 loops fixed).
- `long i; long found; found = 0; i = 0;` (declare, then assign) swaps the `li` order/registers;
  `long found = 0; long i = 0;` does not.
- Float operand order: `x * 0.5f` gives `fmuls (k, x)`; the target's `(x, k)` comes from `x / 2.0f` or `x *= k`.
- `(1.0f/x) * m00 * f30` always emits `fmuls f30, t`; `float b = m00; float c = 1.0f/x; float sc = c * b;
  sc = sc * f30;` gives `t, f30`.
- `==` with an unnamed load is order-insensitive; load into a named local first to keep the written order
  (also hoists both loads above the compares).
- `OBJ_PosSet_C(o, &vector(a,b,c))` gives `mr r4,r3`; a by-value wrapper `PosSetV(o, PosOf(x))` with a
  `const vector&` consumer gives the target's `addi r4,r1,N`.

## Round 4 wave 3, batch 9 (P0351 EnemyManager 42 -> 54 of 55, P0350 flat at 46 of 48)
- Declare locals uninitialised at the top in the target's register order (r31/f31 first), then assign them in
  place: reproduces that allocation (MoveNPC, CheckNbOfTicketMaxByPawnType, UpdateDistanceAndVitalSpace).
- A value computed once but reloaded at a later use: go through `object` (inline `const object&` compare helpers,
  `object` struct copies); they are not CSE'd with plain `m_handle` loads, so the reload stays. Cleaner than volatile.
- A fadds scheduled after the inner loop's counter setup is a loop-invariant written inside the loop:
  write `x + k < y` in the loop body instead of a precomputed local.
- `long k; for (k = 0; ...)` orders the counter `li` differently from `long k = 0; for (; ...)`: try both.
- Temps in one statement get stack slots upward in evaluation order; a 3-arg inline setter whose extra last
  argument assigns a pointer to a temp makes that temp evaluate first (MWCC evaluates arguments right to left).
- Tooling: Git Bash rewrites an argument starting with `//` to `/`; use `MSYS_NO_PATHCONV=1`.

## Round 4 wave 3, batch 6 (P0040 Enemy 19 -> 24 of 28, P0044 DeathLift/GridMove to ~98%)
- `#pragma optimize_for_size off` around one function makes our compiler inline a by-value struct copy ctor
  (S_PawnComponent, S_DamageContext) as the original does in Sfx_Initialize / TakeDamage, but leaves extra stores
  and changes register saves: not a full match yet (still the open S_DamageContext problem).
- Our compiler never inlines `vector::operator!=`; to reproduce the original's inlined form write
  `vector* z = &vector(0,0,0); r0 = 0; if (z->x != v.x || z->y != v.y || z->z != v.z) r0 = 1;`.
- A `cmpwi 5 / bge / cmpwi 3 / bge / cmpwi 1 ...` tree is a `switch` with grouped case labels, not nested ifs.
- First-pass float locals that the target loads only in loop setup are compiler-hoisted literals: write the literal.
- To evaluate a call chain before a plain pointer argument, put the pointer first in an inline wrapper
  (`IM_HorizonDot(ptr, MDF_OwnerGet(...))`, arguments evaluated right to left).
- One counter variable per wait loop fixes register numbering in state functions.
- Vector temp slot below a negated copy: `d = vector(-p->x, -p->y, -(p = &SightOf(o))->z);`.

## Round 4 wave 3, batch 5 (P0419 Jackal 2Guns 35/35, P0123 Enforcer Okaji 37/37)
- Record copy with dst/src base registers swapped (r4/r5), e.g. the sAttackDescriptor copy ending ChooseAttack:
  inline member-wise `CopyAD(S_AD_Copy& d, const S_AD_Copy& s)` under `#pragma push / always_inline on / pop`
  around that one function (source evaluated first). Same 97-98% diff expected in P0170, P0229, P0284.
- Inlined vector `operator-` into a local: `vector d(b->x - a->x, b->y - a->y, (b = &PosOf(X))->z - (a = &PosOf(Y))->z);`
  (right operand and right-most argument evaluated first; temps allocated in pre-order so X's temp gets the higher
  slot). Same trick for inlined `operator/` by a variable: `vector v(g->x/dt, g->y/dt, (g = &W(...))->z/dt)`.
- A lone `cmpwi` with no branch is a conditional self-assignment: `long r = b; if (b == -1) r = b;`.
- Two-level table index: write the displacement first, `base + DISP + outer*S1 + inner*S2`, or base/index swap.
- Branches to the shared tail landing wrong often mean a trailing block belongs inside one switch case (two logic
  bugs here).
- Static initializer writing a renamed bss static: `unsigned long* p` + `#pragma opt_propagation off`.

## Round 4 wave 3, batch 7 (P0391 PlayerController 52 -> 57 of 58, P0389 flat at 44 of 47)
- An inline wrapper around the call itself (`inline long Ray(const vector& a, const vector& b, long c)`) makes
  the whole argument list, including non-inline ctors like `vector(-bp->x, -bp->y, -(bp = &BankOf(o))->z)`,
  evaluate in the inline-hoisting phase in strict right-to-left order; without it inline-wrapper results are
  hoisted first and plain ctors deferred (fixed PC_ComputeMovement).
- Under -O4,s the inliner counts float literals and unary minus as expensive: a helper with three `-b.x` terms or
  `x * -1.0f` is never inlined; `b.x * k` with the literal passed at the call site is.
- A dead `cmpwi rX,0` before a call: `if (x != 0) { f = f; }` (empty if, goto-next-line and identical branches
  are all removed).
- A `beq` jumping past `bdnz` to the loop exit is a `break`, not a skipped increment: check the branch target.

## Round 5 batch 0 (99%+ near-misses, +16 OK over 9 files)
- A 99.x% diff showing only float-label `A` lines can be a WRONG CONSTANT (e.g. 0.1f vs 0.05f, 0.00001f vs 1000.0f,
  6.976744f rounding to the wrong float; use the hex value 0x40df417c = 6.9767437f). `build/tmp/fix5_b0/whybad.py
  <file> <sym>` prints instructions whose constant bytes differ.
- `inline const vector& Ref(const vector& v) { return v; }` around an out-of-line ctor temp (`F(.., Ref(vector(..)))`,
  `X = Ref(vector(..))`) makes the later copy / `__as__` read the temp from its stack slot instead of the ctor's r3.
- Inline wrappers with a variable float parameter are never inlined; for a splat vector write `float sz = Get();
  sz += k;` and pass `(MTH_tt_Vector3*)&V3(sz, sz, sz)` with an init-list struct V3.
- Load a loop entry into `unsigned long e = entry;` before `if (e == (unsigned long)o.m_handle)`: fixes base-first
  `add` and `cmplw` operand order.
- A named float local read in two compares can shift volatile registers; write the load directly in each compare.
- A call-result object passed through `inline void Notify(const object& o, long a)` stays a temp copied into the
  argument; a named local takes the top slot.
- Loop-body locals moved to function scope (uninitialised, assigned in place) take the target's register.
- Reload of a handle for its second use: `e = (OBJ*)*(void* volatile*)&h.m_handle;`.

## ChooseAttack / CopyAD sweep (9 enemy files, +27 OK; 8 of 9 ChooseAttack exact)
- ChooseAttack index lookup: `char* tp = (char*)m_initVars + a*0x210; tp = tp + b*0x2c; ... *(long*)(tp+0x5834)`
  fixes the swapped r4/r5/r6; add the CopyAD pragma recipe where the descriptor is copied.
- `#pragma always_inline on` inlines every same-file helper defined EARLIER, and `dont_inline` also disables
  inlining inside the wrapped function: define neighbours (ChooseFrontCombo, ChooseCombo_Cross) after it.
  `#pragma` inside a function body has no effect.
- Float `x = x + k` -> `x += k` and `x * 0.5f` -> `x / 2.0f` for the target's operand order.
- Two loads of one object handle (compare + later use): declare `OBJ* he; unsigned long hm;` before the loop, then
  `he = (OBJ*)e.m_handle; hm = *(volatile unsigned long*)&e.m_handle;` (hm declared first). Non-loop null check:
  `long h = (long)o.m_handle; if (*(volatile long*)&o.m_handle == 0) return; f((OBJ*)h);`.
- Dodge-direction calls as one expression with by-value wrappers:
  `Enemy_CanDodgeDir(MulV(VecRotate(SightOf(m_obj), ang, vector(0,0,1)), k), f)`.
- `p4 = (v == 2) ? 1 : 2;` gives the subic/subfe/addi idiom; `1 + (v != 2)` does not.
- Jump-table range: keep an explicit zero group up to case 47 with `default: return 1`; merging into default
  trims the table to 44.
- A `const vector&` bound to a temp still allocates a named-style slot.
- `*(vector*)p = vector(...)` through an inline `UmAssign(vector*, const vector&)` gives `addi r4,r1,N`
  instead of `mr r4,r3`.

## Wrong-constant pass (tools/constscan.py, 33 files, +7 OK)
- Float labels are LITTLE-ENDIAN hex: `@F_cdcc4c3d` = 0.05f, `@F_cdcccc3d` = 0.1f. Earlier passes mis-decoded many by
  one exponent bit (ours = 2x or 0.5x the target) and a few as big-endian (-368.39 for 0.1745329f).
- fmatch's [OK] verdict compares constant DATA (const_equivalent), but the % of a non-matching function ignores
  constant values: a 99% function can carry a wrong constant. Run `python tools/constscan.py --files <f> --min 0`
  on any file you touch. Crossed pairs (target=A ours=B then target=B ours=A) are load-order noise; `0.125(d)` /
  `524288.0(d)` are a float followed by a zero shown as double.
- Use exact floats (1.0471976f for PI/3, 0.6666666f, 0.78539818f): a short literal that rounds differently is a
  wrong constant.

## Round 5 batch 1 (+24 OK over 9 files; P0056, P0064 fully matched)
- Inline wrapper with an extra unused last parameter `F(a, b, p = &Tmp())` evaluates that temp first (args right
  to left) and puts its slot below the other temps (P0056 Init, P0059 UpdateMoveDuringSlash).
- Switch case bodies laid out out of order (jump table targets 1, 0, 3, 2, ...): reorder the `case` labels in source.
- Two equal address expressions written in different shapes (`m + g*0x48 + j*8 + 0x2594` vs `m + g*0x48 + 0x2590 +
  j*8`) keep separate address computations like the target; one shared form gets CSE'd.
- `x >= a && x <= b` vs `(unsigned)(x - a) <= b - a`: same compare code, different load/register order.
- Target reusing one register for two values: reuse an existing local (e.g. the function-wide r29) for the second.
- `f += f * k` gives the in-place `fmadds` on f31; `f = f * k + f` does not.
- Array of quest pointers: `QM_Arr { count; cap; data; }*` at m_vars+0x62c; index with `i * 4 + disp`.

## Round 5 batch 2 (+24 OK over 10 files)
- An inline helper containing a context guard is never inlined under -inline auto: use
  `inline __attribute__((always_inline))` with an explicit `SCR_tt_MemoContext_ mc; SCR2CPP_PushContext(mc, ...);
  ...; SCR2CPP_PopContext(mc);` body (a SCR2CPP_Context object leaves out-of-line __ct__/__dt__ calls). Fixes
  "inner ctx slot below all temps".
- Inline wrapper around the consuming call with a dummy trailing pointer-assigning parameter:
  `Overlap2(z, vector(s->x + A.x, ...), s = &PosOf(o))` creates that temp first (right-to-left args).
- In-place vector `+=` with a temp argument: nested one-statement helpers (`VAdd(a,b)` calling AddX/AddY/AddZ);
  plain `A += vector(...)` emits a `__apl__` call.
- `li 0 ... li 1` then `cmpwi flag` = `ok = A() && !B(); if (ok) return N;` (an `if (...) ok = 1;` adds a register).
- A register shared by variables of two loops: the script reused one variable for both.
- A parameter load placed before a possibly aliasing store: assign the stored value into a local first.
- Check f1/f2 argument loads of distance helpers (Enemy_IsAnEnemyInFrontOfMe): a wrong argument still scored 95%.
- `build/tmp/fix5_b2/vtry.py`: tries source variants of one function, keeps only exact matches.

## Round 5 batch 3 (+14 OK; P0127, P0130 fully matched)
- Write a call result argument inline (`Hud->SetLine(1, 0x370, GetText(k, 6))`), not via a named local; the `this`
  expression must then be a #define macro, not an inline helper (helpers get hoisted ahead of the arguments).
  Fixed r29/r30 swaps in the tutorial `_Wait` functions.
- Named vector locals whose slots come out reversed: the original had none. Write `F(o, &(PosOf(x) + L2G(x, vector(..))))`
  or `&(p + HorOf(o) * 2.0f)` with by-value wrappers (ignore warning 10142). Fixed six functions.
- One function-scope `vector dir;` assigned in two blocks shares one slot (removes a 0x10 frame difference).
- Unary-minus temps in argument order (`SightSet(o, &-Sight, &-Bank)`) need an inline wrapper with `const vector&`.
- Open: WeaponGetDataSets (P0118/P0119) `addi r4,r31,0` vs our `mr`: pooled data; file-wide `#pragma pool_data on`
  breaks other functions unless float literals become extern constants.

## Round 5 batch 4 (+24 OK; P0136, P0138, P0140, P0144, P0147, P0148 fully matched)
- Frame too small and computed vectors never used: they are fields of the struct passed to the next call
  (ViD_tt_Stock_ is 0x8C bytes: position +0x50, sight +0x5C).
- Temps of two sibling blocks with swapped slots: wrap the one that needs the higher slots in extra `{ { } }`
  (deeper nesting gets higher slots).
- Inlined `vector != zero` reading the zero vector from its slot: `const vector& z = Ref(vector(0,0,0));
  if (z.x != v.x || ...)` with an inline identity `Ref`.
- `{ long rv = (sel > 0) ? 2 : 1; return rv; }` computes before the context pop into a saved register;
  `(sel > 0) + 1` is moved after the pop.
- Vtable pointer at +4: dummy class `: public virtual SCR2CPP_Root` with macro-generated filler virtuals.
- `const object a, const object b` on the definition fixes swapped argument copies when passed straight on by value.
- Jump table out-of-range branch to the same address as case 0: `case 0: default:`.
- P0140 StaticInit: statics defined once each in address order with `#pragma pool_data on` at the top of the file.

## Round 5 batch 5 (+23 OK; P0164, P0165, P0168 fully matched)
- Two object temps with swapped slots: chain inline helpers through a dummy argument,
  `TM_Sight(Snap(), &s, TM_Bank(Snap(), &b))` (first-evaluated temp gets the lowest slot).
- Compiler-hoisted loop base pointer in the wrong register: declare an explicit pointer local in the target's
  register order (e.g. right after the bss pointer, before the context guard), assign it before the loop.
- `mask = (mask << 2) | 3;` -> `mask <<= 2; mask |= 3;` fixed whole-function register permutations.
- `x = x - f();` -> `x -= f();` stops caching m_vars in an extra saved register.
- Fail path `out = -1; return -1.0f;` matched where `float r = -1.0f; return r;` did not.
- Branchless compare `xor/srawi/and/subf/srwi 31`: the register in the `and` is the LEFT operand of `>`
  (`lvl > a` vs `a > lvl` is easy to invert; two inverted upgrade checks found).
- Wait loop `if (st++ == 0) goto X;` must jump to the `st--` tail label, not the body (body ran twice in
  TeleportMap_Init); other state functions may carry the same bug.

## Round 5 batch 6 (+14 OK; P0177, P0178, P0180 fully matched)
- Files with NO float literals can take `#pragma pool_data on` + `#pragma readonly_strings on` at the top with real
  string literals (P0179, +2, nothing broke).
- `addi r4,base; addi r0,end; li r3,0; stw` loop = default-ctor loop of `object X[N]`. Hand-written zero loops:
  declare the start pointer before the end pointer.
- Call result returned in an earlier dead local's register: `long rv;` declared after the other locals,
  `rv = f(); return rv;`.
- Loops sharing a counter register: separate variables, then permute their declaration order.
- `f(x) + d` with swapped `add` operands: no named local in the original; write `Get_A(f) + Get_B(f)` (right operand
  evaluated first).
- `fmuls (x, k)`: inline `MulK(const vector& v, float k)` applied to a temp vector with a literal k.
- TOOLING: `fmatch.py check <file> <symbol>` can score differently from a whole-file check (88% vs 99.9% on the same
  source); compare whole-file scores only.

## Round 5 batch 9 (+22 OK; P0250, P0251, P0253, P0257 fully matched)
- Parameter and a later local sharing a register: declare the local uninitialised (`long lv;`), do not copy the
  parameter into it (`long lv = slot;` takes a register above `this`).
- Inlined vector add with result slot first: `inline __attribute__((always_inline)) vector Add(const vector& a,
  const vector& b) { return vector(a.x+b.x, a.y+b.y, a.z+b.z); }` then `vector r = Add(A*k1, B*k2);`.
- `vector up(n->x / 4.0f, n->y / 4.0f, (n = &Normed(PosOf(a) - PosOf(b)))->z / 4.0f);`: one named local with temps
  under it in target order; `x / 4.0f` gives (x, k).
- A wrapper with a variable float argument CAN be inlined when it returns by value
  (`inline vector Blend(const vector&, MTH_tt_Vector3*, float)`) and fixes the NRVO return-slot case.
- `float spd = load; spd *= norm; f(spd * dt);` fixes a commuted fmuls that no ordering of `load*norm*dt` does.
- TXT_tt_TextEval_ copies: inline by-value `TXT_tt_TextEval_ e = TxtGet(id, rank);` puts the GetByRank slot below
  the named copies.
- Open: `this` / string-base register swap (P0244 ReadUserInputfterError): base declared after the context guard
  gives the registers but moves its lis/addi after the push call.

## Round 5 batch 10 (+21 OK; P0264, P0265 fully matched)
- Uninitialised local declared after the context guard (`long anim;` next to `long i;`) reproduces the original's
  reuse of parameter a's register; an invented `anim = a;` swaps registers.
- Strength-reduced loops: `m_vars + (i*4 + disp)`; two-level displacement first: `m_vars + 0xA8 + page*0xA0 + slot*4`.
- One of two loads of an expression cached in a named local (`long o4 = idx * 4;`) fixed a register swap.
- `while (slot > 40) { page++; slot -= 40; if (page >= 1) return; }` gives the divwu/mtctr counted-loop prologue.
- Three in-place scales without reloads: inline `Scale3(float* v, float k)` helper.
- Writing `7 - cur` inline in each call instead of a named local keeps `cur` in its own register.
- Raw vcall at vptr+4 slot 0xac: dummy `: public virtual SCR2CPP_Root` class with 41 filler virtuals.
- `inline void RotZ(float f, OBJ* o)`: object argument last is evaluated before the float expression's call.

## Round 5 batch 8 (+18 OK; P0217, P0227, P0233 fully matched)
- Loop counter `li N` right before the increment, loop entered with `b cond`: the script wrote `k = 5;` (set to the
  limit), not `break`.
- Loop guard `cmpwi n,0; ble END` before a hoisted constant address: explicit `if (n > 0) { for (; i < n; i++) }`.
- Temp evaluated first but placed below a ctor temp: `inline const vector& Ref2(const vector& v, const vector*)`
  used as `c = Ref2(vector(s->x/2.0f, ...), s = &(a + b));`.
- `(char*)m_initVars + row*0x460 + 0x1b0 + k*0xe0` (constant before the inner index) gives `(base + row) + k`.
- Several cached base pointers in turn in one register: the original reused one named variable for all of them.
- Vtable call at +0x52C: dummy `: public virtual SCR2CPP_Root` class with 329 macro-generated filler virtuals.

## Round 5 batch 7 (Pawn Player, +17 OK)
- Object from the init form (`object t = call();`) loaded twice by the target: `object a = t; if (t.m_handle) use a`,
  or `long h = (long)t.m_handle; if (*(volatile long*)&t.m_handle) use h`. Assign form (`object r; r = call();`):
  test through `inline long IsSet(const object& o) { return (long)o.m_handle != 0; }`.
- Named vector kept in the lowest slot: pass `*(const vector*)&V3(z, z, z)` with `float z = 0.0f;` (with three
  float literals the struct ctor is not inlined).
- Named objects get slots before argument-copy temps: vectors that only exist to be passed should be wrapper temps.
- Several "register-only" diffs were a call/add duplicated per branch, a shared `else if` guard or a re-tested flag.
- `((unsigned long*)m_initVars)[i + 0x78e]` gives base-then-index add order.
- Uninitialised loop variables at the top in a different order fix loop register swaps.

## Round 5 batch 11 (+19 OK; P0305 fully matched)
- **`#pragma merge_float_consts on`** gives float literals their own deduplicated `@F_xxxxxxxx` labels addressed
  directly (lis/lfs @l), like the original, even under `#pragma pool_data on`. File-wide `pool_data on` +
  `readonly_strings on` + `merge_float_consts on` broke nothing in P0282, and the unit's rodata pool layout matched
  byte for byte. Candidate for lifting the global pool_data blocker (see "data pooling" above).
- Float register decided by the first assignment: declare uninitialised early (`float k; ... k = ...`) or share a zero
  (`n.z = zero = 0.0f`); swapping two reused float variable names in a second block fixed f30/f31.
- A literal compare inside a wait loop (not a hoisted local) gives `li` before `lis/lfs`.
- Object result tested then reloaded: `void* h; object gao = F(); h = gao.m_handle; if (*(volatile long*)&gao.m_handle != 0)`.
- Engine out-pointer calls fed a `vector(...)` temp: inline `Set(DYN*, const vector&)` wrapper.

## Round 5 batch 13 (+26 OK; P0345 fully matched)
- `for (; i < n; i++, off += S)` -> `i * S + disp` indexing fixed ~12 functions (this/offset register swaps).
- Target `cmplw entry, handle` operand order: compare as pointers, `*(void**)&field == o.m_handle`.
- Handle loaded once into a saved register before a call then reused: `void* h = o.m_handle;` at the top of each
  loop iteration; one variable per distinct handle.
- Frame 0x20 bigger around UpdateIdArea's out-parameter: declare it `long y[10]`, before the other locals.
- Store then reload of the same handle: `*(void* volatile*)&o.m_handle` at the reload.
- Inline wrapper around a call whose arguments are all temps (`SightSetV(o, Normed(vector(a-b)), vector(0,0,1))`)
  forces strict right-to-left construction; the up-vector temp gets the lowest slot.

## Round 5 batch 15 (+23 OK; P0362, P0363 fully matched)
- Matrix44 temps with swapped slots: `F(M44Mul(&m, GetX()))` with an inline by-value wrapper (pre-order layout:
  argument copy, wrapper result, inner call). A Matrix44-returning wrapper with a variable float (`M44Blend`) inlines.
- Signal copied by a lwzu/stwu loop of 10 iterations + one word: `*(struct{long w[21];}*)dst = *(...)&sig;`.
- Two handle loads across two loops: declare `unsigned long hm; void* h1; long j; void* h2; long i;` up front, load
  h2 volatile, reload through an inline `PosOf(const object&)`.
- Component-wise add with the first call in the lower slot: `d = &Ref2(GetB(), c = &GetA()); vector r(d->x + c->x, ...)`.
- A string label `A` on an otherwise exact function can be a literal newline (CRLF) or UTF-8 byte inside the string
  (`ê` must be `\xea`). `build/tmp/fix5_b15/whyce.py <file> <sym>` prints the failing constant comparison.
- Tooling: in a Bash heredoc `\n` / `\x` can become real bytes in Python; build backslashes with chr(92).

## Round 5 batch 14 (+16 OK; P0353 fully matched, P0349 54/55)
- `x += -1` gives the target's subi register order where `x -= 1` and `x = x - 1` fail.
- Handle loaded twice before the null test: `void* hh = a.m_handle; if (*(void* volatile*)&a.m_handle == 0) break;
  f(ObjP(hh));`.
- `(long)m_initVars + k*4 + disp` (integer math) gives index-first `add rX, rIdx, rBase` that char* forms miss.
- By-value struct argument temp below the argument copy: cast the engine function to a by-value return type and
  call it inline: `((SCR_tt_Signal_ (*)(SCR*, char*, cb))SCR_CreateSignal)(...)`.
- Block-scoped locals stuck on the same registers in every order: the script used one function-scope variable per
  role; try splitting (`vars`/`vb`) or sharing one loop counter.
- Init-order swap of two float constants (`lis r4` first): swap the two initial assignments.

## Round 5 batch 17 (+15 OK; P0372, P0376, P0388, P0390, P0393 fully matched)
- An object returned by a call that never needs its own slot is written inline (`if (Mgr()->GetX().m_handle == 0)`,
  `f(Mgr()->GetX())`): the original names only script-level variables, and named ones get slots first.
- Naming one intermediate of a float temp chain (`float n = r2 - dsq; f = n / (r2 - k);`) fixed f1/f2.
- Shared early-return block reached from two tests: `if (!A || !B) return;`, not a flag chain.
- Table index macro term order: `(col)*4 + (row)*0xb4 + 0x704`.

## Round 5 batch 12 (+38 OK; P0316, P0331 fully matched, P0329 53/55)
- Several loops sharing one counter register: one function-scope `long cnt;` and `cnt * stride + disp` indexing.
- A VIS_* call with r3 never set: the original used an uninitialised local (`VIS* v;`).
- Two-level char* addressing with swapped add operands: struct-array view
  (`struct View { char pad[0x134]; Cell c[100][100]; }`).
- `&vector(...)` of a ctor temp gives `mr r4,r3`; `inline MTH_tt_Vector3* VP(const vector& v)` gives `addi rN,r1,slot`.
- Argument evaluated after a virtual call's `this` chain: `inline R W(Cls* d, long arg) { return d->M(arg); }`.
- Branch to a shared `li r3,1` epilogue from the first test: `goto END; ... END: return 1;`.
- A 0/1 test laid out as `ble/b`: `return x != 0 ? 0 : 1;`.
- Zero values hoisted into separate copied registers (`mr rX,r29`): convert `p += 4` induction loops to `k*stride+disp`.
- Script functions with a float result in f1 (`frsp f1,...`) should return `v.x`.
- TOOLING: `fmatch data <label>` can start 8 bytes early when an identical string precedes the label; check offsets
  against neighbouring labels (P0314 Menu_FirstInit string pool was 8 bytes off: wrong menu strings).

## Round 5 batch 18 (+18 OK; P0403 fully matched, P0408 52/53)
- Range check with base/value registers swapped: two compares that each re-read the field
  (`*(long*)(iv+X) >= a && *(long*)(iv+X) <= b`), no local; same for a field read twice instead of a cnt local.
- Text-pointer registers wrong: pass `GetText(...)` calls directly as arguments (`Open(4, GetText(a), GetText(b))`).
- A constscan "crossed pair" on two float ARGUMENTS of one call can be a real argument swap: check f1/f2.
- A stfs into a named vector's z slot right after `__as__` is a dropped `v.z = 0.0f;`.
- Out-of-order slots in `p = PosOf; d = V*dt; e = p + d`: no named locals, one expression
  `OBJ_PosSet_C(o, &(PosOf(o) + V*dt))`.
- `__as__15S_DamageContext` present in a unit where the copy is also inlined: field-by-field copy through a pointer
  plus a small helper doing `a = b;` to keep the operator emitted.
- `x -= TIME_GetDT_C()` (not `x = x - ...`) reloads m_initVars after the call like the target.
- (lead, after round 5) A GLOBAL pool_data/readonly_strings/merge_float_consts switch gains nothing (paired sweep: 0
  gains, 3 losses); use the three pragmas per file where a pooled base is needed. Beware: a fmatch line printed as
  "[100.0%]" is NOT a match (99.95-99.99% rounds up); only "[OK]" counts.

## Round 5 batch 16 (GEEA Mover, +18 OK; P0365 fully matched)
- Colour split into g/r locals with swapped registers: one expression `R + (G << 8) + (B << 16)`.
- `ok = A || B` (single assignment) instead of nested ifs clearing a flag fixes an ok-flag register swap.
- Float parameter overwritten in place (`fmr f28,f1` then `fdivs f28`): reuse the parameter (`dt = (dt - 0.8f)/0.2f`).
- Inlined `(v * k + rt) / (1 + k)` with temps below named locals: nested always_inline by-value helpers (MulF, AddV, DivF).
- `vector q = cur; q.z = h;` gives word copy + one stfs; `vector(cur.x, cur.y, h)` calls the ctor.
- Engine out-pointer calls (Normalize, Cross, M44FromEulerAngles) whose results sit below all named locals: by-value
  inline wrappers called inside the consuming expression (six functions).

## Placeholders: P0001 TutorialManager (10 -> 34/34, file fully matched)
- Inline vector subtraction (fsubs inline, then `bl __ct__6vectorFfff`): `inline __attribute__((always_inline))
  VSub(a, b)` returning `vector(a.x-b.x, ...)`; `a - b` emits a `bl __mi__` call.
- Key-array loops with a call inside: `keys[i*4]` indexing; the object pointer filled in the loop declared
  uninitialised before the loop to take the higher register.

## Round 6 batch 0 (P0133 Action_Template 12 -> 15/15)
- Big sparse switches compile to binary search trees: do not trust first-pass case keys. Rebuild key -> leaf from the
  asm by walking the tree with register/interval tracking (`build/tmp/fix6_b0/dfs.py`, `nulls.py`, `regen.py`). Some
  keys appear only as interval leaves (`bge leaf`), some compares are pivots (`bge default`); only a `beq` straight to
  the default label is a real return-0 case. Emit cases in the target's leaf order.
- A single `li r3,0` after all case leaves: grouped `case K:` labels plus `default: return 0;` at the end.
- By-value `GXColor` arguments give "addi + lwz 0x0, copies stored right to left"; a hand-made copy does not.

## Placeholders: Mover P0004 (26 -> 37/37), P0005 (46 -> 65/65), SlowMotionBullet (14/14), all fully matched
- Hand-made flat classes replaced by the `classgen` virtual-base class chains fixed ctors, dtors, thunks and gave the
  real interface calls (MSGLIB_SendMessage, vtable Mover_AddImpactArea, CheckPoint_LIB update). Old P0004 field names
  were wrong: 0x10 is m_vars, 0x14 is m_initVars.
- An init-list `struct V3` ctor is not inlined with float-expression arguments: compute components into float locals
  (z, y, x) and pass `AsVec(V3(sx, sy, sz))` through an inline `const V3&` -> `const vector&` helper.
- Loops sharing a parameter's register: one function-scope `long i;` reused for every loop.
- Fixed-point decode `(float)(x & 0xff) * (1/128)` with (x, k) operand order: `/ 128.0f`.
- Two `ble` before a bdnz loop: explicit `if (n > 0)` around the for.

## Round 5 batch 19 (+20 OK; P0415, P0421, P0425 fully matched)
- Displacement-first address `(char*)m_initVars + 0x554 + a*0x300 + b*0x40 + i*4` fixed three InputManager functions;
  in loops `m_initVars + 0x14 + i*0xe0` worked where `i*0xe0 + 0x14` did not.
- `long i; long flag; flag = 1; i = 0;` (flag assigned first) with `i*4 + disp` stores fixed this/loop swaps.
- An uninitialised local read in a near-miss is often a real vector component the first pass missed: check its
  stack offset against the named vectors.
- `*(char* volatile*)&m_vars` to stop reuse of an earlier m_vars load.
- Float constant through a named local (`float k = 0.5f; f(..., k)`) changes the lis register order; assign the computed
  value before the constant when two float constant loads are swapped.

## Round 6 batch 3 (P0297 Tutorial_Slash 17/17, P0263 Cam FPS 35/36)
- Saved-register numbering swapped between an object pointer and pointers derived from it: declare the derived
  pointers uninitialised BEFORE the source pointer, then assign.
- Float version of Ref2: `LL_RefF(vector(..lk..), lk = Wrap().y)` evaluates the wrapper first, lower slot, and
  loads lk before the other components.
- Far-off functions: fmatch prints branch-target addresses in different bases per side; filter those lines to see the
  real differences (missing/misplaced stores, wrong ids).

## Round 6 batch 1 (P0150 Enemy_InitiliazeSettings 98.4%, scheduling only)
- In long straight-line store sequences, `li` bursts start scheduler regions that restart after each call. A whole-
  function "li burst shifted by one store" diff = the first region after a call is lighter/heavier than the
  original's (float stores weigh more than int stores; one extra float store or two int stores re-align P0150).
  Instruction set and order of stores are identical: logic is correct.
- `#pragma scheduling off` on a scratch copy shows the pre-scheduling order (helps read region boundaries).

## Round 6 batch 4 (P0367 GEEA Mover 43 -> 49, P0200 Pawn Player 39 -> 40)
- `lis 0x4330` high-word stores hoisted to entry with no conversion in the asm: the script converted unused call
  results to float (`float dur = (float)ACT_CurBlendDurationGet_C(..);`).
- `vector h = Half(mn + mx)` with an always_inline `Half` returning `vector(s.x/2.0f, ...)`: in-order x/y/z loads.
- Debug_Assert with a computed condition: `{ long c = !Test(); Debug_Assert(m_scr, *(object*)&m_obj, c, msg); }`.
- Same OBJ_*Get call for a guarded init and the next statement: write it twice through by-value wrappers.
- `if (a && !v) {...} else if (v && !a) {...}` reproduces a redundant second compare.

## Round 6 batch 6 (P0274 PickUpManager 26 -> 32/32, P0201 Pawn Player 54 -> 59/60)
- `add rX, rInvariant, rIV` on a 2D table (row offset before m_initVars): a real 2D array member through a struct
  view, `((View*)m_initVars)->pick[row][col]`; no char*/(long) form gives it.
- With an induction index: `PU_IV(n * 4 + row * 0xf0 + 0x40)` (index term first) gives `o + (inv + iv)`.
- A lwz reusing the loop condition's address (CSE across the back-edge): both accesses in the same struct-view form.
- Frame much larger than the named locals (0xcd0): a big out-buffer array the first pass wrote as a single local.
- A `cmpwi param, K` guarding a block the first pass never wrote is a missing condition: compare guards first.
- Local arrays at descending addresses: declare them in reverse order; zero-fill statements first, loop inits last.

## Round 6 batch 5 (P0040 Enemy 24 -> 25, P0189 Ninja Support 48 -> 51)
- By-value struct copied inline (S_DamageContext, S_PawnComponent): declare the callee as `extern "C" void
  <mangled name>(void*, POD*)` and pass a hand-filled POD temp; "load all, then store all" needs an
  `__attribute__((always_inline))` helper (the #pragma always_inline region does not give that order). Keep the
  out-of-line copy ctor emitted with a small static helper passing the struct by value. (Workaround, not the original
  source form: P0040 Actor_TakeDamage 95.7, Enemy_Sfx_Initialize 98.5.)
- `*(OBJ* volatile*)&o.m_handle` can be ignored (loads merged); `*(volatile long*)&o.m_handle` forces the reload.

## Round 6 batch 2 (P0262 Cam FPS 45 -> 50/51)
- `this` register out of order against locals / constant-address registers: move the body into an
  `inline __attribute__((always_inline))` helper taking `RS2_Cam_FPS_libs* self` (two functions). Inside such a helper
  normal inline calls stay out of line: pass objects as POD through a cast function pointer and put each call whose
  temp slot order matters into its own small helper.
- Large float register mismatches: one local per separate lifetime of a reused float variable, all declared at the top,
  then search the declaration order by compiling (hill-climb on diff-line count: 116 -> 6 lines).
- `fmr fX, fY` before compares: the original wrote the literal (`< 1.0f`) and the compiler reused the register.
- `call() * (a - b) + c` with swapped fmadd operands: `float tp = call(); f = tp * (a - b) + c;`.
- `fcmpu` operands reversed: assign the call to a named local first.
- `x = 0.0f; if (VF(..) > 0.0f)` with swapped r3/r4: move `x = 0.0f` inside the if.

## Round 6 batch 9 (P0013 Weapon 23 -> 24, P0350 EnemyManager 46 -> 47)
- An `extern` array of statics read at 3+ offsets is usually several separate statics: define each under its label name
  with the three pooling pragmas (fixed RS2_Weapon::StaticInit 74.5 -> OK and a register swap in _Weapon_State_Loop).
- Named vector locals whose slots rise in declaration order were temps of one expression: nested by-value wrappers and
  always_inline multiply/add helpers (`out = GAPAddV(GAPosOf(M), GAPMulF(GAPSightOf(M), dist));`).

## Round 6 batch 10 (P0203 Pawn Player 20/20, P0333 Breakable 30 -> 32)
- Script variables are reused across blocks: if a saved register stays the same (or swaps) between blocks, reuse one
  function-scope variable (`mdf`, `t`) for per-block modifier pointers; conversely a separate variable per block
  (`z1`, `z2`) can fix a swap. Try both.
- Object tested then passed on, loaded twice from a low temp slot: assign form `object lk; lk = call();
  if (IsSet(lk)) f((OBJ*)lk.m_handle);` (init form takes a top slot and a single load).
- A field cached in a local and used twice with swapped registers: re-read the field at each use.
- Tooling: in-place variant tools should retry the file write (transient "OSError: Invalid argument" on Windows).

## Round 6 batch 8 (P0368 GEEA Mover 38 -> 39, P0340 EnemyPositioning 37 -> 41)
- A "constant base pointer" local (`unsigned long* K = lbl_bss`) misplaced among compiler temps is usually the pooled
  base: separate statics in address order + the three pooling pragmas (fmatch accepts the `...bss.0` base).
- Fixed-stride records inside m_initVars: array-of-struct view `((View*)m_initVars)->r[k].off` keeps only m_initVars in
  a register and re-adds the index per use like the original; `(char*)m_initVars + k*S + D` caches base+offset.
- `bestD == -1.0f` inside a loop: write the literal, not a named local (named local leaves a dead lis in a saved reg).
- `float circ = r * K;` named once and reused in two divisions fixed a swapped float register order.

## Round 6 batch 7 (P0044 Enemy 17 -> 18, P0377 SafePlace Shop 49 -> 53/53)
- An extra dead `b` after a switch case (target one instruction larger): the case had a dead store before continue
  (`case 2: case 5: f28 = 0.0f; continue;`); a bare continue is folded away.
- Compiler `divw/mullw/subf` with the divisor in a register = `x % 10`; `x - (x/10)*10` gives mulli.
- `last = count; last--;` fixes a li/subi order where `last = count - 1` does not.
- Stack slots all running downward in statement order (argument copies mixed with vector temps): no named locals in the
  original; rewrite every engine out-pointer call as a by-value wrapper inside the consuming expression.
- Target loads m_initVars before the other arguments and reuses it for a pointer argument: inline `const vector&`
  wrapper around the call (`SP_HorSet(o, vAvgUpdate(...), SPV(0xf4))`).

## Round 6 batch 11 (P0213 Pawn Player 32/32, P0338 SfxManager 40 -> 45)
- All vectors except the script variables as temps (by-value / always_inline wrappers, `VP(vector(..))` for pointer
  args) give the one-slot-after-another layout; one named vector in a later block pushes all temps to the frame bottom.
- Declaring a local at its first assignment (`char* iv = ...`) instead of at the top let it share a saved register with
  an earlier unrelated local.
- fmadds operand order: `float k = 20.0f * rdt; x += (a / 100.0f) * k;` or `x = (20.0f * rdt) * (a / 100.0f) + x;`.
- `&((char*)m_initVars)[off] + 0x9BB8` gives `add r, off, iv`; `(char*)m_initVars + 0x9BB8 + off` gives addis + add.
- Splitting a nested call argument into `long key = ...; F(key, 0)` moved a mulli to the original's spot.
- "A"-marked branch-target lines on an otherwise register-only diff can be a real nesting bug: compare branch landings.
- `build/tmp/fix6_b11/vt2.py` counts real diff lines with label/branch-address noise filtered (useful when % is flat).

## Round 6 batch 12 (P0369 GEEA Mover 31/31, P0034 Enemy 52 -> 54)
- Hoisted float constant in the wrong register: `float one = 1.0f;` declared INSIDE the loop body (function scope or
  before the loop does not work).
- Float registers rotated: split a reused float variable (dt, then scale factor) into separate variables.
- Empty compare chain with no bodies (cmpwi/beq END ... last cmpwi falling through): `switch` with `case N: f = f; break;`
  on a float local (empty if/|| gets folded into a range check).
- `b; b` to the same label after an inner if: the inner if had `else { x = x; }`.
- A load hoisted above a store to a neighbouring float field: the script computed that product into a local first.

## Round 6 batch 15 (P0151 Ninja Troop 51/51, P0202 Pawn Player 27 -> 28, P0423 InputManager 38 -> 39)
- constscan crossed pair on two float ARGUMENTS + object-argument slots reversed: check each argument against the asm
  (was a real swap in both Fx_Launch calls).
- `Cast_Damage_LIB` call followed by `lwz r12,4(r3)` on its result: the second virtual is called on the returned
  interface: `((SCR2CPP_BaseModel*)Nat(mod))->Cast_Damage_LIB()->Actor_TakeDamage(*(S_DamageContext*)src)`.
- Inline-stored vector temp (three stfs, no ctor) passed as `&vector(...)`: init-list struct
  `(MTH_tt_Vector3*)&V3(0.1f, (float)j * 0.04f + 0.1f, 0.0f)`.

## Round 6 batch 18 (P0139 Tutorial Dodge 17/17, P0344 Breakable StateLess 36 -> 40)
- The "inline GetText args + macro this" recipe: the macro must not contain an inline helper (UnivField gets hoisted);
  write `SCR_go_GetUniverseInit() + off` out in the macro.
- A `long&`-returning inline accessor used as a call argument caches the base in a saved register before the `this`
  call; a raw `*(long*)(iv+off)` reloads it afterwards like the original.
- POD emulation of an inline S_DamageContext copy: make the first load and the first/last stores volatile to keep
  "load all, store all" order.
- By-value argument copy whose source is an engine call returning an object: `(long)Call(...).m_handle` inline.

## Round 6 batch 17 (P0373 Tutorial Slash Strong 15/15, P0009 Weapon 39/39, P0325 MsgManager 33 -> 35)
- HIDDEN CAST CALL: a vcall at slot 0x10 whose result is `this` for a second vcall is
  `((SCR2CPP_BaseModel*)SCR_go_GetNativeObject(ob))->Cast_Message_LIB()->Method(...)`. Earlier passes wrote it as
  `MSGLIB_RegisterMe()` + a method call on the same object (a real logic bug, 5 call sites in P0325).
- Target saves a float parameter in f31 (`fmr f31,f1`) and ours does not: a statement using that parameter is missing.
- Float argument evaluated first with its temp lowest: `F(a, W(), RefV(v, d = Dist(..)), d)` with
  `inline const vector& RefV(const vector& v, float) { return v; }`.
- Target reloads this->m after a call but ours keeps it: wrap the call in an inline helper (`inline float VNorm(...)`).

## Round 6 batch 16 (P0261 Cam FPS 46 -> 48, P0404 SafeLock 35 -> 36, P0010 Weapon 53 -> 54)
- `x += Min(TIME_GetDT_C(), a - b)` keeping m_initVars across the call: inline wrapper with `const float&` params,
  `StepMin(TIME_GetDT_C(), fa, fb)` (addresses computed before the call, loads after). May fix P0338 AFX_Update.
- Object-copy arguments made before a nested engine call: wrap the engine call in an inline function (BOB_Norm).
- `vector(-v.x,-v.y,-v.z) + K` with the negated ctor first: always_inline `Neg(const vector&)` (`-v` calls __mi__).
- `rlwnm rD, r(1), cntlzw(x), 31, 31` is `x <= 0`, not `x == 0` (that is srwi).
- `if (Abs(..) < FIELD)` keeps m_vars across the call: `float d = Abs(..); if (d < FIELD)`.
- Register-held never-set flag (li in preheader, cmpwi in loop): `flag = 0;` at the loop end stops folding at the
  cost of one li (not reproducible exactly; P0010 Shoot functions 98.x).

## Round 6 batch 14 (P0352 EnemyManager 47 -> 48, P0024 EnemyPuppet 46 -> 47)
- A single compiler-generated `object`/struct `a = b` inside a big function makes MWCC stop inlining the whole function
  (SCR2CPP_Context ctor, ObjFromHandle... go out of line). Use a small helper earlier in the file doing `d = s;`.
- Compare-then-copy reload with no call between: volatile on the COMPARE load (`*(void* volatile*)&x.m_handle`).
- Compare value reused for a later by-value argument on a merged path: load it into a plain local first.
- A handle kept in a saved register across calls in a loop: block-local `object oc = a[i];` (void* got another reg).
- Index-first `add rX, rIdx, rBase`: `((long*)m_initVars)[i + 0x338/4]`.
- `x += 5.0f * TIME_GetDT_C();` fixed an fmadds m_vars/constant register order.

## Round 6 batch 13 (P0125 BarksManager 23 -> 30/30, P0105 FireAndForget 19/19, P0095 Spawner Player near-misses)
- With `merge_float_consts on`, a float constant used BEFORE the unit's first pooled object (literal or int-to-float
  conversion) turns string pooling off for the rest of the file; without the pragma floats go into the pool and shift
  offsets. Fix: define the pooled strings as padded `static const char lbl_1_rodata_XXXX[N]` arrays at the top, before
  the first float-using function (P0095).
- Nested script tables: struct view `((Rec*)m_vars)[i].bank[b][s].f`; where the original adds strictly left to right,
  `(char*)m_vars + i*SZ + FIELD + b*0x30 + s*0x10` (displacement right after the outer index).
- m_vars held across a call on the LHS of `X[i].a[X[i].cnt] = call()`:
  `*(long*)((char*)m_vars + i*0x34 + 0xa80 + X(i).cnt*4) = call();`.
- Local array cleared at a constant offset with stwx from a counter starting at 0x190: `for (i = 100; i < 115; i++) p[i] = 0;`.
- Loop bound and base reloaded each check and reused after the loop:
  `for (i = 0; i < (bound = *(long*)((iv = (char*)m_initVars) + K)); i++)`.
- `build/tmp/fix6_b13/perm.py`: declaration-order search (takes `type:name` entries).

## Round 6 batch 20 (P0426 InputManager 41/41, P0391 PlayerController 58/58, P0026 Enemy 32 -> 35)
- First beq/bne of a block landing on a different label than ours: check NESTING first; four of five fixes here were
  statement groups inside/outside the wrong if that looked like register-only diffs.
- String literal copy-propagated (target computes it straight into r3): write it into a variable that has other
  assignments (`p = L"..."; p = F(p, ...)`); also fixes `lis r4 0.0f / lis r3 str` before STR_Display_W_C (try P0352
  EnemyManager_DebugDisplayHealth).
- Statics base computed once before the context push: declare statics as an array (`static unsigned long X[4]`) and
  cast to the struct pointer; replaces `#pragma opt_propagation off`.
- Two call results in the same saved register (`mr r30,r3` twice): the script reused one variable (`if (m2) skl = ...;`).
- Constant in a saved register with no li before a store: the store is probably inside a guarded block.

## Round 6 batch 22 (P0408 Woodman 53/53, P0346 SliceVolumeUpperPart 28 -> 31, P0055 Dojo Init 99.8)
- A lone `lis rX,@F_..@ha` hoisted into a saved register ahead of the calls: a dead float init (`float ang = 0.0f;`).
- Switch case loading a float constant and updating an int: the order of those two lines decides r3/r4 for lis/slwi.
- An object result reloaded from a slot just above another temp: bind it as `const object& o = Call();`.
- `i * stride + disp` instead of hand-written induction variables can move `this` off r31 to the target's register.
- `cmpwi` one slot early in a counted goto loop: write it as `for (k = 0; k < N; k++)`.
- A call whose only by-value args are wrapper results (`Fx_Launch(..., Pos(o), Sight(o), Bank(o), vector(0,0,0))`)
  gives the target's word-copy argument slots; named copies do not.

## Round 6 batch 19 (P0308 BackgroundGenerator 29/29, P0042 Enemy 41 -> 44, P0336 SfxManager 32 -> 34)
- Record arrays in m_initVars: real struct view (`BIV->pat[id].sp[idx].f`); where the target adds (iv + id*S1) before
  the inner index use the char* form for that access; copy loops often mix both forms.
- Two fields straddling a record boundary (+0x28/+0x2c, stride 0x2c): `((Rec*)iv)[idx].w[10]` and
  `((Rec*)(iv+4))[idx].w[10]`.
- Object read twice with a target reload: `object a; a = *(object*)lbl;` and pass `SfxOP(*(object*)lbl)` to the first call.
- Call result as `const object&` needing a temp's low slot: `const object& g = Ref(call());`.
- A parameter dead after one scaling (`id *= 0x44;`) keeps the target's register numbering.
- Open: Fx_Launch zero arguments each in their own register copied from the loop induction register (P0042 ArmourId
  96%); RS2_Enemy_libs ctor/dtor need the classgen RS2_Pawn chain instead of the flat class.

## Round 6 batch 21 (P0371 GEEA Mover 19/19, P0206 Pawn Player 38/38, P0061 FightWave 49 -> 50)
- Float constant's lis hoisted to the top with lfs repeated per branch: the variable was initialised with the literal
  AND re-assigned it in each branch (`float f = 2.0f; if (A) { f = 2.0f; ... }`).
- Loop object whose result slot sits below the argument temps: a pointer to the call temp
  (`object* e = (object*)&Call(i); e->m_handle`).
- `long n = Count(); long ok = 0; if (n < 6)` emits `li ok,0` after the call like the target.
- A register swap no declaration order fixes: the original may use a separate counter variable for one loop.
- Tooling: Python text-mode writes on Windows turn \n into CRLF; open variant files in binary mode.

## Round 6 batch 26 (P0292 CheckPoint_LIB 23/23, P0166 Sheriff 35/35, P0271 SwitchWMP 84/84, P0030 Enemy 56/56, P0389 46/47)
- Float if/else diamond turned into an mfcr/extrwi double test: a dead self-assignment in one branch (`side = side;`)
  gives the plain branch layout.
- Pooled bss whose statics live in another file of the same unit: define them as SEPARATE statics in address order with
  the three pooling pragmas in your file (a single `static X[6]` array counts as one object: no pooled base).
- Three float stores sharing one m_initVars load: through a pointer local (`T* d = &IV(off); d->x = ...;`).
- Universe-table loops (addis rIdx,1 + subi + lwzx): index through a `long*` (`[i + K/4]`) for key and data arrays,
  multiply in the index (`i * 2`, `i * 6`), not byte offsets.

## Round 6 batch 24 (P0028 Enemy 51/51, P0264 Cam FPS 26/26, P0397 CheckPointMgr 27 -> 29, P0135 32 -> 33)
- Universe store of a constant loaded into a saved register BEFORE `bl SCR_go_GetUniverseInit`: write the full offset
  as one literal, `*(long*)((char*)SCR_go_GetUniverseInit() + 0x13c98) = 1;` (an inline UNIVP() base + small offset
  loads the constant after the call).
- Jump-table switches: read case -> target from `fmatch.py data jumptable_*` and write case labels in that block order;
  check out-of-range returns while doing it (P0028 returned 0x162 instead of -1).
- One reused pointer whose last use lands in another register: give that last use its own variable, declared first.

## Round 6 batch 23 (P0115 Hud 53 -> 56, Hud tooltips / SliceVolumeFake / Jackal Heavy near-misses)
- Same value set in every switch case (lis/addi into a saved register per case): write `fx = K;` in every case, before
  the float assignment.
- Float constant loaded into a saved register long before use (`lfs f31` early): a named local declared at that point.
- `if (X == 0) return;` inside a switch case whose asm branches to the shared exit is really `break;`.
- Drop a cached queue-count local: re-read the field in each expression (`if (IVL(a) == 5)` then `(IVL(b)+IVL(a)) % 5`).
- A rewrite that removes the last use of a vector operator the unit emitted: keep it with a small helper at file end.

## Round 6 batch 27 (P0339 SfxManager 20/20, P0234 Boss Payne 49 -> 52, P0315 Menu 26 -> 27)
- An engine call whose result the target writes to a stack slot through r3 returns a struct through a hidden pointer:
  check other files' declarations (`vector InputManager_GetPointerPosition()`) before inventing a small struct.
- Two-level table address with swapped final add: integer math `(long)m_initVars + row*S1 + col*S2 + disp`.
- Range guard form changes top-of-function register order: `x < a || x > b` vs `(unsigned long)(x - a) > n`.
- Scripts reuse dead parameters as variables in later blocks (moves r30/r31 reuse into place).
- Shared exit blocks (`RET1: return 1;`) placed where the target lays them out (after a sibling goto block):
  P0190 97.4 -> 99.3 alone.

## Round 6 batch 25 (P0232 Ninja Commander 53/53, P0167 PathManager 37/37, P0041 Enemy 29 -> 34)
- Our compiler holding `this+OFF` in a saved register (addi rX,this,OFF then lwz 0(rX)): `#pragma opt_common_subs off`
  around that one function (workaround), or write the first dominating access in a different form.
- Meta-wait loops in state functions: one counter variable per loop, declared in loop order.
- `1 << k` hoisted into the wrong volatile register: explicit `bit = 1 << k;` at the top of the outer loop body.
- A branch marked different on otherwise identical code can mean a whole later loop belongs inside an if.
- `build/tmp/fix6_b25/vt3.py` ranks variants by real diff-line count on a copy.

## Round 7 (weakest functions, 2026-12-04)

- Vtable + `@N@12@` thunk placement: a class's vtable and its thunks are emitted in the TU that defines the first
  virtual *declared* in the class. Declaring the dtor (defined in that file) first produced all 17 missing thunks
  in P0379 without changing slot order (overrides keep their slots).
- A thunk named `@N@12@X__BaseClass` where the target has `@N@12@X__MidClass` means the middle class is missing its
  override declaration (P0043 RS2_Actor_Enhanced_libs::Actor_TakeDamage).
- Records of stride 0x1c above 0x7FFF: vectors as `base + DISP + i*S` (displacement first); floats as
  `base + i*S + DISP` (no parentheses) to get the target `lfsx` form.
- `mfcr`/`srwi` loop condition: `while ((wsum < lim) != 0 && n <= cnt)`.
- Reusing a dead local can fix a register mismatch: `f((OBJ*)(lh = (unsigned long)m_obj))` (P0117).
- New static initializers need a `tools/sinit_map.json` entry (file -> fn_1_X) before fmatch can score them.
- A derived override of an already-matched base virtual: paste the base body and adjust (Dojo 56% -> OK).
- All loops sharing one counter register in the target: one function-scope `long i;` for every loop.
- An m_initVars value kept in a register across calls: the script cached it (`char* iv = (char*)m_initVars;`).
- A pointer argument computed first into a saved register: wrap the call in an inline taking the pointer.
- Pooled-bss static initializers: define each object separately in address order with `#pragma pool_data on` +
  `merge_float_consts on`; wrap functions whose strings are not pooled in push / `pool_data off` / pop.
- By-value struct records: `MSGLIB_SendMessage(*(S_Message*)(iv + j*0xc + 0x384))`.
- Hoisted-constant runs (`mr rX,r8` zero copies + `li -1`) before a loop: index with `i*0x2c + disp` and fold the
  displacement into later fields of an `[i-1]` copy.
- Null-checked `(Message_LIB*)this` cast gives the `cmpwi r31,0; beq` pattern.
- autoperm picks candidate functions from build/matched_rso.json: rerun tools/progress.py first if it is stale.
- Pooled-unit statics: separate definitions in address order, `object X; #define X (*(T*)&X)` for objects; a struct
  holding them gives an out-of-line ctor and does not match. Base set up in the wrong order: `void** p = &first;`
  declared after the other base, then `p[k]`.
- A materialised `(a == K)` tested later: `!= 0` folds away, `> 0` keeps it.
- Original scripts do use real switch fallthrough (Breakable case 8 -> 10).
- Vector words copied as a pair (`lwz,lwz,stw,stw`): `{ long a = s.x; long b = s.y; d.y = b; d.x = a; } d.z = s.z;`
- Inline struct copy into a return slot: inline user copy ctor + `#pragma push / always_inline on / pop` around the caller.
- Inline by-value struct to a virtual call: POD view class whose method takes `POD*` + always_inline field copy;
  `volatile` on only the first source load gives "load all, then store all".
- A file spanning two units with pooled bss: put the later unit's statics first so the pool base is its label.
- An odd frame offset for a local float array can mean the original array was larger (`float tmp[5]`, 4 used).
- MWCC turns a >= 5-test `if (x == K1) ... else if` chain into a switch; raw hex literals against a `long` field
  (mixed signed/unsigned compares) keep the original sequential chain. A linear beq block is a real `switch`.
- One-iteration loop `for (i = 0; i < 1; i++)` + long-array indexing reproduces `addis rI,1; subi; lwzx` with i in
  a register (ResetDrone 25% -> OK).
- Inline S_DamageContext argument copy SOLVED (DV_DealDamage): always_inline POD copy, all loads in field order then
  all stores, only the first load volatile, call through a dummy `: public virtual SCR2CPP_Root` class at the slot.
  Not portable: keep the natural form in a comment for the native build. Check dummy-vtable slots against the asm.
- Offset-0 pooled string (`addi r5,r29,0`) fixed: with the three pooling pragmas write the strings as literals in
  that function and move the file's other `static const char` blobs after it.
- A constant kept in a saved register with no propagation: re-assign the same literal in an unrelated branch.
- `(cnt-1)*S + off`: folded in target -> `INST(cnt, off - S)`; kept subi -> `cnt - 1`.
- One named `object x = ObjMe();` can switch inlining off for a whole function: pass object/vector args inline.
- A static initializer never inlines a struct ctor or placement new; only plain global `object` variables give
  `b __ct__6objectFv`.
- Script callbacks with many `return 1` paths: SCR2CPP_Context + plain `return N;` per branch (explicit push/pop
  with a return macro gets its tails merged).
- `v = call(); return v;` can share a register with a dead local; `return call();` fixes it.
- objdiff resolves pooled `base + offset` stores to whatever symbol sits at that offset in our .bss: define
  neighbouring statics next to each other in address order.
- Universe slot tables with stride 0x2C: `((long*)SCR_go_GetUniverseInit())[i*11 + K/4]`.
- `#pragma always_inline on` around a function also inlines earlier same-file members; put
  `inline __attribute__((always_inline))` on the one helper instead.
- One load reused for a null test and a by-value object argument only if both use the same type.
- `((Message_LIB*)this)->MSGLIB_SendMessage(...)` keeps the null-checked virtual-base conversion.
- Inline component-wise vector add without `__ct__`: always_inline `AddInto(vector& d, a, b)` storing z, y, x.
- Vector locals with out-of-order slots: declare all uninitialised at the top in descending target-slot order.
- `x * (y * y)` in one expression can fix a float-register swap that cached locals do not.
- Inline wrapper argument written as an assignment (`f30 = Rand(..) * Sign(f30)`) forces strict right-to-left order.
- autoperm skips functions in its default done-file: pass `--done-file <scratch>` to retry.
- `lis` of a constant address leaves a loop only when used twice after inlining; string reuse makes repeated labels
  multi-use. `#pragma dont_reuse_strings on` + an inline helper owning the truly shared literals fixes it.
- With fp_contract on, `a + b*(float)i` fuses into fmadds; compute the product into a local for fmuls + fadds.
- Inside a `#pragma dont_inline on` region, wrap one function in push / `dont_inline off` / pop to use an inline
  wrapper there (always_inline does not override the region).
- A float constant loaded into f31 just before a wait loop is a hoisted literal: write it inline in the compare.
- Check string label bytes on otherwise exact pooled functions: a wrong debug string (`!!!` vs `!!`) shows there.
- A pooled bss pair dtk sized at 8 bytes with no label at +4 is two 4-byte statics (an array gives addi + stw 4(rT)).
- Inline lfs/stfs copy into a named vector instead of NRVO: always_inline `CopyV(vector& d, const vector& s)`.
- Inline Matrix44 return copy: NRVO `r`, 12 float copies, `*(struct{long w[3];}*)&r.m[12] = ...`, last float.
- A 10+ test if-chain on one expression becomes a signed binary switch tree; alternate two spellings of the
  subject (`s[2]` / `*(unsigned long*)((char*)s + 8)`) to keep the linear chain.
- Two hoisted pooled bases in the wrong lis order: declare both uninitialised, assign in target order.
- A store before the next statement's loads in the target usually means the statements are swapped in source.
- Universe-table index before the second SCR_go_GetUniverseInit call: one expression, no local.
