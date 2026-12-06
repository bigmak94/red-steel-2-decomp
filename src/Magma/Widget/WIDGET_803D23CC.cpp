// Magma widget group, packet D0680 (0x803D23CC-0x803D3704), speed mode (default "magma" profile, no include).
// Part of a larger TU: the file starts at the first packet function; later functions are in other packets.
//
// Shared shapes in this packet:
//  - vector {data, size, cap} at widget +0x244 (push/pop through fn_803A0C0C), header pointer at +0x50
//  - 8 entries of 0x3C bytes at widget +0x5C (kind byte at +0, object pointer at +4); manager lbl_8054EB10,
//    its vslot 0x2C gives the object that fn_803E812C is asked about for each entry index
//  - child walk: the header at +0x50 is scanned from the last child to the first; each child's vslot 0x0C is asked
//    with lbl_805512C0; a non-zero owner gets the member pointer (12-byte global copy) called with (self, a)
//  - widget flag byte +0x250: bit 0x80 = "updating" (set/cleared around the walks)

struct PV { void** data; unsigned long size; unsigned long cap; };   // vector header
struct Src { long w0; short x; short y; unsigned char b8; long wc; }; // 0x0C-byte source record (x,y at +4/+6)
struct P12 { long a; long b; long c; };                              // 12-byte member pointer copy
struct Rec { long a; long b; short c; short d; unsigned char e; long f; long g; long h[7]; };  // 0x34-byte local
struct Loc68 { char pad[0xc]; long tag; unsigned char b10; unsigned char b11; unsigned char b12; };
struct Flags7 { unsigned char f0 : 1; unsigned char f1 : 1; unsigned char f2 : 1; unsigned char f3 : 1;
                unsigned char f4 : 1; unsigned char f5 : 1; unsigned char f6 : 1; unsigned char f7 : 1; };  // MSB first

// virtual-call views: a call through slot k of an object is ((Vn*)obj)->sK(args) (args = arity n); every index is
// declared in order so that sK sits at vtable offset 8 + 4*K (CodeWarrior class vtables)
struct V0 { virtual long s0(); virtual long s1(); virtual long s2(); virtual long s3(); virtual long s4(); virtual long s5(); virtual long s6(); virtual long s7(); virtual long s8(); virtual long s9(); virtual long s10(); virtual long s11(); virtual long s12(); virtual long s13(); virtual long s14(); virtual long s15(); virtual long s16(); virtual long s17(); virtual long s18(); virtual long s19(); virtual long s20(); virtual long s21(); virtual long s22(); virtual long s23(); virtual long s24(); virtual long s25(); virtual long s26(); virtual long s27(); virtual long s28(); virtual long s29(); virtual long s30(); virtual long s31(); virtual long s32(); virtual long s33(); virtual long s34(); virtual long s35(); virtual long s36(); virtual long s37(); virtual long s38(); virtual long s39(); virtual long s40(); };
struct V1 { virtual long s0(void*); virtual long s1(void*); virtual long s2(void*); virtual long s3(void*); virtual long s4(void*); virtual long s5(void*); virtual long s6(void*); virtual long s7(void*); virtual long s8(void*); virtual long s9(void*); virtual long s10(void*); virtual long s11(void*); virtual long s12(void*); virtual long s13(void*); virtual long s14(void*); virtual long s15(void*); virtual long s16(void*); virtual long s17(void*); virtual long s18(void*); virtual long s19(void*); virtual long s20(void*); virtual long s21(void*); virtual long s22(void*); virtual long s23(void*); virtual long s24(void*); virtual long s25(void*); virtual long s26(void*); virtual long s27(void*); virtual long s28(void*); virtual long s29(void*); virtual long s30(void*); virtual long s31(void*); virtual long s32(void*); virtual long s33(void*); virtual long s34(void*); virtual long s35(void*); virtual long s36(void*); virtual long s37(void*); virtual long s38(void*); virtual long s39(void*); virtual long s40(void*); };
struct V2 { virtual long s0(void*, void*); virtual long s1(void*, void*); virtual long s2(void*, void*); virtual long s3(void*, void*); virtual long s4(void*, void*); virtual long s5(void*, void*); virtual long s6(void*, void*); virtual long s7(void*, void*); virtual long s8(void*, void*); virtual long s9(void*, void*); virtual long s10(void*, void*); virtual long s11(void*, void*); virtual long s12(void*, void*); virtual long s13(void*, void*); virtual long s14(void*, void*); virtual long s15(void*, void*); virtual long s16(void*, void*); virtual long s17(void*, void*); virtual long s18(void*, void*); virtual long s19(void*, void*); virtual long s20(void*, void*); virtual long s21(void*, void*); virtual long s22(void*, void*); virtual long s23(void*, void*); virtual long s24(void*, void*); virtual long s25(void*, void*); virtual long s26(void*, void*); virtual long s27(void*, void*); virtual long s28(void*, void*); virtual long s29(void*, void*); virtual long s30(void*, void*); virtual long s31(void*, void*); virtual long s32(void*, void*); virtual long s33(void*, void*); virtual long s34(void*, void*); virtual long s35(void*, void*); virtual long s36(void*, void*); virtual long s37(void*, void*); virtual long s38(void*, void*); virtual long s39(void*, void*); virtual long s40(void*, void*); };
struct VF { virtual void s0(float, float, float); virtual void s1(float, float, float); virtual void s2(float, float, float); virtual void s3(float, float, float); virtual void s4(float, float, float); virtual void s5(float, float, float); virtual void s6(float, float, float); virtual void s7(float, float, float); virtual void s8(float, float, float); virtual void s9(float, float, float); virtual void s10(float, float, float); virtual void s11(float, float, float); virtual void s12(float, float, float); virtual void s13(float, float, float); virtual void s14(float, float, float); virtual void s15(float, float, float); virtual void s16(float, float, float); virtual void s17(float, float, float); virtual void s18(float, float, float); virtual void s19(float, float, float); virtual void s20(float, float, float); virtual void s21(float, float, float); virtual void s22(float, float, float); virtual void s23(float, float, float); virtual void s24(float, float, float); virtual void s25(float, float, float); virtual void s26(float, float, float); virtual void s27(float, float, float); virtual void s28(float, float, float); virtual void s29(float, float, float); virtual void s30(float, float, float); virtual void s31(float, float, float); virtual void s32(float, float, float); virtual void s33(float, float, float); virtual void s34(float, float, float); virtual void s35(float, float, float); virtual void s36(float, float, float); virtual void s37(float, float, float); virtual void s38(float, float, float); virtual void s39(float, float, float); virtual void s40(float, float, float); };

class PMObj;
typedef long (PMObj::*PMFL)(void*, void*);

#define FLD(p, off, T) (*(T*)((char*)(p) + (off)))
static inline void* vslot(void* o, unsigned long off) { return *(void**)(*(char**)o + off); }

// child walk (see the header comment): pm_ is a PMFL lvalue, A_ and B_ the two arguments of the member call
#define CHILD_WALK(self_, pm_, A_, B_)                                                                  do {                                                                                                      PV* cv_ = *(PV**)((char*)(self_) + 0x50);                                                             if (cv_) {                                                                                                void** e_ = cv_->data + cv_->size;                                                                    void* gl_ = lbl_805512C0;                                                                             while (e_ != cv_->data) {                                                                                 void* el_ = *(e_ - 1);                                                                                void* ow_ = el_ ? (void*)((void*)(((V1*)(el_))->s1(gl_))) : 0;                                        if (ow_ && (((PMObj*)ow_)->*(pm_))(A_, B_)) break;                                                    e_ = e_ - 1;                                                                                      }                                                                                                 }                                                                                                 } while (0)

extern "C" {
long fn_803A00FC(void* self, long a, void* b);
void fn_803A0C0C(void* vec, void** item, unsigned char* flag);
void fn_803A0DE0(void* p, long zero);
void fn_803C9874(void* obj, long size, long flag, long zero);
long fn_803C9914(void* self, void* a, long flag);
void fn_803D14E4(void* p);
void fn_803D14F0(void* p);
void fn_803D3704(char* self, void* pm, void* a, void* b);
void fn_803D31C0(char* self, void* pm, void* a, void* b);
void fn_803D364C(char* self, void* a);
long fn_803D3874(void* a);
void* fn_803D4E00(void* self, short* a, unsigned char* b);
void fn_803D4FA4(void* self, short* a);
void fn_803D5020(void* self, void* a, void* b, void* c, unsigned char* d, long e, long f);
void fn_803D5D88(void* self, void* a, unsigned char* b, long c);
void fn_803D5FE8(void* self, unsigned char* a, long b, long c);
void fn_803D6198(void* self, void* a, void* b);
long fn_803E812C(void* mgr, unsigned char* idx);
extern char lbl_8049B2A4[12], lbl_8049B2B0[12], lbl_8049B2BC[12], lbl_8049B2C8[12];
extern char lbl_8049B2D4[12], lbl_8049B2E0[12], lbl_8049B2EC[12], lbl_8049B2F8[12];
extern void* lbl_805512C0;
extern void* lbl_80551190;
extern void* lbl_8054EB10;
extern void* lbl_8054EB38;
extern double lbl_80551160;
extern float lbl_80551168;
}

// 0x803D23CC: updates the 0x3C slot of entry src->b8 (flag at +0x94): the source is copied into local records,
// fn_803D5D88 and fn_803D4FA4/fn_803D4E00 are called, the child walk (lbl_8049B2A4) runs when a3 is set, then the
// owner object's vslot 0xA0 is called with the record; a non-zero result calls fn_803D5020 for the owner.
// NONMATCHING: 81.6% the list walk keeps its iterator in a larger frame (spills), and the save shape follows the profile (stmw for 7 registers)
extern "C" long fn_803D23CC(char* self, Src* src, void* a2, long a3) {
    char* r30 = self + src->b8 * 0x3c;
    if (r30[0x94] != 0) return 0;
    r30[0x94] = 1;
    Rec r7c;
    r7c.a = 0;
    r7c.b = 0;
    r7c.c = 0;
    r7c.d = 0;
    r7c.e = 0xff;
    r7c.f = 0;
    r7c.g = -1;
    r7c.h[0] = 0; r7c.h[1] = 0; r7c.h[2] = 0; r7c.h[3] = 0; r7c.h[4] = 0; r7c.h[5] = 0; r7c.h[6] = 0;
    r7c.b = src->w0;
    *(unsigned long*)&r7c.c = *(unsigned long*)&src->x;
    r7c.e = src->b8;
    r7c.f = src->wc;
    if (a3 != 0) {
        fn_803A00FC(self, 8, &r7c);
        PMFL pm = *(PMFL*)lbl_8049B2A4;
        CHILD_WALK(self, pm, self, src);
    }
    long w14 = *(long*)&src->x;
    unsigned char b10 = src->b8;
    fn_803D5D88(self, &w14, &b10, src->wc);
    short s18[2];
    s18[0] = src->x;
    s18[1] = src->y;
    fn_803D4FA4(self, s18);
    unsigned char bc = src->b8;
    void* var = fn_803D4E00(self, s18, &bc);
    void* var2 = *(void**)(r30 + 0x7c);
    if (var2 == 0) var2 = var;
    if (var2 == 0) {
        r30[0x94] = 0;
        return 0;
    }
    Loc68 loc;
    fn_803D14F0(&loc);
    loc.tag = 4;
    fn_803D14E4(&loc.b10);
    fn_803D14E4(&loc.b11);
    Flags7* fl = (Flags7*)&loc.b12;
    fl->f0 = 0;
    fl->f2 = 0;
    fl->f3 = 0;
    fl->f4 = 0;
    fl->f5 = 0;
    fl->f6 = 0;
    fl->f7 = 0;
    Src rec58;
    rec58.w0 = src->w0;
    rec58.x = src->x;
    rec58.y = src->y;
    rec58.b8 = src->b8;
    rec58.wc = src->wc;
    rec58.x = s18[0];
    rec58.y = s18[1];
    long ret = (((V2*)(var2))->s38(&rec58, &loc));
    if (ret != 0) {
        unsigned char sp8 = rec58.b8;
        fn_803D5020(self, var2, &loc, a2, &sp8, 0, rec58.wc);
    }
    Loc68* lp = &loc;
    if (lp) { if (lp) { if (lp) { if (lp) { if (lp) fn_803A0DE0(lp, 0); } } } }
    r30[0x94] = 0;
    return ret;
}

// 0x803D2724: virtual slot 0x80 of self when the flag byte +0x0C is set
extern "C" long fn_803D2724(char* self) {
    long r = 0;
    if (FLD(self, 0xc, unsigned char)) {
        if ((((V0*)(self))->s30())) r = 1;
    }
    return r;
}

// 0x803D2778: a 0x34-byte record from src (kind 9) goes to fn_803A00FC, then the child walk (lbl_8049B2B0)
// NONMATCHING: 75.9% the walk's iterator spills and the 0x34 record layout differ; save shape follows the profile
extern "C" long fn_803D2778(char* self, Src* src) {
    Rec r;
    r.a = 0;
    r.b = 0;
    r.c = 0;
    r.d = 0;
    r.e = 0xff;
    r.f = 0;
    r.g = -1;
    r.h[0] = 0; r.h[1] = 0; r.h[2] = 0; r.h[3] = 0; r.h[4] = 0; r.h[5] = 0; r.h[6] = 0;
    r.b = src->w0;
    *(unsigned long*)&r.c = *(unsigned long*)&src->x;
    r.e = src->b8;
    r.f = src->wc;
    fn_803A00FC(self, 9, &r);
    PMFL pm = *(PMFL*)lbl_8049B2B0;
    CHILD_WALK(self, pm, self, src);
    return 0;
}

// 0x803D2910: virtual slot 0x84 of self when the flag byte +0x0C is set
extern "C" long fn_803D2910(char* self) {
    long r = 0;
    if (FLD(self, 0xc, unsigned char)) {
        if ((((V0*)(self))->s31())) r = 1;
    }
    return r;
}

// 0x803D2964: a 0x34-byte record from src (kind 10) goes to fn_803A00FC, the child walk (lbl_8049B2BC), then
// fn_803D5D88(self, {-0x8000,-0x8000}, src->b8, src->wc)
// NONMATCHING: 73.0% the walk's iterator spills and the record layout differ; save shape follows the profile
extern "C" long fn_803D2964(char* self, Src* src) {
    Rec r;
    r.a = 0;
    r.b = 0;
    r.c = 0;
    r.d = 0;
    r.e = 0xff;
    r.f = 0;
    r.g = -1;
    r.h[0] = 0; r.h[1] = 0; r.h[2] = 0; r.h[3] = 0; r.h[4] = 0; r.h[5] = 0; r.h[6] = 0;
    r.b = src->w0;
    *(unsigned long*)&r.c = *(unsigned long*)&src->x;
    r.e = src->b8;
    r.f = src->wc;
    fn_803A00FC(self, 10, &r);
    PMFL pm = *(PMFL*)lbl_8049B2BC;
    CHILD_WALK(self, pm, self, src);
    short s[2];
    s[0] = -0x8000;
    s[1] = -0x8000;
    long w10 = *(long*)s;
    unsigned char b8 = src->b8;
    fn_803D5D88(self, &w10, &b8, src->wc);
    return 0;
}

// 0x803D2B2C: virtual slot 0x88 of self when the flag byte +0x0C is set
extern "C" long fn_803D2B2C(char* self) {
    long r = 0;
    if (FLD(self, 0xc, unsigned char)) {
        if ((((V0*)(self))->s32())) r = 1;
    }
    return r;
}

// 0x803D2B80: fn_803C9874(item, 0, 1, 0), item vslot 0x44 (a3, 0), then push item on the vector at +0x244
// (grows through fn_803A0C0C when size == cap)
extern "C" void fn_803D2B80(char* self, void* item, void* a3) {
    fn_803C9874(item, 0, 1, 0);
    (((V2*)(item))->s15(a3, 0));
    if (FLD(self, 0x248, unsigned long) < FLD(self, 0x24c, unsigned long)) {
        unsigned long n = FLD(self, 0x248, unsigned long) + 1;
        FLD(self, 0x248, unsigned long) = n;
        unsigned long i = n - 1;
        FLD(self, 0x244, void**)[i] = item;
    } else {
        PV* v = (PV*)(self + 0x244);
        unsigned char flag = 0;
        fn_803A0C0C(v, &item, &flag);
    }
}

// 0x803D2C30: pops the last item of the vector at +0x244 (0 when empty)
// NONMATCHING: 72.1% the reloaded size (a second load of 0x248 after the data load) and the result register (r5 in the original)
extern "C" void* fn_803D2C30(char* self) {
    void* r = 0;
    PV* v = (PV*)(self + 0x244);
    if (v->size != 0) {
        void** d = v->data;
        r = d[--v->size];
    }
    return r;
}

// 0x803D2C60: when the vector is not empty: lbl_8054EB38 vslot 0x14, then lbl_8054EB38 vslot 0x1C with the float
// point (x, y) and lbl_80551168, the last item's vslot 0x4C, then lbl_8054EB38 vslot 0x18
// NONMATCHING: 95.0% float argument materialisation order
extern "C" void fn_803D2C60(char* self, short* pt) {
    PV* v = (PV*)(self + 0x244);
    if (v->size != 0) {
        void* g = lbl_8054EB38;
        (((V0*)(g))->s3());
        g = lbl_8054EB38;
        ((VF*)(g))->s5((float)pt[0], (float)pt[1], lbl_80551168);
        void* item = v->data[v->size - 1];
        (((V0*)(item))->s17());
        g = lbl_8054EB38;
        (((V0*)(g))->s4());
    }
}

// 0x803D2D3C: o = self vslot 0x28; src->x -= o vslot 0x4C; src->y -= o vslot 0x50 (both as shorts)
// NONMATCHING: 99.2% one instruction of register allocation differs (the rest of the body and the prologue match)
extern "C" void fn_803D2D3C(char* self, Src* src) {
    void* o = ((void*)(((V0*)(self))->s8()));
    short x = src->x;
    short y = src->y;
    long dx = (((V0*)(o))->s17());
    x = (short)(x - dx);
    long dy = (((V0*)(o))->s18());
    y = (short)(y - dy);
    src->x = x;
    src->y = y;
}

// 0x803D2DD4: global lbl_80551190
extern "C" void* fn_803D2DD4() { return lbl_80551190; }

// 0x803D2DDC: fn_803A00FC(self, 11, 0), then fn_803D6198(self, copy of lbl_8049B2C8, self)
extern "C" void fn_803D2DDC(char* self) {
    fn_803A00FC(self, 0xb, 0);
    P12 pm = *(P12*)lbl_8049B2C8;
    fn_803D6198(self, &pm, self);
}

// 0x803D2E40: virtual slot 0x58 of self when the flag byte +0x0C is set
extern "C" long fn_803D2E40(char* self) {
    long r = 0;
    if (FLD(self, 0xc, unsigned char)) {
        if ((((V0*)(self))->s20())) r = 1;
    }
    return r;
}

// 0x803D2E94: for each entry index 0..7 whose manager query fn_803E812C is true: fn_803D5D88 and fn_803D5FE8 on
// the entry, then (when flag 0x80 is set and the entry has an object) the object's vslot 0x7C with the kind byte;
// fn_803A00FC(self, 12, 0) and fn_803D6198 with lbl_8049B2D4 close it
// NONMATCHING: 95.0% stack layout of the locals (one 8-byte slot offset) and the save shape (_savegpr_27 vs stmw)
extern "C" void fn_803D2E94(char* self) {
    void* mgr = ((void*)(((V0*)(lbl_8054EB10))->s9()));
    for (unsigned long idx = 0; idx < 8; idx++) {
        unsigned char ib = (unsigned char)idx;
        if (fn_803E812C(mgr, &ib) == 0) continue;
        char* ent = self + 0x5c + idx * 0x3c;
        unsigned char b10 = (unsigned char)ent[0];
        short s[2];
        s[0] = -0x8000;
        s[1] = -0x8000;
        long w1c = *(long*)s;
        fn_803D5D88(self, &w1c, &b10, 0);
        unsigned char bc = (unsigned char)ent[0];
        fn_803D5FE8(self, &bc, 1, 1);
        if (FLD(self, 0x250, unsigned char) & 0x80) {
            void* obj = *(void**)(ent + 4);
            if (obj) {
                unsigned char b8 = (unsigned char)ent[0];
                (((V1*)(obj))->s29(&b8));
            }
        }
    }
    fn_803A00FC(self, 0xc, 0);
    P12 pm = *(P12*)lbl_8049B2D4;
    fn_803D6198(self, &pm, self);
}

// 0x803D2FD4: virtual slot 0x5C of self when the flag byte +0x0C is set
extern "C" long fn_803D2FD4(char* self) {
    long r = 0;
    if (FLD(self, 0xc, unsigned char)) {
        if ((((V0*)(self))->s21())) r = 1;
    }
    return r;
}

// 0x803D3028: sets flag 0x80, fn_803A00FC(self, 13, rec with a at h[0]), fn_803D31C0 with lbl_8049B2E0, then when
// fn_803D3874(a) is true the 8-entry pass (fn_803D5D88, fn_803D5FE8, object vslot 0x80 with the kind byte)
// NONMATCHING: 90.2% save shape follows the profile (stmw vs _savegpr) and the entry loop allocation
extern "C" void fn_803D3028(char* self, void* a) {
    FLD(self, 0x250, unsigned char) |= 0x80;
    Rec r;
    r.a = 0;
    r.b = 0;
    r.c = 0;
    r.d = 0;
    r.e = 0xff;
    r.f = 0;
    r.g = -1;
    r.h[1] = 0; r.h[2] = 0; r.h[3] = 0; r.h[4] = 0; r.h[5] = 0; r.h[6] = 0;
    r.h[0] = (long)a;
    fn_803A00FC(self, 0xd, &r);
    P12 pm = *(P12*)lbl_8049B2E0;
    fn_803D31C0(self, &pm, self, a);
    if (fn_803D3874(a)) {
        void* mgr = ((void*)(((V0*)(lbl_8054EB10))->s9()));
        for (unsigned long idx = 0; idx < 8; idx++) {
            unsigned char ib = (unsigned char)idx;
            if (fn_803E812C(mgr, &ib) == 0) continue;
            char* ent = self + 0x5c + idx * 0x3c;
            unsigned char kb = (unsigned char)ent[0];
            short s[2];
            s[0] = -0x8000;
            s[1] = -0x8000;
            long w1c = *(long*)s;
            unsigned char b10 = kb;
            fn_803D5D88(self, &w1c, &b10, 0);
            unsigned char bc = kb;
            fn_803D5FE8(self, &bc, 1, 1);
            void* obj = *(void**)(ent + 4);
            if (obj) {
                unsigned char b8 = kb;
                (((V1*)(obj))->s30(&b8));
            }
        }
    }
}

// 0x803D31C0: child walk with the member pointer copied from pm: owner->*pm(a, b) for the first owner that answers
// NONMATCHING: 65.1% the original walk keeps its loop state in a larger frame (spilled iterator)
extern "C" void fn_803D31C0(char* self, void* pmp, void* a, void* b) {
    PMFL pm = *(PMFL*)pmp;
    PV* cv = *(PV**)(self + 0x50);
    if (cv) {
        void** e = cv->data + cv->size;
        void* gl = lbl_805512C0;
        while (e != cv->data) {
            void* el = *(e - 1);
            void* ow = el ? (void*)(((V1*)(el))->s1(gl)) : 0;
            if (ow && (((PMObj*)ow)->*pm)(a, b)) break;
            e = e - 1;
        }
    }
}

// 0x803D32DC: virtual slot 0x60 of self when the flag byte +0x0C is set
extern "C" long fn_803D32DC(char* self) {
    long r = 0;
    if (FLD(self, 0xc, unsigned char)) {
        if ((((V0*)(self))->s22())) r = 1;
    }
    return r;
}

// 0x803D3330: clears flag 0x80, fn_803A00FC(self, 14, rec with src at h[0]), the child walk (lbl_8049B2EC) with
// (self, src), then the 8-entry pass (object vslot 0x7C with the kind byte)
// NONMATCHING: 77.8% the walk's iterator spills and the frame differ; save shape follows the profile
extern "C" void fn_803D3330(char* self, Src* src) {
    FLD(self, 0x250, unsigned char) &= ~0x80;
    Rec r;
    r.a = 0;
    r.b = 0;
    r.c = 0;
    r.d = 0;
    r.e = 0xff;
    r.f = 0;
    r.g = -1;
    r.h[1] = 0; r.h[2] = 0; r.h[3] = 0; r.h[4] = 0; r.h[5] = 0; r.h[6] = 0;
    r.h[0] = (long)src;
    fn_803A00FC(self, 0xe, &r);
    PMFL pm = *(PMFL*)lbl_8049B2EC;
    CHILD_WALK(self, pm, self, src);
    void* mgr = ((void*)(((V0*)(lbl_8054EB10))->s9()));
    for (unsigned long idx = 0; idx < 8; idx++) {
        unsigned char ib = (unsigned char)idx;
        if (fn_803E812C(mgr, &ib) == 0) continue;
        char* ent = self + 0x5c + idx * 0x3c;
        void* obj = *(void**)(ent + 4);
        if (obj) {
            unsigned char b8 = (unsigned char)ent[0];
            (((V1*)(obj))->s29(&b8));
        }
    }
}

// 0x803D3524: virtual slot 0x64 of self when the flag byte +0x0C is set
extern "C" long fn_803D3524(char* self) {
    long r = 0;
    if (FLD(self, 0xc, unsigned char)) {
        if ((((V0*)(self))->s23())) r = 1;
    }
    return r;
}

// 0x803D3578: r = fn_803C9914(self, a, 1); when flag is set fn_803D364C(self, a); returns r
extern "C" long fn_803D3578(char* self, void* a, long flag) {
    long r = fn_803C9914(self, a, 1);
    if (flag != 0) fn_803D364C(self, a);
    return r;
}

// 0x803D35E4: when the vector at +0x244 is not empty: (vslot 0x48 of the last item) != 0
// NONMATCHING: 86.9% index computation order and the boolean result register
extern "C" long fn_803D35E4(char* self) {
    PV* v = (PV*)(self + 0x244);
    long r = 0;
    if (v->size != 0) {
        unsigned long n = v->size - 1;
        void* item = v->data[n];
        void* x = ((void*)(((V0*)(item))->s16()));
        r = (x != 0);
    }
    return r;
}

// 0x803D364C: fn_803A00FC(self, 15, rec with a at h[2]), then fn_803D3704(self, copy of lbl_8049B2F8, self, a)
extern "C" void fn_803D364C(char* self, void* a) {
    Rec r;
    r.a = 0;
    r.b = 0;
    r.c = 0;
    r.d = 0;
    r.e = 0xff;
    r.f = 0;
    r.g = -1;
    r.h[0] = 0; r.h[1] = 0; r.h[3] = 0; r.h[4] = 0; r.h[5] = 0; r.h[6] = 0;
    r.h[2] = (long)a;
    fn_803A00FC(self, 0xf, &r);
    PMFL pm = *(PMFL*)lbl_8049B2F8;
    fn_803D3704(self, &pm, self, a);
}
