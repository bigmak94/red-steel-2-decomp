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
struct OBJ_Link_ { char pad[4]; unsigned long v4; };             // OBJ +0x08 target (v4 compared to a DYN obj)
struct OBJ { OBJ_Mat_* m0; char pad4[4]; OBJ_Link_* link8; char pad10[8]; unsigned long f14; unsigned long flags; OBJ_Mat_* pt_GetMatrixOld(); };
struct MDF;
struct DYN;
struct DYN_Report_;
struct SnP;
struct SnP_Reference;
struct SnP_RefVec { SnP_Reference** data; unsigned long count; unsigned long max; };   // TOOvector layout
struct SnP_Reference {
    OBJ* obj;                                                      // +0
    DYN* dyn;                                                      // +4
    char pad8[0x68 - 8];
    unsigned long flags68;                                         // +0x68 (bit 4 = inactive)
    SnP_RefVec overlaps;                                           // +0x6C overlapping references
    void SetPosOffset(const MTH_tt_Vector3* v);
    void SetOldPosOffset(const MTH_tt_Vector3* v);
};
struct SnP {
    void SortDirtyRef();
    void DestroyRef(SnP_Reference* r, unsigned long flag);
    SnP_Reference* po_GetFreeReference();
};
struct SnP_Manager {
    unsigned long count;                                           // +0x00
    SnP** list;                                                    // +0x04
    static SnP_Manager* po_GetManager();
    SnP* po_GetSnP(unsigned long i) const;
};
struct ViD {
    void ManageDirtyList();
    long b_OBJCanApply(OBJ* o, unsigned char* f);
};
extern ViD* lbl_8054DD84;                                          // universe
extern char lbl_8044AB20[];                                        // DYN vtable
// Shape record (0x28 bytes): type at +0, geometry vector at +4 (SetLocalPos / GetLocalPos).
struct DYN_Shape_ { unsigned char type; unsigned char flags; char pad[2]; MTH_tt_Vector3 pos; char rest[0x28 - 0x10]; };

extern "C" void fn_800403C4(void* heap, void* p);
extern char lbl_804A807C[0x480];
namespace Wml {
template<class Real> class Sphere3 { public: Sphere3(); };   // defined in MTH_80010AF8.cpp
template<class Real> class Box3 { public: Box3(); };         // Wml ctor (Box3<float>)
}
inline void* operator new(unsigned long, void* p) throw() { return p; }   // placement new for the member ctors
extern "C" void fn_80120F20(void* self);                           // base ctor
extern "C" void fn_80120F5C(void* self);                           // base dtor
extern "C" void* memset_generic(void* p, int c, unsigned long n);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_8012107C(DYN* self, OBJ* o, DYN* n, unsigned long u);
extern "C" unsigned long fn_80076DE4(void* vid, void* table, unsigned short type, unsigned long index);
extern "C" void fn_80036E38(void* rec, MTH_tt_Matrix44* out);      // copy the matrix of a record
extern "C" long fn_80036ED0(void* rec);
extern "C" void fn_80033584(MTH_tt_Vector3* d, const MTH_tt_Vector3* s, float k);
extern "C" void fn_800A2040();
extern "C" void fn_8001594C(MTH_tt_Vector3* v);                                                     // v = 0
extern "C" void fn_80010CE0(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);   // d = a - b
extern "C" void fn_80015FD4(MTH_tt_Vector3* d, const MTH_tt_Vector3* s, float k);                  // d = s * k
extern "C" void fn_800A490C(DYN* self, DYN* other, long i);
struct MTH_tt_TrMatrix;
void MTH_TrMatrixVec3GlobalToLocal(MTH_tt_Vector3* out, const MTH_tt_TrMatrix* m, const MTH_tt_Vector3* v);
void MTH_Matrix44Vec3Transform(MTH_tt_Vector3* out, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* v);
void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Matrix44Vec3TransformEqual(MTH_tt_Vector3* v, const MTH_tt_Matrix44* m);
long MTH_b_Vec3NullEpsilon(const MTH_tt_Vector3* v, float eps);
long MTH_b_Matrix44EqualEpsilon(const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b, float eps, unsigned long u1, unsigned long u2);
extern float lbl_8054F270;                                          // 0.001f epsilon
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);
inline void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }   // DYN heap free

struct DYN {
    virtual ~DYN();                                                // deleting-dtor slot (index 0)
    virtual void vfill1();
    virtual void vfill2();
    virtual void vfill3();
    virtual void vfill4();
    virtual void vfill5();
    virtual void vfill6();
    virtual void vfill7();
    virtual void vfill8();
    virtual void vfill9();
    virtual void vfill10();
    virtual void vfill11();
    virtual void vfill12();
    virtual void vfill13();
    virtual void vfill14();
    virtual void vfill15();
    virtual void vfill16();
    virtual void vfill17();
    virtual void vfill18();
    virtual void vfill19();
    virtual void vfill20();
    virtual void vfill21();
    virtual void vfill22();
    virtual void vfill23();
    virtual void vfill24();
    virtual DYN* vfCreate(OBJ* o, MDF* m);                          // slot 25 (+0x6C): new instance for po_Duplicate
    unsigned long f4;                                              // +0x04 (bit 1 tested by Collide)
    char pad8[2];
    unsigned short ver;                                            // +0x0A (ctor writes 0x15)
    char pad0c[0x18 - 0x0c];
    OBJ* obj;                                                      // +0x18
    char pad1c[4];
    SnP_Reference* snpRef;                                         // +0x20
    char pad24[0x60 - 0x24];
    unsigned long f60;                                             // +0x60 (other DYN: non-zero = octree/extra pass)
    MTH_tt_Vector3 center;                                         // +0x64 sphere centre
    char pad70[0x94 - 0x70];
    float radius;                                                  // +0x94 sphere radius
    char pad98[0xb0 - 0x98];
    COB* cob;                                                      // +0xB0 current collision object
    char padb4[0x264 - 0xb4];
    char sphere264[0x10];                                          // +0x264 Wml::Sphere3<float>
    char box274[0x3c];                                             // +0x274 Wml::Box3<float> (60 bytes)
    long nShapes;                                                  // +0x2B0
    DYN_Shape_* shapes;                                            // +0x2B4
    OBJ** uncol;                                                   // +0x2B8
    unsigned long uncolCount;                                      // +0x2BC
    float f2c0;                                                    // +0x2C0
    float f2c4;                                                    // +0x2C4
    unsigned long f2c8;                                            // +0x2C8 collision mask
    unsigned long u2cc;                                            // +0x2CC
    unsigned long u2d0;                                            // +0x2D0
    unsigned long u2d4;                                            // +0x2D4
    char box2d8[0x44];                                             // +0x2D8 (floats, gravity at +0x2F8)
    unsigned long f31c;                                            // +0x31C (bit 0x20 cleared on apply)
    unsigned char maxPush;                                         // +0x320
    void ComputeRejection(MTH_tt_Vector3* lo, MTH_tt_Vector3* hi);
    void ZDMCollideOctreeNode(long a, COB* cob, K3D_geometric_Octree* oct, unsigned short idx, unsigned long* out);
    void ZDMCollideOctreeNodeRecursive(long a, COB* cob, K3D_geometric_Octree* oct, unsigned short idx, unsigned long* out);
    void ZDMCollideTriangles(long a, unsigned long* out);
    void ComputeShapeGlobalVars(long i);
    void Destroy(unsigned long a, unsigned long b);
    long ShapeAdd(unsigned long type, unsigned long flag);
    DYN* po_Duplicate(OBJ* o, unsigned long u, MDF* m);
    void ChangeControlApply(unsigned long a, unsigned long b);
    long RegisterToSnPIfApplyable();
    void ABBoxCoords();
    void RemoveUncol(OBJ* o);
    void DestroyReportList();
    DYN_Report_* pt_GetReport(unsigned long a, unsigned long b);
    DYN* po_GetNewInstance(OBJ* o, MDF* m);
    static DYN* spo_GetNewDYNInstance(OBJ* o, MDF* m);
    void AfterMatrixReAlloc();
    void SetLocalPos(long i, MTH_tt_Vector3* v);
    void GetLocalPos(long i, MTH_tt_Vector3* out);
    void SetSize(long i, MTH_tt_Vector3* v);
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

extern "C" long fn_800A78B8(DYN* self, OBJ* o);

// NONMATCHING: 83% logic verified; register/stack layout and the psq/sp138 dead copy order differ
// ---- 0x800A5148: a != 0: move this DYN's reference pair by the relative motion of other (matrix/position passes), then
// re-run with a = 0. a == 0: collide every shape of this DYN that is not flagged (bit 1) with the triangles of other.
extern "C" void fn_800A5148(DYN* self, DYN* other, long a, unsigned long* out) {
    MTH_tt_Vector3 sp2C, sp20, sp14, sp8, sp138;
    unsigned char spB8[0x90];
    MTH_tt_Matrix44 sp78, sp38;
    long moved;
    if (a != 0) {
        if ((other->obj->f14 & 0x100) == 0) {
            return;
        }
        moved = 0;
        if ((other->f4 & 0x100000) != 0) {
            MTH_tt_Vector3* oldOtherPos = (MTH_tt_Vector3*)((char*)other->obj->pt_GetMatrixOld() + 0x80);
            fn_80010CE0(&sp2C, (MTH_tt_Vector3*)((char*)fn_8006D108(self->obj, 1, 1) + 0x80), oldOtherPos);
            OBJ_Mat_* oldOther = other->obj->pt_GetMatrixOld();
            if ((char*)spB8 != (char*)oldOther) {
                memcpy(spB8, oldOther, 0x90);
            }
            MTH_M_VecCopy(&sp138, &fn_8006D108(other->obj, 1, 1)->pos);
            MTH_TrMatrixVec3GlobalToLocal(&sp20, (const MTH_tt_TrMatrix*)other->obj->pt_GetMatrixOld(), &sp2C);
            MTH_Matrix44Vec3Transform(&sp2C, (const MTH_tt_Matrix44*)spB8, &sp20);
            MTH_Vec3Add(&sp2C, &sp2C, &fn_8006D108(other->obj, 1, 1)->pos);
            fn_80010CE0(&sp8, &sp2C, &fn_8006D108(self->obj, 1, 1)->pos);
            if (MTH_b_Vec3NullEpsilon(&sp8, lbl_8054F270) == 0) {
                MTH_M_VecCopy(&self->obj->pt_GetMatrixOld()->pos, &sp2C);
                moved = 1;
            }
        }
        if ((other->f4 & 0x200000) != 0) {
            OBJ_Mat_* oldOther = other->obj->pt_GetMatrixOld();
            if (MTH_b_Matrix44EqualEpsilon((const MTH_tt_Matrix44*)((char*)fn_8006D108(other->obj, 1, 1) + 0x40),
                                           (const MTH_tt_Matrix44*)((char*)oldOther + 0x40), lbl_8054F270, 0, 0) == 0) {
                MTH_M_VecCopy(&sp2C, &fn_8006D108(self->obj, 1, 1)->pos);
                fn_80010CE0(&sp2C, &sp2C, &fn_8006D108(other->obj, 1, 1)->pos);
                MTH_TrMatrixVec3GlobalToLocal(&sp20, (const MTH_tt_TrMatrix*)other->obj->pt_GetMatrixOld(), &sp2C);
                MTH_Matrix44Vec3Transform(&sp14, (const MTH_tt_Matrix44*)fn_8006D108(other->obj, 1, 1), &sp20);
                fn_80010CE0(&sp14, &sp14, &sp2C);
                OBJ_Mat_* selfOld = self->obj->pt_GetMatrixOld();
                MTH_Vec3Add(&selfOld->pos, &selfOld->pos, &sp14);
                moved = 1;
            }
        }
        fn_80036E38(fn_8006D108(other->obj, 1, 1), &sp78);
        fn_80036E38(other->obj->pt_GetMatrixOld(), &sp38);
        if ((other->f4 & 0x400000) != 0 &&
            MTH_b_Matrix44EqualEpsilon(&sp78, &sp38, lbl_8054F270, 0, 0) == 0) {
            if (fn_80036ED0(fn_8006D108(other->obj, 1, 1)) != 0) {
                if (fn_80036ED0(other->obj->pt_GetMatrixOld()) != 0) {
                    MTH_M_VecCopy(&sp2C, &fn_8006D108(self->obj, 1, 1)->pos);
                    fn_80010CE0(&sp2C, &sp2C, &fn_8006D108(other->obj, 1, 1)->pos);
                    fn_80033584(&sp20, &sp2C, sp78.m[0][0]);
                    fn_80015FD4(&sp20, &sp20, sp78.m[0][0] - sp38.m[0][0]);
                    OBJ_Mat_* selfOld2 = self->obj->pt_GetMatrixOld();
                    MTH_Vec3Add(&selfOld2->pos, &selfOld2->pos, &sp20);
                    moved = 1;
                }
            }
        }
        if (moved != 0) {
            fn_800A5148(self, other, 0, out);
        }
        return;
    }
    fn_800A2040();
    unsigned long i = 0;
    for (; i < (unsigned long)self->nShapes; i++) {
        if ((self->shapes[i].flags & 2) == 0) {
            self->ComputeShapeGlobalVars(i);
            if (other->f60 != 0) {
                fn_800A490C(self, other, i);
            }
            self->ZDMCollideTriangles(i, out);
        }
    }
}

// NONMATCHING: 97% logic verified; the loop index register and the unset r5 argument order differ
// ---- 0x800A5568: collide this DYN with the overlapping references of its SnP reference (a dirty-list pass first).
// The b_OBJCanApply call passes the caller's third argument register unchanged (the original does not set r5).
extern "C" void fn_800A5568(DYN* self, long a, long b, unsigned long* out) {
    if (self->snpRef != 0) {
        lbl_8054DD84->ManageDirtyList();
        SnP_Manager* mgr = SnP_Manager::po_GetManager();
        SnP* s = mgr->count != 0 ? mgr->list[0] : 0;
        s->SortDirtyRef();
    }
    if (self->snpRef != 0) {
        for (unsigned long i = 0; i < self->snpRef->overlaps.count; i++) {
            SnP_Reference* r = self->snpRef->overlaps.data[i];
            if ((r->flags68 & 4) == 0) {
                DYN* d = r->dyn;
                unsigned char* unset;   // the original passes whatever r5 holds (never set)
                if (lbl_8054DD84->b_OBJCanApply(r->obj, unset) != 0 && d->ver == 0x14 &&
                    d->obj != self->obj && (d->f4 & 2) != 0 && *(unsigned short*)((char*)d + 0x3C) == 0 &&
                    fn_800A78B8(self, d->obj) == 0) {
                    if ((a == 0 && b != 0) || self->obj->link8 == 0 || (unsigned long)d->obj != self->obj->link8->v4) {
                        fn_800A5148(self, d, a, out);
                    }
                }
            }
        }
    }
}

// NONMATCHING: 94% logic verified; the switch branch layout and the 0.0f register differ
// ---- 0x800A5BBC: report query. Zeroes the float and word outputs and the vector, then copies one field of the report
// pt_GetReport(a, b) chosen by type: vectors at +0x4/+0x10/+0xAC/+0xB8, words at +0xD0/+0xD4, and pointer chains
// through +0xD8 (+0x0,+0x8,+0xC,+0x10) and +0xDC (+0x4).
extern "C" void fn_800A5BBC(DYN* self, long a, long b, long type, MTH_tt_Vector3* v, float* f, unsigned long* u) {
    *f = 0.0f;
    *u = 0;
    fn_8001594C(v);
    DYN_Report_* rep = self->pt_GetReport(a, b);
    if (rep == 0) {
        return;
    }
    char* r = (char*)rep;
    char* p;
    switch (type) {
    case 0:
        MTH_M_VecCopy(v, (MTH_tt_Vector3*)(r + 0xac));
        break;
    case 1:
        MTH_M_VecCopy(v, (MTH_tt_Vector3*)(r + 0xb8));
        break;
    case 3:
        MTH_M_VecCopy(v, (MTH_tt_Vector3*)(r + 0x4));
        break;
    case 4:
        MTH_M_VecCopy(v, (MTH_tt_Vector3*)(r + 0x10));
        break;
    case 0xc8:
        *u = *(unsigned long*)(r + 0xd0);
        break;
    case 0xc9:
        p = *(char**)(r + 0xd8);
        if (p != 0) {
            *u = *(unsigned long*)(p + 0);
        }
        break;
    case 0xca:
        p = *(char**)(r + 0xdc);
        if (p != 0) {
            *u = *(unsigned long*)(p + 4);
        }
        break;
    case 0xcb:
        p = *(char**)(r + 0xd8);
        if (p != 0) {
            *u = *(unsigned long*)(p + 8);
        }
        break;
    case 0xcc:
        p = *(char**)(r + 0xd8);
        if (p != 0) {
            *u = *(unsigned long*)(p + 0xc);
        }
        break;
    case 0xcd:
        p = *(char**)(r + 0xd8);
        if (p != 0) {
            *u = *(unsigned long*)(p + 0x10);
        }
        break;
    case 0xce:
        *u = *(unsigned long*)r;
        break;
    case 0xcf:
        *u = *(unsigned long*)(r + 0xd4);
        break;
    default:
        break;
    }
}

// NONMATCHING: 91% logic verified; the Wml member ctor calls get a null check from placement new
// ---- 0x800A5D88: DYN constructor (unnamed): base ctor, vtable, Sphere3 and Box3 members, default fields. Returns this.
extern "C" DYN* fn_800A5D88(DYN* self) {
    fn_80120F20(self);
    *(void**)self = lbl_8044AB20;
    new (self->sphere264) Wml::Sphere3<float>();
    new (self->box274) Wml::Box3<float>();
    self->ver = 0x15;
    self->maxPush = 5;
    memset(self->box2d8, 0, 0x48);
    fn_80017540((MTH_tt_Vector3*)(self->box2d8 + 0x20), 0.0f, 0.0f, -9.81f);
    float* fa = (float*)self->box2d8;
    fa[0] = 1.0f;
    fa[3] = 1.0f;
    fa[2] = 0.0f;
    fa[1] = 0.0f;
    self->f2c0 = 0.0f;
    self->f2c4 = 0.5f;
    self->f2c8 = 0;
    self->nShapes = 0;
    self->shapes = 0;
    memset((char*)self + 0x24, 0, 0x20);
    self->uncolCount = 0;
    self->uncol = 0;
    self->u2cc = 0;
    self->u2d0 = 0;
    self->u2d4 = 0;
    return self;
}

// Report record (0xE8 bytes) of the DYN report list: obj at +0, vectors at +0x4/+0x10/+0xAC/+0xB8, words +0xD0/+0xD4,
// pointers +0xD8/+0xDC (accessed by offset in fn_800A5BBC).
struct DYN_Report_ { char pad[0xE8]; };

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

// NONMATCHING: 99% logic verified; the frame layout and the delete-this virtual call order differ
// ---- 0x800A5EDC: Destroy(a, b). b != 0: detach from the uncol list and the SnP reference (no free). b == 0: base dtor,
// SnP reference freed with flag 1, report list and uncol/shape blocks freed; the object itself is deleted when a != 0.
void DYN::Destroy(unsigned long a, unsigned long b) {
    if (b != 0) {
        if (uncol != 0) {
            for (unsigned long i = 0; i < uncolCount; i++) {
                if (uncol[i] != 0) {
                    DYN* d = (DYN*)fn_80076DE4(lbl_8054DD84, (char*)uncol[i] + 0x2c, 0x15, 0);
                    if (d != 0) {
                        d->RemoveUncol(obj);
                    }
                }
            }
        }
        if (snpRef != 0) {
            SnP_Manager::po_GetManager()->po_GetSnP(0)->DestroyRef(snpRef, 0);
            snpRef = 0;
        }
        return;
    }
    fn_80120F5C(this);
    if (snpRef != 0) {
        SnP_Manager::po_GetManager()->po_GetSnP(0)->DestroyRef(snpRef, 1);
        snpRef = 0;
    }
    DestroyReportList();
    if (uncol != 0) {
        fn_800403C4(lbl_804A807C, uncol);
        uncolCount = 0;
    }
    if (nShapes != 0) {
        fn_800403C4(lbl_804A807C, shapes);
        shapes = 0;
        nShapes = 0;
    }
    if (a != 0 && this != 0) {
        delete this;
    }
}

// ---- 0x800A6048: deleting destructor (no members to destroy); frees the block when flag > 0
DYN::~DYN() {
}

// NONMATCHING: 91% logic verified; the flag-block register allocation differs
// ---- 0x800A6098: append a shape of the given type (its geometry is set to the default for the type when flag != 0).
// Returns the index of the new shape.
long DYN::ShapeAdd(unsigned long type, unsigned long flag) {
    if (nShapes == 0) {
        shapes = (DYN_Shape_*)fn_8001CBD8(lbl_804A807C, 0x28);
    } else {
        shapes = (DYN_Shape_*)fn_800404E8(lbl_804A807C, shapes, (nShapes + 1) * 0x28);
    }
    memset_generic((char*)shapes + nShapes * 0x28, 0, 0x28);
    shapes[nShapes].type = (unsigned char)type;
    if (flag != 0) {
        if (type == 0) {
            fn_80017540((MTH_tt_Vector3*)((char*)shapes + nShapes * 0x28 + 4), 0.0f, 0.0f, 0.0f);
            *(float*)((char*)shapes + nShapes * 0x28 + 0x10) = 1.0f;
        } else if (type == 1) {
            fn_80017540((MTH_tt_Vector3*)((char*)shapes + nShapes * 0x28 + 4), 0.0f, 0.0f, 0.0f);
            fn_80017540((MTH_tt_Vector3*)((char*)shapes + nShapes * 0x28 + 0x10), -0.5f, -0.5f, -0.5f);
            fn_80017540((MTH_tt_Vector3*)((char*)shapes + nShapes * 0x28 + 0x1c), 0.5f, 0.5f, 0.5f);
        } else if (type == 2) {
            fn_80017540((MTH_tt_Vector3*)((char*)shapes + nShapes * 0x28 + 4), 0.0f, 0.0f, 0.0f);
            fn_80017540((MTH_tt_Vector3*)((char*)shapes + nShapes * 0x28 + 0x10), 0.5f, 0.5f, 1.0f);
        }
    }
    long n = nShapes;
    nShapes = nShapes + 1;
    return n;
}

// NONMATCHING: 80% logic verified; the copy of the per-type shape records is compiled with a larger frame
// ---- 0x800A626C: duplicate this DYN into a new instance (vfCreate(o, m)): scalar fields, then the shapes (type 0 and 2
// copy their vector bytes, type 1 through ShapeAdd), the 0x48-byte box block, the attach hook and SnP registration.
DYN* DYN::po_Duplicate(OBJ* o, unsigned long u, MDF* m) {
    DYN* n = vfCreate(o, m);
    n->maxPush = maxPush;
    n->f2c4 = f2c4;
    n->u2cc = u2cc;
    n->u2d0 = u2d0;
    n->u2d4 = u2d4;
    n->f2c8 = f2c8;
    n->f2c0 = f2c0;
    n->uncol = 0;
    n->uncolCount = 0;
    n->nShapes = 0;
    long off = 0;
    for (unsigned long i = 0; i < (unsigned long)nShapes; i++, off += 0x28) {
        long idx;
        switch (*((unsigned char*)shapes + off)) {
        case 0:
            if (n->nShapes == 0) {
                n->shapes = (DYN_Shape_*)fn_8001CBD8(lbl_804A807C, 0x28);
            } else {
                n->shapes = (DYN_Shape_*)fn_800404E8(lbl_804A807C, n->shapes, (n->nShapes + 1) * 0x28);
            }
            memset_generic((char*)n->shapes + n->nShapes * 0x28, 0, 0x28);
            *((unsigned char*)n->shapes + n->nShapes * 0x28) = 0;
            n->nShapes = n->nShapes + 1;
            idx = n->nShapes - 1;
            memcpy((char*)n->shapes + idx * 0x28 + 4, (char*)shapes + off + 4, 0x10);
            break;
        case 2:
            if (n->nShapes == 0) {
                n->shapes = (DYN_Shape_*)fn_8001CBD8(lbl_804A807C, 0x28);
            } else {
                n->shapes = (DYN_Shape_*)fn_800404E8(lbl_804A807C, n->shapes, (n->nShapes + 1) * 0x28);
            }
            memset_generic((char*)n->shapes + n->nShapes * 0x28, 0, 0x28);
            *((unsigned char*)n->shapes + n->nShapes * 0x28) = 2;
            n->nShapes = n->nShapes + 1;
            idx = n->nShapes - 1;
            memcpy((char*)n->shapes + idx * 0x28 + 4, (char*)shapes + off + 4, 0x18);
            break;
        case 1:
            idx = n->ShapeAdd(1, 0);
            memcpy((char*)n->shapes + idx * 0x28 + 4, (char*)shapes + off + 4, 0x24);
            break;
        default:
            idx = -1;
            break;
        }
        if (idx >= 0) {
            *((unsigned char*)n->shapes + idx * 0x28) = *((unsigned char*)shapes + off);
            ((DYN_Shape_*)((char*)n->shapes + idx * 0x28))->flags = ((DYN_Shape_*)((char*)shapes + off))->flags;
        }
    }
    memcpy(n->box2d8, box2d8, 0x48);
    fn_8012107C(this, o, n, u);
    if (n->RegisterToSnPIfApplyable() != 0) {
        n->ABBoxCoords();
    }
    return n;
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

// NONMATCHING: 91% logic verified; the early-return branch layout differs
// ---- 0x800A65A8: ChangeControlApply(a, b). With b == 0 (or a moving object), a != 0 attaches the SnP reference when there is
// none (current and old positions, obj/dyn links); a == 0 detaches it and drops the report list. ABBoxCoords follows an attach.
void DYN::ChangeControlApply(unsigned long a, unsigned long b) {
    long changed = 0;
    if (b == 0 || (obj->f14 & 0x400) != 0) {
        if (b == 0 && (obj->flags & 0x10000) != 0) {
            return;
        }
        if (a != 0) {
            f31c &= ~0x20UL;
            if (snpRef == 0) {
                snpRef = SnP_Manager::po_GetManager()->po_GetSnP(0)->po_GetFreeReference();
                snpRef->SetPosOffset(&fn_8006D108(obj, 1, 1)->pos);
                snpRef->SetOldPosOffset(&obj->pt_GetMatrixOld()->pos);
                changed = 1;
                snpRef->obj = obj;
                snpRef->dyn = this;
            }
        } else {
            if (snpRef != 0) {
                SnP_Manager::po_GetManager()->po_GetSnP(0)->DestroyRef(snpRef, 0);
                snpRef = 0;
            }
            DestroyReportList();
        }
        if (changed != 0) {
            ABBoxCoords();
        }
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

// NONMATCHING: 94% logic verified; the translation add is scheduled differently
// ---- 0x800A67BC: world position of shape i into out: the shape's local position transformed by the current matrix
// (the +0x40 matrix when the shape flag bit 0 is set, else the matrix itself) plus the matrix translation.
extern "C" void fn_800A67BC(DYN* self, long i, MTH_tt_Vector3* out) {
    if (i < self->nShapes) {
        self->GetLocalPos(i, out);
        if ((self->shapes[i].flags & 1) != 0) {
            MTH_Matrix44Vec3TransformEqual(out, (const MTH_tt_Matrix44*)((char*)fn_8006D108(self->obj, 1, 1) + 0x40));
            MTH_Vec3Add(out, out, (const MTH_tt_Vector3*)((char*)fn_8006D108(self->obj, 1, 1) + 0x80));
            return;
        }
        OBJ_Mat_* cur = fn_8006D108(self->obj, 1, 1);
        MTH_Matrix44Vec3TransformEqual(out, (const MTH_tt_Matrix44*)cur);
        MTH_Vec3Add(out, out, &cur->pos);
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

// NONMATCHING: 93% logic verified; the shape base is reloaded per store in the original (layout differs)
// ---- 0x800A68D8: SetSize(i, v): shape i's size from v. Type 0: the radius at +0x10 (v.x). Type 1: box half-extents, the
// +0x10 / +0x1C (and +0x14/+0x20, +0x18/+0x24) pair is the centre -/+ 0.5 * v. Type 2: the three floats at +0x10..+0x18.
void DYN::SetSize(long i, MTH_tt_Vector3* v) {
    if (i >= nShapes) {
        return;
    }
    switch (*(unsigned char*)((char*)shapes + i * 0x28)) {
    case 0:
        *(float*)((char*)shapes + i * 0x28 + 0x10) = v->x;
        break;
    case 1:
        *(float*)((char*)shapes + i * 0x28 + 0x10) = *(float*)((char*)shapes + i * 0x28 + 0x4) - 0.5f * v->x;
        *(float*)((char*)shapes + i * 0x28 + 0x1c) = *(float*)((char*)shapes + i * 0x28 + 0x4) + 0.5f * v->x;
        *(float*)((char*)shapes + i * 0x28 + 0x14) = *(float*)((char*)shapes + i * 0x28 + 0x8) - 0.5f * v->y;
        *(float*)((char*)shapes + i * 0x28 + 0x20) = *(float*)((char*)shapes + i * 0x28 + 0x8) + 0.5f * v->y;
        *(float*)((char*)shapes + i * 0x28 + 0x18) = *(float*)((char*)shapes + i * 0x28 + 0xc) - 0.5f * v->z;
        *(float*)((char*)shapes + i * 0x28 + 0x24) = *(float*)((char*)shapes + i * 0x28 + 0xc) + 0.5f * v->z;
        break;
    case 2:
        *(float*)((char*)shapes + i * 0x28 + 0x10) = v->x;
        *(float*)((char*)shapes + i * 0x28 + 0x14) = v->y;
        *(float*)((char*)shapes + i * 0x28 + 0x18) = v->z;
        break;
    default:
        break;
    }
}
