// Magma widget group, packet D0680 (0x803D23CC-0x803D3704), speed mode (default "magma" profile, no include).
// Part of a larger TU: the file starts at the first packet function; later functions are in other packets.
// Like the neighbour TUs (WIDGET_803D0F24.cpp / WIDGET_803D3704.cpp) this one saves 5+ callee-saved registers with _savegpr
// (use_lmw_stmw off).
#pragma use_lmw_stmw off
//
// This is the "input event dispatcher" half of one widget class (the same widget as packet D0679/D0681):
//  - widget layout: child vector header at +0x50 (walked from the last child to the first), 8 per-touch records of
//    0x3C bytes at +0x5C (id byte at +0, object at +4, busy flags per event kind at +0x34..+0x39), a map at +0x23C,
//    a pointer vector {data, size, cap} at +0x244 (a stack of popup/overlay objects), flag byte +0x250 (bit 0x80 =
//    "pointer is down")
//  - event kinds sent to fn_803A00FC(self, kind, &Req): 8 = move, 9, 10, 11, 12 (reset), 13 (press), 14 (release);
//    each handler first offers a 0x34-byte request block, then walks the children: the child is asked for the
//    interface lbl_805512C0 (virtual slot 1) and the owner that answers gets the pointer-to-member copied from a
//    12-byte global (lbl_8049B2xx) called with (self, key); the first non-zero answer stops the walk
//  - pointer position records (Src/KeyB): {w0, short x, short y, byte pointer id (b8), wc}; the position is passed to
//    fn_803D5D88/fn_803D4FA4 as a pair of shorts (screen coordinates; -0x8000,-0x8000 = "off screen")

// MSL std::vector<T*> iterator machinery as the original TU instantiated it (same model as WIDGET_803D0F24.cpp): the
// vector iterator is a class (WI), std::reverse_iterator holds {tmp, current} with a user constructor that leaves tmp
// uninitialised; rbegin()/rend() build temporaries that the original keeps in its frame.
struct WI {
    void** i;
    WI() {}
    WI(void** p) : i(p) {}
    WI& operator--() { --i; return *this; }
    void*& operator*() const { return *i; }
    bool operator!=(const WI& o) const { return i != o.i; }
};
struct RIt {
    WI tmp;
    WI current;
    RIt() {}
    RIt(WI it) : current(it) {}
    void*& operator*() { tmp = current; return *--tmp; }
    RIt& operator++() { --current; return *this; }
    WI base() const { return current; }
};
inline bool operator!=(const RIt& l, const RIt& r) { return (l.base() != r.base()) != false; }
struct Vec {                                     // {begin, size}: the child vector at +0x50 of a widget
    void** mBegin; long mSize;
    WI begin() { return WI(mBegin); }
    WI end() { return WI(mBegin + mSize); }
    RIt rbegin() { return RIt(end()); }
    RIt rend() { return RIt(begin()); }
};

struct RBits { unsigned char b7 : 1, b6 : 1, b5 : 1, b4 : 1, b3 : 1, b2 : 1, b1 : 1, b0 : 1; };   // MSB first
struct VecT { void** begin; unsigned long count; unsigned long cap; };        // std::vector<void*>
struct Pmf12 { unsigned long a, b, c; };                                       // 12-byte pointer-to-member block
struct PTarget { int method(long, long); };
typedef int (PTarget::*PMFI)(long, long);
struct UC4 { unsigned char v; char pad[3]; UC4(unsigned char x) { v = x; } };  // byte temporary with a 4-byte slot (passed by address)
struct K { unsigned char b; };                                                 // byte local passed by address
struct P { short x, y; P(short a, short b) { x = a; y = b; } };                // screen position (two shorts)
// scoped busy flag of a record request: set on entry, cleared on every exit (inlined destructor)
struct BusyGuard { unsigned char* p; BusyGuard(unsigned char* q) { p = q; *p = 1; } ~BusyGuard() { *p = 0; } };

struct MapT { char a[4]; char b[4]; };
// one of the eight touch records (stride 0x3C); busy flags per request kind at +0x34..
struct Rec {
    unsigned char id; char p1[3];   // 0x00 record index 0..7
    void* o04;                      // 0x04 object under the pointer
    void* o08;                      // 0x08
    char b0c[16];                   // 0x0C
    void* o1c;                      // 0x1C
    void* o20;                      // 0x20 object kept while a request is pending
    unsigned long w24; unsigned long w28;
    unsigned char b2c; char p2d[3];
    unsigned long w30;
    unsigned char busy[6];          // 0x34..0x39
    char pad3a[2];
};
struct Widget {
    void* vptr;                     // 0x00
    char pad04[0x4C];
    void* kids;                     // 0x50 child vector {begin, count}
    unsigned long w54; unsigned char b58; char pad59[3];
    Rec recs[8];                    // 0x5C
    MapT map;                       // 0x23C
    VecT vec;                       // 0x244
    RBits flags;                    // 0x250
};
// pointer position record handed to the handlers (0x10 bytes)
struct KeyB {
    unsigned long w0;
    union { unsigned long w4; short hh[2]; };
    unsigned char b8; char p9[3];
    unsigned long wc;
};
// event request block (0x34 bytes) built on the stack for fn_803A00FC
struct Req {
    void* p0; unsigned long w4;
    union { unsigned long w8; struct { unsigned short h8; unsigned short ha; }; };
    unsigned char bc; char pd[3];
    unsigned long w10; long w14; unsigned long w18[7];
};
// result block (0x14 bytes): three words, a word, two bytes, a flag byte
struct Res { unsigned long w0, w4, w8; unsigned long wc; unsigned char b10; unsigned char b11; RBits f; char p13; };
struct Blk { unsigned long w0; short h4; short h6; unsigned char b8; char p9[3]; unsigned long wc; };
struct PV { void** data; unsigned long size; unsigned long cap; };   // vector header
struct Src { long w0; short x; short y; unsigned char b8; long wc; }; // 0x0C-byte source record (x,y at +4/+6)

// virtual interface of the objects the dispatcher talks to (slot n = offset 8 + 4n)
struct Vt {
    virtual void v0(); virtual long v1(void* a); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void* v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual long v29(K* a);
    virtual long v30(K* a);
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual long v38(void* a, void* b);
};

// virtual-call views for the one-line gates and the vector-item calls: sK sits at vtable offset 8 + 4*K
struct V0 { virtual long s0(); virtual long s1(); virtual long s2(); virtual long s3(); virtual long s4(); virtual long s5(); virtual long s6(); virtual long s7(); virtual long s8(); virtual long s9(); virtual long s10(); virtual long s11(); virtual long s12(); virtual long s13(); virtual long s14(); virtual long s15(); virtual long s16(); virtual long s17(); virtual long s18(); virtual long s19(); virtual long s20(); virtual long s21(); virtual long s22(); virtual long s23(); virtual long s24(); virtual long s25(); virtual long s26(); virtual long s27(); virtual long s28(); virtual long s29(); virtual long s30(); virtual long s31(); virtual long s32(); virtual long s33(); virtual long s34(); virtual long s35(); virtual long s36(); virtual long s37(); virtual long s38(); virtual long s39(); virtual long s40(); };
struct V1 { virtual long s0(void*); virtual long s1(void*); virtual long s2(void*); virtual long s3(void*); virtual long s4(void*); virtual long s5(void*); virtual long s6(void*); virtual long s7(void*); virtual long s8(void*); virtual long s9(void*); virtual long s10(void*); virtual long s11(void*); virtual long s12(void*); virtual long s13(void*); virtual long s14(void*); virtual long s15(void*); virtual long s16(void*); virtual long s17(void*); virtual long s18(void*); virtual long s19(void*); virtual long s20(void*); virtual long s21(void*); virtual long s22(void*); virtual long s23(void*); virtual long s24(void*); virtual long s25(void*); virtual long s26(void*); virtual long s27(void*); virtual long s28(void*); virtual long s29(void*); virtual long s30(void*); virtual long s31(void*); virtual long s32(void*); virtual long s33(void*); virtual long s34(void*); virtual long s35(void*); virtual long s36(void*); virtual long s37(void*); virtual long s38(void*); virtual long s39(void*); virtual long s40(void*); };
struct V2 { virtual long s0(void*, void*); virtual long s1(void*, void*); virtual long s2(void*, void*); virtual long s3(void*, void*); virtual long s4(void*, void*); virtual long s5(void*, void*); virtual long s6(void*, void*); virtual long s7(void*, void*); virtual long s8(void*, void*); virtual long s9(void*, void*); virtual long s10(void*, void*); virtual long s11(void*, void*); virtual long s12(void*, void*); virtual long s13(void*, void*); virtual long s14(void*, void*); virtual long s15(void*, void*); virtual long s16(void*, void*); virtual long s17(void*, void*); virtual long s18(void*, void*); virtual long s19(void*, void*); virtual long s20(void*, void*); virtual long s21(void*, void*); virtual long s22(void*, void*); virtual long s23(void*, void*); virtual long s24(void*, void*); virtual long s25(void*, void*); virtual long s26(void*, void*); virtual long s27(void*, void*); virtual long s28(void*, void*); virtual long s29(void*, void*); virtual long s30(void*, void*); virtual long s31(void*, void*); virtual long s32(void*, void*); virtual long s33(void*, void*); virtual long s34(void*, void*); virtual long s35(void*, void*); virtual long s36(void*, void*); virtual long s37(void*, void*); virtual long s38(void*, void*); virtual long s39(void*, void*); virtual long s40(void*, void*); };
struct VF { virtual void s0(float, float, float); virtual void s1(float, float, float); virtual void s2(float, float, float); virtual void s3(float, float, float); virtual void s4(float, float, float); virtual void s5(float, float, float); virtual void s6(float, float, float); virtual void s7(float, float, float); virtual void s8(float, float, float); virtual void s9(float, float, float); virtual void s10(float, float, float); virtual void s11(float, float, float); virtual void s12(float, float, float); virtual void s13(float, float, float); virtual void s14(float, float, float); virtual void s15(float, float, float); virtual void s16(float, float, float); virtual void s17(float, float, float); virtual void s18(float, float, float); virtual void s19(float, float, float); virtual void s20(float, float, float); virtual void s21(float, float, float); virtual void s22(float, float, float); virtual void s23(float, float, float); virtual void s24(float, float, float); virtual void s25(float, float, float); virtual void s26(float, float, float); virtual void s27(float, float, float); virtual void s28(float, float, float); virtual void s29(float, float, float); virtual void s30(float, float, float); virtual void s31(float, float, float); virtual void s32(float, float, float); virtual void s33(float, float, float); virtual void s34(float, float, float); virtual void s35(float, float, float); virtual void s36(float, float, float); virtual void s37(float, float, float); virtual void s38(float, float, float); virtual void s39(float, float, float); virtual void s40(float, float, float); };

struct V1L { virtual bool s0(void*, long); virtual bool s1(void*, long); virtual bool s2(void*, long); virtual bool s3(void*, long); virtual bool s4(void*, long); virtual bool s5(void*, long); virtual bool s6(void*, long); virtual bool s7(void*, long); virtual bool s8(void*, long); virtual bool s9(void*, long); virtual bool s10(void*, long); virtual bool s11(void*, long); virtual bool s12(void*, long); virtual bool s13(void*, long); virtual bool s14(void*, long); virtual bool s15(void*, long); virtual bool s16(void*, long); };   // item slot 0x48 with (arg, 1), returns bool

#define FLD(p, off, T) (*(T*)((char*)(p) + (off)))

extern "C" {
long fn_803A00FC(void* self, long a, void* b);
void fn_803A0C0C(void* vec, void** item, unsigned char* flag);
void fn_803A0DE0(void* p, long zero);
void fn_803C9874(void* obj, long size, long flag, long zero);
long fn_803C9914(void* self, void* a, long flag);
void fn_803D14E4(void* p);
void fn_803D14F0(void* p);
void fn_803D3704(char* self, void* pm, void* a, void* b);
void fn_803D31C0(void* self, Pmf12* pmf12, void* arg2, void* arg3);
void fn_803D364C(char* self, void* a);
long fn_803D3874(void* a);
void* fn_803D4E00(void* self, short* a, const UC4& b);
void fn_803D4FA4(void* self, short* a);
void fn_803D5020(void* self, void* obj, void* blk, void* b, const UC4& k, void* key, unsigned long w);
void fn_803D5D88(void* self, P pt, const UC4& k, long z);
void fn_803D5FE8(void* self, K* a, long b, long c);
void fn_803D6198(void* self, Pmf12 pm, void* a);
long fn_803E812C(void* mgr, K* idx);
extern char lbl_8049B2A4[12], lbl_8049B2B0[12], lbl_8049B2BC[12], lbl_8049B2C8[12];
extern char lbl_8049B2D4[12], lbl_8049B2E0[12], lbl_8049B2EC[12], lbl_8049B2F8[12];
extern const unsigned long lbl_805512C0;
extern void* lbl_80551190;
extern Vt* lbl_8054EB10;
extern void* lbl_8054EB38;
extern float lbl_80551168;
}

// the walk shared by the handlers: from the last child to the first, ask each child for the interface
// lbl_805512C0 (virtual slot 1) and call the pointer-to-member on the object that answers; stop on non-zero
inline void Walk(void* self, PMFI* ppm, void* arg2, void* arg3) {
    Vec* v = *(Vec**)((char*)self + 0x50);
    if (v != 0) {
        for (RIt it = v->rbegin(); it != v->rend(); ++it) {
            void* e = *it;
            void* obj = e ? (void*)((Vt*)e)->v1((void*)lbl_805512C0) : 0;
            if (obj != 0 && (((PTarget*)obj)->*(*ppm))((long)arg2, (long)arg3) != 0) {
                break;
            }
        }
    }
}


// 0x803D23CC: pointer-move dispatch through record key->b8 (busy flag 4): request block (fn_803A00FC kind 8, only
// when a3 is set) and the walk with pmf lbl_8049B2A4; then fn_803D5D88/fn_803D4FA4 update the position, the object
// is the record's kept object (+0x20) or the one fn_803D4E00 finds; its virtual slot 0xA0 gets the key block and a
// result block, fn_803D5020 on success.
extern "C" long fn_803D23CC(Widget* self, KeyB* key, void* a2, long a3) {
    Req req;
    Res res;
    Blk blk;
    Rec* rec = &self->recs[key->b8];
    if (rec->busy[4]) {
        return 0;
    }
    BusyGuard guard(&rec->busy[4]);
    req.p0 = 0;
    req.w4 = 0;
    req.h8 = 0;
    req.ha = 0;
    req.bc = 0xFF;
    req.w10 = 0;
    req.w14 = -1;
    req.w18[0] = 0; req.w18[1] = 0; req.w18[2] = 0; req.w18[3] = 0; req.w18[4] = 0; req.w18[5] = 0; req.w18[6] = 0;
    req.w4 = key->w0;
    req.w8 = key->w4;
    req.bc = key->b8;
    req.w10 = key->wc;
    if (a3 != 0) {
        fn_803A00FC(self, 8, &req);
        PMFI pm = *(PMFI*)lbl_8049B2A4;
        Walk(self, &pm, self, key);
    }
    unsigned long wc = key->wc;
    fn_803D5D88(self, *(P*)&key->w4, UC4(key->b8), wc);
    short sp[2];
    sp[0] = key->hh[0];
    sp[1] = key->hh[1];
    fn_803D4FA4(self, sp);
    void* r = fn_803D4E00(self, sp, UC4(key->b8));
    void* obj = rec->o20 ? rec->o20 : r;
    if (obj != 0) {
        fn_803D14F0(&res);
        res.wc = 4;
        fn_803D14E4(&res.b10);
        fn_803D14E4(&res.b11);
        res.f.b7 = 0;
        res.f.b5 = 0;
        res.f.b4 = 0;
        res.f.b3 = 0;
        res.f.b2 = 0;
        res.f.b1 = 0;
        res.f.b0 = 0;
        blk.w0 = key->w0;
        blk.h4 = key->hh[0];
        blk.h6 = key->hh[1];
        blk.b8 = key->b8;
        blk.wc = key->wc;
        blk.h4 = sp[0];
        blk.h6 = sp[1];
        long rr = ((Vt*)obj)->v38(&blk, &res);
        if (rr != 0) {
            fn_803D5020(self, obj, &res, a2, UC4(blk.b8), 0, blk.wc);
        }
        {
            char* lp = (char*)&res;
            if (lp) if (lp) if (lp) if (lp) if (lp) fn_803A0DE0(lp, 0);
        }
        return rr;
    }
    return 0;
}

// 0x803D2724: virtual slot 0x80 of self when the flag byte +0x0C is set
extern "C" long fn_803D2724(char* self) {
    long r = 0;
    if (FLD(self, 0xc, unsigned char)) {
        if ((((V0*)(self))->s30())) r = 1;
    }
    return r;
}

// 0x803D2778: event kind 9: request block from the key, then the walk with pmf lbl_8049B2B0
extern "C" long fn_803D2778(Widget* self, KeyB* key) {
    Req req;
    req.p0 = 0;
    req.w4 = 0;
    req.h8 = 0;
    req.ha = 0;
    req.bc = 0xFF;
    req.w10 = 0;
    req.w14 = -1;
    req.w18[0] = 0; req.w18[1] = 0; req.w18[2] = 0; req.w18[3] = 0; req.w18[4] = 0; req.w18[5] = 0; req.w18[6] = 0;
    req.w4 = key->w0;
    req.w8 = key->w4;
    req.bc = key->b8;
    req.w10 = key->wc;
    fn_803A00FC(self, 9, &req);
    PMFI pm = *(PMFI*)lbl_8049B2B0;
    Walk(self, &pm, self, key);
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

// 0x803D2964: event kind 10: request block from the key, the walk with pmf lbl_8049B2BC, then the position of the
// pointer is reset to "off screen" (-0x8000,-0x8000) through fn_803D5D88
extern "C" long fn_803D2964(Widget* self, KeyB* key) {
    Req req;
    req.p0 = 0;
    req.w4 = 0;
    req.h8 = 0;
    req.ha = 0;
    req.bc = 0xFF;
    req.w10 = 0;
    req.w14 = -1;
    req.w18[0] = 0; req.w18[1] = 0; req.w18[2] = 0; req.w18[3] = 0; req.w18[4] = 0; req.w18[5] = 0; req.w18[6] = 0;
    req.w4 = key->w0;
    req.w8 = key->w4;
    req.bc = key->b8;
    req.w10 = key->wc;
    fn_803A00FC(self, 10, &req);
    PMFI pm = *(PMFI*)lbl_8049B2BC;
    Walk(self, &pm, self, key);
    unsigned long wc = key->wc;
    fn_803D5D88(self, P(-0x8000, -0x8000), UC4(key->b8), wc);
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

// 0x803D2C30: pops the last item of the vector at +0x244 (0 when empty). The original reads the size once for the
// emptiness test and again for the index (the first read is volatile here to keep two loads).
extern "C" void* fn_803D2C30(char* self) {
    VecT* v = (VecT*)(self + 0x244);
    unsigned long n;
    void* r = 0;
    if (*(volatile unsigned long*)&v->count != 0) {
        r = v->begin[n = v->count - 1];
        v->count = n;
    }
    return r;
}

// 0x803D2C60: when the vector is not empty: lbl_8054EB38 vslot 0x14, then lbl_8054EB38 vslot 0x1C with the float
// point (x, y) and lbl_80551168, the last item's vslot 0x4C, then lbl_8054EB38 vslot 0x18
extern "C" void fn_803D2C60(Widget* self, short* pt) {
    VecT* v = &self->vec;
    if (v->count != 0) {
        void* g = lbl_8054EB38;
        (((V0*)(g))->s3());
        g = lbl_8054EB38;
        ((VF*)(g))->s5((float)pt[0], (float)pt[1], lbl_80551168);
        unsigned long n;
        void* item = v->begin[n = v->count - 1];
        (((V0*)(item))->s17());
        g = lbl_8054EB38;
        (((V0*)(g))->s4());
    }
}

// 0x803D2D3C: o = self vslot 0x28; src->x -= o vslot 0x4C; src->y -= o vslot 0x50 (both as shorts; the new values are
// separate variables, which gives the original register order)
extern "C" void fn_803D2D3C(char* self, Src* src) {
    V0* o = (V0*)((V0*)self)->s8();
    short x0 = src->x;
    short y0 = src->y;
    short x1 = (short)(x0 - o->s17());
    short y1 = (short)(y0 - o->s18());
    src->x = x1;
    src->y = y1;
}

// 0x803D2DD4: global lbl_80551190
extern "C" void* fn_803D2DD4() { return lbl_80551190; }

// 0x803D2DDC: fn_803A00FC(self, 11, 0), then fn_803D6198(self, copy of lbl_8049B2C8, self)
extern "C" void fn_803D2DDC(char* self) {
    fn_803A00FC(self, 0xb, 0);
    Pmf12 pm = *(Pmf12*)lbl_8049B2C8;
    fn_803D6198(self, pm, self);
}

// 0x803D2E40: virtual slot 0x58 of self when the flag byte +0x0C is set
extern "C" long fn_803D2E40(char* self) {
    long r = 0;
    if (FLD(self, 0xc, unsigned char)) {
        if ((((V0*)(self))->s20())) r = 1;
    }
    return r;
}

// 0x803D2E94: event kind 12 (reset): for each of the 8 touch records whose manager query fn_803E812C is true the
// pointer position is reset (fn_803D5D88 -0x8000,-0x8000), fn_803D5FE8 clears the record, and when flag 0x80 is set
// the record's object gets virtual slot 0x7C with the record id; then fn_803A00FC(self, 12, 0) and fn_803D6198 with
// the pmf lbl_8049B2D4
extern "C" void fn_803D2E94(Widget* self) {
    void* mgr = lbl_8054EB10->v9();
    for (unsigned long i = 0; i < 8; i++) {
        K k;
        k.b = (unsigned char)i;
        if (fn_803E812C(mgr, &k)) {
            Rec* rec = &self->recs[i];
            K a;
            a.b = rec->id;
            fn_803D5D88(self, P(-0x8000, -0x8000), *(UC4*)&a, 0);
            K id;
            id.b = rec->id;
            fn_803D5FE8(self, &id, 1, 1);
            if (self->flags.b7) {
                void* obj = rec->o04;
                if (obj != 0) {
                    K id2;
                    id2.b = rec->id;
                    ((Vt*)obj)->v29(&id2);
                }
            }
        }
    }
    fn_803A00FC(self, 12, 0);
    Pmf12 pm = *(Pmf12*)lbl_8049B2D4;
    fn_803D6198(self, pm, self);
}

// 0x803D2FD4: virtual slot 0x5C of self when the flag byte +0x0C is set
extern "C" long fn_803D2FD4(char* self) {
    long r = 0;
    if (FLD(self, 0xc, unsigned char)) {
        if ((((V0*)(self))->s21())) r = 1;
    }
    return r;
}

// 0x803D3028: event kind 13 (press, flag 0x80 set): request block with `a` at w18[0], the walk through fn_803D31C0
// with pmf lbl_8049B2E0, then when fn_803D3874(a) is true the 8-record pass (position reset, fn_803D5FE8, the
// record's object gets virtual slot 0x80 with the record id)
extern "C" void fn_803D3028(Widget* self, void* a) {
    self->flags.b7 = 1;
    Req req;
    req.p0 = 0;
    req.w4 = 0;
    req.h8 = 0;
    req.ha = 0;
    req.bc = 0xFF;
    req.w10 = 0;
    req.w14 = -1;
    req.w18[1] = 0; req.w18[2] = 0; req.w18[3] = 0; req.w18[4] = 0; req.w18[5] = 0; req.w18[6] = 0;
    req.w18[0] = (unsigned long)a;
    fn_803A00FC(self, 13, &req);
    Pmf12 pm = *(Pmf12*)lbl_8049B2E0;
    fn_803D31C0(self, &pm, self, a);
    if (fn_803D3874(a)) {
        void* mgr = lbl_8054EB10->v9();
        for (unsigned long i = 0; i < 8; i++) {
            K k;
            k.b = (unsigned char)i;
            if (fn_803E812C(mgr, &k)) {
                Rec* rec = &self->recs[i];
                K a2;
                a2.b = rec->id;
                fn_803D5D88(self, P(-0x8000, -0x8000), *(UC4*)&a2, 0);
                K id;
                id.b = rec->id;
                fn_803D5FE8(self, &id, 1, 1);
                void* obj = rec->o04;
                if (obj != 0) {
                    K id2;
                    id2.b = rec->id;
                    ((Vt*)obj)->v30(&id2);
                }
            }
        }
    }
}

// 0x803D31C0: the child walk with the member pointer copied from pmf12: owner->*pm(a, b) for the first owner that
// answers (see Walk)
extern "C" void fn_803D31C0(void* self, Pmf12* pmf12, void* arg2, void* arg3) {
    PMFI pm = *(PMFI*)pmf12;
    Walk(self, &pm, arg2, arg3);
}

// 0x803D32DC: virtual slot 0x60 of self when the flag byte +0x0C is set
extern "C" long fn_803D32DC(char* self) {
    long r = 0;
    if (FLD(self, 0xc, unsigned char)) {
        if ((((V0*)(self))->s22())) r = 1;
    }
    return r;
}

// 0x803D3330: event kind 14 (release, flag 0x80 cleared): request block with src at w18[0], the walk with pmf
// lbl_8049B2EC and (self, src), then the 8-record pass (the record's object gets virtual slot 0x7C with its id)
extern "C" void fn_803D3330(Widget* self, KeyB* src) {
    self->flags.b7 = 0;
    Req req;
    req.p0 = 0;
    req.w4 = 0;
    req.h8 = 0;
    req.ha = 0;
    req.bc = 0xFF;
    req.w10 = 0;
    req.w14 = -1;
    req.w18[1] = 0; req.w18[2] = 0; req.w18[3] = 0; req.w18[4] = 0; req.w18[5] = 0; req.w18[6] = 0;
    req.w18[0] = (unsigned long)src;
    fn_803A00FC(self, 14, &req);
    PMFI pm = *(PMFI*)lbl_8049B2EC;
    Walk(self, &pm, self, src);
    void* mgr = lbl_8054EB10->v9();
    for (unsigned long i = 0; i < 8; i++) {
        K k;
        k.b = (unsigned char)i;
        if (fn_803E812C(mgr, &k)) {
            Rec* rec = &self->recs[i];
            void* obj = rec->o04;
            if (obj != 0) {
                K id;
                id.b = rec->id;
                ((Vt*)obj)->v29(&id);
            }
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

// 0x803D35E4: bool: when the vector at +0x244 is not empty, `r |= last item's slot 0x48 (arg, 1)`. The original passes
// its own second argument through (r4) and reads the size twice (the first read is volatile here to keep two loads).
extern "C" bool fn_803D35E4(char* self, void* a) {
    VecT* v = (VecT*)(self + 0x244);
    unsigned long n;
    bool r = false;
    if (*(volatile unsigned long*)&v->count != 0) {
        void* item = v->begin[n = v->count - 1];
        r |= ((V1L*)item)->s16(a, 1);
    }
    return r;
}

// 0x803D364C: event kind 15: request block with `a` at w18[2], then fn_803D3704(self, copy of lbl_8049B2F8, self, a)
extern "C" void fn_803D364C(char* self, void* a) {
    Req req;
    req.p0 = 0;
    req.w4 = 0;
    req.h8 = 0;
    req.ha = 0;
    req.bc = 0xFF;
    req.w10 = 0;
    req.w14 = -1;
    req.w18[0] = 0; req.w18[1] = 0; req.w18[3] = 0; req.w18[4] = 0; req.w18[5] = 0; req.w18[6] = 0;
    req.w18[2] = (unsigned long)a;
    fn_803A00FC(self, 0xf, &req);
    Pmf12 pm = *(Pmf12*)lbl_8049B2F8;
    fn_803D3704(self, &pm, self, a);
}
