#include "mgm_mode_core.h"
// Magma packet D0571 (0x80395344-0x80396A60): a list walker (80395344), a lookup/get helper (803953B0), a
// large (3408 byte) function (80395440), the ref-counted holder helpers (ref copy, ref release, ctor with a count),
// virtual lookups through the object's vtable (80396360, 803963F8, 80396464, 803964D0), small value objects
// (ctor chain with a vptr and one value word/byte) and pool-allocated deleting destructors.
// Core mode: -O4,s with peephole and scheduling ON (include first).
// fn_80395440 is defined BEFORE the small ctors/helpers it calls (address order): a callee defined earlier in the
// file would be inlined into it. Its key/value objects are real classes with inline ctor/dtor (see below).

struct MgmCounted {                                // ref-counted object: vptr, count at +4; vslot 0 = delete(1)
    virtual void* Release(long del);
    long refs;
};

// Virtual object of the lookup helpers: slot k is the word at byte offset 8+4k of the vtable (the slots used here:
// 0x28 = v8, 0x34 = v11, 0x38 = v12). MgmRet4 has a user copy constructor so a call returning it passes a hidden
// result pointer (the caller's temp), as the original does.
struct MgmRet4 { void* p; MgmRet4(const MgmRet4& o) : p(o.p) {} MgmRet4() : p(0) {} };
struct MgmVirtObj {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7();
    virtual void* v8();
    virtual void v9(); virtual void v10();
    virtual long v11(const void* a, const void* b, long c);
    virtual MgmRet4 v12(void* a);
    virtual void v13();
    virtual void v14(const void* a);
};

extern "C" {
void fn_80025170(void* p);                         // member destructor (container)
void fn_800403C4(void* obj, void* item);           // list element action
void fn_800D196C(const char* fmt, ...);            // message/assert sink (variadic)
void fn_8003C590(void* buf, const char* fmt, ...); // format into buf (variadic)
void* fn_803F8480(void* mgr, unsigned long* key);
void* fn_80396E70(void* self, const unsigned long* v);
void* fn_80396DA0(void* self, const unsigned long* v);
void* fn_80396CD0(void* self, const unsigned long* v);
void* fn_80396C00(void* self, const unsigned long* v);
void* fn_80396B30(void* self, const unsigned long* v);
void* fn_80396A60(void* self, const unsigned long* v);
void* fn_80396990(void* self, const unsigned long* v);
void* fn_803968C0(void* self, const unsigned char* v);
void* fn_803967F0(void* self, const unsigned long* v);
void* fn_80396720(void* self, const unsigned long* v);
void* fn_80396650(void* self, const unsigned long* v);
void* fn_80396568(void* self, const unsigned long* v);
void* fn_803962F8(char* self, unsigned long a1, unsigned char b, unsigned long a3);
void* fn_803970E0(void* self, const unsigned long* v);
void* fn_803AA960(void* p);
void* fn_803AA90C(void* p);
void fn_80394E50(void* self, void* a, void* b);
void fn_80394F3C(void* self, void* a, void* b, unsigned long c);
void fn_803F3404(void* tmp, unsigned long a, unsigned long b);
void* fn_80397010(void* self, const unsigned char* p);
void* fn_80396F40(void* self, const unsigned long* p);
void fn_803EFF80(void* self, long del);            // base destructor
void* fn_80396190(char* self, unsigned long a1, unsigned long a2, unsigned long a3, unsigned char b);
long fn_80396360(char* self, long a);
long fn_803963F8(char* self, long a1, unsigned long a2);
long fn_80396464(char* self, long a1, unsigned long a2);
long fn_803964D0(char* self, long a);
void* fn_803965B0(void* self);                     // base constructor (vptr lbl_8049C9E0), returns self
void** fn_803962D8(void** dst, void** src);         // ref copy (returns dst)
void* fn_803961F8(void* self, long del);           // ref release (del>0 frees the holder)
int fn_80400FC8(void* pool, void* obj);            // pool/map contains
void fn_80400E64(void* pool, void* obj);           // pool/map release
}

extern char lbl_804A807C[];                        // list element sink object
extern char lbl_80448058[];                        // assert text
extern char lbl_804480EC[];                        // message text
extern void* lbl_8054EB40;                         // manager pointer
extern void (*lbl_8054DA1C)(void*);                // operator delete hook of Magma (called through a pointer)
extern long lbl_80551290;                          // default for an absent value
extern long lbl_80551280;                          // default for an absent value (second table)
extern char lbl_8053F3F0[], lbl_8053F3D4[], lbl_8053F3B8[], lbl_8053F39C[], lbl_8053F380[], lbl_8053F364[];
extern char lbl_80497398[], lbl_80497364[], lbl_80497330[], lbl_804972FC[], lbl_804972C8[], lbl_80497294[];
extern char lbl_8049C9E0[];
extern char lbl_8054EE20;

// 0x80395344: for each element of a table (base +0x194, stride +0x198, count +0x1A0) call the sink, then destroy
// the two member containers at +0x194 and +0x1A8
struct MgmTable80395344 {
    char* base;                                    // +0x194
    unsigned long stride;                          // +0x198
    unsigned long pad19c;
    unsigned long count;                           // +0x1A0
};
extern "C" void fn_80395344(char* self) {
    MgmTable80395344* t = (MgmTable80395344*)(self + 0x194);
    unsigned long i = 0;
    while (i < t->count) {
        fn_800403C4(lbl_804A807C, *(void**)(t->base + i * t->stride));
        i++;
    }
    fn_80025170(self + 0x194);
    fn_80025170(self + 0x1A8);
}

// 0x803953B0: if self->+0x148 is set, assert; else look the key up in the manager and build a message on miss
extern "C" void* fn_803953B0(char* self, unsigned long key) {
    void* found;
    unsigned long k;
    char sp10[0x80];
    if (*(long*)(self + 0x148) != 0) {
        fn_800D196C(lbl_80448058);
        return 0;
    }
    k = key;
    found = fn_803F8480(lbl_8054EB40, &k);
    if (found == 0) {
        fn_8003C590(sp10, lbl_804480EC, key);
        fn_800D196C(sp10);
    }
    return found;
}

// ---- fn_80395440 helpers: inline classes whose ctor/dtor are one call each, so the compiler lays the objects out
// exactly like the original (named key objects, value objects built as argument temporaries).
struct Mgm571Key {                                 // command key: ref holder, +4 code, +8 a2, +0xC byte (16 bytes)
                                                   // (code, a2): fn_80396190 form; (One, code): fn_803962F8 form (a2 = -1, byte 1)
    char b[16];
    struct One {};
    Mgm571Key(long code, long a2) { fn_80396190(b, code, a2, (unsigned long)&lbl_8054EE20, 0); }
    Mgm571Key(One, long code) { fn_803962F8(b, code, 1, (unsigned long)&lbl_8054EE20); }
    ~Mgm571Key() { fn_803961F8(b, -1); }
    const void* p() const { return b; }
};
#define MGM_VAL(Name, T, PT, ctor)                                                                           \
    struct Name {                                                                                            \
        char b[12];                                                                                          \
        Name(const T& v) { ctor(b, (PT)&v); }                                                                \
        ~Name() { fn_803EFF80(b, 0); }                                                                       \
        const void* p() const { return b; }                                                                  \
    };
MGM_VAL(Mgm571Val3, long, const unsigned long*, fn_80396E70)
MGM_VAL(Mgm571Val6, long, const unsigned long*, fn_80396DA0)
MGM_VAL(Mgm571Val19, long, const unsigned long*, fn_80396CD0)
MGM_VAL(Mgm571Val1a, long, const unsigned long*, fn_80396C00)
MGM_VAL(Mgm571Val27, long, const unsigned long*, fn_80396B30)
MGM_VAL(Mgm571Val31, long, const unsigned long*, fn_80396A60)
MGM_VAL(Mgm571Val30, long, const unsigned long*, fn_80396990)
MGM_VAL(Mgm571Val37, unsigned char, const unsigned char*, fn_803968C0)
MGM_VAL(Mgm571Val42, long, const unsigned long*, fn_803967F0)
MGM_VAL(Mgm571Val56, long, const unsigned long*, fn_80396720)
MGM_VAL(Mgm571Val6e, long, const unsigned long*, fn_80396650)
MGM_VAL(Mgm571Val72, long, const unsigned long*, fn_80396568)
MGM_VAL(Mgm571ValUL, unsigned long, const unsigned long*, fn_80396F40)      // value taken from the parameter in memory
MGM_VAL(Mgm571ValBool, unsigned char, const unsigned char*, fn_80397010)
MGM_VAL(Mgm571ValRes, long, const unsigned long*, fn_803970E0)
// the message object of the original class: virtual slot 41 (byte offset 0xac) = this function itself
struct MgmSelf {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40();
    virtual void Dispatch(unsigned long key, long code, long kind, unsigned long value, long mode);
};
struct MgmFoundSub { char pad[0xc]; char sub[1]; };   // the found object: sub-container at +0xc
static inline const unsigned char* PB(const unsigned char& x) { return &x; }

// 0x80395440: set/convert one property of the object found by `key` (the command code selects the value class and
// the virtual setter: slot 11 = set(key, value, flag), slot 14 = reset(key); mode 1 = flagged set, mode 2 = reset)
// Dispatch on the command code (3..0xFC, jump table jumptable_804968E8).
extern "C" void fn_80395440(MgmSelf* self, unsigned long key, long code, long kind,
                            unsigned long value, long mode) {
    const char* sb = lbl_80448058;                 // message table base (hoisted: r29)
    char kA1[16];                                  // key of the 0x4d lookup: declared first = the top key stack slot (0x310)
    MgmVirtObj* found = (MgmVirtObj*)fn_803953B0((char*)self, key);
    if (found == 0) return;
    switch (code) {
    case 0x3: case 0x4: {                          // 0x803954A4
        Mgm571Key A(code, -1);
        found->v11(A.p(), Mgm571Val3(value).p(), 0);
        break;
    }
    case 0x6: {                                    // 0x8039550C
        Mgm571Key A(code, -1);
        found->v11(A.p(), Mgm571Val6(value).p(), 0);
        break;
    }
    case 0x19: {                                   // 0x80395574
        Mgm571Key A(code, -1);
        found->v11(A.p(), Mgm571Val19(value).p(), 0);
        break;
    }
    case 0x1a: {                                   // 0x803955DC
        Mgm571Key A(code, -1);
        found->v11(A.p(), Mgm571Val1a(value).p(), 0);
        break;
    }
    case 0x27: {                                   // 0x80395644
        Mgm571Key A(code, -1);
        found->v11(A.p(), Mgm571Val27(value).p(), 0);
        break;
    }
    case 0x31: {                                   // 0x803956AC
        Mgm571Key A(code, -1);
        found->v11(A.p(), Mgm571Val31(value).p(), 0);
        break;
    }
    case 0x30: {                                   // 0x80395714
        Mgm571Key A(code, -1);
        found->v11(A.p(), Mgm571Val30(value).p(), 0);
        break;
    }
    case 0x37: {                                   // 0x8039577C (byte value)
        Mgm571Key A(code, -1);
        found->v11(A.p(), Mgm571Val37(value).p(), 0);
        break;
    }
    case 0x42: {                                   // 0x803957E4
        Mgm571Key A(code, -1);
        found->v11(A.p(), Mgm571Val42(value).p(), 0);
        break;
    }
    case 0x56: case 0x58: case 0x5a: case 0x5c: case 0x5e: case 0x60: case 0x62: case 0x64: {   // 0x8039584C
        Mgm571Key A(code, -1);
        found->v11(A.p(), Mgm571Val56(value).p(), 0);
        break;
    }
    case 0x6e: {                                   // 0x803958B4
        Mgm571Key A(code, -1);
        found->v11(A.p(), Mgm571Val6e(value).p(), 0);
        break;
    }
    case 0x72: {                                   // 0x8039591C
        Mgm571Key A(code, -1);
        found->v11(A.p(), Mgm571Val72(value).p(), 0);
        break;
    }
    case 0x4d: {                                   // 0x80395984: redirect to the object found by key 0x55, else common
        long r;
        fn_803962F8(kA1, 0x55, 1, (unsigned long)&lbl_8054EE20);
        r = fn_803964D0((char*)found, (long)kA1);
        fn_803961F8(kA1, -1);
        if ((unsigned long)r != (unsigned long)lbl_80551280) {
            Mgm571Key A2(0x4d, -1);
            fn_80396464((char*)r, (long)A2.p(), (unsigned long)&value);
            break;
        }
    }
    /* fall through */
    case 0x17: case 0x1b: case 0x1d: case 0x1e: case 0x28: case 0x41: case 0x46: case 0x48:
    case 0x4c: case 0x6b: case 0x6c: {             // 0x803959F8
        Mgm571Key A(code, -1);
        fn_80396464((char*)found, (long)A.p(), (unsigned long)&value);
        break;
    }
    case 0x25: case 0x33: case 0x34: case 0x36: {  // 0x80395A30 (mode dispatch)
        if (mode == 1) {
            Mgm571Key A(code, -1);
            Mgm571ValUL B(value);
            found->v11(A.p(), B.p(), 1);
        } else if (mode == 2) {
            Mgm571Key A(code, -1);
            found->v14(A.p());
        } else {
            Mgm571Key A(code, -1);
            fn_80396464((char*)found, (long)A.p(), (unsigned long)&value);
        }
        break;
    }
    case 0x16: case 0x38: case 0x51: case 0x52: case 0x53: case 0x54: case 0x55: case 0x57:
    case 0x59: case 0x5d: case 0x5f: case 0x61: case 0x63: case 0x6a: case 0x6d: {   // 0x80395B18
        char buf[0x80];
        fn_8003C590(buf, sb + 0xdc, key, code);
        fn_800D196C(buf);
        break;
    }
    case 0xfa: case 0xfb: {                        // 0x80395B40
        MgmFoundSub* fs = (MgmFoundSub*)found;     // sub-container at +0xc (not folded into one address temp)
        char* r28 = (char*)fn_803AA960(fs->sub);
        char* r4 = (char*)fn_803AA90C(fs->sub);
        if (r28 != 0 && r4 != 0) {
            if (code == 0xfa) {
                fn_80394E50(self, r4, r28);
            } else if (code == 0xfb) {
                fn_80394F3C(self, r4, r28, value);
            }
        } else {
            fn_800D196C(sb + 0x140);
        }
        break;
    }
    case 0x4e: {                                   // 0x80395BAC: redirect to the object found by key 0x55, else common
        long r;
        {
            Mgm571Key A1(Mgm571Key::One(), 0x55);
            r = fn_803964D0((char*)found, (long)A1.p());
        }
        if ((unsigned long)r != (unsigned long)lbl_80551280) {
            Mgm571Key A2(0x4e, -1);
            fn_803963F8((char*)r, (long)A2.p(), (unsigned long)PB(value != 0));
            break;
        }
    }
    /* fall through */
    case 0x5: case 0x7: case 0x8: case 0xb: case 0x1c: case 0x29: case 0x2a: case 0x2b: case 0x2c:
    case 0x2d: case 0x2e: case 0x2f: case 0x39: case 0x3b: case 0x3d: case 0x43: case 0x44:
    case 0x45: case 0x4b: case 0x4f: case 0x65: case 0x70: case 0x71: case 0x73: {   // 0x80395C30
        Mgm571Key A(code, -1);
        fn_803963F8((char*)found, (long)A.p(), (unsigned long)PB(value != 0));
        break;
    }
    case 0x9: case 0xa: {                          // 0x80395C78 (boolean value)
        if (mode == 1) {
            Mgm571Key A(Mgm571Key::One(), code);
            Mgm571ValBool B(value != 0);
            found->v11(A.p(), B.p(), 1);
        } else if (mode == 2) {
            Mgm571Key A(Mgm571Key::One(), code);
            found->v14(A.p());
        } else {
            Mgm571Key A(Mgm571Key::One(), code);
            fn_803963F8((char*)found, (long)A.p(), (unsigned long)PB(value != 0));
        }
        break;
    }
    case 0x14: case 0x20: case 0x21: case 0x24: case 0x66: {   // 0x80395D74
        if ((unsigned long)(kind - 0xb) <= 1) {
            if (code != 0x66) {
                if (mode == 1) {
                    Mgm571Key A(code, kind);
                    Mgm571ValUL B(value);
                    found->v11(A.p(), B.p(), 1);
                } else if (mode == 2) {
                    Mgm571Key A(code, kind);
                    found->v14(A.p());
                } else {
                    Mgm571Key A(code, kind);
                    fn_80396464((char*)found, (long)A.p(), (unsigned long)&value);
                }
            } else {                               // 0x80395E70
                Mgm571Key A(code, kind);
                fn_80396464((char*)found, (long)A.p(), (unsigned long)&value);
            }
        } else {                                   // 0x80395EA8
            char buf[0x80];
            fn_8003C590(buf, sb + 0x190, key, code, kind);
            fn_800D196C(buf);
        }
        break;
    }
    case 0xfc: {                                   // 0x80395ED4: four self-dispatched calls (slot 41)
        self->Dispatch(key, 0xf, kind, value, mode);
        self->Dispatch(key, 0x10, kind, value, mode);
        self->Dispatch(key, 0x11, kind, value, mode);
        self->Dispatch(key, 0x12, kind, value, mode);
        break;
    }
    case 0xe: case 0xf: case 0x10: case 0x11: case 0x12: case 0x13: case 0x26: {   // 0x80395F78
        long res = -1;
        {
            Mgm571Key A(code, 0xa);
            res = fn_80396360((char*)found, (long)A.p());
        }
        switch (kind) {
        case 6: ((unsigned char*)&res)[3] = (unsigned char)value; break;
        case 8: ((unsigned char*)&res)[1] = (unsigned char)value; break;
        case 7: ((unsigned char*)&res)[2] = (unsigned char)value; break;
        case 9: ((unsigned char*)&res)[0] = (unsigned char)value; break;
        case 10: res = (long)value; break;
        default: {
            char buf[0x80];
            fn_8003C590(buf, sb + 0x208, key, code, kind);
            fn_800D196C(buf);
            return;
        }
        }
        if (mode == 1) {
            Mgm571Key A(code, -1);
            Mgm571ValRes B(res);
            found->v11(A.p(), B.p(), 1);
        } else if (mode == 2) {
            Mgm571Key A(code, -1);
            found->v14(A.p());
        } else {
            Mgm571Key A(code, -1);
            found->v11(A.p(), Mgm571ValRes(res).p(), 0);
        }
        break;
    }
    case 0xd:
        break;
    default: {                                     // 0x80396158
        char buf[0x80];
        fn_8003C590(buf, sb + 0x288, key, code);
        fn_800D196C(buf);
        break;
    }
    }
}

// 0x80396190: a1 = +4, a2 = +8, b = +0xC; the held ref is replaced by a ref built from a3 (wrapped in a temp)
extern "C" void* fn_80396190(char* self, unsigned long a1, unsigned long a2, unsigned long a3, unsigned char b) {
    void* sp8;
    fn_803F3404(&sp8, a1, a3);
    fn_803962D8((void**)self, (void**)&sp8);
    fn_803961F8(&sp8, -1);
    *(unsigned long*)(self + 4) = a1;
    *(unsigned long*)(self + 8) = a2;
    *(unsigned char*)(self + 0xC) = b;
    return self;
}

// 0x803961F8: release a ref-counted holder (self->p): decrement, or delete when the count is at most 1;
// del > 0 frees self through the delete hook
extern "C" void* fn_803961F8(void* self, long del) {
    if (self) {
        MgmCounted* p = *(MgmCounted**)self;
        if (p) {
            if (p->refs <= 1) {
                if (p) p->Release(1);
            } else {
                p->refs = p->refs - 1;
            }
        }
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8039628C: deleting destructor of a class without base (del > 0 frees)
extern "C" void* fn_8039628C(char* self, long del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803962D8: copy a holder: dst->p = src->p, count the new reference (returns dst)
extern "C" void** fn_803962D8(void** dst, void** src) {
    MgmCounted* p = (MgmCounted*)*src;
    *dst = p;
    if (p != 0) {
        p->refs = p->refs + 1;
    }
    return dst;
}

// 0x803962F8: temp from a3 (wrapped), release it; store a1 at +4, -1 at +8 and the byte at +0xC
extern "C" void* fn_803962F8(char* self, unsigned long a1, unsigned char b, unsigned long a3) {
    void* sp8;
    fn_803F3404(&sp8, a1, a3);
    fn_803962D8((void**)self, (void**)&sp8);
    fn_803961F8(&sp8, -1);
    *(unsigned long*)(self + 4) = a1;
    *(long*)(self + 8) = -1;
    *(unsigned char*)(self + 0xC) = b;
    return self;
}

// 0x80396360: tmp = self->vfn12(a); result = tmp ? *tmp->vfn8() : lbl_80551290
// (the null test reads the holder word separately from the later use: volatile read keeps the two loads apart)
extern "C" long fn_80396360(char* self, long a) {
    MgmRet4 tmp = ((MgmVirtObj*)self)->v12((void*)a);
    void* volatile* pp = (void* volatile*)&tmp.p;
    void* r;
    long res;
    if (*pp != 0) {
        r = ((MgmVirtObj*)tmp.p)->v8();
        if (r == 0) {
            res = lbl_80551290;
        } else {
            res = *(long*)r;
        }
        fn_803961F8(&tmp, -1);
        return res;
    }
    fn_803961F8(&tmp, -1);
    return lbl_80551290;
}

// 0x803963F8: tmp from a2 (fn_80397010); r = self->v11(a1, &tmp, 0); destroy tmp
extern "C" long fn_803963F8(char* self, long a1, unsigned long a2) {
    Mgm571ValBool tmp(*(const unsigned char*)a2);
    return ((MgmVirtObj*)self)->v11((const void*)a1, tmp.p(), 0);
}

// 0x80396464: as 803963F8 with fn_80396F40 for the temp
extern "C" long fn_80396464(char* self, long a1, unsigned long a2) {
    Mgm571ValUL tmp(*(const unsigned long*)a2);
    return ((MgmVirtObj*)self)->v11((const void*)a1, tmp.p(), 0);
}

// 0x803964D0: as 80396360 with the second default lbl_80551280
extern "C" long fn_803964D0(char* self, long a) {
    MgmRet4 tmp = ((MgmVirtObj*)self)->v12((void*)a);
    void* volatile* pp = (void* volatile*)&tmp.p;
    void* r;
    long res;
    if (*pp != 0) {
        r = ((MgmVirtObj*)tmp.p)->v8();
        if (r == 0) {
            res = lbl_80551280;
        } else {
            res = *(long*)r;
        }
        fn_803961F8(&tmp, -1);
        return res;
    }
    fn_803961F8(&tmp, -1);
    return lbl_80551280;
}

// 0x80396568: value object from *v (4 bytes), vptr lbl_80497398
extern "C" void* fn_80396568(void* self, const unsigned long* v) {
    fn_803965B0(self);
    unsigned long t = *v;
    *(void**)self = lbl_80497398;
    ((unsigned long*)self)[2] = t;
    return self;
}

// 0x803965B0: base object, vptr lbl_8049C9E0, +4 = 0
#pragma dont_inline on
extern "C" void* fn_803965B0(void* self) {
    ((unsigned long*)self)[1] = 0;
    ((void**)self)[0] = lbl_8049C9E0;
    return self;
}
#pragma dont_inline off

// 0x803965C8: pool-allocated deleting destructor (pool lbl_8053F3F0)
extern "C" void* fn_803965C8(char* self, long del) {
    if (self != 0) {
        fn_803EFF80(self, 0);
        if (del > 0 && self != 0) {
            if (fn_80400FC8(lbl_8053F3F0, self) != 0) {
                fn_80400E64(lbl_8053F3F0, self);
            } else {
                lbl_8054DA1C(self);
            }
        }
    }
    return self;
}

// 0x80396650: value object from *v, vptr lbl_80497364
extern "C" void* fn_80396650(void* self, const unsigned long* v) {
    fn_803965B0(self);
    unsigned long t = *v;
    *(void**)self = lbl_80497364;
    ((unsigned long*)self)[2] = t;
    return self;
}

// 0x80396698: pool-allocated deleting destructor (pool lbl_8053F3D4)
extern "C" void* fn_80396698(char* self, long del) {
    if (self != 0) {
        fn_803EFF80(self, 0);
        if (del > 0 && self != 0) {
            if (fn_80400FC8(lbl_8053F3D4, self) != 0) {
                fn_80400E64(lbl_8053F3D4, self);
            } else {
                lbl_8054DA1C(self);
            }
        }
    }
    return self;
}

// 0x80396720: value object from *v, vptr lbl_80497330
extern "C" void* fn_80396720(void* self, const unsigned long* v) {
    fn_803965B0(self);
    unsigned long t = *v;
    *(void**)self = lbl_80497330;
    ((unsigned long*)self)[2] = t;
    return self;
}

// 0x80396768: pool-allocated deleting destructor (pool lbl_8053F3B8)
extern "C" void* fn_80396768(char* self, long del) {
    if (self != 0) {
        fn_803EFF80(self, 0);
        if (del > 0 && self != 0) {
            if (fn_80400FC8(lbl_8053F3B8, self) != 0) {
                fn_80400E64(lbl_8053F3B8, self);
            } else {
                lbl_8054DA1C(self);
            }
        }
    }
    return self;
}

// 0x803967F0: value object from *v, vptr lbl_804972FC
extern "C" void* fn_803967F0(void* self, const unsigned long* v) {
    fn_803965B0(self);
    unsigned long t = *v;
    *(void**)self = lbl_804972FC;
    ((unsigned long*)self)[2] = t;
    return self;
}

// 0x80396838: pool-allocated deleting destructor (pool lbl_8053F39C)
extern "C" void* fn_80396838(char* self, long del) {
    if (self != 0) {
        fn_803EFF80(self, 0);
        if (del > 0 && self != 0) {
            if (fn_80400FC8(lbl_8053F39C, self) != 0) {
                fn_80400E64(lbl_8053F39C, self);
            } else {
                lbl_8054DA1C(self);
            }
        }
    }
    return self;
}

// 0x803968C0: byte value object from *v, vptr lbl_804972C8
extern "C" void* fn_803968C0(void* self, const unsigned char* v) {
    fn_803965B0(self);
    unsigned char t = *v;
    *(void**)self = lbl_804972C8;
    ((unsigned char*)self)[8] = t;
    return self;
}

// 0x80396908: pool-allocated deleting destructor (pool lbl_8053F380)
extern "C" void* fn_80396908(char* self, long del) {
    if (self != 0) {
        fn_803EFF80(self, 0);
        if (del > 0 && self != 0) {
            if (fn_80400FC8(lbl_8053F380, self) != 0) {
                fn_80400E64(lbl_8053F380, self);
            } else {
                lbl_8054DA1C(self);
            }
        }
    }
    return self;
}

// 0x80396990: value object from *v, vptr lbl_80497294
extern "C" void* fn_80396990(void* self, const unsigned long* v) {
    fn_803965B0(self);
    unsigned long t = *v;
    *(void**)self = lbl_80497294;
    ((unsigned long*)self)[2] = t;
    return self;
}

// 0x803969D8: pool-allocated deleting destructor (pool lbl_8053F364)
extern "C" void* fn_803969D8(char* self, long del) {
    if (self != 0) {
        fn_803EFF80(self, 0);
        if (del > 0 && self != 0) {
            if (fn_80400FC8(lbl_8053F364, self) != 0) {
                fn_80400E64(lbl_8053F364, self);
            } else {
                lbl_8054DA1C(self);
            }
        }
    }
    return self;
}
