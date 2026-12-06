#include "mgm_mode_core.h"
// Magma core, packet D0589 (0x8039DE5C-0x8039E4D4): small holder helpers (address getters of three 0x18-byte
// objects, constant-zero stubs, tail calls to fn_80398B50, three 12-byte allocations with a constructor), the
// ref-counted pointer vector (push_back with growth, destroy, clear, deleting dtor), a vtable ctor/deleting dtor
// pair and the ViD callback sender of 0x8039E3D8. Flags mode: core (-O4,s + peephole + scheduling).

// Ref-counted pointer vector: data @0, size @4, cap @8.
struct MgmRefVec { void** data; unsigned long size; unsigned long cap; };
// Local construction tracker of fn_8039DF64: data @0, count @4, cap @8, &self->cap @0xC, start @0x10.
struct MgmRefTmp { void** data; unsigned long count; unsigned long cap; void* pcap; unsigned long start; };

extern char lbl_8053F5C8[0x18];
extern char lbl_8053F5E0[0x18];
extern char lbl_8053F5F8[0x18];
extern char lbl_8055128C[8];
extern char lbl_80551290[8];
extern char lbl_8054EE78[8];
extern char lbl_80448858[];                    // "vector length error"
extern char lbl_80448870[];                    // "OptionalParam"
extern char lbl_80550ED0[8];                   // "Slider"
extern char lbl_804977E0[];                    // vtable of the class kit at 0x8039E33C
extern char __files[];
extern void* (*lbl_8054DA18)(unsigned long, long);   // Magma new hook (size, flags)
extern void (*lbl_8054DA1C)(void*);                  // Magma delete hook (called through a pointer)
extern void* lbl_8054DD84;                           // universe / callback object (ViD)
extern float lbl_8054F0DC;                           // 0.5f

extern "C" {
void* fn_8039B0F8(unsigned long size);
void* fn_8039B0CC(unsigned long size);
void* fn_8039B0A0(unsigned long size);
void fn_803970E0(void* self, void* src);
void fn_80397010(void* self, void* src);
void fn_80396F40(void* self, void* src);
void fn_80398B50(void* self);
void fn_803962D8(void* dst, void* src);        // *dst = *src (ref-counted copy: addref when non-null)
void fn_803961F8(void* self, long n);          // release one element (n = -1)
void* fn_8039F97C(void* self);                 // base-class constructor
void* fn_8039F9C0(void* self, short del);      // base-class deleting destructor
void fn_80393470(void* out, const char* s);    // string constructor from a literal
void fn_8038F8CC(void* s, long del);           // string destructor
void fn_80405F74(void** self, void* name, void*** out);
void fn_80405A9C(void** self, void* name, long* out);
void CallCallback__3ViDFUlPv(void* self, unsigned long id, void* data);
void* memset(void* p, long c, unsigned long n);
void fn_802A5A10(void* p);                     // free
int fprintf(void* f, const char* fmt, ...);
void abort(void);
void fn_8039E290(void* a, void* b);            // swap two words
void* fn_8039E1FC(MgmRefTmp* self, long del);  // destroy the constructed range, clear, optional free of self
void* fn_8039E2A4(MgmRefVec* self, long del);  // destroy elements, free data, optional free of self
unsigned long fn_8039E114(MgmRefVec* self, unsigned long n);   // length check + grow: returns new length
}

// 0x8039DE5C: allocate 12 bytes and run the constructor with lbl_8054EE78
extern "C" void fn_8039DE5C(void) {
    void* p = fn_8039B0F8(0xC);
    if (p) fn_803970E0(p, lbl_8054EE78);
}

// 0x8039DE90: constant-zero stub
extern "C" void* fn_8039DE90(void) { return 0; }

// 0x8039DE98: tail call to the 12-byte temporary reset
extern "C" void fn_8039DE98(void* self) { fn_80398B50(self); }

// 0x8039DE9C / 0x8039DEA8: address of lbl_8053F5C8
extern "C" void* fn_8039DE9C(void) { return lbl_8053F5C8; }
extern "C" void* fn_8039DEA8(void) { return lbl_8053F5C8; }

// 0x8039DEB4: allocate 12 bytes and run the constructor with lbl_8055128C
extern "C" void fn_8039DEB4(void) {
    void* p = fn_8039B0CC(0xC);
    if (p) fn_80397010(p, lbl_8055128C);
}

// 0x8039DEE8: constant-zero stub
extern "C" void* fn_8039DEE8(void) { return 0; }

// 0x8039DEF0: tail call to the 12-byte temporary reset
extern "C" void fn_8039DEF0(void* self) { fn_80398B50(self); }

// 0x8039DEF4 / 0x8039DF00: address of lbl_8053F5E0
extern "C" void* fn_8039DEF4(void) { return lbl_8053F5E0; }
extern "C" void* fn_8039DF00(void) { return lbl_8053F5E0; }

// 0x8039DF0C: allocate 12 bytes and run the constructor with lbl_80551290
extern "C" void fn_8039DF0C(void) {
    void* p = fn_8039B0A0(0xC);
    if (p) fn_80396F40(p, lbl_80551290);
}

// 0x8039DF40: constant-zero stub
extern "C" void* fn_8039DF40(void) { return 0; }

// 0x8039DF48: tail call to the 12-byte temporary reset
extern "C" void fn_8039DF48(void* self) { fn_80398B50(self); }

// 0x8039DF4C / 0x8039DF58: address of lbl_8053F5F8
extern "C" void* fn_8039DF4C(void) { return lbl_8053F5F8; }
extern "C" void* fn_8039DF58(void) { return lbl_8053F5F8; }

// NONMATCHING: 98.3% register assignment of the copy loop (old data / src / dst order)
// 0x8039DF64: push_back of a ref-counted pointer (copy with addref); reallocates when full
extern "C" void fn_8039DF64(MgmRefVec* self, void* item) {
    if (self->size < self->cap) {
        void** p = self->data + self->size;
        if (p) fn_803962D8(p, item);
        self->size += 1;
        return;
    }
    fn_8039E114(self, 1);
    MgmRefTmp t;
    t.data = 0;
    t.count = 0;
    t.cap = 0;
    t.pcap = (char*)self + 8;
    t.start = 0;
    unsigned long newcap = fn_8039E114(self, self->size + 1 - self->cap);
    if (newcap > 0x3FFFFFFF) {
        fprintf((char*)__files + 0xA0, lbl_80448858);
        abort();
    }
    t.data = (void**)lbl_8054DA18(newcap * 4, 0);
    t.cap = newcap;
    t.start = self->size;
    void** p = (void**)((char*)(t.data + t.start) + t.count * 4);
    if (p) fn_803962D8(p, item);
    t.count += 1;
    void** old = self->data;
    void** src = self->data + self->size;
    void** dst = t.data + t.start;
    while (src > old) {
        dst -= 1;
        src -= 1;
        if (dst) fn_803962D8(dst, src);
        t.start -= 1;
        t.count += 1;
    }
    fn_8039E290(&self->cap, &t.cap);
    void** tmp = self->data;
    self->data = t.data;
    t.data = tmp;
    fn_8039E290(&self->size, &t.count);
    fn_8039E1FC(&t, -1);
}

// NONMATCHING: 97.9% fprintf argument scheduling (__files+0xa0 and the string address)
// 0x8039E114: length check and growth policy of the vector (returns the new length)
// the max() of the two candidates is taken by reference: n and the candidates live on the stack
extern "C" unsigned long fn_8039E114(MgmRefVec* self, unsigned long n) {
    unsigned long cap = self->cap;
    if (n > 0x3FFFFFFF - cap) {
        fprintf((char*)__files + 0xA0, lbl_80448858);
        abort();
    }
    if (cap < 0x15555555) {
        unsigned long g = (cap + 1) * 3 / 5;
        const unsigned long& m = (g < n) ? n : g;
        return cap + m;
    }
    if (cap < 0x2AAAAAAA) {
        unsigned long g = (cap + 1) >> 1;
        const unsigned long& m = (g < n) ? n : g;
        return cap + m;
    }
    return 0x3FFFFFFF;
}

// 0x8039E1FC: destroy the constructed range [data + start, + count), clear, optional free (del > 0)
extern "C" void* fn_8039E1FC(MgmRefTmp* self, long del) {
    if (self) {
        void** p = self->data + self->start;
        void** e = p + self->count;
        while (e > p) {
            e -= 1;
            fn_803961F8(e, -1);
        }
        self->count = 0;
        fn_8039E2A4((MgmRefVec*)self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8039E290: swap two words
extern "C" void fn_8039E290(void* a, void* b) {
    unsigned long t = *(unsigned long*)a;
    *(unsigned long*)a = *(unsigned long*)b;
    *(unsigned long*)b = t;
}

// NONMATCHING: 93.6% register assignment (self in r31 instead of r28)
// 0x8039E2A4: destroy the elements, free the data block, optional free of self (del > 0)
extern "C" void* fn_8039E2A4(MgmRefVec* self, long del) {
    if (self) {
        if (self->data) {
            unsigned long n = self->size;
            void** e = self->data + n;
            self->size = n - n;
            while (n != 0) {
                e -= 1;
                fn_803961F8(e, -1);
                n -= 1;
            }
            lbl_8054DA1C(self->data);
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8039E33C: class-kit constructor (base ctor, then the vtable)
extern "C" void* fn_8039E33C(void* self) {
    fn_8039F97C(self);
    *(void**)self = lbl_804977E0;
    return self;
}

// 0x8039E378: deleting destructor (base dtor, then the delete hook)
extern "C" void* fn_8039E378(void* self, long del) {
    if (self) {
        fn_8039F9C0(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8039E3D8: build a 0x8C-byte callback record (kind 3, value from the object of "Slider"/"OptionalParam"
// lookups) and send it through the ViD callback with id 0x19FFFF
// NONMATCHING: 94.4% the p8 reload before the stores and the register of the 0x14 field (r3 vs r4)
extern "C" long fn_8039E3D8(void* self) {
    struct CbData {
        long zero;
        long kind;
        long val;
        void* ptr;
        long v;
        char rest[0x8C - 0x14];
    };
    CbData cb;
    long v0c;
    void** p8;
    unsigned long s1[3];
    unsigned long s2[3];
    v0c = 0;
    memset(&cb, 0, 0x8C);
    fn_80393470(s1, lbl_80550ED0);
    fn_80405F74((void**)self, s1, &p8);
    fn_8038F8CC(s1, 0);
    fn_80393470(s2, lbl_80448870);
    fn_80405A9C((void**)self, s2, &v0c);
    fn_8038F8CC(s2, 0);
    cb.kind = 3;
    if (p8) {
        void* q = *(void**)((char*)p8 + 0x14);
        if (q) cb.val = (long)(lbl_8054F0DC + *(float*)((char*)q + 0xD8));
    }
    cb.ptr = *(void**)((char*)p8 + 8);
    cb.v = v0c;
    CallCallback__3ViDFUlPv(lbl_8054DD84, 0x19FFFF, &cb);
    return 1;
}
