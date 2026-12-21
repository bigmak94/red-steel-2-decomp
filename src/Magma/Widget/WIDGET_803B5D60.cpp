// Magma widget TU 0x803B5D60-0x803B6870 (packet D0640, speed mode = default "magma" profile).
// Widget draw helper (fn_803B5D60, rotated quad through fn_803B5770), the colour-stack push/pop, rect helpers,
// the ref-counted factories (fn_803B61B4 ...), the field setters from a child object, deleting destructors.

#define VFN(obj, off) (((void**)*(void**)(obj))[(off) / 4])   // virtual slot at byte offset `off` of the vtable

union W18 {                                        // word at 0x18 of a widget (big-endian bit fields)
    unsigned long w;
    struct { unsigned char x0, x1; unsigned char f7 : 1; unsigned char r7 : 7; unsigned char x3; } g;
    struct { signed long top : 8; signed long hi : 4; signed long lo : 4; unsigned long rest : 16; } f;
    unsigned char by[4];
};

struct MgmW {                                      // widget object (only the used fields are named)
    void* vt0;                                     // 0x00
    char p04[4];                                   // 0x04
    void* d8;                                      // 0x08: data record (MgmD)
    char p0c[8];                                   // 0x0c
    void* vt14;                                    // 0x14
    W18 w18;                                       // 0x18 (by[2] = 0x1a flag byte)
    long id1c;                                     // 0x1c
    char p20[4];                                   // 0x20
    short rect[4];                                 // 0x24 (x, y, w, h)
    char p2c[0x14];                                // 0x2c
    unsigned char b40;                             // 0x40: 0x80 / 0x40 / 0x20 flags
};

struct MgmD {                                      // data record of a widget (offsets used here)
    char p0[0x18];
    float f18;                                     // 0x18: angle scale
    char p1c[8];                                   // 0x1c
    short rc[4];                                   // 0x24: rectangle / offsets
    char p2c[0x14];                                // 0x2c
    unsigned char b40;                             // 0x40
    char p41[3];
    long c44[4];                                   // 0x44: colour words
    long c54;                                      // 0x54: colour word
    signed char b58;                               // 0x58
    signed char b59;                               // 0x59
};

struct VObj { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void* v8(); };   // slot 0x28
// widget virtual slots (slot 0x54 = index 19, used as a tail call by fn_803B6030)
struct VW {
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); 
    virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11(); 
    virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15(); virtual void a16(); virtual void a17(); 
    virtual void a18(); 
    virtual void rectv(short* o);
};

struct FacArg { char p0[0x18]; long w18; long w1c; };   // argument of the ref-counted factories
struct RefObj { void* vt; long rc; long val; };         // ref-counted object: vptr, count, value

extern "C" {
void fn_803B5770(MgmW* self, MgmD* d, long id, long a, long b, short* rc, long* cols);
void fn_802A5A10(void* p);                         // operator delete
void fn_803C7BBC(void* self, long del);            // widget base destructor
void fn_804012E8(void* self, long del);            // base destructor (object of the static initialiser)
int fn_80400FC8(void* alloc, void* p);             // allocator: can free through the object
void fn_80400E64(void* alloc, void* p);            // allocator: free
void* fn_80400B98(void* alloc);                    // allocator: new
long fn_803B6080(void* self, unsigned char* col);  // colour stack push (defined below)
}

extern char lbl_80540C98[0x20];                    // address-only data
extern char lbl_80540B58[0x20];                    // address-only data
extern char lbl_80540B88[0x20];                    // allocator object (free path)
extern unsigned char lbl_80540388[0x20];                    // allocator object of a factory
extern unsigned char lbl_8053F2D8[0x20];                    // allocator object of a factory
extern unsigned char lbl_8053F2BC[0x20];                    // allocator object of a factory
extern unsigned char lbl_8053F428[0x20];                    // allocator object of a factory
extern char lbl_80497488[], lbl_8049C9E0[], lbl_80499020[], lbl_80497190[], lbl_8049715C[], lbl_80497400[];
extern void (*lbl_8054DA1C)(void*);                // Magma delete hook (called through a pointer)
extern void* (*lbl_8054DA18)(unsigned long, long); // Magma new hook
extern char* lbl_8054EB28;                         // colour stack state record
extern float lbl_80551040[2];                      // 0.0f, epsilon; [2] (next word) = pi/180
extern long lbl_80551280, lbl_80551254, lbl_8055126C;   // default words
extern unsigned char lbl_8055128C;                 // default byte
extern "C" double sin(double);
extern "C" double cos(double);

// 0x803B5D60: draws the widget's rectangle, rotated by the angle of its data record (sin/cos), through fn_803B5770
// NONMATCHING: 98% float register numbering only; logic verified
extern "C" void fn_803B5D60(MgmW* self) {
    MgmD* d = (MgmD*)self->d8;
    long raw = *(long*)(lbl_8054EB28 + 0x6c + (*(unsigned char*)(lbl_8054EB28 + 0x68)) * 4);
    long id = (raw != 0) ? raw : self->id1c;
    if (id == 0) return;
    long cols[4];
    cols[0] = -1; cols[1] = -1; cols[2] = -1; cols[3] = -1;
    if (d->b58 != 0 || d->b59 != 0) {
        for (long i = 0; i < 4; i++) {
            long t = d->c54;
            cols[i] = fn_803B6080(self, (unsigned char*)&t);
        }
        short rc[4];
        rc[0] = d->rc[0]; rc[1] = d->rc[1]; rc[2] = d->rc[2]; rc[3] = d->rc[3];
        float f30 = lbl_80551040[2] * d->f18;
        // (x, y) = the offset (b58, b59) rotated by the angle; the products are rounded to float before
        // the sum (no fused multiply-add in the original)
        float f31 = (float)sin((double)f30);
        float c1 = (float)cos((double)f30);
        signed char by = d->b59;
        signed char bx = d->b58;
        c1 *= bx;
        f31 *= by;
        float f29 = c1 - f31;
        float c2 = (float)cos((double)f30);
        float f1 = (float)sin((double)f30);
        f1 *= bx;
        c2 *= by;
        f1 += c2;
        rc[0] = (short)(rc[0] + (long)f29);
        rc[1] = (short)(rc[1] + (long)f29);
        rc[2] = (short)(rc[2] + (long)f1);
        rc[3] = (short)(rc[3] + (long)f1);
        fn_803B5770(self, d, id, 0x16, 0, rc, cols);
    }
    for (long i = 0; i < 4; i++) {
        long t = d->c44[i];
        cols[i] = fn_803B6080(self, (unsigned char*)&t);
    }
    fn_803B5770(
        self, d, id, (long)self->w18.w >> 24, (self->w18.by[2] >> 7) & 1, d->rc, cols);
}

// 0x803B6030: rectangle size of the widget's data record, or a virtual tail call (slot 0x54) when flag 0x20 is set
extern "C" void fn_803B6030(MgmW* self, short* out) {
    MgmD* d = (MgmD*)self->d8;
    if (((d->b40 >> 5) & 1) != 0) return ((VW*)self)->rectv(out);
    out[1] = (short)(d->rc[1] - d->rc[0]);
    out[3] = (short)(d->rc[3] - d->rc[2]);
}

// colour stack of the render state: count byte at +0xa4, entries (4 bytes: RGBA) from +0xa8
struct ColStk { char p0[0xa4]; unsigned char n; char p1[3]; unsigned long e[64]; };

// 0x803B6080: pushes a copy of the top colour, modulated by the 4 bytes of col (c*k/255); returns the pushed entry
// NONMATCHING: 94.0% register allocation of the stack copy (n lands in r7, the original in r3; src address computed after the load)
extern "C" long fn_803B6080(void* self, unsigned char* col) {
    ColStk* g = (ColStk*)lbl_8054EB28;
    g->n++;
    unsigned char n = g->n;
    unsigned long* src = &g->e[n - 1];
    unsigned long* dst = &g->e[n];
    *dst = *src;
    ColStk* h = (ColStk*)lbl_8054EB28;
    unsigned char* b = (unsigned char*)&h->e[h->n];
    b[3] = (unsigned char)(((unsigned long)b[3] * col[3]) / 255);
    b[2] = (unsigned char)(((unsigned long)b[2] * col[2]) / 255);
    b[1] = (unsigned char)(((unsigned long)b[1] * col[1]) / 255);
    b[0] = (unsigned char)(((unsigned long)b[0] * col[0]) / 255);
    ColStk* k = (ColStk*)lbl_8054EB28;
    n = k->n;
    long r = (long)k->e[n];
    k->n = n - 1;
    return r;
}

// 0x803B6158: deleting destructor without a base call
extern "C" void* fn_803B6158(void* self, short del) {
    if (self && del > 0) fn_802A5A10(self);
    return self;
}

// 0x803B619C / 0x803B61A8: address of static data
extern "C" void* fn_803B619C() { return lbl_80540C98; }
extern "C" void* fn_803B61A8() { return lbl_80540C98; }

// 0x803B61B4: factory of a ref-counted object (vptr chain 80497488 -> 8049C9E0 -> 80499020, value = arg->1c)
extern "C" void fn_803B61B4(void** out, FacArg* arg) {
    RefObj* p;
    if (lbl_80540388[8] != 0) p = (RefObj*)fn_80400B98(lbl_80540388);
    else p = (RefObj*)lbl_8054DA18(12, 0);
    if (p != 0) {
        p->vt = lbl_80497488;
        p->rc = 0;
        p->vt = lbl_8049C9E0;
        p->vt = lbl_80499020;
        p->val = arg->w1c;
    }
    *out = p;
    if (p != 0) p->rc = p->rc + 1;
}

// 0x803B626C: factory (vptr chain 80497488 -> 8049C9E0 -> 80497190, value = arg->18 >> 24)
extern "C" void fn_803B626C(void** out, FacArg* arg) {
    RefObj* p;
    if (lbl_8053F2D8[8] != 0) p = (RefObj*)fn_80400B98(lbl_8053F2D8);
    else p = (RefObj*)lbl_8054DA18(12, 0);
    if (p != 0) {
        long v = arg->w18 >> 24;
        p->vt = lbl_80497488;
        p->rc = 0;
        p->vt = lbl_8049C9E0;
        p->vt = lbl_80497190;
        p->val = v;
    }
    *out = p;
    if (p != 0) p->rc = p->rc + 1;
}

// 0x803B6328: factory (vptr chain 80497488 -> 8049C9E0 -> 8049715C, value = bits 12..16 of arg->18)
extern "C" void fn_803B6328(void** out, FacArg* arg) {
    RefObj* p;
    if (lbl_8053F2BC[8] != 0) p = (RefObj*)fn_80400B98(lbl_8053F2BC);
    else p = (RefObj*)lbl_8054DA18(12, 0);
    if (p != 0) {
        long v = (long)(((unsigned long)arg->w18 << 8) & 0xF8000000) >> 28;
        p->vt = lbl_80497488;
        p->rc = 0;
        p->vt = lbl_8049C9E0;
        p->vt = lbl_8049715C;
        p->val = v;
    }
    *out = p;
    if (p != 0) p->rc = p->rc + 1;
}

// 0x803B63E8: factory, same shape as fn_803B6328 (allocator lbl_8053F2BC)
extern "C" void fn_803B63E8(void** out, FacArg* arg) {
    RefObj* p;
    if (lbl_8053F2BC[8] != 0) p = (RefObj*)fn_80400B98(lbl_8053F2BC);
    else p = (RefObj*)lbl_8054DA18(12, 0);
    if (p != 0) {
        long v = (long)(((unsigned long)arg->w18 << 12) & 0xF8000000) >> 28;
        p->vt = lbl_80497488;
        p->rc = 0;
        p->vt = lbl_8049C9E0;
        p->vt = lbl_8049715C;
        p->val = v;
    }
    *out = p;
    if (p != 0) p->rc = p->rc + 1;
}

// 0x803B64A8: factory (vptr chain 80497488 -> 8049C9E0 -> 80497400, byte value = bit 7 of arg byte 0x1a)
extern "C" void fn_803B64A8(void** out, FacArg* arg) {
    RefObj* p;
    if (lbl_8053F428[8] != 0) p = (RefObj*)fn_80400B98(lbl_8053F428);
    else p = (RefObj*)lbl_8054DA18(12, 0);
    if (p != 0) {
        unsigned char v = (unsigned char)((((unsigned char*)arg)[0x1a] >> 7) & 1);
        p->vt = lbl_80497488;
        p->rc = 0;
        p->vt = lbl_8049C9E0;
        p->vt = lbl_80497400;
        ((unsigned char*)p)[8] = v;
    }
    *out = p;
    if (p != 0) p->rc = p->rc + 1;
}

// 0x803B6564: widget id = id of the object's virtual 0x28 result (or lbl_80551280 when it returns 0)
extern "C" void fn_803B6564(MgmW* self, void* arg) {
    long* r = (long*)((VObj*)arg)->v8();
    self->id1c = (r == 0) ? lbl_80551280 : *r;
}

// 0x803B65B8: top byte of the widget's word 0x18 = the same child value (default lbl_80551254)
extern "C" void fn_803B65B8(MgmW* self, void* arg) {
    long* r = (long*)((VObj*)arg)->v8();
    long v = (r == 0) ? lbl_80551254 : *r;
    self->w18.f.top = v;
}

// 0x803B6614: bits 8..11 of word 0x18 (default lbl_8055126C)
extern "C" void fn_803B6614(MgmW* self, void* arg) {
    long* r = (long*)((VObj*)arg)->v8();
    long v = (r == 0) ? lbl_8055126C : *r;
    self->w18.f.hi = v;
}

// 0x803B6670: bits 12..15 of word 0x18 (default lbl_8055126C)
extern "C" void fn_803B6670(MgmW* self, void* arg) {
    long* r = (long*)((VObj*)arg)->v8();
    long v = (r == 0) ? lbl_8055126C : *r;
    self->w18.f.lo = v;
}

// 0x803B66CC: bit 7 of byte 0x1a (default lbl_8055128C, a byte)
extern "C" void fn_803B66CC(MgmW* self, void* arg) {
    unsigned char* r = (unsigned char*)((VObj*)arg)->v8();
    unsigned char v = (r == 0) ? lbl_8055128C : *r;
    self->w18.g.f7 = v;
}

// 0x803B6728: widget deleting destructor (base call, then the allocator's free or the delete hook)
extern "C" void* fn_803B6728(void* self, short del) {
    if (self) {
        fn_803C7BBC(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_80540B88, self) != 0) fn_80400E64(lbl_80540B88, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803B67BC: destructor of a static-initialised object (base call, then operator delete)
extern "C" void* fn_803B67BC(void* self, short del) {
    if (self) {
        if (self) {
            if (self) {
                if (self) fn_804012E8(self, 0);
            }
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803B6824: rectangle helper: keeps the sizes of the rectangle (x1-x0, y1-y0) and moves it to (a, b)
extern "C" short* fn_803B6824(short* out, short a, short b) {
    short w = (short)(out[1] - out[0]);
    short h = (short)(out[3] - out[2]);
    out[0] = a;
    out[2] = b;
    out[1] = (short)(out[0] + w);
    out[3] = (short)(out[2] + h);
    return out;
}

// 0x803B6870: address of static data
extern "C" void* fn_803B6870() { return lbl_80540B58; }
