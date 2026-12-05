// IO (Wii remote / KPAD pad-slot layer) engine functions, 0x80029ED0-0x8002A698.
// Pad slot (stride 0x1580, base = lbl_8054DBF0): +0x08 device handle (passed to the 0x8036xxxx remote layer),
// +0x19C state (4 or 5 = active), +0x270 three MTH_tt_Vector3 (the remote's orientation basis).
// Every wrapper first maps the pad id through fn_80028A94 (id % 10, valid when <= 3).
#include "LyN/lyn.h"

struct IO_PadSlot_ {
    char pad0[0x08];
    void* handle;                  // +0x08
    char pad1[0x19c - 0x0c];
    long state;                    // +0x19C
    char pad2[0x270 - 0x1a0];
    MTH_tt_Vector3 vec[3];         // +0x270, +0x27C, +0x288
};

extern char* lbl_8054DBF0;         // base of the pad-slot array (4-byte pointer)
extern unsigned char lbl_8054DC00; // flag guarding fn_8036AF80
extern float lbl_8054F060;         // 0.0f
extern float lbl_8054F078;         // 1.0f
extern float lbl_8054F080;         // -1.0f

extern "C" long fn_80028A94(long* pad);                                  // pad id -> slot index, returns valid
extern "C" void fn_80028020(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src);

extern "C" void fn_8036AE00(void* h);
extern "C" void fn_8036AE10(void* h);
extern "C" void fn_8036AE20(void* h);
extern "C" void fn_8036AE30(void* h);
extern "C" void fn_8036AE40(void* h);
extern "C" void fn_8036AE50(void* h);
extern "C" void fn_8036AE60(void* h);
extern "C" float fn_8036AE70(void* h);
extern "C" float fn_8036AE80(void* h);
extern "C" float fn_8036AE90(void* h);
extern "C" void fn_8036AEB0(void* h, float v);
extern "C" void fn_8036AEC0(void* h, float v);
extern "C" void fn_8036AEF0(void* h, float* m);
extern "C" void fn_8036AED0(void* h, float a, float b);
extern "C" void fn_8036AF00(void* h, float* out);
extern "C" void fn_8036AF10(void* h, float* out);
extern "C" void fn_8036AF20(void* h, float* a, float* b);
extern "C" void fn_8036AF40(void* h);
extern "C" void fn_8036AF50(void* h);
extern "C" void fn_8036AF60(void* h);
extern "C" void fn_8036AF80(void* h);
extern "C" void fn_8036ADF0(void* h);

inline IO_PadSlot_* IO_PadSlot(long pad) {
    return (IO_PadSlot_*)(lbl_8054DBF0 + pad * 0x1580);
}

// Copies the three basis vectors of an active slot into out; otherwise writes the 3x3 identity.
extern "C" void fn_80029ED0(long pad, MTH_tt_Vector3* out) {
    IO_PadSlot_* s;
    if (!fn_80028A94(&pad) || ((s = IO_PadSlot(pad))->state != 4 && s->state != 5)) {
        register MTH_tt_Vector3* o = out;
        register float zero = 0.0f;
        register float one = 1.0f;
        asm {
            psq_st zero, 0x8(o), 0, 0
            ps_merge01 one, one, zero
            psq_st zero, 0x18(o), 0, 0
            psq_st one, 0x0(o), 0, 0
            psq_st one, 0x10(o), 0, 0
            psq_st one, 0x20(o), 1, 0
        }
    } else {
        fn_80028020(&out[0], &s->vec[0]);
        fn_80028020(&out[1], &s->vec[1]);
        fn_80028020(&out[2], &s->vec[2]);
    }
}

// Calls fn_8036AF80 when lbl_8054DC00 is set.
extern "C" void fn_80029F80(long pad) {
    if (fn_80028A94(&pad)) {
        IO_PadSlot_* s = IO_PadSlot(pad);
        if (lbl_8054DC00) fn_8036AF80(s->handle);
    }
}

extern "C" void fn_80029FD4(long pad, long flag) {
    if (fn_80028A94(&pad)) {
        if (flag) fn_8036ADF0(IO_PadSlot(pad)->handle);
        else fn_8036AE30(IO_PadSlot(pad)->handle);
    }
}

extern "C" long fn_8002A04C(long pad) {
    if (fn_80028A94(&pad)) {
        float v = fn_8036AE70(IO_PadSlot(pad)->handle);
        return v >= lbl_8054F060;
    }
    return 0;
}

extern "C" float fn_8002A0B0(long pad) {
    if (!fn_80028A94(&pad)) return lbl_8054F080;
    float v;
    fn_8036AF00(IO_PadSlot(pad)->handle, &v);
    return v;
}

extern "C" void fn_8002A108(long pad, float v) {
    if (fn_80028A94(&pad)) fn_8036AEB0(IO_PadSlot(pad)->handle, v);
}

extern "C" void fn_8002A160(long pad) {
    if (fn_80028A94(&pad)) fn_8036AF40(IO_PadSlot(pad)->handle);
}

// Empty engine function (single blr in the original).
extern "C" void fn_8002A1A8() {
}

extern "C" long fn_8002A1AC() {
    return 1;
}

extern "C" void fn_8002A1B4(long pad, float* out) {
    float z = lbl_8054F060;
    out[0] = z;
    out[1] = z;
    out[2] = z;
}

// Empty engine function (single blr in the original).
extern "C" void fn_8002A1C8() {
}

// Empty engine function (single blr in the original).
extern "C" void fn_8002A1CC() {
}

extern "C" void fn_8002A1D0(long pad, long flag) {
    if (fn_80028A94(&pad)) {
        if (flag) fn_8036AE00(IO_PadSlot(pad)->handle);
        else fn_8036AE40(IO_PadSlot(pad)->handle);
    }
}

extern "C" long fn_8002A248(long pad) {
    if (fn_80028A94(&pad)) {
        float v = fn_8036AE80(IO_PadSlot(pad)->handle);
        return v >= lbl_8054F060;
    }
    return 0;
}

extern "C" float fn_8002A2AC(long pad) {
    if (!fn_80028A94(&pad)) return lbl_8054F080;
    float v;
    fn_8036AF10(IO_PadSlot(pad)->handle, &v);
    return v;
}

extern "C" void fn_8002A304(long pad, float v) {
    if (fn_80028A94(&pad)) fn_8036AEC0(IO_PadSlot(pad)->handle, v);
}

extern "C" void fn_8002A35C(long pad) {
    if (fn_80028A94(&pad)) fn_8036AF50(IO_PadSlot(pad)->handle);
}

// Copies a 3x3 float matrix (9 floats) into a local and hands it to the MotionPlus layer (fn_8036AEF0 is a thunk
// to KMPLSSetDirReviseBase). The source pointer must NOT be const: with `const float*` CodeWarrior hoists all nine
// loads above the stores; non-const keeps the serial lfs f0 / stfs f0 pairs of the original.
extern "C" void fn_8002A3A4(long pad, float* src) {
    if (fn_80028A94(&pad)) {
        float m[9];
        m[0] = src[0];
        m[1] = src[1];
        m[2] = src[2];
        m[3] = src[3];
        m[4] = src[4];
        m[5] = src[5];
        m[6] = src[6];
        m[7] = src[7];
        m[8] = src[8];
        fn_8036AEF0(IO_PadSlot(pad)->handle, m);
    }
}

extern "C" void fn_8002A444(long pad, long flag) {
    if (fn_80028A94(&pad)) {
        if (flag) fn_8036AE10(IO_PadSlot(pad)->handle);
        else fn_8036AE50(IO_PadSlot(pad)->handle);
    }
}

extern "C" long fn_8002A4BC(long pad) {
    if (fn_80028A94(&pad)) {
        float v = fn_8036AE90(IO_PadSlot(pad)->handle);
        return v >= lbl_8054F060;
    }
    return 0;
}

extern "C" void fn_8002A520(long pad, float* p) {
    if (fn_80028A94(&pad)) fn_8036AF20(IO_PadSlot(pad)->handle, p, p + 1);
}

extern "C" void fn_8002A57C(long pad, float* p) {
    if (fn_80028A94(&pad)) fn_8036AED0(IO_PadSlot(pad)->handle, p[0], p[1]);
}

extern "C" void fn_8002A5D8(long pad) {
    if (fn_80028A94(&pad)) fn_8036AF60(IO_PadSlot(pad)->handle);
}

extern "C" void fn_8002A620(long pad, long flag) {
    if (fn_80028A94(&pad)) {
        if (flag) fn_8036AE20(IO_PadSlot(pad)->handle);
        else fn_8036AE60(IO_PadSlot(pad)->handle);
    }
}
