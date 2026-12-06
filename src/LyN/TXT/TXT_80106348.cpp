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
struct BV_BoundingVolume;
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
    void SetMatrix(const MTH_tt_TrMatrix*);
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
    void UpdateBoneBV(K3D_VisualInstance&);     // packet member 0x80106C34 (not written yet)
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
extern "C" void* fn_80076DE4(char*, char*, unsigned long, unsigned long);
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
                    (unsigned short)(((unsigned long)(unsigned short)v_) >> 1));                  \
            } else {                                                                              \
                VIS_U32(lbl_8054DDF0, 0x2380C) = (unsigned long)fn_80076DE4(                      \
                    lbl_8054DD84, VIS_PTR(s_, 0x3804) + 0x2c, (v_ & 0xFFFF0000) >> 17,            \
                    (unsigned short)(((unsigned long)(unsigned short)v_) >> 1));                  \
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

extern "C" long fn_80106348() {
    return 1;
}

// NONMATCHING: 72% the target passes the incoming f1 unchanged to the geometric call (no float saved, the value
// is whatever f1 holds after the calls); we pass an uninitialized float. Register allocation of the saved
// locals also differs (target keeps 8 GPRs, r24-r31). Ray/root logic verified block by block.
long VIS::b_RayCast(MTH_tt_Vector3* a, MTH_tt_Vector3* b, ViD_tt_RayCast* ray, float) {
    char* r = (char*)ray;
    float fz;
    char* ref = VIS_PTR(this, 0x18);
    if (!(VIS_U32(ref, 0x14) & 0x40)) {
        return 0;
    }
    unsigned long flags = VIS_U32(this, 0x4);
    if (!(flags & 0x8)) {
        return 0;
    }
    if (flags & 0x10000) {
        return 0;
    }
    if (!VIS_U32(this, 0xd8)) {
        return 0;
    }
    if (!this->po_GetGeometric(-1)) {
        return 0;
    }
    if (VIS_U32(r, 0x48) != (unsigned long)this) {
        VIS_U32(r, 0x48) = 0;
        VIS_U32(r, 0x4c) = 0xFFFFFFFF;
        VIS_U32(r, 0x50) = 0xFFFFFFFF;
        VIS_U32(r, 0x54) = 0xFFFFFFFF;
        VIS_U32(r, 0x58) = 0xFFFFFFFF;
    }
    void* m = fn_8006D108(ref, 1, 1);
    VIS_U32(r, 0x38) = VIS_U32(this, 0xe0);
    VIS_U32(r, 0x3c) = 0;
    lbl_8054DE70 = ray;
    char* root = lbl_8054E178;
    char* saved = VIS_PTR(root, 0x430);
    VIS_PTR(root, 0x430) = (char*)this + 0x20;
    VIS_U32(root, 0x428) = VIS_PTR(root, 0x430) ? *(unsigned char*)(VIS_PTR(root, 0x430) + 0xCC) : 0;
    unsigned long (*skip)(unsigned long) = (VIS_U32(lbl_8054DD84, 0x7790) == 0) ? VIS_b_SkipElement : 0;
    long hit = this->po_GetGeometric(-1)->b_RayCast((MTH_tt_TrMatrix*)m, a, b, (INT_tt_RayCast*)ray,
        (unsigned long*)(r + 0x30), (unsigned long*)(r + 0x34), (unsigned long*)(r + 0x4c),
        (unsigned long*)(r + 0x50), skip, 0, VIS_U32(ref, 0x14), fz);
    if (hit) {
        K3D_geometric* g = this->po_GetGeometric(-1);
        if (VIS_U32(g, 0x60)) {
            char* tbl = VIS_PTR(g, 0x60);
            VIS_U32(r, 0x40) = *(unsigned short*)(tbl + VIS_U32(r, 0x30) * 0x18 + 0x4);
        } else {
            VIS_U32(r, 0x40) = 0xFFFFFFFF;
        }
        VIS_PTR(root, 0x430) = saved;
        VIS_U32(root, 0x428) = VIS_PTR(root, 0x430) ? *(unsigned char*)(VIS_PTR(root, 0x430) + 0xCC) : 0;
        VIS_U32(r, 0x44) = (unsigned long)this;
        return 1;
    }
    VIS_PTR(root, 0x430) = saved;
    VIS_U32(root, 0x428) = VIS_PTR(root, 0x430) ? *(unsigned char*)(VIS_PTR(root, 0x430) + 0xCC) : 0;
    return 0;
}

// VIS::bComputeBV: the geometric's BV from the object's matrix (ref +0x14 is the id).
// NONMATCHING: 99% register allocation only
long VIS::bComputeBV(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c, MTH_tt_Vector3* d) {
    if (!this->po_GetGeometric(-1)) {
        return 0;
    }
    char* ref = VIS_PTR(this, 0x18);
    void* m = fn_8006D108(ref, 1, 1);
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
    unsigned long inv[12];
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
    unsigned long inv[12];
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

// NONMATCHING: 97% the showA/showB locals are assigned in the target order (r29/r30) only after the mode store
void VIS::UpdateRenderState(unsigned char) {
    long e0 = 0;
    long d8 = 0;
    long showA;
    long showB;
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
        ((K3D_GraphicInstance*)((char*)this + 0x20))->Vf3((void*)VIS_PTR(lbl_8054E178, 0xd2c));
        fn_8021DCF0(VIS_PTR(lbl_8054E090, 0x10), (char*)this + 0x20);
    } else {
        ((K3D_Scene*)VIS_PTR(lbl_8054E090, 0x10))->UnregisterInstance2D((K3D_GraphicInstance*)((char*)this + 0x20));
    }
    if (showA) {
        char* ref = VIS_PTR(this, 0x18);
        ((K3D_Scene*)VIS_PTR(lbl_8054E090, 0x10))->RegisterInstanceVisibility(
            (K3D_GraphicInstance*)((char*)this + 0x20), (const unsigned short*)(ref + 0x64), *(unsigned char*)(ref + 0x74));
    } else {
        ((K3D_Scene*)VIS_PTR(lbl_8054E090, 0x10))->RegisterInstanceVisibility(
            (K3D_GraphicInstance*)((char*)this + 0x20), 0, 0);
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
// NONMATCHING: 91% register allocation and frame size
unsigned long VIS::po_UpdateBVChange(BV_BoundingVolume*) {
    unsigned long old = VIS_U32(this, 0x24);
    ((K3D_GraphicInstance*)((char*)this + 0x20))->Vf1();
    char* ref = VIS_PTR(this, 0x18);
    if ((VIS_U32(ref, 0x18) & 0x20000000) && VIS_U32(this, 0xd8)) {
        this->UpdateBoneBV(*(K3D_VisualInstance*)((char*)this + 0x20));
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

// fn_801073AC: refresh the graphic instance and shadow matrices from the object's matrix.
// NONMATCHING: 99% register allocation only
extern "C" void fn_801073AC(char* self) {
    void* m = fn_8006D108(VIS_PTR(self, 0x18), 1, 1);
    ((K3D_GraphicInstance*)(self + 0x20))->SetMatrix((const MTH_tt_TrMatrix*)m);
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
