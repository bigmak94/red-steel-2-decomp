// SLib aux reverb and aux send (sound library), packet D0262, main.dol 0x801BA1B8-0x801BB39C.
// SLib_aux_reverb: vtable +0, type id +4, reverb_wii sub-object +0x84 (0x2C), sub-objects +0xB0 (0x3C) and +0xEC (0x4C).
// SLib_aux_send: flags +0, level +4, MTH curve +8 (0xC bytes per entry in the send table of math_801C9374).
#include "LyN/lyn.h"

struct MTH_tt_Curve;
struct LOA_tt_Ref;

struct SLib_aux { char p0[4]; long f4; char p8[0x20]; };

struct SLib_aux_reverb_wii { long w0; long w4; float f8; float fC; long w10; float f14; float f18; float f1C; float f20; float f24; float f28; };

struct SLib_aux_reverb_ps3 {
    long w00;
    float f04; float f08; float f0C; float f10; float f14; float f18; float f1C; float f20; float f24; float f28; float f2C;
    long w30;
    float f34;
    long w38;
    long w3C;
    float f40; float f44; float f48;
};

struct SLib_aux_reverb_xaudio2 {
    long w00;
    unsigned char b04, b05, b06, b07, b08, b09, b0A;
    float fC;
    float f10; float f14; float f18; float f1C; float f20; float f24; float f28; float f2C; float f30; float f34; float f38;
};

// Reverb record as read from the stream (0x74 bytes); unsigned fields are converted with U2F_BUF in the ps3/xaudio2 converters.
struct SLib_aux_reverb_eax {
    long f00;
    long f04;
    float f08; float f0C;
    unsigned long f10; unsigned long f14; unsigned long f18;
    float f1C; float f20; float f24;
    unsigned long f28;
    float f2C; float f30; float f34; float f38;
    unsigned long f3C;
    float f40; float f44; float f48; float f4C; float f50; float f54; float f58; float f5C; float f60; float f64; float f68; float f6C;
    unsigned long f70;
};

struct SLib_curve_range_ { float lo; float hi; };

struct SLib { static float fGetfVolFromiVol(long v); };

template <class T> class SLib_aux_type_supported {
public:
    void Zero();
    void SetDefault();
    void Copy(const T* o);
    bool b_IsEqual(const T* o) const;
};

class SLib_aux_reverb {
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7(long v);      // vtable +0x24
    void Copy(const SLib_aux* o);
    void MixCopy(float a, const SLib_aux& x, float b, const SLib_aux& y);
    long b_IsEqual(const SLib_aux* o) const;
    static void Convert(SLib_aux_reverb_wii* out, const SLib_aux_reverb_eax* in);
    static void Convert(SLib_aux_reverb_ps3* out, const SLib_aux_reverb_eax* in);
    static void Convert(SLib_aux_reverb_xaudio2* out, const SLib_aux_reverb_eax* in);
};

class SLib_aux_send {
public:
    void DestroyContent();
    void Clear();
    void Copy(const SLib_aux_send* src);
    long i_GetLevel(float f) const;
    void* po_Duplicate() const;
    unsigned long u_GetRAMSize(unsigned long b) const;
    long flags;            // +0
    long level;            // +4
    MTH_tt_Curve* curve;   // +8
};

extern char lbl_8044F148[];                // SLib_aux_reverb vtable
extern char lbl_804A807C[0x480];           // engine heap
extern long lbl_8054DD80;                  // global passed to the curve loader

void Priv_ReadDOEi32(unsigned long* out, void** h, unsigned char c, const char* s);
void Priv_ReadDOEf32(float* out, void** h, unsigned char c, const char* s);
extern "C" long fn_8002CCDC(void** h, long a, long b, long c);
extern "C" long fn_8002CD98(void** h, long a, long b);
extern "C" float fn_8002CE54(void** h, long a, long b);
extern "C" void fn_801B7D5C(void* self);
extern "C" void fn_801B7D80(void* self, int flag);
extern "C" void fn_801B7E9C(const void* self, const void* o);
extern "C" void fn_801B9464(void* self, float a, float b, const void* x, const void* y);
extern "C" void* fn_801B7DE4(void* self, void* h);
extern "C" void* fn_801B9828(void* self, void* h);
extern "C" void* fn_801B9330(void* self, void* h);
extern "C" void* fn_801B9D24(void* self, void* h);
extern "C" void* fn_801BA1B8(char* self, void* hv);
extern "C" void fn_801BA130(char* self, void* out);
extern "C" void fn_801B9AB8(char* p);
extern "C" void fn_801BA0D4(char* p);
extern "C" void fn_801BA48C(char* p);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" unsigned long* fn_802CC540(long key);
extern "C" unsigned long fn_801D3548(const void* c, long n);
extern "C" void fn_800312A4(long id, void* slot, void (*cb)(), long a, long b);
extern "C" void LOA_AddRefToAddress__FPvl(void* p, long n);
void MTH_CurveDestroyFile(MTH_tt_Curve* c);
float MTH_f32_CurveInterpolate(const MTH_tt_Curve* c, float t);
void MTH_p_Callback_CurveLoad(LOA_tt_Ref* r);

// u32 -> float through the 2^52 + 2^31 magic double (lbl_8054F068): buf is a 2-word stack double with the hi word preset.
#define U2F_BUF(buf, v) ((buf)[1] = (unsigned long)(v) ^ 0x80000000, U2F_CONV_((double*)(buf)))
static inline float U2F_CONV_(double* p) { double k = 4503601774854144.0; return (float)(*p - k); }

static inline SLib_aux_type_supported<SLib_aux_reverb_wii>* WiiSub(void* p) {
    return (SLib_aux_type_supported<SLib_aux_reverb_wii>*)((char*)p + 0x84);
}

// Load of the 0x4C-byte sub-object at +0xEC: tag, version gates the reads; the defaults come from fn_801BA130.
extern "C" void* fn_801BA1B8(char* self, void* hv) {
    void* h = hv;
    unsigned long ver = fn_8002CCDC(&h, 2, 0, 0);
    if (ver >= 2) {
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
        Priv_ReadDOEi32(0, &h, 1, 0);
        Priv_ReadDOEf32(0, &h, 1, 0);
        Priv_ReadDOEi32(0, &h, 1, 0);
        Priv_ReadDOEi32(0, &h, 1, 0);
        Priv_ReadDOEf32(0, &h, 1, 0);
        Priv_ReadDOEf32(0, &h, 1, 0);
        Priv_ReadDOEf32(0, &h, 1, 0);
    } else {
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
        char tmp[0x2C];
        fn_801BA130(self, tmp);
        if (ver >= 1) Priv_ReadDOEi32(0, &h, 1, 0);
    }
    return h;
}

// Resets the 0x4C-byte sub-object: floats to 0.0f, the ints at +0x0, +0x30, +0x38, +0x3C to 0.
extern "C" void fn_801BA48C(char* p) {
    *(float*)(p + 0x4) = 0.0f;
    *(float*)(p + 0x8) = 0.0f;
    *(float*)(p + 0xC) = 0.0f;
    *(float*)(p + 0x10) = 0.0f;
    *(float*)(p + 0x14) = 0.0f;
    *(float*)(p + 0x18) = 0.0f;
    *(float*)(p + 0x1C) = 0.0f;
    *(float*)(p + 0x20) = 0.0f;
    *(float*)(p + 0x24) = 0.0f;
    *(float*)(p + 0x28) = 0.0f;
    *(float*)(p + 0x2C) = 0.0f;
    *(long*)(p + 0x30) = 0;
    *(float*)(p + 0x34) = 0.0f;
    *(long*)(p + 0x38) = 0;
    *(long*)(p + 0x3C) = 0;
    *(float*)(p + 0x40) = 0.0f;
    *(float*)(p + 0x44) = 0.0f;
    *(float*)(p + 0x48) = 0.0f;
    *(long*)(p + 0x0) = 0;
}

// SLib_aux_reverb constructor: base ctor, vtable, sub-objects zeroed/defaulted, type id 1.
extern "C" void* fn_801BA4E4(char* self) {
    fn_801B7D5C(self);
    *(void**)self = lbl_8044F148;
    fn_801B9AB8(self + 0x10);
    ((SLib_aux_type_supported<SLib_aux_reverb_wii>*)(self + 0x84))->Zero();
    fn_801BA0D4(self + 0xB0);
    fn_801BA48C(self + 0xEC);
    *(long*)(self + 0x4) = 1;
    ((SLib_aux_type_supported<SLib_aux_reverb_wii>*)(self + 0x84))->Zero();
    return self;
}

// Load of a reverb record: the tag selects one of eight chunks (0xEA50..0xEA57) until the terminator -1.
extern "C" void* fn_801BA550(char* self, void* hv) {
    void* h = hv;
    long tag;
    do {
        tag = fn_8002CCDC(&h, 2, 0, 0);
        switch (tag) {
        case 0xEA50: {
            SLib_aux_reverb_eax r;
            r.f00 = fn_8002CD98(&h, 2, 0);
            fn_8002CCDC(&h, 2, 0, 0);
            fn_8002CE54(&h, 2, 0);
            r.f04 = fn_8002CCDC(&h, 2, 0, 0);
            r.f08 = fn_8002CE54(&h, 2, 0);
            r.f0C = fn_8002CE54(&h, 2, 0);
            r.f10 = fn_8002CD98(&h, 2, 0);
            r.f14 = fn_8002CD98(&h, 2, 0);
            r.f18 = fn_8002CD98(&h, 2, 0);
            r.f1C = fn_8002CE54(&h, 2, 0);
            r.f20 = fn_8002CE54(&h, 2, 0);
            r.f24 = fn_8002CE54(&h, 2, 0);
            r.f28 = fn_8002CD98(&h, 2, 0);
            r.f2C = fn_8002CE54(&h, 2, 0);
            r.f30 = fn_8002CE54(&h, 2, 0);
            r.f34 = fn_8002CE54(&h, 2, 0);
            r.f38 = fn_8002CE54(&h, 2, 0);
            r.f3C = fn_8002CD98(&h, 2, 0);
            r.f40 = fn_8002CE54(&h, 2, 0);
            r.f44 = fn_8002CE54(&h, 2, 0);
            r.f48 = fn_8002CE54(&h, 2, 0);
            r.f4C = fn_8002CE54(&h, 2, 0);
            r.f50 = fn_8002CE54(&h, 2, 0);
            r.f54 = fn_8002CE54(&h, 2, 0);
            r.f58 = fn_8002CE54(&h, 2, 0);
            r.f5C = fn_8002CE54(&h, 2, 0);
            r.f60 = fn_8002CE54(&h, 2, 0);
            r.f64 = fn_8002CE54(&h, 2, 0);
            r.f68 = fn_8002CE54(&h, 2, 0);
            r.f6C = fn_8002CE54(&h, 2, 0);
            r.f70 = fn_8002CCDC(&h, 2, 0, 0);
            SLib_aux_reverb::Convert((SLib_aux_reverb_wii*)(self + 0x84), &r);
            SLib_aux_reverb::Convert((SLib_aux_reverb_ps3*)0, &r);
            SLib_aux_reverb::Convert((SLib_aux_reverb_xaudio2*)0, &r);
            break;
        }
        case 0xEA51: {
            SLib_aux_reverb_eax r;
            r.f00 = fn_8002CD98(&h, 2, 0);
            r.f04 = fn_8002CCDC(&h, 2, 0, 0);
            r.f08 = fn_8002CE54(&h, 2, 0);
            r.f0C = fn_8002CE54(&h, 2, 0);
            r.f10 = fn_8002CD98(&h, 2, 0);
            r.f14 = fn_8002CD98(&h, 2, 0);
            r.f18 = fn_8002CD98(&h, 2, 0);
            r.f1C = fn_8002CE54(&h, 2, 0);
            r.f20 = fn_8002CE54(&h, 2, 0);
            r.f24 = fn_8002CE54(&h, 2, 0);
            r.f28 = fn_8002CD98(&h, 2, 0);
            r.f2C = fn_8002CE54(&h, 2, 0);
            r.f30 = fn_8002CE54(&h, 2, 0);
            r.f34 = fn_8002CE54(&h, 2, 0);
            r.f38 = fn_8002CE54(&h, 2, 0);
            r.f3C = fn_8002CD98(&h, 2, 0);
            r.f40 = fn_8002CE54(&h, 2, 0);
            r.f44 = fn_8002CE54(&h, 2, 0);
            r.f48 = fn_8002CE54(&h, 2, 0);
            r.f4C = fn_8002CE54(&h, 2, 0);
            r.f50 = fn_8002CE54(&h, 2, 0);
            r.f54 = fn_8002CE54(&h, 2, 0);
            r.f58 = fn_8002CE54(&h, 2, 0);
            r.f5C = fn_8002CE54(&h, 2, 0);
            r.f60 = fn_8002CE54(&h, 2, 0);
            r.f64 = fn_8002CE54(&h, 2, 0);
            r.f68 = fn_8002CE54(&h, 2, 0);
            r.f6C = fn_8002CE54(&h, 2, 0);
            r.f70 = fn_8002CCDC(&h, 2, 0, 0);
            SLib_aux_reverb::Convert((SLib_aux_reverb_wii*)(self + 0x84), &r);
            SLib_aux_reverb::Convert((SLib_aux_reverb_ps3*)0, &r);
            SLib_aux_reverb::Convert((SLib_aux_reverb_xaudio2*)0, &r);
            break;
        }
        case 0xEA52:
            h = fn_801B7DE4(self, h);
            break;
        case 0xEA53:
            h = fn_801B9828(self + 0x10, h);
            break;
        case 0xEA54:
            h = fn_801B9330(WiiSub(self), h);
            break;
        case 0xEA55:
            h = fn_801B9D24(self + 0xB0, h);
            break;
        case 0xEA56:
            h = fn_801BA1B8(self + 0xEC, h);
            break;
        case 0xEA57:
            ((SLib_aux_reverb*)self)->vslot7(fn_8002CD98(&h, 2, 0));
            break;
        }
    } while ((unsigned long)tag != 0xFFFFFFFFUL);
    return h;
}

extern "C" void fn_801BAB64(char* self) { WiiSub(self)->Zero(); }

// Sub-object copy (+0x84) after the base copy.
void SLib_aux_reverb::Copy(const SLib_aux* o) {
    fn_801B7E9C(this, o);
    WiiSub(this)->Copy((const SLib_aux_reverb_wii*)((const char*)o + 0x84));
}

void SLib_aux_reverb::MixCopy(float a, const SLib_aux& x, float b, const SLib_aux& y) {
    fn_801B9464((char*)this + 0x84, a, b, (const char*)&x + 0x84, (const char*)&y + 0x84);
}

long SLib_aux_reverb::b_IsEqual(const SLib_aux* o) const {
    long d = ((const SLib_aux*)this)->f4 - o->f4;
    long b = (long)((const SLib_aux_type_supported<SLib_aux_reverb_wii>*)((const char*)this + 0x84))
                 ->b_IsEqual((const SLib_aux_reverb_wii*)((const char*)o + 0x84)) & 1;
    long m = (b | -b) >> 31;
    long r = d | ~m;
    long t = (r | -r) >> 31;
    return (~t) & 1;
}

// Converts the reverb record to the Wii layout (the 0x2C-byte output); the fGetfVol curves use 0.5 and 0.6 constants.
void SLib_aux_reverb::Convert(SLib_aux_reverb_wii* out, const SLib_aux_reverb_eax* in) {
    if (out) {
        out->w0 = in->f00;
        out->w4 = 3;
        out->f8 = 0.3f;
        out->fC = in->f2C;
        out->w10 = 3;
        out->f14 = in->f1C;
        out->f18 = 0.65f;
        out->f1C = 0.5f * SLib::fGetfVolFromiVol(in->f14);
        out->f20 = 0.6f;
        out->f24 = SLib::fGetfVolFromiVol(in->f28);
        out->f28 = 0.5f * SLib::fGetfVolFromiVol(in->f10);
    }
}

// NONMATCHING: 84% logic exact; target rounds the magic-double subtract with fsubs, this compiles fsub + frsp (4 conversions)
void SLib_aux_reverb::Convert(SLib_aux_reverb_ps3* out, const SLib_aux_reverb_eax* in) {
    unsigned long a[2];
    unsigned long b[2];
    a[0] = 0x43300000;
    b[0] = 0x43300000;
    if (out) {
        out->w00 = in->f00;
        out->f04 = U2F_BUF(a, in->f10);
        out->f08 = U2F_BUF(b, in->f14);
        out->f0C = in->f1C;
        out->f10 = in->f20;
        out->f14 = U2F_BUF(a, in->f28);
        out->f18 = in->f2C;
        out->f1C = U2F_BUF(b, in->f3C);
        out->f20 = in->f40;
        out->f24 = in->f0C;
        out->f28 = SLib::fGetfVolFromiVol(in->f14);
        out->f2C = in->f64;
        out->w30 = -1;
        out->f34 = 20.0f;
        out->w38 = 0;
        out->w3C = 0;
        out->f40 = 0.05f;
        out->f44 = in->f68;
        out->f48 = U2F_BUF(a, in->f18);
    }
}

// NONMATCHING: 86% logic exact; fsubs vs fsub+frsp in the magic-double conversion (5 conversions, as ps3), and the float store order differs
void SLib_aux_reverb::Convert(SLib_aux_reverb_xaudio2* out, const SLib_aux_reverb_eax* in) {
    unsigned long a[2];
    unsigned long b[2];
    a[0] = 0x43300000;
    b[0] = 0x43300000;
    if (out) {
        out->w00 = in->f00;
        out->f10 = U2F_BUF(a, in->f10);
        out->f14 = U2F_BUF(b, in->f14);
        out->f18 = in->f1C;
        out->f1C = in->f20;
        out->f20 = U2F_BUF(a, in->f28);
        out->f24 = in->f2C;
        out->f28 = U2F_BUF(b, in->f3C);
        out->f2C = in->f40;
        out->f30 = in->f0C;
        out->f34 = SLib::fGetfVolFromiVol(in->f14);
        out->f38 = in->f64;
        out->b04 = 5;
        out->b05 = 6;
        out->b06 = 6;
        out->b07 = 0x1B;
        out->b08 = 0x1B;
        out->fC = 100.0f;
        out->b09 = 4;
        out->b0A = 6;
    }
}

extern "C" long fn_801BAF2C(char* self) { return *(long*)(self + 0x84); }

extern "C" void fn_801BAF34(char* self, long v) { *(long*)(self + 0x84) = v; }

extern "C" void* fn_801BAF3C(char* self) { return self + 0x84; }

extern "C" void fn_801BAF44(char* self) { WiiSub(self)->SetDefault(); }

// Deleting destructor of SLib_aux_reverb: base dtor, then heap free when flag > 0.
extern "C" char* fn_801BAF4C(char* self, short flag) {
    if (self) {
        fn_801B7D80(self, 0);
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

extern "C" void* __ct__13SLib_aux_sendFv(void* self) {
    SLib_aux_send* s = (SLib_aux_send*)self;
    s->flags = 0;
    s->level = 0;
    s->curve = 0;
    return self;
}

extern "C" void* __dt__13SLib_aux_sendFv(void* self, short flag) {
    if (self) {
        ((SLib_aux_send*)self)->DestroyContent();
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

void SLib_aux_send::DestroyContent() {
    if (curve != 0) MTH_CurveDestroyFile(curve);
    curve = 0;
}

// Load of the send record: flags word, level, curve (loaded through the curve callback when present).
extern "C" void* fn_801BB058(char* self, void* hv) {
    void* h = hv;
    unsigned long ver = fn_8002CCDC(&h, 2, 0, 0);
    long t = fn_8002CCDC(&h, 2, 0, 0);
    *(long*)self = t;
    if (ver == 0) {
        long v = 0;
        if (t & 2) v |= 1;
        if (t & 0x20) v |= 2;
        *(long*)self = v;
    }
    *(long*)(self + 4) = fn_8002CD98(&h, 2, 0);
    if (ver < 2) fn_8002CD98(&h, 2, 0);
    *(long*)self = *(long*)self & 0xFFFFFFFB;
    long c = fn_8002CCDC(&h, 2, 0, 0);
    if (c != 0) {
        *(long*)self = *(long*)self | 4;
        fn_800312A4(c, self + 8, (void (*)())MTH_p_Callback_CurveLoad, lbl_8054DD80, 0);
    }
    if (ver < 2) fn_8002CCDC(&h, 2, 0, 0);
    return h;
}

// Level at f: clamped to the curve's [lo, hi] range, then interpolated; the plain level when the curve is off.
long SLib_aux_send::i_GetLevel(float f) const {
    if (curve != 0 && (flags & 4) != 0) {
        const SLib_curve_range_* r = (const SLib_curve_range_*)curve;
        float lo = r->lo;
        float hi = r->hi;
        if (f < lo) f = lo;
        else if (f > hi) f = hi;
        return (long)(100.0f * MTH_f32_CurveInterpolate(curve, f) + 0.5f);
    }
    return level;
}

void SLib_aux_send::Copy(const SLib_aux_send* src) {
    MTH_tt_Curve* old = curve;
    flags = src->flags;
    level = src->level;
    if (old != src->curve) {
        if (old != 0) MTH_CurveDestroyFile(old);
        if (src->curve != 0) LOA_AddRefToAddress__FPvl(src->curve, 1);
        curve = src->curve;
    }
}

// Duplicates the send into a new heap block (size and flags from the table selected by fn_802CC540).
void* SLib_aux_send::po_Duplicate() const {
    unsigned long* t = fn_802CC540(0);
    char* base = lbl_804A807C;
    long k = t != 0 ? ((long*)t)[*(long*)(base + 0x388)] : 0;
    void* p = fn_800400DC(base, 0xc, (void*)*(unsigned long*)(base + k * 0x2C + 0x3C));
    if (p != 0) p = __ct__13SLib_aux_sendFv(p);
    ((SLib_aux_send*)p)->Copy(this);
    return p;
}

void SLib_aux_send::Clear() {
    MTH_tt_Curve* c = curve;
    flags = 0;
    level = 0;
    if (c != 0) MTH_CurveDestroyFile(c);
    curve = 0;
}

// Heap size of the send: 0xC plus the curve's size when a curve is attached and the flag is set.
unsigned long SLib_aux_send::u_GetRAMSize(unsigned long b) const {
    unsigned long r = 0xC;
    if (b != 0 && curve != 0) r = fn_801D3548(curve, 1) + 0xC;
    return r;
}
