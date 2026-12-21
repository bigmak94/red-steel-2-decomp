// PAR_subsystem particle updates, 0x8019A838-0x8019E318 (packet D0512).
// The particle record (K3D_tt_Particule) and the subsystem config block (this+0x214) are viewed through local
// structs with real offsets; the subsystem itself is only reached through its member functions.
#include "LyN/lyn.h"

struct PAR_tt_Phase;
struct K3D_tt_ParBlend;
struct MTH_tt_TrMatrix {                   // 0x90: matrix, inverse matrix, flags
    MTH_tt_Matrix44 m;
    MTH_tt_Matrix44 inv;
    char p80[0x10];
};
struct MTH_tt_Curve;
struct K3D_tt_Particule;

extern float lbl_8054DBB8;                  // frame step (dt) multiplier
extern const float lbl_8054F060;                  // 0.0f
extern const float lbl_8054F078;                  // 1.0f
extern const float lbl_8054F080;                  // -1.0f (sentinel written to particle +0x78)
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
extern "C" float fn_80033584(MTH_tt_Vector3* out, const MTH_tt_Vector3* in);           // out = normalize(in)
extern "C" void fn_8001594C(MTH_tt_Vector3* v);               // v = 0
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);
extern "C" float fn_8001B77C(MTH_tt_Vector3* v);
extern "C" float fn_80016250(float x);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3AddScale(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float k);
long INT_b_FullRayTriangle(MTH_tt_Vector3* o, MTH_tt_Vector3* d, MTH_tt_Vector3* v0,
                           MTH_tt_Vector3* v1, MTH_tt_Vector3* v2, float* t, MTH_tt_Vector3* n);
extern "C" void fn_8003B650(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float angle, const MTH_tt_Vector3* axis);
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
    char p12c[0x154 - 0x12c];               // record size 0x154 (array at subsystem+0x1E4)
};

struct PAR_tt_Constraint {                  // stride 0x44, 8 records at cfg+0x2B0
    unsigned long type;                     // +0x00: constraint type 0..12 (Constraints() switch)
    union { float f04; unsigned long u04; };   // +0x04: limit / radius / zone mask (also a vector 0x04..0x0C)
    union { float f08; unsigned long u08; };   // +0x08: bounce factor / zone mask
    union { float f0c; unsigned long u0c; };   // +0x0C: contact strength / bit 0 = relative to the owner
    union { float f10; unsigned long u10; };   // +0x10: radius / zone count (also a vector 0x10..0x18)
    union { float f14; unsigned long flags14; };   // +0x14: bit 0 selects the second query
    unsigned long u18;                      // +0x18: bit 0 = keep the speed norm (type 9)
    float f1c, f20, f24, f28, f2c;          // +0x1C..0x2C: type 11 radius and force factors
    unsigned long u30;                      // +0x30: bit 0 = keep the speed norm (type 11)
    char p34[0x44 - 0x34];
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
    float f1a8, f1ac;                       // +0x1A8: collision radius factors (x/y, z)
    char p1b0[0x234 - 0x1b0];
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
    char p2ae[0x2b0 - 0x2ae];
    PAR_tt_Constraint cons[8];              // +0x2B0: constraints (enabled by flags240 bits 24..31)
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

struct K3D {
    void GZone_GetForce(MTH_tt_Vector3* out, K3D_tt_GZone* z, MTH_tt_Vector3* pos);
    unsigned long GZone_GetForMatrix(K3D_tt_GZone** out, unsigned long max, unsigned long a, unsigned long b,
                                     MTH_tt_TrMatrix* m, MTH_tt_Vector3* p0, MTH_tt_Vector3* p1, unsigned long force);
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
    MTH_tt_TrMatrix* pt_GetParticleMatrix();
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

extern float lbl_8054F260;
extern void* lbl_8054DD84;
extern "C" void* memset(void* d, int c, unsigned long n);
extern "C" void fn_801109FC(void* obj, long a, long b);
struct ViD_tt_RayCast { MTH_tt_Vector3 hit; MTH_tt_Vector3 normal; char p18[0x5c - 0x18]; };
class ViD { public: void InitRayCast(ViD_tt_RayCast* ray, unsigned long mask, MTH_tt_Vector3* from, unsigned long flags); };
struct OBJ { long b_RayCast(MTH_tt_Vector3* from, MTH_tt_Vector3* dir, ViD_tt_RayCast* rc, float f); };
void MTH_Vec3ProjPointOnLine(MTH_tt_Vector3* out, const MTH_tt_Vector3* p, const MTH_tt_Vector3* a0,
                             const MTH_tt_Vector3* a1);
struct PAR_owner_ { char p00[0x18]; char* obj; char p1c[0x54 - 0x1c]; float scale; };
#define PS_OWNER(s) (*(PAR_owner_**)((char*)(s) + 0x1bc))
#define PS_NPART(s) (*(unsigned long*)((char*)(s) + 0x1d8))
#define PS_PARTS(s) (*(K3D_tt_Particule**)((char*)(s) + 0x1e4))
#define PS_RAYOBJ(s) (*(OBJ**)((char*)(s) + 0x414))
#define VCOPY(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _a, _b; asm { psq_l _a, 0(_s), 0, 0; psq_st _a, 0(_d), 0, 0; psq_l _b, 8(_s), 1, 0; psq_st _b, 8(_d), 1, 0 } }
struct OBJ_Mat_ { char p00[0x80]; MTH_tt_Vector3 pos; };
inline MTH_tt_Vector3* OBJ_WorldPos(char* o) { return &((OBJ_Mat_*)fn_8006D108(o, 1, 1))->pos; }
#define OBJ_FLAGS(o) (*(unsigned long*)((o) + 0x18))


// Cell UV bounds; each case converts first the coordinate its first store uses (V-first / U-first), which gives the
// target's pairing of the int->float conversion slots (row shares ny's slot when col is converted first, and vice versa).
#define PAR_SPRITE_UV_CELL V0 = (float)row * invNy; V1 = V0 + invNy; U0 = (float)col * invNx; U1 = U0 + invNx;
#define PAR_SPRITE_UV_CELL_U U0 = (float)col * invNx; U1 = U0 + invNx; V0 = (float)row * invNy; V1 = V0 + invNy;
// NONMATCHING: 92.2% logic verified case by case; the conversion slots and one/invNx/invNy FPRs now match; the magic
// constant (f5, target f6), the case temporaries and the GPRs of the wrap/row/col code differ
// ---- 0x8019A838: UpdateUVForSpriteTex(K3D_tt_Particule*)
void PAR_subsystem::UpdateUVForSpriteTex(K3D_tt_Particule* p0) {
    K3D_tt_Particule* p = (K3D_tt_Particule*)p0;
    float one;
    float invNx, invNy;
    float U0, U1, V0, V1;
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
    one = 1.0f;
    invNx = 1.0f / (float)PS_CFG(this)->nx2a8;
    invNy = 1.0f / (float)PS_CFG(this)->ny2aa;

    switch (PS_CFG(this)->flip29c) {
    case 0: {
        PAR_SPRITE_UV_CELL_U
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
        PAR_SPRITE_UV_CELL_U
        p->uv[0] = one - U1;
        p->uv[1] = V0;
        p->uv[2] = one - U0;
        p->uv[3] = V1;
        break;
    }
    case 4: {
        PAR_SPRITE_UV_CELL_U
        p->uv[0] = U0;
        p->uv[1] = V0;
        p->uv[2] = U1;
        p->uv[3] = V1;
        break;
    }
    case 5: {
        PAR_SPRITE_UV_CELL_U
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


// NONMATCHING: 96.9% logic verified; int-to-float temp slots match, remaining: register numbers of t and of the phase halfword loads
// ---- 0x8019AB28: UpdateUVPhaseAnimation(K3D_tt_Particule*, PAR_tt_Phase*)
void PAR_subsystem::UpdateUVPhaseAnimation(K3D_tt_Particule* p, PAR_tt_Phase* ph) {
    PAR_cfg_* cfg = PS_CFG(this);
    if (cfg->p290 != 0) {
        ph = (PAR_tt_Phase*)cfg->table24c;
    }
    if ((long)ph->type != 1) {
        return;
    }
    float t;
    if (cfg->p290 != 0) {
        t = (p->t84 * cfg->f2a4) / lbl_8054F288;
    } else {
        t = p->f80 * p->f7c;
    }
    unsigned long cols = ph->cols;
    unsigned long hi = ph->c6 + ph->c8 * cols + 1;
    unsigned long base = ph->c2 + ph->c4 * cols;
    unsigned long total = fn_802A61DC(t * (float)(hi - base));
    total += base;
    ph->cols = cols > 1 ? cols : 1;
    ph->rows = ph->rows > 1 ? ph->rows : 1;
    float invCols = 1.0f / (float)ph->cols;
    float invRows = 1.0f / (float)ph->rows;
    unsigned long q = total / ph->cols;
    unsigned long r = total % ph->cols;
    float rf = (float)r * invCols;
    float qf = (float)q * invRows;
    p->uv[0] = rf;
    p->uv[1] = 1.0f - (qf + invRows);
    p->uv[2] = rf + invCols;
    p->uv[3] = 1.0f - qf;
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

#define PH_CURVE(ph, off) (*(MTH_tt_Curve**)((char*)(ph) + (off)))
#define PH_FLAGS(ph) (*(unsigned short*)((char*)(ph) + 0x2))
// ---- 0x8019AD10: InterpolePBlend(K3D_tt_Particule*, PAR_tt_Phase*)
// Blends the colour words and the three size values of the particle from the phase curves, then runs the UV update.
void PAR_subsystem::InterpolePBlend(K3D_tt_Particule* p, PAR_tt_Phase* ph) {
    float tA = p->f80 * p->f7c;
    float tB = (*(float*)((char*)ph + 0x8) != lbl_8054F060) ? p->f80 / *(float*)((char*)ph + 0x8) : lbl_8054F060;
    if (PS_CFG(this) == 0) {
        return;
    }
    unsigned long isLast = (unsigned long)ph >= (unsigned long)(PS_CFG(this)->table24c + PS_CFG(this)->count248 * 0xe4 - 0xe4);
    float k;
    unsigned long idx;
    unsigned long rgb;
    if (PH_CURVE(ph, 0x70) != 0) {
        k = MTH_f32_CurveInterpolate(PH_CURVE(ph, 0x70), tA);
        if ((long)k < 0) {
            k = lbl_8054F060;
        }
        if ((long)k > 7) {
            k = lbl_8054FBC0;
        }
        idx = fn_802A61DC(k);
        p->ca8 &= 0xff;
        unsigned long c = ABGR_u32_Interpol2Colors(p->col[idx], p->col[idx + 1], k - (float)idx);
        p->ca8 |= c & ~0xff;
        rgb = p->ca8 & ~0xff;
    } else {
        idx = 0;
        k = lbl_8054F060;
        rgb = p->c88 & ~0xff;
    }
    if (PH_CURVE(ph, 0x74) != 0) {
        if (PH_CURVE(ph, 0x74) != PH_CURVE(ph, 0x70)) {
            k = MTH_f32_CurveInterpolate(PH_CURVE(ph, 0x74), tA);
            if ((long)k < 0) {
                k = lbl_8054F060;
            }
            if ((long)k > 7) {
                k = lbl_8054FBC0;
            }
            idx = fn_802A61DC(k);
        }
        p->ca8 &= ~0xff;
        unsigned long c = ABGR_u32_Interpol2Colors(p->col[idx], p->col[idx + 1], k - (float)idx);
        p->ca8 |= c & 0xff;
        idx = p->ca8 & 0xff;
    } else {
        idx = p->c88 & 0xff;
    }
    if (PH_FLAGS(ph) & 0x1) {
        if (PH_CURVE(ph, 0x64) != 0) {
            k = MTH_f32_CurveInterpolate(PH_CURVE(ph, 0x64), tA);
        } else {
            k = tA;
        }
        if (isLast) {
            rgb = ABGR_u32_Interpol2Colors(p->ca8 & ~0xff, PS_CFG(this)->c254 & ~0xff, k);
        } else {
            rgb = ABGR_u32_Interpol2Colors(p->ca8 & ~0xff, p->cc8 & ~0xff, k);
        }
    }
    if (PH_FLAGS(ph) & 0x2) {
        if (PH_CURVE(ph, 0x6c) != 0) {
            if (PH_CURVE(ph, 0x6c) != PH_CURVE(ph, 0x64)) {
                k = MTH_f32_CurveInterpolate(PH_CURVE(ph, 0x6c), tA);
            }
        } else {
            k = tA;
        }
        if (isLast) {
            idx = ABGR_u32_Interpol2Colors(p->ca8 & 0xff, PS_CFG(this)->c254 & 0xff, k);
        } else {
            idx = ABGR_u32_Interpol2Colors(p->ca8 & 0xff, p->cc8 & 0xff, k);
        }
    }
    p->c88 = rgb | idx;
    if (PH_FLAGS(ph) & 0x4) {
        k = tA;
        if (PH_CURVE(ph, 0x68) != 0) {
            k = MTH_f32_CurveInterpolate(PH_CURVE(ph, 0x68), tA);
        }
        if (isLast) {
            p->s8c = fn_80085FD0(p->sac, PS_CFG(this)->f258, k);
            p->s90 = fn_80085FD0(p->sb0, PS_CFG(this)->f25c, k);
            p->s94 = fn_80085FD0(p->sb4, PS_CFG(this)->f260, k);
        } else {
            p->s8c = fn_80085FD0(p->sac, p->scc, k);
            p->s90 = fn_80085FD0(p->sb0, p->sd0, k);
            p->s94 = fn_80085FD0(p->sb4, p->sd4, k);
        }
    } else {
        p->s8c = p->sac;
        p->s90 = p->sb0;
        p->s94 = p->sb4;
    }
    if (PH_CURVE(ph, 0x78) != 0) {
        k = MTH_f32_CurveInterpolate(PH_CURVE(ph, 0x78), (PH_FLAGS(ph) & 0x40) ? tB : tA);
        p->s8c = p->s8c * k;
    }
    if (PH_CURVE(ph, 0x7c) != 0) {
        if (PH_CURVE(ph, 0x7c) != PH_CURVE(ph, 0x78)) {
            k = MTH_f32_CurveInterpolate(PH_CURVE(ph, 0x7c), (PH_FLAGS(ph) & 0x40) ? tB : tA);
        }
        p->s90 = p->s90 * k;
    }
    if (PH_CURVE(ph, 0x80) != 0) {
        if (PH_CURVE(ph, 0x80) != PH_CURVE(ph, 0x7c)) {
            tB = (PH_FLAGS(ph) & 0x40) ? tB : tA;
            k = MTH_f32_CurveInterpolate(PH_CURVE(ph, 0x80), tB);
        }
        p->s94 = p->s94 * k;
    }
    if (PS_CFG(this)->mode54 == 1 && PS_CFG(this)->u158 == 2) {
        return;
    }
    if (PS_CFG(this)->mode54 == 4) {
        if (PS_CFG(this)->u294 != 0) {
            UpdateUVForSpriteTex(p);
        }
    } else {
        UpdateUVPhaseAnimation(p, ph);
    }
}

// ---- 0x8019B22C: InterpolePBlendFast(K3D_tt_Particule*, PAR_tt_Phase*)
// Same blend as InterpolePBlend, always using the config targets (the last-phase path).
void PAR_subsystem::InterpolePBlendFast(K3D_tt_Particule* p, PAR_tt_Phase* ph) {
    float tA = p->f80 * p->f7c;
    float tB = (*(float*)((char*)ph + 0x8) != lbl_8054F060) ? p->f80 / *(float*)((char*)ph + 0x8) : lbl_8054F060;
    if (PS_CFG(this) == 0) {
        return;
    }
    float k;
    unsigned long idx;
    unsigned long rgb;
    if (PH_CURVE(ph, 0x70) != 0) {
        k = MTH_f32_CurveInterpolate(PH_CURVE(ph, 0x70), tA);
        if ((long)k < 0) {
            k = lbl_8054F060;
        }
        if ((long)k > 7) {
            k = lbl_8054FBC0;
        }
        idx = fn_802A61DC(k);
        p->ca8 &= 0xff;
        unsigned long c = ABGR_u32_Interpol2Colors(p->col[idx], p->col[idx + 1], k - (float)idx);
        p->ca8 |= c & ~0xff;
        rgb = p->ca8 & ~0xff;
    } else {
        idx = 0;
        k = lbl_8054F060;
        rgb = p->c88 & ~0xff;
    }
    if (PH_CURVE(ph, 0x74) != 0) {
        if (PH_CURVE(ph, 0x74) != PH_CURVE(ph, 0x70)) {
            k = MTH_f32_CurveInterpolate(PH_CURVE(ph, 0x74), tA);
            if ((long)k < 0) {
                k = lbl_8054F060;
            }
            if ((long)k > 7) {
                k = lbl_8054FBC0;
            }
            idx = fn_802A61DC(k);
        }
        p->ca8 &= ~0xff;
        unsigned long c = ABGR_u32_Interpol2Colors(p->col[idx], p->col[idx + 1], k - (float)idx);
        p->ca8 |= c & 0xff;
        idx = p->ca8 & 0xff;
    } else {
        idx = p->c88 & 0xff;
    }
    if (PH_FLAGS(ph) & 0x1) {
        if (PH_CURVE(ph, 0x64) != 0) {
            k = MTH_f32_CurveInterpolate(PH_CURVE(ph, 0x64), tA);
        } else {
            k = tA;
        }
        rgb = ABGR_u32_Interpol2Colors(p->ca8 & ~0xff, PS_CFG(this)->c254 & ~0xff, k);
    }
    if (PH_FLAGS(ph) & 0x2) {
        if (PH_CURVE(ph, 0x6c) != 0) {
            if (PH_CURVE(ph, 0x6c) != PH_CURVE(ph, 0x64)) {
                k = MTH_f32_CurveInterpolate(PH_CURVE(ph, 0x6c), tA);
            }
        } else {
            k = tA;
        }
        idx = ABGR_u32_Interpol2Colors(p->ca8 & 0xff, PS_CFG(this)->c254 & 0xff, k);
    }
    p->c88 = rgb | idx;
    if (PH_FLAGS(ph) & 0x4) {
        k = tA;
        if (PH_CURVE(ph, 0x68) != 0) {
            k = MTH_f32_CurveInterpolate(PH_CURVE(ph, 0x68), tA);
        }
        p->s8c = fn_80085FD0(p->sac, PS_CFG(this)->f258, k);
        p->s90 = fn_80085FD0(p->sb0, PS_CFG(this)->f25c, k);
        p->s94 = fn_80085FD0(p->sb4, PS_CFG(this)->f260, k);
    } else {
        p->s8c = p->sac;
        p->s90 = p->sb0;
        p->s94 = p->sb4;
    }
    if (PH_CURVE(ph, 0x78) != 0) {
        k = MTH_f32_CurveInterpolate(PH_CURVE(ph, 0x78), (PH_FLAGS(ph) & 0x40) ? tB : tA);
        p->s8c = p->s8c * k;
    }
    if (PH_CURVE(ph, 0x7c) != 0) {
        if (PH_CURVE(ph, 0x7c) != PH_CURVE(ph, 0x78)) {
            k = MTH_f32_CurveInterpolate(PH_CURVE(ph, 0x7c), (PH_FLAGS(ph) & 0x40) ? tB : tA);
        }
        p->s90 = p->s90 * k;
    }
    if (PH_CURVE(ph, 0x80) != 0) {
        if (PH_CURVE(ph, 0x80) != PH_CURVE(ph, 0x7c)) {
            tB = (PH_FLAGS(ph) & 0x40) ? tB : tA;
            k = MTH_f32_CurveInterpolate(PH_CURVE(ph, 0x80), tB);
        }
        p->s94 = p->s94 * k;
    }
    if (PS_CFG(this)->mode54 == 1 && PS_CFG(this)->u158 == 2) {
        return;
    }
    if (PS_CFG(this)->mode54 == 4) {
        if (PS_CFG(this)->u294 != 0) {
            UpdateUVForSpriteTex(p);
        }
    } else {
        UpdateUVPhaseAnimation(p, ph);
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

// ---- 0x8019B8A0: SetTransfertConstraintContact(unsigned long, K3D_tt_Particule*, MTH_tt_Vector3*)
void PAR_subsystem::SetTransfertConstraintContact(unsigned long ul, K3D_tt_Particule* p, MTH_tt_Vector3* b) {
    if (PS_CFG(this) == 0) {
        return;
    }
    if (((PAR_tt_Phase*)(PS_CFG(this)->table24c + p->u00 * 0xe4))->u02 & 0x20) {
        p->f78 = -1.0f;
    }
    if (PS_CFG(this)->flags240 & 0x100000) {
        FrictionOnContact(p);
    }
    if (PS_CFG(this)->f1a4 != lbl_8054F060) {
        fn_8003B650(&p->vel, &p->vel, f32_RandInter(-PS_CFG(this)->f1a4, PS_CFG(this)->f1a4), &lbl_80424200);
    }
    switch (PS_CFG(this)->mode5c) {
    case 2:
        p->f78 = -1.0f;
        break;
    case 3:
        if (MTH_b_Vec3Null(&p->vel)) {
            p->f78 = -1.0f;
        }
        break;
    case 4:
        LimitSpeedAndRotate(p);
        break;
    case 5:
        LimitSpeedAndRotate(p);
        if (MTH_b_Vec3Null(&p->vel)) {
            p->f78 = -1.0f;
        }
        break;
    }
    if (PS_CFG(this)->flags240 & 0x20) {
        for (unsigned long i = 0; i < 4; i++) {
            if (PS_CFG(this)->type70[i] != 0 && PS_CHILD(this, i) != 0) {
                if ((ul != 0xFFFFFFFF && ul + 1 == PS_CFG(this)->type70[i]) || (unsigned long)PS_CFG(this)->type70[i] == 10) {
                    PS_CHILD(this, i)->AddTransfert(p, b);
                    if (PS_CFG(this)->flags240 & 0x10) {
                        p->f78 = -1.0f;
                    }
                }
            }
        }
    }
}

// 0x8019BA94 ConstraintGZoneForce() is defined after Constraints() (below): the target calls it out of line.

// ---- 0x8019BAFC: ConstraintContactPhys(unsigned long, K3D_tt_Particule*, MTH_tt_Vector3*, MTH_tt_Vector3*, float)
void PAR_subsystem::ConstraintContactPhys(unsigned long ul, K3D_tt_Particule* p0, MTH_tt_Vector3* a, MTH_tt_Vector3* b,
                                          float k) {
    K3D_tt_Particule* p = (K3D_tt_Particule*)p0;
    MTH_tt_Vector3 n, t2;               // n is dead after the projection: the target reuses its slot for the sum
    fn_80033584(&n, b);
    MTH_Vec3ProjSegmentOnSegment(&t2, &p->vel, &n);
    fn_800BAF3C(&t2);
    MTH_Vec3Add(&n, &p->vel, &t2);
    fn_80015FD4(&t2, &t2, k);
    MTH_Vec3Add(&t2, &t2, &n);
    MTH_M_VecCopy(&p->vel, &t2);
    SetTransfertConstraintContact(ul, p0, b);
}

#define PAR_MAXF(a, b) ((float)__fsel((a) - (b), (a), (b)))
#define VCOPY2(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _b, _a; asm { psq_l _a, 0(_s), 0, 0; psq_st _a, 0(_d), 0, 0; psq_l _b, 8(_s), 1, 0; psq_st _b, 8(_d), 1, 0 } }

// NONMATCHING: 99.6% logic verified block by block; callee-saved FPR/GPR assignment differs in types 0, 1 and 3
// ---- 0x8019BBCC: ConstraintGZoneContact(K3D_tt_GZone*, MTH_tt_Vector3*, K3D_tt_Particule*, unsigned long,
//                                       PAR_tt_Constraint*, float, float)
// Contact of a particle with a zone, by zone type: 3 = box, 0 = sphere (bit 0 of c->flags14: keep the particle
// inside instead of outside), 1 = capsule along the axis, 2 = triangle pair. The radius used is max(f1, f2).
void PAR_subsystem::ConstraintGZoneContact(K3D_tt_GZone* z, MTH_tt_Vector3* a, K3D_tt_Particule* p, unsigned long ul,
                                           PAR_tt_Constraint* c, float f1, float f2) {
    MTH_tt_Vector3 t60, t54, t48, t3c, v30, v24, v18, v0c;
    float t8;
    switch (z->type) {
    case 3: {
        fn_80010CE0(&t54, &p->pos, a);
        float len = PSVECMag(&t54) + PAR_MAXF(f1, f2);
        fn_80033584(&t54, &t54);
        fn_80015FD4(&t54, &t54, len);
        if (((K3D*)lbl_8054E178)->GZone_IntersectBox(z, a, &t54, &v18, &v0c, (c->flags14 & 1) ? 2 : 1) == 0) {
            break;
        }
        fn_80010CE0(&t54, &v18, a);
        float len2 = PSVECMag(&t54) - PAR_MAXF(f1, f2);
        fn_80033584(&t54, &t54);
        fn_80015FD4(&t54, &t54, len2);
        MTH_Vec3Add(&p->pos, &t54, a);
        VCOPY2(&t60, &v0c);
        ConstraintContactPhys(ul, p, 0, &t60, c->f0c);
        break;
    }
    case 0: {
        float R = PAR_MAXF(f1, f2);
        float rad = z->radius;
        fn_80010CE0(&t60, a, &z->center);
        long inA = 0;
        if (PSVECMag(&t60) - R <= rad) {
            inA = 1;
        }
        fn_80010CE0(&t60, &p->pos, &z->center);
        long inP = 0;
        if (PSVECMag(&t60) - R <= rad) {
            inP = 1;
        }
        if (c->flags14 & 1) {
            if (inP || !inA) {
                break;
            }
            fn_80033584(&t60, &t60);
            fn_80015FD4(&t60, &t60, rad - (lbl_8054F270 + R));
            MTH_Vec3Add(&p->pos, &t60, &z->center);
            fn_800BAF3C(&t60);
            SetTransfertConstraintContact(ul, p, &t60);
            ConstraintContactPhys(ul, p, 0, &t60, c->f0c);
        } else {
            if (!inP || inA) {
                break;
            }
            fn_80033584(&t60, &t60);
            fn_80015FD4(&t60, &t60, R + rad);
            MTH_Vec3Add(&p->pos, &t60, &z->center);
            SetTransfertConstraintContact(ul, p, &t60);
            ConstraintContactPhys(ul, p, 0, &t60, c->f0c);
        }
        break;
    }
    case 1: {
        fn_80010CE0(&t54, &p->pos, &z->center);
        float d = MTH_f32_Vec3DotProduct(&t54, &z->axis);
        float hl = z->halfLen;
        float rad = z->radius;
        t8 = PAR_MAXF(f1, f2);
        VCOPY2(&v30, &z->center);
        VCOPY2(&v24, &z->axis);
        if (d - t8 > hl + rad) {
            break;
        }
        if (fn_80016250(d) > hl) {
            if (d > lbl_8054F060) {
                MTH_Vec3AddScale(&t54, &v30, &v24, hl);
            } else {
                MTH_Vec3AddScale(&t54, &v30, &v24, -hl);
            }
            fn_80010CE0(&t3c, &p->pos, &t54);
            float len = PSVECMag(&t3c);
            if (len - t8 > rad) {
                break;
            }
            fn_80015FD4(&t3c, &t3c, (rad + t8) / len);
            MTH_Vec3Add(&p->pos, &t54, &t3c);
            VCOPY2(&t60, &t3c);
            SetTransfertConstraintContact(ul, p, &t60);
            ConstraintContactPhys(ul, p, 0, &t60, c->f0c);
        } else {
            fn_80015FD4(&t54, &v24, d);
            MTH_Vec3Add(&t54, &t54, &v30);
            fn_80010CE0(&t3c, &p->pos, &t54);
            float len = PSVECMag(&t3c);
            if (len - t8 > rad) {
                break;
            }
            fn_80015FD4(&t3c, &t3c, (rad + t8) / len);
            MTH_Vec3Add(&p->pos, &t54, &t3c);
            VCOPY2(&t60, &t3c);
            SetTransfertConstraintContact(ul, p, &t60);
            ConstraintContactPhys(ul, p, 0, &t60, c->f0c);
        }
        break;
    }
    case 2: {
        long hit = 0;
        fn_80010CE0(&t3c, &p->pos, a);
        float len0 = fn_8001B77C(&t3c);
        float R = PAR_MAXF(f1, f2);
        if (INT_b_FullRayTriangle(a, &t3c, &z->tri40, &z->tri34, &z->tri28, &t8, &v30)) {
            fn_80010CE0(&t54, &v30, a);
            if (fn_8001B77C(&t54) < len0) {
                fn_80010CE0(&t54, &z->tri34, &z->tri40);
                fn_80010CE0(&t48, &z->tri28, &z->tri40);
                fn_80033584(&t54, &t54);
                fn_80033584(&t48, &t48);
                MTH_Vec3CrossProduct(&t60, &t54, &t48);
                hit = 1;
            }
        }
        if (hit == 0) {
            if (INT_b_FullRayTriangle(a, &t3c, &z->tri28, &z->tri40, &z->tri4c, &t8, &v30)) {
                fn_80010CE0(&t54, &v30, a);
                if (fn_8001B77C(&t54) < len0) {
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
        MTH_Vec3Add(&p->pos, &v30, &t3c);
        SetTransfertConstraintContact(ul, p, &t60);
        ConstraintContactPhys(ul, p, 0, &t60, c->f0c);
        break;
    }
    }
}

// NONMATCHING: 98.7% logic verified block by block; callee-saved GPR assignment differs (i/ph/c, address temps)
// ---- 0x8019C2F8: Constraints(MTH_tt_Vector3*, K3D_tt_Particule*)
// Applies the 8 constraint slots of the subsystem (cfg+0x2B0, enabled by flags240 bits 24..31, disabled per phase by
// phase flag 0x100 << i) to one particle. rx/rz are the particle collision radii (owner scale * size * factor).
// Types: 1..6 axis planes (x>, x<, y>, y<, z>, z< ; 5/6 optionally relative to the owner height), 7 exponential
// damping of speed and rotation, 8 gravity zones (forces + contacts), 9 spherical attractor, 10 flocking
// (separation + alignment with the other particles), 11 vortex around an axis, 12 ray cast against an object.
void PAR_subsystem::Constraints(MTH_tt_Vector3* a, K3D_tt_Particule* p) {
    float mag11 = 0.0f;
    float rx, rz;
    float mag9 = mag11;
    MTH_tt_Vector3 v64, v58, v4c, v40, v34, n, v1c, v10;
    K3D_tt_GZone* zF[32][32];
    K3D_tt_GZone* zC[32][32];
    ViD_tt_RayCast rc;
    unsigned long nF[32];
    unsigned long nC[32];
    if (PS_CFG(this) == 0) {
        return;
    }
    rx = PS_OWNER(this)->scale * (p->s8c * PS_CFG(this)->f1a8);
    switch (PS_CFG(this)->mode54) {
    case 1:
    case 2:
    case 3:
        rz = PS_OWNER(this)->scale * (p->s8c * PS_CFG(this)->f1ac);
        break;
    default:
        rz = PS_OWNER(this)->scale * (p->s90 * PS_CFG(this)->f1ac);
        break;
    }
    PAR_tt_Phase* ph = (PAR_tt_Phase*)(PS_CFG(this)->table24c + p->u00 * 0xe4);
    for (unsigned long i = 0; i < 8; i++) {
        PAR_cfg_* cfg = PS_CFG(this);
        if (((cfg->flags240 >> 24) & (1 << i)) == 0) {
            continue;
        }
        if (ph->u02 & (0x100 << i)) {
            continue;
        }
        PAR_tt_Constraint* c = &cfg->cons[i];
        switch (c->type) {
        case 10: {
            long count = 0;
            fn_8001594C(&v1c);
            fn_8001594C(&v10);
            for (unsigned long j = 0; j < PS_NPART(this); j++) {
                if (p->u00 != 0xffff && i != j) {
                    fn_80010CE0(&v64, &p->pos, &PS_PARTS(this)[j].pos);
                    float len = PSVECMag(&v64);
                    if (len > 0.001f && len < c->f04) {
                        float k = 1.0f - len / c->f04;
                        fn_80033584(&v64, &v64);
                        fn_80015FD4(&v64, &v64, k);
                        MTH_Vec3Add(&v1c, &v1c, &v64);
                        count++;
                        MTH_Vec3AddScaleEqual(&v10, &PS_PARTS(this)[j].vel, k);
                    }
                }
            }
            if (count == 0) {
                break;
            }
            fn_80015FD4(&v1c, &v1c, 1.0f / (float)count);
            fn_80015FD4(&v10, &v10, 1.0f / (float)count);
            float speed = PSVECMag(&p->vel);
            MTH_Vec3AddScaleEqual(&p->vel, &v1c, c->f08);
            MTH_Vec3AddScaleEqual(&p->vel, &v10, c->f0c);
            fn_80033584(&p->vel, &p->vel);
            fn_80015FD4(&p->vel, &p->vel, speed);
            break;
        }
        case 1:
            if (p->pos.x - rx < c->f04) {
                fn_80017540(&n, 1.0f, 0.0f, 0.0f);
                p->pos.x = c->f04 + rx;
                p->vel.x = -p->vel.x * c->f08;
                SetTransfertConstraintContact(i, p, &n);
            }
            break;
        case 2:
            if (p->pos.x + rx > c->f04) {
                fn_80017540(&n, -1.0f, 0.0f, 0.0f);
                p->pos.x = c->f04 - rx;
                p->vel.x = -p->vel.x * c->f08;
                SetTransfertConstraintContact(i, p, &n);
            }
            break;
        case 3:
            if (p->pos.y - rx < c->f04) {
                fn_80017540(&n, 0.0f, 1.0f, 0.0f);
                p->pos.y = c->f04 + rx;
                p->vel.y = -p->vel.y * c->f08;
                SetTransfertConstraintContact(i, p, &n);
            }
            break;
        case 4:
            if (p->pos.y + rx > c->f04) {
                fn_80017540(&n, 0.0f, -1.0f, 0.0f);
                p->pos.y = c->f04 - rx;
                p->vel.y = -p->vel.y * c->f08;
                SetTransfertConstraintContact(i, p, &n);
            }
            break;
        case 5: {
            float lim = c->f04;
            if (c->u0c & 1) {
                char* o = PS_OWNER(this)->obj;
                if (OBJ_FLAGS(o) & 0x08000000) {
                    fn_801109FC(o, 1, 1);
                }
                lim += *(float*)(*(char**)o + 0x88);
            }
            if (p->pos.z - rz < lim) {
                fn_80017540(&n, 0.0f, 0.0f, 1.0f);
                p->pos.z = lim + rz;
                p->vel.z = -p->vel.z * c->f08;
                SetTransfertConstraintContact(i, p, &n);
            }
            break;
        }
        case 6: {
            float lim = c->f04;
            if (c->u0c & 1) {
                lim += *(float*)(fn_8006D108(PS_OWNER(this)->obj, 1, 1) + 0x88);
            }
            if (p->pos.z + rz > lim) {
                fn_80017540(&n, 0.0f, 0.0f, -1.0f);
                p->pos.z = lim - rz;
                p->vel.z = -p->vel.z * c->f08;
                SetTransfertConstraintContact(i, p, &n);
            }
            break;
        }
        case 7:
            p->vel.x *= (float)fn_802B844C(-c->f04 * lbl_8054DBB8);
            p->vel.y *= (float)fn_802B844C(-c->f08 * lbl_8054DBB8);
            p->vel.z *= (float)fn_802B844C(-c->f0c * lbl_8054DBB8);
            if (c->u10 != 0) {
                p->rot.x *= (float)fn_802B844C(-c->f14 * lbl_8054DBB8);
                p->rot.y *= (float)fn_802B844C(-c->f14 * lbl_8054DBB8);
                p->rot.z *= (float)fn_802B844C(-c->f14 * lbl_8054DBB8);
            }
            break;
        case 11: {
            MTH_Vec3Add(&v58, (MTH_tt_Vector3*)&c->f04, (MTH_tt_Vector3*)&c->f10);
            MTH_Vec3Add(&v58, &v58, OBJ_WorldPos(PS_OWNER(this)->obj));
            MTH_Vec3Add(&v4c, (MTH_tt_Vector3*)&c->f04, OBJ_WorldPos(PS_OWNER(this)->obj));
            fn_80010CE0(&v40, &p->pos, &v4c);
            if (!(fn_8001B77C(&v40) <= c->f2c * c->f2c)) {
                break;
            }
            MTH_Vec3ProjPointOnLine(&v64, &p->pos, &v4c, &v58);
            fn_80010CE0(&v58, &v64, &p->pos);
            float sq = fn_8001B77C(&v58);
            float r = c->f1c;
            if (!(sq <= r * r)) {
                break;
            }
            float k = 1.0f - ((r < 0.01f) ? 1.0f : sq / (r * r));
            if (c->u30 & 1) {
                mag11 = PSVECMag(&p->vel);
            }
            fn_80033584(&v34, &v58);
            float s = k * c->f20;
            fn_80033584(&v58, &v58);
            fn_80015FD4(&v58, &v58, s);
            MTH_Vec3Add(&p->vel, &p->vel, &v58);
            VCOPY(&v58, &v34);
            MTH_Vec3CrossProduct(&v4c, &v58, (MTH_tt_Vector3*)&c->f10);
            s = k * c->f24;
            fn_80033584(&v4c, &v4c);
            fn_80015FD4(&v4c, &v4c, s);
            MTH_Vec3Add(&p->vel, &p->vel, &v4c);
            s = k * c->f28;
            fn_80033584(&v58, (MTH_tt_Vector3*)&c->f10);
            fn_80015FD4(&v58, &v58, s);
            MTH_Vec3Add(&p->vel, &p->vel, &v58);
            if ((c->u30 & 1) && mag11 > 0.001f) {
                fn_80033584(&p->vel, &p->vel);
                fn_80015FD4(&p->vel, &p->vel, mag11);
            }
            break;
        }
        case 9: {
            MTH_Vec3Add(&v64, (MTH_tt_Vector3*)&c->f04, OBJ_WorldPos(PS_OWNER(this)->obj));
            fn_80010CE0(&v64, &v64, &p->pos);
            float sq = fn_8001B77C(&v64);
            float r = c->f10;
            if (!(sq <= r * r)) {
                break;
            }
            float s = (1.0f - ((r < 0.01f) ? 1.0f : sq / (r * r))) * c->f14;
            fn_80033584(&v64, &v64);
            fn_80015FD4(&v64, &v64, s);
            if (PS_CFG(this)->cons[i].u18 & 1) {
                mag9 = PSVECMag(&p->vel);
            }
            MTH_Vec3Add(&p->vel, &p->vel, &v64);
            if (PS_CFG(this)->cons[i].u18 & 1) {
                fn_80033584(&p->vel, &p->vel);
                fn_80015FD4(&p->vel, &p->vel, mag9);
            }
            break;
        }
        case 12: {
            if (PS_RAYOBJ(this) == 0) {
                break;
            }
            fn_80010CE0(&v64, &p->pos, a);
            if (MTH_b_Vec3NullEpsilon(&v64, 0.001f)) {
                break;
            }
            float R = (float)__fsel(rx - rz, rx, rz);
            float len = R + PSVECMag(&v64);
            fn_80033584(&v64, &v64);
            fn_80015FD4(&v64, &v64, len);
            memset(&rc, 0, sizeof(rc));
            ((ViD*)lbl_8054DD84)->InitRayCast(&rc, 0, &v64, 1);
            if (PS_RAYOBJ(this)->b_RayCast(&p->pos, &v64, &rc, fn_80033584(&v64, &v64))) {
                VCOPY(&p->pos, &rc.hit);
                MTH_Vec3AddScaleEqual(&p->pos, &v64, -(0.001f + R));
                ConstraintContactPhys(0xffffffff, p, 0, &rc.normal, c->f04);
            }
            break;
        }
        case 8: {
            unsigned long nz = 32;
            if (c->u10 <= 32) {
                nz = c->u10;
            }
            nF[nz] = ((K3D*)lbl_8054E178)->GZone_GetForMatrix(zF[nz], nz, c->u04, c->u08,
                *(MTH_tt_TrMatrix**)PS_OWNER(this)->obj, (MTH_tt_Vector3*)((char*)cfg + 0x28),
                (MTH_tt_Vector3*)((char*)cfg + 0x34), 1);
            nC[nz] = ((K3D*)lbl_8054E178)->GZone_GetForMatrix(zC[nz], nz, c->u04, c->u08,
                *(MTH_tt_TrMatrix**)PS_OWNER(this)->obj, (MTH_tt_Vector3*)((char*)PS_CFG(this) + 0x28),
                (MTH_tt_Vector3*)((char*)PS_CFG(this) + 0x34), 0);
            unsigned long j;
            for (j = 0; j < nF[nz]; j++) {
                ConstraintGZoneForce(zF[nz][j], p, c);
            }
            for (j = 0; j < nC[nz]; j++) {
                ConstraintGZoneContact(zC[nz][j], a, p, i, c, rx, rz);
            }
            break;
        }
        }
    }
}

// ---- 0x8019BA94: ConstraintGZoneForce(K3D_tt_GZone*, K3D_tt_Particule*, PAR_tt_Constraint*)
// (out of address order: defined after its caller Constraints() so that it is not inlined there)
void PAR_subsystem::ConstraintGZoneForce(K3D_tt_GZone* z, K3D_tt_Particule* p, PAR_tt_Constraint* c) {
    MTH_tt_Vector3 f;
    ((K3D*)lbl_8054E178)->GZone_GetForce(&f, z, &p->pos);
    fn_80015FD4(&f, &f, *(float*)((char*)c + 0xc));
    MTH_Vec3Add(&p->force, &p->force, &f);
}

// ---- 0x8019CF2C: RotateAxis(MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_Vector3*, unsigned short)
// Builds three axes (a, b, c) from the mode: identity, the particle matrix rows, the universe matrix rows, or the
// cross products of the axis d with the particle matrix.
void PAR_subsystem::RotateAxis(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c, MTH_tt_Vector3* d,
                               unsigned short mode) {
    switch (mode) {
    case 0:
        fn_80017540(a, 1.0f, 0.0f, 0.0f);
        fn_80017540(b, 0.0f, 1.0f, 0.0f);
        fn_80017540(c, 0.0f, 0.0f, 1.0f);
        break;
    case 1: {
        MTH_tt_Matrix44* m = &pt_GetParticleMatrix()->m;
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
        if (MTH_b_Vec3NullEpsilon(a, 1e-4f)) {
            fn_80017540(a, 1.0f, 0.0f, 0.0f);
            fn_80017540(b, 0.0f, 1.0f, 0.0f);
            fn_80017540(c, 0.0f, 0.0f, 1.0f);
        } else {
            MTH_tt_Matrix44* m = &pt_GetParticleMatrix()->m;
            fn_80033584(a, a);
            MTH_Vec3CrossProduct(b, a, (MTH_tt_Vector3*)((char*)m + 0x20));
            MTH_Vec3CrossProduct(c, a, b);
        }
        break;
    }
    default:
        fn_80017540(a, 1.0f, 0.0f, 0.0f);
        fn_80017540(b, 0.0f, 1.0f, 0.0f);
        fn_80017540(c, 0.0f, 0.0f, 1.0f);
        break;
    }
}

// ---- 0x8019D130: pt_GetParticleMatrix()
MTH_tt_TrMatrix* PAR_subsystem::pt_GetParticleMatrix() {
    if (*(unsigned long*)((char*)this + 0x1b8) & 0x200) {
        return (MTH_tt_TrMatrix*)((char*)this + 0x124);
    }
    return (MTH_tt_TrMatrix*)((char*)this + 0x94);
}

// The particle matrix is a MTH_tt_TrMatrix; RotateAddAxis() uses its inverse (+0x40).
inline MTH_tt_Matrix44* PAR_InvParticleMatrix(PAR_subsystem* s) { return &s->pt_GetParticleMatrix()->inv; }

// ---- 0x8019D150: RotateAddAxis(MTH_tt_Vector3*, unsigned short, MTH_tt_Vector3*)
void PAR_subsystem::RotateAddAxis(MTH_tt_Vector3* axis, unsigned short mode, MTH_tt_Vector3* v) {
    switch (mode) {
    case 1: {
        MTH_Matrix44Vec3Transform(v, PAR_InvParticleMatrix(this), v);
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
        MTH_tt_Matrix44* m = &pt_GetParticleMatrix()->m;
        fn_80033584(&a, &a);
        MTH_tt_Vector3 r14, r8;
        MTH_Vec3CrossProduct(&r14, &a, (MTH_tt_Vector3*)((char*)m + 0x20));
        MTH_Vec3CrossProduct(&r8, &a, &r14);
        MTH_tt_Matrix44 rm;
        rm.m[0][0] = a.x;  rm.m[0][1] = a.y;  rm.m[0][2] = a.z;
        rm.m[1][0] = r14.x; rm.m[1][1] = r14.y; rm.m[1][2] = r14.z;
        rm.m[2][0] = r8.x; rm.m[2][1] = r8.y; rm.m[2][2] = r8.z;
        rm.m[0][3] = lbl_8054F060;
        rm.m[1][3] = lbl_8054F078;
        rm.m[2][3] = lbl_8054F060;
        rm.m[3][0] = lbl_8054F060; rm.m[3][1] = lbl_8054F060; rm.m[3][2] = lbl_8054F060; rm.m[3][3] = lbl_8054F078;
        MTH_Matrix44Vec3Transform(v, &rm, v);
        break;
    }
    default:
        break;
    }
}

#define VCOPY1(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _t; asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0 } }
#define PS_OWNERC(s) (*(char**)((char*)(s) + 0x1bc))
#define PS_PHCNT(s) (*(char**)((char*)(s) + 0x250))

// ---- 0x8019D2C0: Update()
// Walks the live particle list (head at +0x1E2, records of 0x154 bytes at +0x1E4), applies death, timing, motion,
// the speed/position/angle updates, the blend, constraints and trail, and moves each particle to the next index.
// pa/pv/pp are named pointers to the three scratch vectors, declared before result/p/ph and assigned at their first
// use: that gives the hoisted stack addresses the highest callee-saved registers like the target (plain &vacc does not).
unsigned long PAR_subsystem::Update() {
    if (PS_CFG(this) == 0 || (*(unsigned long*)((char*)this + 0x1b8) & 0x2) == 0 || lbl_8054F060 == lbl_8054DBB8) {
        return 0;
    }
    MTH_tt_Vector3 dir;
    PAR_subsystem_UpdateParams pr;
    MTH_tt_Vector3 vacc, vvel, vpos;
    MTH_tt_Vector3 *pa, *pv, *pp;
    unsigned long result = 0;
    fn_80010CE0(&dir, OBJ_WorldPos(*(char**)(PS_OWNERC(this) + 0x18)), (MTH_tt_Vector3*)(PS_OWNERC(this) + 0x5c));
    for (unsigned long i = 0; i < (unsigned long)PS_CFG(this)->count248; i++) {
        *(unsigned short*)(PS_PHCNT(this) + i * 8 + 2) = 0;
    }
    if (*(long*)((char*)this + 0x1dc) == 0) {
        *(unsigned long*)((char*)this + 0x1d8) = 0;
        *(unsigned short*)((char*)this + 0x1e0) = 0xffff;
        *(unsigned short*)((char*)this + 0x1e2) = 0xffff;
    }
    unsigned short idx = *(unsigned short*)((char*)this + 0x1e2);
    while (idx != 0xffff) {
        K3D_tt_Particule* p = &PS_PARTS(this)[idx];
        char* ph = PS_CFG(this)->table24c + p->u00 * 0xe4;
        pr.p = p;
        pr.em = ph;
        if (p->f78 < lbl_8054DBB8) {
            result |= UpdateDeath(pr);
            if (p->u00 == 0xffff) {
                idx = p->u06;
                continue;
            }
            ph = PS_CFG(this)->table24c + p->u00 * 0xe4;
            pr.em = ph;
        }
        p->f78 = p->f78 - lbl_8054DBB8;
        p->f80 = p->f80 + lbl_8054DBB8;
        p->t84 = p->t84 + lbl_8054DBB8;
        float prod = p->f80 * p->f7c;
        float ratio = (*(float*)(ph + 0x8) != lbl_8054F060) ? p->f80 / *(float*)(ph + 0x8) : lbl_8054F060;
        pr.t = (*(unsigned short*)(ph + 0x2) & 0x40) ? ratio : prod;
        pr.dir = &dir;
        if (PS_CFG(this)->flags240 & 0x20) {
            UpdateTimeTransfert(pr);
        }
        if (PS_CFG(this)->mode50 == 0xe) {
            UpdateMotion(pr);
        } else {
            if (!MTH_b_Vec3Null(&p->acc)) {
                pa = &vacc;
                VCOPY1(pa, &p->acc);
                UpdateSpeedUp(pr, *pa);
                MTH_Vec3Add(&p->vel, &p->vel, pa);
            }
            if (!MTH_b_Vec3Null(&p->vel)) {
                pv = &vvel;
                VCOPY1(pv, &p->vel);
                UpdateSpeed(pr, *pv);
                MTH_Vec3Add(&p->pos, &p->pos, pv);
            }
        }
        pp = &vpos;
        VCOPY1(pp, &p->pos);
        if ((PS_CFG(this)->flags240 & 0x1000) || *(void**)(ph + 0xac) != 0 || *(void**)(ph + 0xb0) != 0 ||
            *(void**)(ph + 0xb4) != 0) {
            UpdatePosition(pr);
        }
        if (p->rot.x != lbl_8054F060 || p->rot.y != lbl_8054F060 || p->rot.z != lbl_8054F060) {
            UpdateAngle(pr);
        }
        InterpolePBlend(p, (PAR_tt_Phase*)ph);
        if (PS_CFG(this)->flags240 & 0xFF000000) {
            Constraints(&vpos, p);
            if (lbl_8054F080 == p->f78) {
                result |= KillParticule(p);
                idx = p->u06;
                continue;
            }
        }
        if (*(void**)((char*)p + 0x12c) != 0) {
            *(float*)((char*)p + 0x134) = *(float*)((char*)p + 0x134) + lbl_8054DBB8;
            UpdateTrail(pr);
        }
        ((unsigned short*)(PS_PHCNT(this) + p->u00 * 8))[1]++;
        idx = p->u06;
    }
    return result;
}

// ---- 0x8019D6C4: fn_8019D6C4 (R4 name PAR_subsystem::UpdateFast), a lighter Update() that kills expired particles
// directly and uses the first phase record for every particle. nOne/zero (declared nOne first, assigned at their
// first use in the loop) fix the registers of the two hoisted constants: nOne gets f31, zero f30 like the target.
extern "C" unsigned long fn_8019D6C4(PAR_subsystem* self) {
    if (PS_CFG(self) == 0 || (*(unsigned long*)((char*)self + 0x1b8) & 0x2) == 0 || lbl_8054F060 == lbl_8054DBB8) {
        return 0;
    }
    MTH_tt_Vector3 dir;
    PAR_subsystem_UpdateParams pr;
    MTH_tt_Vector3 t14, t8;
    unsigned long result = 0;
    float nOne, zero;
    fn_80010CE0(&dir, OBJ_WorldPos(PS_OWNER(self)->obj), (MTH_tt_Vector3*)((char*)PS_OWNER(self) + 0x5c));
    if (*(long*)((char*)self + 0x1dc) == 0) {
        *(unsigned long*)((char*)self + 0x1d8) = 0;
        *(unsigned short*)((char*)self + 0x1e0) = 0xffff;
        *(unsigned short*)((char*)self + 0x1e2) = 0xffff;
    }
    unsigned short idx = *(unsigned short*)((char*)self + 0x1e2);
    while (idx != 0xffff) {
        K3D_tt_Particule* p = &PS_PARTS(self)[idx];
        char* ph = PS_CFG(self)->table24c;
        pr.p = p;
        pr.em = ph;
        if (p->f78 < lbl_8054DBB8) {
            result |= self->KillParticule(p);
            idx = p->u06;
            continue;
        }
        p->f78 = p->f78 - lbl_8054DBB8;
        p->f80 = p->f80 + lbl_8054DBB8;
        p->t84 = p->t84 + lbl_8054DBB8;
        pr.dir = &dir;
        fn_80015FD4(&t14, &p->acc, lbl_8054DBB8);
        MTH_Vec3Add(&p->vel, &p->vel, &t14);
        fn_80015FD4(&t8, &p->vel, lbl_8054DBB8 * PS_OWNER(self)->scale);
        MTH_Vec3Add(&p->pos, &p->pos, &t8);
        if (PS_CFG(self)->flags240 & 0x1000) {
            MTH_Vec3AddScaleEqual(&p->pos, pr.dir, PS_CFG(self)->f270);
        }
        zero = lbl_8054F060;
        if (p->rot.x != zero || p->rot.y != zero || p->rot.z != zero) {
            p->ang.x = p->rot.x * lbl_8054DBB8 + p->ang.x;
            p->ang.y = p->rot.y * lbl_8054DBB8 + p->ang.y;
            p->ang.z = p->rot.z * lbl_8054DBB8 + p->ang.z;
        }
        self->InterpolePBlendFast(p, (PAR_tt_Phase*)ph);
        if (PS_CFG(self)->flags240 & 0xFF000000) {
            self->Constraints(&p->pos, p);
            nOne = lbl_8054F080;
            if (nOne == p->f78) {
                result |= self->KillParticule(p);
                idx = p->u06;
                continue;
            }
        }
        if (*(void**)((char*)p + 0x12c) != 0) {
            *(float*)((char*)p + 0x134) = *(float*)((char*)p + 0x134) + lbl_8054DBB8;
            self->UpdateTrail(pr);
        }
        idx = p->u06;
    }
    return result;
}

// ---- 0x8019D984: UpdateDeath(PAR_subsystem_UpdateParams&)
long PAR_subsystem::UpdateDeath(PAR_subsystem_UpdateParams& pr) {
    K3D_tt_Particule* p = pr.p;
    char* em = pr.em;
    long ret = 0;
    if (p->u00 != (unsigned long)(PS_CFG(this)->count248 - 1)) {
        fn_8019A04C(this, p, em + 0xe4);
        memcpy(&p->ca8, &p->cc8, 0x20);
        memcpy(&p->c88, &p->cc8, 0x20);
        SetPBlend((K3D_tt_ParBlend*)&p->cc8, (PAR_tt_Phase*)(em + 0x1c8),
                  (K3D_tt_ParBlend*)&p->c88, p->u02);
        p->u00++;
    } else {
        if (PS_CFG(this)->flags240 & 0x20) {
            for (long i = 0; i < 4; i++) {
                if (PS_CFG(this)->type70[i] != 0 && PS_CHILD(this, i) != 0 &&
                    (unsigned long)PS_CFG(this)->type70[i] == 9) {
                    PS_CHILD(this, i)->AddTransfert(p, 0);
                }
            }
        }
        ret = KillParticule(p);
    }
    return ret;
}

// ---- 0x8019DA98: UpdateTimeTransfert(PAR_subsystem_UpdateParams&)
void PAR_subsystem::UpdateTimeTransfert(PAR_subsystem_UpdateParams& pr) {
    char* em = pr.em;
    for (long i = 0; i < 4; i++) {
        if (PS_CFG(this)->type70[i] != 0 && PS_CHILD(this, i) != 0 && (unsigned long)PS_CFG(this)->type70[i] == 0xb) {
            float k = lbl_8054F078;
            MTH_tt_Curve* curve = *(MTH_tt_Curve**)(em + 0xd4 + 4 * i);
            if (curve != 0) {
                k = MTH_f32_CurveInterpolate(curve, pr.t);
                if (k > 0.0f && k < 1.0f) {
                    k = (f32_RandInter(0.0f, 1.0f) < k) ? lbl_8054F078 : lbl_8054F060;
                }
            }
            if (k > 0.0f) {
                PS_CHILD(this, i)->AddTransfert(pr.p, 0);
            }
        }
    }
}

// ---- 0x8019DBC0: UpdateMotion(PAR_subsystem_UpdateParams&)
void PAR_subsystem::UpdateMotion(PAR_subsystem_UpdateParams& pr) {
    MTH_tt_Vector3 v, t;
    MTH_tt_Vector3* pv;
    K3D_tt_Particule* p = pr.p;
    fn_80015FD4(&t, &p->acc, lbl_8054DBB8);
    MTH_Vec3Add(&p->vel, &p->vel, &t);
    pv = &v;
    VCOPY1(pv, &p->vel);
    MTH_Vec3Add(pv, pv, &p->force);
    fn_80033584(&p->dir, pv);
    fn_8001594C(&p->force);
    fn_80015FD4(pv, pv, lbl_8054DBB8 * *(float*)((char*)(*(char**)((char*)this + 0x1bc)) + 0x54));
    PAR_cfg_* cfg = PS_CFG(this);
    float rnd = f32_RandInter(cfg->f234 - cfg->f238, cfg->f234 + cfg->f238);
    p->vel.z = p->vel.z - lbl_8054DBB8 * rnd;
    MTH_Vec3Add(&p->pos, &p->pos, pv);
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
                fn_8003B650(o, o, ang, &a20);
            }
            if (*(void**)(em + 0x9c) != 0) {
                float ang = lbl_8054F350 * MTH_f32_CurveInterpolate(*(MTH_tt_Curve**)(em + 0x9c), t) / lbl_8054F230;
                fn_8003B650(o, o, ang, &a14);
            }
            if (*(void**)(em + 0xa0) != 0) {
                float ang = lbl_8054F350 * MTH_f32_CurveInterpolate(*(MTH_tt_Curve**)(em + 0xa0), t) / lbl_8054F230;
                fn_8003B650(o, o, ang, &a8);
            }
            fn_80033584(o, o);
            fn_80015FD4(o, o, mag);
        }
    }
    fn_80015FD4(o, o, lbl_8054DBB8);
}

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
                fn_8003B650(o, o, ang, &a20);
            }
            if (*(void**)(em + 0x8c) != 0) {
                float ang = lbl_8054F350 * MTH_f32_CurveInterpolate(*(MTH_tt_Curve**)(em + 0x8c), t) / lbl_8054F230;
                fn_8003B650(o, o, ang, &a14);
            }
            if (*(void**)(em + 0x90) != 0) {
                float ang = lbl_8054F350 * MTH_f32_CurveInterpolate(*(MTH_tt_Curve**)(em + 0x90), t) / lbl_8054F230;
                fn_8003B650(o, o, ang, &a8);
            }
            fn_80033584(o, o);
            fn_80015FD4(o, o, mag);
        }
    }
    fn_80033584(&p->dir, o);
    fn_8001594C(&p->force);
    fn_80015FD4(o, o, lbl_8054DBB8 * *(float*)((char*)(*(char**)((char*)this + 0x1bc)) + 0x54));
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
