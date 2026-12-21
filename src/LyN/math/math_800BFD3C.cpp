// Engine: NET (navigation network) lookups, duplication, box tree, path building and the loader callback,
// 0x800BFD3C-0x800C1378 (packet D0283). Layout as in math_800BF154.cpp: 0x04 u32, 0x08 u16, 0x0A u16 id,
// 0x18 owner, 0x20 nodes (NET_Vec_ stride 0x34), 0x34 objs, 0x48 u32, 0x4C refs, 0x68 box tree (stride 0x2C),
// 0x6C leaves (stride 8), 0x70 box count, 0x74 leaf count, 0x7C u32.
// NET_tt_Node_ (0x34): OBJ* obj; links (NET_tt_Link_, stride 0x34); lo/hi box at 0x18/0x24; float at 0x30.
// Box (0x2C): lo, hi, child[4] (XY quadrants, -1 = none), leaf index (-1 = none).
// Search parameters: global lbl_804AED98 (0x18 bytes): a0 / a4 / a8 / ac filters, f10 best cost, a14 flag.
#include "LyN/lyn.h"

struct MTH_tt_Box { MTH_tt_Vector3 center; MTH_tt_Vector3 lo; MTH_tt_Vector3 hi; };     // 0x24

struct NET_Vec_ {                  // generic vector: data, stride, cap, count, extra
    void* data;
    unsigned long stride;
    unsigned long cap;
    unsigned long count;
    unsigned long extra;
};

struct NET_RefVec_ {               // keyed vector with a flag word
    NET_Vec_ vec;
    unsigned long flag;
};

struct NET_tt_Link_ {             // 0x34 bytes
    unsigned long rank;            // 0x00 index of the target node
    unsigned long a4;              // 0x04
    unsigned long a8;              // 0x08
    unsigned long flags;           // 0x0C (bit 0 kept by Reinit)
    MTH_tt_Vector3 v10;            // 0x10
    MTH_tt_Vector3 v1c;            // 0x1C
    char pad28[0xc];               // 0x28..0x33
};

struct NET_tt_Node_ {              // 0x34 bytes
    OBJ* obj;                      // 0x00
    NET_Vec_ links;                // 0x04 (NET_tt_Link_, stride 0x34)
    MTH_tt_Vector3 lo;             // 0x18
    MTH_tt_Vector3 hi;             // 0x24
    float f30;                     // 0x30
};

struct NET_Box_ {                  // 0x2C bytes
    MTH_tt_Vector3 lo;             // 0x00
    MTH_tt_Vector3 hi;             // 0x0C
    long child[4];                 // 0x18..0x24 (quadrants, -1 = none)
    long leaf;                     // 0x28 (index into the leaf table, -1 = none)
};

struct NET_Leaf_ {                 // 0x08 bytes
    unsigned long count;           // 0x00
    unsigned long* list;           // 0x04 node indices
};

struct NET_Search_ {               // global lbl_804AED98
    unsigned long a0;              // 0x00 (-1 = unset)
    unsigned long a4;              // 0x04
    unsigned long a8;              // 0x08 (-1 = unset)
    unsigned long ac;              // 0x0C
    float f10;                     // 0x10 best cost of the last search
    unsigned long a14;             // 0x14
};

struct NET_IdSet_ { long a; long b; };          // small id set used by the path search (8 bytes)
struct OBJ_ { char pad[0x24]; unsigned long flags; };    // flags word of an OBJ (0x24)

extern char lbl_804A807C[0x480];                         // K3D heap manager
extern void* lbl_8054DD80;                               // resource loader
extern void* lbl_8054DD84;                               // universe
extern NET_Search_ lbl_804AED98;                         // NET search parameters
extern float lbl_8054D150;                               // box leaf size threshold (set by ComputeBox)
extern float lbl_8054F0DC;                               // 0.5f
extern float lbl_8054F060;                               // 0.0f
extern float lbl_8054F158;                               // FLT_MAX
extern float lbl_8054F200;                               // -FLT_MAX
extern float lbl_8054F260;                               // 0.01f (path tolerance)
extern float lbl_8054F29C;                               // 5.0f (minimum leaf size)
extern float lbl_8054F320;                               // 0.1f (computing pass distance)
extern float lbl_8054F8F8;                               // 1000.0f (volume divisor)
extern double lbl_8054F1D0;                              // 1/3 (cube root exponent)

extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void fn_80025094(void* v, unsigned long stride, unsigned long cap, unsigned long alloc);
extern "C" void fn_80025170(void* v);                                       // count = 0
extern "C" unsigned long fn_80025230(void* v, const void* item);            // append, returns index
extern "C" void fn_80025B18(void* c, OBJ* obj, unsigned long* idx);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);      // realloc
extern "C" void fn_800403C4(void* heap, void* p);                           // free
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);               // alloc
extern "C" float fn_80016250(float f);                                      // fabs
extern "C" double fn_802B845C(double base, double exponent);                // pow
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" void fn_80010CE0(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);   // d = a - b
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);
extern "C" void fn_800C19DC(MTH_tt_Vector3* dst, MTH_tt_Vector3* src);
extern "C" void fn_8012107C(void* self, OBJ* obj, void* dup, unsigned long a);
extern "C" long fn_801216E8(void* self, long cur, unsigned long size);
extern "C" void fn_801217E8(void* self, unsigned long size);
extern "C" long fn_8003101C(void* loader, void* ref, unsigned long* size, long a, long b, long c);
extern "C" void fn_80137B4C(void* universe, void* loader, void* node, long a, long b);
extern "C" unsigned long fn_8002CCDC(long* cur, long kind, long a, long b);  // read u32 from a cursor
extern "C" void fn_8002DD9C(void* dst, long* cur, unsigned char n, const char* tag);
extern "C" void fn_8002570C(NET_IdSet_* s);                                 // set init
extern "C" void fn_8002571C(NET_IdSet_* s, unsigned long reserve);          // set reserve
extern "C" void fn_800257D8(NET_IdSet_* s, unsigned long v);                // set insert
extern "C" long fn_80025844(NET_IdSet_* s, unsigned long v);                // set contains
extern "C" void fn_80025774(NET_IdSet_* s);                                 // set destroy
extern "C" long b_TestFilterObject__3ViDFPv(void* universe, void* obj);
extern "C" MTH_tt_Vector3* pt_GetTranslation__3OBJFUl(OBJ* obj, unsigned long flag);
extern "C" void GetAABox__3OBJFP10MTH_tt_BoxUl(OBJ* obj, MTH_tt_Box* box, unsigned long flag);
extern "C" void MTH_Vec3AddEqual__FP14MTH_tt_Vector3PC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
extern "C" void MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" long MTH_b_BoxInBox__FPC10MTH_tt_BoxPC10MTH_tt_Box(const MTH_tt_Box* a, const MTH_tt_Box* b);
extern "C" long MTH_b_PointInBox__FPC10MTH_tt_BoxPC14MTH_tt_Vector3(const MTH_tt_Box* b, const MTH_tt_Vector3* p);
extern "C" void MTH_ComputeMinMaxBox__FP10MTH_tt_BoxP10MTH_tt_Box(MTH_tt_Box* acc, const MTH_tt_Box* b);
extern "C" void* fn_80076DE4(void* universe, void* table, unsigned short type, unsigned long index);

class NET {
public:
    virtual ~NET();                                             // slot 0 (0x08)
    virtual void po_slot01(); virtual void po_slot02(); virtual void po_slot03(); virtual void po_slot04();
    virtual void po_slot05(); virtual void po_slot06(); virtual void po_slot07(); virtual void po_slot08();
    virtual void po_slot09(); virtual void po_slot10(); virtual void po_slot11(); virtual void po_slot12();
    virtual void po_slot13(); virtual void po_slot14(); virtual void po_slot15(); virtual void po_slot16();
    virtual void po_slot17(); virtual void po_slot18(); virtual void po_slot19(); virtual void po_slot20();
    virtual void po_slot21(); virtual void po_slot22(); virtual void po_slot23(); virtual void po_slot24();
    virtual NET* po_GetNewInstance(OBJ* obj, MDF* mdf);         // slot 25 (0x6C)
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }

    static NET* spo_GetNewNETInstance(OBJ* obj, MDF* mdf);
    unsigned long u32_SearchObj(OBJ* obj);
    unsigned long u32_AddObj(OBJ* obj);
    NET_tt_Link_* pt_AddLink(unsigned long elem, unsigned long rank);
    NET_tt_Link_* pt_SearchLinkNodeNode(unsigned long a, unsigned long b);
    NET_tt_Link_* pt_SearchLinkObjObj(OBJ* a, OBJ* b);
    void AddLinkedObjObj(OBJ* a, OBJ* b, unsigned long w);
    void DestroyNet();
    void DestroyBox();
    void AddBox(MTH_tt_Box* box);
    void AddBoxLeaf(unsigned long box);
    void ShortResetParams();
    void ChangeReference(OBJ* a, OBJ* b);
    NET* po_Duplicate(OBJ* obj, unsigned long a, MDF* mdf);
    void ComputingPass();
    void AfterLoading();
    void AddPathNode(OBJ* obj, MTH_tt_Box* box);
    unsigned long u32_NearestNodeOfPos(MTH_tt_Vector3* pos);
    int IsLinkOk(NET_tt_Link_* link);
    long Load(OBJ* obj, unsigned long id, void** out);

    NET_tt_Node_* Elem(unsigned long i) {
        return (NET_tt_Node_*)((char*)nodes.data + i * nodes.stride);
    }

    unsigned long w04;             // 0x04
    unsigned short u08;            // 0x08
    unsigned short u0a;            // 0x0A (5 after the constructor)
    char pad0c[0xc];               // 0x0C..0x17
    void* desc;                    // 0x18 (owner OBJ)
    char pad1c[4];                 // 0x1C..0x1F
    NET_Vec_ nodes;                // 0x20
    NET_Vec_ objs;                 // 0x34
    unsigned long m48;             // 0x48
    NET_RefVec_ refs;              // 0x4C
    char pad64[4];                 // 0x64..0x67
    NET_Box_* boxes;               // 0x68
    NET_Leaf_* leaves;             // 0x6C
    unsigned long nBoxes;          // 0x70
    unsigned long nLeaves;         // 0x74
    unsigned long m78, m7c;        // 0x78, 0x7C
};

// d = a - b with paired-single ops (the inline PSVECSubtract of the SDK)
#define NET_M_VecSub(d, a, b) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _a = (a); register const MTH_tt_Vector3* _b = (b); asm { psq_l f1, 0(_a), 0, 0; psq_l f0, 0(_b), 0, 0; ps_sub f0, f1, f0; psq_st f0, 0(_d), 0, 0; psq_l f1, 8(_a), 1, 0; psq_l f0, 8(_b), 1, 0; ps_sub f0, f1, f0; psq_st f0, 8(_d), 1, 0 } }

typedef NET* (*NET_LoadCb)(void*);
extern "C" long fn_800312A4(unsigned long id, void** out, NET_LoadCb cb, void* obj, long z);

// ---- 0x800BFD3C: node of obj a, then the link node-to-node (0 when either object is not a node)
NET_tt_Link_* NET::pt_SearchLinkObjObj(OBJ* a, OBJ* b) {
    unsigned long i = u32_SearchObj(a);
    if (i == 0xFFFFFFFF) {
        return 0;
    }
    unsigned long j = u32_SearchObj(b);
    if (j == 0xFFFFFFFF) {
        return 0;
    }
    return pt_SearchLinkNodeNode(i, j);
}

// ---- 0x800BFDB4: duplicates the graph into a new NET of the same class (virtual factory at slot 25)
NET* NET::po_Duplicate(OBJ* obj, unsigned long a, MDF* mdf) {
    NET* dup = po_GetNewInstance(obj, mdf);
    dup->m48 = m48;
    for (unsigned long i = 0; i < nodes.count; i++) {
        unsigned long j;
        NET_tt_Node_* node = Elem(i);
        unsigned long ni = dup->u32_AddObj(node->obj);
        for (j = 0; j < node->links.count; j++) {
            NET_tt_Link_* l = (NET_tt_Link_*)((char*)node->links.data + j * node->links.stride);
            NET_tt_Link_* nl = dup->pt_AddLink(ni, l->rank);
            memcpy(nl, l, 0x34);
        }
    }
    fn_8012107C(this, obj, dup, a);
    return dup;
}

// ---- 0x800BFE98: every node that refers to obj a now refers to obj b
void NET::ChangeReference(OBJ* a, OBJ* b) {
    for (unsigned long i = 0; i < nodes.count; i++) {
        NET_tt_Node_* n = Elem(i);
        if (n->obj == a) {
            n->obj = b;
        }
    }
}

// ---- 0x800BFED0: frees the box tree and the leaf lists
void NET::DestroyBox() {
    for (unsigned long i = 0; i < nLeaves; i++) {
        fn_800403C4(lbl_804A807C, leaves[i].list);
    }
    if (boxes != 0) {
        fn_800403C4(lbl_804A807C, boxes);
    }
    if (leaves != 0) {
        fn_800403C4(lbl_804A807C, leaves);
    }
    boxes = 0;
    leaves = 0;
    nLeaves = 0;
    nBoxes = 0;
}

// ---- 0x800BFF74: appends a box (lo/hi copied from box) with no children and no leaf
void NET::AddBox(MTH_tt_Box* box) {
    boxes = (NET_Box_*)fn_800404E8(lbl_804A807C, boxes, (nBoxes + 1) * 0x2c);
    boxes[nBoxes].child[0] = -1;
    boxes[nBoxes].child[1] = -1;
    boxes[nBoxes].child[2] = -1;
    boxes[nBoxes].child[3] = -1;
    boxes[nBoxes].leaf = -1;
    MTH_M_VecCopy(&boxes[nBoxes].lo, &box->lo);
    MTH_M_VecCopy(&boxes[nBoxes].hi, &box->hi);
    nBoxes = nBoxes + 1;
}

// ---- 0x800C0068: adds box 'box' to the leaf table and lists every node whose box lies inside it
void NET::AddBoxLeaf(unsigned long box) {
    leaves = (NET_Leaf_*)fn_800404E8(lbl_804A807C, leaves, (nLeaves + 1) * 8);
    leaves[nLeaves].count = 0;
    leaves[nLeaves].list = 0;

    MTH_tt_Box ob;
    MTH_tt_Box eb;
    MTH_M_VecCopy(&eb.lo, &boxes[box].lo);
    MTH_M_VecCopy(&eb.hi, &boxes[box].hi);
    boxes[box].leaf = -1;

    for (unsigned long i = 0; i < nodes.count; i++) {
        OBJ* obj = Elem(i)->obj;
        if (obj == 0) {
            continue;
        }
        GetAABox__3OBJFP10MTH_tt_BoxUl(obj, &ob, 0);
        MTH_Vec3AddEqual__FP14MTH_tt_Vector3PC14MTH_tt_Vector3(&ob.lo, pt_GetTranslation__3OBJFUl(obj, 1));
        MTH_Vec3AddEqual__FP14MTH_tt_Vector3PC14MTH_tt_Vector3(&ob.hi, pt_GetTranslation__3OBJFUl(obj, 1));
        if (MTH_b_BoxInBox__FPC10MTH_tt_BoxPC10MTH_tt_Box(&ob, &eb)) {
            boxes[box].leaf = (long)nLeaves;
            leaves[nLeaves].list = (unsigned long*)fn_800404E8(lbl_804A807C, leaves[nLeaves].list, (leaves[nLeaves].count + 1) * 4);
            leaves[nLeaves].list[leaves[nLeaves].count] = i;
            leaves[nLeaves].count++;
        }
    }
    nLeaves = nLeaves + 1;
}

// ---- 0x800C0230: splits box idx into four XY quadrants until the box is thinner than lbl_8054D150
// paired-single vector copy through a compiler-chosen register (MTH_M_VecCopy pins f0)
#define NET_M_VecCopyR(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _t; asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0 } }
// NONMATCHING: 99.6% last child copy: r5/r6 swapped between &cb.hi and the box pointer (logic verified)
extern "C" void fn_800C0230(NET* self, unsigned long idx) {
    NET_Box_* b = &self->boxes[idx];
    if (fn_80016250(b->lo.x - b->hi.x) < lbl_8054D150 || fn_80016250(b->lo.y - b->hi.y) < lbl_8054D150 ||
        fn_80016250(b->lo.z - b->hi.z) < lbl_8054D150) {
        self->AddBoxLeaf(idx);
    } else {
        MTH_tt_Box cb;
        NET_M_VecCopyR(&cb.lo, &b->lo);                  // child 0: low x, low y
        cb.hi.x = 0.5f * (b->lo.x + b->hi.x);
        cb.hi.y = 0.5f * (b->lo.y + b->hi.y);
        cb.hi.z = b->hi.z;
        self->AddBox(&cb);
        self->boxes[idx].child[0] = (long)self->nBoxes - 1;
        fn_800C0230(self, self->nBoxes - 1);

        b = &self->boxes[idx];
        cb.lo.x = 0.5f * (self->boxes[idx].lo.x + self->boxes[idx].hi.x);   // child 1: high x, low y
        cb.lo.y = b->lo.y;
        cb.hi.x = b->hi.x;
        cb.hi.y = 0.5f * (b->lo.y + b->hi.y);
        self->AddBox(&cb);
        self->boxes[idx].child[1] = (long)self->nBoxes - 1;
        fn_800C0230(self, self->nBoxes - 1);

        b = &self->boxes[idx];
        cb.lo.x = b->lo.x;                // child 2: low x, high y
        cb.lo.y = 0.5f * (b->lo.y + b->hi.y);
        cb.hi.x = 0.5f * (b->lo.x + b->hi.x);
        cb.hi.y = b->hi.y;
        self->AddBox(&cb);
        self->boxes[idx].child[2] = (long)self->nBoxes - 1;
        fn_800C0230(self, self->nBoxes - 1);

        b = &self->boxes[idx];
        cb.lo.x = 0.5f * (b->lo.x + b->hi.x);   // child 3: high x, high y
        cb.lo.y = 0.5f * (b->lo.y + b->hi.y);
        NET_M_VecCopyR(&cb.hi, &b->hi);
        self->AddBox(&cb);
        self->boxes[idx].child[3] = (long)self->nBoxes - 1;
        fn_800C0230(self, self->nBoxes - 1);
    }
}

// ---- 0x800C04AC: rebuilds the box tree over all nodes and derives the leaf size from the volume
extern "C" void fn_800C04AC(NET* self) {
    MTH_tt_Box ob;
    MTH_tt_Box acc;
    unsigned long i;
    OBJ* obj;
    unsigned long found;
    self->DestroyBox();
    if (self->nodes.count == 0) {
        return;
    }
    found = 0;
    fn_80017540(&acc.lo, lbl_8054F158, lbl_8054F158, lbl_8054F158);
    fn_80017540(&acc.hi, lbl_8054F200, lbl_8054F200, lbl_8054F200);
    for (i = 0; i < self->nodes.count; i++) {
        obj = self->Elem(i)->obj;
        if (obj == 0) {
            continue;
        }
        found = 1;
        GetAABox__3OBJFP10MTH_tt_BoxUl(obj, &ob, 0);
        MTH_Vec3AddEqual__FP14MTH_tt_Vector3PC14MTH_tt_Vector3(&ob.lo, pt_GetTranslation__3OBJFUl(obj, 1));
        MTH_Vec3AddEqual__FP14MTH_tt_Vector3PC14MTH_tt_Vector3(&ob.hi, pt_GetTranslation__3OBJFUl(obj, 1));
        MTH_ComputeMinMaxBox__FP10MTH_tt_BoxP10MTH_tt_Box(&acc, &ob);
    }
    if (found == 0) {
        return;
    }
    float vol = fn_80016250(acc.lo.x - acc.hi.x);
    vol *= fn_80016250(acc.lo.y - acc.hi.y);
    vol *= fn_80016250(acc.lo.z - acc.hi.z);
    vol /= lbl_8054F8F8;
    float t = (float)fn_802B845C((double)vol, lbl_8054F1D0);
    lbl_8054D150 = t;
    if (t < lbl_8054F29C) {
        lbl_8054D150 = lbl_8054F29C;
    }
    self->AddBox(&acc);
    fn_800C0230(self, 0);
}

// ---- 0x800C0634: index of the leaf node whose box contains pt (searching the box tree), or -1
// NONMATCHING: 98.7% saved registers: the target keeps idx*0x2c in r31, pt in r30, self in r29 (logic verified)
extern "C" long fn_800C0634(NET* self, MTH_tt_Vector3* pt, unsigned long idx) {
    MTH_tt_Box ob;
    if (self->boxes == 0) {
        return -1;
    }
    if (idx == 0xFFFFFFFF) {
        return -1;
    }
    NET_Box_* b = &self->boxes[idx];
    unsigned long leaf = b->leaf;
    if (leaf != 0xFFFFFFFF) {
        NET_Leaf_* lf = &self->leaves[leaf];
        for (unsigned long k = 0; k < lf->count; k++) {
            NET_tt_Node_* node = self->Elem(lf->list[k]);
            if (node == 0) {
                continue;
            }
            OBJ* obj = node->obj;
            if (obj == 0) {
                continue;
            }
            GetAABox__3OBJFP10MTH_tt_BoxUl(obj, &ob, 0);
            MTH_Vec3AddEqual__FP14MTH_tt_Vector3PC14MTH_tt_Vector3(&ob.lo, pt_GetTranslation__3OBJFUl(obj, 1));
            MTH_Vec3AddEqual__FP14MTH_tt_Vector3PC14MTH_tt_Vector3(&ob.hi, pt_GetTranslation__3OBJFUl(obj, 1));
            if (MTH_b_PointInBox__FPC10MTH_tt_BoxPC14MTH_tt_Vector3(&ob, pt)) {
                return (long)lf->list[k];
            }
        }
        return -1;
    }
    MTH_M_VecCopy(&ob.lo, &b->lo);
    MTH_M_VecCopy(&ob.hi, &b->hi);
    if (MTH_b_PointInBox__FPC10MTH_tt_BoxPC14MTH_tt_Vector3(&ob, pt) == 0) {
        return -1;
    }
    unsigned long r = fn_800C0634(self, pt, (unsigned long)self->boxes[idx].child[0]);
    if (r != 0xFFFFFFFF) {
        return r;
    }
    r = fn_800C0634(self, pt, (unsigned long)self->boxes[idx].child[1]);
    if (r != 0xFFFFFFFF) {
        return r;
    }
    r = fn_800C0634(self, pt, (unsigned long)self->boxes[idx].child[2]);
    if (r != 0xFFFFFFFF) {
        return r;
    }
    r = fn_800C0634(self, pt, (unsigned long)self->boxes[idx].child[3]);
    if (r != 0xFFFFFFFF) {
        return r;
    }
    return -1;
}

// ---- 0x800C0850: 1 when the link passes the search filters and its target node is accepted
int NET::IsLinkOk(NET_tt_Link_* link) {
    unsigned long a4 = link->a4;
    if (a4 != 0 && lbl_804AED98.a0 != 0xFFFFFFFF && (a4 & lbl_804AED98.a0) == 0) {
        return 0;
    }
    if ((a4 & lbl_804AED98.a4) != 0) {
        return 0;
    }
    NET_tt_Node_* node = Elem(link->rank);
    if (node != 0) {
        OBJ* obj = node->obj;
        if (obj != 0) {
            if (b_TestFilterObject__3ViDFPv(lbl_8054DD84, obj) == 0) {
                return 0;
            }
        }
    }
    return 1;
}

// ---- 0x800C0904: loader callback: reads one NET record from the resource and returns the new instance
// NONMATCHING: 99.3% callee-saved registers: inst and node are swapped (target inst r31, node r26) (logic verified)
extern "C" NET* fn_800C0904(void* ref) {
    long cur;
    unsigned long size;
    unsigned long i;
    unsigned long j;
    unsigned long n;
    unsigned long nl;
    NET* inst;
    NET_tt_Node_* node;
    cur = fn_8003101C(lbl_8054DD80, ref, &size, 0, 0, -1);
    if (cur == 0) {
        return 0;
    }
    inst = NET::spo_GetNewNETInstance((OBJ*)*(void**)((char*)ref + 8), 0);
    cur = fn_801216E8(inst, cur, *(unsigned long*)((char*)ref + 4));
    if (cur == 0) {
        delete inst;
        return 0;
    }
    n = fn_8002CCDC(&cur, 2, 0, 0);
    fn_80025094(&inst->nodes, 0x34, n, 1);
    inst->nodes.count = n;
    for (i = 0; i < n; i++) {
        node = inst->Elem(i);
        node->obj = (OBJ*)fn_8002CCDC(&cur, 2, 0, 0);
        nl = fn_8002CCDC(&cur, 2, 0, 0);
        fn_80025094(&node->links, 0x34, nl, 1);
        node->links.count = nl;
        for (j = 0; j < nl; j++) {
            NET_tt_Link_* l = (NET_tt_Link_*)((char*)node->links.data + j * node->links.stride);
            l->rank = fn_8002CCDC(&cur, 2, 0, 0);
            unsigned long a = fn_8002CCDC(&cur, 2, 0, 0);
            l->a8 = a;
            l->a4 = a;
        }
    }
    inst->m48 = fn_8002CCDC(&cur, 2, 0, 0);
    fn_8002CCDC(&cur, 2, 0, 0);                       // a u32 of the record that is skipped
    if (inst->u08 != 0) {
        inst->m7c = fn_8002CCDC(&cur, 2, 0, 0);
    }
    if (inst->u08 > 1) {
        fn_8002DD9C(0, &cur, 1, 0);
    }
    fn_801217E8(inst, *(unsigned long*)((char*)ref + 4));
    return inst;
}

// ---- 0x800C0B20: starts the asynchronous load of a NET resource (callback fn_800C0904)
long NET::Load(OBJ* obj, unsigned long id, void** out) {
    fn_800312A4(id, out, fn_800C0904, obj, 0);
    return 1;
}

// ---- 0x800C0B60: registers every node object in the reference table after the load
void NET::AfterLoading() {
    if (nodes.count == 0) {
        return;
    }
    for (unsigned long i = 0; i < nodes.count; i++) {
        NET_tt_Node_* node = Elem(i);
        fn_80137B4C(lbl_8054DD84, lbl_8054DD80, node, 0, 0);
        if (node->obj != 0) {
            fn_80025B18(&refs, node->obj, &i);
        }
    }
}

// ---- 0x800C0BF8: links the NETs of the same group in the universe whose nodes lie within 0.1 of each other
// Note: the original reuses one index for the zone loop and both phase loops (the zone index is clobbered by
// the phase loops: after a matching NET the zone scan resumes from the other NET's node count).
// NONMATCHING: 97.7% zone index / iterator / &d register permutation (target: &d r29, j r28, i r27, k r24) and `mr r26,r3` placed before the null test; the 0.1f tolerance is a literal (hoisted after i = 0 like the target); declaration-order search found nothing
void NET::ComputingPass() {
    unsigned long i;
    unsigned long j;
    unsigned long k;
    MTH_tt_Vector3 d;
    NET* other;
    void* zone;
    if (m48 != 0) {
        if ((w04 & 0x40) == 0) {
            for (i = 0; i < *(unsigned long*)((char*)lbl_8054DD84 + 0x10); i++) {
                zone = ((void**)((char*)lbl_8054DD84 + 0x18))[i];
                if (zone == 0) {
                    continue;
                }
                k = 0;
                for (;;) {
                    other = (NET*)fn_80076DE4(lbl_8054DD84, (char*)zone + 0x18, 5, k++);
                    if (other == 0) {
                        break;
                    }
                    if (other->m48 != m48) {
                        continue;
                    }
                    // Phase A: copy every link of this NET into the other one (flags and a4 kept).
                    for (i = 0; i < nodes.count; i++) {
                        NET_tt_Node_* ni = Elem(i);
                        for (unsigned long m = 0; m < ni->links.count; m++) {
                            NET_tt_Link_* l = (NET_tt_Link_*)((char*)ni->links.data + m * ni->links.stride);
                            NET_tt_Node_* tn = Elem(l->rank);
                            other->AddLinkedObjObj(ni->obj, tn->obj, 0);
                            NET_tt_Link_* nl = other->pt_SearchLinkObjObj(ni->obj, tn->obj);
                            nl->a4 = l->a4;
                            nl->flags = l->flags;
                        }
                    }
                    // Phase B: nodes of the other NET closer than 0.1 are linked both ways.
                    for (i = 0; i < other->nodes.count; i++) {
                        NET_tt_Node_* oi = other->Elem(i);
                        if (oi->obj == 0) {
                            continue;
                        }
                        for (j = i + 1; j < other->nodes.count; j++) {
                            OBJ* oj = other->Elem(j)->obj;
                            if (oj == 0) {
                                continue;
                            }
                            MTH_tt_Vector3* pj = pt_GetTranslation__3OBJFUl(oj, 1);
                            MTH_tt_Vector3* pi = pt_GetTranslation__3OBJFUl(oi->obj, 1);
                            NET_M_VecSub(&d, pi, pj);
                            if (PSVECMag(&d) < 0.1f) {
                                if (other->pt_SearchLinkNodeNode(i, j) == 0) {
                                    NET_tt_Link_* l = other->pt_AddLink(i, j);
                                    l->flags |= 1;
                                }
                                if (other->pt_SearchLinkNodeNode(j, i) == 0) {
                                    NET_tt_Link_* l = other->pt_AddLink(j, i);
                                    l->flags |= 1;
                                }
                            }
                        }
                    }
                }
            }
        } else {
            DestroyNet();
        }
    }
}

// ---- 0x800C0E78: adds a path node for obj with its box, linking it to every node whose box touches it
// (boxes overlap within 0.01 and fewer than 2 or more than 3 faces coincide; the tolerance is a literal, so it is
// hoisted into the loop preheader after j = 0 like the target)
void NET::AddPathNode(OBJ* obj, MTH_tt_Box* box) {
    NET_tt_Node_* nj;
    long cnt;
    long ok;
    NET_tt_Node_* node;
    unsigned long j;
    unsigned long idx;
    MTH_tt_Vector3 t2;
    MTH_tt_Vector3 t1;
    MTH_tt_Vector3 t4;
    MTH_tt_Vector3 t3;
    idx = u32_SearchObj(obj);
    if (idx == 0xFFFFFFFF) {
        idx = u32_AddObj(obj);
    }
    node = Elem(idx);
    NET_M_VecCopyR(&node->lo, &box->lo);
    NET_M_VecCopyR(&node->hi, &box->hi);
    MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&t1, &box->lo, pt_GetTranslation__3OBJFUl(obj, 1));
    MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&t2, &box->hi, pt_GetTranslation__3OBJFUl(obj, 1));
    for (j = 0; j < nodes.count; j++) {
        if (j == idx) {
            continue;
        }
        nj = Elem(j);
        MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&t3, &nj->lo, pt_GetTranslation__3OBJFUl(nj->obj, 1));
        MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&t4, &nj->hi, pt_GetTranslation__3OBJFUl(nj->obj, 1));
        if (t3.x > 0.01f + t2.x || t4.x < t1.x - 0.01f || t3.y > 0.01f + t2.y || t4.y < t1.y - 0.01f ||
            t3.z > 0.01f + t2.z || t4.z < t1.z - 0.01f) {
            ok = 0;
        } else {
            cnt = 0;
            if (fn_80016250(t3.x - t2.x) < 0.01f) cnt++;
            if (fn_80016250(t3.y - t2.y) < 0.01f) cnt++;
            if (fn_80016250(t3.z - t2.z) < 0.01f) cnt++;
            if (fn_80016250(t4.x - t1.x) < 0.01f) cnt++;
            if (fn_80016250(t4.y - t1.y) < 0.01f) cnt++;
            if (fn_80016250(t4.z - t1.z) < 0.01f) cnt++;
            ok = (unsigned long)(cnt - 2) > 1;
        }
        if (ok) {
            NET_tt_Link_* l = pt_AddLink(idx, j);
            l->flags |= 1;
            l = pt_AddLink(j, idx);
            l->flags |= 1;
        }
    }
}

// ---- 0x800C1134: index of the node nearest to pos (squared distance), among the nodes the filter accepts
// The squared length is the paired-single sum order of PSVECSquareMag, (z*z + x*x) + y*y; the asm operands are
// declared at function scope first (declaration order decides the saved registers of idx, i and the hoisted &d).
unsigned long NET::u32_NearestNodeOfPos(MTH_tt_Vector3* pos) {
    register const MTH_tt_Vector3* _v;
    register float _z;
    register float _p;
    MTH_tt_Vector3 d;
    unsigned long i;
    unsigned long idx = 0xFFFFFFFF;
    float best = 3.40282205e38f;
    float dist;
    for (i = 0; i < nodes.count; i++) {
        NET_tt_Node_* n = Elem(i);
        if (n->obj == 0) {
            continue;
        }
        if (b_TestFilterObject__3ViDFPv(lbl_8054DD84, n->obj) == 0) {
            continue;
        }
        fn_80010CE0(&d, pt_GetTranslation__3OBJFUl(n->obj, 1), pos);
        _v = &d;
        asm { psq_l f1, 0(_v), 0, 0; lfs _z, 8(_v); ps_mul f1, f1, f1; ps_madd _z, _z, _z, f1; ps_sum0 _p, _z, f1, f1 }
        dist = _p;
        if (dist < best) {
            idx = i;
            best = dist;
        }
    }
    return idx;
}

// ---- 0x800C120C: resets the search filters (a0 = -1, the others 0; f10 is kept)
void NET::ShortResetParams() {
    lbl_804AED98.a0 = 0xFFFFFFFF;
    lbl_804AED98.a4 = 0;
    lbl_804AED98.a8 = 0;
    lbl_804AED98.ac = 0;
    lbl_804AED98.a14 = 0;
}

// ---- 0x800C1234: best cost of the last search
extern "C" float fn_800C1234(NET* self) {
    return lbl_804AED98.f10;
}

// ---- 0x800C1244: sets one search parameter (0 = a0, 1 = a4, 3 = a8, 2 = ac, 4 = a14)
extern "C" void fn_800C1244(NET* self, unsigned long which, long value) {
    switch (which) {
    case 0:
        lbl_804AED98.a0 = value;
        break;
    case 1:
        lbl_804AED98.a4 = value;
        break;
    case 3:
        lbl_804AED98.a8 = value;
        break;
    case 2:
        lbl_804AED98.ac = value;
        break;
    case 4:
        lbl_804AED98.a14 = value;
        break;
    }
}

// ---- 0x800C12BC: 1 when node elem passes the search filters (flag != 0 also appends it to objs)
extern "C" long fn_800C12BC(NET* self, unsigned long elem, long flag) {
    unsigned long e = elem;
    if (lbl_804AED98.a8 == 0) {
        return 0;
    }
    OBJ* obj = self->Elem(elem)->obj;
    if (obj == 0) {
        return 0;
    }
    unsigned long fl = ((OBJ_*)obj)->flags;
    long ok = 1;
    if ((fl & lbl_804AED98.ac) != 0) {
        ok = 0;
    }
    if (lbl_804AED98.a8 != 0xFFFFFFFF && (fl & lbl_804AED98.a8) == 0) {
        ok = 0;
    }
    if (ok != 0) {
        if (flag != 0) {
            fn_80025230(&self->objs, &e);
        }
        return 1;
    }
    return 0;
}

// ---- 0x800C1378: A* search from seed to target over the node graph, writes the path (node indices) into out
// Records are (f, g, h) triples: f = g + h, g = cost from the seed, h = Manhattan distance to the target (0 when flag).
#define NET_M_Manhattan(a, b) (fn_80016250((a)->x - (b)->x) + fn_80016250((a)->y - (b)->y) + fn_80016250((a)->z - (b)->z))
// NONMATCHING: 99.6% saved registers of the array count, found/path length and openNode (declaration order found by search); logic verified block by block
extern "C" long fn_800C1378(NET* self, unsigned long* out, unsigned long maxCount, unsigned long seed, unsigned long target, bool flag) {
    MTH_tt_Vector3 d;
    NET_IdSet_ closed;
    NET_IdSet_ seen;
    unsigned long j;
    NET_tt_Link_* l;
    MTH_tt_Vector3* pn;
    unsigned long hit;
    unsigned long s;
    unsigned long* nodeLog;
    unsigned long* parentLog;
    unsigned long n;
    unsigned long cnt;
    unsigned long node;
    NET_tt_Node_* cur;
    MTH_tt_Vector3* sp;
    long idx;
    long k;
    unsigned long found;
    unsigned long bi;
    unsigned long openCount;
    OBJ* tobj;
    MTH_tt_Vector3* recs;
    NET_tt_Node_* nn;
    MTH_tt_Vector3* open;
    long* openParent;
    unsigned long* openNode;
    MTH_tt_Vector3* goal;
    float h;
    float hn;
    float step;
    float bestF;
    fn_8002570C(&closed);
    fn_8002570C(&seen);
    tobj = self->Elem(target)->obj;
    if (tobj == 0) {
        return 0;
    }
    goal = pt_GetTranslation__3OBJFUl(tobj, 1);
    n = self->nodes.count;
    fn_8002571C(&closed, n);
    fn_8002571C(&seen, n);

    recs = (MTH_tt_Vector3*)fn_8001CBD8(lbl_804A807C, n * 12);   // closed log (f, g, h)
    open = (MTH_tt_Vector3*)fn_8001CBD8(lbl_804A807C, n * 12);   // open records (f, g, h)
    parentLog = (unsigned long*)fn_8001CBD8(lbl_804A807C, n * 4);
    openParent = (long*)fn_8001CBD8(lbl_804A807C, n * 4);
    nodeLog = (unsigned long*)fn_8001CBD8(lbl_804A807C, n * 4);
    openNode = (unsigned long*)fn_8001CBD8(lbl_804A807C, n * 4);
    openNode[0] = seed;
    open[0].y = 0.0f;                                         // g of the seed
    found = 0;
    bi = 0;
    k = 0;
    openCount = 1;
    sp = pt_GetTranslation__3OBJFUl(self->Elem(seed)->obj, 1);
    if (flag) {
        h = 0.0f;
    } else {
        h = NET_M_Manhattan(sp, goal);
    }
    open[0].z = h;
    open[0].x = h;
    openParent[0] = -1;
    fn_80025170(&self->objs);

    while (openCount != 0 && found == 0) {
        bestF = 3.40282205e38f;
        for (s = 0; s < openCount; s++) {
            if (open[s].x < bestF) {
                bestF = open[s].x;
                bi = s;
            }
        }
        node = openNode[bi];
        nodeLog[k] = node;
        parentLog[k] = (unsigned long)openParent[bi];
        fn_800C19DC(&recs[k], &open[bi]);
        cur = self->Elem(node);
        k++;
        fn_800257D8(&closed, node);
        if (fn_80025844(&seen, node) == 0) {
            fn_800C12BC(self, node, 1);
            fn_800257D8(&seen, node);
        }
        openCount--;
        openNode[bi] = openNode[openCount];
        fn_800C19DC(&open[bi], &open[openCount]);
        openParent[bi] = openParent[openCount];

        if (lbl_804AED98.a14 == 0 && node == target) {
            found = 1;
        }
        if (lbl_804AED98.a14 != 0 && fn_800C12BC(self, node, 0) != 0) {
            found = 1;
        }

        for (j = 0; j < cur->links.count; j++) {
            l = (NET_tt_Link_*)((char*)cur->links.data + j * cur->links.stride);
            nn = self->Elem(l->rank);
            if (nn->obj == 0) {
                continue;
            }
            if (fn_80025844(&closed, l->rank) != 0) {
                continue;
            }
            if (fn_80025844(&seen, l->rank) == 0) {
                fn_800C12BC(self, l->rank, 1);
                fn_800257D8(&seen, l->rank);
            }
            pn = pt_GetTranslation__3OBJFUl(nn->obj, 1);
            if (flag) {
                hn = 0.0f;
            } else {
                hn = NET_M_Manhattan(pn, goal);
            }
            fn_80010CE0(&d, pn, pt_GetTranslation__3OBJFUl(cur->obj, 1));
            step = PSVECMag(&d);
            step += cur->f30;
            if ((l->a4 & lbl_804AED98.a4) != 0) {
                continue;
            }
            if (l->a4 != 0 && lbl_804AED98.a0 != 0xFFFFFFFF && (l->a4 & lbl_804AED98.a0) == 0) {
                continue;
            }
            if (b_TestFilterObject__3ViDFPv(lbl_8054DD84, nn->obj) == 0) {
                continue;
            }
            hit = 0;
            for (s = 0; hit == 0 && s < openCount; s++) {
                if (l->rank == openNode[s]) {
                    if (open[s].y > step + recs[k - 1].y) {
                        open[s].y = step + recs[k - 1].y;
                        open[s].x = open[s].y + open[s].z;
                        openParent[s] = k - 1;
                    }
                    hit = 1;
                }
            }
            if (hit == 0) {
                openNode[openCount] = l->rank;
                open[openCount].y = step + recs[k - 1].y;
                open[openCount].z = hn;
                open[openCount].x = hn + open[openCount].y;
                openParent[openCount] = k - 1;
                openCount++;
            }
        }
    }

    if (found != 0) {
        lbl_804AED98.f10 = open[openCount - 1].y;       // g of the last open record (as in the original)
        cnt = 0;
        idx = k - 1;
        while (idx >= 0) {
            out[cnt] = nodeLog[idx];
            idx = (long)parentLog[idx];
            if (++cnt == maxCount) {
                break;
            }
        }
    } else {
        lbl_804AED98.f10 = 0.0f;
        cnt = 0;
    }

    fn_80025774(&closed);
    fn_80025774(&seen);
    fn_800403C4(lbl_804A807C, recs);
    fn_800403C4(lbl_804A807C, open);
    fn_800403C4(lbl_804A807C, parentLog);
    fn_800403C4(lbl_804A807C, openParent);
    fn_800403C4(lbl_804A807C, openNode);
    fn_800403C4(lbl_804A807C, nodeLog);
    return (long)cnt;
}
