// K3D UV modifiers (texture-coordinate animation): Translation, Rotation, Scale.
// Object layout: base header of 0xC bytes, vptr at +0xC. The vptr is stored by hand (K3D_SetVptr) and virtual
// calls go through K3D_UVVObj, a dummy virtual class whose vptr CodeWarrior also places at +0xC.
// Rotation/Scale: angle in degrees (wrapped to 0..360), sin/cos at +0x24/+0x28. Rotation flags word at +0x1C
// (bit 0 = active). VR port: Rotation builds a 2x3 affine UV transform around the pivot (+0x14,+0x18).
#include "LyN/lyn.h"

extern "C" void* fn_80076B78(unsigned long size);             // operator new (size)
extern "C" void fn_800403C4(void* heap, void* p);              // delete helper (heap = lbl_804A807C)
extern "C" float fn_800ECD38(float x, float m);                // wrap x (radians, period m)
extern "C" unsigned long fn_8002CCDC(char** s, long kind, long a, long b);   // read count from stream
extern "C" float fn_8002CE54(char** s, long kind, long a);                   // read float from stream
extern "C" double floor(double);
extern "C" char __vt__23K3D_UVModifier_Rotation[];
extern "C" char __vt__20K3D_UVModifier_Scale[];
void OptCosSin_0_2pi(float a, float* c, float* s);
void MUL_MTX_42(float* dst, const float* a, const float* b);

extern float lbl_8054FE38;      // 1/360
extern float lbl_8054F230;      // 360
extern float lbl_8054FBB8;      // pi/180
extern float lbl_8054F350;      // 2*pi
extern float lbl_8054F060;      // 0.0f
extern float lbl_8054F078;      // 1.0f
extern char lbl_804A807C[];     // allocator heap for the deleting destructors
extern char lbl_8042BF78[];     // "K3D_UVModifier_Rotation"
extern char lbl_8042BF90[];     // "K3D_UVModifier_Scale"

inline void* operator new(unsigned long, void* p) { return p; }   // placement new (no <new> in lyn.h)

// Vptr at +0xC of the object.
inline void K3D_SetVptr(void* self, char* vt) { *(char**)((char*)self + 0xC) = vt; }
// Virtual calls go through a real virtual class: CodeWarrior places the vptr after the 0xC bytes of data that
// precede the first virtual, so the vptr is at +0xC and `this` is passed unchanged (slot i at 8 + 4*i).
struct K3D_UVVObj {
    char hdr[0xC];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
};

class K3D_UVModifier {
public:
    K3D_UVModifier(unsigned long mode);
    unsigned long u32_Load(char* s);
    long b_CanUpdate(unsigned long ul);
    void Copy(const K3D_UVModifier* o);
};

class K3D_UVModifier_Translation : public K3D_UVModifier {
public:
    K3D_UVModifier_Translation();
    K3D_UVModifier_Translation(const K3D_UVModifier_Translation& o);
    ~K3D_UVModifier_Translation();
    K3D_UVModifier_Translation* po_Duplicate() const;
    void Copy(const K3D_UVModifier_Translation* o);
    char hdr[0x10];
    float f10, f14;
    unsigned long f18;
    float f1C, f20;
};

class K3D_UVModifier_Rotation : public K3D_UVModifier {
public:
    K3D_UVModifier_Rotation();
    K3D_UVModifier_Rotation(const K3D_UVModifier_Rotation& o);
    unsigned long u32_GetUVParamsFlags() const;
    unsigned long u32_Load(char* s);
    void Apply(float dt, unsigned long ul, float* out);
    char* spstr_GetClassName();
    const char* pstr_GetClassName() const;
    void Reset();
    K3D_UVModifier_Rotation* po_Duplicate() const;
    void Copy(const K3D_UVModifier_Rotation* o);
    char hdr[0x10];
    float f10, f14, f18;
    unsigned long flags;            // +0x1C, bit 0 = active
    float f20, f24, f28;            // angle (deg), sin, cos
};

class K3D_UVModifier_Scale : public K3D_UVModifier {
public:
    K3D_UVModifier_Scale();
    K3D_UVModifier_Scale(const K3D_UVModifier_Scale& o);
    unsigned long u32_Load(char* s);
    void Apply(float dt, unsigned long ul, float* out);
    char* spstr_GetClassName();
    const char* pstr_GetClassName() const;
    void Reset();
    void Copy(const K3D_UVModifier_Scale* o);
    char hdr[0x10];
    float sx, sy, f18, f1C;
};

// ---- Translation -------------------------------------------------------------------------------

K3D_UVModifier_Translation* K3D_UVModifier_Translation::po_Duplicate() const {
    K3D_UVModifier_Translation* p = (K3D_UVModifier_Translation*)fn_80076B78(0x24);
    p = new (p) K3D_UVModifier_Translation(*this);
    return p;
}

void K3D_UVModifier_Translation::Copy(const K3D_UVModifier_Translation* o) {
    K3D_UVModifier::Copy(o);
    f18 = o->f18;
    f10 = o->f10;
    f14 = o->f14;
    f1C = o->f1C;
    f20 = o->f20;
}

// ---- Rotation ----------------------------------------------------------------------------------

K3D_UVModifier_Rotation::K3D_UVModifier_Rotation() : K3D_UVModifier(3) {
    K3D_SetVptr(this, (char*)__vt__23K3D_UVModifier_Rotation);
    ((K3D_UVVObj*)this)->v6();
}

// Deleting destructor (the engine's vtable entry): delete with the heap helper when the flag is set.
extern "C" void* __dt__23K3D_UVModifier_RotationFv(void* self, short del) {
    if (self && del > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

unsigned long K3D_UVModifier_Rotation::u32_GetUVParamsFlags() const {
    return (flags & 1) ? 2 : 0;
}

unsigned long K3D_UVModifier_Rotation::u32_Load(char* s) {
    char* p = s;
    unsigned long n = K3D_UVModifier::u32_Load(s);
    p += n;
    unsigned long count = fn_8002CCDC(&p, 2, 0, 0);
    f10 = fn_8002CE54(&p, 2, 0);
    if (count >= 2) {
        f14 = fn_8002CE54(&p, 2, 0);
        f18 = fn_8002CE54(&p, 2, 0);
    }
    flags = fn_8002CCDC(&p, 2, 0, 0);
    ((K3D_UVVObj*)this)->v5();      // Reinit
    return p - s;
}

// Update: advance the angle by speed*dt (degrees, wrapped to 0..360), recompute sin/cos. Returns 1 when it updated.
// Float constants are written as literals: an extern float label may alias the members, which blocks the
// scheduler from hoisting the constant loads above the member stores.
extern "C" unsigned long fn_8022D3BC(K3D_UVModifier_Rotation* self, float dt, unsigned long ul) {
    if (!self->b_CanUpdate(ul)) return 0;
    if (!(self->flags & 1)) return 0;
    self->f20 = self->f10 * dt + self->f20;
    self->f20 = self->f20 - 360.0f * (float)floor(0.00277777994f * self->f20);
    OptCosSin_0_2pi(fn_800ECD38(0.017453292f * self->f20, 6.2831855f), &self->f28, &self->f24);
    return 1;
}

// 2x4 UV matrix: rotation by the angle around the pivot (f14, f18), then out = m * out.
void K3D_UVModifier_Rotation::Apply(float dt, unsigned long ul, float* out) {
    fn_8022D3BC(this, dt, ul);
    float in[8];
    in[0] = out[0]; in[1] = out[1]; in[2] = out[2]; in[3] = out[3];
    in[4] = out[4]; in[5] = out[5]; in[6] = out[6]; in[7] = out[7];
    float m[8] = {0};
    m[0] = f28; m[1] = -f24;
    m[3] = f14 + (f28 * -f14 + -f24 * -f18);
    m[4] = f24; m[5] = f28;
    m[7] = f18 + (f24 * -f14 + f28 * -f18);
    MUL_MTX_42(out, m, in);
}

char* K3D_UVModifier_Rotation::spstr_GetClassName() {
    return lbl_8042BF78;
}

const char* K3D_UVModifier_Rotation::pstr_GetClassName() const {
    return lbl_8042BF78;
}

// Reinit (vtable slot +0x1C, fn_8022D580): angle = speed, sin/cos from the un-wrapped angle.
extern "C" void fn_8022D580(K3D_UVModifier_Rotation* self) {
    self->f20 = self->f10;
    OptCosSin_0_2pi(fn_800ECD38(0.017453292f * self->f20, 6.2831855f), &self->f28, &self->f24);
}

void K3D_UVModifier_Rotation::Reset() {
    f10 = 0.0f;
    f14 = 0.0f;
    f18 = 0.0f;
    flags = 0;
    ((K3D_UVVObj*)this)->v5();      // Reinit
}

K3D_UVModifier_Rotation* K3D_UVModifier_Rotation::po_Duplicate() const {
    K3D_UVModifier_Rotation* p = (K3D_UVModifier_Rotation*)fn_80076B78(0x2C);
    p = new (p) K3D_UVModifier_Rotation(*this);
    return p;
}

// Defined after its caller: the target calls the copy constructor out of line (not inlined into po_Duplicate).
K3D_UVModifier_Rotation::K3D_UVModifier_Rotation(const K3D_UVModifier_Rotation& o) : K3D_UVModifier(o) {
    K3D_SetVptr(this, (char*)__vt__23K3D_UVModifier_Rotation);
    Copy(&o);
}

void K3D_UVModifier_Rotation::Copy(const K3D_UVModifier_Rotation* o) {
    K3D_UVModifier::Copy(o);
    f10 = o->f10;
    f20 = o->f20;
    f24 = o->f24;
    f28 = o->f28;
    f14 = o->f14;
    f18 = o->f18;
    flags = o->flags;
}

// ---- Scale -------------------------------------------------------------------------------------

K3D_UVModifier_Scale::K3D_UVModifier_Scale() : K3D_UVModifier(2) {
    K3D_SetVptr(this, (char*)__vt__20K3D_UVModifier_Scale);
    ((K3D_UVVObj*)this)->v6();
}

K3D_UVModifier_Scale::K3D_UVModifier_Scale(const K3D_UVModifier_Scale& o) : K3D_UVModifier(o) {
    K3D_SetVptr(this, (char*)__vt__20K3D_UVModifier_Scale);
    Copy(&o);
}

extern "C" void* __dt__20K3D_UVModifier_ScaleFv(void* self, short del) {
    if (self && del > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

unsigned long K3D_UVModifier_Scale::u32_Load(char* s) {
    char* p = s;
    unsigned long n = K3D_UVModifier::u32_Load(s);
    p += n;
    unsigned long count = fn_8002CCDC(&p, 2, 0, 0);
    sx = fn_8002CE54(&p, 2, 0);
    sy = fn_8002CE54(&p, 2, 0);
    if (count >= 2) {
        f18 = fn_8002CE54(&p, 2, 0);
        f1C = fn_8002CE54(&p, 2, 0);
    }
    ((K3D_UVVObj*)this)->v5();      // Reinit
    return p - s;
}

// 2x4 UV matrix: scale (sx, sy) around the pivot (f18, f1C), then out = m * out.
void K3D_UVModifier_Scale::Apply(float dt, unsigned long ul, float* out) {
    float in[8];
    in[0] = out[0]; in[1] = out[1]; in[2] = out[2]; in[3] = out[3];
    in[4] = out[4]; in[5] = out[5]; in[6] = out[6]; in[7] = out[7];
    float m[8] = {0};
    m[0] = sx;
    m[3] = sx * -f18;
    m[5] = sy;
    m[7] = sy * -f1C;
    MUL_MTX_42(out, m, in);
}

extern "C" unsigned long fn_8022D784(const K3D_UVModifier_Scale* self) {
    return 0;
}

char* K3D_UVModifier_Scale::spstr_GetClassName() {
    return lbl_8042BF90;
}

const char* K3D_UVModifier_Scale::pstr_GetClassName() const {
    return lbl_8042BF90;
}

extern "C" void fn_8022D92C(K3D_UVModifier_Scale* self) {
}

void K3D_UVModifier_Scale::Reset() {
    sx = 1.0f;
    sy = 1.0f;
    f18 = 0.0f;
    f1C = 0.0f;
    ((K3D_UVVObj*)this)->v5();      // Reinit
}
