// Script API: PHOTO (photo texture slots) SCR natives, and PHOTO_GetTexture (texture lookup in a K3D_material array).
// Natives take the bytecode pc and return pc + 4; helpers defined after their callers keep the out-of-line calls.
#include "LyN/lyn.h"

extern "C" long fn_8007E2C0();                                     // VM pop (long)
extern "C" void fn_8007E434(long v);                               // VM push (long)
extern "C" long fn_80076DE4(void* universe, char* table, unsigned long type, unsigned short index, char* gen);

extern "C" void fn_80271864(void* obj, long v);
extern "C" void fn_8027186C(void* obj);
extern "C" void fn_80271878(void* obj, long v);
extern "C" long fn_802718F8(void* obj, long v);
extern "C" long fn_80271490(void* obj, long v);
extern "C" void fn_802714CC(void* obj, long v);
extern "C" void fn_80271718(void* obj, long a, long b);
extern "C" void fn_8027176C(void* obj, long a, long b);

extern "C" void fn_80025028(void* lock);
extern "C" void fn_80025044(void* lock, long mode);
extern "C" void fn_80025094(void* lock, unsigned long size, unsigned long kind, long flags);
extern "C" void fn_80025120(void* lock, void* data);

extern void* lbl_8054DD84;                                         // universe
extern void* lbl_8054DDE8;                                         // PHOTO object
extern void* lbl_8054DDF0;                                         // engine state; slot table at +0x20000 (+0x3804)
extern unsigned long* lbl_8054DE1C;                                // VM pointer stack (addresses)
extern long lbl_8054DE20;                                          // VM stack byte pointer
extern long lbl_8054DE24;                                          // VM stack slot count

struct PHOTO_Rec_ { char p0[0xC]; long val; char p1[2]; short sval; long flag; long flag2; };
struct PHOTO_Rec2_ { char p0[0x10]; short sval; };
struct PHOTO_Elem_ { char p0[2]; unsigned short n; char p1[8]; void** arr; };
struct K3D_material { char p0[2]; unsigned short n; PHOTO_Elem_** arr; };
struct PHOTO_Lock_ { void* data; unsigned long stride; char p1[4]; long count; };
typedef void (*PHOTO_VFn)(void* self, void* lock);

long PHOTO_GetTexture(K3D_material* m, long i, long j, long k);
extern "C" void fn_800DCE50(PHOTO_Rec_* r, long v);
extern "C" void fn_800DCEA8(PHOTO_Rec_* r);
extern "C" void fn_800DCEF4(PHOTO_Rec_* r, long v);

// NONMATCHING: 96% argument-register scheduling in the fn_80076DE4 calls (logic verified)
extern "C" char* fn_800DC854(char* pc) {
    lbl_8054DE20 -= 4;
    long n = lbl_8054DE24 - 1;
    lbl_8054DE24 = n;
    unsigned long v = *(unsigned long*)lbl_8054DE1C[n];
    if (v & 1) {
        if (v & 0x10000) {
            char* u7 = *(char**)((char*)lbl_8054DD84 + 0xC);
            v = (unsigned long)fn_80076DE4(lbl_8054DD84, u7 + 0x18, (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1), u7);
        } else {
            char* t = *(char**)((char*)lbl_8054DDF0 + 0x23804);
            v = (unsigned long)fn_80076DE4(lbl_8054DD84, t + 0x2C, (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1), t);
        }
    }
    fn_80271864(lbl_8054DDE8, (long)(v + 0x20));
    return pc + 4;
}

extern "C" char* fn_800DC928(char* pc) {
    fn_8027186C(lbl_8054DDE8);
    return pc + 4;
}

extern "C" char* fn_800DC95C(char* pc) {
    long v = fn_8007E2C0();
    fn_80271878(lbl_8054DDE8, v);
    return pc + 4;
}

extern "C" char* fn_800DC998(char* pc) {
    long v = fn_8007E2C0();
    *(long*)((char*)lbl_8054DDE8 + 0x1C) = v;
    return pc + 4;
}

extern "C" char* fn_800DC9D0(char* pc) {
    long v = fn_8007E2C0();
    long r = fn_80271490(lbl_8054DDE8, v);
    fn_8007E434(r != 0);
    return pc + 4;
}

extern "C" char* fn_800DCA18(char* pc) {
    long v = fn_8007E2C0();
    long r = fn_80271490(lbl_8054DDE8, v);
    fn_802714CC(lbl_8054DDE8, r);
    return pc + 4;
}

extern "C" char* fn_800DCA60(char* pc) {
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    fn_8027176C(&lbl_8054DDE8, b, a);
    return pc + 4;
}

// fn_800DCAA8 follows its caller fn_800DCB20 (the target calls it out of line).
extern "C" void fn_800DCAA8(long a, long b);

extern "C" char* fn_800DCB20(char* pc) {
    long b = fn_8007E2C0();
    long a = fn_8007E2C0();
    fn_800DCAA8(a, b);
    return pc + 4;
}

extern "C" void fn_800DCAA8(long a, long b) {
    if (fn_80271490(lbl_8054DDE8, b)) {
        if (fn_80271490(lbl_8054DDE8, a)) {
            long r = fn_80271490(lbl_8054DDE8, a);
            fn_802714CC(lbl_8054DDE8, r);
        }
        fn_80271718(lbl_8054DDE8, b, a);
    }
}

extern "C" char* fn_800DCB60(char* pc) {
    fn_8007E2C0();
    return pc + 4;
}

// fn_800DCB90 follows its caller fn_800DCBA4 (the target calls it out of line).
extern "C" void* fn_800DCB90(long x);

extern "C" char* fn_800DCBA4(char* pc) {
    fn_8007E434((long)fn_800DCB90(fn_8007E2C0()));
    return pc + 4;
}

// NONMATCHING: 93% subic/subfe register choice (logic verified)
extern "C" void* fn_800DCB90(long x) {
    return (void*)((unsigned long)&lbl_8054DDE8 & (unsigned long)(-(x == 0)));
}

extern "C" char* fn_800DCBDC(char* pc) {
    long v = fn_8007E2C0();
    fn_8007E434(fn_802718F8(lbl_8054DDE8, v));
    return pc + 4;
}

extern "C" char* fn_800DCC1C(char* pc) {
    fn_8007E434(*(long*)((char*)lbl_8054DDE8 + 0x20));
    return pc + 4;
}

// NONMATCHING: 97% element pointer kept in r31 instead of r3 (register allocation; logic verified)
long PHOTO_GetTexture(K3D_material* m, long i, long j, long k) {
    PHOTO_Lock_ lk;
    fn_80025028(&lk);
    if (m == 0) {
        fn_80025044(&lk, -1);
        return 0;
    }
    if (i >= (long)m->n) {
        fn_80025044(&lk, -1);
        return 0;
    }
    PHOTO_Elem_* e = (PHOTO_Elem_*)m->arr[i];
    if (e == 0) {
        fn_80025044(&lk, -1);
        return 0;
    }
    if (j >= (long)e->n) {
        fn_80025044(&lk, -1);
        return 0;
    }
    fn_80025094(&lk, 0x20, 0xA, 0);
    void* obj = e->arr[j];
    (*(PHOTO_VFn*)((char*)*(void**)obj + 0x44))(obj, &lk);
    if (k >= lk.count) {
        fn_80025044(&lk, -1);
        return 0;
    }
    long v = *(long*)((char*)lk.data + k * lk.stride);
    fn_80025120(&lk, lk.data);
    fn_80025044(&lk, -1);
    return v;
}

extern "C" long fn_800DCD98(K3D_material* m, long i, long j, long k) {
    char* t = (char*)PHOTO_GetTexture(m, i, j, k);
    if (t == 0) return 0;
    char* o = *(char**)(t + 0x30);
    if (o == 0) return 0;
    if (*(unsigned long*)(o + 4) != 5) return 0;
    return *(long*)o;
}

extern "C" char* fn_800DCDF4(char* pc) {
    long p4, p3, p2, p1;
    p1 = fn_8007E2C0();
    p2 = fn_8007E2C0();
    p3 = fn_8007E2C0();
    p4 = fn_8007E2C0();
    fn_8007E434(fn_800DCD98((K3D_material*)p4, p3, p2, p1));
    return pc + 4;
}

extern "C" char* fn_800DCE68(char* pc) {
    long b = fn_8007E2C0();
    long a = fn_8007E2C0();
    fn_800DCE50((PHOTO_Rec_*)a, b);
    return pc + 4;
}

// NONMATCHING: 66% li r0,1 hoisted above the stw of the value (store scheduling; logic verified)
extern "C" void fn_800DCE50(PHOTO_Rec_* r, long v) {
    if (r == 0) return;
    r->val = v;
    r->flag = 1;
}

extern "C" char* fn_800DCEC0(char* pc) {
    fn_800DCEA8((PHOTO_Rec_*)fn_8007E2C0());
    return pc + 4;
}

extern "C" void fn_800DCEA8(PHOTO_Rec_* r) {
    if (r == 0) return;
    r->flag = 1;
    r->flag2 = 1;
}

extern "C" char* fn_800DCF10(char* pc) {
    long b = fn_8007E2C0();
    long a = fn_8007E2C0();
    fn_800DCEF4((PHOTO_Rec_*)a, b);
    return pc + 4;
}

// NONMATCHING: 70% li r0,1 hoisted above the sth, extsh done in place (store scheduling; logic verified)
extern "C" void fn_800DCEF4(PHOTO_Rec_* r, long v) {
    if (r == 0) return;
    r->sval = (short)v;
    r->flag2 = 1;
}

extern "C" long fn_800DCF50(PHOTO_Rec2_* r) {
    if (r != 0) return (long)r->sval;
    return -1;
}
