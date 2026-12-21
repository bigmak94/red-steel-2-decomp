// GOM_skin tail (LOD record/select, destroy paths), the f32 epsilon/inverse helpers, GOM_spring ctor,
// instance creation and destroy paths, and the GOM_spring Reinit. Engine functions 0x80258224-0x8025A6A0
// (packet D0286). Layouts are shared with math_802572BC.cpp (GOM_skin) and math_8025A6A0.cpp (GOM_spring).
//
// GOM_skin LOD block (0x24 bytes, at +0x68 + i*0x24): +0x04 flags, +0x08/+0x0C/+0x10 floats (f10/f14/f18),
//   +0x14 stitch entries, +0x18 ushort stitch count, +0x1C ushort index table.
#include "LyN/lyn.h"

extern "C" double __fabs(double);

struct K3D_geometric {
    char pad0[0x24];
    unsigned long nVerts;                                   // 0x24
};
struct K3D_VisualInstance;
struct K3D_VertexFormat;
struct K3D_VertexFormatManager {
    void ReleaseVertexFormat(K3D_VertexFormat* f);
};
// Zone (0x64 bytes): +0x00 type (0 sphere, 1 capsule along axis), +0x04 radius, +0x08 half length,
// +0x10 axis vector, +0x1C centre vector.
struct K3D_tt_GZone {
    unsigned long type;
    float radius;
    float halfLen;
    char p0c[4];
    MTH_tt_Vector3 axis;
    MTH_tt_Vector3 center;
    char pad[0x64 - 0x28];
};
struct MTH_tt_TrMatrix {                                    // 0x90 bytes (same layout as math_802572BC.cpp)
    float m[4][4];
    float m2[4][4];
    MTH_tt_Vector3 pos;
    unsigned long flags;
};
class K3D_Camera {
public:
    float f32_ComputeVisibilityDistance(MTH_tt_Vector3* a, MTH_tt_Vector3* b, const MTH_tt_TrMatrix* m);
};
extern K3D_Camera* lbl_8054E194;                            // the current camera
class K3D {
public:
    unsigned long GZone_GetForMatrixTransform(K3D_tt_GZone* zones, unsigned long a, unsigned long b, unsigned long c,
                                              MTH_tt_TrMatrix* m, MTH_tt_Vector3* v1, MTH_tt_Vector3* v2, unsigned long flag);
    void GZone_GetForce(MTH_tt_Vector3* out, K3D_tt_GZone* z, MTH_tt_Vector3* in);
};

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
    float dist;                                             // +0x00 distance threshold (0 = unused)
    unsigned long f04;                                      // +0x04 flags
    float f08, f0c, f10;                                    // +0x08..+0x10 (GOM_skin +0x10..+0x18)
    SKIN_stitch_* stitch14;                                 // +0x14
    unsigned short n18;                                     // +0x18 stitch count
    char p1a[2];
    unsigned short* idx1c;                                  // +0x1C index table
    char p20[4];
};

// GOM base (same layout as math_802572BC.cpp).
class GOM {
public:
    GOM();
    virtual ~GOM();                                         // slot 0 (+0x08)
    virtual GOM* po_CreateFromBuffer(unsigned long**) const;
    virtual GOM* po_GetNewInstance(K3D_geometric* g) const;
    virtual GOM* po_Duplicate() const;
    virtual void vf4();
    virtual void Reinit(K3D_VisualInstance* vi);
    virtual void Destroy();
    virtual void vf7();
    virtual void vf8();
    virtual bool b_Applyable() const;
    void UseCBVertex();
    unsigned long f04;                                      // +0x04 flags
};

// Object at K3D root +0x42C -> +0x14: one data word, then the vptr (+0x04); slot 11 (+0x34) writes a position.
struct K3D_ViewSrcBase_ { unsigned long w0; };
class K3D_ViewSrc_ : public K3D_ViewSrcBase_ {
public:
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5();
    virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10();
    virtual void GetPos(MTH_tt_Vector3* out);
};

extern char lbl_804A807C[0x480];                            // K3D heap
extern void* lbl_8054E178;                                  // K3D state root (K3D_S_)
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_8001594C(MTH_tt_Vector3* v);            // zero a vector
extern "C" void* fn_80040290(void* heap, unsigned long size);
extern "C" void fn_80040488(void* heap, void* p);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" float fn_80016250(float x);                     // fabsf
extern "C" float fn_8018D758(float x);
void MTH_Matrix44Vec3Transform(MTH_tt_Vector3* out, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* v);
extern float lbl_8054DBAC;                                  // runtime float (damping factor)
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);
extern "C" void fn_80033584(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
void MTH_Vec3Add(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3AddScale(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float s);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern float lbl_8054F270;                                  // collision weight threshold

// Skin vertex influence (0x8 bytes): weight, vertex index (u16).
struct SKIN_item { float w; unsigned short v; char p6[2]; };

// Per-vertex ponderation record: N weights, then N bone ids (0x28 bytes for N = 8).
template <int N> struct K3D_geometric_tt_OneVertexPonderation {
    float w[N];
    unsigned char b[N];
};

class GOM_skin : public GOM {
public:
    GOM_skin();
    virtual ~GOM_skin();
    inline void* operator new(unsigned long n) { return fn_8001CBD8(lbl_804A807C, n); }

    unsigned long f08;                                      // +0x08
    K3D_geometric* geo;                                     // +0x0C
    float f10;                                              // +0x10
    float f14;                                              // +0x14
    float f18;                                              // +0x18
    SKIN_tt_VertexPonderationList** pdrt;                   // +0x1C
    unsigned long n20;                                      // +0x20 vertex count
    unsigned short n24;                                     // +0x24 bone list count
    unsigned char n26;                                      // +0x26 influences per vertex
    char p27;
    SKIN_stitch_* stitch28;                                 // +0x28 stitch entries (0x14 each)
    unsigned short n2c;                                     // +0x2C stitch count
    char p2e[2];
    unsigned short* idx30;                                  // +0x30
    char p34[0x64 - 0x34];
    unsigned char b64;                                      // +0x64
    char p65[3];
    SKIN_LOD_ lod[4];                                       // +0x68
    unsigned long f0f8;                                     // +0xF8

    void RecordLOD(unsigned char i);
    void SelectLOD(unsigned char i);
    unsigned char ApplyLOD();
    void DestroyContent();
    void DestroyStitchContent();
    void Destroy();
    K3D_geometric_tt_OneVertexPonderation<8>* ComputeVerticesPonderation(unsigned char maxInfl);
    void GenerateStitchList(unsigned long n, K3D_geometric_tt_OneVertexPonderation<8>* ponderations);
    static void DestroyPonderationList(SKIN_tt_VertexPonderationList**& list, unsigned short n);
    GOM_skin* po_CreateFromBuffer(unsigned long** cur) const;
};

// Per-instance spring data (see math_8025A6A0.cpp for the full layout notes).
struct GOM_tt_SpringParticle {                              // 0x48 bytes
    MTH_tt_Vector3 prev;                                    // 0x00
    MTH_tt_Vector3 nrm;                                     // 0x0C
    MTH_tt_Vector3 pos;                                     // 0x18
    MTH_tt_Vector3 vel;                                     // 0x24
    MTH_tt_Vector3 v30;                                     // 0x30 (copy of the deformed vertex before the step)
    MTH_tt_Vector3 v3c;                                     // 0x3C
};
struct GOM_tt_SpringLink { unsigned long a; unsigned long b; float rest; };   // 0x0C each
struct GOM_tt_SpringInstance {                              // 0xD0 bytes
    K3D_VisualInstance* owner;                              // 0x00
    GOM_tt_SpringParticle* parts;                           // 0x04
    MTH_tt_Vector3 v08;                                     // 0x08
    MTH_tt_Vector3 v14;                                     // 0x14
    float f20[6];                                           // 0x20..0x34
    MTH_tt_TrMatrix tm;                                     // 0x38
    unsigned long f0c8;                                     // 0xC8
    GOM_tt_SpringInstance* next;                            // 0xCC
};

class GOM_spring : public GOM {
public:
    GOM_spring();
    virtual ~GOM_spring();
    char pad08[4];
    K3D_geometric* geo;                                     // 0x0C
    GOM_tt_SpringLink* links;                               // 0x10
    unsigned long nLinks;                                   // 0x14
    GOM_tt_SpringInstance* head;                            // 0x18
    float* invmass;                                         // 0x1C
    char p20[8];
    MTH_tt_Vector3 v28;                                     // 0x28
    MTH_tt_Vector3 v34;                                     // 0x34
    float f40, f44, f48, f4c, f50, f54;                     // 0x40..0x58
    char p58[0xe8 - 0x58];
    unsigned long f0e8;                                     // 0xE8
    char pec[4];
    unsigned long nSub;                                     // 0xF0 substeps
    unsigned long zoneA, zoneB, zoneC;                      // 0xF4, 0xF8, 0xFC
    unsigned long stamp;                                    // 0x100

    void* operator new(unsigned long n) { return fn_8001CBD8(lbl_804A807C, n); }

    GOM_spring* po_GetNewInstance(K3D_geometric* g) const;
    GOM_spring* po_Duplicate() const;
    void Reinit(K3D_VisualInstance* vi);
    void ReinitInstance(GOM_tt_SpringInstance* inst);
    void DestroySprings();
    void DestroyContent();
    void Destroy();
    void ComputeForces(GOM_tt_SpringInstance* inst, float dt);
    void VerletIntegrate(GOM_tt_SpringInstance* inst, float dt);
    void EulerIntegrate(GOM_tt_SpringInstance* inst, float dt);
    void GZoneCollide(K3D_tt_GZone* z, GOM_tt_SpringInstance* inst);
};

// The GOM objects are deleted through the K3D heap.
inline void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }

// ---- 0x80258224: GOM_skin::DestroyPonderationList (static) ----
void GOM_skin::DestroyPonderationList(SKIN_tt_VertexPonderationList**& list, unsigned short n) {
    if (list != 0) {
        unsigned long i = n;
        while (i-- != 0) {
            if (list[i] != 0) {
                fn_800403C4(lbl_804A807C, list[i]->items);
                fn_800403C4(lbl_804A807C, list[i]);
            }
        }
        fn_800403C4(lbl_804A807C, list);
        list = 0;
    }
}

// ---- 0x802582BC: GOM_skin::DestroyStitchContent ----
void GOM_skin::DestroyStitchContent() {
    if (stitch28 != 0) {
        fn_800403C4(lbl_804A807C, stitch28);
        fn_800403C4(lbl_804A807C, idx30);
        stitch28 = 0;
        idx30 = 0;
        n2c = 0;
    }
}

// ---- 0x80258318: GOM_skin::DestroyContent ----
void GOM_skin::DestroyContent() {
    DestroyPonderationList(pdrt, n24);
    for (unsigned long i = 0; i < 4; i++) {
        SelectLOD((unsigned char)i);
        DestroyStitchContent();
        RecordLOD((unsigned char)i);
    }
    ((K3D_VertexFormatManager*)*(void**)((char*)lbl_8054E178 + 0x19E58))->ReleaseVertexFormat((K3D_VertexFormat*)f0f8);
    n24 = 0;
}

// ---- 0x80258398: GOM_skin::Destroy ----
void GOM_skin::Destroy() {
    DestroyContent();
    delete this;
}

// ---- 0x802583E4: GOM_skin::ComputeVerticesPonderation(maxInfl) ----
// Per vertex: gathers the (bone, weight) influences of every bone list (at most 8 each), keeps the maxInfl
// strongest by removing the weakest (swap with the last slot), then normalizes the weights to sum 1.
// Returns the per-vertex table (0x28 bytes each, n20 = vertex count) or 0 when no vertex is used.
K3D_geometric_tt_OneVertexPonderation<8>* GOM_skin::ComputeVerticesPonderation(unsigned char maxInfl) {
    unsigned long maxv = 0;
    for (unsigned short b = 0; b < n24; b++) {
        SKIN_tt_VertexPonderationList* l = pdrt[b];
        SKIN_item* it = (SKIN_item*)l->items;
        SKIN_item* end = it + l->count;
        for (; it < end; it++) {
            unsigned long t = it->v + 1;
            if (t > maxv) maxv = t;
        }
    }
    n20 = maxv;
    if (maxv == 0) return 0;

    K3D_geometric_tt_OneVertexPonderation<8>* recs =
        (K3D_geometric_tt_OneVertexPonderation<8>*)fn_80040290(lbl_804A807C, maxv * 0x28);
    unsigned char* cnt = (unsigned char*)fn_8001CBD8(lbl_804A807C, n20);
    memset(cnt, 0, n20);
    memset(recs, 0, n20 * 0x28);

    {
    unsigned short v;
    unsigned short b;
    SKIN_item* it;
    for (b = 0; b < n24; b++) {
        SKIN_tt_VertexPonderationList* l = pdrt[b];
        it = (SKIN_item*)l->items;
        SKIN_item* end = it + l->count;
        for (; it < end; it++) {
            v = it->v;
            K3D_geometric_tt_OneVertexPonderation<8>* r = &recs[v];
            if (cnt[v] < 8) {
                r->w[cnt[v]] = it->w;
                r->b[cnt[v]] = (unsigned char)b;
                cnt[v]++;
            }
        }
    }
    }

    K3D_geometric_tt_OneVertexPonderation<8>* r;
    unsigned long v;
    for (v = 0; v < n20; v++) {
        r = &recs[v];
        while (cnt[v] > maxInfl) {
            unsigned long k;
            unsigned long am;
            float mn = r->w[0];
            am = 0;
            for (k = 1; k < cnt[v]; k++) {
                if (mn > r->w[k]) {
                    am = k;
                    mn = r->w[k];
                }
            }
            if (am < cnt[v] - 1) {
                r->w[am] = r->w[cnt[v] - 1];
                r->b[am] = r->b[cnt[v] - 1];
            }
            r->w[cnt[v] - 1] = 0.0f;
            r->b[cnt[v] - 1] = 0;
            cnt[v]--;
        }
        float sum = 0.0f;
        for (unsigned long k = 0; k < cnt[v]; k++) sum += r->w[k];
        for (unsigned long k = 0; k < cnt[v]; k++) r->w[k] = r->w[k] / sum;
    }

    fn_800403C4(lbl_804A807C, cnt);
    return recs;
}

// ---- 0x802586C0: GOM_skin::RecordLOD ----
void GOM_skin::RecordLOD(unsigned char i) {
    SKIN_LOD_* d = &lod[i];
    d->f04 = f04 & ~1UL;
    d->f08 = f10;
    d->f0c = f14;
    d->f10 = f18;
    d->stitch14 = stitch28;
    d->n18 = n2c;
    d->idx1c = idx30;
}

// ---- 0x8025870C: GOM_skin::SelectLOD ----
void GOM_skin::SelectLOD(unsigned char i) {
    SKIN_LOD_* s = &lod[i];
    f04 = s->f04 | (f04 & 1UL);
    f10 = s->f08;
    f14 = s->f0c;
    f18 = s->f10;
    stitch28 = s->stitch14;
    n2c = s->n18;
    idx30 = s->idx1c;
}

// ---- 0x80258760: GOM_skin::ApplyLOD: picks the LOD from the camera distance (lod[i].dist thresholds), adds the
// render-state bias b64, clamps to 0..3, drops LODs with no threshold and selects it ----
unsigned char GOM_skin::ApplyLOD() {
    MTH_tt_Vector3 sp20, sp14, sp8;
    (*(K3D_ViewSrc_**)(*(char**)((char*)lbl_8054E178 + 0x42c) + 0x14))->GetPos(&sp8);
    float d = lbl_8054E194->f32_ComputeVisibilityDistance(&sp14, &sp20, (const MTH_tt_TrMatrix*)(*(char**)((char*)lbl_8054E178 + 0x430) + 0x28));

    long sel = 0;
    if (lod[0].dist && d > lod[0].dist) {
        sel = 1;
        for (long i = 1; i < 4; i++) {
            if (!lod[i].dist) {
                sel--;
                break;
            }
            if (d <= lod[i].dist) break;
            sel++;
        }
    }
    if (*(unsigned long*)((char*)lbl_8054E178 + 0x104) == *(unsigned long*)((char*)lbl_8054E178 + 0x110) ||
        *(unsigned long*)((char*)lbl_8054E178 + 0x104) == *(unsigned long*)((char*)lbl_8054E178 + 0x12c)) {
        sel += (signed char)b64;
    }
    if (sel >= 4) sel = 3;
    if (sel <= 0) sel = 0;
    for (long c = sel; c > 0; c--) {
        if (lod[sel].dist) break;
        sel--;
    }
    SelectLOD((unsigned char)sel);
    return (unsigned char)sel;
}

extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" long fn_8003BD54(const void* a, const void* b, unsigned char n);
bool f32_IsEqualEpsilon(float a, float b, float eps);
float f32_MyInv(float x);

// Stitch compare (inlined in the original: its arguments, f10 included, are read before fn_8003BD54).
inline __attribute__((always_inline)) bool SKIN_StitchEqual(K3D_geometric_tt_OneVertexPonderation<8>* a, SKIN_stitch_* b,
                                                         unsigned char n, float eps) {
    if (fn_8003BD54(a->b, b->b, n) != 0) return false;
    for (unsigned long k = 0; k < n; k++) {
        if (!f32_IsEqualEpsilon(a->w[k], b->w[k], eps)) return false;
    }
    return true;
}

// Stitch merge test (inlined in the original): equal bones (a zero weight may differ in bone) and weights within eps.
inline __attribute__((always_inline)) bool SKIN_StitchMerge(SKIN_stitch_* c, SKIN_stitch_* nn, unsigned char n, float eps) {
    for (unsigned long k = 0; k < n; k++) {
        if (c->b[k] != nn->b[k]) {
            if (c->w[k] != 0.0f || nn->w[k] != 0.0f) return false;
        }
    }
    for (unsigned long k = 0; k < n; k++) {
        if (!f32_IsEqualEpsilon(c->w[k], nn->w[k], eps)) return false;
    }
    return true;
}

// NONMATCHING: 99.0% saved-GPR order of the loop-1 variables (target i r29, s r28, k r27, n26 r26) (logic verified)
// ---- 0x802588AC: GOM_skin::GenerateStitchList(flags, ponderations): builds the stitch table (4 weights + 4 bones per
// entry) of the vertices. Phases: unique stitches per vertex (weights within epsilon), optional merge of weights
// per stitch (0x80000), optional normalization by the stitch use count (0x80000 path), and for 0x100000: thresholding
// (f18), bone sort, compaction, merge of close stitches (f10/f14), averaging (0x200000), and the final trim ----
void GOM_skin::GenerateStitchList(unsigned long flags, K3D_geometric_tt_OneVertexPonderation<8>* ponds) {
    bool given = (ponds != 0);
    unsigned long full;
    if (ponds == 0) {
        ponds = ComputeVerticesPonderation(n26);
    }
    if (ponds == 0) {
        return;
    }
    n2c = 0;
    stitch28 = (SKIN_stitch_*)fn_80040290(lbl_804A807C, n20 * 0x14);
    idx30 = (unsigned short*)fn_8001CBD8(lbl_804A807C, n20 * 2);
    memcpy(stitch28, ponds, 0x10);
    memcpy((char*)stitch28 + 0x10, (char*)ponds + 0x20, 4);
    idx30[0] = n2c++;

    for (unsigned long i = 1; i < n20; i++) {
        long off;
        long s;
        s = (long)n2c - 1;
        off = s * 0x14;
        while (s >= 0) {
            if (SKIN_StitchEqual(ponds + i, (SKIN_stitch_*)((char*)stitch28 + off), n26, f10)) {
                break;
            }
            s--;
            off -= 0x14;
        }
        if (s != -1) {
            idx30[i] = (unsigned short)s;
        } else {
            memcpy((char*)stitch28 + n2c * 0x14, (char*)ponds + i * 0x28, 0x10);
            memcpy((char*)stitch28 + n2c * 0x14 + 0x10, (char*)ponds + i * 0x28 + 0x20, 4);
            idx30[i] = n2c++;
        }
    }

    full = flags & 0x100000;
    if (full == 0) {
        SKIN_stitch_* old = stitch28;
        stitch28 = (SKIN_stitch_*)fn_8001CBD8(lbl_804A807C, n20 * 0x14);
        memcpy(stitch28, old, n20 * 0x14);
        fn_80040488(lbl_804A807C, old);
    }

    if ((flags & 0x80000) != 0) {
        unsigned long* cnt = (unsigned long*)fn_80040290(lbl_804A807C, n2c * 4);
        memset(cnt, 0, n2c * 4);
        for (unsigned long i = 0; i < n2c; i++) {
            memset((char*)stitch28 + i * 0x14, 0, 0x10);
        }
        for (unsigned long v = 0; v < n20; v++) {
            K3D_geometric_tt_OneVertexPonderation<8>* rv = ponds + v;
            unsigned short idx = idx30[v];
            for (unsigned long k = 0; k < n26; k++) {
                SKIN_stitch_* st = (SKIN_stitch_*)((char*)stitch28 + idx * 0x14);
                st->w[k] = st->w[k] + rv->w[k];
            }
            cnt[idx]++;
        }
        for (unsigned long i = 0; i < n2c; i++) {
            SKIN_stitch_* st = (SKIN_stitch_*)((char*)stitch28 + i * 0x14);
            float inv = f32_MyInv((float)cnt[i]);
            for (unsigned long k = 0; k < n26; k++) {
                st->w[k] = st->w[k] * inv;
            }
        }
        fn_80040488(lbl_804A807C, cnt);
    }

    if (!given) {
        fn_80040488(lbl_804A807C, ponds);
    }
    if (full == 0) {
        return;
    }

    SKIN_stitch_* old = stitch28;
    unsigned short* map = (unsigned short*)fn_80040290(lbl_804A807C, n2c * 2);
    unsigned short oldN = n2c;
    if (f18) {
        for (unsigned long i = 0; i < oldN; i++) {
            SKIN_stitch_* c = (SKIN_stitch_*)((char*)old + i * 0x14);
            float sum = 0.0f;
            for (unsigned long k = 0; k < n26; k++) {
                if (c->w[k] < f18) {
                    c->w[k] = 0.0f;
                }
                if (0.0f == c->w[k]) {
                    c->b[k] = 0xFF;
                }
                sum += c->w[k];
            }
            if (sum) {
                float inv = f32_MyInv(sum);
                for (unsigned long k = 0; k < n26; k++) {
                    c->w[k] = c->w[k] * inv;
                }
            }
        }
    }

    for (unsigned long i = 0; i < oldN; i++) {
        SKIN_stitch_* c = (SKIN_stitch_*)((char*)old + i * 0x14);
        for (unsigned long j = 0; j < n26; j++) {
            for (unsigned long k = j + 1; k < n26; k++) {
                unsigned char bj = c->b[j];
                unsigned char bk = c->b[k];
                if (bj > bk) {
                    float tw = c->w[j];
                    c->b[j] = bk;
                    c->w[j] = c->w[k];
                    c->b[k] = bj;
                    c->w[k] = tw;
                }
            }
        }
    }

    stitch28 = (SKIN_stitch_*)fn_8001CBD8(lbl_804A807C, n2c * 0x14);
    n2c = 1;
    memcpy(stitch28, old, 0x14);
    map[0] = 0;

    float eps = f10;
    if (flags & 0x400000) {
        eps = f14;
    }
    for (unsigned long i = 1; i < oldN; i++) {
        SKIN_stitch_* c = (SKIN_stitch_*)((char*)old + i * 0x14);
        unsigned long jj = 0;
        while (jj < n2c) {
            SKIN_stitch_* nn = (SKIN_stitch_*)((char*)stitch28 + jj * 0x14);
            if (SKIN_StitchMerge(c, nn, n26, eps)) {
                map[i] = (unsigned short)jj;
                break;
            } else {
                jj++;
            }
        }
        if (jj >= n2c) {
            map[i] = n2c;
            memcpy((char*)stitch28 + n2c * 0x14, c, 0x14);
            n2c++;
        }
    }

    for (unsigned long i = 0; i < n20; i++) {
        idx30[i] = map[idx30[i]];
    }

    if ((flags & 0x200000) != 0) {
        for (unsigned long i = 0; i < n2c; i++) {
            SKIN_stitch_* c = (SKIN_stitch_*)((char*)stitch28 + i * 0x14);
            unsigned long cnt2 = 0;
            memset(c->w, 0, 0x10);
            for (unsigned long j = 0; j < oldN; j++) {
                if (map[j] == i) {
                    SKIN_stitch_* o = (SKIN_stitch_*)((char*)old + j * 0x14);
                    for (unsigned long k = 0; k < n26; k++) {
                        c->w[k] = c->w[k] + o->w[k];
                    }
                    cnt2++;
                }
            }
            for (unsigned long k = 0; k < n26; k++) {
                c->w[k] = c->w[k] / (float)cnt2;
            }
        }
    }

    if (f18) {
        for (unsigned long i = 0; i < n2c; i++) {
            SKIN_stitch_* c = (SKIN_stitch_*)((char*)stitch28 + i * 0x14);
            for (unsigned long k = 0; k < n26; k++) {
                if (c->b[k] == 0xFF) {
                    c->b[k] = 0;
                }
            }
        }
    }

    fn_80040488(lbl_804A807C, map);
    fn_80040488(lbl_804A807C, old);
    stitch28 = (SKIN_stitch_*)fn_800404E8(lbl_804A807C, stitch28, n2c * 0x14);
}

// ---- 0x80259150: f32_IsEqualEpsilon(a, b, eps) = |a - b| <= eps ----
bool f32_IsEqualEpsilon(float a, float b, float eps) {
    return __fabs(a - b) <= eps;
}

// ---- 0x8025916C: f32_MyInv(x) = 1 / x, or 0 when x is 0 ----
float f32_MyInv(float x) {
    if (x == 0.0f) return 0.0f;
    return 1.0f / x;
}

// Stream readers (cursor = the buffer cursor of the scene loader).
extern "C" unsigned long fn_8002CCDC(unsigned long** cur, long kind, long a, long b);   // read u32
extern "C" unsigned short fn_8002CC1C(unsigned long** cur, long kind, long a);          // read u16
extern "C" unsigned char fn_8002C964(void** cur, unsigned char mode, const char* name); // read u8
extern "C" float fn_8002CE54(unsigned long** cur, long kind, long a);                   // read f32
extern "C" void fn_8002DD9C(void* dst, unsigned long** cur, unsigned char mode, const char* name);
extern "C" void fn_8002D2B8(MTH_tt_Matrix44* dst, unsigned long** cur, unsigned char mode, const char* name);
void Priv_ReadDOEu8(unsigned char* dst, void** cur, unsigned char mode, const char* name);
unsigned char Priv_Readi8(void** cur, unsigned char mode, const char* name);
extern "C" void fn_80040488(void* heap, void* p);

// NONMATCHING: 99.9% register allocation of the second count (n2c) only (logic verified)
// ---- 0x8025918C: GOM_skin::po_CreateFromBuffer(cur): reads the skin header (version in the first word), the
// bone lists (0x48 each: bone, count, matrix, items with 4 zero padding entries), the LOD table and the stitches ----
GOM_skin* GOM_skin::po_CreateFromBuffer(unsigned long** cur) const {
    GOM_skin* p = new GOM_skin();
    unsigned long ver = fn_8002CCDC(cur, 2, 0, 0);
    p->f04 = fn_8002CCDC(cur, 2, 0, 0);
    Priv_ReadDOEu8(0, (void**)cur, 1, 0);
    p->n26 = fn_8002C964((void**)cur, 2, 0);
    if ((unsigned char)(p->n26 + 0xFF) > 3) {
        p->n26 = 3;
    }
    unsigned short n = fn_8002CC1C(cur, 2, 0);
    p->n24 = n;
    p->pdrt = (SKIN_tt_VertexPonderationList**)fn_8001CBD8(lbl_804A807C, n * 4);
    float zero = 0.0f;
    unsigned short k = n;
    while (k-- != 0) {
        p->pdrt[k] = (SKIN_tt_VertexPonderationList*)fn_8001CBD8(lbl_804A807C, 0x48);
        p->pdrt[k]->bone = fn_8002CC1C(cur, 2, 0);
        unsigned short count = fn_8002CC1C(cur, 2, 0);
        p->pdrt[k]->count = count;
        fn_8002D2B8(&p->pdrt[k]->m, cur, 2, 0);
        if (p->pdrt[k]->count != 0) {
            SKIN_item* it = (SKIN_item*)fn_8001CBD8(lbl_804A807C, (count + 4) * 8);
            p->pdrt[k]->items = it;
            unsigned short j = count;
            while (j-- != 0) {
                it->w = fn_8002CE54(cur, 2, 0);
                it->v = fn_8002CC1C(cur, 2, 0);
                it++;
            }
            for (unsigned short m = 4; m-- != 0;) {
                it->w = zero;
                it->v = 0;
                it++;
            }
        }
    }

    if (ver <= 7) {
        if (ver >= 6) {
            p->f10 = fn_8002CE54(cur, 2, 0);
        }
        if (ver >= 7) {
            p->f10 = fn_8002CE54(cur, 2, 0);
            p->f18 = fn_8002CE54(cur, 2, 0);
            p->f14 = fn_8002CE54(cur, 2, 0);
        } else {
            p->f04 |= 0x280000;
        }
        p->RecordLOD(0);
    }

    if (ver >= 8) {
        if (ver >= 9) {
            p->b64 = Priv_Readi8((void**)cur, 2, 0);
            p->b64 = Priv_Readi8((void**)cur, 2, 0);
            p->b64 = Priv_Readi8((void**)cur, 2, 0);
        }
        unsigned char nl = fn_8002C964((void**)cur, 2, 0);
        if (ver < 10) {
            nl = 4;
        }
        unsigned char i = 0;
        while (i < nl) {
            p->f10 = fn_8002CE54(cur, 2, 0);
            p->f18 = fn_8002CE54(cur, 2, 0);
            p->f14 = fn_8002CE54(cur, 2, 0);
            p->f04 = fn_8002CCDC(cur, 2, 0, 0);
            p->lod[i].dist = fn_8002CE54(cur, 2, 0);
            p->RecordLOD(i);
            i++;
        }
    }

    fn_8002DD9C(0, cur, 1, 0);
    unsigned long n2c = fn_8002CCDC(cur, 2, 0, 0);
    unsigned long lim = (n2c <= 0x100) ? n2c : 0x100;
    unsigned short q = 0;
    while (q < lim) {
        fn_8002D2B8(0, cur, 1, 0);
        q++;
    }
    while (q < n2c) {
        fn_8002D2B8(0, cur, 1, 0);
        q++;
    }

    K3D_geometric_tt_OneVertexPonderation<8>* pon = 0;
    for (long i = 3; i >= 0; i--) {
        p->SelectLOD((unsigned char)i);
        if (i != 0 && !p->lod[i].dist) {
            p->f04 &= 0xFFFFFFFD;
        }
        if ((p->f04 & 2) != 0) {
            if (pon == 0) {
                pon = p->ComputeVerticesPonderation(p->n26);
            }
            p->GenerateStitchList(p->f04, pon);
        }
        p->RecordLOD((unsigned char)i);
    }
    if (pon != 0) {
        fn_80040488(lbl_804A807C, pon);
    }
    p->f04 &= 0xFFFFFFFD;
    return p;
}

// ---- 0x80259694: GOM_skin::e_GetType (returns 2) ----
extern "C" long fn_80259694() { return 2; }

// ---- 0x8025969C: GOM_spring::GOM_spring ----
GOM_spring::GOM_spring() {
    nLinks = 0;
    links = 0;
    invmass = 0;
    {
        register float _z = 0.0f;
        register float _n = -1.0f;
        register float* _d = &v28.x;
        asm {
            ps_merge00 _z, _z, _z
            psq_st _z, 0(_d), 0, 0
        }
        v28.z = _n;
    }
    fn_8001594C(&v34);
    f44 = 4.0f;
    f40 = 0.04f;
    f48 = 0.6f;
    f4c = 1.0f;
    f50 = 1.0f;
    f54 = 50.0f;
    f0e8 = 0;
    head = 0;
    nSub = 1;
    zoneA = 0;
    zoneB = (unsigned long)-1;
    zoneC = 0;
}

// ---- 0x80259758: GOM_spring::po_GetNewInstance ----
GOM_spring* GOM_spring::po_GetNewInstance(K3D_geometric* g) const {
    GOM_spring* p = new GOM_spring();
    p->geo = g;
    return p;
}

// ---- 0x802597A0: GOM_spring::po_Duplicate: new object, scalar fields, instance list copied with the particles ----
GOM_spring* GOM_spring::po_Duplicate() const {
    GOM_spring* p = (GOM_spring*)po_GetNewInstance(geo);
    p->f04 = f04;
    p->nSub = nSub;
    p->zoneA = zoneA;
    p->zoneB = zoneB;
    p->zoneC = zoneC;
    p->geo = geo;
    memcpy((char*)p + 0x20, (const char*)this + 0x20, 0xD0);
    p->invmass = (float*)fn_8001CBD8(lbl_804A807C, geo->nVerts * 4);
    memcpy(p->invmass, invmass, geo->nVerts * 4);
    p->nLinks = nLinks;
    p->links = (GOM_tt_SpringLink*)fn_8001CBD8(lbl_804A807C, p->nLinks * 12);
    memcpy(p->links, links, p->nLinks * 12);
    p->head = 0;
    for (GOM_tt_SpringInstance* inst = head; inst != 0; inst = inst->next) {
        GOM_tt_SpringInstance* n = (GOM_tt_SpringInstance*)fn_8001CBD8(lbl_804A807C, 0xD0);
        memcpy(n, inst, 0xD0);
        n->parts = (GOM_tt_SpringParticle*)fn_8001CBD8(lbl_804A807C, geo->nVerts * 0x48);
        memcpy(n->parts, inst->parts, geo->nVerts * 0x48);
        n->next = p->head;
        p->head = n;
    }
    return p;
}

// ---- 0x802598FC: GOM_spring::Reinit ----
void GOM_spring::Reinit(K3D_VisualInstance* vi) {
    for (GOM_tt_SpringInstance* p = head; p != 0; p = p->next) {
        if (p->owner == vi) ReinitInstance(p);
    }
}

// ---- 0x80259954: GOM_spring::DestroySprings ----
void GOM_spring::DestroySprings() {
    fn_800403C4(lbl_804A807C, links);
    links = 0;
    nLinks = 0;
}

// ---- 0x80259998: GOM_spring::DestroyContent ----
void GOM_spring::DestroyContent() {
    DestroySprings();
    fn_800403C4(lbl_804A807C, invmass);
    invmass = 0;
    GOM_tt_SpringInstance* p = head;
    while (p != 0) {
        GOM_tt_SpringInstance* next = p->next;
        fn_800403C4(lbl_804A807C, p->parts);
        fn_800403C4(lbl_804A807C, p);
        p = next;
    }
}

// ---- 0x80259A0C: GOM_spring::Destroy ----
void GOM_spring::Destroy() {
    DestroyContent();
    delete this;
}

// ---- 0x80259A58: GOM_spring::~GOM_spring (deleting variant generated by the compiler) ----
GOM_spring::~GOM_spring() {
}
// ---- 0x80259AB4: GOM_spring::ComputeForces(inst, dt): per particle, clears the force (v3c) and adds the terms of the
// flags: 0x10000 inverse-mass scaled sp34, 0x200000 scaled sp28, 0x40000 transformed (prev, pos) offsets, 0x80000 zone
// forces, 0x20000 |dot| damping (fn_8018D758), then 0x100000 Verlet (pos - prev) or velocity damping; without 0x100000
// the spring links push their two particles apart / together. (dt is not read by the target) ----
void GOM_spring::ComputeForces(GOM_tt_SpringInstance* inst, float dt) {
    MTH_tt_Vector3 sp88, sp7C, sp70;
    float sp98[16];
    K3D_tt_GZone spD8[32];
    MTH_tt_Vector3 sp64, sp58, sp4C, sp40, sp34, sp28, sp1C, sp10;
    unsigned long i;
    GOM_tt_SpringParticle* q;
    GOM_tt_SpringParticle* parts;
    unsigned long nz = 0;

    // sp34 = (0,0,0): the original zeroes it with integer stores
    *(long*)&sp34.x = 0;
    *(long*)&sp34.y = 0;
    *(long*)&sp34.z = 0;
    if ((f04 & 0x80000) != 0) {
        (*(K3D_ViewSrc_**)(*(char**)((char*)lbl_8054E178 + 0x42c) + 0x14))->GetPos(&sp70);
        nz = ((K3D*)lbl_8054E178)->GZone_GetForMatrixTransform(spD8, zoneA, zoneB, zoneC,
                                                              *(MTH_tt_TrMatrix**)((char*)lbl_8054E178 + 0x440), &sp7C, &sp88, 1);
    }

    parts = inst->parts;
    {
        register const float* s6 = (const float*)((const char*)*(MTH_tt_TrMatrix**)((char*)lbl_8054E178 + 0x440) + 0x40);
        register float* d23 = sp98;
        register float* d3 = &sp98[12];
        register float f0v, f1v, f2v, f3v;
        sp98[3] = 0.0f;
        sp98[7] = 0.0f;
        sp98[11] = 0.0f;
        sp98[15] = 1.0f;
        asm {
            psq_l f0v, 0x0(s6), 0, 0
            psq_l f1v, 0x10(s6), 0, 0
            psq_l f2v, 0x8(s6), 0, 0
            ps_merge00 f3v, f0v, f1v
            ps_merge11 f1v, f0v, f1v
            psq_st f3v, 0x0(d23), 0, 0
            psq_l f0v, 0x18(s6), 0, 0
            psq_st f1v, 0x10(d23), 0, 0
            ps_merge00 f3v, f2v, f0v
            psq_l f0v, 0x20(s6), 0, 0
            psq_st f3v, 0x20(d23), 0, 0
            ps_merge11 f1v, f0v, f0v
            psq_l f2v, 0x28(s6), 0, 0
            stfs f0v, 0x8(d23)
            stfs f1v, 0x18(d23)
            stfs f2v, 0x28(d23)
            psq_l f0v, 0x30(s6), 0, 0
            ps_neg f0v, f0v
            psq_st f0v, 0x0(d3), 0, 0
            lfs f0v, 0x38(s6)
            fneg f0v, f0v
            stfs f0v, 0x38(d23)
        }
    }
    MTH_Matrix44Vec3Transform((MTH_tt_Vector3*)&sp98[12], (const MTH_tt_Matrix44*)sp98, (const MTH_tt_Vector3*)&sp98[12]);
    if ((f04 & 0x10000) != 0) {
        MTH_Matrix44Vec3Transform(&sp34, (const MTH_tt_Matrix44*)sp98, &inst->v08);
    }
    if ((f04 & 0x20000) != 0) {
        MTH_Matrix44Vec3Transform(&sp40, (const MTH_tt_Matrix44*)sp98, &inst->v14);
        fn_80033584(&sp40, &sp40);
    }

    q = parts;
    for (i = 0; i < geo->nVerts; i++, q++) {
        fn_8001594C(&q->v3c);
        if ((f04 & 0x10000) != 0) {
            if (0.0f != invmass[i]) {
                q->v3c.x = sp34.x / invmass[i];
                q->v3c.y = sp34.y / invmass[i];
                q->v3c.z = sp34.z / invmass[i];
            }
        }
        MTH_tt_Vector3* vtx = ((MTH_tt_Vector3*)*(char**)((char*)lbl_8054E178 + 0x444)) + i;
        fn_80010CE0(&sp28, vtx, &q->pos);
        if ((f04 & 0x200000) != 0) {
            fn_80015FD4(&sp28, &sp28, inst->f20[5]);
            MTH_Vec3Add(&q->v3c, &q->v3c, &sp28);
        }
        if ((f04 & 0x40000) != 0) {
            MTH_Matrix44Vec3Transform(&sp28, (const MTH_tt_Matrix44*)&inst->tm, (const MTH_tt_Vector3*)q);
            MTH_Vec3Add(&sp28, &sp28, &inst->tm.pos);
            MTH_tt_TrMatrix* rm = *(MTH_tt_TrMatrix**)((char*)lbl_8054E178 + 0x440);
            MTH_Matrix44Vec3Transform(&sp1C, (const MTH_tt_Matrix44*)rm, &q->pos);
            MTH_Vec3Add(&sp1C, &sp1C, &rm->pos);
            fn_80010CE0(&sp1C, &sp1C, &sp28);
            fn_80015FD4(&sp1C, &sp1C, inst->f20[4]);
            MTH_Matrix44Vec3Transform(&sp28, (const MTH_tt_Matrix44*)*(MTH_tt_TrMatrix**)((char*)lbl_8054E178 + 0x440), &sp1C);
            fn_80010CE0(&q->v3c, &q->v3c, &sp28);
        }
        if ((f04 & 0x80000) != 0) {
            for (unsigned long z = 0; z < nz; z++) {
                ((K3D*)lbl_8054E178)->GZone_GetForce(&sp10, &spD8[z], &q->pos);
                MTH_Vec3Add(&q->v3c, &q->v3c, &sp10);
            }
        }
        if ((f04 & 0x20000) != 0) {
            float a = fn_80016250(MTH_f32_Vec3DotProduct(&sp40, &q->nrm));
            q->v3c.x = ((inst->f20[3] * a) * fn_8018D758(lbl_8054DBAC)) + q->v3c.x;
            q->v3c.y = ((inst->f20[3] * a) * fn_8018D758(lbl_8054DBAC)) + q->v3c.y;
            q->v3c.z = ((inst->f20[3] * a) * fn_8018D758(lbl_8054DBAC)) + q->v3c.z;
        }
        if ((f04 & 0x100000) != 0) {
            q->v3c.x = -((inst->f20[0] * (q->pos.x - q->prev.x)) - q->v3c.x);
            q->v3c.y = -((inst->f20[0] * (q->pos.y - q->prev.y)) - q->v3c.y);
            q->v3c.z = -((inst->f20[0] * (q->pos.z - q->prev.z)) - q->v3c.z);
        } else {
            q->v3c.x = -((inst->f20[0] * q->vel.x) - q->v3c.x);
            q->v3c.y = -((inst->f20[0] * q->vel.y) - q->v3c.y);
            q->v3c.z = -((inst->f20[0] * q->vel.z) - q->v3c.z);
        }
    }

    if ((f04 & 0x100000) == 0) {
        GOM_tt_SpringParticle* pa;
        unsigned long li;
        GOM_tt_SpringParticle* pb;
        GOM_tt_SpringLink* lk;
        lk = links;
        for (li = 0; li < nLinks; li++, lk++) {
            pa = parts + lk->a;
            pb = parts + lk->b;
            fn_80010CE0(&sp64, &pa->pos, &pb->pos);
            float len = PSVECMag(&sp64);
            if (len > 0.0001f) {
                float f28 = inst->f20[2] * (len - lk->rest);
                fn_80010CE0(&sp58, &pa->vel, &pb->vel);
                float dv = MTH_f32_Vec3DotProduct(&sp58, &sp64);
                float f29 = (inst->f20[1] * dv) / len;
                fn_80015FD4(&sp4C, &sp64, 1.0f / len);
                fn_80015FD4(&sp4C, &sp4C, -(f28 + f29));
                MTH_Vec3Add(&pa->v3c, &pa->v3c, &sp4C);
                fn_80010CE0(&pb->v3c, &pb->v3c, &sp4C);
            }
        }
    }
}

// Vector copy through compiler-allocated paired-single registers (MTH_M_VecCopy hard-codes f0).
#define SPR_VecCopy(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _b, _a; \
    asm { psq_l _a, 0(_s), 0, 0; psq_st _a, 0(_d), 0, 0; psq_l _b, 8(_s), 1, 0; psq_st _b, 8(_d), 1, 0 } }

// ---- 0x8025A070: GOM_spring::VerletIntegrate: position-Verlet step (pos += pos - prev + dt^2 * force) for particles
// with a nonzero inverse mass and a nonzero dt; then prev = old pos and the deformed vertex is written ----
void GOM_spring::VerletIntegrate(GOM_tt_SpringInstance* inst, float dt) {
    MTH_tt_Vector3* po;
    MTH_tt_Vector3* cur;
    GOM_tt_SpringParticle* q;
    unsigned long i;
    MTH_tt_Vector3* vtx;
    MTH_tt_Vector3 old;
    if (invmass != 0) {
        UseCBVertex();
        vtx = *(MTH_tt_Vector3**)((char*)lbl_8054E178 + 0x444);
        q = inst->parts;
        for (i = 0; i < geo->nVerts; i++) {
            po = &old;
            SPR_VecCopy(po, &q->pos);
            if (invmass[i] && dt) {
                q->pos.x = q->pos.x + ((q->pos.x - q->prev.x) + dt * (q->v3c.x * dt));
                q->pos.y = q->pos.y + ((q->pos.y - q->prev.y) + dt * (q->v3c.y * dt));
                q->pos.z = q->pos.z + ((q->pos.z - q->prev.z) + dt * (q->v3c.z * dt));
            }
            SPR_VecCopy(&q->prev, po);
            SPR_VecCopy(&q->v30, vtx);
            cur = vtx++;
            SPR_VecCopy(cur, &q->pos);
            q++;
        }
    }
}

// ---- 0x8025A1D8: GOM_spring::EulerIntegrate: explicit Euler step of every particle, then writes the new positions
// to the deformed vertex array (root +0x444) ----
void GOM_spring::EulerIntegrate(GOM_tt_SpringInstance* inst, float dt) {
    MTH_tt_Vector3* cur;
    GOM_tt_SpringParticle* q;
    unsigned long i;
    MTH_tt_Vector3* vtx;
    if (invmass != 0) {
        UseCBVertex();
        vtx = *(MTH_tt_Vector3**)((char*)lbl_8054E178 + 0x444);
        q = inst->parts;
        for (i = 0; i < geo->nVerts; i++) {
            float f2 = dt * invmass[i];
            SPR_VecCopy(&q->prev, &q->pos);
            q->vel.x += q->v3c.x * f2;
            q->vel.y += q->v3c.y * f2;
            q->vel.z += q->v3c.z * f2;
            q->pos.x += q->vel.x * dt;
            q->pos.y += q->vel.y * dt;
            q->pos.z += q->vel.z * dt;
            SPR_VecCopy(&q->v30, vtx);
            cur = vtx++;
            SPR_VecCopy(cur, &q->pos);
            q++;
        }
    }
}

// ---- 0x8025A30C: GOM_spring::GZoneCollide: pushes the particles and their deformed vertices out of a zone
// (type 0 sphere, type 1 capsule along the axis) and removes the velocity component into the zone. sp38 is a dead
// copy of the axis kept by the original ----
void GOM_spring::GZoneCollide(K3D_tt_GZone* z, GOM_tt_SpringInstance* inst) {
    MTH_tt_Vector3 sp44, sp38, sp2C, sp20, sp14, sp8;
    if (z->type == 0) {
        unsigned long i;
        MTH_tt_Vector3* vtx;
        GOM_tt_SpringParticle* q;
        SPR_VecCopy(&sp44, &z->center);
        q = inst->parts;
        vtx = *(MTH_tt_Vector3**)((char*)lbl_8054E178 + 0x444);
        for (i = 0; i < geo->nVerts; i++, q++, vtx++) {
            if (!(invmass[i] < 0.001f)) {
                fn_80010CE0(&sp2C, vtx, &sp44);
                float pen = PSVECMag(&sp2C) - z->radius;
                if (pen < 0.0f) {
                    fn_80033584(&sp20, &sp2C);
                    fn_80015FD4(&sp20, &sp20, MTH_f32_Vec3DotProduct(&sp20, &q->vel));
                    fn_80010CE0(&q->vel, &q->vel, &sp20);
                    fn_80033584(&sp2C, &sp2C);
                    fn_80015FD4(&sp2C, &sp2C, -pen);
                    MTH_Vec3Add(vtx, vtx, &sp2C);
                    MTH_Vec3Add(&q->pos, &q->pos, &sp2C);
                }
            }
        }
    } else if (z->type == 1) {
        unsigned long i;
        MTH_tt_Vector3* vtx;
        GOM_tt_SpringParticle* q;
        float proj, halfLen, radius;
        SPR_VecCopy(&sp44, &z->center);
        SPR_VecCopy(&sp14, &sp44);
        SPR_VecCopy(&sp38, &z->axis);
        SPR_VecCopy(&sp8, &sp38);
        halfLen = z->halfLen;
        radius = z->radius;
        q = inst->parts;
        vtx = *(MTH_tt_Vector3**)((char*)lbl_8054E178 + 0x444);
        for (i = 0; i < geo->nVerts; i++, q++, vtx++) {
            if (!(invmass[i] < 0.001f)) {
                fn_80010CE0(&sp2C, vtx, &sp14);
                proj = MTH_f32_Vec3DotProduct(&sp2C, &sp8);
                if (!(proj > halfLen + radius)) {
                    if (fn_80016250(proj) > halfLen) {
                        if (proj > 0.0f) {
                            MTH_Vec3AddScale(&sp2C, &sp14, &sp8, halfLen);
                        } else {
                            MTH_Vec3AddScale(&sp2C, &sp14, &sp8, -halfLen);
                        }
                        fn_80010CE0(&sp44, &q->pos, &sp2C);
                        float d = PSVECMag(&sp44);
                        if (d > radius) goto next;
                        fn_80015FD4(&sp44, &sp44, radius / d);
                        MTH_Vec3Add(&q->pos, &sp2C, &sp44);
                        fn_80033584(&sp20, &sp44);
                    } else {
                        fn_80015FD4(&sp2C, &sp8, proj);
                        MTH_Vec3Add(&sp2C, &sp2C, &sp14);
                        fn_80010CE0(&sp44, &q->pos, &sp2C);
                        float d = PSVECMag(&sp44);
                        if (d > radius) goto next;
                        fn_80015FD4(&sp44, &sp44, radius / d);
                        MTH_Vec3Add(&q->pos, &sp2C, &sp44);
                        fn_80033584(&sp20, &sp44);
                    }
                    fn_80015FD4(&sp20, &sp20, MTH_f32_Vec3DotProduct(&sp20, &q->vel));
                    fn_80010CE0(&q->vel, &q->vel, &sp20);
                }
            }
        next:;
        }
    }
}

