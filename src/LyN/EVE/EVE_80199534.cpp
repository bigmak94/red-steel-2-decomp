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
    char pad00[4];
    float f04;                              // +0x04: range low
    float f08;                              // +0x08: range high
    unsigned long c0c[8];                   // +0x0C: colour A (8 entries)
    unsigned long c2c[8];                   // +0x2C: colour B (8 entries)
    char pad4c[0xb8 - 0x4c];
    MTH_tt_Curve* curve;                    // +0xB8: optional curve (0 = none)
    char padBc[0xca - 0xbc];
    unsigned short flagsCA;                 // +0xCA: bits 0x10 / 0x20 = random instance flags
};

struct VIS;
struct K3D_tt_Particule;
struct PAR_tt_Phase;

class PAR_subsystem {
public:
    void SetInstFlags(K3D_tt_Particule* inst, PAR_tt_Phase* ph);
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
// NONMATCHING: 85.0% one saved register short (the original keeps 5 callee-saved GPRs); logic verified
extern "C" void fn_8019A04C(void* self, K3D_tt_Particule_* inst, PAR_tt_Phase_* ph) {
    if (ph->curve != 0) {
        float t = f32_RandInter(lbl_8054F060, lbl_8054F078);
        t = MTH_f32_CurveInterpolate(ph->curve, t);
        inst->f78 = t * (ph->f08 - ph->f04) + ph->f04;
    } else {
        inst->f78 = f32_RandInter(ph->f04, ph->f08);
    }
    float inv = lbl_8054F060;
    if (inst->f78 != lbl_8054F060) {
        inv = lbl_8054F078 / inst->f78;
    }
    inst->f7c = inv;
    inst->f80 = lbl_8054F060;
    for (unsigned long i = 0; i < 8; i++) {
        float r = f32_RandInter(lbl_8054F060, lbl_8054F078);
        char* pp = (char*)ph + 4 * i;
        inst->col[i] = ABGR_u32_Interpol2Colors(*(unsigned long*)(pp + 0x0c), *(unsigned long*)(pp + 0x2c), r);
    }
}

// Same as fn_8019A04C with 3 colour slots.
// NONMATCHING: 85.0% one saved register short (the original keeps 5 callee-saved GPRs); logic verified
extern "C" void fn_8019A128(void* self, K3D_tt_Particule_* inst, PAR_tt_Phase_* ph) {
    if (ph->curve != 0) {
        float t = f32_RandInter(lbl_8054F060, lbl_8054F078);
        t = MTH_f32_CurveInterpolate(ph->curve, t);
        inst->f78 = t * (ph->f08 - ph->f04) + ph->f04;
    } else {
        inst->f78 = f32_RandInter(ph->f04, ph->f08);
    }
    float inv = lbl_8054F060;
    if (inst->f78 != lbl_8054F060) {
        inv = lbl_8054F078 / inst->f78;
    }
    inst->f7c = inv;
    inst->f80 = lbl_8054F060;
    for (unsigned long i = 0; i < 3; i++) {
        float r = f32_RandInter(lbl_8054F060, lbl_8054F078);
        char* pp = (char*)ph + 4 * i;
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

// fn_8019A04C ... SetPBlend__13PAR_subsystemFP15K3D_tt_ParBlendP12PAR_tt_PhaseP15K3D_tt_ParBlendUs (0x8019A2A8,
// 1424 bytes): not attempted yet (needs the K3D_tt_ParBlend and PAR_tt_Phase layouts past 0xCC and the
// sub-system record at +0x214 and its +0x1F0..+0x2AC fields).
