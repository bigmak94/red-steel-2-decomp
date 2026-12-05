// Render object (K3D_visual subclass, class name not known yet) at 0x802A4650-0x802A57DC: vertex-buffer
// lock/fill helpers, the strip builder (fn_802A4910) and the ctor/dtor/release of the object.
// Object fields: 0x1cc = vertex format object (RA), 0x1d0 = index table (RIdx), 0x1d4 = segment list (RIEnt),
// 0x1e0/0x1e4 = fill value and radius, 0x1e8 = mode byte (1 = static, 2 = dynamic, 3 = pool-backed),
// 0x1f0..0x1fc = counts and strides for the vertex/index streams, 0x204 = index base.
#include "LyN/lyn.h"

struct BV_BoundingVolume;
struct BV_OOBox;
struct K3D_VertexFormat;
struct MTH_tt_Box;

template <class T> struct TOOdynpool {
    struct PoolHeader { T* po_AllocItem(); };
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
extern void* lbl_8054DB48;             // pool holder (pointer loaded from the sda word)
extern char lbl_804C1FD0[0x34];        // static stream state (RBuf)

// Writable views of the globals above.
struct RBuf;
struct RHold;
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
    unsigned long w14;                 // 0x14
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

struct RHold {                         // pool holder
    RPoolHdr** pools;                  // 0x00
    unsigned long count;               // 0x04
    unsigned long cap;                 // 0x08
    unsigned long perBlock;            // 0x0c
    unsigned long align;               // 0x10
};

struct RItem {                         // pool item (0x28 bytes): free-list link first
    long next;
    char pad[0x24];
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
extern "C" void __ct__8BV_OOBoxFv(void* self);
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
extern "C" void* fn_80275464(void* dev);
extern "C" void* fn_80276FD4(void* dev);
extern "C" void* fn_80275D18(void* obj, unsigned long a, unsigned long b, unsigned long c);
extern "C" void fn_802A4650(RVis* self, unsigned short v);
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

// Virtual slot read: slot offset as in the asm (8 + 4 * index).
inline void* VSlot(void* obj, unsigned long off) { return *(void**)((char*)*(void**)obj + off); }

inline RDev* RootDev() { return *(RDev**)(lbl_8054E178 + 0x8e0); }

// ---- 0x802A4650: store the id (u16 at +4) and the low 16 bits of field 0x1f8 (u16 at +6) into the format record,
//      then store field 0x1f4 through the buffer pointer.
// NONMATCHING: 90% register order of the two stores (logic exact)
extern "C" void fn_802A4650(RVis* self, unsigned short v) {
    RA* a = self->p1cc;
    unsigned short lo = v;
    unsigned short hi = (unsigned short)self->n1f8;
    RP* p = a->p8;
    p->h6 = hi;
    p->h4 = lo;
    (*self->p1cc->pc)->w00 = self->n1f4;
}

// ---- 0x802A4684: lock the vertex stream for mode 1/2/3 and fill the three segment offsets (returns 1 on success).
// NONMATCHING: 91% register allocation of the mode branches
extern "C" long fn_802A4684(RVis* self, RBuf* p2, unsigned long* out) {
    unsigned long n = 0;
    RBuf* r30;
    if (self->mode != 3) {
        RBuf* p = self->p20;
        if (p == 0) return 0;
        RDev* dev = RootDev();
        unsigned long c = 0;
        if (p->p20 == 0) c = ((dev->w00 & 0xFFFFFF) - (p->w1c & 0x3FFFFFFF)) == 0;
        if (c) return 0;
    }
    if ((unsigned char)(self->mode - 2) <= 1) n = self->n1f4 * 0x24;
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
// NONMATCHING: 90% stack slots of the locals, loop-carried pointers and one extra branch
extern "C" long fn_802A4910(RVis* self, void** out) {
    MTH_tt_Vector3 q[4];
    MTH_tt_Vector3 rt[4];
    float uv[8];
    MTH_tt_Vector3 up38, d2c, rt20, prev, t8;
    unsigned long k, j;
    // 4 UV pairs: (0,0), (0,1), (1,1), (1,0)
    uv[0] = 0.0f; uv[1] = 0.0f; uv[2] = 0.0f; uv[3] = 1.0f;
    uv[4] = 1.0f; uv[5] = 1.0f; uv[6] = 1.0f; uv[7] = 0.0f;
    for (k = 0; k < self->n1d8; k++) {
        up38.x = 0.0f;
        up38.y = 0.0f;
        up38.z = self->f1e4;
        if (((RIEnt*)((char*)self->p1d4 + k * 12))->count == 0) continue;
        for (j = 0; j < ((RIEnt*)((char*)self->p1d4 + k * 12))->count; j++) {
            RIEnt* e = (RIEnt*)((char*)self->p1d4 + k * 12);
            MTH_tt_Vector3* A = (MTH_tt_Vector3*)(e->A + j * 12);
            MTH_tt_Vector3* B = (MTH_tt_Vector3*)(e->B + j * 12);
            fn_80010CE0(&t8, A, B);
            float len = fn_8001B77C(&t8);
            if (len > 0.01f) {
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
                {
                    register const MTH_tt_Vector3* _s = &rt20;
                    register MTH_tt_Vector3* _d0 = &rt[0];
                    register MTH_tt_Vector3* _d1 = &rt[1];
                    register MTH_tt_Vector3* _d2 = &rt[2];
                    register MTH_tt_Vector3* _d3 = &rt[3];
                    asm {
                        psq_l f1, 0(_s), 0, 0
                        psq_l f0, 8(_s), 1, 0
                        psq_st f1, 0(_d0), 0, 0
                        psq_st f0, 8(_d0), 1, 0
                        psq_st f1, 0(_d1), 0, 0
                        psq_st f0, 8(_d1), 1, 0
                        psq_st f1, 0(_d2), 0, 0
                        psq_st f0, 8(_d2), 1, 0
                        psq_st f1, 0(_d3), 0, 0
                        psq_st f0, 8(_d3), 1, 0
                    }
                }
            }
            MTH_M_VecCopy(&q[0], A);
            MTH_Vec3Add(&q[1], A, &up38);
            MTH_Vec3Add(&q[2], B, &up38);
            MTH_M_VecCopy(&q[3], B);
            unsigned long w1e0 = (unsigned long)self->w1e0;
            MTH_M_VecCopy((MTH_tt_Vector3*)out[0], &q[0]);
            MTH_M_VecCopy((MTH_tt_Vector3*)out[1], &rt[0]);
            ((K3D_geometric_tt_UV_*)out[2])->operator=(*(K3D_geometric_tt_UV_*)&uv[0]);
            ((unsigned long*)out[3])[0] = w1e0;
            if (j == 0) {
                MTH_M_VecCopy((MTH_tt_Vector3*)((char*)out[0] + 0x0c), &q[1]);
            } else {
                MTH_M_VecCopy((MTH_tt_Vector3*)((char*)out[0] + 0x0c), &prev);
            }
            MTH_M_VecCopy((MTH_tt_Vector3*)((char*)out[1] + 0x0c), &rt[1]);
            ((K3D_geometric_tt_UV_*)((char*)out[2] + 0x08))->operator=(*(K3D_geometric_tt_UV_*)&uv[2]);
            ((unsigned long*)out[3])[1] = w1e0;
            MTH_M_VecCopy((MTH_tt_Vector3*)((char*)out[0] + 0x18), &q[2]);
            MTH_M_VecCopy((MTH_tt_Vector3*)((char*)out[1] + 0x18), &rt[2]);
            ((K3D_geometric_tt_UV_*)((char*)out[2] + 0x10))->operator=(*(K3D_geometric_tt_UV_*)&uv[4]);
            ((unsigned long*)out[3])[2] = w1e0;
            MTH_M_VecCopy((MTH_tt_Vector3*)((char*)out[0] + 0x24), &q[3]);
            MTH_M_VecCopy((MTH_tt_Vector3*)((char*)out[1] + 0x24), &rt[3]);
            ((K3D_geometric_tt_UV_*)((char*)out[2] + 0x18))->operator=(*(K3D_geometric_tt_UV_*)&uv[6]);
            ((unsigned long*)out[3])[3] = w1e0;
            out[0] = (char*)out[0] + 0x30;
            out[1] = (char*)out[1] + 0x30;
            out[2] = (char*)out[2] + 0x20;
            out[3] = (char*)out[3] + 0x10;
            MTH_M_VecCopy(&prev, &q[2]);
        }
    }
    return 1;
}

// ---- 0x802A4CA4: derive the stream sizes from the count at 0x1dc.
// NONMATCHING: 81% register allocation of the stream sizes
extern "C" void fn_802A4CA4(RVis* self) {
    unsigned long n = self->n1dc;
    self->n1f0 = 1;
    self->w208 = 0;
    self->n1f4 = n * 4;
    self->n1f8 = n * 6;
    self->n1fc = n * 2;
}

// ---- 0x802A4CD4: one-time init of the static stream state, then the per-frame fill. Returns the fill result.
// NONMATCHING: 94% register allocation of the static pool init
extern "C" long fn_802A4CD4(RVis* self) {
    if (!lbl_8054E230) {
        RBuf* b = (RBuf*)lbl_804C1FD0;
        unsigned long z = 0;
        b->w00 = z; b->w04 = z; b->w08 = z; b->w0c = z;
        b->w10 = z; b->w14 = z; b->w18 = z; b->w1c = z;
        b->p20 = (void*)z;
        b->b24 = (unsigned char)z;
        b->p28 = (char*)z;
        b->w2c = z;
        b->w30 = z;
        lbl_8054E230 = 1;
    }
    if (self->n1f4 == 0) return 0;
    self->p1d0->idx = self->h204;
    fn_802A4650(self, 0);
    RBuf* pool = (RBuf*)lbl_804C1FD0;
    unsigned long local[4];
    if (!fn_802A4684(self, pool, local)) return 0;
    long r30 = fn_802A4910(self, (void**)local);
    fn_802A484C(self, pool);
    return r30;
}

// ---- 0x802A4DC4: clear the draw state, draw the mask, run the fill and hand the result to the video root.
// NONMATCHING: 96% virtual call and root store register allocation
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
    if (self->p20 == 0) return 0;
    if (r == 0) return 0;
    unsigned long local = (unsigned long)self->p20;
    ((void (*)(void*, unsigned long, void*, void*, unsigned long))VSlot(lbl_8054E178, 0xd4))(
        lbl_8054E178, p3, self->p1cc, &local, 1);
    return 1;
}

// ---- 0x802A4E98: constructor of the render object (base ctor, sub-objects, pool-backed bounding box).
// NONMATCHING: 80% pool growth registers; flag word 0xC42F5 folded to a constant instead of rlwinm
extern "C" RVis* fn_802A4E98(RVis* self) {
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

    RHold* h = (RHold*)lbl_8054DB48;
    unsigned long i;
    BV_OOBox* obj = 0;
    for (i = 0; i < h->count; i++) {
        obj = (BV_OOBox*)h->pools[i]->po_AllocItem();
        if (obj) goto found;
    }
    {
        unsigned long r26 = h->align;
        unsigned long pb = h->perBlock;
        unsigned long rem = 0x10 - (0x10 / r26) * r26;
        unsigned long r27 = 0x10 + (rem ? (r26 - rem) : 0);
        unsigned long size = r27 + pb * 0x28;
        RHeap* hp = fn_80007368(lbl_804A807C);
        RItem* nb = (RItem*)fn_800401B0(lbl_804A807C, size, r26, hp->w24);
        if (nb) {
            unsigned long* hw = (unsigned long*)nb;
            hw[0] = 0;
            hw[1] = h->perBlock;
            hw[2] = 0;
            char* q = (char*)nb + r27;
            RItem* it = (RItem*)(q ? q : (char*)nb + 0x10);
            hw[3] = (unsigned long)it;
            RItem* cur = it;
            unsigned long m1 = h->perBlock - 1;
            for (unsigned long n = 0; n < m1; n++) {
                cur->next = (long)(n + 1);
                cur = (RItem*)((char*)cur + 0x28);
            }
            cur->next = -1;
        }
        long ok;
        if (h->pools != 0 && h->count != h->cap) {
            ok = 1;
        } else {
            unsigned long cap = h->cap;
            unsigned long nc = cap * 3 / 2 + 4;
            unsigned long mx = cap * 2;
            if (nc > mx) nc = mx;
            if (nc < 4) nc = 4;
            ok = fn_800179D0(h, nc);
        }
        if (ok) {
            RPoolHdr** pl = h->pools;
            unsigned long cnt = h->count;
            pl[cnt] = (RPoolHdr*)nb;
            unsigned long nc2 = h->count + 1;
            if (nc2 > h->cap) fn_800179D0(h, nc2);
            h->count = nc2;
        }
        RPoolHdr** pl2 = h->pools;
        unsigned long cnt2 = h->count;
        obj = (BV_OOBox*)pl2[cnt2 - 1]->po_AllocItem();
    }
found:
    if (obj) __ct__8BV_OOBoxFv(obj);
    self->bv14 = (BV_BoundingVolume*)obj;
    SetBV__19K3D_GraphicInstanceFP17BV_BoundingVolume(&self->gi4c, (BV_BoundingVolume*)obj);
    unsigned long flags = 0xC42F5;
    flags &= ~4UL;
    flags &= ~0x80UL;
    self->b11a = 1;
    self->b119 = 3;
    self->w60 = flags;
    self->b11e = 0;
    return self;
}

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
// NONMATCHING: 95.5% vptr reloaded through r0 instead of r3
extern "C" long fn_802A5198(RVis* self) {
    RA* a = self->p1cc;
    if (a) {
        ((void (*)(void*, unsigned long))VSlot(a, 8))(a, 1);
        self->p1cc = 0;
    }
    if (self->p20) {
        unsigned char m = self->mode;
        if ((unsigned char)(m - 1) <= 1) fn_80275464(RootDev());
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
// NONMATCHING: 91% vptr reloaded early
extern "C" void fn_802A52D0(RVis* self) {
    if (fn_80031E0C(self)) {
        fn_802A5248(self);
        if (self) ((void (*)(void*, unsigned long))VSlot(self, 8))(self, 1);
    }
}

// ---- 0x802A532C: OR the masks of the table entries; 0x2002 on a missing table.
// NONMATCHING: 95% register allocation of the mask loop
extern "C" unsigned long fn_802A532C(RVis* self) {
    RTab* t = self->p10c;
    unsigned long mask = 0;
    if (t == 0 || t->h02 == 0) return 0x2002;
    if (self->p1d0 == 0) return 0x2002;
    if (t->en0c) fn_8022AC14(t);
    unsigned long cnt = self->n1f0;
    if (cnt != 0) {
        RTab* t2 = self->p10c;
        unsigned long off = 0;
        for (unsigned long i = 0; i < cnt; i++, off += 4) {
            RIdx* e = (RIdx*)((char*)self->p1d0 + off);
            RMask* m;
            if (e->idx >= t2->h02) m = (RMask*)t2->arr[t2->h02 - 1];
            else m = (RMask*)t2->arr[e->idx];
            if (m) mask |= m->m18;
        }
    }
    return mask;
}

// ---- 0x802A5414: set the vertex format 0x1b.
extern "C" long fn_802A5414(RVis* self) {
    SetVertexFormat__23K3D_VertexFormatManagerFPP16K3D_VertexFormatUl(
        *(void**)(lbl_8054E178 + 0x19E58), &self->fmt48, 0x1b);
    return 0x1b;
}

// ---- 0x802A544C: fill the index stream (types 1, 2, 4 = byte, half, word; 6 entries per vertex).
// NONMATCHING: 87% register allocation of the per-case index values (logic verified).
extern "C" void fn_802A544C(RVis* self) {
    RB* b = *(self->p1cc->pc);
    unsigned long i;
    unsigned long base = 0;
    unsigned char* p8 = b->p14;
    for (i = 0; i < self->n1dc; i++) {
        switch (b->w0c) {
        case 1: {
            unsigned char* d = (unsigned char*)p8;
            d[0] = (unsigned char)base;
            d[1] = (unsigned char)(base + 1);
            d[2] = (unsigned char)(base + 2);
            d[3] = (unsigned char)(base + 2);
            d[4] = (unsigned char)(base + 3);
            d[5] = (unsigned char)base;
            p8 += 6;
            break;
        }
        case 2: {
            unsigned short* d = (unsigned short*)p8;
            d[0] = (unsigned short)base;
            d[1] = (unsigned short)(base + 1);
            d[2] = (unsigned short)(base + 2);
            d[3] = (unsigned short)(base + 2);
            d[4] = (unsigned short)(base + 3);
            d[5] = (unsigned short)base;
            p8 += 12;
            break;
        }
        case 4: {
            unsigned long* d = (unsigned long*)p8;
            d[0] = base;
            d[1] = base + 1;
            d[2] = base + 2;
            d[3] = base + 2;
            d[4] = base + 3;
            d[5] = base;
            p8 += 0x18;
            break;
        }
        default:
            break;
        }
        base += 4;
    }
}

// ---- 0x802A5540: create the stream objects and the vertex-format state; returns 1 on success.
// NONMATCHING: 84% carry-based format select and register allocation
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
    self->p1cc->w14 &= 0x00FFFFFF;
    unsigned long fmt = (self->n1f8 >= 0x100) ? 2 : 1;
    ((void (*)(void*, unsigned long, unsigned long, unsigned long, long, unsigned long))VSlot(self->p1cc, 0x14))(
        self->p1cc, 0, self->n1f8, fmt, -1, 0);
    fn_802A544C(self);
    return 1;
}

// ---- 0x802A56CC: finish the object (format, index, table) and record the vertex count from the virtual at 0x4c.
// NONMATCHING: 95% vptr reloaded early
extern "C" void fn_802A56CC(RVis* self, void* p4) {
    if (*(void**)((char*)p4 + 0xc0)) fn_8022ABB4(*(void**)((char*)p4 + 0xc0));
    fn_802A5760(self);
    fn_802A5198(self);
    fn_802A4CA4(self);
    fn_802A5540(self);
    if (self->p1d0) self->p1d0->idx = self->h204;
    long r = ((long (*)(void*, unsigned long, unsigned long))VSlot(self, 0x4c))(self, 0, 0);
    *(long*)((char*)p4 + 0x10) = r;
}

// ---- 0x802A5760: release the stream and reset the write mask bits.
// NONMATCHING: 99.8% register allocation of the reset
extern "C" void fn_802A5760(RVis* self) {
    RA* a = self->p1cc;
    if (a && a->h10) fn_802762D4(a);
    unsigned char m = self->mode;
    if ((unsigned char)(m - 1) <= 1 && self->p20) {
        RBuf* p = self->p20;
        p->w1c = (p->w1c & 0xC0000000) | 0x3FFFFFFF;
    }
}
