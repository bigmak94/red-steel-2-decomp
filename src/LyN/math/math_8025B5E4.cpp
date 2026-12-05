// GOM (geometric object modifiers) for K3D geometry: GOM_vgizmo, GOM_ffd (free-form deformation box), GOM_fur.
// main.dol 0x8025B5E4-0x8025C6F0 (packet D0218). pt_SearchInstance is defined at the end of the file so that
// its callers in this file call it out of line (the target does).
#include "LyN/lyn.h"

struct MTH_tt_TrMatrix { char pad[0x90]; };
struct K3D_VisualInstance;
struct GOM_tt_vgizmoInstance_;

extern char lbl_804A807C[0x480];                 // K3D heap
extern "C" void* fn_8001CBD8(char* heap, unsigned long size);
extern "C" void* fn_800404E8(char* heap, void* p, unsigned long size);
extern "C" void fn_800403C4(char* heap, void* p);
extern "C" void* memcpy(void*, const void*, unsigned long);
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);   // vector set
extern "C" void* fn_80076B78(unsigned long size);
extern "C" unsigned long fn_8002CCDC(unsigned long** cur, unsigned long a, unsigned long b, unsigned long c);
extern "C" void fn_8002CE84(void* dst, unsigned long** cur, unsigned long a, unsigned long b);
extern "C" double fn_802B845C(float base, float exponent);                  // pow

// K3D heap free for every delete (the deleting destructors call this).
inline void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }

// Bounding box of a geometry part: min at [3..5], max at [6..8].
struct K3D_tt_Bounds_ { float f[9]; };

// Geometry part at K3D_geometric+0x14: vptr at +0x04 (after one data word), slot 11 (byte 0x34) fills the bounds.
struct K3D_PartBase_ { unsigned long f0; };
class K3D_Part_ : public K3D_PartBase_ {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void GetBounds(K3D_tt_Bounds_* out);
};

class K3D_geometric {
public:
    char pad0[0x14];
    K3D_Part_* part;                             // 0x14
    char pad18[0x2c - 0x18];
    unsigned long f2c;                           // 0x2C: non-zero when the geometry has vertex normals
    MTH_tt_Vector3* pt_GetVertexNormals();
    void ComputeVertexNormals(MTH_tt_Vector3* normals, MTH_tt_Vector3* verts);
};

// Engine GOM base class (same layout as math_80255210.cpp).
class GOM {
public:
    GOM();
    virtual ~GOM();                                         // slot 0
    virtual GOM* po_CreateFromBuffer(unsigned long**) const;  // slot 1
    virtual GOM* po_GetNewInstance(K3D_geometric* g) const;   // slot 2
    virtual GOM* po_Duplicate() const;                      // slot 3
    virtual void vf4();                                     // slot 4
    virtual void Reinit(K3D_VisualInstance* vi);            // slot 5
    virtual void Destroy();                                 // slot 6
    virtual void vf7();                                     // slot 7
    virtual void vf8();                                     // slot 8
    virtual bool b_Applyable() const;                       // slot 9
    unsigned long f04;                                      // +0x04 flags
    void UseCBVertex();
};

// Engine state object (lbl_8054E178): the current visual instance and the vertex/matrix buffers that the
// GOM modifiers read and write.
struct GOM_Root_ {
    char pad0[0x430];
    K3D_VisualInstance* cur;                     // 0x430
    unsigned long nA;                            // 0x434 vertex count A
    unsigned long nB;                            // 0x438 vertex count B
    char pad1[4];
    void* mtx;                                   // 0x440 0x90-byte matrix
    MTH_tt_Vector3* ptrA;                        // 0x444 vertices A (nA * 12 bytes)
    MTH_tt_Vector3* ptrB;                        // 0x448 vertices B (nB * 12 bytes)
};
extern GOM_Root_* lbl_8054E178;

// Per-visual-instance record for a vgizmo (size 0xAC, pool-allocated from lbl_804A807C).
struct GOM_tt_vgizmoInstance_ {
    unsigned long key;                           // 0x00 K3D_VisualInstance* it belongs to
    MTH_tt_Vector3* pA;                          // 0x04 copy of root vertices A
    MTH_tt_Vector3* pNrm;                        // 0x08 vertex normals
    MTH_tt_Vector3* pB;                          // 0x0C copy of root vertices B
    unsigned long nA;                            // 0x10
    unsigned long nB;                            // 0x14
    char mtx[0x90];                              // 0x18 matrix copy
    GOM_tt_vgizmoInstance_* next;                // 0xA8
};

class GOM_vgizmo : public GOM {
public:
    GOM_vgizmo();
    virtual ~GOM_vgizmo();
    char pad8[4];
    K3D_geometric* geom;                         // 0x0C
    GOM_tt_vgizmoInstance_* head;                // 0x10 instance list

    void* operator new(unsigned long n) { return fn_8001CBD8(lbl_804A807C, n); }

    GOM_vgizmo* po_GetNewInstance(K3D_geometric* g) const;
    GOM_vgizmo* po_Duplicate() const;
    void Apply();
    void GetCurrentBuffer(K3D_VisualInstance* vi, MTH_tt_TrMatrix* m, MTH_tt_Vector3** a, MTH_tt_Vector3** b,
                          MTH_tt_Vector3** c);
    GOM_vgizmo* po_CreateFromBuffer(unsigned long** cur) const;
    GOM_tt_vgizmoInstance_* pt_SearchInstance(K3D_VisualInstance* vi, GOM_tt_vgizmoInstance_** prev);
    void UseIt(K3D_VisualInstance* vi, unsigned long add);
};

// vgizmo copy: virtual slot 2 makes the new object for the same geometry, then the header fields are copied.
GOM_vgizmo* GOM_vgizmo::po_Duplicate() const {
    GOM_vgizmo* n = (GOM_vgizmo*)po_GetNewInstance(geom);
    n->f04 = f04;
    n->geom = geom;
    return n;
}

extern "C" void fn_8025B630(void* self, void* vi) {
}

void GOM_vgizmo::Apply() {
    GOM_tt_vgizmoInstance_* inst;
    if (lbl_8054E178->cur != 0) {
        inst = pt_SearchInstance((K3D_VisualInstance*)lbl_8054E178->cur, 0);
    } else {
        inst = 0;
    }
    if (inst != 0) {
        K3D_geometric* g = geom;
        unsigned long bytesA = lbl_8054E178->nA * 12;
        unsigned long bytesB = lbl_8054E178->nB * 12;
        if (g->f2c != 0) {
            MTH_tt_Vector3* normals = g->pt_GetVertexNormals();
            if (!(inst->pNrm != 0 && inst->nA == lbl_8054E178->nA)) {
                inst->pNrm = (MTH_tt_Vector3*)fn_800404E8(lbl_804A807C, inst->pNrm, bytesA);
            }
            memcpy(inst->pNrm, normals, bytesA);
        } else {
            if (inst->pNrm != 0) {
                fn_800403C4(lbl_804A807C, inst->pNrm);
            }
            inst->pNrm = 0;
        }
        if (inst->nA != lbl_8054E178->nA) {
            inst->pA = (MTH_tt_Vector3*)fn_800404E8(lbl_804A807C, inst->pA, bytesA);
        }
        if (inst->nB != lbl_8054E178->nB) {
            inst->pB = (MTH_tt_Vector3*)fn_800404E8(lbl_804A807C, inst->pB, bytesB);
        }
        inst->nA = lbl_8054E178->nA;
        inst->nB = lbl_8054E178->nB;
        memcpy(inst->pA, lbl_8054E178->ptrA, bytesA);
        memcpy(inst->pB, lbl_8054E178->ptrB, bytesB);
        if ((void*)inst->mtx != lbl_8054E178->mtx) {
            memcpy(inst->mtx, lbl_8054E178->mtx, 0x90);
        }
    }
}

void GOM_vgizmo::GetCurrentBuffer(K3D_VisualInstance* vi, MTH_tt_TrMatrix* m, MTH_tt_Vector3** a,
                                  MTH_tt_Vector3** b, MTH_tt_Vector3** c) {
    GOM_tt_vgizmoInstance_* inst;
    *a = 0;
    *b = 0;
    inst = pt_SearchInstance(vi, 0);
    if (inst != 0) {
        if ((void*)m != (void*)inst->mtx) {
            memcpy(m, inst->mtx, 0x90);
        }
        *a = (MTH_tt_Vector3*)inst->pA;
        *b = (MTH_tt_Vector3*)inst->pB;
        if (c != 0) {
            if (inst->pNrm == 0) {
                inst->pNrm = (MTH_tt_Vector3*)fn_800404E8(lbl_804A807C, inst->pNrm, inst->nA * 12);
                geom->ComputeVertexNormals(inst->pNrm, inst->pA);
            }
            *c = inst->pNrm;
        }
    }
}

GOM_vgizmo* GOM_vgizmo::po_CreateFromBuffer(unsigned long** cur) const {
    return new GOM_vgizmo();
}

extern "C" long fn_8025B9F0(void* self) {
    return 0;
}

extern "C" long fn_8025B9F8(void* self) {
    return 9;
}

// ---------------------------------------------------------------------------------------------
// GOM_ffd: free-form deformation box. Layout: vptr 0x00, geometry 0x0C, counts 0x10-0x12 (2..16),
// max corner 0x14, min corner 0x20, control-point buffer 0x2C (count * 12 bytes). Object size 0x30.
// ---------------------------------------------------------------------------------------------
class GOM_ffd : public GOM {
public:
    GOM_ffd();
    virtual ~GOM_ffd();
    char pad8[4];
    K3D_geometric* geom;                         // 0x0C
    unsigned char nx;                            // 0x10
    unsigned char ny;                            // 0x11
    unsigned char nz;                            // 0x12
    char pad13;
    MTH_tt_Vector3 max;                          // 0x14
    MTH_tt_Vector3 min;                          // 0x20
    MTH_tt_Vector3* buf;                         // 0x2C

    void* operator new(unsigned long n) { return fn_8001CBD8(lbl_804A807C, n); }

    GOM_ffd* po_GetNewInstance(K3D_geometric* g) const;
    GOM_ffd* po_Duplicate() const;
    void ComputeCP();
    void GetCurve(unsigned long n, float t, float* out);
    void EvalVolume(float s, float t, float u, MTH_tt_Vector3* out);
    void Apply();
    void Destroy();
    GOM_ffd* po_CreateFromBuffer(unsigned long** cur) const;
};

GOM_ffd::GOM_ffd() {
    nx = 3;
    ny = 3;
    nz = 3;
    fn_80017540(&max, 5.0f, 5.0f, 5.0f);
    fn_80017540(&min, 0.0f, 0.0f, 0.0f);
    buf = 0;
}

// New box around the geometry's bounds.
GOM_ffd* GOM_ffd::po_GetNewInstance(K3D_geometric* g) const {
    K3D_tt_Bounds_ b;
    GOM_ffd* n = new GOM_ffd();
    n->geom = g;
    g->part->GetBounds(&b);
    fn_80017540(&n->max, b.f[6], b.f[7], b.f[8]);
    fn_80017540(&n->min, b.f[3], b.f[4], b.f[5]);
    n->ComputeCP();
    return n;
}

GOM_ffd* GOM_ffd::po_Duplicate() const {
    GOM_ffd* n = (GOM_ffd*)po_GetNewInstance(geom);
    n->f04 = f04;
    n->geom = geom;
    MTH_M_VecCopy(&n->min, &min);
    MTH_M_VecCopy(&n->max, &max);
    n->nx = nx;
    n->ny = ny;
    n->nz = nz;
    if (n->buf != 0) {
        fn_800403C4(lbl_804A807C, n->buf);
    }
    n->buf = (MTH_tt_Vector3*)fn_8001CBD8(lbl_804A807C, (unsigned long)(nx * ny * nz) * 12);
    memcpy(n->buf, buf, (unsigned long)(nx * ny * nz) * 12);
    return n;
}

void GOM_ffd::ComputeCP() {
    if (nx < 2) nx = 2;
    if (nx > 16) nx = 16;
    if (ny < 2) ny = 2;
    if (ny > 16) ny = 16;
    if (nz < 2) nz = 2;
    if (nz > 16) nz = 16;
    if (buf != 0) {
        fn_800403C4(lbl_804A807C, buf);
    }
    buf = (MTH_tt_Vector3*)fn_8001CBD8(lbl_804A807C, (unsigned long)(nx * ny * nz) * 12);
    MTH_tt_Vector3* out = buf;
    for (unsigned long i = 0; i < nx; i++) {
        for (unsigned long j = 0; j < ny; j++) {
            for (unsigned long k = 0; k < nz; k++) {
                out->x = min.x + ((float)i * (max.x - min.x)) / (float)(nx - 1);
                out->y = min.y + ((float)j * (max.y - min.y)) / (float)(ny - 1);
                out->z = min.z + ((float)k * (max.z - min.z)) / (float)(nz - 1);
                out++;
            }
        }
    }
}

// Bernstein basis of degree n-1 at t, written to out[0..n-1].
void GOM_ffd::GetCurve(unsigned long n, float t, float* out) {
    if (n <= 2) {
        out[1] = t;
        out[0] = 1.0f - t;
        return;
    }
    if (n == 3) {
        out[0] = (1.0f - t) * (1.0f - t);
        out[1] = (2.0f * t) * (1.0f - t);
        out[2] = t * t;
        return;
    }
    if (n == 4) {
        out[0] = (1.0f - t) * ((1.0f - t) * (1.0f - t));
        out[1] = (1.0f - t) * ((3.0f * t) * (1.0f - t));
        out[2] = (1.0f - t) * ((3.0f * t) * t);
        out[3] = t * (t * t);
        return;
    }
    if (n == 5) {
        out[0] = (1.0f - t) * ((1.0f - t) * ((1.0f - t) * (1.0f - t)));
        out[1] = (1.0f - t) * ((1.0f - t) * ((4.0f * t) * (1.0f - t)));
        out[2] = (1.0f - t) * ((1.0f - t) * ((6.0f * t) * t));
        out[3] = (1.0f - t) * (t * ((4.0f * t) * t));
        out[4] = t * (t * (t * t));
        return;
    }
    float fm = 1.0f;
    for (unsigned long i = 0; i < n - 1; i++) {
        fm *= (float)(n - 1 - i);
    }
    for (unsigned long k = 0; k < n; k++) {
        float fk;
        float fa = 1.0f;
        unsigned long a = n - k - 1;
        for (unsigned long i2 = 0; i2 < a; i2++) {
            fa *= (float)(a - i2);
        }
        fk = 1.0f;
        for (unsigned long i3 = 0; i3 < k; i3++) {
            fk *= (float)(k - i3);
        }
        float p1;
        float binom = fm / (fa * fk);
        p1 = (float)fn_802B845C(1.0f - t, (float)n - (float)k - 1.0f);
        float p2 = (float)fn_802B845C(t, (float)k);
        out[k] = binom * (p2 * p1);
    }
}

// out = sum over the control points of B_i(s) B_j(t) B_k(u) * P_ijk.
// NONMATCHING: 99.2% loop-invariant GPR numbering (array bases / ny / nz), logic and ps asm verified
void GOM_ffd::EvalVolume(float s, float t, float u, MTH_tt_Vector3* out) {
    if (s < 0.0f || t < 0.0f || u < 0.0f) return;
    if (s > 1.0f || t > 1.0f || u > 1.0f) return;
    float bx[64];
    float by[64];
    float bz[64];
    GetCurve(nx, s, bx);
    GetCurve(ny, t, by);
    GetCurve(nz, u, bz);
    MTH_tt_Vector3* p = buf;
    out->x = out->y = out->z = 0.0f;
    for (long i = 0; i < nx; i++) {
        for (long j = 0; j < ny; j++) {
            for (long k = 0; k < nz; k++) {
                register MTH_tt_Vector3* q = p++;
                register float w = bz[k] * (bx[i] * by[j]);
                register MTH_tt_Vector3* o = out;
                register float oz, qxy, qz, oxy;
                asm {
                    psq_l oxy, 0(o), 0, 0
                    lfs oz, 8(o)
                    psq_l qxy, 0(q), 0, 0
                    lfs qz, 8(q)
                    ps_madds0 oxy, qxy, w, oxy
                    fmadds oz, qz, w, oz
                    psq_st oxy, 0(o), 0, 0
                    stfs oz, 8(o)
                }
            }
        }
    }
}

// Deform the current vertex buffer: each vertex is mapped into the box (0..1 per axis) and evaluated.
// NONMATCHING: 99.8% one FPR (vertex xy in the ps_sub asm is f0, target f2), logic verified
void GOM_ffd::Apply() {
    UseCBVertex();
    MTH_tt_Vector3 uvw;
    MTH_tt_Vector3 d;
    register MTH_tt_Vector3* rd;
    MTH_tt_Vector3* p = lbl_8054E178->ptrA;
    MTH_tt_Vector3* end = p + lbl_8054E178->nA;
    for (; p < end; p++) {
        rd = &d;
        {
            register MTH_tt_Vector3* ra = p;
            register MTH_tt_Vector3* rb = &min;
            register float axy, bxy, az, bz, r;
            asm {
                psq_l axy, 0(ra), 0, 0
                psq_l bxy, 0(rb), 0, 0
                psq_l az, 8(ra), 1, 0
                ps_sub r, axy, bxy
                psq_l bz, 8(rb), 1, 0
                psq_st r, 0(rd), 0, 0
                ps_sub r, az, bz
                psq_st r, 8(rd), 1, 0
            }
        }
        uvw.x = d.x / (max.x - min.x);
        uvw.y = d.y / (max.y - min.y);
        uvw.z = d.z / (max.z - min.z);
        EvalVolume(uvw.x, uvw.y, uvw.z, p);
    }
}

extern "C" void fn_8025C370(void* self, void* vi) {
}

void GOM_ffd::Destroy() {
    if (buf != 0) {
        fn_800403C4(lbl_804A807C, buf);
        buf = 0;
    }
    delete this;
}

// Deleting destructor: flags > 0 frees the object back to the K3D heap.
GOM_ffd::~GOM_ffd() {}

GOM_ffd* GOM_ffd::po_CreateFromBuffer(unsigned long** cur) const {
    GOM_ffd* o = new GOM_ffd();
    unsigned long flag = fn_8002CCDC(cur, 2, 0, 0);
    o->f04 = fn_8002CCDC(cur, 2, 0, 0);
    if (flag == 0) {
        o->ComputeCP();
        return o;
    }
    o->nx = (unsigned char)fn_8002CCDC(cur, 2, 0, 0);
    o->ny = (unsigned char)fn_8002CCDC(cur, 2, 0, 0);
    o->nz = (unsigned char)fn_8002CCDC(cur, 2, 0, 0);
    fn_8002CE84(&o->max, cur, 2, 0);
    fn_8002CE84(&o->min, cur, 2, 0);
    o->buf = (MTH_tt_Vector3*)fn_8001CBD8(lbl_804A807C, (unsigned long)(o->nx * o->ny * o->nz) * 12);
    for (unsigned long i = 0; i < (unsigned long)(o->nx * o->ny * o->nz); i++) {
        fn_8002CE84(&o->buf[i], cur, 2, 0);
    }
    return o;
}

extern "C" long fn_8025C5BC(void* self) {
    return 0x100000;
}

extern "C" long fn_8025C5C4(void* self) {
    return 6;
}

// ---------------------------------------------------------------------------------------------
// GOM_fur: fur modifier. Layout: vptr 0x00, geometry 0x0C, floats 0x10-0x20, long 0x28. Object size 0x2C.
// ---------------------------------------------------------------------------------------------
class GOM_fur : public GOM {
public:
    GOM_fur();
    virtual ~GOM_fur();
    char pad8[4];
    K3D_geometric* geom;                         // 0x0C
    float f10;
    float f14;
    float f18;                                   // 3.5 by default
    float f1c;
    float f20;
    char pad24[4];
    unsigned long f28;                           // 10 by default

    void* operator new(unsigned long n) { return fn_80076B78(n); }

    GOM_fur* po_GetNewInstance(K3D_geometric* g) const;
    GOM_fur* po_Duplicate() const;
};

GOM_fur::GOM_fur() {
    f28 = 10;
    f18 = 3.5f;
    f1c = 0.0f;
    f20 = 0.0f;
    f10 = 0.0f;
    f14 = 0.0f;
}

GOM_fur* GOM_fur::po_GetNewInstance(K3D_geometric* g) const {
    GOM_fur* n = new GOM_fur();
    n->geom = g;
    return n;
}

GOM_fur* GOM_fur::po_Duplicate() const {
    GOM_fur* n = (GOM_fur*)po_GetNewInstance(geom);
    n->geom = geom;
    n->f04 = f04;
    n->f28 = f28;
    n->f18 = f18;
    n->f1c = f1c;
    n->f20 = f20;
    n->f10 = f10;
    n->f14 = f14;
    n->f14 = f14;
    return n;
}

// Out of address order on purpose: its callers above call it out of line, as the target does.
GOM_tt_vgizmoInstance_* GOM_vgizmo::pt_SearchInstance(K3D_VisualInstance* vi, GOM_tt_vgizmoInstance_** prev) {
    GOM_tt_vgizmoInstance_* cur = head;
    GOM_tt_vgizmoInstance_* before = 0;
    while (cur != 0) {
        if (cur->key == (unsigned long)vi) {
            if (prev != 0) {
                *prev = before;
            }
            return cur;
        }
        before = cur;
        cur = cur->next;
    }
    return 0;
}

// Attach (add != 0) or detach a visual instance: detaching unlinks its record and frees its buffers.
void GOM_vgizmo::UseIt(K3D_VisualInstance* vi, unsigned long add) {
    if (add != 0) {
        if (pt_SearchInstance(vi, 0) == 0) {
            GOM_tt_vgizmoInstance_* n = (GOM_tt_vgizmoInstance_*)fn_8001CBD8(lbl_804A807C, 0xAC);
            n->key = (unsigned long)vi;
            n->pA = 0;
            n->pNrm = 0;
            n->pB = 0;
            n->nA = 0;
            n->nB = 0;
            n->next = head;
            head = n;
        }
    } else {
        GOM_tt_vgizmoInstance_* prev;
        GOM_tt_vgizmoInstance_* found = pt_SearchInstance(vi, &prev);
        if (found != 0) {
            GOM_tt_vgizmoInstance_* next = found->next;
            if (prev == 0) {
                head = next;
            } else {
                prev->next = next;
            }
            fn_800403C4(lbl_804A807C, found->pA);
            fn_800403C4(lbl_804A807C, found->pNrm);
            fn_800403C4(lbl_804A807C, found->pB);
            fn_800403C4(lbl_804A807C, found);
        }
    }
}
