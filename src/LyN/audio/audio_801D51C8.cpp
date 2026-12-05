// SLib aux effects (sound library): chorus / agccompressor / distortion / equalizer members, packet D0316.
// Layouts: SLib_aux_base = vptr, long type id at +4, child array at +8, child count at +0xC (see math_801B7AF0.cpp).
// Each aux object keeps its SLib_aux_type_supported<T> parameter block at a fixed offset
// (chorus +0x2c; distortion +0x10 (ps3 style), +0x28 (eax), +0x44 (xaudio2)).
#include "LyN/lyn.h"

struct SLib_bridge { struct LOA { struct tt_File; }; };

class SLib_aux;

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

struct SLib_aux_chorus_wii { long w0; float f4; float f8; float fC; float f10; };
struct SLib_aux_chorus_eax { long w0; float f4; float f8; float fC; float f10; float f14; float f18; };
struct SLib_aux_distortion_eax;
struct SLib_aux_distortion_ps3;
struct SLib_aux_distortion_xaudio2;
struct SLib_aux_flanger_eax;

template <class T> class SLib_aux_type_supported {
public:
    void Zero();
    void SetDefault();
    void Copy(const T* o);
    void MixCopy(float a, const T* x, float b, const T* y);
    bool b_IsEqual(const T* o) const;
    void* b_Load(SLib_bridge::LOA::tt_File& f);
};

template <> class SLib_aux_type_supported<SLib_aux_distortion_xaudio2> {
public:
    void Zero();
};

class SLib_aux_chorus {
public:
    void MixCopy(float a, const SLib_aux& x, float b, const SLib_aux& y);
    static void Convert(SLib_aux_chorus_wii* out, const SLib_aux_chorus_eax* in);
};

class SLib_aux_distortion {
public:
    bool b_IsEqual(const SLib_aux* o) const;
};

extern "C" long fn_8002CCDC(void** h, long a, long b, long c);
extern "C" long fn_8002CD98(void** h, long a, long b);
extern "C" float fn_8002CE54(void** h, long a, long b);
extern "C" void fn_8002DD9C(void* out, void** h, unsigned char c, const char* s);
void Priv_ReadDOEi32(unsigned long* out, void** h, unsigned char c, const char* s);
void Priv_ReadDOEf32(float* out, void** h, unsigned char c, const char* s);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" float __fabsf(float);
extern "C" void fn_801B7D80(void* self, long flags);
extern "C" void fn_801B7D5C(void* self);
extern "C" void fn_801B7E9C(void* self, const void* o);
extern "C" void* fn_801B7DE4(void* self, void* h);
extern "C" void* fn_801D5294(void* self, void* h);
extern "C" void* fn_801D5468(void* self, void* h);
extern "C" void fn_801D5358(char* self);
extern "C" void fn_801D5440(char* self);
extern char lbl_804A807C[];
extern char lbl_8044FAD8[];

// Chorus: mixes the two parameter blocks at +0x2c.
void SLib_aux_chorus::MixCopy(float a, const SLib_aux& x, float b, const SLib_aux& y) {
    reinterpret_cast<SLib_aux_type_supported<SLib_aux_chorus_wii>*>(reinterpret_cast<char*>(this) + 0x2c)
        ->MixCopy(a, reinterpret_cast<const SLib_aux_chorus_wii*>(reinterpret_cast<const char*>(&x) + 0x2c), b,
                  reinterpret_cast<const SLib_aux_chorus_wii*>(reinterpret_cast<const char*>(&y) + 0x2c));
}

// Converts the eax chorus block to the wii layout (field 4 scaled by 1000, field 10 is |f14|).
void SLib_aux_chorus::Convert(SLib_aux_chorus_wii* out, const SLib_aux_chorus_eax* in) {
    if (out == 0) return;
    float a = __fabsf(in->f14);
    out->w0 = in->w0;
    out->fC = in->fC;
    out->f8 = in->f10;
    out->f10 = a;
    out->f4 = 1000.0f * in->f18;
}

extern "C" long fn_801D5218(char* self) { return *(long*)(self + 0x2c); }

extern "C" void fn_801D5220(char* self, long v) { *(long*)(self + 0x2c) = v; }

extern "C" void* fn_801D5228(char* self) { return self + 0x2c; }

extern "C" void fn_801D5230(char* self) {
    reinterpret_cast<SLib_aux_type_supported<SLib_aux_chorus_wii>*>(self + 0x2c)->SetDefault();
}

// Deleting destructor of SLib_aux_agccompressor (flags > 0: free the object).
extern "C" void* __dt__22SLib_aux_agccompressorFv(char* self, short flags) {
    if (self) {
        fn_801B7D80(self, 0);
        if (flags > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

extern "C" void* fn_801D5294(void* self, void* h0) {
    void* h = h0;
    long n = fn_8002CCDC(&h, 2, 0, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEi32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    if (n) Priv_ReadDOEi32(0, &h, 1, 0);
    return h;
}

// Resets the agccompressor block: floats at +4, +0xC, +0x10, +0x14 and longs at +0, +8 to zero.
extern "C" void fn_801D5358(char* self) {
    *(float*)(self + 4) = 0.0f;
    *(long*)(self + 8) = 0;
    *(float*)(self + 0xC) = 0.0f;
    *(float*)(self + 0x10) = 0.0f;
    *(float*)(self + 0x14) = 0.0f;
    *(long*)self = 0;
}

template <> void* SLib_aux_type_supported<SLib_aux_distortion_eax>::b_Load(SLib_bridge::LOA::tt_File& f) {
    void* h = &f;
    fn_8002CCDC(&h, 2, 0, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEi32(0, &h, 1, 0);
    return h;
}

extern "C" void fn_801D5440(char* self) {
    *(float*)(self + 4) = 0.0f;
    *(float*)(self + 8) = 0.0f;
    *(float*)(self + 0xC) = 0.0f;
    *(float*)(self + 0x10) = 0.0f;
    *(float*)(self + 0x14) = 0.0f;
    *(float*)(self + 0x18) = 0.0f;
    *(long*)self = 0;
}

extern "C" void* fn_801D5468(void* self, void* h0) {
    void* h = h0;
    fn_8002CCDC(&h, 2, 0, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEi32(0, &h, 1, 0);
    return h;
}

void SLib_aux_type_supported<SLib_aux_distortion_xaudio2>::Zero() {
    char* p = reinterpret_cast<char*>(this);
    *(float*)(p + 4) = 0.0f;
    *(float*)(p + 8) = 0.0f;
    *(float*)(p + 0xC) = 0.0f;
    *(float*)(p + 0x10) = 0.0f;
    *(float*)(p + 0x14) = 0.0f;
    *(float*)(p + 0x18) = 0.0f;
    *(long*)p = 0;
}

// Distortion constructor: base ctor, vtable, the three parameter blocks, type id 7.
extern "C" void* __ct__19SLib_aux_distortionFv(char* self) {
    fn_801B7D5C(self);
    *(char**)self = lbl_8044FAD8;
    fn_801D5358(self + 0x10);
    fn_801D5440(self + 0x28);
    reinterpret_cast<SLib_aux_type_supported<SLib_aux_distortion_xaudio2>*>(self + 0x44)->Zero();
    *(long*)(self + 4) = 7;
    return self;
}

// NONMATCHING: 99.9% the 0xEA51 float stores match, only the frame slot layout of the handle block differs
// Load loop over the distortion chunk ids (0xEA51..0xEA56, 0xFFFFFFFF ends the list).
// The 0xEA51 branch reads four floats into the frame; they are kept as stores (fields of blk, base = the handle slot).
struct SLib_aux_distortion_load_blk {
    void* h;
    char p0[0x14 - 4];
    float f14;
    char p1[0x30 - 0x18];
    float f30;
    char p2[0x4C - 0x34];
    float f4C;
    char p3[4];
    float f54;
};

extern "C" void* fn_801D55B0(SLib_aux_base* self, void* h0) {
    SLib_aux_distortion_load_blk blk;
    blk.h = h0;
    unsigned long id;
    do {
        id = fn_8002CCDC(&blk.h, 2, 0, 0);
        if (id == 0xea51) {
            fn_8002CD98(&blk.h, 2, 0);
            blk.f54 = fn_8002CE54(&blk.h, 2, 0);
            fn_8002CD98(&blk.h, 2, 0);
            blk.f14 = fn_8002CE54(&blk.h, 2, 0);
            blk.f30 = fn_8002CE54(&blk.h, 2, 0);
            blk.f4C = fn_8002CE54(&blk.h, 2, 0);
        } else if (id == 0xea52) {
            blk.h = fn_801B7DE4(self, blk.h);
        } else if (id == 0xea53) {
            blk.h = fn_801D5294(reinterpret_cast<char*>(self) + 0x10, blk.h);
        } else if (id == 0xea54) {
            long v = fn_8002CD98(&blk.h, 2, 0);
            self->v7(v);
        } else if (id == 0xea55) {
            blk.h = reinterpret_cast<SLib_aux_type_supported<SLib_aux_distortion_eax>*>(reinterpret_cast<char*>(self) + 0x28)
                        ->b_Load(*static_cast<SLib_bridge::LOA::tt_File*>(blk.h));
        } else if (id == 0xea56) {
            blk.h = fn_801D5468(reinterpret_cast<char*>(self) + 0x44, blk.h);
        }
    } while (id != 0xFFFFFFFF);
    return blk.h;
}

extern "C" void fn_801D5720(char* self) {}

extern "C" void fn_801D5724(char* self, const void* o) { fn_801B7E9C(self, o); }

// NONMATCHING: 77.8% the target computes the equality as neg/or/srawi/nor/clrlwi; written as the same bit trick, but the bool return adds a subic/subfe normalisation the target does not have
bool SLib_aux_distortion::b_IsEqual(const SLib_aux* o) const {
    long b = *(const long*)(reinterpret_cast<const char*>(o) + 4);
    long a = *(const long*)(reinterpret_cast<const char*>(this) + 4);
    long d = a - b;
    long m = d | -d;
    m >>= 31;
    return (~m) & 1;
}

extern "C" void fn_801D574C(char* self, float a, const void* x, float b, const void* y) {}

extern "C" long fn_801D5750(char* self) { return 0; }

extern "C" void fn_801D5758(char* self, long v) {}

extern "C" void* fn_801D575C(char* self) { return 0; }

extern "C" void fn_801D5764(char* self) {}

// Equalizer deleting destructor (same shape as the agccompressor one).
extern "C" void* __ct__18SLib_aux_equalizerFv(char* self, short flags) {
    if (self) {
        fn_801B7D80(self, 0);
        if (flags > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

template <> void* SLib_aux_type_supported<SLib_aux_flanger_eax>::b_Load(SLib_bridge::LOA::tt_File& f) {
    void* h = &f;
    long n = fn_8002CCDC(&h, 2, 0, 0);
    fn_8002DD9C(0, &h, 1, 0);
    Priv_ReadDOEi32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    if (n) Priv_ReadDOEi32(0, &h, 1, 0);
    return h;
}
