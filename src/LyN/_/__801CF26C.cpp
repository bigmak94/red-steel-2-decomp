// SLib category file (smx header, sound category loader) and SLib_smx_instance helpers of the LyN engine,
// functions 0x801CF26C-0x801D0554. Packet D0466.
// Layouts (raw offsets): SLib_smx / SLib_category_file (0x44 bytes): +0x0 w0, +0x4 u16 type, +0x6 u16 flags,
// +0xC vptr of the category (lbl_8044F8D4), +0x10 group count, +0x14 SLib_group**, +0x18/+0x1C/+0x20 MTH curves,
// +0x24 n24, +0x28 f28, +0x2C f2c (fade in), +0x30 f30 (fade out), +0x34 SLib_aux_base* a34[4].
// SLib_smx_instance: +0x0 vptr (__vt__17SLib_smx_instance), +0x4 SLib*, +0xC SLib_smx*, +0x14 k14 (state kind),
// +0x198 u16, +0x19A u16, +0x230 state, +0x234 time, +0x238 int, +0x23C float, +0x240 countdown,
// +0x244 tt_AuxInsert[4] (stride 12).
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                 // engine heap (K3D heap manager)
extern char lbl_8044F8D4[];                      // vtable of SLib_category_file (vptr at +0xC)
extern char __vt__17SLib_smx_instance[];         // vtable of SLib_smx_instance
extern void* lbl_8054DD80;                       // loader object (small data)

// Vtable call: the vptr is the first word of the object, slot N is at vptr + N (asm offset 0x8 = first virtual).
#define VS(o, off)  ((*(void***)(o))[(off) / 4])
#define VSC(o, off) ((*(void***)((char*)(o) + 0xC))[(off) / 4])   // category objects keep their vptr at +0xC

extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void LOA_AddRefToAddress__FPvl(void* p, long n);
extern "C" void MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref(void* r);
extern "C" void MTH_CurveDestroyFile__FP12MTH_tt_Curve(void* c);

extern "C" void fn_801BCF10(void* self, long k);
extern "C" void fn_801BCF34(void* self, long flag);
extern "C" void fn_801C4968(void* self);
extern "C" void fn_801C4B94(void* self, long flag);
extern "C" void fn_801C5938(void* self);
extern "C" void fn_801C6FE8(void* self, long s);
extern "C" unsigned long fn_801D3548(void* c, long k);
extern "C" float fn_801D3558(void* c, float f, float g);
extern "C" float fn_801D35C4(void* c, unsigned long* out, float f, float g);  // writes *out (r4 = flags, passed through)
extern "C" unsigned long fn_801D3BF8(void* g, unsigned long flag);
extern "C" void* fn_801D39B0(void* g);
extern "C" void* fn_801D3A0C(void* g, void* cur);
extern "C" void* fn_801B7AF0(unsigned long type);
extern "C" void* fn_801B7F34(void* aux);
extern "C" void fn_801B7F80(void* obj);
extern "C" void* fn_801BB058(void* obj, void* cur);
extern "C" void* fn_801BDF28(unsigned long type);
extern "C" unsigned long fn_8002CC1C(void* cur, long k, long f);
extern "C" unsigned long fn_8002CCDC(void* cur, long k, long f, long pad);
extern "C" unsigned long fn_8002CD98(void* cur, long k, long f);
extern "C" float fn_8002CE54(void* cur, long k, long f);
extern "C" void fn_8002D720(long a, void* cur, long b, long c, long d);
extern "C" void fn_8002DD9C(void* dst, void* cur, long mode, long name);
extern "C" void* fn_8003101C(void* h, void* self, unsigned long* cnt, long a, long b, long c);
extern "C" long fn_800312A4(unsigned long id, void** out, void* cb, void* obj, long z);
extern "C" void* __ct__10SLib_groupFv(void* g);
extern "C" void __dt__10SLib_groupFv(void* g, long flag);
extern "C" void* __ct__13SLib_aux_sendFv(void* s);
extern "C" void* __ct__22SLib_aux_user_instanceFPC13SLib_aux_user(void* o, const void* u);

template <class T> void SLib_Clamp(T& v, T lo, T hi);

class SLib_smx_instance;
class SLib_category_file;
extern "C" void* fn_801CF26C(void* self);
extern "C" void* fn_801CF3F0(SLib_category_file* self, void* cur);

class SLib_aux_user {
public:
    bool b_IsSupported() const;
};

class SLib_aux_slot {
public:
    void DelRequest(const SLib_smx_instance* inst);
};

class SLib {
public:
    char p0[0xA54];                              // +0x00
    SLib_aux_slot* slot[4];                      // +0xA54
};

class SLib_instance {
public:
    void Play(unsigned long a);
    void Stop();
};

struct SLib_group {                              // 0x2C bytes (ctor/dtor in audio_801D3678.cpp)
    long x0;                                     // +0x00
    long x4;                                     // +0x04
    long x8;                                     // +0x08
    long count;                                  // +0x0C
    long x10;                                    // +0x10
    void* aux[4];                                // +0x14 SLib_aux_send*
    void** items;                                // +0x24
    long x28;                                    // +0x28
};

struct SLib_aux_send_w {                         // 0x0C bytes, ctor __ct__13SLib_aux_sendFv
    unsigned long w0;                            // +0x00
    unsigned long w4;                            // +0x04
    unsigned long w8;                            // +0x08
};

// SLib_aux_base layout (aux factory fn_801B7AF0): vptr, type id at +4, child array at +8, child count at +0xC.
struct SLib_aux_base {
    void* vptr;
    unsigned long type;
    void** arr;
    unsigned long count;
};

class SLib_smx {
public:
    unsigned long u_GetRAMSize(unsigned long flag) const;
    void* pt_GetMorphInCurveRq() const;
    float f_GetMorphInTimeRq() const;
    long i_GetFadeInVolume(float f, unsigned long* flags) const;
    long i_GetFadeOutVolume(float f, unsigned long* flags) const;
    float f_GetMorphIn(float f) const;
    float f_GetMorphOut(float f) const;

    long w0;                                     // +0x00
    unsigned short type;                         // +0x04
    unsigned short flags;                        // +0x06
    long w8;                                     // +0x08
    void* vptr_c;                                // +0x0C (category vptr)
    long n10;                                    // +0x10
    SLib_group** arr14;                          // +0x14
    void* curve18;                               // +0x18
    void* curve1c;                               // +0x1C
    void* curve20;                               // +0x20
    unsigned long n24;                           // +0x24
    float f28;                                   // +0x28
    float f2c;                                   // +0x2C
    float f30;                                   // +0x30
    SLib_aux_base* a34[4];                       // +0x34
};

class SLib_category_file : public SLib_smx {
public:
    ~SLib_category_file();
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

class SLib_smx_instance {
public:
    SLib_smx_instance();
    ~SLib_smx_instance();
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }

    struct tt_AuxInsert {
        unsigned long n;                         // +0x00
        void** arr;                              // +0x04
        void* obj;                               // +0x08 (virtual deleting dtor at slot 0x8)
        void Free();
    };

    bool u_PrivIsPlaying();
    void Destroy();
    void CreateAuxInsert();
    void Play(unsigned long a);
    void Stop();
    void NotifyAuxInsert(unsigned long a) const;

    void* vptr;                                  // +0x00
    SLib* mgr;                                   // +0x04
    char p0[0x0C - 0x08];
    SLib_smx* smp;                               // +0x0C
    char p1[0x14 - 0x10];
    long k14;                                    // +0x14 state kind (checked by Stop)
    char p2[0x198 - 0x18];
    short h198;                                  // +0x198
    short h19a;                                  // +0x19A
    char p3[0x230 - 0x19C];
    long state;                                  // +0x230
    float f234;                                  // +0x234
    long i238;                                   // +0x238
    float f23c;                                  // +0x23C
    float f240;                                  // +0x240
    tt_AuxInsert ins[4];                         // +0x244, stride 12
};

// ---------------------------------------------------------------------------------------------------------------
// 801CF2F4
// NONMATCHING: 99.7% block layout of the null/delete branch
SLib_category_file::~SLib_category_file() {
    vptr_c = lbl_8044F8D4;
    void* volatile* pvt = (void* volatile*)((char*)this + 0xC);
    void** vt = (void**)*pvt;
    ((void (*)(void*))vt[0x10 / 4])(this);
    fn_801BCF34(this, 0);
}

// 801CF370
extern "C" long fn_801CF370(SLib_category_file* self, void* src) {
    unsigned long size;
    void* buf;
    self->w0 = ((long*)src)[1];
    buf = fn_8003101C(*(void**)src, src, &size, 0, 0, -1);
    if (buf == 0) return 0;
    if (size == 0) return 1;
    return fn_801CF3F0(self, buf) != 0;
}

// 801CF3F0
// NONMATCHING: 98.1% one ori pair folded into one, vtable temp register
extern "C" void* fn_801CF3F0(SLib_category_file* self, void* cur) {
    void* cur8 = cur;
    SLib_category_file* me = self;
    unsigned short ver;
    unsigned long keep;
    unsigned long op;

    self->n10 = (long)(unsigned short)fn_8002CC1C(&cur8, 2, 0);
    ver = (unsigned short)fn_8002CC1C(&cur8, 2, 0);
    keep = 0xFFFFFE63;
    if (ver > 0x1004) return 0;
    if (self->n10 != 0) {
        self->arr14 = (SLib_group**)fn_8001CBD8(lbl_804A807C, self->n10 * 4);
        memset(self->arr14, 0, self->n10 * 4);
    }
    do {
        op = fn_8002CCDC(&cur8, 2, 0, 0);
        switch (op) {
        case 8: {
            unsigned long g = fn_8002CCDC(&cur8, 2, 0, 0);
            void* grp = fn_8001CBD8(lbl_804A807C, 0x2c);
            if (grp) grp = __ct__10SLib_groupFv(grp);
            self->arr14[g] = (SLib_group*)grp;
            cur8 = fn_801D3A0C(self->arr14[g], cur8);
            break;
        }
        case 3: {
            unsigned long a = fn_8002CCDC(&cur8, 2, 0, 0);
            unsigned long type = fn_8002CCDC(&cur8, 2, 0, 0);
            SLib_aux_base* obj = (SLib_aux_base*)fn_801B7AF0(type);
            if (obj) cur8 = ((void* (*)(void*, void*))VS(obj, 0xC))(obj, cur8);
            self->a34[a] = obj;
            break;
        }
        case 4: {
            unsigned long id = fn_8002CCDC(&cur8, 2, 0, 0);
            if (id != 0) fn_800312A4(id, (void**)&self->curve18, (void*)MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
            if (ver >= 0x1002) self->f2c = fn_8002CE54(&cur8, 2, 0);
            break;
        }
        case 5: {
            unsigned long id = fn_8002CCDC(&cur8, 2, 0, 0);
            if (id != 0) fn_800312A4(id, (void**)&self->curve1c, (void*)MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
            if (ver >= 0x1002) self->f30 = fn_8002CE54(&cur8, 2, 0);
            break;
        }
        case 7: {
            unsigned long id = fn_8002CCDC(&cur8, 2, 0, 0);
            if (id != 0) fn_800312A4(id, (void**)&self->curve20, (void*)MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
            break;
        }
        case 6:
            self->n24 = fn_8002CCDC(&cur8, 2, 0, 0);
            break;
        case 9:
            self->f28 = fn_8002CE54(&cur8, 2, 0);
            break;
        case 10: {
            unsigned long cnt = fn_8002CCDC(&cur8, 2, 0, 0);
            unsigned long val = fn_8002CCDC(&cur8, 2, 0, 0);
            unsigned long i;
            for (i = 0; i < cnt; i++) fn_8002D720(0, &cur8, val, 1, 0);
            break;
        }
        case 11: {
            unsigned long cnt = fn_8002CCDC(&cur8, 2, 0, 0);
            unsigned long i;
            for (i = 0; i < cnt; i++) fn_8002DD9C(0, &cur8, 1, 0);
            break;
        }
        case 12: {
            unsigned long v = fn_8002CC1C(&cur8, 2, 0);
            unsigned long fl = (unsigned short)(self->flags & keep);
            fl |= (v & 0x19C);
            self->flags = (unsigned short)fl;
            break;
        }
        case 1: {
            unsigned long g = fn_8002CCDC(&cur8, 2, 0, 0);
            unsigned long s = fn_8002CCDC(&cur8, 2, 0, 0);
            void* aux = fn_8001CBD8(lbl_804A807C, 0xc);
            if (aux) aux = __ct__13SLib_aux_sendFv(aux);
            self->arr14[g]->aux[s] = aux;
            if (ver > 0x1000) {
                cur8 = fn_801BB058(self->arr14[g]->aux[s], cur8);
            } else {
                ((SLib_aux_send_w*)self->arr14[g]->aux[s])->w0 = fn_8002CCDC(&cur8, 2, 0, 0);
                ((SLib_aux_send_w*)self->arr14[g]->aux[s])->w4 = fn_8002CD98(&cur8, 2, 0);
            }
            break;
        }
        case 2: {
            unsigned long a0 = fn_8002CCDC(&cur8, 2, 0, 0);
            unsigned long a1 = fn_8002CCDC(&cur8, 2, 0, 0);
            unsigned long c = fn_8002CCDC(&cur8, 2, 0, 0);
            void* o = fn_801BDF28(c & 0xFFFF);
            (void)a0;
            (void)a1;
            if (o) {
                ((void (*)(void*, void*, unsigned long))VS(o, 0x14))(o, (void*)&cur8, c & 0xFFFF0000);
                if (o) {
                    void** vt2 = *(void***)o;
                    ((void (*)(void*, long))vt2[8 / 4])(o, 1);
                }
            }
            break;
        }
        case 0: {
            unsigned long g = fn_8002CCDC(&cur8, 2, 0, 0);
            void* grp = fn_8001CBD8(lbl_804A807C, 0x2c);
            if (grp) grp = __ct__10SLib_groupFv(grp);
            self->arr14[g] = (SLib_group*)grp;
            self->arr14[g]->x0 = fn_8002CD98(&cur8, 2, 0);
            self->arr14[g]->x4 = fn_8002CD98(&cur8, 2, 0);
            self->arr14[g]->x8 = fn_8002CD98(&cur8, 2, 0);
            self->arr14[g]->count = 0;
            fn_8002CD98(&cur8, 2, 0);
            break;
        }
        default:
            break;
        }

    } while (op != 0xFFFFFFFF);
    if (ver < 0x1003) {
        unsigned long fl = me->flags;
        fl = fl | 0x8;
        fl = fl | 0x10;
        me->flags = (unsigned short)fl;
    }
    {
        void** vt = *(void***)((char*)me + 0xC);
        unsigned long r = ((unsigned long (*)(void*))vt[0x28 / 4])(me);
        if (ver < r) me->flags = (unsigned short)(me->flags | 0x40);
    }
    return cur8;
}

// 801CF9D0
extern "C" long fn_801CF9D0() {
    return 0x1004;
}

// 801CF9D8
// NONMATCHING: 98.4% register allocation, one instruction short
extern "C" void fn_801CF9D8(SLib_category_file* self) {
    long i;
    for (i = 0; i < self->n10; i++) {
        SLib_group* g = self->arr14[i];
        if (g) __dt__10SLib_groupFv(g, 1);
    }
    if (self->arr14) fn_800403C4(lbl_804A807C, self->arr14);
    self->arr14 = 0;
    self->n10 = 0;
    for (i = 0; i < 4; i++) {
        SLib_aux_base* o = self->a34[i];
        if (o) ((void (*)(void*, long))VS(o, 8))(o, 1);
        self->a34[i] = 0;
    }
    if (self->curve18) MTH_CurveDestroyFile__FP12MTH_tt_Curve(self->curve18);
    self->curve18 = 0;
    if (self->curve1c) MTH_CurveDestroyFile__FP12MTH_tt_Curve(self->curve1c);
    self->curve1c = 0;
    if (self->curve20) MTH_CurveDestroyFile__FP12MTH_tt_Curve(self->curve20);
    self->curve20 = 0;
}

// 801CFAE8
// NONMATCHING: 97.5% register allocation
extern "C" unsigned long fn_801CFAE8(void* self) {
    return ((unsigned long (*)(void*))VSC(self, 0x14))(self);
}

// 801CFAF8
// NONMATCHING: 94.3% register allocation in the copy loops
extern "C" void fn_801CFAF8(SLib_category_file* self, SLib_category_file* src) {
    long i;
    ((void (*)(void*))VSC(self, 0x14))(self);
    long n10 = src->n10;
    self->n10 = n10;
    if (n10 != 0) {
        self->arr14 = (SLib_group**)fn_8001CBD8(lbl_804A807C, n10 * 4);
        for (i = 0; i < self->n10; i++) {
            if (src->arr14[i]) self->arr14[i] = (SLib_group*)fn_801D39B0(src->arr14[i]);
        }
    }
    for (i = 0; i < 4; i++) {
        if (src->a34[i]) {
            self->a34[i] = (SLib_aux_base*)fn_801B7AF0(src->a34[i]->type);
            ((void (*)(void*, void*))VS(self->a34[i], 0x14))(self->a34[i], src->a34[i]);
        }
    }
    void* c18 = src->curve18;
    self->curve18 = c18;
    if (c18) LOA_AddRefToAddress__FPvl(c18, 1);
    void* c1c = src->curve1c;
    self->curve1c = c1c;
    if (c1c) LOA_AddRefToAddress__FPvl(c1c, 1);
    void* c20 = src->curve20;
    self->curve20 = c20;
    if (c20) LOA_AddRefToAddress__FPvl(c20, 1);
    unsigned long n24 = src->n24;
    unsigned short fl = src->flags;
    self->n24 = n24;
    self->flags = fl;
}

// 801CFC40
// NONMATCHING: 92.1% vtable load register
extern "C" void* fn_801CFC40(void* mgr) {
    void* p = fn_8001CBD8(lbl_804A807C, 0x44);
    if (p) p = fn_801CF26C(p);
    void** vt = *(void***)((char*)p + 0xC);
    ((void (*)(void*, void*))vt[0x18 / 4])(p, mgr);
    return p;
}

// 801CF26C (defined after its caller fn_801CFC40: a small function defined earlier would be inlined into it)
extern "C" void* fn_801CF26C(void* self) {
    SLib_category_file* c = (SLib_category_file*)self;
    fn_801BCF10(self, 5);
    c->vptr_c = lbl_8044F8D4;
    c->n10 = 0;
    c->arr14 = 0;
    memset(c->a34, 0, 0x10);
    c->curve18 = 0;
    c->curve1c = 0;
    c->curve20 = 0;
    c->f2c = 0.0f;
    c->f30 = 0.0f;
    c->n24 = 0x80;
    c->f28 = 0.0f;
    return self;
}

// 801CFCA8
// NONMATCHING: 97.4% register allocation
unsigned long SLib_smx::u_GetRAMSize(unsigned long flag) const {
    unsigned long total = n10 * 4 + 0x70;
    long i;
    for (i = 0; i < n10; i++) total += fn_801D3BF8(arr14[i], flag);
    for (i = 0; i < 4; i++) {
        if (a34[i]) total += ((unsigned long (*)(void*, unsigned long))VS(a34[i], 0x2C))(a34[i], flag);
    }
    if (flag != 0) {
        if (curve18) total += fn_801D3548(curve18, 1);
        if (curve1c) total += fn_801D3548(curve1c, 1);
        if (curve20) total += fn_801D3548(curve20, 1);
    }
    return total;
}

// 801CFDA8
void* SLib_smx::pt_GetMorphInCurveRq() const {
    if (curve18 != 0) {
        if (curve20 != 0) return curve20;
    }
    return 0;
}

// 801CFDC8
// NONMATCHING: 98.6% register allocation
float SLib_smx::f_GetMorphInTimeRq() const {
    if (curve18 != 0 && curve20 != 0) {
        float t = f2c;
        if (t != 0.0f) return t;
        return *(float*)((char*)curve18 + 4);
    }
    return 0.0f;
}

// 801CFE00
long SLib_smx::i_GetFadeInVolume(float f, unsigned long* flags) const {
    if (curve18 != 0) {
        float v = fn_801D35C4(curve18, flags, f, f2c);
        return (long)(0.5f + (float)(100.0f * v));
    }
    *flags = 1;
    return 0;
}

// 801CFE60
long SLib_smx::i_GetFadeOutVolume(float f, unsigned long* flags) const {
    if (curve1c != 0) {
        float v = fn_801D35C4(curve1c, flags, f, f30);
        return (long)(0.5f + (float)(100.0f * v));
    }
    *flags = 1;
    return 0;
}

// 801CFEC0
float SLib_smx::f_GetMorphIn(float f) const {
    if (curve18 != 0 && curve20 != 0) {
        float v = fn_801D3558(curve20, f, f2c);
        SLib_Clamp<float>(v, 0.0f, 1.0f);
        return v;
    }
    return 1.0f;
}

// 801CFF20
float SLib_smx::f_GetMorphOut(float f) const {
    if (curve1c != 0 && curve20 != 0) {
        float v = 1.0f - fn_801D3558(curve20, f, f30);
        SLib_Clamp<float>(v, 0.0f, 1.0f);
        return v;
    }
    return 0.0f;
}

// 801CFF84
// NONMATCHING: 97.8% one instruction short
void SLib_smx_instance::tt_AuxInsert::Free() {
    unsigned long i;
    for (i = 0; i < n; i++) {
        if (arr[i]) fn_800403C4(lbl_804A807C, arr[i]);
        arr[i] = 0;
    }
    n = 0;
    if (arr) fn_800403C4(lbl_804A807C, arr);
    arr = 0;
    if (obj != 0) ((void (*)(void*, long))VS(obj, 8))(obj, 1);
    obj = 0;
}

// 801D0048
// NONMATCHING: 93.2% register for the zeroing loop end pointer
SLib_smx_instance::SLib_smx_instance() {
    fn_801C4968(this);
    vptr = __vt__17SLib_smx_instance;
    char* p = (char*)this + 0x244;
    state = 0;
    f234 = 0.0f;
    i238 = -10000;
    f23c = 0.0f;
    f240 = 0.0f;
    char* end = (char*)this + 0x274;
    do {
        ((tt_AuxInsert*)p)->n = 0;
        ((tt_AuxInsert*)p)->arr = 0;
        ((tt_AuxInsert*)p)->obj = 0;
        p += 0xC;
    } while ((unsigned long)p < (unsigned long)end);
}

// 801D00C4
// NONMATCHING: 98.6% register allocation
SLib_smx_instance::~SLib_smx_instance() {
    long i;
    vptr = __vt__17SLib_smx_instance;
    for (i = 0; i < 4; i++) {
        mgr->slot[i]->DelRequest(this);
        ins[i].Free();
    }
    fn_801C4B94(this, 0);
}

// 801D0170
// NONMATCHING: 99.0% branch layout of the clamp
extern "C" long fn_801D0170(SLib_smx_instance* self) {
    SLib_smx* sp = self->smp;
    SLib_smx* s = (sp->type == 5) ? sp : (SLib_smx*)0;
    long a = (short)s->n24;
    self->h19a = -1;
    unsigned short m1 = (unsigned short)(a >> 16);
    short x1 = (short)(a & ~m1);
    long d = (short)(0x100 - x1);
    unsigned short m2 = (unsigned short)(d >> 16);
    long lo = (m2 & 0x100) | (x1 & ~m2);
    short x2 = (short)lo;
    self->h198 = (short)(x2 | 0x2000);
    self->f240 = s->f28;
    self->CreateAuxInsert();
    self->state = 0;
    return 1;
}

// 801D0214
void SLib_smx_instance::Destroy() {
    long i;
    for (i = 0; i < 4; i++) ins[i].Free();
    fn_801C5938(this);
}

// 801D0268
// NONMATCHING: 94.6% register allocation in the count loops
void SLib_smx_instance::CreateAuxInsert() {
    SLib_smx* sp = smp;
    SLib_smx* s = (sp->type == 5) ? sp : (SLib_smx*)0;
    long i;
    for (i = 0; i < 4; i++) {
        SLib_aux_base* obj = s->a34[i];
        unsigned long j;
        if (obj != 0 && obj->count != 0) {
            ins[i].n = 0;
            for (j = 0; j < obj->count; j++) {
                if (((SLib_aux_user*)obj->arr[j])->b_IsSupported()) ins[i].n++;
            }
            if (ins[i].n != 0) {
                ins[i].obj = fn_801B7F34(obj);
                fn_801B7F80(ins[i].obj);
                ins[i].arr = (void**)fn_8001CBD8(lbl_804A807C, ins[i].n << 2);
                unsigned long k = 0;
                for (j = 0; j < obj->count; j++) {
                    if (((SLib_aux_user*)obj->arr[j])->b_IsSupported()) {
                        void* o = fn_8001CBD8(lbl_804A807C, 0x10);
                        if (o) o = __ct__22SLib_aux_user_instanceFPC13SLib_aux_user(o, obj->arr[j]);
                        ins[i].arr[k++] = o;
                    }
                }
            }
        }
    }
    NotifyAuxInsert(0);
}

// 801D03DC
void SLib_smx_instance::Play(unsigned long a) {
    ((SLib_instance*)this)->Play(a);
    NotifyAuxInsert(1);
    state = 1;
}

// 801D041C
// NONMATCHING: 98.3% one instruction short
void SLib_smx_instance::Stop() {
    char grp[0x2C];
    long i;
    __ct__10SLib_groupFv(grp);
    long kind = k14;
    if (kind == 3) {
        __dt__10SLib_groupFv(grp, -1);
        return;
    }
    if (kind == 2) {
        __dt__10SLib_groupFv(grp, -1);
        return;
    }
    for (i = 0; i < 4; i++) mgr->slot[i]->DelRequest(this);
    SLib_smx* sp = smp;
    SLib_smx* s = (sp->type == 5) ? sp : (SLib_smx*)0;
    NotifyAuxInsert(2);
    if (s->curve1c != 0) {
        state = 3;
        fn_801C6FE8(this, 3);
    } else {
        ((SLib_instance*)this)->Stop();
        state = 0;
    }
    f234 = 0.0f;
    f240 = (smp->type == 5 ? smp : (SLib_smx*)0)->f28;
    __dt__10SLib_groupFv(grp, -1);
}

// 801D0544
// NONMATCHING: 97.5% register allocation
bool SLib_smx_instance::u_PrivIsPlaying() {
    return ((bool (*)(void*))VS(this, 0x60))(this);
}
