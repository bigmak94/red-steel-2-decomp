// EVE script natives and the PAR phase helpers, 0x80199534-0x8019A2A8 (packet D0444).
// Most natives share one prologue: resolve the pending request in the state word at lbl_8054DDF0+0x2380C (see
// ACT_8008AFC4.cpp), dequeue the next request (+0x23810 -> +0x2380C), pop their arguments, push a result, and
// return pc + 4 (script native convention).
#include "LyN/lyn.h"

#define U32(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define PTR(p, o) (*(char**)((char*)(p) + (o)))

extern char* lbl_8054DDF0;                  // script-VM globals (pending request state at +0x2380C)
extern char* lbl_8054DD84;                  // ViD singleton (universe)
extern float lbl_8054F060;                  // 0.0f
extern float lbl_8054F078;                  // 1.0f
extern float lbl_8054F0DC;                  // 0.5f
extern double lbl_8054F340;                 // 0.0 (double)
extern float lbl_8054F1B0;                  // 255.0f
extern double lbl_8054FA78;                 // 255.0 (double)

// VM stack helpers
extern "C" long fn_8007E2C0();              // pop long
extern "C" MTH_tt_Vector3* fn_8007E678();   // pop vector pointer
extern "C" void fn_8007E434(long v);        // push long

extern "C" void* fn_80076DE4(char*, char*, unsigned long, unsigned short);
extern "C" char* fn_8003C134(char* dst, const char* src);
extern "C" void* fn_8003F620(void* a);
extern "C" void* fn_8003F820(void* a);
extern "C" void* fn_8003F89C(void* a, char* b);
char* STD_strcat(char* dst, const char* src);
float MTH_f32_CurveInterpolate(const MTH_tt_Curve* c, float t);
float f32_RandInter(float lo, float hi);
unsigned long ABGR_u32_Interpol2Colors(unsigned long a, unsigned long b, float t);

// Resolve the pending request packed in the state word (macro: inlined as a statement block in every native).
#define EVE_RESOLVE_PENDING()                                                                         {                                                                                                     char* s_ = lbl_8054DDF0 + 0x20000;                                                                unsigned long v_ = U32(s_, 0x380C);                                                               if (v_ & 1) {                                                                                         if (v_ & 0x10000) {                                                                                   U32(lbl_8054DDF0, 0x2380C) = (unsigned long)fn_80076DE4(lbl_8054DD84,                                 PTR(lbl_8054DD84, 0xc) + 0x18, (v_ & 0xFFFF0000) >> 17,                                           (unsigned short)(((unsigned long)(unsigned short)v_) >> 1));                              } else {                                                                                              U32(lbl_8054DDF0, 0x2380C) = (unsigned long)fn_80076DE4(lbl_8054DD84,                                 PTR(s_, 0x3804) + 0x2c, (v_ & 0xFFFF0000) >> 17,                                                  (unsigned short)(((unsigned long)(unsigned short)v_) >> 1));                              }                                                                                             }                                                                                             }

// Dequeue the current request (the next one moves into its place).
#define EVE_DEQUEUE()                                                                             \
    {                                                                                             \
        U32(lbl_8054DDF0, 0x2380C) = U32(lbl_8054DDF0, 0x23810);                                  \
    }

// Local views of the particle and phase records (offsets from the asm).
struct K3D_tt_Particule_ {
    char pad00[2];
    unsigned short u02;                     // +0x02: instance flags
    char pad04[0x78 - 0x04];
    float f78;                              // +0x78
    float f7c;                              // +0x7C: 1 / f78
    float f80;                              // +0x80
    char pad84[0x10c - 0x84];
    unsigned long col[8];                   // +0x10C: 8 interpolated colours
};

struct PAR_tt_Phase_ {
    char pad00[2];
    unsigned short flags02;                 // +0x02: bit 0x8 = colour from the source blend, 0x10 = uv from the source
    float f04;                              // +0x04: range low
    float f08;                              // +0x08: range high
    unsigned long c0c[8];                   // +0x0C: colour A (8 entries)
    unsigned long c2c[8];                   // +0x2C: colour B (8 entries)
    float f4c, f50, f54;                    // +0x4C/+0x50/+0x54: range lows (u, v, w of the blend)
    float f58, f5c, f60;                    // +0x58/+0x5C/+0x60: range highs
    char pad64[0xb8 - 0x64];
    MTH_tt_Curve* curve;                    // +0xB8: optional curve (0 = none)
    unsigned short type;                    // +0xBC: 0 fixed, 1 / 2 grid cell selection
    unsigned short cols;                    // +0xBE
    unsigned short rows;                    // +0xC0
    unsigned short idxX;                    // +0xC2
    unsigned short idxY;                    // +0xC4
    char padC6[0xca - 0xc6];
    unsigned short flagsCA;                 // +0xCA: bits 0x10 / 0x20 = random instance flags; 1/2/4/8 = blend swaps
    unsigned short outCC;                   // +0xCC: blend swap flags written by SetPBlend
};

// Blend record written by SetPBlend (0x20 bytes: colour, then 4 floats).
struct K3D_tt_ParBlend_ {
    unsigned long col;                      // +0x00
    float f04, f08, f0c, f10, f14, f18, f1c;
};

// Sub-system record at PAR_subsystem+0x214.
struct PAR_tt_Sub_ {
    char pad00[0x54];
    long mode;                              // +0x54: 4 = fixed blend, 2/3 = two random ranges
    char pad58[0x1f0 - 0x58];
    MTH_tt_Curve* curve1F0;                 // +0x1F0: u scale curve
    MTH_tt_Curve* curve1F4;                 // +0x1F4: v scale curve
    MTH_tt_Curve* curve1F8;                 // +0x1F8: colour curve
    char pad1fc[0x240 - 0x1fc];
    unsigned long flags240;                 // +0x240: bit 4 = use u for v
    char pad244[4];
    unsigned long count248;                 // +0x248: phase count
    char* base24c;                          // +0x24C: phase array, stride 0xE4
    char pad250[0x290 - 0x250];
    unsigned long flags290;                 // +0x290
    char pad294[4];
    unsigned long flags298;                 // +0x298
    char pad29c[0x2a8 - 0x29c];
    unsigned short u2a8;
    unsigned short u2aa;
    unsigned short u2ac;                    // +0x2AC: cached value from fn_80035C10
};

// PAR_subsystem fields used by SetPBlend (the object itself is only addressed through this).
struct PAR_subsystem_ {
    char pad00[0x214];
    PAR_tt_Sub_* sub;                       // +0x214
    char pad218[0x254 - 0x218];
    float t254;                             // +0x254: curve time
};

struct VIS;
struct K3D_tt_Particule;
struct PAR_tt_Phase;

struct K3D_tt_ParBlend;

extern "C" long fn_80035C10(void* a, long b);

class PAR_subsystem {
public:
    void SetInstFlags(K3D_tt_Particule* inst, PAR_tt_Phase* ph);
    void SetPBlend(K3D_tt_ParBlend* dst, PAR_tt_Phase* ph, K3D_tt_ParBlend* src, unsigned short flags);
};

// NONMATCHING: 86.2% resolve-block register and branch order differs from the original (logic and calls verified)
extern "C" char* fn_80199534(char* pc) {
    EVE_RESOLVE_PENDING();
    EVE_DEQUEUE();
    fn_8007E678();
    fn_8007E434(0);
    return pc + 4;
}

// NONMATCHING: 86.0% resolve-block register and branch order differs from the original (logic and calls verified)
extern "C" char* fn_80199604(char* pc) {
    EVE_RESOLVE_PENDING();
    EVE_DEQUEUE();
    fn_8007E678();
    fn_8007E2C0();
    return pc + 4;
}

long VIS_GeoElementAdd_C(VIS* v, long a, long b) {
    return 0;
}

// NONMATCHING: 86.5% resolve-block register and branch order differs from the original (logic and calls verified)
extern "C" char* fn_801996D8(char* pc) {
    EVE_RESOLVE_PENDING();
    EVE_DEQUEUE();
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007E434(0);
    return pc + 4;
}

// NONMATCHING: 86.0% resolve-block register and branch order differs from the original (logic and calls verified)
extern "C" char* fn_801997AC(char* pc) {
    EVE_RESOLVE_PENDING();
    EVE_DEQUEUE();
    fn_8007E2C0();
    fn_8007E2C0();
    return pc + 4;
}

// NONMATCHING: 85.7% resolve-block register and branch order differs from the original (logic and calls verified)
extern "C" char* fn_80199878(char* pc) {
    EVE_RESOLVE_PENDING();
    EVE_DEQUEUE();
    fn_8007E2C0();
    return pc + 4;
}

// NONMATCHING: 86.2% resolve-block register and branch order differs from the original (logic and calls verified)
extern "C" char* fn_80199940(char* pc) {
    EVE_RESOLVE_PENDING();
    EVE_DEQUEUE();
    fn_8007E2C0();
    fn_8007E434(0);
    return pc + 4;
}

long VIS_GeoTriangleAdd_C(VIS* v, long a, long b, long c, long d) {
    return 0;
}

// NONMATCHING: 87.0% resolve-block register and branch order differs from the original (logic and calls verified)
extern "C" char* fn_80199A18(char* pc) {
    EVE_RESOLVE_PENDING();
    EVE_DEQUEUE();
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007E434(0);
    return pc + 4;
}

// NONMATCHING: 86.8% resolve-block register and branch order differs from the original (logic and calls verified)
extern "C" char* fn_80199AF4(char* pc) {
    EVE_RESOLVE_PENDING();
    EVE_DEQUEUE();
    fn_8007E2C0();
    fn_8007E678();
    fn_8007E2C0();
    fn_8007E434(0);
    return pc + 4;
}

// NONMATCHING: 86.8% resolve-block register and branch order differs from the original (logic and calls verified)
extern "C" char* fn_80199BCC(char* pc) {
    EVE_RESOLVE_PENDING();
    EVE_DEQUEUE();
    fn_8007E678();
    fn_8007E678();
    fn_8007E2C0();
    fn_8007E434(0);
    return pc + 4;
}

// NONMATCHING: 87.0% resolve-block register and branch order differs from the original (logic and calls verified)
extern "C" char* fn_80199CA4(char* pc) {
    EVE_RESOLVE_PENDING();
    EVE_DEQUEUE();
    fn_8007E678();
    fn_8007E678();
    fn_8007E678();
    fn_8007E2C0();
    fn_8007E434(0);
    return pc + 4;
}

void VIS_GeoTriangleSetUV_C(VIS* v, long a, long b, long c, long d, long e) {
}

// NONMATCHING: 86.8% resolve-block register and branch order differs from the original (logic and calls verified)
extern "C" char* fn_80199D84(char* pc) {
    EVE_RESOLVE_PENDING();
    EVE_DEQUEUE();
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007E2C0();
    return pc + 4;
}

// NONMATCHING: 86.2% resolve-block register and branch order differs from the original (logic and calls verified)
extern "C" char* fn_80199E5C(char* pc) {
    EVE_RESOLVE_PENDING();
    EVE_DEQUEUE();
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007E2C0();
    return pc + 4;
}

// NONMATCHING: 86.5% resolve-block register and branch order differs from the original (logic and calls verified)
extern "C" char* fn_80199F2C(char* pc) {
    EVE_RESOLVE_PENDING();
    EVE_DEQUEUE();
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007E2C0();
    return pc + 4;
}

void SCR2CPP_GetModuleFileName(char* buf) {
    fn_8003C134(buf, "Ai2Cpp");
    STD_strcat(buf, "WiiFinal");
}

// Tail-call forwarders (a single `b` each in the original).
extern "C" void* fn_8019A040(char* a) {
    return fn_8003F620(a);
}

extern "C" void* fn_8019A044(void* a) {
    return fn_8003F820(a);
}

extern "C" void* fn_8019A048(void* a, char* b) {
    return fn_8003F89C(a, b);
}

// Phase colour and size setup for a particle: fn_8019A04C has 8 colour slots, fn_8019A128 has 3.
// NONMATCHING: 92.3% colour-slot temp order and inv register (f0 vs f2) differ; logic verified
extern "C" void fn_8019A04C(void* self, K3D_tt_Particule_* inst, PAR_tt_Phase_* ph) {
    if (ph->curve != 0) {
        float t = f32_RandInter(lbl_8054F060, lbl_8054F078);
        t = MTH_f32_CurveInterpolate(ph->curve, t);
        inst->f78 = t * (ph->f08 - ph->f04) + ph->f04;
    } else {
        inst->f78 = f32_RandInter(ph->f04, ph->f08);
    }
    float inv = lbl_8054F060;
    if (inst->f78 != inv) {
        inv = lbl_8054F078 / inst->f78;
    }
    inst->f7c = inv;
    inst->f80 = lbl_8054F060;
    for (unsigned long i = 0; i < 8; i++) {
        char* pp = (char*)ph + 4 * i;
        float r = f32_RandInter(lbl_8054F060, lbl_8054F078);
        inst->col[i] = ABGR_u32_Interpol2Colors(*(unsigned long*)(pp + 0x0c), *(unsigned long*)(pp + 0x2c), r);
    }
}

// Same as fn_8019A04C with 3 colour slots.
// NONMATCHING: 92.3% colour-slot temp order and inv register (f0 vs f2) differ; logic verified
extern "C" void fn_8019A128(void* self, K3D_tt_Particule_* inst, PAR_tt_Phase_* ph) {
    if (ph->curve != 0) {
        float t = f32_RandInter(lbl_8054F060, lbl_8054F078);
        t = MTH_f32_CurveInterpolate(ph->curve, t);
        inst->f78 = t * (ph->f08 - ph->f04) + ph->f04;
    } else {
        inst->f78 = f32_RandInter(ph->f04, ph->f08);
    }
    float inv = lbl_8054F060;
    if (inst->f78 != inv) {
        inv = lbl_8054F078 / inst->f78;
    }
    inst->f7c = inv;
    inst->f80 = lbl_8054F060;
    for (unsigned long i = 0; i < 3; i++) {
        char* pp = (char*)ph + 4 * i;
        float r = f32_RandInter(lbl_8054F060, lbl_8054F078);
        inst->col[i] = ABGR_u32_Interpol2Colors(*(unsigned long*)(pp + 0x0c), *(unsigned long*)(pp + 0x2c), r);
    }
}

// Random instance flags: bit 0x10 of the phase flags sets flag 1 with a 50% chance, bit 0x20 sets flag 2.
void PAR_subsystem::SetInstFlags(K3D_tt_Particule* inst0, PAR_tt_Phase* ph0) {
    K3D_tt_Particule_* inst = (K3D_tt_Particule_*)inst0;
    PAR_tt_Phase_* ph = (PAR_tt_Phase_*)ph0;
    inst->u02 = 0;
    if (ph->flagsCA & 0x10) {
        if (f32_RandInter(lbl_8054F060, lbl_8054F078) < lbl_8054F0DC) {
            inst->u02 |= 1;
        }
    }
    if (ph->flagsCA & 0x20) {
        if (f32_RandInter(lbl_8054F060, lbl_8054F078) < lbl_8054F0DC) {
            inst->u02 |= 2;
        }
    }
}

// NONMATCHING: 83.1% the two clamps compile to fcmpo/branches instead of the original fsel, and the grid-cell
// scheduling differs (logic and calls verified against the asm)
// SetPBlend__13PAR_subsystemFP15K3D_tt_ParBlendP12PAR_tt_PhaseP15K3D_tt_ParBlendUs (0x8019A2A8, 1424 bytes):
// fills the blend record dst for phase ph; src (may be 0) is copied from when the phase asks for it; flags bit 0/1
// swap the u/v pairs. Sub-record fields are the ones read at +0x1F0..+0x2AC.
void PAR_subsystem::SetPBlend(K3D_tt_ParBlend* dst0, PAR_tt_Phase* ph0, K3D_tt_ParBlend* src0, unsigned short flags) {
    PAR_subsystem_* self = (PAR_subsystem_*)this;
    PAR_tt_Sub_* sub = self->sub;
    if (sub == 0) {
        return;
    }
    PAR_tt_Phase_* ph = (PAR_tt_Phase_*)ph0;
    K3D_tt_ParBlend_* dst = (K3D_tt_ParBlend_*)dst0;
    K3D_tt_ParBlend_* src = (K3D_tt_ParBlend_*)src0;
    if ((unsigned long)ph >= (unsigned long)sub->base24c + sub->count248 * 0xe4) {
        return;
    }
    if ((ph->flags02 & 8) && src != 0) {
        dst->col = src->col;
    } else {
        float r = f32_RandInter(lbl_8054F060, lbl_8054F078);
        dst->col = ABGR_u32_Interpol2Colors(ph->c0c[0], ph->c2c[0], r);
    }
    if (self->sub->curve1F8 != 0) {
        float cv = MTH_f32_CurveInterpolate(self->sub->curve1F8, self->t254);
        unsigned long c = dst->col;
        float g = (float)(unsigned char)c * cv;
        float h = (g >= 0.0) ? g : (float)lbl_8054F340;
        float k = ((lbl_8054F1B0 - h) >= 0.0f) ? h : (float)lbl_8054FA78;
        dst->col = (c & 0xFFFFFF00) | (long)k;
    }
    if ((ph->flags02 & 0x10) && src != 0) {
        dst->f04 = src->f04;
        dst->f08 = src->f08;
        dst->f0c = src->f0c;
    } else {
        float r = f32_RandInter(ph->f4c, ph->f58);
        dst->f04 = r;
        if (self->sub->flags240 & 4) {
            dst->f08 = r;
        } else if ((unsigned long)(self->sub->mode - 2) <= 1) {
            dst->f08 = f32_RandInter(ph->f50, ph->f5c);
            dst->f0c = f32_RandInter(ph->f54, ph->f60);
        } else {
            dst->f08 = f32_RandInter(ph->f50, ph->f5c);
        }
    }
    if (self->sub->curve1F0 != 0) {
        dst->f04 = dst->f04 * MTH_f32_CurveInterpolate(self->sub->curve1F0, self->t254);
    }
    if (self->sub->curve1F4 != 0) {
        dst->f08 = dst->f08 * MTH_f32_CurveInterpolate(self->sub->curve1F4, self->t254);
    }
    if (self->sub->mode == 4) {
        if (self->sub->flags298 != 0 && src == 0) {
            self->sub->u2ac = (unsigned short)fn_80035C10(0, self->sub->u2a8 * self->sub->u2aa);
        } else if (self->sub->flags298 == 0) {
            self->sub->u2ac = 0;
        }
        dst->f10 = lbl_8054F060;
        dst->f14 = lbl_8054F060;
        dst->f1c = lbl_8054F078;
        dst->f18 = lbl_8054F078;
        return;
    }
    if (self->sub->flags290 != 0 && src != 0) {
        dst->f10 = src->f10;
        dst->f14 = src->f14;
        dst->f18 = src->f18;
        dst->f1c = src->f1c;
        return;
    }
    switch (ph->type) {
    case 0:
        dst->f14 = lbl_8054F060;
        dst->f10 = lbl_8054F060;
        dst->f1c = lbl_8054F078;
        dst->f18 = lbl_8054F078;
        break;
    case 1: {
        ph->cols = (ph->cols > 1) ? ph->cols : 1;
        ph->rows = (ph->rows > 1) ? ph->rows : 1;
        float fx = (float)ph->idxX * (lbl_8054F078 / (float)ph->cols);
        dst->f10 = fx;
        float fy = (float)ph->idxY * (lbl_8054F078 / (float)ph->rows);
        dst->f1c = fy;
        dst->f18 = fx + lbl_8054F078 / (float)ph->cols;
        dst->f1c = lbl_8054F078 - fy;
        dst->f14 = lbl_8054F078 - (fy + lbl_8054F078 / (float)ph->rows);
        break;
    }
    case 2: {
        ph->cols = (ph->cols > 1) ? ph->cols : 1;
        ph->rows = (ph->rows > 1) ? ph->rows : 1;
        long total = fn_80035C10(0, ph->cols * ph->rows);
        float inv_rows = lbl_8054F078 / (float)ph->rows;
        float inv_cols = lbl_8054F078 / (float)ph->cols;
        float fq = (float)(unsigned long)(total / (long)ph->cols) * inv_rows;
        float fr = (float)(unsigned long)(total % (long)ph->cols) * inv_cols;
        dst->f10 = fr;
        dst->f1c = lbl_8054F078 - fq;
        dst->f14 = lbl_8054F078 - (fq + inv_rows);
        dst->f18 = fr + inv_cols;
        break;
    }
    }
    ph->outCC = 0;
    if (flags & 1) {
        float t = dst->f10;
        dst->f10 = dst->f18;
        dst->f18 = t;
    }
    if (((ph->flagsCA & 1) && f32_RandInter(lbl_8054F060, lbl_8054F078) < lbl_8054F0DC) || (ph->flagsCA & 4)) {
        float t = dst->f10;
        dst->f10 = dst->f18;
        dst->f18 = t;
        ph->outCC = (unsigned short)(ph->outCC | 4);
    }
    if (flags & 2) {
        float t = dst->f14;
        dst->f14 = dst->f1c;
        dst->f1c = t;
    }
    if (((ph->flagsCA & 2) && f32_RandInter(lbl_8054F060, lbl_8054F078) < lbl_8054F0DC) || (ph->flagsCA & 8)) {
        float t = dst->f14;
        dst->f14 = dst->f1c;
        dst->f1c = t;
        ph->outCC = (unsigned short)(ph->outCC | 8);
    }
}
