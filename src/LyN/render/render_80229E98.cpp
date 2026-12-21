// K3D render helpers at 0x80229E98-0x8022A21C: material name getters, a tail-call trampoline group,
// the K3D object factory (heap 0x388 table lookup, 0x30-byte object), and the material vtable
// (lbl_8045F758: dtor slot 2 = fn_8022A034, init slot 3 = fn_8022A090).
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];        // K3D heap manager
extern void* lbl_8054E178;              // K3D video/render root
extern void* lbl_8045F758[4];           // vtable of the 0x118-byte material
extern const char lbl_8042BD80[0x1a];   // "K3D_material_WiiSimpleTex"
extern float lbl_8054F060;              // 0.0f
extern float lbl_8054F078;              // 1.0f
extern float lbl_8054F1F8;              // 0.2f

extern "C" void fn_80227A78(void* self, unsigned long key, float value);
extern "C" float fn_80227A94(void* self, unsigned long key);
extern "C" void fn_80227AAC(void* self, unsigned long key, float a, float b);
extern "C" void fn_80227AC8(void* self, void* p20, void* a, void* b);
extern "C" void* fn_80229D64(void* p);
extern "C" void fn_8022BA00(void* self);
extern "C" void fn_8022BA2C(void* self, long flag);
extern "C" void fn_8022BA7C(void* self);
extern "C" void fn_8022BB34(void* self, long arg);
extern "C" void fn_8022C5A0(void* sub);
extern "C" void fn_8022C5DC(void* sub, long arg);
extern "C" void fn_80226EE0(void* sub);
extern "C" long fn_80226EA4(long n);
extern "C" void fn_8027DA78(void* mgr, void* handle);   // release handle
extern "C" void fn_800268F4(void* out, void* p);
extern "C" unsigned long* fn_802CC540(long);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* memset(void* p, int c, unsigned long n);

struct K3D_Obj3_ { void** vtbl; char pad[0x1c]; unsigned char* p20; };

// Vtable views (vptr at +0, slot at 8 + 4*index): index 1 = byte +0xc (init), index 13 = byte +0x3c (create).
struct K3D_VF1 {
    virtual void f0();
    virtual void Init();
};
struct K3D_VF13 {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9();
    virtual void f10(); virtual void f11(); virtual void f12();
    virtual void Create(void* a, void* b);
};

// Material object: sub-objects at 0x1c / 0x58 / 0x9c / 0xa4, pointer fields 0x94 0x98 0xe4 0xe8.
struct K3D_Mat2_ {
    void** vtbl;              // 0x00
    char p04[0x18];           // 0x04
    char subA[0x3c];          // 0x1c
    char subB[0x3c];          // 0x58
    void* p94;                // 0x94
    void* p98;                // 0x98
    char subC[8];             // 0x9c
    char subD[0x3c];          // 0xa4
    unsigned char flagE0;     // 0xe0
    char pad_e1[3];           // 0xe1
    void* pE4;                // 0xe4
    void* pE8;                // 0xe8
    long vEC;                 // 0xec
    float f0, f4, f8, fc, f100;   // 0xf0..0x100
    long v104;                // 0x104
    char mem108[8];           // 0x108 (memset clears 0x10 bytes from here)
    float f110;               // 0x110
};

extern "C" const char* fn_80229E98() { return lbl_8042BD80; }

extern "C" const char* fn_80229EA4() { return lbl_8042BD80; }

extern "C" long fn_80229EB0() { return 0x30; }

extern "C" void fn_80229EB8(void* self, unsigned long key, float value) { fn_80227A78(self, key, value); }

extern "C" void fn_80229EBC(void* self, unsigned long key, float a, float b) { fn_80227AAC(self, key, a, b); }

extern "C" float fn_80229EC0(void* self, unsigned long key) { return fn_80227A94(self, key); }

extern "C" void fn_80229EC4(void* self, void* a, void* b)
{
    fn_80227AC8(self, ((K3D_Obj3_*)self)->p20, a, b);
}

extern "C" long fn_80229ED8(void* self, unsigned long which)
{
    K3D_Obj3_* o = (K3D_Obj3_*)self;
    switch (which) {
    case 1: {
        long v;
        fn_800268F4(&v, o->p20);
        return v;
    }
    case 2:
        return *(unsigned char*)(o->p20 + 0x3);
    case 3:
        return *(unsigned char*)(o->p20 + 0x46);
    default:
        return -1;
    }
}

// Object factory: heap lookup of a per-type user pointer, 0x30-byte alloc, ctor, virtual slot 15.
extern "C" void* fn_80229F40(void* a, void* b)
{
    unsigned long* tab = fn_802CC540(0);
    char* heap = lbl_804A807C;
    unsigned long idx = tab ? tab[*(unsigned long*)(heap + 0x388)] : 0;
    void* user = *(void**)(heap + idx * 0x2c + 0x3c);
    void* p = fn_800400DC(heap, 0x30, user);
    if (p) {
        p = fn_80229D64(p);
    }
    ((K3D_VF13*)p)->Create(a, b);
    return p;
}

extern "C" void* fn_80229FE4(void* self)
{
    fn_8022BA00(self);
    ((K3D_Obj3_*)self)->vtbl = lbl_8045F758;
    ((K3D_VF1*)self)->Init();
    return self;
}

// Dtor: slot 2 of lbl_8045F758. Frees the object when flag > 0.
extern "C" void* fn_8022A034(void* self, short flag)
{
    if (self) {
        fn_8022BA2C(self, 0);
        if (flag > 0) {
            fn_800403C4(lbl_804A807C, self);
        }
    }
    return self;
}

// Init: slot 3 of lbl_8045F758.
extern "C" void fn_8022A090(void* selfv)
{
    K3D_Mat2_* self = (K3D_Mat2_*)selfv;
    fn_8022C5A0(self->subA);
    self->p94 = 0;
    fn_8022C5A0(self->subB);
    self->p98 = 0;
    self->f0 = 0.2f;
    self->f4 = 0.2f;
    self->f8 = 0.0f;
    self->fc = 0.0f;
    self->f100 = 1.0f;
    self->v104 = 0;
    memset(self->mem108, 0, 0x10);
    self->f110 = 1.0f;
    fn_80226EE0(self->subC);
    self->flagE0 = 1;
    self->vEC = fn_80226EA4(0xf);
    fn_8022BA7C(self);
}

// Release/detach: when the root and arg are set, releases the four optional pointers, then
// detaches the sub-objects.
extern "C" void fn_8022A13C(void* selfv, long arg)
{
    K3D_Mat2_* self = (K3D_Mat2_*)selfv;
    if (lbl_8054E178 && arg) {
        if (self->p94) fn_8027DA78((char*)lbl_8054E178 + 0x498, self->p94);
        if (self->p98) fn_8027DA78((char*)lbl_8054E178 + 0x498, self->p98);
        if (self->pE4) fn_8027DA78((char*)lbl_8054E178 + 0x498, self->pE4);
        if (self->pE8) fn_8027DA78((char*)lbl_8054E178 + 0x498, self->pE8);
        self->p94 = 0;
        self->p98 = 0;
        self->pE4 = 0;
        self->pE8 = 0;
    }
    fn_8022C5DC(self->subA, arg);
    fn_8022C5DC(self->subB, arg);
    fn_8022C5DC(self->subD, arg);
    fn_8022BB34(self, arg);
}
