// Dynamics (DYN) collision, octree and triangle walk, engine 0x800A42C4-0x800A69E0 (packet D0524).
#include "LyN/lyn.h"                        // MTH_tt_Vector3, MTH_M_VecCopy

extern "C" void* memset(void* p, int c, unsigned long n);
extern void* lbl_8054E178;                  // K3D render root (small: @sda21), +0x898 = triangle flag buffer

struct COB_tt_GameMaterial { char pad[0x10]; unsigned long f10; };
struct COB_tt_GameMaterialList;
struct K3D_geometric_Octree;
struct K3D_geometric;
struct COB_Sub_ { char pad[0x14]; unsigned long flags; };          // +0x14 flags word
struct COB {
    char pad0[0x18];
    COB_Sub_* sub18;                                               // +0x18
    char pad1[0x24 - 0x1c];
    K3D_geometric* geo24;                                          // +0x24 geometry
    char pad2[0x34 - 0x28];
    COB_tt_GameMaterialList* gml34;                                // +0x34 material list
    char pad3[0x40 - 0x38];
    unsigned long f40;                                             // +0x40 flags
    static COB_tt_GameMaterial* pt_SearchGameMaterial(COB_tt_GameMaterialList* list, unsigned long id);
};
struct K3D_geometric {
    unsigned long GMatID(unsigned long a, unsigned long b, unsigned long c);
    unsigned long u32_GetNumberOfTriangles();
    char pad0[0x5c];
    unsigned long recCount;                                        // +0x5C
    struct DYN_TriRec_* recs;                                      // +0x60
    char pad1[0x68 - 0x64];
    K3D_geometric_Octree* oct;                                     // +0x68
    char pad2[0x80 - 0x6c];
    unsigned long f80;                                             // +0x80
};

// Octree node (12 bytes): six quantized box bytes (min xyz, max xyz), u16 flags (low 2 bits = child count code,
// bits 2.. = index of the first son), then a pointer.
struct K3D_geometric_Octree_Node { unsigned char q[6]; unsigned short flags; char* p8; };

class K3D_geometric_Octree {
public:
    unsigned short GetIndexFirstSon(unsigned short i);
    float bmin[3];                       // +0x00
    float bmax[3];                       // +0x0C
    unsigned short count;                // +0x18
    unsigned short w1A;                  // +0x1A
    K3D_geometric_Octree_Node* nodes;    // +0x1C
};

// Triangle record (0x18 bytes): n entries in arr1 (12-byte u16 triples), arr2 parallel 12-byte entries.
struct DYN_TriElem_ { unsigned short v[3]; char pad[6]; };
struct DYN_TriRec_ { unsigned long n; char pad4[4]; DYN_TriElem_* arr1; char* arr2; char pad10[8]; };

struct OBJ_Mat_ { char pad[0x80]; MTH_tt_Vector3 pos; };         // matrix record, translation at +0x80
struct OBJ { OBJ_Mat_* m0; char pad4[0x14]; unsigned long flags; OBJ_Mat_* pt_GetMatrixOld(); };
struct MDF;
struct DYN;
struct SnP_Reference {
    OBJ* obj;                                                      // +0
    DYN* dyn;                                                      // +4
    void SetPosOffset(const MTH_tt_Vector3* v);
    void SetOldPosOffset(const MTH_tt_Vector3* v);
};
// Shape record (0x28 bytes): type at +0, geometry vector at +4 (SetLocalPos / GetLocalPos).
struct DYN_Shape_ { unsigned char type; unsigned char flags; char pad[2]; MTH_tt_Vector3 pos; char rest[0x28 - 0x10]; };

extern "C" void fn_800403C4(void* heap, void* p);
extern char lbl_804A807C[0x480];
inline void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }   // DYN heap free

struct DYN {
    virtual ~DYN();                                                // deleting-dtor slot (index 0)
    char pad4[4];
    unsigned short version;                                        // +0x08
    char pad0a[0x18 - 0x0a];
    OBJ* obj;                                                      // +0x18
    char pad1c[4];
    SnP_Reference* snpRef;                                         // +0x20
    char pad24[0x64 - 0x24];
    MTH_tt_Vector3 center;                                         // +0x64 sphere centre
    char pad70[0x94 - 0x70];
    float radius;                                                  // +0x94 sphere radius
    char pad98[0xb0 - 0x98];
    COB* cob;                                                      // +0xB0 current collision object
    char padb4[0x2b0 - 0xb4];
    long nShapes;                                                  // +0x2B0
    DYN_Shape_* shapes;                                            // +0x2B4
    char pad2b8[0x2c8 - 0x2b8];
    unsigned long f2c8;                                            // +0x2C8 collision mask
    void ComputeRejection(MTH_tt_Vector3* lo, MTH_tt_Vector3* hi);
    void ZDMCollideOctreeNode(long a, COB* cob, K3D_geometric_Octree* oct, unsigned short idx, unsigned long* out);
    void ZDMCollideOctreeNodeRecursive(long a, COB* cob, K3D_geometric_Octree* oct, unsigned short idx, unsigned long* out);
    void ZDMCollideTriangles(long a, unsigned long* out);
    DYN* po_GetNewInstance(OBJ* o, MDF* m);
    static DYN* spo_GetNewDYNInstance(OBJ* o, MDF* m);
    void AfterMatrixReAlloc();
    void SetLocalPos(long i, MTH_tt_Vector3* v);
    void GetLocalPos(long i, MTH_tt_Vector3* out);
};

long INT_b_SphereAABBox(MTH_tt_Vector3* c, float r, MTH_tt_Vector3* mn, MTH_tt_Vector3* mx);
extern "C" void fn_8024C0EC(K3D_geometric* g);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" DYN* fn_800A5D88(DYN* self);                            // DYN::DYN() (ctor, returns this)
extern "C" OBJ_Mat_* fn_8006D108(OBJ* o, long a, long b);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void fn_800A3834(DYN* self, long a, unsigned short i, unsigned short j, unsigned short v0,
                            unsigned short v1, unsigned short v2, void* elem, MTH_tt_Vector3* lo,
                            MTH_tt_Vector3* hi, unsigned long* out, unsigned long flags);

// Quantized octree coordinate: byte b in [0,255] lerps between the box faces lo and hi (a macro: an inline
// helper with a call-free body is not inlined here).
#define DYN_OctreeLerp255(lo, hi, b) (((hi) * (float)(b)) / 255.0f + ((lo) * (float)(255 - (b))) / 255.0f)

// ---- 0x800A42C4: walk one octree node. Its box (mirrored by the COB flags) is tested against the DYN sphere;
// on a hit, the node itself is collided, then its sons are walked recursively.
// NONMATCHING: 49.7% logic verified; the original keeps the lerps as float<->int round trips (frame 0x80)
void DYN::ZDMCollideOctreeNodeRecursive(long a, COB* cob, K3D_geometric_Octree* oct, unsigned short idx, unsigned long* out) {
    K3D_geometric_Octree_Node* n = &oct->nodes[idx];
    MTH_tt_Vector3 mn, mx;
    mn.x = DYN_OctreeLerp255(oct->bmin[0], oct->bmax[0], n->q[0]);
    mn.y = DYN_OctreeLerp255(oct->bmin[1], oct->bmax[1], n->q[1]);
    mn.z = DYN_OctreeLerp255(oct->bmin[2], oct->bmax[2], n->q[2]);
    mx.x = DYN_OctreeLerp255(oct->bmin[0], oct->bmax[0], n->q[3]);
    mx.y = DYN_OctreeLerp255(oct->bmin[1], oct->bmax[1], n->q[4]);
    mx.z = DYN_OctreeLerp255(oct->bmin[2], oct->bmax[2], n->q[5]);
    unsigned long flags = cob->sub18->flags;
    if (flags & 0x10000000) {
        float t = -mn.x;
        mn.x = -mx.x;
        mx.x = t;
    }
    if (flags & 0x20000000) {
        float t = -mn.y;
        mn.y = -mx.y;
        mx.y = t;
    }
    if (flags & 0x40000000) {
        float t = -mn.z;
        mn.z = -mx.z;
        mx.z = t;
    }
    if (mn.x != 4294967296.0f && INT_b_SphereAABBox(&center, radius, &mn, &mx)) {
        ZDMCollideOctreeNode(a, cob, oct, idx, out);
        unsigned long first = 0;
        unsigned long count = 0;
        switch (oct->nodes[idx].flags & 3) {
        case 0:
            first = 0;
            count = 0;
            break;
        case 1:
            count = 2;
            first = oct->GetIndexFirstSon(idx);
            break;
        case 2:
            count = 4;
            first = oct->GetIndexFirstSon(idx);
            break;
        case 3:
            count = 8;
            first = oct->GetIndexFirstSon(idx);
            break;
        default:
            count = 0;
            break;
        }
        for (unsigned long k = 0; (unsigned short)k < count; k++) {
            ZDMCollideOctreeNodeRecursive(a, cob, oct, (unsigned short)(first + k), out);
        }
    }
}

// ---- 0x800A4688: index of the first son of node i (flags >> 2)
unsigned short K3D_geometric_Octree::GetIndexFirstSon(unsigned short i) {
    return (unsigned short)(nodes[i].flags >> 2);
}

// NONMATCHING: 72.7% triangle record walk and cache logic verified; register and stack layout differ
// ---- 0x800A46A8: collide the sphere with the triangles of the current COB geometry. With an octree the walk starts
// at the root; otherwise every triangle record is tested, with a 4-entry move-to-front cache of game materials.
// The cache reads one slot past its ids, which is the first material slot (the original frame aliases them).
void DYN::ZDMCollideTriangles(long a, unsigned long* out) {
    COB* s = cob;
    if ((s->f40 & f2c8) != 0) {
        return;
    }
    MTH_tt_Vector3 v44, v38;
    ComputeRejection(&v44, &v38);
    K3D_geometric* geo = s->geo24;
    if (geo == 0) {
        return;
    }
    fn_8024C0EC(geo);
    if (geo->oct != 0) {
        memset((char*)lbl_8054E178 + 0x898, 0, ((geo->u32_GetNumberOfTriangles() >> 5) + 1) * 4);
        ZDMCollideOctreeNodeRecursive(a, s, geo->oct, 0, out);
        return;
    }
    unsigned long cache[8];
    cache[0] = 0xFFFFFFFF;
    cache[1] = 0xFFFFFFFF;
    cache[2] = 0xFFFFFFFF;
    cache[3] = 0xFFFFFFFF;
    DYN_TriRec_* rec = geo->recs;
    DYN_TriRec_* recEnd = rec + geo->recCount;
    for (unsigned long i = 0; rec < recEnd; rec++, i++) {
        if (rec->arr2 == 0) {
            continue;
        }
        DYN_TriElem_* p = rec->arr1;
        DYN_TriElem_* pEnd = rec->arr1 + rec->n;
        for (unsigned long j = 0; p < pEnd; p++, j++) {
            bool call = true;
            if (this->f2c8 != 0 && geo->f80 != 0) {
                unsigned long id = (unsigned short)geo->GMatID(0, (unsigned short)i, (unsigned short)j);
                COB_tt_GameMaterial* mat = 0;
                unsigned long k = 0;
                for (k = 0; k < 5; k++) {
                    if (cache[k] == id) {
                        mat = (COB_tt_GameMaterial*)cache[4 + k];
                        break;
                    }
                    if (cache[k] == 0xFFFFFFFF) {
                        break;
                    }
                }
                if (cache[k] != id) {
                    mat = COB::pt_SearchGameMaterial(s->gml34, id);
                }
                if (cache[0] != id) {
                    cache[3] = cache[2];
                    cache[2] = cache[1];
                    cache[1] = cache[0];
                    cache[0] = id;
                    cache[7] = cache[6];
                    cache[6] = cache[5];
                    cache[5] = cache[4];
                    cache[4] = (unsigned long)mat;
                }
                call = (mat == 0) || ((mat->f10 & this->f2c8) == 0);
            }
            if (call) {
                fn_800A3834(this, a, (unsigned short)i, (unsigned short)j, p->v[0], p->v[1], p->v[2],
                            (char*)rec->arr2 + j * 12, &v44, &v38, out, s->sub18->flags);
            }
        }
    }
}

// ---- 0x800A5E68: DYN instance for (o, m): m is the block to use, or a fresh allocation when m is NULL
DYN* DYN::spo_GetNewDYNInstance(OBJ* o, MDF* m) {
    DYN* d;
    if (m != 0) {
        d = (DYN*)m;
    } else {
        d = (DYN*)fn_8001CBD8(lbl_804A807C, 0x328);
        if (d != 0) {
            d = fn_800A5D88(d);
        }
    }
    d->obj = o;
    d->snpRef = 0;
    return d;
}

// ---- 0x800A5ED0: tail call to spo_GetNewDYNInstance (this is unused)
DYN* DYN::po_GetNewInstance(OBJ* o, MDF* m) {
    return spo_GetNewDYNInstance(o, m);
}

// ---- 0x800A6048: deleting destructor (no members to destroy); frees the block when flag > 0
DYN::~DYN() {
}

// NONMATCHING: 75.3% logic verified; the original addresses the matrix position with one addi
// ---- 0x800A6544: after a matrix re-allocation, re-point the SnP reference at the new matrix positions
void DYN::AfterMatrixReAlloc() {
    if (snpRef != 0) {
        snpRef->SetPosOffset(&fn_8006D108(obj, 1, 1)->pos);
        OBJ_Mat_* b = obj->pt_GetMatrixOld();
        snpRef->SetOldPosOffset(&b->pos);
    }
}

// ---- 0x800A66D4: store the position of shape i (nothing for an out-of-range index or an unknown type)
void DYN::SetLocalPos(long i, MTH_tt_Vector3* v) {
    if (i >= nShapes) {
        return;
    }
    DYN_Shape_* s = &shapes[i];
    switch (s->type) {
    case 0:
        MTH_M_VecCopy(&s->pos, v);
        break;
    case 1:
        MTH_M_VecCopy(&s->pos, v);
        break;
    case 2:
        MTH_M_VecCopy(&s->pos, v);
        break;
    default:
        break;
    }
}

// ---- 0x800A6748: read the position of shape i into out
void DYN::GetLocalPos(long i, MTH_tt_Vector3* out) {
    if (i >= nShapes) {
        return;
    }
    DYN_Shape_* s = &shapes[i];
    switch (s->type) {
    case 0:
        MTH_M_VecCopy(out, &s->pos);
        break;
    case 1:
        MTH_M_VecCopy(out, &s->pos);
        break;
    case 2:
        MTH_M_VecCopy(out, &s->pos);
        break;
    default:
        break;
    }
}

// ---- 0x800A688C: v = M * v for the 3-vector part, paired-single asm (leaf; the original is hand-written ps code)
void MTH_Matrix44Vec3TransformEqual(MTH_tt_Vector3* v, const MTH_tt_Matrix44* m) {
    register MTH_tt_Vector3* _v = v;
    register const MTH_tt_Matrix44* _m = m;
    asm {
        psq_l f5, 0(_v), 0, 0
        psq_l f1, 0(_m), 0, 0
        psq_l f4, 8(_v), 1, 0
        ps_muls0 f3, f1, f5
        psq_l f1, 0x10(_m), 0, 0
        psq_l f0, 0x18(_m), 1, 0
        ps_madds1 f2, f1, f5, f3
        psq_l f1, 0x20(_m), 0, 0
        ps_madds0 f3, f1, f4, f2
        psq_l f2, 0x8(_m), 1, 0
        ps_merge00 f1, f2, f0
        psq_l f0, 0x28(_m), 1, 0
        psq_st f3, 0(_v), 0, 0
        ps_mul f2, f5, f1
        ps_mul f1, f4, f0
        ps_sum0 f0, f2, f0, f2
        ps_add f0, f1, f0
        psq_st f0, 8(_v), 1, 0
    }
}
