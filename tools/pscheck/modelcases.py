"""Test cases for the FPU model and the translator (`python tools/pscheck/pscheck.py --model-test`).

Every case is a few lines of assembly AS WRITTEN IN THE SOURCES, the register and memory contents before,
and the contents expected after. pscheck.py translates the lines with translate.py, runs them on the model
of gekko.h and compares bit for bit. So a case tests the whole path a real asm block takes: the written
operand order, the field table, and the arithmetic.

The expected values were worked out by hand from the instruction definitions (Gekko user manual, as
implemented in Dolphin's interpreter), not produced by running the model; the comment of each case shows
the sum. Operands are chosen so that a wrong operand order or a wrong half gives a different number:
most cases use  f1 = (1, 2),  f2 = (10, 20),  f3 = (100, 200).

Registers hold doubles. In `f=` and `expect_f=` a register is a pair (ps0, ps1); None in an expectation
means "do not care". f0 starts as (7, 8) in most cases so that an instruction which must leave ps1 alone
can be told from one that fills both halves. r3 points to `mem` (16 floats), r4 to `imem` (8 words).
No other register is set: reading one is an error the model or the translator must report.

model_test() also fails when a mnemonic the translator supports has no case here.
"""
import struct

NAN = float("nan")
INF = float("inf")


def f32(bits):
    """The value of a single-precision bit pattern."""
    return struct.unpack(">f", struct.pack(">I", bits))[0]


def d64(bits):
    """The value of a double-precision bit pattern."""
    return struct.unpack(">d", struct.pack(">Q", bits))[0]


class Bits32:
    """An expected memory word given as its bit pattern."""

    def __init__(self, bits):
        self.bits = bits


CASES = []
REFUSALS = []
A = (1.0, 2.0)
B = (10.0, 20.0)
C = (100.0, 200.0)
OLD = (7.0, 8.0)
MEM = [1.5, -2.0, 3.25, 4.0, 5.5, 6.0, 7.0, 8.0, 9.0, 10.0, 11.0, 12.0, 13.0, 14.0, 15.0, 16.0]


def case(name, asm, f=None, mem=None, imem=None, expect_f=None, expect_r=None, expect_mem=None,
         expect_imem=None, undefined=None):
    """Add a case.

    f            registers before: {"f1": (ps0, ps1)}; registers not listed are undefined
    mem, imem    memory before (default MEM and eight zero words); shorter lists are padded with zeros
    expect_f     registers after: {"f0": (ps0, ps1)}, compared bit for bit (any NaN equals any NaN)
    expect_r     integer registers after, as signed 32-bit values
    expect_mem   {index: float or Bits32}; every float not listed must be unchanged
    expect_imem  {index: word}; every word not listed must be unchanged
    undefined    None (the code must not consume an undefined register half) or a substring of the
                 message the model must record"""
    mem = list(mem if mem is not None else MEM)
    imem = list(imem if imem is not None else [])
    CASES.append(dict(name=name, asm=asm, f=f or {}, mem=mem + [0.0] * (16 - len(mem)),
                      imem=imem + [0] * (8 - len(imem)), expect_f=expect_f or {}, expect_r=expect_r or {},
                      expect_mem=expect_mem or {}, expect_imem=expect_imem or {}, undefined=undefined))


def refusal(name, asm, reason):
    """Add assembly the translator must refuse; `reason` is a substring of its message."""
    REFUSALS.append(dict(name=name, asm=asm, reason=reason))


# ---------------------------------------------------------------------------------------------------
# Loads and stores
# ---------------------------------------------------------------------------------------------------

case("psq_l W=0 loads two floats", "psq_l f0, 4(r3), 0, 0", f={"f0": OLD},
     expect_f={"f0": (-2.0, 3.25)})                              # mem[1], mem[2]
case("psq_l W=1 loads one float and sets ps1 to 1.0", "psq_l f0, 8(r3), 1, 0", f={"f0": OLD},
     expect_f={"f0": (3.25, 1.0)})                               # mem[2], 1.0
case("psq_st W=0 stores both halves", "psq_st f1, 4(r3), 0, 0", f={"f1": (5.0, 6.0)},
     expect_mem={1: 5.0, 2: 6.0})
case("psq_st W=1 stores ps0 only", "psq_st f1, 4(r3), 1, 0", f={"f1": (5.0, 6.0)},
     expect_mem={1: 5.0})                                        # mem[2] keeps 3.25
case("lfs fills both halves", "lfs f0, 0(r3)", f={"f0": OLD},
     expect_f={"f0": (1.5, 1.5)})
case("stfs stores ps0", "stfs f1, 12(r3)", f={"f1": (5.0, 6.0)},
     expect_mem={3: 5.0})
# 2^-130 is below the smallest normal single (2^-126). stfs stores it as the denormal 2^-149 * 2^19
# = 0x00080000; psq_st stores a signed zero instead (ConvertToSingle / ConvertToSingleFTZ).
case("stfs keeps a subnormal, psq_st flushes it to a signed zero",
     "stfs f1, 0(r3)\npsq_st f1, 4(r3), 0, 0",
     f={"f1": (2.0 ** -130, -(2.0 ** -140))},
     expect_mem={0: Bits32(0x00080000), 1: Bits32(0x00000000), 2: Bits32(0x80000000)})
case("memory operand through la and a second base register", "la r5, 8(r3)\npsq_l f0, 4(r5), 0, 0",
     f={"f0": OLD}, expect_f={"f0": (4.0, 5.5)})                 # mem[3], mem[4]

# ---------------------------------------------------------------------------------------------------
# Paired-single arithmetic: operand order and halves
# ---------------------------------------------------------------------------------------------------

case("ps_add", "ps_add f0, f1, f2", f={"f1": (1.5, -2.0), "f2": (0.25, 4.0)},
     expect_f={"f0": (1.75, 2.0)})
case("ps_sub fD, fA, fB = fA - fB", "ps_sub f0, f1, f2", f={"f1": (1.5, -2.0), "f2": (0.25, 4.0)},
     expect_f={"f0": (1.25, -6.0)})
case("ps_mul", "ps_mul f0, f1, f2", f={"f1": (1.5, -2.0), "f2": (0.25, 4.0)},
     expect_f={"f0": (0.375, -8.0)})
case("ps_div fD, fA, fB = fA / fB", "ps_div f0, f1, f2", f={"f1": (1.5, -2.0), "f2": (0.25, 4.0)},
     expect_f={"f0": (6.0, -0.5)})
# 1 + 2^-24 is half way between 1 and 1 + 2^-23: ties to even -> 1. 1 + 3*2^-25 is above half way.
case("ps_add rounds each half to single, ties to even", "ps_add f0, f1, f2",
     f={"f1": (1.0, 1.0), "f2": (2.0 ** -24, 3 * 2.0 ** -25)},
     expect_f={"f0": (1.0, 1.0 + 2.0 ** -23)})
case("ps_muls0 fD, fA, fC = (A0*C0, A1*C0)", "ps_muls0 f0, f1, f2", f={"f1": A, "f2": B},
     expect_f={"f0": (10.0, 20.0)})                              # 1*10, 2*10
case("ps_muls1 fD, fA, fC = (A0*C1, A1*C1)", "ps_muls1 f0, f1, f2", f={"f1": A, "f2": B},
     expect_f={"f0": (20.0, 40.0)})                              # 1*20, 2*20
case("ps_madd fD, fA, fC, fB = A*C + B", "ps_madd f0, f1, f2, f3", f={"f1": A, "f2": B, "f3": C},
     expect_f={"f0": (110.0, 240.0)})                            # 1*10+100, 2*20+200
case("ps_msub fD, fA, fC, fB = A*C - B", "ps_msub f0, f1, f2, f3", f={"f1": A, "f2": B, "f3": C},
     expect_f={"f0": (-90.0, -160.0)})                           # 10-100, 40-200
case("ps_nmadd = -(A*C + B)", "ps_nmadd f0, f1, f2, f3", f={"f1": A, "f2": B, "f3": C},
     expect_f={"f0": (-110.0, -240.0)})
case("ps_nmsub = -(A*C - B)", "ps_nmsub f0, f1, f2, f3", f={"f1": A, "f2": B, "f3": C},
     expect_f={"f0": (90.0, 160.0)})
case("ps_madds0 fD, fA, fC, fB = (A0*C0 + B0, A1*C0 + B1)", "ps_madds0 f0, f1, f2, f3",
     f={"f1": A, "f2": B, "f3": C},
     expect_f={"f0": (110.0, 220.0)})                            # 1*10+100, 2*10+200
case("ps_madds1 fD, fA, fC, fB = (A0*C1 + B0, A1*C1 + B1)", "ps_madds1 f0, f1, f2, f3",
     f={"f1": A, "f2": B, "f3": C},
     expect_f={"f0": (120.0, 240.0)})                            # 1*20+100, 2*20+200
# The third written operand is field C, the fourth is field B (as for ps_madd).
case("ps_sum0 fD, fA, fC, fB = (A0 + B1, C1)", "ps_sum0 f0, f1, f2, f3", f={"f1": A, "f2": B, "f3": C},
     expect_f={"f0": (201.0, 20.0)})                             # 1+200, C1 = 20
case("ps_sum1 fD, fA, fC, fB = (C0, A0 + B1)", "ps_sum1 f0, f1, f2, f3", f={"f1": A, "f2": B, "f3": C},
     expect_f={"f0": (10.0, 201.0)})                             # C0 = 10, 1+200
# The dot-product idiom of the SDK and of the engine: the two halves of one register are added.
case("ps_sum0 f0, f2, f0, f2 adds the two halves of f2", "ps_sum0 f0, f2, f0, f2", f={"f0": OLD, "f2": (30.0, 4.0)},
     expect_f={"f0": (34.0, 8.0)})                               # 30+4, ps1 of the old f0
case("ps_merge00 = (A0, B0)", "ps_merge00 f0, f1, f2", f={"f1": A, "f2": B}, expect_f={"f0": (1.0, 10.0)})
case("ps_merge01 = (A0, B1)", "ps_merge01 f0, f1, f2", f={"f1": A, "f2": B}, expect_f={"f0": (1.0, 20.0)})
case("ps_merge10 = (A1, B0)", "ps_merge10 f0, f1, f2", f={"f1": A, "f2": B}, expect_f={"f0": (2.0, 10.0)})
case("ps_merge11 = (A1, B1)", "ps_merge11 f0, f1, f2", f={"f1": A, "f2": B}, expect_f={"f0": (2.0, 20.0)})
case("ps_mr copies both halves", "ps_mr f0, f1", f={"f0": OLD, "f1": A}, expect_f={"f0": (1.0, 2.0)})
case("ps_neg flips both signs", "ps_neg f0, f1", f={"f0": OLD, "f1": (1.5, -0.0)},
     expect_f={"f0": (-1.5, 0.0)})
case("ps_abs", "ps_abs f0, f1", f={"f0": OLD, "f1": (-1.5, -0.0)}, expect_f={"f0": (1.5, 0.0)})
case("ps_nabs", "ps_nabs f0, f1", f={"f0": OLD, "f1": (1.5, 0.0)}, expect_f={"f0": (-1.5, -0.0)})
# ps_sel fD, fA, fC, fB: per half, A >= 0 ? C : B.   A = (-1, 0): half 0 takes B, half 1 takes C.
case("ps_sel fD, fA, fC, fB picks C where A >= 0, else B", "ps_sel f0, f1, f2, f3",
     f={"f1": (-1.0, 0.0), "f2": B, "f3": C},
     expect_f={"f0": (100.0, 20.0)})
case("ps_sel: -0.0 counts as >= 0, a NaN selects B", "ps_sel f0, f1, f2, f3",
     f={"f1": (-0.0, NAN), "f2": B, "f3": C},
     expect_f={"f0": (10.0, 200.0)})

# ---------------------------------------------------------------------------------------------------
# Rounding points
# ---------------------------------------------------------------------------------------------------

# a = c = 1 + 2^-12, b = -1. a*c = 1 + 2^-11 + 2^-24 exactly.
#   fused:    a*c + b = 2^-11 + 2^-24, representable, no rounding.
#   unfused:  fmuls rounds a*c to single: 1 + 2^-11 + 2^-24 is a tie, even is 1 + 2^-11; then - 1 = 2^-11.
case("fmadds is fused (one rounding), fmuls + fadds is not",
     "fmadds f0, f1, f2, f3\nfmuls f4, f1, f2\nfadds f4, f4, f3",
     f={"f0": OLD, "f1": (1.0 + 2.0 ** -12, 0.0), "f2": (1.0 + 2.0 ** -12, 0.0), "f3": (-1.0, 0.0)},
     expect_f={"f0": (2.0 ** -11 + 2.0 ** -24, 2.0 ** -11 + 2.0 ** -24), "f4": (2.0 ** -11, 2.0 ** -11)})
case("ps_madd is fused in each half", "ps_madd f0, f1, f2, f3",
     f={"f1": (1.0, 1.0 + 2.0 ** -12), "f2": (1.0, 1.0 + 2.0 ** -12), "f3": (0.0, -1.0)},
     expect_f={"f0": (1.0, 2.0 ** -11 + 2.0 ** -24)})
# The case documented in Dolphin's Interpreter_FPUtils.h (found in Mario Strikers Charged, checked on
# hardware): 50.0 * -0.0166989... + 1.29e-22. Rounding the 64-bit fused result to single a second time
# gives 0xBF55BF18; the hardware, which rounds once, gives 0xBF55BF17.
case("fmadds rounds once even when the 64-bit result is an exact tie",
     "fmadds f0, f1, f2, f3",
     f={"f1": (f32(0x42480000), 0.0), "f2": (f32(0xBC88CC38), 0.0), "f3": (f32(0x1B1C72A0), 0.0)},
     expect_f={"f0": (f32(0xBF55BF17), f32(0xBF55BF17))})
# The multiplicand C of a single-precision multiply is rounded to 25 significant bits first.
#   C = 1 + 2^-25 -> 1 + 2^-24;  3 * (1 + 2^-24) = 3 + 0.75 ulp (ulp of 3 is 2^-22) -> 3 + 2^-22.
#   Without that step 3 * (1 + 2^-25) = 3 + 0.375 ulp -> 3.
#   C = 1 + 2^-26 -> 1;  3 * 1 = 3.
# fadd (double precision) is used to build the 26- and 27-bit values in a register.
case("fmuls / ps_mul round the multiplicand to 25 bits; fmul does not",
     "lfs f5, 0(r3)\nlfs f6, 4(r3)\nlfs f7, 8(r3)\nlfs f8, 12(r3)\n"       # 1, 2^-25, 2^-26, 3
     "fadd f1, f5, f6\nfadd f2, f5, f7\nps_merge00 f2, f1, f2\n"            # f2 = (1 + 2^-25, 1 + 2^-26)
     "fmuls f0, f8, f1\nps_mul f9, f8, f2\nfmul f10, f8, f1",
     f={"f10": OLD}, mem=[1.0, 2.0 ** -25, 2.0 ** -26, 3.0],
     expect_f={"f0": (3.0 + 2.0 ** -22, 3.0 + 2.0 ** -22), "f9": (3.0 + 2.0 ** -22, 3.0),
               "f10": (3.0 + 3 * 2.0 ** -25, 8.0)})
# FPSCR[NI] is set: a single-precision result below 2^-126 becomes a zero of the same sign.
case("single-precision results below the smallest normal single are flushed to zero",
     "fmuls f0, f1, f2\nps_add f4, f3, f3\nps_sub f5, f6, f7",
     f={"f1": (2.0 ** -100, 0.0), "f2": (-(2.0 ** -30), 0.0), "f3": (2.0 ** -127, 1.0),
        "f6": (1.5 * 2.0 ** -126, 0.0), "f7": (2.0 ** -126, 0.0)},
     expect_f={"f0": (-0.0, -0.0), "f4": (2.0 ** -126, 2.0), "f5": (0.0, 0.0)})

# ---------------------------------------------------------------------------------------------------
# Scalar instructions: which half they write
# ---------------------------------------------------------------------------------------------------

S1 = {"f0": OLD, "f1": (1.5, -2.0), "f2": (0.25, 4.0)}
case("fadds writes the sum to both halves", "fadds f0, f1, f2", f=S1, expect_f={"f0": (1.75, 1.75)})
case("fsubs fD, fA, fB = fA - fB, both halves", "fsubs f0, f1, f2", f=S1, expect_f={"f0": (1.25, 1.25)})
case("fmuls, both halves", "fmuls f0, f1, f2", f=S1, expect_f={"f0": (0.375, 0.375)})
case("fdivs fD, fA, fB = fA / fB, both halves", "fdivs f0, f1, f2", f=S1, expect_f={"f0": (6.0, 6.0)})
case("fmadds fD, fA, fC, fB = A*C + B, both halves", "fmadds f0, f1, f2, f3",
     f={"f0": OLD, "f1": A, "f2": B, "f3": C}, expect_f={"f0": (110.0, 110.0)})
case("fmsubs = A*C - B", "fmsubs f0, f1, f2, f3", f={"f0": OLD, "f1": A, "f2": B, "f3": C},
     expect_f={"f0": (-90.0, -90.0)})
case("fnmadds = -(A*C + B)", "fnmadds f0, f1, f2, f3", f={"f0": OLD, "f1": A, "f2": B, "f3": C},
     expect_f={"f0": (-110.0, -110.0)})
case("fnmsubs = -(A*C - B)", "fnmsubs f0, f1, f2, f3", f={"f0": OLD, "f1": A, "f2": B, "f3": C},
     expect_f={"f0": (90.0, 90.0)})
case("frsp rounds ps0 to single and fills both halves", "frsp f0, f1",
     f={"f0": OLD, "f1": (1.0 + 2.0 ** -40, 2.0)}, expect_f={"f0": (1.0, 1.0)})
case("fmr writes ps0 only", "fmr f0, f1", f={"f0": OLD, "f1": A}, expect_f={"f0": (1.0, 8.0)})
case("fneg writes ps0 only", "fneg f0, f1", f={"f0": OLD, "f1": A}, expect_f={"f0": (-1.0, 8.0)})
case("fabs writes ps0 only", "fabs f0, f1", f={"f0": OLD, "f1": (-1.5, 2.0)}, expect_f={"f0": (1.5, 8.0)})
case("fnabs writes ps0 only", "fnabs f0, f1", f={"f0": OLD, "f1": (1.5, 2.0)}, expect_f={"f0": (-1.5, 8.0)})
case("fadd is double precision and writes ps0 only", "fadd f0, f1, f2",
     f={"f0": OLD, "f1": (1.0, 0.0), "f2": (2.0 ** -40, 0.0)}, expect_f={"f0": (1.0 + 2.0 ** -40, 8.0)})
case("fsub, ps0 only", "fsub f0, f1, f2",
     f={"f0": OLD, "f1": (1.0, 0.0), "f2": (2.0 ** -40, 0.0)}, expect_f={"f0": (1.0 - 2.0 ** -40, 8.0)})
case("fdiv, ps0 only", "fdiv f0, f1, f2",
     f={"f0": OLD, "f1": (1.0, 0.0), "f2": (4.0, 0.0)}, expect_f={"f0": (0.25, 8.0)})
case("fsel fD, fA, fC, fB picks C when A >= 0, ps0 only", "fsel f0, f1, f2, f3\nfsel f4, f5, f2, f3",
     f={"f0": OLD, "f4": OLD, "f1": (-1.0, 0.0), "f5": (0.0, -1.0), "f2": B, "f3": C},
     expect_f={"f0": (100.0, 8.0), "f4": (10.0, 8.0)})
# frsqrte is a table estimate. Worked from the table of Dolphin's FloatUtils.cpp:
#   1.0: odd exponent, mantissa 0 -> entry 16, base 0x3FFA000; result exponent 0x3FE
#        -> 0x3FEFFE8000000000 = 0.99981689453125
#   4.0: same entry, result exponent 0x3FD -> 0x3FDFFE8000000000 = 0.499908447265625
#   2.0: even exponent -> entry 0, base 0x1A7E800 -> 0x3FE69FA000000000 (0.70698547...)
#   1 + 2^-15: entry 16, one step: 0x3FFA000 - 0x7A4 = 0x3FF985C -> 0x3FEFFE6170000000
case("frsqrte is the hardware table estimate and writes ps0 only",
     "frsqrte f0, f1\nfrsqrte f4, f2\nfrsqrte f5, f3\nfrsqrte f6, f7",
     f={"f0": OLD, "f1": (1.0, 0.0), "f2": (4.0, 0.0), "f3": (2.0, 0.0), "f7": (1.0 + 2.0 ** -15, 0.0),
        "f4": OLD, "f5": OLD, "f6": OLD},
     expect_f={"f0": (d64(0x3FEFFE8000000000), 8.0), "f4": (d64(0x3FDFFE8000000000), 8.0),
               "f5": (d64(0x3FE69FA000000000), 8.0), "f6": (d64(0x3FEFFE6170000000), 8.0)})
case("frsqrte of zero is infinity", "frsqrte f0, f1", f={"f0": OLD, "f1": (0.0, 0.0)},
     expect_f={"f0": (INF, 8.0)})

# ---------------------------------------------------------------------------------------------------
# Compares and branches. r5 becomes 1 when the branch is taken.
# ---------------------------------------------------------------------------------------------------

_BRANCH = "li r5, 0\n%s\n%s taken\nb done\ntaken:\nli r5, 1\ndone:"
# Which condition-register bit each relation sets, and which branches test it.
_RELATIONS = {"less": (1.0, 2.0), "greater": (2.0, 1.0), "equal": (2.0, 2.0), "unordered": (NAN, 2.0)}
_TAKEN = {                      # less   greater equal  unordered
    "blt": ("less",),                                   # LT set
    "bge": ("greater", "equal", "unordered"),           # LT clear
    "bgt": ("greater",),                                # GT set
    "ble": ("less", "equal", "unordered"),              # GT clear
    "beq": ("equal",),                                  # EQ set
    "bne": ("less", "greater", "unordered"),            # EQ clear
    "bun": ("unordered",), "bso": ("unordered",),       # SO/UN set
    "bnu": ("less", "greater", "equal"), "bns": ("less", "greater", "equal"),
}
for _mn, _when in _TAKEN.items():
    for _rel, (_a, _b) in _RELATIONS.items():
        case("fcmpu %s: %s is %s" % (_rel, _mn, "taken" if _rel in _when else "not taken"),
             _BRANCH % ("fcmpu cr0, f1, f2", _mn), f={"f1": (_a, 0.0), "f2": (_b, 0.0)},
             expect_r={"r5": 1 if _rel in _when else 0})
# The paired compares look at one half each and may use any CR field.
case("ps_cmpu0 compares the ps0 halves", _BRANCH % ("ps_cmpu0 cr0, f1, f2", "blt"),
     f={"f1": (1.0, 5.0), "f2": (2.0, 3.0)}, expect_r={"r5": 1})                # 1 < 2
case("ps_cmpu1 compares the ps1 halves, branch on cr1", _BRANCH % ("ps_cmpu1 cr1, f1, f2", "bgt cr1,"),
     f={"f1": (1.0, 5.0), "f2": (2.0, 3.0)}, expect_r={"r5": 1})                # 5 > 3
case("ps_cmpu1 is not ps_cmpu0", _BRANCH % ("ps_cmpu1 cr1, f1, f2", "blt cr1,"),
     f={"f1": (1.0, 5.0), "f2": (2.0, 3.0)}, expect_r={"r5": 0})
case("ps_cmpo0", _BRANCH % ("ps_cmpo0 cr2, f1, f2", "beq cr2,"),
     f={"f1": (4.0, 5.0), "f2": (4.0, 3.0)}, expect_r={"r5": 1})
case("ps_cmpo1", _BRANCH % ("ps_cmpo1 cr7, f1, f2", "beq cr7,"),
     f={"f1": (4.0, 5.0), "f2": (4.0, 3.0)}, expect_r={"r5": 0})
case("fcmpo with the cror eq, lt, eq idiom: bne is taken only when greater (1)",
     _BRANCH % ("fcmpo cr0, f1, f2\ncror eq, lt, eq", "bne"),
     f={"f1": (3.0, 0.0), "f2": (2.0, 0.0)}, expect_r={"r5": 1})
case("fcmpo with the cror eq, lt, eq idiom: bne is taken only when greater (2)",
     _BRANCH % ("fcmpo cr0, f1, f2\ncror eq, lt, eq", "bne"),
     f={"f1": (1.0, 0.0), "f2": (2.0, 0.0)}, expect_r={"r5": 0})
case("branch hints are accepted", _BRANCH % ("fcmpu cr0, f1, f2", "bgt+"),
     f={"f1": (3.0, 0.0), "f2": (2.0, 0.0)}, expect_r={"r5": 1})

# ---------------------------------------------------------------------------------------------------
# Integer instructions
# ---------------------------------------------------------------------------------------------------

case("li, mr, addi", "li r5, -3\nmr r6, r5\naddi r7, r6, 10", expect_r={"r5": -3, "r6": -3, "r7": 7})
case("ori, oris", "li r5, 4\noris r5, r5, 4\nori r6, r5, 0x10", expect_r={"r5": 0x40004, "r6": 0x40014})
case("cntlzw", "li r5, 1\noris r6, r5, 1\ncntlzw r7, r6\nli r8, 0\ncntlzw r9, r8",
     expect_r={"r7": 15, "r9": 32})                              # 0x00010001 has 15 leading zeros
case("stw, lwz", "li r5, 77\nstw r5, 4(r4)\nlwz r6, 4(r4)\nlwz r7, 8(r4)", imem=[1, 2, 3, 4, 5, 6, 7, 8],
     expect_r={"r6": 77, "r7": 3}, expect_imem={1: 77})
case("cmpwi is signed", _BRANCH % ("li r6, -3\ncmpwi cr0, r6, 2", "blt"), expect_r={"r5": 1})
case("cmplwi is unsigned", _BRANCH % ("li r6, -3\ncmplwi cr0, r6, 2", "bgt"), expect_r={"r5": 1})

# ---------------------------------------------------------------------------------------------------
# What the model must notice: register halves nobody defined
# ---------------------------------------------------------------------------------------------------

case("storing a register the asm never wrote is noticed", "psq_st f9, 0(r3), 0, 0",
     undefined="ps0 stored by psq_st")
# fmr copies ps0 only: ps1 of f9 is still whatever was there before.
case("fmr leaves ps1 undefined when the destination was never written",
     "lfs f1, 0(r3)\nfmr f9, f1\npsq_st f9, 0(r3), 0, 0", undefined="ps1 stored by psq_st")
case("... but storing only ps0 of it is fine", "lfs f1, 0(r3)\nfmr f9, f1\npsq_st f9, 4(r3), 1, 0",
     expect_mem={1: 1.5})
case("an undefined half that is never used does no harm",
     "lfs f1, 0(r3)\nfmr f9, f1\nps_merge00 f9, f9, f9\npsq_st f9, 4(r3), 0, 0", expect_mem={1: 1.5, 2: 1.5})
case("a compare of an undefined half is noticed", "lfs f1, 0(r3)\nfmr f9, f1\nps_cmpu1 cr0, f9, f1",
     undefined="register half used by a compare")

# ---------------------------------------------------------------------------------------------------
# What the translator must refuse
# ---------------------------------------------------------------------------------------------------

refusal("a GQR other than 0", "psq_l f0, 0(r3), 0, 2", "GQR2 is not modelled")
refusal("psq_st through a scaled GQR", "psq_st f0, 0(r3), 1, 5", "GQR5 is not modelled")
refusal("mtspr", "mtspr GQR2, r3", "special-purpose register")
refusal("ps_res", "ps_res f0, f1", "reciprocal estimate")
refusal("ps_rsqrte", "ps_rsqrte f0, f1", "not modelled")
refusal("fres", "fres f0, f1", "reciprocal estimate")
refusal("record form", "ps_add. f0, f1, f2", "record form")
refusal("lfd", "lfd f0, 0(r3)", "double load")
refusal("load with update", "lfsu f0, 4(r3)", "update")
refusal("indexed paired load", "psq_lx f0, r3, r4, 0, 0", "indexed")
refusal("a call", "bl somewhere", "calls a function")
refusal("branch to a label outside the block", "b elsewhere", "outside this asm")
refusal("an instruction nobody taught it", "fctiwz f0, f1", "not modelled")
refusal("a general register the asm never set", "psq_l f0, 0(r9), 0, 0", "never sets")
refusal("a branch on a CR field the asm never set", "bgt cr3, here\nhere:", "never sets")
refusal("wrong operand count", "ps_madd f0, f1, f2", "expected 4 operands")
