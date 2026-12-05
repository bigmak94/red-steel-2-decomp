// AFX post-effect objects (80290F30-80291B3C): external buffer wrapper, AFX_S buffer init, PerObject base,
// BigBlur, DepthBlur, ColorCorrection, Remanence, GodRay, Glow. Layouts follow the asm (char padding);
// vtables are referenced by their labels. Parameter tables (K3D_HLSL_tt_StoreVar, stride 0x1c): name at 0,
// type byte at 5, source pointer at 0xc, output slot pointer at 0x18 (type 4 = float, 3 = word, 6 = Vector3).
#include "LyN/lyn.h"

#pragma pool_data on

enum _GXTexFmt { _GX_TexFmt_Unused = 0 };
struct AFX_S_Buffers {
    void FB_CopyEFB(unsigned long, unsigned char, unsigned long, _GXTexFmt, unsigned long, unsigned long);
};
struct K3D_HLSL_tt_StoreVar;

struct AFX_Param_ {
    const char* name;                       // 0x00
    unsigned char pad4;                     // 0x04
    unsigned char type;                     // 0x05
    char pad6[6];
    void* src;                              // 0x0c
    char pad10[8];
    void* dst;                              // 0x18
};

extern "C" long fn_8003C4D4(const char* a, const char* b);      // string compare: nonzero on match
extern "C" void fn_800403C4(void* mgr, void* p);                // heap free (mgr = lbl_804A807C)
extern "C" void* memset_generic(void* p, int c, unsigned long n);
extern "C" void fn_8028797C(void* buffers);                     // called before a buffer slot is cleared

extern char lbl_804A807C[];
extern char* lbl_8054E178;                                      // global render object (+0x870/+0x874 used)
extern float lbl_8054F060;                                      // 0.0f
extern float lbl_8054F078;                                      // 1.0f
extern float lbl_8054F080;                                      // -1.0f
extern float lbl_8054F0DC;                                      // 0.5f
extern float lbl_8054F218;                                      // 4.0f
extern float lbl_8054FDF0;                                      // 0.0015625f
extern double lbl_805500A0;                                     // 0.0015625 (double)
extern float lbl_805500A8;                                      // 0.085f
extern char __vt__14AFX_S_External[];
extern char __vt__15AFX_S_PerObject[];
extern char __vt__13AFX_S_BigBlur[];
extern char __vt__15AFX_S_DepthBlur[];
extern char lbl_80471264[];                                     // vtable: ColorCorrection
extern char lbl_80471240[];                                     // vtable: Remanence
extern char lbl_8047121C[];                                     // vtable: GodRay
extern char lbl_804711B0[];                                     // vtable: Glow

extern "C" void fn_80290FCC(void* o);                           // AFX_S_PerObject ctor (defined below)
extern "C" void* fn_80291010(void* o, short flags);             // AFX_S_PerObject dtor (defined below)

// Buffer wrapper: 8 locked flags at 0x18.
struct AFX_S_External {
    void* vt;                               // 0x00
    char p04[4];
    AFX_S_Buffers* buffers;                 // 0x08
    char p0c[0xc];
    unsigned long slot[8];                  // 0x18
    AFX_S_External();
    ~AFX_S_External();
    void UnlockBuffer(unsigned long i);
    unsigned long b_IsBufferLocked(unsigned long i);
    void RetreiveEFB(unsigned long, unsigned char, unsigned long, _GXTexFmt, unsigned long, unsigned long);
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

struct AFX_S {
    char p00[4];
    unsigned long x04;                      // 0x04
    AFX_S_Buffers* buf;                     // 0x08
    char p0c[4];
    unsigned long x10;                      // 0x10
    unsigned long x14;                      // 0x14
    long b_Init(AFX_S_Buffers* b);
};

// Per-object base (vtable, flags at 0x18, float defaults).
struct AFX_S_PerObject {
    void* vt;                               // 0x00
    char p04[4];
    unsigned long x08;                      // 0x08
    char p0c[0xc];
    short h18, h1a, h1c, h1e;               // 0x18..0x1f
    float f20, f24, f28, f2c;               // 0x20..0x2f
};

struct AFX_S_BigBlur {
    void* vt;                               // 0x00
    char p04[4];
    unsigned long x08;                      // 0x08
    unsigned long w0c;                      // 0x0c
    char p10[8];
    float f18;                              // 0x18
    AFX_S_BigBlur();
    ~AFX_S_BigBlur();
    void SetParamsFromVars(K3D_HLSL_tt_StoreVar* table, unsigned long n, unsigned long bind);
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

struct AFX_S_DepthBlur {
    void* vt;                               // 0x00
    char p04[4];
    unsigned long x08;                      // 0x08
    unsigned long w0c;                      // 0x0c
    char p10[8];
    float f18, f1c, f20;                    // 0x18, 0x1c, 0x20
    unsigned long x24;                      // 0x24
    AFX_S_DepthBlur();
    ~AFX_S_DepthBlur();
    void SetParamsFromVars(K3D_HLSL_tt_StoreVar* table, unsigned long n, unsigned long bind);
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

struct AFX_S_ColorCorrection {
    void* vt;                               // 0x00
    char p04[4];
    unsigned long x08;                      // 0x08
    unsigned long w0c;                      // 0x0c
    char p10[8];
    float f18, f1c, f20, f24, f28, f2c;     // 0x18..0x2f
    MTH_tt_Vector3 v30;                     // 0x30 (copied with operator=)
    float f3c;                              // 0x3c
    AFX_S_ColorCorrection();
    ~AFX_S_ColorCorrection();
    void SetParamsFromVars(K3D_HLSL_tt_StoreVar* table, unsigned long n, unsigned long bind);
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

struct AFX_S_Remanence {
    void* vt;                               // 0x00
    char p04[4];
    unsigned long x08;                      // 0x08
    unsigned long w0c;                      // 0x0c
    char p10[8];
    float f18, f1c;                         // 0x18, 0x1c
    AFX_S_Remanence();
    ~AFX_S_Remanence();
    void SetParamsFromVars(K3D_HLSL_tt_StoreVar* table, unsigned long n, unsigned long bind);
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

struct AFX_S_GodRay {
    void* vt;                               // 0x00
    char p04[4];
    unsigned long x08;                      // 0x08
    unsigned long w0c;                      // 0x0c
    char p10[8];
    MTH_tt_Vector3 v18;                     // 0x18 light direction (default 0,-1,0)
    float f24, f28, f2c, f30;               // 0x24..0x33
    AFX_S_GodRay();
    ~AFX_S_GodRay();
    void SetParamsFromVars(K3D_HLSL_tt_StoreVar* table, unsigned long n, unsigned long bind);
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

struct AFX_S_Glow {
    void* vt;                               // 0x00 (base AFX_S_PerObject layout 0x00..0x2f)
    char p04[0x30];
    char m34[12];                           // 0x34: memset to -1
    float f40, f44;                         // 0x40, 0x44
    AFX_S_Glow();
    ~AFX_S_Glow();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

// ---- AFX_S_External ----

void AFX_S_External::UnlockBuffer(unsigned long i) {
    fn_8028797C(buffers);
    slot[i] = 0;
}

unsigned long AFX_S_External::b_IsBufferLocked(unsigned long i) {
    if (i <= 7) return slot[i];
    return 0;
}

void AFX_S_External::RetreiveEFB(unsigned long a, unsigned char b, unsigned long c, _GXTexFmt fmt,
                                 unsigned long d, unsigned long e) {
    buffers->FB_CopyEFB(a, b, c, fmt, d, e);
}

// ---- AFX_S ----

long AFX_S::b_Init(AFX_S_Buffers* b) {
    x10 = *(unsigned long*)(lbl_8054E178 + 0x870);
    x14 = *(unsigned long*)(lbl_8054E178 + 0x874);
    buf = b;
    x04 = 0;
    return 1;
}

// ---- AFX_S_External ctor / dtor ----

AFX_S_External::AFX_S_External() {
    buffers = 0;
    vt = __vt__14AFX_S_External;
}

AFX_S_External::~AFX_S_External() {
}

// ---- AFX_S_BigBlur ----

// NONMATCHING: 73% vptr/zero register choice and store order differ
AFX_S_BigBlur::AFX_S_BigBlur() {
    void* v = __vt__13AFX_S_BigBlur;
    float z = lbl_8054F060;
    unsigned long zero = 0;
    vt = v;
    x08 = zero;
    f18 = z;
}

AFX_S_BigBlur::~AFX_S_BigBlur() {
}

// NONMATCHING: 98.6% loop-invariant register allocation differs
void AFX_S_BigBlur::SetParamsFromVars(K3D_HLSL_tt_StoreVar* table, unsigned long n, unsigned long bind) {
    if (table) {
        for (unsigned long i = 0; i < n; i++) {
            AFX_Param_* e = (AFX_Param_*)((char*)table + i * 0x1c);
            if (e->type == 4) {
                if (fn_8003C4D4(e->name, "BigBlurFactor")) {
                    f18 = *(float*)e->src;
                    if (bind) e->dst = (char*)this + 0x18;
                }
            } else if (e->type == 3) {
                if (fn_8003C4D4(e->name, "shellnumber")) {
                    w0c = *(unsigned long*)e->src;
                }
            }
        }
    }
}

// ---- AFX_S_DepthBlur ----

// NONMATCHING: 86.7% constant load and store scheduling differ
AFX_S_DepthBlur::AFX_S_DepthBlur() {
    float z0 = lbl_8054F060;
    void* v = __vt__15AFX_S_DepthBlur;
    float z1 = lbl_8054F078;
    x08 = 0;
    vt = v;
    f18 = z1;
    f1c = z0;
    f20 = z0;
    w0c = 1;
    x24 = 4;
}

AFX_S_DepthBlur::~AFX_S_DepthBlur() {
}

// NONMATCHING: 82.8% clamp uses a branch (target uses fsel), constants not hoisted
void AFX_S_DepthBlur::SetParamsFromVars(K3D_HLSL_tt_StoreVar* table, unsigned long n, unsigned long bind) {
    if (table) {
        for (unsigned long i = 0; i < n; i++) {
            AFX_Param_* e = (AFX_Param_*)((char*)table + i * 0x1c);
            if (e->type == 4) {
                if (fn_8003C4D4(e->name, "ZEnd")) {
                    f18 = *(float*)e->src;
                    if (bind) e->dst = (char*)this + 0x18;
                } else if (fn_8003C4D4(e->name, "ZStart")) {
                    f1c = *(float*)e->src;
                    if (bind) e->dst = (char*)this + 0x1c;
                } else if (fn_8003C4D4(e->name, "BigBlurFactor")) {
                    float v = *(float*)e->src;
                    f20 = (v - lbl_8054FDF0 >= 0.0f) ? v : lbl_805500A0;
                    if (bind) e->dst = (char*)this + 0x20;
                }
            } else if (e->type == 3) {
                if (fn_8003C4D4(e->name, "shellnumber")) {
                    w0c = *(unsigned long*)e->src;
                }
            }
        }
    }
}

// ---- AFX_S_ColorCorrection ----

// NONMATCHING: 98.8% register allocation for constants differs
AFX_S_ColorCorrection::AFX_S_ColorCorrection() {
    float h = lbl_8054F0DC;
    float o = lbl_8054F078;
    x08 = 0;
    vt = lbl_80471264;
    f18 = h;
    f1c = h;
    f20 = h;
    f24 = o;
    f28 = o;
    f2c = o;
    w0c = 1;
    memset_generic(&v30, 0, 0xc);
    f3c = lbl_8054F060;
}

AFX_S_ColorCorrection::~AFX_S_ColorCorrection() {
}

// Shared param-table walk for ColorCorrection (not inlined: called from elsewhere by address).
// NONMATCHING: 98.5% struct copy is a bl to MTH_tt_Vector3::operator= (emitted locally); register choice differs
extern "C" void fn_802914E0(AFX_S_ColorCorrection* self, K3D_HLSL_tt_StoreVar* table, unsigned long n,
                            unsigned long bind) {
    if (table) {
        for (unsigned long i = 0; i < n; i++) {
            AFX_Param_* e = (AFX_Param_*)((char*)table + i * 0x1c);
            if (e->type == 6) {
                if (fn_8003C4D4(e->name, "vcoloradd")) {
                    self->v30 = *(MTH_tt_Vector3*)e->src;
                    if (bind) e->dst = (char*)self + 0x30;
                }
            } else if (e->type == 4) {
                if (fn_8003C4D4(e->name, "colorbrightness")) {
                    self->f18 = *(float*)e->src;
                    if (bind) e->dst = (char*)self + 0x18;
                } else if (fn_8003C4D4(e->name, "factorbrightness")) {
                    self->f24 = *(float*)e->src;
                    if (bind) e->dst = (char*)self + 0x24;
                } else if (fn_8003C4D4(e->name, "colorsaturation")) {
                    self->f1c = *(float*)e->src;
                    if (bind) e->dst = (char*)self + 0x1c;
                } else if (fn_8003C4D4(e->name, "factorsaturation")) {
                    self->f28 = *(float*)e->src;
                    if (bind) e->dst = (char*)self + 0x28;
                } else if (fn_8003C4D4(e->name, "colorcontrast")) {
                    self->f20 = *(float*)e->src;
                    if (bind) e->dst = (char*)self + 0x20;
                } else if (fn_8003C4D4(e->name, "factorcontrast")) {
                    self->f2c = *(float*)e->src;
                    if (bind) e->dst = (char*)self + 0x2c;
                } else if (fn_8003C4D4(e->name, "coloraddcoef")) {
                    self->f3c = *(float*)e->src;
                    if (bind) e->dst = (char*)self + 0x3c;
                }
            }
        }
    }
}

// ---- AFX_S_Remanence ----

// NONMATCHING: 59% float register assignment and store order differ
AFX_S_Remanence::AFX_S_Remanence() {
    void* v = lbl_80471240;
    float h = lbl_8054F0DC;
    float m = lbl_805500A8;
    x08 = 0;
    vt = v;
    f18 = h;
    f1c = m;
}

AFX_S_Remanence::~AFX_S_Remanence() {
}

// NONMATCHING: 98.6% register allocation in the loop differs
void AFX_S_Remanence::SetParamsFromVars(K3D_HLSL_tt_StoreVar* table, unsigned long n, unsigned long bind) {
    if (table) {
        for (unsigned long i = 0; i < n; i++) {
            AFX_Param_* e = (AFX_Param_*)((char*)table + i * 0x1c);
            if (e->type == 4) {
                if (fn_8003C4D4(e->name, "glowfactor")) {
                    f18 = *(float*)e->src;
                    if (bind) e->dst = (char*)this + 0x18;
                } else if (fn_8003C4D4(e->name, "bigblurfactor")) {
                    f1c = *(float*)e->src;
                    if (bind) e->dst = (char*)this + 0x1c;
                }
            } else if (e->type == 3) {
                if (fn_8003C4D4(e->name, "shellnumber")) {
                    w0c = *(unsigned long*)e->src;
                }
            }
        }
    }
}

// ---- AFX_S_GodRay ----

// NONMATCHING: 86.5% float register assignment and load order differ
AFX_S_GodRay::AFX_S_GodRay() {
    float four = lbl_8054F218;
    float one = lbl_8054F078;
    void* v = lbl_8047121C;
    float m1 = lbl_8054F080;
    float zero = lbl_8054F060;
    x08 = 0;
    vt = v;
    v18.x = zero;
    v18.y = m1;
    v18.z = zero;
    f24 = one;
    f28 = four;
    f2c = one;
    f30 = one;
}

AFX_S_GodRay::~AFX_S_GodRay() {
}

// NONMATCHING: 97.9% register allocation in the loop differs
void AFX_S_GodRay::SetParamsFromVars(K3D_HLSL_tt_StoreVar* table, unsigned long n, unsigned long bind) {
    if (table) {
        for (unsigned long i = 0; i < n; i++) {
            AFX_Param_* e = (AFX_Param_*)((char*)table + i * 0x1c);
            if (e->type == 6) {
                if (fn_8003C4D4(e->name, "lightdir")) {
                    v18 = *(MTH_tt_Vector3*)e->src;
                    if (bind) e->dst = (char*)this + 0x18;
                }
            } else if (e->type == 4) {
                if (fn_8003C4D4(e->name, "resizefactor")) {
                    f28 = *(float*)e->src;
                    if (bind) e->dst = (char*)this + 0x28;
                } else if (fn_8003C4D4(e->name, "blendfactor")) {
                    f2c = *(float*)e->src;
                    if (bind) e->dst = (char*)this + 0x2c;
                } else if (fn_8003C4D4(e->name, "multiplicator")) {
                    f30 = *(float*)e->src;
                    if (bind) e->dst = (char*)this + 0x30;
                }
            } else if (e->type == 3) {
                if (fn_8003C4D4(e->name, "shellnumber")) {
                    w0c = *(unsigned long*)e->src;
                }
            }
        }
    }
}

// ---- AFX_S_Glow ----

// NONMATCHING: 94.5% store order around memset differs
AFX_S_Glow::AFX_S_Glow() {
    fn_80290FCC(this);
    float z = lbl_8054F060;
    void* v = lbl_804711B0;
    vt = v;
    f40 = z;
    f44 = z;
    memset_generic(m34, -1, 12);
}

AFX_S_Glow::~AFX_S_Glow() {
    fn_80291010(this, 0);
}

// Out of address order on purpose: small callees defined before their callers would be inlined,
// but the originals call them with bl (fn_80290FCC from the Glow ctor, fn_80291010 from the Glow dtor).

// 80290FCC AFX_S_PerObject ctor
// NONMATCHING: 76% float register assignment and store scheduling differ
extern "C" void fn_80290FCC(void* o) {
    AFX_S_PerObject* p = (AFX_S_PerObject*)o;
    float c1;
    float c0 = lbl_8054F060;
    c1 = lbl_8054F078;
    p->x08 = 0;
    p->vt = __vt__15AFX_S_PerObject;
    p->h18 = 0;
    p->h1a = 0;
    p->h1c = 1;
    p->h1e = 1;
    p->f20 = c0;
    p->f24 = c0;
    p->f28 = c1;
    p->f2c = c1;
}

// 80291010 AFX_S_PerObject dtor (deleting when flags > 0)
extern "C" void* fn_80291010(void* o, short flags) {
    if (o && flags > 0) fn_800403C4(lbl_804A807C, o);
    return o;
}
