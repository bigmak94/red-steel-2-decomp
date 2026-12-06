// PAR_subsystem particle updates, 0x8019A838-0x8019E318 (packet D0512).
// The particle record (K3D_tt_Particule) and the subsystem config block (this+0x214) are viewed through local
// structs with real offsets; the subsystem itself is only reached through its member functions.
#include "LyN/lyn.h"

struct PAR_tt_Phase;
struct K3D_tt_ParBlend;
struct MTH_tt_TrMatrix;
struct MTH_tt_Curve;
struct K3D_tt_Particule;

extern float lbl_8054DBB8;                  // frame step (dt) multiplier
extern float lbl_8054F060;                  // 0.0f
extern float lbl_8054F078;                  // 1.0f
extern float lbl_8054F080;                  // -1.0f (sentinel written to particle +0x78)
extern float lbl_8054F230;                  // 360.0f
extern float lbl_8054F238;                  // 1e-4 (null epsilon)
extern float lbl_8054F288;                  // 60.0f (frame rate)
extern float lbl_8054F270;                  // constant (contact offset)
extern float lbl_8054FBC0;                  // 7.0f (colour index clamp)
extern float lbl_8054F350;                  // 2*pi
extern float lbl_8054FBD8;                  // 0.008f (trail length offset)
extern void* lbl_8054E178;                  // K3D render root (K3D object)
extern void* lbl_8054E194;                  // universe for the matrix lookup
extern MTH_tt_Vector3 lbl_80424200;         // constant axis vector

// Libraries and helpers called from here
extern "C" unsigned long fn_802A61DC(float);                  // float -> unsigned (__cvt_fp2unsigned)
extern "C" double fn_802B844C(double);                        // exp-like helper (returns double)
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float k);   // out = in * k
extern "C" void fn_80033584(MTH_tt_Vector3* out, const MTH_tt_Vector3* in);           // out = normalize(in)
extern "C" void fn_8001594C(MTH_tt_Vector3* v);               // v = 0
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);
extern "C" float fn_8001B77C(MTH_tt_Vector3* v);
extern "C" float fn_80016250(float x);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3AddScale(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float k);
long INT_b_FullRayTriangle(const MTH_tt_Vector3* o, const MTH_tt_Vector3* d, const MTH_tt_Vector3* v0,
                           const MTH_tt_Vector3* v1, const MTH_tt_Vector3* v2, float* t, MTH_tt_Vector3* n);
extern "C" void fn_8003B650(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, const MTH_tt_Vector3* axis, float angle);
extern "C" void fn_800BAF3C(MTH_tt_Vector3* v);
extern "C" float fn_80016250(float x);                        // fabs
extern "C" MTH_tt_Matrix44* fn_802A2B1C(void* universe);
extern "C" char* fn_8006D108(void* obj, long a, long b);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" void fn_8019A04C(void* self, void* inst, void* ph);
extern "C" float fn_80085FD0(float a, float b, float t);   // lerp(a, b, t)
unsigned long ABGR_u32_Interpol2Colors(unsigned long a, unsigned long b, float t);
float f32_RandInter(float lo, float hi);
float MTH_f32_CurveInterpolate(const MTH_tt_Curve* c, float t);
long MTH_b_Vec3Null(const MTH_tt_Vector3* v);
long MTH_b_Vec3NullEpsilon(const MTH_tt_Vector3* v, float eps);
void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3AddScaleEqual(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, float k);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3ProjSegmentOnSegment(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Matrix44Vec3Transform(MTH_tt_Vector3* out, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* in);

// Particle record (K3D_tt_Particule), offsets from the asm
struct K3D_tt_Particule {
    unsigned short u00;                     // +0x00: frame index into the phase table
    unsigned short u02;                     // +0x02: instance flags
    unsigned short u04;
    unsigned short u06;                     // +0x06: next index in the live list
    MTH_tt_Vector3 pos;                     // +0x08
    MTH_tt_Vector3 vel;                     // +0x14
    MTH_tt_Vector3 dir;                     // +0x20: unit direction (written by the speed updates)
    char p2c[0x24];
    MTH_tt_Vector3 force;                   // +0x50: accumulated force
    char p5c[0x10];
    MTH_tt_Vector3 acc;                     // +0x6C
    float f78;                              // +0x78: lifetime left, -1 sentinel
    float f7c;
    float f80;
    float t84;                              // +0x84: age
    unsigned long c88;                      // +0x88: colour word (RGB | alpha)
    float s8c, s90, s94;                    // +0x8C..0x94: size
    float uv[4];                            // +0x98: u0, v0, u1, v1
    unsigned long ca8;                      // +0xA8: colour word (intermediate)
    float sac, sb0, sb4;                    // +0xAC..0xB4: size base
    char pb8[0x10];
    unsigned long cc8;                      // +0xC8: colour target
    float scc, sd0, sd4;                    // +0xCC..0xD4: size target
    char pd8[0xe8 - 0xd8];
    MTH_tt_Vector3 ang;                     // +0xE8: angles
    MTH_tt_Vector3 rot;                     // +0xF4: rotation rates (rot.x is also the angular speed)
    char p100[0x10c - 0x100];
    unsigned long col[8];                   // +0x10C
};

// Per-subsystem config block (this+0x214), offsets from the asm
struct PAR_cfg_ {
    char p00[0x50];
    long mode50;                            // +0x50: 0xE selects UpdateMotion
    long mode54;                            // +0x54: 1 / 4 select the UV path
    char p58[0x5c - 0x58];
    long mode5c;                            // +0x5C: contact mode (2..5)
    char p60[0x70 - 0x60];
    long type70[4];                         // +0x70: per-child type
    char p80[0x14c - 0x80];
    unsigned long count14c;                 // +0x14C: trail length (ring size)
    float f150;                             // +0x150
    char p154[0x158 - 0x154];
    unsigned long u158;                     // +0x158
    char p15c[0x184 - 0x15c];
    float f184, f188, f18c, f190;           // +0x184: minimum speeds (threshold for zeroing)
    float f194, f198, f19c, f1a0;           // +0x194: friction damping rates
    float f1a4;                             // +0x1A4: random bounce amplitude
    char p1a8[0x234 - 0x1a8];
    float f234, f238;                       // +0x234: random range centre / half width
    char p23c[0x240 - 0x23c];
    unsigned long flags240;                 // +0x240
    char p244[0x248 - 0x244];
    long count248;                          // +0x248
    char* table24c;                         // +0x24C: phase records (stride 0xE4)
    char p250[0x254 - 0x250];
    unsigned long c254;                     // +0x254: last-phase target colour
    float f258, f25c, f260;                 // +0x258..0x264: last-phase size targets
    char p264[0x270 - 0x264];
    float f270;                             // +0x270
    char p274[0x290 - 0x274];
    char* p290;                             // +0x290: non-null = phase-driven UV
    unsigned long u294;                     // +0x294
    char p298[0x29c - 0x298];
    long flip29c;                           // +0x29C: UV flip mode 0..5
    long wrap2a0;                           // +0x2A0: frame wrap mode 0..2
    float f2a4;                             // +0x2A4: UV frame rate
    unsigned short nx2a8, ny2aa, start2ac;  // +0x2A8: sprite sheet columns, rows, first frame
};

struct PAR_subsystem_UpdateParams {
    K3D_tt_Particule* p;                   // +0x00
    char* em;                               // +0x04: emitter record
    float t;                                // +0x08: life fraction
    MTH_tt_Vector3* dir;                    // +0x0C
};

// Phase record (PAR_tt_Phase, stride 0xE4 in the table at cfg+0x24C), only the fields used here
struct PAR_tt_Phase {
    char p00[0x02];
    unsigned short u02;                     // +0x02: flags (bit 0x20: set size to -1)
    char p04[0xbc - 0x04];
    unsigned short type;                    // +0xBC: 1 = UV phase animation
    unsigned short cols;                    // +0xBE
    unsigned short rows;                    // +0xC0
    unsigned short c2;                      // +0xC2
    unsigned short c4;                      // +0xC4
    unsigned short c6;                      // +0xC6
    unsigned short c8;                      // +0xC8
    unsigned short c8pad;                   // +0xCA
    unsigned short flagsCC;                 // +0xCC: bits 0x4 / 0x8 flip the UVs
};

struct K3D_tt_GZone {
    unsigned long type;                     // 0x00: 0 = sphere, 1 = capsule, 2 = triangle pair, 3 = box
    float radius;                           // 0x04
    float halfLen;                          // 0x08
    unsigned long flags;                    // 0x0C
    MTH_tt_Vector3 axis;                    // 0x10
    MTH_tt_Vector3 center;                  // 0x1C
    MTH_tt_Vector3 tri28;                   // 0x28
    MTH_tt_Vector3 tri34;                   // 0x34
    MTH_tt_Vector3 tri40;                   // 0x40
    MTH_tt_Vector3 tri4c;                   // 0x4C
};

struct PAR_tt_Constraint {
    char p00[0x0c];
    float f0c;                              // +0x0C: contact strength
    char p10[0x4];
    unsigned long flags14;                  // +0x14: bit 0 selects the second query
};

struct K3D {
    void GZone_GetForce(MTH_tt_Vector3* out, K3D_tt_GZone* z, MTH_tt_Vector3* pos);
    long GZone_IntersectBox(K3D_tt_GZone* z, MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c,
                            MTH_tt_Vector3* d, unsigned long flag);
};

class PAR_subsystem {
public:
    void UpdateUVForSpriteTex(K3D_tt_Particule* p);
    void UpdateUVPhaseAnimation(K3D_tt_Particule* p, PAR_tt_Phase* ph);
    void InterpolePBlend(K3D_tt_Particule* p, PAR_tt_Phase* ph);
    void InterpolePBlendFast(K3D_tt_Particule* p, PAR_tt_Phase* ph);
    void FrictionOnContact(K3D_tt_Particule* p);
    void LimitSpeedAndRotate(K3D_tt_Particule* p);
    void SetTransfertConstraintContact(unsigned long ul, K3D_tt_Particule* p, MTH_tt_Vector3* b);
    void ConstraintGZoneForce(K3D_tt_GZone* z, K3D_tt_Particule* p, PAR_tt_Constraint* c);
    void ConstraintContactPhys(unsigned long ul, K3D_tt_Particule* p, MTH_tt_Vector3* a, MTH_tt_Vector3* b, float k);
    void ConstraintGZoneContact(K3D_tt_GZone* z, MTH_tt_Vector3* a, K3D_tt_Particule* p, unsigned long ul,
                                PAR_tt_Constraint* c, float f1, float f2);
    void Constraints(MTH_tt_Vector3* a, K3D_tt_Particule* p);
    void RotateAxis(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c, MTH_tt_Vector3* d, unsigned short mode);
    MTH_tt_Matrix44* pt_GetParticleMatrix();
    void RotateAddAxis(MTH_tt_Vector3* axis, unsigned short mode, MTH_tt_Vector3* v);
    unsigned long Update();
    void UpdateFast();
    long UpdateDeath(PAR_subsystem_UpdateParams& pr);
    void UpdateTimeTransfert(PAR_subsystem_UpdateParams& pr);
    void UpdateMotion(PAR_subsystem_UpdateParams& pr);
    void UpdateSpeedUp(PAR_subsystem_UpdateParams& pr, MTH_tt_Vector3& out);
    void UpdateSpeed(PAR_subsystem_UpdateParams& pr, MTH_tt_Vector3& out);
    void UpdatePosition(PAR_subsystem_UpdateParams& pr);
    void UpdateAngle(PAR_subsystem_UpdateParams& pr);
    void UpdateTrail(PAR_subsystem_UpdateParams& pr);
    void SetPBlend(K3D_tt_ParBlend* out, PAR_tt_Phase* ph, K3D_tt_ParBlend* src, unsigned short flags);
    void AddTransfert(K3D_tt_Particule* p, MTH_tt_Vector3* b);
    long KillParticule(K3D_tt_Particule* p);
    void GetGenCenter(MTH_tt_TrMatrix* m, MTH_tt_Vector3* out);
};

#define PS_CFG(s) (*(PAR_cfg_**)((char*)(s) + 0x214))
#define PS_CHILD(s, i) (*(PAR_subsystem**)((char*)(s) + 0x204 + 4 * (i)))

#define PAR_SPRITE_UV_CELL         float V0 = (float)row * invNy;         float V1 = V0 + invNy;         float U0 = (float)col * invNx;         float U1 = U0 + invNx;         float one = lbl_8054F078;

// NONMATCHING: 89.7% register allocation of the cell values and the wrap switch order differ
// ---- 0x8019A838: UpdateUVForSpriteTex(K3D_tt_Particule*)
void PAR_subsystem::UpdateUVForSpriteTex(K3D_tt_Particule* p0) {
    K3D_tt_Particule* p = (K3D_tt_Particule*)p0;
    PAR_cfg_* cfg = PS_CFG(this);
    unsigned short start = cfg->start2ac;
    unsigned long n = (unsigned long)cfg->nx2a8 * cfg->ny2aa;
    unsigned long total = start + fn_802A61DC(p->t84 * cfg->f2a4);

    switch (cfg->wrap2a0) {
    case 0:
        total = total % n;
        break;
    case 2:
        if (total >= start + n) {
            return;
        }
        break;
    case 1: {
        unsigned long m = n - 1;
        unsigned long q = total / m;
        unsigned long rem = total - q * m;
        unsigned short f = p->u02 & ~0x4;
        p->u02 = f;
        if (q & 1) {
            p->u02 = f | 0x4;
            rem = m - rem;
        }
        total = rem;
        break;
    }
    default:
        break;
    }

    unsigned long row = total / PS_CFG(this)->nx2a8;
    unsigned long col = total - row * PS_CFG(this)->nx2a8;
    float invNx = lbl_8054F078 / (float)PS_CFG(this)->nx2a8;
    float invNy = lbl_8054F078 / (float)PS_CFG(this)->ny2aa;

    switch (PS_CFG(this)->flip29c) {
    case 0: {
        PAR_SPRITE_UV_CELL
        p->uv[0] = U0;
        p->uv[1] = one - V1;
        p->uv[2] = U1;
        p->uv[3] = one - V0;
        break;
    }
    case 1: {
        PAR_SPRITE_UV_CELL
        p->uv[0] = one - V1;
        p->uv[1] = one - U1;
        p->uv[2] = one - V0;
        p->uv[3] = one - U0;
        break;
    }
    case 2: {
        PAR_SPRITE_UV_CELL
        p->uv[0] = V0;
        p->uv[1] = U0;
        p->uv[2] = V1;
        p->uv[3] = U1;
        break;
    }
    case 3: {
        PAR_SPRITE_UV_CELL
        p->uv[0] = one - U1;
        p->uv[1] = V0;
        p->uv[2] = one - U0;
        p->uv[3] = V1;
        break;
    }
    case 4: {
        PAR_SPRITE_UV_CELL
        p->uv[0] = U0;
        p->uv[1] = V0;
        p->uv[2] = U1;
        p->uv[3] = V1;
        break;
    }
    case 5: {
        PAR_SPRITE_UV_CELL
        p->uv[0] = one - U1;
        p->uv[1] = one - V1;
        p->uv[2] = one - U0;
        p->uv[3] = one - V0;
        break;
    }
    default:
        break;
    }
}

// NONMATCHING: 84.7% register and load scheduling differ; two instructions longer
// ---- 0x8019AB28: UpdateUVPhaseAnimation(K3D_tt_Particule*, PAR_tt_Phase*)
void PAR_subsystem::UpdateUVPhaseAnimation(K3D_tt_Particule* p0, PAR_tt_Phase* ph0) {
    K3D_tt_Particule* p = (K3D_tt_Particule*)p0;
    PAR_tt_Phase* ph = (PAR_tt_Phase*)ph0;
    PAR_cfg_* cfg = PS_CFG(this);
    if (cfg->p290 != 0) {
        ph = (PAR_tt_Phase*)cfg->table24c;
    }
    if (ph->type != 1) {
        return;
    }
    float t;
    if (cfg->p290 != 0) {
        t = (p->t84 * cfg->f2a4) / lbl_8054F288;
    } else {
        t = p->f80 * p->f7c;
    }
    unsigned long be = ph->cols;
    unsigned long hi = ph->c6 + ph->c8 * be + 1;
    unsigned long base = ph->c2 + ph->c4 * be;
    unsigned long n = (unsigned long)hi - base;
    unsigned long idx = fn_802A61DC(t * (float)n);
    unsigned long total = idx + base;

    ph->cols = be > 1 ? be : 1;
    ph->rows = ph->rows > 1 ? ph->rows : 1;
    be = ph->cols;
    float invBe = lbl_8054F078 / (float)be;
    float invC0 = lbl_8054F078 / (float)ph->rows;
    unsigned long q = total / be;
    unsigned long r = total - q * be;
    float qf = (float)q * invC0;
    float rf = (float)r * invBe;
    p->uv[0] = rf;
    p->uv[1] = lbl_8054F078 - (qf + invC0);
    p->uv[2] = rf + invBe;
    p->uv[3] = lbl_8054F078 - qf;

    float tmp;
    if ((ph->flagsCC & 0x4) != 0 || (p->u02 & 1) != 0) {
        tmp = p->uv[0];
        p->uv[0] = p->uv[2];
        p->uv[2] = tmp;
    }
    if ((ph->flagsCC & 0x8) != 0 || (p->u02 & 2) != 0) {
        tmp = p->uv[1];
        p->uv[1] = p->uv[3];
        p->uv[3] = tmp;
    }
}

// NONMATCHING: 87.9% colour and size blend scheduling differs
// ---- 0x8019AD10: InterpolePBlend(K3D_tt_Particule*, PAR_tt_Phase*)
// Blends the colour words and the three size values of the particle from the phase curves, then runs the UV update.
void PAR_subsystem::InterpolePBlend(K3D_tt_Particule* p, PAR_tt_Phase* ph0) {
    char* ph = (char*)ph0;
    PAR_cfg_* cfg = PS_CFG(this);
    float tA = p->f80 * p->f7c;
    float tB = lbl_8054F060;
    if (*(float*)(ph + 0x8) != lbl_8054F060) {
        tB = p->f80 / *(float*)(ph + 0x8);
    }
    if (cfg == 0) {
        return;
    }
    char* last = cfg->table24c + (unsigned long)cfg->count248 * 0xe4 - 0xe4;
    bool isLast = (unsigned long)ph >= (unsigned long)last;
    unsigned long idx = 0;
    unsigned long c74 = 0;
    float f29 = lbl_8054F060;
    unsigned long r30;
    unsigned long r26;
    MTH_tt_Curve* curve70 = *(MTH_tt_Curve**)(ph + 0x70);
    if (curve70 != 0) {
        f29 = MTH_f32_CurveInterpolate(curve70, tA);
        if ((long)f29 < 0) {
            f29 = lbl_8054F060;
        }
        if ((long)f29 > 7) {
            f29 = lbl_8054FBC0;
        }
        idx = fn_802A61DC(f29);
        p->ca8 = p->ca8 & 0xff;
        unsigned long col = ABGR_u32_Interpol2Colors(p->col[idx], p->col[idx + 1], f29 - (float)idx);
        p->ca8 = (col & ~0xffUL) | p->ca8;
        r30 = p->ca8 & ~0xffUL;
        r26 = idx;
    } else {
        r26 = 0;
        f29 = lbl_8054F060;
        r30 = p->c88 & ~0xffUL;
    }

    MTH_tt_Curve* curve74 = *(MTH_tt_Curve**)(ph + 0x74);
    if (curve74 != 0) {
        if ((void*)curve74 != (void*)curve70) {
            f29 = MTH_f32_CurveInterpolate(curve74, tA);
            if ((long)f29 < 0) {
                f29 = lbl_8054F060;
            }
            if ((long)f29 > 7) {
                f29 = lbl_8054FBC0;
            }
            idx = fn_802A61DC(f29);
        }
        p->ca8 = p->ca8 & ~0xffUL;
        unsigned long col = ABGR_u32_Interpol2Colors(p->col[idx], p->col[idx + 1], f29 - (float)idx);
        p->ca8 = p->ca8 | (col & 0xff);
        r26 = p->ca8 & 0xff;
    } else {
        r26 = p->c88 & 0xff;
    }
    (void)c74;

    if ((*(unsigned short*)(ph + 0x2)) & 0x1) {
        MTH_tt_Curve* curve64 = *(MTH_tt_Curve**)(ph + 0x64);
        f29 = (curve64 != 0) ? MTH_f32_CurveInterpolate(curve64, tA) : tA;
        if (!isLast) {
            r30 = ABGR_u32_Interpol2Colors(p->ca8 & ~0xffUL, p->cc8 & ~0xffUL, f29);
        } else {
            r30 = ABGR_u32_Interpol2Colors(p->ca8 & ~0xffUL, cfg->c254 & ~0xffUL, f29);
        }
    }
    if ((*(unsigned short*)(ph + 0x2)) & 0x2) {
        MTH_tt_Curve* curve6c = *(MTH_tt_Curve**)(ph + 0x6c);
        MTH_tt_Curve* curve64 = *(MTH_tt_Curve**)(ph + 0x64);
        if (curve6c == 0) {
            f29 = tA;
        } else if ((void*)curve6c != (void*)curve64) {
            f29 = MTH_f32_CurveInterpolate(curve6c, tA);
        }
        if (!isLast) {
            r26 = ABGR_u32_Interpol2Colors(p->ca8 & 0xff, p->cc8 & 0xff, f29);
        } else {
            r26 = ABGR_u32_Interpol2Colors(p->ca8 & 0xff, cfg->c254 & 0xff, f29);
        }
    }
    p->c88 = r30 | r26;

    if ((*(unsigned short*)(ph + 0x2)) & 0x4) {
        MTH_tt_Curve* curve68 = *(MTH_tt_Curve**)(ph + 0x68);
        f29 = tA;
        if (curve68 != 0) {
            f29 = MTH_f32_CurveInterpolate(curve68, tA);
        }
        if (!isLast) {
            p->s8c = fn_80085FD0(p->sac, p->scc, f29);
            p->s90 = fn_80085FD0(p->sb0, p->sd0, f29);
            p->s94 = fn_80085FD0(p->sb4, p->sd4, f29);
        } else {
            p->s8c = fn_80085FD0(p->sac, cfg->f258, f29);
            p->s90 = fn_80085FD0(p->sb0, cfg->f25c, f29);
            p->s94 = fn_80085FD0(p->sb4, cfg->f260, f29);
        }
    } else {
        p->s8c = p->sac;
        p->s90 = p->sb0;
        p->s94 = p->sb4;
    }

    MTH_tt_Curve* curve78 = *(MTH_tt_Curve**)(ph + 0x78);
    if (curve78 != 0) {
        f29 = MTH_f32_CurveInterpolate(curve78, ((*(unsigned short*)(ph + 0x2)) & 0x40) ? tB : tA);
        p->s8c = p->s8c * f29;
    }
    MTH_tt_Curve* curve7c = *(MTH_tt_Curve**)(ph + 0x7c);
    if (curve7c != 0) {
        if ((void*)curve7c != (void*)curve78) {
            f29 = MTH_f32_CurveInterpolate(curve7c, ((*(unsigned short*)(ph + 0x2)) & 0x40) ? tB : tA);
        }
        p->s90 = p->s90 * f29;
    }
    MTH_tt_Curve* curve80 = *(MTH_tt_Curve**)(ph + 0x80);
    if (curve80 != 0) {
        if ((void*)curve80 != (void*)curve7c) {
            if (!((*(unsigned short*)(ph + 0x2)) & 0x40)) {
                tB = tA;
            }
            f29 = MTH_f32_CurveInterpolate(curve80, tB);
        }
        p->s94 = p->s94 * f29;
    }

    long mode54 = cfg->mode54;
    if (mode54 == 1) {
        if (cfg->u158 == 2) {
            return;
        }
    }
    if (mode54 == 4) {
        if (cfg->u294 != 0) {
            UpdateUVForSpriteTex(p);
        }
    } else {
        UpdateUVPhaseAnimation(p, ph0);
    }
}

// NONMATCHING: 90.2% colour and size blend scheduling differs
// ---- 0x8019B22C: InterpolePBlendFast(K3D_tt_Particule*, PAR_tt_Phase*)
// Same blend as InterpolePBlend, always using the config targets (the last-phase path).
void PAR_subsystem::InterpolePBlendFast(K3D_tt_Particule* p, PAR_tt_Phase* ph0) {
    char* ph = (char*)ph0;
    PAR_cfg_* cfg = PS_CFG(this);
    float tA = p->f80 * p->f7c;
    float tB = lbl_8054F060;
    if (*(float*)(ph + 0x8) != lbl_8054F060) {
        tB = p->f80 / *(float*)(ph + 0x8);
    }
    if (cfg == 0) {
        return;
    }
    unsigned long idx = 0;
    float f29 = lbl_8054F060;
    unsigned long r31;
    unsigned long r27;
    MTH_tt_Curve* curve70 = *(MTH_tt_Curve**)(ph + 0x70);
    if (curve70 != 0) {
        f29 = MTH_f32_CurveInterpolate(curve70, tA);
        if ((long)f29 < 0) {
            f29 = lbl_8054F060;
        }
        if ((long)f29 > 7) {
            f29 = lbl_8054FBC0;
        }
        idx = fn_802A61DC(f29);
        p->ca8 = p->ca8 & 0xff;
        unsigned long col = ABGR_u32_Interpol2Colors(p->col[idx], p->col[idx + 1], f29 - (float)idx);
        p->ca8 = (col & ~0xffUL) | p->ca8;
        r31 = p->ca8 & ~0xffUL;
        r27 = idx;
    } else {
        r27 = 0;
        f29 = lbl_8054F060;
        r31 = p->c88 & ~0xffUL;
    }

    MTH_tt_Curve* curve74 = *(MTH_tt_Curve**)(ph + 0x74);
    if (curve74 != 0) {
        if ((void*)curve74 != (void*)curve70) {
            f29 = MTH_f32_CurveInterpolate(curve74, tA);
            if ((long)f29 < 0) {
                f29 = lbl_8054F060;
            }
            if ((long)f29 > 7) {
                f29 = lbl_8054FBC0;
            }
            idx = fn_802A61DC(f29);
            r27 = idx;
        }
        p->ca8 = p->ca8 & ~0xffUL;
        unsigned long col = ABGR_u32_Interpol2Colors(p->col[r27], p->col[r27 + 1], f29 - (float)r27);
        p->ca8 = p->ca8 | (col & 0xff);
        r27 = p->ca8 & 0xff;
    } else {
        r27 = p->c88 & 0xff;
    }

    if ((*(unsigned short*)(ph + 0x2)) & 0x1) {
        MTH_tt_Curve* curve64 = *(MTH_tt_Curve**)(ph + 0x64);
        f29 = (curve64 != 0) ? MTH_f32_CurveInterpolate(curve64, tA) : tA;
        r31 = ABGR_u32_Interpol2Colors(p->ca8 & ~0xffUL, cfg->c254 & ~0xffUL, f29);
    }
    if ((*(unsigned short*)(ph + 0x2)) & 0x2) {
        MTH_tt_Curve* curve6c = *(MTH_tt_Curve**)(ph + 0x6c);
        MTH_tt_Curve* curve64 = *(MTH_tt_Curve**)(ph + 0x64);
        if (curve6c == 0) {
            f29 = tA;
        } else if ((void*)curve6c != (void*)curve64) {
            f29 = MTH_f32_CurveInterpolate(curve6c, tA);
        }
        r27 = ABGR_u32_Interpol2Colors(p->ca8 & 0xff, cfg->c254 & 0xff, f29);
    }
    p->c88 = r31 | r27;

    if ((*(unsigned short*)(ph + 0x2)) & 0x4) {
        MTH_tt_Curve* curve68 = *(MTH_tt_Curve**)(ph + 0x68);
        f29 = tA;
        if (curve68 != 0) {
            f29 = MTH_f32_CurveInterpolate(curve68, tA);
        }
        p->s8c = fn_80085FD0(p->sac, cfg->f258, f29);
        p->s90 = fn_80085FD0(p->sb0, cfg->f25c, f29);
        p->s94 = fn_80085FD0(p->sb4, cfg->f260, f29);
    } else {
        p->s8c = p->sac;
        p->s90 = p->sb0;
        p->s94 = p->sb4;
    }

    MTH_tt_Curve* curve78 = *(MTH_tt_Curve**)(ph + 0x78);
    if (curve78 != 0) {
        f29 = MTH_f32_CurveInterpolate(curve78, ((*(unsigned short*)(ph + 0x2)) & 0x40) ? tB : tA);
        p->s8c = p->s8c * f29;
    }
    MTH_tt_Curve* curve7c = *(MTH_tt_Curve**)(ph + 0x7c);
    if (curve7c != 0) {
        if ((void*)curve7c != (void*)curve78) {
            f29 = MTH_f32_CurveInterpolate(curve7c, ((*(unsigned short*)(ph + 0x2)) & 0x40) ? tB : tA);
        }
        p->s90 = p->s90 * f29;
    }
    MTH_tt_Curve* curve80 = *(MTH_tt_Curve**)(ph + 0x80);
    if (curve80 != 0) {
        if ((void*)curve80 != (void*)curve7c) {
            if (!((*(unsigned short*)(ph + 0x2)) & 0x40)) {
                tB = tA;
            }
            f29 = MTH_f32_CurveInterpolate(curve80, tB);
        }
        p->s94 = p->s94 * f29;
    }

    long mode54 = cfg->mode54;
    if (mode54 == 1) {
        if (cfg->u158 == 2) {
            return;
        }
    }
    if (mode54 == 4) {
        if (cfg->u294 != 0) {
            UpdateUVForSpriteTex(p);
        }
    } else {
        UpdateUVPhaseAnimation(p, ph0);
    }
}

// ---- 0x8019B69C: FrictionOnContact(K3D_tt_Particule*)
void PAR_subsystem::FrictionOnContact(K3D_tt_Particule* p0) {
    K3D_tt_Particule* p = (K3D_tt_Particule*)p0;
    p->vel.x *= (float)fn_802B844C(-PS_CFG(this)->f194 * lbl_8054DBB8);
    p->vel.y *= (float)fn_802B844C(-PS_CFG(this)->f198 * lbl_8054DBB8);
    p->vel.z *= (float)fn_802B844C(-PS_CFG(this)->f19c * lbl_8054DBB8);
    p->rot.x *= (float)fn_802B844C(-PS_CFG(this)->f1a0 * lbl_8054DBB8);
    p->rot.y *= (float)fn_802B844C(-PS_CFG(this)->f1a0 * lbl_8054DBB8);
    p->rot.z *= (float)fn_802B844C(-PS_CFG(this)->f1a0 * lbl_8054DBB8);
}

// NONMATCHING: 96.4% one extra constant load per branch
// ---- 0x8019B7C0: LimitSpeedAndRotate(K3D_tt_Particule*)
void PAR_subsystem::LimitSpeedAndRotate(K3D_tt_Particule* p0) {
    K3D_tt_Particule* p = (K3D_tt_Particule*)p0;
    if (p->vel.x != lbl_8054F060) {
        if (fn_80016250(p->vel.x) < PS_CFG(this)->f184) p->vel.x = lbl_8054F060;
    }
    if (p->vel.y != lbl_8054F060) {
        if (fn_80016250(p->vel.y) < PS_CFG(this)->f188) p->vel.y = lbl_8054F060;
    }
    if (p->vel.z != lbl_8054F060) {
        if (fn_80016250(p->vel.z) < PS_CFG(this)->f18c) p->vel.z = lbl_8054F060;
    }
    if (fn_80016250(p->rot.x) < PS_CFG(this)->f190) {
        p->rot.x = lbl_8054F060;
        p->rot.y = lbl_8054F060;
        p->rot.z = lbl_8054F060;
    }
}

// NONMATCHING: 75.7% branch layout of the child loop differs
// ---- 0x8019B8A0: SetTransfertConstraintContact(unsigned long, K3D_tt_Particule*, MTH_tt_Vector3*)
void PAR_subsystem::SetTransfertConstraintContact(unsigned long ul, K3D_tt_Particule* p0, MTH_tt_Vector3* b) {
    K3D_tt_Particule* p = (K3D_tt_Particule*)p0;
    PAR_cfg_* cfg = PS_CFG(this);
    if (cfg == 0) {
        return;
    }
    PAR_tt_Phase* rec = (PAR_tt_Phase*)(cfg->table24c + p->u00 * 0xe4);
    if (rec->u02 & 0x20) {
        p->f78 = lbl_8054F080;
    }
    if (cfg->flags240 & 0x100000) {
        FrictionOnContact(p0);
    }
    if (cfg->f1a4 != lbl_8054F060) {
        float r = f32_RandInter(-cfg->f1a4, cfg->f1a4);
        fn_8003B650(&p->vel, &p->vel, &lbl_80424200, r);
    }
    switch (cfg->mode5c) {
    case 2:
        p->f78 = lbl_8054F080;
        break;
    case 3:
        if (!MTH_b_Vec3Null(&p->vel)) {
            p->f78 = lbl_8054F080;
        }
        break;
    case 4:
        LimitSpeedAndRotate(p0);
        break;
    case 5:
        LimitSpeedAndRotate(p0);
        if (!MTH_b_Vec3Null(&p->vel)) {
            p->f78 = lbl_8054F080;
        }
        break;
    default:
        break;
    }
    if (cfg->flags240 & 0x20) {
        for (unsigned long i = 0; i < 4; i++) {
            long type = cfg->type70[i];
            PAR_subsystem* child = PS_CHILD(this, i);
            if (type != 0 && child != 0) {
                bool ok;
                if (ul == 0xFFFFFFFFul) {
                    ok = (type == 10);
                } else {
                    ok = (ul + 1 == (unsigned long)type) || (type == 10);
                }
                if (ok) {
                    child->AddTransfert(p0, b);
                    if (cfg->flags240 & 0x10) {
                        p->f78 = lbl_8054F080;
                    }
                }
            }
        }
    }
}

// ---- 0x8019BA94: ConstraintGZoneForce(K3D_tt_GZone*, K3D_tt_Particule*, PAR_tt_Constraint*)
void PAR_subsystem::ConstraintGZoneForce(K3D_tt_GZone* z, K3D_tt_Particule* p, PAR_tt_Constraint* c) {
    MTH_tt_Vector3 f;
    ((K3D*)lbl_8054E178)->GZone_GetForce(&f, z, &p->pos);
    fn_80015FD4(&f, &f, *(float*)((char*)c + 0xc));
    MTH_Vec3Add(&p->force, &p->force, &f);
}

// NONMATCHING: 99.8% one register allocation difference
// ---- 0x8019BAFC: ConstraintContactPhys(unsigned long, K3D_tt_Particule*, MTH_tt_Vector3*, MTH_tt_Vector3*, float)
void PAR_subsystem::ConstraintContactPhys(unsigned long ul, K3D_tt_Particule* p0, MTH_tt_Vector3* a, MTH_tt_Vector3* b,
                                          float k) {
    K3D_tt_Particule* p = (K3D_tt_Particule*)p0;
    MTH_tt_Vector3 n, t1, t2;
    fn_80033584(&n, b);
    MTH_Vec3ProjSegmentOnSegment(&t2, &p->vel, &n);
    fn_800BAF3C(&t2);
    MTH_Vec3Add(&t1, &p->vel, &t2);
    fn_80015FD4(&t2, &t2, k);
    MTH_Vec3Add(&t2, &t2, &t1);
    MTH_M_VecCopy(&p->vel, &t2);
    SetTransfertConstraintContact(ul, p0, b);
}

// NONMATCHING: 72.4% case bodies scheduled differently; types 0-3 follow the asm
// ---- 0x8019BBCC: ConstraintGZoneContact(K3D_tt_GZone*, MTH_tt_Vector3*, K3D_tt_Particule*, unsigned long,
//                                       PAR_tt_Constraint*, float, float)
// Contact of a particle with a zone, by zone type: 3 = box, 0 = sphere/capsule along the axis, 1 = plane slab,
// 2 = triangle pair. R is the larger of the two radii (f1, f2).
void PAR_subsystem::ConstraintGZoneContact(K3D_tt_GZone* z, MTH_tt_Vector3* a, K3D_tt_Particule* p, unsigned long ul,
                                           PAR_tt_Constraint* c, float f1, float f2) {
    float R = (f1 - f2 >= lbl_8054F060) ? f1 : f2;
    float cc = c->f0c;
    MTH_tt_Vector3 t54, t60, t3c, t48, hitp, r18, r0c;
    float tout;
    switch (z->type) {
    case 3: {
        fn_80010CE0(&t54, &p->pos, a);
        float f29 = PSVECMag(&t54) + R;
        fn_80033584(&t54, &t54);
        fn_80015FD4(&t54, &t54, f29);
        unsigned long flag = (c->flags14 & 1) ? 2 : 1;
        if (((K3D*)lbl_8054E178)->GZone_IntersectBox(z, a, &t54, &r18, &r0c, flag) == 0) {
            break;
        }
        fn_80010CE0(&t54, &r18, a);
        float f31 = PSVECMag(&t54) - R;
        fn_80033584(&t54, &t54);
        fn_80015FD4(&t54, &t54, f31);
        MTH_Vec3Add(&p->pos, &t54, a);
        MTH_M_VecCopy(&t60, &r0c);
        ConstraintContactPhys(ul, p, 0, &t60, cc);
        break;
    }
    case 0: {
        float f29 = z->radius;
        fn_80010CE0(&t60, a, &z->center);
        bool outA = (PSVECMag(&t60) - R) > f29;
        fn_80010CE0(&t60, &p->pos, &z->center);
        bool outP = (PSVECMag(&t60) - R) > f29;
        if (c->flags14 & 1) {
            if (outP || !outA) {
                break;
            }
            fn_80033584(&t60, &t60);
            fn_80015FD4(&t60, &t60, f29 - (lbl_8054F270 + R));
        } else {
            if (!outP || outA) {
                break;
            }
            fn_80033584(&t60, &t60);
            fn_80015FD4(&t60, &t60, R + f29);
        }
        MTH_Vec3Add(&p->pos, &t60, &z->center);
        SetTransfertConstraintContact(ul, p, &t60);
        ConstraintContactPhys(ul, p, 0, &t60, cc);
        break;
    }
    case 1: {
        MTH_tt_Vector3 va, vb;
        fn_80010CE0(&t54, &p->pos, &z->center);
        float d = MTH_f32_Vec3DotProduct(&t54, &z->axis);
        float z8 = z->halfLen;
        float z4 = z->radius;
        MTH_M_VecCopy(&va, &z->center);
        MTH_M_VecCopy(&vb, &z->axis);
        if (d - R > z8 + z4) {
            break;
        }
        if (fn_80016250(d) > z8) {
            if (d > lbl_8054F060) {
                MTH_Vec3AddScale(&t54, &va, &vb, z8);
            } else {
                MTH_Vec3AddScale(&t54, &va, &vb, -z8);
            }
        } else {
            fn_80015FD4(&t54, &vb, d);
            MTH_Vec3Add(&t54, &t54, &va);
        }
        fn_80010CE0(&t3c, &p->pos, &t54);
        float len = PSVECMag(&t3c);
        if (len - R > z4) {
            break;
        }
        fn_80015FD4(&t3c, &t3c, (z4 + R) / len);
        MTH_Vec3Add(&p->pos, &t54, &t3c);
        MTH_M_VecCopy(&t60, &t3c);
        SetTransfertConstraintContact(ul, p, &t60);
        ConstraintContactPhys(ul, p, 0, &t60, cc);
        break;
    }
    case 2: {
        fn_80010CE0(&t3c, &p->pos, a);
        float len0 = fn_8001B77C(&t3c);
        int hit = 0;
        if (INT_b_FullRayTriangle(a, &t3c, &z->tri40, &z->tri34, &z->tri28, &tout, &hitp)) {
            fn_80010CE0(&t54, &hitp, a);
            if (!(fn_8001B77C(&t54) >= len0)) {
                fn_80010CE0(&t54, &z->tri34, &z->tri40);
                fn_80010CE0(&t48, &z->tri28, &z->tri40);
                fn_80033584(&t54, &t54);
                fn_80033584(&t48, &t48);
                MTH_Vec3CrossProduct(&t60, &t54, &t48);
                hit = 1;
            }
        }
        if (hit == 0) {
            if (INT_b_FullRayTriangle(a, &t3c, &z->tri28, &z->tri40, &z->tri4c, &tout, &hitp)) {
                fn_80010CE0(&t54, &hitp, a);
                if (!(fn_8001B77C(&t54) >= len0)) {
                    fn_80010CE0(&t54, &z->tri40, &z->tri28);
                    fn_80010CE0(&t48, &z->tri4c, &z->tri28);
                    fn_80033584(&t54, &t54);
                    fn_80033584(&t48, &t48);
                    MTH_Vec3CrossProduct(&t60, &t54, &t48);
                    hit = 1;
                }
            }
        }
        if (hit == 0) {
            break;
        }
        if (MTH_f32_Vec3DotProduct(&t60, &t3c) > lbl_8054F060) {
            fn_800BAF3C(&t60);
        }
        fn_80033584(&t3c, &t60);
        fn_80015FD4(&t3c, &t3c, lbl_8054F270 + R);
        MTH_Vec3Add(&p->pos, &hitp, &t3c);
        SetTransfertConstraintContact(ul, p, &t60);
        ConstraintContactPhys(ul, p, 0, &t60, cc);
        break;
    }
    default:
        break;
    }
}

// NONMATCHING: 81.7% mode-2 matrix build order differs
// Constraints() at 0x8019C2F8 (3124 bytes) is not written: a 13-way jump table over the constraint types
// (jumptable_8044E8A8), not attempted in this pass.
// ---- 0x8019CF2C: RotateAxis(MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_Vector3*, unsigned short)
// Builds three axes (a, b, c) from the mode: identity, the particle matrix rows, the universe matrix rows, or the
// cross products of the axis d with the particle matrix.
void PAR_subsystem::RotateAxis(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c, MTH_tt_Vector3* d,
                               unsigned short mode) {
    switch (mode) {
    case 0:
        fn_80017540(a, lbl_8054F078, lbl_8054F060, lbl_8054F060);
        fn_80017540(b, lbl_8054F060, lbl_8054F078, lbl_8054F060);
        fn_80017540(c, lbl_8054F060, lbl_8054F060, lbl_8054F078);
        break;
    case 1: {
        MTH_tt_Matrix44* m = pt_GetParticleMatrix();
        MTH_M_VecCopy(a, (MTH_tt_Vector3*)((char*)m + 0x00));
        MTH_M_VecCopy(b, (MTH_tt_Vector3*)((char*)m + 0x10));
        MTH_M_VecCopy(c, (MTH_tt_Vector3*)((char*)m + 0x20));
        break;
    }
    case 3: {
        MTH_tt_Matrix44* m = fn_802A2B1C(lbl_8054E194);
        MTH_M_VecCopy(a, (MTH_tt_Vector3*)((char*)m + 0x00));
        MTH_M_VecCopy(b, (MTH_tt_Vector3*)((char*)m + 0x10));
        MTH_M_VecCopy(c, (MTH_tt_Vector3*)((char*)m + 0x20));
        break;
    }
    case 2: {
        MTH_tt_Vector3 center;
        GetGenCenter((MTH_tt_TrMatrix*)((char*)this + 0x94), &center);
        fn_80010CE0(a, d, &center);
        if (MTH_b_Vec3NullEpsilon(a, lbl_8054F238) == 0) {
            MTH_tt_Matrix44* m = pt_GetParticleMatrix();
            fn_80033584(a, a);
            MTH_Vec3CrossProduct(b, a, (MTH_tt_Vector3*)((char*)m + 0x20));
            MTH_Vec3CrossProduct(c, a, b);
        } else {
            fn_80017540(a, lbl_8054F078, lbl_8054F060, lbl_8054F060);
            fn_80017540(b, lbl_8054F060, lbl_8054F078, lbl_8054F060);
            fn_80017540(c, lbl_8054F060, lbl_8054F060, lbl_8054F078);
        }
        break;
    }
    default:
        fn_80017540(a, lbl_8054F078, lbl_8054F060, lbl_8054F060);
        fn_80017540(b, lbl_8054F060, lbl_8054F078, lbl_8054F060);
        fn_80017540(c, lbl_8054F060, lbl_8054F060, lbl_8054F078);
        break;
    }
}

// ---- 0x8019D130: pt_GetParticleMatrix()
MTH_tt_Matrix44* PAR_subsystem::pt_GetParticleMatrix() {
    if (*(unsigned long*)((char*)this + 0x1b8) & 0x200) {
        return (MTH_tt_Matrix44*)((char*)this + 0x124);
    }
    return (MTH_tt_Matrix44*)((char*)this + 0x94);
}

// NONMATCHING: 95.8% one-instruction difference in the mode-2 path
// ---- 0x8019D150: RotateAddAxis(MTH_tt_Vector3*, unsigned short, MTH_tt_Vector3*)
void PAR_subsystem::RotateAddAxis(MTH_tt_Vector3* axis, unsigned short mode, MTH_tt_Vector3* v) {
    switch (mode) {
    case 1: {
        MTH_tt_Matrix44* m = pt_GetParticleMatrix();
        MTH_Matrix44Vec3Transform(v, (MTH_tt_Matrix44*)((char*)m + 0x40), v);
        break;
    }
    case 3: {
        MTH_tt_Matrix44* m = fn_802A2B1C(lbl_8054E194);
        MTH_Matrix44Vec3Transform(v, m, v);
        break;
    }
    case 2: {
        MTH_tt_Vector3 c, a;
        GetGenCenter((MTH_tt_TrMatrix*)((char*)this + 0x94), &c);
        fn_80010CE0(&a, axis, &c);
        if (MTH_b_Vec3NullEpsilon(&a, lbl_8054F238)) {
            break;
        }
        MTH_tt_Matrix44* m = pt_GetParticleMatrix();
        fn_80033584(&a, &a);
        MTH_tt_Vector3 r14, r8;
        MTH_Vec3CrossProduct(&r14, &a, (MTH_tt_Vector3*)((char*)m + 0x20));
        MTH_Vec3CrossProduct(&r8, &a, &r14);
        MTH_tt_Matrix44 rm;
        rm.m[0][0] = a.x;  rm.m[0][1] = a.y;  rm.m[0][2] = a.z;  rm.m[0][3] = lbl_8054F060;
        rm.m[1][0] = r14.x; rm.m[1][1] = r14.y; rm.m[1][2] = r14.z; rm.m[1][3] = lbl_8054F078;
        rm.m[2][0] = r8.x; rm.m[2][1] = r8.y; rm.m[2][2] = r8.z; rm.m[2][3] = lbl_8054F060;
        rm.m[3][0] = lbl_8054F060; rm.m[3][1] = lbl_8054F060; rm.m[3][2] = lbl_8054F060; rm.m[3][3] = lbl_8054F078;
        MTH_Matrix44Vec3Transform(v, &rm, v);
        break;
    }
    default:
        break;
    }
}

// NONMATCHING: 81.9% loop block layout differs
// ---- 0x8019D2C0: Update()
// Walks the live particle list (head at +0x1E2, records of 0x154 bytes at +0x1E4), applies death, timing, motion,
// the speed/position/angle updates, the blend, constraints and trail, and moves each particle to the next index.
unsigned long PAR_subsystem::Update() {
    PAR_cfg_* cfg = PS_CFG(this);
    if (cfg == 0 || (*(unsigned long*)((char*)this + 0x1b8) & 0x2) == 0 || lbl_8054F060 == lbl_8054DBB8) {
        return 0;
    }
    char* obj = *(char**)((char*)this + 0x1bc);
    char* q = fn_8006D108(*(void**)(obj + 0x18), 1, 1);
    MTH_tt_Vector3 dir;
    fn_80010CE0(&dir, (MTH_tt_Vector3*)(q + 0x80), (MTH_tt_Vector3*)(obj + 0x5c));

    char* recs = *(char**)((char*)this + 0x250);
    for (unsigned long i = 0; i < (unsigned long)cfg->count248; i++) {
        *(unsigned short*)(recs + i * 8 + 2) = 0;
    }
    if (*(long*)((char*)this + 0x1dc) == 0) {
        *(unsigned long*)((char*)this + 0x1d8) = 0;
        *(unsigned short*)((char*)this + 0x1e0) = 0xffff;
        *(unsigned short*)((char*)this + 0x1e2) = 0xffff;
    }

    unsigned long result = 0;
    unsigned short idx = *(unsigned short*)((char*)this + 0x1e2);
    float dt = lbl_8054DBB8;
    MTH_tt_Vector3 vacc, vvel, vpos;
    while (idx != 0xffff) {
        K3D_tt_Particule* p = (K3D_tt_Particule*)(*(char**)((char*)this + 0x1e4) + idx * 0x154);
        char* ph = PS_CFG(this)->table24c + p->u00 * 0xe4;
        PAR_subsystem_UpdateParams pr;
        pr.p = p;
        pr.em = ph;
        pr.t = 0.0f;
        pr.dir = &dir;
        if (p->f78 < dt) {
            result |= UpdateDeath(pr);
            if (p->u00 == 0xffff) {
                idx = p->u06;
                continue;
            }
            ph = PS_CFG(this)->table24c + p->u00 * 0xe4;
            pr.em = ph;
        }
        p->f78 = p->f78 - dt;
        p->f80 = p->f80 + dt;
        p->t84 = p->t84 + dt;

        float f0ratio = (*(float*)(ph + 0x8) != lbl_8054F060) ? p->f80 / *(float*)(ph + 0x8) : lbl_8054F060;
        float f1prod = p->f80 * p->f7c;
        pr.t = (*(unsigned short*)(ph + 0x2) & 0x40) ? f0ratio : f1prod;

        if (cfg->flags240 & 0x20) {
            UpdateTimeTransfert(pr);
        }
        if (cfg->mode50 == 0xe) {
            UpdateMotion(pr);
        } else {
            if (!MTH_b_Vec3Null(&p->acc)) {
                MTH_M_VecCopy(&vacc, &p->acc);
                UpdateSpeedUp(pr, vacc);
                MTH_Vec3Add(&p->vel, &p->vel, &vacc);
            }
            if (!MTH_b_Vec3Null(&p->vel)) {
                MTH_M_VecCopy(&vvel, &p->vel);
                UpdateSpeed(pr, vvel);
                MTH_Vec3Add(&p->pos, &p->pos, &vvel);
            }
        }
        MTH_M_VecCopy(&vpos, &p->pos);
        if ((cfg->flags240 & 0x1000) || *(void**)(ph + 0xac) != 0 || *(void**)(ph + 0xb0) != 0 ||
            *(void**)(ph + 0xb4) != 0) {
            UpdatePosition(pr);
        }
        if (p->rot.x != lbl_8054F060 || p->rot.y != lbl_8054F060 || p->rot.z != lbl_8054F060) {
            UpdateAngle(pr);
        }
        InterpolePBlend(p, (PAR_tt_Phase*)ph);
        if (cfg->flags240 & 0xFF000000) {
            Constraints(&vpos, p);
            if (p->f78 == lbl_8054F080) {
                result |= KillParticule(p);
                idx = p->u06;
                continue;
            }
        }
        if (*(void**)((char*)p + 0x12c) != 0) {
            *(float*)((char*)p + 0x134) = *(float*)((char*)p + 0x134) + dt;
            UpdateTrail(pr);
        }
        unsigned short* rr = (unsigned short*)(*(char**)((char*)this + 0x250) + p->u00 * 8);
        rr[1] = rr[1] + 1;
        idx = p->u06;
    }
    return result;
}

// NONMATCHING: 76.1% loop block layout differs
// ---- 0x8019D6C4: fn_8019D6C4 (R4 name PAR_subsystem::UpdateFast), a lighter Update() that kills expired particles
// directly and uses the first phase record for every particle.
extern "C" unsigned long fn_8019D6C4(PAR_subsystem* self) {
    char* s = (char*)self;
    PAR_cfg_* cfg = PS_CFG(self);
    if (cfg == 0 || (*(unsigned long*)(s + 0x1b8) & 0x2) == 0 || lbl_8054F060 == lbl_8054DBB8) {
        return 0;
    }
    char* obj = *(char**)(s + 0x1bc);
    char* q = fn_8006D108(*(void**)(obj + 0x18), 1, 1);
    MTH_tt_Vector3 dir;
    fn_80010CE0(&dir, (MTH_tt_Vector3*)(q + 0x80), (MTH_tt_Vector3*)(obj + 0x5c));
    if (*(long*)(s + 0x1dc) == 0) {
        *(unsigned long*)(s + 0x1d8) = 0;
        *(unsigned short*)(s + 0x1e0) = 0xffff;
        *(unsigned short*)(s + 0x1e2) = 0xffff;
    }
    unsigned long result = 0;
    unsigned short idx = *(unsigned short*)(s + 0x1e2);
    char* table = cfg->table24c;
    float dt = lbl_8054DBB8;
    MTH_tt_Vector3 tmp14, tmp8;
    while (idx != 0xffff) {
        K3D_tt_Particule* p = (K3D_tt_Particule*)(*(char**)(s + 0x1e4) + idx * 0x154);
        if (p->f78 < dt) {
            result |= self->KillParticule(p);
            idx = p->u06;
            continue;
        }
        p->f78 = p->f78 - dt;
        p->f80 = p->f80 + dt;
        p->t84 = p->t84 + dt;
        fn_80015FD4(&tmp14, &p->acc, dt);
        MTH_Vec3Add(&p->vel, &p->vel, &tmp14);
        fn_80015FD4(&tmp8, &p->vel, dt * *(float*)(obj + 0x54));
        MTH_Vec3Add(&p->pos, &p->pos, &tmp8);
        if (cfg->flags240 & 0x1000) {
            MTH_Vec3AddScaleEqual(&p->pos, &dir, cfg->f270);
        }
        if (p->rot.x != lbl_8054F060 || p->rot.y != lbl_8054F060 || p->rot.z != lbl_8054F060) {
            p->ang.x = p->rot.x * dt + p->ang.x;
            p->ang.y = p->rot.y * dt + p->ang.y;
            p->ang.z = p->rot.z * dt + p->ang.z;
        }
        self->InterpolePBlendFast(p, (PAR_tt_Phase*)table);
        if (cfg->flags240 & 0xFF000000) {
            self->Constraints(&p->pos, p);
            if (p->f78 == lbl_8054F080) {
                result |= self->KillParticule(p);
                idx = p->u06;
                continue;
            }
        }
        if (*(void**)((char*)p + 0x12c) != 0) {
            *(float*)((char*)p + 0x134) = *(float*)((char*)p + 0x134) + dt;
            PAR_subsystem_UpdateParams pr;
            pr.p = p;
            pr.em = table;
            pr.t = 0.0f;
            pr.dir = &dir;
            self->UpdateTrail(pr);
        }
        idx = p->u06;
    }
    return result;
}

// NONMATCHING: 91.7% register allocation and the loop's cfg reload differ
// ---- 0x8019D984: UpdateDeath(PAR_subsystem_UpdateParams&)
long PAR_subsystem::UpdateDeath(PAR_subsystem_UpdateParams& pr) {
    long ret = 0;
    K3D_tt_Particule* p = pr.p;
    char* em = pr.em;
    if ((unsigned long)p->u00 != (unsigned long)(PS_CFG(this)->count248 - 1)) {
        fn_8019A04C(this, p, em + 0xe4);
        memcpy((char*)p + 0xa8, (char*)p + 0xc8, 0x20);
        memcpy((char*)p + 0x88, (char*)p + 0xc8, 0x20);
        SetPBlend((K3D_tt_ParBlend*)((char*)p + 0xc8), (PAR_tt_Phase*)(em + 0x1c8),
                  (K3D_tt_ParBlend*)((char*)p + 0x88), p->u02);
        p->u00++;
    } else {
        if (PS_CFG(this)->flags240 & 0x20) {
            for (long i = 0; i < 4; i++) {
                unsigned long type = PS_CFG(this)->type70[i];
                if (type != 0) {
                    PAR_subsystem* child = PS_CHILD(this, i);
                    if (child != 0 && type == 9) {
                        child->AddTransfert(p, 0);
                    }
                }
            }
        }
        ret = KillParticule(p);
    }
    return ret;
}

// NONMATCHING: 90.9% loop index and child pointer register allocation differ
// ---- 0x8019DA98: UpdateTimeTransfert(PAR_subsystem_UpdateParams&)
void PAR_subsystem::UpdateTimeTransfert(PAR_subsystem_UpdateParams& pr) {
    char* em = pr.em;
    float one = lbl_8054F078;
    float zero = lbl_8054F060;
    for (long i = 0; i < 4; i++) {
        unsigned long type = PS_CFG(this)->type70[i];
        if (type != 0) {
            PAR_subsystem* child = PS_CHILD(this, i);
            if (child != 0 && type == 0xb) {
                float f29 = lbl_8054F078;
                MTH_tt_Curve* curve = *(MTH_tt_Curve**)(em + 0xd4 + 4 * i);
                if (curve != 0) {
                    f29 = MTH_f32_CurveInterpolate(curve, pr.t);
                    if (f29 > zero && f29 < one) {
                        float r = f32_RandInter(zero, one);
                        f29 = (r < f29) ? lbl_8054F078 : lbl_8054F060;
                    }
                }
                if (f29 > zero) {
                    child->AddTransfert(pr.p, 0);
                }
            }
        }
    }
}

// NONMATCHING: 97.0% register allocation differs
// ---- 0x8019DBC0: UpdateMotion(PAR_subsystem_UpdateParams&)
void PAR_subsystem::UpdateMotion(PAR_subsystem_UpdateParams& pr) {
    K3D_tt_Particule* p = pr.p;
    MTH_tt_Vector3 v, t;
    fn_80015FD4(&t, &p->acc, lbl_8054DBB8);
    MTH_Vec3Add(&p->vel, &p->vel, &t);
    MTH_M_VecCopy(&v, &p->vel);
    MTH_Vec3Add(&v, &v, &p->force);
    fn_80033584(&p->dir, &v);
    fn_8001594C(&p->force);
    float s = *(float*)((char*)(*(char**)((char*)this + 0x1bc)) + 0x54);
    fn_80015FD4(&v, &v, lbl_8054DBB8 * s);
    PAR_cfg_* cfg = PS_CFG(this);
    float rnd = f32_RandInter(cfg->f234 - cfg->f238, cfg->f234 + cfg->f238);
    p->vel.z = p->vel.z - lbl_8054DBB8 * rnd;
    MTH_Vec3Add(&p->pos, &p->pos, &v);
}

// ---- 0x8019DCA0: UpdateSpeedUp(PAR_subsystem_UpdateParams&, MTH_tt_Vector3&)
void PAR_subsystem::UpdateSpeedUp(PAR_subsystem_UpdateParams& pr, MTH_tt_Vector3& out) {
    K3D_tt_Particule* p = pr.p;
    char* em = pr.em;
    float t = pr.t;
    MTH_tt_Vector3* o = &out;
    if (*(void**)(em + 0x94) != 0) {
        fn_80015FD4(o, o, MTH_f32_CurveInterpolate(*(MTH_tt_Curve**)(em + 0x94), t));
    }
    if (!MTH_b_Vec3NullEpsilon(o, lbl_8054F238)) {
        if (*(void**)(em + 0x98) != 0 || *(void**)(em + 0x9c) != 0 || *(void**)(em + 0xa0) != 0) {
            float mag = PSVECMag(o);
            fn_80033584(o, o);
            MTH_tt_Vector3 a20, a14, a8;
            RotateAxis(&a20, &a14, &a8, &p->pos, *(unsigned short*)(em + 0xd0));
            if (*(void**)(em + 0x98) != 0) {
                float ang = lbl_8054F350 * MTH_f32_CurveInterpolate(*(MTH_tt_Curve**)(em + 0x98), t) / lbl_8054F230;
                fn_8003B650(o, o, &a20, ang);
            }
            if (*(void**)(em + 0x9c) != 0) {
                float ang = lbl_8054F350 * MTH_f32_CurveInterpolate(*(MTH_tt_Curve**)(em + 0x9c), t) / lbl_8054F230;
                fn_8003B650(o, o, &a14, ang);
            }
            if (*(void**)(em + 0xa0) != 0) {
                float ang = lbl_8054F350 * MTH_f32_CurveInterpolate(*(MTH_tt_Curve**)(em + 0xa0), t) / lbl_8054F230;
                fn_8003B650(o, o, &a8, ang);
            }
            fn_80033584(o, o);
            fn_80015FD4(o, o, mag);
        }
    }
    fn_80015FD4(o, o, lbl_8054DBB8);
}

// NONMATCHING: 99.8% one register difference
// ---- 0x8019DE5C: UpdateSpeed(PAR_subsystem_UpdateParams&, MTH_tt_Vector3&)
void PAR_subsystem::UpdateSpeed(PAR_subsystem_UpdateParams& pr, MTH_tt_Vector3& out) {
    K3D_tt_Particule* p = pr.p;
    char* em = pr.em;
    float t = pr.t;
    MTH_tt_Vector3* o = &out;
    if (*(void**)(em + 0x84) != 0) {
        fn_80015FD4(o, o, MTH_f32_CurveInterpolate(*(MTH_tt_Curve**)(em + 0x84), t));
    }
    if (!MTH_b_Vec3NullEpsilon(o, lbl_8054F238)) {
        if (*(void**)(em + 0x88) != 0 || *(void**)(em + 0x8c) != 0 || *(void**)(em + 0x90) != 0) {
            float mag = PSVECMag(o);
            fn_80033584(o, o);
            MTH_tt_Vector3 a20, a14, a8;
            RotateAxis(&a20, &a14, &a8, &p->pos, *(unsigned short*)(em + 0xce));
            if (*(void**)(em + 0x88) != 0) {
                float ang = lbl_8054F350 * MTH_f32_CurveInterpolate(*(MTH_tt_Curve**)(em + 0x88), t) / lbl_8054F230;
                fn_8003B650(o, o, &a20, ang);
            }
            if (*(void**)(em + 0x8c) != 0) {
                float ang = lbl_8054F350 * MTH_f32_CurveInterpolate(*(MTH_tt_Curve**)(em + 0x8c), t) / lbl_8054F230;
                fn_8003B650(o, o, &a14, ang);
            }
            if (*(void**)(em + 0x90) != 0) {
                float ang = lbl_8054F350 * MTH_f32_CurveInterpolate(*(MTH_tt_Curve**)(em + 0x90), t) / lbl_8054F230;
                fn_8003B650(o, o, &a8, ang);
            }
            fn_80033584(o, o);
            fn_80015FD4(o, o, mag);
        }
    }
    fn_80033584(&p->dir, o);
    fn_8001594C(&p->force);
    float s = *(float*)((char*)(*(char**)((char*)this + 0x1bc)) + 0x54);
    fn_80015FD4(o, o, lbl_8054DBB8 * s);
}

// ---- 0x8019E038: UpdatePosition(PAR_subsystem_UpdateParams&)
void PAR_subsystem::UpdatePosition(PAR_subsystem_UpdateParams& pr) {
    K3D_tt_Particule* p = pr.p;
    char* em = pr.em;
    float t = pr.t;
    MTH_tt_Vector3 tmp;
    fn_8001594C(&tmp);
    PAR_cfg_* cfg = PS_CFG(this);
    if (cfg->flags240 & 0x1000) {
        MTH_Vec3AddScaleEqual(&p->pos, pr.dir, cfg->f270);
    }
    if (*(void**)(em + 0xac) != 0) {
        tmp.x = MTH_f32_CurveInterpolate(*(MTH_tt_Curve**)(em + 0xac), t);
    }
    if (*(void**)(em + 0xb0) != 0) {
        tmp.y = MTH_f32_CurveInterpolate(*(MTH_tt_Curve**)(em + 0xb0), t);
    }
    if (*(void**)(em + 0xb4) != 0) {
        tmp.z = MTH_f32_CurveInterpolate(*(MTH_tt_Curve**)(em + 0xb4), t);
    }
    RotateAddAxis(&p->pos, *(unsigned short*)(em + 0xd2), &tmp);
    MTH_Vec3Add(&p->pos, &tmp, &p->pos);
}

// ---- 0x8019E124: UpdateAngle(PAR_subsystem_UpdateParams&)
void PAR_subsystem::UpdateAngle(PAR_subsystem_UpdateParams& pr) {
    K3D_tt_Particule* p = pr.p;
    char* em = pr.em;
    float t = pr.t;
    float f30 = p->rot.x;
    if (*(void**)(em + 0xa4) != 0) {
        f30 = f30 * MTH_f32_CurveInterpolate(*(MTH_tt_Curve**)(em + 0xa4), t);
    }
    if (*(void**)(em + 0xa8) != 0) {
        f30 = f30 + MTH_f32_CurveInterpolate(*(MTH_tt_Curve**)(em + 0xa8), t);
    }
    p->ang.x = f30 * lbl_8054DBB8 + p->ang.x;
    p->ang.y = p->rot.y * lbl_8054DBB8 + p->ang.y;
    p->ang.z = p->rot.z * lbl_8054DBB8 + p->ang.z;
}

struct PAR_TrailNode_ {
    MTH_tt_Vector3 pos;                     // +0x00
    MTH_tt_Vector3 vel;                     // +0x0C
    char pad[0x28 - 0x18];
};

inline PAR_TrailNode_* PAR_TrailNodeAt(char* rec, long head) {
    return (PAR_TrailNode_*)(*(char**)(rec + 0x12c) + head * 0x28);
}

// ---- 0x8019E1F0: UpdateTrail(PAR_subsystem_UpdateParams&)
void PAR_subsystem::UpdateTrail(PAR_subsystem_UpdateParams& pr) {
    char* rec = (char*)pr.p;
    long head = *(unsigned short*)(rec + 0x130);
    while (head != *(unsigned short*)(rec + 0x132)) {
        MTH_tt_Vector3 t;
        fn_80015FD4(&t, &PAR_TrailNodeAt(rec, head)->vel, lbl_8054DBB8);
        MTH_Vec3Add(&PAR_TrailNodeAt(rec, head)->pos, &PAR_TrailNodeAt(rec, head)->pos, &t);
        if (PS_CFG(this)->flags240 & 0x1000) {
            MTH_Vec3AddScaleEqual(&PAR_TrailNodeAt(rec, head)->pos, pr.dir, PS_CFG(this)->f270);
        }
        fn_8001594C(&PAR_TrailNodeAt(rec, head)->vel);
        head = (head + 1) % PS_CFG(this)->count14c;
    }
    MTH_tt_Vector3 t2;
    float d = lbl_8054DBB8 / (lbl_8054FBD8 + PS_CFG(this)->f150);
    fn_80015FD4(&t2, (MTH_tt_Vector3*)(rec + 0x13c), d);
    *(float*)(rec + 0x148) = PSVECMag(&t2);
    *(float*)(rec + 0x138) = *(float*)(rec + 0x138) - *(float*)(rec + 0x148);
    PAR_TrailNode_* nd = PAR_TrailNodeAt(rec, *(unsigned short*)(rec + 0x130));
    MTH_Vec3Add(&nd->pos, &nd->pos, &t2);
}
