// K3D render object helpers (80291B3C-802921C8). Object class not named yet: fields follow the asm.
// Vtables: lbl_8047118C / lbl_80471168 / lbl_80471144 / lbl_804711D4 / lbl_804711F8 (per class).
// Heap manager for the free calls: lbl_804A807C (fn_800403C4(mgr, p)).
#include "LyN/lyn.h"

extern char lbl_804711F8[];
extern char lbl_8047118C[];
extern char lbl_80471168[];
extern char lbl_80471144[];
extern char lbl_804711D4[];
extern char lbl_804A807C[];
extern const char lbl_8042CFD8[];
extern char lbl_805500AC[6];

extern "C" void fn_80290D20(void* o, unsigned short a, unsigned short b, unsigned short c, unsigned short d);
extern "C" void fn_80290FCC(void* o);
extern "C" void fn_80291010(void* o, long flags);
extern "C" void fn_800403C4(void* mgr, void* p);
extern "C" void* memset_generic(void* p, int c, unsigned long n);
extern "C" long fn_8003C4D4(const char* a, const char* b);

// Render object (fields by offset; some slots are words in one function and floats in another).
struct R18_Obj_ {
    void* vt;                                     // 0x00
    char pad04[4];
    unsigned long x08;                            // 0x08
    char pad0c[0x0c];
    union { unsigned long w18; float f18; };     // 0x18
    float f1c;                                    // 0x1c
    char pad20[0x0c];
    unsigned char b2c;                            // 0x2c
    char pad2d[3];
    long x30;                                     // 0x30 flag / state
    long x34;                                     // 0x34
    char pad38[8];
    float f40;                                    // 0x40
    float f44;                                    // 0x44
    unsigned long x48;                            // 0x48 (bytes 48..4b in one function)
    float f4c;                                    // 0x4c
    float f50;                                    // 0x50
    union { unsigned long w54; float f54; };     // 0x54
    unsigned long w58;                            // 0x58
    float f5c;                                    // 0x5c
    float f60;                                    // 0x60
    float f64;                                    // 0x64
};

// One entry of a parameter table (stride 0x1c): name, type byte 4 = float, source, output slot.
struct RND_Param_ {
    const char* name;                             // 0x00
    unsigned char pad4;                           // 0x04
    unsigned char type;                           // 0x05
    char pad6[6];
    float* src;                                   // 0x0c
    char pad10[8];
    void* dst;                                    // 0x18
};

#define FL(o, off) (*(float*)((char*)(o) + (off)))
#define WD(o, off) (*(unsigned long*)((char*)(o) + (off)))

extern "C" void fn_80291B3C() {}

extern "C" void fn_80291B40(void* o, long a, long b, long c, long d) {
    return fn_80290D20(o, (unsigned short)a, (unsigned short)b, (unsigned short)c, (unsigned short)d);
}

// NONMATCHING: 98.6% scheduling of the two clamps (logic verified)
extern "C" void fn_80291B54(R18_Obj_* o, float v) {
    float x = 2.0f * v;
    o->f40 = x;
    if (x > 0.0125f) o->f40 = 0.0125f;
    else if (x < 0.0f) o->f40 = 0.0f;
}

// NONMATCHING: 97.9% register allocation of the clamp (logic verified)
extern "C" void fn_80291B88(R18_Obj_* o, double v) {
    o->f40 = (float)v;
    if ((float)v > 1.0f) o->f40 = 1.0f;
}

extern "C" void fn_80291BA4(R18_Obj_* o) {
    long v = 0;
    if (o->x30 != 0 && o->f40 > 0.0f) v = 1;
    o->x30 = v;
}

extern "C" void fn_80291BD0(R18_Obj_* o) {
    o->x08 = 0;
    o->vt = lbl_804711F8;
    o->f18 = 1.0f;
    o->f1c = 1.0f;
    o->b2c = 0;
    o->x30 = -1;
}

extern "C" void* fn_80291C00(void* p, short flags) {
    if (p && flags > 0) fn_800403C4(lbl_804A807C, p);
    return p;
}

// NONMATCHING: 98.9% scheduling of the loop body (logic verified)
extern "C" void fn_80291C50(R18_Obj_* o, RND_Param_* ps, unsigned long count, long bind) {
    if (!ps) return;
    for (unsigned long i = 0; i < count; i++) {
        RND_Param_* e = &ps[i];
        if (e->type != 4) continue;
        if (fn_8003C4D4(e->name, lbl_8042CFD8)) {
            o->f18 = *e->src;
            if (bind) e->dst = (void*)&o->f18;
        } else if (fn_8003C4D4(e->name, lbl_805500AC)) {
            o->f1c = *e->src;
            if (bind) e->dst = (void*)&o->f1c;
        }
    }
}

extern "C" R18_Obj_* fn_80291D28(R18_Obj_* o) {
    fn_80290FCC(o);
    o->vt = lbl_8047118C;
    o->f44 = 0.0f;
    o->x34 = 3;
    unsigned char* b = (unsigned char*)&o->x48;
    b[3] = 0x80;
    b[1] = 0x80;
    b[0] = 0x80;
    b[2] = 0xFF;
    return o;
}

extern "C" void* fn_80291D8C(void* o, short flags) {
    if (o) {
        fn_80291010(o, 0);
        if (flags > 0) fn_800403C4(lbl_804A807C, o);
    }
    return o;
}

extern "C" void fn_80291DE8() {}

// NONMATCHING: 98.8% scheduling of the clamp (logic verified)
extern "C" void fn_80291DEC(R18_Obj_* o, double v, long a, long b, long c, long d) {
    o->f44 = (float)v;
    if ((float)v > 1.0f) o->f44 = 1.0f;
    if (o->f44 < -1.0f) o->f44 = -1.0f;
    return fn_80290D20(o, (unsigned short)a, (unsigned short)b, (unsigned short)c, (unsigned short)d);
}

extern "C" void fn_80291E2C(R18_Obj_* o) {
    long v = 0;
    if (o->x30 != 0 && o->f44 != 0.0f) v = 1;
    o->x30 = v;
}

extern "C" R18_Obj_* fn_80291E58(R18_Obj_* o) {
    fn_80290FCC(o);
    o->vt = lbl_80471168;
    memset_generic((char*)o + 0x4c, 0, 8);
    memset_generic((char*)o + 0x54, 0, 0x10);
    o->x34 = 0;
    o->x48 = 1;
    return o;
}

extern "C" void* fn_80291EC4(void* o, short flags) {
    if (o) {
        fn_80291010(o, 0);
        if (flags > 0) fn_800403C4(lbl_804A807C, o);
    }
    return o;
}

extern "C" void fn_80291F20() {}

// Two words copied as one unit (2 loads, then 2 stores): an 8-byte struct of longs.
struct R18_Pair_ { long w[2]; };
// Water parameter block (AFX_S_Water::SetParams second argument, R4 FakeShininessParams_).
struct R18_Shin_ { R18_Pair_ p; float z; float w; };
struct R18_Water_ {
    char pad[0x48];
    long x48;
    float f4c;
    float f50;
    R18_Pair_ p54;
    float f5c;
    float f60;
};
// Scaled copies through separate locals with `r = v; r *= k;`: gives fmuls (v, k) into a fresh register.
extern "C" void fn_80291F24(R18_Water_* o, float* a, R18_Shin_* b, long s0, long s1, long s2, long s3) {
    o->f4c = a[0];
    o->f50 = a[1];
    o->p54 = b->p;
    o->f5c = b->z;
    float rx, ry;
    float x = FL(o,0x54);
    float y = b->w;
    rx = x;
    rx *= 0.01f;
    ry = y;
    ry *= 0.2f;
    FL(o,0x54) = rx;
    o->f60 = ry;
    if (rx > 1.0f) FL(o,0x54) = 1.0f;
    if (o->f60 > 1.0f) o->f60 = 1.0f;
    if (o->f5c > 1.0f) o->f5c = 1.0f;
    if (o->f5c < -1.0f) o->f5c = -1.0f;
    o->x48 = 1;
    if (o->f5c == 0.0f || FL(o,0x54) < 0.0015625f) o->x48 = 0;
    return fn_80290D20(o, (unsigned short)s0, (unsigned short)s1, (unsigned short)s2, (unsigned short)s3);
}

extern "C" void fn_80291FFC(R18_Obj_* o) {
    long v = 0;
    if (o->x30 != 0 && o->f4c >= -1.0f && o->f4c < 1.0f) v = 1;
    o->x30 = v;
}

extern "C" R18_Obj_* fn_80292038(R18_Obj_* o) {
    fn_80290FCC(o);
    o->vt = lbl_80471144;
    o->x34 = 0;
    o->x30 = 1;
    return o;
}

extern "C" void* fn_80292084(void* o, short flags) {
    if (o) {
        fn_80291010(o, 0);
        if (flags > 0) fn_800403C4(lbl_804A807C, o);
    }
    return o;
}

extern "C" void fn_802920E0() {}

extern "C" void fn_802920E4(void* o, long a, long b, long c, long d) {
    return fn_80290D20(o, (unsigned short)a, (unsigned short)b, (unsigned short)c, (unsigned short)d);
}

extern "C" void fn_802920F8(R18_Obj_* o) {
    o->x30 = 1;
}

// NONMATCHING: 98.6% scheduling of the constant stores (logic verified)
extern "C" void fn_80292104(R18_Obj_* o) {
    o->vt = lbl_804711D4;
    o->x08 = 0;
    o->w18 = 4;
    FL(o, 0x2c) = 0.7f;
    FL(o, 0x30) = 0.005f;
    FL(o, 0x34) = 0.1f;
    FL(o, 0x38) = 0.7f;
    FL(o, 0x3c) = 0.5f;
    FL(o, 0x40) = 0.5f;
    FL(o, 0x44) = 0.0f;
    FL(o, 0x48) = 0.5f;
    FL(o, 0x4c) = 1.0f;
    FL(o, 0x50) = 1.0f;
    FL(o, 0x54) = 0.0f;
    FL(o, 0x58) = 0.0f;
    FL(o, 0x5c) = 0.5f;
    FL(o, 0x60) = 1.0f;
    FL(o, 0x64) = 1.0f;
}

extern "C" void* fn_80292178(void* p, short flags) {
    if (p && flags > 0) fn_800403C4(lbl_804A807C, p);
    return p;
}
