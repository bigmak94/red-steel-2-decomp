// SLib aux effects (sound library): SLib_aux_nofx dtor, SLib_aux_pitchshifter and SLib_aux_ringmodulator
// (type_supported loaders, ctors, dtors, vtable slot stubs and the chunk-load dispatch loops), packet D0318.
// Layouts: aux object = vptr +0, type id long +4, type_supported<T> sub-object at +0x10, pitchshifter float at +0x20,
// ringmodulator sub-object at +0x20. Vtable calls go through the object vptr; slot 0x24 = SetSendVol(long).
#include "LyN/lyn.h"

struct SLib_bridge { struct LOA { struct tt_File; }; };

// 0xEA51 chunk record of the ringmodulator (the compiler drops every dead record store except the float stores).
struct SLib_ringmod_eax_data { long w0; float f4, f8; long wC; };

struct SLib_aux { char p0[4]; long f4; char p8[0x20]; };
struct SLib_aux_pitchshifter_eax;
struct SLib_aux_ringmodulator_eax;
struct SLib_aux_ringmodulator_ps3;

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

// Priv_ReadDOE*: a null output pointer skips the value.
void Priv_ReadDOEi32(unsigned long* out, void** h, unsigned char c, const char* s);
void Priv_ReadDOEf32(float* out, void** h, unsigned char c, const char* s);

extern "C" void fn_801B7D5C(void* self);
extern "C" void fn_801B7D80(void* self, int flag);
extern "C" void fn_801B7E9C(void* self, const void* o);
extern "C" void* fn_801B7DE4(void* self, void* h);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" unsigned long fn_8002CCDC(void** h, long a, long b, long c);
extern "C" long fn_8002CD98(void** h, long a, long b);
extern "C" float fn_8002CE54(void** h, long a, long b);
extern "C" void fn_8002DD9C(unsigned long* dst, void** cur, unsigned char mode, const char* name);
extern char lbl_804A807C[0x480];
extern char lbl_8044FB80[0x38];
extern char lbl_8044FBB8[0x38];

// SLib_aux_nofx::SetDefault: empty (blr) in the target.
extern "C" void fn_801D5E6C(void* self) {}

// SLib_aux_nofx deleting destructor: base dtor, then heap free when flag > 0.
extern "C" char* __dt__13SLib_aux_nofxFv(char* self, short flag) {
    if (self) {
        fn_801B7D80(self, 0);
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// SLib_aux_type_supported<SLib_aux_pitchshifter_eax>::b_Load: handle at the tag stream, three int reads, a 4th when the first tag is set.
template <> void* SLib_aux_type_supported<SLib_aux_pitchshifter_eax>::b_Load(SLib_bridge::LOA::tt_File& f) {
    void* h = &f;
    unsigned long n = fn_8002CCDC(&h, 2, 0, 0);
    Priv_ReadDOEi32(0, &h, 1, 0);
    Priv_ReadDOEi32(0, &h, 1, 0);
    if (n) Priv_ReadDOEi32(0, &h, 1, 0);
    return h;
}

template <> void SLib_aux_type_supported<SLib_aux_pitchshifter_eax>::Zero() {
    char* p = (char*)this;
    *(long*)(p + 4) = 0;
    *(long*)(p + 8) = 0;
    *(long*)p = 0;
}

// SLib_aux_pitchshifter constructor: base ctor, vtable, sub-object zero, float 0 at +0x20, type id 11.
extern "C" char* __ct__21SLib_aux_pitchshifterFv(char* self) {
    fn_801B7D5C(self);
    *(void**)self = lbl_8044FB80;
    ((SLib_aux_type_supported<SLib_aux_pitchshifter_eax>*)(self + 0x10))->Zero();
    *(float*)(self + 0x20) = 0.0f;
    *(long*)(self + 0x1C) = 0;
    *(long*)(self + 4) = 11;
    return self;
}

// Chunk-load loop of SLib_aux_pitchshifter (vtable-driven): codes 0xEA51..0xEA55, -1 ends the stream.
extern "C" void* fn_801D5FC4(char* self, void* hv) {
    void* t;
    void* h = hv;
    unsigned long code;
    do {
        code = fn_8002CCDC(&h, 2, 0, 0);
        if (code == 0xEA51) {
            fn_8002CD98(&h, 2, 0);
            fn_8002CD98(&h, 2, 0);
            fn_8002CD98(&h, 2, 0);
        } else if (code == 0xEA52) {
            h = fn_801B7DE4(self, h);
        } else if (code == 0xEA54) {
            long v = fn_8002CD98(&h, 2, 0);
            ((SLib_aux_vt*)self)->SetSendVol(v);
        } else if (code == 0xEA53) {
            h = ((SLib_aux_type_supported<SLib_aux_pitchshifter_eax>*)(self + 0x10))->b_Load(*(SLib_bridge::LOA::tt_File*)h);
        } else if (code == 0xEA55) {
            t = h;
            fn_8002CCDC(&t, 2, 0, 0);
            Priv_ReadDOEf32(0, &t, 1, 0);
            Priv_ReadDOEi32(0, &t, 1, 0);
            h = t;
        }
    } while (code != 0xFFFFFFFF);
    return h;
}

extern "C" void fn_801D6114(void* self) {}

extern "C" void fn_801D6118(void* self, const void* o) { fn_801B7E9C(self, o); }

// SLib_aux_pitchshifter::b_IsEqual: the type id is the only field compared. Returns int (same r3 ABI; the
// bool form adds subic/subfe); the mangled name does not carry the return type.
class SLib_aux_pitchshifter {
public:
    int b_IsEqual(const SLib_aux* o) const;
};

int SLib_aux_pitchshifter::b_IsEqual(const SLib_aux* o) const {
    long d = ((const SLib_aux*)this)->f4 - o->f4;
    long s = (d | -d) >> 31;
    return ~s & 1;
}

extern "C" void fn_801D6140(void* self) {}

extern "C" long fn_801D6144(void* self) { return 0; }

extern "C" void fn_801D614C(void* self, long v) {}

extern "C" void* fn_801D6150(void* self) { return 0; }

extern "C" void fn_801D6158(void* self) {}

// Deleting destructor of SLib_aux_pitchshifter (same body as the nofx one).
extern "C" char* fn_801D615C(char* self, short flag) {
    if (self) {
        fn_801B7D80(self, 0);
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// SLib_aux_type_supported<SLib_aux_ringmodulator_eax>::b_Load: same shape as the pitchshifter one, with two float reads.
template <> void* SLib_aux_type_supported<SLib_aux_ringmodulator_eax>::b_Load(SLib_bridge::LOA::tt_File& f) {
    void* h = &f;
    unsigned long n = fn_8002CCDC(&h, 2, 0, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    fn_8002DD9C(0, &h, 1, 0);
    if (n) Priv_ReadDOEi32(0, &h, 1, 0);
    return h;
}

extern "C" void fn_801D6254(char* self) {
    *(float*)(self + 4) = 0.0f;
    *(float*)(self + 8) = 0.0f;
    *(long*)(self + 0xC) = 0;
    *(long*)self = 0;
}

extern "C" void* fn_801D6270(void* self, void* hv) {
    void* h = hv;
    fn_8002CCDC(&h, 2, 0, 0);
    Priv_ReadDOEi32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    return h;
}

template <> void SLib_aux_type_supported<SLib_aux_ringmodulator_ps3>::Zero() {
    *(float*)((char*)this + 4) = 0.0f;
    *(float*)((char*)this + 8) = 0.0f;
    *(long*)this = 0;
}

// SLib_aux_ringmodulator constructor: base ctor, vtable, two sub-objects reset, type id 12.
extern "C" char* __ct__22SLib_aux_ringmodulatorFv(char* self) {
    fn_801B7D5C(self);
    *(void**)self = lbl_8044FBB8;
    fn_801D6254(self + 0x10);
    ((SLib_aux_type_supported<SLib_aux_ringmodulator_ps3>*)(self + 0x20))->Zero();
    *(long*)(self + 4) = 12;
    return self;
}

// Chunk-load loop of SLib_aux_ringmodulator (vtable-driven): same codes as the pitchshifter loop, other order of tests.
extern "C" void* fn_801D6350(char* self, void* hv) {
    void* h = hv;
    unsigned long code;
    SLib_ringmod_eax_data p, q;
    do {
        code = fn_8002CCDC(&h, 2, 0, 0);
        if (code == 0xEA51) {
            fn_8002CD98(&h, 2, 0);
            p.f4 = fn_8002CE54(&h, 2, 0);
            q.f8 = fn_8002CE54(&h, 2, 0);
            fn_8002CCDC(&h, 2, 0, 0);
        } else if (code == 0xEA52) {
            h = fn_801B7DE4(self, h);
        } else if (code == 0xEA53) {
            h = ((SLib_aux_type_supported<SLib_aux_ringmodulator_eax>*)(self + 0x10))->b_Load(*(SLib_bridge::LOA::tt_File*)h);
        } else if (code == 0xEA54) {
            long v = fn_8002CD98(&h, 2, 0);
            ((SLib_aux_vt*)self)->SetSendVol(v);
        } else if (code == 0xEA55) {
            h = fn_801D6270(self + 0x20, h);
        }
    } while (code != 0xFFFFFFFF);
    return h;
}

extern "C" void fn_801D6480(void* self) {}

extern "C" void fn_801D6484(void* self, const void* o) { fn_801B7E9C(self, o); }

// SLib_aux_ringmodulator::b_IsEqual: the type id is the only field compared.
class SLib_aux_ringmodulator {
public:
    int b_IsEqual(const SLib_aux* o) const;
};

int SLib_aux_ringmodulator::b_IsEqual(const SLib_aux* o) const {
    long d = ((const SLib_aux*)this)->f4 - o->f4;
    long s = (d | -d) >> 31;
    return ~s & 1;
}

extern "C" void fn_801D64AC(void* self) {}
