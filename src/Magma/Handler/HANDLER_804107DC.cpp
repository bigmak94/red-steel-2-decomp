// Magma "Handler" class kit, packet D0764 (speed mode = default "magma" profile, no include).
// 0x804107DC-0x80411100: class-id getter, constructors (base call, two vtables, field init), deleting destructor,
// field copy, a float/word/byte/short position blend (curve object lbl_8054EDE0), pool-allocated 12-byte nodes with
// three vtable stores, and getters that read a field through virtual slot 0x28.

// handler object of this class: the Hnd layout of fn_8040FB58 (0x00-0x36) plus a third base at 0x38
struct HndD {
    void* vt0;                                     // 0x00
    unsigned long w4;                              // 0x04
    void* p8;                                      // 0x08
    char pad0c[0x2c - 0x0c];                       // 0x0C
    void* vt2c;                                    // 0x2C
    float f30;                                     // 0x30
    short s34;                                     // 0x34
    short pad36;                                   // 0x36
    void* vt38;                                    // 0x38
    short s3c;                                     // 0x3C
    short s3e;                                     // 0x3E
    float f40;                                     // 0x40
    long w44;                                      // 0x44
    signed char b48;                               // 0x48
    signed char b49;                               // 0x49
};
struct Ctx2 {                                      // argument block of the blend (fn_8040FC90 / fn_8040A0D4 layout)
    float scale;                                   // 0x00
    long mode;                                     // 0x04
    HndD* X;                                       // 0x08
    HndD* Y;                                       // 0x0C
    unsigned long flags;                           // 0x10
};
struct EaseTbl {                                   // interpolation curve object (lbl_8054EDE0)
    unsigned long u0;                              // 0x00
    unsigned long count;                           // 0x04
};                                                 // 0x08: float* tab[mode]
#define TAB(t, m) (((float**)((char*)(t) + 8))[(m)])
union Word4 { unsigned long w; unsigned char b[4]; };
struct NodeA { void* vptr; unsigned long w4; long w8; };         // 12-byte pool node (vtables, refcount, one word)
struct NodeB { void* vptr; unsigned long w4; short s8; short sa; };
struct NodeF { void* vptr; unsigned long w4; float f8; };

extern unsigned long lbl_80551428;                 // class id of this class
extern char lbl_8054C4D8[];                        // static object (address only)
extern char lbl_8049F398[], lbl_8049F410[];        // vtables stored by the constructor
extern char lbl_80497488[], lbl_8049C9E0[], lbl_80497434[], lbl_80497128[], lbl_804973CC[], lbl_80499054[];
extern long lbl_8054EF40;                          // default word (4 bytes)
extern short lbl_8054EF44;                         // default short
extern short lbl_8055134C;                         // default short
extern unsigned char lbl_80551343, lbl_80551344;   // default bytes (loaded unsigned, stored to signed fields)
extern float lbl_80551348;                         // default float (10.0f, converted through unsigned short)
extern long lbl_80551290;                          // fallback integer (0x80000000)
extern void (*lbl_8054DA1C)(void*);                // operator delete hook of Magma (called through a pointer)
extern void* (*lbl_8054DA18)(unsigned long, unsigned long);   // allocator hook of Magma
extern void* lbl_8054EDE0;                         // interpolation curve object (pointer)
extern unsigned char lbl_8053F444[], lbl_8053F2A0[], lbl_8053F40C[], lbl_805403B0[];   // pool singletons (byte 8 = enabled)

extern "C" {
void fn_8040FB58(void* self);                      // base constructor (both vtables, default position)
void fn_8040FC0C(void* self);                      // base call, then default position
void fn_8040FC48(void* self, void* src);           // base copy, then position copy
void fn_8040FC90(void* self, void* c);             // position blend (base call first)
void* fn_80400B98(void* pool);                     // pool allocation (flag set)
void fn_802A5A10(void* p);                         // operator delete
int fn_802A61DC(float);                            // float to index helper
unsigned char fn_80408330(void* t, unsigned char a, unsigned char b, void* d);
signed char fn_80408440(void* t, signed char a, signed char b, void* d);
short fn_8040A0D4(void* obj, short a, short b, void* c);
}

extern "C" void fn_8041088C(HndD* self);           // field init, defined below (called, not inlined)

// 0x804107DC: class id
extern "C" unsigned long fn_804107DC() { return lbl_80551428; }

// 0x804107E4: constructor (base constructor, first and second vtable, field 0x44 = -1, field init)
extern "C" HndD* fn_804107E4(HndD* self) {
    fn_8040FB58(self);
    self->vt0 = lbl_8049F398;
    self->vt38 = lbl_8049F410;
    self->w44 = -1;
    fn_8041088C(self);
    return self;
}

// 0x8041083C: scalar deleting destructor (no base call, delete hook when del > 0)
extern "C" void* fn_8041083C(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8041088C: field init (word, two bytes, float from a 16-bit conversion, two shorts)
extern "C" void fn_8041088C(HndD* self) {
    self->w44 = lbl_8054EF40;
    self->b48 = lbl_80551343;
    self->b49 = lbl_80551344;
    self->f40 = (float)(unsigned short)lbl_80551348;
    self->s3c = lbl_8054EF44;
    self->s3e = lbl_8055134C;
}

// 0x804108F8: constructor variant (base call, then the same field init written in place)
extern "C" void fn_804108F8(HndD* self) {
    fn_8040FC0C(self);
    self->w44 = lbl_8054EF40;
    self->b48 = lbl_80551343;
    self->b49 = lbl_80551344;
    self->f40 = (float)(unsigned short)lbl_80551348;
    self->s3c = lbl_8054EF44;
    self->s3e = lbl_8055134C;
}

struct VObj33 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void* v33(void* a); };
// 0x80410984 / 0x804109A0: tail call of virtual slot 0x8c (index 33 of the class) of the second argument, with the first as argument
extern "C" void* fn_80410984(void* self, void* o) { return ((VObj33*)o)->v33(self); }
extern "C" void* fn_804109A0(void* self, void* o) { return ((VObj33*)o)->v33(self); }

// 0x804109BC: field copy after the base copy
extern "C" void fn_804109BC(HndD* self, HndD* src) {
    fn_8040FC48(self, src);
    self->w44 = src->w44;
    { long t = src->b48; self->b48 = (signed char)t; }
    { long t = src->b49; self->b49 = (signed char)t; }
    self->f40 = src->f40;
    self->s3c = src->s3c;
    self->s3e = src->s3e;
}

// 0x80410A2C: position/field blend of dst between X = c->X and Y = c->Y (curve object lbl_8054EDE0 for modes >= 2)
// NONMATCHING: 94.6% mode-test branch layout (bne vs beq), byte/short extension placement and the tail of the word blend (logic verified)
extern "C" void fn_80410A2C(HndD* dst, Ctx2* c) {
    fn_8040FC90(dst, c);
    HndD* X = c->X;
    unsigned long Z;
    HndD* Y = c->Y;
    Z = (unsigned long)Y->p8;
    if (~c->flags & 0x00100000) {                  // float 0x40
        float yf = Y->f40;
        float d;
        float xf = X->f40;
        float v = xf;
        if (Z & 0x00100000) {
            EaseTbl* curve = (EaseTbl*)lbl_8054EDE0;
            if (c->mode != 0) {
                d = yf - xf;
                if (c->mode == 1) {
                    float t = d * c->scale;
                    v = xf + t;
                } else {
                    float s = c->scale * (float)(curve->count - 1);
                    int idx = fn_802A61DC(s);
                    float t = d * TAB(curve, c->mode)[idx];
                    v = xf + t;
                }
            }
        }
        dst->f40 = v;
    }
    if (~c->flags & 0x08000000) {                  // word 0x44, blended per byte
        Word4 wa, wb;
        wb.w = Y->w44;
        wa.w = X->w44;
        if (Z & 0x08000000) {
            unsigned char c0 = fn_80408330((EaseTbl*)lbl_8054EDE0, wa.b[0], wb.b[0], c);
            unsigned char c1 = fn_80408330((EaseTbl*)lbl_8054EDE0, wa.b[1], wb.b[1], c);
            unsigned char c2 = fn_80408330((EaseTbl*)lbl_8054EDE0, wa.b[2], wb.b[2], c);
            unsigned char c3 = fn_80408330((EaseTbl*)lbl_8054EDE0, wa.b[3], wb.b[3], c);
            Word4 wr;
            wr.b[3] = c3;
            wr.b[2] = c2;
            wr.b[1] = c1;
            wr.b[0] = c0;
            dst->w44 = wr.w;
        } else {
            dst->w44 = X->w44;
        }
    }
    if (~c->flags & 0x10000000) {                  // byte 0x48
        long ya = Y->b48;
        long xa = X->b48;
        long r;
        if (Z & 0x10000000) r = fn_80408440((EaseTbl*)lbl_8054EDE0, xa, ya, c);
        else r = xa;
        dst->b48 = r;
    }
    if (~c->flags & 0x20000000) {                  // byte 0x49
        long ya = Y->b49;
        long xa = X->b49;
        long r;
        if (Z & 0x20000000) r = fn_80408440((EaseTbl*)lbl_8054EDE0, xa, ya, c);
        else r = xa;
        dst->b49 = r;
    }
    if (~c->flags & 0x00200000) {                  // short 0x3c
        long ya = Y->s3c;
        long xa = X->s3c;
        short r;
        if (Z & 0x00200000) r = fn_8040A0D4((EaseTbl*)lbl_8054EDE0, xa, ya, c);
        else r = xa;
        dst->s3c = r;
    }
    if (~c->flags & 0x00400000) {                  // short 0x3e
        long ya = Y->s3e;
        long xa = X->s3e;
        short r;
        if (Z & 0x00400000) r = fn_8040A0D4((EaseTbl*)lbl_8054EDE0, xa, ya, c);
        else r = xa;
        dst->s3e = r;
    }
}

// 0x80410CFC: scalar deleting destructor (operator delete when del > 0)
extern "C" void* fn_80410CFC(void* self, short del) {
    if (self) {
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x80410D40 / 0x80410D4C: address of the static object lbl_8054C4D8 (two copies)
extern "C" void* fn_80410D40() { return lbl_8054C4D8; }
extern "C" void* fn_80410D4C() { return lbl_8054C4D8; }

// 0x80410D58: makes a pool node (vtables, w8 = src->s3c), stores it in *out and takes a reference
extern "C" void fn_80410D58(void** out, HndD* src) {
    NodeA* p;
    if (lbl_8053F444[8]) p = (NodeA*)fn_80400B98(lbl_8053F444);
    else p = (NodeA*)lbl_8054DA18(12, 0);
    if (p) {
        long w = src->s3c;
        p->vptr = lbl_80497488;
        p->w4 = 0;
        p->vptr = lbl_8049C9E0;
        p->vptr = lbl_80497434;
        p->w8 = w;
    }
    *out = p;
    if (p) p->w4 += 1;
}

// 0x80410E10: as fn_80410D58, with src->s3e
extern "C" void fn_80410E10(void** out, HndD* src) {
    NodeA* p;
    if (lbl_8053F444[8]) p = (NodeA*)fn_80400B98(lbl_8053F444);
    else p = (NodeA*)lbl_8054DA18(12, 0);
    if (p) {
        long w = src->s3e;
        p->vptr = lbl_80497488;
        p->w4 = 0;
        p->vptr = lbl_8049C9E0;
        p->vptr = lbl_80497434;
        p->w8 = w;
    }
    *out = p;
    if (p) p->w4 += 1;
}

// 0x80410EC8: as fn_80410D58 with pool lbl_8053F2A0, a float node (src->f40) and vtable lbl_80497128
extern "C" void fn_80410EC8(void** out, HndD* src) {
    NodeF* p;
    if (lbl_8053F2A0[8]) p = (NodeF*)fn_80400B98(lbl_8053F2A0);
    else p = (NodeF*)lbl_8054DA18(12, 0);
    if (p) {
        float f = src->f40;
        p->vptr = lbl_80497488;
        p->w4 = 0;
        p->vptr = lbl_8049C9E0;
        p->vptr = lbl_80497128;
        p->f8 = f;
    }
    *out = p;
    if (p) p->w4 += 1;
}

// 0x80410F80: as fn_80410D58 with pool lbl_8053F40C, w8 = src->w44 and vtable lbl_804973CC
extern "C" void fn_80410F80(void** out, HndD* src) {
    NodeA* p;
    if (lbl_8053F40C[8]) p = (NodeA*)fn_80400B98(lbl_8053F40C);
    else p = (NodeA*)lbl_8054DA18(12, 0);
    if (p) {
        long w = src->w44;
        p->vptr = lbl_80497488;
        p->w4 = 0;
        p->vptr = lbl_8049C9E0;
        p->vptr = lbl_804973CC;
        p->w8 = w;
    }
    *out = p;
    if (p) p->w4 += 1;
}

// 0x80411038: as fn_80410D58 with pool lbl_805403B0, two signed bytes (0x48, 0x49) as shorts and vtable lbl_80499054
extern "C" void fn_80411038(void** out, HndD* src) {
    NodeB* p;
    if (lbl_805403B0[8]) p = (NodeB*)fn_80400B98(lbl_805403B0);
    else p = (NodeB*)lbl_8054DA18(12, 0);
    if (p) {
        short a = src->b48;
        short b = src->b49;
        p->vptr = lbl_80497488;
        p->w4 = 0;
        p->vptr = lbl_8049C9E0;
        p->vptr = lbl_80499054;
        p->s8 = a;
        p->sa = b;
    }
    *out = p;
    if (p) p->w4 += 1;
}

// 0x80411100: field 0x3c = (short) of the long read through virtual slot 0x28 of arg2 (or lbl_80551290 when null)
struct VGet8 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void* v8(); };   // slot 0x28 = v8
extern "C" void fn_80411100(HndD* self, void* o) {
    void* p = ((VGet8*)o)->v8();
    long v;
    if (p == 0) v = lbl_80551290;
    else v = *(long*)p;
    self->s3c = (short)v;
}
