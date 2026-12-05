// VIS (visibility instance) lifecycle, shadow and bounding-box natives, load callback, packet D0305:
// 0x80104C98-0x801062D8 (22 functions; fn_80105674, the load callback, is not written yet).
// VIS fields used here: +0x18 owner OBJ, +0x20 K3D_VisualInstance, +0xD8 ref object (vptr at +0, its +0x14 object
// has its vptr at +4), +0xE0 second ref, +0x114 handle, +0x1A0 byte, +0x1A4/+0x1A8 shadow instance and its state,
// +0x1AC word. The constructor fn_80104C38 lives in TXT_801033A4.cpp.
#include "LyN/lyn.h"

#define VIS_U32(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define VIS_U16(p, o) (*(unsigned short*)((char*)(p) + (o)))
#define VIS_U8(p, o) (*(unsigned char*)((char*)(p) + (o)))
#define VIS_PTR(p, o) (*(char**)((char*)(p) + (o)))
#define VIS_VT(p, o) (*(void**)(*(char**)(p) + (o)))           // virtual slot of an object with vptr at +0
#define VIS_VT4(p, o) (*(void**)(*(char**)((char*)(p) + 4) + (o)))  // virtual slot of an object with vptr at +4

struct MTH_tt_TrMatrix;
struct MTH_tt_Box;
struct BIG;
struct BV_BoundingVolume;
struct K3D_ShadowInstance {
    void Duplicate(const K3D_ShadowInstance&);
};
struct VIS_ShadowPool {                 // lbl_8054DE44: growable array of shadow blocks (element size 0x158)
    void** data;                        // +0x0
    unsigned long count;                // +0x4
    unsigned long capacity;             // +0x8
    unsigned long e;                    // +0xC: elements per block
    unsigned long k;                    // +0x10: block alignment
};
struct K3D_geometric {
    void ProximityComputeFast();
};
struct MDF {
    K3D_geometric* po_GetGeometric(long);
};
struct K3D_GraphicInstance {
    void SetBV(BV_BoundingVolume*);
};
struct K3D_VisualInstance {
    void Duplicate(const K3D_VisualInstance&);
};
struct K3D_Scene {
    void RegisterInstanceVisibility(K3D_GraphicInstance*, const unsigned short*, unsigned short);
    void UnregisterInstance2D(K3D_GraphicInstance*);
};
struct ViD {
    long b_TestFilterMaterial(void*);
};

// Vtable layouts: slot k is at vptr + 8 + 4k; only the slots used here are named, the others are fillers.
struct VIS_Self {                       // the VIS object itself
    virtual void* f0(long flag);        // +0x08: destructor
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17(long a);           // +0x4C
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();                 // +0x64
    virtual void f24();
    virtual void* f25(void* o, void* m);  // +0x6C: duplicate factory
};
struct VIS_Ref {                        // the ref object at +0xD8 (and the shadow instance at +0x1A8)
    virtual void* f0(long flag);        // +0x08: destructor
    virtual void f1(void* a);           // +0x0C
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();                  // +0x24
    virtual unsigned long f8();         // +0x28: kind of the ref
    virtual void f9(void* self, long flag);  // +0x2C
    virtual void f10(void* loader);     // +0x30
};
struct VIS_Geo {                        // K3D_geometric (returned by po_GetGeometric)
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13(unsigned long a);  // +0x3C
};

class VIS : public MDF {
public:
    static VIS* spo_GetNewVISInstance(OBJ* o, MDF* m);
    VIS* po_GetNewInstance(OBJ* o, MDF* m);
    VIS* po_Duplicate(OBJ* o, unsigned long flags, MDF* m);
    void Destroy(unsigned long a, unsigned long b);
    void DestroyReferences();
    void DestroyBasicShadow();
    long b_GetAABox(MTH_tt_Box* box, unsigned long);
    void ComputeShadowInstance(unsigned long, unsigned long, const K3D_ShadowInstance*);
    void CleanIfOld(unsigned long a);
    long Load(OBJ* o, unsigned long id, void** slot);
    void AfterLoading();
};

extern char lbl_804A807C[0x480];           // K3D heap manager
extern char* lbl_8054E090;                 // K3D engine (scene at +0x10)
extern char* lbl_8054E178;                 // K3D render root
extern char* lbl_8054DD80;                 // loader
extern char* lbl_8054DD84;                 // universe (ViD)
extern void* lbl_8054DE70;                 // current ray record
extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* owner);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_80104C38(char* self);
extern "C" void __dt__18K3D_VisualInstanceFv(void* self, short flag);
extern "C" void fn_80120F5C(void* self, unsigned long a, unsigned long b);
extern "C" void fn_801210A4(void* self);
extern "C" void fn_8012107C(void* self, void* o, void* dst, unsigned long flags);
extern "C" void fn_8012ADD0(void* self);
extern "C" long fn_8012CD10(void* self, const char* cls);
extern "C" const char* spstr_GetClassName__21K3D_material_WiiBrushFv();
extern "C" void fn_80266CB8(void* self);
extern "C" void fn_80267570(void* self);
extern "C" void fn_8022A8A8(void* p);
extern "C" void fn_8022ABB4(void* p);
extern "C" void fn_8022B144(void* obj, void* loader, void* d8);
extern "C" void fn_8027E3BC(void* k3d, void* loader, unsigned long n);
extern "C" void fn_800312A4(unsigned long id, void* slot, void (*cb)(), void* a, long b);
extern "C" void* fn_8006D108(void* obj, long a, long b);
extern "C" void fn_80105674(void* ref);
void LOA_AddRefToAddress(void* p, long n);
void LOA_ResolveKey(BIG* loader, unsigned long* key, unsigned long a, char* b);
unsigned long VIS_b_SkipElement(unsigned long);
extern "C" void* fn_80105190(char* self, long n);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, void* owner);
extern "C" void* fn_800FA484(void* p);
extern "C" long fn_800FA4C4(void* pool, unsigned long n);
extern "C" void fn_800FA050(void* obj, unsigned long a);
extern "C" void* fn_802656CC(void* obj, void* gi);
extern "C" void* fn_80076DE4(void* universe, void* key, unsigned long kind, unsigned long index);
extern VIS_ShadowPool* lbl_8054DE44;

// ---- instance construction, duplication and destruction ----

// spawn: a new VIS (m == 0) or the given one, owner OBJ at +0x18
VIS* VIS::spo_GetNewVISInstance(OBJ* o, MDF* m) {
    VIS* p;
    if (m != 0) {
        p = (VIS*)m;
    } else {
        p = (VIS*)fn_800400DC(lbl_804A807C, 0x1b0, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
        if (p != 0) p = (VIS*)fn_80104C38((char*)p);
    }
    VIS_PTR(p, 0x18) = (char*)o;
    return p;
}

VIS* VIS::po_GetNewInstance(OBJ* o, MDF* m) {
    return spo_GetNewVISInstance(o, m);
}

// NONMATCHING: 99.9% register choice for the duplicated ref loads differs
VIS* VIS::po_Duplicate(OBJ* o, unsigned long flags, MDF* m) {
    char* self = (char*)this;
    char* n = (char*)((VIS_Self*)self)->f25(o, m);
    VIS_PTR(n, 0xD8) = VIS_PTR(self, 0xD8);
    LOA_AddRefToAddress(VIS_PTR(self, 0xD8), 1);
    if (VIS_PTR(self, 0xD8) != 0) {
        ((VIS_Ref*)VIS_PTR(self, 0xD8))->f9(n + 0x20, 1);
    }
    VIS_PTR(n, 0xE0) = VIS_PTR(self, 0xE0);
    LOA_AddRefToAddress(VIS_PTR(self, 0xE0), 1);
    VIS_U8(n, 0x1A0) = VIS_U8(self, 0x1A0);
    fn_8012107C(self, o, n, flags);
    ((K3D_VisualInstance*)(n + 0x20))->Duplicate(*(K3D_VisualInstance*)(self + 0x20));
    if (VIS_PTR(n, 0xD8) != 0) {
        ((K3D_GraphicInstance*)(n + 0x20))->SetBV((BV_BoundingVolume*)VIS_PTR(VIS_PTR(n, 0xD8), 0x14));
    }
    LOA_AddRefToAddress(VIS_PTR(n, 0x114), 1);
    VIS_U32(n, 0x1AC) = VIS_U32(self, 0x1AC);
    if (VIS_PTR(self, 0x1A8) != 0) {
        VIS_U32(n, 0x1A4) = 1;
        ((VIS*)n)->ComputeShadowInstance(0, 0, (const K3D_ShadowInstance*)VIS_PTR(self, 0x1A8));
    }
    ((VIS_Self*)n)->f23();
    return (VIS*)n;
}

void VIS::Destroy(unsigned long a, unsigned long b) {
    char* self = (char*)this;
    if (b != 0) return;
    ((K3D_Scene*)VIS_PTR(lbl_8054E090, 0x10))->RegisterInstanceVisibility((K3D_GraphicInstance*)(self + 0x20), 0, 0);
    ((K3D_Scene*)VIS_PTR(lbl_8054E090, 0x10))->UnregisterInstance2D((K3D_GraphicInstance*)(self + 0x20));
    fn_8012ADD0(self);
    DestroyBasicShadow();
    DestroyReferences();
    fn_80120F5C(self, a, b);
    if (a != 0 && self != 0) {
        ((VIS_Self*)self)->f0(1);
    }
}

extern "C" void* __dt__3VISFv(void* self, short flag) {
    if (self != 0) {
        __dt__18K3D_VisualInstanceFv((char*)self + 0x20, -1);
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

void VIS::DestroyReferences() {
    char* self = (char*)this;
    if (VIS_PTR(self, 0xD8) != 0) {
        ((VIS_Ref*)VIS_PTR(self, 0xD8))->f9(self + 0x20, 0);
        ((VIS_Ref*)VIS_PTR(self, 0xD8))->f7();
        VIS_PTR(self, 0xD8) = 0;
    }
    if (VIS_PTR(self, 0xE0) != 0) {
        fn_8022A8A8(VIS_PTR(self, 0xE0));
        VIS_PTR(self, 0xE0) = 0;
    }
}

extern "C" void fn_80104FD0() {}

void VIS::DestroyBasicShadow() {
    char* self = (char*)this;
    if (VIS_PTR(self, 0x1A8) != 0) {
        ((K3D_Scene*)VIS_PTR(lbl_8054E090, 0x10))->RegisterInstanceVisibility((K3D_GraphicInstance*)VIS_PTR(self, 0x1A8), 0, 0);
        if (VIS_PTR(self, 0x1A8) != 0) {
            ((VIS_Ref*)VIS_PTR(self, 0x1A8))->f0(1);
        }
        VIS_PTR(self, 0x1A8) = 0;
        VIS_U32(self, 0x1A4) = 0;
    }
}

extern "C" void fn_80105048(char* self) {
    fn_801210A4(self);
    fn_8012ADD0(self);
    if (VIS_PTR(self, 0xD8) != 0) {
        ((VIS_Ref*)VIS_PTR(self, 0xD8))->f1(self + 0x20);
    }
    if (VIS_PTR(self, 0xE0) != 0) fn_8022ABB4(VIS_PTR(self, 0xE0));
    fn_80267570(self + 0x20);
    ((VIS*)self)->ComputeShadowInstance(0, 0, 0);
}

// NONMATCHING: 99.6% switch lowering of the two kind cases differs slightly
extern "C" long fn_801050C8(char* self, long arg) {
    char* d8 = VIS_PTR(self, 0xD8);
    if (d8 == 0) return 0;
    int kind = (unsigned char)((VIS_Ref*)d8)->f8();
    switch (kind) {
    case 1: {
        char* obj = VIS_PTR(VIS_PTR(self, 0xD8), 0x14);
        ((void (*)(void*, long))VIS_VT4(obj, 0x34))(obj, arg);
        return 1;
    }
    case 2: {
        char* obj = VIS_PTR(fn_80105190(self + 0x20, 0), 0x14);
        ((void (*)(void*, long))VIS_VT4(obj, 0x34))(obj, arg);
        return 1;
    }
    default:
        return 0;
    }
}

extern "C" unsigned char fn_80105188(char* self) {
    return VIS_U8(self, 8);
}

// Resolves the object at +0xB8 through its vtable: slot 0x14 with self when n == -1, else slot 0x10 with n.
struct VIS_Obj {                        // vtable slots of the object at +0xB8 (+0x10 and +0x14; slot k is at 8 + 4k)
    virtual void f0();
    virtual void f1();
    virtual void* f2(long n);
    virtual void* f3(void* self);
};

// NONMATCHING: 94.7% vtable load order around the two slot calls differs
extern "C" void* fn_80105190(char* self, long n) {
    char* p = VIS_PTR(self, 0xB8);
    if (p == 0) return 0;
    if (n == -1) return ((VIS_Obj*)p)->f3(self);
    return ((VIS_Obj*)p)->f2(n);
}

extern "C" void fn_801051DC() {}

extern "C" long fn_801051E0() {
    return 0;
}

// NONMATCHING: 92.7% block order of the two kind cases differs
long VIS::b_GetAABox(MTH_tt_Box* box, unsigned long) {
    char* self = (char*)this;
    char* d8 = VIS_PTR(self, 0xD8);
    if (d8 == 0) return 0;
    int kind = (unsigned char)((VIS_Ref*)d8)->f8();
    switch (kind) {
    case 1: {
        char* m =(char*)fn_8006D108(VIS_PTR(self, 0x18), 1, 1);
        char* obj = VIS_PTR(d8, 0x14);
        ((void (*)(void*, void*, MTH_tt_Box*))VIS_VT4(obj, 0x40))(obj, m, box);
        return 1;
    }
    case 2: {
        char* x = (char*)fn_80105190(self + 0x20, 0);
        char* m = (char*)fn_8006D108(VIS_PTR(self, 0x18), 1, 1);
        char* obj = VIS_PTR(x, 0x14);
        ((void (*)(void*, void*, MTH_tt_Box*))VIS_VT4(obj, 0x40))(obj, m, box);
        return 1;
    }
    default:
        return 0;
    }
}

// NONMATCHING: 71.6% pool search loop, block init and push are in a different order than the asm; logic follows the asm
void VIS::ComputeShadowInstance(unsigned long a, unsigned long b, const K3D_ShadowInstance* src) {
    char* self = (char*)this;
    int f31 = (b != 0) || (VIS_PTR(self, 0x1A8) == 0);
    int f29 = (VIS_U32(self, 0x1A4) != 0) || (VIS_PTR(self, 0x1A8) != 0);
    if (VIS_U32(self, 0x1A4) != 0) {
        if (VIS_PTR(self, 0x1A8) == 0) {
            VIS_ShadowPool* T = lbl_8054DE44;
            void* r = 0;
            unsigned long i = 0;
            for (; i < T->count; i++) {
                r = fn_800FA484(T->data[i]);
                if (r != 0) break;
            }
            if (i >= T->count) {
                // nothing free: allocate a block of e elements (0x158 bytes each) with a free list
                unsigned long K = T->k;
                unsigned long E = T->e;
                unsigned long m = 16 % K;
                unsigned long off = (m != 0 ? K - m : 0) + 0x10;
                char* heap = lbl_804A807C;
                void* user = *(void**)((char*)fn_80007368(heap) + 0x24);
                char* blk = (char*)fn_800401B0(heap, off + E * 0x158, K, user);
                if (blk != 0) {
                    VIS_U32(blk, 0) = 0;
                    VIS_U32(blk, 4) = E;
                    VIS_U32(blk, 8) = 0;
                    VIS_PTR(blk, 0xC) = blk + off;
                    char* el = blk + off;
                    for (unsigned long j = 0; j + 1 < E; j++) {
                        VIS_U32(el, 0) = j + 1;
                        el += 0x158;
                    }
                    VIS_U32(el, 0) = 0xFFFFFFFF;
                }
                // push the block into the pool (growing the array when full), then take an element from it
                long need = 1;
                if (T->data == 0 || T->count == T->capacity) {
                    unsigned long cap = T->capacity;
                    unsigned long n = ((cap * 3) >> 1) + 4;
                    if (n > cap * 2) n = cap * 2;
                    if (n < 4) n = 4;
                    need = fn_800FA4C4(T, n);
                }
                if (need != 0) {
                    T->data[T->count] = blk;
                    unsigned long nc = T->count + 1;
                    if (nc > T->capacity) fn_800FA4C4(T, nc);
                    T->count = nc;
                }
                r = fn_800FA484(T->data[T->count - 1]);
            }
            if (r != 0) r = fn_802656CC(r, self + 0x20);
            VIS_PTR(self, 0x1A8) = (char*)r;
        }
        if (src != 0) ((K3D_ShadowInstance*)VIS_PTR(self, 0x1A8))->Duplicate(*src);
        if (VIS_U32(self, 0x1AC) != 0) {
            VIS_U32(VIS_PTR(self, 0x1A8), 0x154) = VIS_U32(self, 0x1AC) + 0xD8;
        }
        ((VIS_Ref*)VIS_PTR(self, 0x1A8))->f1(0);
        VIS_U8(VIS_PTR(self, 0x1A8), 0x14D) = VIS_U8(self, 0xEE);
    } else {
        if (VIS_PTR(self, 0x1A8) != 0) DestroyBasicShadow();
    }
    if (a != 0) {
        char* o = VIS_PTR(self, 0x18);
        if ((VIS_U32(o, 0x18) & 0x20000000) == 0) {
            if (f31 != 0 && VIS_PTR(self, 0x1A8) != 0) ((VIS_Self*)self)->f17(0);
        } else if (f29 != 0) {
            char* mdl = VIS_PTR(o, 0x84);
            char* v = (mdl != 0) ? *(char**)mdl : 0;
            if (v != 0) {
                void* r3 = fn_80076DE4(lbl_8054DD84, (mdl != 0 ? *(char**)mdl : 0) + 0x2c, 6, 0);
                if (r3 != 0) fn_800FA050(r3, a);
            }
        }
    }
}

void VIS::CleanIfOld(unsigned long a) {
    K3D_geometric* g = ((MDF*)this)->po_GetGeometric(-1);
    if (g != 0) {
        ((VIS_Geo*)g)->f13(a);
    }
}

long VIS::Load(OBJ* o, unsigned long id, void** slot) {
    fn_800312A4(id, slot, (void (*)())fn_80105674, o, 0);
    return 1;
}

void VIS::AfterLoading() {
    char* self = (char*)this;
    if (VIS_PTR(self, 0xE0) != 0) fn_8022B144(VIS_PTR(self, 0xE0), lbl_8054DD80, VIS_PTR(self, 0xD8));
    if (VIS_PTR(self, 0xD8) != 0) {
        ((VIS_Ref*)VIS_PTR(self, 0xD8))->f10(lbl_8054DD80);
        ((VIS_Ref*)VIS_PTR(self, 0xD8))->f9(self + 0x20, 1);
    }
    if (VIS_U32(self, 0x114) != 0) fn_8027E3BC(lbl_8054E178, lbl_8054DD80, VIS_U32(self, 0x114));
    LOA_ResolveKey((BIG*)lbl_8054DD80, (unsigned long*)(self + 0x1AC), 0, 0);
    if (VIS_PTR(self, 0x1A8) != 0 && VIS_U32(VIS_PTR(self, 0x1A8), 0x11C) != 0) {
        fn_8027E3BC(lbl_8054E178, lbl_8054DD80, VIS_U32(VIS_PTR(self, 0x1A8), 0x11C));
    }
    if (fn_8012CD10(self, spstr_GetClassName__21K3D_material_WiiBrushFv()) != 0) {
        K3D_geometric* g = ((MDF*)self)->po_GetGeometric(-1);
        if (VIS_U32(g, 0x6C) == 0) g->ProximityComputeFast();
    }
    ((VIS_Self*)self)->f23();
    fn_80266CB8(self + 0x20);
    if (VIS_PTR(self, 0xD8) != 0) {
        ((K3D_GraphicInstance*)(self + 0x20))->SetBV((BV_BoundingVolume*)VIS_PTR(VIS_PTR(self, 0xD8), 0x14));
    }
}

extern "C" void fn_801062D4() {}

unsigned long VIS_b_SkipElement(unsigned long idx) {
    char* ray = (char*)lbl_8054DE70;
    char* t = VIS_PTR(ray, 0x38);
    if (t == 0) return 1;
    if (!(idx < VIS_U16(t, 2))) idx = 0;
    char* elem = *(char**)(VIS_PTR(t, 4) + idx * 4);
    if (elem == 0) return 1;
    return ((ViD*)lbl_8054DD84)->b_TestFilterMaterial(elem) != 0;
}
