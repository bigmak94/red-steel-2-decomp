// Magma widget packet D0655 (17 functions, 0x803C2B90-0x803C3F04). Speed mode (default magma profile).
struct MgmStr { unsigned long w0, w1; char* ptr; };          // 12-byte string; short data at +2 of w0
struct Bits48 { unsigned char b0 : 1, b1 : 1, b2 : 1, rest : 5; };
struct Bit51 { unsigned char b0 : 1, rest : 7; };
struct Bit3 { unsigned char b0 : 1, b1 : 1, b2 : 1, rest : 5; };
struct WidgetData {                                          // object at widget+0x08
    char pad0[0x10]; unsigned long w10; char pad14[0x10]; short s24, s26; char pad28[0x14];
    short s3C; short s3E; float f40; unsigned long w44;
    Bits48 b48; unsigned char b49;
};
struct Widget {                                              // Magma widget (class kit of lbl_8049A250)
    void* vptr; unsigned long w4; WidgetData* data; char pad0C[0x34];
    void* owner; unsigned long w44; Bits48 b48; unsigned char b49; char pad4A[2];
    void* vptr2; unsigned long w50;                              // byte 0x51 = Bit51 (see B51)
};
#define B51(w) (*(Bit51*)((char*)&(w)->w50 + 1))
struct Visit { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
               virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(void* a); };

extern "C" {
void fn_803E1308(MgmStr* s, const char* lit);
void fn_803C54F4(void* self, const char* name);
void fn_8039A7C4(MgmStr* s, long del);
void fn_803C5648(void* self, long del);
long fn_80400FC8(void* table, void* obj);
void fn_80400E64(void* table, void* obj);
void fn_803C5708(void* self);
}
extern void* lbl_805510C0;
extern char lbl_8049A408[], lbl_8049A250[], lbl_8049A340[];
extern unsigned char lbl_80551340, lbl_80551341, lbl_80551342;
extern char lbl_80541AE0[0x20];
struct Vtx3 { float f; unsigned long w; float g; Bit3 b; };   // 0x10 bytes: flags at +0xc
struct Blk16 { long w0, w4, w8, wC; };
struct OutRec { unsigned long w0; Bit3 b4; unsigned char p5[3]; unsigned long w8, wC; signed char c10, c11; short s12; float f14; };
struct Owner { char pad0[0x10]; unsigned long mgr; };
struct Callee { virtual void v0(); virtual void v1(void* a, void* b); };
extern "C" {
float fn_80404684(void* mgr, float f);
float fn_8040479C(void* mgr, short s, float f);
void fn_80404918(void* p);
void fn_80404890(void* p);
void fn_803C3020(Widget* self, void* out, void* z);
long fn_803C3F04(Widget* self, void* out, void* mgr, float f);
void fn_80404CF0(void* out, void* mgr, short a, short* p, short b, float f);
long fn_80405708(void* mgr, short s);
long fn_804058C8(long n);
void fn_803C3BD8(void* self, void* a, void* o, void* mgr, float f1, float f2, void* a7, void* a8, short a9);
void fn_803C35F8(void* self, void* a, void* o, void* mgr, float f1, float f2, void* a7, void* a8, short a9);
void fn_803C3968(void* self, void* a, void* o, void* mgr, float f1, float f2, void* a7, void* a8, short a9);
}
extern void (*lbl_8054DA1C)(void*);

extern "C" void* fn_803C2B90() { return lbl_805510C0; }

// NONMATCHING: 95% extra li/stb of the flag byte (the byte is built in one register in the original)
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
    self->w50 = (self->w50 & 0x00FFFFFF) | (z << 24);
    B51(self).b0 = z;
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

// NONMATCHING: 94% copy order matches; srawi/rlwimi top-byte insert compiles as clrlwi
extern "C" void fn_803C2D4C(Widget* d, Widget* s) {
    Widget* dst; Widget* src;
    dst = d; src = s;
    fn_803C5708(dst);
    dst->owner = src->owner;
    unsigned long sw = src->w50;
    dst->w50 = (dst->w50 & 0x00FFFFFF) | ((sw >> 24) << 24);
    B51(dst).b0 = B51(src).b0;
    dst->b48.b0 = src->b48.b0;
    dst->b48.b2 = src->b48.b2;
    dst->b48.b1 = src->b48.b1;
}

extern "C" void fn_803C2DF0(void* a, Visit* b) { b->v7(a); }
extern "C" void fn_803C2E0C() {}
extern "C" void fn_803C2E10(void* a, Visit* b) { b->v7(a); }

// NONMATCHING: 78% same instructions; register allocation (data/owner order) and stack frame differ
extern "C" void fn_803C2E2C(Widget* self, void* arg1, short arg2) {
    Vtx3 vb, va;
    Blk16 blk;
    void* mgr = *(void**)((char*)self->owner + 0x10);
    WidgetData* d = self->data;
    float f31 = fn_80404684(mgr, d->f40);
    float f30 = fn_8040479C(mgr, d->s3E, d->f40);
    unsigned long spC = d->w10;
    fn_80404918(&spC);
    unsigned long sp8 = (unsigned long)-1;
    sp8 = d->w44;
    long var_r3 = 0;
    if (*(signed char*)&d->b48 != 0 || (signed char)d->b49 != 0) var_r3 = 1;
    if (var_r3 != 0) fn_80404918(&sp8);
    va.f = f31; va.w = spC; va.g = f30;
    va.b.b0 = self->b48.b0; va.b.b1 = self->b48.b1; va.b.b2 = self->b48.b2;
    vb.f = f31; vb.w = sp8; vb.g = f30;
    vb.b.b0 = self->b48.b0; vb.b.b1 = self->b48.b1; vb.b.b2 = self->b48.b2;
    Callee* cb = (Callee*)self->w44;
    if (cb) cb->v1(&va, (var_r3 != 0) ? &vb : 0);
    blk.w8 = -1; blk.wC = -1;
    fn_80404890(&blk);
    fn_803C3020(self, &blk, 0);
    fn_803C3BD8(self, arg1, &blk, mgr, f31, f30, &va, &vb, arg2);
}


// NONMATCHING: 94% bit/byte store order for the flags differs
extern "C" void fn_803C3020(Widget* self, void* outp, void* z) {
    OutRec* out = (OutRec*)outp;
    WidgetData* v;
    if (z) v = (WidgetData*)z; else v = self->data;
    out->w0 = (unsigned long)self->owner;
    out->b4.b0 = self->b48.b0;
    out->b4.b1 = self->b48.b1;
    out->b4.b2 = self->b48.b2;
    out->w8 = v->w10;
    out->wC = v->w44;
    out->c10 = *(signed char*)&v->b48;
    out->c11 = (signed char)v->b49;
    out->s12 = v->s3E;
    out->f14 = v->f40;
}

// NONMATCHING: 93% float-to-int conversion reused in the call argument
extern "C" short fn_803C30AC(Widget* self, long n, void* z) {
    WidgetData* v = z ? (WidgetData*)z : self->data;
    long ti = (long)v->f40;
    short r31 = (short)(v->s3C - ti);
    long var = 0;
    if (self->owner && *(long*)((char*)self->owner + 0x10)) var = fn_80405708((void*)((Owner*)self->owner)->mgr, (short)ti);
    long c = fn_804058C8(n);
    return (short)(var * c + (c - 1) * r31);
}

extern "C" long fn_803C32A4(Widget* self) {
    Owner* o = (Owner*)self->owner;
    if (o == 0) return 0;
    return o->mgr != 0;
}

struct Out2 { unsigned long w0, w4; };
extern "C" {
void fn_8039A714(void* s);
void fn_804049E4(void* s, void* mgr, long a, long b, long c, long d, long e, short f);
short fn_80404B90(void* tab, short a, short b, long c);
long fn_80404BE8(void* s, short a, long b, long c, short d, short e, short f, long g);
void fn_804052F8(void* s, void* mgr, long a, short b, short* p1, short* p2, short* p3, long c, float f1, float f2);
}
extern char* lbl_8054EB28[];

// NONMATCHING: 60% branch layout of the flag test and the 0x38 bit
extern "C" short fn_803C3158(Widget* self, void* outp) {
    Out2* out = (Out2*)outp;
    WidgetData* d = self->data;
    void* mgr = (void*)((Owner*)self->owner)->mgr;
    long r31 = fn_80405708(mgr, (short)(long)d->f40);
    float f31 = fn_80404684(mgr, d->f40);
    fn_8040479C(mgr, d->s3E, d->f40);
    short r27 = (short)(d->s3C - (long)d->f40);
    if (((unsigned char*)self)[0x38] & 0x20) {
        short sp8 = 0;
        long r7;
        if ((out->w0 >> 31) == 0) r7 = (unsigned char)out->w0 & 0x7F;
        else r7 = out->w4;
        fn_80404CF0(out, mgr, (short)(d->s26 - d->s24), &sp8, (short)r7, f31);
        return (short)(r31 + r27);
    }
    return (short)(fn_803C3F04(self, out, mgr, f31) * (r31 + r27));
}

// NONMATCHING: 64% logic from m2c draft (no loops); parameter types and register order not verified
extern "C" void fn_803C3968(void* self0, void* a2, void* blkp, void* mgr, float f1, float f2, void* va, void* vb, short a6) {
    Widget* self = (Widget*)self0;
    Out2* out = (Out2*)a2;
    long a4 = (long)va, a5 = (long)vb;
    WidgetData* d = self->data;
    MgmStr s;
    fn_8039A714(&s);
    short sp20 = 0, sp1E = 0, sp1C = 0, sp1A = 0;
    long var0 = (out->w0 >> 31) == 0 ? ((unsigned char)out->w0 & 0x7F) : out->w4;
    short r3 = fn_80405708(mgr, (short)d->f40);
    short r9 = r3;
    short r28 = (short)((*(short*)((char*)lbl_8054EB28 + 0x9E) - r3) - a6);
    char sp18 = 0;
    (void)sp18;
    unsigned char t0 = *((unsigned char*)self + 0x38);
    if (fn_80404BE8(&s, r28, (t0 >> 6) & 1, (t0 >> 4) & 1, d->s24 + 0 * 0, 0, r9, 0) == 0) {
        *((unsigned char*)self + 0x38) = (unsigned char)(*((unsigned char*)self + 0x38) | 8);
        fn_8039A7C4(&s, 0);
        return;
    }
    *((unsigned char*)self + 0x38) = (unsigned char)(*((unsigned char*)self + 0x38) & ~8);
    ((void (*)(void*, void*, short, short*, short, float, float))fn_80404CF0)(&s, mgr, (short)(d->s26 - d->s24), &sp20, (short)var0, f1, f2);
    long var2 = (s.w0 >> 31) == 0 ? ((unsigned char)s.w0 & 0x7F) : s.w1;
    if (*(long*)((char*)self + 0x24) != 0) {
        fn_804052F8(&s, mgr, 0, (short)(d->s26 - d->s24), &sp1C, &sp1E, &sp1A, 0, f1, f2);
    }
    short r10 = fn_80404B90((void*)*(long*)((char*)self + 0x24), sp1C, (short)(d->s26 - d->s24), 0);
    fn_804049E4(&s, mgr, (long)a2, a4, a5, (long)*(unsigned long*)((char*)self + 0x50) >> 24, ((*(unsigned char*)((char*)self + 0x51)) >> 7) & 1, r10);
    fn_8039A7C4(&s, 0);
    (void)var2;
}

// NONMATCHING: 74% dispatch tail and callee signatures from m2c; stack layout and register order differ
extern "C" void fn_803C32CC(Widget* self, void* arg1) {
    Vtx3 vb, va;
    OutRec blk;
    void* mgr = *(void**)((char*)self->owner + 0x10);
    WidgetData* d = self->data;
    float f31 = fn_80404684(mgr, d->f40);
    float f30 = fn_8040479C(mgr, d->s3E, d->f40);
    unsigned long spC = d->w10;
    fn_80404918(&spC);
    unsigned long sp8 = (unsigned long)-1;
    sp8 = d->w44;
    long var_r3 = 0;
    if (*(signed char*)&d->b48 != 0 || (signed char)d->b49 != 0) var_r3 = 1;
    if (var_r3 != 0) fn_80404918(&sp8);
    va.f = f31; va.w = spC; va.g = f30;
    va.b.b0 = self->b48.b0; va.b.b1 = self->b48.b1; va.b.b2 = self->b48.b2;
    vb.f = f31; vb.w = sp8; vb.g = f30;
    vb.b.b0 = self->b48.b0; vb.b.b1 = self->b48.b1; vb.b.b2 = self->b48.b2;
    Callee* cb = (Callee*)self->w44;
    if (cb) cb->v1(&va, (var_r3 != 0) ? &vb : 0);
    blk.w8 = -1; blk.wC = -1;
    fn_80404890(&blk);
    blk.w0 = (unsigned long)self->owner;
    blk.b4.b0 = self->b48.b0; blk.b4.b1 = self->b48.b1; blk.b4.b2 = self->b48.b2;
    blk.w8 = d->w10; blk.wC = d->w44;
    blk.c10 = *(signed char*)&d->b48; blk.c11 = (signed char)d->b49;
    blk.s12 = d->s3E; blk.f14 = d->f40;
    short neg = (short)-*(short*)((char*)d + 0x34);
    unsigned char t38 = *((unsigned char*)self + 0x38);
    if (t38 & 0x10) { fn_803C3BD8(self, arg1, &blk, mgr, f31, f30, &va, &vb, neg); return; }
    if (t38 & 0x80) { fn_803C35F8(self, arg1, &blk, mgr, f31, f30, &va, &vb, neg); return; }
    if (t38 & 0x20) { fn_803C3968(self, arg1, &blk, mgr, f31, f30, &va, &vb, neg); return; }
    fn_803C3BD8(self, arg1, &blk, mgr, f31, f30, &va, &vb, neg);
}

