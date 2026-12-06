// K3D_PARticule_Elem particle emitter, continued: VB lock / unlock, the vertex fill routines and the
// geometric octree at 0x8029CA7C-0x802A282C. Packet D0160.
// Layout notes (same as render_8029B798.cpp): +0x00 VB ptr (buf0), +0x04 VB object (vb4), +0x08 heap buffer,
// +0x24 state byte (1 static, 2 dynamic, 3 dynamic+lock), +0x28 flags, +0x2C params, +0x54 vertex count.
#pragma pool_data on
#pragma readonly_strings on
#include "LyN/lyn.h"

#define U32(p, off) (*(unsigned long*)((char*)(p) + (off)))
#define U16(p, off) (*(unsigned short*)((char*)(p) + (off)))
#define U8(p, off)  (*(unsigned char*)((char*)(p) + (off)))
#define PTR(p, off) (*(char**)((char*)(p) + (off)))

extern char lbl_804A807C[0x480];             // K3D heap manager
extern char* lbl_8054E178;                   // K3D root (char view, offsets from the asm)
extern float lbl_8054F060;                   // 0.0f
#define ROOT_PTR(off) (*(char**)(lbl_8054E178 + (off)))
#define ROOT_U32(off) (*(unsigned long*)(lbl_8054E178 + (off)))

// K3D vertex buffer as used here: +0x00/+0x04/+0x08 lock offsets, +0x14 size, +0x28 mapped ptr, +0x2C/+0x30 flush
struct K3D_VertexBuffer_S {
    unsigned long a0;
    unsigned long a4;
    unsigned long a8;
    char p0C[8];
    unsigned long n14;
    char p18[0x10];
    unsigned char* p28;
    unsigned long n2C;
    unsigned long n30;
};

struct PAR_p_VBdataNOL { unsigned char* p0; unsigned char* p4; unsigned char* p8; };

struct K3D_PARticule_Elem;
struct K3D_VisualInstance;
class K3D { public: void DrawCurrentMaskOr(unsigned long mask); };
extern "C" void fn_8029D4B4(K3D_PARticule_Elem* self, unsigned long a);
extern "C" void fn_8029F470(K3D_PARticule_Elem* self);

extern "C" void DCStoreRangeNoSync(void* p, unsigned long n);
extern "C" void DCFlushRangeNoSync(void* p, unsigned long n);
extern "C" int bAreFrameAndLODValid__28K3D_VertexBufferManager_BaseFP16K3D_VertexBufferUl(void* vbm, void* vb, unsigned long a);
extern "C" int LockStorage__27K3D_VertexBufferManager_WIIFUlUlP16K3D_VertexBufferPPvb(void* vbm, unsigned long off, unsigned long a, void* vb, void* d, unsigned char lock);
extern "C" void fn_80245AD0(void* vbm, void* vb, void* d, unsigned long mode);
extern "C" void fn_8029C2A4(K3D_PARticule_Elem* self);

struct K3D_tt_Particule;
class K3D_PARticule_Elem {
public:
    int LockVertexBufferNOL(K3D_VertexBuffer_S* vb, PAR_p_VBdataNOL* d);
    void SetParams();
    void FillParticuleVertexBufferBLD(unsigned long a);
    void FillParticuleVertexBufferLight(unsigned long a);
    void RecomputeTrailPosCramp(K3D_tt_Particule* pp);
    unsigned long u32MulColor(unsigned long a, unsigned long b);
    int SetPARticuleGeometry(K3D_VisualInstance* vi);
    K3D_VertexBuffer_S* buf0;            // +0x00
    void* vb4;                           // +0x04
    void* buf8;                          // +0x08
    unsigned long w0C;                   // +0x0C
    void* tex10;                         // +0x10
    long w14;                            // +0x14
    unsigned long w18;                   // +0x18
    float f1C;                           // +0x1C
    void* mat20;                         // +0x20
    unsigned char state24;               // +0x24
    unsigned char p25;
    unsigned short u26;                  // +0x26
    unsigned long flags28;               // +0x28
    char* params2C;                      // +0x2C
    unsigned long w30;                   // +0x30
    unsigned long w34;                   // +0x34
    void* buf38;                         // +0x38
    float f3C;                           // +0x3C
    float f40;                           // +0x40
    unsigned long w44;                   // +0x44
    float f48;                           // +0x48
    unsigned long w4C;                   // +0x4C
    float f50;                           // +0x50
    unsigned long w54;                   // +0x54
    unsigned long w58;                   // +0x58
    unsigned long w5C;                   // +0x5C
    unsigned long w60;                   // +0x60
    unsigned long w64;                   // +0x64
    unsigned long w68;                   // +0x68
    float f6C;                           // +0x6C
    unsigned long w70;                   // +0x70
    unsigned long w74;                   // +0x74
};

int K3D_PARticule_Elem::LockVertexBufferNOL(K3D_VertexBuffer_S* vb, PAR_p_VBdataNOL* d) {
    unsigned long off = 0;
    if (state24 != 3) {
        if (buf0 == 0) return 0;
        if (bAreFrameAndLODValid__28K3D_VertexBufferManager_BaseFP16K3D_VertexBufferUl(ROOT_PTR(0x8E0), buf0, 0)) return 1;
    }
    if (state24 == 2 || state24 == 3) off = w54 * 0x18;
    if (state24 == 2) {
        vb = buf0;
        LockStorage__27K3D_VertexBufferManager_WIIFUlUlP16K3D_VertexBufferPPvb(ROOT_PTR(0x8E0), off, 0, vb, d, 0);
    } else if (state24 == 1) {
        vb = buf0;
        fn_80245AD0(ROOT_PTR(0x8E0), vb, d, 1);
    } else if (state24 == 3) {
        LockStorage__27K3D_VertexBufferManager_WIIFUlUlP16K3D_VertexBufferPPvb(ROOT_PTR(0x8E0), off, 0, vb, d, 1);
    } else {
        return 0;
    }
    vb->a8 = w54 * 12;
    vb->a0 = vb->a8 + (w54 * 4);
    d->p8 = d->p0 + vb->a8;
    d->p4 = d->p0 + vb->a0;
    return 2;
}

// UnLockVertexBuffer (R4 name, symbol kept): store / flush the VB range according to state24.
extern "C" void fn_8029CBD8(K3D_PARticule_Elem* self, K3D_VertexBuffer_S* vb) {
    switch (self->state24) {
    case 2: {
        K3D_VertexBuffer_S* b = self->buf0;
        char* vbm = ROOT_PTR(0x8E0);
        DCStoreRangeNoSync(b->p28, b->n14);
        U32(vbm, 0x1C) = 1;
        break;
    }
    case 1: {
        K3D_VertexBuffer_S* b = self->buf0;
        char* vbm = ROOT_PTR(0x8E0);
        U32(vbm, 0x1C) = 1;
        DCFlushRangeNoSync(b->p28 + b->n2C, b->n30);
        b->n30 = 0;
        break;
    }
    case 3: {
        char* vbm = ROOT_PTR(0x8E0);
        DCStoreRangeNoSync(vb->p28, vb->n14);
        U32(vbm, 0x1C) = 1;
        self->buf0 = vb;
        break;
    }
    }
}

// NONMATCHING: 67.7% operand order of the channel products differs (logic verified)
// Colour modulate: per-channel (a * b) >> 8 for ARGB; b == 0xFFFFFFFF keeps a, b == 0 gives 0.
unsigned long K3D_PARticule_Elem::u32MulColor(unsigned long a, unsigned long b) {
    if (b == 0xFFFFFFFF) return a;
    if (b == 0) return 0;
    unsigned long rr = ((a & 0x00FF0000) >> 16) * ((b & 0x00FF0000) >> 16);
    unsigned long gg = ((a & 0x0000FF00) >> 8) * ((b & 0x0000FF00) >> 8);
    unsigned long bb = (a & 0xFF) * (b & 0xFF);
    unsigned long aa = (a >> 24) * (b >> 24);
    unsigned long t = (bb >> 8) | (gg & 0xFFFFFF00);
    t = (((rr >> 8)) << 16) | t;
    return (((aa >> 8)) << 24) | t;
}

extern "C" void fn_80033584(MTH_tt_Vector3* out, MTH_tt_Vector3* in, void* params);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);
extern "C" void MTH_Matrix44Vec3Transform__FP14MTH_tt_Vector3PC15MTH_tt_Matrix44PC14MTH_tt_Vector3(MTH_tt_Vector3* o, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* v);
void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

// NONMATCHING: 63.2% float temporaries live in more FPRs than the target (logic verified)
// Re-spline the trail samples of particle pp (samples of 0x28 bytes, count params+0x14C) between its head and tail
// indices (u16 +0x130 / +0x132): Hermite-style cramp per axis, one sample per step.
void K3D_PARticule_Elem::RecomputeTrailPosCramp(K3D_tt_Particule* pp) {
    char* p = (char*)pp;
    char* prm = params2C;
    unsigned long n = U32(prm, 0x14C);
    if (n < 2) return;
    char* trail = PTR(p, 0x12C);
    if (trail == 0) return;
    unsigned short start = U16(p, 0x130);
    unsigned short end = U16(p, 0x132);
    if (start > end) return;
    unsigned long diff = end - start;
    long cnt = (long)((float)diff * *(float*)(prm + 0x15C));
    if (cnt == 0) return;
    unsigned long r8 = (start + cnt) % n;
    unsigned long nxt = (r8 + 1) % n;
    MTH_tt_Vector3 sp14;
    MTH_tt_Vector3 sp20;
    MTH_tt_Vector3 sp2C;
    MTH_tt_Vector3 sp38;
    sp14 = *(MTH_tt_Vector3*)(trail + r8 * 0x28);
    fn_80010CE0(&sp38, (MTH_tt_Vector3*)(trail + nxt * 0x28), (MTH_tt_Vector3*)(trail + r8 * 0x28));
    fn_80033584(&sp38, &sp38, prm);
    fn_80015FD4(&sp38, &sp38, *(float*)(prm + 0x160));
    MTH_Matrix44Vec3Transform__FP14MTH_tt_Vector3PC15MTH_tt_Matrix44PC14MTH_tt_Vector3(&sp2C, (MTH_tt_Matrix44*)PTR(this, 0x68), (MTH_tt_Vector3*)(p + 0x5C));
    fn_80033584(&sp2C, &sp2C, prm);
    fn_80015FD4(&sp2C, &sp2C, *(float*)(prm + 0x164));
    MTH_Matrix44Vec3Transform__FP14MTH_tt_Vector3PC15MTH_tt_Matrix44PC14MTH_tt_Vector3(&sp20, (MTH_tt_Matrix44*)PTR(this, 0x68), (MTH_tt_Vector3*)(p + 0x100));
    MTH_Vec3Add(&sp20, &sp20, (MTH_tt_Vector3*)(PTR(this, 0x68) + 0x80));
    unsigned long r4 = start;
    long i = 0;
    while ((long)r4 != (long)end) {
        if (i == cnt) return;
        float t = (float)i / (float)cnt;
        MTH_tt_Vector3 o;
        {
            float m0, m1;
            float d = sp14.x - sp20.x;
            if (sp14.x == sp20.x) {
                m0 = 0.0f;
                m1 = 0.0f;
            } else {
                m0 = sp2C.x / d;
                m1 = sp38.x / d;
            }
            float a = (m1 - 2.0f) + m0;
            float b = (1.0f - m0) - a;
            float q = a * t + b;
            q = t * q + m0;
            q = t * q;
            o.x = q * d + sp20.x;
        }
        {
            float m0, m1;
            float d = sp14.y - sp20.y;
            if (sp14.y == sp20.y) {
                m0 = 0.0f;
                m1 = 0.0f;
            } else {
                m0 = sp2C.y / d;
                m1 = sp38.y / d;
            }
            float a = (m1 - 2.0f) + m0;
            float b = (1.0f - m0) - a;
            float q = a * t + b;
            q = t * q + m0;
            q = t * q;
            o.y = q * d + sp20.y;
        }
        {
            float m0, m1;
            float d = sp14.z - sp20.z;
            if (sp14.z == sp20.z) {
                m0 = 0.0f;
                m1 = 0.0f;
            } else {
                m0 = sp2C.z / d;
                m1 = sp38.z / d;
            }
            float a = (m1 - 2.0f) + m0;
            float b = (1.0f - m0) - a;
            float q = a * t + b;
            q = t * q + m0;
            q = t * q;
            o.z = q * d + sp20.z;
        }
        *(MTH_tt_Vector3*)(trail + r4 * 0x28) = o;
        i++;
        r4 = (r4 + 1) % n;
    }
}

// Build the geometry of the visible particles and upload them through the root's render vtable slot.
// NONMATCHING: 99.8% register use of the zero constant (logic verified)
int K3D_PARticule_Elem::SetPARticuleGeometry(K3D_VisualInstance* vi) {
    unsigned long z = 0;
    ROOT_U32(0x434) = z;
    ROOT_U32(0x444) = z;
    ROOT_U32(0x438) = z;
    ROOT_U32(0x448) = z;
    ROOT_U32(0x43C) = z;
    ROOT_U32(0x44C) = z;
    ROOT_U32(0x45C) = z;
    ROOT_U32(0x460) = z;
    ROOT_U32(0x464) = z;
    ((K3D*)lbl_8054E178)->DrawCurrentMaskOr(0x800);
    if (U32(params2C, 0x244) != w5C) {
        w60 = z;
        w64 = z;
        return 0;
    }
    SetParams();
    if (w74 != 0) {
        fn_8029F470(this);
    } else {
        unsigned long fl = U32(params2C, 0x240);
        if ((fl & 0x200000) && U32(params2C, 0x294) != 0) {
            FillParticuleVertexBufferBLD(1);
        } else if (fl & 0x800000) {
            FillParticuleVertexBufferLight(1);
        } else {
            fn_8029D4B4(this, 1);
        }
    }
    if (buf0 == 0) return 0;
    void* tmp = buf0;
    ROOT_U32(0x19E5C) = U32(vi, 0x148);
    if (w74 != 0) {
        ((void (*)(void*, unsigned long, void*, void**, unsigned long))((*(void***)lbl_8054E178)[53]))(
            lbl_8054E178, U32(vi, 0x148), vb4, &tmp, 1);
    } else {
        ((void (*)(void*, unsigned long, void*, void**, unsigned long))((*(void***)lbl_8054E178)[53]))(
            lbl_8054E178, U32(vi, 0x148), ROOT_PTR(0xF4), &tmp, 1);
    }
    return 1;
}

// ----------------------------------------------------------------------------------------------------------------
// K3D_geometric_Octree (0x802A0F2C..): bounding box +0x00..+0x14, u16 count +0x18, u16 +0x1A, node array +0x1C.
// Node (12 bytes): +0x06 u16 flags, +0x08 pointer to a block whose +0x04 word is a second pointer.
struct K3D_geometric_Octree_Node { unsigned long w0; unsigned short w4; unsigned short flags6; char* p8; };

extern float lbl_8054FA40;
extern float lbl_8054F078;
extern float lbl_8054F1B0;
extern "C" double floor(double x);
extern "C" double ceil(double x);
extern char lbl_804A807C[0x480];
extern "C" void fn_800403C4(void* heap, void* p);
inline void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }   // K3D heap free

class K3D_geometric_Octree {
public:
    K3D_geometric_Octree();
    ~K3D_geometric_Octree();
    unsigned short GetNumElements(unsigned short i);
    void LoadFromBuffer(unsigned char** pp, unsigned short n);
    void Build(unsigned long freeOld, unsigned long npts, MTH_tt_Vector3* pts, unsigned long nelem, struct K3D_geometric_tt_ElementIT_* elems);
    void BuildMin(unsigned short i, MTH_tt_Vector3 v);
    void BuildMax(unsigned short i, MTH_tt_Vector3 v);
    void recursiveSubdivide(unsigned short i, MTH_tt_Vector3* pts, struct K3D_geometric_tt_ElementIT_* elems, unsigned short* out);
    unsigned short SubdivideNode(unsigned short i, MTH_tt_Vector3* pts, struct K3D_geometric_tt_ElementIT_* elems, unsigned short* out);
    float bmin[3];                       // +0x00
    float bmax[3];                       // +0x0C
    unsigned short count;                // +0x18
    unsigned short w1A;                  // +0x1A
    K3D_geometric_Octree_Node* nodes;    // +0x1C
};

// NONMATCHING: 82.9% float block stored before the integers (logic verified)
K3D_geometric_Octree::K3D_geometric_Octree() {
    float zero = lbl_8054F060;
    count = 0;
    w1A = 0;
    nodes = 0;
    bmin[0] = zero;
    bmin[1] = zero;
    bmin[2] = zero;
    bmax[0] = zero;
    bmax[1] = zero;
    bmax[2] = zero;
}

K3D_geometric_Octree::~K3D_geometric_Octree() {
}

struct K3D_geometric_tt_ElementIT_ { unsigned long w0; char pad[0x14]; };   // 0x18-byte element record
extern "C" void fn_802A14F4(K3D_geometric_Octree* self);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
struct K3D_geometric_Rec8 { unsigned short idx; unsigned short cnt; unsigned short* list; };   // 8-byte node record

extern "C" void* fn_80040290(void* heap, unsigned long size);
extern "C" void fn_80040488(void* heap, void* p);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);

// NONMATCHING: 79.8% register order of the bbox loop and node copy differs (logic verified)
// Build the octree over npts points (only when npts >= 30) with nelem element records.
void K3D_geometric_Octree::Build(unsigned long freeOld, unsigned long npts, MTH_tt_Vector3* pts, unsigned long nelem, struct K3D_geometric_tt_ElementIT_* elems) {
    if (freeOld != 0) fn_802A14F4(this);
    if (npts < 0x1E) return;
    MTH_M_VecCopy((MTH_tt_Vector3*)bmin, pts);
    MTH_M_VecCopy((MTH_tt_Vector3*)bmax, pts);
    for (unsigned long i = 0; i < npts; i++) {
        MTH_tt_Vector3 v = pts[i];
        if (v.x < bmin[0]) bmin[0] = v.x;
        if (v.y < bmin[1]) bmin[1] = v.y;
        if (v.z < bmin[2]) bmin[2] = v.z;
        if (v.x > bmax[0]) bmax[0] = v.x;
        if (v.y > bmax[1]) bmax[1] = v.y;
        if (v.z > bmax[2]) bmax[2] = v.z;
    }
    MTH_tt_Vector3 ext;
    fn_80010CE0(&ext, (MTH_tt_Vector3*)bmax, (MTH_tt_Vector3*)bmin);
    count = 0;
    nodes = 0;
    if (!(ext.x < 2.0f) || !(ext.y < 2.0f) || !(ext.z < 2.0f)) {
        fn_80015FD4(&ext, &ext, 0.00001f);
        fn_80010CE0((MTH_tt_Vector3*)bmin, (MTH_tt_Vector3*)bmin, &ext);
        bmax[0] = bmax[0] + ext.x;
        bmax[1] = bmax[1] + ext.y;
        bmax[2] = bmax[2] + ext.z;
        w1A = 0x18;
        nodes = (K3D_geometric_Octree_Node*)fn_8001CBD8(lbl_804A807C, 0x120);
        BuildMin(0, *(MTH_tt_Vector3*)bmin);
        BuildMax(0, *(MTH_tt_Vector3*)bmax);
        nodes[0].flags6 = (unsigned short)(nelem * 4);
        nodes[0].p8 = (char*)fn_8001CBD8(lbl_804A807C, nelem * 8);
        unsigned long sum = 0;
        for (unsigned long j = 0; j < nelem; j++) sum += elems[j].w0;
        unsigned short* tmp = 0;
        if (nelem != 0) tmp = (unsigned short*)fn_8001CBD8(lbl_804A807C, sum * 2);
        K3D_geometric_Rec8* rec = (K3D_geometric_Rec8*)nodes[0].p8;
        for (unsigned long i = 0; i < nelem; i++) {
            rec->idx = (unsigned short)i;
            rec->cnt = (unsigned short)elems[i].w0;
            if (elems[i].w0 != 0) {
                rec->list = tmp;
                tmp = tmp + elems[i].w0;
                for (unsigned long k = 0; k < elems[i].w0; k++) rec->list[k] = (unsigned short)k;
            } else {
                rec->list = 0;
            }
            rec++;
        }
        count = (unsigned short)(count + 1);
        unsigned short* out = (unsigned short*)fn_80040290(lbl_804A807C, 0x1FFFE);
        recursiveSubdivide(0, pts, elems, out);
        fn_80040488(lbl_804A807C, out);
    }
}

// NONMATCHING: 46.3% stores through the reloaded node pointer (logic verified)
// Quantise a point against the box into the three min bytes of node i (255 * (v - min) / (max - min), floored).
void K3D_geometric_Octree::BuildMin(unsigned short i, MTH_tt_Vector3 v) {
    unsigned long off = (unsigned short)i * 12;
    *((unsigned char*)nodes + off) = (long)(float)floor(lbl_8054F1B0 * ((v.x - bmin[0]) / (bmax[0] - bmin[0])));
    *((unsigned char*)nodes + off + 1) = (long)(float)floor(lbl_8054F1B0 * ((v.y - bmin[1]) / (bmax[1] - bmin[1])));
    *((unsigned char*)nodes + off + 2) = (long)(float)floor(lbl_8054F1B0 * ((v.z - bmin[2]) / (bmax[2] - bmin[2])));
}

// NONMATCHING: 46.5% same schedule difference as BuildMin (logic verified)
// Same as BuildMin for the three max bytes of node i (ceiled).
void K3D_geometric_Octree::BuildMax(unsigned short i, MTH_tt_Vector3 v) {
    unsigned long off = (unsigned short)i * 12;
    *((unsigned char*)nodes + off + 3) = (long)(float)ceil(lbl_8054F1B0 * ((v.x - bmin[0]) / (bmax[0] - bmin[0])));
    *((unsigned char*)nodes + off + 4) = (long)(float)ceil(lbl_8054F1B0 * ((v.y - bmin[1]) / (bmax[1] - bmin[1])));
    *((unsigned char*)nodes + off + 5) = (long)(float)ceil(lbl_8054F1B0 * ((v.z - bmin[2]) / (bmax[2] - bmin[2])));
}

// Free all node blocks, the node array and reset the count (R4 name: K3D_geometric_Octree::Free()).
extern "C" void fn_802A14F4(K3D_geometric_Octree* self) {
    unsigned short i = 0;
    while (i < self->count) {
        if (self->GetNumElements(i) != 0) {
            char* q = *(char**)((char*)self->nodes[i].p8 + 4);
            if (q != 0) fn_800403C4(lbl_804A807C, q);
        }
        if (self->nodes[i].p8 != 0) fn_800403C4(lbl_804A807C, self->nodes[i].p8);
        i++;
    }
    if (self->nodes != 0) fn_800403C4(lbl_804A807C, self->nodes);
    self->count = 0;
    self->nodes = 0;
}

// NONMATCHING: 82.9% the 0x6 flag load and the mask sequence are scheduled differently (logic verified)
// Number of elements of node i: 0 unless the low 2 bits of the flags are 0, then flags >> 2.
unsigned short K3D_geometric_Octree::GetNumElements(unsigned short i) {
    unsigned short w = nodes[i].flags6;
    if ((w & 3) == 0) return (unsigned short)(w >> 2);
    return 0;
}

// Split node i while it holds more than 30 elements (sum of the per-element u16 at +2): subdivide it and recurse
// into its children (first child index in the flags word >> 2).
// NONMATCHING: 98.4% child index truncation scheduled differently (logic verified)
void K3D_geometric_Octree::recursiveSubdivide(unsigned short i, MTH_tt_Vector3* pts, struct K3D_geometric_tt_ElementIT_* elems, unsigned short* out) {
    unsigned long sum = 0;
    unsigned short k = 0;
    while (k < GetNumElements(i)) {
        sum += *(unsigned short*)((char*)nodes[i].p8 + k * 8 + 2);
        k++;
    }
    if (sum > 0x1E) {
        unsigned short cnt = SubdivideNode(i, pts, elems, out);
        unsigned short j = 0;
        while (j < cnt) {
            recursiveSubdivide((unsigned short)(j + (nodes[i].flags6 >> 2)), pts, elems, out);
            j++;
        }
    }
}

extern "C" void fn_8002CE84(void* dst, void* cursor, long kind, long flags);
extern "C" unsigned long fn_8002C964(void* cursor, long kind, long flags);
extern "C" unsigned short fn_8002CC1C(void* cursor, long kind, long flags);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);

// NONMATCHING: 62.6% node reloads and list scheduling differ (logic verified)
// Read the octree from a stream cursor: bbox, node count n, then per node 6 bytes + u16 flags and its element lists.
void K3D_geometric_Octree::LoadFromBuffer(unsigned char** pp, unsigned short n) {
    count = n;
    w1A = n;
    fn_8002CE84(this, pp, 2, 0);
    fn_8002CE84(bmax, pp, 2, 0);
    if (count != 0) nodes = (K3D_geometric_Octree_Node*)fn_8001CBD8(lbl_804A807C, count * 12);
    else nodes = 0;
    for (unsigned short i = 0; i < count; i++) {
        unsigned long off = (unsigned short)i * 12;
        *((unsigned char*)nodes + off + 0) = fn_8002C964(pp, 2, 0);
        *((unsigned char*)nodes + off + 1) = fn_8002C964(pp, 2, 0);
        *((unsigned char*)nodes + off + 2) = fn_8002C964(pp, 2, 0);
        *((unsigned char*)nodes + off + 3) = fn_8002C964(pp, 2, 0);
        *((unsigned char*)nodes + off + 4) = fn_8002C964(pp, 2, 0);
        *((unsigned char*)nodes + off + 5) = fn_8002C964(pp, 2, 0);
        nodes[i].flags6 = fn_8002CC1C(pp, 2, 0);
        unsigned short numEl = GetNumElements(i);
        if (numEl != 0) nodes[i].p8 = (char*)fn_8001CBD8(lbl_804A807C, numEl * 8);
        else nodes[i].p8 = 0;
        unsigned long sum = 0;
        for (unsigned short j = 0; j < numEl; j++) {
            K3D_geometric_Rec8* rec = (K3D_geometric_Rec8*)(nodes[i].p8 + j * 8);
            rec->idx = fn_8002CC1C(pp, 2, 0);
            rec->cnt = fn_8002CC1C(pp, 2, 0);
            sum += rec->cnt;
            rec->list = (unsigned short*)fn_80040290(lbl_804A807C, rec->cnt * 2);
            for (unsigned short k = 0; k < rec->cnt; k++) rec->list[k] = fn_8002CC1C(pp, 2, 0);
        }
        unsigned short* buf = (unsigned short*)fn_8001CBD8(lbl_804A807C, sum * 2);
        for (unsigned short j = 0; j < numEl; j++) {
            K3D_geometric_Rec8* rec = (K3D_geometric_Rec8*)(nodes[i].p8 + j * 8);
            memcpy(buf, rec->list, rec->cnt * 2);
            fn_80040488(lbl_804A807C, rec->list);
            rec->list = buf;
            buf += rec->cnt;
        }
    }
}

// ----------------------------------------------------------------------------------------------------------------
// K3D_BasicCamera (0x802A26F0..): matrices at +0x00 and +0x40, flags word +0x80, floats +0x84 / +0x88.
extern "C" void fn_802A282C(void* m);
extern "C" void fn_802A2880(void* self);
extern "C" void fn_802A2B44(void* self, float f);
extern "C" void fn_80036CC0(void* dst, const void* src);

class K3D_BasicCamera {
public:
    void SetPerspective(unsigned long p);
    void Set(const K3D_BasicCamera* cam);
    char m00[0x40];                      // +0x00
    char m40[0x40];                      // +0x40
    unsigned long flags80;               // +0x80
    float f84;                           // +0x84
    float f88;                           // +0x88
};

extern "C" void fn_802A2770(K3D_BasicCamera* self);

// Constructor body: Reset and return this (R4 name: K3D_BasicCamera::K3D_BasicCamera()).
extern "C" K3D_BasicCamera* fn_802A26F0(K3D_BasicCamera* self) {
    fn_802A2770(self);
    return self;
}

// Deleting destructor: free the block when the delete flag is positive (R4: K3D_BasicCamera::~K3D_BasicCamera()).
extern "C" K3D_BasicCamera* fn_802A2720(K3D_BasicCamera* self, short del) {
    if (self != 0 && del > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

// NONMATCHING: 85.2% flag and float store order (logic verified)
// Reset to the default perspective camera (R4: K3D_BasicCamera::Reset()).
extern "C" void fn_802A2770(K3D_BasicCamera* self) {
    fn_802A282C(self);
    fn_802A282C(self->m40);
    float a = lbl_8054FA40;
    self->flags80 = 1;
    self->f84 = a;
    self->f88 = lbl_8054F078;
    self->SetPerspective(1);
}

// NONMATCHING: 92.0% the flag load is scheduled before the f88 store (logic verified)
// Copy the camera state from another camera (R4: K3D_BasicCamera::Set(const K3D_BasicCamera*)).
void K3D_BasicCamera::Set(const K3D_BasicCamera* cam) {
    fn_80036CC0(this, cam);
    fn_802A2880(this);
    fn_802A2B44(this, cam->f84);
    f88 = cam->f88;
    SetPerspective(cam->flags80 & 1);
}
