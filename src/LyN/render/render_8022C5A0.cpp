// K3D UV parameter sets (K3D_material_tt_UVParams: init, destroy, load, duplicate, find, flags) and the
// K3D_UVModifier base class with its Translation subclass (0x8022C5A0-0x8022D154, packet D0054).
// UVParams layout: +0x00 flags, +0x04 type, +0x05/+0x06 bytes, +0x07 count, +0x08 items[count] (modifiers),
// +0x28 pool array, +0x2C/+0x30 counts, +0x34/+0x38 floats (defaults -0.02 / 0.02).
// UVModifier base: +0x00 word (1 at construction), +0x04 mode (key for Find), +0x08 last update id (-1),
// +0x0C vptr. Translation: +0x10/+0x14 velocity, +0x18 flags (bit 0 = x, bit 1 = y), +0x1C/+0x20 offset.
// Virtual calls go through K3D_UVVObj, a dummy virtual class whose vptr CodeWarrior also places at +0xC.
#include "LyN/lyn.h"

extern "C" void* fn_80076B78(unsigned long size);              // operator new (size)
extern "C" void fn_800403C4(void* heap, void* p);               // delete helper (heap = lbl_804A807C)
extern "C" unsigned long fn_8002CCDC(char** s, long kind, long a, long b);   // read count from stream
extern "C" unsigned char fn_8002C964(char** s, long kind, long a);           // read byte from stream
extern "C" float fn_8002CE54(char** s, long kind, long a);                   // read float from stream
extern "C" void fn_8002D720(char* buf, char** s, long size, long kind, long a);   // read name string
extern "C" void fn_800312A4(unsigned long n, void* out, void* ctor, long a, long b);   // pool array init
extern "C" void fn_8027DA78(void* pool, void* p);                            // pool free
extern "C" void fn_8026EA58();                                               // element constructor
extern "C" char __vt__14K3D_UVModifier[];
extern "C" char __vt__26K3D_UVModifier_Translation[];
int STD_strcmp(const char* a, const char* b);
long BIG_b_IsBinaryData();
void MUL_MTX_42(float* dst, const float* a, const float* b);

extern float lbl_8054F060;         // 0.0f
struct K3D_UVMtx42 { float m[8]; };   // 2 x 4 UV matrix (row-major, translation in m[3] / m[7])
extern const K3D_UVMtx42 lbl_8042BF38;  // identity-translation template (2 x 4)
extern char lbl_804A807C[0x480];   // K3D heap manager
extern char lbl_8042BF58[];        // "K3D_UVModifier_Translation"
extern unsigned long lbl_8054E0B8; // UVParams find cursor
extern void* lbl_8054E178;         // K3D video/render root

inline void* operator new(unsigned long, void* p) { return p; }   // placement new (no <new> in lyn.h)

// Real virtual view of a modifier: CodeWarrior places the vptr after the 0xC bytes of data that precede the
// first virtual, so it sits at +0xC as in the objects (slot i at 8 + 4*i). Slots follow
// __vt__26K3D_UVModifier_Translation: deleting dtor, u32_GetUVParamsFlags, u32_Load, Apply, pstr_GetClassName,
// Reinit, Reset, po_Duplicate.
struct K3D_UVVObj {
    char hdr[0xC];
    virtual void Delete(long del);                                  // 0x08 (deleting destructor)
    virtual unsigned long u32_GetUVParamsFlags() const;             // 0x0C
    virtual unsigned long u32_Load(char* s);                        // 0x10
    virtual void Apply(float dt, unsigned long ul, float* out);     // 0x14
    virtual const char* pstr_GetClassName() const;                  // 0x18
    virtual void Reinit();                                          // 0x1C
    virtual void Reset();                                           // 0x20
    virtual K3D_UVVObj* po_Duplicate() const;                       // 0x24
};
inline K3D_UVVObj* K3D_UVV(const void* p) { return (K3D_UVVObj*)p; }

struct K3D_material_tt_UVParams {
    unsigned long flags;             // 0x00
    unsigned char type;              // 0x04 (1 = special: flags bit 1 set, no item scan)
    unsigned char b5;                // 0x05 (low nibble 1 with 0x31 = special render mask)
    unsigned char b6;                // 0x06
    unsigned char count;             // 0x07
    struct K3D_UVModifier* items[8]; // 0x08
    void* arr28;                     // 0x28 pool array
    unsigned long n2c;               // 0x2C
    unsigned long n30;               // 0x30
    float f34;                       // 0x34
    float f38;                       // 0x38
    void ComputeFlags();
};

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

class K3D_UVModifier_Translation : public K3D_UVModifier {
public:
    K3D_UVModifier_Translation();
    K3D_UVModifier_Translation(const K3D_UVModifier_Translation& o);
    void Copy(const K3D_UVModifier_Translation* o);
    unsigned long u32_GetUVParamsFlags() const;
    unsigned long u32_Load(char* s);
    long Update(float dt, unsigned long ul);
    void Apply(float dt, unsigned long ul, float* out);
    static char* spstr_GetClassName();
    const char* pstr_GetClassName() const;
    void Reinit();
    void Reset();
    float f10, f14;                  // 0x10, 0x14
    unsigned long flags;             // 0x18
    float f1C, f20;                  // 0x1C, 0x20
};

// Classes known only by their constructors and class-name strings (defined in other TUs or never here).
class K3D_UVModifier_Rotation {
public:
    K3D_UVModifier_Rotation();
    static char* spstr_GetClassName();
};
class K3D_UVModifier_Scale {
public:
    K3D_UVModifier_Scale();
    static char* spstr_GetClassName();
};
class K3D_UVModifier_SinusTranslation {
public:
    K3D_UVModifier_SinusTranslation();
    static char* spstr_GetClassName();
};
class K3D_UVModifier_SinusRotation {
public:
    K3D_UVModifier_SinusRotation();
    static char* spstr_GetClassName();
};
class K3D_UVModifier_SinusScale {
public:
    K3D_UVModifier_SinusScale();
    static char* spstr_GetClassName();
};
class K3D_UVModifier_TileAnimation {
public:
    K3D_UVModifier_TileAnimation();
    static char* spstr_GetClassName();
};
class K3D_UVModifier_TileAnimationFixedDT {
public:
    K3D_UVModifier_TileAnimationFixedDT();
    static char* spstr_GetClassName();
};

// ---- UVParams -----------------------------------------------------------------------------------

extern "C" void fn_8022C5A0(K3D_material_tt_UVParams* self) {
    self->flags = 1;
    self->b6 = 0;
    self->b5 = 0;
    self->type = 0;
    self->count = 0;
    self->arr28 = 0;
    self->n2c = 0;
    self->n30 = 0;
    self->f34 = -0.02f;
    self->f38 = 0.02f;
}

extern "C" void fn_8022C5DC(K3D_material_tt_UVParams* self, unsigned long del) {
    unsigned long i;
    for (i = 0; i < self->count; i++) {
        K3D_UVModifier* it = self->items[i];
        if (it) K3D_UVV(it)->Delete(1);
    }
    self->count = 0;
    if (del) {
        if (self->arr28) {
            fn_8027DA78((char*)lbl_8054E178 + 0x498, self->arr28);
            self->arr28 = 0;
        }
    }
}

K3D_UVModifier* K3D_UVParams_AllocateModifier(const char* name) {
    void* p;
    if (STD_strcmp(name, K3D_UVModifier_Translation::spstr_GetClassName()) == 0) {
        p = fn_80076B78(0x24);
        p = new (p) K3D_UVModifier_Translation();
        return (K3D_UVModifier*)p;
    }
    if (STD_strcmp(name, K3D_UVModifier_Rotation::spstr_GetClassName()) == 0) {
        p = fn_80076B78(0x2c);
        p = new (p) K3D_UVModifier_Rotation();
        return (K3D_UVModifier*)p;
    }
    if (STD_strcmp(name, K3D_UVModifier_Scale::spstr_GetClassName()) == 0) {
        p = fn_80076B78(0x20);
        p = new (p) K3D_UVModifier_Scale();
        return (K3D_UVModifier*)p;
    }
    if (STD_strcmp(name, K3D_UVModifier_SinusTranslation::spstr_GetClassName()) == 0) {
        p = fn_80076B78(0x2c);
        p = new (p) K3D_UVModifier_SinusTranslation();
        return (K3D_UVModifier*)p;
    }
    if (STD_strcmp(name, K3D_UVModifier_SinusRotation::spstr_GetClassName()) == 0) {
        p = fn_80076B78(0x30);
        p = new (p) K3D_UVModifier_SinusRotation();
        return (K3D_UVModifier*)p;
    }
    if (STD_strcmp(name, K3D_UVModifier_SinusScale::spstr_GetClassName()) == 0) {
        p = fn_80076B78(0x34);
        p = new (p) K3D_UVModifier_SinusScale();
        return (K3D_UVModifier*)p;
    }
    if (STD_strcmp(name, K3D_UVModifier_TileAnimation::spstr_GetClassName()) == 0) {
        p = fn_80076B78(0x44);
        p = new (p) K3D_UVModifier_TileAnimation();
        return (K3D_UVModifier*)p;
    }
    if (STD_strcmp(name, K3D_UVModifier_TileAnimationFixedDT::spstr_GetClassName()) == 0) {
        p = fn_80076B78(0x44);
        p = new (p) K3D_UVModifier_TileAnimationFixedDT();
        return (K3D_UVModifier*)p;
    }
    return 0;
}

extern "C" long fn_8022C824(char* pc, K3D_material_tt_UVParams* self) {
    char* p = pc;
    unsigned long n = fn_8002CCDC(&p, 2, 0, 0);
    if (n < 6) return 0;
    self->type = fn_8002C964(&p, 2, 0);
    self->b5 = fn_8002C964(&p, 2, 0);
    self->b6 = fn_8002C964(&p, 2, 0);
    self->count = fn_8002C964(&p, 2, 0);
    for (unsigned long i = 0; i < self->count; i++) {
        char name[0x40];
        fn_8002D720(name, &p, 0x40, 2, 0);
        K3D_UVModifier* obj = K3D_UVParams_AllocateModifier(name);
        p += K3D_UVV(obj)->u32_Load(p);
        self->items[i] = obj;
    }
    if (n >= 7) {
        fn_800312A4(fn_8002CCDC(&p, 2, 0, 0), &self->arr28, (void*)fn_8026EA58, 0, 0);
        self->n2c = fn_8002CCDC(&p, 2, 0, 0);
        if (n >= 9) self->n30 = fn_8002CCDC(&p, 2, 0, 0);
        self->f34 = fn_8002CE54(&p, 2, 0);
        self->f38 = fn_8002CE54(&p, 2, 0);
        if (n >= 8) self->flags = fn_8002CCDC(&p, 2, 0, 0);
    }
    self->ComputeFlags();
    if (BIG_b_IsBinaryData()) return 1;
    return (long)(p - pc);
}

extern "C" void fn_8022CA10(K3D_material_tt_UVParams* dst, const K3D_material_tt_UVParams* src) {
    dst->flags = src->flags;
    dst->b6 = src->b6;
    dst->b5 = src->b5;
    dst->type = src->type;
    unsigned long n = src->count;
    dst->count = n;
    for (unsigned long i = 0; i < n; i++) {
        dst->items[i] = (K3D_UVModifier*)K3D_UVV(src->items[i])->po_Duplicate();
    }
}

K3D_UVModifier* K3D_UVParams_Find(const K3D_material_tt_UVParams* self, unsigned long key, unsigned long reset) {
    unsigned long n = self->count;
    for (lbl_8054E0B8 = reset ? 0 : lbl_8054E0B8 + 1; lbl_8054E0B8 < n; lbl_8054E0B8++) {
        if (key == self->items[lbl_8054E0B8]->mode) return self->items[lbl_8054E0B8];
    }
    return 0;
}

extern "C" unsigned long fn_8022CB04(const K3D_material_tt_UVParams* self) {
    unsigned long m = 0;
    if (self->type == 2) m |= 0x100000;
    if (self->type != 1) return m;
    if ((self->b5 & 0xF) != 1) return m | 0x80;
    if (self->b5 != 0x31) return m;
    return m | 0x80;
}

void K3D_material_tt_UVParams::ComputeFlags() {
    flags &= ~2UL;
    if (type == 1) {
        flags |= 2;
        return;
    }
    for (unsigned long i = 0; i < count; i++) {
        flags |= K3D_UVV(items[i])->u32_GetUVParamsFlags();
    }
}

// ---- K3D_UVModifier base ------------------------------------------------------------------------

K3D_UVModifier::K3D_UVModifier(unsigned long m) {
    vptr = __vt__14K3D_UVModifier;
    a0 = 1;
    mode = m;
    idx8 = (unsigned long)-1;
}

extern "C" void* __dt__14K3D_UVModifierFv(void* self, short del) {
    if (self && del > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

long K3D_UVModifier::b_CanUpdate(unsigned long ul) {
    if (idx8 == ul || *(long*)((char*)lbl_8054E178 + 0x1AAC0) != 0) return 0;
    idx8 = ul;
    return 1;
}

void K3D_UVModifier::Copy(const K3D_UVModifier* o) {
    a0 = o->a0;
    idx8 = o->idx8;
    mode = o->mode;
}

// ---- Translation --------------------------------------------------------------------------------

K3D_UVModifier_Translation::K3D_UVModifier_Translation() : K3D_UVModifier(1) {
    vptr = __vt__26K3D_UVModifier_Translation;
    K3D_UVV(this)->Reset();
}

K3D_UVModifier_Translation::K3D_UVModifier_Translation(const K3D_UVModifier_Translation& o) {
    vptr = __vt__26K3D_UVModifier_Translation;
    Copy(&o);
}

extern "C" void* __dt__26K3D_UVModifier_TranslationFv(void* self, short del) {
    if (self && del > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

unsigned long K3D_UVModifier_Translation::u32_GetUVParamsFlags() const {
    return (flags & 3) ? 2 : 0;
}

unsigned long K3D_UVModifier_Translation::u32_Load(char* s) {
    char* p = s;
    p += K3D_UVModifier::u32_Load(s);
    fn_8002CCDC(&p, 2, 0, 0);
    f10 = fn_8002CE54(&p, 2, 0);
    f14 = fn_8002CE54(&p, 2, 0);
    flags = fn_8002CCDC(&p, 2, 0, 0);
    K3D_UVV(this)->Reinit();
    return (unsigned long)(p - s);
}

// Defined after its caller (Translation::u32_Load) so the call is not inlined, as in the original.
unsigned long K3D_UVModifier::u32_Load(char* s) {
    char* p = s;
    fn_8002CCDC(&p, 2, 0, 0);
    a0 = fn_8002CCDC(&p, 2, 0, 0);
    return (unsigned long)(p - s);
}

long K3D_UVModifier_Translation::Update(float dt, unsigned long ul) {
    if (!b_CanUpdate(ul)) return 0;
    switch (flags & 3) {
    case 3:
        f1C = f10 * dt + f1C;
    case 2:
        f20 = f14 * dt + f20;
        return 1;
    case 1:
        f1C = f10 * dt + f1C;
        return 1;
    case 0:
        return 0;
    default:
        return 0;
    }
}

void K3D_UVModifier_Translation::Apply(float dt, unsigned long ul, float* out) {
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
    K3D_UVMtx42 a = lbl_8042BF38;
    a.m[3] = f1C;
    a.m[7] = f20;
    MUL_MTX_42(out, a.m, b);
}

// 2x4 affine product: out = a * b (translation column in a[3] / a[7]).
void MUL_MTX_42(float* dst, const float* a, const float* b) {
    dst[0] = a[0] * b[0] + a[1] * b[4];
    dst[1] = a[0] * b[1] + a[1] * b[5];
    dst[2] = 0.0f;
    dst[3] = a[3] + (a[0] * b[3] + a[1] * b[7]);
    dst[4] = a[4] * b[0] + a[5] * b[4];
    dst[5] = a[4] * b[1] + a[5] * b[5];
    dst[6] = 0.0f;
    dst[7] = a[7] + (a[4] * b[3] + a[5] * b[7]);
}

char* K3D_UVModifier_Translation::spstr_GetClassName() {
    return lbl_8042BF58;
}

const char* K3D_UVModifier_Translation::pstr_GetClassName() const {
    return lbl_8042BF58;
}

void K3D_UVModifier_Translation::Reinit() {
    f1C = (flags & 1) ? lbl_8054F060 : f10;
    f20 = (flags & 2) ? lbl_8054F060 : f14;
}

void K3D_UVModifier_Translation::Reset() {
    float zero = lbl_8054F060;
    f10 = zero;
    f14 = zero;
    flags = 0;
    ((K3D_UVVObj*)this)->Reinit();
}
