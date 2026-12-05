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
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);
extern "C" void* fn_80076B78(unsigned long size);
extern "C" unsigned long fn_8002CCDC(unsigned long** cur, unsigned long a, unsigned long b, unsigned long c);
extern "C" void fn_8002CE84(void* dst, unsigned long** cur, unsigned long a, unsigned long b);
extern "C" double fn_802B845C(float base, float exponent);
extern "C" void* __ct__10GOM_vgizmoFv(void* self);
extern "C" void __ct__3GOMFv(void* self);
extern "C" void __dt__3GOMFv(void* self, long flags);
extern "C" void* __vt__7GOM_ffd[];
extern "C" void* __vt__7GOM_fur[];

class K3D_geometric {
public:
    char pad0[0x2c];
    unsigned long f2c;                           // 0x2C: non-zero when the geometry has vertex normals
    MTH_tt_Vector3* pt_GetVertexNormals();
    void ComputeVertexNormals(MTH_tt_Vector3* normals, MTH_tt_Vector3* verts);
};

class GOM {
public:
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

class GOM_vgizmo {
public:
    void** vt;                                   // 0x00
    unsigned long f4;                            // 0x04
    char pad8[4];
    K3D_geometric* geom;                         // 0x0C
    GOM_tt_vgizmoInstance_* head;                // 0x10 instance list

    GOM_vgizmo* po_Duplicate() const;
    void Apply();
    void GetCurrentBuffer(K3D_VisualInstance* vi, MTH_tt_TrMatrix* m, MTH_tt_Vector3** a, MTH_tt_Vector3** b,
                          MTH_tt_Vector3** c);
    GOM_vgizmo* po_CreateFromBuffer(unsigned long** cur) const;
    GOM_tt_vgizmoInstance_* pt_SearchInstance(K3D_VisualInstance* vi, GOM_tt_vgizmoInstance_** prev);
    void UseIt(K3D_VisualInstance* vi, unsigned long add);
};

// NONMATCHING: 99.5% instruction order differs, logic matches
// vgizmo copy: virtual slot 2 (byte 0x10) makes the new object for the same geometry, then the header fields
// are copied.
GOM_vgizmo* GOM_vgizmo::po_Duplicate() const {
    typedef void* (*NewFn)(const GOM_vgizmo*, K3D_geometric*);
    GOM_vgizmo* n = (GOM_vgizmo*)((NewFn)vt[4])(this, geom);
    n->f4 = f4;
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
    GOM_vgizmo* o = (GOM_vgizmo*)fn_8001CBD8(lbl_804A807C, 0x14);
    if (o != 0) {
        o = (GOM_vgizmo*)__ct__10GOM_vgizmoFv(o);
    }
    return o;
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
class GOM_ffd {
public:
    void** vt;                                   // 0x00
    unsigned long f4;                            // 0x04
    char pad8[4];
    K3D_geometric* geom;                         // 0x0C
    unsigned char nx;                            // 0x10
    unsigned char ny;                            // 0x11
    unsigned char nz;                            // 0x12
    char pad13;
    MTH_tt_Vector3 max;                          // 0x14
    MTH_tt_Vector3 min;                          // 0x20
    MTH_tt_Vector3* buf;                         // 0x2C

    GOM_ffd* po_GetNewInstance(K3D_geometric* g) const;
    GOM_ffd* po_Duplicate() const;
    void ComputeCP();
    void GetCurve(unsigned long n, float t, float* out);
    void EvalVolume(float s, float t, float u, MTH_tt_Vector3* out);
    void Apply();
    void Destroy();
    GOM_ffd* po_CreateFromBuffer(unsigned long** cur) const;
};

// NONMATCHING: 92.3% instruction order differs, logic matches
extern "C" GOM_ffd* __ct__7GOM_ffdFv(GOM_ffd* self) {
    __ct__3GOMFv(self);
    self->nx = 3;
    *(void***)self = __vt__7GOM_ffd;
    self->ny = 3;
    self->nz = 3;
    fn_80017540(&self->max, 5.0f, 5.0f, 5.0f);
    fn_80017540(&self->min, 0.0f, 0.0f, 0.0f);
    self->buf = 0;
    return self;
}

// NONMATCHING: 99.8% instruction order differs, logic matches
GOM_ffd* GOM_ffd::po_GetNewInstance(K3D_geometric* g) const {
    GOM_ffd* n = (GOM_ffd*)fn_8001CBD8(lbl_804A807C, 0x30);
    if (n != 0) {
        n = __ct__7GOM_ffdFv(n);
    }
    n->geom = g;
    // Bounds come from the sub-object at geometry+0x14 through its vtable slot 0x34.
    float tmp[9];
    char* sub = *(char**)((char*)g + 0x14);
    void** svt = *(void***)(sub + 4);
    typedef void (*BoundsFn)(void*, float*);
    ((BoundsFn)svt[0x34 / 4])(sub, tmp);
    fn_80017540(&n->max, tmp[6], tmp[7], tmp[8]);
    fn_80017540(&n->min, tmp[3], tmp[4], tmp[5]);
    n->ComputeCP();
    return n;
}

// NONMATCHING: 93.3% instruction order differs, logic matches
GOM_ffd* GOM_ffd::po_Duplicate() const {
    typedef void* (*NewFn)(const GOM_ffd*, K3D_geometric*);
    GOM_ffd* n = (GOM_ffd*)((NewFn)vt[4])(this, geom);
    n->f4 = f4;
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
// NONMATCHING: 92.2% float operation order differs, logic matches
void GOM_ffd::GetCurve(unsigned long n, float t, float* out) {
    if (n <= 2) {
        out[1] = t;
        out[0] = 1.0f - t;
        return;
    }
    if (n == 3) {
        out[2] = t * t;
        out[0] = (1.0f - t) * (1.0f - t);
        out[1] = (2.0f * t) * (1.0f - t);
        return;
    }
    if (n == 4) {
        out[3] = t * (t * t);
        out[0] = (1.0f - t) * ((1.0f - t) * (1.0f - t));
        out[1] = (1.0f - t) * ((3.0f * t) * (1.0f - t));
        out[2] = (1.0f - t) * ((3.0f * t) * t);
        return;
    }
    if (n == 5) {
        float t7 = 1.0f - t;
        float t4 = 4.0f * t;
        out[0] = t7 * (t7 * (t7 * t7));
        out[1] = t7 * (t7 * (t4 * t7));
        out[2] = t7 * (t7 * ((6.0f * t) * t));
        out[3] = t7 * (t * ((t4) * t));
        out[4] = t * (t * (t * t));
        return;
    }
    float fm = 1.0f;
    unsigned long m = n - 1;
    for (unsigned long i = 0; i < m; i++) {
        fm *= (float)(m - i);
    }
    for (unsigned long k = 0; k < n; k++) {
        float f2 = 1.0f;
        unsigned long a = n - k - 1;
        for (unsigned long i = 0; i < a; i++) {
            f2 *= (float)(a - i);
        }
        float f1 = 1.0f;
        for (unsigned long i = 0; i < k; i++) {
            f1 *= (float)(k - i);
        }
        float binom = fm / (f2 * f1);
        float pw1 = (float)fn_802B845C(1.0f - t, (float)(n - k) - 1.0f);
        float pw2 = (float)fn_802B845C(t, (float)k);
        out[k] = binom * (pw2 * pw1);
    }
}

// NONMATCHING: 62.5% target uses paired-single ps_madds0 for x/y, not reproduced in plain C
void GOM_ffd::EvalVolume(float s, float t, float u, MTH_tt_Vector3* out) {
    if (s < 0.0f || t < 0.0f || u < 0.0f) return;
    if (s > 1.0f || t > 1.0f || u > 1.0f) return;
    float bz[64];
    float by[64];
    float bx[64];
    GetCurve(nx, s, bx);
    GetCurve(ny, t, by);
    GetCurve(nz, u, bz);
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    MTH_tt_Vector3* p = buf;
    for (unsigned long i = 0; i < nx; i++) {
        for (unsigned long j = 0; j < ny; j++) {
            for (unsigned long k = 0; k < nz; k++) {
                float w = bz[k] * (bx[i] * by[j]);
                out->x += p->x * w;
                out->y += p->y * w;
                out->z += p->z * w;
                p++;
            }
        }
    }
}

// NONMATCHING: 61.6% target uses paired-single copies for the local offset vector, not reproduced in plain C
void GOM_ffd::Apply() {
    ((GOM*)this)->UseCBVertex();
    GOM_Root_* root = lbl_8054E178;
    MTH_tt_Vector3* p = root->ptrA;
    MTH_tt_Vector3* end = p + root->nA;
    for (; p < end; p++) {
        float dx = p->x - min.x;
        float dy = p->y - min.y;
        float dz = p->z - min.z;
        float s = dx / (max.x - min.x);
        float t = dy / (max.y - min.y);
        float u = dz / (max.z - min.z);
        EvalVolume(s, t, u, p);
    }
}

extern "C" void fn_8025C370(void* self, void* vi) {
}

// NONMATCHING: 92.1% instruction order differs, logic matches
void GOM_ffd::Destroy() {
    if (buf != 0) {
        fn_800403C4(lbl_804A807C, buf);
        buf = 0;
    }
    if (this != 0) {
        typedef void (*DelFn)(void*, long);
        ((DelFn)(*(void***)this)[2])(this, 1);
    }
}

// Deleting destructor: flags > 0 frees the object back to the K3D heap.
extern "C" GOM_ffd* __dt__7GOM_ffdFv(GOM_ffd* self, short flags) {
    if (self != 0) {
        __dt__3GOMFv(self, 0);
        if (flags > 0) {
            fn_800403C4(lbl_804A807C, self);
        }
    }
    return self;
}

// NONMATCHING: 89.3% instruction order differs, logic matches
GOM_ffd* GOM_ffd::po_CreateFromBuffer(unsigned long** cur) const {
    GOM_ffd* o = (GOM_ffd*)fn_8001CBD8(lbl_804A807C, 0x30);
    if (o != 0) {
        o = __ct__7GOM_ffdFv(o);
    }
    unsigned long flag = fn_8002CCDC(cur, 2, 0, 0);
    o->f4 = fn_8002CCDC(cur, 2, 0, 0);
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
    unsigned long count = (unsigned long)(o->nx * o->ny * o->nz);
    for (unsigned long i = 0; i < count; i++) {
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
class GOM_fur {
public:
    void** vt;                                   // 0x00
    unsigned long f4;                            // 0x04
    char pad8[4];
    K3D_geometric* geom;                         // 0x0C
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    unsigned long f28;

    GOM_fur* po_GetNewInstance(K3D_geometric* g) const;
    GOM_fur* po_Duplicate() const;
};

// NONMATCHING: 99.5% instruction order differs, logic matches
extern "C" GOM_fur* __ct__7GOM_furFv(GOM_fur* self) {
    __ct__3GOMFv(self);
    self->vt = __vt__7GOM_fur;
    self->f28 = 10;
    self->f18 = 3.5f;
    self->f1c = 0.0f;
    self->f20 = 0.0f;
    self->f10 = 0.0f;
    self->f14 = 0.0f;
    return self;
}

GOM_fur* GOM_fur::po_GetNewInstance(K3D_geometric* g) const {
    GOM_fur* n = (GOM_fur*)fn_80076B78(0x2C);
    if (n != 0) {
        n = __ct__7GOM_furFv(n);
    }
    n->geom = g;
    return n;
}

// NONMATCHING: 96.6% instruction order differs, logic matches
GOM_fur* GOM_fur::po_Duplicate() const {
    typedef void* (*NewFn)(const GOM_fur*, K3D_geometric*);
    GOM_fur* n = (GOM_fur*)((NewFn)vt[4])(this, geom);
    n->geom = geom;
    n->f4 = f4;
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

// NONMATCHING: 94.4% instruction order differs, logic matches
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
            if (prev != 0) {
                prev->next = found->next;
            } else {
                head = found->next;
            }
            fn_800403C4(lbl_804A807C, found->pA);
            fn_800403C4(lbl_804A807C, found->pNrm);
            fn_800403C4(lbl_804A807C, found->pB);
            fn_800403C4(lbl_804A807C, found);
        }
    }
}
