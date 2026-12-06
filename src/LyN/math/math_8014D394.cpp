// COB navigation / Q3 collision tree, engine functions 0x8014D394-0x80150FC8 (packet D0275).
// COB: +0x18 K3D object (matrix source), +0x74 COB_tt_Q3_* q3 (Q3 tree root).
// COB_tt_Q3_: long count @0, COB_tt_Q3leaf_* arr @4, COB_tt_Q3node_* root @8.
// COB_tt_Q3leaf_ (0x20 bytes): box corners @0 and @0xC, u16 n @0x18, u16 copy @0x1A, u16* list @0x1C.
// COB_tt_Layer: u0 point count, u2 wall count, u4 wall capacity, u6 active dyn records, u8 dyn capacity,
// uA dyn free-list head, float* @0x18 (per-edge), COB_tt_Pt2_* @0x1C, walls @0x94, dyn records @0x98 (stride 0x304).
#include "LyN/lyn.h"

struct COB_tt_Q3node_;
struct MTH_tt_TrMatrix { char p[0x90]; };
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
    char p20[0x94 - 0x20];
    COB_tt_NavWall_* p94;              // +0x94
    char* p98;                         // +0x98 COB_tt_Dyn_ records, stride 0x304
};
// Dynamic wall record (stride 0x304).
struct COB_tt_Dyn_ {
    char p0[0x120];
    void* p120;                        // +0x120
    MTH_tt_Vector3 v124;               // +0x124
    MTH_tt_Vector3 v130;               // +0x130
    unsigned long u13C;                // +0x13C flags (0x20 = free)
    unsigned long u140;                // +0x140
    long u144;                         // +0x144
    float u148;                        // +0x148
    unsigned long u14C;                // +0x14C
    unsigned short u150;               // +0x150 node count
    unsigned short u152;               // +0x152 tri count, or free-list next index while free
    char p154[4];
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
    unsigned short u0C;                // +0x0C
    char p0E[2];
    unsigned short u10;                // +0x10
    unsigned short u14;                // +0x14 next entry index
    unsigned short u18;                // +0x18
    char p1A[0x24 - 0x1A];
    unsigned long u24;                 // +0x24 flags (2 = active)
    char p28[4];
    unsigned long u28;                 // +0x28
    unsigned long u2C;                 // +0x2C
    unsigned long u30;                 // +0x30
    unsigned long u34;                 // +0x34 result flags (0x800, 0x20)
    unsigned short* p40;               // +0x40 u16 array
    unsigned short* p44;               // +0x44 u16 list
    char p48[0x58 - 0x48];
};
struct COB_tt_PathG_ { char p0[4]; unsigned short u4; char p6[0x24 - 6]; char* p24; };
extern COB_tt_PathG_ lbl_804B2AC8;
extern "C" int fn_80147A28(void* self, void* layer, void* link, unsigned long nIdx, unsigned long flag, unsigned long a8, unsigned long a9);

class COB {
public:
    char p0[8];
    unsigned short u8;                 // +0x08
    char p1[0x18 - 0x0A];
    void* p18;                         // +0x18 (K3D object for matrices)
    char p2[0x74 - 0x1C];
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
extern "C" void fn_80142804(COB* self, unsigned short u0, unsigned long old13C, unsigned long a, unsigned long b);

// NONMATCHING: 94.7% this and q3 reloaded per access, register assignment differs
void COB::Q3Free() {
    if (lbl_8054DEFC != 0) {
        lbl_8054DEFA = 0;
        void* p = lbl_8054DF04;
        lbl_8054DEFC = 0;
        fn_800403C4(lbl_804A807C, p);
        lbl_8054DF04 = 0;
    }
    if (q3 != 0) {
        for (unsigned long i = 0; i < q3->count; i++) {
            fn_800403C4(lbl_804A807C, q3->arr[i].list);
        }
        fn_800403C4(lbl_804A807C, q3->arr);
        if (q3->root != 0) {
            Q3_RecursiveNodeFree(q3->root);
        }
        fn_800403C4(lbl_804A807C, q3);
        q3 = 0;
    }
}

// NONMATCHING: 98.5% dead cmpwi of the last read is not reproduced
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
        fn_8002CCDC(s, 2, 0, 0);
    }
}

// NONMATCHING: 97.5% register assignment in the leaf loop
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
        unsigned long jo = 0;
        for (int j = 0; j < q3->arr[i].n18; j++) {
            unsigned short* e = (unsigned short*)((char*)q3->arr[i].list + jo);
            e[0] = fn_8002CC1C(s, 2, 0);
            e[1] = fn_8002CC1C(s, 2, 0);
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
            jo += 4;
        }
    }
    q3->root = (COB_tt_Q3node_*)fn_8001CBD8(lbl_804A807C, 0xC);
    Q3LoadNodes(q3->root, q3, s);
}

// Recursive Q3 box query on the XY extent of a leaf; returns the first leaf whose list is not empty.
// NONMATCHING: 96.4% block layout of the nested tests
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
        return NavRecursiveQ3BoxGet(node->p0, v);
    }
    return 0;
}

// NONMATCHING: 92.1% block layout and register assignment
void COB::NavWallDel(COB_tt_Layer* layer, unsigned short idx) {
    COB_tt_NavWall_* w = NavWallGet(layer, idx);
    NavPathWallDel(layer->u0, idx);
    while (w->u2 != 0) {
        NavCutterDel(layer, idx, w->p10[w->u2 - 1]);
    }
    if (idx >= layer->u2) {
        COB_tt_Dyn_* rec = (COB_tt_Dyn_*)(layer->p98 + (idx - layer->u2) * 0x304);
        unsigned long k = 0;
        unsigned long off = 0;
        for (k = 0; k < rec->u152; k++) {
            TriangleWallDel(layer, rec->p17C[off / 4] & 0xFF, rec->p17C[off / 4] >> 8, idx);
            off += 4;
        }
        rec->u152 = 0;
        if (layer->u10 != 0) {
            off = 0;
            for (k = 0; k < rec->u150; k++) {
                NavNodeDel(layer, rec->u1E4[off / 2]);
                off += 2;
            }
        }
        rec->u150 = 0;
    } else {
        layer->u2 = layer->u2 - 1;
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
// NONMATCHING: 87.8% register assignment in the entry loops
void COB::NavDynWallPathCheck(COB_tt_Layer* layer, unsigned short idx) {
    unsigned short nIdx = (unsigned short)(layer->u2 + idx);
    COB_tt_Dyn_* rec = (COB_tt_Dyn_*)(layer->p98 + idx * 0x304);
    unsigned short i = lbl_804B2AC8.u4;
    while (i != 0xFFFF) {
        COB_tt_PathE_* E = (COB_tt_PathE_*)(lbl_804B2AC8.p24 + i * 0x58);
        if (E->u0C == layer->u0 && E->p0 == (void*)this && E->u34 == 0 && (E->u24 & 2) != 0) {
            int k = (int)E->u18 - 2;
            for (; k >= 0; k--) {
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
                for (unsigned short j = 0; j < link->u4; j++) {
                    if (nIdx == link->p1C[j]) {
                        if ((E->u30 & rec->u140) != 0) {
                            E->u34 |= 0x800;
                            break;
                        }
                        unsigned long flag = (link->u0 == E->p40[k + 1]) ? 0x40 : 0;
                        if (fn_80147A28(this, layer, link, nIdx, flag, E->u28, E->u2C) == 0) {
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
        i = E->u14;
    }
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

// Dynamic wall add (unnamed). Grows the record array by 0x14, pops a free record, fills it from the arguments
// and returns its index (0xFFFF when the layer already holds 0x400 dynamic records).
// NONMATCHING: 66.6% vector copy scheduling and register assignment, memcpy guard omitted
extern "C" unsigned short fn_8014FBA0(COB* self, COB_tt_Layer* layer, float f, void* p120, MTH_tt_Vector3* va,
                                      MTH_tt_Vector3* vb, unsigned long a140, unsigned long flags, unsigned long a14C) {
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
    }
    for (unsigned long idx = 0; idx < layer->u6; idx++) {
        COB_tt_Dyn_* rec = (COB_tt_Dyn_*)(layer->p98 + (idx & 0xFFFF) * 0x304);
        rec->w158.pC = (char*)rec + 0x208;
        rec->w158.p14 = (unsigned long*)((char*)rec + 0x1E0);
        rec->w158.p18 = (char*)rec + 0x22C;
        rec->w158.p20 = (char*)rec + 0x180;
        rec->w158.p1C = (char*)rec + 0x274;
        for (unsigned long j = 0; j < rec->u150; j++) {
            COB_tt_Node_* nd = (COB_tt_Node_*)self->NavNodeGet(layer, rec->u1E4[j]);
            nd->p0 = (char*)rec + 0x274 + nd->u0C * 8;
        }
    }
    for (unsigned long k = layer->u6; k < layer->u8; k++) {
        COB_tt_Dyn_* rec = (COB_tt_Dyn_*)(layer->p98 + (k & 0xFFFF) * 0x304);
        rec->u152 = (unsigned short)(k + 1);
        rec->u13C = 0x20;
        rec->w158.u8 = 0x20;
    }
    layer->uA = layer->u6;
    unsigned short head = layer->uA;
    COB_tt_Dyn_* rec = (COB_tt_Dyn_*)(layer->p98 + head * 0x304);
    layer->uA = rec->u152;
    memset(rec, 0, 0x304);
    if ((flags & 0x4000) != 0) {
        flags |= 0x1000;
    }
    layer->u6++;
    MTH_M_VecCopy(&rec->v124, va);
    MTH_M_VecCopy(&rec->v130, vb);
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
        MTH_TrMatrixInvert((MTH_tt_TrMatrix*)&tmp, (MTH_tt_TrMatrix*)fn_8006D108(self->p18, 1, 1));
        MTH_TrMatrixMul((MTH_tt_TrMatrix*)rec, *(MTH_tt_TrMatrix**)p120, (MTH_tt_TrMatrix*)&tmp);
        memcpy((char*)rec + 0x90, rec, 0x90);
    }
    return head;
}

// Frees a dynamic wall record (pushes it on the layer's free list). Skipped when already free (u160 & 0x20).
// NONMATCHING: 97.1% epilogue ordering of the stores
void COB::NavDynWallDel(COB_tt_Layer* layer, unsigned short idx) {
    COB_tt_Dyn_* rec = (COB_tt_Dyn_*)(layer->p98 + idx * 0x304);
    if ((rec->w158.u8 & 0x20) == 0) {
        NavWallDel(layer, (unsigned short)(layer->u2 + idx));
    }
    if (rec->p17C != 0) {
        fn_800403C4(lbl_804A807C, rec->p17C);
    }
    rec->u152 = layer->uA;
    layer->uA = idx;
    layer->u6 = layer->u6 - 1;
    rec->u13C = 0x20;
    rec->w158.u8 = 0x20;
}

// NONMATCHING: 97.6% loop layout
void COB::NavDynWallDel(COB_tt_Layer* layer) {
    for (unsigned long idx = 0; layer->u6 != 0 && idx < layer->u8; idx++) {
        COB_tt_Dyn_* rec = (COB_tt_Dyn_*)(layer->p98 + (idx & 0xFFFF) * 0x304);
        if ((rec->u13C & 0x20) == 0) {
            NavDynWallDel(layer, (unsigned short)idx);
        }
    }
    fn_800403C4(lbl_804A807C, layer->p98);
    layer->p98 = 0;
    layer->u6 = 0;
    layer->u8 = 0;
    layer->uA = 0xFFFF;
}

// NONMATCHING: 97.1% loop layout
void COB::NavDynWallInvalidate(COB_tt_Layer* layer) {
    for (unsigned long idx = 0; idx < layer->u8; idx++) {
        COB_tt_Dyn_* rec = (COB_tt_Dyn_*)(layer->p98 + (idx & 0xFFFF) * 0x304);
        if ((rec->u13C & 0x20) == 0 && (rec->w158.u8 & 0x20) == 0) {
            NavWallDel(layer, (unsigned short)(idx + layer->u2));
        }
    }
}

// Tests whether the link segment (two nodes) crosses any edge of the wall polygon (s16 points).
// Returns 1 on the first crossing edge, 0 when none.
// NONMATCHING: 67.9% logic transcribed from the asm; target merges each rejected test into one shared exit (li r0,0) and compiles them differently
int COB::NavWallCutLink(COB_tt_Layer* layer, COB_tt_NavWall_* wall, COB_tt_NavLink_* link) {
    short* P = *(short**)NavNodeGet(layer, link->u0);
    short* Q = *(short**)NavNodeGet(layer, link->u2);
    short* V = (short*)wall->p1C;
    unsigned short n = wall->u0;
    for (unsigned short i = 0; i < n; i++) {
        short* Vi = V + i * 4;
        short* Vn = V + ((i + 1) % n) * 4;
        short px = P[0], py = P[1];
        short qx = Q[0], qy = Q[1];
        short vix = Vi[0], viy = Vi[1];
        short vnx = Vn[0], vny = Vn[1];

        int dxAB = qx - px;
        int dyPQ = qy - py;
        int dxVV = vix - vnx;
        int dyVV = viy - vny;

        short mnx, mxx;
        if (dxAB < 0) {
            mnx = qx;
            mxx = px;
        } else {
            mnx = px;
            mxx = qx;
        }
        if (dxVV > 0) {
            if (mxx < vnx || vix < mnx) {
                continue;
            }
        } else {
            if (mxx < vix || vnx < mnx) {
                continue;
            }
        }

        short mny, mxy;
        if (dyPQ < 0) {
            mny = qy;
            mxy = py;
        } else {
            mny = py;
            mxy = qy;
        }
        if (dyVV > 0) {
            if (mxy < vny || viy < mny) {
                continue;
            }
        } else {
            if (mxy < viy || vny < mny) {
                continue;
            }
        }

        int denom = dyPQ * dxVV - dxAB * dyVV;
        if (denom == 0) {
            continue;
        }
        int dxPVi = px - vix;
        int dyPVi = py - viy;
        int num1 = dyVV * dxPVi - dxVV * dyPVi;
        if (denom > 0) {
            if (num1 < 0 || num1 > denom) {
                continue;
            }
        } else {
            if (num1 > 0 || num1 < denom) {
                continue;
            }
        }
        int num2 = dxAB * dyPVi - dyPQ * dxPVi;
        if (denom > 0) {
            if (num2 < 0 || num2 > denom) {
                continue;
            }
        } else {
            if (num2 > 0 || num2 < denom) {
                continue;
            }
        }
        return 1;
    }
    return 0;
}

// Flag update for a dynamic wall record (bits 2 of its two flag words).
// NONMATCHING: 95.4% branch layout of the flag tests
extern "C" void fn_80150274(COB* self, COB_tt_Layer* layer, unsigned short idx, unsigned long m6, unsigned long m7) {
    COB_tt_Dyn_* rec = (COB_tt_Dyn_*)(layer->p98 + idx * 0x304);
    unsigned long old = rec->u13C;
    if (((m6 & 2) & ~old) != 0) {
        rec->u13C = old | 2;
    } else if ((m7 & 2) != 0 && (old & 2) != 0) {
        rec->u13C = old & ~2;
    }
    if ((m6 & 2) != 0 && (rec->w158.u8 & 2) == 0) {
        rec->w158.u8 |= 2;
        fn_80142804(self, layer->u0, old, m6, m7);
        return;
    }
    if ((m7 & 2) == 0) {
        return;
    }
    if ((rec->w158.u8 & 2) == 0) {
        return;
    }
    rec->w158.u8 &= ~2;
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
// NONMATCHING: 97.2% index arithmetic scheduling
extern "C" void fn_80150350(COB* self, COB_tt_Layer* layer, unsigned short idx, MTH_tt_Vector3* out) {
    int n = layer->u0;
    int nxt = idx + 1;
    COB_tt_Pt2_* pa = layer->p1C + idx;
    COB_tt_Pt2_* pb = layer->p1C + (nxt % n);
    fn_80147718(out, pb, pa);
    float x = out->x;
    out->x = -out->y;
    out->y = x;
    out->z = 0.0f;
    fn_8012AB60(out, layer->p18[idx]);
}

// Same as fn_80150350 for the edge after idx (index (idx+1) % n).
extern "C" // NONMATCHING: 97.6% register assignment
void fn_801503F4(COB* self, COB_tt_Layer* layer, unsigned short idx, MTH_tt_Vector3* out) {
    unsigned short n = layer->u0;
    unsigned short k = (unsigned short)((idx + 1) % n);
    unsigned short kn = (unsigned short)((k + 1) % n);
    COB_tt_Pt2_* pa = layer->p1C + k;
    COB_tt_Pt2_* pb = layer->p1C + kn;
    fn_80147718(out, pb, pa);
    float x = out->x;
    out->x = -out->y;
    out->y = x;
    out->z = 0.0f;
    fn_8012AB60(out, layer->p18[k]);
}

// Clears the bit-array state of every wall queued since the last reset.
// NONMATCHING: 92.5% loop layout, index reloaded
void COB::NavWallBitReset(COB_tt_Layer* layer) {
    while (lbl_8054DEBC != 0) {
        unsigned short c = lbl_8054DEBC;
        lbl_8054DEBC = c - 1;
        COB_tt_NavWall_* w = NavWallGet(layer, lbl_8054DEC0[(unsigned short)(c - 1)]);
        w->u8 &= ~0x0C;
    }
}

// Tests and sets bit `bit` of wall idx's bit array (first use allocates the array state). Returns the wall
// when the bit was newly set, 0 when it was already set.
// NONMATCHING: 92% register assignment of the word/bit split, list-count reloads and the clear loop
void* COB::NavWallBitCheck(COB_tt_Layer* layer, unsigned short idx, unsigned short bit) {
    unsigned long b = bit;
    unsigned long word = b >> 5;
    b = bit - (word << 5);
    COB_tt_NavWall_* w = NavWallGet(layer, idx);
    if ((w->u8 & 4) != 0) {
        if ((w->p14[word] & (1UL << b)) != 0) {
            return 0;
        }
    } else {
        w->u8 |= 4;
        if (lbl_8054DEBC + 1 > lbl_8054DEBE) {
            lbl_8054DEBE = (unsigned short)(lbl_8054DEBE + 0x14);
            lbl_8054DEC0 = (unsigned short*)fn_800404E8(lbl_804A807C, lbl_8054DEC0, lbl_8054DEBE * 2);
        }
        unsigned short c = lbl_8054DEBC;
        lbl_8054DEC0[c] = idx;
        lbl_8054DEBC = (unsigned short)(c + 1);
        for (unsigned short k = 0; k < (unsigned short)((w->u0 >> 5) + 1); k++) {
            w->p14[k] = 0;
        }
    }
    w->p14[word] |= 1UL << b;
    return w;
}

// Not written yet (packet D0275): fn_8014D394 (892 bytes, Q3 build from K3D geometry),
// NavDynWallUpdate (8014E0F8, 6756 bytes), NavWallIntersection (80150640, 1440 bytes) and
// NavWallIntersection (80150BE0, 1000 bytes).
