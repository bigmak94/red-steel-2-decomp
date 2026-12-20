// GOM_spring (spring-mass modifier: particles, links, collision zones), GOM_vertices (vertex-buffer
// instances), GOM_vgizmo (gizmo buffer) and their small virtual stubs. main.dol 0x8025A6A0-0x8025B5E4 (packet D0226).
//
// GOM_spring (0x104 bytes): +0x04 flags (0x20000 normals copy, 0x80000 zone collision, 0x100000 Verlet mode),
//   +0x0C K3D_geometric*, +0x10 links (12 bytes each: a, b, rest), +0x14 link count, +0x18 instance list head,
//   +0x1C inverse mass per particle (float), +0x28/+0x34 vectors (copied into each instance), +0x40..+0x54 floats,
//   +0xE8 ulong (copied to instance +0xC8), +0xF0 substep count, +0xF4/+0xF8/+0xFC zone args, +0x100 frame stamp.
// GOM_tt_SpringInstance (0xD0 bytes): +0x00 owner visual instance, +0x04 particles (0x48 each), +0x08/+0x14 vectors,
//   +0x20..+0x34 floats, +0x38 TrMatrix, +0xC8 ulong, +0xCC next.
// GOM_tt_SpringParticle (0x48 bytes): +0x00 prev, +0x0C normal (Apply copy), +0x18 pos, +0x24 vel, +0x3C vec.
// GOM_vertices (0x14 bytes): +0x0C K3D_geometric*, +0x10 instance list (GOM_tt_verticesInstance_, 0x14 each).
#include "LyN/lyn.h"

struct K3D_VisualInstance;
struct K3D;
struct K3D_tt_GZone { char pad[0x64]; };
struct MTH_tt_TrMatrix {                                    // 0x90 bytes (same layout as math_802572BC.cpp)
    float m[4][4];
    float m2[4][4];
    MTH_tt_Vector3 pos;
    unsigned long flags;
};

extern void* lbl_8054E178;                                  // K3D state root (K3D_S_)
extern char lbl_804A807C[0x480];                            // K3D heap
extern float lbl_8054DBB8;                                  // dt used on the first Apply of a new frame (runtime value)
extern float lbl_8054F060;                                  // 0.0f
extern float lbl_8054F078;                                  // 1.0f
extern float lbl_8054F0DC;                                  // 0.5f
extern float lbl_8054F1F4;                                  // 1e-7f (inverse-mass threshold)
extern float lbl_8054F238;                                  // 1e-4f (minimum spring length)

extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_8001594C(MTH_tt_Vector3* v);            // zero a vector
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);   // out = a - b
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* v, float s);                   // out = v * s
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
void MTH_Vec3Add(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" unsigned long fn_8002CCDC(unsigned long** cur, unsigned long a, unsigned long b, unsigned long c);
extern "C" void fn_8002CE84(void* dst, unsigned long** cur, unsigned long a, unsigned long b);
extern "C" float fn_8002CE54(unsigned long** cur, unsigned long a, unsigned long b);
extern "C" void fn_8002DA90(void* dst, unsigned long** cur, unsigned long n, unsigned long a, unsigned long b);

// K3D heap free for every delete (the deleting destructors call this).
inline void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }

// K3D root object as used by these functions (only the offsets they read).
struct GOM_Root_ {
    char p0[0x42c];
    void* o42c;                                             // 0x42C object whose +0x14 sub-object is dispatched
    K3D_VisualInstance* cur;                                // 0x430 current visual instance
    unsigned long nA;                                       // 0x434 vertex count A
    unsigned long nB;                                       // 0x438 vertex count B
    char p1[4];
    MTH_tt_TrMatrix* mtx;                                   // 0x440
    MTH_tt_Vector3* ptrA;                                   // 0x444 deformed vertices
    MTH_tt_Vector3* ptrB;                                   // 0x448
    char p2[0xd28 - 0x44c];
    unsigned long frame;                                    // 0xD28 frame counter
    char p3[0x1aac0 - 0xd2c];
    unsigned long flagA;                                    // 0x1AAC0 (0 = frame time is new)
};

class K3D_geometric {
public:
    char pad0[0x24];
    unsigned long nVerts;                                   // 0x24
    MTH_tt_Vector3* verts;                                  // 0x28
    MTH_tt_Vector3* pt_GetVertexNormals();
    void ComputeVertexNormals(MTH_tt_Vector3* normals, MTH_tt_Vector3* verts);
};

class K3D {
public:
    unsigned long GZone_GetForMatrixTransform(K3D_tt_GZone* out, unsigned long a, unsigned long b, unsigned long c,
                                              MTH_tt_TrMatrix* m, MTH_tt_Vector3* v1, MTH_tt_Vector3* v2, unsigned long d);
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
};

// ---- GOM_spring ----
struct GOM_tt_SpringParticle {                              // 0x48 bytes
    MTH_tt_Vector3 prev;                                    // 0x00
    MTH_tt_Vector3 nrm;                                     // 0x0C (copy of the geometry normal)
    MTH_tt_Vector3 pos;                                     // 0x18
    MTH_tt_Vector3 vel;                                     // 0x24
    char p30[0xc];
    MTH_tt_Vector3 v3c;                                     // 0x3C
};
struct GOM_tt_SpringLink { unsigned long a; unsigned long b; float rest; };   // 0x0C each
struct GOM_tt_SpringInstance {                              // 0xD0 bytes
    K3D_VisualInstance* owner;                              // 0x00
    GOM_tt_SpringParticle* parts;                           // 0x04 (geometry nVerts entries)
    MTH_tt_Vector3 v08;                                     // 0x08 (IFVSetv 1)
    MTH_tt_Vector3 v14;                                     // 0x14 (IFVSetv 2)
    float f20[6];                                           // 0x20..0x34
    MTH_tt_TrMatrix tm;                                     // 0x38
    unsigned long f0c8;                                     // 0xC8
    GOM_tt_SpringInstance* next;                            // 0xCC
};

class GOM_spring : public GOM {
public:
    GOM_spring();
    virtual ~GOM_spring();                                  // defined elsewhere (not in this packet)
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

    GOM_spring* po_CreateFromBuffer(unsigned long** cur) const;
    GOM_tt_SpringInstance* pt_SearchInstance(K3D_VisualInstance* vi, GOM_tt_SpringInstance** out);
    void ReinitInstance(GOM_tt_SpringInstance* inst);
    void UseIt(K3D_VisualInstance* vi, unsigned long on);
    void IFVSetv(K3D_VisualInstance* vi, unsigned long which, MTH_tt_Vector3* v);
    void Apply();
    void CheckCollision(GOM_tt_SpringInstance* inst);
    void GZoneCollide(K3D_tt_GZone* z, GOM_tt_SpringInstance* inst);
    void ComputeForces(GOM_tt_SpringInstance* inst, float dt);
    void VerletIntegrate(GOM_tt_SpringInstance* inst, float dt);
    void EulerIntegrate(GOM_tt_SpringInstance* inst, float dt);
};

// ---- GOM_vertices ----
struct GOM_tt_verticesInstance_ {                           // 0x14 bytes
    K3D_VisualInstance* owner;                              // 0x00
    MTH_tt_Vector3* vtx;                                    // 0x04 (geometry vertices)
    unsigned long* pcount;                                  // 0x08 (&geometry nVerts)
    unsigned long f0c;                                      // 0x0C
    GOM_tt_verticesInstance_* next;                         // 0x10
};

class GOM_vertices : public GOM {
public:
    GOM_vertices();
    virtual ~GOM_vertices();
    char pad08[4];
    K3D_geometric* geo;                                     // 0x0C
    GOM_tt_verticesInstance_* list;                         // 0x10

    void* operator new(unsigned long n) { return fn_8001CBD8(lbl_804A807C, n); }

    GOM_vertices* po_GetNewInstance(K3D_geometric* g) const;
    GOM_vertices* po_Duplicate() const;
    GOM_vertices* po_CreateFromBuffer(unsigned long** cur) const;
    GOM_tt_verticesInstance_* pt_SearchInstance(K3D_VisualInstance* vi, GOM_tt_verticesInstance_** out);
    void UseIt(K3D_VisualInstance* vi, unsigned long on);
    void Apply();
    void Destroy();
};

// ---- GOM_vgizmo ----
class GOM_vgizmo : public GOM {
public:
    GOM_vgizmo();
    virtual ~GOM_vgizmo();
    char pad08[4];
    K3D_geometric* geo;                                     // 0x0C
    void* buf10;                                            // 0x10 (freed by Destroy)

    void* operator new(unsigned long n) { return fn_8001CBD8(lbl_804A807C, n); }

    GOM_vgizmo* po_GetNewInstance(K3D_geometric* g) const;
    void Destroy();
};

// ---- GOM_spring methods ----

// Vector copy through a compiler-allocated float register (the engine code copies through f0 here and
// still uses f0 for its own floats; MTH_M_VecCopy names f0 and would push those floats to f1).
#define GOM_M_VecCopyR(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _t; asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0 } }

// Object at K3D_S+0x42C -> +0x14: vptr at +0x04 (after one base word), slot 11 (0x34) fills a vector.
struct GOM_VObjBase_ { unsigned long w0; };
class GOM_VObj_ : public GOM_VObjBase_ {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual void GetVec(MTH_tt_Vector3* out);              // slot 11
};

void GOM_spring::CheckCollision(GOM_tt_SpringInstance* inst) {
    MTH_tt_Vector3 sp40;
    MTH_tt_Vector3 sp34;
    MTH_tt_Vector3 sp28;
    MTH_tt_Vector3 d;
    MTH_tt_Vector3 t;
    K3D_tt_GZone zones[32];
    if (this->f04 & 0x80000) {
        ((GOM_VObj_*)*(void**)((char*)((GOM_Root_*)lbl_8054E178)->o42c + 0x14))->GetVec(&sp28);
        unsigned long nz = ((K3D*)lbl_8054E178)->GZone_GetForMatrixTransform(zones, this->zoneA, this->zoneB, this->zoneC,
                                                               ((GOM_Root_*)lbl_8054E178)->mtx, &sp34, &sp40, 0);
        for (unsigned long i = 0; i < nz; i++) {
            GZoneCollide(&zones[i], inst);
        }
    }
    if (this->f04 & 0x100000) {
        unsigned long i;
        GOM_tt_SpringParticle* parts;
        GOM_tt_SpringLink* l;
        float half;
        float minlen;
        float thr;
        parts = inst->parts;
        i = 0;
        l = this->links;
        thr = lbl_8054F1F4;
        half = lbl_8054F0DC;
        minlen = lbl_8054F238;
        for (; i < this->nLinks; i++, l++) {
            float rest = l->rest;
            GOM_tt_SpringParticle* pa = &parts[l->a];
            GOM_tt_SpringParticle* pb = &parts[l->b];
            if (invmass[l->a] > thr || invmass[l->b] > thr) {
                fn_80010CE0(&d, &pb->pos, &pa->pos);
                float len = PSVECMag(&d);
                if (len > minlen) {
                    float wa;
                    float diff;
                    diff = len - rest;
                    wa = invmass[l->a];
                    float lambda = diff / (len * (wa + invmass[l->b]));
                    fn_80015FD4(&t, &d, half * (lambda * wa));
                    MTH_Vec3Add(&pa->pos, &pa->pos, &t);
                    fn_80015FD4(&t, &d, half * (lambda * invmass[l->b]));
                    fn_80010CE0(&pb->pos, &pb->pos, &t);
                }
            }
        }
    }
}

void GOM_spring::Apply() {
    unsigned long i;
    GOM_Root_* R = (GOM_Root_*)lbl_8054E178;
    float dt;
    if (R->flagA == 0 && R->frame != this->stamp) {
        this->stamp = R->frame;
        dt = lbl_8054DBB8;
    } else {
        dt = lbl_8054F060;
    }
    GOM_tt_SpringInstance* inst;
    if (((GOM_Root_*)lbl_8054E178)->cur != 0) {
        inst = this->pt_SearchInstance(((GOM_Root_*)lbl_8054E178)->cur, 0);
    } else {
        inst = 0;
    }
    if (inst != 0) {
        if (this->f04 & 0x100000) {
            ComputeForces(inst, dt);
            VerletIntegrate(inst, dt);
            for (i = 0; i < this->nSub; i++) {
                CheckCollision(inst);
            }
        } else {
            for (i = 0; i < this->nSub; i++) {
                ComputeForces(inst, dt / (float)this->nSub);
                EulerIntegrate(inst, dt / (float)this->nSub);
                CheckCollision(inst);
            }
        }
        MTH_tt_Vector3* normals = geo->pt_GetVertexNormals();
        geo->ComputeVertexNormals(normals, ((GOM_Root_*)lbl_8054E178)->ptrA);
        if (this->f04 & 0x20000) {
            unsigned long count = geo->nVerts;
            for (unsigned long j = 0; j < count; j++) {
                GOM_M_VecCopyR(&inst->parts[j].nrm, &normals[j]);
            }
        }
        if (&inst->tm != ((GOM_Root_*)lbl_8054E178)->mtx) {
            memcpy(&inst->tm, ((GOM_Root_*)lbl_8054E178)->mtx, 0x90);
        }
    }
}

GOM_spring* GOM_spring::po_CreateFromBuffer(unsigned long** cur) const {
    GOM_spring* p = new GOM_spring();
    unsigned long i, n, a;
    a = fn_8002CCDC(cur, 2, 0, 0);
    p->f04 = fn_8002CCDC(cur, 2, 0, 0);
    p->nSub = fn_8002CCDC(cur, 2, 0, 0);
    if (a > 2) {
        p->zoneA = fn_8002CCDC(cur, 2, 0, 0);
    }
    p->zoneB = fn_8002CCDC(cur, 2, 0, 0);
    p->zoneC = fn_8002CCDC(cur, 2, 0, 0);
    fn_8002CE84(&p->v28, cur, 2, 0);
    fn_8002CE84(&p->v34, cur, 2, 0);
    p->f44 = fn_8002CE54(cur, 2, 0);
    p->f48 = fn_8002CE54(cur, 2, 0);
    p->f40 = fn_8002CE54(cur, 2, 0);
    p->f4c = fn_8002CE54(cur, 2, 0);
    p->f50 = fn_8002CE54(cur, 2, 0);
    if (a != 0) {
        p->f54 = fn_8002CE54(cur, 2, 0);
    }
    if (a > 1) {
        fn_8002CCDC(cur, 2, 0, 0);
    }
    n = fn_8002CCDC(cur, 2, 0, 0);
    if (n != 0) {
        p->invmass = (float*)fn_8001CBD8(lbl_804A807C, n * 4);
        fn_8002DA90(p->invmass, cur, n, 2, 0);
    }
    p->nLinks = fn_8002CCDC(cur, 2, 0, 0);
    if (p->nLinks != 0) {
        p->links = (GOM_tt_SpringLink*)fn_8001CBD8(lbl_804A807C, p->nLinks * 12);
        for (i = 0; i < p->nLinks; i++) {
            p->links[i].a = fn_8002CCDC(cur, 2, 0, 0);
            p->links[i].b = fn_8002CCDC(cur, 2, 0, 0);
            p->links[i].rest = fn_8002CE54(cur, 2, 0);
        }
    }
    return p;
}

GOM_tt_SpringInstance* GOM_spring::pt_SearchInstance(K3D_VisualInstance* vi, GOM_tt_SpringInstance** out) {
    GOM_tt_SpringInstance* prev = 0;
    GOM_tt_SpringInstance* n = head;
    while (n != 0) {
        if (n->owner == vi) {
            if (out != 0) {
                *out = prev;
            }
            return n;
        }
        prev = n;
        n = n->next;
    }
    return 0;
}

// NONMATCHING: 99.3% the source/destination vertex pointers take r5/r4 where the target has r4/r5
void GOM_spring::ReinitInstance(GOM_tt_SpringInstance* inst) {
    for (unsigned long i = 0; i < geo->nVerts; i++) {
        float one = 1.0f;
        MTH_tt_Vector3* src = &geo->verts[i];
        GOM_M_VecCopyR(&inst->parts[i].pos, src);
        GOM_M_VecCopyR(&inst->parts[i].prev, src);
        fn_8001594C(&inst->parts[i].vel);
        fn_8001594C(&inst->parts[i].v3c);
        GOM_M_VecCopyR(&inst->v08, &v28);
        GOM_M_VecCopyR(&inst->v14, &v34);
        memset(&inst->tm, 0, 0x90);
        inst->tm.m2[3][3] = one;
        inst->tm.m2[2][2] = one;
        inst->tm.m2[1][1] = one;
        inst->tm.m2[0][0] = one;
        inst->tm.m[3][3] = one;
        inst->tm.m[2][2] = one;
        inst->tm.m[1][1] = one;
        inst->tm.m[0][0] = one;
        inst->f20[0] = f40;
        inst->f20[1] = f44;
        inst->f20[2] = f48;
        inst->f20[3] = f4c;
        inst->f20[4] = f50;
        inst->f20[5] = f54;
        inst->f0c8 = f0e8;
    }
}

void GOM_spring::UseIt(K3D_VisualInstance* vi, unsigned long on) {
    GOM_tt_SpringInstance* s;
    GOM_tt_SpringInstance* prev;
    if (on != 0) {
        if (pt_SearchInstance(vi, 0) == 0) {
            GOM_tt_SpringInstance* ns = (GOM_tt_SpringInstance*)fn_8001CBD8(lbl_804A807C, 0xd0);
            ns->owner = vi;
            ns->parts = (GOM_tt_SpringParticle*)fn_8001CBD8(lbl_804A807C, geo->nVerts * 0x48);
            ns->next = head;
            head = ns;
            ReinitInstance(ns);
        }
    } else {
        s = pt_SearchInstance(vi, &prev);
        if (s != 0) {
            fn_800403C4(lbl_804A807C, s->parts);
            GOM_tt_SpringInstance* nx = s->next;
            if (prev == 0) {
                head = nx;
            } else {
                prev->next = nx;
            }
            fn_800403C4(lbl_804A807C, s);
        }
    }
}

void GOM_spring::IFVSetv(K3D_VisualInstance* vi, unsigned long which, MTH_tt_Vector3* v) {
    GOM_tt_SpringInstance* s = pt_SearchInstance(vi, 0);
    if (s != 0) {
        switch (which) {
        case 1:
            MTH_M_VecCopy(&s->v08, v);
            break;
        case 2:
            MTH_M_VecCopy(&s->v14, v);
            break;
        }
    }
}

// ---- Unnamed stubs (virtual slot bodies) ----
extern "C" long fn_8025B094(void* self) { return 0x300000; }
extern "C" long fn_8025B09C(void* self) { return 5; }

// ---- GOM_vertices ----
GOM_vertices::GOM_vertices() { list = 0; }

void GOM_vertices::Destroy() {
    if (list != 0) {
        fn_800403C4(lbl_804A807C, list);
        list = 0;
    }
    delete this;
}

GOM_vertices::~GOM_vertices() {}

GOM_vertices* GOM_vertices::po_GetNewInstance(K3D_geometric* g) const {
    GOM_vertices* p = new GOM_vertices();
    p->geo = g;
    p->list = 0;
    return p;
}

GOM_vertices* GOM_vertices::po_Duplicate() const {
    GOM_vertices* d = (GOM_vertices*)this->po_GetNewInstance(geo);
    d->f04 = f04;
    d->geo = geo;
    d->list = 0;
    for (GOM_tt_verticesInstance_* node = list; node != 0; node = node->next) {
        GOM_tt_verticesInstance_* n = (GOM_tt_verticesInstance_*)fn_8001CBD8(lbl_804A807C, 0x14);
        memcpy(n, node, 0x14);
        n->vtx = d->geo->verts;
        n->pcount = &d->geo->nVerts;
        n->f0c = 0;
        n->next = d->list;
        d->list = n;
    }
    return d;
}

extern "C" void fn_8025B2B4(void* self, void* vi) {}

void GOM_vertices::Apply() {
    GOM_tt_verticesInstance_* inst;
    if (((GOM_Root_*)lbl_8054E178)->cur != 0) {
        inst = this->pt_SearchInstance(((GOM_Root_*)lbl_8054E178)->cur, 0);
    } else {
        inst = 0;
    }
    if (inst != 0 && inst->vtx != 0 && inst->f0c == 0) {
        ((GOM_Root_*)lbl_8054E178)->ptrA = inst->vtx;
        if (inst->pcount != 0) {
            unsigned long n = *inst->pcount;
            if (n < ((GOM_Root_*)lbl_8054E178)->nA) {
                ((GOM_Root_*)lbl_8054E178)->nA = n;
            }
        }
    }
}

GOM_vertices* GOM_vertices::po_CreateFromBuffer(unsigned long** cur) const {
    GOM_vertices* p = new GOM_vertices();
    p->list = 0;
    return p;
}

GOM_tt_verticesInstance_* GOM_vertices::pt_SearchInstance(K3D_VisualInstance* vi, GOM_tt_verticesInstance_** out) {
    GOM_tt_verticesInstance_* prev = 0;
    GOM_tt_verticesInstance_* n = list;
    while (n != 0) {
        if (n->owner == vi) {
            if (out != 0) {
                *out = prev;
            }
            return n;
        }
        prev = n;
        n = n->next;
    }
    return 0;
}

void GOM_vertices::UseIt(K3D_VisualInstance* vi, unsigned long on) {
    if (on != 0) {
        if (pt_SearchInstance(vi, 0) == 0) {
            GOM_tt_verticesInstance_* s = (GOM_tt_verticesInstance_*)fn_8001CBD8(lbl_804A807C, 0x14);
            s->owner = vi;
            s->vtx = geo->verts;
            s->pcount = &geo->nVerts;
            s->f0c = 0;
            s->next = list;
            list = s;
        }
    } else {
        GOM_tt_verticesInstance_* prev;
        GOM_tt_verticesInstance_* s = pt_SearchInstance(vi, &prev);
        if (s != 0) {
            GOM_tt_verticesInstance_* nx = s->next;
            if (prev == 0) {
                list = nx;
            } else {
                prev->next = nx;
            }
            fn_800403C4(lbl_804A807C, s);
        }
    }
}

extern "C" long fn_8025B484(void* self) { return 0x100000; }
extern "C" long fn_8025B48C(void* self) { return 8; }

// ---- GOM_vgizmo ----
GOM_vgizmo::GOM_vgizmo() { buf10 = 0; }

void GOM_vgizmo::Destroy() {
    if (buf10 != 0) {
        fn_800403C4(lbl_804A807C, buf10);
        buf10 = 0;
    }
    delete this;
}

GOM_vgizmo::~GOM_vgizmo() {}

GOM_vgizmo* GOM_vgizmo::po_GetNewInstance(K3D_geometric* g) const {
    GOM_vgizmo* p = new GOM_vgizmo();
    p->geo = g;
    return p;
}
