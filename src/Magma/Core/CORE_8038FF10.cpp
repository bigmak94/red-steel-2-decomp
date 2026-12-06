#include "mgm_mode_core.h"
// Magma core, packet D0563 (0x8038FF10-0x80390C04): the MGM widget base class (vtable lbl_804964D8), its ctor and
// deleting dtor, reset / tick / string-parse helpers and the node pool. Flags mode: core (-O4,s, peephole, scheduling).

struct MgmArr { void* data; long esize; long a8; long n; long cap; };   // 0x14 bytes (fn_80025028 / fn_80025094)

struct MgmCore {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
    virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53();
    virtual void v54(); virtual void v55();
    long f04;
    MgmArr a08;
    MgmArr a1c;
    long pad30;
    MgmArr a34;
    MgmArr a48;
    MgmArr a5c;
    long f70;
    void* p74;
    MgmArr a78;
    MgmArr a8c;
    MgmArr aa0;
    struct Slot { short s0; short s1; } slot[8];   // 0xb4, stride 4
    long d0d4[8];
    long df4[8];
    long d114[8];
    long f134, f138, f13c;
    void* p140;
    void* p144;
    long f148, f14c, f150, f154;
    MgmArr a158, a16c, a180, a194, a1a8;
    float fl1bc, fl1c0, fl1c4;
    void* ptr[5];        // 0x1c8
    long idx[5];         // 0x1dc
    long f1f0;           // current index into ptr[]
};

struct MgmCtl { virtual void v0(long a); virtual void v1(); };
struct MgmNode {
    void* p0;
    unsigned char b4;
    char pad5[0x3f];
    unsigned char b44;
    char pad45[3];
    void* p48;
    long n4c;
    long n50;
    void* p54;
    void* p58;
    void* p5c;
};

extern "C" {
void* fn_803F9E5C(void* self, long del);                  // base-class destructor
void fn_80025028(void* arr);                              // MgmArr zero-init
long fn_80025094(void* arr, long esize, long count, long alloc);
void fn_80025120(void* arr);                              // MgmArr clear (frees data)
void* fn_80025044(void* arr, short del);                  // MgmArr deleting dtor (no data free)
void fn_80025230(void* arr, void* elem);                  // MgmArr push
void* fn_80076B78(unsigned long size);                    // heap alloc
void fn_80398AA4(void* self);
void fn_803952D8(void* self);
void fn_80395344(void* self);
void* fn_8039037C(void* self, long del);
void* fn_803903D0(void* self, long del);
void* fn_80390434(void* self, long del);
void fn_803917F0(void* self, long del);
void fn_80391860(void* self, long del);
void fn_802A5A10(void* p);                                // delete (null-checked)
void fn_800403C4(void* heap, void* p);                    // heap free
void fn_80394D08();
void fn_803E6348(void* self);
void fn_803E71C4(void* self, unsigned long v);
void* fn_803E5A70(void* obj, long a, long b);
void* fn_803941A4(void* self);                            // current sub-object (ptr[f1f0])
void* fn_8038F548(void* obj, void* ref);
void fn_8038F5EC();
void* fn_80391178(void* self);
MgmCore* fn_8038FFB4(MgmCore* self);
void fn_8039050C(MgmCore* self);
struct MgmNode;
MgmNode* fn_80390C04(MgmNode* self);
unsigned long fn_802A61DC(float f);                       // float -> unsigned
unsigned long fn_80282F08(void* root);
unsigned long fn_80282F18(void* root);
void fn_8027CC44(void* hw, unsigned long v);
long fn_8002EA28(const char* s);
long STD_strncmpi__FPCcPCci(const char* a, const char* b, long n);
int fn_8003C590(char* buf, const char* fmt, ...);
void fn_800068C0(char* buf, ...);
void* memset_generic(void* p, long c, unsigned long n);
extern void* (*lbl_8054DA18)(unsigned long size, unsigned long flags);
extern void (*lbl_8054DA1C)(void*);
extern MgmCtl* lbl_8054EB10;
extern MgmCore* lbl_8054EB18;
extern char* lbl_8054E178;
extern void* lbl_8054EB28;
extern long lbl_8054EB1C, lbl_8054EB20, lbl_8054EB24;
extern float lbl_8054F8F8;
extern float lbl_8054F078, lbl_8054F060;
extern char lbl_804A807C[];
extern char lbl_804964D8[];
extern char lbl_804960B8[];
extern char lbl_804965C0[];
extern char lbl_804471B0[];
extern const char* lbl_8044CCE0[];
}

// K3D render root: HW pointer at +0x19E74; its words at +0x21a0 / +0x21a4 are status flags
#define K3D_HW() (*(char**)(lbl_8054E178 + 0x19E74))

// 0x8038FF10: scalar deleting destructor of the derived class (base dtor fn_803F9E5C)
extern "C" void* fn_8038FF10(void* self, long del) {
    if (self) {
        fn_803F9E5C(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8038FF70: lazily created singleton
extern "C" MgmCore* fn_8038FF70() {
    if (!lbl_8054EB18) {
        MgmCore* p = (MgmCore*)fn_80076B78(0x1f4);
        if (p) p = fn_8038FFB4(p);
        lbl_8054EB18 = p;
    }
    return lbl_8054EB18;
}

// 0x8038FFB4: constructor (vtable, sub-arrays, flags, then the virtual v54)
// NONMATCHING: 99.7% register allocation of the zeroing loop (the original keeps the end pointer in r0)
extern "C" MgmCore* fn_8038FFB4(MgmCore* self) {
    *(void**)self = lbl_804964D8;
    fn_80025028(&self->a08);
    fn_80025028(&self->a1c);
    fn_80025028(&self->a34);
    fn_80025028(&self->a48);
    fn_80025028(&self->a5c);
    fn_80025028(&self->a78);
    fn_80025028(&self->a8c);
    fn_80025028(&self->aa0);
    char* e = (char*)self + 0xd4;
    char* q = (char*)self + 0xb4;
    do {
        *(short*)q = 0;
        *(short*)(q + 2) = 0;
        q += 4;
    } while (q < e);
    fn_80025028(&self->a158);
    fn_80025028(&self->a16c);
    fn_80025028(&self->a180);
    fn_80025028(&self->a194);
    fn_80025028(&self->a1a8);
    fn_80025094(&self->a78, 4, 1, 1);
    fn_80025094(&self->a8c, 4, 1, 1);
    fn_80025094(&self->aa0, 4, 1, 1);
    fn_80025094(&self->a08, 4, 1, 1);
    fn_80025094(&self->a1c, 4, 1, 1);
    fn_80025094(&self->a158, 4, 1, 1);
    fn_80025094(&self->a16c, 4, 1, 1);
    fn_80025094(&self->a180, 4, 1, 1);
    fn_80025094(&self->a194, 4, 1, 1);
    fn_80025094(&self->a1a8, 4, 1, 1);
    self->f04 = 1;
    self->f70 = 1;
    self->p144 = (void*)1;
    self->p140 = (void*)1;
    self->f148 = 0;
    self->f14c = 1;
    self->f150 = 1;
    self->v54();
    return self;
}

// 0x80390174: deleting destructor (vtable slot 0)
// NONMATCHING: 96.0% stack frame / register choice of the sub-object loop (the original recomputes self+offset after each call)
extern "C" MgmCore* fn_80390174(MgmCore* self, long del) {
    if (self) {
        *(void**)self = lbl_804964D8;
        fn_80025120(&self->a08);
        fn_80025120(&self->a1c);
        fn_80025120(&self->a78);
        fn_80025120(&self->a8c);
        fn_80025120(&self->aa0);
        fn_80398AA4(self);
        fn_803952D8(self);
        fn_80395344(self);
        fn_80025120(&self->a158);
        fn_80025120(&self->a16c);
        fn_80025120(&self->a180);
        fn_80025120(&self->a194);
        fn_80025120(&self->a1a8);
        if (lbl_8054EB10) {
            if (lbl_8054EB10) lbl_8054EB10->v0(1);
            lbl_8054EB10 = 0;
        }
        for (long k = 1; k < 5; k++) {
            char* q = (char*)self->ptr[k];
            if (q) {
                if (q + 0x64) fn_8039037C(q + 0x64, 0);
                fn_803903D0(q + 0x14, -1);
                if (q) fn_8039037C(q, 0);
                if (q) lbl_8054DA1C(q);
            }
            self->idx[k] = -1;
        }
        fn_80025044(&self->a1a8, -1);
        fn_80025044(&self->a194, -1);
        fn_80025044(&self->a180, -1);
        fn_80025044(&self->a16c, -1);
        fn_80025044(&self->a158, -1);
        fn_80025044(&self->aa0, -1);
        fn_80025044(&self->a8c, -1);
        fn_80025044(&self->a78, -1);
        fn_80025044(&self->a5c, -1);
        fn_80025044(&self->a48, -1);
        fn_80025044(&self->a34, -1);
        fn_80025044(&self->a1c, -1);
        fn_80025044(&self->a08, -1);
        if (del > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// 0x8039037C: deleting destructor of a sub-object (base dtor fn_803917F0)
extern "C" void* fn_8039037C(void* self, long del) {
    if (self) {
        if (self) fn_803917F0(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803903D0: deleting destructor of a sub-object (base dtor fn_80390434)
extern "C" void* fn_803903D0(void* self, long del) {
    if (self) {
        if (self) fn_80390434(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x80390434: deleting destructor of a sub-object (base dtor fn_80391860)
extern "C" void* fn_80390434(void* self, long del) {
    if (self) {
        if (self) fn_80391860(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x80390488: reset of the per-slot tables and the default float / flag values
// NONMATCHING: 97.9% register allocation of the zeroing loop and the float constants
extern "C" void fn_80390488(MgmCore* self) {
    long z = 0;
    for (long i = 0; i < 8; i++) {
        char* b = (char*)self + i * 4;
        *(short*)(b + 0xb4) = z;
        *(short*)(b + 0xb6) = z;
        *(long*)(b + 0xf4) = z;
        *(long*)(b + 0xd4) = z;
        *(long*)(b + 0x114) = z;
    }
    float zf;
    float one;
    one = lbl_8054F078;
    zf = lbl_8054F060;
    self->f134 = 1;
    self->f138 = 0x80;
    self->f13c = 2;
    self->f150 = 1;
    self->fl1bc = one;
    self->fl1c0 = one;
    self->fl1c4 = zf;
    self->f154 = 1;
    self->f1f0 = 0;
}

// 0x803904F8: virtual forwarder (slot 54)
extern "C" void fn_803904F8(MgmCore* self) {
    self->v54();
}

// 0x80390508: thunk to the initialiser
extern "C" void fn_80390508(MgmCore* self) {
    fn_8039050C(self);
}

// 0x8039050C: initialiser (sub-object allocation, ctl object, pointer and index tables)
extern "C" void fn_8039050C(MgmCore* self) {
    void* tmp = (void*)lbl_804960B8;
    fn_8038F5EC();
    MgmCtl* c = (MgmCtl*)lbl_8054DA18(0xa0, 0);
    if (c) c = (MgmCtl*)fn_8038F548(c, &tmp);
    lbl_8054EB10 = c;
    lbl_8054EB10->v1();
    self->v55();
    self->p74 = lbl_8054EB10;
    memset_generic(self->ptr, 0, 0x14);
    memset_generic(self->idx, 0, 0x14);
    self->idx[0] = 0;
    long k = 1;
    self->ptr[0] = (char*)self->p74 + 4;
    do {
        void* p = lbl_8054DA18(0x70, 0);
        if (p) p = fn_803E5A70(p, 1, 1);
        self->ptr[k] = p;
        self->idx[k] = -1;
        k++;
    } while (k < 5);
}

// 0x8039061C / 0x80390624 / 0x8039062C / 0x80390634: accessors of p144 and p140
extern "C" void fn_8039061C(MgmCore* self, void* v) { self->p144 = v; }
extern "C" void* fn_80390624(MgmCore* self) { return self->p144; }
extern "C" void* fn_8039062C(MgmCore* self) { return self->p140; }
extern "C" void fn_80390634(MgmCore* self, void* v) { self->p140 = v; }

// 0x8039063C: marks the current flag byte (+0x20) of every valid ptr[] entry
extern "C" void fn_8039063C(MgmCore* self, long flag) {
    for (long k = 0; k < 5; k++) {
        unsigned long v = self->idx[k];
        if (v != 0xffffffff) {
            ((unsigned char*)self->ptr[k])[0x20] = (unsigned char)(flag != 0);
        }
    }
}

// 0x80390678: flag byte of the current sub-object
extern "C" unsigned char fn_80390678(MgmCore* self) {
    return *((unsigned char*)fn_803941A4(self) + 0x20);
}

// 0x8039069C: per-frame update (float accumulator, flushed through fn_803E71C4)
extern "C" void fn_8039069C(MgmCore* self, float dt) {
    if (self->p144 && !self->f148) {
        self->fl1c4 = lbl_8054F8F8 * dt + self->fl1c4;
        fn_80394D08();
        char* hw = K3D_HW();
        if (!*(long*)(hw + 0x21a4) || *(long*)(hw + 0x21a0) || self->f154) {
            unsigned long u = fn_802A61DC(self->fl1c4);
            fn_803E71C4(fn_803941A4(self), u);
            self->fl1c4 = 0.0f;
        }
    }
}

// 0x8039074C: per-frame update of the two ratio fields (from the K3D root and the config block), then the
// pool bookkeeping (lbl_8054EB1C / EB20 / EB24) and the current sub-object's update
extern "C" void fn_8039074C(MgmCore* self) {
    long s9c = *(short*)((char*)lbl_8054EB28 + 0x9c);
    unsigned long a = fn_80282F08(lbl_8054E178);
    self->fl1bc = (float)a / (float)s9c;
    long s9e = *(short*)((char*)lbl_8054EB28 + 0x9e);
    unsigned long b = fn_80282F18(lbl_8054E178);
    self->fl1c0 = (float)b / (float)s9e;
    if (!self->p144) return;
    if (!self->p140) return;
    if (!self->f14c) return;
    if (self->f148) return;
    char* hw = K3D_HW();
    if (*(long*)(hw + 0x21a4) && *(long*)(hw + 0x21a0) && !self->f154) return;
    long a1c = lbl_8054EB1C;
    lbl_8054EB20 = a1c;
    lbl_8054EB1C = 0;
    if (lbl_8054EB24 < a1c) lbl_8054EB24 = a1c;
    fn_803E6348(fn_803941A4(self));
    self->f154 = 0;
}

// 0x80390894: the K3D status word at +0x21a4
extern "C" unsigned long fn_80390894() {
    return *(unsigned long*)(K3D_HW() + 0x21a4);
}

// 0x803908A8: sets the flag and forwards to the K3D status setter
extern "C" void fn_803908A8(MgmCore* self, unsigned long v) {
    self->f154 = 1;
    fn_8027CC44(K3D_HW(), v);
}

// NONMATCHING: 95.5% register allocation of the token search (the original keeps the table index and the byte offset in separate registers)
// 0x803908C0: parses a list of two-letter tokens separated by ';' (spaces skipped); each known token
// (table lbl_8044CCE0) is appended once to a1c, an unknown one reports ERR1003 with its position
extern "C" void fn_803908C0(MgmCore* self, const char* p) {
    if (!p) return;
    long local = 0;
    char buf[0x80];
    long n = 0;
    fn_80025120(&self->a1c);
    fn_80025094(&self->a1c, 4, 1, 1);
    while (*p) {
        while (*p == ' ') p++;
        long found = 0;
        for (long k = 0; k < 0x20; k++) {
            if (STD_strncmpi__FPCcPCci(p, lbl_8044CCE0[k], 2) == 0) {
                local = k;
                found = 1;
                break;
            }
        }
        if (found) {
            long dup = 0;
            for (long j = 0; j < self->a1c.n; j++) {
                if (*(long*)((char*)self->a1c.data + j * self->a1c.esize) == local) {
                    dup = 1;
                    break;
                }
            }
            if (!dup) fn_80025230(&self->a1c, &local);
        } else {
            fn_8003C590(buf, lbl_804471B0, n);
            fn_800068C0(buf);
        }
        while (*p && *p != ';') p++;
        if (*p == ';') p++;
        n++;
    }
}

// NONMATCHING: 99.9% compare operand order in the duplicate test
// 0x80390A34: parses a list of numbers separated by ';' into a08 (unknown numbers report ERR1003)
extern "C" void fn_80390A34(MgmCore* self, const char* p) {
    if (!p) return;
    long local;
    char buf[0x80];
    long n = 0;
    fn_80025120(&self->a08);
    fn_80025094(&self->a08, 4, 1, 1);
    while (*p) {
        while (*p == ' ') p++;
        local = fn_8002EA28(p);
        if (local == -1) {
            fn_8003C590(buf, lbl_804471B0, n);
            fn_800068C0(buf);
        } else {
            long found = 0;
            for (long j = 0; j < self->a08.n; j++) {
                if (*(long*)((char*)self->a08.data + j * self->a08.esize) == local) {
                    found = 1;
                    break;
                }
            }
            if (!found) fn_80025230(&self->a08, &local);
        }
        while (*p && *p != ';') p++;
        if (*p == ';') p++;
        n++;
    }
}

// 0x80390B60: finds (or creates) a node for the pair (a, b), bumps its count, and returns 1
extern "C" long fn_80390B60(MgmCore* self, void* a, void* b) {
    self->f148 = 1;
    MgmNode* node = (MgmNode*)fn_80391178(self);
    if (node) {
        node->n50 = node->n50 + 1;
        self->f148 = 0;
        return 1;
    }
    void* p = fn_80076B78(0x60);
    if (p) p = fn_80390C04((MgmNode*)p);
    node = (MgmNode*)p;
    fn_80025230(&self->a78, &node);
    node->p48 = a;
    node->p58 = b;
    self->f148 = 0;
    return 1;
}

// 0x80390C04: node constructor (count 1, index -1, vtable of the secondary base at +0x5c)
extern "C" MgmNode* fn_80390C04(MgmNode* self) {
    self->p5c = lbl_804965C0;
    self->p0 = 0;
    self->p54 = 0;
    self->p48 = 0;
    self->n4c = -1;
    self->n50 = 1;
    self->b4 = 0;
    self->b44 = 0;
    self->p58 = 0;
    return self;
}
