// K3D vertex/index buffer managers and vertex-format objects (0x802770A4-0x80277E20).
// Heap: lbl_804A807C. Vertex buffer object: 0x34 bytes (+0x14 size, +0x1c flags, +0x20 count, +0x28 data).
// Index buffer object: 0x1c bytes (+0x8 count, +0xc stride, +0x14 data, +0x18 shared flag).
// Vertex format object: 0x18 bytes (+0 key, +4 count, +0x10 vptr, +0x14 next); the _S variant is 0x24 bytes.
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                     // heap manager
extern char __vt__16K3D_VertexFormat[];
extern char __vt__18K3D_VertexFormat_S[];
extern char __vt__23K3D_VertexFormatManager[];

extern "C" void* fn_80007368(void* heap);                                            // heap/pool get
extern "C" void* fn_800400DC(void* heap, unsigned long size, long user);             // heap alloc
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, long user);  // aligned alloc
extern "C" void* fn_80040610(void* heap, void* p, unsigned long size, unsigned long align);
extern "C" void fn_800403C4(void* heap, void* p);                                    // heap free
extern "C" void* fn_8024420C(void* self);                                            // object init, returns self
extern "C" void fn_80275CAC(void* self, unsigned long a, unsigned long b, unsigned long c, unsigned long d);
extern "C" void fn_80275CC8(void* self, short del);
extern "C" void fn_80277040(void* self, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset_generic(void* p, int c, unsigned long n);
extern "C" void STD_InvertU32BufferEndns__FPUlUl(unsigned long* p, unsigned long n);
extern "C" void* __dt__17K3D_IndexBuffer_SFv(void* self, short del);
extern "C" void* __dt__16K3D_VertexFormatFv(void* self, short del);

struct K3D_VertexBuffer {
    unsigned long f0;
    unsigned long f4;
    char p8[8];
    unsigned long f10;
    unsigned long f14;
    char p18[4];
    unsigned long f1c;
    unsigned long f20;
    char p24[4];
    void* f28;
    char p2c[8];
};

struct K3D_IndexBuffer;

struct K3D_IndexBuffer_S {
    char p0[8];
    unsigned long count;      // +0x08
    unsigned long stride;     // +0x0c
    char p10[4];
    void* data;               // +0x14
    unsigned long shared;     // +0x18
};

struct K3D_VertexFormat {
    unsigned long key;        // +0x00
    unsigned short count;     // +0x04
    char p6[0x0a];
    void* vptr;               // +0x10
    K3D_VertexFormat* next;   // +0x14
};

// +0x18: eight 4-bit fields, first field = MSB (nibble n0 = 0xF0000000 ... n7 = 0x0000000F)
struct K3D_VF_W18 { unsigned long n0:4, n1:4, n2:4, n3:4, n4:4, n5:4, n6:4, n7:4; };

struct K3D_VertexFormat_S {
    unsigned long key;
    unsigned short count;
    char p6[0x0a];
    void* vptr;               // +0x10
    void* f14;
    K3D_VF_W18 w18;           // +0x18
    signed char b1c;          // +0x1c
    char p1d[3];
    unsigned long f20;        // +0x20 flag bits
    void BigEndianReorderMeshVertices(void* data, K3D_VertexBuffer* vb, unsigned long a,
                                      unsigned long n1, unsigned long n2, unsigned long n3);
};

class K3D_VertexBufferManager_WII {
public:
    unsigned long f0;         // +0x00 (low 24 bits used as a key)
    void* base;               // +0x04 storage base
    unsigned long off;        // +0x08 current offset
    char p0c[4];
    unsigned long f10;        // +0x10
    volatile unsigned long cap;   // +0x14 GPU fence: storage still in use by the GPU ends here
    unsigned long f18;        // +0x18

    void* pLockShared(unsigned long n);
    void LockStorage(unsigned long a, unsigned long b, K3D_VertexBuffer* vb, void** out, bool c);
    K3D_VertexBuffer* CreateStatic(unsigned long size, unsigned long kind);
    void DestroyStatic(K3D_VertexBuffer* vb);
    long u_LockIndexBufferShared(unsigned long a, unsigned long b, K3D_IndexBuffer* ib, void** out);
    void NextGPUFrame();
};

class K3D_VertexFormatManager {
public:
    void* vptr;               // +0x00
    K3D_VertexFormat* bucket[32];   // +0x04 hash buckets

    K3D_VertexFormat* GetVertexFormat(unsigned long key);
    void SetVertexFormat(K3D_VertexFormat** slot, K3D_VertexFormat* f);
    void SetVertexFormat(K3D_VertexFormat** slot, unsigned long key);
    void ReleaseVertexFormat(K3D_VertexFormat* f);
};

// pool top (the 'user' word of the heap pool) for the allocator calls
inline long VBPoolTop() { return *(long*)((char*)fn_80007368(lbl_804A807C) + 0x24); }

// vtable slot calls (first virtual at vtable +8): the manager's slot 1 (vtable +0xC) creates a format object
struct VFMgrVirt {
    virtual void f0();
    virtual K3D_VertexFormat* Create(unsigned long key);
};
inline K3D_VertexFormat* VFCreate(void* self, unsigned long key) {
    return ((VFMgrVirt*)self)->Create(key);
}
// K3D_VertexFormat is a polymorphic class on top of a 0x10-byte plain base: its vptr sits at +0x10 and slot 2
// (vtable +0x10) is the deleting destructor. Modelled so the call compiles to the same r12 vcall.
struct VFVBase { unsigned long key; unsigned short count; char p6[0x0a]; };
struct VFVirt : VFVBase {
    virtual void f0();
    virtual void f1();
    virtual void f2(int del);
};
inline void VFDelete(void* p) {
    ((VFVirt*)p)->f2(1);
}

// Bump allocator with a 0x100000 limit (path taken when the request does not fit the current storage).
// The +0x14 limit is re-read at every test (volatile member): it is the GPU fence of the ring storage.
void* K3D_VertexBufferManager_WII::pLockShared(unsigned long n) {
    void* r;
    unsigned long cur = off;
    if (cap <= cur) {
        if (n + cur > 0x100000) {
            off = n;
            r = base;
            if (n >= cap) fn_80277040(this, 0);
        } else {
            off = n + cur;
            r = (char*)base + cur;
        }
    } else {
        if (n + cur > 0x100000) {
            fn_80277040(this, n);
            off = n;
            r = base;
        } else {
            off = n + cur;
            r = (char*)base + cur;
            if (n + cur >= cap) fn_80277040(this, 0);
        }
    }
    return r;
}

void K3D_VertexBufferManager_WII::LockStorage(unsigned long a, unsigned long b, K3D_VertexBuffer* vb,
                                              void** out, bool c) {
    unsigned long pad = off & 0x1f;
    if (pad != 0) pLockShared(32 - pad);
    void* p = pLockShared(a);
    *out = p;
    vb->f28 = p;
    if (c) {
        vb->f1c = 0xC0000000;
        unsigned long hi = vb->f1c & 0xC0000000;
        unsigned long lo = f0 & 0x00FFFFFF;
        vb->f20 = b;
        vb->f1c = hi | lo;
    } else {
        unsigned long lo = f0 & 0x00FFFFFF;
        vb->f20 = b;
        vb->f1c = lo | 0x80000000;
    }
    vb->f14 = a;
}

K3D_VertexBuffer* K3D_VertexBufferManager_WII::CreateStatic(unsigned long size, unsigned long kind) {
    void* p = fn_800401B0(lbl_804A807C, size, 0x20, VBPoolTop());
    void* pool = fn_80007368(lbl_804A807C);
    K3D_VertexBuffer* vb = (K3D_VertexBuffer*)fn_800400DC(lbl_804A807C, 0x34, *(long*)((char*)pool + 0x24));
    if (vb) vb = (K3D_VertexBuffer*)fn_8024420C(vb);
    vb->f1c = 0x40000000;
    vb->f28 = p;
    vb->f14 = size;
    return vb;
}

extern "C" void fn_80277294(void* self, K3D_VertexBuffer* vb, unsigned long size) {
    void* p = fn_800401B0(lbl_804A807C, size, 0x20, VBPoolTop());
    if ((unsigned long)p < (unsigned long)vb->f28) {
        memcpy(p, vb->f28, size);
        fn_800403C4(lbl_804A807C, vb->f28);
        vb->f28 = p;
    } else {
        fn_800403C4(lbl_804A807C, p);
        vb->f28 = fn_80040610(lbl_804A807C, vb->f28, size, 0x20);
    }
    vb->f14 = size;
}

void K3D_VertexBufferManager_WII::DestroyStatic(K3D_VertexBuffer* vb) {
    if (vb->f14 != 0) fn_800403C4(lbl_804A807C, vb->f28);
    vb->f28 = 0;
    fn_800403C4(lbl_804A807C, vb);
}

extern "C" void* fn_802774B4(void* self, unsigned long a, unsigned long b, unsigned long c, unsigned long d);

// NONMATCHING: 98.7% register numbering only: original keeps the index buffer in r29 and the third argument in r30
extern "C" K3D_IndexBuffer_S* fn_80277390(void* self, unsigned long a, unsigned long b, unsigned long c) {
    void* pool = fn_80007368(lbl_804A807C);
    K3D_IndexBuffer_S* ib = (K3D_IndexBuffer_S*)fn_800400DC(lbl_804A807C, 0x1c, *(long*)((char*)pool + 0x24));
    if (ib) ib = (K3D_IndexBuffer_S*)fn_802774B4(ib, a, b, c, 0);
    unsigned long size = ib->count * ib->stride;
    pool = fn_80007368(lbl_804A807C);
    ib->data = fn_800400DC(lbl_804A807C, size, *(long*)((char*)pool + 0x24));
    ib->shared = 0;
    return ib;
}

extern "C" void fn_8027743C(void* self, K3D_IndexBuffer_S* ib) {
    __dt__17K3D_IndexBuffer_SFv(ib, 1);
}

long K3D_VertexBufferManager_WII::u_LockIndexBufferShared(unsigned long a, unsigned long b, K3D_IndexBuffer* ibo, void** out) {
    K3D_IndexBuffer_S* ib = (K3D_IndexBuffer_S*)ibo;
    ib->shared = 1;
    void* p = pLockShared(b * a);
    *out = p;
    ib->data = p;
    ib->count = a;
    ib->stride = b;
    return 0;
}

void K3D_VertexBufferManager_WII::NextGPUFrame() {
    f18 = f0;
    cap = f10;
}

extern "C" void* fn_802774B4(void* self, unsigned long a, unsigned long b, unsigned long c, unsigned long d) {
    fn_80275CAC(self, a, b, c, d);
    ((K3D_IndexBuffer_S*)self)->data = 0;
    ((K3D_IndexBuffer_S*)self)->shared = 0;
    return self;
}

extern "C" void* __dt__17K3D_IndexBuffer_SFv(void* self, short del) {
    K3D_IndexBuffer_S* ib = (K3D_IndexBuffer_S*)self;
    if (self) {
        if (ib->shared == 0 && ib->data != 0) fn_800403C4(lbl_804A807C, ib->data);
        fn_80275CC8(self, 0);
        if (del > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// NONMATCHING: 96.6% only the order of `cmpwi` / `mr r29,r3` after the allocation differs (original compares the variable's register)
extern "C" void* fn_80277574(K3D_IndexBuffer_S* src) {
    void* pool = fn_80007368(lbl_804A807C);
    K3D_IndexBuffer_S* mem = (K3D_IndexBuffer_S*)fn_800400DC(lbl_804A807C, 0x1c, *(long*)((char*)pool + 0x24));
    K3D_IndexBuffer_S* dup = mem;
    if (mem) {
        unsigned long* dw = (unsigned long*)mem;
        unsigned long* sw = (unsigned long*)src;
        dw[0] = sw[0]; dw[1] = sw[1]; dw[2] = sw[2]; dw[3] = sw[3];
        dw[4] = sw[4]; dw[5] = sw[5]; dw[6] = sw[6];
        dup = mem;
    }
    dup->data = 0;
    if (dup->shared == 0) {
        unsigned long sz = src->stride * src->count;
        pool = fn_80007368(lbl_804A807C);
        dup->data = fn_800401B0(lbl_804A807C, sz, 0x20, *(long*)((char*)pool + 0x24));
        memcpy(dup->data, src->data, src->stride * src->count);
    }
    return dup;
}

extern "C" void __ct__16K3D_VertexFormatFUl(void* self, unsigned long n) {
    K3D_VertexFormat* f = (K3D_VertexFormat*)self;
    f->vptr = __vt__16K3D_VertexFormat;
    f->key = n;
    f->count = 1;
    f->next = 0;
}

extern "C" void* __ct__23K3D_VertexFormatManagerFv(void* self) {
    *(void**)self = __vt__23K3D_VertexFormatManager;
    memset_generic((char*)self + 4, 0, 0x80);
    return self;
}

extern "C" void* __dt__23K3D_VertexFormatManagerFv(void* self, short del) {
    K3D_VertexFormatManager* m = (K3D_VertexFormatManager*)self;
    if (self) {
        *(void**)self = __vt__23K3D_VertexFormatManager;
        for (unsigned long i = 0; i < 32; i++) {
            K3D_VertexFormat* p = m->bucket[i];
            while (p) {
                K3D_VertexFormat* next = p->next;
                if (p) VFDelete(p);
                p = next;
            }
        }
        if (del > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

K3D_VertexFormat* K3D_VertexFormatManager::GetVertexFormat(unsigned long key) {
    K3D_VertexFormat** slot = &bucket[(key * 0x343FD + 0x269EC3) & 0x1f];
    K3D_VertexFormat* p = *slot;
    while (p) {
        if (p->key == key) {
            p->count++;
            return p;
        }
        p = p->next;
    }
    p = VFCreate(this, key);
    p->next = *slot;
    *slot = p;
    return p;
}

void K3D_VertexFormatManager::SetVertexFormat(K3D_VertexFormat** slot, K3D_VertexFormat* f) {
    K3D_VertexFormat* old = *slot;
    if (old != f) {
        ReleaseVertexFormat(old);
        *slot = f;
        if (f) f->count++;
    }
}

void K3D_VertexFormatManager::SetVertexFormat(K3D_VertexFormat** slot, unsigned long key) {
    K3D_VertexFormat* old = *slot;
    if (old == 0 || old->key != key) {
        ReleaseVertexFormat(old);
        *slot = GetVertexFormat(key);
    }
}

void K3D_VertexFormatManager::ReleaseVertexFormat(K3D_VertexFormat* f) {
    if (!f) return;
    if (--f->count != 0) return;
    unsigned long key = f->key;
    K3D_VertexFormat** slot = &bucket[(key * 0x343FD + 0x269EC3) & 0x1f];
    K3D_VertexFormat* prev = 0;
    K3D_VertexFormat* p = *slot;
    while (p) {
        if (p->key == key) break;
        prev = p;
        p = p->next;
    }
    if (prev) prev->next = p->next;
    else *slot = p->next;
    p->next = 0;
    if (!p) return;
    VFDelete(p);
}

extern "C" void fn_802779CC(void* self, void* data, unsigned long n) {
}

extern "C" void* __ct__18K3D_VertexFormat_SFUl(void* self, unsigned long fl) {
    K3D_VertexFormat_S* o = (K3D_VertexFormat_S*)self;
    int c;
    __ct__16K3D_VertexFormatFUl(self, fl);
    o->vptr = __vt__18K3D_VertexFormat_S;
    o->f20 = 0;
    *(unsigned long*)&o->w18 = 0xFFFFFFFF;
    c = 0;
    if (fl & 0x1) { o->f20 |= 0x1; o->w18.n0 = 0; }
    if (fl & 0x2) { o->f20 |= 0x2; o->w18.n1 = 0; }
    if (fl & 0x4) { o->f20 |= 0x4; o->w18.n2 = 0; }
    if (fl & 0x8) { o->f20 |= 0x8; o->w18.n4 = 0; }
    if (fl & 0x20) { o->f20 |= 0x10; o->w18.n5 = 0; }
    if (fl & 0x10) { o->f20 |= 0x20; o->w18.n3 = 0; }
    if (fl & 0x1000) { o->f20 |= 0x8; o->w18.n4 = 1; c = 1; }
    if (fl & 0x2000) { c++; o->f20 |= 0x10; o->w18.n5 = (signed char)c; }
    if (fl & 0x4000) { c++; o->f20 |= 0x4; o->w18.n2 = (signed char)c; }
    if (fl & 0x100000) { c++; o->f20 |= 0x1; o->w18.n0 = (signed char)c; }
    if (fl & 0x200000) { c++; o->f20 |= 0x20; o->w18.n3 = (signed char)c; }
    if (fl & 0x400000) { c = (signed char)(c + 1); }
    if (fl & 0x800000) { c++; o->f20 |= 0x8; o->w18.n4 = (signed char)c; }
    if (fl & 0x1000000) { c++; o->f20 |= 0x10; o->w18.n5 = (signed char)c; }
    if (fl & 0x2000000) { c++; o->f20 |= 0x2; o->w18.n1 = (signed char)c; }
    if (fl & 0x4000000) { c++; o->f20 |= 0x4; o->w18.n2 = (signed char)c; }
    if (fl & 0x20000000) {
        c++;
        o->f20 |= 0x600;
        o->w18.n6 = (signed char)c;
        o->w18.n7 = (signed char)++c;
    }
    o->b1c = (signed char)(c + 1);
    return self;
}

extern "C" void* __dt__18K3D_VertexFormat_SFv(void* self, short del) {
    if (self) {
        __dt__16K3D_VertexFormatFv(self, 0);
        if (del > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// Defined after its caller (the _S destructor) so the base destructor is called, not inlined.
extern "C" void* __dt__16K3D_VertexFormatFv(void* self, short del) {
    if (self) {
        if (del > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

void K3D_VertexFormat_S::BigEndianReorderMeshVertices(void* data, K3D_VertexBuffer* vb, unsigned long a,
                                                      unsigned long n1, unsigned long n2, unsigned long n3) {
    if (n1 != 0) {
        if (vb->f10 != (unsigned long)-1) {
            STD_InvertU32BufferEndns__FPUlUl((unsigned long*)((char*)data + vb->f10), ((n1 + 1) * 3 & ~3UL) >> 2);
        }
    }
    if (n2 != 0) {
        unsigned long* p = (unsigned long*)((char*)data + vb->f0);
        for (unsigned long i = 0; i < n2; i++) {
            unsigned long w = *p;
            *p = (w >> 16) | (w << 16);
            p++;
        }
    }
    if (n3 != 0) {
        unsigned long* p = (unsigned long*)((char*)data + vb->f4);
        for (unsigned long i = 0; i < n3; i++) {
            unsigned long w = *p;
            *p = (w >> 16) | (w << 16);
            p++;
        }
    }
}
