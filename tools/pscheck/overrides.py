"""Per-function settings of tools/pscheck, keyed by function (or macro) name.

Every entry needs a `why`: the harness prints it next to the result, so a loosened check is never silent.

Keys:

  tolerance   Allowed difference between the two versions, in units of FLT_EPSILON times the largest
              magnitude that took part in the computation (operands, intermediate and final results).
              The default (DEFAULT_TOLERANCE) covers the reordering and the missing fused multiply-adds
              of a single formula. Raise it only for a known cause, and say which.
  domain      {parameter: (lo, hi)} for scalar parameters. Floats are drawn uniformly from [lo, hi]
              (the edge classes use lo, hi and the middle); integers take every value lo..hi.
  array       {parameter: element count} for pointer parameters that point to more than one element.
              A `float*` parameter gets FLOAT_POINTER_COUNT floats unless listed here.
  no_alias    True when the function's contract forbids passing the same object twice; the harness then
              does not try aliased pointers.
  pair_return True when the asm function returns a pair in f1 (ps0 and ps1 both meaningful). The C side
              must return a struct of two floats; both halves are compared.
  ps1_args    {parameter: "same"} for float parameters of an asm function whose callers pass the same
              value in both halves of the register (ps_merge00 x, x, x before the call).
  assume_ps1_copy
              True to accept that ps1 equals ps0 after C code assigned a float to a register variable.
              That holds when the compiler loads the value with lfs or computes it with single-precision
              arithmetic, and does not hold for a parameter that arrived in a register.
  cases       Number of input cases (default DEFAULT_CASES).
"""

DEFAULT_TOLERANCE = 8.0
DEFAULT_CASES = 512
FLOAT_POINTER_COUNT = 16
SEED = 0x52533244          # "RS2D"

OVERRIDES = {
    # (sin x, cos x) of an angle that the callers reduce to [0, 2*pi) and pass in both halves of f1.
    "fn_80037CE0": {
        "domain": {"x": (0.0, 6.2831855)},
        "pair_return": True,
        "ps1_args": {"x": "same"},
        "why": "angle already reduced to [0, 2pi) by the callers, passed as (x, x); returns (sin, cos) in f1",
    },
    # The asm overwrites `out` while it still reads a and b (see the comment above the function).
    "MTH_Matrix44RealMul": {
        "no_alias": True,
        "why": "documented: out must not alias a or b",
    },
    "MTH_Matrix44Mul33": {
        "no_alias": True,
        "why": "documented: out must not alias a or b",
    },
    # Calls fn_80037CE0 with |a|, which is defined for [0, 2pi) only (outside, the polynomial is evaluated
    # far from where it converges and both versions return clamped garbage).
    "CosSin": {
        "domain": {"a": (-6.2831855, 6.2831855)},
        "why": "angle within (-2pi, 2pi), the range fn_80037CE0 is written for",
    },
    # sin of an angle the caller (fn_80038310) reduces to [0, 2pi).
    "fn_8003834C": {
        "domain": {"x": (0.0, 6.2831855)},
        "why": "angle already reduced to [0, 2pi) by the callers",
    },
    # 1/sqrt(x) from the frsqrte table estimate and one Newton step. Measured over the default inputs the
    # result is within about 1.3 ulp of 1.0f / sqrtf(x) (max rel err 1.56e-07), so no wider tolerance is
    # needed. The domain is: at x = 0 the estimate is +infinity and the Newton step turns it into NaN,
    # where 1/sqrtf(0) is +infinity; a plain `1.0f / sqrtf(x)` is only claimed for x > 0.
    "fn_80032FAC": {
        "domain": {"x": (1.0e-3, 1.0e5)},
        "why": "x > 0 only: at 0 the asm gives NaN (estimate inf, then the Newton step), 1/sqrtf gives inf",
    },

    # ---- tools/pscheck/selftest only -------------------------------------------------------------
    # The deliberately wrong copy of MTH_Matrix44RealMul: same contract as the real one, so that it
    # fails for its swapped operands and not for aliasing.
    "MTH_Matrix44RealMul_Swapped": {
        "no_alias": True,
        "why": "documented: out must not alias a or b",
    },
}


def get(name):
    """Settings of one function with the defaults filled in."""
    o = dict(tolerance=DEFAULT_TOLERANCE, domain={}, array={}, no_alias=False, pair_return=False,
             ps1_args={}, assume_ps1_copy=False, cases=DEFAULT_CASES, why=None)
    o.update(OVERRIDES.get(name, {}))
    return o
