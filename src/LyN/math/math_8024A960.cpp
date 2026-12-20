// K3D_geometric / K3D_vg_generator functions 0x8024A960-0x8024E178 (packet D0278): vg generator
// dtor and copy, OK3 node/buffer loaders, proximity (navigation) grid build and destroy, octree
// ray casts, bounding box and collision tests.
#include "LyN/lyn.h"

struct K3D_geometric;
struct MTH_tt_TrMatrix;
struct INT_tt_RayCast;
struct K3D_geometric_tt_RayParams_;
enum GOM_Type { GOM_Type_9 = 9 };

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
// (the trailing `if (... == 0) return;` has no effect; it only keeps the original's final signed compare of the last result)
void OK3LoadNodes(unsigned char** p) {
    fn_8002CCDC(p, 2, 0, 0);
    unsigned long r = fn_8002CCDC(p, 2, 0, 0);
    if (r == 1) {
        OK3LoadNodes(p);
        r = fn_8002CCDC(p, 2, 0, 0);
    }
    if (r == 2) {
        OK3LoadNodes(p);
        r = fn_8002CCDC(p, 2, 0, 0);
    }
    if ((long)r == 0) return;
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
    long b_RayCastOctreeNode(unsigned short node, struct K3D_geometric_tt_RayParams_* p, unsigned long flags);
    void RayCastOctreeNodeRecursive(unsigned short node, struct K3D_geometric_tt_RayParams_* p, unsigned long flags);
    long b_RayCast(MTH_tt_TrMatrix* m, MTH_tt_Vector3* o, MTH_tt_Vector3* d, INT_tt_RayCast* res, unsigned long* outCell,
                   unsigned long* outTri, unsigned long* hintCell, unsigned long* hintTri, unsigned long (*cbCell)(unsigned long),
                   unsigned long (*cbMat)(unsigned long), unsigned long flags, float f);
    unsigned long GMatID(unsigned long a, unsigned long cell, unsigned long tri);
    void* po_GetGOM(enum GOM_Type type, unsigned long a);
    long bComputeBV(MTH_tt_TrMatrix* m, MTH_tt_Vector3* oMinL, MTH_tt_Vector3* oMaxL, MTH_tt_Vector3* oMinW, MTH_tt_Vector3* oMaxW, unsigned long flags);
    long b_CollisionAgainstSphere(MTH_tt_Vector3* c, float r, unsigned long flags);
    long b_CollisionAgainstBox(MTH_tt_Vector3* bmin, MTH_tt_Vector3* bmax, MTH_tt_TrMatrix* m, unsigned long flags);
    long b_CollisionAgainstTriangle(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c, unsigned long flags);
};

// Proximity (navigation) grid: +0x24 record count, +0x5C cell count, +0x60 cell array (0x18 bytes),
// +0x6C entry array (0x08 bytes: u32 node count, node array pointer).
struct ProxCell_ {
    unsigned long count;                                    // +0x00 triangle count
    unsigned long p4;
    unsigned char* tris;                                    // +0x08 triangle list (0x0C bytes each)
    char p0C[0x0C];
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
void K3D_geometric::ProximityAllocate() {
    K3D_prox_* g = (K3D_prox_*)this;
    if (g->ents == 0 && g->cellCount != 0) {
        unsigned long n, i, size;
        size = g->cellCount * 8;
        g->ents = (ProxEnt_*)fn_8001CBD8(lbl_804A807C, size);
        memset(g->ents, 0, size);
        for (i = 0; i < g->cellCount; i++) {
            unsigned long c = g->cells[i].count;
            if (c != 0) {
                g->ents[i].count = c;
                n = g->ents[i].count * 0x1C;
                g->ents[i].nodes = (ProxNode_*)fn_8001CBD8(lbl_804A807C, n);
                memset_generic(g->ents[i].nodes, -1, n);
            }
        }
    }
}

// ---- 0x8024AE6C: K3D_geometric::ProximityComputeFast()
// NONMATCHING: 98.1% logic verified block by block; register allocation only (same size and schedule; the target keeps counter/T in r16/r17)
// Builds the per-cell neighbour links: a table of vertex chains (one record per vertex and per
// triangle corner), then each triangle edge looks up the triangles of the other cells that share it.
void K3D_geometric::ProximityComputeFast() {
    K3D_prox_* g = (K3D_prox_*)this;
    unsigned long next;
    ProxTable_* rec;
    unsigned long j2;
    unsigned long r;
    unsigned long v;
    unsigned long counter;
    unsigned long e;
    unsigned long j1;
    unsigned long c;
    ProxCell_* cell;
    ProxNode_* node;
    unsigned short* end1;
    unsigned long size;
    unsigned short* p1;
    unsigned long k1;
    unsigned short* p2;
    ProxTable_* T;
    long k2;
    unsigned short b;
    unsigned short idx;
    counter = 0;
    Throttle__3K3DFv(lbl_8054E178);
    ProximityDestroy();
    if (g->cellCount != 0) {
        ProximityAllocate();
        size = (g->u24 + u32_GetNumberOfTriangles() * 3) * 0x14;
        T = (ProxTable_*)fn_80040290(lbl_804A807C, size);
        memset_generic(T, -1, size);
        for (v = 0; v < g->u24; v++) {
            counter++;
            T[v].w0 = v;
            if (counter == 0x1000) {
                counter = 0;
                Throttle__3K3DFv(lbl_8054E178);
            }
        }
        next = g->u24;
        for (c = 0; c < g->cellCount; c++) {
            cell = &g->cells[c];
            j1 = 0;
            p1 = (unsigned short*)cell->tris;
            end1 = (unsigned short*)(cell->tris + cell->count * 0xC);
            for (; p1 < end1; j1++, p1 += 6) {
                for (k1 = 0; k1 < 3; k1++) {
                    idx = p1[k1];
                    T[T[idx].w0].cell = c;
                    T[T[idx].w0].tri = j1;
                    T[T[idx].w0].p = p1;
                    T[T[idx].w0].next = next;
                    T[idx].w0 = next++;
                }
                counter++;
                if (counter == 0x1000) {
                    counter = 0;
                    Throttle__3K3DFv(lbl_8054E178);
                }
            }
        }
        for (c = 0; c < g->cellCount; c++) {
            for (j2 = 0; j2 < g->cells[c].count; j2++) {
                node = &g->ents[c].nodes[j2];
                p2 = (unsigned short*)(g->cells[c].tris + j2 * 0xC);
                node->z14 = 0;
                node->ptr18 = 0;
                for (e = 0; e < 3; e++) {
                    r = p2[e];
                    b = p2[(e + 1) % 3];
                    while (T[r].cell != 0xFFFFFFFF) {
                        rec = &T[r];
                        if (!(c == rec->cell && j2 == rec->tri)) {
                            for (k2 = 0; k2 < 3; k2++) {
                                if (b == rec->p[k2]) {
                                    node->nb[e] = rec->tri;
                                    node->ed[e] = (unsigned short)rec->cell;
                                    break;
                                }
                            }
                        }
                        counter++;
                        r = rec->next;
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

void MTH_TrMatrixVec3Transform(MTH_tt_Vector3* d, const MTH_tt_TrMatrix* m, const MTH_tt_Vector3* v);
void MTH_Vec3Add(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80010CE0(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);  // d = a - b
extern "C" void fn_80015FD4(MTH_tt_Vector3* d, const MTH_tt_Vector3* v, float f);                  // d = v * f
void MTH_Vec3NormalizeEqual(MTH_tt_Vector3* v);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

// ---- Ray cast against the geometric (0x8024B3E0-0x8024C71C)
// Ray parameters shared by the octree walk and the brute-force cell loop (0x260 bytes, on b_RayCast's stack).
struct INT_tt_RayCast_ {
    MTH_tt_Vector3 pos;                                     // +0x00 hit point (world)
    MTH_tt_Vector3 normal;                                  // +0x0C hit normal (world, normalised)
    char p18[0x24 - 0x18];
    float dist;                                             // +0x24 in: max distance, out: hit distance
    long id;                                                // +0x28 set to -1 on a hit
    unsigned long flags;                                    // +0x2C bit0 stop at the first hit, bit1 two-sided
};
struct MTH_tt_TrMatrix {                                    // 0x90 bytes
    float m[0x20];                                          // +0x00 rotation/scale part
    MTH_tt_Vector3 t;                                       // +0x80 translation
    unsigned long flags;                                    // +0x8C bit0: scaled
};
struct MTH_tt_Box {                                         // 0x24 bytes
    MTH_tt_Vector3 v0;                                      // +0x00 (zeroed before the ray test)
    MTH_tt_Vector3 min;                                     // +0x0C
    MTH_tt_Vector3 max;                                     // +0x18
};
struct K3D_geometric_tt_RayParams_ {
    K3D_geometric* geo;                                     // +0x000
    MTH_tt_Vector3* origin;                                 // +0x004 local-space origin
    MTH_tt_Vector3* dir;                                    // +0x008 local-space direction (normalised)
    MTH_tt_Vector3* worldDir;                               // +0x00C
    float* maxDist;                                         // +0x010 local-space max distance
    unsigned long (*cbCell)(unsigned long);                 // +0x014 cell filter (cell word +0x04)
    unsigned long (*cbMat)(unsigned long);                  // +0x018 material filter
    unsigned long* outCell;                                 // +0x01C
    unsigned long* outTri;                                  // +0x020
    unsigned long cell;                                     // +0x024 current cell
    unsigned long tri;                                      // +0x028 current triangle in the cell
    INT_tt_RayCast_* res;                                   // +0x02C
    struct K3D_RcCell_* cells;                              // +0x030
    MTH_tt_Vector3* verts;                                  // +0x034
    MTH_tt_TrMatrix* m;                                     // +0x038 object matrix
    MTH_tt_TrMatrix* inv;                                   // +0x03C its inverse
    MTH_tt_Vector3* v[3];                                   // +0x040 current triangle
    unsigned long* hit;                                     // +0x04C
    unsigned long nAcc;                                     // +0x050 accepted materials (0x40 = full)
    unsigned long nRej;                                     // +0x054 rejected materials
    unsigned long acc[0x40];                                // +0x058
    unsigned long rej[0x40];                                // +0x158
    unsigned long lastRes;                                  // +0x258 cached filter result (1 = rejected)
    unsigned long lastMat;                                  // +0x25C cached material id
};
struct RcV3_ { float c[3]; };                              // vector as an array (copied inline)
struct K3D_RcTri_ { unsigned short i[3]; char p6[6]; };
struct K3D_RcCell_ {                                        // = ProxCell_ (0x18 bytes)
    unsigned long count;                                    // +0x00 triangle count
    unsigned short id;                                      // +0x04 passed to the cell filter
    unsigned short p6;
    K3D_RcTri_* tris;                                       // +0x08
    char p0C[0x0C];
};
// Octree at +0x68: bounds at +0x00/+0x0C, nodes (0x0C bytes) at +0x1C.
struct K3D_OctLeaf_ { unsigned short cell; unsigned short count; unsigned short* tris; };
struct K3D_OctNode_ {
    unsigned char q[6];                                     // +0x00 quantised min (0..2) / max (3..5), 0..255
    unsigned short h;                                       // +0x06 bits 0-1 son kind (0 none, 1/2/3 = 2/4/8 sons), bits 2+ leaf count
    K3D_OctLeaf_* leaves;                                   // +0x08
};
struct K3D_geometric_Octree {
    MTH_tt_Vector3 min;                                     // +0x00
    MTH_tt_Vector3 max;                                     // +0x0C
    char p18[4];
    K3D_OctNode_* nodes;                                    // +0x1C
    unsigned short GetIndexFirstSon(unsigned short node);
};
struct K3D_geo_rc_ {
    char p0[0x14];
    struct Shape_* shape;                                   // +0x14
    char p18[0x28 - 0x18];
    MTH_tt_Vector3* verts;                                  // +0x28
    char p2C[0x5C - 0x2C];
    unsigned long cellCount;                                // +0x5C
    ProxCell_* cells;                                       // +0x60
    char p64[4];
    K3D_geometric_Octree* octree;                           // +0x68
};
struct Shape_Base_ { long w0; };
struct Shape_ : Shape_Base_ {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9();
    virtual void f10();
    virtual void GetBox(MTH_tt_Box* box);                   // vtable +0x34
};
struct K3D_VisualInstance;
struct GOM_vgizmo {
    void GetCurrentBuffer(K3D_VisualInstance* vi, MTH_tt_TrMatrix* m, MTH_tt_Vector3** a, MTH_tt_Vector3** b, MTH_tt_Vector3** c);
};
unsigned long INT_u32_FullRayAABBox(MTH_tt_Vector3* o, MTH_tt_Vector3* d, MTH_tt_Box* box, float maxd, MTH_tt_Vector3* hit, float* t, unsigned long mode);
long INT_b_FullRayTriangle(MTH_tt_Vector3* o, MTH_tt_Vector3* d, MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c, float* t, MTH_tt_Vector3* hit);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* s);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" void fn_8001594C(MTH_tt_Vector3* v);             // v = 0

// swap two vectors through a temporary with paired-single loads/stores
#define Rc_VecSwap(a, b, t) { register MTH_tt_Vector3* _t = (t); register MTH_tt_Vector3* _a = (a); register MTH_tt_Vector3* _b = (b);     register float a1, a0, b1, b0;     asm { psq_l a0, 0(_a), 0, 0; psq_l b0, 0(_b), 0, 0; psq_l a1, 8(_a), 1, 0; psq_l b1, 8(_b), 1, 0;           psq_st a0, 0(_t), 0, 0; psq_st a1, 8(_t), 1, 0; psq_st b0, 0(_a), 0, 0; psq_st b1, 8(_a), 1, 0;           psq_st a0, 0(_b), 0, 0; psq_st a1, 8(_b), 1, 0 } }
// vector copy through a register variable (MTH_M_VecCopy names f0, which keeps f0 out of the whole function)
#define RC_VecCopy(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _x;     asm { psq_l _x, 0(_s), 0, 0; psq_st _x, 0(_d), 0, 0; psq_l _x, 8(_s), 1, 0; psq_st _x, 8(_d), 1, 0 } }
// two vector copies in one block
#define RC_VecCopy2(d1, s1, d2, s2) { register const MTH_tt_Vector3* _s1 = (s1); register MTH_tt_Vector3* _d1 = (d1);     register MTH_tt_Vector3* _d2 = (d2); register const MTH_tt_Vector3* _s2 = (s2); register float a1, a0, b1, b0;     asm { psq_l a0, 0(_s1), 0, 0; psq_l a1, 8(_s1), 1, 0; psq_l b0, 0(_s2), 0, 0; psq_l b1, 8(_s2), 1, 0;           psq_st a0, 0(_d1), 0, 0; psq_st a1, 8(_d1), 1, 0; psq_st b0, 0(_d2), 0, 0; psq_st b1, 8(_d2), 1, 0 } }
// same, other register order
#define RC_VecCopy2b(d1, s1, d2, s2) { register MTH_tt_Vector3* _d1 = (d1); register const MTH_tt_Vector3* _s1 = (s1);     register const MTH_tt_Vector3* _s2 = (s2); register MTH_tt_Vector3* _d2 = (d2); register float a1, a0, b1, b0;     asm { psq_l a0, 0(_s1), 0, 0; psq_l a1, 8(_s1), 1, 0; psq_l b0, 0(_s2), 0, 0; psq_l b1, 8(_s2), 1, 0;           psq_st a0, 0(_d1), 0, 0; psq_st a1, 8(_d1), 1, 0; psq_st b0, 0(_d2), 0, 0; psq_st b1, 8(_d2), 1, 0 } }
#define RC_VecCopy2r(d1, s1, d2, s2) { register MTH_tt_Vector3* _d1 = (d1); register const MTH_tt_Vector3* _s1 = (s1); register MTH_tt_Vector3* _d2 = (d2); register const MTH_tt_Vector3* _s2 = (s2); register float b0, b1, a0, a1;     asm { psq_l a0, 0(_s1), 0, 0; psq_l a1, 8(_s1), 1, 0; psq_l b0, 0(_s2), 0, 0; psq_l b1, 8(_s2), 1, 0;           psq_st a0, 0(_d1), 0, 0; psq_st a1, 8(_d1), 1, 0; psq_st b0, 0(_d2), 0, 0; psq_st b1, 8(_d2), 1, 0 } }
#define RC_MAX(a, b) ((float)__fsel((a) - (b), (a), (b)))
#define RC_MIN(a, b) ((float)__fsel((b) - (a), (a), (b)))
#define RC_MAX3(a, b, c) RC_MAX(RC_MAX(a, b), c)
#define RC_MIN3(a, b, c) RC_MIN(RC_MIN(a, b), c)

// ---- 0x8024B3E0: ray against the current triangle p->v[0..2] (flags 0x10000000/0x20000000/0x40000000 mirror
// x/y/z; an odd number of mirrors swaps the winding). On a closer hit, fills p->res (world point, normal,
// distance), the out cell/triangle and the new max distance. Returns 1 on a hit.
extern "C" long fn_8024B3E0(K3D_geometric* self, K3D_geometric_tt_RayParams_* p, unsigned long flags) {
    MTH_tt_Vector3 hit;
    MTH_tt_Vector3 e1;
    MTH_tt_Vector3 e2;
    MTH_tt_Vector3 nrm;
    MTH_tt_Vector3 end;
    MTH_tt_Vector3 s;
    MTH_tt_Vector3 w;
    MTH_tt_Vector3 a;
    MTH_tt_Vector3 b;
    MTH_tt_Vector3 c;
    MTH_tt_Vector3 tmp;
    float t;
    RC_VecCopy(&a, p->v[0]);
    RC_VecCopy(&b, p->v[1]);
    RC_VecCopy(&c, p->v[2]);
    long n = 0;
    if (flags & 0x10000000) {
        n = 1;
        a.x = -a.x;
        b.x = -b.x;
        c.x = -c.x;
    }
    if (flags & 0x20000000) {
        n++;
        a.y = -a.y;
        b.y = -b.y;
        c.y = -c.y;
    }
    if (flags & 0x40000000) {
        n++;
        a.z = -a.z;
        b.z = -b.z;
        c.z = -c.z;
    }
    if (n & 1) {
        Rc_VecSwap(&a, &b, &tmp);
    }
    MTH_tt_Vector3* o = p->origin;
    MTH_tt_Vector3* d = p->dir;
    INT_tt_RayCast_* res = p->res;
    MTH_tt_TrMatrix* inv = p->inv;
    MTH_tt_TrMatrix* m = p->m;
    fn_80010CE0(&e1, &b, &a);
    fn_80010CE0(&e2, &c, &a);
    MTH_Vec3CrossProduct(&nrm, &e1, &e2);
    if (!(res->flags & 2) && MTH_f32_Vec3DotProduct(&nrm, d) > 0.0f) {
        return 0;
    }
    fn_80015FD4(&end, d, *p->maxDist);
    MTH_Vec3Add(&end, &end, o);
    if (d->x > 0.0f) {
        if (o->x > RC_MAX3(a.x, b.x, c.x)) return 0;
        if (RC_MIN3(a.x, b.x, c.x) > end.x) return 0;
    } else {
        if (RC_MIN3(a.x, b.x, c.x) > o->x) return 0;
        if (end.x > RC_MAX3(a.x, b.x, c.x)) return 0;
    }
    if (d->y > 0.0f) {
        if (o->y > RC_MAX3(a.y, b.y, c.y)) return 0;
        if (RC_MIN3(a.y, b.y, c.y) > end.y) return 0;
    } else {
        if (RC_MIN3(a.y, b.y, c.y) > o->y) return 0;
        if (end.y > RC_MAX3(a.y, b.y, c.y)) return 0;
    }
    if (d->z > 0.0f) {
        if (o->z > RC_MAX3(a.z, b.z, c.z)) return 0;
        if (RC_MIN3(a.z, b.z, c.z) > end.z) return 0;
    } else {
        if (RC_MIN3(a.z, b.z, c.z) > o->z) return 0;
        if (end.z > RC_MAX3(a.z, b.z, c.z)) return 0;
    }
    if (INT_b_FullRayTriangle(o, d, &a, &b, &c, &t, &hit) && t < *p->maxDist) {
        res->dist = t;
        res->id = -1;
        MTH_TrMatrixVec3Transform(&res->pos, m, &hit);
        MTH_Vec3Add(&res->pos, &res->pos, &m->t);
        MTH_TrMatrixVec3Transform(&res->normal, m, &nrm);
        MTH_Vec3NormalizeEqual(&res->normal);
        *p->outCell = p->cell;
        *p->outTri = p->tri;
        if (m->flags & 1) {
            fn_80015FD4(&s, d, res->dist);
            MTH_TrMatrixVec3Transform(&w, m, &s);
            res->dist = PSVECMag(&w);
        }
        if (m->flags & 1) {
            fn_80015FD4(&w, d, res->dist);
            MTH_TrMatrixVec3Transform(&s, inv, &w);
            *p->maxDist = PSVECMag(&s);
        } else {
            *p->maxDist = res->dist;
        }
        return 1;
    }
    return 0;
}

// Material filter of the ray cast (shared by the octree walk and the cell loop): a one-entry cache
// (lastMat/lastRes), then the accepted and rejected lists (0x40 entries each, 0x40 = full), then the
// callback, whose answer is appended to the matching list. "continue"s the triangle loop when rejected.
#define RC_MAT_FILTER(p, mat, it, end, cb)                                          \
    if (mat == p->lastMat) {                                                        \
        if (p->lastRes != 0) continue;                                              \
    } else {                                                                        \
        if (p->nAcc != 0 && p->nAcc != 0x40) {                                      \
            for (it = p->acc, end = it + p->nAcc; it < end; it++) {             \
                if (mat == *it) {                                                   \
                    p->lastMat = mat;                                               \
                    p->lastRes = 0;                                                 \
                    break;                                                          \
                }                                                                   \
            }                                                                       \
        }                                                                           \
        if (p->nAcc == 0 || it == end || p->nAcc == 0x40) {                         \
            if (p->nRej != 0 && p->nRej != 0x40) {                                  \
                for (it = p->rej, end = it + p->nRej; it < end; it++) {         \
                    if (mat == *it) {                                               \
                        p->lastMat = mat;                                           \
                        p->lastRes = 1;                                             \
                        break;                                                      \
                    }                                                               \
                }                                                                   \
                if (it != end) continue;                                            \
            }                                                                       \
            if (!cb(mat)) {                                                         \
                if (p->nRej < 0x40) p->rej[p->nRej++] = mat;                        \
                p->lastMat = mat;                                                   \
                p->lastRes = 1;                                                     \
                continue;                                                           \
            }                                                                       \
            if (p->nAcc < 0x40) p->acc[p->nAcc++] = mat;                            \
            p->lastMat = mat;                                                       \
            p->lastRes = 0;                                                         \
        }                                                                           \
    }

#define RC_NBLEAVES(n) ((unsigned short)(((n)->h & 3) == 0 ? (n)->h >> 2 : 0))

// NONMATCHING: 98.8% logic verified block by block; register choice of the visited-bit temporaries and one add operand order
// ---- 0x8024B988: K3D_geometric::b_RayCastOctreeNode(node, p, flags)
// Tests the triangles of the octree node's leaves (each triangle once per cast: bit set at K3D +0x898).
long K3D_geometric::b_RayCastOctreeNode(unsigned short node, K3D_geometric_tt_RayParams_* p, unsigned long flags) {
    K3D_geo_rc_* g = (K3D_geo_rc_*)this;
    K3D_RcCell_* cell;
    K3D_OctLeaf_* leaf;
    unsigned long i;
    unsigned long j;
    unsigned short tri;
    unsigned long base;
    K3D_geo_rc_* geo;
    unsigned short mat;
    unsigned long* it;
    unsigned long* end;
    K3D_OctNode_* n;
    geo = (K3D_geo_rc_*)p->geo;
    it = 0;
    end = 0;
    for (i = 0; n = &g->octree->nodes[node], i < RC_NBLEAVES(n); i++) {
        leaf = &n->leaves[i];
        cell = &p->cells[leaf->cell];
        if (p->cbCell != 0 && !p->cbCell(cell->id)) continue;
        base = 0;
        for (unsigned long k = 0; k < leaf->cell; k++) {
            base += geo->cells[k].count;
        }
        for (j = 0; j < leaf->count; j++) {
            tri = leaf->tris[j];
            if (p->cbMat != 0) {
                mat = ((K3D_geometric*)geo)->GMatID(0, leaf->cell, tri);
                RC_MAT_FILTER(p, mat, it, end, p->cbMat)
            }
            unsigned long* bits = *(unsigned long**)((char*)lbl_8054E178 + 0x898);
            unsigned long idx = base + tri;
            unsigned long w = idx >> 5;
            unsigned long sh = idx - (w << 5);
            if (bits[w] & (1 << sh)) continue;
            bits[w] |= 1 << sh;
            p->v[0] = &p->verts[cell->tris[tri].i[0]];
            p->v[1] = &p->verts[cell->tris[tri].i[1]];
            p->v[2] = &p->verts[cell->tris[tri].i[2]];
            p->cell = leaf->cell;
            p->tri = tri;
            if (fn_8024B3E0((K3D_geometric*)geo, p, flags)) {
                *p->hit = 1;
                if (p->res->flags & 1) return 1;
            }
        }
    }
    return 0;
}

// ---- 0x8024BCF4: K3D_geometric::RayCastOctreeNodeRecursive(node, p, flags)
// Ray against the node box (dequantised from the octree bounds), then the node's own leaves, then its sons.
void K3D_geometric::RayCastOctreeNodeRecursive(unsigned short node, K3D_geometric_tt_RayParams_* p, unsigned long flags) {
    K3D_geo_rc_* g = (K3D_geo_rc_*)this;
    MTH_tt_Box box;
    RcV3_ min;
    RcV3_ max;
    RcV3_ tmin;
    RcV3_ tmax;
    tmin.c[0] = (g->octree->max.x * g->octree->nodes[node].q[0]) / 255.0f + (g->octree->min.x * (255 - g->octree->nodes[node].q[0])) / 255.0f;
    tmin.c[1] = (g->octree->max.y * g->octree->nodes[node].q[1]) / 255.0f + (g->octree->min.y * (255 - g->octree->nodes[node].q[1])) / 255.0f;
    tmin.c[2] = (g->octree->max.z * g->octree->nodes[node].q[2]) / 255.0f + (g->octree->min.z * (255 - g->octree->nodes[node].q[2])) / 255.0f;
    min = tmin;
    tmax.c[0] = (g->octree->max.x * g->octree->nodes[node].q[3]) / 255.0f + (g->octree->min.x * (255 - g->octree->nodes[node].q[3])) / 255.0f;
    tmax.c[1] = (g->octree->max.y * g->octree->nodes[node].q[4]) / 255.0f + (g->octree->min.y * (255 - g->octree->nodes[node].q[4])) / 255.0f;
    tmax.c[2] = (g->octree->max.z * g->octree->nodes[node].q[5]) / 255.0f + (g->octree->min.z * (255 - g->octree->nodes[node].q[5])) / 255.0f;
    max = tmax;
    if (flags & 0x10000000) {
        float t = max.c[0];
        max.c[0] = -min.c[0];
        min.c[0] = -t;
    }
    if (flags & 0x20000000) {
        float t = max.c[1];
        max.c[1] = -min.c[1];
        min.c[1] = -t;
    }
    if (flags & 0x40000000) {
        float t = max.c[2];
        max.c[2] = -min.c[2];
        min.c[2] = -t;
    }
    RC_VecCopy2(&box.min, (MTH_tt_Vector3*)&min, &box.max, (MTH_tt_Vector3*)&max);
    fn_8001594C(&box.v0);
    if (INT_u32_FullRayAABBox(p->origin, p->dir, &box, *p->maxDist, 0, 0, 1) == 0) return;
    if (b_RayCastOctreeNode(node, p, flags) != 0) return;
    unsigned long count;
    unsigned short first;
    switch (g->octree->nodes[node].h & 3) {
    case 0:
        first = 0;
        count = 0;
        break;
    case 1:
        first = g->octree->GetIndexFirstSon(node);
        count = 2;
        break;
    case 2:
        first = g->octree->GetIndexFirstSon(node);
        count = 4;
        break;
    case 3:
        first = g->octree->GetIndexFirstSon(node);
        count = 8;
        break;
    default:
        count = 0;
        break;
    }
    for (unsigned short s = 0; s < count; s++) {
        RayCastOctreeNodeRecursive(first + s, p, flags);
    }
}

// ---- 0x8024C0EC: empty (the asm is a bare blr)
extern "C" void fn_8024C0EC(void) {
}

// NONMATCHING: 98.9% logic verified block by block; register allocation only (the target keeps it/end in r31/r30; BRC_Impl wrapper gives the target's stack layout)
// ---- 0x8024C0F0: K3D_geometric::b_RayCast(m, origin, dir, res, outCell, outTri, hintCell, hintTri, cbCell, cbMat, flags, f)
// Ray cast in the object's local space (gizmo-deformed vertices when the GOM 9 buffer exists). The hinted
// triangle (*hintCell/*hintTri, reset to -1) is tested first; then the octree, or every cell. res->dist is
// the max distance in and the hit distance out; returns 1 on a hit (f is not read).
// Same helper form as BV_Impl (arguments/locals in the target's register order, locals declared in reverse for the stack layout).
inline __attribute__((always_inline)) long BRC_Impl(K3D_geometric* self, MTH_tt_TrMatrix* m, MTH_tt_Vector3* o, MTH_tt_Vector3* d, INT_tt_RayCast* res_,
                              unsigned long* outCell, unsigned long* outTri, unsigned long* hintCell,
                              unsigned long* hintTri, unsigned long (*cbCell)(unsigned long),
                              unsigned long (*cbMat)(unsigned long), unsigned long flags, float f) {
    K3D_geo_rc_* g = (K3D_geo_rc_*)self;
    INT_tt_RayCast_* res = (INT_tt_RayCast_*)res_;
    unsigned long* end;
    unsigned long* it;
    K3D_geometric_tt_RayParams_ p;
    MTH_tt_TrMatrix mc;
    MTH_tt_TrMatrix inv;
    MTH_tt_Box box;
    MTH_tt_Vector3 w;
    MTH_tt_Vector3 s;
    MTH_tt_Vector3 lo;
    MTH_tt_Vector3 ld;
    MTH_tt_Vector3* dummy;
    MTH_tt_Vector3* verts;
    unsigned long hit;
    float maxd;
    p.nAcc = 0;
    p.nRej = 0;
    p.lastMat = 0xFFFFFFFF;
    p.lastRes = 0;
    verts = g->verts;
    it = 0;
    end = 0;
    if (&mc != m) {
        memcpy(&mc, m, 0x90);
    }
    long gizmo = 0;
    MTH_tt_TrMatrix* pm = &mc;
    GOM_vgizmo* gom = (GOM_vgizmo*)self->po_GetGOM(GOM_Type_9, 0);
    if (gom != 0) {
        gom->GetCurrentBuffer(*(K3D_VisualInstance**)((char*)lbl_8054E178 + 0x430), pm, &verts, &dummy, 0);
        MTH_tt_Vector3* v = verts;
        if (v == 0) {
            verts = g->verts;
        }
        if (v != 0) {
            gizmo = 1;
        }
    }
    MTH_TrMatrixInvert(&inv, pm);
    MTH_TrMatrixVec3Transform(&lo, &inv, o);
    MTH_Vec3Add(&lo, &lo, &inv.t);
    MTH_TrMatrixVec3Transform(&ld, &inv, d);
    MTH_Vec3NormalizeEqual(&ld);
    MTH_tt_Vector3* plo = &lo;
    MTH_tt_Vector3* pld = &ld;
    if (mc.flags & 1) {
        fn_80015FD4(&s, d, res->dist);
        MTH_TrMatrixVec3Transform(&w, &inv, &s);
        maxd = PSVECMag(&w);
    } else {
        maxd = res->dist;
    }
    p.geo = self;
    p.m = pm;
    p.inv = &inv;
    p.dir = pld;
    p.origin = plo;
    p.maxDist = &maxd;
    p.cells = (K3D_RcCell_*)g->cells;
    p.verts = verts;
    p.cbCell = cbCell;
    p.cbMat = cbMat;
    p.res = res;
    p.outCell = outCell;
    p.outTri = outTri;
    p.worldDir = d;
    p.hit = &hit;
    if (!gizmo) {
        g->shape->GetBox(&box);
        fn_8001594C(&box.v0);
        if (flags & 0x10000000) {
            float t = box.max.x;
            box.max.x = -box.min.x;
            box.min.x = -t;
        }
        if (flags & 0x20000000) {
            float t = box.max.y;
            box.max.y = -box.min.y;
            box.min.y = -t;
        }
        if (flags & 0x40000000) {
            float t = box.max.z;
            box.max.z = -box.min.z;
            box.min.z = -t;
        }
        if (INT_u32_FullRayAABBox(plo, pld, &box, maxd, 0, 0, 1) == 0) {
            return 0;
        }
    }
    hit = 0;
    unsigned long hc = *hintCell;
    if (hc != 0xFFFFFFFF) {
        K3D_RcCell_* cell = &((K3D_RcCell_*)g->cells)[hc];
        p.v[0] = &verts[cell->tris[*hintTri].i[0]];
        p.v[1] = &verts[cell->tris[*hintTri].i[1]];
        p.v[2] = &verts[cell->tris[*hintTri].i[2]];
        p.cell = hc;
        p.tri = *hintTri;
        if (fn_8024B3E0(self, &p, flags)) {
            hit = 1;
            if (res->flags & 1) return 1;
        }
    }
    *hintCell = 0xFFFFFFFF;
    *hintTri = 0xFFFFFFFF;
    if (g->octree != 0 && !gizmo) {
        memset(*(void**)((char*)lbl_8054E178 + 0x898), 0, ((self->u32_GetNumberOfTriangles() >> 5) + 1) << 2);
        self->RayCastOctreeNodeRecursive(0, &p, flags);
    } else {
        unsigned long c = 0;
        K3D_RcCell_* cell = (K3D_RcCell_*)g->cells;
        K3D_RcCell_* cellEnd = cell + g->cellCount;
        for (; cell < cellEnd; cell++, c++) {
            if (cbCell != 0 && !cbCell(cell->id)) continue;
            unsigned long t = 0;
            K3D_RcTri_* tri = cell->tris;
            K3D_RcTri_* triEnd = tri + cell->count;
            for (; tri < triEnd; tri++, t++) {
                if (cbMat != 0) {
                    unsigned short mat = self->GMatID(0, c, t);
                    RC_MAT_FILTER((&p), mat, it, end, cbMat)
                }
                p.v[0] = &verts[tri->i[0]];
                p.v[1] = &verts[tri->i[1]];
                p.v[2] = &verts[tri->i[2]];
                p.cell = c;
                p.tri = t;
                if (fn_8024B3E0(self, &p, flags)) {
                    hit = 1;
                    if (res->flags & 1) return 1;
                }
            }
        }
    }
    return hit;
}

long K3D_geometric::b_RayCast(MTH_tt_TrMatrix* m, MTH_tt_Vector3* o, MTH_tt_Vector3* d, INT_tt_RayCast* res_,
                              unsigned long* outCell, unsigned long* outTri, unsigned long* hintCell,
                              unsigned long* hintTri, unsigned long (*cbCell)(unsigned long),
                              unsigned long (*cbMat)(unsigned long), unsigned long flags, float f) {
    return BRC_Impl(this, m, o, d, res_, outCell, outTri, hintCell, hintTri, cbCell, cbMat, flags, f);
}

// NONMATCHING: 99.6% logic verified; only the scratch registers of the paired-single copy block differ (r3/r5)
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

// The body sits in an always_inline helper: that gives the target's register order (arguments below the hoisted
// masks) and, with the locals declared in reverse, its stack layout.
inline __attribute__((always_inline)) long BV_Impl(K3D_bv_* g, MTH_tt_TrMatrix* m, MTH_tt_Vector3* oMinL, MTH_tt_Vector3* oMaxL,
                               MTH_tt_Vector3* oMinW, MTH_tt_Vector3* oMaxW, unsigned long flags) {
    MTH_tt_Vector3 q;
    MTH_tt_Vector3 wv;
    MTH_tt_Vector3 mxW;
    MTH_tt_Vector3 mnW;
    MTH_tt_Vector3 mxL;
    MTH_tt_Vector3 mnL;
    MTH_tt_Vector3* t;
    unsigned long fz, fy, fx;
    if (g->n24 != 0 && g->v28 != 0) {
        RC_VecCopy(&mnL, g->v28);
        fx = flags & 0x10000000;
        if (fx) {
            mnL.x = -mnL.x;
        }
        fy = flags & 0x20000000;
        if (fy) {
            mnL.y = -mnL.y;
        }
        fz = flags & 0x40000000;
        if (fz) {
            mnL.z = -mnL.z;
        }
        MTH_TrMatrixVec3Transform(&mnW, m, &mnL);
        t = &m->t;
        MTH_Vec3Add(&mnW, &mnW, t);
        RC_VecCopy2r(&mxL, &mnL, &mxW, &mnW);
        MTH_tt_Vector3* end;
        MTH_tt_Vector3* it;
        it = g->v28 + 1;
        end = g->v28 + g->n24;
        for (; it < end; it++) {
            RC_VecCopy(&q, it);
            if (fx) {
                q.x = -q.x;
            }
            if (fy) {
                q.y = -q.y;
            }
            if (fz) {
                q.z = -q.z;
            }
            MTH_Vec3Min(&mnL, &mnL, &q);
            MTH_Vec3Max(&mxL, &mxL, &q);
            MTH_TrMatrixVec3Transform(&wv, m, &q);
            MTH_Vec3Add(&wv, &wv, t);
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

long K3D_geometric::bComputeBV(MTH_tt_TrMatrix* m, MTH_tt_Vector3* oMinL, MTH_tt_Vector3* oMaxL,
                               MTH_tt_Vector3* oMinW, MTH_tt_Vector3* oMaxW, unsigned long flags) {
    return BV_Impl((K3D_bv_*)this, m, oMinL, oMaxL, oMinW, oMaxW, flags);
}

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
    MTH_tt_Vector3 e1;
    MTH_tt_Vector3 e2;
    MTH_tt_Vector3 e3;
    MTH_tt_Vector3 n;
    MTH_tt_Vector3 q;
    MTH_tt_Vector3 dp1;
    MTH_tt_Vector3 dp2;
    MTH_tt_Vector3 P;
    MTH_tt_Vector3 cr1;
    MTH_tt_Vector3 cr2;
    MTH_tt_Vector3 cr3;
    MTH_tt_Vector3 nn;
    MTH_tt_Vector3 nn2;
    MTH_tt_Vector3 c;
    RC_VecCopy(&c, center);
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
            fn_80010CE0(&e1, v1, v0);
            fn_80010CE0(&e2, v2, v0);
            fn_80010CE0(&e3, v2, v1);
            MTH_Vec3NormalizeEqual(&e1);
            MTH_Vec3NormalizeEqual(&e2);
            MTH_Vec3CrossProduct(&n, &e1, &e2);
            fn_80010CE0(&q, &c, v0);
            float dd = MTH_f32_Vec3DotProduct(&q, &n);
            if (dd < -r) continue;
            if (dd > r) continue;
            // centre projected on the plane
            fn_80015FD4(&P, &n, dd);
            fn_80010CE0(&P, &q, &P);
            MTH_Vec3Add(&P, &P, v0);
            float rr = r * r - dd * dd;
            fn_80010CE0(&q, &P, v0);
            fn_80010CE0(&dp1, &P, v1);
            fn_80010CE0(&dp2, &P, v2);
            // edge 1
            MTH_Vec3CrossProduct(&cr1, &e1, &q);
            MTH_Vec3CrossProduct(&nn, &e2, &e1);
            float m;
            if (MTH_f32_Vec3DotProduct(&cr1, &nn) < 0.0f) {
                m = 0.0f;
            } else {
                m = fn_8001B77C(&cr1);
            }
            if (m > rr) continue;
            // edge 2
            MTH_Vec3CrossProduct(&cr2, &e2, &q);
            if (MTH_f32_Vec3DotProduct(&cr2, &nn) > 0.0f) {
                m = 0.0f;
            } else {
                m = fn_8001B77C(&cr2);
            }
            if (m > rr) continue;
            // edge 3
            MTH_Vec3NormalizeEqual(&e3);
            MTH_Vec3CrossProduct(&cr3, &e3, &dp1);
            MTH_Vec3CrossProduct(&nn2, &e3, &e1);
            if (MTH_f32_Vec3DotProduct(&cr3, &nn2) < 0.0f) {
                m = 0.0f;
            } else {
                m = fn_8001B77C(&cr3);
            }
            if (m > rr) continue;
            // vertex regions
            float a = MTH_f32_Vec3DotProduct(&q, &e1);
            float b = MTH_f32_Vec3DotProduct(&q, &e2);
            if (a < 0.0f && b < 0.0f && a * a + b * b > rr) continue;
            a = MTH_f32_Vec3DotProduct(&dp1, &e1);
            b = MTH_f32_Vec3DotProduct(&dp1, &e3);
            if (a > 0.0f && b < 0.0f && a * a + b * b > rr) continue;
            a = MTH_f32_Vec3DotProduct(&dp2, &e2);
            b = MTH_f32_Vec3DotProduct(&dp2, &e3);
            if (a > 0.0f && b > 0.0f && a * a + b * b > rr) continue;
            return 1;
        }
    }
    return 0;
}

// NONMATCHING: 98.9% logic verified block by block; register allocation of the loop variables only
// ---- 0x8024CE58: K3D_geometric::b_CollisionAgainstBox(bmin, bmax, m, flags)
// Box (bmin/bmax in the space of m) against every triangle: the 8 corners are brought into the object's
// space (inverse of m, mirrored by the flag bits), AABB reject, then a triangle-plane split test of the
// corners; the box edges crossing the plane give up to 6 section points, a hit is a section point inside
// the triangle or a triangle vertex inside the section polygon. Returns 1 on the first hit.
long K3D_geometric::b_CollisionAgainstBox(MTH_tt_Vector3* bmin, MTH_tt_Vector3* bmax, MTH_tt_TrMatrix* m, unsigned long flags) {
    K3D_geo_rc_* g = (K3D_geo_rc_*)this;
    MTH_tt_TrMatrix inv;
    MTH_tt_Vector3 pts[6];
    MTH_tt_Vector3 c[8];
    MTH_tt_Vector3 src[8];
    MTH_tt_Vector3 v[3];
    MTH_tt_Vector3 e1;
    MTH_tt_Vector3 e2;
    MTH_tt_Vector3 e3;
    MTH_tt_Vector3 n;
    MTH_tt_Vector3 t0;
    MTH_tt_Vector3 t1;
    MTH_tt_Vector3 c0;
    MTH_tt_Vector3 c1;
    MTH_tt_Vector3 c2;
    MTH_tt_Vector3 n1;
    MTH_tt_Vector3 n2;
    MTH_tt_Vector3 w;
    MTH_tt_Vector3 x1;
    MTH_tt_Vector3 x2;
    bool side[8];
    float mnx, mny, mnz, mxx, mxy, mxz;
    unsigned long i;
    MTH_TrMatrixInvert(&inv, m);
    for (i = 0; i < 8; i++) {
        src[i].x = (i & 4) ? bmax->x : bmin->x;
        src[i].y = (i & 2) ? bmax->y : bmin->y;
        src[i].z = (i & 1) ? bmax->z : bmin->z;
        MTH_tt_Vector3* ci = &c[i];
        MTH_TrMatrixVec3Transform(ci, &inv, &src[i]);
        MTH_Vec3Add(ci, ci, &inv.t);
        if (flags & 0x10000000) c[i].x = -c[i].x;
        if (flags & 0x20000000) c[i].y = -c[i].y;
        if (flags & 0x40000000) c[i].z = -c[i].z;
    }
    mxx = c[0].x;
    mxy = c[0].y;
    mxz = c[0].z;
    mnx = mxx;
    mny = mxy;
    mnz = mxz;
    for (i = 1; i < 8; i++) {
        mnx = RC_MIN(mnx, c[i].x);
        mxx = RC_MAX(mxx, c[i].x);
        mny = RC_MIN(mny, c[i].y);
        mxy = RC_MAX(mxy, c[i].y);
        mnz = RC_MIN(mnz, c[i].z);
        mxz = RC_MAX(mxz, c[i].z);
    }
    K3D_RcCell_* cell = (K3D_RcCell_*)g->cells;
    K3D_RcCell_* cellEnd = cell + g->cellCount;
    for (; cell < cellEnd; cell++) {
        unsigned short* tri = (unsigned short*)cell->tris;
        unsigned short* triEnd = (unsigned short*)(cell->tris + cell->count);
        for (; tri < triEnd; tri += 6) {
            for (unsigned long k = 0; k < 3; k++) {
                v[k] = g->verts[tri[k]];
            }
            if (mnx > RC_MAX3(v[0].x, v[1].x, v[2].x)) continue;
            if (mxx < RC_MIN3(v[0].x, v[1].x, v[2].x)) continue;
            if (mny > RC_MAX3(v[0].y, v[1].y, v[2].y)) continue;
            if (mxy < RC_MIN3(v[0].y, v[1].y, v[2].y)) continue;
            if (mnz > RC_MAX3(v[0].z, v[1].z, v[2].z)) continue;
            if (mxz < RC_MIN3(v[0].z, v[1].z, v[2].z)) continue;
            fn_80010CE0(&e1, &v[1], &v[0]);
            fn_80010CE0(&e2, &v[2], &v[0]);
            fn_80010CE0(&e3, &v[2], &v[1]);
            MTH_Vec3CrossProduct(&n, &e1, &e2);
            fn_80010CE0(&t0, &c[0], &v[0]);
            side[0] = MTH_f32_Vec3DotProduct(&t0, &n) > 0.0f;
            long split = 0;
            for (unsigned long k = 1; k < 8; k++) {
                fn_80010CE0(&t0, &c[k], &v[0]);
                side[k] = MTH_f32_Vec3DotProduct(&t0, &n) > 0.0f;
                if (side[k] != side[0]) split = 1;
            }
            if (!split) continue;
            MTH_Vec3CrossProduct(&n1, &e2, &e1);
            MTH_Vec3CrossProduct(&n2, &e3, &e1);
            unsigned long count = 0;
            for (unsigned long a = 0; a < 7; a++) {
                for (unsigned long b = a + 1; b < 8; b++) {
                    unsigned long x = a ^ b;
                    if ((x & 1) + ((x & 2) >> 1) + ((x & 4) >> 2) != 1) continue;
                    if (side[a] == side[b]) continue;
                    fn_80010CE0(&t0, &c[b], &c[a]);
                    MTH_Vec3NormalizeEqual(&t0);
                    fn_80010CE0(&w, &v[0], &c[a]);
                    float dn = MTH_f32_Vec3DotProduct(&t0, &n);
                    fn_80015FD4(&t0, &t0, MTH_f32_Vec3DotProduct(&w, &n) / dn);
                    MTH_Vec3Add(&pts[count], &t0, &c[a]);
                    count++;
                    if (count == 6) break;
                }
            }
            long inside = 1;
            for (unsigned long k = 0; k < count; k++) {
                MTH_tt_Vector3* P = &pts[k];
                fn_80010CE0(&t0, P, &v[0]);
                fn_80010CE0(&t1, P, &v[1]);
                MTH_Vec3CrossProduct(&c0, &t0, &e1);
                MTH_Vec3CrossProduct(&c1, &t0, &e2);
                MTH_Vec3CrossProduct(&c2, &t1, &e3);
                if (MTH_f32_Vec3DotProduct(&c0, &n1) > 0.0f && MTH_f32_Vec3DotProduct(&c1, &n1) < 0.0f &&
                    MTH_f32_Vec3DotProduct(&c2, &n2) > 0.0f) {
                    return 1;
                }
            }
            for (unsigned long a = 0; a < count && inside; a++) {
                MTH_tt_Vector3* Pa = &pts[a];
                for (unsigned long j = 0; j < 3 && inside; j++) {
                    long ok = 1;
                    fn_80010CE0(&t0, &v[j], Pa);
                    for (unsigned long b = 0; b < count && ok; b++) {
                        if (b == a) continue;
                        MTH_tt_Vector3* Pb = &pts[b];
                        for (unsigned long k = 0; k < 3 && ok; k++) {
                            if (k == j) continue;
                            fn_80010CE0(&c0, Pb, Pa);
                            fn_80010CE0(&c1, &v[k], Pa);
                            MTH_Vec3CrossProduct(&x1, &c0, &t0);
                            MTH_Vec3CrossProduct(&x2, &c1, &t0);
                            if (MTH_f32_Vec3DotProduct(&x1, &x2) > 0.0f) ok = 0;
                        }
                    }
                    if (ok) inside = 0;
                }
            }
            if (inside) return 1;
        }
    }
    return 0;
}

// ---- 0x8024D628: K3D_geometric::b_CollisionAgainstTriangle(a, b, c, flags)
// Triangle (a, b, c; mirrored by the flag bits, winding swapped on an odd mirror count) against every
// triangle: AABB reject, then the intersection line of the two planes (point P, direction L) must cross
// both triangles; the two parameter intervals along L must overlap. Returns 1 on the first hit.
long K3D_geometric::b_CollisionAgainstTriangle(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c, unsigned long flags) {
    K3D_geo_rc_* g = (K3D_geo_rc_*)this;
    MTH_tt_Vector3 pts[6];
    MTH_tt_Vector3 E[6];
    MTH_tt_Vector3 d[6];
    MTH_tt_Vector3 cr[6];
    MTH_tt_Vector3 n;
    MTH_tt_Vector3 f1;
    MTH_tt_Vector3 f2;
    MTH_tt_Vector3 N;
    MTH_tt_Vector3 L;
    MTH_tt_Vector3 s;
    MTH_tt_Vector3 q;
    MTH_tt_Vector3 P;
    MTH_tt_Vector3 A;
    MTH_tt_Vector3 B;
    MTH_tt_Vector3 C;
    MTH_tt_Vector3 tmp;
    float t[4];
    RC_VecCopy(&A, a);
    RC_VecCopy(&B, b);
    RC_VecCopy(&C, c);
    long nf = 0;
    if (flags & 0x10000000) {
        nf = 1;
        A.x = -A.x;
        B.x = -B.x;
        C.x = -C.x;
    }
    if (flags & 0x20000000) {
        nf++;
        A.y = -A.y;
        B.y = -B.y;
        C.y = -C.y;
    }
    if (flags & 0x40000000) {
        nf++;
        A.z = -A.z;
        B.z = -B.z;
        C.z = -C.z;
    }
    if (nf & 1) {
        Rc_VecSwap(&A, &B, &tmp);
    }
    K3D_RcCell_* cell = (K3D_RcCell_*)g->cells;
    K3D_RcCell_* cellEnd = cell + g->cellCount;
    for (; cell < cellEnd; cell++) {
        unsigned short* tri = (unsigned short*)cell->tris;
        unsigned short* triEnd = (unsigned short*)(cell->tris + cell->count);
        for (; tri < triEnd; tri += 6) {
            unsigned long k;
            for (k = 0; k < 3; k++) {
                pts[k] = g->verts[tri[k]];
            }
            if (RC_MIN3(A.x, B.x, C.x) > RC_MAX3(pts[0].x, pts[1].x, pts[2].x)) continue;
            if (RC_MAX3(A.x, B.x, C.x) < RC_MIN3(pts[0].x, pts[1].x, pts[2].x)) continue;
            if (RC_MIN3(A.y, B.y, C.y) > RC_MAX3(pts[0].y, pts[1].y, pts[2].y)) continue;
            if (RC_MAX3(A.y, B.y, C.y) < RC_MIN3(pts[0].y, pts[1].y, pts[2].y)) continue;
            if (RC_MIN3(A.z, B.z, C.z) > RC_MAX3(pts[0].z, pts[1].z, pts[2].z)) continue;
            if (RC_MAX3(A.z, B.z, C.z) < RC_MIN3(pts[0].z, pts[1].z, pts[2].z)) continue;
            fn_80010CE0(&E[0], &pts[1], &pts[0]);
            fn_80010CE0(&E[1], &pts[2], &pts[0]);
            fn_80010CE0(&E[2], &pts[2], &pts[1]);
            MTH_Vec3CrossProduct(&n, &E[0], &E[1]);
            fn_80010CE0(&f1, &B, &A);
            fn_80010CE0(&f2, &C, &A);
            MTH_Vec3CrossProduct(&N, &f1, &f2);
            MTH_Vec3CrossProduct(&L, &n, &N);
            // parallel planes: the intersection direction is a null vector
            long isNull = 0;
            if ((*(unsigned long*)&L.x & 0x7FFFFFFF) == 0 && (*(unsigned long*)&L.y & 0x7FFFFFFF) == 0 &&
                (*(unsigned long*)&L.z & 0x7FFFFFFF) == 0) {
                isNull = 1;
            }
            if (isNull) continue;
            MTH_Vec3NormalizeEqual(&L);
            // a point P of the intersection line
            MTH_Vec3CrossProduct(&s, &N, &L);
            fn_80010CE0(&q, &pts[0], &A);
            float den = MTH_f32_Vec3DotProduct(&s, &n);
            fn_80015FD4(&s, &s, MTH_f32_Vec3DotProduct(&q, &n) / den);
            MTH_Vec3Add(&P, &A, &s);
            long cnt = 0;
            for (k = 0; k < 3; k++) {
                fn_80010CE0(&d[k], &pts[k], &P);
                MTH_Vec3CrossProduct(&cr[k], &L, &d[k]);
            }
            float s01 = MTH_f32_Vec3DotProduct(&cr[0], &cr[1]);
            float s02 = MTH_f32_Vec3DotProduct(&cr[0], &cr[2]);
            float s12 = MTH_f32_Vec3DotProduct(&cr[1], &cr[2]);
            if (s01 >= 0.0f && s02 >= 0.0f && s12 >= 0.0f) continue;
            pts[3] = A;
            pts[4] = B;
            pts[5] = C;
            fn_80010CE0(&E[3], &pts[4], &pts[3]);
            fn_80010CE0(&E[4], &pts[5], &pts[3]);
            fn_80010CE0(&E[5], &pts[5], &pts[4]);
            for (k = 3; k < 6; k++) {
                fn_80010CE0(&d[k], &pts[k], &P);
                MTH_Vec3CrossProduct(&cr[k], &L, &d[k]);
            }
            float s34 = MTH_f32_Vec3DotProduct(&cr[3], &cr[4]);
            float s35 = MTH_f32_Vec3DotProduct(&cr[3], &cr[5]);
            float s45 = MTH_f32_Vec3DotProduct(&cr[4], &cr[5]);
            if (s34 >= 0.0f && s35 >= 0.0f && s45 >= 0.0f) continue;
            fn_80010CE0(&d[0], &pts[0], &P);
            fn_80010CE0(&d[1], &pts[1], &P);
            // parameters along L of the edge crossings of the mesh triangle...
            if (s01 <= 0.0f) {
                MTH_Vec3CrossProduct(&q, &E[0], &n);
                MTH_Vec3NormalizeEqual(&q);
                den = MTH_f32_Vec3DotProduct(&L, &q);
                t[cnt++] = MTH_f32_Vec3DotProduct(&d[0], &q) / den;
            }
            if (s02 <= 0.0f) {
                MTH_Vec3CrossProduct(&q, &E[1], &n);
                MTH_Vec3NormalizeEqual(&q);
                den = MTH_f32_Vec3DotProduct(&L, &q);
                t[cnt++] = MTH_f32_Vec3DotProduct(&d[0], &q) / den;
            }
            if (cnt != 2) {
                MTH_Vec3CrossProduct(&q, &E[2], &n);
                MTH_Vec3NormalizeEqual(&q);
                den = MTH_f32_Vec3DotProduct(&L, &q);
                t[cnt++] = MTH_f32_Vec3DotProduct(&d[1], &q) / den;
            }
            // ...and of the given triangle
            fn_80010CE0(&d[3], &pts[3], &P);
            fn_80010CE0(&d[4], &pts[4], &P);
            if (s34 <= 0.0f) {
                MTH_Vec3CrossProduct(&q, &E[3], &N);
                MTH_Vec3NormalizeEqual(&q);
                den = MTH_f32_Vec3DotProduct(&L, &q);
                t[cnt++] = MTH_f32_Vec3DotProduct(&d[3], &q) / den;
            }
            if (s35 <= 0.0f) {
                MTH_Vec3CrossProduct(&q, &E[4], &N);
                MTH_Vec3NormalizeEqual(&q);
                den = MTH_f32_Vec3DotProduct(&L, &q);
                t[cnt++] = MTH_f32_Vec3DotProduct(&d[3], &q) / den;
            }
            if (cnt != 4) {
                MTH_Vec3CrossProduct(&q, &E[5], &N);
                MTH_Vec3NormalizeEqual(&q);
                den = MTH_f32_Vec3DotProduct(&L, &q);
                t[cnt++] = MTH_f32_Vec3DotProduct(&d[4], &q) / den;
            }
            if (RC_MIN(t[0], t[1]) < RC_MAX(t[2], t[3]) && RC_MIN(t[2], t[3]) < RC_MAX(t[0], t[1])) {
                return 1;
            }
        }
    }
    return 0;
}

// (tab / i0 are named so the table pointer and the first entry index keep the target's r3/r4)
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
    RLI_* r;
    char* k;
    RLIEnt_* tab;
    long i0;
    if ((tab = RLI_TAB) == 0 || !(*(unsigned long*)((k = (char*)lbl_8054E178) + 0x418) & 0x40) ||
        (r = *(RLI_**)(k + 0x430)) == 0 || (i0 = r->i104) == -1) {
        memset_generic(RLI_KP(0x89C), 0xff, *(unsigned long*)((char*)this + 0x3C) << 2);
        RLI_KP(0x460) = RLI_KP(0x89C);
        RLI_KP(0x45C) = RLI_KP(0x89C);
        return;
    }
    float f118 = r->f118;
    if (r->i108 == -1) {
        if (r->f10C >= 0.9999f) {
            *(void**)(k + 0x460) = tab[i0].data;
        } else {
            void* d = *(void**)(k + 0x898);
            *(void**)(k + 0x460) = d;
            lbl_8054DBD8 = ABGR_gau32_LinearTable;
            ABGR_ArrayMulKeepAlpha((unsigned long*)d, (unsigned long*)RLI_TAB[r->i104].data,
                                   *(unsigned long*)((char*)this + 0x24), r->f10C);
        }
    } else {
        void* d = *(void**)(k + 0x898);
        *(void**)(k + 0x460) = d;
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

