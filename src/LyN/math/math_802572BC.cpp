// GOM_wrap and GOM_skin (geometry modifiers), the skin bone-matrix math and the Matrix43/Vec4 helpers.
// Engine functions 0x802572BC-0x80258224 (packet D0216).
//
// GOM_wrap (0x14 bytes): +0x04 flags (GOM base), +0x0C K3D_geometric*, +0x10 byte (Apply mode 0/1/2).
// GOM_skin (0xFC bytes): +0x04 flags, +0x0C K3D_geometric*, +0x10/+0x14/+0x18 floats (0.25, 0, 0),
//   +0x1C SKIN_tt_VertexPonderationList** (bone lists), +0x20 vertex count, +0x24 ushort list count,
//   +0x26 byte (influences per vertex), +0x28 stitch entries (0x14 each), +0x2C ushort stitch count,
//   +0x30 ushort index table, +0x64 byte, +0x68 four SKIN_LOD_ (0x24 each), +0xF8.
#include "LyN/lyn.h"

struct K3D_geometric;
struct K3D_VisualInstance;
struct K3D_GizmosArray;
struct MTH_tt_TrMatrix {                                    // 0x90 bytes (same as IO_8002CC1C.cpp)
    float m[4][4];
    float m2[4][4];
    MTH_tt_Vector3 pos;
    unsigned long flags;
};
struct MTH_tt_Matrix43 { float f[12]; };                   // 4 rows x 3 floats (affine part of a Matrix44)
struct MTH_tt_Vector4 { float x, y, z, w; };
struct MTH_tt_Vector3i8 { signed char x, y, z; };
struct ViD_tt_RayCast { char pad[0x5c]; };
class ViD {
public:
    void InitRayCast(ViD_tt_RayCast* ray, unsigned long flags, MTH_tt_Vector3* dir, unsigned long extra);
};

// Engine GOM base class (same layout as math_80255210.cpp).
class GOM {
public:
    GOM();
    virtual ~GOM();                                           // slot 0
    virtual GOM* po_CreateFromBuffer(unsigned long**) const;  // slot 1
    virtual GOM* po_GetNewInstance(K3D_geometric* g) const;   // slot 2
    virtual GOM* po_Duplicate() const;                        // slot 3
    virtual void vf4();                                       // slot 4
    virtual void Reinit(K3D_VisualInstance* vi);              // slot 5
    virtual void Destroy();                                   // slot 6
    virtual void vf7();                                       // slot 7
    virtual void vf8();                                       // slot 8
    virtual bool b_Applyable() const;                         // slot 9
    void UseCBVertex();
    unsigned long f04;                                        // +0x04 flags (bit 0 = not applyable)
};

// K3D heap (lbl_804A807C) and the root state object (lbl_8054E178).
extern char lbl_804A807C[0x480];
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_80040290(void* heap, unsigned long size);
extern "C" void fn_80040488(void* heap, void* p);
extern "C" void* fn_80076B78(unsigned long size);
extern "C" void fn_80077744(void* vid, MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c);
extern "C" unsigned long fn_8002CCDC(unsigned long** cur, unsigned char mode, unsigned char z, const char* name);
extern "C" unsigned char fn_8002C964(unsigned long** cur, unsigned char mode, unsigned char z);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* p, int c, unsigned long n);
void MEM_M_clearmemDC(void* p, unsigned long n);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* out, const MTH_tt_TrMatrix* in);
void MTH_TrMatrixVertex3Transform(MTH_tt_Vector3* out, const MTH_tt_TrMatrix* m, const MTH_tt_Vector3* v);
void MTH_Matrix43Mul(MTH_tt_Matrix43* out, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b);
void MTH_Vec4AddScaleEqual(MTH_tt_Vector4* d, const MTH_tt_Vector4* a, float s);
void MTH_Matrix43SetIdentity(MTH_tt_Matrix43* m);
void MTH_Matrix43Vec3Transform(MTH_tt_Vector3* out, const MTH_tt_Matrix43* m, const MTH_tt_Vector3* v);
void MTH_Vec4Scale(MTH_tt_Vector4* d, const MTH_tt_Vector4* s, float k);
void K3D_UncompressNormalWii(MTH_tt_Vector3& out, const MTH_tt_Vector3i8& in);

// K3D_S: render root (lbl_8054E178).
struct K3D_S {
    char p000[0x41c];
    unsigned long f41c;                                       // +0x41C flags
    char p420[0x10];
    K3D_VisualInstance* blk430;                               // +0x430 current GOM_skin block
    unsigned long n434;                                       // +0x434 vertex count
    unsigned long n438;                                       // +0x438
    unsigned long n43c;                                       // +0x43C
    MTH_tt_TrMatrix* world440;                                // +0x440 world matrix pointer
    MTH_tt_Vector3* vtx444;                                   // +0x444 deformed vertex array (12 bytes each)
    MTH_tt_Vector3* out448;                                   // +0x448
    void* p44c;                                               // +0x44C
    char p450[0x10];
    unsigned long* alpha460;                                  // +0x460 per-vertex byte (u32 stride)
    char p464[0x8a0 - 0x464];
    MTH_tt_Vector3* out8a0;                                   // +0x8A0
    MTH_tt_Vector3* buf8a4;                                   // +0x8A4
    char p8a8[4];
    MTH_tt_Vector3* buf8ac;                                   // +0x8AC
    MTH_tt_Vector3* buf8b0;                                   // +0x8B0
    void SetWorldMatrix(const MTH_tt_TrMatrix* m);
};
extern K3D_S* lbl_8054E178;
extern ViD* lbl_8054DD84;

// K3D_VisualInstance (the current block at K3D_S+0x430): +0x28 TrMatrix, +0xF0 bone set, +0x104/+0x108 indices.
struct K3D_VisualInstance {
    char p000[0x28];
    MTH_tt_TrMatrix mat28;                                    // +0x28 world matrix
    char p0b8[0xF0 - 0xB8];
    K3D_GizmosArray* bones;                                   // +0xF0
    char p0f4[0x104 - 0xF4];
    unsigned long n104;                                       // +0x104
    unsigned long n108;                                       // +0x108
};

// K3D_GizmosArray: bone set (only the parts ComputeBonesMatrices reads).
struct K3D_GizmosArray {
    void Compute(unsigned short n);
    char p000[0x128];
    unsigned char map128[0x100];                              // +0x128 bone id -> matrix index (0xFF = none)
    char p228[0x22c - 0x228];
    MTH_tt_Matrix44* mats22c;                                 // +0x22C matrix array (0x40 bytes each)
};

// K3D_geometric: only the members used here.
struct K3D_geometric {
    char p00[0x44];
    unsigned long n44;                                        // +0x44 entry count
    char* p48;                                                // +0x48 entries (0x14 each)
    void InitRLI(unsigned long v);
};
struct K3D_geo_entry { char p0[0x0c]; unsigned long* alpha; char p10[4]; };

// Skin bone list (0x48 bytes): +0 bone id (u16), +2 item count (u16), +4 bind matrix, +0x44 items.
struct SKIN_tt_VertexPonderationList {
    unsigned short bone;
    unsigned short count;
    MTH_tt_Matrix44 m;
    void* items;
};

// Stitch entry (0x14 bytes): four weights, then four bone ids.
struct SKIN_stitch_ {
    float w[4];
    unsigned char b[4];
};

// One LOD block of a GOM_skin (0x24 bytes).
struct SKIN_LOD_ {
    char p00[0x14];
    void* list14;                                             // +0x14 entries (0x14 each, count +0x18)
    unsigned short n18;                                       // +0x18
    char p1a[2];
    void* idx1c;                                              // +0x1C ushort array (skin count +0x20)
    char p20[4];
};

class GOM_wrap : public GOM {
public:
    GOM_wrap();
    virtual ~GOM_wrap();
    inline void* operator new(unsigned long n) { return fn_80076B78(n); }

    unsigned long f08;                                        // +0x08
    K3D_geometric* geo;                                       // +0x0C
    unsigned char f10;                                        // +0x10

    GOM_wrap* po_CreateFromBuffer(unsigned long** buf) const;
    GOM_wrap* po_GetNewInstance(K3D_geometric* g) const;
    GOM_wrap* po_Duplicate() const;
    void Apply();
    void Destroy();
};

class GOM_skin : public GOM {
public:
    GOM_skin();
    virtual ~GOM_skin();
    inline void* operator new(unsigned long n) { return fn_8001CBD8(lbl_804A807C, n); }

    unsigned long f08;                                        // +0x08
    K3D_geometric* geo;                                       // +0x0C
    float f10;                                                // +0x10
    float f14;                                                // +0x14
    float f18;                                                // +0x18
    SKIN_tt_VertexPonderationList** pdrt;                     // +0x1C
    unsigned long n20;                                        // +0x20 vertex count
    unsigned short n24;                                       // +0x24 bone list count
    unsigned char n26;                                        // +0x26 influences per vertex
    char p27;
    SKIN_stitch_* stitch28;                                   // +0x28 stitch entries (0x14 each)
    unsigned short n2c;                                       // +0x2C stitch count
    char p2e[2];
    unsigned short* idx30;                                    // +0x30
    char p34[0x64 - 0x34];
    unsigned char b64;                                        // +0x64
    char p65[3];
    SKIN_LOD_ lod[4];                                         // +0x68
    unsigned long f0f8;                                       // +0xF8

    void RecordLOD(unsigned char i);
    void ComputeBonesMatrices(MTH_tt_Matrix43* out) const;
    void ApplyStitchSoftware();
    GOM_skin* po_GetNewInstance(K3D_geometric* g) const;
    GOM_skin* po_Duplicate() const;
    bool b_Applyable() const;
    static void DuplicatePdrtList(SKIN_tt_VertexPonderationList**& dst, SKIN_tt_VertexPonderationList** src, unsigned short n);
};

// The GOM objects are deleted through the K3D heap.
inline void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }

// ---- 0x802572BC: GOM_sinus::e_GetType (returns 0) ----
extern "C" long fn_802572BC() { return 0; }

// ---- 0x802572C4: GOM_wrap::GOM_wrap ----
GOM_wrap::GOM_wrap() {
    f10 = 0;
}

// ---- 0x80257308: GOM_wrap::po_GetNewInstance ----
GOM_wrap* GOM_wrap::po_GetNewInstance(K3D_geometric* g) const {
    GOM_wrap* p = new GOM_wrap();
    p->geo = g;
    return p;
}

// ---- 0x80257348: GOM_wrap::po_Duplicate ----
GOM_wrap* GOM_wrap::po_Duplicate() const {
    GOM_wrap* p = (GOM_wrap*)po_GetNewInstance(geo);
    p->f04 = f04;
    p->geo = geo;
    p->f10 = f10;
    return p;
}

// ---- 0x8025739C: GOM_wrap::Apply ----
// Wrap modifier tuning values (.sdata floats of this TU): ray start height above the vertex, ray length.
extern float lbl_8054D220;                                    // 1.0f
extern float lbl_8054D224;                                    // -200.0f
void GOM_wrap::Apply() {
    MTH_tt_Vector3 dir = {0.0f, 0.0f, 0.0f};
    MTH_tt_Vector3 p14;
    MTH_tt_Vector3 p08;
    ViD_tt_RayCast ray;
    MTH_tt_TrMatrix inv;
    K3D_S* root;
    MTH_tt_Vector3* v;
    MTH_tt_Vector3* end;
    unsigned long* alpha;
    K3D_VisualInstance* blk;

    memset(&ray, 0, 0x5c);
    if (~f04 & 4) {
        UseCBVertex();
    }
    root = lbl_8054E178;
    alpha = 0;
    v = root->vtx444;
    end = v + root->n434;
    if (f04 & 0x100000) {
        switch (f10) {
        case 0:
            if (!(root->f41c & 0x40000)) {
                geo->InitRLI(1);
            }
            root = lbl_8054E178;
            alpha = root->alpha460;
            break;
        case 1:
            {
                unsigned long i = root->blk430->n104;
                if (i < geo->n44) {
                    alpha = ((K3D_geo_entry*)(geo->p48 + i * 0x14))->alpha;
                }
            }
            break;
        case 2:
            {
                unsigned long i = root->blk430->n108;
                if (i < geo->n44) {
                    alpha = ((K3D_geo_entry*)(geo->p48 + i * 0x14))->alpha;
                }
            }
            break;
        }
    }
    blk = root->blk430;
    dir.z = lbl_8054D224;
    for (; v < end; v++) {
        MTH_TrMatrixVertex3Transform(&p14, &blk->mat28, v);
        MTH_TrMatrixInvert(&inv, &blk->mat28);
        p14.z += lbl_8054D220;
        lbl_8054DD84->InitRayCast(&ray, 3, &dir, 0);
        // casts the ray straight down; the hit position is written at the start of the ray record
        fn_80077744(lbl_8054DD84, &p14, &dir, (MTH_tt_Vector3*)&ray);
        MTH_TrMatrixVertex3Transform(&p08, &inv, (MTH_tt_Vector3*)&ray);
        if (alpha != 0) {
            long b = (unsigned char)*alpha;
            if (f04 & 0x200000) {
                b = 0xff - b;
            }
            alpha++;
            p08.z *= (1.0f / 255.0f) * b;
        }
        v->z += p08.z;
    }
    if (f04 & 4) {
        f04 |= 1;
    }
}

// ---- 0x802575F8: GOM_wrap::Reinit (empty) ----
extern "C" void fn_802575F8(void* self, void* vi) {}

// ---- 0x802575FC: GOM_wrap::Destroy (delete through the virtual destructor) ----
void GOM_wrap::Destroy() {
    delete this;
}

// ---- 0x8025761C: GOM_wrap::~GOM_wrap ----
GOM_wrap::~GOM_wrap() {}

// ---- 0x80257678: GOM_wrap::po_CreateFromBuffer ----
GOM_wrap* GOM_wrap::po_CreateFromBuffer(unsigned long** buf) const {
    GOM_wrap* p = new GOM_wrap();
    unsigned long v = fn_8002CCDC(buf, 2, 0, 0);
    p->f04 = fn_8002CCDC(buf, 2, 0, 0);
    if (v > 2) {
        p->f10 = fn_8002C964(buf, 2, 0);
    }
    return p;
}

// ---- 0x8025770C: GOM_wrap::GetVertexComponents ----
extern "C" unsigned long fn_8025770C() { return 0x100000; }

// ---- 0x80257714: GOM_wrap::e_GetType ----
extern "C" long fn_80257714() { return 11; }

// ---- 0x8025771C: GOM_skin::GOM_skin ----
// NONMATCHING: 98% register choice for the zero and flags values (logic verified)
GOM_skin::GOM_skin() {
    unsigned long fl = f04 | 0x10002;
    n26 = 3;
    n24 = 0;
    pdrt = 0;
    f10 = 0.25f;
    f18 = 0.0f;
    f14 = 0.0f;
    stitch28 = 0;
    n2c = 0;
    idx30 = 0;
    f04 = fl;
    f0f8 = 0;
    b64 = 1;
    memset(lod, 0, 0x90);
    for (unsigned long i = 0; i < 4; i++) {
        RecordLOD((unsigned char)i);
    }
}

// ---- 0x802577DC: GOM_skin::~GOM_skin ----
GOM_skin::~GOM_skin() {}

// ---- 0x80257838: GOM_skin::po_GetNewInstance ----
GOM_skin* GOM_skin::po_GetNewInstance(K3D_geometric* g) const {
    GOM_skin* p = new GOM_skin();
    p->geo = g;
    return p;
}

// ---- 0x80257880: GOM_skin::DuplicatePdrtList (static) ----
// NONMATCHING: 90% branch layout of the outer if and loop rotation (logic verified)
void GOM_skin::DuplicatePdrtList(SKIN_tt_VertexPonderationList**& dst, SKIN_tt_VertexPonderationList** src, unsigned short n) {
    if (src != 0 && n != 0) {
        unsigned long i;
        dst = (SKIN_tt_VertexPonderationList**)fn_8001CBD8(lbl_804A807C, n * 4);
        memcpy(dst, src, n * 4);
        for (i = n; i > 0; ) {
            i--;
            dst[i] = (SKIN_tt_VertexPonderationList*)fn_8001CBD8(lbl_804A807C, 0x48);
            memcpy(dst[i], src[i], 0x48);
            if (dst[i]->count != 0) {
                unsigned long sz = dst[i]->count * 8;
                dst[i]->items = fn_8001CBD8(lbl_804A807C, sz);
                memcpy(dst[i]->items, src[i]->items, sz);
            }
        }
    }
}

// ---- 0x8025797C: GOM_skin::po_Duplicate ----
GOM_skin* GOM_skin::po_Duplicate() const {
    GOM_skin* p = (GOM_skin*)po_GetNewInstance(geo);
    p->f04 = f04;
    p->n26 = n26;
    p->f10 = f10;
    p->f18 = f18;
    p->f14 = f14;
    p->geo = geo;
    p->f0f8 = 0;
    p->n24 = n24;
    p->pdrt = pdrt;
    if (n24 != 0) {
        DuplicatePdrtList(p->pdrt, pdrt, n24);
    }
    p->n20 = n20;
    for (unsigned long i = 0; i < 4; i++) {
        const SKIN_LOD_* s = &lod[i];
        SKIN_LOD_* d = &p->lod[i];
        memcpy(d, s, 0x24);
        if (s->list14 != 0) {
            d->list14 = fn_8001CBD8(lbl_804A807C, s->n18 * 0x14);
            d->n18 = s->n18;
            memcpy(d->list14, s->list14, s->n18 * 0x14);
            d->idx1c = fn_8001CBD8(lbl_804A807C, n20 << 1);
            memcpy(d->idx1c, s->idx1c, n20 << 1);
        }
    }
    return p;
}

// ---- 0x80257AD0: GOM_skin::UnApply (empty) ----
extern "C" void fn_80257AD0(void* self) {}

// ---- 0x80257AD4: GOM_skin::b_Applyable ----
bool GOM_skin::b_Applyable() const {
    K3D_VisualInstance* blk = lbl_8054E178->blk430;
    if (blk != 0) {
        if (*(void**)((char*)blk + 0xf0) == 0) {
            return false;
        }
    }
    if (n24 == 0) {
        return false;
    }
    return !(f04 & 1);
}

// ---- 0x80257B20: GOM_skin::ComputeBonesMatrices ----
// NONMATCHING: 95% register allocation of the loop pointers
void GOM_skin::ComputeBonesMatrices(MTH_tt_Matrix43* out) const {
    K3D_VisualInstance* blk = lbl_8054E178->blk430;
    unsigned long i;
    unsigned long off;
    if (blk->bones == 0) {
        for (i = 0; i < n24; i++) {
            MTH_Matrix43SetIdentity(out++);
        }
        return;
    }
    for (i = 0, off = 0; i < n24; i++, off += 4) {
        SKIN_tt_VertexPonderationList* e = *(SKIN_tt_VertexPonderationList**)((char*)pdrt + off);
        unsigned char bone = (unsigned char)e->bone;
        unsigned char mi = blk->bones->map128[bone];
        MTH_tt_Matrix44* mp = 0;
        unsigned long flag;
        if (mi == 0xff) {
            flag = 0;
        } else {
            flag = 1;
            mp = (MTH_tt_Matrix44*)((char*)blk->bones->mats22c + (mi << 6));
        }
        if (flag) {
            MTH_Matrix43Mul(out++, &e->m, mp);
        } else {
            MTH_Matrix43SetIdentity(out++);
        }
    }
}

// ---- 0x80257C10: MTH_Matrix43SetIdentity ----
void MTH_Matrix43SetIdentity(MTH_tt_Matrix43* m) {
    register MTH_tt_Matrix43* _m = m;
    register float o = 1.0f;
    register float z = 0.0f;
    register float zo;
    asm {
        psq_st z, 0x8(_m), 0, 0;
        ps_merge00 zo, o, z;
        psq_st z, 0x18(_m), 0, 0;
        psq_st zo, 0x0(_m), 0, 0;
        psq_st zo, 0x10(_m), 0, 0;
        psq_st zo, 0x20(_m), 0, 0;
        psq_st z, 0x28(_m), 0, 0;
    }
}

// Paired-single add of a matrix translation (m+0x24..0x2c) onto a Vec3 (o): ps_add over (x,y) and (z,1).
#define SKIN_ADD_TRANS(o, m) {                                                  \
    register MTH_tt_Vector3* _o = (o);                                          \
    register const float* _m = (m);                                             \
    register float _b, _a;                                                      \
    asm {                                                                       \
        psq_l _a, 0(_o), 0, 0;                                                  \
        psq_l _b, 0x24(_m), 0, 0;                                               \
        ps_add _b, _a, _b;                                                      \
        psq_st _b, 0(_o), 0, 0;                                                 \
        psq_l _a, 8(_o), 1, 0;                                                  \
        psq_l _b, 0x2c(_m), 1, 0;                                               \
        ps_add _b, _a, _b;                                                      \
        psq_st _b, 8(_o), 1, 0;                                                 \
    }                                                                           \
}

// ---- 0x80257C38: GOM_skin::ApplyStitchSoftware ----
// Software skinning of the stitch vertices: blends the bone matrices of each stitch entry (up to n26 weighted
// bones), transforms the source positions into the deform buffer, then (flag 0x10000) the normals, either all
// of them (vertex count == normal count) or through the (stitch index, normal index) pairs at K3D_S+0x44C.
// NONMATCHING: 97.7% register allocation only (the inner bone counter j takes r19 instead of r30, which shifts
// every saved register by one); every call, argument, offset and branch verified against the asm
void GOM_skin::ApplyStitchSoftware() {
    MTH_tt_Vector3* src;
    unsigned long k;
    unsigned long j;
    MTH_tt_Vector3* dst;
    char* sp;
    K3D_VisualInstance* blk;
    unsigned long mode;
    char* matBuf;
    char* stitchMat;
    SKIN_stitch_* e;
    K3D_S* root;
    float w;
    MTH_tt_Vector3 tmp;

    root = lbl_8054E178;
    mode = 0;
    blk = root->blk430;
    if (n2c == 0) {
        return;
    }
    if (root->f41c & 4) {
        src = root->buf8ac;
        dst = root->buf8a4;
        if (dst == src) {
            dst = root->buf8b0;
        } else {
            mode = 1;
        }
    } else {
        src = root->vtx444;
        mode = 1;
        dst = root->buf8a4;
    }
    if (blk->bones != 0) {
        blk->bones->Compute(1);
    }
    matBuf = (char*)fn_80040290(lbl_804A807C, (n24 + n2c) * 0x30);
    stitchMat = matBuf + n24 * 0x30;
    ComputeBonesMatrices((MTH_tt_Matrix43*)matBuf);
    sp = stitchMat;
    for (k = 0; k < n2c; k++) {
        const char* bm;
        e = &stitch28[k];
        w = e->w[0];
        bm = matBuf + e->b[0] * 0x30;
        MTH_Vec4Scale((MTH_tt_Vector4*)sp, (const MTH_tt_Vector4*)bm, w);
        MTH_Vec4Scale((MTH_tt_Vector4*)(sp + 0x10), (const MTH_tt_Vector4*)(bm + 0x10), w);
        MTH_Vec4Scale((MTH_tt_Vector4*)(sp + 0x20), (const MTH_tt_Vector4*)(bm + 0x20), w);
        for (j = 1; j < n26; j++) {
            w = e->w[j];
            if (w) {
                const char* bj = matBuf + e->b[j] * 0x30;
                MTH_Vec4AddScaleEqual((MTH_tt_Vector4*)sp, (const MTH_tt_Vector4*)bj, w);
                MTH_Vec4AddScaleEqual((MTH_tt_Vector4*)(sp + 0x10), (const MTH_tt_Vector4*)(bj + 0x10), w);
                MTH_Vec4AddScaleEqual((MTH_tt_Vector4*)(sp + 0x20), (const MTH_tt_Vector4*)(bj + 0x20), w);
            }
        }
        sp += 0x30;
    }
    MEM_M_clearmemDC(dst, n20 * 0xc);
    for (k = 0; k < n20; k++) {
        MTH_tt_Vector3* out = dst++;
        const char* m = stitchMat + idx30[k] * 0x30;
        MTH_Matrix43Vec3Transform(out, (const MTH_tt_Matrix43*)m, src++);
        SKIN_ADD_TRANS(out, (const float*)m);
    }
    if (f04 & 0x10000) {
        unsigned char* stream = (unsigned char*)lbl_8054E178->out448;
        if (stream != 0) {
            unsigned long fl = lbl_8054E178->f41c;
            unsigned long useFlag = (fl & 0x04000000) != 0;
            MTH_tt_Vector3* o = lbl_8054E178->out8a0;
            if (lbl_8054E178->n434 == lbl_8054E178->n438) {
                lbl_8054E178->f41c = fl | 0x01000000;
                lbl_8054E178->out448 = o;
                lbl_8054E178->f41c &= ~0x04000000;
                MEM_M_clearmemDC(o, lbl_8054E178->n438 * 0xc);
                if (useFlag) {
                    for (k = 0; k < n20; k++) {
                        K3D_UncompressNormalWii(tmp, *((MTH_tt_Vector3i8*&)stream)++);
                        MTH_Matrix43Vec3Transform(o++, (const MTH_tt_Matrix43*)(stitchMat + idx30[k] * 0x30), &tmp);
                    }
                } else {
                    for (k = 0; k < n20; k++) {
                        MTH_Matrix43Vec3Transform(o++, (const MTH_tt_Matrix43*)(stitchMat + idx30[k] * 0x30), ((MTH_tt_Vector3*&)stream)++);
                    }
                }
            } else if (lbl_8054E178->p44c != 0 && lbl_8054E178->n43c != 0) {
                unsigned short* rec;
                unsigned short* recEnd;
                lbl_8054E178->f41c = fl | 0x01000000;
                lbl_8054E178->out448 = o;
                lbl_8054E178->f41c &= ~0x04000000;
                MEM_M_clearmemDC(o, lbl_8054E178->n438 * 0xc);
                rec = (unsigned short*)lbl_8054E178->p44c;
                recEnd = rec + lbl_8054E178->n43c * 2;
                if (useFlag) {
                    while (rec < recEnd) {
                        unsigned long b = rec[1];
                        K3D_UncompressNormalWii(tmp, *(MTH_tt_Vector3i8*)(stream + b * 3));
                        MTH_Matrix43Vec3Transform(o + b, (const MTH_tt_Matrix43*)(stitchMat + idx30[rec[0]] * 0x30), &tmp);
                        rec += 2;
                    }
                } else {
                    while (rec < recEnd) {
                        MTH_Matrix43Vec3Transform(o + rec[1], (const MTH_tt_Matrix43*)(stitchMat + idx30[rec[0]] * 0x30),
                                                  (MTH_tt_Vector3*)stream + rec[1]);
                        rec += 2;
                    }
                }
            }
        }
    }
    fn_80040488(lbl_804A807C, matBuf);
    if (mode == 0) {
        MEM_M_clearmemDC(lbl_8054E178->buf8a4, lbl_8054E178->n434 * 0xc);
        memcpy(lbl_8054E178->buf8a4, lbl_8054E178->buf8b0, lbl_8054E178->n434 * 0xc);
    }
    lbl_8054E178->f41c |= 0x00800000;
    lbl_8054E178->vtx444 = lbl_8054E178->buf8a4;
    lbl_8054E178->SetWorldMatrix((const MTH_tt_TrMatrix*)((char*)blk->bones + 8));
    lbl_8054E178->world440 = (MTH_tt_TrMatrix*)((char*)blk->bones + 8);
}

// ---- 0x80258138: MTH_Matrix43Vec3Transform ----
// NONMATCHING: 98% fmadds operand order and register choice
void MTH_Matrix43Vec3Transform(MTH_tt_Vector3* out, const MTH_tt_Matrix43* mm, const MTH_tt_Vector3* v) {
    const float* m = mm->f;
    float x = m[0] * v->x + m[3] * v->y + m[6] * v->z;
    float y = m[1] * v->x + m[4] * v->y + m[7] * v->z;
    float z = m[2] * v->x + m[5] * v->y + m[8] * v->z;
    out->x = x;
    out->y = y;
    out->z = z;
}

// ---- 0x8025811C: MTH_Vec4Scale ----
void MTH_Vec4Scale(MTH_tt_Vector4* d, const MTH_tt_Vector4* s, float k) {
    register MTH_tt_Vector4* _d = d;
    register const MTH_tt_Vector4* _s = s;
    register float _k = k;
    register float a, b;
    asm {
        psq_l a, 0(_s), 0, 0;
        psq_l b, 8(_s), 0, 0;
        ps_muls0 a, a, _k;
        ps_muls0 b, b, _k;
        psq_st a, 0(_d), 0, 0;
        psq_st b, 8(_d), 0, 0;
    }
}

// ---- 0x8025819C: K3D_UncompressNormalWii ----
// NONMATCHING: 99% register choice in the float conversions
void K3D_UncompressNormalWii(MTH_tt_Vector3& out, const MTH_tt_Vector3i8& in) {
    out.x = (float)in.x * 0.015625f;
    out.y = (float)in.y * 0.015625f;
    out.z = (float)in.z * 0.015625f;
}

// ---- 0x80258220: GOM_skin::Reinit (empty) ----
extern "C" void fn_80258220(void* self, void* vi) {}
