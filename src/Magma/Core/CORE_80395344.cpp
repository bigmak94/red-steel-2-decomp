#include "mgm_mode_core.h"
// Magma packet D0571 (0x80395344-0x80396A60): a list walker (80395344), a lookup/get helper (803953B0), a
// large (3408 byte) function (80395440), the ref-counted holder helpers (ref copy, ref release, ctor with a count),
// virtual lookups through the object's vtable (80396360, 803963F8, 80396464, 803964D0), small value objects
// (ctor chain with a vptr and one value word/byte) and pool-allocated deleting destructors.
// Core mode: -O4,s with peephole and scheduling ON (include first).
// Virtual slot: the word at byte offset off of the vtable (vptr = first word of the object).
#define MGM_VSLOT(obj, off) (((void**)*(void***)(obj))[(off) / 4])

struct MgmCounted {                                // ref-counted object: vptr, count at +4; vslot 0 = delete(1)
    void** vt;
    long refs;
};

struct MgmValObj {                                 // derived value object: vptr, +4 word, +8 value
    void* vt;
    unsigned long w4;
    unsigned long w8;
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
    virtual long v11(long a, void* b, long c);
    virtual MgmRet4 v12(void* a);
    virtual void v13();
    virtual void v14(void* a);
};

extern "C" {
void fn_80025170(void* p);                         // member destructor (container)
void fn_800403C4(void* obj, void* item);           // list element action
void fn_800D196C(const char* fmt, ...);            // message/assert sink (variadic)
void fn_8003C590(void* buf, const char* fmt, ...); // format into buf (variadic)
void* fn_803F8480(void* mgr, unsigned long* key);
void fn_80396E70(void* self, void* v);
void fn_80396DA0(void* self, void* v);
void fn_80396CD0(void* self, void* v);
void fn_80396C00(void* self, void* v);
void fn_80396B30(void* self, void* v);
void fn_80396A60(void* self, void* v);
void* fn_80396990(void* self, unsigned long* v);
void* fn_803968C0(char* self, unsigned char* v);
void* fn_803967F0(void* self, unsigned long* v);
void* fn_80396720(void* self, unsigned long* v);
void* fn_80396650(void* self, unsigned long* v);
void* fn_80396568(void* self, unsigned long* v);
void* fn_803962F8(char* self, unsigned long a1, unsigned char b, unsigned long a3);
void fn_803970E0(void* self, void* v);
void* fn_803AA960(void* p);
void* fn_803AA90C(void* p);
void fn_80394E50(void* self, void* a, void* b);
void fn_80394F3C(void* self, void* a, void* b, unsigned long c);
void fn_803F3404(void* tmp, unsigned long a, unsigned long b);
void fn_80397010(void* self, void* p);
void fn_80396F40(void* self, void* p);
void fn_803EFF80(void* self, long del);            // base destructor
void fn_803965B0(void* self);                      // base constructor (vptr lbl_8049C9E0)
void fn_803962D8(void** dst, void** src);          // ref copy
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
// NONMATCHING: 99.7% refs<=1 branch layout, register of the vtable load
extern "C" void* fn_803961F8(void* self, long del) {
    if (self) {
        MgmCounted* p = *(MgmCounted**)self;
        if (p) {
            if (p->refs <= 1) {
                if (p) ((void (*)(void*, long))MGM_VSLOT(p, 8))(p, 1);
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

// 0x803962D8: copy a holder: dst->p = src->p, count the new reference
// NONMATCHING: 95.6% register choice for the source pointer temp
extern "C" void fn_803962D8(void** dst, void** src) {
    MgmCounted* p = (MgmCounted*)*src;
    *dst = p;
    if (p != 0) {
        p->refs = p->refs + 1;
    }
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
// NONMATCHING: 96.7% register order of the tmp.p null test
extern "C" long fn_80396360(char* self, long a) {
    MgmRet4 tmp = ((MgmVirtObj*)self)->v12((void*)a);
    void* r;
    long res;
    if (tmp.p != 0) {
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

// 0x803963F8: tmp from a2 (fn_80397010); r = self->vfn13(a1, &tmp, 0); destroy tmp
// NONMATCHING: 99.4% register choice for the temp object
extern "C" long fn_803963F8(char* self, long a1, unsigned long a2) {
    char sp8[0x18];
    long r;
    fn_80397010(sp8, (void*)a2);
    r = ((long (*)(void*, long, void*, long))MGM_VSLOT(self, 0x34))(self, a1, sp8, 0);
    fn_803EFF80(sp8, 0);
    return r;
}

// 0x80396464: as 803963F8 with fn_80396F40 for the temp
// NONMATCHING: 99.4% register choice for the temp object
extern "C" long fn_80396464(char* self, long a1, unsigned long a2) {
    char sp8[0x18];
    long r;
    fn_80396F40(sp8, (void*)a2);
    r = ((long (*)(void*, long, void*, long))MGM_VSLOT(self, 0x34))(self, a1, sp8, 0);
    fn_803EFF80(sp8, 0);
    return r;
}

// 0x803964D0: as 80396360 with the second default lbl_80551280
// NONMATCHING: 96.7% register order of the tmp.p null test
extern "C" long fn_803964D0(char* self, long a) {
    MgmRet4 tmp = ((MgmVirtObj*)self)->v12((void*)a);
    void* r;
    long res;
    if (tmp.p != 0) {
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
// NONMATCHING: 96.8% vptr store register (lis r3 vs r4)
extern "C" void* fn_80396568(void* selfp, unsigned long* v) {
    MgmValObj* self = (MgmValObj*)selfp;
    fn_803965B0(self);
    unsigned long t = *v;
    self->vt = lbl_80497398;
    self->w8 = t;
    return self;
}

// 0x803965B0: base object, vptr lbl_8049C9E0, +4 = 0
#pragma dont_inline on
extern "C" void fn_803965B0(void* self) {
    ((unsigned long*)self)[1] = 0;
    ((void**)self)[0] = lbl_8049C9E0;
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
// NONMATCHING: 96.8% vptr store register (lis r3 vs r4)
extern "C" void* fn_80396650(void* selfp, unsigned long* v) {
    MgmValObj* self = (MgmValObj*)selfp;
    fn_803965B0(self);
    unsigned long t = *v;
    self->vt = lbl_80497364;
    self->w8 = t;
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
// NONMATCHING: 96.8% vptr store register (lis r3 vs r4)
extern "C" void* fn_80396720(void* selfp, unsigned long* v) {
    MgmValObj* self = (MgmValObj*)selfp;
    fn_803965B0(self);
    unsigned long t = *v;
    self->vt = lbl_80497330;
    self->w8 = t;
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
// NONMATCHING: 96.8% vptr store register (lis r3 vs r4)
extern "C" void* fn_803967F0(void* selfp, unsigned long* v) {
    MgmValObj* self = (MgmValObj*)selfp;
    fn_803965B0(self);
    unsigned long t = *v;
    self->vt = lbl_804972FC;
    self->w8 = t;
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

#pragma dont_inline on
// 0x803968C0: byte value object from *v, vptr lbl_804972C8
// NONMATCHING: 76.9% byte value object: store order and vptr register
extern "C" void* fn_803968C0(char* self, unsigned char* v) {
    fn_803965B0(self);
    unsigned char t = *v;
    *(void**)self = lbl_804972C8;
    *(unsigned char*)(self + 8) = t;
    return self;
}
#pragma dont_inline off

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
// NONMATCHING: 96.8% vptr store register (lis r3 vs r4)
extern "C" void* fn_80396990(void* selfp, unsigned long* v) {
    MgmValObj* self = (MgmValObj*)selfp;
    fn_803965B0(self);
    unsigned long t = *v;
    self->vt = lbl_80497294;
    self->w8 = t;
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

// Dispatch on the command code (3..0xFC, jump table jumptable_804968E8). Every case builds a command object A with
// fn_80396190 (code, a2, lbl_8054EE20, 0), converts the value (word or byte) into an argument object B and calls the
// found object's slot 11 (or slot 14 for mode 2), then destroys B and releases A. Blocks shared by several codes are
// written out per code (the original tail blocks are reused by fall-through).
// NONMATCHING: 76.7% case logic written out; the frame is 0x70 bytes larger (0x5b0 vs 0x540), code/mode/message-base registers differ (r29/r30/r28 vs r30/r28/r29), 4-byte value temps placed differently
extern "C" void fn_80395440(char* self, unsigned long key, unsigned long code, unsigned long kind,
                            unsigned long value, unsigned long mode) {
    const char* sb = lbl_80448058;                 // hoisted address of the message table (r29 in the original)
    MgmVirtObj* found = (MgmVirtObj*)fn_803953B0(self, key);
    if (found == 0) return;
    switch (code) {
    case 0x3:
    case 0x4: {                                    // 0x803954A4
        char A[16]; MgmValObj B;
        fn_80396190(A, code, -1, (unsigned long)&lbl_8054EE20, 0);
        unsigned long v = value;
        fn_80396E70(&B, &v);
        found->v11((long)A, &B, 0);
        fn_803EFF80(&B, 0);
        fn_803961F8(A, -1);
        break;
    }
    case 0x6: {                                    // 0x8039550C
        char A[16]; MgmValObj B;
        fn_80396190(A, code, -1, (unsigned long)&lbl_8054EE20, 0);
        unsigned long v = value;
        fn_80396DA0(&B, &v);
        found->v11((long)A, &B, 0);
        fn_803EFF80(&B, 0);
        fn_803961F8(A, -1);
        break;
    }
    case 0x19: {                                   // 0x80395574
        char A[16]; MgmValObj B;
        fn_80396190(A, code, -1, (unsigned long)&lbl_8054EE20, 0);
        unsigned long v = value;
        fn_80396CD0(&B, &v);
        found->v11((long)A, &B, 0);
        fn_803EFF80(&B, 0);
        fn_803961F8(A, -1);
        break;
    }
    case 0x1a: {                                   // 0x803955DC
        char A[16]; MgmValObj B;
        fn_80396190(A, code, -1, (unsigned long)&lbl_8054EE20, 0);
        unsigned long v = value;
        fn_80396C00(&B, &v);
        found->v11((long)A, &B, 0);
        fn_803EFF80(&B, 0);
        fn_803961F8(A, -1);
        break;
    }
    case 0x27: {                                   // 0x80395644
        char A[16]; MgmValObj B;
        fn_80396190(A, code, -1, (unsigned long)&lbl_8054EE20, 0);
        unsigned long v = value;
        fn_80396B30(&B, &v);
        found->v11((long)A, &B, 0);
        fn_803EFF80(&B, 0);
        fn_803961F8(A, -1);
        break;
    }
    case 0x31: {                                   // 0x803956AC
        char A[16]; MgmValObj B;
        fn_80396190(A, code, -1, (unsigned long)&lbl_8054EE20, 0);
        unsigned long v = value;
        fn_80396A60(&B, &v);
        found->v11((long)A, &B, 0);
        fn_803EFF80(&B, 0);
        fn_803961F8(A, -1);
        break;
    }
    case 0x30: {                                   // 0x80395714
        char A[16]; MgmValObj B;
        fn_80396190(A, code, -1, (unsigned long)&lbl_8054EE20, 0);
        unsigned long v = value;
        fn_80396990(&B, &v);
        found->v11((long)A, &B, 0);
        fn_803EFF80(&B, 0);
        fn_803961F8(A, -1);
        break;
    }
    case 0x37: {                                   // 0x8039577C (byte value)
        char A[16]; MgmValObj B;
        fn_80396190(A, code, -1, (unsigned long)&lbl_8054EE20, 0);
        unsigned char v = (unsigned char)value;
        fn_803968C0((char*)&B, &v);
        found->v11((long)A, &B, 0);
        fn_803EFF80(&B, 0);
        fn_803961F8(A, -1);
        break;
    }
    case 0x42: {                                   // 0x803957E4
        char A[16]; MgmValObj B;
        fn_80396190(A, code, -1, (unsigned long)&lbl_8054EE20, 0);
        unsigned long v = value;
        fn_803967F0(&B, &v);
        found->v11((long)A, &B, 0);
        fn_803EFF80(&B, 0);
        fn_803961F8(A, -1);
        break;
    }
    case 0x56: case 0x58: case 0x5a: case 0x5c: case 0x5e: case 0x60: case 0x62: case 0x64: {   // 0x8039584C
        char A[16]; MgmValObj B;
        fn_80396190(A, code, -1, (unsigned long)&lbl_8054EE20, 0);
        unsigned long v = value;
        fn_80396720(&B, &v);
        found->v11((long)A, &B, 0);
        fn_803EFF80(&B, 0);
        fn_803961F8(A, -1);
        break;
    }
    case 0x6e: {                                   // 0x803958B4
        char A[16]; MgmValObj B;
        fn_80396190(A, code, -1, (unsigned long)&lbl_8054EE20, 0);
        unsigned long v = value;
        fn_80396650(&B, &v);
        found->v11((long)A, &B, 0);
        fn_803EFF80(&B, 0);
        fn_803961F8(A, -1);
        break;
    }
    case 0x72: {                                   // 0x8039591C
        char A[16]; MgmValObj B;
        fn_80396190(A, code, -1, (unsigned long)&lbl_8054EE20, 0);
        unsigned long v = value;
        fn_80396568(&B, &v);
        found->v11((long)A, &B, 0);
        fn_803EFF80(&B, 0);
        fn_803961F8(A, -1);
        break;
    }
    case 0x4d: {                                   // 0x80395984
        char A[16]; char A2[16]; long r;
        fn_803962F8(A, 0x55, 1, (unsigned long)&lbl_8054EE20);
        r = fn_803964D0((char*)found, (long)A);
        fn_803961F8(A, -1);
        if ((unsigned long)r != (unsigned long)lbl_80551280) {
            fn_80396190(A2, code, -1, (unsigned long)&lbl_8054EE20, 0);
            fn_80396464((char*)r, (long)A2, (long)&value);
            fn_803961F8(A2, -1);
            break;
        }
        fn_80396190(A2, code, -1, (unsigned long)&lbl_8054EE20, 0);
        fn_80396464((char*)found, (long)A2, (long)&value);
        fn_803961F8(A2, -1);
        break;
    }
    case 0x17: case 0x1b: case 0x1d: case 0x1e: case 0x28: case 0x41: case 0x46: case 0x48:
    case 0x4c: case 0x6b: case 0x6c: {             // 0x803959F8
        char A[16];
        fn_80396190(A, code, -1, (unsigned long)&lbl_8054EE20, 0);
        fn_80396464((char*)found, (long)A, (long)&value);
        fn_803961F8(A, -1);
        break;
    }
    case 0x25: case 0x33: case 0x34: case 0x36: {  // 0x80395A30 (mode dispatch)
        char A[16]; MgmValObj B;
        if (mode == 1) {
            fn_80396190(A, code, -1, (unsigned long)&lbl_8054EE20, 0);
            fn_80396F40(&B, &value);
            found->v11((long)A, &B, 1);
            fn_803EFF80(&B, 0);
            fn_803961F8(A, -1);
        } else if (mode == 2) {
            fn_80396190(A, code, -1, (unsigned long)&lbl_8054EE20, 0);
            found->v14(A);
            fn_803961F8(A, -1);
        } else {
            fn_80396190(A, code, -1, (unsigned long)&lbl_8054EE20, 0);
            fn_80396464((char*)found, (long)A, (long)&value);
            fn_803961F8(A, -1);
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
        char* r28 = (char*)fn_803AA960((char*)found + 0xc);
        char* r4 = (char*)fn_803AA90C((char*)found + 0xc);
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
    case 0x5: case 0x7: case 0x8: case 0xb: case 0x1c: case 0x29: case 0x2a: case 0x2b: case 0x2c:
    case 0x2d: case 0x2e: case 0x2f: case 0x39: case 0x3b: case 0x3d: case 0x43: case 0x44:
    case 0x45: case 0x4b: case 0x4f: case 0x65: case 0x70: case 0x71: case 0x73: {   // 0x80395C30
        char A[16]; unsigned char flag = (unsigned char)(value != 0);
        fn_80396190(A, code, -1, (unsigned long)&lbl_8054EE20, 0);
        fn_803963F8((char*)found, (long)A, (long)&flag);
        fn_803961F8(A, -1);
        break;
    }
    case 0x4e: {                                   // 0x80395BAC
        char A1[16]; char A[16]; long r28;
        fn_803962F8(A1, 0x55, 1, (unsigned long)&lbl_8054EE20);
        r28 = fn_803964D0((char*)found, (long)A1);
        fn_803961F8(A1, -1);
        if ((unsigned long)r28 != (unsigned long)lbl_80551280) {
            unsigned char flag = (unsigned char)(value != 0);
            fn_80396190(A, code, -1, (unsigned long)&lbl_8054EE20, 0);
            fn_803963F8((char*)r28, (long)A, (long)&flag);
            fn_803961F8(A, -1);
            break;
        }
        {
            unsigned char flag = (unsigned char)(value != 0);
            fn_80396190(A, code, -1, (unsigned long)&lbl_8054EE20, 0);
            fn_803963F8((char*)found, (long)A, (long)&flag);
            fn_803961F8(A, -1);
        }
        break;
    }
    case 0x9: case 0xa: {                          // 0x80395C78 (byte flag from value)
        char A[16]; MgmValObj B; unsigned char flag = (unsigned char)(value != 0);
        if (mode == 1) {
            fn_803962F8(A, code, 1, (unsigned long)&lbl_8054EE20);
            fn_80397010(&B, &flag);
            found->v11((long)A, &B, 1);
            fn_803EFF80(&B, 0);
            fn_803961F8(A, -1);
        } else if (mode == 2) {
            fn_803962F8(A, code, 1, (unsigned long)&lbl_8054EE20);
            found->v14(A);
            fn_803961F8(A, -1);
        } else {
            fn_803962F8(A, code, 1, (unsigned long)&lbl_8054EE20);
            fn_803963F8((char*)found, (long)A, (long)&flag);
            fn_803961F8(A, -1);
        }
        break;
    }
    case 0x14: case 0x20: case 0x21: case 0x24: case 0x66: {   // 0x80395D74
        char A[16]; MgmValObj B;
        if (kind - 0xb > 1) {                      // 0x80395EA8
            char buf[0x80];
            fn_8003C590(buf, sb + 0x190, key, code, kind);
            fn_800D196C(buf);
            break;
        }
        if (code == 0x66) {                        // 0x80395E70
            fn_80396190(A, code, kind, (unsigned long)&lbl_8054EE20, 0);
            fn_80396464((char*)found, (long)A, (long)&value);
            fn_803961F8(A, -1);
            break;
        }
        if (mode == 1) {
            fn_80396190(A, code, kind, (unsigned long)&lbl_8054EE20, 0);
            fn_80396F40(&B, &value);
            found->v11((long)A, &B, 1);
            fn_803EFF80(&B, 0);
            fn_803961F8(A, -1);
        } else if (mode == 2) {
            fn_80396190(A, code, kind, (unsigned long)&lbl_8054EE20, 0);
            found->v14(A);
            fn_803961F8(A, -1);
        } else {
            fn_80396190(A, code, kind, (unsigned long)&lbl_8054EE20, 0);
            fn_80396464((char*)found, (long)A, (long)&value);
            fn_803961F8(A, -1);
        }
        break;
    }
    case 0xfc: {                                   // 0x80395ED4: four self-dispatched calls (slot 41)
        ((void (*)(void*, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long))
            MGM_VSLOT(self, 0xac))(self, key, 0xf, kind, value, mode);
        ((void (*)(void*, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long))
            MGM_VSLOT(self, 0xac))(self, key, 0x10, kind, value, mode);
        ((void (*)(void*, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long))
            MGM_VSLOT(self, 0xac))(self, key, 0x11, kind, value, mode);
        ((void (*)(void*, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long))
            MGM_VSLOT(self, 0xac))(self, key, 0x12, kind, value, mode);
        break;
    }
    case 0xe: case 0xf: case 0x10: case 0x11: case 0x12: case 0x13: case 0x26: {   // 0x80395F78
        char A[16]; MgmValObj B; long res;
        res = -1;
        fn_80396190(A, code, 0xa, (unsigned long)&lbl_8054EE20, 0);
        res = fn_80396360((char*)found, (long)A);
        fn_803961F8(A, -1);
        if (kind == 6) {
            ((unsigned char*)&res)[3] = (unsigned char)value;
        } else if (kind == 8) {
            ((unsigned char*)&res)[1] = (unsigned char)value;
        } else if (kind == 7) {
            ((unsigned char*)&res)[2] = (unsigned char)value;
        } else if (kind == 9) {
            ((unsigned char*)&res)[0] = (unsigned char)value;
        } else if (kind == 10) {
            res = (long)value;
        } else {
            char buf[0x80];
            fn_8003C590(buf, sb + 0x208, key, code, kind);
            fn_800D196C(buf);
            break;
        }
        if (mode == 1) {
            fn_80396190(A, code, -1, (unsigned long)&lbl_8054EE20, 0);
            fn_803970E0(&B, &res);
            found->v11((long)A, &B, 1);
            fn_803EFF80(&B, 0);
            fn_803961F8(A, -1);
        } else if (mode == 2) {
            fn_80396190(A, code, -1, (unsigned long)&lbl_8054EE20, 0);
            found->v14(A);
            fn_803961F8(A, -1);
        } else {
            fn_80396190(A, code, -1, (unsigned long)&lbl_8054EE20, 0);
            fn_803970E0(&B, &res);
            found->v11((long)A, &B, 0);
            fn_803EFF80(&B, 0);
            fn_803961F8(A, -1);
        }
        break;
    }
    default: {                                     // 0x80396158
        char buf[0x80];
        fn_8003C590(buf, sb + 0x288, key, code);
        fn_800D196C(buf);
        break;
    }
    }
}
