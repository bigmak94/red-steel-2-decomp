# Agent guide: matching decompilation of Red Steel 2 (RD2E41) — Ai2CppWiiFinal.rso

You are writing C++ that, when compiled with the original compiler and flags, produces
**byte-identical machine code** to the original game, function by function.
The code in this module is game-script logic that Ubisoft's "SCR2CPP" tool generated as C++,
so it is very regular. Every function already has its real mangled C++ name.

Project root: `C:\Users\vbess\red_steel2_decomp` (run all commands from there, using the Bash tool).

Also read `docs/DISCOVERIES.md` (layouts and tricks found by other agents).

## Tools (the only ones you need)

```
python tools/fmatch.py asm <mangled_symbol>        # target PowerPC assembly of a function (+ demangled name)
python tools/fmatch.py check <file.cpp> [symbol...] # compile your file, diff every function in it vs the original
python tools/fmatch.py check <file.cpp> <symbol> -q # only the score line
python tools/fmatch.py find <text>                 # search function names
python tools/fmatch.py vtable <ClassName>          # original vtable = the class's virtual functions, in order
python tools/fmatch.py data <label>                # contents of a data label, e.g. the text of a string literal
python tools/classgen.py <ClassName>               # GENERATED class declarations: full inheritance chain, interfaces,
                                                   # members at real offsets, all virtual functions in vtable order,
                                                   # all NON-virtual methods, forward declarations. START FROM THIS.
python tools/asm2c.py <mangled_symbol>             # draft C for STRAIGHT-LINE functions (big Init/Settings/Descriptor
                                                   # functions full of m_initVars stores and calls). No branches/loops:
                                                   # hand-fix those parts, then verify with check.
```

String literals: when the asm loads `lbl_1_rodata_XXX` (or `lbl_1_data_XXX`) and passes it as a
`char*`, run `python tools/fmatch.py data lbl_1_rodata_XXX` and write the exact string as a normal
C string literal `"..."`. `check` compares the bytes, so the real text is required for 100%.
Copy the text between the quotes of `.string "..."` VERBATIM into your C literal: the escape
syntax is the same as in C (`\\` is one backslash, `\n` a newline). Do not add or remove backslashes.
Never use a placeholder string or an `extern` label for a literal.

`check` prints `[OK]` for a 100% byte match, otherwise a percentage plus a side-by-side diff:
`TARGET (original) | YOURS`. Markers: `R` replaced, `+`/`-` inserted/deleted, `A` argument
differs, `O` opcode differs. Lines like `lis r3, @F_0000803f@ha | lis r3, @37@ha` where only the
constant's NAME differs are fine: `check` compares the constant/string bytes and gives [OK] when they
are equal. If such a line keeps a function below 100%, the VALUE differs (wrong float or wrong text).

Compiler and flags are fixed in `tools/fmatch_flags.json`. **Never change them** and never
pass `--cc` or `--flags`. If you think the compiler is wrong, say so in your report.

## Your output

* You are given a packet id (e.g. `P0042`) and a list of functions in address order.
  The functions belong to one or more classes. Write **one file per class**, named
  `src/Ai2CppWiiFinal/<packet>_<ClassName>.cpp` (e.g. `src/Ai2CppWiiFinal/P0042_RS2_Weapon_libs.cpp`).
  Each class is a separate translation unit in the original: a function of class A must not
  be visible (defined) in class B's file, otherwise the compiler inlines it where the original
  made a real call.
* **Temporary files**: other agents run at the same time. Put ALL scratch/backup/experiment files in
  `build/tmp/<packet>/` (e.g. `build/tmp/P0042/`, create it with `mkdir -p`), never in a shared temp
  or scratchpad directory and never with generic names elsewhere. Before overwriting your real
  file from a backup, check the backup is yours.
* Only create/edit files starting with your packet prefix. Never edit other files in `src/`,
  `include/`, `tools/`, `docs/` or `config/`.
* Each file must be **self-contained**: `#include "ai2cpp/scr2cpp.h"` and then declare
  every class, struct and function you need locally in that file. (Duplicating a class
  declaration in several files is fine and expected.)
* Functions of the helper classes `vector`, `object`, `SCR2CPP_Context` and
  `SCR2CPP_BaseModel` are already done in scr2cpp.h: never define them yourself. The free operators
  `vector * float`, `float * vector`, `vector / float` are in `ai2cpp/vector_ops.h`: include it.
* Every function in your assigned list should be in one of your files, in address order, even if not matched.
  For a function you could not get to 100%, keep your best attempt and put
  `// NONMATCHING: <percent>% <short reason>` on the line above it.
* The file must compile. A compile error means zero progress for the whole file.
* **Never write placeholder/stub bodies** (e.g. an empty `{}` or `return 0;`) for functions you
  have not really decompiled: CodeWarrior inlines small functions defined earlier in the same
  file into their callers, which breaks callers that already matched. For a function you
  did not attempt, only DECLARE it in the class. Only real attempts get a body.
* Symbols named like `@80@12@Foo__5ClassFv` are compiler-generated thunks; they are not in your
  list and you never write them.
* **Persistence is required.** Attempt every function in your list. Do not stop and report
  until each function is either `[OK]` or has had several genuine attempts. Large functions
  (500+ bytes) are worth it: they are mostly long sequences of the simple patterns below.

## How to work

1. Run `python tools/fmatch.py asm <symbol>` for each function. The `#` comment line above
   `.fn` shows the demangled signature (class, method, parameter types).
2. Write the function, run `check`, read the diff, adjust, repeat. Stop iterating on one
   function after ~8 attempts that do not improve it; mark it NONMATCHING and move on.
3. Do the small/easy functions first. Breadth beats perfection.
4. At the end, run `check` on the whole file and report the final per-function results.

## Calling convention / reading the assembly (PowerPC, CodeWarrior)

* Each asm line is `/* ADDR FILEOFF  BYTES */ instr`. The FIRST column is the address (what `.L_xxxx`
  labels and jump tables refer to); the second is only the file offset (+0xE0 in the RSO). Ignore it.

* Arguments: integers/pointers in r3, r4, r5, ... ; floats in f1, f2, ... . `this` is r3.
  Return value in r3 (int/pointer) or f1 (float).
* `bl X` = call. `b X` as the last instruction = tail call. `blr` = return.
* `lwz rD, off(rA)` = load 32-bit field at `off`; `stw` store; `lfs/stfs` float load/store;
  `lbz/stb` byte, `lhz/lha/sth` 16-bit.
* `lis rX, sym@ha` + `addi/lwz/lfs ..., sym@l(rX)` = address/value of a global symbol `sym`.
  `@F_xxxxxxxx` symbols are float literals: the hex is the little-endian byte order of the
  float. e.g. `@F_0000803f` = 0x3f800000 = 1.0f, `@F_00000000` = 0.0f, `@F_00002041` = 10.0f.
  Decode with: `python -c "import struct;print(struct.unpack('<f',bytes.fromhex('0000803f'))[0])"`.
* Stack frame: `stwu r1, -N(r1)` creates it; locals live at `off(r1)`.
  `stmw r30, ...`/`lmw` or `bl _savegpr_28`/`_restgpr_28` save callee registers — these come
  out automatically from the compiler; do not try to write them.
* `extsh r0, r4 ; cmpwi r0, 0` at the start of a constructor = the hidden "most-derived" flag
  for virtual inheritance. Generated by the compiler, not by you.

## The class model (verified)

Every generated class virtually inherits a root object holding the script and its OBJ:

```cpp
class SCR2CPP_Root {            // the virtual base, at the END of every object
public:
    SCR* m_scr;   // +0
    OBJ* m_obj;   // +4
};
class SCR2CPP_BaseModel : public virtual SCR2CPP_Root {   // gives the vtable
    virtual void Cast_Quest_LIB() {} ... Cast_Ingredient_LIB, Cast_Message_LIB, Cast_CheckPoint_LIB, Cast_Damage_LIB
};
```

Object layout: `+0` pointer to the virtual base, `+4` vtable, then the class's own fields.
So in assembly, `lwz r4, 0x0(r3) ; lwz r4, 0x0(r4)` means `this->m_scr`, and
`lwz r4, 0x0(r3) ; lwz r4, 0x4(r4)` means `this->m_obj`. Other `lwz rX, off(r3)` loads are
the class's own members: declare members at exactly those offsets (use `char pad[N];`
fillers if needed).

Each script has a `<Name>_libs` class (the library: helper methods) and usually a model class
`<Name>` deriving from it. **They are in different translation units**: put a class's
methods in the file you are given and only *declare* (do not define) methods of other classes.
Calls to a function defined in another file must stay calls (`bl`), so never give a body to a
function that is not in your assigned list (exception: inline helpers already in scr2cpp.h).

## Verified patterns (these all match 100%)

`include/ai2cpp/scr2cpp.h` provides `SCR`, `OBJ`, `MTH_tt_Vector3`, `vector`,
`SCR2CPP_Context`, `SCR2CPP_Root`, `SCR2CPP_BaseModel`, `SCR_go_*`. Read it once.

```cpp
#include "ai2cpp/scr2cpp.h"

class Geea_DBG_StaticMine_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;        // 0x8
    void* m_initVars;    // 0xC
    void* m_staticVars;  // 0x10
    Geea_DBG_StaticMine_libs(SCR* scr);
    ~Geea_DBG_StaticMine_libs();
    static void StaticInit();
    void Init(SCR* scr);
};

// Constructor: __ct__24Geea_DBG_StaticMine_libsFP3SCR
Geea_DBG_StaticMine_libs::Geea_DBG_StaticMine_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}
Geea_DBG_StaticMine_libs::~Geea_DBG_StaticMine_libs() {}   // __dt__: calls __dl__ when flag > 0
void Geea_DBG_StaticMine_libs::StaticInit() {}            // single blr
void Geea_DBG_StaticMine_libs::Init(SCR* scr) {}          // single blr
```

A model class deriving from a `_libs` class (its own ctor re-does the same assignments into
its OWN members, which shadow the base's ones):

```cpp
class Geea_DBG_StaticMine : public Geea_DBG_StaticMine_libs {
public:
    void* m_vars; void* m_initVars; void* m_staticVars;   // 0x14, 0x18, 0x1C
    Geea_DBG_StaticMine(SCR* scr);
    ~Geea_DBG_StaticMine();
    static Geea_DBG_StaticMine* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    long _Geea_DBG_StaticMine_Track();
    static long TRACK_Geea_DBG_StaticMine_Track(void* self, unsigned long);
    virtual void Cast_Quest_LIB() {}   // + the other 4 Cast_*_LIB if they appear for this class
};
Geea_DBG_StaticMine::Geea_DBG_StaticMine(SCR* scr) : Geea_DBG_StaticMine_libs(scr) {
    m_scr = scr; m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr); m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}
Geea_DBG_StaticMine::~Geea_DBG_StaticMine() {}
Geea_DBG_StaticMine* Geea_DBG_StaticMine::Create(SCR* scr) { return new Geea_DBG_StaticMine(scr); }
void Geea_DBG_StaticMine::StaticInit() { Geea_DBG_StaticMine_libs::StaticInit(); }  // "b" tail call
long Geea_DBG_StaticMine::TRACK_Geea_DBG_StaticMine_Track(void* self, unsigned long) {
    return ((Geea_DBG_StaticMine*)self)->_Geea_DBG_StaticMine_Track();             // "b" tail call
}
```

Script methods open a context with an RAII guard. The assembly
`addi r3, r1, 0x8 ; lwz r4,0(rThis) ; lwz r4,0(r4) ; bl SCR2CPP_PushContext` at the start and
`addi r3, r1, 0x8 ; bl SCR2CPP_PopContext` at the end is:

```cpp
long RS2_Weapon_libs::Weapon_Upgrade(ViD_tt_Stock_& stk) {   // Weapon_Upgrade__15RS2_Weapon_libsFR13ViD_tt_Stock_
    SCR2CPP_Context ctx(m_scr);
    Weapon_AddUpgrade(*(long*)&stk);        // lwz r4, 0x0(r31) -> first word of the stock
    return 0;
}
```

(For a return inside the guarded scope, the PopContext call is emitted before the return
automatically. Use normal `return x;`.)

Constructor initialisation of member objects, virtual bases, vtables, `__nw`/`__dl`,
`_savegpr`/`stmw` — all generated by the compiler from ordinary C++.

### Classes with interfaces: Message_LIB, CheckPoint_LIB, Damage_LIB, Quest_LIB, Ingredient_LIB (verified)

Most classes also inherit some of these five interface classes VIRTUALLY. They are fully
declared in `include/ai2cpp/interfaces.h` — `#include "ai2cpp/interfaces.h"` (it includes
scr2cpp.h) and never redeclare them. Signs in the constructor: calls to `__ct__11Message_LIBFv`,
`__ct__14CheckPoint_LIBFv`, ... and `Init__11Message_LIBFP3SCR` etc.

**Always start by pasting the output of `python tools/classgen.py <Class>`** into your file (it emits
the whole parent chain, e.g. RS2_Actor_libs -> RS2_Actor -> ... -> your class, with the right interface
virtual bases and every virtual function in vtable order; verified to reproduce the original layout).
Then add data members with `char` padding at the offsets seen in the asm, fix any inferred return
type that is wrong, and add the non-virtual methods you need. For reference, `fmatch.py vtable <Class>`
shows the raw vtable: the first block lists
the class's virtual functions in order — declare exactly those (that are not already inherited
with the same signature) as `virtual`, in that order. The blocks after a `0, 0` pair are the
interface vtables; their `@NN@12@...` thunks are generated automatically from your overrides.

Verified example (`RS2_Mover_libs` / `RS2_Mover`, all 100% incl. thunks):

```cpp
#include "ai2cpp/interfaces.h"
class RS2_Mover_libs : public SCR2CPP_BaseModel, public virtual Message_LIB, public virtual CheckPoint_LIB {
public:
    void* m_vars; void* m_initVars; void* m_staticVars;   // 0x10 0x14 0x18 (0x0 vbptr Root, 0x4 vptr, 0x8/0xC vbptrs of the interfaces)
    char pad1C[0x34 - 0x1C];                               // other members; Root starts where the class ends
    RS2_Mover_libs(SCR* scr);
    virtual ~RS2_Mover_libs();                                      // order = `vtable RS2_Mover_libs`
    virtual void Mover_AddImpactArea(long, long, long, vector, vector, vector);
    virtual void MSGLIB_DoAction(long action);
    virtual long MSGLIB_ParseMessage(SCR_tt_StringID_ id, long arg);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_ id);
    virtual void Actor_CheckpointExchange(long* data, long mode);
    virtual void Actor_CheckpointPersistancy();
    void Init(SCR* scr);
};
RS2_Mover_libs::RS2_Mover_libs(SCR* scr) {
    Message_LIB::Init(scr);            // one call per interface, in the order seen in the asm
    CheckPoint_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);                         // _libs ctors end with Init(scr) (vanishes when Init is empty+inlined)
}
// in the RS2_Mover file (re-declare RS2_Mover_libs there WITHOUT defining its functions):
class RS2_Mover : public RS2_Mover_libs {
public:
    void* m_vars; void* m_initVars; void* m_staticVars;   // 0x34 0x38 0x3C
    RS2_Mover(SCR* scr);
    virtual ~RS2_Mover();
    static RS2_Mover* Create(SCR* scr);
};
RS2_Mover::RS2_Mover(SCR* scr) : RS2_Mover_libs(scr) {
    m_scr = scr; m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr); m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}
RS2_Mover::~RS2_Mover() {}
RS2_Mover* RS2_Mover::Create(SCR* scr) { return new RS2_Mover(scr); }   // `li r3, <size>` = sizeof(RS2_Mover)
```
Use the `li r3, N` before `__nw__FUl` in `Create` and the `addi rX, r3, N` offsets at the top of
the constructor to size your padding: the virtual bases (Root 8 bytes, each interface 0x10
bytes) are placed after the class's own members, in inheritance order.

### Cast_*_LIB overrides (verified)

The five `Cast_Quest_LIB / Cast_Ingredient_LIB / Cast_Message_LIB / Cast_CheckPoint_LIB /
Cast_Damage_LIB` methods return a pointer to an "interface" class that the model inherits
VIRTUALLY. A model override looks like `cmpwi r3,0 ; beqlr ; lwz r3, 0x8(r3) ; blr` and is:

```cpp
class CheckPoint_LIB : public virtual SCR2CPP_Root { /* ... */ };   // declare locally
class RS2_Tutorial : public RS2_Tutorial_libs, public virtual CheckPoint_LIB {
public:
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() { return this; }   // the offset (0x8) comes from the layout
};
```
A bare `blr` override is just `{}` (no return statement), like the base versions in scr2cpp.h.
Inline virtual functions are only emitted if the class's vtable is emitted, i.e. the file
defines at least one non-inline virtual function or constructor of that class.

### Returning `object` / `vector` by value

Class-type return values use a hidden pointer: the caller passes the return slot in r3, so
`this` moves to r4 and the first real argument to r5. If you see that, the function returns
`object` or `vector`. Both classes in scr2cpp.h already behave correctly for this; just write
`object Foo();` / `vector Foo();`.

## Matching tips (CodeWarrior)

* **Stack slot order**: if two locals have swapped stack offsets, swap their declaration order.
  The first-declared local usually gets the HIGHER stack offset.
* Register allocation differences (`A` lines with different register numbers only) usually
  come from expression order, temporaries, or declaring a variable vs. using an expression
  inline. Try: introduce/remove a temporary variable; reorder independent statements;
  change `if (a) {..} else {..}` to `if (!a)`; change `int` vs `long` vs `unsigned`.
* `extsb`/`extsh`/`clrlwi rX, rY, 24` = char / short / unsigned char conversions — choose
  parameter and variable types accordingly (`char`, `short`, `unsigned char`, `bool`...).
* `fcmpu`/`fcmpo` = float compare. `fctiwz` = float->int cast. `xoris ... 0x8000` + `lfd`
  + `fsubs` = int->float conversion.
* A `bl` to a function that is not in the target means you defined something inline that
  should be external (or vice versa). Calls in the target that you made inline mean you gave
  the callee a body: remove it, just declare it.
* `object` (mangled `6object`) is a 4-byte script handle class passed by value; `vector`
  (`6vector`) is a 12-byte float x,y,z class. Both are in scr2cpp.h / declare as needed.
* Mangled names encode the parameter types exactly. If `check` says `[--] ... not found in
  your object`, your signature (class name, method name, parameter types, const) is wrong.
  Common codes: `l`=long, `i`=int, `Ul`=unsigned long, `f`=float, `b`=bool, `c`=char,
  `Uc`=unsigned char, `s`=short, `v`=void, `P`=pointer, `R`=reference, `C`=const,
  `F...` begins the parameter list, `<N><Name>` = class name of length N.
  e.g. `Foo__9MyClassFlR13ViD_tt_Stock_` = `MyClass::Foo(long, ViD_tt_Stock_&)`.
  `__ct`=constructor, `__dt`=destructor, `__vt`=vtable, `__nw`=operator new, `__dl`=delete.

## Report back (final message)

* the file you wrote,
* counts: how many functions 100% / total assigned,
* a list of the NONMATCHING ones with their percentage,
* any discovery that would help other agents (a new verified pattern, a type layout, a likely
  real class/struct definition). Keep the report short.

- Do NOT spawn subagents. If you run short of room, finish the functions you have, then work through the big ones last, one at a time.

- Some packets contain FREE functions (script libraries like Debug_Lib, Global_Lib, TRIGGER_TEST_LIB) and the packet class list is wrong for them. Then skip classgen and write one file per library: `PNNNN_<Library>.cpp`.
