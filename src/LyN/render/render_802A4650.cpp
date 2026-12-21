// Render object (K3D_visual subclass, class name not known yet) at 0x802A4650-0x802A57DC: vertex-buffer
// lock/fill helpers, the strip builder (fn_802A4910) and the ctor/dtor/release of the object.
// Object fields: 0x1cc = vertex format object (RA), 0x1d0 = index table (RIdx), 0x1d4 = segment list (RIEnt),
// 0x1e0/0x1e4 = fill value and radius, 0x1e8 = mode byte (1 = static, 2 = dynamic, 3 = pool-backed),
// 0x1f0..0x1fc = counts and strides for the vertex/index streams, 0x204 = index base.
#include "LyN/lyn.h"

struct BV_BoundingVolume;
struct BV_OOBox {
    BV_OOBox();
    static inline void* operator new(unsigned long);   // TOOdynpool<BV_OOBox>::po_Alloc (lbl_8054DB48)
};
struct K3D_VertexFormat;
struct MTH_tt_Box;

template <class T> struct TOOdynpool {
    struct PoolHeader {
        unsigned long freeHead;   // 0x00
        unsigned long capacity;   // 0x04
        unsigned long used;       // 0x08
        char* items;              // 0x0C
        T* po_AllocItem();
        inline PoolHeader(T* buf, unsigned long cnt);       // builds the free list 0, 1, .., cnt-1, -1
        static void* operator new(unsigned long, void* p) { return p; }
    };
    PoolHeader** pages;       // 0x00
    unsigned long count;      // 0x04
    unsigned long capacity;   // 0x08
    unsigned long perPage;    // 0x0C
    unsigned long align;      // 0x10
    inline T* po_Alloc();     // operator new of the pooled class
};
typedef TOOdynpool<BV_OOBox>::PoolHeader RPoolHdr;

struct K3D_geometric_tt_UV_ {          // 8 bytes: (u, v)
    float u, v;
    K3D_geometric_tt_UV_& operator=(const K3D_geometric_tt_UV_&);
};

extern char* lbl_8054E178;             // K3D video/render root (K3D_S)
extern char lbl_804A807C[0x480];       // TOO dynpool / heap
extern char lbl_804715E0[];            // vtable of the render object
extern signed char lbl_8054E230;       // "pool initialised" flag
extern TOOdynpool<BV_OOBox>* lbl_8054DB48;   // BV_OOBox pool

// Writable views of the globals above.
struct RBuf;
struct RDev;

// Vertex-buffer stream state (also used as the static pool object).
struct RBuf {
    unsigned long w00, w04, w08, w0c, w10, w14, w18, w1c;   // 0x00-0x1f
    void* p20;                         // 0x20
    unsigned char b24;                 // 0x24
    unsigned char pad25[3];
    char* p28;                         // 0x28
    unsigned long w2c, w30;            // 0x2c, 0x30
};

extern RBuf lbl_804C1FD0;               // static stream state (function-local static of fn_802A4CD4)

struct RDev {                          // K3D vertex buffer manager state (root + 0x8e0)
    unsigned long w00;
    char p04[0x18];
    unsigned long w1c;
};

struct RP {                            // vertex-format record
    char p0[4];
    unsigned short h4;
    unsigned short h6;
};

struct RB {                            // stream record reached through RA::pc
    long w00;
    char p04[8];
    unsigned long w0c;
    char p10[4];
    unsigned char* p14;
};

struct RA {                            // vertex format object (0x1cc)
    char p0[8];
    RP* p8;
    RB** pc;                           // 0x0c
    unsigned short h10;                // 0x10
    char p12[2];
    unsigned long b14 : 8;             // 0x14: top byte (cleared on creation)
    unsigned long w14 : 24;
};

struct RIdx {                          // index table entry (4 bytes)
    unsigned short hi;
    unsigned short idx;
};

struct RIEnt {                         // segment (12 bytes): two vec3 arrays and a count
    char* A;
    char* B;
    unsigned long count;
};

struct RTab {                          // 0x10c table: h02 entries, array at +4, enable at +0xc
    unsigned short h00;
    unsigned short h02;
    void** arr;
    unsigned long w08;
    unsigned long en0c;
};

struct RFlags {                        // graphic-instance flag word (0x60), bit 0 = MSB
    unsigned long b0_23 : 24;
    unsigned long b24 : 1;             // 0x80
    unsigned long b25_28 : 4;
    unsigned long b29 : 1;             // 0x04
    unsigned long b30_31 : 2;
};

struct RHeap {
    char p0[0x24];
    unsigned long w24;
};

struct RMask {                         // table element: the mask word at +0x18
    char p0[0x18];
    unsigned long m18;
};

struct RVis {                          // render object: K3D_visual base plus fields below
    void* vptr;                        // 0x00
    char p04[0x10];
    BV_BoundingVolume* bv14;           // 0x14
    char p18[0x08];
    RBuf* p20;                         // 0x20
    char p24[0x24];                    // 0x24: MTH box
    K3D_VertexFormat* fmt48;           // 0x48
    char gi4c[0x14];                   // 0x4c: K3D_GraphicInstance / VisualInstance
    unsigned long w60;                 // 0x60
    char gi64[0x104 - 0x64];
    void* w104;                        // 0x104 (self)
    char p108[4];
    RTab* p10c;                        // 0x10c
    char p110[0x119 - 0x110];
    unsigned char b119;                // 0x119
    unsigned char b11a;                // 0x11a
    char p11b[3];
    unsigned char b11e;                // 0x11e
    char p11f[0x1cc - 0x11f];
    RA* p1cc;                          // 0x1cc
    RIdx* p1d0;                        // 0x1d0
    RIEnt* p1d4;                       // 0x1d4
    unsigned long n1d8;                // 0x1d8
    unsigned long n1dc;                // 0x1dc
    long w1e0;                         // 0x1e0
    float f1e4;                        // 0x1e4
    unsigned char mode;                // 0x1e8
    char p1e9[0x1f0 - 0x1e9];
    long n1f0;                         // 0x1f0
    long n1f4;                         // 0x1f4
    long n1f8;                         // 0x1f8
    long n1fc;                         // 0x1fc
    char p200[4];
    unsigned short h204;               // 0x204
    char p206[2];
    unsigned long w208;                // 0x208
};

// Callees: named members (real mangled names) and unnamed engine functions.
extern "C" void __ct__10K3D_visualFv(void* self);
extern "C" void __dt__10K3D_visualFv(void* self, int del);
extern "C" void __ct__18K3D_VisualInstanceFv(void* self);
extern "C" void __dt__18K3D_VisualInstanceFv(void* self, int del);
extern "C" void* __ct__8BV_OOBoxFv(void* self);
extern "C" void SetBV__19K3D_GraphicInstanceFP17BV_BoundingVolume(void* gi, BV_BoundingVolume* bv);
extern "C" void Release__17BV_BoundingVolumeFv(BV_BoundingVolume* bv);
extern "C" void DrawCurrentMaskOr__3K3DFUl(void* k3d, unsigned long mask);
extern "C" void ReleaseVertexFormat__23K3D_VertexFormatManagerFP16K3D_VertexFormat(void* mgr, K3D_VertexFormat* f);
extern "C" void SetVertexFormat__23K3D_VertexFormatManagerFPP16K3D_VertexFormatUl(void* mgr, K3D_VertexFormat** f, unsigned long v);
extern "C" void* LockStorage__27K3D_VertexBufferManager_WIIFUlUlP16K3D_VertexBufferPPvb(void* dev, unsigned long a, unsigned long b, void* vb, void** out, bool c);
extern "C" void* CreateStatic__27K3D_VertexBufferManager_WIIFUlUl(void* dev, unsigned long a, unsigned long b);
extern "C" void DCStoreRangeNoSync(void* addr, unsigned long size);
extern "C" void DCFlushRangeNoSync(void* addr, unsigned long size);
extern "C" void* memset(void* p, int c, unsigned long n);
void MTH_SetDefaultBox(MTH_tt_Box* b);
void MTH_Vec3Add(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3NormalizeEqual(MTH_tt_Vector3* v);
extern "C" void fn_80010CE0(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" float fn_8001B77C(const MTH_tt_Vector3* v);
extern "C" void fn_80015FD4(MTH_tt_Vector3* d, const MTH_tt_Vector3* s, float k);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" RHeap* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long w24);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, unsigned long w24);
extern "C" long fn_800179D0(void* holder, unsigned long n);
extern "C" void fn_8022A8A8(void* p);
extern "C" void fn_8022AC14(void* p);
extern "C" void fn_8022ABB4(void* p);
extern "C" long fn_80031E0C(void* p);
extern "C" void fn_802762D4(void* p);
extern "C" void fn_80275464(void* dev, void* vb);   // release a vertex buffer
extern "C" void* fn_80276FD4(void* dev);
extern "C" void* fn_80275D18(void* obj, unsigned long a, unsigned long b, unsigned long c);
extern "C" void fn_802A4650(RVis* self, unsigned long v);
extern "C" long fn_802A4684(RVis* self, RBuf* p2, unsigned long* out);
extern "C" void fn_802A484C(RVis* self, RBuf* p2);
extern "C" long fn_802A4910(RVis* self, void** out);
extern "C" void fn_802A4CA4(RVis* self);
extern "C" long fn_802A4CD4(RVis* self);
extern "C" long fn_802A4DC4(RVis* self, void* unused, unsigned long p3);
extern "C" RVis* fn_802A4E98(RVis* self);
extern "C" void fn_802A5248(RVis* self);
extern "C" void fn_802A5760(RVis* self);
extern "C" long fn_802A5198(RVis* self);
extern "C" void fn_802A544C(RVis* self);
extern "C" long fn_802A5540(RVis* self);

// Vtable view of the vertex format object (RA): slot +0x14 = index 3 (8 + 4 * index).
class RA_vt {
public:
    virtual void f0(); virtual void f1(); virtual void f2();
    virtual void f3(unsigned long a, unsigned long n, unsigned long fmt, long b, unsigned long c);
};

// Objects deleted through their virtual destructor (slot +0x08, called with 1 = delete).
class RDel {
public:
    virtual ~RDel();
};

// Vtable view of the render object: slot +0x4c = index 17 (returns the vertex count).
class RVis_vt {
public:
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9();
    virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14();
    virtual void f15(); virtual void f16();
    virtual long f17(unsigned long a, unsigned long b);
};

// Vtable view of the K3D root: slot +0xd4 = index 51 (draw with a vertex-buffer list).
class K3D_vt {
public:
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9();
    virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14();
    virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
    virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23(); virtual void f24();
    virtual void f25(); virtual void f26(); virtual void f27(); virtual void f28(); virtual void f29();
    virtual void f30(); virtual void f31(); virtual void f32(); virtual void f33(); virtual void f34();
    virtual void f35(); virtual void f36(); virtual void f37(); virtual void f38(); virtual void f39();
    virtual void f40(); virtual void f41(); virtual void f42(); virtual void f43(); virtual void f44();
    virtual void f45(); virtual void f46(); virtual void f47(); virtual void f48(); virtual void f49();
    virtual void f50();
    virtual void f51(unsigned long a, RA* fmt, RBuf** vbs, unsigned long n);
};

inline RDev* RootDev() { return *(RDev**)(lbl_8054E178 + 0x8e0); }

// ---- 0x802A4650: store the id (u16 at +4) and the low 16 bits of field 0x1f8 (u16 at +6) into the format record,
//      then store field 0x1f4 through the buffer pointer.
extern "C" void fn_802A4650(RVis* self, unsigned long v) {
    RP* p = self->p1cc->p8;
    p->h6 = self->n1f8;
    p->h4 = v;
    (*self->p1cc->pc)->w00 = self->n1f4;
}

// ---- 0x802A4684: lock the vertex stream for mode 1/2/3 and fill the three segment offsets (returns 1 on success).
// NONMATCHING: 99.5% volatile registers of the busy test (mode/pointer/frame permuted; logic verified)
extern "C" long fn_802A4684(RVis* self, RBuf* p2, unsigned long* out) {
    unsigned long n = 0;
    RBuf* r30;
    if (self->mode != 3) {
        RBuf* p = self->p20;
        if (p == 0) return 0;
        RDev* dev = RootDev();
        long busy;
        if (p == 0) {
            busy = 0;
        } else {
            unsigned long cur = dev->w00;
            busy = p->p20 != 0 ? 0 : (p->w1c & 0x3FFFFFFF) == (cur & 0xFFFFFF);
        }
        if (busy) return 0;
    }
    if (self->mode == 2 || self->mode == 3) n = self->n1f4 * 0x24;
    if (self->mode == 2) {
        r30 = self->p20;
        LockStorage__27K3D_VertexBufferManager_WIIFUlUlP16K3D_VertexBufferPPvb(RootDev(), n, 0, r30, (void**)out, false);
    } else if (self->mode == 1) {
        RDev* dev = RootDev();
        r30 = self->p20;
        out[0] = (unsigned long)r30->p28;
        r30->w2c = 0;
        r30->w30 = r30->w14;
        r30->w1c = (r30->w1c & 0xC0000000) | (dev->w00 & 0xFFFFFF);
        r30->p20 = 0;
    } else if (self->mode == 3) {
        LockStorage__27K3D_VertexBufferManager_WIIFUlUlP16K3D_VertexBufferPPvb(RootDev(), n, 0, p2, (void**)out, true);
        r30 = p2;
    } else {
        return 0;
    }
    r30->w10 = self->n1f4 * 12;
    r30->w08 = r30->w10 + self->n1f4 * 12;
    r30->w00 = r30->w08 + (self->n1f4 << 2);
    out[1] = out[0] + r30->w10;
    out[3] = out[0] + r30->w08;
    out[2] = out[0] + r30->w00;
    return 1;
}

// ---- 0x802A484C: flush or store the stream buffer for the current mode.
extern "C" void fn_802A484C(RVis* self, RBuf* p2) {
    int mode = self->mode;
    switch (mode) {
    case 2: {
        RBuf* q = self->p20;
        RDev* dev = RootDev();
        DCStoreRangeNoSync(q->p28, q->w14);
        dev->w1c = 1;
        break;
    }
    case 1: {
        RBuf* q = self->p20;
        RDev* dev = RootDev();
        dev->w1c = 1;
        DCFlushRangeNoSync(q->p28 + q->w2c, q->w30);
        q->w30 = 0;
        break;
    }
    case 3: {
        RDev* dev = RootDev();
        DCStoreRangeNoSync(p2->p28, p2->w14);
        dev->w1c = 1;
        self->p20 = p2;
        break;
    }
    }
}

// ---- 0x802A4910: build the strip geometry for every segment of the object and write it through out[0..3].
inline void RV_VecCopy(register MTH_tt_Vector3* _d, register const MTH_tt_Vector3* _s) {
    register float _xy, _z;
    asm { psq_l _xy, 0(_s), 0, 0; psq_st _xy, 0(_d), 0, 0; psq_l _z, 8(_s), 1, 0; psq_st _z, 8(_d), 1, 0 }
}
extern "C" long fn_802A4910(RVis* self, void** out) {
    MTH_tt_Vector3 q[4];
    MTH_tt_Vector3 rt[4];
    K3D_geometric_tt_UV_ uv[4];
    MTH_tt_Vector3 up38, d2c, rt20, prev, t8;
    MTH_tt_Vector3* A;
    MTH_tt_Vector3* B;
    unsigned long k, j;
    // 4 UV pairs: (0,0), (0,1), (1,1), (1,0)
    uv[0].u = 0.0f; uv[0].v = 0.0f; uv[1].u = 0.0f; uv[1].v = 1.0f;
    uv[2].u = 1.0f; uv[2].v = 1.0f; uv[3].u = 1.0f; uv[3].v = 0.0f;
    for (k = 0; k < self->n1d8; k++) {
        up38.x = 0.0f;
        up38.y = 0.0f;
        up38.z = self->f1e4;
        for (j = 0; j < self->p1d4[k].count; j++) {
            A = (MTH_tt_Vector3*)self->p1d4[k].A + j;
            B = (MTH_tt_Vector3*)self->p1d4[k].B + j;
            fn_80010CE0(&t8, A, B);
            if (fn_8001B77C(&t8) > 0.01f) {
                up38.x = 0.0f;
                up38.y = 0.0f;
                up38.z = 1.0f;
                fn_80010CE0(&d2c, B, A);
                MTH_Vec3NormalizeEqual(&d2c);
                MTH_Vec3CrossProduct(&rt20, &d2c, &up38);
                MTH_Vec3NormalizeEqual(&rt20);
                MTH_Vec3CrossProduct(&up38, &d2c, &rt20);
                MTH_Vec3NormalizeEqual(&up38);
                fn_80015FD4(&up38, &up38, -self->f1e4);
                RV_VecCopy(&rt[0], &rt20);
                RV_VecCopy(&rt[1], &rt20);
                RV_VecCopy(&rt[2], &rt20);
                RV_VecCopy(&rt[3], &rt20);
            }
            RV_VecCopy(&q[0], A);
            MTH_Vec3Add(&q[1], A, &up38);
            MTH_Vec3Add(&q[2], B, &up38);
            RV_VecCopy(&q[3], B);
            unsigned long col = (unsigned long)self->w1e0;
            RV_VecCopy((MTH_tt_Vector3*)out[0], &q[0]);
            RV_VecCopy((MTH_tt_Vector3*)out[1], &rt[0]);
            ((K3D_geometric_tt_UV_*)out[2])[0] = uv[0];
            ((unsigned long*)out[3])[0] = col;
            if (j == 0) {
                RV_VecCopy((MTH_tt_Vector3*)out[0] + 1, &q[1]);
            } else {
                RV_VecCopy((MTH_tt_Vector3*)out[0] + 1, &prev);
            }
            RV_VecCopy((MTH_tt_Vector3*)out[1] + 1, &rt[1]);
            ((K3D_geometric_tt_UV_*)out[2])[1] = uv[1];
            ((unsigned long*)out[3])[1] = col;
            RV_VecCopy((MTH_tt_Vector3*)out[0] + 2, &q[2]);
            RV_VecCopy((MTH_tt_Vector3*)out[1] + 2, &rt[2]);
            ((K3D_geometric_tt_UV_*)out[2])[2] = uv[2];
            ((unsigned long*)out[3])[2] = col;
            RV_VecCopy((MTH_tt_Vector3*)out[0] + 3, &q[3]);
            RV_VecCopy((MTH_tt_Vector3*)out[1] + 3, &rt[3]);
            ((K3D_geometric_tt_UV_*)out[2])[3] = uv[3];
            ((unsigned long*)out[3])[3] = col;
            out[0] = (MTH_tt_Vector3*)out[0] + 4;
            out[1] = (MTH_tt_Vector3*)out[1] + 4;
            out[2] = (K3D_geometric_tt_UV_*)out[2] + 4;
            out[3] = (unsigned long*)out[3] + 4;
            RV_VecCopy(&prev, &q[2]);
        }
    }
    return 1;
}

// ---- 0x802A4CA4: derive the stream sizes from the count at 0x1dc.
extern "C" void fn_802A4CA4(RVis* self) {
    self->n1f0 = 1;
    self->w208 = 0;
    self->n1f4 = self->n1dc * 4;
    self->n1f8 = self->n1dc * 6;
    self->n1fc = self->n1dc * 2;
}

// ---- 0x802A4CD4: one-time init of the static stream state (function-local static guarded by lbl_8054E230),
//      then the per-frame fill. Returns the fill result.
extern "C" long fn_802A4CD4(RVis* self) {
    if (!lbl_8054E230) {
        lbl_804C1FD0.w00 = 0; lbl_804C1FD0.w04 = 0; lbl_804C1FD0.w08 = 0; lbl_804C1FD0.w0c = 0;
        lbl_804C1FD0.w10 = 0; lbl_804C1FD0.w14 = 0; lbl_804C1FD0.w18 = 0; lbl_804C1FD0.w1c = 0;
        lbl_804C1FD0.p20 = 0;
        lbl_804C1FD0.b24 = 0;
        lbl_804C1FD0.p28 = 0;
        lbl_804C1FD0.w2c = 0;
        lbl_804C1FD0.w30 = 0;
        lbl_8054E230 = 1;
    }
    if (self->n1f4 == 0) return 0;
    self->p1d0->idx = self->h204;
    fn_802A4650(self, 0);
    unsigned long local[4];
    if (!fn_802A4684(self, &lbl_804C1FD0, local)) return 0;
    long r = fn_802A4910(self, (void**)local);
    fn_802A484C(self, &lbl_804C1FD0);
    return r;
}

// ---- 0x802A4DC4: clear the draw state, draw the mask, run the fill and hand the result to the video root.
extern "C" long fn_802A4DC4(RVis* self, void* unused, unsigned long p3) {
    *(unsigned long*)(lbl_8054E178 + 0x434) = 0;
    *(unsigned long*)(lbl_8054E178 + 0x444) = 0;
    *(unsigned long*)(lbl_8054E178 + 0x438) = 0;
    *(unsigned long*)(lbl_8054E178 + 0x448) = 0;
    *(unsigned long*)(lbl_8054E178 + 0x43c) = 0;
    *(unsigned long*)(lbl_8054E178 + 0x44c) = 0;
    *(unsigned long*)(lbl_8054E178 + 0x45c) = 0;
    *(unsigned long*)(lbl_8054E178 + 0x460) = 0;
    *(unsigned long*)(lbl_8054E178 + 0x464) = 0;
    DrawCurrentMaskOr__3K3DFUl(lbl_8054E178, 0x800);
    long r = fn_802A4CD4(self);
    if (self->p20 == 0 || r == 0) return 0;
    RBuf* local = self->p20;
    ((K3D_vt*)lbl_8054E178)->f51(p3, self->p1cc, &local, 1);
    return 1;
}

// TOOdynpool<T>::po_Alloc (the pooled class's operator new): an item from the first page with a free one, otherwise
// a new page (header padded to the pool alignment + perPage items) on the K3D heap, its PoolHeader constructed in
// place (free list 0, 1, .., n-1, -1) and appended to the page vector (grow x1.5+4, at most x2, at least 4).
// The original nests inline functions (heap wrapper, PoolHeader constructor in po_Alloc, po_Alloc in operator new);
// CodeWarrior inlines nested functions with branches/loops only inside an always_inline region, which covers the
// helpers and their caller. Locals are declared up front in the order the allocator needs; the constructor's
// first argument is the named local `buf` (an argument held in a named local of po_Alloc gives the original
// argument registers, r4 = buf / r5 = n). Same text in every unit (math_8025C6F0.cpp form): shared-header material.
#pragma push
#pragma always_inline on
inline void* K3D_HeapAlloc(void* heap, unsigned long size, unsigned long align) {
    return fn_800401B0(heap, size, align, *(unsigned long*)((char*)fn_80007368(heap) + 0x24));
}
template <> inline TOOdynpool<BV_OOBox>::PoolHeader::PoolHeader(BV_OOBox* buf, unsigned long cnt) {
    unsigned long k;
    char* it;
    freeHead = 0;
    capacity = cnt;
    used = 0;
    if (buf != 0) {
        items = (char*)buf;
    } else {
        items = (char*)(this + 1);
    }
    it = items;
    for (k = 0; k < cnt - 1; k++) {
        *(unsigned long*)it = k + 1;
        it += 0x28;
    }
    *(long*)it = -1;
}
template <> inline BV_OOBox* TOOdynpool<BV_OOBox>::po_Alloc() {
    unsigned long al;
    unsigned long hdr;
    void* page;
    unsigned long size;
    unsigned long c;
    unsigned long i;
    unsigned long rem;
    BV_OOBox* buf;
    PoolHeader* ph;
    unsigned long last;
    for (i = 0; i < count; i++) {
        BV_OOBox* p = pages[i]->po_AllocItem();
        if (p != 0) {
            return p;
        }
    }
    al = align;
    rem = 0x10 % al;
    hdr = ((rem != 0) ? al - rem : 0) + 0x10;
    size = hdr + perPage * 0x28;
    page = K3D_HeapAlloc(lbl_804A807C, size, al);
    ph = new (page) PoolHeader(buf = (BV_OOBox*)((char*)page + hdr), perPage);
    long ok;
    if (pages == 0 || count == capacity) {
        unsigned long want = (capacity * 3) / 2 + 4;
        if (want > capacity * 2) {
            want = capacity * 2;
        }
        if (want < 4) {
            want = 4;
        }
        ok = fn_800179D0(this, want);
    } else {
        ok = 1;
    }
    if (ok != 0) {
        pages[count] = ph;
        c = count + 1;
        if (c > capacity) {
            fn_800179D0(this, c);
        }
        count = c;
    }
    last = count - 1;
    return pages[last]->po_AllocItem();
}
inline void* BV_OOBox::operator new(unsigned long) {
    return lbl_8054DB48->po_Alloc();
}

// ---- 0x802A4E98: constructor of the render object (base ctor, sub-objects, pool-backed bounding box: same code
//      as K3D_EFFects::K3D_EFFects in render_80241508.cpp).
extern "C" RVis* fn_802A4E98(RVis* self) {
    BV_OOBox* obj;
    __ct__10K3D_visualFv(self);
    self->vptr = lbl_804715E0;
    self->p20 = 0;
    self->fmt48 = 0;
    __ct__18K3D_VisualInstanceFv(&self->gi4c);
    self->p1cc = 0;
    self->p1d0 = 0;
    self->n1dc = 0;
    self->w104 = self;
    self->p10c = 0;
    self->mode = 3;
    memset((char*)self + 0x1ec, 0, 0x20);
    memset(self->p24, 0, 0x24);
    MTH_SetDefaultBox((MTH_tt_Box*)self->p24);
    obj = new BV_OOBox;
    self->bv14 = (BV_BoundingVolume*)obj;
    SetBV__19K3D_GraphicInstanceFP17BV_BoundingVolume(&self->gi4c, (BV_BoundingVolume*)obj);
    self->w60 = 0xC42F5;
    self->w60 &= ~4UL;
    self->w60 &= ~0x80UL;
    self->b11a = 1;
    self->b119 = 3;
    self->b11e = 0;
    return self;
}
#pragma pop

// ---- 0x802A511C: destructor (delete when del > 0).
extern "C" RVis* fn_802A511C(RVis* self, short del) {
    if (self) {
        self->vptr = lbl_804715E0;
        fn_802A5248(self);
        __dt__18K3D_VisualInstanceFv(&self->gi4c, -1);
        __dt__10K3D_visualFv(self, 0);
        if (del > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// ---- 0x802A5198: drop the format object and the stream pointer.
extern "C" long fn_802A5198(RVis* self) {
    if (self->p1cc) {
        delete (RDel*)self->p1cc;
        self->p1cc = 0;
    }
    if (self->p20) {
        if (self->mode == 1 || self->mode == 2) fn_80275464(RootDev(), self->p20);
        self->p20 = 0;
    }
    if (self->p1d0) {
        fn_800403C4(lbl_804A807C, self->p1d0);
        self->p1d0 = 0;
    }
    return 1;
}

// ---- 0x802A5248: release all owned objects.
extern "C" void fn_802A5248(RVis* self) {
    fn_802A5760(self);
    fn_802A5198(self);
    ReleaseVertexFormat__23K3D_VertexFormatManagerFP16K3D_VertexFormat(
        *(void**)(lbl_8054E178 + 0x19E58), self->fmt48);
    self->fmt48 = 0;
    if (self->p10c) {
        fn_8022A8A8(self->p10c);
        self->p10c = 0;
    }
    if (self->bv14) {
        Release__17BV_BoundingVolumeFv(self->bv14);
        self->bv14 = 0;
    }
    SetBV__19K3D_GraphicInstanceFP17BV_BoundingVolume(&self->gi4c, 0);
}

// ---- 0x802A52D0: release, then the virtual delete when the check passes.
extern "C" void fn_802A52D0(RVis* self) {
    if (fn_80031E0C(self)) {
        fn_802A5248(self);
        delete (RDel*)self;
    }
}

// ---- 0x802A532C: OR the masks of the table entries; 0x2002 on a missing table.
// NONMATCHING: 99.4% table pointer / count registers swapped in the loop (logic verified)
extern "C" unsigned long fn_802A532C(RVis* self) {
    RTab* t = self->p10c;
    unsigned long mask = 0;
    if (t == 0 || t->h02 == 0) return 0x2002;
    if (self->p1d0 == 0) return 0x2002;
    if (t->en0c) fn_8022AC14(t);
    for (unsigned long i = 0; i < (unsigned long)self->n1f0; i++) {
        RTab* t2 = self->p10c;
        RMask* m;
        if (self->p1d0[i].idx >= t2->h02) m = (RMask*)t2->arr[t2->h02 - 1];
        else m = (RMask*)t2->arr[self->p1d0[i].idx];
        if (m) mask |= m->m18;
    }
    return mask;
}

// ---- 0x802A5414: set the vertex format 0x1b.
extern "C" long fn_802A5414(RVis* self) {
    SetVertexFormat__23K3D_VertexFormatManagerFPP16K3D_VertexFormatUl(
        *(void**)(lbl_8054E178 + 0x19E58), &self->fmt48, 0x1b);
    return 0x1b;
}

// ---- 0x802A544C: fill the index stream (types 1, 2, 4 = byte, half, word; 6 entries per quad).
extern "C" void fn_802A544C(RVis* self) {
    RB* b = *(self->p1cc->pc);
    unsigned char* p8 = b->p14;
    for (unsigned long i = 0; i < self->n1dc; i++) {
        switch (b->w0c) {
        case 1:
            p8[0] = i * 4;
            p8[1] = i * 4 + 1;
            p8[2] = i * 4 + 2;
            p8[3] = i * 4 + 2;
            p8[4] = i * 4 + 3;
            p8[5] = i * 4;
            p8 += 6;
            break;
        case 2:
            ((unsigned short*)p8)[0] = i * 4;
            ((unsigned short*)p8)[1] = i * 4 + 1;
            ((unsigned short*)p8)[2] = i * 4 + 2;
            ((unsigned short*)p8)[3] = i * 4 + 2;
            ((unsigned short*)p8)[4] = i * 4 + 3;
            ((unsigned short*)p8)[5] = i * 4;
            p8 += 12;
            break;
        case 4:
            ((unsigned long*)p8)[0] = i * 4;
            ((unsigned long*)p8)[1] = i * 4 + 1;
            ((unsigned long*)p8)[2] = i * 4 + 2;
            ((unsigned long*)p8)[3] = i * 4 + 2;
            ((unsigned long*)p8)[4] = i * 4 + 3;
            ((unsigned long*)p8)[5] = i * 4;
            p8 += 0x18;
            break;
        }
    }
}

// ---- 0x802A5540: create the stream objects and the vertex-format state; returns 1 on success.
extern "C" long fn_802A5540(RVis* self) {
    if (self->n1d8 == 0 || self->n1dc == 0) return 0;
    if (self->n1f4 == 0) return 0;
    if (self->p1d0 != 0) return 0;
    if (self->p1cc != 0) return 0;
    unsigned long n = self->n1f4 * 0x24;
    if (self->p20 == 0) {
        unsigned char m = self->mode;
        if (m == 2) {
            self->p20 = (RBuf*)fn_80276FD4(RootDev());
        } else if (m == 1) {
            self->p20 = (RBuf*)CreateStatic__27K3D_VertexBufferManager_WIIFUlUl(RootDev(), n, 0);
        }
    }
    RHeap* hp = fn_80007368(lbl_804A807C);
    self->p1d0 = (RIdx*)fn_800400DC(lbl_804A807C, 4, hp->w24);
    memset(self->p1d0, 0, 4);
    hp = fn_80007368(lbl_804A807C);
    void* o = fn_800400DC(lbl_804A807C, 0x2c, hp->w24);
    if (o) o = fn_80275D18(o, 1, 1, 0);
    self->p1cc = (RA*)o;
    unsigned long fmt = ((unsigned long)self->n1f8 < 0x100) ? 1 : 2;
    self->p1cc->b14 = 0;
    ((RA_vt*)self->p1cc)->f3(0, self->n1f8, fmt, -1, 0);
    fn_802A544C(self);
    return 1;
}

// ---- 0x802A56CC: finish the object (format, index, table) and record the vertex count from the virtual at 0x4c.
extern "C" void fn_802A56CC(RVis* self, void* p4) {
    if (*(void**)((char*)p4 + 0xc0)) fn_8022ABB4(*(void**)((char*)p4 + 0xc0));
    fn_802A5760(self);
    fn_802A5198(self);
    fn_802A4CA4(self);
    fn_802A5540(self);
    if (self->p1d0) self->p1d0->idx = self->h204;
    long r = ((RVis_vt*)self)->f17(0, 0);
    *(long*)((char*)p4 + 0x10) = r;
}

// ---- 0x802A5760: release the stream and reset the write mask bits.
extern "C" void fn_802A5760(RVis* self) {
    RA* a = self->p1cc;
    if (a && a->h10) fn_802762D4(a);
    if ((self->mode == 1 || self->mode == 2) && self->p20) {
        RBuf* p = self->p20;
        p->w1c = (p->w1c & 0xC0000000) | 0x3FFFFFFF;
    }
}
