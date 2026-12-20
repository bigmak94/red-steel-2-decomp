// COB navigation / Q3 collision tree, engine functions 0x8014D394-0x80150FC8 (packet D0275).
// COB: +0x18 K3D object (matrix source), +0x74 COB_tt_Q3_* q3 (Q3 tree root).
// COB_tt_Q3_: long count @0, COB_tt_Q3leaf_* arr @4, COB_tt_Q3node_* root @8.
// COB_tt_Q3leaf_ (0x20 bytes): box corners @0 and @0xC, u16 n @0x18, u16 copy @0x1A, u16* list @0x1C.
// COB_tt_Layer: u0 point count, u2 wall count, u4 wall capacity, u6 active dyn records, u8 dyn capacity,
// uA dyn free-list head, float* @0x18 (per-edge), COB_tt_Pt2_* @0x1C, walls @0x94, dyn records @0x98 (stride 0x304).
#include "LyN/lyn.h"

struct COB_tt_Q3node_;
// MTH_M_VecCopy with an allocated paired-single register (the fixed-f0 form keeps f0 out of the function).
#define COB_M_VecCopy(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _t;     asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0 } }
// Transform matrix (0x90): 4x4 matrix, then the three axis rows (x, y, z, w) and the translation at +0x80.
struct MTH_tt_TrMatrix {
    MTH_tt_Matrix44 m;                 // +0x00
    float r[3][4];                     // +0x40 axis rows
    char p70[0x10];
    MTH_tt_Vector3 t;                  // +0x80 translation
    char p8C[4];
};
extern "C" char* fn_8006D108(void* desc, long a, long b);
void MTH_TrMatrixMul(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* a, const MTH_tt_TrMatrix* b);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* s);
struct COB_tt_Q3leaf_ {
    MTH_tt_Vector3 a;                  // +0x00
    MTH_tt_Vector3 b;                  // +0x0C
    unsigned short n18;                // +0x18
    unsigned short n1A;                // +0x1A
    unsigned short* list;              // +0x1C (n18 pairs of u16)
};
struct COB_tt_Q3pair_ { unsigned short a, b; };   // entry of a loaded leaf list (4 bytes)
struct COB_tt_Q3node_ {
    COB_tt_Q3node_* p0;                // +0x00
    COB_tt_Q3node_* p4;                // +0x04
    COB_tt_Q3leaf_* p8;                // +0x08
};
struct COB_tt_Q3_ {
    long count;                        // +0x00
    COB_tt_Q3leaf_* arr;               // +0x04
    COB_tt_Q3node_* root;              // +0x08
};
// Navigation wall (0x24 bytes): layer wall array @0x94, and embedded at dyn record +0x158.
struct COB_tt_NavWall_ {
    unsigned short u0;                 // +0x00 bit count
    unsigned short u2;                 // +0x02 cutter count
    unsigned short u4;                 // +0x04 (nonzero: u10 list owned)
    unsigned short u6;                 // +0x06 (0xFFFF on add)
    unsigned long u8;                  // +0x08 flags (0x20 after delete, 4 = bit array in use, 2 = ...)
    void* pC;                          // +0x0C
    unsigned short* p10;               // +0x10 cutter list (u16)
    unsigned long* p14;                // +0x14 bit array
    void* p18;                         // +0x18
    void* p1C;                         // +0x1C
    void* p20;                         // +0x20
};
struct COB_tt_Pt2_ { float x, y; };    // layer point (8 bytes)
// Navigation point (8 bytes): s16 x/y grid coordinates and a float height. Wall polygons (+0x1C) are arrays of it.
struct COB_tt_Vector3 {
    short x;                           // +0x00
    short y;                           // +0x02
    float z;                           // +0x04
};
//    // layer point (8 bytes)
struct COB_tt_Layer {
    unsigned short u0;                 // +0x00
    unsigned short u2;                 // +0x02
    unsigned short u4;                 // +0x04
    unsigned short u6;                 // +0x06
    unsigned short u8;                 // +0x08
    unsigned short uA;                 // +0x0A
    char pC[4];
    unsigned short u10;                // +0x10
    char p12[0x18 - 0x12];
    float* p18;                        // +0x18
    COB_tt_Pt2_* p1C;                  // +0x1C
    char p20[0x70 - 0x20];
    float f70;                         // +0x70 agent radius (Minkowski margin)
    char p74[0x94 - 0x74];
    COB_tt_NavWall_* p94;              // +0x94
    char* p98;                         // +0x98 COB_tt_Dyn_ records, stride 0x304
};
// Dynamic wall record (stride 0x304).
struct COB_tt_Dyn_ {
    MTH_tt_TrMatrix m;                 // +0x000 current matrix (relative to the COB object)
    MTH_tt_TrMatrix m90;               // +0x090 matrix the wall polygon was built with
    void* p120;                        // +0x120
    MTH_tt_Vector3 v124;               // +0x124
    MTH_tt_Vector3 v130;               // +0x130
    unsigned long u13C;                // +0x13C flags (0x20 = free)
    unsigned long u140;                // +0x140
    unsigned long u144;                // +0x144 update stamp (-1 = none)
    float u148;                        // +0x148
    SCR* u14C;                         // +0x14C
    unsigned short u150;               // +0x150 node count
    unsigned short u152;               // +0x152 tri count, or free-list next index while free
    char p154[2];
    unsigned char u156;                // +0x156 frames without movement (flag 0x2000)
    unsigned char u157;                // +0x157 polygon point count
    COB_tt_NavWall_ w158;              // +0x158 .. +0x17C
    unsigned long* p17C;               // +0x17C tri list
    char p180_pad[0x1E4 - 0x180];
    unsigned short u1E4[(0x304 - 0x1E4) / 2];   // +0x1E4 node list
};
struct COB_tt_NavLink_ { unsigned short u0; unsigned short u2; unsigned short u4; char p6[0x16]; unsigned short* p1C; };
struct COB_tt_Node_ {
    void* p0;                          // +0x00
    char p4[8];
    unsigned short u0C;                // +0x0C
};

// Path-check entry (0x58 bytes) in lbl_804B2AC8.p24, chained by u14.
struct COB_tt_PathE_ {
    void* p0;                          // +0x00 owner (COB*)
    char p4[8];
    unsigned short u0C;                // +0x0C layer id
    char p0E[2];
    unsigned short u10;                // +0x10 first link index
    char p12[2];
    unsigned short u14;                // +0x14 next entry index
    char p16[2];
    unsigned short u18;                // +0x18 node count of the path
    char p1A[0x24 - 0x1A];
    unsigned long u24;                 // +0x24 flags (2 = active)
    unsigned long u28;                 // +0x28
    unsigned long u2C;                 // +0x2C
    unsigned long u30;                 // +0x30 wall-type mask
    unsigned long u34;                 // +0x34 result flags (0x800 blocked by mask, 0x20 cut)
    char p38[8];
    unsigned short* p40;               // +0x40 u16 node list
    unsigned short* p44;               // +0x44 u16 link list
    char p48[0x58 - 0x48];
};
struct COB_tt_PathG_ {
    char p0[4];
    unsigned short u4;                 // +0x04 first path-check entry
    char p6[0x18 - 6];
    unsigned long u18;                 // +0x18 dynamic wall stamp window start
    unsigned long u1C;                 // +0x1C next dynamic wall stamp
    unsigned long u20;                 // +0x20 dynamic wall stamp window size
    char* p24;                         // +0x24 path-check entries (0x58 bytes)
};
extern COB_tt_PathG_ lbl_804B2AC8;
extern "C" int fn_80147A28(void* self, void* layer, void* link, unsigned long nIdx, unsigned long flag, unsigned long a8, unsigned long a9);

// K3D_geometric: +0x24 u32 vertex count, +0x28 MTH_tt_Vector3* vertices, +0x5C u32 element count,
// +0x60 elements (0x18 bytes, u32 triangle count first).
class K3D_geometric {
public:
    unsigned long u32_GetNumberOfTriangles();
};
struct K3D_geoElem_ { unsigned long nTri; char p4[0x14]; };
struct K3D_geometric_ {
    char p0[0x24];
    unsigned long nVtx;                // +0x24
    MTH_tt_Vector3* vtx;               // +0x28
    char p2C[0x5C - 0x2C];
    unsigned long nElem;               // +0x5C
    K3D_geoElem_* elem;                // +0x60
};
// Entry of the single root leaf built by fn_8014D394 (8 bytes): element index, triangle count, triangle list.
struct COB_tt_Q3elem_ {
    unsigned short elem;               // +0x00
    unsigned short n;                  // +0x02
    unsigned short* tri;               // +0x04
};

class COB {
public:
    char p0[8];
    unsigned short u8;                 // +0x08
    char p1[0x18 - 0x0A];
    void* p18;                         // +0x18 (K3D object for matrices)
    char p1C[0x24 - 0x1C];
    K3D_geometric* geom;               // +0x24 collision geometry
    char p2[0x74 - 0x28];
    COB_tt_Q3_* q3;                    // +0x74
    void Q3Free();
    void Q3_RecursiveNodeFree(COB_tt_Q3node_* n);
    void Q3LoadFromBuffer(unsigned char** s);
    COB_tt_Q3leaf_* NavRecursiveQ3BoxGet(COB_tt_Q3node_* node, MTH_tt_Vector3* v);
    void NavWallDel(COB_tt_Layer* layer, unsigned short idx);
    void NavWallDel(COB_tt_Layer* layer);
    COB_tt_NavWall_* NavWallGet(COB_tt_Layer* layer, unsigned short idx);
    unsigned short NavWallAdd(COB_tt_Layer* layer, unsigned short grow);
    void NavPathWallDel(unsigned short a, unsigned short b);
    void NavCutterDel(COB_tt_Layer* layer, unsigned short idx, unsigned short cutter);
    void TriangleWallDel(COB_tt_Layer* layer, unsigned long a, unsigned long b, unsigned short c);
    void NavNodeDel(COB_tt_Layer* layer, unsigned short node);
    char* NavNodeGet(COB_tt_Layer* layer, unsigned short idx);
    void NavDynWallDel(COB_tt_Layer* layer, unsigned short idx);
    void NavDynWallDel(COB_tt_Layer* layer);
    void NavDynWallInvalidate(COB_tt_Layer* layer);
    void NavWallBitReset(COB_tt_Layer* layer);
    void* NavWallBitCheck(COB_tt_Layer* layer, unsigned short idx, unsigned short bit);
    int NavWallCutLink(COB_tt_Layer* layer, COB_tt_NavWall_* wall, COB_tt_NavLink_* link);
    COB_tt_NavLink_* NavLinkGet(COB_tt_Layer* layer, unsigned short idx);
    void NavDynWallPathCheck(COB_tt_Layer* layer, unsigned short idx);
    void NavDynWallUpdate(COB_tt_Layer* layer, unsigned short idx);
    void NavMinkowski_Sum(COB_tt_Layer* layer, unsigned short wall, unsigned short nShape, COB_tt_Vector3* shape,
                          unsigned short nPts, MTH_tt_Vector3* pts, unsigned short* outN, unsigned long* outFlags);
    void NavBuildWallInfo(COB_tt_Layer* layer, unsigned short wall, float h, SCR* scr);
    void NavPonderationSet(unsigned short layer, unsigned long v);
    int NavWallIntersection(COB_tt_NavWall_* wall, unsigned short idx, COB_tt_Vector3* a, COB_tt_Vector3* b,
                            unsigned long flags, float& ta, float& tb, COB_tt_Vector3* out);
    int NavWallIntersection(COB_tt_NavWall_* wall, unsigned short idx, COB_tt_Vector3* a, COB_tt_Vector3* b,
                            unsigned long flags);
};

extern char lbl_804A807C[0x480];       // engine heap
extern unsigned short lbl_8054DEFA;
extern unsigned short lbl_8054DEFC;
extern void* lbl_8054DF04;
extern unsigned short lbl_8054DEBC;    // wall bit-reset list count
extern unsigned short lbl_8054DEBE;    // wall bit-reset list capacity
extern unsigned short* lbl_8054DEC0;   // wall bit-reset list (u16 wall indices)

extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800404E8(void* heap, void* old, unsigned long size);   // heap realloc
extern "C" void* memset_generic(void* p, int c, unsigned long n);
extern "C" unsigned long fn_8002CCDC(void* s, long a, long b, long c);     // read u32 from the stream
extern "C" unsigned short fn_8002CC1C(void* s, long a, long b);            // read u16 from the stream
extern "C" void fn_8002CE84(void* dst, void* s, long a, long b);          // read a vector from the stream
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void fn_80010CE0(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80147718(MTH_tt_Vector3* d, const COB_tt_Pt2_* a, const COB_tt_Pt2_* b);
extern "C" void fn_8012AB60(MTH_tt_Vector3* v, float s);
extern "C" void fn_80142804(COB* self, unsigned long layerId);   // flags the path-check entries of the layer

extern unsigned long lbl_8054DBA0;     // engine start time (high word)
extern unsigned long lbl_8054DBA4;     // engine start time (low word)
extern float lbl_8054DF00;
extern "C" unsigned long long OSGetTime();
extern "C" double fn_802A67C8(unsigned long long v);
float f32_Sqrt(float x);
extern "C" void fn_8014CA58(COB* self, COB_tt_Q3_* q3, COB_tt_Q3node_* node, long depth);
extern "C" void fn_8014BE64(COB* self, COB_tt_Q3_* q3);
extern "C" void fn_8014D2E4(COB* self, COB_tt_Q3_* q3);

// Builds the Q3 tree of the COB from its K3D geometry: bounding box of all vertices (z widened by 1), one root
// leaf listing every element with all its triangles, then fn_8014CA58 splits it recursively. reset != 0 frees
// the current tree first; nothing is done when a tree exists or there is no geometry. The elapsed-time and
// sqrt calls whose results are unused are leftovers of compiled-out debug code.
// NONMATCHING: 99.5% register numbers of the two vector-copy source addresses (r6/r7 instead of r5/r6)
extern "C" void fn_8014D394(COB* self, long reset) {
    MTH_tt_Vector3 min;
    MTH_tt_Vector3 max;
    MTH_tt_Vector3 size;
    unsigned long hi = lbl_8054DBA0;
    unsigned long lo = lbl_8054DBA4;
    fn_802A67C8(OSGetTime() - (((unsigned long long)hi << 32) | lo));
    if (reset != 0) {
        self->Q3Free();
    }
    if (self->q3 == 0 && self->geom != 0) {
    // 0x7F7FFFF8: the engine's largest float (not FLT_MAX); counters are long with ushort casts, as in the target.
    min.x = 3.402822e38f;
    min.y = 3.402822e38f;
    min.z = 3.402822e38f;
    max.x = -3.402822e38f;
    max.y = -3.402822e38f;
    max.z = -3.402822e38f;
    for (unsigned short i = 0; i < ((K3D_geometric_*)self->geom)->nVtx; i++) {
        MTH_tt_Vector3* v = &((K3D_geometric_*)self->geom)->vtx[i];
        if (v->x < min.x) {
            min.x = v->x;
        }
        if (v->y < min.y) {
            min.y = v->y;
        }
        if (v->z < min.z) {
            min.z = v->z;
        }
        if (v->x > max.x) {
            max.x = v->x;
        }
        if (v->y > max.y) {
            max.y = v->y;
        }
        if (v->z > max.z) {
            max.z = v->z;
        }
    }
    lbl_8054DF00 = (max.x - min.x) * (max.y - min.y);
    f32_Sqrt(lbl_8054DF00 / 1000.0f);
    f32_Sqrt(lbl_8054DF00 / 1000.0f);
    lbl_8054DF00 = 4.0f;
    min.z -= 1.0f;
    max.z += 1.0f;
    fn_80010CE0(&size, &max, &min);
    self->geom->u32_GetNumberOfTriangles();
    self->q3 = (COB_tt_Q3_*)fn_8001CBD8(lbl_804A807C, 0xC);
    self->q3->count = 1;
    self->q3->root = (COB_tt_Q3node_*)fn_8001CBD8(lbl_804A807C, 0xC);
    self->q3->arr = (COB_tt_Q3leaf_*)fn_8001CBD8(lbl_804A807C, 0x640);
    self->q3->root->p0 = 0;
    self->q3->root->p4 = 0;
    self->q3->root->p8 = self->q3->arr;
    COB_M_VecCopy(&self->q3->arr->a, &min);
    COB_M_VecCopy(&self->q3->arr->b, &max);
    self->q3->arr->n18 = ((K3D_geometric_*)self->geom)->nElem;
    self->q3->arr->n1A = ((K3D_geometric_*)self->geom)->nElem;
    self->q3->arr->list = (unsigned short*)fn_8001CBD8(lbl_804A807C, ((K3D_geometric_*)self->geom)->nElem << 3);
    unsigned long k;
    COB_tt_Q3elem_* e = (COB_tt_Q3elem_*)self->q3->arr->list;
    for (k = 0; (unsigned short)k < ((K3D_geometric_*)self->geom)->nElem; k++) {
        e->elem = (unsigned short)k;
        e->n = ((K3D_geometric_*)self->geom)->elem[(unsigned short)k].nTri;
        if (e->n != 0) {
            e->tri = (unsigned short*)fn_8001CBD8(lbl_804A807C, ((K3D_geometric_*)self->geom)->elem[(unsigned short)k].nTri << 1);
            for (unsigned long t = 0; (unsigned short)t < ((K3D_geometric_*)self->geom)->elem[(unsigned short)k].nTri; t++) {
                e->tri[(unsigned short)t] = (unsigned short)t;
            }
        } else {
            e->tri = 0;
        }
        e++;
    }
    fn_8014CA58(self, self->q3, self->q3->root, 0);
    fn_8014BE64(self, self->q3);
    fn_8014D2E4(self, self->q3);
    }
}

// The count test before the loop is in the asm (a guarded for loop).
void COB::Q3Free() {
    if (lbl_8054DEFC != 0) {
        lbl_8054DEFA = 0;
        void* p = lbl_8054DF04;
        lbl_8054DEFC = 0;
        fn_800403C4(lbl_804A807C, p);
        lbl_8054DF04 = 0;
    }
    if (q3 != 0) {
        unsigned long i = 0;
        if (q3->count != 0) {
            for (; i < q3->count; i++) {
                fn_800403C4(lbl_804A807C, q3->arr[i].list);
            }
        }
        fn_800403C4(lbl_804A807C, q3->arr);
        if (q3->root != 0) {
            Q3_RecursiveNodeFree(q3->root);
        }
        fn_800403C4(lbl_804A807C, q3);
        q3 = 0;
    }
}

// The trailing test of the last code read (0 = end of node) has no effect; the asm keeps its cmpwi.
void Q3LoadNodes(COB_tt_Q3node_* n, COB_tt_Q3_* q, unsigned char** s) {
    unsigned long idx = fn_8002CCDC(s, 2, 0, 0);
    n->p8 = q->arr + idx;
    n->p4 = 0;
    n->p0 = 0;
    unsigned long t = fn_8002CCDC(s, 2, 0, 0);
    if (t == 1) {
        n->p4 = (COB_tt_Q3node_*)fn_8001CBD8(lbl_804A807C, 0xC);
        memset_generic(n->p4, 0, 0xC);
        Q3LoadNodes(n->p4, q, s);
        t = fn_8002CCDC(s, 2, 0, 0);
    }
    if (t == 2) {
        n->p0 = (COB_tt_Q3node_*)fn_8001CBD8(lbl_804A807C, 0xC);
        memset_generic(n->p0, 0, 0xC);
        Q3LoadNodes(n->p0, q, s);
        t = fn_8002CCDC(s, 2, 0, 0);
    }
    if (t != 0) {
        return;
    }
}

// NONMATCHING: 99.9% register of the list entry pointer (r24 instead of r23)
void COB::Q3LoadFromBuffer(unsigned char** s) {
    q3 = 0;
    long count = fn_8002CCDC(s, 2, 0, 0);
    if (count == 0) {
        return;
    }
    COB_tt_Q3_* p = (COB_tt_Q3_*)fn_8001CBD8(lbl_804A807C, 0xC);
    q3 = p;
    p->root = 0;
    q3->count = count;
    q3->arr = (COB_tt_Q3leaf_*)fn_8001CBD8(lbl_804A807C, q3->count << 5);
    for (long i = 0; i < q3->count; i++) {
        q3->arr[i].n18 = fn_8002CC1C(s, 2, 0);
        q3->arr[i].n1A = q3->arr[i].n18;
        fn_8002CE84(&q3->arr[i].b, s, 2, 0);
        fn_8002CE84(&q3->arr[i].a, s, 2, 0);
        q3->arr[i].list = (unsigned short*)fn_8001CBD8(lbl_804A807C, q3->arr[i].n18 << 2);
        for (int j = 0; j < q3->arr[i].n18; j++) {
            COB_tt_Q3pair_* e = &((COB_tt_Q3pair_*)q3->arr[i].list)[j];
            e->a = fn_8002CC1C(s, 2, 0);
            e->b = fn_8002CC1C(s, 2, 0);
            if (u8 < 0x14) {
                unsigned short c1 = fn_8002CC1C(s, 2, 0);
                for (int k = 0; k < c1; k++) {
                    fn_8002CC1C(s, 2, 0);
                }
                unsigned short c2 = fn_8002CC1C(s, 2, 0);
                for (int k = 0; k < c2; k++) {
                    fn_8002CC1C(s, 2, 0);
                }
            }
        }
    }
    q3->root = (COB_tt_Q3node_*)fn_8001CBD8(lbl_804A807C, 0xC);
    Q3LoadNodes(q3->root, q3, s);
}

// Recursive Q3 box query on the XY extent of a leaf; returns the first leaf whose list is not empty.
COB_tt_Q3leaf_* COB::NavRecursiveQ3BoxGet(COB_tt_Q3node_* node, MTH_tt_Vector3* v) {
    COB_tt_Q3leaf_* leaf = node->p8;
    if (v->x >= leaf->a.x && v->x <= leaf->b.x && v->y >= leaf->a.y && v->y <= leaf->b.y) {
        if (leaf->n18 != 0) {
            return leaf;
        }
        if (node->p4 != 0) {
            COB_tt_Q3leaf_* r = NavRecursiveQ3BoxGet(node->p4, v);
            if (r != 0) {
                return r;
            }
        }
    }
    if (node->p0 != 0) {
        COB_tt_Q3leaf_* r = NavRecursiveQ3BoxGet(node->p0, v);
        if (r != 0) {
            return r;
        }
    }
    return 0;
}

void COB::NavWallDel(COB_tt_Layer* layer, unsigned short idx) {
    COB_tt_NavWall_* w = NavWallGet(layer, idx);
    NavPathWallDel(layer->u0, idx);
    while (w->u2 != 0) {
        NavCutterDel(layer, idx, w->p10[w->u2 - 1]);
    }
    if (idx >= layer->u2) {
        unsigned long k;
        COB_tt_Dyn_* rec = (COB_tt_Dyn_*)(layer->p98 + (idx - layer->u2) * 0x304);
        for (k = 0; k < rec->u152; k++) {
            TriangleWallDel(layer, rec->p17C[k] & 0xFF, rec->p17C[k] >> 8, idx);
        }
        rec->u152 = 0;
        if (layer->u10 != 0) {
            for (k = 0; k < rec->u150; k++) {
                NavNodeDel(layer, rec->u1E4[k]);
            }
        }
        rec->u150 = 0;
    } else {
        layer->u2--;
        if (w->p1C != 0) {
            fn_800403C4(lbl_804A807C, w->p1C);
        }
        if (w->p14 != 0) {
            fn_800403C4(lbl_804A807C, w->p14);
        }
        if (w->pC != 0) {
            fn_800403C4(lbl_804A807C, w->pC);
        }
    }
    if (w->u4 != 0) {
        fn_800403C4(lbl_804A807C, w->p10);
    }
    w->u8 = 0x20;
}

void COB::NavWallDel(COB_tt_Layer* layer) {
    while (layer->u2 != 0) {
        NavWallDel(layer, (unsigned short)(layer->u2 - 1));
    }
    fn_800403C4(lbl_804A807C, layer->p94);
    layer->p94 = 0;
    layer->u4 = 0;
}

COB_tt_NavWall_* COB::NavWallGet(COB_tt_Layer* layer, unsigned short idx) {
    if (idx < layer->u2) {
        return layer->p94 + idx;
    }
    COB_tt_Dyn_* rec = (COB_tt_Dyn_*)(layer->p98 + (idx - layer->u2) * 0x304);
    return &rec->w158;
}

unsigned short COB::NavWallAdd(COB_tt_Layer* layer, unsigned short grow) {
    if (layer->u2 + 1 > layer->u4) {
        layer->u4 = (unsigned short)(layer->u4 + grow);
        if (layer->p94 != 0) {
            layer->p94 = (COB_tt_NavWall_*)fn_800404E8(lbl_804A807C, layer->p94, layer->u4 * 0x24);
        } else {
            layer->p94 = (COB_tt_NavWall_*)fn_8001CBD8(lbl_804A807C, layer->u4 * 0x24);
        }
    }
    unsigned short idx = layer->u2;
    COB_tt_NavWall_* w = layer->p94 + idx;
    memset(w, 0, 0x24);
    w->u6 = 0xFFFF;
    layer->u2++;
    return idx;
}

// Walks the path-check entry chain (global table lbl_804B2AC8, entries of 0x58 bytes) for dynamic record idx.
// Each matching entry tests its link nodes against the wall index with fn_80147A28; the flags it sets are kept in E.
// NONMATCHING: 98.5% register assignment only (logic and block layout verified)
inline COB_tt_Dyn_* COB_DynGet(COB_tt_Layer* layer, unsigned short idx) {
    return (COB_tt_Dyn_*)(layer->p98 + idx * 0x304);
}
inline void COB_TrMatrixCopy(MTH_tt_TrMatrix* d, MTH_tt_TrMatrix* s) {
    if (d != s) {
        memcpy(d, s, sizeof(MTH_tt_TrMatrix));
    }
}

inline COB_tt_PathE_* COB_PathEntryGet(unsigned short i) {
    return (COB_tt_PathE_*)(lbl_804B2AC8.p24 + i * 0x58);
}

void COB::NavDynWallPathCheck(COB_tt_Layer* layer, unsigned short idx) {
    COB_tt_Dyn_* rec = (COB_tt_Dyn_*)(layer->p98 + idx * 0x304);
    unsigned short nIdx = (unsigned short)(idx + layer->u2);
    for (unsigned short i = lbl_804B2AC8.u4; i != 0xFFFF; i = COB_PathEntryGet(i)->u14) {
        COB_tt_PathE_* E = COB_PathEntryGet(i);
        if (E->u0C == layer->u0 && E->p0 == (void*)this && E->u34 == 0 && (E->u24 & 2) != 0) {
            for (int k = (int)E->u18 - 2; k >= 0; k--) {
                unsigned short v;
                if (k == (int)E->u18 - 2) {
                    v = E->u10;
                } else {
                    v = E->p44[k];
                }
                if (v == 0xFFFF) {
                    continue;
                }
                COB_tt_NavLink_* link = NavLinkGet(layer, v);
                for (int j = 0; j < link->u4; j++) {
                    if (nIdx == link->p1C[j]) {
                        if ((E->u30 & rec->u140) != 0) {
                            E->u34 |= 0x800;
                            break;
                        }
                        if (fn_80147A28(this, layer, link, nIdx, (link->u0 == E->p40[k + 1]) ? 0x40 : 0, E->u28,
                                        E->u2C) == 0) {
                            E->u34 |= 0x20;
                            break;
                        }
                    }
                }
                if (E->u34 != 0) {
                    break;
                }
            }
        }
    }
}

extern "C" float fn_80016250(float x);                     // fabsf
void OptCosSin_0_2pi(float angle, float* c, float* s);
void MTH_Matrix44Vec3Transform(MTH_tt_Vector3* out, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* v);
void MTH_Vec3AddEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void COB_Vec3Copy(COB_tt_Vector3* d, const MTH_tt_Vector3* s);
void COB_Vec3Sub(COB_tt_Vector3* d, const COB_tt_Vector3* a, const COB_tt_Vector3* b);
float MTH_f32_Vec3SqrDistance(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_8013CCD0(COB* self, COB_tt_Layer* layer, unsigned short idx);

#define COB_CORNER(k) (((float*)w->p20)[k])

// Per-frame update of dynamic wall record idx. A record attached to a moving matrix (flag 0x1000 clear) recomputes
// its matrix relative to the COB object; a move beyond 1e-5 (squared) or an axis turn (dot < 0.9999) against the
// matrix the polygon was built with deletes the wall; with flag 0x2000 the wall is only rebuilt once the matrix
// stayed still for 5 updates. A deleted wall is rebuilt when its stamp falls in the global window
// (lbl_804B2AC8 +0x18/+0x20): the box (+0x124 min, +0x130 max) is turned into a 4- or 6-point outline (projected
// along the axis that is closest to vertical, or the silhouette of the tilted box) transformed by the matrix and
// grown by the layer radius (Minkowski sum with an 8-gon), or for an upright cylinder (flags 0x200/0x400/0x800 on
// the vertical axis) an 8-gon of half the box width.
// NONMATCHING: 98.5% register assignment only (rec in r31 instead of r28; logic and block layout verified)
void COB::NavDynWallUpdate(COB_tt_Layer* layer, unsigned short idx) {
    MTH_tt_TrMatrix inv;
    MTH_tt_TrMatrix m;
    COB_tt_Vector3 shape[8];
    COB_tt_Vector3 d;
    float c2;
    float s2;
    float c;
    float sn;
    float ay;
    float ax;
    float radius = 0.0f;
    float az;
    COB_tt_Dyn_* rec = COB_DynGet(layer, idx);
    if ((rec->u13C & 0x20) != 0) {
        return;
    }
    if ((rec->u13C & 0x1000) == 0) {
        MTH_TrMatrixInvert(&inv, (MTH_tt_TrMatrix*)fn_8006D108(p18, 1, 1));
        MTH_TrMatrixMul(&m, *(MTH_tt_TrMatrix**)rec->p120, &inv);
        long moved = 0;
        if (MTH_f32_Vec3SqrDistance(&m.t, &rec->m.t) > 0.00001f) {
            moved = 1;
        } else if (m.r[0][0] * rec->m.r[0][0] + m.r[0][1] * rec->m.r[0][1] + m.r[0][2] * rec->m.r[0][2] < 0.9999f) {
            moved = 1;
        } else if (m.r[1][0] * rec->m.r[1][0] + m.r[1][1] * rec->m.r[1][1] + m.r[1][2] * rec->m.r[1][2] < 0.9999f) {
            moved = 1;
        } else if (m.r[2][0] * rec->m.r[2][0] + m.r[2][1] * rec->m.r[2][1] + m.r[2][2] * rec->m.r[2][2] < 0.9999f) {
            moved = 1;
        }
        MTH_f32_Vec3SqrDistance(&m.t, &rec->m90.t);
        long changed = 0;
        if (MTH_f32_Vec3SqrDistance(&m.t, &rec->m90.t) > 0.00001f) {
            changed = 1;
        } else if (m.r[0][0] * rec->m90.r[0][0] + m.r[0][1] * rec->m90.r[0][1] + m.r[0][2] * rec->m90.r[0][2] < 0.9999f) {
            changed = 1;
        } else if (m.r[1][0] * rec->m90.r[1][0] + m.r[1][1] * rec->m90.r[1][1] + m.r[1][2] * rec->m90.r[1][2] < 0.9999f) {
            changed = 1;
        } else if (m.r[2][0] * rec->m90.r[2][0] + m.r[2][1] * rec->m90.r[2][1] + m.r[2][2] * rec->m90.r[2][2] < 0.9999f) {
            changed = 1;
        }
        COB_TrMatrixCopy(&rec->m, &m);
        if (changed != 0 && (rec->w158.u8 & 0x20) == 0) {
            NavWallDel(layer, (unsigned short)(idx + layer->u2));
        }
        if ((rec->u13C & 0x2000) != 0) {
            if (moved != 0) {
                rec->u156 = 0;
            } else if (rec->u156 < 10) {
                rec->u156++;
            }
            if (rec->u156 < 5) {
                return;
            }
        }
    }
    if ((rec->w158.u8 & 0x20) == 0) {
        return;
    }
    if (rec->u144 == 0xFFFFFFFF || rec->u144 < lbl_804B2AC8.u18) {
        rec->u144 = lbl_804B2AC8.u1C;
        lbl_804B2AC8.u1C++;
    }
    if (rec->u144 >= lbl_804B2AC8.u18 + lbl_804B2AC8.u20) {
        return;
    }
    rec->u144 = 0xFFFFFFFF;
    NavPonderationSet(layer->u0, 1);
    COB_tt_NavWall_* w = &rec->w158;
    memset(w, 0, 0x24);
    w->u8 = rec->u13C | 1;
    w->u6 = 0xFFFF;
    COB_TrMatrixCopy(&rec->m90, &rec->m);
    ax = rec->m90.r[0][2];
    ay = rec->m90.r[1][2];
    unsigned long cnt = 0;
    az = rec->m90.r[2][2];
    w->p20 = (char*)rec + 0x180;
        if (fn_80016250(ax) > 0.999f) {
            if ((rec->u13C & 0x200) != 0) {
                radius = rec->v130.y - rec->v124.y;
                radius *= 0.5f;
            } else {
                cnt = 4;
                if (ax > 0.0) {
                    COB_CORNER(0) = rec->v124.x;
                    COB_CORNER(1) = rec->v130.y;
                    COB_CORNER(2) = rec->v124.z;
                    COB_CORNER(3) = rec->v124.x;
                    COB_CORNER(4) = rec->v124.y;
                    COB_CORNER(5) = rec->v124.z;
                    COB_CORNER(6) = rec->v124.x;
                    COB_CORNER(7) = rec->v124.y;
                    COB_CORNER(8) = rec->v130.z;
                    COB_CORNER(9) = rec->v124.x;
                    COB_CORNER(10) = rec->v130.y;
                    COB_CORNER(11) = rec->v130.z;
                } else {
                    COB_CORNER(0) = rec->v130.x;
                    COB_CORNER(1) = rec->v124.y;
                    COB_CORNER(2) = rec->v124.z;
                    COB_CORNER(3) = rec->v130.x;
                    COB_CORNER(4) = rec->v130.y;
                    COB_CORNER(5) = rec->v124.z;
                    COB_CORNER(6) = rec->v130.x;
                    COB_CORNER(7) = rec->v130.y;
                    COB_CORNER(8) = rec->v130.z;
                    COB_CORNER(9) = rec->v130.x;
                    COB_CORNER(10) = rec->v124.y;
                    COB_CORNER(11) = rec->v130.z;
                }
            }
        } else if (fn_80016250(ay) > 0.999f) {
            if ((rec->u13C & 0x400) != 0) {
                radius = rec->v130.z - rec->v124.z;
                radius *= 0.5f;
            } else {
                cnt = 4;
                if (ay > 0.0) {
                    COB_CORNER(0) = rec->v124.x;
                    COB_CORNER(1) = rec->v124.y;
                    COB_CORNER(2) = rec->v124.z;
                    COB_CORNER(3) = rec->v130.x;
                    COB_CORNER(4) = rec->v124.y;
                    COB_CORNER(5) = rec->v124.z;
                    COB_CORNER(6) = rec->v130.x;
                    COB_CORNER(7) = rec->v124.y;
                    COB_CORNER(8) = rec->v130.z;
                    COB_CORNER(9) = rec->v124.x;
                    COB_CORNER(10) = rec->v124.y;
                    COB_CORNER(11) = rec->v130.z;
                } else {
                    COB_CORNER(0) = rec->v130.x;
                    COB_CORNER(1) = rec->v130.y;
                    COB_CORNER(2) = rec->v124.z;
                    COB_CORNER(3) = rec->v124.x;
                    COB_CORNER(4) = rec->v130.y;
                    COB_CORNER(5) = rec->v124.z;
                    COB_CORNER(6) = rec->v124.x;
                    COB_CORNER(7) = rec->v130.y;
                    COB_CORNER(8) = rec->v130.z;
                    COB_CORNER(9) = rec->v130.x;
                    COB_CORNER(10) = rec->v130.y;
                    COB_CORNER(11) = rec->v130.z;
                }
            }
        } else if (fn_80016250(az) > 0.999f) {
            if ((rec->u13C & 0x800) != 0) {
                radius = rec->v130.x - rec->v124.x;
                radius *= 0.5f;
            } else {
                cnt = 4;
                if (az > 0.0) {
                    COB_CORNER(0) = rec->v130.x;
                    COB_CORNER(1) = rec->v124.y;
                    COB_CORNER(2) = rec->v124.z;
                    COB_CORNER(3) = rec->v124.x;
                    COB_CORNER(4) = rec->v124.y;
                    COB_CORNER(5) = rec->v124.z;
                    COB_CORNER(6) = rec->v124.x;
                    COB_CORNER(7) = rec->v130.y;
                    COB_CORNER(8) = rec->v124.z;
                    COB_CORNER(9) = rec->v130.x;
                    COB_CORNER(10) = rec->v130.y;
                    COB_CORNER(11) = rec->v124.z;
                } else {
                    COB_CORNER(0) = rec->v124.x;
                    COB_CORNER(1) = rec->v124.y;
                    COB_CORNER(2) = rec->v130.z;
                    COB_CORNER(3) = rec->v130.x;
                    COB_CORNER(4) = rec->v124.y;
                    COB_CORNER(5) = rec->v130.z;
                    COB_CORNER(6) = rec->v130.x;
                    COB_CORNER(7) = rec->v130.y;
                    COB_CORNER(8) = rec->v130.z;
                    COB_CORNER(9) = rec->v124.x;
                    COB_CORNER(10) = rec->v130.y;
                    COB_CORNER(11) = rec->v130.z;
                }
            }
        } else if (fn_80016250(ax) < 0.001f) {
            cnt = 4;
            if (ay > 0.0) {
                if (az > 0.0) {
                    COB_CORNER(0) = rec->v130.x;
                    COB_CORNER(1) = rec->v130.y;
                    COB_CORNER(2) = rec->v124.z;
                    COB_CORNER(3) = rec->v130.x;
                    COB_CORNER(4) = rec->v124.y;
                    COB_CORNER(5) = rec->v130.z;
                    COB_CORNER(6) = rec->v124.x;
                    COB_CORNER(7) = rec->v124.y;
                    COB_CORNER(8) = rec->v130.z;
                    COB_CORNER(9) = rec->v124.x;
                    COB_CORNER(10) = rec->v130.y;
                    COB_CORNER(11) = rec->v124.z;
                } else {
                    COB_CORNER(0) = rec->v130.x;
                    COB_CORNER(1) = rec->v124.y;
                    COB_CORNER(2) = rec->v124.z;
                    COB_CORNER(3) = rec->v130.x;
                    COB_CORNER(4) = rec->v130.y;
                    COB_CORNER(5) = rec->v130.z;
                    COB_CORNER(6) = rec->v124.x;
                    COB_CORNER(7) = rec->v130.y;
                    COB_CORNER(8) = rec->v130.z;
                    COB_CORNER(9) = rec->v124.x;
                    COB_CORNER(10) = rec->v124.y;
                    COB_CORNER(11) = rec->v124.z;
                }
            } else if (az > 0.0) {
                COB_CORNER(0) = rec->v130.x;
                COB_CORNER(1) = rec->v130.y;
                COB_CORNER(2) = rec->v130.z;
                COB_CORNER(3) = rec->v130.x;
                COB_CORNER(4) = rec->v124.y;
                COB_CORNER(5) = rec->v124.z;
                COB_CORNER(6) = rec->v124.x;
                COB_CORNER(7) = rec->v124.y;
                COB_CORNER(8) = rec->v124.z;
                COB_CORNER(9) = rec->v124.x;
                COB_CORNER(10) = rec->v130.y;
                COB_CORNER(11) = rec->v130.z;
            } else {
                COB_CORNER(0) = rec->v130.x;
                COB_CORNER(1) = rec->v124.y;
                COB_CORNER(2) = rec->v130.z;
                COB_CORNER(3) = rec->v130.x;
                COB_CORNER(4) = rec->v130.y;
                COB_CORNER(5) = rec->v124.z;
                COB_CORNER(6) = rec->v124.x;
                COB_CORNER(7) = rec->v130.y;
                COB_CORNER(8) = rec->v124.z;
                COB_CORNER(9) = rec->v124.x;
                COB_CORNER(10) = rec->v124.y;
                COB_CORNER(11) = rec->v130.z;
            }
        } else if (fn_80016250(ay) < 0.001f) {
            cnt = 4;
            if (ax > 0.0) {
                if (az > 0.0) {
                    COB_CORNER(0) = rec->v124.x;
                    COB_CORNER(1) = rec->v130.y;
                    COB_CORNER(2) = rec->v130.z;
                    COB_CORNER(3) = rec->v130.x;
                    COB_CORNER(4) = rec->v130.y;
                    COB_CORNER(5) = rec->v124.z;
                    COB_CORNER(6) = rec->v130.x;
                    COB_CORNER(7) = rec->v124.y;
                    COB_CORNER(8) = rec->v124.z;
                    COB_CORNER(9) = rec->v124.x;
                    COB_CORNER(10) = rec->v124.y;
                    COB_CORNER(11) = rec->v130.z;
                } else {
                    COB_CORNER(0) = rec->v130.x;
                    COB_CORNER(1) = rec->v130.y;
                    COB_CORNER(2) = rec->v130.z;
                    COB_CORNER(3) = rec->v124.x;
                    COB_CORNER(4) = rec->v130.y;
                    COB_CORNER(5) = rec->v124.z;
                    COB_CORNER(6) = rec->v124.x;
                    COB_CORNER(7) = rec->v124.y;
                    COB_CORNER(8) = rec->v124.z;
                    COB_CORNER(9) = rec->v130.x;
                    COB_CORNER(10) = rec->v124.y;
                    COB_CORNER(11) = rec->v130.z;
                }
            } else if (az > 0.0) {
                COB_CORNER(0) = rec->v124.x;
                COB_CORNER(1) = rec->v130.y;
                COB_CORNER(2) = rec->v124.z;
                COB_CORNER(3) = rec->v130.x;
                COB_CORNER(4) = rec->v130.y;
                COB_CORNER(5) = rec->v130.z;
                COB_CORNER(6) = rec->v130.x;
                COB_CORNER(7) = rec->v124.y;
                COB_CORNER(8) = rec->v130.z;
                COB_CORNER(9) = rec->v124.x;
                COB_CORNER(10) = rec->v124.y;
                COB_CORNER(11) = rec->v124.z;
            } else {
                COB_CORNER(0) = rec->v130.x;
                COB_CORNER(1) = rec->v130.y;
                COB_CORNER(2) = rec->v124.z;
                COB_CORNER(3) = rec->v124.x;
                COB_CORNER(4) = rec->v130.y;
                COB_CORNER(5) = rec->v130.z;
                COB_CORNER(6) = rec->v124.x;
                COB_CORNER(7) = rec->v124.y;
                COB_CORNER(8) = rec->v130.z;
                COB_CORNER(9) = rec->v130.x;
                COB_CORNER(10) = rec->v124.y;
                COB_CORNER(11) = rec->v124.z;
            }
        } else if (fn_80016250(az) < 0.001f) {
            cnt = 4;
            if (ax > 0.0) {
                if (ay > 0.0) {
                    COB_CORNER(0) = rec->v130.x;
                    COB_CORNER(1) = rec->v124.y;
                    COB_CORNER(2) = rec->v130.z;
                    COB_CORNER(3) = rec->v124.x;
                    COB_CORNER(4) = rec->v130.y;
                    COB_CORNER(5) = rec->v130.z;
                    COB_CORNER(6) = rec->v124.x;
                    COB_CORNER(7) = rec->v130.y;
                    COB_CORNER(8) = rec->v124.z;
                    COB_CORNER(9) = rec->v130.x;
                    COB_CORNER(10) = rec->v124.y;
                    COB_CORNER(11) = rec->v124.z;
                } else {
                    COB_CORNER(0) = rec->v124.x;
                    COB_CORNER(1) = rec->v124.y;
                    COB_CORNER(2) = rec->v130.z;
                    COB_CORNER(3) = rec->v130.x;
                    COB_CORNER(4) = rec->v130.y;
                    COB_CORNER(5) = rec->v130.z;
                    COB_CORNER(6) = rec->v130.x;
                    COB_CORNER(7) = rec->v130.y;
                    COB_CORNER(8) = rec->v124.z;
                    COB_CORNER(9) = rec->v124.x;
                    COB_CORNER(10) = rec->v124.y;
                    COB_CORNER(11) = rec->v124.z;
                }
            } else if (ay > 0.0) {
                COB_CORNER(0) = rec->v130.x;
                COB_CORNER(1) = rec->v130.y;
                COB_CORNER(2) = rec->v130.z;
                COB_CORNER(3) = rec->v124.x;
                COB_CORNER(4) = rec->v124.y;
                COB_CORNER(5) = rec->v130.z;
                COB_CORNER(6) = rec->v124.x;
                COB_CORNER(7) = rec->v124.y;
                COB_CORNER(8) = rec->v124.z;
                COB_CORNER(9) = rec->v130.x;
                COB_CORNER(10) = rec->v130.y;
                COB_CORNER(11) = rec->v124.z;
            } else {
                COB_CORNER(0) = rec->v124.x;
                COB_CORNER(1) = rec->v130.y;
                COB_CORNER(2) = rec->v130.z;
                COB_CORNER(3) = rec->v130.x;
                COB_CORNER(4) = rec->v124.y;
                COB_CORNER(5) = rec->v130.z;
                COB_CORNER(6) = rec->v130.x;
                COB_CORNER(7) = rec->v124.y;
                COB_CORNER(8) = rec->v124.z;
                COB_CORNER(9) = rec->v124.x;
                COB_CORNER(10) = rec->v130.y;
                COB_CORNER(11) = rec->v124.z;
            }
        } else if (ax > 0.0f) {
            if (ay > 0.0f) {
                if (az > 0.0f) {
                    cnt = 6;
                    COB_CORNER(0) = rec->v124.x;
                    COB_CORNER(1) = rec->v124.y;
                    COB_CORNER(2) = rec->v130.z;
                    COB_CORNER(3) = rec->v124.x;
                    COB_CORNER(4) = rec->v130.y;
                    COB_CORNER(5) = rec->v130.z;
                    COB_CORNER(6) = rec->v124.x;
                    COB_CORNER(7) = rec->v130.y;
                    COB_CORNER(8) = rec->v124.z;
                    COB_CORNER(9) = rec->v130.x;
                    COB_CORNER(10) = rec->v130.y;
                    COB_CORNER(11) = rec->v124.z;
                    COB_CORNER(12) = rec->v130.x;
                    COB_CORNER(13) = rec->v124.y;
                    COB_CORNER(14) = rec->v124.z;
                    COB_CORNER(15) = rec->v130.x;
                    COB_CORNER(16) = rec->v124.y;
                    COB_CORNER(17) = rec->v130.z;
                } else {
                    cnt = 6;
                    COB_CORNER(0) = rec->v130.x;
                    COB_CORNER(1) = rec->v124.y;
                    COB_CORNER(2) = rec->v124.z;
                    COB_CORNER(3) = rec->v130.x;
                    COB_CORNER(4) = rec->v124.y;
                    COB_CORNER(5) = rec->v130.z;
                    COB_CORNER(6) = rec->v130.x;
                    COB_CORNER(7) = rec->v130.y;
                    COB_CORNER(8) = rec->v130.z;
                    COB_CORNER(9) = rec->v124.x;
                    COB_CORNER(10) = rec->v130.y;
                    COB_CORNER(11) = rec->v130.z;
                    COB_CORNER(12) = rec->v124.x;
                    COB_CORNER(13) = rec->v130.y;
                    COB_CORNER(14) = rec->v124.z;
                    COB_CORNER(15) = rec->v124.x;
                    COB_CORNER(16) = rec->v124.y;
                    COB_CORNER(17) = rec->v124.z;
                }
            } else if (az > 0.0f) {
                cnt = 6;
                COB_CORNER(0) = rec->v130.x;
                COB_CORNER(1) = rec->v130.y;
                COB_CORNER(2) = rec->v130.z;
                COB_CORNER(3) = rec->v130.x;
                COB_CORNER(4) = rec->v130.y;
                COB_CORNER(5) = rec->v124.z;
                COB_CORNER(6) = rec->v130.x;
                COB_CORNER(7) = rec->v124.y;
                COB_CORNER(8) = rec->v124.z;
                COB_CORNER(9) = rec->v124.x;
                COB_CORNER(10) = rec->v124.y;
                COB_CORNER(11) = rec->v124.z;
                COB_CORNER(12) = rec->v124.x;
                COB_CORNER(13) = rec->v124.y;
                COB_CORNER(14) = rec->v130.z;
                COB_CORNER(15) = rec->v124.x;
                COB_CORNER(16) = rec->v130.y;
                COB_CORNER(17) = rec->v130.z;
            } else {
                cnt = 6;
                COB_CORNER(0) = rec->v124.x;
                COB_CORNER(1) = rec->v124.y;
                COB_CORNER(2) = rec->v124.z;
                COB_CORNER(3) = rec->v124.x;
                COB_CORNER(4) = rec->v124.y;
                COB_CORNER(5) = rec->v130.z;
                COB_CORNER(6) = rec->v130.x;
                COB_CORNER(7) = rec->v124.y;
                COB_CORNER(8) = rec->v130.z;
                COB_CORNER(9) = rec->v130.x;
                COB_CORNER(10) = rec->v130.y;
                COB_CORNER(11) = rec->v130.z;
                COB_CORNER(12) = rec->v130.x;
                COB_CORNER(13) = rec->v130.y;
                COB_CORNER(14) = rec->v124.z;
                COB_CORNER(15) = rec->v124.x;
                COB_CORNER(16) = rec->v130.y;
                COB_CORNER(17) = rec->v124.z;
            }
        } else if (ay > 0.0f) {
            if (az > 0.0f) {
                cnt = 6;
                COB_CORNER(0) = rec->v124.x;
                COB_CORNER(1) = rec->v124.y;
                COB_CORNER(2) = rec->v124.z;
                COB_CORNER(3) = rec->v124.x;
                COB_CORNER(4) = rec->v130.y;
                COB_CORNER(5) = rec->v124.z;
                COB_CORNER(6) = rec->v130.x;
                COB_CORNER(7) = rec->v130.y;
                COB_CORNER(8) = rec->v124.z;
                COB_CORNER(9) = rec->v130.x;
                COB_CORNER(10) = rec->v130.y;
                COB_CORNER(11) = rec->v130.z;
                COB_CORNER(12) = rec->v130.x;
                COB_CORNER(13) = rec->v124.y;
                COB_CORNER(14) = rec->v130.z;
                COB_CORNER(15) = rec->v124.x;
                COB_CORNER(16) = rec->v124.y;
                COB_CORNER(17) = rec->v130.z;
            } else {
                cnt = 6;
                COB_CORNER(0) = rec->v124.x;
                COB_CORNER(1) = rec->v124.y;
                COB_CORNER(2) = rec->v124.z;
                COB_CORNER(3) = rec->v130.x;
                COB_CORNER(4) = rec->v124.y;
                COB_CORNER(5) = rec->v124.z;
                COB_CORNER(6) = rec->v130.x;
                COB_CORNER(7) = rec->v130.y;
                COB_CORNER(8) = rec->v124.z;
                COB_CORNER(9) = rec->v130.x;
                COB_CORNER(10) = rec->v130.y;
                COB_CORNER(11) = rec->v130.z;
                COB_CORNER(12) = rec->v124.x;
                COB_CORNER(13) = rec->v130.y;
                COB_CORNER(14) = rec->v130.z;
                COB_CORNER(15) = rec->v124.x;
                COB_CORNER(16) = rec->v124.y;
                COB_CORNER(17) = rec->v130.z;
            }
        } else if (az > 0.0f) {
            cnt = 6;
            COB_CORNER(0) = rec->v124.x;
            COB_CORNER(1) = rec->v124.y;
            COB_CORNER(2) = rec->v124.z;
            COB_CORNER(3) = rec->v124.x;
            COB_CORNER(4) = rec->v130.y;
            COB_CORNER(5) = rec->v124.z;
            COB_CORNER(6) = rec->v124.x;
            COB_CORNER(7) = rec->v130.y;
            COB_CORNER(8) = rec->v130.z;
            COB_CORNER(9) = rec->v130.x;
            COB_CORNER(10) = rec->v130.y;
            COB_CORNER(11) = rec->v130.z;
            COB_CORNER(12) = rec->v130.x;
            COB_CORNER(13) = rec->v124.y;
            COB_CORNER(14) = rec->v130.z;
            COB_CORNER(15) = rec->v130.x;
            COB_CORNER(16) = rec->v124.y;
            COB_CORNER(17) = rec->v124.z;
        } else {
            cnt = 6;
            COB_CORNER(0) = rec->v124.x;
            COB_CORNER(1) = rec->v130.y;
            COB_CORNER(2) = rec->v124.z;
            COB_CORNER(3) = rec->v124.x;
            COB_CORNER(4) = rec->v130.y;
            COB_CORNER(5) = rec->v130.z;
            COB_CORNER(6) = rec->v124.x;
            COB_CORNER(7) = rec->v124.y;
            COB_CORNER(8) = rec->v130.z;
            COB_CORNER(9) = rec->v130.x;
            COB_CORNER(10) = rec->v124.y;
            COB_CORNER(11) = rec->v130.z;
            COB_CORNER(12) = rec->v130.x;
            COB_CORNER(13) = rec->v124.y;
            COB_CORNER(14) = rec->v124.z;
            COB_CORNER(15) = rec->v130.x;
            COB_CORNER(16) = rec->v130.y;
            COB_CORNER(17) = rec->v124.z;
        }

    if (cnt != 0) {
        rec->u157 = cnt;
        for (unsigned short i = 0; i < cnt; i++) {
            MTH_tt_Vector3* v = (MTH_tt_Vector3*)w->p20 + i;
            MTH_Matrix44Vec3Transform(v, &rec->m90.m, v);
            MTH_Vec3AddEqual(v, &rec->m90.t);
        }
        for (unsigned short k = 0; k < 8; k++) {
            OptCosSin_0_2pi(0.7853982f * k, &c, &sn);
            shape[k].x = (short)(long)(100.0f * (c * layer->f70));
            shape[k].y = (short)(long)(100.0f * (-sn * layer->f70));
            shape[k].z = 0.0f;
        }
        NavMinkowski_Sum(layer, (unsigned short)(idx + layer->u2), 8, shape, cnt, (MTH_tt_Vector3*)w->p20, 0, 0);
    } else {
        rec->u157 = 8;
        w->u0 = 8;
        w->p1C = (char*)rec + 0x274;
        w->pC = (char*)rec + 0x208;
        w->p20 = rec->p180_pad;
        w->p18 = (char*)rec + 0x22C;
        w->p14 = (unsigned long*)((char*)rec + 0x1E0);
        for (unsigned short j = 0; j < 8; j++) {
            ((unsigned short*)w->pC)[j] = j;
            OptCosSin_0_2pi(0.7853982f * j, &c2, &s2);
            s2 = -s2;
            ((MTH_tt_Vector3*)w->p20)[j].x = c2 * radius + rec->m90.t.x;
            ((MTH_tt_Vector3*)w->p20)[j].y = s2 * radius + rec->m90.t.y;
            ((MTH_tt_Vector3*)w->p20)[j].z = rec->m90.t.z;
            COB_Vec3Copy(&((COB_tt_Vector3*)w->p1C)[j], &((MTH_tt_Vector3*)w->p20)[j]);
            ((COB_tt_Vector3*)w->p1C)[j].x = ((COB_tt_Vector3*)w->p1C)[j].x + (int)(100.0f * (c2 * layer->f70));
            ((COB_tt_Vector3*)w->p1C)[j].y = ((COB_tt_Vector3*)w->p1C)[j].y + (int)(100.0f * (s2 * layer->f70));
        }
        COB_Vec3Sub(&d, &((COB_tt_Vector3*)w->p1C)[0], &((COB_tt_Vector3*)w->p1C)[1]);
        float l2 = d.z * d.z + (float)(d.x * d.x) + (float)(d.y * d.y);
        float len = 0.0f;
        if (l2 > len) {
            register float y;
            register float l = l2;
            asm { frsqrte y, l }
            len = l * ((3.0f - y * y * l) * (y * 0.5f));
        }
        ((float*)w->p18)[0] = 0.01f * len;
        for (unsigned short e = 1; e < 8; e++) {
            ((float*)w->p18)[e] = ((float*)w->p18)[0];
        }
    }
    NavBuildWallInfo(layer, (unsigned short)(idx + layer->u2), rec->u148, rec->u14C);
    fn_8013CCD0(this, layer, idx);
}

// Squared distance between two points (MTH helper; the difference goes through fn_80010CE0).
float MTH_f32_Vec3SqrDistance(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b) {
    MTH_tt_Vector3 d;
    fn_80010CE0(&d, a, b);
    register MTH_tt_Vector3* p = &d;
    register float r;
    asm {
        psq_l f1, 0(p), 0, 0
        ps_mul f1, f1, f1
        lfs f0, 0x8(p)
        ps_madd f0, f0, f0, f1
        ps_sum0 f1, f0, f1, f1
        fmr r, f1
    }
    return r;
}

// Dynamic wall add (unnamed). Grows the record array by 0x14 (re-pointing the embedded wall/node pointers of the
// live records after the realloc and chaining the new ones into the free list), pops a free record, fills it from
// the arguments and returns its index (0xFFFF when the layer already holds more than 0x400 dynamic records).
// Flag 0x4000 implies 0x1000; with 0x1000 the record keeps the matrix (*p120) relative to the COB object.
// NONMATCHING: 99.1% register assignment only (logic verified)
extern "C" unsigned short fn_8014FBA0(COB* self, COB_tt_Layer* layer, float f, void* p120, MTH_tt_Vector3* va,
                                      MTH_tt_Vector3* vb, unsigned long a140, unsigned long flags, SCR* a14C) {
    if (layer->u6 > 0x400) {
        return 0xFFFF;
    }
    if (layer->u6 + 1 > layer->u8) {
        layer->u8 = (unsigned short)(layer->u8 + 0x14);
        if (layer->p98 != 0) {
            layer->p98 = (char*)fn_800404E8(lbl_804A807C, layer->p98, layer->u8 * 0x304);
        } else {
            layer->p98 = (char*)fn_8001CBD8(lbl_804A807C, layer->u8 * 0x304);
        }
        for (unsigned short idx = 0; idx < layer->u6; idx++) {
            COB_tt_Dyn_* rec = COB_DynGet(layer, idx);
            rec->w158.pC = (char*)rec + 0x208;
            rec->w158.p14 = (unsigned long*)((char*)rec + 0x1E0);
            rec->w158.p18 = (char*)rec + 0x22C;
            rec->w158.p20 = (char*)rec + 0x180;
            rec->w158.p1C = (char*)rec + 0x274;
            for (unsigned short j = 0; j < rec->u150; j++) {
                COB_tt_Node_* nd = (COB_tt_Node_*)self->NavNodeGet(layer, rec->u1E4[j]);
                nd->p0 = (char*)rec + 0x274 + nd->u0C * 8;
            }
        }
        for (unsigned short k = layer->u6; k < layer->u8; k++) {
            COB_DynGet(layer, k)->u152 = (unsigned short)(k + 1);
            COB_DynGet(layer, k)->u13C = 0x20;
            COB_DynGet(layer, k)->w158.u8 = 0x20;
        }
        layer->uA = layer->u6;
    }
    unsigned short head = layer->uA;
    layer->uA = COB_DynGet(layer, head)->u152;
    memset(COB_DynGet(layer, head), 0, 0x304);
    layer->u6++;
    COB_tt_Dyn_* rec = COB_DynGet(layer, head);
    MTH_M_VecCopy(&rec->v124, va);
    MTH_M_VecCopy(&rec->v130, vb);
    if ((flags & 0x4000) != 0) {
        flags |= 0x1000;
    }
    rec->p120 = p120;
    rec->u14C = a14C;
    rec->u13C = flags;
    rec->u140 = a140;
    rec->u148 = f;
    rec->u144 = -1;
    rec->w158.u8 = 0x20;
    rec->w158.u6 = 0xFFFF;
    if ((flags & 0x1000) != 0) {
        MTH_tt_TrMatrix tmp;
        MTH_TrMatrixInvert(&tmp, (MTH_tt_TrMatrix*)fn_8006D108(self->p18, 1, 1));
        MTH_TrMatrixMul((MTH_tt_TrMatrix*)rec, *(MTH_tt_TrMatrix**)p120, &tmp);
        COB_TrMatrixCopy((MTH_tt_TrMatrix*)((char*)rec + 0x90), (MTH_tt_TrMatrix*)rec);
    }
    return head;
}

// Frees a dynamic wall record (pushes it on the layer's free list). Skipped when already free (u160 & 0x20).
void COB::NavDynWallDel(COB_tt_Layer* layer, unsigned short idx) {
    COB_tt_Dyn_* rec = (COB_tt_Dyn_*)(layer->p98 + idx * 0x304);
    if ((rec->w158.u8 & 0x20) == 0) {
        NavWallDel(layer, (unsigned short)(idx + layer->u2));
    }
    if (rec->p17C != 0) {
        fn_800403C4(lbl_804A807C, rec->p17C);
    }
    rec->u152 = layer->uA;
    layer->uA = idx;
    layer->u6--;
    rec->u13C = 0x20;
    rec->w158.u8 = 0x20;
}

void COB::NavDynWallDel(COB_tt_Layer* layer) {
    for (unsigned short idx = 0; layer->u6 != 0 && idx < layer->u8; idx++) {
        COB_tt_Dyn_* rec = COB_DynGet(layer, idx);
        if ((rec->u13C & 0x20) == 0) {
            NavDynWallDel(layer, idx);
        }
    }
    fn_800403C4(lbl_804A807C, layer->p98);
    layer->p98 = 0;
    layer->u6 = 0;
    layer->u8 = 0;
    layer->uA = 0xFFFF;
}

void COB::NavDynWallInvalidate(COB_tt_Layer* layer) {
    for (unsigned short idx = 0; idx < layer->u8; idx++) {
        COB_tt_Dyn_* rec = COB_DynGet(layer, idx);
        if ((rec->u13C & 0x20) == 0 && (rec->w158.u8 & 0x20) == 0) {
            NavWallDel(layer, (unsigned short)(idx + layer->u2));
        }
    }
}

struct COB_tt_WallPt_ { short x, y; char p4[4]; };   // wall polygon point (8 bytes, s16 xy)

// Segment/segment crossing test on s16 points (a-b against c-d), inclusive at the end points.
inline __attribute__((always_inline)) int COB_SegmentCut(short* a, short* b, short* c, short* d) {
    int dx = b[0] - a[0];
    int dcx = c[0] - d[0];
    short mn, mx;
    if (dx < 0) {
        mn = b[0];
        mx = a[0];
    } else {
        mn = a[0];
        mx = b[0];
    }
    if (dcx > 0) {
        if (mx < d[0] || c[0] < mn) {
            return 0;
        }
    } else {
        if (mx < c[0] || d[0] < mn) {
            return 0;
        }
    }
    int dy = b[1] - a[1];
    int dcy = c[1] - d[1];
    if (dy < 0) {
        mn = b[1];
        mx = a[1];
    } else {
        mn = a[1];
        mx = b[1];
    }
    if (dcy > 0) {
        if (mx < d[1] || c[1] < mn) {
            return 0;
        }
    } else {
        if (mx < c[1] || d[1] < mn) {
            return 0;
        }
    }
    int denom = dy * dcx - dx * dcy;
    if (denom == 0) {
        return 0;
    }
    int ex = a[0] - c[0];
    int ey = a[1] - c[1];
    int num = dcy * ex - dcx * ey;
    if (denom > 0) {
        if (num < 0 || num > denom) {
            return 0;
        }
    } else {
        if (num > 0 || num < denom) {
            return 0;
        }
    }
    num = dx * ey - dy * ex;
    if (denom > 0) {
        if (num < 0 || num > denom) {
            return 0;
        }
    } else {
        if (num > 0 || num < denom) {
            return 0;
        }
    }
    return 1;
}

// Tests whether the link segment (two nodes) crosses any edge of the wall polygon (s16 points).
// Returns 1 on the first crossing edge, 0 when none.
// NONMATCHING: 99.0% register assignment only, y-part temporaries rotated (logic and block layout verified)
int COB::NavWallCutLink(COB_tt_Layer* layer, COB_tt_NavWall_* wall, COB_tt_NavLink_* link) {
    unsigned short i;
    short* P = *(short**)NavNodeGet(layer, link->u0);
    short* Q = *(short**)NavNodeGet(layer, link->u2);
    for (i = 0; i < wall->u0; i++) {
        short* c = &((COB_tt_WallPt_*)wall->p1C)[i].x;
        short* d = &((COB_tt_WallPt_*)wall->p1C)[(i + 1) % wall->u0].x;
        if (COB_SegmentCut(P, Q, c, d)) {
            return 1;
        }
    }
    return 0;
}

// Flag update for a dynamic wall record: m6 sets / m7 clears bit 2 of the record flags and of its wall flags;
// setting it on the wall notifies the path-check entries of the layer (fn_80142804).
extern "C" void fn_80150274(COB* self, COB_tt_Layer* layer, unsigned short idx, unsigned long m6, unsigned long m7) {
    COB_tt_Dyn_* rec = COB_DynGet(layer, idx);
    if ((m6 & ~rec->u13C & 2) != 0) {
        rec->u13C |= 2;
    } else if ((m7 & 2) != 0 && (rec->u13C & 2) != 0) {
        rec->u13C &= ~2;
    }
    if ((m6 & 2) != 0 && (rec->w158.u8 & 2) == 0) {
        rec->w158.u8 |= 2;
        fn_80142804(self, layer->u0);
    } else if ((m7 & 2) != 0 && (rec->w158.u8 & 2) != 0) {
        rec->w158.u8 &= ~2;
    }
}

// Mask update on a dynamic record: set bits m6 (unless m6 == -1), clear bits m7 (word +0x140).
extern "C" void fn_80150318(COB* self, COB_tt_Layer* layer, unsigned short idx, unsigned long m6, unsigned long m7) {
    COB_tt_Dyn_* rec = (COB_tt_Dyn_*)(layer->p98 + idx * 0x304);
    if (m6 != 0xFFFFFFFF) {
        rec->u140 |= m6;
    }
    rec->u140 &= ~m7;
}

// Segment normal of layer edge idx (points idx and idx+1), rotated 90 degrees in XY, scaled by p18[idx].
inline __attribute__((always_inline)) void COB_EdgeNormalGet(COB_tt_Layer* layer, unsigned short idx, MTH_tt_Vector3* out) {
    fn_80147718(out, &layer->p1C[(unsigned short)((idx + 1) % layer->u0)], &layer->p1C[idx]);
    float x = out->x;
    out->x = -out->y;
    out->y = x;
    out->z = 0.0f;
    fn_8012AB60(out, layer->p18[idx]);
}

extern "C" void fn_80150350(COB* self, COB_tt_Layer* layer, unsigned short idx, MTH_tt_Vector3* out) {
    COB_EdgeNormalGet(layer, idx, out);
}

// Same as fn_80150350 for the edge after idx (index (idx+1) % n).
extern "C" void fn_801503F4(COB* self, COB_tt_Layer* layer, unsigned short idx, MTH_tt_Vector3* out) {
    idx = (idx + 1) % layer->u0;
    COB_EdgeNormalGet(layer, idx, out);
}

// Clears the bit-array state of every wall queued since the last reset.
void COB::NavWallBitReset(COB_tt_Layer* layer) {
    while (lbl_8054DEBC != 0) {
        lbl_8054DEBC--;
        COB_tt_NavWall_* w = NavWallGet(layer, lbl_8054DEC0[lbl_8054DEBC]);
        w->u8 &= ~0x0C;
    }
}

// Tests and sets bit `bit` of wall idx's bit array (first use allocates the array state). Returns the wall
// when the bit was newly set, 0 when it was already set.
// NONMATCHING: 99.7% register assignment of the two list-count loads
void* COB::NavWallBitCheck(COB_tt_Layer* layer, unsigned short idx, unsigned short bit) {
    COB_tt_NavWall_* w;
    int word = bit >> 5;
    int b = bit - (word << 5);
    w = NavWallGet(layer, idx);
    if ((w->u8 & 4) != 0) {
        if ((w->p14[word] & (1 << b)) != 0) {
            return 0;
        }
    } else {
        w->u8 |= 4;
        if (lbl_8054DEBC + 1 > lbl_8054DEBE) {
            lbl_8054DEBE = (unsigned short)(lbl_8054DEBE + 0x14);
            lbl_8054DEC0 = (unsigned short*)fn_800404E8(lbl_804A807C, lbl_8054DEC0, lbl_8054DEBE * 2);
        }
        lbl_8054DEC0[lbl_8054DEBC++] = idx;
        for (unsigned short k = 0; k < (w->u0 >> 5) + 1; k++) {
            w->p14[k] = 0;
        }
    }
    w->p14[word] |= 1 << b;
    return w;
}

extern long lbl_8054DF10;              // side of the last NavWallIntersection hit (1 = denominator > 0)

// Intersection of segment a-b with edge idx of the wall polygon (vertex idx to idx+1). Only the end a is
// range-checked against the edge box (b may lie far away: ray use). On a hit (returns 1) out gets the rounded s16
// crossing point, ta its parameter along the edge and tb its parameter along a-b. flags: 1 = ignore one side,
// 0x40 = no hit at the far edge vertex, 0x100 = clip to the edge end, 0x20 = vertex hits only when the polygon
// really passes through. out->z uses the height of vertex idx on both ends of the interpolation (as the asm does).
// NONMATCHING: 98.0% register assignment only (logic and block layout verified)
int COB::NavWallIntersection(COB_tt_NavWall_* wall, unsigned short idx, COB_tt_Vector3* a, COB_tt_Vector3* b,
                             unsigned long flags, float& ta, float& tb, COB_tt_Vector3* out) {
    COB_tt_Vector3* pts = (COB_tt_Vector3*)wall->p1C;
    unsigned short n = wall->u0;
    COB_tt_Vector3* vi = &pts[idx];
    int nxt = (idx + 1) % n;
    COB_tt_Vector3* vn = &pts[nxt];
    int vix = vi->x;
    int vx = vn->x - vix;
    int dx = a->x - b->x;
    short mn, mx;
    if (vx < 0) {
        mn = vn->x;
        mx = vix;
    } else {
        mn = vix;
        mx = vn->x;
    }
    if (dx > 0) {
        if (a->x < mn) {
            return 0;
        }
    } else {
        if (mx < a->x) {
            return 0;
        }
    }
    int vy = vn->y - vi->y;
    int dy = a->y - b->y;
    if (vy < 0) {
        mn = vn->y;
        mx = vi->y;
    } else {
        mn = vi->y;
        mx = vn->y;
    }
    if (dy > 0) {
        if (a->y < mn) {
            return 0;
        }
    } else {
        if (mx < a->y) {
            return 0;
        }
    }
    int denom = vy * dx - vx * dy;
    lbl_8054DF10 = denom > 0;
    if (denom == 0) {
        return 0;
    }
    if ((flags & 1) != 0 && denom > 0) {
        return 0;
    }
    int ex = vi->x - a->x;
    int ey = vi->y - a->y;
    int u = dy * ex - dx * ey;
    if (denom > 0) {
        if (u < 0 || u > denom) {
            return 0;
        }
    } else {
        if (u > 0 || u < denom) {
            return 0;
        }
    }
    int v = vx * ey - vy * ex;
    if (v == 0) {
        return 0;
    }
    if ((flags & 0x40) != 0 && v == denom) {
        return 0;
    }
    if (denom > 0) {
        if (v < 0) {
            return 0;
        }
    } else {
        if (v > 0) {
            return 0;
        }
    }
    if ((flags & 0x100) != 0) {
        if (denom > 0) {
            if (v > denom) {
                return 0;
            }
        } else {
            if (v < denom) {
                return 0;
            }
        }
    }
    if ((flags & 0x20) != 0) {
        if (u == denom) {
            if (denom > 0) {
                return 0;
            }
            unsigned short n = wall->u0;
            COB_tt_Vector3* pts = (COB_tt_Vector3*)wall->p1C;
            unsigned short k = nxt % n;
            COB_tt_Vector3* p = &pts[k];
            COB_tt_Vector3* q = &pts[(unsigned short)((k + 1) % n)];
            if (-dx * (q->x - p->x) - dy * (q->y - p->y) > 0 && -dy * (p->x - b->x) + dx * (p->y - b->y) >= 0) {
                return 0;
            }
        } else if (u == 0) {
            if (denom > 0) {
                return 0;
            }
            unsigned short n = wall->u0;
            COB_tt_Vector3* pts = (COB_tt_Vector3*)wall->p1C;
            COB_tt_Vector3* p = &pts[idx];
            COB_tt_Vector3* m = &pts[(unsigned short)((idx + n - 1) % n)];
            if (-dx * (p->x - m->x) - dy * (p->y - m->y) < 0 && -dy * (m->x - b->x) + dx * (m->y - b->y) <= 0) {
                return 0;
            }
        }
    }
    int num = u * vx;
    int half;
    if ((num >= 0 && denom >= 0) || (num < 0 && denom < 0)) {
        half = denom / 2;
    } else {
        half = -denom / 2;
    }
    out->x = (short)(vi->x + (short)((num + half) / denom));
    num = u * vy;
    if ((num >= 0 && denom >= 0) || (num < 0 && denom < 0)) {
        half = denom / 2;
    } else {
        half = -denom / 2;
    }
    out->y = (short)(vi->y + (short)((num + half) / denom));
    float t = ((float)(vx * (out->x - vi->x)) + (float)(vy * (out->y - vi->y))) / ((float)(vx * vx) + (float)(vy * vy));
    ta = t;
    float z = vi->z;
    float r = (float)__fsel(t - 1.0f, z, (1.0f - t) * z + z * t);
    out->z = (float)__fsel(t, r, z);
    tb = ((float)(-dx * (out->x - a->x)) + (float)(-dy * (out->y - a->y))) / ((float)(dx * dx) + (float)(dy * dy));
    return 1;
}

// Tests segment a-b against edge idx of the wall polygon (vertex idx to idx+1). Returns 1 on a crossing.
// flags: 1 = ignore crossings from one side (denominator > 0), 0x80 / 0x40 = how a touch at the edge end points
// counts, 0x20 = a crossing exactly at a vertex of a-b only counts when the polygon really passes through.
// NONMATCHING: 98.6% register assignment only (logic and block layout verified)
int COB::NavWallIntersection(COB_tt_NavWall_* wall, unsigned short idx, COB_tt_Vector3* a, COB_tt_Vector3* b,
                             unsigned long flags) {
    COB_tt_Vector3* pts = (COB_tt_Vector3*)wall->p1C;
    unsigned short n = wall->u0;
    COB_tt_Vector3* vi = &pts[idx];
    int vix = vi->x;
    int nxt = (idx + 1) % n;
    COB_tt_Vector3* vn = &pts[nxt];
    int vx = vn->x - vix;
    int dx = a->x - b->x;
    short mn, mx;
    if (vx < 0) {
        mn = vn->x;
        mx = vix;
    } else {
        mn = vix;
        mx = vn->x;
    }
    if (dx > 0) {
        if (mx < b->x || a->x < mn) {
            return 0;
        }
    } else {
        if (mx < a->x || b->x < mn) {
            return 0;
        }
    }
    int viy = vi->y;
    int vy = vn->y - viy;
    int dy = a->y - b->y;
    if (vy < 0) {
        mn = vn->y;
        mx = viy;
    } else {
        mn = viy;
        mx = vn->y;
    }
    if (dy > 0) {
        if (mx < b->y || a->y < mn) {
            return 0;
        }
    } else {
        if (mx < a->y || b->y < mn) {
            return 0;
        }
    }
    int denom = vy * dx - vx * dy;
    if (denom == 0) {
        return 0;
    }
    if ((flags & 1) != 0 && denom > 0) {
        return 0;
    }
    int ex = vix - a->x;
    int ey = viy - a->y;
    int u = dy * ex - dx * ey;
    if (denom > 0) {
        if (u < 0 || u > denom) {
            return 0;
        }
    } else {
        if (u > 0 || u < denom) {
            return 0;
        }
    }
    int v = vx * ey - vy * ex;
    if ((flags & 0x80) != 0) {
        if (v == 0) {
            if (denom > 0) {
                return 0;
            }
            if (vx * dx + vy * dy > 0) {
                if (u == 0) {
                    return 0;
                }
            } else {
                if (u == denom) {
                    return 0;
                }
            }
        } else if (v == denom) {
            if (denom < 0) {
                return 0;
            }
            if (vx * dx + vy * dy < 0) {
                if (u == 0) {
                    return 0;
                }
            } else {
                if (u == denom) {
                    return 0;
                }
            }
        }
    } else {
        if (v == 0 && denom > 0) {
            return 0;
        }
        if ((flags & 0x40) != 0 && v == denom) {
            return 0;
        }
    }
    if (denom > 0) {
        if (v < 0 || v > denom) {
            return 0;
        }
    } else {
        if (v > 0 || v < denom) {
            return 0;
        }
    }
    if ((u == 0 || u == denom) && (flags & 0x20) != 0) {
        if (u != 0) {
            unsigned short k = nxt;
            COB_tt_Vector3* p = &pts[k];
            COB_tt_Vector3* q = &pts[(unsigned short)((k + 1) % n)];
            if (-dx * (q->x - p->x) - dy * (q->y - p->y) > 0 && -dy * (p->x - b->x) + dx * (p->y - b->y) >= 0) {
                return 0;
            }
        } else {
            COB_tt_Vector3* p = &pts[(unsigned short)((idx + n - 1) % n)];
            if (-dx * (vix - p->x) - dy * (viy - p->y) < 0 && -dy * (p->x - b->x) + dx * (p->y - b->y) <= 0) {
                return 0;
            }
        }
    }
    return 1;
}
