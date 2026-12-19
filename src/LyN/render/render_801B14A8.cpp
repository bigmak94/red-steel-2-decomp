// Render "PNP" objects at 0x801B14A8-0x801B24F4 (material color-adjust nodes that follow the K3D visual instances).
// PNP object (ctor __ct__3PNPFv): +0x00 vptr, +0x0A u16 id, +0x18 owner OBJ*, +0x20 u16 flags (bit0 = active),
// +0x24/+0x28/+0x2C float color factors (0.5f), +0x30 u32, +0x34 VI list (data / stride +0x38 / count +0x40).
// Sub-record of fn_801B14A8/1564/1584/1704: +0x00 mode word, +0x04 sub-object (0x45c bytes: lists at +0x448 with
// stride +0x44C and count +0x454, flag +0x440, pointer +0x444), +0x08 float timer, +0x0C word.
// VM natives (fn_801B1940/1A48/1C28) pop into a state record: +0x24 key, +0x38 time, +0x40 vec3, +0x54 cosine.
// Modifiers (ViD::po_ModifierGetByType types 3/4/6/7) hold a K3D_VisualInstance at +0x20 (flags +0x08: 0x00100000
// = colors dirty, +0xC0 = material list).
#include "LyN/lyn.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

struct K3D_material_atomic;
struct K3D_VisualInstance;
struct ABGR_;
class PNP;

struct PNP_Upd { float f00; unsigned long f04; char b08[0x24]; char b2c[0x18]; char b44[0xc]; unsigned long cnt; void* a54; void* a58; void* a5c; };

extern char lbl_804A807C[0x480];          // heap manager of the buffers
extern char lbl_804B2904[];               // callback registry (ViD event list)
extern char lbl_8044EDC8[];               // PNP vtable
extern float lbl_8054DBAC;                // frame delta (TIME)
extern float lbl_8054DFCC;                // last time stamp
extern signed char lbl_8054DFD0;          // first-use flag of lbl_8054DFCC
extern void* lbl_8054DD84;                // universe
extern unsigned long lbl_8054DDF0;        // VM state base
extern char lbl_804A2130[0x40];
extern char lbl_804A2798[0x24];
extern char lbl_804A2900[0x18];
extern char lbl_804A29F0[0xc];
extern char lbl_804A2A68[0x28];          // list count word (global big enough for lis/addi addressing)
extern char lbl_804A2A90[0x240];
extern char lbl_804A4110[0x180];
extern char lbl_804A5010[0xc0];
extern "C" char** lbl_8054DE1C;           // VM stack: pointer per slot
extern "C" long lbl_8054DE20;             // VM stack: byte offset of the top
extern "C" long lbl_8054DE24;             // VM stack: slot count

extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* d, int c, unsigned long n);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_80076B78(unsigned long size);
extern "C" unsigned long fn_80076DE4(void* u, void* base, unsigned long hi, unsigned long lo);
extern "C" void* fn_801B0E74(void* lt, long flag);
extern "C" void* fn_801B0DFC(void* s);
extern "C" void fn_801B0D50(void* u);
extern "C" void fn_801B12B8(void* p, void* sub);
extern "C" void fn_80120F20(void* self);
extern "C" void fn_801210A4(void* self);
extern "C" void fn_8012107C(void* self, void* obj, void* x, unsigned long flags);
extern "C" void fn_80120F5C(void* self, unsigned long a, unsigned long b);
extern "C" void fn_80025028(void* list);
extern "C" void fn_80025044(void* list, long a);
extern "C" void fn_80025094(void* list, long a, long b, long c);
extern "C" void fn_80025120(void* list);
extern "C" void fn_80025170(void* list);
extern "C" unsigned long fn_80025638(void* list, void* x);
extern "C" void fn_80025230(void* list, void** x);
extern "C" void fn_80025B18(void* o, unsigned long key, void* payload);
extern "C" void* fn_800852EC(void* arr, unsigned long idx);
struct TOOarray;
class ViD {                                // lbl_8054DD84 (the universe) is a ViD
public:
    void* po_ModifierGetByType(TOOarray* arr, unsigned short type, unsigned long idx);
};
extern "C" void* po_GetModifier__21K3D_material_templateFUl(void* tmpl, unsigned long flag);
extern "C" void po_AddModifier__21K3D_material_templateFP21K3D_material_modifier(void* tmpl, void* m);
extern "C" void* i32_GetSubTexVarPointer__19K3D_material_atomicFUlUlUl(void* mat, unsigned long a, unsigned long b, unsigned long c);
extern "C" void ABGR_ColorCorrection__FP5ABGR_ffffUl(void* col, float f1, float f2, float f3, float f4, unsigned long k);
extern "C" void AddColor__33K3D_material_modifier_coloradjustFP18K3D_VisualInstanceP5ABGR_Ul(void* m, void* vi, void* buf, unsigned long n);
extern "C" void* __ct__33K3D_material_modifier_coloradjustFv(void* p);

// Dispatch view of PNP: slot k at vtable offset 8 + 4*k (slot 0 = deleting dtor, 14 = Apply, 25 = po_GetNewInstance).
struct PNPVt {
    virtual void s0(unsigned long flags);
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual PNP* s25(OBJ* obj, MDF* mdf);
};

class PNP {
public:
    void Reinit();
    void Destroy(unsigned long a, unsigned long b);
    PNP* po_GetNewInstance(OBJ* obj, MDF* mdf);
    PNP* po_Duplicate(OBJ* obj, unsigned long flags, MDF* mdf);
    void MTAApply(K3D_material_atomic* mat, K3D_VisualInstance* vi);
    void Apply();
    void ApplyAlways();
    void FillListsFromOBJ(OBJ* obj);
    void FillLists();
    void InvalidateAllColors();

    char pnp_pad00[0x34];
    char m_VIList[0x10];           // +0x34 VI list (data / stride +0x38 / count +0x40)
};

// Current VM handle at lbl_8054DDF0+0x2380C (next handle at +0x23810); a handle with bit 0 set is resolved first.
// Both handle parts are 15-bit unsigned shorts: the (unsigned short) casts on BOTH arguments are what matches.
#define PNP_RESOLVE_CUR() { \
    unsigned long v_ = *(unsigned long*)(lbl_8054DDF0 + 0x2380c); \
    if (v_ & 1) { \
        if (v_ & 0x10000) { \
            *(unsigned long*)(lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, FLD(char*, lbl_8054DD84, 0xc) + 0x18, (unsigned short)((v_ & 0xFFFF0000) >> 17), (unsigned short)((v_ & 0xFFFF) >> 1)); \
        } else { \
            *(unsigned long*)(lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(lbl_8054DDF0 + 0x23804) + 0x2c, (unsigned short)((v_ & 0xFFFF0000) >> 17), (unsigned short)((v_ & 0xFFFF) >> 1)); \
        } \
    } \
}


extern "C" void fn_801B14A8(char* p) {
    if (FLD(void*, p, 4)) {
        fn_801B0E74(FLD(void*, p, 4), 1);
        FLD(void*, p, 4) = 0;
    }
    void* s = fn_8001CBD8(lbl_804A807C, 0x45c);
    if (s) s = fn_801B0DFC(s);
    FLD(void*, p, 4) = s;
    FLD(unsigned long, s, 0x440) = FLD(unsigned long, lbl_8054DD84, 4) & 1 ? 1 : 0;
    char* u12 = FLD(char*, lbl_8054DD84, 0xc);
    if (u12) {
        FLD(unsigned long, FLD(void*, p, 4), 0x444) = *(unsigned long*)u12;
    } else {
        FLD(unsigned long, FLD(void*, p, 4), 0x444) = 0;
    }
    FLD(float, p, 8) = 0.0f;
    FLD(unsigned long, p, 0xc) = 0;
}

extern "C" void fn_801B1564(char* p) {
    if (!FLD(void*, p, 4)) return;
    FLD(float, p, 8) = 0.0f;
    FLD(unsigned long, p, 0xc) = 0;
}

extern "C" void fn_801B1584(char* p) {
    if (lbl_8054DFD0 == 0) {
        lbl_8054DFCC = lbl_8054DBAC;
        lbl_8054DFD0 = 1;
    }
    PNP_Upd u;
    fn_801B0D50(&u);
    u.f00 = lbl_8054DBAC - FLD(float, p, 8);
    u.f04 = *(unsigned long*)(lbl_804A2130 + 0x10);
    memcpy(u.b08, lbl_804A2798, 0x24);
    memcpy(u.b2c, lbl_804A2900, 0x18);
    memcpy(u.b44, lbl_804A29F0, 0xc);
    u.cnt = *(unsigned long*)lbl_804A2A68;
    if ((long)u.cnt > 0) {
        u.a54 = fn_8001CBD8(lbl_804A807C, 0x240);
        memcpy(u.a54, lbl_804A2A90, 0x240);
        u.a58 = fn_8001CBD8(lbl_804A807C, 0x180);
        memcpy(u.a58, lbl_804A4110, 0x180);
        u.a5c = fn_8001CBD8(lbl_804A807C, 0xc0);
        memcpy(u.a5c, lbl_804A4110, 0xc0);
    }
    char* sub = FLD(char*, p, 4);
    // Both arms append the record; the original keeps two copies of the call, and the address-of-member form in
    // the second arm stops the compiler from merging them.
    if (FLD(unsigned long, sub, 0x454) == 0) {
        fn_80025230(sub + 0x448, (void**)&u);
    } else {
        fn_80025230(&FLD(char, sub, 0x448), (void**)&u);
    }
    if (lbl_8054DBAC - lbl_8054DFCC > 10.0f) {
        lbl_8054DFCC = lbl_8054DBAC;
        fn_801B12B8(p, FLD(char*, p, 4) + 0x400);
    }
}

// Time-record search: the first record whose time stamp is after dt is loaded back into the global state; when
// no record is that late (the loop runs out), a mode word of 2 is reset to 0.
extern "C" void fn_801B1704(char* p) {
    float dt = lbl_8054DBAC - FLD(float, p, 8);
    char* sub = FLD(char*, p, 4);
    unsigned long n = FLD(unsigned long, sub, 0x454);
    unsigned long notFound = 1;
    for (unsigned long i = 0; i < n; i++) {
        char* rec = FLD(char*, sub, 0x448) + i * FLD(unsigned long, sub, 0x44c);
        if (FLD(float, rec, 0) > dt) {
            *(unsigned long*)(lbl_804A2130 + 0x10) = *(unsigned long*)(rec + 4);
            memcpy(lbl_804A2798, rec + 8, 0x24);
            memcpy(lbl_804A2900, rec + 0x2c, 0x18);
            memcpy(lbl_804A29F0, rec + 0x44, 0xc);
            *(unsigned long*)lbl_804A2A68 = *(unsigned long*)(rec + 0x50);
            if ((long)*(unsigned long*)(rec + 0x50) > 0) {
                memcpy(lbl_804A2A90, *(void**)(rec + 0x54), 0x240);
                memcpy(lbl_804A4110, *(void**)(rec + 0x58), 0x180);
                memcpy(lbl_804A5010, *(void**)(rec + 0x5c), 0xc0);
            }
            notFound = 0;
            break;
        }
    }
    if (notFound && FLD(long, p, 0) == 2) {
        FLD(unsigned long, p, 0) = 0;
    }
}

extern "C" char* fn_801B1940(char* pc);
extern "C" char* fn_801B1A48(char* pc);
extern "C" char* fn_801B1C28(char* pc);

extern "C" void fn_801B1844(char* p) {
    struct CB { void* fn; unsigned long key; unsigned long x; };
    CB c1;
    memset(&c1, 0, 0xc);
    c1.fn = (void*)fn_801B1940;
    c1.key = FLD(unsigned short, p, 0xa) + 0x10000;
    fn_80025B18(lbl_804B2904, c1.key, &c1);
    CB c2;
    memset(&c2, 0, 0xc);
    c2.fn = (void*)fn_801B1A48;
    c2.key = FLD(unsigned short, p, 0xa) + 0x20000;
    fn_80025B18(lbl_804B2904, c2.key, &c2);
    CB c3;
    memset(&c3, 0, 0xc);
    c3.fn = (void*)fn_801B1C28;
    c3.key = FLD(unsigned short, p, 0xa) + 0x30000;
    fn_80025B18(lbl_804B2904, c3.key, &c3);
}

// State record (VM target of the natives): +0x24 key, +0x38 time, +0x40 vec3, +0x54 cosine, +0x58/5C/60 floats, +0x70 word.
extern "C" void fn_801B190C(char* st, unsigned long v) {
    if (FLD(unsigned long, st, 0x24) != v && v != 0) {
        FLD(float, st, 0x60) = 0.0f;
        FLD(float, st, 0x5c) = 0.0f;
        FLD(float, st, 0x58) = 0.0f;
    }
    FLD(unsigned long, st, 0x24) = v;
    FLD(unsigned long, st, 0x70) = 0;
}

extern "C" char* fn_801B1940(char* pc) {
    PNP_RESOLVE_CUR();
    char* st = (char*)*(unsigned long*)(lbl_8054DDF0 + 0x2380c);
    *(unsigned long*)(lbl_8054DDF0 + 0x2380c) = *(unsigned long*)(lbl_8054DDF0 + 0x23810);
    lbl_8054DE20 -= 4;
    unsigned long n = lbl_8054DE24 - 1;
    lbl_8054DE24 = n;
    unsigned long v = *(unsigned long*)lbl_8054DE1C[n];
    fn_801B190C(st, v);
    return pc + 4;
}

extern "C" void fn_801B1A34(char* st, MTH_tt_Vector3* src) {
    MTH_M_VecCopy((MTH_tt_Vector3*)(st + 0x40), src);
}

extern "C" char* fn_801B1A48(char* pc) {
    PNP_RESOLVE_CUR();
    char* st = (char*)*(unsigned long*)(lbl_8054DDF0 + 0x2380c);
    *(unsigned long*)(lbl_8054DDF0 + 0x2380c) = *(unsigned long*)(lbl_8054DDF0 + 0x23810);
    lbl_8054DE20 -= 0xc;
    unsigned long n = lbl_8054DE24 - 1;
    lbl_8054DE24 = n;
    fn_801B1A34(st, (MTH_tt_Vector3*)lbl_8054DE1C[n]);
    return pc + 4;
}


// Engine fast cosine (same inline expansion as MTH_FloatCos_C / fn_80038438): Wml FastCos1 polynomial on
// [0, pi/2], folded by quadrant. Stores the angle at +0x38 and its cosine at +0x54. The original accumulates in one
// register (no live-range splitting): opt_lifetimes off, variables declared in register order (u pi a k3..k7 r).
#pragma push
#pragma opt_lifetimes off
extern "C" void fn_801B1B38(char* st, float x) {
    float u, pi, a, k3, k4, k5, k6, k7, r;
    FLD(float, st, 0x38) = x;
    a = (float)(double)x;
    if (a < 0.0f) a = -a;
    pi = 3.14159274f;
    r = -2.60500002e-07f;
    k3 = 2.47609005e-05f;
    k4 = 0.00138883968f;
    k5 = 0.0416666418f;
    k6 = 0.5f;
    k7 = 1.0f;
    if (a <= pi) {
        if (a <= 1.57079637f) {
            u = a * a;
            r = r * u + k3;
            r = r * u - k4;
            r = r * u + k5;
            r = r * u - k6;
            r = r * u + k7;
        } else {
            u = 1.57079637f - (a - 1.57079637f);
            u = u * u;
            r = r * u + k3;
            r = r * u - k4;
            r = r * u + k5;
            r = r * u - k6;
            r = r * u + k7;
            r = -r;
        }
    } else if (a < 4.71238899f) {
        u = a - pi;
        u = u * u;
        r = r * u + k3;
        r = r * u - k4;
        r = r * u + k5;
        r = r * u - k6;
        r = r * u + k7;
        r = -r;
    } else {
        u = 1.57079637f - (a - 4.71238899f);
        u = u * u;
        r = r * u + k3;
        r = r * u - k4;
        r = r * u + k5;
        r = r * u - k6;
        r = r * u + k7;
    }
    FLD(float, st, 0x54) = r;
}
#pragma pop

extern "C" char* fn_801B1C28(char* pc) {
    PNP_RESOLVE_CUR();
    char* st = (char*)*(unsigned long*)(lbl_8054DDF0 + 0x2380c);
    *(unsigned long*)(lbl_8054DDF0 + 0x2380c) = *(unsigned long*)(lbl_8054DDF0 + 0x23810);
    lbl_8054DE20 -= 4;
    unsigned long n = lbl_8054DE24 - 1;
    lbl_8054DE24 = n;
    float f = *(float*)lbl_8054DE1C[n];
    fn_801B1B38(st, f);
    return pc + 4;
}

// The vptr is stored right after the base ctor call (like a compiler-generated ctor), then the members.
extern "C" char* __ct__3PNPFv(char* self) {
    fn_80120F20(self);
    *(char**)self = lbl_8044EDC8;
    FLD(unsigned short, self, 0x20) = 0;
    FLD(unsigned short, self, 0x22) = 0;
    FLD(float, self, 0x24) = 0.5f;
    FLD(float, self, 0x28) = 0.5f;
    FLD(float, self, 0x2c) = 0.5f;
    FLD(unsigned long, self, 0x30) = 0;
    fn_80025028(self + 0x34);
    FLD(unsigned short, self, 0xa) = 0x42;
    fn_80025094(self + 0x34, 4, 0xa, 0);
    return self;
}

extern "C" PNP* fn_801B1D9C(OBJ* obj, MDF* mdf) {
    PNP* x;
    if (mdf) {
        x = (PNP*)mdf;
    } else {
        x = (PNP*)fn_80076B78(0x48);
        if (x) x = (PNP*)__ct__3PNPFv((char*)x);
    }
    FLD(OBJ*, x, 0x18) = obj;
    x->FillLists();
    x->InvalidateAllColors();
    return x;
}

PNP* PNP::po_GetNewInstance(OBJ* obj, MDF* mdf) {
    return fn_801B1D9C(obj, mdf);
}

void PNP::Reinit() {
    fn_801210A4(this);
    FillLists();
}

void PNP::Destroy(unsigned long a, unsigned long b) {
    if (b == 0) {
        fn_80025120((char*)this + 0x34);
        fn_80120F5C(this, a, b);
        if (a && this) ((PNPVt*)this)->s0(1);
    }
}

extern "C" char* __dt__3PNPFv(char* self, short flags) {
    if (self) {
        fn_80025044(self + 0x34, -1);
        if (flags > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

PNP* PNP::po_Duplicate(OBJ* obj, unsigned long flags, MDF* mdf) {
    PNP* x = ((PNPVt*)this)->s25(obj, mdf);
    FLD(unsigned short, x, 0x20) = FLD(unsigned short, this, 0x20);
    FLD(float, x, 0x24) = FLD(float, this, 0x24);
    FLD(float, x, 0x28) = FLD(float, this, 0x28);
    FLD(float, x, 0x2c) = FLD(float, this, 0x2c);
    fn_8012107C(this, obj, x, flags);
    return x;
}

void PNP::MTAApply(K3D_material_atomic* mat, K3D_VisualInstance* vi) {
    if (!mat) return;
    unsigned char buf[16];
    unsigned long i;
    unsigned long k;
    for (i = 0; i < FLD(unsigned short, mat, 2); i++) {
        char* tm = FLD(char**, mat, 0xc)[i];
        if (!tm) continue;
        for (k = 0; k < 4; k++) {
            char* p = (char*)i32_GetSubTexVarPointer__19K3D_material_atomicFUlUlUl(mat, i, k, 0xa0001);
            if (p) {
                buf[k * 4 + 0] = p[0];
                buf[k * 4 + 1] = p[1];
                buf[k * 4 + 2] = p[2];
                buf[k * 4 + 3] = p[3];
                ABGR_ColorCorrection__FP5ABGR_ffffUl(buf + k * 4, FLD(float, this, 0x24), FLD(float, this, 0x28),
                                                     FLD(float, this, 0x2c), 0.5f, FLD(unsigned long, this, 0x30));
            }
        }
        void* m = po_GetModifier__21K3D_material_templateFUl(tm, 1);
        if (m) AddColor__33K3D_material_modifier_coloradjustFP18K3D_VisualInstanceP5ABGR_Ul(m, vi, buf, 4);
    }
}

struct PNP_Ent8 { char* p; long x; };
void PNP::Apply() {
    if (!(FLD(unsigned short, this, 0x20) & 1)) return;
    unsigned long i;
    unsigned long j;
    char* M;
    for (i = 0; i < FLD(unsigned long, this, 0x40); i++) {
        char* vi = *(char**)(FLD(char*, this, 0x34) + i * FLD(unsigned long, this, 0x38));
        if (!(FLD(unsigned long, vi, 8) & 0x100000)) {
            M = FLD(char*, vi, 0xc0);
            for (j = 0; j < FLD(unsigned short, M, 2); j++) {
                MTAApply((K3D_material_atomic*)FLD(char**, M, 4)[j], (K3D_VisualInstance*)vi);
            }
            for (j = 0; j < FLD(unsigned long, vi, 0x17c); j++) {
                MTAApply((K3D_material_atomic*)FLD(PNP_Ent8*, vi, 0x178)[j].p, (K3D_VisualInstance*)vi);
            }
            FLD(unsigned long, vi, 8) |= 0x100000;
        }
    }
}

void PNP::ApplyAlways() {
    ((PNPVt*)this)->s14();
}

// po_ModifierGetByType on the modifier array of an OBJ (+0x2c); the inline wrapper gives the original argument order.
inline char* PNP_ModGet(OBJ* o, unsigned short type, unsigned long idx) { return (char*)((ViD*)lbl_8054DD84)->po_ModifierGetByType((TOOarray*)((char*)o + 0x2c), type, idx); }

// Collects the K3D_VisualInstance (+0x20) of every type-3 modifier of obj into the VI list (+0x34), and gives
// each material template of its materials a color-adjust modifier if it has none yet.
void PNP::FillListsFromOBJ(OBJ* obj) {
    char* M;
    unsigned long i = 0;
    while ((M = PNP_ModGet(obj, 3, i++)) != 0) {
        void* xv = M + 0x20;
        FLD(unsigned long, xv, 8) &= ~0x100000UL;
        if (fn_80025638(m_VIList, xv) != 0xFFFFFFFF) continue;
        fn_80025230(m_VIList, &xv);
        char* L = FLD(char*, xv, 0xc0);
        for (unsigned long k = 0; k < FLD(unsigned short, L, 2); k++) {
            if (!FLD(char**, L, 4)[k]) continue;
            for (unsigned long m = 0; m < FLD(unsigned short, FLD(char**, L, 4)[k], 2); m++) {
                char* mod = FLD(char**, FLD(char**, L, 4)[k], 0xc)[m];
                if (!mod) continue;
                if (po_GetModifier__21K3D_material_templateFUl(mod, 1)) continue;
                void* nm = fn_80076B78(0x40);
                if (nm) nm = __ct__33K3D_material_modifier_coloradjustFv(nm);
                po_AddModifier__21K3D_material_templateFP21K3D_material_modifier(mod, nm);
            }
        }
    }
}

// Rebuilds the VI list from the owner OBJ (+0x18) and the OBJs referenced by its modifiers of type 4 (object
// list: external TOOarray at +0x20 or inline array +0x24/+0x28/+0x30), 6 (indexed via fn_800852EC) and 7.
void PNP::FillLists() {
    fn_80025170(m_VIList);
    if (!(FLD(unsigned short, this, 0x20) & 1)) return;
    FillListsFromOBJ(FLD(OBJ*, this, 0x18));
    char* M;
    unsigned long i;
    unsigned long j;
    {
        char* M;
        i = 0;
        while ((M = (char*)PNP_ModGet(FLD(OBJ*, this, 0x18), 4, i++)) != 0) {
            if (FLD(char*, M, 0x20)) {
                for (j = 0; j < FLD(unsigned long, FLD(char*, M, 0x20), 0xc); j++) {
                    char* P = FLD(char*, M, 0x20);
                    FillListsFromOBJ(*(OBJ**)(FLD(char*, P, 0) + j * FLD(unsigned long, P, 4)));
                }
            } else {
                for (j = 0; j < FLD(unsigned long, M, 0x30); j++) {
                    FillListsFromOBJ(*(OBJ**)(FLD(char*, M, 0x24) + j * FLD(unsigned long, M, 0x28)));
                }
            }
        }
    }
    {
        i = 0;
        while ((M = (char*)PNP_ModGet(FLD(OBJ*, this, 0x18), 6, i++)) != 0) {
            for (j = 0; j < FLD(unsigned long, M, 0x30); j++) {
                OBJ* e = (OBJ*)fn_800852EC(M, j);
                if (e) FillListsFromOBJ(e);
            }
        }
    }
    {
        unsigned long j;
        char* M;
        i = 0;
        while ((M = (char*)PNP_ModGet(FLD(OBJ*, this, 0x18), 7, i++)) != 0) {
            if (FLD(char*, M, 0x20) && FLD(char*, M, 0x30)) {
                for (j = 0; j < FLD(unsigned long, FLD(char*, M, 0x30), 0x30); j++) {
                    OBJ* e = (OBJ*)fn_800852EC(FLD(char*, M, 0x30), j);
                    if (e) FillListsFromOBJ(e);
                }
            }
        }
    }
}

void PNP::InvalidateAllColors() {
    for (unsigned long i = 0; i < FLD(unsigned long, this, 0x40); i++) {
        char* v = *(char**)(FLD(char*, this, 0x34) + i * FLD(unsigned long, this, 0x38));
        FLD(unsigned long, v, 8) &= ~0x100000UL;
    }
}
