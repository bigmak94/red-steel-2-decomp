// Magma widget group, packet D0691 (0x803DA66C-0x803DC0F0), speed mode (default "magma" profile, no include).
// Part of a larger TU: the file starts at the first packet function; later functions are in other packets.
//
// Shared shapes in this packet:
//  - self-level gates (0x803DA66C/A6F8): self->s23(&flag byte) decides, then self->s22(&byte, 0/1) and the walk below
//  - child walk: the list at self+0x30 ({data, count}) is scanned from the last entry to the first; an entry whose flag
//    byte +0xC is set gets a virtual call (entry, self[, p]); a handled entry stops the walk
//  - event block Ev: fn_803A00FC(self, kind, &Ev) is offered first (2-argument variants return 1 when it handles it;
//    3-argument variants skip the walk and go to the final gate)
//  - 3-argument variants: X = self+0x14 with flag bit 0x80 at X+0x10 and fn_803D7C98(self, &byte) gate, then X->sK(self,p,q)

struct Vec { void** data; long count; };                                // list header at widget +0x30
struct Par { unsigned long a; unsigned long b; unsigned char c; unsigned long d; };   // 0x10-byte parameter record
struct It { void** g; void** p; };                                      // iterator pair (g is never written)
struct Ev { unsigned long h; unsigned long a; unsigned short b0; unsigned short b1; unsigned char d;
            unsigned long e; long f; unsigned long g[7]; };              // event block (fields in construction order)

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
// NONMATCHING: 99.9% byte temporary at frame offset 0x9 vs 0xc (frame layout), otherwise identical
extern "C" long fn_803DA66C(void* self, unsigned char* p) {
    unsigned char c = *p;
    if (((V1*)self)->s23(&c) == 0) {
        unsigned char d = *p;
        ((V2*)self)->s22(&d, (void*)1);
        return fn_803DA824(self);
    }
    return 0;
}

// 0x803DA6F8: same gate as 0x803DA66C, s22(&byte, 0), then the 1-arg walk 0x803DA92C
extern "C" long fn_803DA92C(void* self);
// NONMATCHING: 99.9% byte temporary at frame offset 0x9 vs 0xc (frame layout), otherwise identical
extern "C" long fn_803DA6F8(void* self, unsigned char* p) {
    unsigned char c = *p;
    if (((V1*)self)->s23(&c) != 0) {
        unsigned char d = *p;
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
// NONMATCHING: 88.7% MSL-style iterator copies: the original keeps a separate rend() temp and copy (frame 0x40), not reproduced
extern "C" long fn_803DA824(void* self) {
    if (fn_803A00FC(self, 11, 0)) return 1;
    Vec* list = *(Vec**)((char*)self + 0x30);
    if (list) {
        It E;
        E.p = list->data + list->count;
        It C = E;
        It D = C;
        while (D.p != (*(Vec**)((char*)self + 0x30))->data) {
            It Q = D;
            Q.g = Q.p - 1;
            void* it = *Q.g;
            long handled = 0;
            if (BYTE(it, 0xc) && ((V1*)it)->s18(self)) handled = 1;
            if (handled) return 1;
            D.p = D.p - 1;
        }
    }
    return 0;
}

// 0x803DA92C: event 0xC; then the walk asks each entry's s19(self)
// NONMATCHING: 88.7% MSL-style iterator copies: the original keeps a separate rend() temp and copy (frame 0x40), not reproduced
extern "C" long fn_803DA92C(void* self) {
    if (fn_803A00FC(self, 12, 0)) return 1;
    Vec* list = *(Vec**)((char*)self + 0x30);
    if (list) {
        It E;
        E.p = list->data + list->count;
        It C = E;
        It D = C;
        while (D.p != (*(Vec**)((char*)self + 0x30))->data) {
            It Q = D;
            Q.g = Q.p - 1;
            void* it = *Q.g;
            long handled = 0;
            if (BYTE(it, 0xc) && ((V1*)it)->s19(self)) handled = 1;
            if (handled) return 1;
            D.p = D.p - 1;
        }
    }
    return 0;
}

// 0x803DAA34: event 0xD; then the walk asks each entry's s20(self)
// NONMATCHING: 88.7% MSL-style iterator copies: the original keeps a separate rend() temp and copy (frame 0x40), not reproduced
extern "C" long fn_803DAA34(void* self) {
    if (fn_803A00FC(self, 13, 0)) return 1;
    Vec* list = *(Vec**)((char*)self + 0x30);
    if (list) {
        It E;
        E.p = list->data + list->count;
        It C = E;
        It D = C;
        while (D.p != (*(Vec**)((char*)self + 0x30))->data) {
            It Q = D;
            Q.g = Q.p - 1;
            void* it = *Q.g;
            long handled = 0;
            if (BYTE(it, 0xc) && ((V1*)it)->s20(self)) handled = 1;
            if (handled) return 1;
            D.p = D.p - 1;
        }
    }
    return 0;
}

// 0x803DAB3C: event 0xE; then the walk asks each entry's s21(self)
// NONMATCHING: 88.7% MSL-style iterator copies: the original keeps a separate rend() temp and copy (frame 0x40), not reproduced
extern "C" long fn_803DAB3C(void* self) {
    if (fn_803A00FC(self, 14, 0)) return 1;
    Vec* list = *(Vec**)((char*)self + 0x30);
    if (list) {
        It E;
        E.p = list->data + list->count;
        It C = E;
        It D = C;
        while (D.p != (*(Vec**)((char*)self + 0x30))->data) {
            It Q = D;
            Q.g = Q.p - 1;
            void* it = *Q.g;
            long handled = 0;
            if (BYTE(it, 0xc) && ((V1*)it)->s21(self)) handled = 1;
            if (handled) return 1;
            D.p = D.p - 1;
        }
    }
    return 0;
}

// 0x803DAC44: event 4 built from the scalar argument; the walk asks each entry's s24(self, p)
// NONMATCHING: 91.1% MSL-style iterator copies: stack slots and frame size differ (0x20 vs 0x30-0x40 range)
extern "C" long fn_803DAC44(void* self, unsigned long p) {
    Ev m;
    m.a = 0; m.b0 = 0; m.b1 = 0; m.d = 0xff; m.e = 0; m.f = -1;
    for (int i = 0; i < 7; i++) m.g[i] = 0;
    m.h = (unsigned long)p;
    if (fn_803A00FC(self, 4, &m)) return 1;
    Vec* list = *(Vec**)((char*)self + 0x30);
    if (list) {
        It E;
        E.p = list->data + list->count;
        It C = E;
        It D = C;
        while (D.p != (*(Vec**)((char*)self + 0x30))->data) {
            D.g = D.p - 1;
            void* it = *D.g;
            long handled = 0;
            if (BYTE(it, 0xc) && ((V2*)it)->s24(self, (void*)p)) handled = 1;
            if (handled) return 1;
            D.p = D.p - 1;
        }
    }
    return 0;
}

// 0x803DADA0: event 3 built from the scalar argument; the walk asks each entry's s23(self, p)
// NONMATCHING: 91.1% MSL-style iterator copies: stack slots and frame size differ (0x20 vs 0x30-0x40 range)
extern "C" long fn_803DADA0(void* self, unsigned long p) {
    Ev m;
    m.a = 0; m.b0 = 0; m.b1 = 0; m.d = 0xff; m.e = 0; m.f = -1;
    for (int i = 0; i < 7; i++) m.g[i] = 0;
    m.h = (unsigned long)p;
    if (fn_803A00FC(self, 3, &m)) return 1;
    Vec* list = *(Vec**)((char*)self + 0x30);
    if (list) {
        It E;
        E.p = list->data + list->count;
        It C = E;
        It D = C;
        while (D.p != (*(Vec**)((char*)self + 0x30))->data) {
            D.g = D.p - 1;
            void* it = *D.g;
            long handled = 0;
            if (BYTE(it, 0xc) && ((V2*)it)->s23(self, (void*)p)) handled = 1;
            if (handled) return 1;
            D.p = D.p - 1;
        }
    }
    return 0;
}

// 0x803DAEFC: event 5 from the 0x10-byte record; the walk asks each entry's s25(self, p)
// NONMATCHING: 91.8% MSL-style iterator copies: stack slots and frame size differ (0x20 vs 0x30-0x40 range)
extern "C" long fn_803DAEFC(void* self, Par* p) {
    Ev m;
    m.h = 0; m.a = 0; m.b0 = 0; m.b1 = 0; m.d = 0xff; m.e = 0; m.f = -1;
    for (int i = 0; i < 7; i++) m.g[i] = 0;
    m.a = p->a; *(unsigned long*)&m.b0 = p->b; m.d = p->c; m.e = p->d;
    if (fn_803A00FC(self, 5, &m)) return 1;
    Vec* list = *(Vec**)((char*)self + 0x30);
    if (list) {
        It E;
        E.p = list->data + list->count;
        It C = E;
        It D = C;
        while (D.p != (*(Vec**)((char*)self + 0x30))->data) {
            D.g = D.p - 1;
            void* it = *D.g;
            long handled = 0;
            if (BYTE(it, 0xc) && ((V2*)it)->s25(self, p)) handled = 1;
            if (handled) return 1;
            D.p = D.p - 1;
        }
    }
    return 0;
}

// 0x803DB078: event 6 from the 0x10-byte record; the walk asks each entry's s26(self, p)
// NONMATCHING: 91.8% MSL-style iterator copies: stack slots and frame size differ (0x20 vs 0x30-0x40 range)
extern "C" long fn_803DB078(void* self, Par* p) {
    Ev m;
    m.h = 0; m.a = 0; m.b0 = 0; m.b1 = 0; m.d = 0xff; m.e = 0; m.f = -1;
    for (int i = 0; i < 7; i++) m.g[i] = 0;
    m.a = p->a; *(unsigned long*)&m.b0 = p->b; m.d = p->c; m.e = p->d;
    if (fn_803A00FC(self, 6, &m)) return 1;
    Vec* list = *(Vec**)((char*)self + 0x30);
    if (list) {
        It E;
        E.p = list->data + list->count;
        It C = E;
        It D = C;
        while (D.p != (*(Vec**)((char*)self + 0x30))->data) {
            D.g = D.p - 1;
            void* it = *D.g;
            long handled = 0;
            if (BYTE(it, 0xc) && ((V2*)it)->s26(self, p)) handled = 1;
            if (handled) return 1;
            D.p = D.p - 1;
        }
    }
    return 0;
}

// 0x803DB370: event 7 from the 0x10-byte record; the walk asks each entry's s27(self, p)
// NONMATCHING: 91.8% MSL-style iterator copies: stack slots and frame size differ (0x20 vs 0x30-0x40 range)
extern "C" long fn_803DB370(void* self, Par* p) {
    Ev m;
    m.h = 0; m.a = 0; m.b0 = 0; m.b1 = 0; m.d = 0xff; m.e = 0; m.f = -1;
    for (int i = 0; i < 7; i++) m.g[i] = 0;
    m.a = p->a; *(unsigned long*)&m.b0 = p->b; m.d = p->c; m.e = p->d;
    if (fn_803A00FC(self, 7, &m)) return 1;
    Vec* list = *(Vec**)((char*)self + 0x30);
    if (list) {
        It E;
        E.p = list->data + list->count;
        It C = E;
        It D = C;
        while (D.p != (*(Vec**)((char*)self + 0x30))->data) {
            D.g = D.p - 1;
            void* it = *D.g;
            long handled = 0;
            if (BYTE(it, 0xc) && ((V2*)it)->s27(self, p)) handled = 1;
            if (handled) return 1;
            D.p = D.p - 1;
        }
    }
    return 0;
}

// 0x803DB1F4: event 8 from the 0x10-byte record; the walk asks each entry's s28(self, p)
// NONMATCHING: 91.8% MSL-style iterator copies: stack slots and frame size differ (0x20 vs 0x30-0x40 range)
extern "C" long fn_803DB1F4(void* self, Par* p) {
    Ev m;
    m.h = 0; m.a = 0; m.b0 = 0; m.b1 = 0; m.d = 0xff; m.e = 0; m.f = -1;
    for (int i = 0; i < 7; i++) m.g[i] = 0;
    m.a = p->a; *(unsigned long*)&m.b0 = p->b; m.d = p->c; m.e = p->d;
    if (fn_803A00FC(self, 8, &m)) return 1;
    Vec* list = *(Vec**)((char*)self + 0x30);
    if (list) {
        It E;
        E.p = list->data + list->count;
        It C = E;
        It D = C;
        while (D.p != (*(Vec**)((char*)self + 0x30))->data) {
            D.g = D.p - 1;
            void* it = *D.g;
            long handled = 0;
            if (BYTE(it, 0xc) && ((V2*)it)->s28(self, p)) handled = 1;
            if (handled) return 1;
            D.p = D.p - 1;
        }
    }
    return 0;
}

// 0x803DB4EC: event 9 from the 0x10-byte record; the walk asks each entry's s29(self, p)
// NONMATCHING: 91.8% MSL-style iterator copies: stack slots and frame size differ (0x20 vs 0x30-0x40 range)
extern "C" long fn_803DB4EC(void* self, Par* p) {
    Ev m;
    m.h = 0; m.a = 0; m.b0 = 0; m.b1 = 0; m.d = 0xff; m.e = 0; m.f = -1;
    for (int i = 0; i < 7; i++) m.g[i] = 0;
    m.a = p->a; *(unsigned long*)&m.b0 = p->b; m.d = p->c; m.e = p->d;
    if (fn_803A00FC(self, 9, &m)) return 1;
    Vec* list = *(Vec**)((char*)self + 0x30);
    if (list) {
        It E;
        E.p = list->data + list->count;
        It C = E;
        It D = C;
        while (D.p != (*(Vec**)((char*)self + 0x30))->data) {
            D.g = D.p - 1;
            void* it = *D.g;
            long handled = 0;
            if (BYTE(it, 0xc) && ((V2*)it)->s29(self, p)) handled = 1;
            if (handled) return 1;
            D.p = D.p - 1;
        }
    }
    return 0;
}

// 0x803DB668: event 0xA from the 0x10-byte record; the walk asks each entry's s30(self, p)
// NONMATCHING: 91.8% MSL-style iterator copies: stack slots and frame size differ (0x20 vs 0x30-0x40 range)
extern "C" long fn_803DB668(void* self, Par* p) {
    Ev m;
    m.h = 0; m.a = 0; m.b0 = 0; m.b1 = 0; m.d = 0xff; m.e = 0; m.f = -1;
    for (int i = 0; i < 7; i++) m.g[i] = 0;
    m.a = p->a; *(unsigned long*)&m.b0 = p->b; m.d = p->c; m.e = p->d;
    if (fn_803A00FC(self, 10, &m)) return 1;
    Vec* list = *(Vec**)((char*)self + 0x30);
    if (list) {
        It E;
        E.p = list->data + list->count;
        It C = E;
        It D = C;
        while (D.p != (*(Vec**)((char*)self + 0x30))->data) {
            D.g = D.p - 1;
            void* it = *D.g;
            long handled = 0;
            if (BYTE(it, 0xc) && ((V2*)it)->s30(self, p)) handled = 1;
            if (handled) return 1;
            D.p = D.p - 1;
        }
    }
    return 0;
}

// 0x803DB7E4: event 3 (scalar p); the walk asks s23(self, p); then X->s28(self, p, q) when gated
// NONMATCHING: 93.0% MSL-style iterator copies: stack slots and frame size differ (0x20 vs 0x30-0x40 range)
extern "C" long fn_803DB7E4(void* self, void* p, void* q) {
    Ev m;
    m.a = 0; m.b0 = 0; m.b1 = 0; m.d = 0xff; m.e = 0; m.f = -1;
    for (int i = 0; i < 7; i++) m.g[i] = 0;
    m.h = (unsigned long)p;
    if (fn_803A00FC(self, 3, &m) == 0) {
        Vec* list = *(Vec**)((char*)self + 0x30);
        if (list) {
            It E;
            E.p = list->data + list->count;
            It C = E;
            It D = C;
            while (D.p != (*(Vec**)((char*)self + 0x30))->data) {
                D.g = D.p - 1;
                void* it = *D.g;
                long handled = 0;
                if (BYTE(it, 0xc) && ((V2*)it)->s23(self, p)) handled = 1;
                if (handled) break;
                D.p = D.p - 1;
            }
        }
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
// NONMATCHING: 93.0% MSL-style iterator copies: stack slots and frame size differ (0x20 vs 0x30-0x40 range)
extern "C" long fn_803DB9A0(void* self, void* p, void* q) {
    Ev m;
    m.a = 0; m.b0 = 0; m.b1 = 0; m.d = 0xff; m.e = 0; m.f = -1;
    for (int i = 0; i < 7; i++) m.g[i] = 0;
    m.h = (unsigned long)p;
    if (fn_803A00FC(self, 4, &m) == 0) {
        Vec* list = *(Vec**)((char*)self + 0x30);
        if (list) {
            It E;
            E.p = list->data + list->count;
            It C = E;
            It D = C;
            while (D.p != (*(Vec**)((char*)self + 0x30))->data) {
                D.g = D.p - 1;
                void* it = *D.g;
                long handled = 0;
                if (BYTE(it, 0xc) && ((V2*)it)->s24(self, p)) handled = 1;
                if (handled) break;
                D.p = D.p - 1;
            }
        }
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
// NONMATCHING: 93.5% MSL-style iterator copies: stack slots and frame size differ (0x20 vs 0x30-0x40 range)
extern "C" long fn_803DBB5C(void* self, Par* p, void* q) {
    Ev m;
    m.h = 0; m.a = 0; m.b0 = 0; m.b1 = 0; m.d = 0xff; m.e = 0; m.f = -1;
    for (int i = 0; i < 7; i++) m.g[i] = 0;
    m.a = p->a; *(unsigned long*)&m.b0 = p->b; m.d = p->c; m.e = p->d;
    if (fn_803A00FC(self, 5, &m) == 0) {
        Vec* list = *(Vec**)((char*)self + 0x30);
        if (list) {
            It E;
            E.p = list->data + list->count;
            It C = E;
            It D = C;
            while (D.p != (*(Vec**)((char*)self + 0x30))->data) {
                D.g = D.p - 1;
                void* it = *D.g;
                long handled = 0;
                if (BYTE(it, 0xc) && ((V2*)it)->s25(self, p)) handled = 1;
                if (handled) break;
                D.p = D.p - 1;
            }
        }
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
// NONMATCHING: 93.5% MSL-style iterator copies: stack slots and frame size differ (0x20 vs 0x30-0x40 range)
extern "C" long fn_803DBD38(void* self, Par* p, void* q) {
    Ev m;
    m.h = 0; m.a = 0; m.b0 = 0; m.b1 = 0; m.d = 0xff; m.e = 0; m.f = -1;
    for (int i = 0; i < 7; i++) m.g[i] = 0;
    m.a = p->a; *(unsigned long*)&m.b0 = p->b; m.d = p->c; m.e = p->d;
    if (fn_803A00FC(self, 6, &m) == 0) {
        Vec* list = *(Vec**)((char*)self + 0x30);
        if (list) {
            It E;
            E.p = list->data + list->count;
            It C = E;
            It D = C;
            while (D.p != (*(Vec**)((char*)self + 0x30))->data) {
                D.g = D.p - 1;
                void* it = *D.g;
                long handled = 0;
                if (BYTE(it, 0xc) && ((V2*)it)->s26(self, p)) handled = 1;
                if (handled) break;
                D.p = D.p - 1;
            }
        }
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
// NONMATCHING: 93.5% MSL-style iterator copies: stack slots and frame size differ (0x20 vs 0x30-0x40 range)
extern "C" long fn_803DBF14(void* self, Par* p, void* q) {
    Ev m;
    m.h = 0; m.a = 0; m.b0 = 0; m.b1 = 0; m.d = 0xff; m.e = 0; m.f = -1;
    for (int i = 0; i < 7; i++) m.g[i] = 0;
    m.a = p->a; *(unsigned long*)&m.b0 = p->b; m.d = p->c; m.e = p->d;
    if (fn_803A00FC(self, 7, &m) == 0) {
        Vec* list = *(Vec**)((char*)self + 0x30);
        if (list) {
            It E;
            E.p = list->data + list->count;
            It C = E;
            It D = C;
            while (D.p != (*(Vec**)((char*)self + 0x30))->data) {
                D.g = D.p - 1;
                void* it = *D.g;
                long handled = 0;
                if (BYTE(it, 0xc) && ((V2*)it)->s27(self, p)) handled = 1;
                if (handled) break;
                D.p = D.p - 1;
            }
        }
    }
    long r = 0;
    if ((BYTE(*(void**)((char*)self + 0x14), 0x10) >> 7) & 1) {
        unsigned char c = p->c;
        if (fn_803D7C98(self, &c)) r = 1;
    }
    if (r) return ((V3*)*(void**)((char*)self + 0x14))->s32(self, p, q);
    return 0;
}
