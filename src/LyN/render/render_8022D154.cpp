// K3D UV modifiers (texture-coordinate animation): Translation, Rotation, Scale.
// Object layout: base header of 0xC bytes, vptr at +0xC. The engine's vptr is not at +0, so these classes are
// written without C++ virtuals: the vptr is stored by hand and virtual calls go through the vtable slot offset.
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

// Vptr at +0xC of the object. A virtual call loads the vptr, then the slot at the given byte offset.
inline void K3D_SetVptr(void* self, char* vt) { *(char**)((char*)self + 0xC) = vt; }
inline void K3D_VCall(void* self, unsigned long off) {
    (*(void (**)(void*))(*(char* volatile*)((char*)self + 0xC) + off))(self);
}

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

// NONMATCHING: 99% vptr loaded into r4 instead of r12 before the virtual call
K3D_UVModifier_Rotation::K3D_UVModifier_Rotation() : K3D_UVModifier(3) {
    K3D_SetVptr(this, (char*)__vt__23K3D_UVModifier_Rotation);
    K3D_VCall(this, 0x20);
}

// Deleting destructor (the engine's vtable entry): delete with the heap helper when the flag is set.
extern "C" void* __dt__23K3D_UVModifier_RotationFv(void* self, short del) {
    if (self && del > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

unsigned long K3D_UVModifier_Rotation::u32_GetUVParamsFlags() const {
    return (flags & 1) ? 2 : 0;
}

// NONMATCHING: 99% vptr loaded into r4 instead of r12 before the virtual call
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
    K3D_VCall(this, 0x1C);
    return p - s;
}

// Update: advance the angle by speed*dt (degrees, wrapped), recompute sin/cos. Returns 1 when it updated.
// NONMATCHING: 86% register allocation of the angle wrap (floor result, constant loads order)
extern "C" unsigned long fn_8022D3BC(K3D_UVModifier_Rotation* self, float dt, unsigned long ul) {
    if (!self->b_CanUpdate(ul)) return 0;
    if (!(self->flags & 1)) return 0;
    float ang = self->f20 + self->f10 * dt;
    self->f20 = ang;
    float fl = (float)floor(lbl_8054FE38 * ang);
    ang = self->f20 - lbl_8054F230 * fl;
    self->f20 = ang;
    float x = fn_800ECD38(lbl_8054FBB8 * ang, lbl_8054F350);
    OptCosSin_0_2pi(x, &self->f28, &self->f24);
    return 1;
}

// NONMATCHING: 77% matrix buffer sits 4 bytes higher in the frame (0x60 vs 0x50) and copy scheduling differs
void K3D_UVModifier_Rotation::Apply(float dt, unsigned long ul, float* out) {
    float w[17];
    fn_8022D3BC(this, dt, ul);
    w[9] = out[0]; w[10] = out[1]; w[11] = out[2]; w[12] = out[3];
    w[13] = out[4]; w[14] = out[5]; w[15] = out[6]; w[16] = out[7];
    unsigned long* z = (unsigned long*)&w[0];
    for (int i = 0; i < 4; i++) {
        z[1] = 0;
        z[2] = 0;
        z += 2;
    }
    float c = f28;
    float s = f24;
    float ns = -s;
    float nf14 = -f14;
    float nf18 = -f18;
    w[1] = c;
    w[2] = ns;
    w[5] = s;
    w[6] = c;
    float p1 = ns * nf18;
    w[4] = f14 + (c * nf14 + p1);
    float p2 = c * nf18;
    w[8] = f18 + (s * nf14 + p2);
    MUL_MTX_42(out, &w[1], &w[9]);
}

char* K3D_UVModifier_Rotation::spstr_GetClassName() {
    return lbl_8042BF78;
}

const char* K3D_UVModifier_Rotation::pstr_GetClassName() const {
    return lbl_8042BF78;
}

// Reinit (vtable slot +0x1C, fn_8022D580): angle = speed, sin/cos from the un-wrapped angle.
// NONMATCHING: 93% constant load scheduled before the store of the angle
extern "C" void fn_8022D580(K3D_UVModifier_Rotation* self) {
    float a = self->f10;
    float k = lbl_8054FBB8;
    self->f20 = a;
    float x = fn_800ECD38(k * a, lbl_8054F350);
    OptCosSin_0_2pi(x, &self->f28, &self->f24);
}

// NONMATCHING: 79% vptr load hoisted above the field stores (target loads it after them)
void K3D_UVModifier_Rotation::Reset() {
    float z = lbl_8054F060;
    f10 = z;
    f14 = z;
    f18 = z;
    flags = 0;
    K3D_VCall(this, 0x1C);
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

// NONMATCHING: 99% vptr loaded into r4 instead of r12 before the virtual call
K3D_UVModifier_Scale::K3D_UVModifier_Scale() : K3D_UVModifier(2) {
    K3D_SetVptr(this, (char*)__vt__20K3D_UVModifier_Scale);
    K3D_VCall(this, 0x20);
}

K3D_UVModifier_Scale::K3D_UVModifier_Scale(const K3D_UVModifier_Scale& o) : K3D_UVModifier(o) {
    K3D_SetVptr(this, (char*)__vt__20K3D_UVModifier_Scale);
    Copy(&o);
}

extern "C" void* __dt__20K3D_UVModifier_ScaleFv(void* self, short del) {
    if (self && del > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

// NONMATCHING: 96% vptr loaded into r4 instead of r12 before the virtual call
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
    K3D_VCall(this, 0x1C);
    return p - s;
}

// NONMATCHING: 85% matrix buffer sits 4 bytes higher in the frame and copy scheduling differs
void K3D_UVModifier_Scale::Apply(float dt, unsigned long ul, float* out) {
    float w[17];
    w[9] = out[0]; w[10] = out[1]; w[11] = out[2]; w[12] = out[3];
    w[13] = out[4]; w[14] = out[5]; w[15] = out[6]; w[16] = out[7];
    unsigned long* z = (unsigned long*)&w[0];
    for (int i = 0; i < 4; i++) {
        z[1] = 0;
        z[2] = 0;
        z += 2;
    }
    w[1] = sx;
    w[4] = sx * -f18;
    w[6] = sy;
    w[8] = sy * -f1C;
    MUL_MTX_42(out, &w[1], &w[9]);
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

// NONMATCHING: 78% vptr load hoisted above the field stores and constant register order
void K3D_UVModifier_Scale::Reset() {
    float zero = lbl_8054F060;
    float one = lbl_8054F078;
    sx = one;
    sy = one;
    f18 = zero;
    f1C = zero;
    K3D_VCall(this, 0x1C);
}
