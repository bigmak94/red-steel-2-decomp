// SLib aux / vocal morpher / insert-instance functions of packet D0341: engine 0x801D64B0-0x801D9728.
// Written here: 801D64B0-801D6960 (empty/zero accessors, SLib_aux_vocalmorpher ctor/dtor/size/Copy/slot
// lookup) and 801D707C, 801D8D84. Not written yet (no verified logic): 801D6984, 801D6E28, 801D6F40, 801D70CC,
// 801D7810, 801D7B1C, 801D8178, 801D8A30, 801D8DF0, 801D920C, 801D9534.
// Vtables: lbl_8044FC04 = SLib_aux_vocalmorpher, lbl_8044FBF0 = SLib_insert_instance_3dCone.
#include "LyN/lyn.h"

class SLib_aux;
struct MTH_tt_Curve;
struct LOA_tt_Ref;

extern char lbl_804A807C[0x480];                 // engine heap
extern char lbl_8044FC04[0x10];                 // vtable SLib_aux_vocalmorpher
extern char lbl_8044FBF0[0x10];                 // vtable (SLib_insert_instance_3dCone)
extern void* lbl_8054DD80;                       // curve load callback user data (sda21)
extern float lbl_8054F060;                       // 0.0f
extern float lbl_8054F078;                       // 1.0f
extern float lbl_8054FC98;                       // 0.867f
extern float lbl_8054FC9C;                       // 0.506f

extern "C" void fn_801B7D80(void*, long);
extern "C" void fn_800403C4(void*, void*);
extern "C" void* fn_800400DC(void*, void*, void*);
extern "C" unsigned long* fn_802CC540(long);
extern "C" long fn_801D3548(void*, long);
extern "C" void fn_801BDF08();
extern "C" float fn_8002CE54(void*, long, long);
extern "C" void fn_8002CE84(void*, void*, long, long);
extern "C" unsigned long fn_8002CCDC(void*, long, long, long);
extern "C" long fn_8002CC1C(void*, long, long);
extern "C" void fn_800312A4(void*, void*, void (*)(), void*, unsigned long);
void Priv_ReadDOEf32(float*, void**, unsigned char, const char*);
void LOA_AddRefToAddress(void*, long);
void MTH_CurveDestroyFile(MTH_tt_Curve*);
void MTH_p_Callback_CurveLoad(LOA_tt_Ref*);

// SLib_aux_vocalmorpher layout (raw offsets)
struct SLib_vm_ {
    void* vptr;             // +0x00
    unsigned short u4;      // +0x04
    unsigned short u6;      // +0x06
    long i8;                // +0x08
    char pad0c[4];
    float f10;              // +0x10
    char pad14[4];
    float f18;              // +0x18
    void* p1c;              // +0x1C curve
    void* p20;              // +0x20 curve
    float f24;              // +0x24
    float f28;              // +0x28
    float f2c;              // +0x2C
};

// ---- 801D64B0 .. 801D64C4: empty accessors (SLib_mic / SLib_aux_ringmodulator) ----
extern "C" long fn_801D64B0() { return 0; }
extern "C" void fn_801D64B8(void*, long) {}
extern "C" unsigned long fn_801D64BC(void*) { return 0; }
extern "C" void fn_801D64C4(void*, void*) {}

// ---- 801D64C8: release helper (non-null: detach, then heap-free when flag > 0) ----
extern "C" void* fn_801D64C8(void* self, short flag) {
    if (self) {
        fn_801B7D80(self, 0);
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// ---- 801D6524: SLib_aux_vocalmorpher default setup (vptr, fields), returns this ----
// NONMATCHING: 76% float constant/vtable schedule differs
extern "C" void* fn_801D6524(void* self) {
    SLib_vm_* o = (SLib_vm_*)self;
    fn_801BDF08();
    float c0 = lbl_8054F060;
    void* vt = lbl_8044FC04;
    float c3 = lbl_8054FC98;
    float c2 = lbl_8054FC9C;
    float c1 = lbl_8054F078;
    o->vptr = vt;
    o->u6 = 0x1A;
    o->u4 = 2;
    o->f10 = c3;
    o->f18 = c2;
    o->p1c = 0;
    o->p20 = 0;
    o->f24 = c1;
    o->f28 = c0;
    o->f2c = c0;
    return self;
}

// ---- 801D6634: size of the object (0x30 + curve sizes when flag set) ----
extern "C" long fn_801D6634(void* self, long flag) {
    SLib_vm_* o = (SLib_vm_*)self;
    long r = 0x30;
    if (flag) {
        if (o->p1c) r = fn_801D3548(o->p1c, 1) + 0x30;
        if (o->p20) r += fn_801D3548(o->p20, 1);
    }
    return r;
}

// ---- 801D65A0: ~SLib_aux_vocalmorpher(flag): release both curves, heap-free when flag > 0 ----
// NONMATCHING: 83% scheduling of curve release and vptr store
extern "C" void* fn_801D65A0(void* self, short flag) {
    SLib_vm_* o = (SLib_vm_*)self;
    o->vptr = lbl_8044FC04;
    if (o->p1c) MTH_CurveDestroyFile((MTH_tt_Curve*)o->p1c);
    o->p1c = 0;
    if (o->p20) MTH_CurveDestroyFile((MTH_tt_Curve*)o->p20);
    o->p20 = 0;
    if (flag > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

// ---- 801D669C: load the morpher from a data handle (mode < 2: bit flags, else a single word) ----
// NONMATCHING: 95% register allocation around the 0x8 flag computation
extern "C" void fn_801D669C(void* self, void* h, unsigned long mode) {
    SLib_vm_* o = (SLib_vm_*)self;
    Priv_ReadDOEf32(0, (void**)h, 1, 0);
    Priv_ReadDOEf32(0, (void**)h, 1, 0);
    o->f10 = fn_8002CE54(h, 2, 0);
    o->f18 = fn_8002CE54(h, 2, 0);
    unsigned long n = fn_8002CCDC(h, 2, 0, 0);
    if (n) fn_800312A4((void*)n, &o->p1c, (void (*)())&MTH_p_Callback_CurveLoad, lbl_8054DD80, 0);
    n = fn_8002CCDC(h, 2, 0, 0);
    if (n) fn_800312A4((void*)n, &o->p20, (void (*)())&MTH_p_Callback_CurveLoad, lbl_8054DD80, 0);
    fn_8002CE84(&o->f24, h, 2, 0);
    if (mode < 2) {
        unsigned short a = (unsigned short)fn_8002CC1C(h, 2, 0);
        unsigned short b = (unsigned short)fn_8002CC1C(h, 2, 0);
        o->i8 = 0;
        if (a != 0xFFFF) o->i8 = 1 << a;
        if (b != 0xFFFF) o->i8 |= 0x100;
    } else {
        o->i8 = fn_8002CCDC(h, 2, 0, 0);
    }
}

// ---- 801D6814: slot lookup, construct a 0x30 SLib_aux_vocalmorpher from the slot, then vfunc 4 (obj, self) ----
// NONMATCHING: 67% slot-table address materialization order and vfunc load
extern "C" void* fn_801D6814(void* self) {
    unsigned long* t = fn_802CC540(0);
    long r0 = 0;
    if (t) r0 = t[*(unsigned long*)(lbl_804A807C + 0x388)];
    void* v = *(void**)(lbl_804A807C + r0 * 0x2c + 0x3c);
    void* obj = fn_800400DC(lbl_804A807C, (void*)0x30, v);
    if (obj) obj = fn_801D6524(obj);
    typedef void (*VFn)(void*, void*);
    ((VFn)(*(void***)obj)[4])(obj, self);
    return obj;
}

// ---- 801D68B0: SLib_aux_vocalmorpher::Copy(const SLib_aux*): copy fields, swap curve refs ----
// NONMATCHING: 86% copy scheduling of the float fields
extern "C" void fn_801D68B0(void* self, void* src) {
    SLib_vm_* d = (SLib_vm_*)self;
    SLib_vm_* s = (SLib_vm_*)src;
    d->f10 = s->f10;
    void* old = d->p1c;
    d->f18 = s->f18;
    if (old) MTH_CurveDestroyFile((MTH_tt_Curve*)old);
    d->p1c = s->p1c;
    if (s->p1c) LOA_AddRefToAddress(s->p1c, 1);
    if (d->p20) MTH_CurveDestroyFile((MTH_tt_Curve*)d->p20);
    d->p20 = s->p20;
    if (s->p20) LOA_AddRefToAddress(s->p20, 1);
    d->i8 = s->i8;
}

// ---- 801D6960: b_IsEqual (const): writes a temporary object (vptr lbl_8044FBF0, flags 0xB) ----
class SLib_aux_vocalmorpher {
public:
    void b_IsEqual(const SLib_aux* aux) const;
};
// NONMATCHING: 42% compiler folds the flag constants (target keeps li/ori steps)
void SLib_aux_vocalmorpher::b_IsEqual(const SLib_aux* aux) const {
    unsigned long* p = (unsigned long*)this;
    unsigned long fl = 1;
    unsigned long vt = (unsigned long)lbl_8044FBF0;
    fl |= 2;
    p[2] = (unsigned long)aux;
    fl |= 8;
    p[0] = vt;
    p[1] = fl;
}

// ---- 801D707C: ~SLib_insert_instance_3dCone(flag): heap-free when flag > 0 ----
extern "C" void* __dt__27SLib_insert_instance_3dConeFv(void* self, short flag) {
    if (self && flag > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

// ---- 801D8D84: slot lookup, then construct-into-slot with size = self (no return) ----
// NONMATCHING: 60% slot-table address materialization order
extern "C" void fn_801D8D84(void* self) {
    unsigned long* t = fn_802CC540(0);
    long r0 = 0;
    if (t) r0 = t[*(unsigned long*)(lbl_804A807C + 0x388)];
    void* v = *(void**)(lbl_804A807C + r0 * 0x2c + 0x3c);
    fn_800400DC(lbl_804A807C, self, v);
}
