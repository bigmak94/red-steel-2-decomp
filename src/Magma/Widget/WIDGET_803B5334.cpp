// Magma widget TU 0x803B5334-0x803B5D60 (packet D0639, speed mode = default "magma" profile).
// Widget object helpers (constructor, copy, rect/flag updates), vtable forwarders, the GX-style
// quad builder fn_803B5770 and empty virtual stubs (0x803B5D34-0x803B5D5C).

union W18 {                                        // word at 0x18 of a widget (big-endian bit fields)
    unsigned long w;
    struct { signed long top : 8; signed long hi : 4; signed long lo : 4; unsigned long rest : 16; } f;
    unsigned char by[4];
    struct { unsigned char pad0, pad1; struct { unsigned char flag : 1; unsigned char rest : 7; } s; } b;  // b.s.flag = 0x1a
};

struct MgmW {                                      // widget object (only the used fields are named)
    void* vt0;                                     // 0x00
    char p04[0x10];                                // 0x04
    void* vt14;                                    // 0x14
    W18 w18;                                       // 0x18
    long id1c;                                     // 0x1c
    char p20[4];                                   // 0x20
    short rect[4];                                 // 0x24 (x, y, w, h)
    char p2c[0x14];                                // 0x2c
    struct { unsigned char fA : 1; unsigned char fB : 1; unsigned char fC : 1; unsigned char rest : 5; } b40;  // 0x40 flags
};

struct MgmPair { void* p0; void* p4; MgmW* p8; MgmW* pc; };   // argument 2 of fn_803B5500

// vtable of the widget class as seen from the forwarders: slot = (offset - 8) / 4
struct MgmV {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void* v8(void* a);
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(short* rc);
};

// GX object of lbl_8054ECE0 (slots used by fn_803B5770)
struct MgmGx {
    virtual void v0(); virtual void v1(); virtual void v2(long a); virtual void v3(long a, long b);
    virtual void v4(long a, long b); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(long a);
    virtual void v12(); virtual void v13(long a); virtual void v14(long a, float b, float c, float d);
    virtual void v15(long a, unsigned long* b); virtual void v16(long a, float b, float c);
};
// helper object of lbl_8054EB38 (slots used by fn_803B5770)
struct MgmFx {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(float a, float b, float c); virtual void v6();
    virtual void v7(float a, float b, float c, float d);
};

struct Spr {                                       // argument 2 of fn_803B5770
    char p0[0x18]; float f18; short s1c; short s1e; char p20[0x10];
    float f30; float f34; float f38; float f3c;
    struct { unsigned char fA : 1; unsigned char fB : 1; unsigned char fC : 1; unsigned char rest : 5; } b40;
};
struct Fl4 { float f0; float f4; float f8; float fc; };

extern "C" {
void fn_803C7B8C(void*);                           // widget base constructor
void fn_803C811C(void*, void*);                    // widget base copy
void fn_803C8100(void*, void*);                    // widget base update
void fn_803B6824(short* out, short a, short b);    // rect helper
void fn_803CE728(long id, void* a, void* b, void* c, void* d);
short fn_803CE680(long id);
short fn_803CE6D4(long id);
Fl4* fn_803CE74C(long id);
long fn_803CE87C(long id);
}

extern char lbl_804998C8[], lbl_80499988[];        // vtables of the widget class
extern void (*lbl_8054DA1C)(void*);                // operator delete hook of Magma (called through a pointer)
extern long lbl_80551030;
struct F2 { float a; float b; };
extern F2 lbl_80551040;                           // { 0.0f, epsilon }
extern char* lbl_8054EB28;                         // render state object
extern void* lbl_8054EB38;                         // render helper object
extern void* lbl_8054ECE0;                         // GX object

// 0x803B5334: widget constructor (base ctor, two vptrs, id/flag fields)
extern "C" MgmW* fn_803B5334(MgmW* self) {
    fn_803C7B8C(self);
    self->vt0 = lbl_804998C8;
    self->vt14 = lbl_80499988;
    self->id1c = 0;
    self->w18.f.top = 0;
    self->w18.b.s.flag = 0;
    self->w18.f.hi = 2;
    self->w18.f.lo = 2;
    return self;
}

// 0x803B53B0: deleting-hook helper (no base destructor)
extern "C" void* fn_803B53B0(void* self, short del) {
    if (self && del > 0 && self) lbl_8054DA1C(self);
    return self;
}

// 0x803B5400: writes four shorts (scaled by the float locals) from the id at +0x1c
extern "C" short* fn_803B5400(MgmW* self, short* out) {
    if (self->id1c != 0) {
        short a14[2];
        short a10[2];
        float fc, f8;
        fn_803CE728(self->id1c, a14, a10, &fc, &f8);
        out[0] = 0;
        out[2] = 0;
        out[1] = (short)(fc * (float)fn_803CE680(self->id1c));
        out[3] = (short)(f8 * (float)fn_803CE6D4(self->id1c));
    } else {
        out[0] = 0; out[1] = 0; out[2] = 0; out[3] = 0;
    }
    return out;
}

// 0x803B5500: updates the rectangles of two widgets (flag bit 0x20 = rect is dirty)
// NONMATCHING: 91% callee-saved register numbering (target keeps a/b in r17/r18, zero in r31)
extern "C" void fn_803B5500(MgmV* a, MgmPair* b) {
    MgmW* r30 = b->p8;
    MgmW* r29 = b->pc;
    unsigned char f30 = r30->b40.fC;
    unsigned char f29 = r29->b40.fC;
    short x30 = r30->rect[0], y30 = r30->rect[1], w30 = r30->rect[2], h30 = r30->rect[3];
    short x29 = r29->rect[0], y29 = r29->rect[1], w29 = r29->rect[2], h29 = r29->rect[3];
    if (f30 != 0 || f29 != 0) {
        short rc[4];
        rc[0] = 0; rc[1] = 0; rc[2] = 0; rc[3] = 0;
        a->v19(rc);
        if (r30->b40.fC) {
            r30->b40.fC = 0;
            fn_803B6824(rc, x30, w30);
            r30->rect[0] = rc[0]; r30->rect[1] = rc[1]; r30->rect[2] = rc[2]; r30->rect[3] = rc[3];
        }
        if (r29->b40.fC) {
            r29->b40.fC = 0;
            fn_803B6824(rc, x29, w29);
            r29->rect[0] = rc[0]; r29->rect[1] = rc[1]; r29->rect[2] = rc[2]; r29->rect[3] = rc[3];
        }
    }
    fn_803C8100(a, b);
    if (f30) {
        r30->b40.fC = 1;
        r30->rect[0] = x30; r30->rect[1] = y30; r30->rect[2] = w30; r30->rect[3] = h30;
    }
    if (f29) {
        r29->b40.fC = 1;
        r29->rect[0] = x29; r29->rect[1] = y29; r29->rect[2] = w29; r29->rect[3] = h29;
    }
}

// 0x803B56A0: copy assignment of the 0x18-0x1f fields after the base copy
extern "C" void fn_803B56A0(MgmW* dst, MgmW* src) {
    fn_803C811C(dst, src);
    dst->id1c = src->id1c;
    dst->w18.f.top = src->w18.f.top;
    dst->w18.b.s.flag = src->w18.b.s.flag;
    dst->w18.f.hi = src->w18.f.hi;
    dst->w18.f.lo = src->w18.f.lo;
}

// 0x803B5734: forwards to virtual slot 8 of the second object (argument order swapped)
extern "C" void* fn_803B5734(void* a, MgmV* b) {
    return b->v8(a);
}

extern "C" void fn_803B5750() {}

// 0x803B5754: same forwarder as fn_803B5734
extern "C" void* fn_803B5754(void* a, MgmV* b) {
    return b->v8(a);
}

// 0x803B5770: draws one quad of a widget through the GX object
// NONMATCHING: 98.1% float register allocation only; logic verified. The corner products must not be fused
// with the following add (two separate roundings in the original).
#define MGM_GX ((MgmGx*)lbl_8054ECE0)
#define MGM_FX ((MgmFx*)lbl_8054EB38)
#define MGM_EB (lbl_8054EB28)
extern "C" void fn_803B5770(MgmW* arg0, Spr* arg1, long arg2, long arg3, long arg4, short* arg5,
                            unsigned char* arg6) {
    float var_f30, var_f29, var_f31, var_f28, var_f29_2, var_f30_2, var_f31_2;
    float temp_f31, temp_f31_2, temp_f0, temp_f0_2;
    if (fn_803CE87C(arg2) != 0 &&
        (arg6[0] != 0 || arg6[4] != 0 || arg6[8] != 0 || arg6[12] != 0 ||
         *(unsigned char*)(MGM_EB + 0x18C) != 0)) {
        MGM_GX->v13(lbl_80551030);
        MGM_GX->v3(arg3, arg4);
        MGM_GX->v4(arg0->w18.f.hi, arg0->w18.f.lo);
        MGM_GX->v2(*(long*)(MGM_EB + *(unsigned char*)(MGM_EB + 0xD8) * 4 + 0xDC));
        MGM_FX->v3();
        MGM_FX->v5((float)arg5[0], (float)arg5[2], lbl_80551040.a);
        float temp_f1 = arg1->f18;
        if (temp_f1 > lbl_80551040.b || temp_f1 < -lbl_80551040.b) {
            MGM_FX->v7((float)arg1->s1c, (float)arg1->s1e, lbl_80551040.a, arg1->f18);
        }
        MGM_GX->v5();
        var_f30 = (float)(arg5[1] - arg5[0]);
        var_f29 = (float)(arg5[3] - arg5[2]);
        if (arg1->b40.fC) {
            if (arg2 != 0) {
                temp_f31 = (float)fn_803CE680(arg2);
                var_f30 = fn_803CE74C(arg2)->f8 * temp_f31;
                temp_f31_2 = (float)fn_803CE6D4(arg2);
                var_f29 = fn_803CE74C(arg2)->fc * temp_f31_2;
            } else {
                var_f30 = lbl_80551040.a;
                var_f29 = var_f30;
            }
        }
        MGM_GX->v11(arg2);
        long temp_r0 = *(long*)(MGM_EB + *(unsigned char*)(MGM_EB + 0xD8) * 4 + 0xDC);
        // modes 0 and 1 use +0x13C, anything else +0x140 (written with jumps: the original compares twice)
        if (temp_r0 == 0) goto use13C;
        if (temp_r0 != 1) goto use140;
    use13C:
        var_f31 = *(float*)(MGM_EB + 0x13C);
        goto gotz;
    use140:
        var_f31 = *(float*)(MGM_EB + 0x140);
    gotz:;
        MGM_GX->v14(0, lbl_80551040.a, lbl_80551040.a, var_f31);
        MGM_GX->v14(1, var_f30, lbl_80551040.a, var_f31);
        MGM_GX->v14(2, var_f30, var_f29, var_f31);
        MGM_GX->v14(3, lbl_80551040.a, var_f29, var_f31);
        MGM_GX->v15(0, (unsigned long*)arg6);
        MGM_GX->v15(1, (unsigned long*)(arg6 + 4));
        MGM_GX->v15(2, (unsigned long*)(arg6 + 8));
        MGM_GX->v15(3, (unsigned long*)(arg6 + 12));
        var_f29_2 = arg1->f30;
        var_f29_2 *= fn_803CE74C(arg2)->f8;
        var_f29_2 = fn_803CE74C(arg2)->f0 + var_f29_2;
        var_f30_2 = arg1->f34;
        var_f30_2 *= fn_803CE74C(arg2)->fc;
        var_f30_2 = fn_803CE74C(arg2)->f4 + var_f30_2;
        var_f28 = arg1->f38;
        var_f28 *= fn_803CE74C(arg2)->f8;
        var_f28 = var_f29_2 + var_f28;
        var_f31_2 = arg1->f3c;
        var_f31_2 *= fn_803CE74C(arg2)->fc;
        var_f31_2 = var_f30_2 + var_f31_2;
        if (arg1->b40.fA) {
            temp_f0 = var_f28;
            var_f28 = var_f29_2;
            var_f29_2 = temp_f0;
        }
        if (arg1->b40.fB) {
            temp_f0_2 = var_f31_2;
            var_f31_2 = var_f30_2;
            var_f30_2 = temp_f0_2;
        }
        MGM_GX->v16(0, var_f29_2, var_f30_2);
        MGM_GX->v16(1, var_f28, var_f30_2);
        MGM_GX->v16(2, var_f28, var_f31_2);
        MGM_GX->v16(3, var_f29_2, var_f31_2);
        MGM_GX->v12();
        MGM_GX->v6();
        MGM_FX->v4();
    }
}

// 0x803B5D34-0x803B5D5C: empty virtual stubs of the widget class (blr)
extern "C" void fn_803B5D34() {}
extern "C" void fn_803B5D38() {}
extern "C" void fn_803B5D3C() {}
extern "C" void fn_803B5D40() {}
extern "C" void fn_803B5D44() {}
extern "C" void fn_803B5D48() {}
extern "C" void fn_803B5D4C() {}
extern "C" void fn_803B5D50() {}
extern "C" void fn_803B5D54() {}
extern "C" void fn_803B5D58() {}
extern "C" void fn_803B5D5C() {}
