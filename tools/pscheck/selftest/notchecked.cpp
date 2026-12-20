// pscheck selftest: code the harness must REFUSE to judge. Every function here has a plain C side that
// looks plausible; the expected result is NOT CHECKED with the reason given in EXPECTED, never PASS.
#include "LyN/lyn.h"

// 1. A quantised load: GQR 2 is set up by MTH_FirstInit for 16-bit data. Only GQR 0 is modelled.
void NC_QuantisedLoad(MTH_tt_Vector3* out, const MTH_tt_Vector3* in) {
#ifdef __MWERKS__
    register const MTH_tt_Vector3* s = in;
    register MTH_tt_Vector3* d = out;
    register float xy;
    asm {
        psq_l xy, 0(s), 0, 2
        psq_st xy, 0(d), 0, 0
    }
#else
    out->x = in->x;
    out->y = in->y;
#endif
}

// 2. The pair store takes ps1 of a register that C code assigned from a parameter: what is in that half
//    depends on the caller, the asm never defined it.
void NC_UndefinedHalf(MTH_tt_Vector3* out, float v) {
#ifdef __MWERKS__
    register MTH_tt_Vector3* d = out;
    register float x = v;
    asm {
        psq_st x, 0(d), 0, 0
    }
#else
    out->x = v;
    out->y = v;
#endif
}

// 3. Nothing comes out: no return value, no store. Two empty functions would "agree" on every input.
void NC_NoOutput(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b) {
#ifdef __MWERKS__
    register const MTH_tt_Vector3* pa = a;
    register const MTH_tt_Vector3* pb = b;
    register float p, q;
    asm {
        psq_l p, 0(pa), 0, 0
        psq_l q, 0(pb), 0, 0
        ps_add p, p, q
    }
#else
    (void)a;
    (void)b;
#endif
}

// 4. The asm has no plain C side at all.
void NC_NoElseSide(MTH_tt_Vector3* out, const MTH_tt_Vector3* in) {
#ifdef __MWERKS__
    register const MTH_tt_Vector3* s = in;
    register MTH_tt_Vector3* d = out;
    register float xy;
    asm {
        psq_l xy, 0(s), 0, 0
        psq_st xy, 0(d), 0, 0
    }
#endif
}

// 5. A register the block reads but never wrote (here f31, whatever the compiler kept there).
void NC_ForeignRegister(MTH_tt_Vector3* out, const MTH_tt_Vector3* in) {
#ifdef __MWERKS__
    register const MTH_tt_Vector3* s = in;
    register MTH_tt_Vector3* d = out;
    asm {
        psq_l f0, 0(s), 0, 0
        ps_add f0, f0, f31
        psq_st f0, 0(d), 0, 0
    }
#else
    out->x = in->x;
    out->y = in->y;
#endif
}

// 6. An instruction that is not modelled (the hardware reciprocal estimate).
void NC_ReciprocalEstimate(MTH_tt_Vector3* out, const MTH_tt_Vector3* in) {
#ifdef __MWERKS__
    register const MTH_tt_Vector3* s = in;
    register MTH_tt_Vector3* d = out;
    register float xy;
    asm {
        psq_l xy, 0(s), 0, 0
        ps_res xy, xy
        psq_st xy, 0(d), 0, 0
    }
#else
    out->x = 1.0f / in->x;
    out->y = 1.0f / in->y;
#endif
}

// 7. The plain C side does not compile on the host.
void NC_DoesNotCompile(MTH_tt_Vector3* out, const MTH_tt_Vector3* in) {
#ifdef __MWERKS__
    register const MTH_tt_Vector3* s = in;
    register MTH_tt_Vector3* d = out;
    register float xy;
    asm {
        psq_l xy, 0(s), 0, 0
        psq_st xy, 0(d), 0, 0
    }
#else
    out->x = in->x;
    out->y = in->w;
#endif
}

// 8. The asm sits behind a condition that the harness inputs never satisfy (the count is an integer
//    parameter, drawn from 0..3): both versions agree on every case without the asm ever running.
void NC_NeverReached(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, unsigned long count) {
    if (count > 1000) {
#ifdef __MWERKS__
        register const MTH_tt_Vector3* s = in;
        register MTH_tt_Vector3* d = out;
        register float xy;
        asm {
            psq_l xy, 0(s), 0, 0
            psq_st xy, 0(d), 0, 0
        }
#else
        out->x = in->y;
        out->y = in->x;
#endif
    } else {
        out->z = in->z;
    }
}
