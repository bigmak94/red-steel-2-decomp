// SLib aux effects (sound library): SLib_aux_echo / SLib_aux_flanger / SLib_aux_equalizer helpers, packet D0200.
// Layouts: SLib_aux has a long at +4 (type id); each effect embeds SLib_aux_type_supported<T> sub-objects at fixed offsets.
#include "LyN/lyn.h"

struct SLib_bridge { struct LOA { struct tt_File; }; };

struct SLib_aux { char p0[4]; long f4; char p8[0x20]; };
struct SLib_aux_echo_wii { long w0; float f4; float f8; float fC; float f10; };
struct SLib_aux_echo_eax { long w0; float f4; char p8[4]; float fC; float f10; };
struct SLib_aux_echo_wii;
struct SLib_aux_equalizer_eax;

template <class T> class SLib_aux_type_supported {
public:
    void Copy(const T* o);
    void MixCopy(float a, const T* x, float b, const T* y);
    bool b_IsEqual(const T* o) const;
    void SetDefault();
    void* b_Load(SLib_bridge::LOA::tt_File& f);
};

// Priv_ReadDOE*: a null output pointer skips the value.
void Priv_ReadDOEi32(unsigned long* out, void** h, unsigned char c, const char* s);
void Priv_ReadDOEf32(float* out, void** h, unsigned char c, const char* s);

extern "C" void fn_801B7D5C(void* self);
extern "C" void fn_801B7D80(void* self, int flag);
extern "C" void* fn_801B7DE4(void* self, void* h);
extern "C" void fn_801B7E9C(void* self, const void* o);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" long fn_8002CCDC(void** h, long a, long b, long c);
extern "C" long fn_8002CD98(void** h, long a, long b);
extern "C" float fn_8002CE54(void** h, long a, long b);
extern "C" void* fn_801B8C40(void* self, void* h);
extern "C" void* fn_801B8E08(void* self, void* h);
extern "C" void fn_801B8C08(char* p);
extern "C" void fn_801B8DB8(char* p);
extern "C" void fn_801B8F44(char* p);
extern char lbl_804A807C[0x480];
extern char lbl_8044F0B8[0x10];

// SLib_aux_echo (D0200).
class SLib_aux_echo {
public:
    void Copy(const SLib_aux* o);
    int b_IsEqual(const SLib_aux* o) const;
    void MixCopy(float a, const SLib_aux& x, float b, const SLib_aux& y);
    static void Convert(SLib_aux_echo_wii* out, const SLib_aux_echo_eax* in);
};

void SLib_aux_echo::Copy(const SLib_aux* o) {
    fn_801B7E9C(this, o);
    ((SLib_aux_type_supported<SLib_aux_echo_wii>*)((char*)this + 0x28))->Copy((const SLib_aux_echo_wii*)((const char*)o + 0x28));
}

// True when the type ids (+4) and the wii parameter blocks (+0x28) are equal. The engine's bool idiom
// (x | -x) >> 31 sign mask gives the neg/or/srawi/nor sequence; the return type is int (not in the mangled name);
// the sub-object result is masked with & 1 (clrlwi 31).
int SLib_aux_echo::b_IsEqual(const SLib_aux* o) const {
    long diff = ((const SLib_aux*)this)->f4 - o->f4;
    long eq = ((const SLib_aux_type_supported<SLib_aux_echo_wii>*)((const char*)this + 0x28))
                  ->b_IsEqual((const SLib_aux_echo_wii*)((const char*)o + 0x28)) & 1;
    long m = (eq | -eq) >> 31;
    long r = diff | ~m;
    return ~((r | -r) >> 31) & 1;
}

void SLib_aux_echo::MixCopy(float a, const SLib_aux& x, float b, const SLib_aux& y) {
    ((SLib_aux_type_supported<SLib_aux_echo_wii>*)((char*)this + 0x28))
        ->MixCopy(a, (const SLib_aux_echo_wii*)((const char*)&x + 0x28), b, (const SLib_aux_echo_wii*)((const char*)&y + 0x28));
}

void SLib_aux_echo::Convert(SLib_aux_echo_wii* out, const SLib_aux_echo_eax* in) {
    if (out == 0) return;
    out->w0 = in->w0;
    out->f4 = 1100.0f * in->f4;
    out->f8 = 1000.0f * in->f4;
    out->fC = in->f10;
    out->f10 = in->fC;
}

extern "C" long fn_801B8A64(char* self) { return *(long*)(self + 0x28); }

extern "C" void fn_801B8A6C(char* self, long v) { *(long*)(self + 0x28) = v; }

extern "C" void* fn_801B8A74(char* self) { return self + 0x28; }

extern "C" void fn_801B8A7C(char* self) {
    ((SLib_aux_type_supported<SLib_aux_echo_wii>*)(self + 0x28))->SetDefault();
}

extern "C" char* fn_801B8A84(char* self, short flag) {
    if (self) {
        fn_801B7D80(self, 0);
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

template <> class SLib_aux_type_supported<SLib_aux_equalizer_eax> {
public:
    void* b_Load(SLib_bridge::LOA::tt_File& f);
};

// b_Load of the eax sub-object: skips a fixed record of values, then one more if the first call returned nonzero.
void* SLib_aux_type_supported<SLib_aux_equalizer_eax>::b_Load(SLib_bridge::LOA::tt_File& f) {
    void* h = &f;
    long r = fn_8002CCDC(&h, 2, 0, 0);
    Priv_ReadDOEi32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEi32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEi32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEi32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    if (r != 0) Priv_ReadDOEi32(0, &h, 1, 0);
    return h;
}

extern "C" void fn_801B8C08(char* p) {
    *(long*)(p + 4) = 0;
    *(float*)(p + 8) = 0.0f;
    *(long*)(p + 0xC) = 0;
    *(float*)(p + 0x10) = 0.0f;
    *(float*)(p + 0x14) = 0.0f;
    *(long*)(p + 0x18) = 0;
    *(float*)(p + 0x1C) = 0.0f;
    *(float*)(p + 0x20) = 0.0f;
    *(long*)(p + 0x24) = 0;
    *(float*)(p + 0x28) = 0.0f;
    *(long*)(p + 0) = 0;
}

extern "C" void* fn_801B8C40(void* self, void* hv) {
    void* h = hv;
    fn_8002CCDC(&h, 2, 0, 0);
    Priv_ReadDOEi32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEi32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEi32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEi32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    return h;
}

extern "C" void fn_801B8DB8(char* p) {
    *(long*)(p + 4) = 0;
    *(float*)(p + 8) = 0.0f;
    *(float*)(p + 0xC) = 0.0f;
    *(float*)(p + 0x10) = 0.0f;
    *(long*)(p + 0x14) = 0;
    *(float*)(p + 0x18) = 0.0f;
    *(float*)(p + 0x1C) = 0.0f;
    *(float*)(p + 0x20) = 0.0f;
    *(long*)(p + 0x24) = 0;
    *(float*)(p + 0x28) = 0.0f;
    *(float*)(p + 0x2C) = 0.0f;
    *(float*)(p + 0x30) = 0.0f;
    *(long*)(p + 0x34) = 0;
    *(float*)(p + 0x38) = 0.0f;
    *(float*)(p + 0x3C) = 0.0f;
    *(float*)(p + 0x40) = 0.0f;
    *(long*)(p + 0) = 0;
}

extern "C" void* fn_801B8E08(void* self, void* hv) {
    void* h = hv;
    fn_8002CCDC(&h, 2, 0, 0);
    Priv_ReadDOEi32(0, &h, 1, 0);
    Priv_ReadDOEi32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEi32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEi32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEi32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    return h;
}

extern "C" void fn_801B8F44(char* p) {
    *(long*)(p + 8) = 0;
    *(float*)(p + 4) = 0.0f;
    *(float*)(p + 0xC) = 0.0f;
    *(long*)(p + 0x14) = 0;
    *(float*)(p + 0x10) = 0.0f;
    *(float*)(p + 0x18) = 0.0f;
    *(long*)(p + 0x20) = 0;
    *(float*)(p + 0x1C) = 0.0f;
    *(float*)(p + 0x24) = 0.0f;
    *(long*)(p + 0x2C) = 0;
    *(float*)(p + 0x30) = 0.0f;
    *(float*)(p + 0x28) = 0.0f;
    *(long*)(p + 0) = 0;
}

// SLib_aux_flanger: virtual slots (offset = 8 + 4*index). Slot 7 is called by the Load below.
class SLib_aux_flanger {
public:
    virtual ~SLib_aux_flanger();
    virtual void* Load(void* h);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(long v);
};

// SLib_aux_flanger::Load (vtable slot 1). Tag-driven loop over the sub-objects, ends on tag -1.
extern "C" void* fn_801B8FE0(char* self, void* file) {
    struct FLoc {
        void* h;
        char p4[0x14 - 4];
        float f1c;
        char p18[0x44 - 0x18];
        float f4c;
        char p48[0x78 - 0x48];
        float f80;
        char p7c[0xA8 - 0x7C];
        float fb0;
        char pac[0xDC - 0xAC];
        float fe4;
        char pe0[0xE8 - 0xE0];
        float ff0;
        char pec[0x110 - 0xEC];
    } loc;
    loc.h = file;
    unsigned long tag;
    do {
        tag = fn_8002CCDC(&loc.h, 2, 0, 0);
        if (tag == 0xEA51) {
            fn_8002CD98(&loc.h, 2, 0);
            fn_8002CD98(&loc.h, 2, 0);
            loc.ff0 = fn_8002CE54(&loc.h, 2, 0);
            fn_8002CD98(&loc.h, 2, 0);
            loc.f1c = fn_8002CE54(&loc.h, 2, 0);
            loc.f4c = fn_8002CE54(&loc.h, 2, 0);
            fn_8002CD98(&loc.h, 2, 0);
            loc.f80 = fn_8002CE54(&loc.h, 2, 0);
            loc.fb0 = fn_8002CE54(&loc.h, 2, 0);
            fn_8002CD98(&loc.h, 2, 0);
            loc.fe4 = fn_8002CE54(&loc.h, 2, 0);
        } else if (tag == 0xEA52) {
            loc.h = fn_801B7DE4(self, loc.h);
        } else if (tag == 0xEA53) {
            loc.h = ((SLib_aux_type_supported<SLib_aux_equalizer_eax>*)(self + 0x10))->b_Load(*(SLib_bridge::LOA::tt_File*)loc.h);
        } else if (tag == 0xEA54) {
            long v = fn_8002CD98(&loc.h, 2, 0);
            ((SLib_aux_flanger*)self)->v7(v);
        } else if (tag == 0xEA55) {
            loc.h = fn_801B8C40(self + 0x3C, loc.h);
        } else if (tag == 0xEA56) {
            loc.h = fn_801B8E08(self + 0x80, loc.h);
        }
    } while (tag != -1);
    return loc.h;
}

// SLib_aux_flanger constructor: base ctor, vtable, three type sub-objects zeroed, type id 2.
extern "C" char* fn_801B8F84(char* self) {
    fn_801B7D5C(self);
    *(void**)self = lbl_8044F0B8;
    fn_801B8C08(self + 0x10);
    fn_801B8DB8(self + 0x3C);
    fn_801B8F44(self + 0x80);
    *(long*)(self + 4) = 2;
    return self;
}

class SLib_aux_equalizer {
public:
    int b_IsEqual(const SLib_aux* o) const;
};

// True when the type ids (+4) are equal (same sign-mask bool idiom, int return).
int SLib_aux_equalizer::b_IsEqual(const SLib_aux* o) const {
    long d = ((const SLib_aux*)this)->f4 - o->f4;
    long s = (d | -d) >> 31;
    return ~s & 1;
}

extern "C" void fn_801B91A8() {}

extern "C" void fn_801B91AC(void* self, const void* o) { fn_801B7E9C(self, o); }

extern "C" void fn_801B91D4() {}

extern "C" long fn_801B91D8() { return 0; }

extern "C" void fn_801B91E0(long v) {}

extern "C" void* fn_801B91E4() { return 0; }

extern "C" void fn_801B91EC() {}
