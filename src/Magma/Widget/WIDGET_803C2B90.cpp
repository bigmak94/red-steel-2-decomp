// Magma widget packet D0655 (17 functions, 0x803C2B90-0x803C3F04). Speed mode (default magma profile).
struct MgmStr { unsigned long w0, w1; char* ptr; };          // 12-byte string; short data at +2 of w0
struct Bits48 { unsigned char b0 : 1, b1 : 1, b2 : 1, rest : 5; };
struct F50 { long a : 8; unsigned char b : 1; unsigned char rest : 7; unsigned char pad[2]; };
struct Bit3 { unsigned char b0 : 1, b1 : 1, b2 : 1, rest : 5; };
struct WidgetData {                                          // object at widget+0x08
    char pad0[0x10]; unsigned long w10; char pad14[0x10]; short s24, s26; short s28, s2A; char pad2C[0x8]; short s34; char pad36[0x6];
    short s3C; short s3E; float f40; unsigned long w44;
    unsigned char c48, c49;
};
struct Flags38 { unsigned char fa : 1, fb : 1, fc : 1, fd : 1, fe : 1, rest : 3; };
struct Widget {                                              // Magma widget (class kit of lbl_8049A250)
    void* vptr; unsigned long w4; WidgetData* data; char pad0C[0x18]; long mode24; char pad28[0x10]; Flags38 f38; char pad39[7];
    void* owner; unsigned long w44; Bits48 b48; unsigned char b49; char pad4A[2];
    void* vptr2; F50 f50;                                        // word at 0x50: signed byte A, bit B in byte 0x51
};
struct Visit { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
               virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(void* a); };

extern "C" {
void fn_803E1308(MgmStr* s, const char* lit);
void fn_803C54F4(void* self, const char* name);
void fn_8039A7C4(MgmStr* s, long del);
void fn_803C5648(void* self, long del);
long fn_80400FC8(void* table, void* obj);
void fn_80400E64(void* table, void* obj);
void fn_803C5708(void* self, void* src);
}
extern void* lbl_805510C0;
extern char lbl_8049A408[], lbl_8049A250[], lbl_8049A340[];
extern const unsigned char lbl_80551340, lbl_80551341, lbl_80551342;
extern char lbl_80541AE0[0x20];
struct Bit3v { unsigned char fa : 1, fb : 1, fc : 1, rest : 5; };
struct Vtx3 { float f; unsigned long w; float g; Bit3v b; };   // 0x10 bytes: flags at +0xc
struct Blk16 { long w0, w4, w8, wC; };
struct OutRec { unsigned long w0; Bit3 b4; unsigned char p5[3]; unsigned long w8, wC; signed char c10, c11; short s12; float f14, f18, f1c; unsigned long w20; float f24, f28; };
struct Owner { char pad0[0x10]; unsigned long mgr; };
#define MGR_OF(w) ((void*)((Owner*)(w)->owner)->mgr)
struct Callee { virtual void v0(); virtual void v1(void* a, void* b); };
extern "C" {
// defined as (font, size): the matching build keeps the float first (same registers on PowerPC)
#ifdef RS2_NATIVE
float fn_80404684(void* mgr, float f);
float fn_8040479C(void* mgr, float f, short s);
#define FONT_SCALE(mgr, f) fn_80404684(mgr, f)
#define FONT_SPACE(mgr, f, s) fn_8040479C(mgr, f, s)
#else
float fn_80404684(float f, void* mgr);
float fn_8040479C(float f, void* mgr, short s);
#define FONT_SCALE(mgr, f) fn_80404684(f, mgr)
#define FONT_SPACE(mgr, f, s) fn_8040479C(f, mgr, s)
#endif
void fn_80404918(void* p);
void fn_80404890(void* p);
void fn_803C3020(Widget* self, OutRec* out, WidgetData* z);
long fn_803C3F04(Widget* self, MgmStr* out, void* mgr, float f, float f2);
void fn_80404CF0(MgmStr* out, void* mgr, float f1, float f2, short a, short* p, short b);
long fn_80405708(void* mgr, short s);
long fn_804058C8(long n);
void fn_803C3BD8(Widget* self, MgmStr* a, void* o, void* mgr, float f1, float f2, void* a7, void* a8, short a9);
void fn_803C35F8(Widget* self, MgmStr* a, void* o, void* mgr, float f1, float f2, void* a7, void* a8, short a9);
void fn_803C3968(Widget* self, MgmStr* a, void* o, void* mgr, float f1, float f2, void* a7, void* a8, short a9);
}
extern void (*lbl_8054DA1C)(void*);

extern "C" void* fn_803C2B90() { return lbl_805510C0; }

extern "C" Widget* fn_803C2B98(Widget* self) {
    MgmStr tmp;
    fn_803E1308(&tmp, lbl_8049A408);
    fn_803C54F4(self, (tmp.w0 >> 31) == 0 ? (char*)&tmp + 2 : tmp.ptr);
    fn_8039A7C4(&tmp, 0);
    unsigned long z = 0;
    self->vptr = lbl_8049A250;
    self->owner = (void*)z;
    self->w44 = z;
    self->b48.b0 = lbl_80551340;
    self->b48.b1 = lbl_80551341;
    self->b48.b2 = lbl_80551342;
    self->vptr2 = lbl_8049A340;
    self->f50.a = z;
    self->f50.b = z;
    return self;
}

extern "C" Widget* fn_803C2C68(Widget* self, short del) {
    if (self && del > 0 && self) lbl_8054DA1C(self);
    return self;
}

extern "C" Widget* fn_803C2CB8(Widget* self, short del) {
    if (self) {
        fn_803C5648(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_80541AE0, self)) fn_80400E64(lbl_80541AE0, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

extern "C" void fn_803C2D4C(Widget* d, Widget* s) {
    Widget* dst; Widget* src;
    dst = d; src = s;
    fn_803C5708(dst, src);
    dst->owner = src->owner;
    dst->f50.a = src->f50.a;
    dst->f50.b = src->f50.b;
    dst->b48.b0 = src->b48.b0;
    dst->b48.b2 = src->b48.b2;
    dst->b48.b1 = src->b48.b1;
}

extern "C" void fn_803C2DF0(void* a, Visit* b) { b->v7(a); }
extern "C" void fn_803C2E0C() {}
extern "C" void fn_803C2E10(void* a, Visit* b) { b->v7(a); }

inline long HasAlt(WidgetData* d) {
    long r = 0;
    if ((signed char)d->c48 != 0 || (signed char)d->c49 != 0) r = 1;
    return r;
}
struct Color { unsigned long v; };
inline void VtxSet(Vtx3* v, float f, Color w, float g, unsigned long a, unsigned long b, unsigned long c) {
    v->f = f; v->w = w.v; v->g = g;
    v->b.fa = a; v->b.fb = b; v->b.fc = c;
}

extern "C" void fn_803C2E2C(Widget* self, MgmStr* arg1, short arg2) {
    OutRec blk;
    Vtx3 va, vb;
    Color spC, sp8;
    void* mgr = *(void**)((char*)self->owner + 0x10);
    WidgetData* d = self->data;
    float f31 = FONT_SCALE(mgr, d->f40);
    float f30 = FONT_SPACE(mgr, d->f40, d->s3E);
    spC.v = d->w10;
    fn_80404918(&spC);
    sp8.v = (unsigned long)-1;
    sp8.v = d->w44;
    if (HasAlt(d) != 0) fn_80404918(&sp8);
    VtxSet(&va, f31, spC, f30, self->b48.b0, self->b48.b2, self->b48.b1);
    VtxSet(&vb, f31, sp8, f30, self->b48.b0, self->b48.b2, self->b48.b1);
    Callee* cb = (Callee*)self->w44;
    if (cb) { Vtx3* pa = &va; cb->v1(pa, HasAlt(d) ? &vb : 0); }
    blk.w8 = -1; blk.wC = -1;
    fn_80404890(&blk);
    fn_803C3020(self, &blk, 0);
    fn_803C3BD8(self, arg1, &blk, mgr, f31, f30, &va, &vb, arg2);
}


extern "C" void fn_803C3020(Widget* self, OutRec* out, WidgetData* z) {
    WidgetData* v = z;
    if (!v) v = self->data;
    out->w0 = (unsigned long)self->owner;
    out->b4.b0 = self->b48.b0;
    out->b4.b1 = self->b48.b1;
    out->b4.b2 = self->b48.b2;
    out->w8 = v->w10;
    out->wC = v->w44;
    out->c10 = (signed char)v->c48;
    out->c11 = (signed char)v->c49;
    out->s12 = v->s3E;
    out->f14 = v->f40;
}

extern "C" short fn_803C30AC(Widget* self, long n, void* z) {
    WidgetData* v = (WidgetData*)z;
    if (!v) v = self->data;
    long ti = (long)v->f40;
    short r31 = (short)(v->s3C - ti);
    long var = 0;
    if (self->owner && *(long*)((char*)self->owner + 0x10)) var = fn_80405708((void*)((Owner*)self->owner)->mgr, v->f40);
    long c = fn_804058C8(n);
    return (short)(var * c + (c - 1) * r31);
}


struct Out2 { unsigned long w0, w4; };
extern "C" {
void fn_8039A714(void* s, const void* src);
void fn_804049E4(void* a, void* mgr, void* o, void* va, void* vb, long wx, long bit, short r10, short x9, long sp1a, long i, short sum);
short fn_80404B90(void* tab, short a, short b, long c);
long fn_80404BE8(void* s, short a, long b, long c, short d, short e, short f, long g, unsigned char* flag);
void fn_804052F8(void* s, void* mgr, float f1, float f2, long a, short b, short* p1, short* p2, short* p3, long c, long c9, short c10);
short fn_804056B0(void* a, short i);
void fn_80404F70(void* s, void* q, void* mgr, float f1, float f2, short a, long b, short c, short* p, short d);
struct Q24 { short a, b; unsigned char c; short d; unsigned char e; };
}
extern char* lbl_8054EB28;

inline float F40(WidgetData* d) { return d->f40; }
inline long WLineH(Widget* w, float f) { return fn_80405708(MGR_OF(w), f); }
inline long MgmLen(MgmStr* s) {
    long r;
    if ((s->w0 >> 31) == 0) r = ((unsigned char*)s)[0] & 0x7F;
    else r = s->w1;
    return r;
}

// NONMATCHING: 95% logic + registers exact; the fc flag test (extrwi r3/cmpwi) sits after sp8=0 and the length diamond (a diamond written inside the branch is sunk into the call args, so sp8/len are computed before the test); logic verified
extern "C" short fn_803C3158(Widget* self, MgmStr* out) {
    WidgetData* d = self->data;
    long r31 = WLineH(self, d->f40);
    float f31 = FONT_SCALE(MGR_OF(self), d->f40);
    float f30 = FONT_SPACE(MGR_OF(self), d->f40, d->s3E);
    short r27 = (short)(d->s3C - (long)d->f40);
    long fc = self->f38.fc;
    short sp8 = 0;
    long len = MgmLen(out);
    if (fc) {
        fn_80404CF0(out, MGR_OF(self), f31, f30, (short)(d->s26 - d->s24), &sp8, len);
        return (short)(r31 + r27);
    }
    long t = fn_803C3F04(self, out, MGR_OF(self), f31, f30);
    return (short)(t * (r31 + r27));
}
extern "C" long fn_803C32A4(Widget* self) {
    Owner* o = (Owner*)self->owner;
    if (o == 0) return 0;
    return o->mgr != 0;
}

extern "C" void fn_803C32CC(Widget* self, MgmStr* arg1) {
    OutRec blk;
    Vtx3 va, vb;
    Color spC, sp8;
    void* mgr = *(void**)((char*)self->owner + 0x10);
    WidgetData* d = self->data;
    float f31 = FONT_SCALE(mgr, d->f40);
    float f30 = FONT_SPACE(mgr, d->f40, d->s3E);
    spC.v = d->w10;
    fn_80404918(&spC);
    sp8.v = (unsigned long)-1;
    sp8.v = d->w44;
    if (HasAlt(d) != 0) fn_80404918(&sp8);
    VtxSet(&va, f31, spC, f30, self->b48.b0, self->b48.b2, self->b48.b1);
    VtxSet(&vb, f31, sp8, f30, self->b48.b0, self->b48.b2, self->b48.b1);
    Callee* cb = (Callee*)self->w44;
    if (cb) { Vtx3* pa = &va; cb->v1(pa, HasAlt(d) ? &vb : 0); }
    blk.w8 = -1; blk.wC = -1;
    fn_80404890(&blk);
    fn_803C3020(self, &blk, 0);
    if (self->f38.fd) { fn_803C3BD8(self, arg1, &blk, mgr, f31, f30, &va, &vb, -d->s34); return; }
    if (self->f38.fa) { fn_803C35F8(self, arg1, &blk, mgr, f31, f30, &va, &vb, -d->s34); return; }
    if (self->f38.fc) { fn_803C3968(self, arg1, &blk, mgr, f31, f30, &va, &vb, -d->s34); return; }
    fn_803C3BD8(self, arg1, &blk, mgr, f31, f30, &va, &vb, -d->s34);
}


// NONMATCHING: 99.6% logic verified block by block; only the allocation order of &sp18 / (mode != 0) / the loop short differs (r25..r26 swapped)
extern "C" void fn_803C35F8(Widget* self, MgmStr* a, void* o0, void* mgr, float f1, float f2, void* va, void* vb, short a9) {
    WidgetData* d = self->data;
    MgmStr s;
    Q24 q;
    fn_8039A714(&s, a);
    q.a = -1; q.b = -1; q.c = 0; q.d = 0; q.e = 0;
    short len = (short)MgmLen(a);
    short sp20 = 0;
    short pos = 0;
    long h = fn_80405708(mgr, F40(d));
    short r26a = (short)(d->s3C - (long)d->f40);
    long y = (short)(*(short*)((char*)lbl_8054EB28 + 0x9E) - h - a9);
    short sp1E = 0, sp1C, sp1A;
    long mode = self->mode24;
    long r18 = (mode == 3);
    long r17 = (mode != 0);
    unsigned char sp18 = 1;
    long ok = fn_80404BE8(&s, y, self->f38.fb, self->f38.fd, d->s28, d->s2A, h, 0, &sp18);
    if (sp18 != 0) {
        short r26 = (short)((short)h + r26a);
        while (sp18 != 0) {
            sp1C = 0; sp1A = 0;
            fn_80404F70(&s, &q, mgr, f1, f2, (short)(d->s26 - d->s24), 1, sp20, &sp20, len);
            len = (short)MgmLen(&s);
            if (r17 != 0) {
                fn_804052F8(&s, mgr, f1, f2, r18, (short)(d->s26 - d->s24), &sp1C, &sp1E, &sp1A, pos, pos, len);
            } else {
                sp1E = fn_804056B0(&s, pos);
            }
            if (ok) {
                short r10 = fn_80404B90((void*)self->mode24, sp1C, (short)(d->s26 - d->s24), 0);
                fn_804049E4(&s, mgr, o0, va, vb, self->f50.a, self->f50.b, r10,
                            y, sp1A, pos, (short)(pos + sp1E));
            }
            pos = (short)(pos + sp1E + 1);
            y = y - r26;
            ok = fn_80404BE8(&s, y, self->f38.fb, self->f38.fd, d->s28, d->s2A, h, pos, &sp18);
        }
    }
    self->f38.fe = ((short)y < (*(short*)((char*)lbl_8054EB28 + 0x9E) - (short)(d->s2A - d->s28)));
    fn_8039A7C4(&s, 0);
}


// NONMATCHING: 99.0% logic verified block by block; only register numbers differ (y/a9, zero, d, a/len get a different colouring order)
extern "C" void fn_803C3968(Widget* self, MgmStr* a, void* o0, void* mgr, float f1, float f2, void* va, void* vb, short a9) {
    WidgetData* d = self->data;
    MgmStr s;
    fn_8039A714(&s, a);
    short sp20 = 0;
    short len = (short)MgmLen(a);
    short sp1E = 0, sp1C = 0, sp1A = 0;
    long h = fn_80405708(mgr, F40(d));
    long y = (short)(*(short*)((char*)lbl_8054EB28 + 0x9E) - h - a9);
    unsigned char sp18 = 0;
    long ok = fn_80404BE8(&s, y, self->f38.fb, self->f38.fd, d->s28, d->s2A, h, 0, &sp18);
    if (ok == 0) {
        self->f38.fe = 1;
        fn_8039A7C4(&s, 0);
        return;
    }
    self->f38.fe = 0;
    fn_80404CF0(&s, mgr, f1, f2, (short)(d->s26 - d->s24), &sp20, len);
    short len2 = (short)MgmLen(&s);
    if (self->mode24 != 0) {
        fn_804052F8(&s, mgr, f1, f2, 0, (short)(d->s26 - d->s24), &sp1C, &sp1E, &sp1A, 0, 0, len2);
    }
    short r10 = fn_80404B90((void*)self->mode24, sp1C, (short)(d->s26 - d->s24), 0);
    fn_804049E4(&s, mgr, o0, va, vb, self->f50.a, self->f50.b, r10, y, sp1A, 0, (short)(0 + len2));
    fn_8039A7C4(&s, 0);
}


// NONMATCHING: 96.8% logic verified block by block; register numbers differ (the parameter group lands in r15-r20 instead of r25-r30) and the li of the hoisted zero follows the sum extsh
extern "C" void fn_803C3BD8(Widget* self, MgmStr* a, void* o0, void* mgr, float f1, float f2, void* va, void* vb, short a9) {
    WidgetData* d = self->data;
    short len = (short)MgmLen(a);
    short pos = 0;
    short sp1E = 0, sp1C, sp1A;
    long mode = self->mode24;
    long m3 = (mode == 3);
    unsigned char sp18 = 1;
    long flag = 1;
    long c = 1;
    if (mode != 2 && mode != 1) c = 0;
    if (!c) {
        long r4 = 0;
        if (mode == 3 && !self->f38.fd) r4 = 1;
        if (!r4) flag = 0;
    }
    long h = fn_80405708(mgr, F40(d));
    short r23 = (short)(d->s3C - (long)d->f40);
    long y = (short)(*(short*)((char*)lbl_8054EB28 + 0x9E) - h - a9);
    long ok = fn_80404BE8(a, y, self->f38.fb, self->f38.fd, d->s28, d->s2A, h, 0, &sp18);
    short sum = (short)((short)h + r23);
    while (sp18 != 0) {
        sp1C = 0; sp1A = 0;
        if (flag && ok) {
            fn_804052F8(a, mgr, f1, f2, m3, (short)(d->s26 - d->s24), &sp1C, &sp1E, &sp1A, pos, pos, len);
        } else {
            sp1E = fn_804056B0(a, pos);
        }
        if (ok) {
            short r10 = fn_80404B90((void*)self->mode24, sp1C, (short)(d->s26 - d->s24), 0);
            fn_804049E4(a, mgr, o0, va, vb, self->f50.a, self->f50.b, r10,
                        y, sp1A, pos, (short)(pos + sp1E));
        }
        pos = (short)(pos + sp1E + 1);
        y = y - sum;
        ok = fn_80404BE8(a, y, self->f38.fb, self->f38.fd, d->s28, d->s2A, h, pos, &sp18);
    }
    self->f38.fe = ((short)y < (*(short*)((char*)lbl_8054EB28 + 0x9E) - ((short)(d->s2A - d->s28) - (short)h)));
}

