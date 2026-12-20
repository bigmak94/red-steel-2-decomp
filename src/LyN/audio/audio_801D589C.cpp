// SLib aux effects (sound library): SLib_aux_flanger (type_supported zero/loader, ctor, chunk-load loop, b_IsEqual and
// the trivial vtable slots), SLib_aux_freqshifter (dtor, loader, zero, ctor, chunk-load loop, b_IsEqual) and the
// SLib_aux_nofx stubs, engine 0x801D589C-0x801D5E6C (packet D0317).
// Layouts: aux object = vptr +0, type id long +4, type_supported<T> sub-object at +0x10 (flanger eax / freqshifter eax),
// flanger xaudio2 sub-object at +0x2C. Slot 0x24 of the vtable = SetSendVol(long).
#include "LyN/lyn.h"

struct SLib_bridge { struct LOA { struct tt_File; }; };

// 0xEA51 chunk records (the compiler drops every dead record store except the float stores, but keeps their stack slots).
struct SLib_flanger_eax_data { long w0, w4, w8; float f0, f1, f2, f3; };
struct SLib_freqshifter_eax_data { long w0; float f4; long w8, wC; };

struct SLib_aux { char p0[4]; long f4; char p8[0x20]; };
struct SLib_aux_flanger_eax;
struct SLib_aux_flanger_xaudio2;
struct SLib_aux_freqshifter_eax;

template <class T> class SLib_aux_type_supported {
public:
    void Zero();
    void* b_Load(SLib_bridge::LOA::tt_File& f);
};

// Vtable view of the aux objects: virtual index k sits at 8 + 4k, so SetSendVol(long) (offset 0x24) is index 7.
class SLib_aux_vt {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void SetSendVol(long v);
};

void Priv_ReadDOEi32(unsigned long* out, void** h, unsigned char c, const char* s);
void Priv_ReadDOEf32(float* out, void** h, unsigned char c, const char* s);

extern "C" void fn_801D589C(char* self);
template <> void SLib_aux_type_supported<SLib_aux_flanger_xaudio2>::Zero();
template <> void SLib_aux_type_supported<SLib_aux_freqshifter_eax>::Zero();

extern "C" void fn_801B7D5C(void* self);
extern "C" void fn_801B7D80(void* self, int flag);
extern "C" void fn_801B7E9C(void* self, const void* o);
extern "C" void* fn_801B7DE4(void* self, void* h);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" unsigned long fn_8002CCDC(void** h, long a, long b, long c);
extern "C" long fn_8002CD98(void** h, long a, long b);
extern "C" float fn_8002CE54(void** h, long a, long b);
extern "C" void fn_8002DD9C(void* dst, void** cur, unsigned char mode, const char* name);
extern char lbl_804A807C[0x480];
extern char lbl_8044FB10[0x38];
extern char __vt__13SLib_aux_nofx[0x38];

// Chunk loader (out of line, non-template): fixed record of three reads, a float, then an int.
extern "C" void* fn_801D58C4(void* self, void* hv) {
    void* h = hv;
    fn_8002CCDC(&h, 2, 0, 0);
    fn_8002DD9C(0, &h, 1, 0);
    Priv_ReadDOEi32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEi32(0, &h, 1, 0);
    return h;
}

// SLib_aux_flanger constructor: base ctor, vtable, the two parameter blocks zeroed, type id 8.
// Zero_eax and Zero_xaudio2 are defined after this function (out of line, as the target calls them).
extern "C" char* __ct__16SLib_aux_flangerFv(char* self) {
    fn_801B7D5C(self);
    *(void**)self = lbl_8044FB10;
    fn_801D589C(self + 0x10);
    ((SLib_aux_type_supported<SLib_aux_flanger_xaudio2>*)(self + 0x2c))->Zero();
    *(long*)(self + 4) = 8;
    return self;
}

// SLib_aux_type_supported<SLib_aux_flanger_eax>::Zero (engine name fn_801D589C): float 0 at +0xC..+0x18.
// Defined after its caller __ct__16SLib_aux_flangerFv so the compiler does not inline it into the ctor.
extern "C" void fn_801D589C(char* self) {
    *(long*)(self + 4) = 0;
    *(long*)(self + 8) = 0;
    *(float*)(self + 0xC) = 0.0f;
    *(float*)(self + 0x10) = 0.0f;
    *(float*)(self + 0x14) = 0.0f;
    *(float*)(self + 0x18) = 0.0f;
    *(long*)self = 0;
}

// SLib_aux_type_supported<SLib_aux_flanger_xaudio2>::Zero: same body as the eax one. Out of line like the eax zero.
template <> void SLib_aux_type_supported<SLib_aux_flanger_xaudio2>::Zero() {
    char* p = (char*)this;
    *(long*)(p + 4) = 0;
    *(long*)(p + 8) = 0;
    *(float*)(p + 0xC) = 0.0f;
    *(float*)(p + 0x10) = 0.0f;
    *(float*)(p + 0x14) = 0.0f;
    *(float*)(p + 0x18) = 0.0f;
    *(long*)p = 0;
}

// Chunk-load loop of SLib_aux_flanger (vtable-driven): codes 0xEA51..0xEA55, -1 ends the stream.
extern "C" void* fn_801D5A04(char* self, void* hv) {
    void* h = hv;
    unsigned long code;
    SLib_flanger_eax_data a, b, c, d;     // four records: the four floats of the 0xEA51 chunk land in different ones
    do {
        code = fn_8002CCDC(&h, 2, 0, 0);
        if (code == 0xEA51) {
            fn_8002CD98(&h, 2, 0);
            fn_8002CCDC(&h, 2, 0, 0);
            fn_8002CD98(&h, 2, 0);
            a.f0 = fn_8002CE54(&h, 2, 0);
            d.f1 = fn_8002CE54(&h, 2, 0);
            c.f2 = fn_8002CE54(&h, 2, 0);
            b.f3 = fn_8002CE54(&h, 2, 0);
        } else if (code == 0xEA52) {
            h = fn_801B7DE4(self, h);
        } else if (code == 0xEA53) {
            h = ((SLib_aux_type_supported<SLib_aux_flanger_eax>*)(self + 0x10))->b_Load(*(SLib_bridge::LOA::tt_File*)h);
        } else if (code == 0xEA54) {
            long v = fn_8002CD98(&h, 2, 0);
            ((SLib_aux_vt*)self)->SetSendVol(v);
        } else if (code == 0xEA55) {
            h = fn_801D58C4(self + 0x2c, h);
        }
    } while (code != 0xFFFFFFFF);
    return h;
}

extern "C" void fn_801D5B6C(void* self) {}

extern "C" void fn_801D5B70(void* self, const void* o) { fn_801B7E9C(self, o); }

// SLib_aux_flanger::b_IsEqual: the type id is the only field compared (same sign-mask form as the pitchshifter one).
class SLib_aux_flanger {
public:
    int b_IsEqual(const SLib_aux* o) const;
};

int SLib_aux_flanger::b_IsEqual(const SLib_aux* o) const {
    long d = ((const SLib_aux*)this)->f4 - o->f4;
    long s = (d | -d) >> 31;
    return ~s & 1;
}

extern "C" void fn_801D5B98(void* self, float a, const void* x, float b, const void* y) {}

extern "C" long fn_801D5B9C(void* self) { return 0; }

extern "C" void fn_801D5BA4(void* self, long v) {}

extern "C" void* fn_801D5BA8(void* self) { return 0; }

extern "C" void fn_801D5BB0(void* self) {}

// Deleting destructor of SLib_aux_freqshifter: base dtor, then heap free when flag > 0.
extern "C" char* __dt__20SLib_aux_freqshifterFv(char* self, short flag) {
    if (self) {
        fn_801B7D80(self, 0);
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// Chunk loader of SLib_aux_type_supported<SLib_aux_freqshifter_eax> (out of line, the freqshifter loop calls it).
extern "C" void* fn_801D5C10(void* self, void* hv) {
    void* h = hv;
    unsigned long n = fn_8002CCDC(&h, 2, 0, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    fn_8002DD9C(0, &h, 1, 0);
    fn_8002DD9C(0, &h, 1, 0);
    if (n) Priv_ReadDOEi32(0, &h, 1, 0);
    return h;
}

// SLib_aux_freqshifter constructor: base ctor, vtable slot = the nofx vtable (as in the target), zeroed block, type id 9.
extern "C" char* __ct__20SLib_aux_freqshifterFv(char* self) {
    fn_801B7D5C(self);
    *(void**)self = __vt__13SLib_aux_nofx;
    ((SLib_aux_type_supported<SLib_aux_freqshifter_eax>*)(self + 0x10))->Zero();
    *(long*)(self + 4) = 9;
    return self;
}

// SLib_aux_type_supported<SLib_aux_freqshifter_eax>::Zero (0x1C bytes): float 0 at +4. Out of line, called by the ctor above.
template <> void SLib_aux_type_supported<SLib_aux_freqshifter_eax>::Zero() {
    char* p = (char*)this;
    *(float*)(p + 4) = 0.0f;
    *(long*)(p + 8) = 0;
    *(long*)(p + 0xC) = 0;
    *(long*)p = 0;
}

// Chunk-load loop of SLib_aux_freqshifter (vtable-driven): codes 0xEA51..0xEA54, -1 ends the stream.
extern "C" void* fn_801D5D14(char* self, void* hv) {
    void* h = hv;
    unsigned long code;
    SLib_freqshifter_eax_data blk;
    do {
        code = fn_8002CCDC(&h, 2, 0, 0);
        if (code == 0xEA51) {
            fn_8002CD98(&h, 2, 0);
            blk.f4 = fn_8002CE54(&h, 2, 0);
            fn_8002CCDC(&h, 2, 0, 0);
            fn_8002CCDC(&h, 2, 0, 0);
        } else if (code == 0xEA52) {
            h = fn_801B7DE4(self, h);
        } else if (code == 0xEA53) {
            h = fn_801D5C10(self + 0x10, h);
        } else if (code == 0xEA54) {
            long v = fn_8002CD98(&h, 2, 0);
            ((SLib_aux_vt*)self)->SetSendVol(v);
        }
    } while (code != 0xFFFFFFFF);
    return h;
}

extern "C" void fn_801D5E28(void* self) {}

extern "C" void fn_801D5E2C(void* self, const void* o) { fn_801B7E9C(self, o); }

// SLib_aux_freqshifter::b_IsEqual: the type id is the only field compared.
class SLib_aux_freqshifter {
public:
    int b_IsEqual(const SLib_aux* o) const;
};

int SLib_aux_freqshifter::b_IsEqual(const SLib_aux* o) const {
    long d = ((const SLib_aux*)this)->f4 - o->f4;
    long s = (d | -d) >> 31;
    return ~s & 1;
}

extern "C" void fn_801D5E54(void* self, float a, const void* x, float b, const void* y) {}

extern "C" long fn_801D5E58(void* self) { return 0; }

extern "C" void fn_801D5E60(void* self, long v) {}

extern "C" void* fn_801D5E64(void* self) { return 0; }
