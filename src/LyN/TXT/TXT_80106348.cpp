// VIS bounding-volume collision, render/visibility state, shadow and display matrix updates, gizmo link and the
// VIS entry-list natives, packet D0302: 0x80106348-0x80109354 (18 functions; UpdateBoneBV 0x80106C34 and
// fn_80107478 are not written yet).
// VIS fields used here: +0x4 flags, +0x18 ref object (its +0x14 is the geometric id, +0x18 its flags, +0x74 a
// byte, +0x84 a pointer to a pointer), +0x20 K3D_GraphicInstance, +0x24 BV change stamp, +0x30 flags, +0x48 shadow
// matrix, +0xD8 bone flag, +0xE0 current table, +0xF1 render mode byte, +0x168 vertex format, +0x11C/+0x120/+0x124/
// +0x128 vertex format ids, +0x198 entry list (8-byte records: +0 resolved table, +4 u16 id), +0x19C entry count,
// +0x1A8 shadow instance. The VIS vtable has 22+ slots: UpdateRenderState calls slot 21 (vtable +0x5C).
#include "LyN/lyn.h"                        // MTH_tt_Vector3, MTH_M_VecCopy

struct MTH_tt_TrMatrix;
struct ViD_tt_RayCast;
struct INT_tt_RayCast;
struct BV_OOBox;
class BV_BoundingVolume {                   // type word +0x00, vptr +0x04 (CodeWarrior: after the first member)
public:
    unsigned long type;
    virtual void Vf0();
    virtual void Vf1();
    virtual void Vf2();
    virtual void Vf3();
    virtual void Vf4();
    virtual void Vf5();
    virtual void Vf6();
    virtual void Vf7();
    virtual void Vf8();
    virtual void Vf9();
    virtual void ToOOBox(BV_OOBox&) const;  // vtable +0x30
    void Release();
};
class BV_OOBox : public BV_BoundingVolume {
public:
    char pad08[0x8];
    MTH_tt_Vector3 center;                  // 0x10
    MTH_tt_Vector3 half;                    // 0x1C half size
    void Build(const MTH_tt_Vector3&, const MTH_tt_Vector3&);
};
template <class T> struct TOOdynpool {
    struct PoolHeader {                     // one page of the pool
        unsigned long freeHead;             // 0x00
        unsigned long n;                    // 0x04 items in the page
        unsigned long used;                 // 0x08
        char* items;                        // 0x0C
        T* po_AllocItem();
    };
};
struct VIS_BVPool_ {                        // TOOvector of pages
    TOOdynpool<BV_OOBox>::PoolHeader** data; // 0x00
    unsigned long count;                    // 0x04
    unsigned long max;                      // 0x08
    unsigned long n;                        // 0x0C items per new page
    unsigned long align;                    // 0x10
};
struct VIS_Bone_ {                          // bone record: id, then the bone matrix (rows +0x4/+0x14/+0x24, pos +0x34)
    unsigned short id;
    char pad02[0x32];
    MTH_tt_Vector3 pos;                     // 0x34
};
struct VIS_SkelNode_ {                      // animation node list (kind from slot 4)
    virtual void Vf0();
    virtual void Vf1();
    virtual void Vf2();
    virtual void Vf3();
    virtual long Vf4();                     // vtable +0x18
    long a4;
    VIS_SkelNode_* next;                    // 0x08
    char pad0C[0x10];
    VIS_Bone_** bones;                      // 0x1C
    char pad20[0x4];
    unsigned short count;                   // 0x24
};
struct VIS_SkelSrc_ {                       // object at K3D_VisualInstance +0xB8
    virtual void Vf0();
    virtual void Vf1();
    virtual void* Vf2(long);                // vtable +0x10
};
struct K3D_VertexFormat;
struct K3D_GizmosArray;

struct K3D_geometric {
    long bComputeBV(MTH_tt_TrMatrix*, MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_Vector3*, unsigned long);
    long b_CollisionAgainstTriangle(MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_Vector3*, unsigned long);
    long b_CollisionAgainstSphere(MTH_tt_Vector3*, float, unsigned long);
    long b_CollisionAgainstBox(MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_TrMatrix*, unsigned long);
    long b_RayCast(MTH_tt_TrMatrix*, MTH_tt_Vector3*, MTH_tt_Vector3*, INT_tt_RayCast*, unsigned long*, unsigned long*,
                   unsigned long*, unsigned long*, unsigned long (*)(unsigned long), unsigned long (*)(unsigned long),
                   unsigned long, float);
};
struct MDF {
    K3D_geometric* po_GetGeometric(long);
};
struct K3D_GraphicInstance {
    virtual void Vf0();
    virtual void Vf1();                     // vtable +0xC (slot 1): called with no argument by po_UpdateBVChange
    virtual void Vf2();
    virtual void Vf3(void*);                // vtable +0x14 (slot 3): called by UpdateRenderState
    void SetMatrix(const MTH_tt_TrMatrix&);
    void SetBV(BV_BoundingVolume*);
};
struct K3D_VisualInstance : K3D_GraphicInstance {};
struct K3D_ShadowInstance {
    virtual void Vf0();
    virtual void Vf1(long);                 // vtable +0xC (slot 1): called with 0 by UpdateShadowBV
    void SetMatrix(const MTH_tt_TrMatrix*);
};
struct K3D_GizmosArray {
    void LinkClientInstance(K3D_VisualInstance*);
};
struct K3D_Scene {
    void RegisterInstanceVisibility(K3D_GraphicInstance*, const unsigned short*, unsigned short);
    void UnregisterInstance2D(K3D_GraphicInstance*);
};
struct K3D_VertexFormatManager {
    void ReleaseVertexFormat(K3D_VertexFormat*);
    void SetVertexFormat(K3D_VertexFormat**, unsigned long);
};
struct VIS_FmtSource {                      // object at +0xD8: slot 6 (vtable +0x20) gives the vertex format bits
    virtual void Vf0();
    virtual void Vf1();
    virtual void Vf2();
    virtual void Vf3();
    virtual void Vf4();
    virtual void Vf5();
    virtual unsigned long Vf6();
};

class VIS : public MDF {
public:
    virtual void Vf0();
    virtual void Vf1();
    virtual void Vf2();
    virtual void Vf3();
    virtual void Vf4();
    virtual void Vf5();
    virtual void Vf6();
    virtual void Vf7();
    virtual void Vf8();
    virtual void Vf9();
    virtual void Vf10();
    virtual void Vf11();
    virtual void Vf12();
    virtual void Vf13();
    virtual void Vf14();
    virtual void Vf15();
    virtual void Vf16();
    virtual void Vf17();
    virtual void Vf18();
    virtual void Vf19();
    virtual void Vf20();
    virtual void Vf21();                    // vtable +0x5C: called by UpdateRenderState
    long bComputeBV(MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_Vector3*);
    long b_RayCast(MTH_tt_Vector3*, MTH_tt_Vector3*, ViD_tt_RayCast*, float);
    long b_CollisionAgainstTriangle(MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_TrMatrix*);
    long b_CollisionAgainstSphere(MTH_tt_Vector3*, float, MTH_tt_TrMatrix*);
    long b_CollisionAgainstBox(MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_TrMatrix*);
    void ComputeVertexFormat();
    void UpdateRenderState(unsigned char);
    void SetGizmo(K3D_GizmosArray*);
    unsigned long po_UpdateBVChange(BV_BoundingVolume*);
    long SymmetrizeIfNeeded(unsigned long, unsigned long);
    void UpdateShadowBV();
    void UpdateBoneBV(K3D_VisualInstance&);
    char pad04[0x1c];
    K3D_VisualInstance vis;                 // 0x20
};

#define VIS_U32(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define VIS_PTR(p, o) (*(char**)((char*)(p) + (o)))

extern char* lbl_8054DDF0;                  // script-VM globals (pointer)
extern char* lbl_8054DD84;                  // ViD singleton (universe)
extern char* lbl_8054E178;                  // K3D render root
extern char* lbl_8054E090;                  // K3D engine (scene at +0x10)
extern void* lbl_8054DE70;                  // current ray record
extern char lbl_804271D8[];                 // assert/trace record
extern "C" void* fn_8006D108(void* obj, long a, long b);       // -> MTH_tt_TrMatrix* of an object
extern "C" unsigned long fn_80076DE4(void* vid, void* table, unsigned short type, unsigned long index);   // ViD::po_ModifierGetByType
extern "C" void fn_8006D598(void*, ...);
extern "C" long fn_8007E2C0();              // VM pop long
extern "C" unsigned long fn_8022AC14(void*);
extern "C" void fn_8022A8A8(void*);
extern "C" void fn_8021DCF0(void* scene, void* inst);
// NONMATCHING: 95% loop store order and register allocation
extern "C" void fn_80109114(char* vis, long value);
void LOA_AddRefToAddress(void* p, long n);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* out, const MTH_tt_TrMatrix* m);
void MTH_TrMatrixVertex3Transform(MTH_tt_Vector3* out, const MTH_tt_TrMatrix* m, const MTH_tt_Vector3* v);
unsigned long VIS_b_SkipElement(unsigned long);

// Resolve the pending request packed in the state word (common prologue of the VIS natives, see VIS_8010A178.cpp).
#define VIS_RESOLVE_PENDING()                                                                     \
    {                                                                                             \
        char* s_ = lbl_8054DDF0 + 0x20000;                                                        \
        unsigned long v_ = VIS_U32(s_, 0x380C);                                                   \
        if (v_ & 1) {                                                                             \
            if (v_ & 0x10000) {                                                                   \
                VIS_U32(lbl_8054DDF0, 0x2380C) = (unsigned long)fn_80076DE4(                      \
                    lbl_8054DD84, VIS_PTR(lbl_8054DD84, 0xc) + 0x18, (v_ & 0xFFFF0000) >> 17,     \
                    (unsigned short)((v_ & 0xFFFF) >> 1));                  \
            } else {                                                                              \
                VIS_U32(lbl_8054DDF0, 0x2380C) = (unsigned long)fn_80076DE4(                      \
                    lbl_8054DD84, VIS_PTR(s_, 0x3804) + 0x2c, (v_ & 0xFFFF0000) >> 17,            \
                    (unsigned short)((v_ & 0xFFFF) >> 1));                  \
            }                                                                                     \
        }                                                                                         \
    }

// Dequeue the current target (the next one moves into its place).
#define VIS_DEQUEUE(dst)                                                                          \
    {                                                                                             \
        (dst) = (char*)VIS_U32(lbl_8054DDF0, 0x2380C);                                            \
        VIS_U32(lbl_8054DDF0, 0x2380C) = VIS_U32(lbl_8054DDF0, 0x23810);                          \
    }

extern "C" void* fn_8010922C(char* tbl, unsigned short id);
extern VIS_BVPool_* lbl_8054DB48;           // BV_OOBox pool
extern char lbl_804A807C[0x480];            // engine heap
extern "C" unsigned long* fn_802CC540(long);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, void* owner);
extern "C" long fn_800179D0(void* pool, unsigned long n);
extern "C" void* __ct__8BV_OOBoxFv(void*);
extern "C" unsigned short fn_800F9960(void* mod, void* obj);
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);
void MTH_Vec3AddEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void* memset(void* d, int c, unsigned long n);
extern "C" void fn_80025B18(void* table, unsigned long key, void* entry);   // callback table registration
extern char lbl_804B2904[0x28];             // callback table (keyed by owner id + kind << 16)
struct VIS_CbEntry_ { void* fn; unsigned long key; unsigned long pad; };     // entry passed to fn_80025B18
struct VIS_CbOwner_ { char pad[0xA]; unsigned short id; };                  // owner of the callbacks (id at +0xA)

extern "C" long fn_80106348() {
    return 1;
}

// The original passes no float to K3D_geometric::b_RayCast: the callee receives whatever is left in f1 (called
// through its symbol without the float argument to reproduce this, as in COB::b_RayCast). The ray record keeps
// the hit visual (+0x44), its element (+0x40, from the geometric's table at +0x60) and the hint cells.
extern "C" long b_RayCast__13K3D_geometricFP15MTH_tt_TrMatrixP14MTH_tt_Vector3P14MTH_tt_Vector3P14INT_tt_RayCastPUlPUlPUlPUlPFUl_UlPFUl_UlUlf(
    K3D_geometric* g, MTH_tt_TrMatrix* m, MTH_tt_Vector3* a, MTH_tt_Vector3* b, INT_tt_RayCast* rc, unsigned long* p0,
    unsigned long* p1, unsigned long* p2, unsigned long* p3, unsigned long (*f0)(unsigned long),
    unsigned long (*f1)(unsigned long), unsigned long flags);
#define K3D_b_RayCast_NoRadius b_RayCast__13K3D_geometricFP15MTH_tt_TrMatrixP14MTH_tt_Vector3P14MTH_tt_Vector3P14INT_tt_RayCastPUlPUlPUlPUlPFUl_UlPFUl_UlUlf
long VIS::b_RayCast(MTH_tt_Vector3* a, MTH_tt_Vector3* b, ViD_tt_RayCast* ray, float) {
    char* r = (char*)ray;
    if (!(VIS_U32(VIS_PTR(this, 0x18), 0x14) & 0x40)) {
        return 0;
    }
    if (!(VIS_U32(this, 0x4) & 0x8)) {
        return 0;
    }
    if (VIS_U32(this, 0x4) & 0x10000) {
        return 0;
    }
    if (!VIS_U32(this, 0xd8) || !this->po_GetGeometric(-1)) {
        return 0;
    }
    if (VIS_U32(r, 0x48) != (unsigned long)this) {
        VIS_U32(r, 0x48) = 0;
        VIS_U32(r, 0x4c) = 0xFFFFFFFF;
        VIS_U32(r, 0x50) = 0xFFFFFFFF;
        VIS_U32(r, 0x54) = 0xFFFFFFFF;
        VIS_U32(r, 0x58) = 0xFFFFFFFF;
    }
    void* m = fn_8006D108(VIS_PTR(this, 0x18), 1, 1);
    VIS_U32(r, 0x38) = VIS_U32(this, 0xe0);
    VIS_U32(r, 0x3c) = 0;
    lbl_8054DE70 = ray;
    char* saved = VIS_PTR(lbl_8054E178, 0x430);
    VIS_PTR(lbl_8054E178, 0x430) = (char*)this + 0x20;
    VIS_U32(lbl_8054E178, 0x428) = VIS_PTR(lbl_8054E178, 0x430) ? *(unsigned char*)(VIS_PTR(lbl_8054E178, 0x430) + 0xCC) : 0;
    unsigned long skip = VIS_U32(lbl_8054DD84, 0x7790) != 0 ? (unsigned long)VIS_b_SkipElement : 0;
    if (K3D_b_RayCast_NoRadius(this->po_GetGeometric(-1), (MTH_tt_TrMatrix*)m, a, b, (INT_tt_RayCast*)ray,
            (unsigned long*)(r + 0x30), (unsigned long*)(r + 0x34), (unsigned long*)(r + 0x4c),
            (unsigned long*)(r + 0x50), (unsigned long (*)(unsigned long))skip, 0, VIS_U32(VIS_PTR(this, 0x18), 0x14))) {
        if (VIS_U32(this->po_GetGeometric(-1), 0x60)) {
            VIS_U32(r, 0x40) = *(unsigned short*)(VIS_PTR(this->po_GetGeometric(-1), 0x60) + VIS_U32(r, 0x30) * 0x18 + 0x4);
        } else {
            VIS_U32(r, 0x40) = 0xFFFFFFFF;
        }
        VIS_PTR(lbl_8054E178, 0x430) = saved;
        VIS_U32(lbl_8054E178, 0x428) = VIS_PTR(lbl_8054E178, 0x430) ? *(unsigned char*)(VIS_PTR(lbl_8054E178, 0x430) + 0xCC) : 0;
        VIS_U32(r, 0x44) = (unsigned long)this;
        return 1;
    }
    VIS_PTR(lbl_8054E178, 0x430) = saved;
    VIS_U32(lbl_8054E178, 0x428) = VIS_PTR(lbl_8054E178, 0x430) ? *(unsigned char*)(VIS_PTR(lbl_8054E178, 0x430) + 0xCC) : 0;
    return 0;
}

// VIS::bComputeBV: the geometric's BV from the object's matrix (ref +0x14 is the id).
// NONMATCHING: 99% register allocation only
long VIS::bComputeBV(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c, MTH_tt_Vector3* d) {
    if (!this->po_GetGeometric(-1)) {
        return 0;
    }
    void* m;
    char* ref = VIS_PTR(this, 0x18);
    m = fn_8006D108(ref, 1, 1);
    return this->po_GetGeometric(-1)->bComputeBV((MTH_tt_TrMatrix*)m, a, b, c, d, VIS_U32(ref, 0x14));
}

// NONMATCHING: 99% register allocation only
long VIS::b_CollisionAgainstTriangle(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c, MTH_tt_TrMatrix* m) {
    if (!this->po_GetGeometric(-1)) {
        return 0;
    }
    if (!(VIS_U32(this, 0x4) & 0x2)) {
        return 0;
    }
    if (VIS_U32(this, 0x4) & 0x40000) {
        return 0;
    }
    unsigned long inv[0x24];                // MTH_tt_TrMatrix (0x90 bytes)
    MTH_TrMatrixInvert((MTH_tt_TrMatrix*)inv, m);
    MTH_tt_Vector3 ta, tb, tc;
    MTH_TrMatrixVertex3Transform(&ta, (MTH_tt_TrMatrix*)inv, a);
    MTH_TrMatrixVertex3Transform(&tb, (MTH_tt_TrMatrix*)inv, b);
    MTH_TrMatrixVertex3Transform(&tc, (MTH_tt_TrMatrix*)inv, c);
    return this->po_GetGeometric(-1)->b_CollisionAgainstTriangle(&ta, &tb, &tc, VIS_U32(VIS_PTR(this, 0x18), 0x14));
}

// NONMATCHING: 99% register allocation only
long VIS::b_CollisionAgainstSphere(MTH_tt_Vector3* center, float radius, MTH_tt_TrMatrix* m) {
    if (!this->po_GetGeometric(-1)) {
        return 0;
    }
    if (!(VIS_U32(this, 0x4) & 0x2)) {
        return 0;
    }
    if (VIS_U32(this, 0x4) & 0x40000) {
        return 0;
    }
    unsigned long inv[0x24];                // MTH_tt_TrMatrix (0x90 bytes)
    MTH_TrMatrixInvert((MTH_tt_TrMatrix*)inv, m);
    MTH_tt_Vector3 local;
    MTH_TrMatrixVertex3Transform(&local, (MTH_tt_TrMatrix*)inv, center);
    return this->po_GetGeometric(-1)->b_CollisionAgainstSphere(&local, radius, VIS_U32(VIS_PTR(this, 0x18), 0x14));
}

long VIS::b_CollisionAgainstBox(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_TrMatrix* m) {
    if (!this->po_GetGeometric(-1)) {
        return 0;
    }
    if (!(VIS_U32(this, 0x4) & 0x2)) {
        return 0;
    }
    if (VIS_U32(this, 0x4) & 0x40000) {
        return 0;
    }
    return this->po_GetGeometric(-1)->b_CollisionAgainstBox(a, b, m, VIS_U32(VIS_PTR(this, 0x18), 0x14));
}

// NONMATCHING: 97% register allocation of the loop counters (target keeps the offset in r27 and the format in r30)
void VIS::ComputeVertexFormat() {
    if (VIS_U32(this, 0xd8) == 0) {
        K3D_VertexFormatManager* mgr = (K3D_VertexFormatManager*)VIS_PTR(lbl_8054E178 + 0x20000, -0x61a8);
        mgr->ReleaseVertexFormat((K3D_VertexFormat*)VIS_PTR(this, 0x168));
        VIS_PTR(this, 0x168) = 0;
        return;
    }
    char* saved = VIS_PTR(lbl_8054E178, 0x430);
    VIS_PTR(lbl_8054E178, 0x430) = 0;
    unsigned long fmt = ((VIS_FmtSource*)VIS_PTR(this, 0xd8))->Vf6();
    char* geo = (char*)this->po_GetGeometric(-1);
    long id11c = (long)VIS_U32(this, 0x11c);
    if (id11c == -1 && (long)VIS_U32(this, 0x120) == -2) {
        VIS_U32(this, 0x124) = 0xFFFFFFFE;
        fmt |= 0x1000;
        VIS_U32(this, 0x128) = 0xFFFFFFFF;
        VIS_U32(geo, 0x10) |= 0x1000;
    } else if (id11c == -2) {
        VIS_U32(this, 0x124) = 0xFFFFFFFE;
        fmt |= 0x1000;
        VIS_U32(geo, 0x10) |= 0x1000;
    } else if ((long)VIS_U32(this, 0x120) == -2) {
        VIS_U32(this, 0x128) = 0xFFFFFFFE;
        fmt |= 0x2000;
        VIS_U32(geo, 0x10) |= 0x2000;
    }
    for (unsigned long i = 0, off = 0; i < VIS_U32(this->po_GetGeometric(-1), 0x44); i++, off += 0x14) {
        unsigned long e = VIS_U32(VIS_PTR(geo, 0x48), off);
        if ((long)VIS_U32(this, 0x11c) == (long)e) {
            fmt |= 0x1000;
            VIS_U32(geo, 0x10) = VIS_U32(geo, 0x10) | 0x1000;
            if ((fmt & 0x3000) == 0x3000) {
                break;
            }
        } else if ((long)VIS_U32(this, 0x120) == (long)e) {
            fmt |= 0x2000;
            VIS_U32(geo, 0x10) = VIS_U32(geo, 0x10) | 0x2000;
            if ((fmt & 0x3000) == 0x3000) {
                break;
            }
        }
    }
    char* cur = VIS_PTR(this, 0x168);
    if (!cur || VIS_U32(cur, 0) != fmt) {
        K3D_VertexFormatManager* mgr = (K3D_VertexFormatManager*)VIS_PTR(lbl_8054E178 + 0x20000, -0x61a8);
        mgr->SetVertexFormat((K3D_VertexFormat**)((char*)this + 0x168), fmt);
    }
    VIS_PTR(lbl_8054E178, 0x430) = saved;
}

void VIS::UpdateRenderState(unsigned char) {
    long e0 = 0;
    long d8 = 0;
    long showB;
    long showA;
    unsigned long refFlags = VIS_U32(VIS_PTR(this, 0x18), 0x18);
    if ((refFlags & 0x800) && VIS_U32(this, 0xd8)) {
        d8 = 1;
    }
    if (d8 && VIS_U32(this, 0xe0)) {
        e0 = 1;
    }
    showA = 0;
    if (e0 && (VIS_U32(this, 0x4) & 0x8)) {
        showA = 1;
    }
    showB = 0;
    if ((refFlags & 0x800000) && VIS_U32(this, 0xd8) && (VIS_U32(this, 0x4) & 0x8)) {
        showB = 1;
    }
    this->Vf21();
    long m = *(unsigned char*)(VIS_PTR(this, 0x18) + 0x75);
    unsigned char mode;
    switch (m) {
    default:
        mode = 0;
        break;
    case 1:
        mode = 1;
        break;
    case 2:
        mode = 2;
        break;
    case 3:
        mode = 3;
        break;
    }
    *(unsigned char*)((char*)this + 0xf1) = mode;
    if (showB) {
        this->vis.Vf3((void*)VIS_PTR(lbl_8054E178, 0xd2c));
        fn_8021DCF0(VIS_PTR(lbl_8054E090, 0x10), &this->vis);
    } else {
        ((K3D_Scene*)VIS_PTR(lbl_8054E090, 0x10))->UnregisterInstance2D(&this->vis);
    }
    if (showA) {
        char* ref = VIS_PTR(this, 0x18);
        ((K3D_Scene*)VIS_PTR(lbl_8054E090, 0x10))->RegisterInstanceVisibility(
            &this->vis, (const unsigned short*)(ref + 0x64), *(unsigned char*)(ref + 0x74));
    } else {
        ((K3D_Scene*)VIS_PTR(lbl_8054E090, 0x10))->RegisterInstanceVisibility(
            &this->vis, 0, 0);
    }
    char* sh = VIS_PTR(this, 0x1a8);
    if (sh) {
        char* ref = VIS_PTR(this, 0x18);
        if ((VIS_U32(ref, 0x18) & 0x800) && (VIS_U32(this, 0x4) & 0x8) && (VIS_U32(sh, 0xd0) & 0x40000) &&
            (VIS_U32(sh, 0xd0) & 0x2000000)) {
            ((K3D_Scene*)VIS_PTR(lbl_8054E090, 0x10))->RegisterInstanceVisibility(
                (K3D_GraphicInstance*)sh, (const unsigned short*)(ref + 0x64), *(unsigned char*)(ref + 0x74));
        } else {
            ((K3D_Scene*)VIS_PTR(lbl_8054E090, 0x10))->RegisterInstanceVisibility((K3D_GraphicInstance*)sh, 0, 0);
        }
    }
}

void VIS::SetGizmo(K3D_GizmosArray* g) {
    g->LinkClientInstance((K3D_VisualInstance*)((char*)this + 0x20));
}

// The visual's vtable slot 1 gives the BV: a change in the render mode (+0x24) refreshes the shadow.
unsigned long VIS::po_UpdateBVChange(BV_BoundingVolume*) {
    unsigned long old = VIS_U32(this, 0x24);
    this->vis.Vf1();
    char* ref = VIS_PTR(this, 0x18);
    if ((VIS_U32(ref, 0x18) & 0x20000000) && VIS_U32(this, 0xd8)) {
        this->UpdateBoneBV(this->vis);
    }
    if (VIS_U32(this, 0x24) != old) {
        this->UpdateShadowBV();
    }
    return VIS_U32(this, 0x24);
}

long VIS::SymmetrizeIfNeeded(unsigned long a, unsigned long b) {
    if ((a ^ b) & 0x70000000) {
        unsigned long f = VIS_U32(this, 0x28) & ~7UL;
        VIS_U32(this, 0x28) = f;
        if (b & 0x10000000) {
            f |= 1;
            VIS_U32(this, 0x28) = f;
        }
        if (b & 0x20000000) {
            VIS_U32(this, 0x28) |= 2;
        }
        if (b & 0x40000000) {
            VIS_U32(this, 0x28) |= 4;
        }
        if ((long)VIS_U32(this, 0x188) != -1) {
            VIS_U32(this, 0x188) = 0;
        }
    }
    return 1;
}

void VIS::UpdateShadowBV() {
    K3D_ShadowInstance* sh = (K3D_ShadowInstance*)VIS_PTR(this, 0x1a8);
    if (sh && (VIS_U32(sh, 0xd0) & 0x40000)) {
        sh->Vf1(0);
        sh = (K3D_ShadowInstance*)VIS_PTR(this, 0x1a8);
        if (!(VIS_U32(sh, 0xd0) & 0x2000000)) {
            char* ref = VIS_PTR(this, 0x18);
            char* p = VIS_PTR(ref, 0x84);
            char* base = p ? *(char**)p : 0;
            char* obj = (char*)fn_80076DE4(lbl_8054DD84, base + 0x2c, 6, 0);
            ((K3D_ShadowInstance*)VIS_PTR(obj, 0x98))->Vf1(0);
        }
    }
}

// new BV_OOBox: TOOdynpool<BV_OOBox>::po_Alloc inlined (first page with a free item, otherwise a new page: header
// 0x10 rounded to the pool alignment + n items of 0x28 bytes with the free list 0,1,..,n-1,-1, pushed on the page
// vector (grow x1.5+4, at most x2, at least 4), then the item comes from the last page).
inline __attribute__((always_inline)) BV_OOBox* VIS_NewOOBox(VIS_BVPool_* pool) {
    unsigned long align;
    unsigned long hdr;
    TOOdynpool<BV_OOBox>::PoolHeader* pg;
    unsigned long size;
    unsigned long c;
    unsigned long k;
    for (k = 0; k < pool->count; k++) {
        BV_OOBox* item = pool->data[k]->po_AllocItem();
        if (item) {
            return item;
        }
    }
    align = pool->align;
    unsigned long rem = 0x10 % align;
    hdr = (rem ? align - rem : 0) + 0x10;
    size = hdr + pool->n * 0x28;
    unsigned long* tbl = fn_802CC540(0);
    char* heap = lbl_804A807C;
    unsigned long idx;
    if (tbl) {
        idx = tbl[*(unsigned long*)(heap + 0x388)];
    } else {
        idx = 0;
    }
    pg = (TOOdynpool<BV_OOBox>::PoolHeader*)fn_800401B0(heap, size, align, *(void**)(heap + idx * 0x2c + 0x3c));
    if (pg) {
        unsigned long n = pool->n;
        char* items = (char*)pg + hdr;
        pg->freeHead = 0;
        pg->n = n;
        pg->used = 0;
        if (items) {
            pg->items = items;
        } else {
            pg->items = (char*)(pg + 1);
        }
        char* it = pg->items;
        unsigned long j;
        for (j = 0; j < n - 1; j++) {
            *(unsigned long*)it = j + 1;
            it += 0x28;
        }
        *(long*)it = -1;
    }
    long ok;
    if (pool->data == 0 || pool->count == pool->max) {
        unsigned long mx = pool->max;
        unsigned long nc = ((mx * 3) >> 1) + 4;
        if (nc > mx * 2) {
            nc = mx * 2;
        }
        if (nc < 4) {
            nc = 4;
        }
        ok = fn_800179D0(pool, nc);
    } else {
        ok = 1;
    }
    if (ok) {
        pool->data[pool->count] = pg;
        c = pool->count + 1;
        if (c > pool->max) {
            fn_800179D0(pool, c);
        }
        pool->count = c;
    }
    unsigned long last = pool->count - 1;
    return pool->data[last]->po_AllocItem();
}

// Bone bounding volume: the skeleton node of kind 2 of the visual's animation gives the bone matrix of the
// object's bone (modifier kind 6, flag 0x80000 at +4); the visual's current BV is converted to a new BV_OOBox whose
// 8 corners (centre +0x10, half size +0x1C) are moved into the bone space, and the box of the moved corners
// becomes the visual's BV.
void VIS::UpdateBoneBV(K3D_VisualInstance& inst) {
    VIS_SkelSrc_* src = *(VIS_SkelSrc_**)((char*)&inst + 0xb8);
    if (!src) {
        return;
    }
    char* anim = (char*)src->Vf2(0);
    if (!anim) {
        return;
    }
    VIS_SkelNode_* node;
    for (node = *(VIS_SkelNode_**)(anim + 0x64); node; node = node->next) {
        if (node->Vf4() == 2) {
            break;
        }
    }
    if (!node) {
        return;
    }
    char* p = VIS_PTR(VIS_PTR(this, 0x18), 0x84);
    char* base = p ? *(char**)p : 0;
    if (!base) {
        return;
    }
    char* mod = (char*)fn_80076DE4(lbl_8054DD84, base + 0x2c, 6, 0);
    if (!mod) {
        return;
    }
    if (!(VIS_U32(mod, 0x4) & 0x80000)) {
        return;
    }
    unsigned long id = fn_800F9960(mod, VIS_PTR(this, 0x18));
    if (id == 0xFFFFFFFF) {
        return;
    }
    if (id == 0) {
        return;
    }
    unsigned long count = node->count;
    unsigned long i;
    for (i = 0; i < count; i++) {
        if (node->bones[i]->id == id - 1) {
            break;
        }
    }
    if (i >= count) {
        return;
    }

    VIS_Bone_* bone;
    BV_OOBox* item = VIS_NewOOBox(lbl_8054DB48);
    BV_OOBox* bv = item;
    if (item) {
        bv = (BV_OOBox*)__ct__8BV_OOBoxFv(item);
    }
    (*(BV_BoundingVolume**)((char*)&inst + 0x4))->ToOOBox(*bv);

    bone = node->bones[i];
    MTH_tt_Vector3 pts[8];
    MTH_tt_Vector3 lo;
    MTH_tt_Vector3 hi;
    {
        register MTH_tt_Vector3* d = &pts[0];
        register BV_OOBox* s = bv;
        register float xy, z;
        asm {
            psq_l xy, 0x1c(s), 0, 0
            psq_st xy, 0x0(d), 0, 0
            psq_l z, 0x24(s), 1, 0
            psq_st z, 0x8(d), 1, 0
        }
    }
    fn_80017540(&pts[1], -pts[0].x, pts[0].y, pts[0].z);
    fn_80017540(&pts[2], -pts[0].x, -pts[0].y, pts[0].z);
    fn_80017540(&pts[3], pts[0].x, -pts[0].y, pts[0].z);
    fn_80017540(&pts[4], pts[0].x, pts[0].y, -pts[0].z);
    fn_80017540(&pts[5], -pts[0].x, pts[0].y, -pts[0].z);
    fn_80017540(&pts[6], -pts[0].x, -pts[0].y, -pts[0].z);
    fn_80017540(&pts[7], pts[0].x, -pts[0].y, -pts[0].z);
    MTH_Vec3AddEqual(&pts[0], &bv->center);
    {
        // lo = bone * pts[0] (with translation), hi = lo
        register char* m = (char*)bone;
        register MTH_tt_Vector3* v = &pts[0];
        register MTH_tt_Vector3* dl = &lo;
        register MTH_tt_Vector3* dh = &hi;
        register float p0, p1, p2, p3, p4, p5, p6;
        asm {
            psq_l p6, 0x0(v), 0, 0
            psq_l p2, 0x4(m), 0, 0
            psq_l p4, 0x24(m), 0, 0
            ps_muls0 p1, p2, p6
            psq_l p2, 0x14(m), 0, 0
            psq_l p5, 0x8(v), 1, 0
            psq_l p0, 0x34(m), 0, 0
            ps_madds1 p3, p2, p6, p1
            ps_madds0 p1, p4, p5, p3
            ps_add p3, p1, p0
            psq_st p3, 0x0(dl), 0, 0
            psq_l p3, 0xc(m), 1, 0
            psq_l p1, 0x1c(m), 1, 0
            psq_l p0, 0x3c(m), 1, 0
            ps_merge00 p2, p3, p1
            psq_l p1, 0x2c(m), 1, 0
            psq_l p3, 0x0(dl), 0, 0
            psq_st p3, 0x0(dh), 0, 0
            ps_mul p3, p6, p2
            ps_mul p2, p5, p1
            ps_sum0 p1, p3, p1, p3
            ps_add p1, p2, p1
            ps_add p0, p1, p0
            psq_st p0, 0x8(dl), 1, 0
            psq_st p0, 0x8(dh), 1, 0
        }
    }
    long c;
    unsigned long off;
    for (c = 1, off = 0xc; c < 8; c++, off += 0xc) {
        register MTH_tt_Vector3* q = (MTH_tt_Vector3*)((char*)pts + off);
        MTH_Vec3AddEqual(q, &bv->center);
        {
            // q = rotation(bone) * q
            register char* m = (char*)bone;
            register float t0, mr, t2, vz, vxy;
            asm {
                psq_l vxy, 0x0(q), 0, 0
                psq_l mr, 0x4(m), 0, 0
                psq_l vz, 0x8(q), 1, 0
                ps_muls0 t0, mr, vxy
                psq_l mr, 0x14(m), 0, 0
                ps_madds1 t2, mr, vxy, t0
                psq_l mr, 0x24(m), 0, 0
                ps_madds0 t0, mr, vz, t2
                psq_st t0, 0x0(q), 0, 0
                psq_l t2, 0xc(m), 1, 0
                psq_l t0, 0x1c(m), 1, 0
                ps_merge00 mr, t2, t0
                psq_l t0, 0x2c(m), 1, 0
                ps_mul t2, vxy, mr
                ps_mul mr, vz, t0
                ps_sum0 t0, t2, t0, t2
                ps_add t0, mr, t0
                psq_st t0, 0x8(q), 1, 0
            }
        }
        MTH_Vec3AddEqual(q, &bone->pos);
        if (q->x < lo.x) {
            lo.x = q->x;
        }
        if (q->y < lo.y) {
            lo.y = q->y;
        }
        if (q->z < lo.z) {
            lo.z = q->z;
        }
        if (q->x > hi.x) {
            hi.x = q->x;
        }
        if (q->y > hi.y) {
            hi.y = q->y;
        }
        if (q->z > hi.z) {
            hi.z = q->z;
        }
    }
    bv->Build(lo, hi);
    inst.SetBV(bv);
    bv->Release();
}

// fn_801073AC: refresh the graphic instance and shadow matrices from the object's matrix.
// NONMATCHING: 99% register allocation only
extern "C" void fn_801073AC(char* self) {
    void* m = fn_8006D108(VIS_PTR(self, 0x18), 1, 1);
    ((K3D_GraphicInstance*)(self + 0x20))->SetMatrix(*(const MTH_tt_TrMatrix*)m);
    K3D_ShadowInstance* sh = (K3D_ShadowInstance*)VIS_PTR(self, 0x1a8);
    if (sh && (VIS_U32(sh, 0xd0) & 0x40000)) {
        sh->SetMatrix((const MTH_tt_TrMatrix*)(self + 0x48));
        sh = (K3D_ShadowInstance*)VIS_PTR(self, 0x1a8);
        if (!(VIS_U32(sh, 0xd0) & 0x2000000)) {
            char* p = VIS_PTR(VIS_PTR(self, 0x18), 0x84);
            char* base = p ? *(char**)p : 0;
            char* obj = (char*)fn_80076DE4(lbl_8054DD84, base + 0x2c, 6, 0);
            void* m2 = fn_8006D108(base, 1, 1);
            ((K3D_ShadowInstance*)VIS_PTR(obj, 0x98))->SetMatrix((const MTH_tt_TrMatrix*)m2);
        }
    }
}

// Script callbacks registered by fn_80107478 (defined in the VIS, OBJ, ... native files).
extern "C" char* fn_801093C0(char* pc);
extern "C" char* fn_80109504(char* pc);
extern "C" char* fn_8010966C(char* pc);
extern "C" char* fn_8010975C(char* pc);
extern "C" char* fn_8010984C(char* pc);
extern "C" char* fn_8010993C(char* pc);
extern "C" char* fn_80109A2C(char* pc);
extern "C" char* fn_80109B28(char* pc);
extern "C" char* fn_80109C18(char* pc);
extern "C" char* fn_80109CE8(char* pc);
extern "C" char* fn_80109DD8(char* pc);
extern "C" char* fn_80109ED0(char* pc);
extern "C" char* fn_80109FB8(char* pc);
extern "C" char* fn_8010A090(char* pc);
extern "C" char* fn_8010A178(char* pc);
extern "C" char* fn_8010A25C(char* pc);
extern "C" char* fn_8010A358(char* pc);
extern "C" char* fn_8010A524(char* pc);
extern "C" char* fn_8010A67C(char* pc);
extern "C" char* fn_8010A770(char* pc);
extern "C" char* fn_8010A864(char* pc);
extern "C" char* fn_8010A8E0(char* pc);
extern "C" char* fn_8010A9B8(char* pc);
extern "C" char* fn_8010AAEC(char* pc);
extern "C" char* fn_8010ABCC(char* pc);
extern "C" char* fn_8010ACB0(char* pc);
extern "C" char* fn_8010AD80(char* pc);
extern "C" char* fn_8012BDC0(char* pc);
extern "C" char* fn_8012BF54(char* pc);
extern "C" char* fn_8012C130(char* pc);
extern "C" char* fn_8012C284(char* pc);
extern "C" char* fn_8012C374(char* pc);
extern "C" char* fn_8012C458(char* pc);
extern "C" char* fn_8012C524(char* pc);
extern "C" char* fn_8012C5FC(char* pc);
extern "C" char* fn_8012CFE0(char* pc);
extern "C" char* fn_8012D150(char* pc);
extern "C" char* fn_8012D2A8(char* pc);
extern "C" char* fn_8012D378(char* pc);
extern "C" char* fn_8012D448(char* pc);
extern "C" char* fn_8012D524(char* pc);
extern "C" char* fn_8012D5F4(char* pc);
extern "C" char* fn_8012D6D0(char* pc);
extern "C" char* fn_8012D7AC(char* pc);
extern "C" char* fn_8012D894(char* pc);
extern "C" char* fn_8012D97C(char* pc);
extern "C" char* fn_8012DAEC(char* pc);
extern "C" char* fn_8012DC44(char* pc);
extern "C" char* fn_80181674(char* pc);
extern "C" char* fn_80181790(char* pc);
extern "C" char* fn_801818A8(char* pc);
extern "C" char* fn_80181A08(char* pc);
extern "C" char* fn_80181B38(char* pc);
extern "C" char* fn_80181CB4(char* pc);
extern "C" char* fn_80181DD4(char* pc);
extern "C" char* fn_80181EFC(char* pc);
extern "C" char* fn_80182010(char* pc);
extern "C" char* fn_80182128(char* pc);
extern "C" char* fn_8018224C(char* pc);
extern "C" char* fn_80182364(char* pc);
extern "C" char* fn_80182368(char* pc);
extern "C" char* fn_801824E4(char* pc);
extern "C" char* fn_8018262C(char* pc);
extern "C" char* fn_8018277C(char* pc);
extern "C" char* fn_801828D8(char* pc);
extern "C" char* fn_80182AC8(char* pc);
extern "C" char* fn_80182CDC(char* pc);
extern "C" char* fn_80182E9C(char* pc);
extern "C" char* fn_80182F44(char* pc);
extern "C" char* fn_80182FD8(char* pc);
extern "C" char* fn_80183074(char* pc);
extern "C" char* fn_801830C8(char* pc);
extern "C" char* fn_80183138(char* pc);
extern "C" char* fn_801831B4(char* pc);
extern "C" char* fn_80183230(char* pc);
extern "C" char* fn_801832D8(char* pc);
extern "C" char* fn_8018339C(char* pc);
extern "C" char* fn_80183458(char* pc);
extern "C" char* fn_80183508(char* pc);
extern "C" char* fn_801835C4(char* pc);
extern "C" char* fn_80183614(char* pc);
extern "C" char* fn_80183654(char* pc);
extern "C" char* fn_80183658(char* pc);
extern "C" char* fn_80183698(char* pc);
extern "C" char* fn_801836DC(char* pc);
extern "C" char* fn_801836E0(char* pc);
extern "C" char* fn_80183724(char* pc);
extern "C" char* fn_80183774(char* pc);
extern "C" char* fn_801837B8(char* pc);
extern "C" char* fn_80183860(char* pc);
extern "C" char* fn_80183990(char* pc);
extern "C" char* fn_80183AE0(char* pc);
extern "C" char* fn_80183B80(char* pc);
extern "C" char* fn_80183BC8(char* pc);
extern "C" char* fn_80183C28(char* pc);
extern "C" char* fn_80183C9C(char* pc);
extern "C" char* fn_80183CFC(char* pc);
extern "C" char* fn_80183D74(char* pc);
extern "C" char* fn_80183DF0(char* pc);
extern "C" char* fn_80183E98(char* pc);
extern "C" char* fn_80183F04(char* pc);
extern "C" char* fn_80183F88(char* pc);
extern "C" char* fn_80184024(char* pc);
extern "C" char* fn_80184090(char* pc);
extern "C" char* fn_8018410C(char* pc);
extern "C" char* fn_80198460(char* pc);
extern "C" char* fn_8019852C(char* pc);
extern "C" char* fn_801985FC(char* pc);
extern "C" char* fn_801986C8(char* pc);
extern "C" char* fn_80198798(char* pc);
extern "C" char* fn_80198864(char* pc);
extern "C" char* fn_80198934(char* pc);
extern "C" char* fn_80198A04(char* pc);
extern "C" char* fn_80198ADC(char* pc);
extern "C" char* fn_80198BB8(char* pc);
extern "C" char* fn_80198C80(char* pc);
extern "C" char* fn_80198D44(char* pc);
extern "C" char* fn_80198E08(char* pc);
extern "C" char* fn_80198ECC(char* pc);
extern "C" char* fn_80198F94(char* pc);
extern "C" char* fn_80199060(char* pc);
extern "C" char* fn_80199130(char* pc);
extern "C" char* fn_801991FC(char* pc);
extern "C" char* fn_801992C4(char* pc);
extern "C" char* fn_80199388(char* pc);
extern "C" char* fn_80199450(char* pc);
extern "C" char* fn_80199534(char* pc);
extern "C" char* fn_80199604(char* pc);
extern "C" char* fn_801996D8(char* pc);
extern "C" char* fn_801997AC(char* pc);
extern "C" char* fn_80199878(char* pc);
extern "C" char* fn_80199940(char* pc);
extern "C" char* fn_80199A18(char* pc);
extern "C" char* fn_80199AF4(char* pc);
extern "C" char* fn_80199BCC(char* pc);
extern "C" char* fn_80199CA4(char* pc);
extern "C" char* fn_80199D84(char* pc);
extern "C" char* fn_80199E5C(char* pc);
extern "C" char* fn_80199F2C(char* pc);
extern "C" char* fn_80109254(char* pc);    // defined below

// Registers the 140 VIS script callbacks in lbl_804B2904: key = owner id (+0xA) + (kind << 16); kind 0x29 is
// registered for every owner (id 0xFFFF).
extern "C" void fn_80107478(VIS_CbOwner_* self) {
#define VIS_REG(kind, fnp) { VIS_CbEntry_ e; memset(&e, 0, 0xC); e.fn = (void*)(fnp); unsigned long key = self->id + ((kind) << 16); e.key = key; fn_80025B18(lbl_804B2904, key, &e); }
#define VIS_REG_KEY(k, fnp) { VIS_CbEntry_ e; memset(&e, 0, 0xC); e.fn = (void*)(fnp); e.key = (k); fn_80025B18(lbl_804B2904, e.key, &e); }
    VIS_REG(0x1, fn_8010975C);
    VIS_REG(0x2, fn_8010984C);
    VIS_REG(0x3, fn_8010A090);
    VIS_REG(0x4, fn_8010A178);
    VIS_REG(0x5, fn_8010A864);
    VIS_REG(0x6, fn_80181B38);
    VIS_REG(0x7, fn_80182010);
    VIS_REG(0x8, fn_80181DD4);
    VIS_REG(0x9, fn_80182128);
    VIS_REG(0xA, fn_80182364);
    VIS_REG(0xB, fn_80182368);
    VIS_REG(0xC, fn_8018262C);
    VIS_REG(0xD, fn_8010ACB0);
    VIS_REG(0xE, fn_8010A770);
    VIS_REG(0xF, fn_801818A8);
    VIS_REG(0x10, fn_80181674);
    VIS_REG(0x11, fn_80181790);
    VIS_REG(0x12, fn_80181EFC);
    VIS_REG(0x13, fn_80109504);
    VIS_REG(0x14, fn_801093C0);
    VIS_REG(0x15, fn_80109ED0);
    VIS_REG(0x16, fn_80109254);
    VIS_REG(0x17, fn_8010A358);
    VIS_REG(0x18, fn_8010A25C);
    VIS_REG(0x19, fn_8010A524);
    VIS_REG(0x1A, fn_80109CE8);
    VIS_REG(0x1B, fn_80109DD8);
    VIS_REG(0x1C, fn_8018277C);
    VIS_REG(0x1D, fn_8010993C);
    VIS_REG(0x1E, fn_80109A2C);
    VIS_REG(0x1F, fn_8010A8E0);
    VIS_REG(0x20, fn_8010A9B8);
    VIS_REG(0x21, fn_8010A67C);
    VIS_REG(0x22, fn_80109FB8);
    VIS_REG(0x23, fn_8010966C);
    VIS_REG(0x24, fn_80181A08);
    VIS_REG(0x25, fn_80181CB4);
    VIS_REG(0x26, fn_801824E4);
    VIS_REG(0x27, fn_8018224C);
    VIS_REG(0x28, fn_8010AD80);
    VIS_REG_KEY(0xFFFF + (0x29 << 16), fn_8010ABCC);
    VIS_REG(0x2A, fn_8010AAEC);
    VIS_REG(0x2B, fn_80109B28);
    VIS_REG(0x2C, fn_80109C18);
    VIS_REG(0x64, fn_80182E9C);
    VIS_REG(0x65, fn_80182F44);
    VIS_REG(0x66, fn_80182FD8);
    VIS_REG(0x67, fn_80183074);
    VIS_REG(0x68, fn_801832D8);
    VIS_REG(0x69, fn_8018339C);
    VIS_REG(0x6A, fn_80183458);
    VIS_REG(0x6B, fn_80183508);
    VIS_REG(0x6C, fn_801835C4);
    VIS_REG(0x6D, fn_80183654);
    VIS_REG(0x6E, fn_801836DC);
    VIS_REG(0x6F, fn_80183614);
    VIS_REG(0x70, fn_80183698);
    VIS_REG(0x71, fn_80183658);
    VIS_REG(0x72, fn_801836E0);
    VIS_REG(0x73, fn_801830C8);
    VIS_REG(0x74, fn_80183138);
    VIS_REG(0x75, fn_80183230);
    VIS_REG(0x76, fn_801831B4);
    VIS_REG(0x96, fn_80183724);
    VIS_REG(0x97, fn_80183774);
    VIS_REG(0x98, fn_801837B8);
    VIS_REG(0xAA, fn_80183860);
    VIS_REG(0xAB, fn_80183990);
    VIS_REG(0xAC, fn_80183AE0);
    VIS_REG(0xAD, fn_80183B80);
    VIS_REG(0xAE, fn_80183CFC);
    VIS_REG(0xAF, fn_80183D74);
    VIS_REG(0xB0, fn_80183DF0);
    VIS_REG(0xB1, fn_80183C28);
    VIS_REG(0xB2, fn_80183BC8);
    VIS_REG(0xB3, fn_80183C9C);
    VIS_REG(0xB4, fn_80183E98);
    VIS_REG(0xB5, fn_80183F04);
    VIS_REG(0xB6, fn_80183F88);
    VIS_REG(0xB7, fn_80184024);
    VIS_REG(0xB8, fn_80184090);
    VIS_REG(0xB9, fn_8018410C);
    VIS_REG(0xC8, fn_8012BDC0);
    VIS_REG(0xC9, fn_8012BF54);
    VIS_REG(0xCA, fn_8012C130);
    VIS_REG(0xCB, fn_8012C284);
    VIS_REG(0xCC, fn_8012C374);
    VIS_REG(0xCD, fn_8012C458);
    VIS_REG(0xCE, fn_8012C524);
    VIS_REG(0xCF, fn_8012C5FC);
    VIS_REG(0xD0, fn_8012CFE0);
    VIS_REG(0xD1, fn_8012D150);
    VIS_REG(0xD2, fn_8012D2A8);
    VIS_REG(0xD3, fn_8012D378);
    VIS_REG(0xD4, fn_8012D448);
    VIS_REG(0xD5, fn_8012D524);
    VIS_REG(0xD6, fn_8012D5F4);
    VIS_REG(0xD7, fn_8012D6D0);
    VIS_REG(0xD8, fn_8012D894);
    VIS_REG(0xD9, fn_8012D97C);
    VIS_REG(0xDA, fn_8012DAEC);
    VIS_REG(0xDB, fn_8012D7AC);
    VIS_REG(0xDC, fn_8012DC44);
    VIS_REG(0xFA, fn_801828D8);
    VIS_REG(0xFB, fn_80182AC8);
    VIS_REG(0xFC, fn_80182CDC);
    VIS_REG(0x12C, fn_80198460);
    VIS_REG(0x12D, fn_8019852C);
    VIS_REG(0x12E, fn_801985FC);
    VIS_REG(0x12F, fn_801986C8);
    VIS_REG(0x130, fn_80198798);
    VIS_REG(0x131, fn_80198864);
    VIS_REG(0x132, fn_80198934);
    VIS_REG(0x133, fn_80198A04);
    VIS_REG(0x134, fn_80198ADC);
    VIS_REG(0x190, fn_80198BB8);
    VIS_REG(0x191, fn_80198C80);
    VIS_REG(0x192, fn_80198F94);
    VIS_REG(0x193, fn_80198D44);
    VIS_REG(0x194, fn_80198E08);
    VIS_REG(0x195, fn_80198ECC);
    VIS_REG(0x1F4, fn_80199060);
    VIS_REG(0x1F5, fn_80199130);
    VIS_REG(0x1F6, fn_801991FC);
    VIS_REG(0x1F7, fn_801992C4);
    VIS_REG(0x1F8, fn_80199388);
    VIS_REG(0x1F9, fn_80199450);
    VIS_REG(0x208, fn_80199534);
    VIS_REG(0x209, fn_80199604);
    VIS_REG(0x21C, fn_801996D8);
    VIS_REG(0x21D, fn_801997AC);
    VIS_REG(0x21E, fn_80199878);
    VIS_REG(0x21F, fn_80199940);
    VIS_REG(0x230, fn_80199A18);
    VIS_REG(0x231, fn_80199AF4);
    VIS_REG(0x232, fn_80199BCC);
    VIS_REG(0x233, fn_80199CA4);
    VIS_REG(0x23A, fn_80199D84);
    VIS_REG(0x244, fn_80199E5C);
    VIS_REG(0x24E, fn_80199F2C);
#undef VIS_REG_KEY
#undef VIS_REG
}

// Entry list refresh: resolves every entry of the table through fn_8010922C, then updates the flag word.
// NONMATCHING: 95% loop store order and register allocation
extern "C" void fn_80109114(char* vis, long value) {
    unsigned long saved = VIS_U32(vis, 0xe0);
    unsigned long flags = VIS_U32(vis, 0x30);
    VIS_U32(vis, 0xe0) = (unsigned long)value;
    if (flags & 0x80000000) {
        for (unsigned long i = 0, off = 0; i < VIS_U32(vis, 0x19c); i++, off += 8) {
            unsigned long* e = (unsigned long*)(VIS_PTR(vis, 0x198) + off);
            unsigned short id = (unsigned short)e[1];
            e[0] = (unsigned long)fn_8010922C((char*)value, id);
            LOA_AddRefToAddress(fn_8010922C((char*)value, id), 1);
        }
    }
    if (fn_8022AC14((void*)value) & 0x8) {
        VIS_U32(vis, 0x30) |= 0x8;
    } else {
        VIS_U32(vis, 0x30) &= ~0x8UL;
    }
    if (fn_8022AC14((void*)value) & 0x2000) {
        VIS_U32(vis, 0x30) |= 0x2000;
    } else {
        VIS_U32(vis, 0x30) &= ~0x2000UL;
    }
    LOA_AddRefToAddress((void*)value, 1);
    if (saved) {
        fn_8022A8A8((void*)saved);
    }
}

// Table record: u16 count at +2, item array at +4 (the VIS list entries index into it).
extern "C" void* fn_8010922C(char* tbl, unsigned short id) {
    if (id >= *(unsigned short*)(tbl + 0x2)) {
        return 0;
    }
    return ((void**)VIS_PTR(tbl, 0x4))[id];
}

// VM native: pops the object and the value, then refreshes the entry list.
// NONMATCHING: 92% register allocation around the dequeue
extern "C" char* fn_80109254(char* pc) {
    VIS_RESOLVE_PENDING();
    char* obj;
    VIS_DEQUEUE(obj);
    long value = fn_8007E2C0();
    if (!(VIS_U32(VIS_PTR(obj, 0x18), 0x18) & 0x10000000)) {
        fn_8006D598(lbl_804271D8);
    }
    fn_80109114(obj, value);
    return pc + 4;
}
