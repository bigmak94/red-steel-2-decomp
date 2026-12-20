// SLib aux effects (sound library): aux factory fn_801B7AF0, aux list base (SLib_aux_base), chunk loader fn_801B86E4,
// SLib_aux_echo ctor and the SLib_aux_type_supported<T> members, packet D0252.
// Layouts: SLib_aux_base = vptr, long type id at +4, child array at +8, child count at +0xC.
#include "LyN/lyn.h"

struct SLib_bridge { struct LOA { struct tt_File; }; };

struct SLib_aux_echo_wii { long w0; float f4; float f8; float fC; float f10; };
struct SLib_aux_echo_eax { long w0; float f4; float f8; float fC; float f10; float f14; };
struct SLib_aux_echo_xaudio2 { long w0; long w4; float f8; float fC; long w10; float f14; float f18; float f1C; float f20; float f24; float f28; };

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

class SLib_aux_user {
public:
    void* po_Duplicate() const;
};

class SLib_aux_echo {
public:
    SLib_aux_echo();
    static void Convert(SLib_aux_echo_wii* out, const SLib_aux_echo_eax* in);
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

// xaudio2 variant: b_Load returns a long and reads the mix coefficients from f1/f2 (see its definition).
template <> class SLib_aux_type_supported<SLib_aux_echo_xaudio2> {
public:
    void Zero();
    long b_Load(SLib_bridge::LOA::tt_File& f);
};

// Priv_ReadDOE*: a null output pointer skips the value.
void Priv_ReadDOEi32(unsigned long* out, void** h, unsigned char c, const char* s);
void Priv_ReadDOEf32(float* out, void** h, unsigned char c, const char* s);

extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" long fn_8002CCDC(void** h, long a, long b, long c);
extern "C" long fn_8002CD98(void** h, long a, long b);
extern "C" float fn_8002CE54(void** h, long a, long b);
extern "C" void* fn_801DDD6C(void* p);
extern "C" void fn_801DDD94(void* p, int flag);
extern "C" void* fn_801DDE00(void* p, void* h);
extern "C" void* fn_801BA4E4(void* self);
extern "C" void* fn_801B8F84(void* self);
extern "C" void* fn_801D4638(void* self);
extern "C" void* fn_801D48E4(void* self);
extern "C" void* fn_801D4E68(void* self);
extern "C" void* fn_801D4360(void* self);
extern "C" void* __ct__13SLib_aux_echoFv(void* self);
extern "C" void* __ct__13SLib_aux_nofxFv(void* self);
extern "C" void* __ct__19SLib_aux_distortionFv(void* self);
extern "C" void* __ct__16SLib_aux_flangerFv(void* self);
extern "C" void* __ct__20SLib_aux_freqshifterFv(void* self);
extern "C" void* __ct__21SLib_aux_pitchshifterFv(void* self);
extern "C" void* __ct__22SLib_aux_ringmodulatorFv(void* self);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_801B7F80(SLib_aux_base* self);
extern "C" float fn_801B80F4(float a, float b, const float* x, const float* y);
extern "C" long fn_801B810C(float a, float b, const long* x, const long* y);   // symbol file still says b_Load (see MixCopy)
extern "C" void fn_801B7D5C(SLib_aux_base* self);
extern char lbl_804A807C[0x480];
extern char lbl_8044F02C[0x20];
extern char lbl_8044F080[0x20];
extern float lbl_8054F060;      // 0.0f
extern float lbl_8054F0DC;      // 0.5f
extern float lbl_8054F258;      // 100.0f
extern float lbl_8054FC40;      // 207.0f
extern float lbl_8054F1F4;      // 1e-7f
extern double lbl_8054F090;     // 1.0
extern double lbl_8054F340;     // 0.0

// Aux factory: allocates and constructs the effect for a type id (0..12), then calls its virtual slot 8.
extern "C" SLib_aux_base* fn_801B7AF0(unsigned long type) {
    SLib_aux_base* obj = 0;
    switch (type) {
    case 0:
        obj = (SLib_aux_base*)fn_8001CBD8(lbl_804A807C, 0xe4);
        if (obj) obj = (SLib_aux_base*)__ct__13SLib_aux_echoFv(obj);
        break;
    case 1:
        obj = (SLib_aux_base*)fn_8001CBD8(lbl_804A807C, 0x138);
        if (obj) obj = (SLib_aux_base*)fn_801BA4E4(obj);
        break;
    case 2:
        obj = (SLib_aux_base*)fn_8001CBD8(lbl_804A807C, 0xb4);
        if (obj) obj = (SLib_aux_base*)fn_801B8F84(obj);
        break;
    case 3:
        obj = (SLib_aux_base*)fn_8001CBD8(lbl_804A807C, 0x10);
        if (obj) obj = (SLib_aux_base*)__ct__13SLib_aux_nofxFv(obj);
        break;
    case 4:
        obj = (SLib_aux_base*)fn_8001CBD8(lbl_804A807C, 0x18);
        if (obj) obj = (SLib_aux_base*)fn_801D4638(obj);
        break;
    case 5:
        obj = (SLib_aux_base*)fn_8001CBD8(lbl_804A807C, 0x24);
        if (obj) obj = (SLib_aux_base*)fn_801D48E4(obj);
        break;
    case 6:
        obj = (SLib_aux_base*)fn_8001CBD8(lbl_804A807C, 0x40);
        if (obj) obj = (SLib_aux_base*)fn_801D4E68(obj);
        break;
    case 7:
        obj = (SLib_aux_base*)fn_8001CBD8(lbl_804A807C, 0x60);
        if (obj) obj = (SLib_aux_base*)__ct__19SLib_aux_distortionFv(obj);
        break;
    case 8:
        obj = (SLib_aux_base*)fn_8001CBD8(lbl_804A807C, 0x48);
        if (obj) obj = (SLib_aux_base*)__ct__16SLib_aux_flangerFv(obj);
        break;
    case 9:
        obj = (SLib_aux_base*)fn_8001CBD8(lbl_804A807C, 0x20);
        if (obj) obj = (SLib_aux_base*)__ct__20SLib_aux_freqshifterFv(obj);
        break;
    case 10:
        obj = (SLib_aux_base*)fn_8001CBD8(lbl_804A807C, 0x13c);
        if (obj) obj = (SLib_aux_base*)fn_801D4360(obj);
        break;
    case 11:
        obj = (SLib_aux_base*)fn_8001CBD8(lbl_804A807C, 0x24);
        if (obj) obj = (SLib_aux_base*)__ct__21SLib_aux_pitchshifterFv(obj);
        break;
    case 12:
        obj = (SLib_aux_base*)fn_8001CBD8(lbl_804A807C, 0x2c);
        if (obj) obj = (SLib_aux_base*)__ct__22SLib_aux_ringmodulatorFv(obj);
        break;
    }
    if (obj) obj->v8();
    return obj;
}

// Loads the aux type id (f4) into a new effect object, then lets it read its own data (virtual slot 3).
extern "C" SLib_aux_base* fn_801B7F34(SLib_aux_base* self) {
    SLib_aux_base* o = fn_801B7AF0((unsigned long)self->f4);
    o->v3(self);
    return o;
}

// Initialises the aux list base: vptr, type id -1, no children.
extern "C" void fn_801B7D5C(SLib_aux_base* self) {
    *(void**)self = lbl_8044F02C;
    self->f4 = -1;
    self->arr = 0;
    self->count = 0;
}

// Deleting destructor of the aux list base: resets the vptr, frees the children, frees the object if flag > 0.
extern "C" SLib_aux_base* fn_801B7D80(SLib_aux_base* self, short flag) {
    if (self) {
        *(void**)self = lbl_8044F02C;
        fn_801B7F80(self);
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// Reads a child count and that many child objects from the stream; returns the stream handle.
extern "C" void* fn_801B7DE4(SLib_aux_base* self, void* h) {
    long n = fn_8002CCDC(&h, 2, 0, 0);
    self->count = n;
    if (n != 0) {
        self->arr = (void**)fn_8001CBD8(lbl_804A807C, n * 4);
        for (unsigned long i = 0; i < self->count; i++) {
            void* p = fn_8001CBD8(lbl_804A807C, 0x1c);
            if (p) p = fn_801DDD6C(p);
            self->arr[i] = p;
            h = fn_801DDE00(self->arr[i], h);
        }
    }
    return h;
}

// Copies the child list of o (each non-null child duplicated through po_Duplicate; a null child leaves its slot untouched).
extern "C" void fn_801B7E9C(SLib_aux_base* self, const SLib_aux_base* o) {
    if (o == 0) return;
    fn_801B7F80(self);
    self->count = o->count;
    if (self->count != 0) {
        self->arr = (void**)fn_8001CBD8(lbl_804A807C, self->count * 4);
        for (unsigned long i = 0; i < self->count; i++) {
            void* p = o->arr[i];
            if (p) self->arr[i] = ((const SLib_aux_user*)p)->po_Duplicate();
        }
    }
}

// Clears the child list: deletes every child, frees the array, zeroes the count.
extern "C" void fn_801B7F80(SLib_aux_base* self) {
    for (unsigned long i = 0; i < self->count; i++) {
        if (self->arr[i]) fn_801DDD94(self->arr[i], 1);
        self->arr[i] = 0;
    }
    if (self->arr) fn_800403C4(lbl_804A807C, self->arr);
    self->arr = 0;
    self->count = 0;
}

// Size of the list object: 0x138 plus 0x1c per child.
extern "C" unsigned long fn_801B8010(SLib_aux_base* self) {
    unsigned long size = 0x138;
    for (unsigned long i = 0; i < self->count; i++) size += 0x1c;
    return size;
}

// Reads an eax echo block; the values are skipped (null output).
template <> void* SLib_aux_type_supported<SLib_aux_echo_eax>::b_Load(SLib_bridge::LOA::tt_File& f) {
    void* h = &f;
    long n = fn_8002CCDC(&h, 2, 0, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    if (n) Priv_ReadDOEi32(0, &h, 1, 0);
    return h;
}

// Misnamed symbol: this is really long fn_801B810C(float a, float b, const long* x, const long* y), the rounded mix of two
// longs (MixCopy calls it by that name). The asm reads the coefficients from f1/f2 only because the symbol's member signature
// has no float parameters. Plain C equivalent for the PC port (use it once the symbol is renamed):
//   long fn_801B810C(float a, float b, const long* x, const long* y) {
//       float fa = (float)*x; float fb = (float)*y;
//       return (long)(0.5f + fn_801B80F4(a, b, &fa, &fb));
//   }
long SLib_aux_type_supported<SLib_aux_echo_xaudio2>::b_Load(SLib_bridge::LOA::tt_File& f) {
    register float ma;
    register float mb;
    asm { fmr ma, f1; fmr mb, f2 }
    long wa = *(long*)this;
    long wb = *(long*)&f;
    float fa = (float)wa;
    float fb = (float)wb;
    float r = fn_801B80F4(ma, mb, &fa, &fb);
    return (long)(lbl_8054F0DC + r);
}

extern "C" float fn_801B80F4(float a, float b, const float* x, const float* y) {
    float p = a * *x;
    float q = b * *y;
    return p + q;
}

extern "C" void fn_801B8188(char* p) {
    float z = lbl_8054F060;
    *(float*)(p + 4) = z;
    *(float*)(p + 8) = z;
    *(float*)(p + 0xC) = z;
    *(float*)(p + 0x10) = z;
    *(float*)(p + 0x14) = z;
    *(long*)p = 0;
}

// Returns the bit pattern of 1.0f when |a - b| >= 1e-7f, else 0.0f.
extern "C" long fn_801B81AC(float a, float b) {
    float d = a - b;
    unsigned long u = *(unsigned long*)&d;
    u &= 0x7fffffff;
    float t = *(float*)&u;
    double r = __fsel(t - lbl_8054F1F4, lbl_8054F090, lbl_8054F340);
    float rf = (float)r;
    return *(long*)&rf;
}

// Reads a 4-float block into the object (the w0 long only when the first count is non-zero).
extern "C" void* fn_801B81F0(SLib_aux_echo_wii* self, void* h) {
    long n = fn_8002CCDC(&h, 2, 0, 0);
    self->f4 = fn_8002CE54(&h, 2, 0);
    self->f8 = fn_8002CE54(&h, 2, 0);
    self->fC = fn_8002CE54(&h, 2, 0);
    self->f10 = fn_8002CE54(&h, 2, 0);
    if (n != 0) self->w0 = fn_8002CD98(&h, 2, 0);
    return h;
}

// Mixes two echo_wii blocks: each float is a*x + b*y; w0 is the rounded mix of the two w0 values.
// NONMATCHING: 99.9% only the callee NAME differs: the last call is fn_801B810C below, but config/RD2E41/symbols.txt
// names that address b_Load__48SLib_aux_type_supported<21SLib_aux_echo_xaudio2>FRQ311SLib_bridge3LOA7tt_File (a
// misnomer, its real signature is long(float a, float b, const long* x, const long* y)). After that symbol is renamed to
// fn_801B810C this function is [OK] (every instruction already matches, verified with a typed fn_801B810C).
template <> void SLib_aux_type_supported<SLib_aux_echo_wii>::MixCopy(float a, const SLib_aux_echo_wii* x, float b, const SLib_aux_echo_wii* y) {
    SLib_aux_echo_wii* self = (SLib_aux_echo_wii*)this;
    float rb;
    float ra;
    ra = a;
    rb = b;
    self->f4 = fn_801B80F4(ra, rb, &x->f4, &y->f4);
    self->f8 = fn_801B80F4(ra, rb, &x->f8, &y->f8);
    self->fC = fn_801B80F4(ra, rb, &x->fC, &y->fC);
    self->f10 = fn_801B80F4(ra, rb, &x->f10, &y->f10);
    self->w0 = fn_801B810C(ra, rb, &x->w0, &y->w0);
}

template <> void SLib_aux_type_supported<SLib_aux_echo_wii>::Zero() {
    SLib_aux_echo_wii* self = (SLib_aux_echo_wii*)this;
    float z = lbl_8054F060;
    self->f4 = z;
    self->f8 = z;
    self->fC = z;
    self->f10 = z;
    self->w0 = 0;
}

template <> void SLib_aux_type_supported<SLib_aux_echo_wii>::SetDefault() {
    SLib_aux_echo_wii* self = (SLib_aux_echo_wii*)this;
    self->f4 = 207.0f;
    self->f8 = 100.0f;
    self->fC = 0.5f;
    self->f10 = 0.5f;
    self->w0 = 0;
}

template <> void SLib_aux_type_supported<SLib_aux_echo_wii>::Copy(const SLib_aux_echo_wii* o) {
    SLib_aux_echo_wii* self = (SLib_aux_echo_wii*)this;
    self->f4 = o->f4;
    self->f8 = o->f8;
    self->fC = o->fC;
    self->f10 = o->f10;
    self->w0 = o->w0;
}

// True when every field matches (within the 1e-7 tolerance of fn_801B81AC) and the w0 values are equal.
// Returns long (0/1): a bool return would add a subic/subfe normalisation the target lacks.
template <> long SLib_aux_type_supported<SLib_aux_echo_wii>::b_IsEqual(const SLib_aux_echo_wii* o) const {
    const SLib_aux_echo_wii* s = (const SLib_aux_echo_wii*)this;
    long r = fn_801B81AC(s->f4, o->f4);
    r |= fn_801B81AC(s->f8, o->f8);
    r |= fn_801B81AC(s->fC, o->fC);
    r |= fn_801B81AC(s->f10, o->f10);
    r |= s->w0 - o->w0;
    long t = (r | -r) >> 31;
    return (~t) & 1;
}

// Skips a block of 2 records (1 long + 3 floats) and 4 records (1 long + 6 floats) and 2 floats + 1 long.
extern "C" void* fn_801B8468(void* unused, void* h) {
    (void)unused;
    fn_8002CCDC(&h, 2, 0, 0);
    for (unsigned long i = 0; i < 2; i++) {
        Priv_ReadDOEi32(0, &h, 1, 0);
        Priv_ReadDOEf32(0, &h, 1, 0);
        Priv_ReadDOEf32(0, &h, 1, 0);
        Priv_ReadDOEf32(0, &h, 1, 0);
    }
    for (unsigned long i = 0; i < 4; i++) {
        Priv_ReadDOEi32(0, &h, 1, 0);
        Priv_ReadDOEf32(0, &h, 1, 0);
        Priv_ReadDOEf32(0, &h, 1, 0);
        Priv_ReadDOEf32(0, &h, 1, 0);
        Priv_ReadDOEf32(0, &h, 1, 0);
        Priv_ReadDOEf32(0, &h, 1, 0);
        Priv_ReadDOEf32(0, &h, 1, 0);
    }
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEi32(0, &h, 1, 0);
    return h;
}

// Skips one long, then 2 floats (after the count: 1 long and 2 floats are read and dropped).
extern "C" void* fn_801B85E0(void* unused, void* h) {
    (void)unused;
    fn_8002CCDC(&h, 2, 0, 0);
    Priv_ReadDOEi32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    Priv_ReadDOEf32(0, &h, 1, 0);
    return h;
}

void SLib_aux_type_supported<SLib_aux_echo_xaudio2>::Zero() {
    float z = lbl_8054F060;
    *(float*)((char*)this + 4) = z;
    *(float*)((char*)this + 8) = z;
    *(long*)this = 0;
}

// SLib_aux_echo constructor: base init, then zeroes the sub-blocks at +0x10, +0x28, +0x3C (0x9C bytes), +0xD8.
SLib_aux_echo::SLib_aux_echo() {
    struct echo_layout {
        char pad0[0x28];
        SLib_aux_type_supported<SLib_aux_echo_wii> wii;
        char pad1[0x3c - 0x29];
        long w3c;
        char pad2[0xd8 - 0x40];
        SLib_aux_type_supported<SLib_aux_echo_xaudio2> xa;
    };
    fn_801B7D5C((SLib_aux_base*)this);
    *(void**)this = lbl_8044F080;
    fn_801B8188((char*)this + 0x10);
    ((echo_layout*)this)->wii.Zero();
    memset((char*)this + 0x3c, 0, 0x9c);
    ((echo_layout*)this)->w3c = 0;
    ((echo_layout*)this)->xa.Zero();
    ((SLib_aux_base*)this)->f4 = 0;
    ((SLib_aux_type_supported<SLib_aux_echo_wii>*)((char*)this + 0x28))->Zero();
}

// Chunk loader for the echo effect: reads tagged records until the tag is -1, dispatching on the tag.
extern "C" void* fn_801B86E4(SLib_aux_echo* self, void* h) {
    SLib_aux_echo_eax ea0;
    SLib_aux_echo_eax ea1;
    unsigned long tag;
    do {
        tag = fn_8002CCDC(&h, 2, 0, 0);
        switch (tag) {
        case 0xEA50:
            ea0.w0 = fn_8002CD98(&h, 2, 0);
            fn_8002CCDC(&h, 2, 0, 0);
            fn_8002CE54(&h, 2, 0);
            ea0.w0 = fn_8002CD98(&h, 2, 0);
            fn_8002CCDC(&h, 2, 0, 0);
            fn_8002CCDC(&h, 2, 0, 0);
            fn_8002CE54(&h, 2, 0);
            ea0.f4 = fn_8002CE54(&h, 2, 0);
            ea0.f8 = fn_8002CE54(&h, 2, 0);
            ea0.fC = fn_8002CE54(&h, 2, 0);
            ea0.f10 = fn_8002CE54(&h, 2, 0);
            ea0.f14 = fn_8002CE54(&h, 2, 0);
            SLib_aux_echo::Convert((SLib_aux_echo_wii*)((char*)self + 0x28), &ea0);
            break;
        case 0xEA51:
            ea1.w0 = fn_8002CD98(&h, 2, 0);
            ea1.f4 = fn_8002CE54(&h, 2, 0);
            ea1.f8 = fn_8002CE54(&h, 2, 0);
            ea1.fC = fn_8002CE54(&h, 2, 0);
            ea1.f10 = fn_8002CE54(&h, 2, 0);
            ea1.f14 = fn_8002CE54(&h, 2, 0);
            SLib_aux_echo::Convert((SLib_aux_echo_wii*)((char*)self + 0x28), &ea1);
            break;
        case 0xEA52:
            h = fn_801B7DE4((SLib_aux_base*)self, h);
            break;
        case 0xEA53:
            h = ((SLib_aux_type_supported<SLib_aux_echo_eax>*)((char*)self + 0x10))->b_Load(*(SLib_bridge::LOA::tt_File*)h);
            break;
        case 0xEA54:
            h = fn_801B81F0((SLib_aux_echo_wii*)((char*)self + 0x28), h);
            break;
        case 0xEA55:
            ((SLib_aux_base*)self)->v7(fn_8002CD98(&h, 2, 0));
            break;
        case 0xEA56:
            h = fn_801B8468((char*)self + 0x3c, h);
            break;
        case 0xEA57:
            h = fn_801B85E0((char*)self + 0xd8, h);
            break;
        default:
            break;
        }
    } while (tag != 0xFFFFFFFF);
    return h;
}

extern "C" void fn_801B896C(char* self) {
    ((SLib_aux_type_supported<SLib_aux_echo_wii>*)(self + 0x28))->Zero();
}
