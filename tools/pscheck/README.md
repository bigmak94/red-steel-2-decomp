# pscheck: the plain C version of a paired-single routine against its assembly

The engine math of Red Steel 2 has hand-written Gekko paired-single assembly. A port to another machine needs
a plain C version of each such routine, and it has to compute the same thing. This tool runs the original
assembly (on a model of the Gekko FPU) and the C version side by side, on the host, and compares the results.
It is the harness of GitHub issue #5.

## How to run

    python tools/pscheck/pscheck.py                       everything in src/LyN/MTH and src/LyN/math
    python tools/pscheck/pscheck.py FILE.cpp ...          the functions and macros of these files
    python tools/pscheck/pscheck.py fn_8003A7FC CosSin    by name
    python tools/pscheck/pscheck.py FILE.cpp -v           also notes, generated file, compiler output
    python tools/pscheck/pscheck.py --selftest            model test, then the copies in selftest/ against selftest/EXPECTED
    python tools/pscheck/pscheck.py --model-test          the FPU model against hand-computed values
    python tools/pscheck/pscheck.py --survey              every mnemonic and operand form in the sources
    python tools/pscheck/pscheck.py --dry-run FILE.cpp    can the harness run the asm side? (checks nothing)
    python tools/pscheck/enccheck.py                      operand orders against the original main.dol

Needs Python 3 (standard library only) and a host C++ compiler with a correct `std::fma` and
`-ftrivial-auto-var-init=zero` (GCC 12 or later): `CXX` if set, else `g++` on PATH, else
`tools_src/w64devkit/bin/g++.exe`. Functions that load constants from `.sdata2` (`lfs f2, lbl_8054F34C(r2)`)
also need `orig/RD2E41/sys/main.dol` and `config/RD2E41/symbols.txt`: the constants are read from the game.
Generated programs go to `build/tmp/pscheck/gen/` (kept with `--keep`). `-j N` sets the number of compilers
running at once (default 2, at most 4). A unit takes a few seconds.

Exit code: 1 if anything FAILs; with `--strict` also if anything is NOT CHECKED; 0 otherwise.

## The source convention

    #ifdef __MWERKS__
    <the existing code with asm, unchanged>
    #else
    // PORT NOTE: plain C form of the paired-single code above (tools/pscheck).
    <plain C/C++>
    #endif

around a whole function, around one asm block together with its register declarations, or around a `#define`
(the `#else` side is then a second `#define` of the same macro). Prototypes may sit inside an alternative too
(see `selftest/cossin.cpp`, where the C side returns a struct). Working examples of every shape are in
`selftest/`. Asm that is not inside such an alternative, or whose `#ifdef` has no `#else`, is listed as
NOT CHECKED.

## What is compared

For each unit (a function, or a macro wrapped in a function of its own) the tool writes one C++ program with:

- **REF**: the `__MWERKS__` side. C++ code stays as it is; each asm instruction becomes a call into `gekko.h`,
  `register float` variables become model registers, a whole `asm` function gets r3.., f1.. from its prototype.
- **PORT**: the `#else` side, compiled as it is, with FP contraction off (`-ffp-contract=off`).
- **Types and data**: only what the unit needs, cut out of the source file and the headers it includes with
  `#include "..."`. The types are mirrored this way, not taken by including `include/LyN/lyn.h` under a shim:
  that header has four declarations, and every source file declares its own structs next to its code, so there
  is no shared header that could be included. Struct layouts are verified against the Wii layout (offsets in the
  asm are Wii offsets); a struct that comes out different on the host (pointers) is NOT CHECKED.
- **Callees**: a function defined in the same file that is itself a checked unit is used for real (REF calls its
  translated asm, PORT its C side). Functions of the C library (`sqrtf`, ...) are the host's. Everything else is
  replaced, for both versions, by the same deterministic stand-in: its outputs are a fixed linear mix of its
  inputs, so the same arguments give the same results and a wrong argument shows. The report says which is which.
- **Inputs**: 512 cases from a fixed seed: zeros, negative zeros, unit axes / identity, unit vectors / rotation
  matrices, scaled rotations, four magnitude ranges (0.001..0.1, 0.1..10, 10..1000, 1e3..1e5) and mixed
  magnitudes; every fourth case with pointer parameters of the same type pointing to the same object.
- **Outputs**: the return value (both halves of f1 for a function that returns a pair), every float and integer
  of every object passed by pointer, every writable global the unit uses, and guard bytes around each object.
  Floats must agree within the tolerance; integers and bytes exactly; +0 against -0 is accepted and counted in a
  note.

Tolerance: 8 units, a unit being FLT_EPSILON times the largest magnitude that took part in the reference
computation (operands, intermediate and final results). The asm fuses multiply-adds and orders sums its own way;
plain C does not, and the difference is a few rounding errors of the largest term. `overrides.py` holds the
per-function settings (tolerance, input domain, arrays, no aliasing, pair return), each with a `why` that is
printed with the result.

## Reading the result

    PASS         MTH_Matrix44Mul33  (line 10)  512 cases, 9 output values, max abs err 512, max rel err 4.25e-05, worst 0.972 of 8 allowed units

`9 output values`: how many distinct floats, integers or bytes either version wrote at least once. `worst 0.972
of 8 allowed units`: the largest difference seen, in tolerance units. `the asm ran in N of the cases` appears when
the C code around a block did not always reach it.

**PASS means**: on these sampled inputs the C side gives the same outputs as the asm *as it is written in our
source*, within the tolerance. It does not mean:

- that the asm is the game's. Our asm is trusted only as far as the function matches the original binary:
  `python tools/fmatch.py check FILE -q` prints `[OK]` for a byte-identical function. Check that first.
- that the two agree on inputs that were not sampled (NaN and infinity inputs are not generated; a branch the
  inputs never take is not exercised; an input domain set in `overrides.py` excludes everything outside it).
- that the C side is bit-identical. Differences inside the tolerance, and +0 against -0, pass.
- anything about the callees that were replaced by stand-ins, or about the callers.

**FAIL** shows the number of differing cases and the first one: kind of input, which output, expected (asm),
got (C), and all inputs.

**NOT CHECKED** always comes with a reason. The tool refuses rather than guesses: an instruction or operand
form it does not model, a register half the asm never defined (see below), an access outside the objects it
was given, a function it cannot build inputs for, C that does not compile on the host, no `#else` side, asm that
no input reached, or nothing to compare (no return value and no byte written).

## The model (gekko.h) and what backs it

Semantics follow Dolphin's interpreter (`Interpreter_Paired.cpp`, `Interpreter_FloatingPoint.cpp`,
`Interpreter_LoadStorePaired.cpp`, `Interpreter_FPUtils.h`, `FloatUtils.cpp`): a register is a pair of doubles;
single results are rounded once; the multiplicand C is cut to 25 bits (`Force25Bit`); single multiply-adds are
fused with Dolphin's double-rounding correction; the non-IEEE mode the game runs in (`PPCSetFpNonIEEEMode`,
called from `src/sdk/os/OS.c`) flushes denormal single results to zero; `stfs` and `psq_st` convert differently;
`frsqrte` uses Dolphin's table.

Supported instructions, operands as written in the source, meaning in terms of the operand names:

| written form | result |
|---|---|
| `psq_l fD, d(rA), W, I` | W=0: (m[0], m[1]); W=1: (m[0], 1.0). I must be 0 (GQR0, plain floats) |
| `psq_st fS, d(rA), W, I` | W=0: both halves; W=1: ps0 only. Single conversion flushes denormals to zero |
| `lfs fD, d(rA)` | D = (m, m): both halves |
| `stfs fS, d(rA)` | stores ps0 |
| `ps_add fD, fA, fB` | A + B, per half |
| `ps_sub fD, fA, fB` | A - B |
| `ps_div fD, fA, fB` | A / B |
| `ps_mul fD, fA, fC` | A * C |
| `ps_muls0 fD, fA, fC` | A * C.ps0 (both halves) |
| `ps_muls1 fD, fA, fC` | A * C.ps1 |
| `ps_madd fD, fA, fC, fB` | A * C + B, fused |
| `ps_msub fD, fA, fC, fB` | A * C - B, fused |
| `ps_nmadd fD, fA, fC, fB` | -(A * C + B) |
| `ps_nmsub fD, fA, fC, fB` | -(A * C - B) |
| `ps_madds0 fD, fA, fC, fB` | A * C.ps0 + B, fused |
| `ps_madds1 fD, fA, fC, fB` | A * C.ps1 + B, fused |
| `ps_sum0 fD, fA, fC, fB` | (A.ps0 + B.ps1, C.ps1) |
| `ps_sum1 fD, fA, fC, fB` | (C.ps0, A.ps0 + B.ps1) |
| `ps_sel fD, fA, fC, fB` | per half: A >= -0.0 ? C : B |
| `ps_merge00 fD, fA, fB` | (A.ps0, B.ps0) |
| `ps_merge01 fD, fA, fB` | (A.ps0, B.ps1) |
| `ps_merge10 fD, fA, fB` | (A.ps1, B.ps0) |
| `ps_merge11 fD, fA, fB` | (A.ps1, B.ps1) |
| `ps_mr fD, fB` | copy of both halves |
| `ps_neg fD, fB` | -B |
| `ps_abs fD, fB` | |B| |
| `ps_nabs fD, fB` | -|B| |
| `ps_cmpu0 crF, fA, fB` | compares ps0 |
| `ps_cmpu1 crF, fA, fB` | compares ps1 |
| `ps_cmpo0 crF, fA, fB` | compares ps0 |
| `ps_cmpo1 crF, fA, fB` | compares ps1 |
| `fmr fD, fB` | ps0 only; ps1 of D kept |
| `fneg fD, fB` | ps0 only |
| `fabs fD, fB` | ps0 only |
| `fnabs fD, fB` | ps0 only |
| `frsp fD, fB` | round to single, both halves |
| `frsqrte fD, fB` | table estimate of 1/sqrt(B), ps0 only |
| `fadds fD, fA, fB` | A + B, result in both halves |
| `fsubs fD, fA, fB` | both halves |
| `fdivs fD, fA, fB` | both halves |
| `fadd fD, fA, fB` | double, ps0 only |
| `fsub fD, fA, fB` | double, ps0 only |
| `fdiv fD, fA, fB` | double, ps0 only |
| `fmuls fD, fA, fC` | A * C, both halves |
| `fmul fD, fA, fC` | double, ps0 only |
| `fmadds fD, fA, fC, fB` | A * C + B, fused, both halves |
| `fmsubs fD, fA, fC, fB` | A * C - B |
| `fnmadds fD, fA, fC, fB` | -(A * C + B) |
| `fnmsubs fD, fA, fC, fB` | -(A * C - B) |
| `fsel fD, fA, fC, fB` | A >= -0.0 ? C : B, ps0 only |
| `fcmpu crF, fA, fB` | compares ps0 |
| `fcmpo crF, fA, fB` | compares ps0 |

Also: `fcmpu` / `fcmpo` / `ps_cmp*` set a CR field (lt, gt, eq, un) for `blt bge bgt ble beq bne bun bnu bso bns`
(with or without a field, with `+` / `-` hints), `cror`, `b`, `blr`, labels, and the integer instructions
`li mr addi la ori oris cntlzw lwz stw cmpwi cmplwi`. Operands may be physical registers (`f0`, `r3`), register
variables, `d(reg)`, `symbol(r2)` and struct member offsets.

Note the written order of the four-operand forms: `fD, fA, fC, fB`. `ps_sum0 fD, fA, fC, fB` gives
(A.ps0 + B.ps1, C.ps1): the third written operand is C, not B.

Three things check this table:

- `--model-test`: 117 small asm programs run through the translator and the model, against values computed by
  hand in `modelcases.py` (every supported mnemonic; rounding ties, fused against unfused, the 25-bit cut,
  denormal flush, the frsqrte table, which instructions touch ps1, the compare / branch truth table), and 16
  programs the translator must refuse.
- `enccheck.py`: finds each asm block of the sources in the original `main.dol` and checks, operand by operand,
  that the register written in the source sits in the instruction field the table says. It also swaps operands
  of the table and reports the mnemonics for which the binary cannot tell the orders apart (ps_sum1 C/B and
  ps_merge10 A/B among them: every use in the sources has the same register in both places), and those no matched
  block uses at all (modelled from Dolphin alone).
- `--selftest`: see below.

Refused instructions (the unit is NOT CHECKED):

| instruction | why |
|---|---|
| `bctr` | indirect branch |
| `bctrl` | indirect call |
| `bl` | calls a function from inside the asm |
| `blrl` | indirect call |
| `fres` | hardware reciprocal estimate table is not modelled |
| `lfd` | double load (the harness keeps data as 32-bit words) |
| `lfsu` | load with update |
| `lfsx` | indexed load |
| `mfspr` | reads a special-purpose register |
| `mtspr` | writes a special-purpose register (the GQRs set the psq_l/psq_st quantisation) |
| `ps_res` | hardware reciprocal estimate table is not modelled |
| `ps_rsqrte` | paired reciprocal square root estimate is not modelled |
| `psq_lu` | paired load with update |
| `psq_lx` | indexed paired load |
| `psq_stu` | paired store with update |
| `psq_stx` | indexed paired store |
| `stfd` | double store (the harness keeps data as 32-bit words) |
| `stfsu` | store with update |
| `stfsx` | indexed store |

`psq_l` / `psq_st` with a GQR index other than 0 are refused as well (GQR2..5 hold quantised formats).

**Undefined register halves.** The model tracks, for each half of each register, whether the asm of the unit
defined it. `psq_l`, `lfs`, the paired and the single-precision instructions define what they write; a float that
C code assigns to a register variable defines ps0 only (a constant defines both: the compiler loads it with
`lfs`); a physical register the block never wrote is undefined. If an undefined half reaches an output or a
compare, the unit is NOT CHECKED: what the game computes there depends on code this tool does not see.

## Selftest

`selftest/` holds copies of real functions with hand-written C sides, and `selftest/EXPECTED` the result each
must give, with a piece of text the report must contain for FAIL and NOT CHECKED (failing for another reason
fails the selftest):

- 15 units that must PASS: negate, identity setter (ps_merge00), transpose (whole asm function), 4x4 and 3x3
  products (ps_madds, ps_sum), 2D cross product, add-scaled, min/max with ps_sel, scalar sin (fcmpo, cror,
  branches, constants from the game), `fn_80037CE0` (ps_cmpu0/1 + bgt, pair in f1) and `CosSin` which calls it,
  `MTH_Vec3BlendRotate` (asm between C code, nine stand-in callees, `__fsel`), two asm macros, and 1/sqrt with
  frsqrte.
- 3 deliberately wrong C sides that must FAIL: a transpose with one index not transposed, a transpose that is
  only wrong in place, a matrix product with the operands swapped.
- 8 units that must be NOT CHECKED: GQR2 load, undefined ps1, no output, no `#else`, a register the block never
  wrote, `ps_res`, C that does not compile, asm that is never reached.

## Known limits

- The unit is the whole function that holds the asm. Member functions, functions that take `void*` or a class
  the file only names, that read a global pointer, that return a pointer, and macros whose arguments are
  registers of the caller are NOT CHECKED. `--dry-run` shows this before any C is written.
- One tolerance scale per case (the largest magnitude in the computation). When inputs of very different
  magnitude meet, a wrong small output can hide under it; the max rel err on the PASS line is the hint.
- Not modelled: FPSCR flags and exceptions, NaN payloads, denormal doubles, rounding modes other than nearest,
  `fres` / `ps_res` / `ps_rsqrte`, quantised loads and stores, indexed and update forms.
- Integer registers are host words; `lwz` / `stw` use host byte order; `li` with a negative value is only right
  as a 32-bit quantity.
- `__fsel`, `__fabs`, `__fabsf`, `__fnabs` in C code are defined for the host; `__fres` and `__frsqrte` are refused.
- Locals without an initialiser are zero in both versions (compiler option), so code that reads an uninitialised
  local behaves the same in both instead of at random.
- Static locals are not reset between cases and not compared.
- A stand-in says nothing about the real callee: a unit that only passes because a stand-in ignores something is
  not caught.

## Files

| file | what |
|---|---|
| `pscheck.py` | the driver: units, generated program, build, run, report, `--selftest`, `--model-test`, `--survey`, `--dry-run` |
| `cwasm.py` | reads the sources: comments, `__MWERKS__` sides, functions, macros, asm blocks, instructions, structs |
| `translate.py` | asm to C++ on the model; `FIELDS` is the one table of written operand orders |
| `gekko.h` | the FPU model |
| `pscheck_rt.h` | runtime of a generated program: inputs, stand-ins, comparison, verdict |
| `overrides.py` | per-function settings, each with its reason |
| `modelcases.py` | the hand-computed cases of `--model-test` |
| `enccheck.py` | operand orders against the original binary |
| `selftest/` | the selftest sources and `EXPECTED` |
