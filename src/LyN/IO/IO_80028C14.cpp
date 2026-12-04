// IO (input) pad-slot query layer, 0x80028C14-0x80029728 (part of a larger TU).
// Pad slot (stride 0x1580, base = lbl_8054DBF0): +0x8C mode (1 = ready), +0x94 record count,
// +0xB8/BC/E0, +0xCC/D0, +0xF5 device type (-7 = absent), +0xF6 signed data, +0xF7 type,
// +0xF8/FC stick XY, +0x100/A4 vectors, +0x10B0..B8 (scalar, scalar, float, float), +0x10D0.. vector,
// +0x1564 / +0x1570 / +0x1578 flags, +0x19C state (2 or 5 = active).
// Records of 0xF0 bytes start at the slot base: +0x205 type, +0x206 signed data, +0x207 class,
// +0x208/20C XY, +0x1B4 / +0x210 / +0x1C8 / +0x1CC / +0x1F0 vectors and scalars.
// Every function first maps the pad id through fn_80028A94 (valid when the slot is usable).
#include "LyN/lyn.h"

extern char* lbl_8054DBF0;           // base of the pad-slot array (4-byte pointer, sda21)
extern unsigned char lbl_8054DC0C;   // flag byte; lbl_8054DC10[flag == 0] is added to a Y component
extern float lbl_8054DC10[2];        // two floats (sda21)

extern "C" long fn_80028A94(long* pad);                              // pad id -> slot index, returns valid
extern "C" void fn_8001594C(MTH_tt_Vector3* v);                      // zero / default vector (unnamed)
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);
extern "C" void fn_80366DE0(long pad);
extern "C" void fn_80366E00(long pad);
extern "C" void fn_80366BA0(long pad, float a, float b);
extern "C" void fn_80366BE0(long pad, float a, float b);
extern "C" void fn_80366C00(long pad, float a, float b);
extern "C" void fn_80366BC0(long pad, float a, float b);
extern "C" float fn_800279B0();                                      // real-time clock, returns float

inline char* IO_Slot(long pad) { return lbl_8054DBF0 + pad * 0x1580; }
inline char* IO_SlotRec(char* slot, long idx) { return slot + idx * 0xf0; }
inline float& IO_SlotF(char* p, long off) { return *(float*)(p + off); }
inline long& IO_SlotL(char* p, long off) { return *(long*)(p + off); }
inline unsigned long& IO_SlotUL(char* p, long off) { return *(unsigned long*)(p + off); }
inline unsigned char& IO_SlotB(char* p, long off) { return *(unsigned char*)(p + off); }

extern "C" void fn_80028C14(long pad, long flag) {
    if (flag == 0) fn_80366E00(pad);
    else fn_80366DE0(pad);
}

// NONMATCHING: 84% stick-field reads and state-check branch layout
extern "C" void fn_80028C24(long pad, long, MTH_tt_Vector3* out) {
    long p = pad;
    if (fn_80028A94(&p)) {
        char* s = IO_Slot(p);
        if (IO_SlotB(s, 0x1578) != 0 && (signed char)IO_SlotB(s, 0xf5) != -7 &&
            (IO_SlotL(s, 0x19c) == 2 || IO_SlotL(s, 0x19c) == 5)) {
            float x = IO_SlotF(s, 0xf8);
            float y = IO_SlotF(s, 0xfc);
            out->x = x;
            out->y = y;
            out->z = 0.0f;
            return;
        }
    }
    fn_8001594C(out);
}

extern "C" void fn_80028CC4() {}

// NONMATCHING: 96% branch layout of the pad flag store
extern "C" void fn_80028CC8(long pad, long r4, long flag) {
    long p = pad;
    if (fn_80028A94(&p) && r4 == 0) {
        char* s = IO_Slot(p);
        if (IO_SlotUL(s, 0x8c) == 1) IO_SlotB(s, 0x1578) = (flag != 0);
    }
}

extern "C" long fn_80028D38(long pad, long r4) {
    long p = pad;
    long r = 0;
    if (r4 == 0 || (fn_80028A94(&p) && IO_SlotUL(IO_Slot(p), 0x8c) == 1)) r = 1;
    return r;
}

extern "C" void fn_80028DA0(long pad, long flag, MTH_tt_Vector3* out) {
    long p = pad;
    if (!fn_80028A94(&p)) {
        fn_8001594C(out);
        return;
    }
    float f = (flag != 0) ? 2.1f : 3.4f;
    fn_80017540(out, f, f, f);
}

extern "C" void fn_80028E18(long pad, long flag, MTH_tt_Vector3* out) {
    long p = pad;
    if (!fn_80028A94(&p)) {
        fn_8001594C(out);
        return;
    }
    const MTH_tt_Vector3* v;
    if (flag != 0) v = (const MTH_tt_Vector3*)(IO_Slot(p) + 0x100);
    else v = (const MTH_tt_Vector3*)(IO_Slot(p) + 0xa4);
    fn_80017540(out, v->x, v->y, v->z);
}

// NONMATCHING: 99% one float register order difference in the Y bias
extern "C" void fn_80028EB4(long pad, MTH_tt_Vector3* out) {
    long p = pad;
    if (!fn_80028A94(&p)) {
        fn_8001594C(out);
        return;
    }
    char* s = IO_Slot(p);
    fn_80017540(out, IO_SlotF(s, 0xb8), IO_SlotF(s, 0xbc), IO_SlotF(s, 0xe0));
    out->y = out->y + lbl_8054DC10[lbl_8054DC0C == 0];
}

// NONMATCHING: 99% one float register order difference in the Y bias
extern "C" void fn_80028F44(long pad, MTH_tt_Vector3* out) {
    long p = pad;
    if (!fn_80028A94(&p)) {
        fn_8001594C(out);
        return;
    }
    char* s = IO_Slot(p);
    fn_80017540(out, IO_SlotF(s, 0x10d0), IO_SlotF(s, 0x10d4), IO_SlotF(s, 0x10d8));
    out->y = out->y + lbl_8054DC10[lbl_8054DC0C == 0];
}

// NONMATCHING: 98% slot pointer register choice
extern "C" long fn_80028FD4(long pad) {
    long p = pad;
    if (!fn_80028A94(&p)) return -1;
    char* s = IO_Slot(p);
    long t = IO_SlotB(s, 0xf7);
    if ((unsigned long)(t - 8) <= 1 || t == 2 || t == 5 || t == 0x10) return (signed char)IO_SlotB(s, 0xf6);
    return -1;
}

// NONMATCHING: 91% slot pointer register choice in the float range checks
extern "C" long fn_80029054(long pad) {
    long p = pad;
    if (!fn_80028A94(&p)) return -1;
    char* s = IO_Slot(p);
    long t = IO_SlotB(s, 0xf7);
    if (!((unsigned long)(t - 8) <= 1 || t == 2 || t == 5 || t == 0x10)) return -1;
    if ((signed char)IO_SlotB(s, 0xf6) <= 0) return -2;
    float f = IO_SlotF(s, 0xe0);
    if (f < 0.7f) return -3;
    if (f > 5.0f) return -4;
    return 1;
}

extern "C" void fn_80029114(long pad, MTH_tt_Vector3* out) {
    long p = pad;
    if (!fn_80028A94(&p)) {
        fn_8001594C(out);
        return;
    }
    char* s = IO_Slot(p);
    fn_80017540(out, IO_SlotF(s, 0xcc), IO_SlotF(s, 0xd0), IO_SlotF(s, 0xe0));
}

// NONMATCHING: 97% float register allocation around the reciprocal conversion
extern "C" void fn_80029180(long pad, float a, long flag, float b) {
    long p = pad;
    if (!fn_80028A94(&p)) return;
    if (flag != 0) return;
    char* s = IO_Slot(p);
    // The original converts 1.0f / a with the runtime helper __cvt_fp2unsigned (fn_802A61DC).
    if (a > 0.0f) IO_SlotL(s, 0x10b0) = (unsigned long)(1.0f / a);
    else IO_SlotL(s, 0x10b0) = 0;
    IO_SlotF(s, 0x10b4) = b;
    IO_SlotF(s, 0x10b8) = fn_800279B0();
}

extern "C" void fn_8002923C(long pad, float a, long kind, float b) {
    long p = pad;
    if (!fn_80028A94(&p)) return;
    switch (kind) {
    case 0: fn_80366BA0(p, a, b); break;
    case 1: fn_80366BE0(p, a, b); break;
    case 2: fn_80366C00(p, a, b); break;
    case 3: fn_80366BC0(p, a, b); break;
    }
}

extern "C" long fn_80029300(long pad) {
    long p = pad;
    if (!fn_80028A94(&p)) return 0;
    return IO_SlotL(IO_Slot(p), 0x94);
}

// NONMATCHING: 81% branch layout of the record checks
extern "C" void fn_8002934C(long pad, long idx, long, MTH_tt_Vector3* out) {
    long p = pad;
    if (fn_80028A94(&p) && idx >= 0) {
        char* s = IO_Slot(p);
        if (idx < IO_SlotL(s, 0x94)) {
            char* r = IO_SlotRec(s, idx);
            if ((signed char)IO_SlotB(r, 0x205) != -7 &&
                (IO_SlotL(s, 0x19c) == 2 || IO_SlotL(s, 0x19c) == 5)) {
                float x = IO_SlotF(r, 0x208);
                float y = IO_SlotF(r, 0x20c);
                out->x = x;
                out->y = y;
                out->z = 0.0f;
                return;
            }
        }
    }
    fn_8001594C(out);
}

// NONMATCHING: 92% record pointer recomputation layout
extern "C" void fn_8002940C(long pad, long idx, long flag, MTH_tt_Vector3* out) {
    long p = pad;
    if (!fn_80028A94(&p)) {
        fn_8001594C(out);
        return;
    }
    if (idx < 0 || idx >= IO_SlotL(IO_Slot(p), 0x94)) {
        fn_8001594C(out);
        return;
    }
    const MTH_tt_Vector3* v;
    if (flag == 0) v = (const MTH_tt_Vector3*)(IO_SlotRec(IO_Slot(p), idx) + 0x1b4);
    else v = (const MTH_tt_Vector3*)(IO_SlotRec(IO_Slot(p), idx) + 0x210);
    fn_80017540(out, v->x, v->y, v->z);
}

// NONMATCHING: 86% record pointer register allocation
extern "C" void fn_800294C0(long pad, long idx, MTH_tt_Vector3* out) {
    long p = pad;
    if (fn_80028A94(&p) && idx >= 0) {
        char* s = IO_Slot(p);
        if (idx < IO_SlotL(s, 0x94)) {
            char* r = IO_SlotRec(s, idx);
            fn_80017540(out, IO_SlotF(r, 0x1c8), IO_SlotF(r, 0x1cc), IO_SlotF(r, 0x1f0));
            out->y = out->y + lbl_8054DC10[lbl_8054DC0C == 0];
            return;
        }
    }
    fn_8001594C(out);
}

// NONMATCHING: 89% record pointer register allocation
extern "C" long fn_80029578(long pad, long idx) {
    long p = pad;
    if (!fn_80028A94(&p) || idx < 0) return -1;
    char* s = IO_Slot(p);
    if (idx >= IO_SlotL(s, 0x94)) return -1;
    char* r = IO_SlotRec(s, idx);
    long t = IO_SlotB(r, 0x207);
    if (!((unsigned long)(t - 8) <= 1 || t == 2 || t == 5)) return -1;
    if ((signed char)IO_SlotB(r, 0x206) <= 0) return -2;
    float f = IO_SlotF(r, 0x1f0);
    if (f < 0.7f) return -3;
    if (f > 5.0f) return -4;
    return 1;
}

extern "C" long fn_80029658() { return 2; }

// NONMATCHING: 95% subfic/subfe idiom for the 0x10002/0x10003 result not reproduced
extern "C" long fn_80029660(long pad) {
    long p = pad;
    if (!fn_80028A94(&p)) return 1;
    char* s = IO_Slot(p);
    if (IO_SlotB(s, 0x1570) != 0) {
        long v = IO_SlotL(s, 0x1564);
        return 0x10003 + (v ? -1 : 0);
    }
    return 1;
}

// NONMATCHING: 78% branch layout (zero path first)
extern "C" long fn_800296D4(long pad) {
    long p = pad;
    long r;
    if (!fn_80028A94(&p)) r = 0;
    else r = IO_SlotL(IO_Slot(p), 0x19c);
    return r;
}

extern "C" void fn_80029720() {}

extern "C" void fn_80029724() {}
