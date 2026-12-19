// K3D UV modifiers: TileAnimationFixedDT (tile-sheet animation stepped by a frame countdown), and the
// SinusTranslation / SinusRotation constructors, destructors and small virtual bodies (0x8022E190-0x8022EA18, packet D0128).
// UVModifier base (render_8022C5A0.cpp): +0x00 a0, +0x04 mode, +0x08 idx8, +0x0C vptr. Virtual slots as in K3D_UVVObj:
// slot i at vtable 8 + 4*i (Reinit 0x1C, Reset 0x20, po_Duplicate 0x24).
// TileAnimationFixedDT: +0x10 cols (u16), +0x12 rows (u16), +0x14 period (frames), +0x18 countdown,
//   +0x1C..+0x38 2x4 UV matrix (scale u, 0, 0, offset u; 0, scale v, 0, offset v), +0x3C stepU, +0x40 stepV.
// SinusTranslation: +0x10 f10, +0x14 f14, +0x18 f18, +0x1C f1C (sin parameters), +0x20 time, +0x24/+0x28 sin outputs.
#include "LyN/lyn.h"

extern "C" void* fn_80076B78(unsigned long size);              // operator new (size)
extern "C" void fn_800403C4(void* heap, void* p);               // delete helper (heap = lbl_804A807C)
extern "C" unsigned long fn_8002CCDC(char** s, long kind, long a, long b);   // read count from stream
extern "C" float fn_8002CE54(char** s, long kind, long a);                   // read float from stream
extern "C" float fn_80038310(float x);                          // sin (MTH)
extern "C" float fn_800ECD38(float x, float y);                 // fmod-like reduction (x, 2pi)
extern "C" char __vt__31K3D_UVModifier_SinusTranslation[];
extern "C" char __vt__28K3D_UVModifier_SinusRotation[];
void MUL_MTX_42(float* dst, const float* a, const float* b);

struct K3D_UVMtx42 { float m[8]; };   // 2 x 4 UV matrix (row-major, translation in m[3] / m[7])
extern const K3D_UVMtx42 lbl_8042C008;   // identity 2 x 4 template: 1,0,0,0, 0,1,0,0
extern char lbl_8042BFEC[];        // "K3D_UVModifier_Sinus"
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

class K3D_UVModifier_TileAnimationFixedDT : public K3D_UVModifier {
public:
    K3D_UVModifier_TileAnimationFixedDT();
    K3D_UVModifier_TileAnimationFixedDT(const K3D_UVModifier_TileAnimationFixedDT& o);
    void Copy(const K3D_UVModifier_TileAnimationFixedDT* o);
    long Update(float dt, unsigned long ul);
    void Apply(float dt, unsigned long ul, float* out);
    void Tick();
    void Reset();
    void Reinit();
    K3D_UVVObj* po_Duplicate() const;
    unsigned short cols;             // 0x10
    unsigned short rows;             // 0x12
    long period;                     // 0x14
    long countdown;                  // 0x18
    float mtx[8];                    // 0x1C (2 x 4 UV matrix, offsets at mtx[3] / mtx[7])
    float stepU, stepV;              // 0x3C, 0x40
};

class K3D_UVModifier_SinusTranslation : public K3D_UVModifier {
public:
    K3D_UVModifier_SinusTranslation();
    K3D_UVModifier_SinusTranslation(const K3D_UVModifier_SinusTranslation& o);
    void Copy(const K3D_UVModifier_SinusTranslation* o);
    unsigned long u32_Load(char* s);
    long Update(float dt, unsigned long ul);
    void Apply(float dt, unsigned long ul, float* out);
    void Tick();
    void Reset();
    void Reinit();
    K3D_UVVObj* po_Duplicate() const;
    static char* spstr_GetClassName();
    const char* pstr_GetClassName() const;
    float f10, f14, f18, f1C;        // 0x10..0x1C
    float f20;                       // 0x20 time
    float f24, f28;                  // 0x24, 0x28 sin outputs
};

class K3D_UVModifier_SinusRotation : public K3D_UVModifier {
public:
    K3D_UVModifier_SinusRotation();
    K3D_UVModifier_SinusRotation(const K3D_UVModifier_SinusRotation& o);
    void Copy(const K3D_UVModifier_SinusRotation* o);
};

// ---- TileAnimationFixedDT -----------------------------------------------------------------------

void K3D_UVModifier_TileAnimationFixedDT::Reset() {
    cols = 4;
    rows = 4;
    period = 30;
    K3D_UVV(this)->Reinit();
}

long K3D_UVModifier_TileAnimationFixedDT::Update(float dt, unsigned long ul) {
    if (!b_CanUpdate(ul)) return 0;
    long c = countdown - 1;
    if (c <= 0) {
        countdown = period;
        Tick();
        return 1;
    }
    countdown = c;
    return 0;
}

// NONMATCHING: 96.3% FPR allocation: target holds 0.0f in f0, value f1, int-to-float magic in f4 (ours: zero f4, value f0, magic f1); same instructions and store order
void K3D_UVModifier_TileAnimationFixedDT::Reinit() {
    float sv;
    float su;
    float one;
    float zero;
    zero = 0.0f;
    one = 1.0f;
    mtx[3] = zero;
    mtx[7] = one;
    mtx[1] = zero;
    mtx[2] = zero;
    su = one / (float)cols;
    stepU = su;
    mtx[0] = su;
    sv = one / (float)rows;
    mtx[4] = zero;
    mtx[6] = zero;
    countdown = period;
    stepV = sv;
    mtx[5] = sv;
}

void K3D_UVModifier_TileAnimationFixedDT::Tick() {
    mtx[3] = mtx[3] + stepU;
    if (mtx[3] >= 1.0f) {
        mtx[3] = 0.0f;
        mtx[7] = mtx[7] - stepV;
        if (mtx[7] <= 0.0f) mtx[7] = 1.0f;
    }
}

void K3D_UVModifier_TileAnimationFixedDT::Apply(float dt, unsigned long ul, float* out) {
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
    MUL_MTX_42(out, mtx, b);
}

K3D_UVVObj* K3D_UVModifier_TileAnimationFixedDT::po_Duplicate() const {
    void* p = fn_80076B78(0x44);
    p = new (p) K3D_UVModifier_TileAnimationFixedDT(*this);
    return (K3D_UVVObj*)p;
}

void K3D_UVModifier_TileAnimationFixedDT::Copy(const K3D_UVModifier_TileAnimationFixedDT* o) {
    K3D_UVModifier::Copy(o);
    cols = o->cols;
    rows = o->rows;
    period = o->period;
    countdown = o->countdown;
    mtx[0] = o->mtx[0];
    mtx[1] = o->mtx[1];
    mtx[2] = o->mtx[2];
    mtx[3] = o->mtx[3];
    mtx[4] = o->mtx[4];
    mtx[5] = o->mtx[5];
    mtx[6] = o->mtx[6];
    mtx[7] = o->mtx[7];
    stepU = o->stepU;
    stepV = o->stepV;
}

// ---- SinusTranslation ---------------------------------------------------------------------------

K3D_UVModifier_SinusTranslation::K3D_UVModifier_SinusTranslation() : K3D_UVModifier(5) {
    vptr = __vt__31K3D_UVModifier_SinusTranslation;
    K3D_UVV(this)->Reset();
}

extern "C" void* __dt__31K3D_UVModifier_SinusTranslationFv(void* self, short del) {
    if (self && del > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

extern "C" unsigned long fn_8022E538() {
    return 2;
}

unsigned long K3D_UVModifier_SinusTranslation::u32_Load(char* s) {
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

char* K3D_UVModifier_SinusTranslation::spstr_GetClassName() {
    return lbl_8042BFEC;
}

const char* K3D_UVModifier_SinusTranslation::pstr_GetClassName() const {
    return lbl_8042BFEC;
}

void K3D_UVModifier_SinusTranslation::Reset() {
    f10 = 1.0f;
    f14 = 1.0f;
    f18 = 1.0f;
    f1C = 1.0f;
    f20 = 0.0f;
    K3D_UVV(this)->Reinit();
}

long K3D_UVModifier_SinusTranslation::Update(float dt, unsigned long ul) {
    if (!b_CanUpdate(ul)) return 0;
    f20 = f20 + dt;
    Tick();
    return 1;
}

void K3D_UVModifier_SinusTranslation::Reinit() {
    f20 = 0.0f;
    f24 = f10 * fn_80038310(f14 * f20);
    f28 = f18 * fn_80038310(f1C * f20);
}

void K3D_UVModifier_SinusTranslation::Tick() {
    float p1 = fn_800ECD38(f14 * f20, 6.2831855f);
    float p2 = fn_800ECD38(f1C * f20, 6.2831855f);
    f24 = f10 * fn_80038310(p1);
    f28 = f18 * fn_80038310(p2);
}

void K3D_UVModifier_SinusTranslation::Apply(float dt, unsigned long ul, float* out) {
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
    K3D_UVMtx42 a = lbl_8042C008;
    a.m[3] = f24;
    a.m[7] = f28;
    MUL_MTX_42(out, a.m, b);
}

K3D_UVVObj* K3D_UVModifier_SinusTranslation::po_Duplicate() const {
    void* p = fn_80076B78(0x2c);
    p = new (p) K3D_UVModifier_SinusTranslation(*this);
    return (K3D_UVVObj*)p;
}

// Defined after its caller (po_Duplicate) so the call is not inlined, as in the original.
K3D_UVModifier_SinusTranslation::K3D_UVModifier_SinusTranslation(const K3D_UVModifier_SinusTranslation& o) {
    vptr = __vt__31K3D_UVModifier_SinusTranslation;
    Copy(&o);
}

void K3D_UVModifier_SinusTranslation::Copy(const K3D_UVModifier_SinusTranslation* o) {
    K3D_UVModifier::Copy(o);
    f10 = o->f10;
    f14 = o->f14;
    f18 = o->f18;
    f1C = o->f1C;
    f20 = o->f20;
    f24 = o->f24;
    f28 = o->f28;
}

// ---- SinusRotation ------------------------------------------------------------------------------

K3D_UVModifier_SinusRotation::K3D_UVModifier_SinusRotation() : K3D_UVModifier(6) {
    vptr = __vt__28K3D_UVModifier_SinusRotation;
    K3D_UVV(this)->Reset();
}

K3D_UVModifier_SinusRotation::K3D_UVModifier_SinusRotation(const K3D_UVModifier_SinusRotation& o) {
    vptr = __vt__28K3D_UVModifier_SinusRotation;
    Copy(&o);
}

extern "C" void* __dt__28K3D_UVModifier_SinusRotationFv(void* self, short del) {
    if (self && del > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

extern "C" unsigned long fn_8022EA10() {
    return 2;
}
