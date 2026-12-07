// Magma widget group, packet D0691 (0x803DA66C-0x803DC0F0), speed mode (default "magma" profile, no include).
// Part of a larger TU: the file starts at the first packet function; later functions are in other packets.
//
// Shared shapes in this packet:
//  - self-level gates (0x803DA66C/A6F8): self->s23(&flag byte) decides, then self->s22(&byte, 0/1) and the walk below
//  - child walk: the vector at self+0x30 ({begin, size}, re-read from self for rbegin() and for every rend()) is scanned
//    with an MSL std::reverse_iterator from the last entry to the first; an entry whose flag byte +0xC is set gets a
//    virtual call (entry, self[, p]); a handled entry stops the walk. The 3-argument variants keep the walk in a
//    forced-inline helper (#pragma always_inline): that is what puts the loop iterator below rbegin()/rend() copies
//  - the byte temporaries of the self-level gates are UC4 (4-byte aligned) objects
//  - event block Ev: fn_803A00FC(self, kind, &Ev) is offered first (2-argument variants return 1 when it handles it;
//    3-argument variants skip the walk and go to the final gate)
//  - 3-argument variants: X = self+0x14 with flag bit 0x80 at X+0x10 and fn_803D7C98(self, &byte) gate, then X->sK(self,p,q)

// MSL std::vector<T*> iterator machinery as the original TU instantiated it (same model as WIDGET_803D0F24.cpp): the
// vector iterator is a class (WI), std::reverse_iterator holds {tmp, current} with a user constructor that leaves tmp
// uninitialised; rbegin()/rend() build temporaries that the original keeps in its frame (0x40 for the walks).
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
struct Vec {                                                            // {begin, size}: the child vector at widget +0x30
    void** mBegin; long mSize;
    WI begin() { return WI(mBegin); }
    WI end() { return WI(mBegin + mSize); }
    RIt rbegin() { return RIt(end()); }
    RIt rend() { return RIt(begin()); }
};
struct W { char pad[0x30]; Vec* vec; };                                 // widget: child vector pointer at +0x30 (re-read each time)
struct Par { unsigned long a; unsigned long b; unsigned char c; unsigned long d; };   // 0x10-byte parameter record
struct Ev { unsigned long h; unsigned long a; unsigned short b0; unsigned short b1; unsigned char d;
            unsigned long e; long f; unsigned long g[7]; };              // event block (fields in construction order)

struct UC4 { unsigned char v; char pad[3]; UC4(unsigned char x) { v = x; } };   // byte temporary with 4-byte alignment (passed by address)

#define BYTE(p, o) (*(unsigned char*)((char*)(p) + (o)))

struct V0 { virtual long s0(); virtual long s1(); virtual long s2(); virtual long s3(); virtual long s4(); virtual long s5(); virtual long s6(); virtual long s7(); virtual long s8(); virtual long s9(); virtual long s10(); virtual long s11(); virtual long s12(); virtual long s13(); virtual long s14(); virtual long s15(); virtual long s16(); virtual long s17(); virtual long s18(); virtual long s19(); virtual long s20(); virtual long s21(); virtual long s22(); virtual long s23(); virtual long s24(); virtual long s25(); virtual long s26(); virtual long s27(); virtual long s28(); virtual long s29(); virtual long s30(); virtual long s31(); virtual long s32(); };
struct V1 { virtual long s0(void*); virtual long s1(void*); virtual long s2(void*); virtual long s3(void*); virtual long s4(void*); virtual long s5(void*); virtual long s6(void*); virtual long s7(void*); virtual long s8(void*); virtual long s9(void*); virtual long s10(void*); virtual long s11(void*); virtual long s12(void*); virtual long s13(void*); virtual long s14(void*); virtual long s15(void*); virtual long s16(void*); virtual long s17(void*); virtual long s18(void*); virtual long s19(void*); virtual long s20(void*); virtual long s21(void*); virtual long s22(void*); virtual long s23(void*); virtual long s24(void*); virtual long s25(void*); virtual long s26(void*); virtual long s27(void*); virtual long s28(void*); virtual long s29(void*); virtual long s30(void*); virtual long s31(void*); virtual long s32(void*); };
struct V2 { virtual long s0(void*, void*); virtual long s1(void*, void*); virtual long s2(void*, void*); virtual long s3(void*, void*); virtual long s4(void*, void*); virtual long s5(void*, void*); virtual long s6(void*, void*); virtual long s7(void*, void*); virtual long s8(void*, void*); virtual long s9(void*, void*); virtual long s10(void*, void*); virtual long s11(void*, void*); virtual long s12(void*, void*); virtual long s13(void*, void*); virtual long s14(void*, void*); virtual long s15(void*, void*); virtual long s16(void*, void*); virtual long s17(void*, void*); virtual long s18(void*, void*); virtual long s19(void*, void*); virtual long s20(void*, void*); virtual long s21(void*, void*); virtual long s22(void*, void*); virtual long s23(void*, void*); virtual long s24(void*, void*); virtual long s25(void*, void*); virtual long s26(void*, void*); virtual long s27(void*, void*); virtual long s28(void*, void*); virtual long s29(void*, void*); virtual long s30(void*, void*); virtual long s31(void*, void*); virtual long s32(void*, void*); };
struct V3 { virtual long s0(void*, void*, void*); virtual long s1(void*, void*, void*); virtual long s2(void*, void*, void*); virtual long s3(void*, void*, void*); virtual long s4(void*, void*, void*); virtual long s5(void*, void*, void*); virtual long s6(void*, void*, void*); virtual long s7(void*, void*, void*); virtual long s8(void*, void*, void*); virtual long s9(void*, void*, void*); virtual long s10(void*, void*, void*); virtual long s11(void*, void*, void*); virtual long s12(void*, void*, void*); virtual long s13(void*, void*, void*); virtual long s14(void*, void*, void*); virtual long s15(void*, void*, void*); virtual long s16(void*, void*, void*); virtual long s17(void*, void*, void*); virtual long s18(void*, void*, void*); virtual long s19(void*, void*, void*); virtual long s20(void*, void*, void*); virtual long s21(void*, void*, void*); virtual long s22(void*, void*, void*); virtual long s23(void*, void*, void*); virtual long s24(void*, void*, void*); virtual long s25(void*, void*, void*); virtual long s26(void*, void*, void*); virtual long s27(void*, void*, void*); virtual long s28(void*, void*, void*); virtual long s29(void*, void*, void*); virtual long s30(void*, void*, void*); virtual long s31(void*, void*, void*); virtual long s32(void*, void*, void*); };

extern "C" {
long fn_803A00FC(void* self, long kind, void* blk);
long fn_803D7C98(void* self, unsigned char* p);
}

// 0x803DA66C: flag byte of *p goes to self->s23 (refuse when set); then self->s22(&byte, 1); then the 1-arg walk 0x803DA824
extern "C" long fn_803DA824(void* self);
extern "C" long fn_803DA66C(void* self, unsigned char* p) {
    UC4 c(*p);
    if (((V1*)self)->s23(&c) == 0) {
        UC4 d(*p);
        ((V2*)self)->s22(&d, (void*)1);
        return fn_803DA824(self);
    }
    return 0;
}

// 0x803DA6F8: same gate as 0x803DA66C, s22(&byte, 0), then the 1-arg walk 0x803DA92C
extern "C" long fn_803DA92C(void* self);
extern "C" long fn_803DA6F8(void* self, unsigned char* p) {
    UC4 c(*p);
    if (((V1*)self)->s23(&c) != 0) {
        UC4 d(*p);
        ((V2*)self)->s22(&d, (void*)0);
        return fn_803DA92C(self);
    }
    return 0;
}

// 0x803DA784: self->s17() chooses the walk 0x803DAA34
extern "C" long fn_803DAA34(void* self);
extern "C" long fn_803DA784(void* self) {
    if (((V0*)self)->s17()) return fn_803DAA34(self);
    return 0;
}

// 0x803DA7D4: self->s17() chooses the walk 0x803DAB3C
extern "C" long fn_803DAB3C(void* self);
extern "C" long fn_803DA7D4(void* self) {
    if (((V0*)self)->s17()) return fn_803DAB3C(self);
    return 0;
}

// 0x803DA824: event 0xB; then the walk asks each entry's s18(self)
extern "C" long fn_803DA824(void* self) {
    if (fn_803A00FC(self, 11, 0)) return 1;
    if (((W*)self)->vec) {
        for (RIt it = ((W*)self)->vec->rbegin(); it != ((W*)self)->vec->rend(); ++it) {
            void* e = *it;
            long handled = 0;
            if (BYTE(e, 0xc) && ((V1*)e)->s18(self)) handled = 1;
            if (handled) return 1;
        }
    }
    return 0;
}

// 0x803DA92C: event 0xC; then the walk asks each entry's s19(self)
extern "C" long fn_803DA92C(void* self) {
    if (fn_803A00FC(self, 12, 0)) return 1;
    if (((W*)self)->vec) {
        for (RIt it = ((W*)self)->vec->rbegin(); it != ((W*)self)->vec->rend(); ++it) {
            void* e = *it;
            long handled = 0;
            if (BYTE(e, 0xc) && ((V1*)e)->s19(self)) handled = 1;
            if (handled) return 1;
        }
    }
    return 0;
}

// 0x803DAA34: event 0xD; then the walk asks each entry's s20(self)
extern "C" long fn_803DAA34(void* self) {
    if (fn_803A00FC(self, 13, 0)) return 1;
    if (((W*)self)->vec) {
        for (RIt it = ((W*)self)->vec->rbegin(); it != ((W*)self)->vec->rend(); ++it) {
            void* e = *it;
            long handled = 0;
            if (BYTE(e, 0xc) && ((V1*)e)->s20(self)) handled = 1;
            if (handled) return 1;
        }
    }
    return 0;
}

// 0x803DAB3C: event 0xE; then the walk asks each entry's s21(self)
extern "C" long fn_803DAB3C(void* self) {
    if (fn_803A00FC(self, 14, 0)) return 1;
    if (((W*)self)->vec) {
        for (RIt it = ((W*)self)->vec->rbegin(); it != ((W*)self)->vec->rend(); ++it) {
            void* e = *it;
            long handled = 0;
            if (BYTE(e, 0xc) && ((V1*)e)->s21(self)) handled = 1;
            if (handled) return 1;
        }
    }
    return 0;
}

// 0x803DAC44: event 4 built from the scalar argument; the walk asks each entry's s24(self, p)
extern "C" long fn_803DAC44(void* self, unsigned long p) {
    Ev m;
    m.a = 0; m.b0 = 0; m.b1 = 0; m.d = 0xff; m.e = 0; m.f = -1;
    for (int i = 0; i < 7; i++) m.g[i] = 0;
    m.h = (unsigned long)p;
    if (fn_803A00FC(self, 4, &m)) return 1;
    if (((W*)self)->vec) {
        for (RIt it = ((W*)self)->vec->rbegin(); it != ((W*)self)->vec->rend(); ++it) {
            void* e = *it;
            long handled = 0;
            if (BYTE(e, 0xc) && ((V2*)e)->s24(self, (void*)p)) handled = 1;
            if (handled) return 1;
        }
    }
    return 0;
}

// 0x803DADA0: event 3 built from the scalar argument; the walk asks each entry's s23(self, p)
extern "C" long fn_803DADA0(void* self, unsigned long p) {
    Ev m;
    m.a = 0; m.b0 = 0; m.b1 = 0; m.d = 0xff; m.e = 0; m.f = -1;
    for (int i = 0; i < 7; i++) m.g[i] = 0;
    m.h = (unsigned long)p;
    if (fn_803A00FC(self, 3, &m)) return 1;
    if (((W*)self)->vec) {
        for (RIt it = ((W*)self)->vec->rbegin(); it != ((W*)self)->vec->rend(); ++it) {
            void* e = *it;
            long handled = 0;
            if (BYTE(e, 0xc) && ((V2*)e)->s23(self, (void*)p)) handled = 1;
            if (handled) return 1;
        }
    }
    return 0;
}

// 0x803DAEFC: event 5 from the 0x10-byte record; the walk asks each entry's s25(self, p)
extern "C" long fn_803DAEFC(void* self, Par* p) {
    Ev m;
    m.h = 0; m.a = 0; m.b0 = 0; m.b1 = 0; m.d = 0xff; m.e = 0; m.f = -1;
    for (int i = 0; i < 7; i++) m.g[i] = 0;
    m.a = p->a; *(unsigned long*)&m.b0 = p->b; m.d = p->c; m.e = p->d;
    if (fn_803A00FC(self, 5, &m)) return 1;
    if (((W*)self)->vec) {
        for (RIt it = ((W*)self)->vec->rbegin(); it != ((W*)self)->vec->rend(); ++it) {
            void* e = *it;
            long handled = 0;
            if (BYTE(e, 0xc) && ((V2*)e)->s25(self, p)) handled = 1;
            if (handled) return 1;
        }
    }
    return 0;
}

// 0x803DB078: event 6 from the 0x10-byte record; the walk asks each entry's s26(self, p)
extern "C" long fn_803DB078(void* self, Par* p) {
    Ev m;
    m.h = 0; m.a = 0; m.b0 = 0; m.b1 = 0; m.d = 0xff; m.e = 0; m.f = -1;
    for (int i = 0; i < 7; i++) m.g[i] = 0;
    m.a = p->a; *(unsigned long*)&m.b0 = p->b; m.d = p->c; m.e = p->d;
    if (fn_803A00FC(self, 6, &m)) return 1;
    if (((W*)self)->vec) {
        for (RIt it = ((W*)self)->vec->rbegin(); it != ((W*)self)->vec->rend(); ++it) {
            void* e = *it;
            long handled = 0;
            if (BYTE(e, 0xc) && ((V2*)e)->s26(self, p)) handled = 1;
            if (handled) return 1;
        }
    }
    return 0;
}

// 0x803DB370: event 7 from the 0x10-byte record; the walk asks each entry's s27(self, p)
extern "C" long fn_803DB370(void* self, Par* p) {
    Ev m;
    m.h = 0; m.a = 0; m.b0 = 0; m.b1 = 0; m.d = 0xff; m.e = 0; m.f = -1;
    for (int i = 0; i < 7; i++) m.g[i] = 0;
    m.a = p->a; *(unsigned long*)&m.b0 = p->b; m.d = p->c; m.e = p->d;
    if (fn_803A00FC(self, 7, &m)) return 1;
    if (((W*)self)->vec) {
        for (RIt it = ((W*)self)->vec->rbegin(); it != ((W*)self)->vec->rend(); ++it) {
            void* e = *it;
            long handled = 0;
            if (BYTE(e, 0xc) && ((V2*)e)->s27(self, p)) handled = 1;
            if (handled) return 1;
        }
    }
    return 0;
}

// 0x803DB1F4: event 8 from the 0x10-byte record; the walk asks each entry's s28(self, p)
extern "C" long fn_803DB1F4(void* self, Par* p) {
    Ev m;
    m.h = 0; m.a = 0; m.b0 = 0; m.b1 = 0; m.d = 0xff; m.e = 0; m.f = -1;
    for (int i = 0; i < 7; i++) m.g[i] = 0;
    m.a = p->a; *(unsigned long*)&m.b0 = p->b; m.d = p->c; m.e = p->d;
    if (fn_803A00FC(self, 8, &m)) return 1;
    if (((W*)self)->vec) {
        for (RIt it = ((W*)self)->vec->rbegin(); it != ((W*)self)->vec->rend(); ++it) {
            void* e = *it;
            long handled = 0;
            if (BYTE(e, 0xc) && ((V2*)e)->s28(self, p)) handled = 1;
            if (handled) return 1;
        }
    }
    return 0;
}

// 0x803DB4EC: event 9 from the 0x10-byte record; the walk asks each entry's s29(self, p)
extern "C" long fn_803DB4EC(void* self, Par* p) {
    Ev m;
    m.h = 0; m.a = 0; m.b0 = 0; m.b1 = 0; m.d = 0xff; m.e = 0; m.f = -1;
    for (int i = 0; i < 7; i++) m.g[i] = 0;
    m.a = p->a; *(unsigned long*)&m.b0 = p->b; m.d = p->c; m.e = p->d;
    if (fn_803A00FC(self, 9, &m)) return 1;
    if (((W*)self)->vec) {
        for (RIt it = ((W*)self)->vec->rbegin(); it != ((W*)self)->vec->rend(); ++it) {
            void* e = *it;
            long handled = 0;
            if (BYTE(e, 0xc) && ((V2*)e)->s29(self, p)) handled = 1;
            if (handled) return 1;
        }
    }
    return 0;
}

// 0x803DB668: event 0xA from the 0x10-byte record; the walk asks each entry's s30(self, p)
extern "C" long fn_803DB668(void* self, Par* p) {
    Ev m;
    m.h = 0; m.a = 0; m.b0 = 0; m.b1 = 0; m.d = 0xff; m.e = 0; m.f = -1;
    for (int i = 0; i < 7; i++) m.g[i] = 0;
    m.a = p->a; *(unsigned long*)&m.b0 = p->b; m.d = p->c; m.e = p->d;
    if (fn_803A00FC(self, 10, &m)) return 1;
    if (((W*)self)->vec) {
        for (RIt it = ((W*)self)->vec->rbegin(); it != ((W*)self)->vec->rend(); ++it) {
            void* e = *it;
            long handled = 0;
            if (BYTE(e, 0xc) && ((V2*)e)->s30(self, p)) handled = 1;
            if (handled) return 1;
        }
    }
    return 0;
}
// 0x803DB7E4: event 3 (scalar p); the walk asks s23(self, p); then X->s28(self, p, q) when gated
#pragma always_inline on
static inline long Walk23(void* self, void* p) {
    if (((W*)self)->vec) {
        for (RIt it = ((W*)self)->vec->rbegin(); it != ((W*)self)->vec->rend(); ++it) {
            void* e = *it;
            long handled = 0;
            if (BYTE(e, 0xc) && ((V2*)e)->s23(self, p)) handled = 1;
            if (handled) return 1;
        }
    }
    return 0;
}
#pragma always_inline reset
extern "C" long fn_803DB7E4(void* self, void* p, void* q) {
    Ev m;
    m.a = 0; m.b0 = 0; m.b1 = 0; m.d = 0xff; m.e = 0; m.f = -1;
    for (int i = 0; i < 7; i++) m.g[i] = 0;
    m.h = (unsigned long)p;
    if (fn_803A00FC(self, 3, &m) == 0) {
        Walk23(self, p);
    }
    long r = 0;
    if ((BYTE(*(void**)((char*)self + 0x14), 0x10) >> 7) & 1) {
        unsigned char c = BYTE(p, 6);
        if (fn_803D7C98(self, &c)) r = 1;
    }
    if (r) return ((V3*)*(void**)((char*)self + 0x14))->s28(self, p, q);
    return 0;
}
// 0x803DB9A0: event 4 (scalar p); the walk asks s24(self, p); then X->s29(self, p, q) when gated
#pragma always_inline on
static inline long Walk24(void* self, void* p) {
    if (((W*)self)->vec) {
        for (RIt it = ((W*)self)->vec->rbegin(); it != ((W*)self)->vec->rend(); ++it) {
            void* e = *it;
            long handled = 0;
            if (BYTE(e, 0xc) && ((V2*)e)->s24(self, p)) handled = 1;
            if (handled) return 1;
        }
    }
    return 0;
}
#pragma always_inline reset
extern "C" long fn_803DB9A0(void* self, void* p, void* q) {
    Ev m;
    m.a = 0; m.b0 = 0; m.b1 = 0; m.d = 0xff; m.e = 0; m.f = -1;
    for (int i = 0; i < 7; i++) m.g[i] = 0;
    m.h = (unsigned long)p;
    if (fn_803A00FC(self, 4, &m) == 0) {
        Walk24(self, p);
    }
    long r = 0;
    if ((BYTE(*(void**)((char*)self + 0x14), 0x10) >> 7) & 1) {
        unsigned char c = BYTE(p, 6);
        if (fn_803D7C98(self, &c)) r = 1;
    }
    if (r) return ((V3*)*(void**)((char*)self + 0x14))->s29(self, p, q);
    return 0;
}
// 0x803DBB5C: event 5 from the record; the walk asks s25(self, p); then X->s30(self, p, q) when gated
#pragma always_inline on
static inline long Walk25(void* self, Par* p) {
    if (((W*)self)->vec) {
        for (RIt it = ((W*)self)->vec->rbegin(); it != ((W*)self)->vec->rend(); ++it) {
            void* e = *it;
            long handled = 0;
            if (BYTE(e, 0xc) && ((V2*)e)->s25(self, p)) handled = 1;
            if (handled) return 1;
        }
    }
    return 0;
}
#pragma always_inline reset
extern "C" long fn_803DBB5C(void* self, Par* p, void* q) {
    Ev m;
    m.h = 0; m.a = 0; m.b0 = 0; m.b1 = 0; m.d = 0xff; m.e = 0; m.f = -1;
    for (int i = 0; i < 7; i++) m.g[i] = 0;
    m.a = p->a; *(unsigned long*)&m.b0 = p->b; m.d = p->c; m.e = p->d;
    if (fn_803A00FC(self, 5, &m) == 0) {
        Walk25(self, p);
    }
    long r = 0;
    if ((BYTE(*(void**)((char*)self + 0x14), 0x10) >> 7) & 1) {
        unsigned char c = p->c;
        if (fn_803D7C98(self, &c)) r = 1;
    }
    if (r) return ((V3*)*(void**)((char*)self + 0x14))->s30(self, p, q);
    return 0;
}
// 0x803DBD38: event 6 from the record; the walk asks s26(self, p); then X->s31(self, p, q) when gated
#pragma always_inline on
static inline long Walk26(void* self, Par* p) {
    if (((W*)self)->vec) {
        for (RIt it = ((W*)self)->vec->rbegin(); it != ((W*)self)->vec->rend(); ++it) {
            void* e = *it;
            long handled = 0;
            if (BYTE(e, 0xc) && ((V2*)e)->s26(self, p)) handled = 1;
            if (handled) return 1;
        }
    }
    return 0;
}
#pragma always_inline reset
extern "C" long fn_803DBD38(void* self, Par* p, void* q) {
    Ev m;
    m.h = 0; m.a = 0; m.b0 = 0; m.b1 = 0; m.d = 0xff; m.e = 0; m.f = -1;
    for (int i = 0; i < 7; i++) m.g[i] = 0;
    m.a = p->a; *(unsigned long*)&m.b0 = p->b; m.d = p->c; m.e = p->d;
    if (fn_803A00FC(self, 6, &m) == 0) {
        Walk26(self, p);
    }
    long r = 0;
    if ((BYTE(*(void**)((char*)self + 0x14), 0x10) >> 7) & 1) {
        unsigned char c = p->c;
        if (fn_803D7C98(self, &c)) r = 1;
    }
    if (r) return ((V3*)*(void**)((char*)self + 0x14))->s31(self, p, q);
    return 0;
}
// 0x803DBF14: event 7 from the record; the walk asks s27(self, p); then X->s32(self, p, q) when gated
#pragma always_inline on
static inline long Walk27(void* self, Par* p) {
    if (((W*)self)->vec) {
        for (RIt it = ((W*)self)->vec->rbegin(); it != ((W*)self)->vec->rend(); ++it) {
            void* e = *it;
            long handled = 0;
            if (BYTE(e, 0xc) && ((V2*)e)->s27(self, p)) handled = 1;
            if (handled) return 1;
        }
    }
    return 0;
}
#pragma always_inline reset
extern "C" long fn_803DBF14(void* self, Par* p, void* q) {
    Ev m;
    m.h = 0; m.a = 0; m.b0 = 0; m.b1 = 0; m.d = 0xff; m.e = 0; m.f = -1;
    for (int i = 0; i < 7; i++) m.g[i] = 0;
    m.a = p->a; *(unsigned long*)&m.b0 = p->b; m.d = p->c; m.e = p->d;
    if (fn_803A00FC(self, 7, &m) == 0) {
        Walk27(self, p);
    }
    long r = 0;
    if ((BYTE(*(void**)((char*)self + 0x14), 0x10) >> 7) & 1) {
        unsigned char c = p->c;
        if (fn_803D7C98(self, &c)) r = 1;
    }
    if (r) return ((V3*)*(void**)((char*)self + 0x14))->s32(self, p, q);
    return 0;
}
