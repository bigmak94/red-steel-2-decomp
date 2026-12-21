// IO (input) pad-slot query layer, 0x80028C14-0x80029728 (part of a larger TU).
// Pad slot (stride 0x1580, base = lbl_8054DBF0): +0x8C mode (1 = ready), +0x94 record count,
// +0xB8/BC/E0, +0xCC/D0, +0xF5 device type (-7 = absent), +0xF6 signed data, +0xF7 type,
// +0xF8/FC stick XY, +0x100/A4 vectors, +0x10B0..B8 (scalar, scalar, float, float), +0x10D0.. vector,
// +0x1564 / +0x1570 / +0x1578 flags, +0x19C state (2 or 5 = active).
// Pointer records (IO_PadRec, 0xF0 bytes): the current one at slot+0x98, an array of `count` (+0x94)
// at slot+0x1A8. Record class (+0x5F) 2/5/8/9 (and 0x10 for the current one) = valid pointer;
// +0x5E signed data must be > 0; +0x48 is a distance kept in [0.7, 5.0].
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
inline float& IO_SlotF(char* p, long off) { return *(float*)(p + off); }
inline long& IO_SlotL(char* p, long off) { return *(long*)(p + off); }
inline unsigned long& IO_SlotUL(char* p, long off) { return *(unsigned long*)(p + off); }
inline unsigned char& IO_SlotB(char* p, long off) { return *(unsigned char*)(p + off); }

struct IO_PadRec {                   // one 0xF0 record, array at slot+0x1A8 (count at slot+0x94)
    char p0[0x0c];
    MTH_tt_Vector3 v0c;              // slot+0x1B4 + i*0xF0
    char p18[0x20 - 0x18];
    float f20, f24;                  // +0x1C8, +0x1CC
    char p28[0x48 - 0x28];
    float f48;                       // +0x1F0
    char p4c[0x5d - 0x4c];
    signed char type;                // +0x205
    signed char data;                // +0x206
    unsigned char cls;               // +0x207
    float x, y;                      // +0x208, +0x20C
    MTH_tt_Vector3 v68;              // +0x210
    char p74[0xf0 - 0x74];
};
struct IO_PadSlot {
    char p0[0x94];
    long count;                      // +0x94
    IO_PadRec cur;                   // +0x98 current record (+0xF5 type, +0xF7 class, +0xF8 XY ...)
    char p188[0x19c - 0x188];
    long state;                      // +0x19C
    char p1a0[0x1a8 - 0x1a0];
    IO_PadRec recs[1];               // +0x1A8
};
inline IO_PadSlot* IO_PSlot(long pad) { return (IO_PadSlot*)IO_Slot(pad); }
// Y bias added to pointer positions; the original reads it through an inline accessor (operand order of fadds).
inline float IO_YBias() { return lbl_8054DC10[lbl_8054DC0C == 0]; }

extern "C" void fn_80028C14(long pad, long flag) {
    if (flag == 0) fn_80366E00(pad);
    else fn_80366DE0(pad);
}

extern "C" void fn_80028C24(long pad, long, MTH_tt_Vector3* out) {
    long p = pad;
    char* s;
    if (fn_80028A94(&p) == 0 || IO_SlotB(s = IO_Slot(p), 0x1578) == 0 || (signed char)IO_SlotB(s, 0xf5) == -7 ||
        (IO_SlotL(s, 0x19c) != 2 && IO_SlotL(s, 0x19c) != 5)) {
        fn_8001594C(out);
    } else {
        float x = IO_SlotF(s, 0xf8);
        float y = IO_SlotF(s, 0xfc);
        out->x = x;
        out->y = y;
        out->z = 0.0f;
    }
}

extern "C" void fn_80028CC4() {}

extern "C" void fn_80028CC8(long pad, long r4, long flag) {
    long p = pad;
    if (fn_80028A94(&p) && r4 == 0) {
        char* s = IO_Slot(p);
        if (IO_SlotUL(s, 0x8c) == 1) *(bool*)(s + 0x1578) = (flag != 0);   // +0x1578 is a bool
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

extern "C" void fn_80028EB4(long pad, MTH_tt_Vector3* out) {
    long p = pad;
    if (!fn_80028A94(&p)) {
        fn_8001594C(out);
        return;
    }
    char* s = IO_Slot(p);
    fn_80017540(out, IO_SlotF(s, 0xb8), IO_SlotF(s, 0xbc), IO_SlotF(s, 0xe0));
    out->y += IO_YBias();
}

extern "C" void fn_80028F44(long pad, MTH_tt_Vector3* out) {
    long p = pad;
    if (!fn_80028A94(&p)) {
        fn_8001594C(out);
        return;
    }
    char* s = IO_Slot(p);
    fn_80017540(out, IO_SlotF(s, 0x10d0), IO_SlotF(s, 0x10d4), IO_SlotF(s, 0x10d8));
    out->y += IO_YBias();
}

extern "C" long fn_80028FD4(long pad) {
    long p = pad;
    if (fn_80028A94(&p) == 0) return -1;
    IO_PadRec* r = &((IO_PadSlot*)IO_Slot(p))->cur;
    switch (r->cls) {
    case 2: case 5: case 8: case 9: case 0x10:
        return r->data;
    }
    return -1;
}

extern "C" long fn_80029054(long pad) {
    long p = pad;
    if (fn_80028A94(&p) == 0) return -1;
    char* s = IO_Slot(p);
    switch (IO_SlotB(s, 0xf7)) {
    case 2: case 5: case 8: case 9: case 0x10:
        if ((signed char)IO_SlotB(s, 0xf6) <= 0) return -2;
        if (IO_SlotF(s, 0xe0) < 0.7f) return -3;
        if (IO_SlotF(s, 0xe0) > 5.0f) return -4;
        return 1;
    }
    return -1;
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

// NONMATCHING: 99.7% runtime helper not yet named (the original calls fn_802A61DC = __cvt_fp2unsigned); logic verified
extern "C" void fn_80029180(long pad, float a, long flag, float b) {
    long p = pad;
    if (!fn_80028A94(&p) || flag) return;
    char* s = IO_Slot(p);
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

extern "C" void fn_8002934C(long pad, long idx, long, MTH_tt_Vector3* out) {
    long p = pad;
    IO_PadSlot* s;
    if (fn_80028A94(&p) == 0 || idx < 0 || idx >= (s = (IO_PadSlot*)IO_Slot(p))->count || s->recs[idx].type == -7 ||
        (s->state != 2 && s->state != 5)) {
        fn_8001594C(out);
    } else {
        IO_PadRec* r = &s->recs[idx];
        float x = r->x;
        float y = r->y;
        out->y = y;
        out->x = x;
        out->z = 0.0f;
    }
}

extern "C" void fn_8002940C(long pad, long idx, long flag, MTH_tt_Vector3* out) {
    long p = pad;
    IO_PadSlot* s;
    if (fn_80028A94(&p) == 0 || idx < 0 || idx >= (s = (IO_PadSlot*)IO_Slot(p))->count) {
        fn_8001594C(out);
    } else {
        MTH_tt_Vector3* v;
        if (flag != 0) v = &s->recs[idx].v68;
        else v = &s->recs[idx].v0c;
        fn_80017540(out, v->x, v->y, v->z);
    }
}

extern "C" void fn_800294C0(long pad, long idx, MTH_tt_Vector3* out) {
    long p = pad;
    IO_PadSlot* s;
    if (fn_80028A94(&p) == 0 || idx < 0 || idx >= (s = IO_PSlot(p))->count) {
        fn_8001594C(out);
    } else {
        IO_PadRec* r = &s->recs[idx];
        fn_80017540(out, r->f20, r->f24, r->f48);
        out->y += IO_YBias();
    }
}

extern "C" long fn_80029578(long pad, long idx) {
    long p = pad;
    IO_PadSlot* s;
    if (fn_80028A94(&p) == 0 || idx < 0 || idx >= (s = IO_PSlot(p))->count) return -1;
    IO_PadRec* r = &s->recs[idx];
    switch (r->cls) {
    case 2: case 5: case 8: case 9:
        if (r->data <= 0) return -2;
        if (r->f48 < 0.7f) return -3;
        if (r->f48 > 5.0f) return -4;
        return 1;
    }
    return -1;
}

extern "C" long fn_80029658() { return 2; }

extern "C" long fn_80029660(long pad) {
    long p = pad;
    if (!fn_80028A94(&p)) return 1;
    char* s = IO_Slot(p);
    if (IO_SlotB(s, 0x1570) != 0) return IO_SlotL(s, 0x1564) ? 0x10002 : 0x10003;
    return 1;
}

extern "C" long fn_800296D4(long pad) {
    long p = pad;
    if (fn_80028A94(&p) == 0) return 0;
    else return IO_SlotL(IO_Slot(p), 0x19c);
}

extern "C" void fn_80029720() {}

extern "C" void fn_80029724() {}
