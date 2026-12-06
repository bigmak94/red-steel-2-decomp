// SLib aux effects / insert objects (sound library): SLib_insert_lfe ctor, SLib_aux_chorus ctor / load / copy / compare,
// SLib_aux_type_supported<SLib_aux_chorus_wii> members, packet D0313.
// Layouts: SLib_aux_base = vptr, long type id at +4, child array at +8, child count at +0xC (see math_801B7AF0.cpp).
// SLib_aux_chorus: vptr, type id 6 at +4, SLib_aux_chorus_eax block at +0x10 (0x1C bytes), SLib_aux_chorus_wii
// block (SLib_aux_type_supported<SLib_aux_chorus_wii>) at +0x2c (0x14 bytes).
#include "LyN/lyn.h"

struct SLib_bridge { struct LOA { struct tt_File; }; };

struct SLib_aux_chorus_wii { long w0; float f4; float f8; float fC; float f10; };
// Integer fields at +4 and +8 (zeroed with stw in fn_801D4BCC, read with CCDC/CD98 in the loaders).
struct SLib_aux_chorus_eax { long w0; long w4; long w8; float fC; float f10; float f14; float f18; };
struct SLib_aux_echo_xaudio2;
struct SLib_aux;

struct SLib_insert_pod { long w0; float f4; float f8; long wC; long w10; };

class SLib_aux_base {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void* s);
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(long w);
    virtual void v8();
    long f4;
    void** arr;
    unsigned long count;
};

template <class T> class SLib_aux_type_supported {
public:
    void Zero();
    void SetDefault();
    void Copy(const T* o);
    void MixCopy(float a, const T* x, float b, const T* y);
    long b_IsEqual(const T* o) const;
    void* b_Load(SLib_bridge::LOA::tt_File& f);
};

// xaudio2 variant: b_Load returns a long and reads the mix coefficients from f1/f2 (defined with the echo effect).
// Static here (same mangled name) so MixCopy can call it through a cast with its real float/pointer arguments.
template <> class SLib_aux_type_supported<SLib_aux_echo_xaudio2> {
public:
    static long b_Load(SLib_bridge::LOA::tt_File& f);
};

class SLib_aux_chorus {
public:
    void Copy(const SLib_aux* o);
    long b_IsEqual(const SLib_aux* o) const;
    static void Convert(SLib_aux_chorus_wii* out, const SLib_aux_chorus_eax* in);
};

extern char lbl_8044FA68[];         // vtable (SLib_insert_lfe family)
extern char lbl_8044FAA0[];         // vtable of SLib_aux_chorus
extern char lbl_804A807C[0x480];    // engine heap (fn_800403C4 = free)
extern float lbl_8054F060;          // 0.0f
extern float lbl_8054F0DC;          // 0.5f
extern float lbl_8054F8FC;          // 10.0f

extern "C" void fn_801B7D5C(void* self);                                  // base ctor
extern "C" void fn_801B7D80(void* self, long flag);                       // base dtor (flag 0 = no delete)
extern "C" void fn_801B7E9C(void* self, const void* o);                   // base copy / dtor helper
extern "C" void* fn_801B7DE4(void* self, void* h);                        // base chunk load
extern "C" float fn_801B80F4(float a, float b, const float* x, const float* y);
extern "C" long fn_801B81AC(float a, float b);                            // float compare within tolerance
extern "C" void* fn_801D4814(void* self, void* cur);
extern "C" void fn_800403C4(void* heap, void* p);                         // heap free

extern "C" unsigned long fn_8002CCDC(void** cur, long kind, long flags, long pad);
extern "C" long fn_8002CD98(void** cur, long kind, long flags);
extern "C" float fn_8002CE54(void** cur, long kind, long flags);
extern "C" void fn_8002DD9C(unsigned long* dst, void** cur, unsigned char mode, const char* name);
void Priv_ReadDOEi32(unsigned long* out, void** h, unsigned char c, const char* s);
void Priv_ReadDOEf32(float* out, void** h, unsigned char c, const char* s);

extern "C" void fn_801D4BCC(void* self);
extern "C" void* fn_801D4AF4(void* self, void* cur);
extern "C" void* fn_801D4BF4(void* self, void* cur);
extern "C" void fn_801D48C4(void* self);

// Insert ctor: base ctor, vtable, sub-block zeroed, type id 5.
extern "C" void* fn_801D48E4(void* self) {
    fn_801B7D5C(self);
    *(void**)self = lbl_8044FA68;
    fn_801D48C4((char*)self + 0x10);
    *(long*)((char*)self + 4) = 5;
    return self;
}

// Zeroes a SLib_insert_pod (0.0 float fields, integer fields 0). Defined after its caller fn_801D48E4.
extern "C" void fn_801D48C4(void* self) {
    SLib_insert_pod* s = (SLib_insert_pod*)self;
    float z = lbl_8054F060;
    s->f4 = z;
    s->f8 = z;
    s->wC = 0;
    s->w10 = 0;
    s->w0 = 0;
}

// Loads an insert block from the cursor (token loop, ends on cursor value -1).
extern "C" void* fn_801D4930(SLib_aux_base* self, void* cur) {
    unsigned long t;
    do {
        t = fn_8002CCDC((void**)&cur, 2, 0, 0);
        if (t == 0xEA51) {
            fn_8002CD98((void**)&cur, 2, 0);
            // Discarded reads land in an unused 0x24-byte local (only the frame layout depends on it).
            volatile struct { char p[8]; float b; char q[0xC]; float a; char r[8]; } l;
            l.a = fn_8002CE54((void**)&cur, 2, 0);
            l.b = fn_8002CE54((void**)&cur, 2, 0);

            fn_8002CD98((void**)&cur, 2, 0);
            fn_8002CD98((void**)&cur, 2, 0);
        } else if (t == 0xEA52) {
            cur = fn_801B7DE4(self, cur);
        } else if (t == 0xEA53) {
            cur = fn_801D4814((char*)self + 0x10, cur);
        } else if (t == 0xEA54) {
            long w = fn_8002CD98((void**)&cur, 2, 0);
            self->v7(w);
        }
    } while (t != 0xFFFFFFFF);
    return cur;
}

extern "C" void fn_801D4A50() {}

extern "C" void fn_801D4A54(void* self, const void* o) { fn_801B7E9C(self, o); }

extern "C" long fn_801D4A58(const void* a, const void* b) {
    long d = *(const long*)((const char*)a + 4) - *(const long*)((const char*)b + 4);
    return ~((d | -d) >> 31) & 1;
}

extern "C" void fn_801D4A7C() {}
extern "C" long fn_801D4A80() { return 0; }
extern "C" void fn_801D4A88() {}
extern "C" long fn_801D4A8C() { return 0; }
extern "C" void fn_801D4A94() {}

// Deleting destructor: base dtor, then frees the block when flag > 0.
extern "C" void* fn_801D4A98(void* self, short flag) {
    if (self) {
        fn_801B7D80(self, 0);
        if (flag > 0) {
            fn_800403C4(lbl_804A807C, self);
        }
    }
    return self;
}

// Reads a block with the Priv_ReadDOE helpers (null output: value skipped), then one i32 if the count is non-zero.
extern "C" void* fn_801D4AF4(void* self, void* cur) {
    unsigned long n = fn_8002CCDC((void**)&cur, 2, 0, 0);
    fn_8002DD9C(0, (void**)&cur, 1, 0);
    Priv_ReadDOEi32(0, (void**)&cur, 1, 0);
    Priv_ReadDOEf32(0, (void**)&cur, 1, 0);
    Priv_ReadDOEf32(0, (void**)&cur, 1, 0);
    Priv_ReadDOEf32(0, (void**)&cur, 1, 0);
    Priv_ReadDOEf32(0, (void**)&cur, 1, 0);
    if (n != 0) {
        Priv_ReadDOEi32(0, (void**)&cur, 1, 0);
    }
    return cur;
}

extern "C" void* fn_801D4BF4(void* self, void* cur) {
    SLib_aux_chorus_wii* s = (SLib_aux_chorus_wii*)self;
    unsigned long n = fn_8002CCDC((void**)&cur, 2, 0, 0);
    s->f4 = fn_8002CE54((void**)&cur, 2, 0);
    s->f8 = fn_8002CE54((void**)&cur, 2, 0);
    s->fC = fn_8002CE54((void**)&cur, 2, 0);
    s->f10 = fn_8002CE54((void**)&cur, 2, 0);
    if (n != 0) {
        s->w0 = fn_8002CD98((void**)&cur, 2, 0);
    }
    return cur;
}

// Chorus-wii MixCopy: four fn_801B80F4 float mixes, then w0 mixed by the routine carrying the
// (mis-transferred) symbol b_Load<echo_xaudio2>: it really takes (float a, const long* x, float b, const long* y).
// Declared static so its address casts to a plain function pointer; CW folds the call into a direct bl.
template <> void SLib_aux_type_supported<SLib_aux_chorus_wii>::MixCopy(float a, const SLib_aux_chorus_wii* x, float b, const SLib_aux_chorus_wii* y) {
    SLib_aux_chorus_wii* self = (SLib_aux_chorus_wii*)this;
    self->f4 = fn_801B80F4(a, b, &x->f4, &y->f4);
    self->f8 = fn_801B80F4(a, b, &x->f8, &y->f8);
    self->fC = fn_801B80F4(a, b, &x->fC, &y->fC);
    self->f10 = fn_801B80F4(a, b, &x->f10, &y->f10);
    self->w0 = ((long (*)(float, const long*, float, const long*))
        &SLib_aux_type_supported<SLib_aux_echo_xaudio2>::b_Load)(a, &x->w0, b, &y->w0);
}

template <> void SLib_aux_type_supported<SLib_aux_chorus_wii>::SetDefault() {
    SLib_aux_chorus_wii* self = (SLib_aux_chorus_wii*)this;
    float half = lbl_8054F0DC;
    float ten = lbl_8054F8FC;
    self->f4 = ten;
    self->f8 = half;
    self->fC = half;
    self->f10 = half;
    self->w0 = 0;
}

// Chorus ctor: base ctor, vtable, eax block zeroed, wii block zeroed, type id 6, wii block zeroed again.
struct SLib_aux_chorus_obj {
    void* vptr;
    long type;
    char pad8[8];
    SLib_aux_chorus_eax eax;
    SLib_aux_type_supported<SLib_aux_chorus_wii> wii;
};

extern "C" void* fn_801D4E68(void* self) {
    SLib_aux_chorus_obj* s = (SLib_aux_chorus_obj*)self;
    fn_801B7D5C(self);
    s->vptr = lbl_8044FAA0;
    fn_801D4BCC(&s->eax);
    s->wii.Zero();
    s->type = 6;
    s->wii.Zero();
    return self;
}

// Chorus load: eax block (0x1C) read per token, converted into the wii block at +0x2c.
extern "C" void* fn_801D4EC4(void* self, void* cur) {
    unsigned long t;
    do {
        t = fn_8002CCDC((void**)&cur, 2, 0, 0);
        if (t == 0xEA50) {
            SLib_aux_chorus_eax e;
            e.w0 = fn_8002CD98((void**)&cur, 2, 0);
            fn_8002CD98((void**)&cur, 2, 0);
            fn_8002CCDC((void**)&cur, 2, 0, 0);
            fn_8002CE54((void**)&cur, 2, 0);
            e.w4 = fn_8002CCDC((void**)&cur, 2, 0, 0);
            e.w8 = fn_8002CD98((void**)&cur, 2, 0);
            e.fC = fn_8002CE54((void**)&cur, 2, 0);
            e.f10 = fn_8002CE54((void**)&cur, 2, 0);
            e.f14 = fn_8002CE54((void**)&cur, 2, 0);
            e.f18 = fn_8002CE54((void**)&cur, 2, 0);
            SLib_aux_chorus::Convert((SLib_aux_chorus_wii*)((char*)self + 0x2c), &e);
        } else if (t == 0xEA51) {
            SLib_aux_chorus_eax e;
            e.w0 = fn_8002CD98((void**)&cur, 2, 0);
            e.w4 = fn_8002CCDC((void**)&cur, 2, 0, 0);
            e.w8 = fn_8002CD98((void**)&cur, 2, 0);
            e.fC = fn_8002CE54((void**)&cur, 2, 0);
            e.f10 = fn_8002CE54((void**)&cur, 2, 0);
            e.f14 = fn_8002CE54((void**)&cur, 2, 0);
            e.f18 = fn_8002CE54((void**)&cur, 2, 0);
            SLib_aux_chorus::Convert((SLib_aux_chorus_wii*)((char*)self + 0x2c), &e);
        } else if (t == 0xEA53) {
            cur = fn_801D4AF4((char*)self + 0x10, cur);
        } else if (t == 0xEA54) {
            cur = fn_801D4BF4((char*)self + 0x2c, cur);
        } else if (t == 0xEA52) {
            cur = fn_801B7DE4(self, cur);
        } else if (t == 0xEA55) {
            long w = fn_8002CD98((void**)&cur, 2, 0);
            ((SLib_aux_base*)self)->v7(w);
        }
    } while (t != 0xFFFFFFFF);
    return cur;
}

extern "C" void fn_801D5120(void* self) {
    ((SLib_aux_type_supported<SLib_aux_chorus_wii>*)((char*)self + 0x2c))->Zero();
}

template <> void SLib_aux_type_supported<SLib_aux_chorus_wii>::Zero() {
    SLib_aux_chorus_wii* self = (SLib_aux_chorus_wii*)this;
    float z = lbl_8054F060;
    self->f4 = z;
    self->f8 = z;
    self->fC = z;
    self->f10 = z;
    self->w0 = 0;
}

// Zeroes the eax block. Defined after its caller fn_801D4E68.
extern "C" void fn_801D4BCC(void* self) {
    SLib_aux_chorus_eax* s = (SLib_aux_chorus_eax*)self;
    s->w4 = 0;
    s->w8 = 0;
    s->fC = 0.0f;
    s->f10 = 0.0f;
    s->f14 = 0.0f;
    s->f18 = 0.0f;
    s->w0 = 0;
}

template <> void SLib_aux_type_supported<SLib_aux_chorus_wii>::Copy(const SLib_aux_chorus_wii* o) {
    SLib_aux_chorus_wii* self = (SLib_aux_chorus_wii*)this;
    self->f4 = o->f4;
    self->f8 = o->f8;
    self->fC = o->fC;
    self->f10 = o->f10;
    self->w0 = o->w0;
}

void SLib_aux_chorus::Copy(const SLib_aux* o) {
    fn_801B7E9C(this, o);
    ((SLib_aux_type_supported<SLib_aux_chorus_wii>*)((char*)this + 0x2c))
        ->Copy((const SLib_aux_chorus_wii*)((const char*)o + 0x2c));
}

// Returns long (0/1): a bool return would add a subic/subfe normalisation the target lacks.
template <> long SLib_aux_type_supported<SLib_aux_chorus_wii>::b_IsEqual(const SLib_aux_chorus_wii* o) const {
    const SLib_aux_chorus_wii* s = (const SLib_aux_chorus_wii*)this;
    long r = fn_801B81AC(s->f4, o->f4);
    r |= fn_801B81AC(s->f8, o->f8);
    r |= fn_801B81AC(s->fC, o->fC);
    r |= fn_801B81AC(s->f10, o->f10);
    r |= (s->w0 - o->w0);
    return ~((r | -r) >> 31) & 1;
}

// True when the wii blocks match and the type ids (+4) are equal. Returns long (the target never normalises it as bool).
long SLib_aux_chorus::b_IsEqual(const SLib_aux* o) const {
    long diff = *(const long*)((const char*)this + 4) - *(const long*)((const char*)o + 4);
    long eq = (long)(((const SLib_aux_type_supported<SLib_aux_chorus_wii>*)((const char*)this + 0x2c))
        ->b_IsEqual((const SLib_aux_chorus_wii*)((const char*)o + 0x2c)) & 1);
    long m = (eq | -eq) >> 31;
    long r = diff | ~m;
    return ~((r | -r) >> 31) & 1;
}

