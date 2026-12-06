// Magma handler packet D0749 (0x80407710-0x8040867C, speed mode = default "magma" profile, no include).
// Handler class kit with a 0x5a-byte object (vptr at 0 and at 0x2c, four floats at 0x30, a bitfield byte at 0x40,
// five words at 0x44..0x54, two signed bytes at 0x58/0x59), its reset/copy/blend functions, the interpolation
// helpers (fn_80408330/fn_80408440) and a ref-counted node factory (fn_804085AC).

struct HdlObj {
    void* vt;                              // 0x00 vptr
    unsigned long u4;                      // 0x04
    unsigned long flags;                   // 0x08 blend-enable bits (see fn_80407C0C)
    char pad0c[0x20];                      // 0x0c..0x2b
    void* vt2;                             // 0x2c vptr of the second base
    float f[4];                            // 0x30..0x3c
    unsigned char fa : 1, fb : 1, fc : 1;  // 0x40: bits 0x80, 0x40, 0x20
    unsigned long w[5];                    // 0x44..0x54 (w[0] = 0x44)
    signed char c58, c59;                  // 0x58, 0x59
};

struct BlendDesc {                         // argument block of fn_80407C0C
    float factor;                          // 0x00
    long mode;                             // 0x04: 0 = keep A, 1 = linear, >= 2 = curve table
    HdlObj* a;                             // 0x08
    HdlObj* b;                             // 0x0c
    unsigned long mask;                    // 0x10: a set bit means "not blended"
};

struct EaseTbl {                           // interpolation curve object (lbl_8054EDE0)
    unsigned long u0;                      // 0x00
    unsigned long count;                   // 0x04
};                                         // 0x08: float* tab[mode] (curve for each mode)
#define TAB(t, m) (((float**)((char*)(t) + 8))[(m)])

union Word4 { unsigned long w; unsigned char b[4]; };

extern "C" {
void fn_8040C460(void* self);              // base class constructor
void fn_8040C4EC(void* self);              // base class constructor (second kit)
void fn_8040C53C(void* self, void* src);   // base class copy
void fn_8040C620(void* self, void* desc);  // base class blend (part of fn_80407C0C)
void fn_804079E0(HdlObj* self);            // reset of the handler fields
void fn_803A969C(void* self, long del);    // base class destructor
unsigned long fn_802A61DC(float f);        // float -> unsigned
void* fn_80400B98(void* alloc);            // node pool: new
long fn_80400FC8(void* pool, void* obj);   // pool: nonzero if obj is in the pool
void fn_80400E64(void* pool, void* obj);   // pool: release obj
void fn_802A5A10(void* p);                 // operator delete
unsigned char fn_80408330(EaseTbl* t, unsigned char a, unsigned char b, BlendDesc* d);
signed char fn_80408440(EaseTbl* t, signed char a, signed char b, BlendDesc* d);
}

extern void* lbl_805513C8;                 // class id of the handler (sda21)
extern char lbl_8049E8D8[0x10];            // vtable of the handler (primary base)
extern char lbl_8049E950[0x10];            // vtable of the second base
extern float lbl_80551398;                 // 0.0f (sda21)
extern double lbl_80551388;                // 2^52 conversion constant (sda21, used by fn_80408330 and the float blend)
extern float lbl_8054AAE8[4];              // default floats of the handler
extern unsigned long lbl_8054EF60;         // default word (sda21)
extern unsigned long lbl_8054EF64;         // default word (sda21)
extern void* lbl_8054EDE0;                 // interpolation curve object (sda21)
extern void (*lbl_8054DA1C)(void*);        // Magma delete hook
extern void* (*lbl_8054DA18)(unsigned long, long);   // Magma new hook
extern char lbl_8054B5E0[0x20], lbl_8054B8A8[0x20];  // node pools of the two deleting destructors
extern char lbl_8054ACD8[0x1E4];           // static handler object (address returned)
extern char lbl_80543680[0x1C];            // factory state (flag at +8)
extern char lbl_80497488[0x10], lbl_8049C9E0[0x10], lbl_8049AF24[0x10];   // node vtables

// ---- 0x80407710: class id getter -----------------------------------------------------------------------------
extern "C" void* fn_80407710(void) { return lbl_805513C8; }

// ---- 0x80407718: constructor of the handler ------------------------------------------------------------------
// NONMATCHING: 88.5% fill loop of w[1..3]: the original is a non-unrolled CTR loop; every counted form (for, while, byte pointer) is unrolled 8x by speed mode
extern "C" HdlObj* fn_80407718(HdlObj* self) {
    fn_8040C460(self);
    self->vt = (void*)lbl_8049E8D8;
    self->vt2 = (void*)lbl_8049E950;
    float z = lbl_80551398;
    self->f[0] = z;
    self->f[1] = z;
    self->f[2] = z;
    self->f[3] = z;
    self->w[0] = (unsigned long)-1;
    long neg = -1;
    long* p = (long*)((char*)self + 0x48);
    long* end = (long*)((char*)self + 0x54);
    if (p < end) {
        unsigned long n = ((unsigned long)end + 3 - (unsigned long)p) >> 2;
        do {
            *p++ = neg;
        } while (--n);
    }
    self->w[4] = (unsigned long)-1;
    fn_804079E0(self);
    return self;
}

// ---- 0x804077BC / 0x804078A8 / 0x80407990: scalar deleting destructors (no base destructor) -------------------
// (three copies in three vtables; identical code)
extern "C" void* fn_804077BC(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}
extern "C" void* fn_804078A8(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}
extern "C" void* fn_80407990(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// ---- 0x8040780C / 0x804078F8: deleting destructors with the base destructor and a node pool ------------------
extern "C" void* fn_8040780C(void* self, short del) {
    if (self) {
        if (self) { if (self) fn_803A969C(self, 0); }
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_8054B5E0, self)) fn_80400E64(lbl_8054B5E0, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}
extern "C" void* fn_804078F8(void* self, short del) {
    if (self) {
        if (self) fn_803A969C(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_8054B8A8, self)) fn_80400E64(lbl_8054B8A8, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// ---- 0x804079E0: reset of the handler fields -------------------------------------------------------------------
#define HDL_RESET(s)                                                              \
    do {                                                                          \
        (s)->f[0] = lbl_8054AAE8[0];                                              \
        (s)->f[1] = lbl_8054AAE8[1];                                              \
        (s)->f[2] = lbl_8054AAE8[2];                                              \
        (s)->f[3] = lbl_8054AAE8[3];                                              \
        (s)->fa = 0;                                                              \
        (s)->fb = 0;                                                              \
        (s)->fc = 0;                                                              \
        (s)->w[0] = lbl_8054EF60;                                                 \
        (s)->w[1] = lbl_8054EF60;                                                 \
        (s)->w[2] = lbl_8054EF60;                                                 \
        (s)->w[3] = lbl_8054EF60;                                                 \
        (s)->w[4] = lbl_8054EF64;                                                 \
        (s)->c58 = 0;                                                             \
        (s)->c59 = 0;                                                             \
    } while (0)

extern "C" void fn_804079E0(HdlObj* self) { HDL_RESET(self); }

// ---- 0x80407A5C: the same reset after the base constructor ------------------------------------------------------
extern "C" void fn_80407A5C(HdlObj* self) {
    fn_8040C4EC(self);
    HDL_RESET(self);
}

// ---- 0x80407B00 / 0x80407B1C: thunks: b->virtual slot 0x90 (a) with the arguments swapped -----------------------
// Magma virtual-call shape: 35 slots (the used slot is v34 = vtable offset 0x90)
struct MgmVt34 {
    virtual void v0(void);
    virtual void v1(void);
    virtual void v2(void);
    virtual void v3(void);
    virtual void v4(void);
    virtual void v5(void);
    virtual void v6(void);
    virtual void v7(void);
    virtual void v8(void);
    virtual void v9(void);
    virtual void v10(void);
    virtual void v11(void);
    virtual void v12(void);
    virtual void v13(void);
    virtual void v14(void);
    virtual void v15(void);
    virtual void v16(void);
    virtual void v17(void);
    virtual void v18(void);
    virtual void v19(void);
    virtual void v20(void);
    virtual void v21(void);
    virtual void v22(void);
    virtual void v23(void);
    virtual void v24(void);
    virtual void v25(void);
    virtual void v26(void);
    virtual void v27(void);
    virtual void v28(void);
    virtual void v29(void);
    virtual void v30(void);
    virtual void v31(void);
    virtual void v32(void);
    virtual void v33(void);
    virtual void v34(void* a);
};

extern "C" void fn_80407B00(void* a, void* b) {
    ((MgmVt34*)b)->v34(a);
}
extern "C" void fn_80407B1C(void* a, void* b) {
    ((MgmVt34*)b)->v34(a);
}

// ---- 0x80407B38: copy of the handler (base copy first) ---------------------------------------------------------
extern "C" void fn_80407B38(HdlObj* self, HdlObj* src) {
    HdlObj* dst = self;
    HdlObj* s = src;
    fn_8040C53C(dst, s);
    dst->f[0] = s->f[0];
    dst->f[1] = s->f[1];
    dst->f[2] = s->f[2];
    dst->f[3] = s->f[3];
    dst->fa = s->fa;
    dst->fb = s->fb;
    dst->fc = s->fc;
    dst->w[0] = s->w[0];
    dst->w[1] = s->w[1];
    dst->w[2] = s->w[2];
    dst->w[3] = s->w[3];
    dst->w[4] = s->w[4];
    dst->c58 = (signed char)(int)s->c58;
    dst->c59 = (signed char)(int)s->c59;
}

// ---- 0x80407C0C: blend of the handler between A (d->a) and B (d->b) by the descriptor d (1828 bytes) -------------
// Per channel: if the mask bit of d is clear, dst = A, and when B's flag bit is set the value moves towards B:
// mode 0: no change; mode 1: A + (B-A)*factor; mode >= 2: A + (B-A)*curve[mode][k], k = int(factor*(count-1)).
// Words and signed bytes use fn_80408330/fn_80408440 per byte. The bit-fields of the byte at 0x40 are copied from A.
#define BL_FLOAT(IDX, M)                                                          \
    if (~d->mask & (M)) {                                                       \
        float bv_ = B->f[IDX];                                                    \
        float fa_ = A->f[IDX];                                                    \
        if (bflags & (M)) {                                                       \
            EaseTbl* tb_ = (EaseTbl*)lbl_8054EDE0;                                \
            if (d->mode != 0) {                                                   \
                float t_ = bv_ - fa_;                                             \
                if (d->mode == 1) {                                               \
                    float p_ = t_ * d->factor;                                    \
                    fa_ = fa_ + p_;                                               \
                } else {                                                          \
                    unsigned long k_ = fn_802A61DC(d->factor * (float)(tb_->count - 1)); \
                    float p_ = t_ * TAB(tb_, d->mode)[k_];                        \
                    fa_ = fa_ + p_;                                               \
                }                                                                 \
            }                                                                     \
        }                                                                         \
        dst->f[IDX] = fa_;                                                        \
    }

#define BL_WORD(FIELD, M)                                                         \
    if (~d->mask & (M)) {                                                       \
        Word4 wa, wb, wr;                                                         \
        wb.w = B->FIELD;                                                          \
        wa.w = A->FIELD;                                                          \
        wr.w = wa.w;                                                              \
        if (bflags & (M)) {                                                       \
            unsigned char c0 = fn_80408330((EaseTbl*)lbl_8054EDE0, wa.b[0], wb.b[0], d);    \
            unsigned char c1 = fn_80408330((EaseTbl*)lbl_8054EDE0, wa.b[1], wb.b[1], d);    \
            unsigned char c2 = fn_80408330((EaseTbl*)lbl_8054EDE0, wa.b[2], wb.b[2], d);    \
            unsigned char c3 = fn_80408330((EaseTbl*)lbl_8054EDE0, wa.b[3], wb.b[3], d);    \
            wr.b[0] = c0;                                                         \
            wr.b[1] = c1;                                                         \
            wr.b[2] = c2;                                                         \
            wr.b[3] = c3;                                                         \
        }                                                                         \
        dst->FIELD = wr.w;                                                        \
    }

#define BL_SBYTE(FIELD, M)                                                        \
    if (~d->mask & (M)) {                                                       \
        signed char sa_ = A->FIELD;                                               \
        signed char sb_ = B->FIELD;                                               \
        signed char sr_ = sa_;                                                    \
        if (bflags & (M)) sr_ = fn_80408440((EaseTbl*)lbl_8054EDE0, sa_, sb_, d);           \
        dst->FIELD = sr_;                                                         \
    }

// NONMATCHING: 94.6% word blocks: stack slot order of wb/wa/wr differs; float blocks: 'bne body; b end' layout and B/flags register order; the 2^52 constant is a literal (lbl_80551388 is named in the original, a union-based conversion costs more)
extern "C" void fn_80407C0C(HdlObj* dst, BlendDesc* d) {
    fn_8040C620(dst, d);
    HdlObj* A = d->a;
    HdlObj* B = d->b;
    unsigned long bflags = B->flags;
    BL_FLOAT(2, 0x1000)
    BL_FLOAT(3, 0x2000)
    BL_FLOAT(0, 0x4000)
    BL_FLOAT(1, 0x8000)
    if (~d->mask & 0x40000000) dst->fa = A->fa;
    if (~d->mask & 0x80000000) dst->fb = A->fb;
    dst->fc = A->fc;
    BL_WORD(w[0], 0x00800000)
    BL_WORD(w[1], 0x01000000)
    BL_WORD(w[2], 0x02000000)
    BL_WORD(w[3], 0x04000000)
    BL_WORD(w[4], 0x08000000)
    BL_SBYTE(c58, 0x10000000)
    BL_SBYTE(c59, 0x20000000)
}

#undef BL_FLOAT
#undef BL_WORD
#undef BL_SBYTE
#undef HDL_RESET

// ---- 0x80408330: interpolate one unsigned byte (a = from, b = to) by the descriptor and the curve object ----------
extern "C" unsigned char fn_80408330(EaseTbl* t, unsigned char a, unsigned char b, BlendDesc* d) {
    if (d->mode == 0) return a;
    long diff = (long)b - (long)a;
    if (d->mode == 1) {
        float v = (float)diff * d->factor;
        return (unsigned char)(a + (long)v);
    }
    float n = (float)(t->count - 1);
    unsigned long k = fn_802A61DC(d->factor * n);
    float c = TAB(t, d->mode)[k];
    float v = (float)diff * c;
    return (unsigned char)(a + (long)v);
}

// ---- 0x80408440: the same for a signed byte ---------------------------------------------------------------------
extern "C" signed char fn_80408440(EaseTbl* t, signed char a, signed char b, BlendDesc* d) {
    if (d->mode == 0) return a;
    long diff = (long)b - (long)a;
    if (d->mode == 1) {
        float v = (float)diff * d->factor;
        return (signed char)(a + (long)v);
    }
    float n = (float)(t->count - 1);
    unsigned long k = fn_802A61DC(d->factor * n);
    float c = TAB(t, d->mode)[k];
    float v = (float)diff * c;
    return (signed char)(a + (long)v);
}

// ---- 0x80408550: scalar deleting destructor of a plain object ---------------------------------------------------
extern "C" void* fn_80408550(void* self, short del) {
    if (self && del > 0) fn_802A5A10(self);
    return self;
}

// ---- 0x80408594 / 0x804085A0: static handler object (virtual getters) ---------------------------------------------
extern "C" void* fn_80408594(void*) { return lbl_8054ACD8; }
extern "C" void* fn_804085A0(void*) { return lbl_8054ACD8; }

// ---- 0x804085AC: factory: *holder = new node built from the floats of src (ref count + 1) ------------------------
struct HdlNode {                           // 0x18-byte ref-counted node
    void* vt;                              // 0x00
    unsigned long rc;                      // 0x04
    float f[4];                            // 0x08..0x14
};

extern "C" void fn_804085AC(HdlNode** holder, HdlObj* src) {
    HdlNode* n;
    if (*(unsigned char*)(lbl_80543680 + 8)) {
        n = (HdlNode*)fn_80400B98(lbl_80543680);
    } else {
        n = (HdlNode*)lbl_8054DA18(0x18, 0);
    }
    if (n) {
        n->vt = (void*)lbl_80497488;
        n->rc = 0;
        n->vt = (void*)lbl_8049C9E0;
        n->vt = (void*)lbl_8049AF24;
        n->f[0] = src->f[0];
        n->f[1] = src->f[1];
        n->f[2] = src->f[2];
        n->f[3] = src->f[3];
    }
    *holder = n;
    if (n) n->rc = n->rc + 1;
}
