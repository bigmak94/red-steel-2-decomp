// SLib aux effects (sound library): SLib_aux_nofx / flanger / pitchshifter destructors and reverb helpers, packet D0228.
// Layouts: SLib_aux has a long at +4 (type id); SLib_aux_type_supported<T> sub-objects are plain structs at fixed offsets.
#include "LyN/lyn.h"

struct SLib_bridge { struct LOA { struct tt_File; }; };

struct SLib_aux { char p0[4]; long f4; char p8[0x20]; };
struct SLib_aux_reverb_wii { long w0; long w4; float f8; float fC; long w10; float f14; float f18; float f1C; float f20; float f24; float f28; };
struct SLib_aux_echo_xaudio2 { long w0; long w4; float f8; float fC; long w10; float f14; float f18; float f1C; float f20; float f24; float f28; };

template <class T> class SLib_aux_type_supported {
public:
    void Zero();
    void SetDefault();
    void Copy(const T* o);
    long b_IsEqual(const T* o) const;
    void* b_Load(SLib_bridge::LOA::tt_File& f);
};

// xaudio2 variant: only the mis-named mixing routine is used from this file (defined with the echo effect).
template <> class SLib_aux_type_supported<SLib_aux_echo_xaudio2> {
public:
    static long b_Load(SLib_bridge::LOA::tt_File& f);
};

// Priv_ReadDOE*: a null output pointer skips the value.
void Priv_ReadDOEi32(unsigned long* out, void** h, unsigned char c, const char* s);
void Priv_ReadDOEu8(unsigned char* out, void** h, unsigned char c, const char* s);
void Priv_ReadDOEf32(float* out, void** h, unsigned char c, const char* s);

extern "C" void fn_801B7D5C(void* self);
extern "C" void fn_801B7D80(void* self, int flag);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" long fn_8002CCDC(void** h, long a, long b, long c);
extern "C" long fn_8002CD98(void** h, long a, long b);
extern "C" float fn_8002CE54(void** h, long a, long b);
extern "C" void fn_8002DD9C(unsigned long* dst, void** cur, unsigned char mode, const char* name);
extern "C" long fn_801B81AC(float a, float b);
extern "C" float fn_801B80F4(float a, float b, const float* x, const float* y);
extern "C" long fn_801B95D8(float a, float b, const unsigned long* x, const unsigned long* y);
extern char lbl_804A807C[0x480];
extern char lbl_8044F0F0[0x10];

// Deleting destructors of the SLib_aux_flanger / SLib_aux_pitchshifter (same body; base dtor, then heap free if flag > 0).
extern "C" char* __dt__16SLib_aux_flangerFv(char* self, short flag) {
    if (self) {
        fn_801B7D80(self, 0);
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// SLib_aux_nofx constructor: base ctor, vtable, type id 3.
extern "C" char* __ct__13SLib_aux_nofxFv(char* self) {
    fn_801B7D5C(self);
    *(void**)self = lbl_8044F0F0;
    *(long*)(self + 4) = 3;
    return self;
}

extern "C" void* fn_801B9290(void* self, void* h) { return h; }

extern "C" void fn_801B9298(void* self) {}

extern "C" void fn_801B929C(void* self, const void* o) {}

// SLib_aux_nofx::b_IsEqual: the type id is the only field compared.
class SLib_aux_nofx {
public:
    bool b_IsEqual(const SLib_aux* o) const;
};

bool SLib_aux_nofx::b_IsEqual(const SLib_aux* o) const {
    long d = o->f4 - ((const SLib_aux*)this)->f4;
    return d == 0;
}

extern "C" void fn_801B92B8() {}

extern "C" long fn_801B92BC() { return 0; }

extern "C" void fn_801B92C4() {}

extern "C" long fn_801B92C8() { return 0; }

extern "C" void fn_801B92D0() {}

extern "C" char* __dt__21SLib_aux_pitchshifterFv(char* self, short flag) {
    if (self) {
        fn_801B7D80(self, 0);
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// Load of a 0x2C-byte sub-object: tag, then a fixed list of floats/longs; the first tag gates the last long.
extern "C" void* fn_801B9330(char* self, void* hv) {
    void* h = hv;
    long flag = fn_8002CCDC(&h, 2, 0, 0);
    *(long*)(self + 4) = fn_8002CCDC(&h, 2, 0, 0);
    *(float*)(self + 8) = fn_8002CE54(&h, 2, 0);
    *(float*)(self + 0xC) = fn_8002CE54(&h, 2, 0);
    *(long*)(self + 0x10) = fn_8002CCDC(&h, 2, 0, 0);
    *(float*)(self + 0x14) = fn_8002CE54(&h, 2, 0);
    *(float*)(self + 0x18) = fn_8002CE54(&h, 2, 0);
    *(float*)(self + 0x1C) = fn_8002CE54(&h, 2, 0);
    *(float*)(self + 0x20) = fn_8002CE54(&h, 2, 0);
    *(float*)(self + 0x24) = fn_8002CE54(&h, 2, 0);
    *(float*)(self + 0x28) = fn_8002CE54(&h, 2, 0);
    if (flag != 0) *(long*)self = fn_8002CD98(&h, 2, 0);
    return h;
}

// Mixes two echo_xaudio2 sub-objects with weights a and b (x and y are the sources); w0 is mixed by the routine
// that carries the (mis-transferred) symbol b_Load<echo_xaudio2>: it really takes (float a, float b, const long* x,
// const long* y) and returns the rounded mix. Static here so its address casts to a plain function pointer.
extern "C" void fn_801B9464(SLib_aux_echo_xaudio2* self, float a, float b, const SLib_aux_echo_xaudio2* x, const SLib_aux_echo_xaudio2* y) {
    self->w4 = fn_801B95D8(a, b, (const unsigned long*)&x->w4, (const unsigned long*)&y->w4);
    self->f8 = fn_801B80F4(a, b, &x->f8, &y->f8);
    self->fC = fn_801B80F4(a, b, &x->fC, &y->fC);
    float t = a / (a + b);
    long sel;
    if (t < 0.5f) sel = x->w10;
    else sel = y->w10;
    self->w10 = sel;
    self->f14 = fn_801B80F4(a, b, &x->f14, &y->f14);
    self->f18 = fn_801B80F4(a, b, &x->f18, &y->f18);
    self->f1C = fn_801B80F4(a, b, &x->f1C, &y->f1C);
    self->f20 = fn_801B80F4(a, b, &x->f20, &y->f20);
    self->f24 = fn_801B80F4(a, b, &x->f24, &y->f24);
    self->f28 = fn_801B80F4(a, b, &x->f28, &y->f28);
    self->w0 = ((long (*)(float, float, const long*, const long*))
        &SLib_aux_type_supported<SLib_aux_echo_xaudio2>::b_Load)(a, b, &x->w0, &y->w0);
}

// Weighted mix of two unsigned longs: (long)(0.5 + a * x + b * y), truncated toward zero.
extern "C" long fn_801B95D8(float a, float b, const unsigned long* x, const unsigned long* y) {
    float fx = (float)*x;
    float fy = (float)*y;
    float s = fn_801B80F4(a, b, &fx, &fy);
    return (long)(0.5f + s);
}

template <> void SLib_aux_type_supported<SLib_aux_reverb_wii>::Zero() {
    SLib_aux_reverb_wii* p = (SLib_aux_reverb_wii*)this;
    p->w4 = 0;
    p->f8 = 0.0f;
    p->fC = 0.0f;
    p->w10 = 0;
    p->f14 = 0.0f;
    p->f18 = 0.0f;
    p->f1C = 0.0f;
    p->f20 = 0.0f;
    p->f24 = 0.0f;
    p->f28 = 0.0f;
    p->w0 = 0;
}

template <> void SLib_aux_type_supported<SLib_aux_reverb_wii>::SetDefault() {
    SLib_aux_reverb_wii* p = (SLib_aux_reverb_wii*)this;
    p->w4 = 3;
    p->f8 = 0.3f;
    p->fC = 0.02f;
    p->w10 = 3;
    p->f14 = 1.0f;
    p->f18 = 0.65f;
    p->f1C = 0.4f;
    p->f24 = 0.3f;
    p->f28 = 0.5f;
    p->f20 = 0.6f;
    p->w0 = 0;
}

template <> void SLib_aux_type_supported<SLib_aux_reverb_wii>::Copy(const SLib_aux_reverb_wii* o) {
    SLib_aux_reverb_wii* p = (SLib_aux_reverb_wii*)this;
    p->w4 = o->w4;
    p->f8 = o->f8;
    p->fC = o->fC;
    p->w10 = o->w10;
    p->f14 = o->f14;
    p->f18 = o->f18;
    p->f1C = o->f1C;
    p->f20 = o->f20;
    p->f24 = o->f24;
    p->f28 = o->f28;
    p->w0 = o->w0;
}

// Returns long (0/1) through the sign-mask form: a bool return adds the subic/subfe normalisation the target lacks.
template <> long SLib_aux_type_supported<SLib_aux_reverb_wii>::b_IsEqual(const SLib_aux_reverb_wii* o) const {
    const SLib_aux_reverb_wii* p = (const SLib_aux_reverb_wii*)this;
    long r = p->w4 - o->w4;
    r |= fn_801B81AC(p->f8, o->f8);
    r |= fn_801B81AC(p->fC, o->fC);
    r |= p->w10 - o->w10;
    r |= fn_801B81AC(p->f14, o->f14);
    r |= fn_801B81AC(p->f18, o->f18);
    r |= fn_801B81AC(p->f1C, o->f1C);
    r |= fn_801B81AC(p->f20, o->f20);
    r |= fn_801B81AC(p->f24, o->f24);
    r |= fn_801B81AC(p->f28, o->f28);
    r |= p->w0 - o->w0;
    return ~((r | -r) >> 31) & 1;
}

extern "C" void* fn_801B9828(void* self, void* hv) {
    void* h = hv;
    long tag = fn_8002CCDC(&h, 2, 0, 0);
    fn_8002DD9C(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEi32(0, &h, 1, 0);
    Priv_ReadDOEi32(0, &h, 1, 0);
    Priv_ReadDOEi32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEi32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEi32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    fn_8002DD9C(0, &h, 1, 0);
    if (tag != 0) Priv_ReadDOEi32(0, &h, 1, 0);
    return h;
}


// Zeroes a 0x74-byte sub-object (longs and floats at the offsets listed by the target).
extern "C" void fn_801B9AB8(char* p) {
    *(long*)(p + 4) = 0;
    *(float*)(p + 8) = 0.0f;
    *(float*)(p + 0xC) = 0.0f;
    *(long*)(p + 0x10) = 0;
    *(long*)(p + 0x14) = 0;
    *(long*)(p + 0x18) = 0;
    *(float*)(p + 0x1C) = 0.0f;
    *(float*)(p + 0x20) = 0.0f;
    *(float*)(p + 0x24) = 0.0f;
    *(long*)(p + 0x28) = 0;
    *(float*)(p + 0x2C) = 0.0f;
    *(float*)(p + 0x30) = 0.0f;
    *(float*)(p + 0x34) = 0.0f;
    *(float*)(p + 0x38) = 0.0f;
    *(long*)(p + 0x3C) = 0;
    *(float*)(p + 0x40) = 0.0f;
    *(float*)(p + 0x44) = 0.0f;
    *(float*)(p + 0x48) = 0.0f;
    *(float*)(p + 0x4C) = 0.0f;
    *(float*)(p + 0x50) = 0.0f;
    *(float*)(p + 0x54) = 0.0f;
    *(float*)(p + 0x58) = 0.0f;
    *(float*)(p + 0x5C) = 0.0f;
    *(float*)(p + 0x60) = 0.0f;
    *(float*)(p + 0x64) = 0.0f;
    *(float*)(p + 0x68) = 0.0f;
    *(float*)(p + 0x6C) = 0.0f;
    *(long*)(p + 0x70) = 0;
    *(long*)(p + 0) = 0;
}

template <class T> void SLib_Clamp(T& v, T lo, T hi);
extern "C" double fn_802B845C(double base, double exponent);

// NONMATCHING: 98.4% logic exact; two independent leading float loads (in+0x18 and the 100.0f constant) are scheduled in the other order
// Converts the eax-style reverb record to the wii layout (0x7C-byte output); dB-like curves use base 10 with 0.25 steps.
extern "C" void fn_801B9B38(char* out, const char* in) {
    *(long*)out = *(const long*)in;
    *(float*)(out + 0x10) = 100.0f * *(const float*)(in + 0x18);
    *(float*)(out + 0x14) = 100.0f * *(const float*)(in + 0x1C);
    unsigned long sel = *(const unsigned char*)(in + 0x10);
    if (sel < 8) {
        float k = 0.25f * (float)(-(long)sel);
        *(float*)(out + 0x1C) = (float)fn_802B845C(10.0, k);
        SLib_Clamp<float>(*(float*)(out + 0x1C), 0.1f, 0.2f);
        *(float*)(out + 0x18) = *(const float*)(in + 0x28) / *(float*)(out + 0x1C);
    } else {
        unsigned char b = *(const unsigned char*)(in + 0x12);
        if (b < 8) {
            float k = 0.25f * (float)b;
            *(float*)(out + 0x1C) = (float)fn_802B845C(10.0, k);
            SLib_Clamp<float>(*(float*)(out + 0x1C), 0.1f, 0.2f);
            *(float*)(out + 0x18) = *(const float*)(in + 0x28);
        } else {
            *(float*)(out + 0x1C) = 0.6f;
            *(float*)(out + 0x18) = 8.402f;
        }
    }
    *(float*)(out + 0x2C) = 0.001f * (float)*(const unsigned char*)(in + 8);
    *(float*)(out + 0x24) = 0.001f * (float)*(const unsigned long*)(in + 4);
    *(float*)(out + 0x20) = 100.0f * *(const float*)(in + 0x20);
    *(float*)(out + 0x28) = 100.0f * *(const float*)(in + 0x24);
    *(float*)(out + 0x30) = (100.0f * (float)*(const unsigned char*)(in + 0xE)) / 15.0f;
    *(float*)(out + 0x34) = *(const float*)(in + 0x2C);
    *(float*)(out + 0x38) = *(const float*)(in + 0x14);
    *(unsigned char*)(out + 4) = *(const unsigned char*)(in + 9);
    *(unsigned char*)(out + 5) = *(const unsigned char*)(in + 0xA);
    *(unsigned char*)(out + 6) = *(const unsigned char*)(in + 0xB);
    *(unsigned char*)(out + 7) = *(const unsigned char*)(in + 0xC);
    *(unsigned char*)(out + 8) = *(const unsigned char*)(in + 0xD);
    *(float*)(out + 0xC) = *(const float*)(in + 0x30);
    *(unsigned char*)(out + 9) = *(const unsigned char*)(in + 0x11);
    *(unsigned char*)(out + 0xA) = *(const unsigned char*)(in + 0x13);
}

// Load of a reverb record. Version < 2 reads a fixed skip list and then converts a stack record the reads never fill
// (the target passes an uninitialised local to the converter); version >= 2 only skips values.
extern "C" void* fn_801B9D24(char* self, void* hv) {
    void* h = hv;
    unsigned long tag = fn_8002CCDC(&h, 2, 0, 0);
    if (tag < 2) {
        char rec[0x34];
        fn_8002DD9C(0, &h, 1, 0);
        Priv_ReadDOEu8(0, &h, 1, 0);
        Priv_ReadDOEu8(0, &h, 1, 0);
        Priv_ReadDOEu8(0, &h, 1, 0);
        Priv_ReadDOEu8(0, &h, 1, 0);
        Priv_ReadDOEu8(0, &h, 1, 0);
        Priv_ReadDOEu8(0, &h, 1, 0);
        Priv_ReadDOEu8(0, &h, 1, 0);
        Priv_ReadDOEu8(0, &h, 1, 0);
        Priv_ReadDOEu8(0, &h, 1, 0);
        Priv_ReadDOEu8(0, &h, 1, 0);
        Priv_ReadDOEu8(0, &h, 1, 0);
        Priv_ReadDOEu8(0, &h, 1, 0);
        Priv_ReadDOEf32(0, &h, 1, 0);
        Priv_ReadDOEf32(0, &h, 1, 0);
        Priv_ReadDOEf32(0, &h, 1, 0);
        Priv_ReadDOEf32(0, &h, 1, 0);
        Priv_ReadDOEf32(0, &h, 1, 0);
        Priv_ReadDOEf32(0, &h, 1, 0);
        Priv_ReadDOEf32(0, &h, 1, 0);
        Priv_ReadDOEf32(0, &h, 1, 0);
        if (tag != 0) Priv_ReadDOEi32(0, &h, 1, 0);
        fn_801B9B38(self, rec);
    } else {
        Priv_ReadDOEi32(0, &h, 1, 0);
        Priv_ReadDOEf32(0, &h, 1, 0);
        Priv_ReadDOEf32(0, &h, 1, 0);
        Priv_ReadDOEf32(0, &h, 1, 0);
        Priv_ReadDOEf32(0, &h, 1, 0);
        Priv_ReadDOEf32(0, &h, 1, 0);
        Priv_ReadDOEf32(0, &h, 1, 0);
        Priv_ReadDOEf32(0, &h, 1, 0);
        Priv_ReadDOEf32(0, &h, 1, 0);
        Priv_ReadDOEf32(0, &h, 1, 0);
        Priv_ReadDOEf32(0, &h, 1, 0);
        Priv_ReadDOEf32(0, &h, 1, 0);
        Priv_ReadDOEu8(0, &h, 1, 0);
        Priv_ReadDOEu8(0, &h, 1, 0);
        Priv_ReadDOEu8(0, &h, 1, 0);
        Priv_ReadDOEu8(0, &h, 1, 0);
        Priv_ReadDOEu8(0, &h, 1, 0);
        Priv_ReadDOEu8(0, &h, 1, 0);
        Priv_ReadDOEu8(0, &h, 1, 0);
        Priv_ReadDOEf32(0, &h, 1, 0);
    }
    return h;
}

extern "C" void fn_801BA0D4(char* p) {
    *(long*)p = 0;
    *(float*)(p + 0x10) = 0.0f;
    *(float*)(p + 0x14) = 0.0f;
    *(float*)(p + 0x18) = 0.0f;
    *(float*)(p + 0x1C) = 0.0f;
    *(float*)(p + 0x20) = 0.0f;
    *(float*)(p + 0x24) = 0.0f;
    *(float*)(p + 0x28) = 0.0f;
    *(float*)(p + 0x2C) = 0.0f;
    *(float*)(p + 0x30) = 0.0f;
    *(float*)(p + 0x34) = 0.0f;
    *(float*)(p + 0x38) = 0.0f;
    *(unsigned char*)(p + 4) = 0;
    *(unsigned char*)(p + 5) = 0;
    *(unsigned char*)(p + 6) = 0;
    *(unsigned char*)(p + 7) = 0;
    *(unsigned char*)(p + 8) = 0;
    *(unsigned char*)(p + 9) = 0;
    *(unsigned char*)(p + 0xA) = 0;
    *(float*)(p + 0xC) = 0.0f;
}

// Defaults for a 0x4C-byte sub-object.
extern "C" void fn_801BA130(char* p) {
    *(float*)(p + 4) = 0.0f;
    *(float*)(p + 8) = -100.0f;
    *(float*)(p + 0xC) = 8.402f;
    *(float*)(p + 0x10) = 0.6f;
    *(float*)(p + 0x14) = -600.0f;
    *(float*)(p + 0x18) = 0.102f;
    *(float*)(p + 0x1C) = -600.0f;
    *(float*)(p + 0x20) = 0.0602f;
    *(float*)(p + 0x24) = 98.0f;
    *(float*)(p + 0x28) = 97.0f;
    *(float*)(p + 0x2C) = 5000.0f;
    *(long*)(p + 0x30) = -1;
    *(float*)(p + 0x34) = 20.0f;
    *(long*)(p + 0x38) = 0;
    *(long*)(p + 0x3C) = 0;
    *(float*)(p + 0x40) = 0.05f;
    *(float*)(p + 0x44) = 100.0f;
    *(float*)(p + 0x48) = 0.0f;
}
