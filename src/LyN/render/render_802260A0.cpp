// K3D water/chrome/cartoon material factories and small accessors (render TU at 0x802260A0-0x8022648C).
// Objects come from the K3D heap lbl_804A807C (fn_800400DC alloc, fn_800403C4 free).
#include "LyN/lyn.h"

extern void* lbl_8054E178;              // K3D video/render root
extern char lbl_804A807C[0x480];        // K3D heap manager
extern void* lbl_8045F248[4];           // vtable of the 0x50-byte material (slots 0x3c, 0x8c)
extern void* lbl_8045F2E0[4];           // vtable of the 0x2c-byte material
extern const char lbl_8042B900[0x20];   // "K3D_material_WiiCartoonMultiTex"
extern const char lbl_8042B920[0x70];   // "[K3D]FAT0014: Can't load %s info, too recent ..." (data version)
extern const char lbl_8042B990[0x14];   // "WiiChrome Material"
extern const char lbl_8042B9A4[0x17];   // "K3D_material_WiiChrome"

extern "C" void fn_80233A58(void* self);                                  // tail-call target
extern "C" void fn_80225E20(void* self, long n);                          // base ctor
extern "C" void fn_80225E5C(void* self, long n);
extern "C" void fn_80226FE4(void* self, long n);
extern "C" void* fn_80226F68(void* self, long n);
extern "C" void* fn_802260CC(void* self);
extern "C" void* fn_80226258(void* self);
extern "C" long fn_802262FC(void* self);
extern "C" long fn_802272C4(void* self, long v);
extern "C" unsigned long* fn_802CC540(long);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);  // alloc
extern "C" void fn_800403C4(void* heap, void* p);                         // free
extern "C" unsigned long fn_8002CCDC(void* p, long a, long b, long c);
extern "C" int fn_80083024(const char* fmt, const char* name, unsigned long ver, long max, ...);

struct K3D_Root_ { char pad[0x104]; unsigned long a104; char pad2[0xc]; unsigned long a114; };
struct K3D_Obj_ { void** vtbl; char pad[0x1c]; unsigned char* p20; };     // +0x20 = sub-struct pointer

// Vtable views (vptr at +0, slot at 8 + 4*index): index 13 = byte +0x3c (init), index 33 = byte +0x8c.
struct K3D_VF13 {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9();
    virtual void f10(); virtual void f11(); virtual void f12();
    virtual void Init(void* a, void* b);
};
struct K3D_VF33 {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9();
    virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14();
    virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
    virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23(); virtual void f24();
    virtual void f25(); virtual void f26(); virtual void f27(); virtual void f28(); virtual void f29();
    virtual void f30(); virtual void f31(); virtual void f32();
    virtual void Slot33();
};

extern "C" void fn_802260A0(void* self)
{
    K3D_Root_* root = (K3D_Root_*)lbl_8054E178;
    if (root->a104 == root->a114) {
        fn_80233A58(self);
        return;
    }
    ((K3D_VF33*)self)->Slot33();
}

extern "C" void fn_802260C8() { }

// fn_802260CC is defined after its caller fn_80226118 (kept as bl; inlined otherwise).
extern "C" void* fn_80226118(void* a, void* b)
{
    unsigned long* tab = fn_802CC540(0);
    char* heap = lbl_804A807C;
    unsigned long idx = tab ? tab[*(unsigned long*)(heap + 0x388)] : 0;
    void* user = *(void**)(heap + idx * 0x2c + 0x3c);
    void* p = fn_800400DC(heap, 0x50, user);
    if (p) {
        p = fn_802260CC(p);
    }
    ((K3D_VF13*)p)->Init(a, b);
    return p;
}

extern "C" void* fn_802260CC(void* self)
{
    fn_80225E20(self, 4);
    ((K3D_Obj_*)self)->vtbl = lbl_8045F248;
    return self;
}

extern "C" const char* fn_8022610C() { return lbl_8042B900; }

extern "C" const char* fn_802261BC() { return lbl_8042B900; }

extern "C" long fn_802261C8() { return 0x50; }

extern "C" void fn_802261D0(void* self)
{
    K3D_Root_* root = (K3D_Root_*)lbl_8054E178;
    if (root->a104 == root->a114) {
        fn_80233A58(self);
        return;
    }
    ((K3D_VF33*)self)->Slot33();
}

extern "C" void* fn_802261F8(void* self) { return self; }

extern "C" void* fn_802261FC(void* self, long flags)
{
    if (self) {
        fn_80225E5C(self, 0);
        if ((short)flags > 0)
            fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

extern "C" void* fn_80226258(void* self);   // defined after fn_802263E8 (see below)

extern "C" void* fn_802262A0(void* self, long flags)
{
    if (self) {
        fn_80226FE4(self, 0);
        if ((short)flags > 0)
            fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

extern "C" long fn_80226330(void* self, long arg)
{
    long buf = arg;
    unsigned long r = fn_8002CCDC(&buf, 2, 0, 0);
    if (r < 3) return 0;
    if (r > 3) {
        fn_80083024(lbl_8042B920, lbl_8042B990, r, 3);
        return 0;
    }
    long t = fn_802272C4(self, buf);
    return buf + t - arg;
}

extern "C" const char* fn_802263C8() { return lbl_8042B9A4; }

extern "C" const char* fn_802263D4() { return lbl_8042B9A4; }

extern "C" long fn_802263E0() { return 0x2c; }

// fn_80226258 and fn_802262FC are defined after their caller fn_802263E8 (kept as bl; inlined otherwise).
extern "C" void* fn_802263E8(void* a, void* b)
{
    unsigned long* tab = fn_802CC540(0);
    char* heap = lbl_804A807C;
    unsigned long idx = tab ? tab[*(unsigned long*)(heap + 0x388)] : 0;
    void* user = *(void**)(heap + idx * 0x2c + 0x3c);
    void* p = fn_800400DC(heap, 0x2c, user);
    if (p) {
        p = fn_80226258(p);
    }
    ((K3D_VF13*)p)->Init(a, b);
    return p;
}

extern "C" void* fn_80226258(void* self)
{
    fn_80226F68(self, 2);
    ((K3D_Obj_*)self)->vtbl = lbl_8045F2E0;
    fn_802262FC(self);
    return self;
}

extern "C" long fn_802262FC(void* self)
{
    ((K3D_Obj_*)self)->p20[0x94] = 0x0e;
    ((K3D_Obj_*)self)->p20[0x95] = 0;
    ((K3D_Obj_*)self)->p20[0x96] = 0;
    ((K3D_Obj_*)self)->p20[0x5c] = 2;
    return 1;
}
