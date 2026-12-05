// K3D UV modifiers, second half: Scale copy, TileAnimation (tile-sheet UV animation) and
// TileAnimationFixedDT (0x8022D958-0x8022E184, packet D0055).
// Layout (base K3D_UVModifier 0x10 bytes, vptr at +0xC):
//   Scale:  +0x10 sx, +0x14 sy, +0x18 f18, +0x1C f1C (size 0x20).
//   TileAnimation (size 0x44): +0x10/+0x12 u16 counts A/B, +0x14 period (sign = direction),
//     +0x18 timer, +0x1C..+0x38 2x4 UV matrix [sx 0 0 u; 0 sy 0 v] (sx = 1/A, sy = 1/B, u/v = tile offset),
//     +0x3C/+0x40 step u / step v (1/A, 1/B).
//   TileAnimationFixedDT (size 0x44 alloc): +0x10/+0x12 u16 counts, +0x14 unsigned long step.
#include "LyN/lyn.h"

extern "C" void* fn_80076B78(unsigned long size);                       // operator new (size)
extern "C" void fn_800403C4(void* heap, void* p);                        // delete helper (heap = lbl_804A807C)
extern "C" unsigned long fn_8002CCDC(char** s, long kind, long a, long b);   // read count from stream
extern "C" unsigned short fn_8002CC1C(char** s, long kind, long a);         // read u16 from stream
extern "C" float fn_8002CE54(char** s, long kind, long a);                   // read float from stream
extern "C" float fn_80016250(float x);                                       // fabs
extern "C" char __vt__14K3D_UVModifier[];
extern "C" char __vt__35K3D_UVModifier_TileAnimationFixedDT[];
void MUL_MTX_42(float* dst, const float* a, const float* b);

extern float lbl_8054F060;         // 0.0f
extern float lbl_8054F078;         // 1.0f
extern float lbl_8054F0DC;         // 0.5f (TileAnimation default period)
extern double lbl_8054F058;        // 2^52 (unsigned int -> float conversion magic)
extern char lbl_804A807C[];        // K3D heap manager
extern char lbl_8045F9F0[];        // TileAnimation vtable
extern char lbl_8042BFA8[];        // "K3D_UVModifier_TileAnimation"
extern char lbl_8042BFC8[];        // "K3D_UVModifier_TileAnimationFixedDT"

inline void* operator new(unsigned long, void* p) { return p; }   // placement new (no <new> in lyn.h)

// Virtual dispatch through the object's vptr: the slot at vtable + off (slot i = 8 + 4*i).
inline void K3D_VCall(void* self, unsigned long off) {
    (*(void (**)(void*))(*(char* volatile*)((char*)self + 0xC) + off))(self);
}
inline void K3D_VCallPlain(void* self, unsigned long off) {
    (*(void (**)(void*))(*(char**)((char*)self + 0xC) + off))(self);
}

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

class K3D_UVModifier_Scale : public K3D_UVModifier {
public:
    K3D_UVModifier_Scale();
    K3D_UVModifier_Scale(const K3D_UVModifier_Scale& o);
    static char* spstr_GetClassName();
    const char* pstr_GetClassName() const;
    K3D_UVModifier_Scale* po_Duplicate() const;
    void Copy(const K3D_UVModifier_Scale* o);
    float sx, sy, f18, f1C;          // 0x10..0x1C
};

class K3D_UVModifier_TileAnimation : public K3D_UVModifier {
public:
    K3D_UVModifier_TileAnimation();
    K3D_UVModifier_TileAnimation(const K3D_UVModifier_TileAnimation& o);
    unsigned long u32_Load(char* s);
    void Reset();
    long Update(float dt, unsigned long ul);
    void Tick();
    void Apply(float dt, unsigned long ul, float* out);
    void SetSpeed(float s);
    void SetCurrent(unsigned long idx);
    static char* spstr_GetClassName();
    const char* pstr_GetClassName() const;
    K3D_UVModifier_TileAnimation* po_Duplicate() const;
    void Copy(const K3D_UVModifier_TileAnimation* o);
    unsigned short cntA, cntB;       // 0x10, 0x12
    float period;                    // 0x14
    float timer;                     // 0x18
    float sx, f20, f24, u;           // 0x1C..0x28 (matrix row 0: sx 0 0 u)
    float f2C, sy, f34, v;           // 0x2C..0x38 (matrix row 1: 0 sy 0 v)
    float stepU, stepV;              // 0x3C, 0x40
};

class K3D_UVModifier_TileAnimationFixedDT : public K3D_UVModifier {
public:
    K3D_UVModifier_TileAnimationFixedDT();
    K3D_UVModifier_TileAnimationFixedDT(const K3D_UVModifier_TileAnimationFixedDT& o);
    unsigned long u32_Load(char* s);
    static char* spstr_GetClassName();
    const char* pstr_GetClassName() const;
    void Copy(const K3D_UVModifier_TileAnimationFixedDT* o);
    unsigned short cntA, cntB;       // 0x10, 0x12
    unsigned long step;              // 0x14
};

// ---- Scale (copy path) --------------------------------------------------------------------------

K3D_UVModifier_Scale* K3D_UVModifier_Scale::po_Duplicate() const {
    K3D_UVModifier_Scale* p = (K3D_UVModifier_Scale*)fn_80076B78(0x20);
    p = new (p) K3D_UVModifier_Scale(*this);
    return p;
}

void K3D_UVModifier_Scale::Copy(const K3D_UVModifier_Scale* o) {
    K3D_UVModifier::Copy(o);
    sx = o->sx;
    sy = o->sy;
    f18 = o->f18;
    f1C = o->f1C;
}

// ---- TileAnimation -----------------------------------------------------------------------------

// NONMATCHING: 99% vptr loaded into r4 instead of r12 before the virtual call
K3D_UVModifier_TileAnimation::K3D_UVModifier_TileAnimation() : K3D_UVModifier(4) {
    vptr = lbl_8045F9F0;
    K3D_VCall(this, 0x20);
}

extern "C" void* __dt__28K3D_UVModifier_TileAnimationFv(void* self, short del) {
    if (self && del > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

extern "C" unsigned long fn_8022DAD0(const K3D_UVModifier_TileAnimation* self) {
    return 2;
}

// NONMATCHING: 99% vptr loaded into r4 instead of r12 before the virtual call
unsigned long K3D_UVModifier_TileAnimation::u32_Load(char* s) {
    char* p = s;
    p += K3D_UVModifier::u32_Load(s);
    fn_8002CCDC(&p, 2, 0, 0);
    cntA = fn_8002CC1C(&p, 2, 0);
    cntB = fn_8002CC1C(&p, 2, 0);
    period = fn_8002CE54(&p, 2, 0);
    K3D_VCall(this, 0x1C);
    return (unsigned long)(p - s);
}

char* K3D_UVModifier_TileAnimation::spstr_GetClassName() {
    return lbl_8042BFA8;
}

const char* K3D_UVModifier_TileAnimation::pstr_GetClassName() const {
    return lbl_8042BFA8;
}

// NONMATCHING: 54% store order (the two u16 stores come after the float) and vptr register
void K3D_UVModifier_TileAnimation::Reset() {
    float half = lbl_8054F0DC;
    cntA = 4;
    cntB = 4;
    period = half;
    K3D_VCallPlain(this, 0x1C);
}

long K3D_UVModifier_TileAnimation::Update(float dt, unsigned long ul) {
    if (!b_CanUpdate(ul)) return 0;
    float t = timer - dt;
    if (t <= lbl_8054F060) {
        timer = fn_80016250(period) - t;
        Tick();
        return 1;
    }
    timer = t;
    return 0;
}

// NONMATCHING: 76% return-branch layout and float scheduling (+24 bytes: wrap blocks duplicated)
void K3D_UVModifier_TileAnimation::Tick() {
    if (period < lbl_8054F060) {
        u = u - stepU;
        if (!(u <= lbl_8054F060)) return;
        u = lbl_8054F078;
        v = v + stepV;
        if (!(v >= lbl_8054F078)) return;
        v = lbl_8054F060;
    } else {
        u = u + stepU;
        if (!(u >= lbl_8054F078)) return;
        u = lbl_8054F060;
        v = v - stepV;
        if (!(v <= lbl_8054F060)) return;
        v = lbl_8054F078;
    }
}

void K3D_UVModifier_TileAnimation::Apply(float dt, unsigned long ul, float* out) {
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
    MUL_MTX_42(out, &sx, b);
}

// NONMATCHING: 93% original has a redundant frsp after the period store
void K3D_UVModifier_TileAnimation::SetSpeed(float s) {
    period = s;
    timer = fn_80016250(s);
}

// NONMATCHING: 86% store order of u around the unsigned-to-float conversion
void K3D_UVModifier_TileAnimation::SetCurrent(unsigned long idx) {
    unsigned long total = (unsigned long)cntA * (unsigned long)cntB;
    unsigned long x, y;
    if (idx > total - 1) {
        x = cntA - 1;
        y = cntB - 1;
    } else {
        y = idx / cntA;
        x = idx - y * cntA;
    }
    float fx = x;
    float fy = y;
    u = fx * stepU;
    v = lbl_8054F078 - fy * stepV;
    timer = fn_80016250(period);
}

K3D_UVModifier_TileAnimation* K3D_UVModifier_TileAnimation::po_Duplicate() const {
    K3D_UVModifier_TileAnimation* p = (K3D_UVModifier_TileAnimation*)fn_80076B78(0x44);
    p = new (p) K3D_UVModifier_TileAnimation(*this);
    return p;
}

// Defined after po_Duplicate (the original calls it out of line; here it would be inlined into the caller).
K3D_UVModifier_TileAnimation::K3D_UVModifier_TileAnimation(const K3D_UVModifier_TileAnimation& o) {
    vptr = lbl_8045F9F0;
    Copy(&o);
}

void K3D_UVModifier_TileAnimation::Copy(const K3D_UVModifier_TileAnimation* o) {
    K3D_UVModifier::Copy(o);
    cntA = o->cntA;
    cntB = o->cntB;
    period = o->period;
    timer = o->timer;
    sx = o->sx;
    f20 = o->f20;
    f24 = o->f24;
    u = o->u;
    f2C = o->f2C;
    sy = o->sy;
    f34 = o->f34;
    v = o->v;
    stepU = o->stepU;
    stepV = o->stepV;
}

// Reinit: rebuild the matrix steps from the counts, restart the timer from |period|.
// NONMATCHING: 42% unsigned-to-float uses the compiler's own 2^52 constant instead of lbl_8054F058, store order differs
extern "C" void fn_8022DC54(K3D_UVModifier_TileAnimation* self) {
    unsigned long a = self->cntA;
    unsigned long b = self->cntB;
    float fa = a;
    float fb = b;
    float inv;
    self->u = lbl_8054F060;
    self->v = lbl_8054F078;
    self->f20 = lbl_8054F060;
    self->f24 = lbl_8054F060;
    inv = lbl_8054F078 / fa;
    self->stepU = inv;
    self->sx = inv;
    self->f2C = lbl_8054F060;
    self->f34 = lbl_8054F060;
    inv = lbl_8054F078 / fb;
    self->stepV = inv;
    self->sy = inv;
    self->timer = fn_80016250(self->period);
}

// ---- TileAnimationFixedDT ----------------------------------------------------------------------

// NONMATCHING: 99% vptr loaded into r4 instead of r12 before the virtual call
K3D_UVModifier_TileAnimationFixedDT::K3D_UVModifier_TileAnimationFixedDT() : K3D_UVModifier(8) {
    vptr = __vt__35K3D_UVModifier_TileAnimationFixedDT;
    K3D_VCall(this, 0x20);
}

K3D_UVModifier_TileAnimationFixedDT::K3D_UVModifier_TileAnimationFixedDT(const K3D_UVModifier_TileAnimationFixedDT& o) {
    vptr = __vt__35K3D_UVModifier_TileAnimationFixedDT;
    Copy(&o);
}

extern "C" void* __dt__35K3D_UVModifier_TileAnimationFixedDTFv(void* self, short del) {
    if (self && del > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

extern "C" unsigned long fn_8022E0C0(const K3D_UVModifier_TileAnimationFixedDT* self) {
    return 2;
}

// NONMATCHING: 99% vptr loaded into r4 instead of r12 before the virtual call
unsigned long K3D_UVModifier_TileAnimationFixedDT::u32_Load(char* s) {
    char* p = s;
    p += K3D_UVModifier::u32_Load(s);
    fn_8002CCDC(&p, 2, 0, 0);
    cntA = fn_8002CC1C(&p, 2, 0);
    cntB = fn_8002CC1C(&p, 2, 0);
    step = fn_8002CCDC(&p, 2, 0, 0);
    K3D_VCall(this, 0x1C);
    return (unsigned long)(p - s);
}

char* K3D_UVModifier_TileAnimationFixedDT::spstr_GetClassName() {
    return lbl_8042BFC8;
}

const char* K3D_UVModifier_TileAnimationFixedDT::pstr_GetClassName() const {
    return lbl_8042BFC8;
}
