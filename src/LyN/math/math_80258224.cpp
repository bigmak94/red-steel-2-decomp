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

extern char lbl_804A807C[0x480];                            // K3D heap
extern void* lbl_8054E178;                                  // K3D state root (K3D_S_)
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_8001594C(MTH_tt_Vector3* v);            // zero a vector
extern "C" void* fn_80040290(void* heap, unsigned long size);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" float fn_80016250();
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);
extern "C" void fn_80033584(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
void MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3AddScale__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3f(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float s);
float MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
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

// NONMATCHING: 96% register allocation in the vertex-loop pointers (logic verified)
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

    for (unsigned short b = 0; b < n24; b++) {
        SKIN_tt_VertexPonderationList* l = pdrt[b];
        SKIN_item* it = (SKIN_item*)l->items;
        SKIN_item* end = it + l->count;
        for (; it < end; it++) {
            unsigned short v = it->v;
            if (cnt[v] < 8) {
                recs[v].w[cnt[v]] = it->w;
                recs[v].b[cnt[v]] = (unsigned char)b;
                cnt[v]++;
            }
        }
    }

    for (unsigned long v = 0; v < n20; v++) {
        K3D_geometric_tt_OneVertexPonderation<8>* r = &recs[v];
        while (cnt[v] > maxInfl) {
            float mn = r->w[0];
            unsigned long am = 0;
            for (unsigned long k = 1; k < cnt[v]; k++) {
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

// NONMATCHING: 97% this/sel register assignment (logic verified)
// ---- 0x80258760: GOM_skin::ApplyLOD: picks the LOD from the camera distance (lod[i].dist thresholds), adds the
// render-state bias b64, clamps to 0..3, drops LODs with no threshold and selects it ----
unsigned char GOM_skin::ApplyLOD() {
    MTH_tt_Vector3 sp20, sp14, sp8;
    void** vt = *(void***)(*(char**)(*(char**)((char*)lbl_8054E178 + 0x42c) + 0x14) + 4);
    ((void (*)(void*, MTH_tt_Vector3*, void*))vt[0x34 / 4])(*(char**)(*(char**)((char*)lbl_8054E178 + 0x42c) + 0x14), &sp8, lbl_8054E178);
    float d = lbl_8054E194->f32_ComputeVisibilityDistance(&sp14, &sp20, (const MTH_tt_TrMatrix*)(*(char**)((char*)lbl_8054E178 + 0x430) + 0x28));

    long sel = 0;
    if (lod[0].dist != 0.0f && d > lod[0].dist) {
        sel = 1;
        for (long i = 1; i < 4; i++) {
            if (lod[i].dist == 0.0f) {
                sel--;
                break;
            }
            if (d <= lod[i].dist) break;
            sel++;
        }
    }
    unsigned long w104 = *(unsigned long*)((char*)lbl_8054E178 + 0x104);
    if (w104 == *(unsigned long*)((char*)lbl_8054E178 + 0x110) || w104 == *(unsigned long*)((char*)lbl_8054E178 + 0x12c)) {
        sel += (signed char)b64;
    }
    if (sel >= 4) sel = 3;
    if (sel <= 0) sel = 0;
    for (long c = sel; c > 0; c--) {
        if (lod[sel].dist != 0.0f) break;
        sel--;
    }
    SelectLOD((unsigned char)sel);
    return (unsigned char)sel;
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
// NONMATCHING: 90% position update and psq copies scheduled differently
// ---- 0x8025A070: GOM_spring::VerletIntegrate: position-Verlet step (pos += pos - prev + dt^2 * force) for particles
// with a nonzero inverse mass and a nonzero dt; then prev = old pos and the deformed vertex is written ----
void GOM_spring::VerletIntegrate(GOM_tt_SpringInstance* inst, float dt) {
    if (invmass != 0) {
        UseCBVertex();
        MTH_tt_Vector3* vtx = *(MTH_tt_Vector3**)((char*)lbl_8054E178 + 0x444);
        GOM_tt_SpringParticle* q = inst->parts;
        MTH_tt_Vector3 old;
        for (unsigned long i = 0; i < geo->nVerts; i++) {
            MTH_M_VecCopy(&old, &q->pos);
            if (invmass[i] != 0.0f && dt != 0.0f) {
                q->pos.x = q->pos.x + ((q->pos.x - q->prev.x) + dt * (q->v3c.x * dt));
                q->pos.y = q->pos.y + ((q->pos.y - q->prev.y) + dt * (q->v3c.y * dt));
                q->pos.z = q->pos.z + ((q->pos.z - q->prev.z) + dt * (q->v3c.z * dt));
            }
            MTH_M_VecCopy(&q->prev, &old);
            MTH_M_VecCopy(&q->v30, vtx);
            MTH_M_VecCopy(vtx, &q->pos);
            vtx++;
            q++;
        }
    }
}

// NONMATCHING: 79% prev/vertex copies are scheduled inline in the target (psq interleaved with the math)
// ---- 0x8025A1D8: GOM_spring::EulerIntegrate: explicit Euler step of every particle, then writes the new positions
// to the deformed vertex array (root +0x444) ----
void GOM_spring::EulerIntegrate(GOM_tt_SpringInstance* inst, float dt) {
    if (invmass != 0) {
        UseCBVertex();
        MTH_tt_Vector3* vtx = *(MTH_tt_Vector3**)((char*)lbl_8054E178 + 0x444);
        GOM_tt_SpringParticle* q = inst->parts;
        for (unsigned long i = 0; i < geo->nVerts; i++) {
            MTH_M_VecCopy(&q->prev, &q->pos);
            float f2 = dt * invmass[i];
            q->vel.x += q->v3c.x * f2;
            q->vel.y += q->v3c.y * f2;
            q->vel.z += q->v3c.z * f2;
            q->pos.x += q->vel.x * dt;
            q->pos.y += q->vel.y * dt;
            q->pos.z += q->vel.z * dt;
            MTH_M_VecCopy(&q->v30, vtx);
            MTH_M_VecCopy(vtx, &q->pos);
            vtx++;
            q++;
        }
    }
}

// NONMATCHING: 87% stack frame and register allocation of the sp locals (logic verified)
// ---- 0x8025A30C: GOM_spring::GZoneCollide: pushes the particles and their deformed vertices out of a zone
// (type 0 sphere, type 1 capsule along the axis) and removes the velocity component into the zone ----
void GOM_spring::GZoneCollide(K3D_tt_GZone* z, GOM_tt_SpringInstance* inst) {
    MTH_tt_Vector3 sp2C, sp20, sp14, sp8, sp44;
    if (z->type == 0) {
        MTH_M_VecCopy(&sp44, &z->center);
        MTH_tt_Vector3* vtx = *(MTH_tt_Vector3**)((char*)lbl_8054E178 + 0x444);
        GOM_tt_SpringParticle* q = inst->parts;
        for (unsigned long i = 0; i < geo->nVerts; i++) {
            if (invmass[i] >= lbl_8054F270) {
                fn_80010CE0(&sp2C, vtx, &sp44);
                float pen = PSVECMag(&sp2C) - z->radius;
                if (pen < 0.0f) {
                    fn_80033584(&sp20, &sp2C);
                    float dt = MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(&sp20, &q->vel);
                    fn_80015FD4(&sp20, &sp20, dt);
                    fn_80010CE0(&q->vel, &q->vel, &sp20);
                    fn_80033584(&sp2C, &sp2C);
                    fn_80015FD4(&sp2C, &sp2C, -pen);
                    MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(vtx, vtx, &sp2C);
                    MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&q->pos, &q->pos, &sp2C);
                }
            }
            q++;
            vtx++;
        }
    } else if (z->type == 1) {
        MTH_M_VecCopy(&sp44, &z->center);
        MTH_M_VecCopy(&sp14, &z->center);
        MTH_M_VecCopy(&sp8, &z->axis);
        float halfLen = z->halfLen;
        float radius = z->radius;
        MTH_tt_Vector3* vtx = *(MTH_tt_Vector3**)((char*)lbl_8054E178 + 0x444);
        GOM_tt_SpringParticle* q = inst->parts;
        for (unsigned long i = 0; i < geo->nVerts; i++) {
            if (invmass[i] >= lbl_8054F270) {
                fn_80010CE0(&sp2C, vtx, &sp14);
                float proj = MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(&sp2C, &sp8);
                if (!(proj > halfLen + radius)) {
                    bool hit = false;
                    if (fn_80016250() > halfLen) {
                        if (proj > 0.0f) {
                            MTH_Vec3AddScale__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3f(&sp2C, &sp14, &sp8, halfLen);
                        } else {
                            MTH_Vec3AddScale__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3f(&sp2C, &sp14, &sp8, -halfLen);
                        }
                        fn_80010CE0(&sp44, &q->pos, &sp2C);
                        float d = PSVECMag(&sp44);
                        if (!(d > radius)) {
                            fn_80015FD4(&sp44, &sp44, radius / d);
                            MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&q->pos, &sp2C, &sp44);
                            fn_80033584(&sp20, &sp44);
                            hit = true;
                        }
                    } else {
                        fn_80015FD4(&sp2C, &sp8, proj);
                        MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&sp2C, &sp2C, &sp14);
                        fn_80010CE0(&sp44, &q->pos, &sp2C);
                        float d = PSVECMag(&sp44);
                        if (!(d > radius)) {
                            fn_80015FD4(&sp44, &sp44, radius / d);
                            MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&q->pos, &sp2C, &sp44);
                            fn_80033584(&sp20, &sp44);
                            hit = true;
                        }
                    }
                    if (hit) {
                        float dt = MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(&sp20, &q->vel);
                        fn_80015FD4(&sp20, &sp20, dt);
                        fn_80010CE0(&q->vel, &q->vel, &sp20);
                    }
                }
            }
            q++;
            vtx++;
        }
    }
}

