// K3D UV modifiers: SinusRotation (u32_Load .. Apply) and SinusScale (ctors, dtor, u32_Load .. Apply), then the
// K3D_material_atomic constructor and destroy helpers (0x8022EA18-0x8022F3C8, packet D0129).
// UVModifier base (render_8022C5A0.cpp): +0x00 a0, +0x04 mode, +0x08 idx8, +0x0C vptr. Virtual slots as in K3D_UVVObj.
// SinusRotation: +0x10 f10, +0x14 f14, +0x18 f18, +0x1C f1C (sin parameters), +0x20 time, +0x24 angle amplitude,
//   +0x28 sin, +0x2C cos (OptCosSin output); size 0x30.
// SinusScale: +0x10 f10, +0x14 f14, +0x18 f18, +0x1C f1C, +0x20 f20, +0x24 f24, +0x28 time,
//   +0x2C / +0x30 scale outputs (1 + amplitude * sin); size 0x34.
// K3D_material_atomic (0x28 bytes): +0x00 u16 flags (0x4170 at construction), +0x02 u16 count, +0x0C items (heap block),
//   +0x10 child material, +0x18 -1, +0x1C 2.
#include "LyN/lyn.h"

extern "C" void* fn_80076B78(unsigned long size);              // operator new (size)
extern "C" void fn_800403C4(void* heap, void* p);               // delete helper (heap = lbl_804A807C)
extern "C" long fn_80031E0C(void* p);                           // true when the K3D object is alive / owned
extern "C" unsigned long fn_8002CCDC(char** s, long kind, long a, long b);   // read count from stream
extern "C" float fn_8002CE54(char** s, long kind, long a);                   // read float from stream
extern "C" float fn_80038310(float x);                          // sin (MTH)
extern "C" float fn_800ECD38(float x, float y);                 // fmod-like reduction (x, period y)
extern "C" char __vt__25K3D_UVModifier_SinusScale[];
extern "C" char __vt__28K3D_UVModifier_SinusRotation[];
void MUL_MTX_42(float* dst, const float* a, const float* b);
void OptCosSin_0_2pi(float a, float* c, float* s);

extern float lbl_8054F060;         // 0.0f
extern char lbl_8042C028[];        // "K3D_UVModifier_SinusRotation"
extern char lbl_8042C048[];        // "K3D_UVModifier_SinusScale"
extern char lbl_804A807C[0x480];   // K3D heap manager

inline void* operator new(unsigned long, void* p) { return p; }   // placement new (no <new> in lyn.h)

// Virtual view of a modifier (see render_8022C5A0.cpp): slot i at 8 + 4*i.
struct K3D_UVVObj {
    char hdr[0xC];
    virtual void Delete(long del);                                  // 0x08
    virtual unsigned long u32_GetUVParamsFlags() const;             // 0x0C
    virtual unsigned long u32_Load(char* s);                        // 0x10
    virtual void Apply(float dt, unsigned long ul, float* out);     // 0x14
    virtual const char* pstr_GetClassName() const;                  // 0x18
    virtual void Reinit();                                          // 0x1C
    virtual void Reset();                                           // 0x20
    virtual K3D_UVVObj* po_Duplicate() const;                       // 0x24
};
inline K3D_UVVObj* K3D_UVV(const void* p) { return (K3D_UVVObj*)p; }

class K3D_UVModifier {
public:
    K3D_UVModifier() {}              // copy path: the original sets only the vptr and copies fields
    K3D_UVModifier(unsigned long mode);
    unsigned long u32_Load(char* s);
    long b_CanUpdate(unsigned long ul);
    void Copy(const K3D_UVModifier* o);
    unsigned long a0;                // 0x00
    unsigned long mode;              // 0x04
    unsigned long idx8;              // 0x08
    char* vptr;                      // 0x0C
};

class K3D_UVModifier_SinusRotation : public K3D_UVModifier {
public:
    K3D_UVModifier_SinusRotation();
    K3D_UVModifier_SinusRotation(const K3D_UVModifier_SinusRotation& o);
    void Copy(const K3D_UVModifier_SinusRotation* o);
    unsigned long u32_Load(char* s);
    long Update(float dt, unsigned long ul);
    void Apply(float dt, unsigned long ul, float* out);
    void Reinit();
    void Reset();
    K3D_UVVObj* po_Duplicate() const;
    static char* spstr_GetClassName();
    const char* pstr_GetClassName() const;
    float f10, f14, f18, f1C;        // 0x10..0x1C
    float f20;                       // 0x20 time
    float f24;                       // 0x24 angle amplitude
    float f28, f2C;                  // 0x28 sin, 0x2C cos
};

class K3D_UVModifier_SinusScale : public K3D_UVModifier {
public:
    K3D_UVModifier_SinusScale();
    K3D_UVModifier_SinusScale(const K3D_UVModifier_SinusScale& o);
    void Copy(const K3D_UVModifier_SinusScale* o);
    unsigned long u32_Load(char* s);
    long Update(float dt, unsigned long ul);
    void Apply(float dt, unsigned long ul, float* out);
    void Reinit();
    void Reset();
    K3D_UVVObj* po_Duplicate() const;
    static char* spstr_GetClassName();
    const char* pstr_GetClassName() const;
    float f10, f14, f18, f1C, f20, f24;   // 0x10..0x24
    float f28;                       // 0x28 time
    float f2C, f30;                  // 0x2C, 0x30 scale outputs
};

// Sub-template (element of K3D_material_atomic::items): only the vtable slot used here is named (offset 0x10 = v04).
struct K3D_tmpl_base {
    virtual void v02();
    virtual void v03();
    virtual void v04(long del);      // 0x10 delete (arg 1)
};

struct K3D_material_atomic {
    unsigned short h0;               // 0x00 flags
    unsigned short count;            // 0x02
    unsigned long w04;               // 0x04
    float f08;                       // 0x08
    void** items;                    // 0x0C
    K3D_material_atomic* sub;        // 0x10 child material
    void* w14;                       // 0x14
    long w18;                        // 0x18
    unsigned long w1C;               // 0x1C
    unsigned long w20;               // 0x20
    unsigned long w24;               // 0x24
    void DestroyContent();
};

// ---- SinusRotation ------------------------------------------------------------------------------

unsigned long K3D_UVModifier_SinusRotation::u32_Load(char* s) {
    char* p = s;
    p += K3D_UVModifier::u32_Load(s);
    fn_8002CCDC(&p, 2, 0, 0);
    f10 = fn_8002CE54(&p, 2, 0);
    f14 = fn_8002CE54(&p, 2, 0);
    f18 = fn_8002CE54(&p, 2, 0);
    f1C = fn_8002CE54(&p, 2, 0);
    K3D_UVV(this)->Reinit();
    return (unsigned long)(p - s);
}

char* K3D_UVModifier_SinusRotation::spstr_GetClassName() {
    return lbl_8042C028;
}

const char* K3D_UVModifier_SinusRotation::pstr_GetClassName() const {
    return lbl_8042C028;
}

void K3D_UVModifier_SinusRotation::Reset() {
    f10 = 1.0f;
    f14 = 1.0f;
    f18 = 0.5f;
    f1C = 0.5f;
    f20 = 0.0f;
    K3D_UVV(this)->Reinit();
}

K3D_UVVObj* K3D_UVModifier_SinusRotation::po_Duplicate() const {
    void* p = fn_80076B78(0x30);
    p = new (p) K3D_UVModifier_SinusRotation(*this);
    return (K3D_UVVObj*)p;
}

void K3D_UVModifier_SinusRotation::Copy(const K3D_UVModifier_SinusRotation* o) {
    K3D_UVModifier::Copy(o);
    f10 = o->f10;
    f14 = o->f14;
    f18 = o->f18;
    f1C = o->f1C;
}

long K3D_UVModifier_SinusRotation::Update(float dt, unsigned long ul) {
    if (!b_CanUpdate(ul)) return 0;
    f20 = f20 + dt;
    float s = fn_80038310(fn_800ECD38(f14 * f20, 6.2831855f));
    f24 = f10 * s;
    OptCosSin_0_2pi(fn_800ECD38(0.017453292f * f24, 6.2831855f), &f2C, &f28);
    return 1;
}

void K3D_UVModifier_SinusRotation::Reinit() {
    f20 = 0.0f;
    f24 = f10 * fn_80038310(f14 * f20);
    OptCosSin_0_2pi(fn_800ECD38(0.017453292f * f24, 6.2831855f), &f2C, &f28);
}

// NONMATCHING: 99.6% the target loads f1C before f18 for the matrix terms (same arithmetic, register order only)
void K3D_UVModifier_SinusRotation::Apply(float dt, unsigned long ul, float* out) {
    Update(dt, ul);
    float b[8];
    b[0] = out[0];
    b[1] = out[1];
    b[2] = out[2];
    b[3] = out[3];
    b[4] = out[4];
    b[5] = out[5];
    b[6] = out[6];
    b[7] = out[7];
    float m[8] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
    m[0] = f2C;
    m[1] = -f28;
    m[3] = (-f28) * (-f1C) + f2C * (-f18);
    m[4] = f28;
    m[5] = f2C;
    m[7] = f2C * (-f1C) + f28 * (-f18);
    MUL_MTX_42(out, m, b);
}

// ---- SinusScale ---------------------------------------------------------------------------------

K3D_UVModifier_SinusScale::K3D_UVModifier_SinusScale() : K3D_UVModifier(7) {
    vptr = __vt__25K3D_UVModifier_SinusScale;
    K3D_UVV(this)->Reset();
}

extern "C" void* __dt__25K3D_UVModifier_SinusScaleFv(void* self, short del) {
    if (self && del > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

extern "C" unsigned long fn_8022EE84() {
    return 2;
}

unsigned long K3D_UVModifier_SinusScale::u32_Load(char* s) {
    char* p = s;
    p += K3D_UVModifier::u32_Load(s);
    fn_8002CCDC(&p, 2, 0, 0);
    f10 = fn_8002CE54(&p, 2, 0);
    f14 = fn_8002CE54(&p, 2, 0);
    f18 = fn_8002CE54(&p, 2, 0);
    f1C = fn_8002CE54(&p, 2, 0);
    f20 = fn_8002CE54(&p, 2, 0);
    f24 = fn_8002CE54(&p, 2, 0);
    K3D_UVV(this)->Reinit();
    return (unsigned long)(p - s);
}

char* K3D_UVModifier_SinusScale::spstr_GetClassName() {
    return lbl_8042C048;
}

const char* K3D_UVModifier_SinusScale::pstr_GetClassName() const {
    return lbl_8042C048;
}

void K3D_UVModifier_SinusScale::Reset() {
    f10 = 1.0f;
    f14 = 1.0f;
    f18 = 1.0f;
    f1C = 1.0f;
    f20 = 0.0f;
    f24 = 0.0f;
    f28 = 0.0f;
    K3D_UVV(this)->Reinit();
}

K3D_UVVObj* K3D_UVModifier_SinusScale::po_Duplicate() const {
    void* p = fn_80076B78(0x34);
    p = new (p) K3D_UVModifier_SinusScale(*this);
    return (K3D_UVVObj*)p;
}

// Copy constructor defined after its caller po_Duplicate: as a small function defined earlier it would be inlined there.
K3D_UVModifier_SinusScale::K3D_UVModifier_SinusScale(const K3D_UVModifier_SinusScale& o) {
    vptr = __vt__25K3D_UVModifier_SinusScale;
    Copy(&o);
}

void K3D_UVModifier_SinusScale::Copy(const K3D_UVModifier_SinusScale* o) {
    K3D_UVModifier::Copy(o);
    f10 = o->f10;
    f14 = o->f14;
    f18 = o->f18;
    f1C = o->f1C;
    f20 = o->f20;
    f24 = o->f24;
}

long K3D_UVModifier_SinusScale::Update(float dt, unsigned long ul) {
    if (!b_CanUpdate(ul)) return 0;
    f28 = f28 + dt;
    float a1 = fn_800ECD38(f18 * f28, 6.2831855f);
    float a2 = fn_800ECD38(f1C * f28, 6.2831855f);
    f2C = f10 * fn_80038310(a1) + 1.0f;
    f30 = f14 * fn_80038310(a2) + 1.0f;
    return 1;
}

void K3D_UVModifier_SinusScale::Reinit() {
    f28 = 0.0f;
    f2C = f10 * fn_80038310(f18 * f28) + 1.0f;
    f30 = f14 * fn_80038310(f1C * f28) + 1.0f;
}

void K3D_UVModifier_SinusScale::Apply(float dt, unsigned long ul, float* out) {
    Update(dt, ul);
    float b[8];
    b[0] = out[0];
    b[1] = out[1];
    b[2] = out[2];
    b[3] = out[3];
    b[4] = out[4];
    b[5] = out[5];
    b[6] = out[6];
    b[7] = out[7];
    float m[8] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
    m[0] = f2C;
    m[3] = f2C * (-f20);
    m[5] = f30;
    m[7] = f30 * (-f24);
    MUL_MTX_42(out, m, b);
}

// ---- K3D_material_atomic ------------------------------------------------------------------------

extern "C" void* fn_8022F27C(void* self) {
    K3D_material_atomic* m = (K3D_material_atomic*)self;
    m->h0 = 0x4170;
    m->count = 0;
    m->w04 = 0;
    m->items = 0;
    m->sub = 0;
    m->f08 = 1.0f;
    m->w1C = 2;
    m->w18 = -1;
    m->w20 = 0;
    m->w24 = 0;
    m->w14 = 0;
    return self;
}

void K3D_material_atomic::DestroyContent() {
    K3D_material_atomic* child;
    for (unsigned short i = 0; i < count; i++) {
        ((K3D_tmpl_base*)items[i])->v04(1);
    }
    fn_800403C4(lbl_804A807C, items);
    child = sub;
    items = 0;
    count = 0;
    if (child) {
        if (fn_80031E0C(child)) {
            child->DestroyContent();
            fn_800403C4(lbl_804A807C, child);
        }
        sub = 0;
    }
}

extern "C" void fn_8022F37C(void* p) {
    if (fn_80031E0C(p)) {
        ((K3D_material_atomic*)p)->DestroyContent();
        fn_800403C4(lbl_804A807C, p);
    }
}
