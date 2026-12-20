// VIS script natives and helpers 0x8010A178-0x8010AE8C (packet D0474).
// Every native starts with the same pending-request resolve and dequeue on the VM state (lbl_8054DDF0, +0x2380C / +0x23810),
// exactly like the ACT natives: the dequeued object is the current VIS (or MDF) target.
#include "LyN/lyn.h"                        // MTH_tt_Vector3, opaque VIS, MDF

#define U32(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define PTR(p, o) (*(char**)((char*)(p) + (o)))
#define FLT(p, o) (*(float*)((char*)(p) + (o)))

extern void* lbl_8054DDF0;                  // script-VM globals (pointer)
extern void* lbl_8054DD84;                  // ViD singleton (universe)

struct MTH_tt_Box { MTH_tt_Vector3 center, lo, hi; };   // 0x24
struct MTH_tt_TrMatrix;
struct K3D_ShadowInstance;
struct K3D_geometric;
enum GOM_Type { GOM_Type_none = 0 };

struct K3D_BasicCamera {
    long BV3Dto2DRect_4IA(const MTH_tt_Box*, const MTH_tt_TrMatrix*, float, float, float, float,
                          MTH_tt_Vector3*, MTH_tt_Vector3*) const;
};

struct K3D_geometric {
    long po_GetGOM(GOM_Type, unsigned long);
};

struct MDF {
    K3D_geometric* po_GetGeometric(long);
};

struct VIS {
    void ComputeShadowInstance(unsigned long, unsigned long, const K3D_ShadowInstance*);
    void* po_GetMaterial(unsigned long);
};

// Visual object: vptr at +4 (non-virtual base holds the first word); GetBox is vtable +0x34 (slot 8 + 4*11).
struct VIS_ObjBase { long pad0; };
struct VIS_Visual : VIS_ObjBase {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9();
    virtual void f10();
    virtual void GetBox(MTH_tt_Box*);
};

// VIS object seen through its vtable; the real virtual sits at vtable +0x98 (slot 8 + 4*36).
struct VIS_VObj {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9();
    virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14();
    virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
    virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23(); virtual void f24();
    virtual void f25(); virtual void f26(); virtual void f27(); virtual void f28(); virtual void f29();
    virtual void f30(); virtual void f31(); virtual void f32(); virtual void f33(); virtual void f34();
    virtual void f35();
    virtual void f36(long, float);
};

// VM stack helpers
extern "C" long fn_8007E2C0();              // pop long
extern "C" float fn_8007F238();             // pop float
extern "C" MTH_tt_Vector3* fn_8007E678();   // pop vector*
extern "C" void fn_8007E434(long);          // push long
extern "C" void fn_8007F298(float);         // push float

extern "C" unsigned long fn_80076DE4(void*, void*, unsigned short, unsigned long);
extern "C" K3D_BasicCamera* fn_800829C0(void*, long);
extern "C" long fn_80026B40(long);
extern "C" void fn_801109FC(char*, long, long);
long LOA_h_AddressSearchKey(const void*, unsigned long*);

// Resolve the pending request packed in the state word (common prologue of every native). Macro, as in ACT/render.
// Each branch stores its own result back into the state word. fn_80076DE4 takes (universe, table, Us type, Ul index);
// the context globals are void* and the offsets are written against them, which is what the original schedules.
#define VIS_RESOLVE_PENDING()                                                                                  \
    {                                                                                                          \
        char* s_ = (char*)lbl_8054DDF0 + 0x20000;                                                              \
        unsigned long v_ = *(unsigned long*)(s_ + 0x380c);                                                     \
        if (v_ & 1) {                                                                                          \
            if (v_ & 0x10000) {                                                                                \
                *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(                                \
                    lbl_8054DD84, *(char**)((char*)lbl_8054DD84 + 0xc) + 0x18, (v_ & 0xffff0000) >> 17,        \
                    (unsigned short)((v_ & 0xffff) >> 1));                                                     \
            } else {                                                                                           \
                *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(                                \
                    lbl_8054DD84, *(char**)(s_ + 0x3804) + 0x2c, (v_ & 0xffff0000) >> 17,                      \
                    (unsigned short)((v_ & 0xffff) >> 1));                                                     \
            }                                                                                                  \
        }                                                                                                      \
    }

// Dequeue the current target (the next one moves into its place).
#define VIS_DEQUEUE(dst)                                                                                       \
    {                                                                                                          \
        (dst) = (char*)*(void**)((char*)lbl_8054DDF0 + 0x2380c);                                               \
        *(void**)((char*)lbl_8054DDF0 + 0x2380c) = *(void**)((char*)lbl_8054DDF0 + 0x23810);                   \
    }

extern "C" char* fn_8010A178(char* pc) {
    VIS_RESOLVE_PENDING();
    char* v;
    VIS_DEQUEUE(v);
    long idx = fn_8007E2C0();
    fn_8007F298(FLT(v + idx * 4, 0x12C));
    return pc + 4;
}

extern "C" char* fn_8010A25C(char* pc) {
    VIS_RESOLVE_PENDING();
    char* v;
    VIS_DEQUEUE(v);
    float f = fn_8007F238();
    float t = (float)__fsel(-f, 0.0, f);
    FLT(v, 0x138) = (float)__fsel(t - 1.0f, 1.0, t);
    return pc + 4;
}

extern "C" char* fn_8010A358(char* pc) {
    VIS_RESOLVE_PENDING();
    char* v;
    VIS_DEQUEUE(v);
    fn_8007F298(FLT(v, 0x138));
    return pc + 4;
}

long VIS_BVView3Dto2DRect_C(VIS* vis, long id, MTH_tt_Vector3* a, MTH_tt_Vector3* b) {
    char* visual;
    char* bv;
    MTH_tt_Box box;
    K3D_BasicCamera* cam;
    cam = fn_800829C0(lbl_8054DD84, id);
    if (!U32(lbl_8054DD84, 0x85E4)) return 0;
    if (!vis) return 0;
    visual = PTR(vis, 0xd8);
    if (!visual) return 0;
    bv = PTR(vis, 0x18);
    if (!bv) return 0;
    ((VIS_Visual*)PTR(visual, 0x14))->GetBox(&box);
    bv = PTR(vis, 0x18);
    if (U32(bv, 0x18) & 0x08000000) fn_801109FC(bv, 1, 1);
    return cam->BV3Dto2DRect_4IA(&box, (MTH_tt_TrMatrix*)PTR(bv, 0), FLT(cam, 0x8c), FLT(cam, 0x90),
                                 FLT(cam, 0x94), FLT(cam, 0x98), a, b);
}

extern "C" char* fn_8010A524(char* pc) {
    VIS_RESOLVE_PENDING();
    char* v;
    VIS_DEQUEUE(v);
    MTH_tt_Vector3* p2;
    MTH_tt_Vector3* p1;
    p1 = fn_8007E678();
    p2 = fn_8007E678();
    long r = VIS_BVView3Dto2DRect_C((VIS*)v, fn_8007E2C0(), p2, p1);
    fn_8007E434(r);
    return pc + 4;
}

// Helper shared with the MDF natives: MDF geometric lookup then GOM lookup on the same geometric.
extern "C" long fn_8010A618(char* m, long a1, long a2, long a3) {
    if (((MDF*)m)->po_GetGeometric(a3) != 0) {
        return ((MDF*)m)->po_GetGeometric(a3)->po_GetGOM((GOM_Type)a1, a2);
    }
    return 0;
}

extern "C" char* fn_8010A67C(char* pc) {
    VIS_RESOLVE_PENDING();
    char* v;
    VIS_DEQUEUE(v);
    long a1;
    long a2;
    long a3;
    a3 = fn_8007E2C0();
    a2 = fn_8007E2C0();
    a1 = fn_8007E2C0();
    fn_8007E434(fn_8010A618(v, a1, a2, a3));
    return pc + 4;
}

extern "C" char* fn_8010A770(char* pc) {
    VIS_RESOLVE_PENDING();
    char* v;
    VIS_DEQUEUE(v);
    long p2;
    long p1;
    p1 = fn_8007E2C0();
    p2 = fn_8007E2C0();
    fn_8007E434(((MDF*)v)->po_GetGeometric(-1)->po_GetGOM((GOM_Type)p2, p1));
    return pc + 4;
}

extern "C" char* fn_8010A864(char* pc) {
    return fn_8010A770(pc);
}

extern "C" void fn_8010A868(char* v, long id) {
    if (PTR(v, 0x1a8)) {
        U32(PTR(v, 0x1a8), 0x138) = (unsigned long)fn_80026B40(id);
        unsigned long flags = U32(PTR(v, 0x1a8), 0xd0);
        if ((flags & 0x40000) && !(flags & 0x2000000)) {
            ((VIS*)v)->ComputeShadowInstance(1, 0, 0);
        }
    }
}

extern "C" char* fn_8010A8E0(char* pc) {
    long id = fn_8007E2C0();
    VIS_RESOLVE_PENDING();
    char* v;
    VIS_DEQUEUE(v);
    fn_8010A868(v, id);
    return pc + 4;
}

extern "C" char* fn_8010A9B8(char* pc) {
    float f = fn_8007F238();
    VIS_RESOLVE_PENDING();
    char* v;
    VIS_DEQUEUE(v);
    ((VIS_VObj*)v)->f36(6, f);
    return pc + 4;
}

extern "C" void fn_8010AAA8(char* v, float f) {
    char* shadow = PTR(v, 0x1a8);
    if (!shadow) return;
    FLT(shadow, 0x12C) = f;
    unsigned long flags = U32(PTR(v, 0x1a8), 0xd0);
    if (!(flags & 0x40000)) return;
    if (flags & 0x2000000) return;
    ((VIS*)v)->ComputeShadowInstance(1, 0, 0);
}

extern "C" char* fn_8010AAEC(char* pc) {
    float f = fn_8007F238();
    VIS_RESOLVE_PENDING();
    char* v;
    VIS_DEQUEUE(v);
    fn_8010AAA8(v, f);
    return pc + 4;
}

extern "C" char* fn_8010ABCC(char* pc) {
    VIS_RESOLVE_PENDING();
    char* v;
    VIS_DEQUEUE(v);
    K3D_geometric* g = ((MDF*)v)->po_GetGeometric(-1);
    fn_8007E434(LOA_h_AddressSearchKey(g, 0));
    return pc + 4;
}

char* VIS_MaterialGet_C(VIS* v) {
    return PTR(v, 0xe0);
}

extern "C" char* fn_8010ACB0(char* pc) {
    VIS_RESOLVE_PENDING();
    char* v;
    VIS_DEQUEUE(v);
    fn_8007E434((long)VIS_MaterialGet_C((VIS*)v));
    return pc + 4;
}

extern "C" char* fn_8010AD80(char* pc) {
    VIS_RESOLVE_PENDING();
    char* v;
    VIS_DEQUEUE(v);
    long a = fn_8007E2C0();
    float f = fn_8007F238();
    U32(v, 0x160) = (unsigned long)(a != 0);
    FLT(v, 0x164) = f;
    return pc + 4;
}

extern "C" char* fn_8010AE64(VIS* v) {
    return PTR(v, 0xd8);
}

void* VIS::po_GetMaterial(unsigned long idx) {
    if (idx != 0) return 0;
    return PTR(this, 0xe0);
}

extern "C" long fn_8010AE84() {
    return 0x4020;
}
