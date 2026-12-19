// pscheck selftest: copy of fn_80032FAC (src/LyN/MTH/MTH_8003249C.cpp).
// Shape: scalar-only asm on register variables (frsqrte, fmuls, fnmsubs), result returned by C code.
// frsqrte is a table estimate on the hardware (modelled from Dolphin's table); with the Newton step the
// result is within about 1.3 ulp of 1/sqrt(x), which the default tolerance accepts. At x = 0 the two differ
// (NaN from the asm, infinity from the C), so overrides.py restricts the input to x > 0.
extern "C" float sqrtf(float);

// 80032FAC: 1/sqrt(x) from frsqrte plus one Newton step
extern "C" float fn_80032FAC(float x) {
#ifdef __MWERKS__
    register float xr = x;
    register float y;
    register float h;
    register float t;
    register float r;
    register float c05 = 0.5f;
    register float c3 = 3.0f;
    asm {
        frsqrte y, xr
        fmuls t, y, y
        fmuls h, y, c05
        fnmsubs t, t, xr, c3
        fmuls r, t, h
    }
    return r;
#else
    // PORT NOTE: plain C form of the asm above (tools/pscheck). Not bit-identical, and x > 0 only.
    return 1.0f / sqrtf(x);
#endif
}
