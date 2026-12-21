// Dynamics (DYN) collision, octree and triangle walk, engine 0x800A42C4-0x800A69E0 (packet D0524).
#include "LyN/lyn.h"                        // MTH_tt_Vector3, MTH_M_VecCopy

extern "C" void* memset(void* p, int c, unsigned long n);
extern void* lbl_8054E178;                  // K3D render root (small: @sda21), +0x898 = triangle flag buffer

struct COB_tt_GameMaterial { char pad[0x10]; unsigned long f10; };
struct COB_tt_GameMaterialList_;
struct K3D_geometric_Octree;
struct K3D_geometric;
struct OBJ;
// Collision object (modifier type 0x14): geometry, game materials, optional upright cylinder.
struct COB {
    char pad0[4];
    unsigned long f4;                                              // +0x04 flags (0x2 collides, 0x100000/0x200000/0x400000 carry)
    char pad8[2];
    unsigned short type;                                           // +0x0A modifier type (0x14)
    char pad0c[0x18 - 0x0c];
    OBJ* obj;                                                      // +0x18 owner (flags +0x14: mirror x/y/z bits 28-30)
    char pad1c[0x24 - 0x1c];
    K3D_geometric* geo24;                                          // +0x24 geometry
    char pad28[0x34 - 0x28];
    COB_tt_GameMaterialList_* gml34;                               // +0x34 material list
    COB_tt_GameMaterialList_* gml38;                               // +0x38 material list of the cylinder
    unsigned short w3c;                                            // +0x3C (must be 0 to collide)
    char pad3e[2];
    unsigned long f40;                                             // +0x40 flags (tested against DYN::f2c8)
    unsigned long matId44;                                         // +0x44 cylinder material id in gml34
    unsigned long matId48;                                         // +0x48 cylinder material id in gml38
    float radius4c;                                                // +0x4C cylinder radius
    float height50;                                                // +0x50 cylinder height
    MTH_tt_Vector3 pos54;                                          // +0x54 cylinder centre (object space)
    unsigned long f60;                                             // +0x60 non-zero: has a cylinder
    static COB_tt_GameMaterial* pt_SearchGameMaterial(COB_tt_GameMaterialList_* list, unsigned long id);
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

struct OBJ_Mat_ { char pad[0x80]; MTH_tt_Vector3 pos; unsigned long f8c; };   // +0x8C bit 0: matrix has scale         // matrix record, translation at +0x80
struct OBJ_Link_ { char pad[4]; unsigned long v4; };             // OBJ +0x08 target (v4 compared to a DYN obj)
struct MTH_tt_TrMatrix;
struct OBJ {
    OBJ_Mat_* m0;                                                  // +0x00
    char pad4[4];
    OBJ_Link_* link8;                                              // +0x08 hierarchy link (father in v4)
    char pad0c[8];
    unsigned long f14;                                             // +0x14
    unsigned long flags;                                           // +0x18
    OBJ_Mat_* pt_GetMatrixOld();
    void SetMatrixTranslation(const MTH_tt_Vector3* v, unsigned long a, unsigned long b);
    void SetMatrix(const MTH_tt_TrMatrix* m, unsigned long a, unsigned long b);
    void SetMatrixOld(const MTH_tt_TrMatrix* m);
    void HieCreate(OBJ* a, OBJ* father, unsigned long c);
    void HieSetFather(OBJ* father);
};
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
// ViD::b_OBJCanApply(OBJ*, unsigned char*): the caller in fn_800A5568 never sets r5 (the second argument is unused by the callee).
extern "C" long b_OBJCanApply__3ViDFP3OBJPUc(ViD* universe, OBJ* o);
extern char lbl_8044AB20[];                                        // DYN vtable
// Shape record (0x28 bytes): type at +0, geometry vector at +4 (SetLocalPos / GetLocalPos).
struct DYN_Shape_ { unsigned char type; unsigned char flags; char pad[2]; MTH_tt_Vector3 pos; float size[6]; };

extern "C" void fn_800403C4(void* heap, void* p);
extern char lbl_804A807C[0x480];
namespace Wml {
template<class Real> class Sphere3 { public: Sphere3(); };   // defined in MTH_80010AF8.cpp
template<class Real> class Box3 { public: Box3(); };         // Wml ctor (Box3<float>)
}
inline void* operator new(unsigned long, void* p) throw() { return p; }   // placement new for the member ctors
extern "C" void fn_80120F20(void* self);                           // base ctor
extern "C" void fn_80120F5C(void* self, unsigned long a);          // base dtor
extern "C" void* memset_generic(void* p, int c, unsigned long n);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_8012107C(DYN* self, OBJ* o, DYN* n, unsigned long u);
extern "C" unsigned long fn_80076DE4(void* vid, void* table, unsigned short type, unsigned long index);
extern "C" void fn_80036E38(void* rec, MTH_tt_Matrix44* out);      // copy the matrix of a record
extern "C" long fn_80036ED0(void* rec);
extern "C" void fn_80033584(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);                         // d = normalized s
extern "C" void fn_800A2040(DYN* self, COB* other);
extern "C" void fn_8001594C(MTH_tt_Vector3* v);                                                     // v = 0
extern "C" void fn_80010CE0(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);   // d = a - b
extern "C" void fn_80015FD4(MTH_tt_Vector3* d, const MTH_tt_Vector3* s, float k);                  // d = s * k
extern "C" void fn_800A490C(DYN* self, COB* other, long i);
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
    DYN_Report_* reports;                                          // +0x24 report list (0xE8-byte records)
    long reportCount;                                              // +0x28
    long prevCount;                                                // +0x2C count before this collision pass
    long reportCap;                                                // +0x30
    unsigned long f34;                                             // +0x34 bit 0: ground contact, bit 1: other contact
    long first;                                                    // +0x38 first took report
    long head;                                                     // +0x3C last took report
    long tookCount;                                                // +0x40
    char pad44[0x64 - 0x44];
    MTH_tt_Vector3 center;                                         // +0x64 sphere centre
    char pad70[0x94 - 0x70];
    float radius;                                                  // +0x94 sphere radius
    char pad98[0xb0 - 0x98];
    COB* cob;                                                      // +0xB0 current collision object
    char padb4[0x144 - 0xb4];
    MTH_tt_Matrix44 m144;                                          // +0x144 global-to-local rotation (upright test fails)
    char pad184[0x1c4 - 0x184];
    MTH_tt_Vector3 v1c4;                                           // +0x1C4 its translation
    char pad1d0[4];
    MTH_tt_Matrix44 m1d4;                                          // +0x1D4 local-to-global rotation
    char pad214[0x234 - 0x214];
    MTH_tt_Vector3 up234;                                          // +0x234 up axis of the current frame
    char pad240[0x254 - 0x240];
    MTH_tt_Vector3 v254;                                           // +0x254 translation paired with m1d4
    char pad260[4];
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
    char pad321[3];
    unsigned long u324;                                            // +0x324 set by a bit-2 report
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

extern "C" OBJ_Mat_* fn_8006D108(OBJ* o, long a, long b);
// One-line accessors (the addi of the +0x80 translation sticks to the call)
inline MTH_tt_Vector3* DYN_ObjCurPos(OBJ* o) { return &fn_8006D108(o, 1, 1)->pos; }
inline MTH_tt_Vector3* DYN_ObjOldPos(OBJ* o) { return &o->pt_GetMatrixOld()->pos; }

// Report record (0xE8 bytes) of the DYN report list (fn_800A5BBC reads it by offset).
struct DYN_RepMat_ { char pad[0x80]; MTH_tt_Vector3 pos; char pad8c[4]; };   // copy of an OBJ matrix record (0x90)
struct DYN_Report_ {
    COB* other;                                                    // +0x00 collision object hit
    MTH_tt_Vector3 pos;                                            // +0x04 contact point
    MTH_tt_Vector3 v10;                                            // +0x10
    DYN_RepMat_ mat;                                               // +0x1C old matrix of this DYN's object, push applied to .pos
    MTH_tt_Vector3 normal;                                         // +0xAC
    MTH_tt_Vector3 dir;                                            // +0xB8 unit vector contact -> axis point
    float t;                                                       // +0xC4 fraction of the move before contact [0, 1]
    long c8;                                                       // +0xC8
    long cc;                                                       // +0xCC
    long d0;                                                       // +0xD0
    long shape;                                                    // +0xD4 shape index
    COB_tt_GameMaterial* mat1;                                     // +0xD8
    COB_tt_GameMaterial* mat2;                                     // +0xDC
    long e0;                                                       // +0xE0
    long e4;                                                       // +0xE4
};

extern MTH_tt_Vector3 lbl_80424200;                                // world up (0, 0, 1)
extern "C" MTH_tt_Vector3* __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" float fn_80016250(float x);                                                            // fabsf
extern "C" void fn_8003A818(MTH_tt_Matrix44* out, const OBJ_Mat_* m);                             // scale matrix of a record
extern "C" DYN_Report_* fn_800A76DC(DYN* self, DYN_Report_* rep);                                 // add a report
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
long MTH_b_Vec3Null(const MTH_tt_Vector3* v);
// Vector copy with a compiler-allocated paired-single register (the scheduler may reorder the halves)
#define DYN_M_VecCopyR(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _t;     asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0 } }
// Same copy, the source address evaluated first
#define DYN_M_VecCopyS(d, s) { register const MTH_tt_Vector3* _s = (s); register MTH_tt_Vector3* _d = (d); register float _t;     asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0 } }
#define DYN_M_VecCopy2(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _b; register float _a;     asm { psq_l _a, 0(_s), 0, 0; psq_l _b, 8(_s), 1, 0; psq_st _a, 0(_d), 0, 0; psq_st _b, 8(_d), 1, 0 } }
#define DYN_Max(a, b) ((float)__fsel((a) - (b), (a), (b)))

long INT_b_SphereAABBox(MTH_tt_Vector3* c, float r, MTH_tt_Vector3* mn, MTH_tt_Vector3* mx);
extern "C" void fn_8024C0EC(K3D_geometric* g);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" DYN* fn_800A5D88(DYN* self);                            // DYN::DYN() (ctor, returns this)
extern "C" OBJ_Mat_* fn_8006D108(OBJ* o, long a, long b);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void fn_800A3834(DYN* self, long a, unsigned short i, unsigned short j, unsigned short v0,
                            unsigned short v1, unsigned short v2, void* elem, MTH_tt_Vector3* lo,
                            MTH_tt_Vector3* hi, unsigned long* out, unsigned long flags);

// Quantized octree coordinate: byte b in [0,255] lerps between the octree bounds lo and hi.
#define DYN_OctreeLerp255(lo, hi, b) (((hi) * (float)(b)) / 255.0f + ((lo) * (float)(255 - (b))) / 255.0f)

// Box corner as a float array (assigned with an inline word copy; an MTH_tt_Vector3 assignment calls __as__)
struct DYN_Corner_ { float v[3]; };

// ---- 0x800A42C4: walk one octree node. Its box (mirrored by the flags of the COB's object) is tested against the DYN
// sphere; on a hit (and unless the box is the 2^32 "empty" marker), the node itself is collided, then its 0/2/4/8 sons
// are walked recursively.
void DYN::ZDMCollideOctreeNodeRecursive(long a, COB* cob, K3D_geometric_Octree* oct, unsigned short idx, unsigned long* out) {
    DYN_Corner_ mn, mx, t0, t1;
    t0.v[0] = DYN_OctreeLerp255(oct->bmin[0], oct->bmax[0], oct->nodes[idx].q[0]);
    t0.v[1] = DYN_OctreeLerp255(oct->bmin[1], oct->bmax[1], oct->nodes[idx].q[1]);
    t0.v[2] = DYN_OctreeLerp255(oct->bmin[2], oct->bmax[2], oct->nodes[idx].q[2]);
    mn = t0;
    t1.v[0] = DYN_OctreeLerp255(oct->bmin[0], oct->bmax[0], oct->nodes[idx].q[3]);
    t1.v[1] = DYN_OctreeLerp255(oct->bmin[1], oct->bmax[1], oct->nodes[idx].q[4]);
    t1.v[2] = DYN_OctreeLerp255(oct->bmin[2], oct->bmax[2], oct->nodes[idx].q[5]);
    mx = t1;
    if (cob->obj->f14 & 0x10000000) {
        float t = mx.v[0];
        mx.v[0] = -mn.v[0];
        mn.v[0] = -t;
    }
    if (cob->obj->f14 & 0x20000000) {
        float t = mx.v[1];
        mx.v[1] = -mn.v[1];
        mn.v[1] = -t;
    }
    if (cob->obj->f14 & 0x40000000) {
        float t = mx.v[2];
        mx.v[2] = -mn.v[2];
        mn.v[2] = -t;
    }
    if (4294967296.0f != mn.v[0] && INT_b_SphereAABBox(&center, radius, (MTH_tt_Vector3*)&mn, (MTH_tt_Vector3*)&mx)) {
        ZDMCollideOctreeNode(a, cob, oct, idx, out);
        unsigned short first;
        unsigned long count;
        switch (oct->nodes[idx].flags & 3) {
        case 0:
            first = 0;
            count = 0;
            break;
        case 1:
            first = oct->GetIndexFirstSon(idx);
            count = 2;
            break;
        case 2:
            first = oct->GetIndexFirstSon(idx);
            count = 4;
            break;
        case 3:
            first = oct->GetIndexFirstSon(idx);
            count = 8;
            break;
        default:
            count = 0;
            break;
        }
        for (unsigned short k = 0; k < count; k++) {
            ZDMCollideOctreeNodeRecursive(a, cob, oct, first + k, out);
        }
    }
}

// ---- 0x800A4688: index of the first son of node i (flags >> 2)
unsigned short K3D_geometric_Octree::GetIndexFirstSon(unsigned short i) {
    return (unsigned short)(nodes[i].flags >> 2);
}

// ---- 0x800A46A8: collide the sphere with the triangles of the current COB geometry. With an octree, the per-triangle flag
// buffer of the render root is cleared and the walk starts at the root node; otherwise every triangle record is tested, with
// a 4-entry move-to-front cache of game materials (triangles whose material matches the DYN mask are skipped).
// The cache lookup runs 5 steps, the fifth reads one slot past the ids, i.e. the first material pointer (original bug).
void DYN::ZDMCollideTriangles(long a, unsigned long* out) {
    MTH_tt_Vector3 v44, v38;
    COB_tt_GameMaterial* mats[4];
    long ids[4];
    K3D_geometric* geo;
    COB* s;
    DYN_TriRec_* rec;
    DYN_TriRec_* recEnd;
    unsigned short i;
    unsigned short j;
    DYN_TriElem_* p;
    DYN_TriElem_* pEnd;
    COB_tt_GameMaterial* mat;
    long id;
    s = cob;
    if ((s->f40 & f2c8) != 0) {
        return;
    }
    ComputeRejection(&v44, &v38);
    geo = s->geo24;
    if (geo == 0) {
        return;
    }
    mat = 0;
    fn_8024C0EC(geo);
    if (geo->oct != 0) {
        unsigned long n = (geo->u32_GetNumberOfTriangles() >> 5) + 1;
        memset(*(void**)((char*)lbl_8054E178 + 0x898), 0, n * 4);
        ZDMCollideOctreeNodeRecursive(a, s, geo->oct, 0, out);
        return;
    }
    ids[0] = -1;
    ids[1] = -1;
    ids[2] = -1;
    ids[3] = -1;
    rec = geo->recs;
    recEnd = rec + geo->recCount;
    for (i = 0; rec < recEnd; rec++, i++) {
        p = rec->arr1;
        pEnd = p + rec->n;
        if (rec->arr2 == 0) {
            continue;
        }
        for (j = 0; p < pEnd; p++, j++) {
            if (f2c8 != 0 && geo->f80 != 0) {
                id = (unsigned short)geo->GMatID(0, i, j);
                unsigned long k;
                for (k = 0; k < 5; k++) {
                    if (id == ids[k]) {
                        mat = mats[k];
                        break;
                    }
                    if (ids[k] == -1) {
                        break;
                    }
                }
                if (id != ids[k]) {
                    mat = COB::pt_SearchGameMaterial(s->gml34, id);
                }
                if (ids[0] != id) {
                    ids[3] = ids[2];
                    ids[2] = ids[1];
                    ids[1] = ids[0];
                    ids[0] = id;
                    mats[3] = mats[2];
                    mats[2] = mats[1];
                    mats[1] = mats[0];
                    mats[0] = mat;
                }
                if (mat != 0 && (mat->f10 & f2c8) != 0) {
                    continue;
                }
            }
            fn_800A3834(this, a, i, j, p->v[0], p->v[1], p->v[2],
                        rec->arr2 + j * 12, &v44, &v38, out, s->obj->f14);
        }
    }
}

// ---- 0x800A490C: collide shape i of this DYN (sphere, or type 2 = ellipsoid) with the upright cylinder of the other DYN
// (centre other+0x54 mirrored by the object flags, radius +0x4C, height +0x50). The work happens in the frame of this DYN
// (m144/v1C4) unless its up axis is within 0.996 of world up, in which case the cylinder is moved to the global frame
// instead. On contact (the swept centre within radius of the axis, the lateral motion overlapping), a report is filled
// (contact point, normal, push of the old matrix, time fraction, game materials of the other DYN) and added.
extern "C" void fn_800A490C(DYN* self, COB* other, long i) {
    DYN_Report_ rep;
    MTH_tt_Matrix44 sc;
    MTH_tt_Vector3 axis;
    MTH_tt_Vector3 c;
    MTH_tt_Vector3 lpos;
    MTH_tt_Vector3 cur, old, curL, oldL;
    MTH_tt_Vector3 move, moveH, moveDir, moveG;
    MTH_tt_Vector3 t0, t1, t0H, t1H;
    DYN_M_VecCopyR(&c, &other->pos54);
    if (other->obj->f14 & 0x10000000) {
        c.x = -c.x;
    }
    if (other->obj->f14 & 0x20000000) {
        c.y = -c.y;
    }
    if (other->obj->f14 & 0x40000000) {
        c.z = -c.z;
    }
    unsigned long upright = MTH_f32_Vec3DotProduct(&lbl_80424200, &self->up234) > 0.996f;
    if (upright == 1) {
        MTH_Matrix44Vec3Transform(&axis, &self->m1d4, &c);
        MTH_Vec3Add(&axis, &axis, &self->v254);
    } else {
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&axis, &c);
    }
    DYN_Shape_* sh = &self->shapes[i];
    float rad;
    float h;
    if ((long)sh->type == 2) {
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&lpos, &sh->pos);
        sh = &self->shapes[i];
        rad = DYN_Max(sh->size[0], sh->size[1]);
        h = other->height50 * sh->size[2] / rad;
    } else {
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&lpos, &sh->pos);
        h = other->height50;
        rad = self->shapes[i].size[0];
    }
    if ((self->shapes[i].flags & 1) == 0 && (fn_8006D108(self->obj, 1, 1)->f8c & 1) != 0) {
        fn_8003A818(&sc, fn_8006D108(self->obj, 1, 1));
        rad *= DYN_Max(DYN_Max(sc.m[0][0], sc.m[1][1]), sc.m[2][2]);
    }
    OBJ_Mat_* mc = fn_8006D108(self->obj, 1, 1);
    MTH_Matrix44Vec3Transform(&cur, (const MTH_tt_Matrix44*)mc, &lpos);
    MTH_Vec3Add(&cur, &cur, &mc->pos);
    OBJ_Mat_* mo = self->obj->pt_GetMatrixOld();
    MTH_Matrix44Vec3Transform(&old, (const MTH_tt_Matrix44*)mo, &lpos);
    MTH_Vec3Add(&old, &old, &mo->pos);
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&curL, &cur);
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&oldL, &old);
    if (upright == 0) {
        MTH_Matrix44Vec3Transform(&curL, &self->m144, &curL);
        MTH_Vec3Add(&curL, &curL, &self->v1c4);
        MTH_Matrix44Vec3Transform(&oldL, &self->m144, &oldL);
        MTH_Vec3Add(&oldL, &oldL, &self->v1c4);
    }
    // closest point of the cylinder axis to the old centre
    MTH_tt_Vector3 ap = axis;
    if (oldL.z > axis.z + h / 2.0f) {
        ap.z = ap.z + h / 2.0f;
    } else if (oldL.z < axis.z - h / 2.0f) {
        ap.z = ap.z - h / 2.0f;
    } else {
        ap.z = oldL.z;
    }
    MTH_tt_Vector3 d, dn, dc;
    fn_80010CE0(&d, &ap, &oldL);
    float len = PSVECMag(&d);
    fn_80010CE0(&dc, &ap, &curL);
    fn_80015FD4(&dn, &d, 1.0f / len);
    fn_80010CE0(&move, &curL, &oldL);
    fn_80010CE0(&moveG, &cur, &old);
    DYN_M_VecCopy2(&moveH, &move);
    moveH.z = 0.0f;
    if (MTH_b_Vec3Null(&moveH) == 0) {
        fn_80033584(&moveDir, &moveH);
    } else {
        fn_8001594C(&moveDir);
    }
    fn_80010CE0(&t0, &ap, &oldL);
    DYN_M_VecCopy2(&t0H, &t0);
    t0H.z = 0.0f;
    fn_80010CE0(&t1, &ap, &curL);
    DYN_M_VecCopy2(&t1H, &t1);
    t0H.z = 0.0f;                       // (sic) the original clears t0H.z again, not t1H.z
    float lat = PSVECMag(&t0H);
    lat = MTH_b_Vec3Null(&moveDir) ? lat : MTH_f32_Vec3DotProduct(&t0H, &moveDir);
    float r = rad + other->radius4c;
    float mv = MTH_f32_Vec3DotProduct(&moveH, &moveDir);
    float dist = PSVECMag(&d);
    if (lat > -r && lat < r + mv && dist <= r) {
        memset(&rep, 0, 0xE8);
        fn_80010CE0(&d, &ap, &oldL);
        float dd = PSVECMag(&d);
        MTH_tt_Vector3 push, side, slide;
        fn_80015FD4(&dn, &d, 1.0f / dd);
        fn_80015FD4(&push, &dn, dd - r);
        MTH_Vec3Add(&rep.pos, &oldL, &push);
        MTH_tt_Vector3 ap2 = axis;
        if (rep.pos.z > axis.z + h / 2.0f) {
            ap2.z = ap2.z + h / 2.0f;
        } else if (rep.pos.z < axis.z - h / 2.0f) {
            ap2.z = ap2.z - h / 2.0f;
        } else {
            ap2.z = rep.pos.z;
        }
        if (upright == 0) {
            MTH_Matrix44Vec3Transform(&rep.pos, &self->m1d4, &rep.pos);
            MTH_Vec3Add(&rep.pos, &rep.pos, &self->v254);
            MTH_Matrix44Vec3Transform(&ap2, &self->m1d4, &ap2);
            MTH_Vec3Add(&ap2, &ap2, &self->v254);
        }
        fn_80010CE0(&rep.dir, &ap2, &rep.pos);
        fn_80033584(&rep.dir, &rep.dir);
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&rep.normal, &rep.dir);
        memcpy(&rep.mat, self->obj->pt_GetMatrixOld(), 0x90);
        float ml = PSVECMag(&move);
        if (0.0f != ml) {
            rep.t = 1.0f - (r - dd) / ml;
        } else {
            rep.t = 0.0f;
        }
        if (rep.t < 0.0f) {
            rep.t = 0.0f;
        } else if (rep.t > 1.0f) {
            rep.t = 1.0f;
        }
        MTH_Vec3CrossProduct(&side, &lbl_80424200, &rep.normal);
        MTH_Vec3CrossProduct(&slide, &side, &rep.normal);
        if (MTH_b_Vec3NullEpsilon(&slide, 0.01f) == 0) {
            fn_80033584(&slide, &slide);
            if (rep.normal.z > 0.0f) {
                fn_8001594C(&slide);
            } else {
                fn_80015FD4(&slide, &slide, ml);
            }
            float vn = MTH_f32_Vec3DotProduct(&moveG, &rep.normal);
            if (rep.normal.z > 0.0f) {
                fn_80015FD4(&side, &rep.normal, 0.01f + fn_80016250(r - dd));
                fn_80010CE0(&slide, &slide, &side);
                if (rep.normal.z > 0.0f) {
                    slide.z = 0.0f;
                }
            } else {
                MTH_Vec3Add(&slide, &slide, &moveG);
                if (vn >= 0.0f) {
                    fn_80015FD4(&side, &rep.normal, vn + fn_80016250(r - dd));
                    fn_80010CE0(&slide, &slide, &side);
                }
            }
            MTH_Vec3Add(&rep.mat.pos, &rep.mat.pos, &slide);
        } else {
            __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&slide, &moveG);
            fn_80015FD4(&slide, &slide, MTH_f32_Vec3DotProduct(&slide, &rep.normal));
            fn_80010CE0(&side, &moveG, &slide);
            MTH_Vec3Add(&rep.mat.pos, &rep.mat.pos, &side);
        }
        rep.d0 = 1;
        rep.other = other;
        rep.c8 = -1;
        rep.cc = -1;
        rep.shape = i;
        rep.mat1 = COB::pt_SearchGameMaterial(other->gml34, other->matId44);
        rep.mat2 = COB::pt_SearchGameMaterial(other->gml38, other->matId48);
        rep.e4 = -1;
        fn_800A76DC(self, &rep);
    }
}

extern "C" long fn_800A78B8(DYN* self, OBJ* o);
extern long lbl_8054D148;                                          // non-zero: take the whole report matrix
extern float lbl_8054F158;                                         // FLT_MAX

// NONMATCHING: 99.8% logic verified; the &sp2C address register of the second and third passes is r27 instead of r28
// (the target keeps `moved` (r27) live there; `moved = 1` hoisted to the top of the block fixes the register but moves the li;
// type, declaration place, a named pointer local and a destination-first macro did not help; autoperm found nothing)
// ---- 0x800A5148: a != 0: move this DYN's reference pair by the relative motion of other (matrix/position passes), then
// re-run with a = 0. a == 0: collide every shape of this DYN that is not flagged (bit 1) with the triangles of other.
extern "C" void fn_800A5148(DYN* self, COB* other, long a, unsigned long* out) {
    long moved;
    DYN_RepMat_ spB8;                                              // old matrix of other with its current translation
    MTH_tt_Matrix44 sp78, sp38;
    MTH_tt_Vector3 sp2C, sp20, sp14, sp8;
    if (a != 0) {
        if ((other->obj->f14 & 0x100) == 0) {
            return;
        }
        moved = 0;
        if ((other->f4 & 0x100000) != 0) {
            MTH_tt_Vector3* oldOtherPos = (MTH_tt_Vector3*)((char*)other->obj->pt_GetMatrixOld() + 0x80);
            fn_80010CE0(&sp2C, DYN_ObjCurPos(self->obj), oldOtherPos);
            OBJ_Mat_* oldOther = other->obj->pt_GetMatrixOld();
            if (&spB8 != (DYN_RepMat_*)oldOther) {
                memcpy(&spB8, oldOther, 0x90);
            }
            DYN_M_VecCopyS(&spB8.pos, DYN_ObjCurPos(other->obj));
            MTH_TrMatrixVec3GlobalToLocal(&sp20, (const MTH_tt_TrMatrix*)other->obj->pt_GetMatrixOld(), &sp2C);
            MTH_Matrix44Vec3Transform(&sp2C, (const MTH_tt_Matrix44*)&spB8, &sp20);
            MTH_Vec3Add(&sp2C, &sp2C, DYN_ObjCurPos(other->obj));
            fn_80010CE0(&sp8, &sp2C, DYN_ObjCurPos(self->obj));
            if (MTH_b_Vec3NullEpsilon(&sp8, lbl_8054F270) == 0) {
                DYN_M_VecCopyS(&self->obj->pt_GetMatrixOld()->pos, &sp2C);
                moved = 1;
            }
        }
        if ((other->f4 & 0x200000) != 0) {
            OBJ_Mat_* oldOther = other->obj->pt_GetMatrixOld();
            if (MTH_b_Matrix44EqualEpsilon((const MTH_tt_Matrix44*)((char*)fn_8006D108(other->obj, 1, 1) + 0x40),
                                           (const MTH_tt_Matrix44*)((char*)oldOther + 0x40), lbl_8054F270, 0, 0) == 0) {
                DYN_M_VecCopyS(&sp2C, DYN_ObjCurPos(self->obj));
                fn_80010CE0(&sp2C, &sp2C, DYN_ObjCurPos(other->obj));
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
                    DYN_M_VecCopyS(&sp2C, DYN_ObjCurPos(self->obj));
                    fn_80010CE0(&sp2C, &sp2C, DYN_ObjCurPos(other->obj));
                    float k = sp78.m[0][0] - sp38.m[0][0];
                    fn_80033584(&sp20, &sp2C);
                    fn_80015FD4(&sp20, &sp20, k);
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
    fn_800A2040(self, other);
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

// ---- 0x800A5568: collide this DYN with the overlapping references of its SnP reference (a dirty-list pass first).
// The b_OBJCanApply call passes the caller's third argument register unchanged (the original does not set r5): it is
// called through its mangled symbol with the two real arguments (declared next to lbl_8054DD84).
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
                COB* d = (COB*)r->dyn;
                if (b_OBJCanApply__3ViDFP3OBJPUc(lbl_8054DD84, r->obj) != 0 && d->type == 0x14 &&
                    d->obj != self->obj && (d->f4 & 2) != 0 && d->w3c == 0 &&
                    fn_800A78B8(self, d->obj) == 0) {
                    if ((a == 0 && b != 0) || self->obj->link8 == 0 || (unsigned long)d->obj != self->obj->link8->v4) {
                        fn_800A5148(self, d, a, out);
                    }
                }
            }
        }
    }
}

// ---- 0x800A56C0: one collision pass of this DYN (a != 0: a fresh pass, the report list is reset; else the reports of this
// pass are appended). After fn_800A5568 has collided the overlapping COBs, the best new report is chosen: with flags bit 0 the
// one whose pushed position is closest to the old position among bit-31 reports, else the earliest contact time (with a
// 0.001 tolerance favouring bit-29 reports) among reports without bit 28; with flags bit 2 and nothing found, the closest
// bit-28 report. The object then takes the report's matrix (or only its translation when lbl_8054D148 is 0), ground
// contacts (bit 0) keep the old height on a fresh pass, other contacts attach the object to the COB's object when the COB
// carries (0x20000). The report is linked into the took list and returned; with no report the old position is restored
// (*noHit = 1) and NULL returned.
extern "C" DYN_Report_* fn_800A56C0(DYN* self, long a, long b, long* noHit, unsigned long* flags) {
    MTH_tt_Vector3 d;
    MTH_tt_Vector3 oldPos;
    float bestDist;
    float bestT;
    DYN_M_VecCopyS(&oldPos, &self->obj->pt_GetMatrixOld()->pos);
    *noHit = 0;
    *flags = 0;
    if (a != 0) {
        self->reportCount = 0;
        self->prevCount = 0;
        self->first = -1;
        self->head = -1;
        self->tookCount = 0;
        self->f34 &= ~3;
    } else {
        self->prevCount = self->reportCount;
    }
    fn_800A5568(self, a, b, flags);
    long best;
    unsigned long i = self->prevCount;
    if ((unsigned long)self->reportCount == i) {
        if (a != 0) {
            DYN_M_VecCopyS(&self->obj->pt_GetMatrixOld()->pos, &oldPos);
        }
        return 0;
    }
    best = -1;
    bestDist = lbl_8054F158;
    if (*flags & 1) {
        for (; (long)i < self->reportCount; i++) {
            DYN_Report_* r = &self->reports[i];
            if (r->d0 & 0x80000000) {
                fn_80010CE0(&d, &r->mat.pos, &oldPos);
                float m = PSVECMag(&d);
                if (m < bestDist) {
                    bestDist = m;
                    best = i;
                }
            }
        }
    } else {
        bestT = bestDist;
        for (; (long)i < self->reportCount; i++) {
            DYN_Report_* r = &self->reports[i];
            if ((r->d0 & 0x10000000) == 0) {
                fn_80010CE0(&d, &r->mat.pos, &oldPos);
                float m = PSVECMag(&d);
                r = &self->reports[i];
                float t = r->t;
                if (best != -1 && (self->reports[best].d0 & 0x20000000)) {
                    if (t - 0.001f < bestT && m < bestDist) {
                        bestT = t;
                        best = i;
                        bestDist = m;
                    }
                } else if (best != -1 && (self->reports[best].d0 & 0x20000000) == 0 && (r->d0 & 0x20000000)) {
                    if (t < bestT - 0.001f) {
                        bestT = t;
                        best = i;
                        bestDist = m;
                    }
                } else if (t < bestT) {
                    bestT = t;
                    best = i;
                    bestDist = m;
                }
            }
        }
    }
    if (best == -1 && (*flags & 4)) {
        for (unsigned long j = self->prevCount; (long)j < self->reportCount; j++) {
            DYN_Report_* r = &self->reports[j];
            if (r->d0 & 0x10000000) {
                fn_80010CE0(&d, &r->mat.pos, &oldPos);
                float m = PSVECMag(&d);
                if (m < bestDist) {
                    bestDist = m;
                    best = j;
                }
            }
        }
    }
    if (best == -1) {
        *noHit = 1;
        self->obj->SetMatrixTranslation(&oldPos, 1, 1);
        return 0;
    }
    DYN_Report_* r = &self->reports[best];
    MTH_tt_Vector3 dc;
    fn_80010CE0(&dc, &r->mat.pos, DYN_ObjCurPos(self->obj));
    PSVECMag(&dc);
    if (lbl_8054D148 != 0) {
        self->obj->SetMatrix((const MTH_tt_TrMatrix*)&r->mat, 1, 1);
    } else {
        self->obj->SetMatrixTranslation(&r->mat.pos, 1, 1);
    }
    if (r->d0 & 4) {
        self->u324 = 1;
    }
    r->e0 = 1;
    if (r->d0 & 1) {
        self->f34 |= 1;
        if (a != 0) {
            OBJ_Mat_* m = fn_8006D108(self->obj, 1, 1);
            m->pos.z = oldPos.z;
        }
    } else {
        self->f34 |= 2;
        self->f31c |= 0x20;
        COB* o = r->other;
        if (o->f4 & 0x20000) {
            if (self->obj->link8 == 0) {
                self->obj->HieCreate(0, o->obj, 0);
            } else {
                self->obj->HieSetFather(o->obj);
            }
        } else if (self->obj->link8 != 0) {
            self->obj->HieSetFather(0);
        }
    }
    if (a != 0) {
        self->obj->SetMatrixOld((const MTH_tt_TrMatrix*)&r->mat);
    }
    unsigned long h = self->head;
    self->tookCount++;
    if (h == -1) {
        self->first = self->head = r - self->reports;
        r->e4 = -1;
    } else {
        r->e4 = h;
        self->head = r - self->reports;
    }
    return r;
}

// ---- 0x800A5BBC: report query. Zeroes the float and word outputs and the vector, then copies one field of the report
// pt_GetReport(a, b) chosen by type: vectors at +0x4/+0x10/+0xAC/+0xB8, words at +0xD0/+0xD4, and pointer chains
// through +0xD8 (+0x0,+0x8,+0xC,+0x10) and +0xDC (+0x4). The case bodies are in the target's order (0xc8, 0xcf, 0xc9, 0xcb, 0xcc,
// 0xcd, 0xca, 0xce); the vector copies use the compiler-allocated register macro (MTH_M_VecCopy names f0, which keeps the 0.0f out of f0).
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
        DYN_M_VecCopyS(v, (MTH_tt_Vector3*)(r + 0xac));
        break;
    case 1:
        DYN_M_VecCopyS(v, (MTH_tt_Vector3*)(r + 0xb8));
        break;
    case 3:
        DYN_M_VecCopyS(v, (MTH_tt_Vector3*)(r + 0x4));
        break;
    case 4:
        DYN_M_VecCopyS(v, (MTH_tt_Vector3*)(r + 0x10));
        break;
    case 0xc8:
        *u = *(unsigned long*)(r + 0xd0);
        break;
    case 0xcf:
        *u = *(unsigned long*)(r + 0xd4);
        break;
    case 0xc9:
        p = *(char**)(r + 0xd8);
        if (p != 0) {
            *u = *(unsigned long*)(p + 0);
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
    case 0xca:
        p = *(char**)(r + 0xdc);
        if (p != 0) {
            *u = *(unsigned long*)(p + 4);
        }
        break;
    case 0xce:
        *u = *(unsigned long*)r;
        break;
    default:
        break;
    }
}

// NONMATCHING: 91.3% logic verified; the Wml member ctor calls get a null check (cmpwi/beq) from placement new, which the
// target's member initialisation does not have. Needs a real constructor: once this symbol is renamed to __ct__3DYNFv it can be
// written as DYN::DYN() with Sphere3/Box3 members (placement new with or without throw(), a char& overload, a reference to *self
// and an explicit constructor call do not remove the check).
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
    fn_80120F5C(this, a);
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
    if (a != 0) {
        delete this;           // the delete expression carries the this != 0 test itself
    }
}

// ---- 0x800A6048: deleting destructor (no members to destroy); frees the block when flag > 0
DYN::~DYN() {
}

// Shape append without default geometry (ShapeAdd with flag 0), expanded in place by po_Duplicate for types 0 and 2;
// idx receives the index of the new shape.
#define DYN_M_ShapeAddRaw(d, t, idx) {                                                                      if ((d)->nShapes == 0) {                                                                                    (d)->shapes = (DYN_Shape_*)fn_8001CBD8(lbl_804A807C, 0x28);                                         } else {                                                                                                    (d)->shapes = (DYN_Shape_*)fn_800404E8(lbl_804A807C, (d)->shapes, ((d)->nShapes + 1) * 0x28);       }                                                                                                       memset_generic((char*)(d)->shapes + (d)->nShapes * 0x28, 0, 0x28);                                      (d)->shapes[(d)->nShapes].type = (unsigned char)(t);                                                    (d)->nShapes++;                                                                                         idx = (d)->nShapes - 1;                                                                             }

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
    for (unsigned long i = 0; i < (unsigned long)nShapes; i++) {
        long idx;
        switch (shapes[i].type) {
        case 0:
            DYN_M_ShapeAddRaw(n, 0, idx);
            memcpy(&n->shapes[idx].pos, &shapes[i].pos, 0x10);
            break;
        case 2:
            DYN_M_ShapeAddRaw(n, 2, idx);
            memcpy(&n->shapes[idx].pos, &shapes[i].pos, 0x18);
            break;
        case 1:
            idx = n->ShapeAdd(1, 0);
            memcpy(&n->shapes[idx].pos, &shapes[i].pos, 0x24);
            break;
        default:
            idx = -1;
            break;
        }
        if (idx >= 0) {
            n->shapes[idx].type = shapes[i].type;
            n->shapes[idx].flags = shapes[i].flags;
        }
    }
    memcpy(n->box2d8, box2d8, 0x48);
    fn_8012107C(this, o, n, u);
    if (n->RegisterToSnPIfApplyable() != 0) {
        n->ABBoxCoords();
    }
    return n;
}

// ---- 0x800A6098 (defined after po_Duplicate, out of address order: po_Duplicate calls it out of line): append a shape of the given type (its geometry is set to the default for the type when flag != 0).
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
        switch (type) {
        case 0:
            fn_80017540((MTH_tt_Vector3*)((char*)shapes + nShapes * 0x28 + 4), 0.0f, 0.0f, 0.0f);
            *(float*)((char*)shapes + nShapes * 0x28 + 0x10) = 1.0f;
            break;
        case 1:
            fn_80017540((MTH_tt_Vector3*)((char*)shapes + nShapes * 0x28 + 4), 0.0f, 0.0f, 0.0f);
            fn_80017540((MTH_tt_Vector3*)((char*)shapes + nShapes * 0x28 + 0x10), -0.5f, -0.5f, -0.5f);
            fn_80017540((MTH_tt_Vector3*)((char*)shapes + nShapes * 0x28 + 0x1c), 0.5f, 0.5f, 0.5f);
            break;
        case 2:
            fn_80017540((MTH_tt_Vector3*)((char*)shapes + nShapes * 0x28 + 4), 0.0f, 0.0f, 0.0f);
            fn_80017540((MTH_tt_Vector3*)((char*)shapes + nShapes * 0x28 + 0x10), 0.5f, 0.5f, 1.0f);
            break;
        }
    }
    nShapes++;
    return nShapes - 1;
}

// ---- 0x800A6544: after a matrix re-allocation, re-point the SnP reference at the new matrix positions
void DYN::AfterMatrixReAlloc() {
    if (snpRef != 0) {
        snpRef->SetPosOffset(DYN_ObjCurPos(obj));
        snpRef->SetOldPosOffset(DYN_ObjOldPos(obj));
    }
}

// NONMATCHING: 98.5% logic verified; the b == 0 / flags 0x10000 test branches to the body (beq + b) in the original
// (tried: early return, nested ifs, !(&&), one combined condition, else return, goto: all compile to a single bne to the end)
// ---- 0x800A65A8: ChangeControlApply(a, b). With b == 0 (or a moving object), a != 0 attaches the SnP reference when there is
// none (current and old positions, obj/dyn links); a == 0 detaches it and drops the report list. ABBoxCoords follows an attach.
void DYN::ChangeControlApply(unsigned long a, unsigned long b) {
    SnP_Reference* r;
    long changed = 0;
    if (b == 0 || (obj->f14 & 0x400) != 0) {
        if (b != 0 || (obj->flags & 0x10000) == 0) {
            if (a != 0) {
                f31c &= ~0x20UL;
                if (snpRef == 0) {
                    snpRef = SnP_Manager::po_GetManager()->po_GetSnP(0)->po_GetFreeReference();
                    snpRef->SetPosOffset(DYN_ObjCurPos(obj));
                    snpRef->SetOldPosOffset(DYN_ObjOldPos(obj));
                    changed = 1;
                    snpRef->obj = obj;
                    snpRef->dyn = this;
                }
            } else {
                r = snpRef;
                if (r != 0) {
                    SnP_Manager::po_GetManager()->po_GetSnP(0)->DestroyRef(r, 0);
                    snpRef = 0;
                }
                DestroyReportList();
            }
            if (changed != 0) {
                ABBoxCoords();
            }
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

// ---- 0x800A67BC: world position of shape i into out: the shape's local position transformed by the current matrix
// (the +0x40 matrix when the shape flag bit 0 is set, else the matrix itself) plus the matrix translation.
extern "C" void fn_800A67BC(DYN* self, long i, MTH_tt_Vector3* out) {
    if (i < self->nShapes) {
        self->GetLocalPos(i, out);
        if ((self->shapes[i].flags & 1) != 0) {
            MTH_Matrix44Vec3TransformEqual(out, (const MTH_tt_Matrix44*)((char*)fn_8006D108(self->obj, 1, 1) + 0x40));
            MTH_Vec3Add(out, out, DYN_ObjCurPos(self->obj));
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

// ---- 0x800A68D8: SetSize(i, v): shape i's size from v. Type 0: the radius at +0x10 (v.x). Type 1: box half-extents, the
// +0x10 / +0x1C (and +0x14/+0x20, +0x18/+0x24) pair is the centre -/+ 0.5 * v. Type 2: the three floats at +0x10..+0x18.
void DYN::SetSize(long i, MTH_tt_Vector3* v) {
    if (i >= nShapes) {
        return;
    }
    switch (shapes[i].type) {      // lbzx on the shape base; the case bodies recompute the address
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
