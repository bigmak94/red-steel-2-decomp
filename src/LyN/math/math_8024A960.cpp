// K3D_geometric / K3D_vg_generator functions 0x8024A960-0x8024E178 (packet D0278): vg generator
// dtor and copy, OK3 node/buffer loaders, proximity (navigation) grid build and destroy, octree
// ray casts, bounding box and collision tests.
#include "LyN/lyn.h"

struct K3D_geometric;
struct MTH_tt_TrMatrix;
struct INT_tt_RayCast;
struct K3D_geometric_tt_RayParams_;

extern char lbl_804A807C[0x480];                            // K3D heap
extern void* lbl_8054E178;                                  // K3D state root (pointer, small data)
extern "C" void fn_802A5A10(void* p);                       // operator delete (heap free)
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void fn_800403C4(void* heap, void* p);            // K3D heap free
extern "C" void fn_80040488(void* heap, void* p);            // K3D heap free (table)
extern "C" void* fn_80040290(void* heap, unsigned long size); // K3D heap alloc (table)
extern "C" void fn_80249A1C(void* self, unsigned long mode); // clear a vg generator buffer
extern "C" long fn_8002CCDC(unsigned char** p, unsigned long a, unsigned long b, unsigned long c);
extern "C" unsigned short fn_8002CC1C(unsigned char** p, unsigned long a, unsigned long b);
extern "C" void fn_8002CE84(void* dst, unsigned char** p, unsigned long a, unsigned long b);
extern "C" void Throttle__3K3DFv(void* k3d);                 // frame throttle of the K3D state

// Heap-owned buffer at +0x00 of the generator list (fn_8024A960 is its dtor: clear, store NULL, free).
extern "C" void* fn_8024A960(void* self, short del);

// vg generator: +0x00..+0x18 header words, +0x1C 0x90-byte array, +0xAC owned buffer pointer.
struct K3D_vg_generator_ {
    unsigned long w0, w4, w8;                               // +0x00..+0x08
    unsigned char b0C, b0D, b0E, b0F;                       // +0x0C..+0x0F
    float f10;                                              // +0x10
    unsigned long w14, w18;                                 // +0x14, +0x18
    unsigned char arr[0x90];                                // +0x1C (copied as one block)
    void* buf;                                              // +0xAC
};

// ---- 0x8024A960: fn_8024A960(self, del): clear and (if del > 0) free a heap-owned object.
extern "C" void* fn_8024A960(void* self, short del) {
    if (self != 0) {
        fn_80249A1C(self, 0);
        *(void**)self = 0;
        if (del > 0) {
            fn_800403C4(lbl_804A807C, self);
        }
    }
    return self;
}

// ---- 0x8024A9C4: K3D_vg_generator::~K3D_vg_generator(del)
extern "C" void* __dt__16K3D_vg_generatorFv(void* self, short del) {
    if (self != 0) {
        fn_8024A960((char*)self + 0xAC, -1);
        if (del > 0) {
            fn_802A5A10(self);
        }
    }
    return self;
}

// ---- 0x8024AA1C: clear the owned buffer at +0xAC
extern "C" void fn_8024AA1C(void* self) {
    fn_80249A1C((char*)self + 0xAC, 0);
    ((K3D_vg_generator_*)self)->buf = 0;
}

// ---- 0x8024AA58: K3D_vg_generator::Copy(const K3D_vg_generator& src)
extern "C" void fn_8024AA58(void* dst, void* src) {
    K3D_vg_generator_* d = (K3D_vg_generator_*)dst;
    K3D_vg_generator_* s = (K3D_vg_generator_*)src;
    d->w0 = s->w0;
    d->w4 = s->w4;
    d->w8 = s->w8;
    d->b0C = s->b0C;
    d->b0D = s->b0D;
    d->b0E = s->b0E;
    d->b0F = s->b0F;
    d->f10 = s->f10;
    d->w14 = s->w14;
    d->w18 = s->w18;
    memcpy(d->arr, s->arr, 0x90);
}

// ---- 0x8024AAB8: OK3LoadNodes(unsigned char** p)
// NONMATCHING: 97% the asm ends with a dead cmpwi on the last call result (4 bytes short), not reproduced
void OK3LoadNodes(unsigned char** p) {
    fn_8002CCDC(p, 2, 0, 0);
    unsigned long r = fn_8002CCDC(p, 2, 0, 0);
    if (r == 1) {
        OK3LoadNodes(p);
        r = fn_8002CCDC(p, 2, 0, 0);
    }
    if (r == 2) {
        OK3LoadNodes(p);
        fn_8002CCDC(p, 2, 0, 0);
    }
}

// K3D_geometric: only the members of this packet.
struct K3D_geometric {
    void OK3LoadFromBuffer(unsigned char** p, unsigned long mode);
    void ProximityNavNodeDestroy();
    void ProximityDestroy();
    void ProximityAllocate();
    void ProximityComputeFast();
    unsigned long u32_GetNumberOfTriangles();
    void InitRLI(unsigned long flag);
    long bComputeBV(MTH_tt_TrMatrix* m, MTH_tt_Vector3* oMinL, MTH_tt_Vector3* oMaxL, MTH_tt_Vector3* oMinW, MTH_tt_Vector3* oMaxW, unsigned long flags);
    long b_CollisionAgainstSphere(MTH_tt_Vector3* c, float r, unsigned long flags);
};

// Proximity (navigation) grid: +0x24 record count, +0x5C cell count, +0x60 cell array (0x18 bytes),
// +0x6C entry array (0x08 bytes: u32 node count, node array pointer).
struct ProxCell_ {
    unsigned long count;                                    // +0x00 triangle count
    unsigned long p4;
    unsigned char* tris;                                    // +0x08 triangle list (0x0C bytes each)
    char p0C[0x10];
};
struct ProxNode_ {                                          // 0x1C bytes
    unsigned long nb[3];                                    // +0x00 neighbour triangle index per edge
    unsigned short ed[3];                                   // +0x0C neighbour cell index per edge
    unsigned short pad;
    unsigned long z14;                                      // +0x14
    void* ptr18;                                            // +0x18 heap-owned leaf record (freed on destroy)
};
struct ProxEnt_ { unsigned long count; ProxNode_* nodes; };
struct ProxTable_ {                                         // 0x14 bytes, one per vertex plus spare records
    unsigned long w0;                                       // +0x00 slot for the next record
    unsigned long next;                                     // +0x04 index of the next record in the chain
    unsigned long cell;                                     // +0x08 cell index (0xFFFFFFFF = unused)
    unsigned long tri;                                      // +0x0C triangle index in the cell
    unsigned short* p;                                      // +0x10 the triangle's three vertex indices
};
struct K3D_prox_ {
    char p0[0x24];
    unsigned long u24;                                      // +0x24 record count (vertices)
    char p28[0x5C - 0x28];
    unsigned long cellCount;                                // +0x5C
    ProxCell_* cells;                                       // +0x60
    char p64[0x6C - 0x64];
    ProxEnt_* ents;                                         // +0x6C
};
extern "C" void* memset(void* p, long c, unsigned long n);
extern "C" void memset_generic(void* p, long c, unsigned long n);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);

// ---- 0x8024AB50: K3D_geometric::OK3LoadFromBuffer(unsigned char** p, unsigned long mode)
// (this and mode are not read by the asm: the buffer is the first argument register)
void K3D_geometric::OK3LoadFromBuffer(unsigned char** p, unsigned long mode) {
    char sp8[0x18];
    long nGroups = fn_8002CCDC(p, 2, 0, 0);
    if (nGroups != 0) {
        for (long i = 0; i < nGroups; i++) {
            long nSub = fn_8002CCDC(p, 2, 0, 0);
            fn_8002CE84(sp8, p, 2, 0);
            fn_8002CE84(sp8, p, 2, 0);
            for (long j = 0; j < nSub; j++) {
                fn_8002CC1C(p, 2, 0);
                unsigned short n = fn_8002CC1C(p, 2, 0);
                for (long k = 0; k < (long)n; k++) {
                    fn_8002CC1C(p, 2, 0);
                }
            }
        }
        OK3LoadNodes(p);
    }
}

// ---- 0x8024AC50: K3D_geometric::ProximityNavNodeDestroy()
void K3D_geometric::ProximityNavNodeDestroy() {
    K3D_prox_* g = (K3D_prox_*)this;
    if (g->ents != 0) {
        for (unsigned long i = 0; i < g->cellCount; i++) {
            for (unsigned long j = 0; j < g->ents[i].count; j++) {
                ProxNode_* n = &g->ents[i].nodes[j];
                if (n->ptr18 != 0) {
                    fn_800403C4(lbl_804A807C, n->ptr18);
                    g->ents[i].nodes[j].ptr18 = 0;
                }
            }
        }
    }
}

// ---- 0x8024AD04: K3D_geometric::ProximityDestroy()
void K3D_geometric::ProximityDestroy() {
    K3D_prox_* g = (K3D_prox_*)this;
    if (g->ents != 0) {
        ProximityNavNodeDestroy();
        for (unsigned long i = 0; i < g->cellCount; i++) {
            fn_800403C4(lbl_804A807C, g->ents[i].nodes);
        }
        fn_800403C4(lbl_804A807C, g->ents);
        g->ents = 0;
    }
}

// ---- 0x8024AD8C: K3D_geometric::ProximityAllocate()
// NONMATCHING: 98% register allocation of the size and loop counters differs (logic matches)
void K3D_geometric::ProximityAllocate() {
    K3D_prox_* g = (K3D_prox_*)this;
    if (g->ents == 0 && g->cellCount != 0) {
        unsigned long size = g->cellCount * 8;
        g->ents = (ProxEnt_*)fn_8001CBD8(lbl_804A807C, size);
        memset(g->ents, 0, size);
        for (unsigned long i = 0; i < g->cellCount; i++) {
            unsigned long c = g->cells[i].count;
            if (c != 0) {
                g->ents[i].count = c;
                unsigned long n = g->ents[i].count * 0x1C;
                g->ents[i].nodes = (ProxNode_*)fn_8001CBD8(lbl_804A807C, n);
                // the asm passes the entry address as a 4th (unused) argument register
                ((void (*)(void*, long, unsigned long, void*))memset_generic)(g->ents[i].nodes, -1, n, &g->ents[i]);
            }
        }
    }
}

// ---- 0x8024AE6C: K3D_geometric::ProximityComputeFast()
// NONMATCHING: 80% logic transcribed from the asm; register allocation and loop scheduling of the table fill and neighbour passes differ (724 vs 752 bytes)
// Builds the per-cell neighbour links: a table of vertex chains (one record per vertex and per
// triangle corner), then each triangle edge looks up the triangles of the other cells that share it.
void K3D_geometric::ProximityComputeFast() {
    K3D_prox_* g = (K3D_prox_*)this;
    unsigned long counter = 0;
    Throttle__3K3DFv(lbl_8054E178);
    ProximityDestroy();
    if (g->cellCount != 0) {
        ProximityAllocate();
        unsigned long size = (g->u24 + u32_GetNumberOfTriangles() * 3) * 0x14;
        ProxTable_* T = (ProxTable_*)fn_80040290(lbl_804A807C, size);
        memset_generic(T, -1, size);
        unsigned long v;
        for (v = 0; v < g->u24; v++) {
            T[v].w0 = v;
            counter++;
            if (counter == 0x1000) {
                counter = 0;
                Throttle__3K3DFv(lbl_8054E178);
            }
        }
        unsigned long next = g->u24;
        for (unsigned long c = 0; c < g->cellCount; c++) {
            ProxCell_* cell = &g->cells[c];
            unsigned char* end = cell->tris + cell->count * 0xC;
            unsigned long j = 0;
            for (unsigned char* p = cell->tris; p < end; p += 0xC, j++) {
                for (long k = 0; k < 3; k++) {
                    unsigned short idx = ((unsigned short*)p)[k];
                    unsigned long oldNext = next;
                    ProxTable_* rec = &T[T[idx].w0];
                    rec->next = oldNext;
                    rec->cell = c;
                    rec->tri = j;
                    rec->p = (unsigned short*)p;
                    T[idx].w0 = oldNext;
                    next++;
                }
                counter++;
                if (counter == 0x1000) {
                    counter = 0;
                    Throttle__3K3DFv(lbl_8054E178);
                }
            }
        }
        for (unsigned long c2 = 0; c2 < g->cellCount; c2++) {
            ProxCell_* cell = &g->cells[c2];
            ProxEnt_* ent = &g->ents[c2];
            for (unsigned long j = 0; j < cell->count; j++) {
                ProxNode_* node = &ent->nodes[j];
                node->z14 = 0;
                node->ptr18 = 0;
                unsigned short* p = (unsigned short*)(cell->tris + j * 0xC);
                for (unsigned long e = 0; e < 3; e++) {
                    unsigned short a = p[e];
                    unsigned short b = p[(e + 1) % 3];
                    unsigned long r = a;
                    while (T[r].cell != 0xFFFFFFFF) {
                        ProxTable_* rec = &T[r];
                        if (!(c2 == rec->cell && j == rec->tri)) {
                            for (long k = 0; k < 3; k++) {
                                if (b == rec->p[k]) {
                                    node->nb[e] = rec->tri;
                                    node->ed[e] = (unsigned short)rec->cell;
                                    break;
                                }
                            }
                        }
                        r = rec->next;
                        counter++;
                        if (counter == 0x1000) {
                            counter = 0;
                            Throttle__3K3DFv(lbl_8054E178);
                        }
                    }
                }
            }
        }
        fn_80040488(lbl_804A807C, T);
    }
}

// ---- 0x8024B15C: fn_8024B15C(self, cell, node, a3..a7, f): store one leaf record (0x18 bytes)
// at ents[cell].nodes[node].ptr18, allocating it on first use.
extern "C" void fn_8024B15C(void* self, long cell, long node, unsigned long a3, unsigned long a4,
                            unsigned long a5, unsigned long a6, unsigned long a7, float f) {
    K3D_prox_* g = (K3D_prox_*)self;
    if (g->ents == 0) {
        ((K3D_geometric*)self)->ProximityComputeFast();
        if (g->ents == 0) {
            return;
        }
    }
    if (g->ents[cell].nodes[node].ptr18 == 0) {
        g->ents[cell].nodes[node].ptr18 = fn_8001CBD8(lbl_804A807C, 0x18);
    }
    // re-read the record after the allocation (the asm reloads ents[cell].nodes[node].ptr18 per store)
    ((unsigned long*)g->ents[cell].nodes[node].ptr18)[0] = a3;
    ((unsigned long*)g->ents[cell].nodes[node].ptr18)[1] = a4;
    ((unsigned long*)g->ents[cell].nodes[node].ptr18)[2] = a5;
    ((unsigned long*)g->ents[cell].nodes[node].ptr18)[3] = a6;
    ((unsigned long*)g->ents[cell].nodes[node].ptr18)[4] = a7;
    *(float*)((char*)g->ents[cell].nodes[node].ptr18 + 0x14) = f;
}

// ---- 0x8024B29C: fn_8024B29C(self, cell, node): free the leaf record of ents[cell].nodes[node]
extern "C" void fn_8024B29C(void* self, long cell, long node) {
    K3D_prox_* g = (K3D_prox_*)self;
    if (g->ents != 0) {
        ProxNode_* n = &g->ents[cell].nodes[node];
        if (n->ptr18 != 0) {
            fn_800403C4(lbl_804A807C, n->ptr18);
            g->ents[cell].nodes[node].ptr18 = 0;
        }
    }
}

// ---- 0x8024B314: fn_8024B314(self, cell, node): the leaf's word at +0x08, or 0
extern "C" long fn_8024B314(void* self, long cell, long node) {
    K3D_prox_* g = (K3D_prox_*)self;
    if (g->ents == 0) {
        return 0;
    }
    void* leaf = g->ents[cell].nodes[node].ptr18;
    if (leaf != 0) {
        return ((long*)leaf)[2];
    }
    return 0;
}

// ---- 0x8024B358: fn_8024B358(self, cell, node): the leaf's word at +0x00, or 0
extern "C" long fn_8024B358(void* self, long cell, long node) {
    K3D_prox_* g = (K3D_prox_*)self;
    if (g->ents == 0) {
        return 0;
    }
    void* leaf = g->ents[cell].nodes[node].ptr18;
    if (leaf != 0) {
        return ((long*)leaf)[0];
    }
    return 0;
}

// ---- 0x8024B39C: fn_8024B39C(self, cell, node): the leaf's word at +0x04, or 0
extern "C" long fn_8024B39C(void* self, long cell, long node) {
    K3D_prox_* g = (K3D_prox_*)self;
    if (g->ents == 0) {
        return 0;
    }
    void* leaf = g->ents[cell].nodes[node].ptr18;
    if (leaf != 0) {
        return ((long*)leaf)[1];
    }
    return 0;
}

// ---- 0x8024C0EC: empty (the asm is a bare blr)
extern "C" void fn_8024C0EC(void) {
}

// NONMATCHING: 89% logic verified; register allocation and the copy/loop scheduling differ (604 vs 564 bytes)
// ---- 0x8024C71C: K3D_geometric::bComputeBV(m, minL, maxL, minW, maxW, flags)
// Bounds of the vertex array (+0x28, +0x24 entries): local-space min/max of the negated vertices
// (flags 0x10000000/0x20000000/0x40000000 negate x/y/z) and world-space min/max of the transformed
// vertices; each output is widened by +-0.001.
struct K3D_bv_ {
    char p0[0x24];
    unsigned long n24;                                      // +0x24 vertex count
    MTH_tt_Vector3* v28;                                    // +0x28 vertex array
};
void MTH_TrMatrixVec3Transform(MTH_tt_Vector3* d, const MTH_tt_TrMatrix* m, const MTH_tt_Vector3* v);
void MTH_Vec3Min(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3Max(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3Add(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, float f);
void MTH_Vec3Add(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

long K3D_geometric::bComputeBV(MTH_tt_TrMatrix* m, MTH_tt_Vector3* oMinL, MTH_tt_Vector3* oMaxL,
                               MTH_tt_Vector3* oMinW, MTH_tt_Vector3* oMaxW, unsigned long flags) {
    K3D_bv_* g = (K3D_bv_*)this;
    if (g->n24 != 0 && g->v28 != 0) {
    MTH_tt_Vector3 p;
    MTH_M_VecCopy(&p, g->v28);
    if (flags & 0x10000000) {
        p.x = -p.x;
    }
    if (flags & 0x20000000) {
        p.y = -p.y;
    }
    if (flags & 0x40000000) {
        p.z = -p.z;
    }
    MTH_tt_Vector3 w;
    MTH_TrMatrixVec3Transform(&w, m, &p);
    MTH_Vec3Add(&w, &w, (MTH_tt_Vector3*)((char*)m + 0x80));
    MTH_tt_Vector3 mnL;
    MTH_tt_Vector3 mxL;
    MTH_tt_Vector3 mnW;
    MTH_tt_Vector3 mxW;
    MTH_M_VecCopy(&mnL, &p);
    MTH_M_VecCopy(&mxL, &p);
    MTH_M_VecCopy(&mnW, &w);
    MTH_M_VecCopy(&mxW, &w);
    MTH_tt_Vector3* it = g->v28 + 1;
    MTH_tt_Vector3* end = g->v28 + g->n24;
    for (; it < end; it++) {
        MTH_tt_Vector3 q;
        MTH_M_VecCopy(&q, it);
        if (flags & 0x10000000) {
            q.x = -q.x;
        }
        if (flags & 0x20000000) {
            q.y = -q.y;
        }
        if (flags & 0x40000000) {
            q.z = -q.z;
        }
        MTH_Vec3Min(&mnL, &mnL, &q);
        MTH_Vec3Max(&mxL, &mxL, &q);
        MTH_tt_Vector3 wv;
        MTH_TrMatrixVec3Transform(&wv, m, &q);
        MTH_Vec3Add(&wv, &wv, (MTH_tt_Vector3*)((char*)m + 0x80));
        MTH_Vec3Min(&mnW, &mnW, &wv);
        MTH_Vec3Max(&mxW, &mxW, &wv);
    }
    MTH_Vec3Add(oMinL, &mnL, -0.001f);
    MTH_Vec3Add(oMaxL, &mxL, 0.001f);
    MTH_Vec3Add(oMinW, &mnW, -0.001f);
    MTH_Vec3Add(oMaxW, &mxW, 0.001f);
    return 1;
    }
    return 0;
}

// NONMATCHING: 93% logic verified; edge-normal normalisation order and register allocation differ (1300 vs 1288 bytes)
// ---- 0x8024C950: K3D_geometric::b_CollisionAgainstSphere(center, radius, flags)
// Sphere against the triangles of every cell (ProxCell_ records at +0x60, count +0x5C): an AABB reject per
// axis, the triangle plane distance, then the in-plane edge distances and vertex-region tests. Returns 1 on
// the first hit. The flag bits 0x10000000/0x20000000/0x40000000 negate the centre's x/y/z.
struct K3D_geo_ {
    char p0[0x24];
    unsigned long n24;                                      // +0x24 vertex count
    MTH_tt_Vector3* v28;                                    // +0x28 vertex array
    char p2C[0x5C - 0x2C];
    unsigned long cellCount;                                // +0x5C
    ProxCell_* cells;                                       // +0x60
};
extern "C" void fn_80010CE0(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);  // d = a - b
extern "C" void fn_80015FD4(MTH_tt_Vector3* d, const MTH_tt_Vector3* v, float f);                  // d = v * f
extern "C" float fn_8001B77C(const MTH_tt_Vector3* v);                                              // |v|^2
void MTH_Vec3NormalizeEqual(MTH_tt_Vector3* v);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

long K3D_geometric::b_CollisionAgainstSphere(MTH_tt_Vector3* center, float r, unsigned long flags) {
    K3D_geo_* g = (K3D_geo_*)this;
    MTH_tt_Vector3 c;
    MTH_M_VecCopy(&c, center);
    if (flags & 0x10000000) {
        c.x = -c.x;
    }
    if (flags & 0x20000000) {
        c.y = -c.y;
    }
    if (flags & 0x40000000) {
        c.z = -c.z;
    }
    ProxCell_* cell = g->cells;
    ProxCell_* cellEnd = g->cells + g->cellCount;
    for (; cell < cellEnd; cell++) {
        unsigned char* tri = cell->tris;
        unsigned char* triEnd = cell->tris + cell->count * 0xC;
        for (; tri < triEnd; tri += 0xC) {
            unsigned short* ix = (unsigned short*)tri;
            MTH_tt_Vector3* v0 = g->v28 + ix[0];
            MTH_tt_Vector3* v1 = g->v28 + ix[1];
            MTH_tt_Vector3* v2 = g->v28 + ix[2];
            // axis-aligned rejects: z, then x, then y (all three vertices on one side)
            if (c.z > v0->z + r && c.z > v1->z + r && c.z > v2->z + r) continue;
            if (c.z < v0->z - r && c.z < v1->z - r && c.z < v2->z - r) continue;
            if (c.x > v0->x + r && c.x > v1->x + r && c.x > v2->x + r) continue;
            if (c.x < v0->x - r && c.x < v1->x - r && c.x < v2->x - r) continue;
            if (c.y > v0->y + r && c.y > v1->y + r && c.y > v2->y + r) continue;
            if (c.y < v0->y - r && c.y < v1->y - r && c.y < v2->y - r) continue;
            // triangle edges and plane normal
            MTH_tt_Vector3 e1;
            MTH_tt_Vector3 e2;
            MTH_tt_Vector3 e3;
            fn_80010CE0(&e1, v1, v0);
            fn_80010CE0(&e2, v2, v0);
            fn_80010CE0(&e3, v2, v1);
            MTH_Vec3NormalizeEqual(&e1);
            MTH_Vec3NormalizeEqual(&e2);
            MTH_tt_Vector3 n;
            MTH_Vec3CrossProduct(&n, &e1, &e2);
            MTH_tt_Vector3 d0;
            fn_80010CE0(&d0, &c, v0);
            float dd = MTH_f32_Vec3DotProduct(&d0, &n);
            if (dd < -r) continue;
            if (dd > r) continue;
            // centre projected on the plane
            MTH_tt_Vector3 P;
            fn_80015FD4(&P, &n, dd);
            fn_80010CE0(&P, &d0, &P);
            MTH_Vec3Add(&P, &P, v0);
            float rr = r * r - dd * dd;
            MTH_tt_Vector3 q;
            fn_80010CE0(&q, &P, v0);
            MTH_tt_Vector3 dp1;
            fn_80010CE0(&dp1, &P, v1);
            MTH_tt_Vector3 dp2;
            fn_80010CE0(&dp2, &P, v2);
            MTH_Vec3NormalizeEqual(&e3);
            // edge 1
            MTH_tt_Vector3 cr1;
            MTH_Vec3CrossProduct(&cr1, &e1, &q);
            MTH_tt_Vector3 nn;
            MTH_Vec3CrossProduct(&nn, &e2, &e1);
            float dot1 = MTH_f32_Vec3DotProduct(&cr1, &nn);
            float m1;
            if (dot1 >= 0.0f) {
                m1 = fn_8001B77C(&cr1);
            } else {
                m1 = 0.0f;
            }
            if (m1 > rr) continue;
            // edge 2
            MTH_tt_Vector3 cr2;
            MTH_Vec3CrossProduct(&cr2, &e2, &q);
            float dot2 = MTH_f32_Vec3DotProduct(&cr2, &nn);
            float m2;
            if (dot2 <= 0.0f) {
                m2 = fn_8001B77C(&cr2);
            } else {
                m2 = 0.0f;
            }
            if (m2 > rr) continue;
            // edge 3
            MTH_tt_Vector3 cr3;
            MTH_Vec3CrossProduct(&cr3, &e3, &dp1);
            MTH_tt_Vector3 nn2;
            MTH_Vec3CrossProduct(&nn2, &e3, &e1);
            float dot3 = MTH_f32_Vec3DotProduct(&cr3, &nn2);
            float m3;
            if (dot3 <= 0.0f) {
                m3 = fn_8001B77C(&cr3);
            } else {
                m3 = 0.0f;
            }
            if (m3 > rr) continue;
            // vertex regions
            float a0 = MTH_f32_Vec3DotProduct(&q, &e1);
            float b0 = MTH_f32_Vec3DotProduct(&q, &e2);
            if (a0 < 0.0f && b0 < 0.0f) {
                if (a0 * a0 + b0 * b0 > rr) continue;
            }
            float a1 = MTH_f32_Vec3DotProduct(&dp1, &e1);
            float b1 = MTH_f32_Vec3DotProduct(&dp1, &e3);
            if (a1 > 0.0f && b1 < 0.0f) {
                if (a1 * a1 + b1 * b1 > rr) continue;
            }
            float a2 = MTH_f32_Vec3DotProduct(&dp2, &e2);
            float b2 = MTH_f32_Vec3DotProduct(&dp2, &e3);
            if (a2 > 0.0f && b2 > 0.0f) {
                if (a2 * a2 + b2 * b2 > rr) continue;
            }
            return 1;
        }
    }
    return 0;
}
// NONMATCHING: 92% logic verified; the state-root reloads and the copy loop schedule differ (644 vs 620 bytes)
// ---- 0x8024DF0C: K3D_geometric::InitRLI(unsigned long flag)
// Per-frame light/colour blend setup: blends the record's colour arrays into the K3D table at +0x89C
// (or copies the base colours when no blend is needed) and publishes the result at +0x460 / +0x45C.
// The (u16 index, stride 4) table at +0x44C selects the entries of +0x460 for the output.
struct RLI_ {
    char p0[0x104];
    long i104;                                              // +0x104 first source entry (-1 = none)
    long i108;                                              // +0x108 second source entry (-1 = none)
    float f10C;                                             // +0x10C weight 1
    float f110;                                             // +0x110 weight 2
    char p114[4];
    float f118;                                             // +0x118 blend alpha
};
struct RLIEnt_ {
    char p0[0xC];
    void* data;                                             // +0x0C colour array
    char p10[4];
};
extern void* lbl_8054DBD8;
extern unsigned long ABGR_gau32_LinearTable[0x100];
void ABGR_ArrayMulKeepAlpha(unsigned long* d, unsigned long* s, unsigned long n, float f);
void ABGR_ArrayAddMulNoAlpha(unsigned long* d, unsigned long* s, unsigned long n, float f);
void ABGR_ArrayBlendAlpha(unsigned long* d, unsigned long* s, unsigned long n, float f);

#define RLI_K(off) (*(unsigned long*)((char*)lbl_8054E178 + (off)))
#define RLI_KP(off) (*(void**)((char*)lbl_8054E178 + (off)))
#define RLI_TAB (*(RLIEnt_**)((char*)this + 0x48))

void K3D_geometric::InitRLI(unsigned long flag) {
    if (flag != 0) {
        if (RLI_K(0x41C) & 0x40000) {
            return;
        }
    }
    if (RLI_K(0x41C) & 0x20000) {
        return;
    }
    RLI_K(0x41C) |= 0x20000;
    if (flag == 0) {
        RLI_KP(0x45C) = RLI_KP(0x460);
        return;
    }
    RLI_K(0x41C) |= 0x40000;
    RLI_* r = 0;
    if (RLI_TAB != 0 && (RLI_K(0x418) & 0x40)) {
        r = (RLI_*)RLI_KP(0x430);
    }
    if (r == 0 || r->i104 == -1) {
        memset_generic(RLI_KP(0x89C), 0xff, *(unsigned long*)((char*)this + 0x3C) << 2);
        RLI_KP(0x460) = RLI_KP(0x89C);
        RLI_KP(0x45C) = RLI_KP(0x89C);
        return;
    }
    float f118 = r->f118;
    if (r->i108 == -1) {
        if (r->f10C >= 0.9999f) {
            RLI_KP(0x460) = RLI_TAB[r->i104].data;
        } else {
            RLI_KP(0x460) = RLI_KP(0x898);
            lbl_8054DBD8 = ABGR_gau32_LinearTable;
            ABGR_ArrayMulKeepAlpha((unsigned long*)RLI_KP(0x898), (unsigned long*)RLI_TAB[r->i104].data,
                                   *(unsigned long*)((char*)this + 0x24), r->f10C);
        }
    } else {
        void* d = RLI_KP(0x898);
        RLI_KP(0x460) = d;
        lbl_8054DBD8 = ABGR_gau32_LinearTable;
        ABGR_ArrayMulKeepAlpha((unsigned long*)d, (unsigned long*)RLI_TAB[r->i104].data,
                               *(unsigned long*)((char*)this + 0x24), r->f10C);
        ABGR_ArrayAddMulNoAlpha((unsigned long*)d, (unsigned long*)RLI_TAB[r->i108].data,
                                *(unsigned long*)((char*)this + 0x24), r->f110);
        ABGR_ArrayBlendAlpha((unsigned long*)d, (unsigned long*)RLI_TAB[r->i108].data,
                             *(unsigned long*)((char*)this + 0x24), f118);
    }
    unsigned char* src = (unsigned char*)RLI_KP(0x44C);
    unsigned char* end = src + (RLI_K(0x43C) << 2);
    unsigned long* dst = (unsigned long*)RLI_KP(0x89C);
    for (; src < end; src += 4) {
        *dst++ = ((unsigned long*)RLI_KP(0x460))[*(unsigned short*)src];
    }
    RLI_KP(0x460) = RLI_KP(0x89C);
    RLI_KP(0x45C) = RLI_KP(0x89C);
}

