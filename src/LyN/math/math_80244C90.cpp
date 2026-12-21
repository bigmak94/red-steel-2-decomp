// K3D vegetation (K3D_veg / K3D_VegUnit) SPG vertex generation, render and creation, engine functions
// 0x80244C90-0x80247C4C (packet D0294, part of a larger TU).
#include "LyN/lyn.h"

void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void DCFlushRangeNoSync(void* p, unsigned long n);
extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_8022A8A8(void* p);
extern "C" void* __construct_new_array(void* p, void* ctor, void* dtor, unsigned long size, unsigned long n);
extern "C" void __destroy_new_array3(void* p, void* dtor, void* dealloc, unsigned long flags);
extern "C" void __dt__16K3D_vg_generatorFv(void* self, long flag);
extern "C" void* __ct__11K3D_VegUnitFv(void* self);
extern "C" void SetDefaultParameters__11K3D_VegUnitFv(void* self);
extern "C" void fn_8024A918(void* generator);
extern "C" void* fn_80275D18(void* p, long a, long b, long c);
extern "C" void* __dt__11K3D_VegUnitFv(void* self, short flag);
extern "C" void __dla__15MEM_Allocator_SFPv(void* p);
extern char lbl_804A807C[0x480];
extern char* lbl_8054E178;
extern char __vt__7K3D_veg[0x70];
extern "C" void* __dt__18K3D_VisualInstanceFv(void* self, long flag);
extern "C" void* __dt__10K3D_visualFv(void* self, long flag);

// SPG vertex stream (lbl_804C1650): base pointer, element count (vertices are 12 bytes).
struct SPGStream_ { char* base; unsigned long count; unsigned long u8; unsigned long idxOff; unsigned long u10; char pad[0xC]; };
extern SPGStream_ lbl_804C1650;

// Lock/range record used by the SPG vertex buffer code (fields at the offsets the asm uses).
struct SPGRange_ {
    char p0[0x14];
    unsigned long u14;
    unsigned long u18;
    unsigned long u1C;
    unsigned long u20;
    unsigned long u24;
    unsigned long u28;
    unsigned long u2C;
    unsigned long u30;
};

struct K3D_VertexBuffer { char pad[0x1C]; unsigned long u1C; unsigned long u20; };
class K3D_VertexBufferManager_Base {
public:
    unsigned long m0;
    // Returns whether the buffer's frame/LOD stamp matches the manager's current stamp.
    bool bAreFrameAndLODValid(K3D_VertexBuffer* vb, unsigned long frame);
};

class K3D_VegUnit;
class K3D_VertexFormat;
class K3D_VertexFormatManager {
public:
    void SetVertexFormat(K3D_VertexFormat** slot, unsigned long kind);
    void ReleaseVertexFormat(K3D_VertexFormat* fmt);
};

class K3D_VisualInstance { public: void SetOneRLI(long i); };
class BV_BoundingVolume { public: void Release(); };
class K3D_GraphicInstance { public: void SetBV(BV_BoundingVolume* bv); };
struct MTH_tt_TrMatrix { char pad[0x90]; };       // 0x40 matrix at +0x40, translation at +0x80
struct K3D_tt_GZone { char pad[0x64]; };          // gravity/wind zone record (0x64 bytes)

// One vegetation point (0x1C bytes): position, packed normal, 8-bit bend and size factors.
struct K3D_VertexGizmo {
    MTH_tt_Vector3 pos;      // +0x00
    unsigned long normal;    // +0x0C packed normal (MTH_Vec3UncompressNormal)
    char p10[2];
    unsigned char bend;      // +0x12 (0 = rigid; 128 = neutral)
    unsigned char size;      // +0x13 size factor, /255
    char p14[8];
};

class K3D {
public:
    void VGFlagsOr(unsigned long f);
    unsigned long GZone_GetForMatrixTransform(K3D_tt_GZone* zones, unsigned long a, unsigned long b, unsigned long c,
                                              MTH_tt_TrMatrix* m, MTH_tt_Vector3* v1, MTH_tt_Vector3* v2, unsigned long flag);
    void GZone_GetForce(MTH_tt_Vector3* out, K3D_tt_GZone* z, MTH_tt_Vector3* pos);
};

// One vegetation unit (0x144 bytes). +0x24 is the K3D_vg_generator, +0x40 a copy of the owner's TrMatrix.
class K3D_VegUnit {
public:
    void* u0;                // +0x00 K3D_VertexBuffer (SPG stream)
    void* u4;                // +0x04 (virtual object, released with flag 1 through slot 0x08)
    char p8[0x10];
    void* u18;               // +0x18 (virtual object, slots 0x2C / 0x24)
    void* u1C;               // +0x1C (virtual object, released with flag 1 through slot 0x08)
    void* u20;               // +0x20 (virtual object, slot 0x24)
    char p24[0x14];          // +0x24 K3D_vg_generator
    unsigned long u38;       // +0x38 (generator: per-point colors present)
    char p3C[0x4];
    char mtx[0x90];          // +0x40 MTH_tt_TrMatrix copy
    K3D_VertexGizmo* gizmos; // +0xD0
    unsigned long nGizmos;   // +0xD4
    char pD8[0x4];
    long rli;                // +0xDC
    unsigned long flags;     // +0xE0
    float fE4, fE8, fEC, fF0, fF4, fF8;
    unsigned long colorFC;   // +0xFC default instance color
    float f100, f104, f108, f10C, f110, f114, f118, f11C, f120, f124, f128, f12C,
          f130, f134, f138, f13C;
    unsigned long u140;      // +0x140
    void vClearPoints();
    long bSetNumPoints(unsigned long n);
    void SPGUpdate(class K3D_veg* veg, unsigned long flag);
    void ReleaseContent(K3D_VisualInstance* vi);
};

class K3D_veg {
public:
    char p0[0x14];
    BV_BoundingVolume* bv;   // +0x14
    char p18[0x8];
    K3D_VegUnit* units;      // +0x20: array of K3D_VegUnit, stride 0x144
    unsigned long count;     // +0x24
    unsigned long u28;       // +0x28 vertex format
    char vi[0x14];           // +0x2C K3D_VisualInstance
    unsigned long flags40;   // +0x40 (visual instance +0x14 render flags)
    char p44[0x10];
    MTH_tt_TrMatrix mtx;     // +0x54 (rotation at +0x94)
    void* selfE4;            // +0xE4 (points back at the veg)
    char pE8[0x4];
    void* ecEC;              // +0xEC
    char pF0[0xA];
    unsigned char bFA;       // +0xFA
    char pFB[0x141];
    void* o23C;              // +0x23C root object
    void* u240;              // +0x240
    long l244;               // +0x244 (-1: none)
    float time;              // +0x248
    float f24C, f250, f254, f258, f25C, f260, f264, f268, f26C, f270, f274, f278, f27C, f280, f284;
    char p288[0x4];          // +0x288
    unsigned long mask28C;   // +0x28C: unit flag mask tested against unit+0xE0
    unsigned long zoneA;     // +0x290 (-1: no zones)
    unsigned long zoneB;     // +0x294
    unsigned long zoneC;     // +0x298
    char p29C[0xC];
    MTH_tt_Vector3 v2A8;     // +0x2A8
    MTH_tt_Vector3 v2B4;     // +0x2B4
    unsigned long u2C0;
    unsigned long u2C4;
    unsigned long u2C8;
    unsigned long u2CC;
    void SPGRender(K3D_VegUnit* unit);
    static void VGCallbackGEO(K3D_VegUnit* unit, void* user);
    static void VGCallbackSPG(K3D_VegUnit* unit, void* user);
    void CreateUnits(unsigned long n);
    void Destroy();
    unsigned long UpdateVertexFormat();
    void OnChangeRootVisual();
    void UpdateVeg(unsigned long flag);
};

// Vegetation wind/time update: wind = amplitude * sin(time * frequency) on x and y, scaled per axis by the
// wind direction clamped to [-1, 1]; then every unit whose flags match mask28C rebuilds its SPG stream.
extern "C" float fn_8018D758(float phase);
extern float lbl_8054DBB8;
// clamp to [-1, 1] with fsel (the target has no branches here)
#define UV_CLAMP1(x) ((float)__fsel(1.0f - (x), (float)__fsel((x) - (-1.0f), (x), -1.0), 1.0))
// NONMATCHING: 99.5% logic verified; two float registers swapped
void K3D_veg::UpdateVeg(unsigned long flag)
{
    if (flag != 0) {
        float z, y;
        time = time + lbl_8054DBB8;
        f24C = f270 * fn_8018D758(time * f26C);
        y = f270 * fn_8018D758(time * f26C);
        z = 0.0f;
        f24C = f24C * UV_CLAMP1(f258);
        f250 = y * UV_CLAMP1(f25C);
        f254 = z * UV_CLAMP1(f260);
    }
    for (unsigned long i = 0; i < count; i++) {
        K3D_VegUnit* u = (K3D_VegUnit*)((char*)units + i * 0x144);
        if ((*(unsigned long*)((char*)u + 0xE0) & mask28C) != 0) {
            u->SPGUpdate(this, flag);
        }
    }
}

// NONMATCHING: 95.7% argument register moves and pointer scheduling differ
void SPGUpdateVertexSprite(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c)
{
    MTH_tt_Vector3 tmp;
    MTH_tt_Vector3* p = (MTH_tt_Vector3*)(lbl_804C1650.base + lbl_804C1650.count * 12);
    fn_80010CE0(&tmp, a, b);
    fn_80010CE0(p, &tmp, c);
    MTH_tt_Vector3* q = p + 1;
    MTH_Vec3Add(q, &tmp, c);
    MTH_tt_Vector3* r = q + 1;
    MTH_Vec3Add(&tmp, a, b);
    MTH_Vec3Add(r, &tmp, c);
    MTH_tt_Vector3* s = r + 1;
    fn_80010CE0(s, &tmp, c);
    lbl_804C1650.count += 4;
}

// Constants of the inlined OptCosSin_0_2pi (paired-single sin/cos on [0, 2*pi)).
static const float sCS_Lim[2] = {3.1415927f, 1.5707964f};       // pi, pi/2
static const float sCS_Hi[2] = {0.00761f, 0.03705f};              // x^4 terms (sin, cos)
static const float sCS_Lo[2] = {0.16605f, 0.4967f};               // x^2 terms (sin, cos), subtracted
static const float sCS_One = 1.0f;
static const float sCS_MOne = -1.0f;
static const float sCS_Pi = 3.1415927f;
static const float sCS_HalfPi = 1.5707964f;
static const float sCS_3HalfPi[2] = {4.712389f, 0.0f};
static const float sCS_SgnQ2[2] = {1.0f, -1.0f};
static const float sCS_SgnQ4[2] = {-1.0f, 1.0f};

// Vector copy (x/y pair + z) through an allocated register (MTH_M_VecCopy names f0, which reserves it).
#define VEG_M_VecCopy2(d, s) { register float* _d = (float*)(d); register const float* _s = (const float*)(s); register float _u, _t; asm { psq_l _t, 0(_s), 0, 0 ; psq_l _u, 8(_s), 1, 0 ; psq_st _t, 0(_d), 0, 0 ; psq_st _u, 8(_d), 1, 0 } }
#define VEG_M_VecCopy(d, s) { register const float* _s = (const float*)(s); register float* _d = (float*)(d); register float _t; asm { psq_l _t, 0(_s), 0, 0 ; psq_st _t, 0(_d), 0, 0 ; psq_l _t, 8(_s), 1, 0 ; psq_st _t, 8(_d), 1, 0 } }
extern MTH_tt_Vector3 lbl_80424200;                                   // (0, 0, 1)
extern "C" float fn_80016250(float x);                                // fabsf
extern "C" float fn_800ECD38(float x, float period);                  // wrap x into [0, period)
extern "C" float fn_8018D758(float x);                                // sin
extern "C" float fn_8001B77C(const MTH_tt_Vector3* v);                // |v|^2
extern "C" float fn_80032FAC(float x);                                // sqrt
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);   // out = in * s
extern "C" void fn_8003B650(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float angle, const MTH_tt_Vector3* axis);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3NormalizeEqual(MTH_tt_Vector3* v);
void MTH_Vec3AddScale(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float s);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern char* lbl_8054E178;

// Builds the local frame of one vegetation point: d = horizontal axis (perpendicular to the normal a), e = the
// normal bent by the wind (global wind, gravity zones, per-point sine sway), f = a rotated like e, b = d twisted by
// the unit's random twist angle, c = b x e. Returns the twist angle.
// The bend rotation (around d, by the unit's second random angle) is Rodrigues' formula with the inlined
// paired-single OptCosSin_0_2pi (sin/cos polynomial on [0, 2pi)); a native port can use sinf/cosf.
// NONMATCHING: 98.5% logic verified block by block. bendAng is a float (float compare with 0); the asm works on a
// double copy (co). The 1.0 of the inlined OptCosSin is loaded into a fixed f31 here; the target keeps the scale
// parameter in f31 too (ours gets f27). Every allocated form (a separate `one`, or scale reused as `one`) colours
// twist/bendAng first and loses the 6-FPR frame (94.4-95.7%).
float SPG_ComputePointVectors(K3D_veg* veg, K3D_VegUnit* unit, K3D_VertexGizmo* gz, MTH_tt_Vector3& a,
                              MTH_tt_Vector3& b, MTH_tt_Vector3& c, MTH_tt_Vector3& d, MTH_tt_Vector3& e,
                              MTH_tt_Vector3& f, float scale, unsigned long nzones, K3D_tt_GZone* zones)
{
    MTH_tt_Vector3 force;
    MTH_tt_Vector3 tmp;
    MTH_tt_Vector3 cr;
    float wind;
    float twist;
    float bendAng;

    if (1.0f - fn_80016250(a.y) < 0.0001f) {
        MTH_Vec3CrossProduct(&d, &a, &lbl_80424200);
    } else {
        register MTH_tt_Vector3* pd = &d;
        register float dx, dy;
        dy = a.x * a.x - a.z * a.z;
        dx = -a.x * a.y;
        pd->z = a.y * a.z;
        asm {
            ps_merge00 dx, dx, dy
            psq_st dx, 0(pd), 0, 0
        }
    }
    MTH_Vec3NormalizeEqual(&d);

    twist = 0.0f;
    bendAng = twist;
    if (gz->bend != 0) {
        if (unit->flags & 1) {
            twist = fn_800ECD38(scale * unit->f104, 6.2831855f);
        }
        if (unit->flags & 2) {
            bendAng = fn_800ECD38(scale * unit->f108, 6.2831855f);
        }
    }

    wind = 0.0f;
    if (veg->zoneA != (unsigned long)-1) {
        for (unsigned long i = 0; i < nzones; i++) {
            ((K3D*)lbl_8054E178)->GZone_GetForce(&force, &zones[i], &gz->pos);
            force.x *= 0.1f * scale + 1.0f;
            wind += force.x;
        }
    }
    float amp = veg->f264;
    float sway = veg->f268;
    wind += veg->f24C;
    if (fn_80016250(amp) > 0.001f && fn_80016250(sway) > 0.001f) {
        wind += sway * fn_8018D758(fn_800ECD38(amp * (veg->time + (float)gz->bend), 6.2831855f));
    }

    VEG_M_VecCopy(&e, &a);
    e.x += wind;
    MTH_Vec3NormalizeEqual(&e);

    if (bendAng) {
        register double co = bendAng;
        register double k, sc, c2, y;
        asm {
            la r3, sCS_Lim
            ps_merge00 co, co, co
            psq_l k, 0(r3), 0, 0
            la r3, sCS_Hi
            la r4, sCS_Lo
            psq_l sc, 0(r3), 0, 0
            ps_cmpu0 cr0, co, k
            psq_l c2, 0(r4), 0, 0
            lfs f31, sCS_One
            bgt gt_pi
            ps_cmpu1 cr1, co, k
            bgt cr1, gt_halfpi
            ps_mul k, co, co
            ps_msub sc, sc, k, c2
            ps_madd k, sc, k, f31
            ps_mul sc, k, co
            ps_merge01 sc, sc, k
            b done
        gt_halfpi:
            lfs k, sCS_HalfPi
            la r7, sCS_SgnQ2
            ps_sub y, co, k
            ps_sub y, k, y
            ps_mul k, y, y
            ps_msub sc, sc, k, c2
            psq_l c2, 0(r7), 0, 0
            ps_madd k, sc, k, f31
            ps_mul sc, k, y
            ps_merge01 sc, sc, k
            ps_mul sc, sc, c2
            b done
        gt_pi:
            lfs k, sCS_3HalfPi
            ps_cmpu0 cr0, co, k
            bgt gt_3halfpi
            lfs k, sCS_Pi
            ps_sub y, co, k
            ps_mul k, y, y
            ps_msub sc, sc, k, c2
            lfs c2, sCS_MOne
            ps_madd k, sc, k, f31
            ps_mul sc, k, y
            ps_merge01 sc, sc, k
            ps_mul sc, sc, c2
            b done
        gt_3halfpi:
            ps_sub y, co, k
            lfs k, sCS_HalfPi
            la r7, sCS_SgnQ4
            ps_sub y, k, y
            ps_mul k, y, y
            ps_msub sc, sc, k, c2
            psq_l c2, 0(r7), 0, 0
            ps_madd k, sc, k, f31
            ps_mul sc, k, y
            ps_merge01 sc, sc, k
            ps_mul sc, sc, c2
        done:
            ps_merge10 co, sc, sc
        }
        // sc = sin, bendAng = cos: rotate e and a around d (Rodrigues).
        float len = fn_8001B77C(&d);
        fn_80015FD4(&tmp, &e, co);
        float dot = MTH_f32_Vec3DotProduct(&d, &e) / len;
        MTH_Vec3AddScale(&tmp, &tmp, &d, (1.0f - (float)co) * dot);
        MTH_Vec3CrossProduct(&cr, &e, &d);
        MTH_Vec3AddScale(&e, &tmp, &cr, (float)sc * fn_80032FAC(len));
        fn_80015FD4(&tmp, &a, co);
        dot = MTH_f32_Vec3DotProduct(&d, &a) / len;
        MTH_Vec3AddScale(&tmp, &tmp, &d, (1.0f - (float)co) * dot);
        MTH_Vec3CrossProduct(&cr, &a, &d);
        MTH_Vec3AddScale(&f, &tmp, &cr, (float)sc * fn_80032FAC(len));
    } else {
        VEG_M_VecCopy(&f, &a);
    }

    if (twist) {
        fn_8003B650(&b, &d, twist, &e);
    } else {
        VEG_M_VecCopy(&b, &d);
    }
    MTH_Vec3CrossProduct(&c, &b, &e);
    return twist;
}

extern "C" void fn_80245AD0(unsigned long* src, SPGRange_* r, unsigned long* out, long flag);
extern "C" void fn_80245BF4(void* a, SPGRange_* r, long flag);
extern "C" MTH_tt_Matrix44* fn_802A2B1C(void* view);                   // camera matrix of a view
void MTH_Vec3UncompressNormal(MTH_tt_Vector3* v, unsigned long n);
void SPGUpdateVertex(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3Rotate(MTH_tt_Vector3* o, const MTH_tt_Vector3* a, float ang, const MTH_tt_Vector3* axis);
void MTH_Matrix44InvertOrtho(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* m);
void MTH_Matrix33MulTr(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* a, const MTH_tt_Vector3* v, const MTH_tt_Matrix44* b);

// Rebuilds the SPG vertex stream of a unit: for every point, its frame (SPG_ComputePointVectors), then up to
// four quad strips (flag bits 0x40/0x400 blade along b, 0x80/0x4000 blade along c, 0x100 twisted blade, 0x200
// camera-facing sprite). Flag 0x200 uses the camera matrix (fn_802A2B1C of K3D+0x5DC) in the veg's local frame:
// a VR port must feed the eye/head camera here.
// NONMATCHING: 98.9% logic verified block by block; the target keeps nz = 0 in its own `li` (ours shares it with the count = 0 store, 8 bytes
// shorter) and numbers the loop-invariant 1/255 / int->float magic constants and the asm pointer registers differently
void K3D_VegUnit::SPGUpdate(K3D_veg* veg, unsigned long flag)
{
    unsigned long nz;
    MTH_tt_Matrix44 cam;      // 0xF8
    MTH_tt_Matrix44 inv;      // 0xB8
    MTH_tt_Vector3 n;         // 0xA8
    MTH_tt_Vector3 p0;        // 0x9C
    MTH_tt_Vector3 p1;        // 0x90
    MTH_tt_Vector3 t2;        // 0x84
    MTH_tt_Vector3 E;         // 0x78
    MTH_tt_Vector3 C;         // 0x6C
    MTH_tt_Vector3 B;         // 0x60
    MTH_tt_Vector3 D;         // 0x54
    MTH_tt_Vector3 F;         // 0x48
    MTH_tt_Vector3 t0;        // 0x3C
    MTH_tt_Vector3 t1;        // 0x30
    MTH_tt_Vector3 cr;        // 0x24
    MTH_tt_Vector3 dRot;      // 0x18
    K3D_tt_GZone zones[32];   // 0x138

    if (nGizmos == 0 || u140 == 0 ||
        ((K3D_VertexBufferManager_Base*)*(void**)(lbl_8054E178 + 0x8E0))->bAreFrameAndLODValid((K3D_VertexBuffer*)u0, 0) ||
        (flag == 0 && !(flags & 0x200))) {
        return;
    }

    lbl_804C1650.count = 0;
    fn_80245AD0(*(unsigned long**)(lbl_8054E178 + 0x8E0), (SPGRange_*)u0, (unsigned long*)&lbl_804C1650, 1);
    if (veg->zoneA != (unsigned long)-1) {
        nz = ((K3D*)lbl_8054E178)->GZone_GetForMatrixTransform(zones, veg->zoneA, veg->zoneB, veg->zoneC, &veg->mtx,
                                                                &veg->v2A8, &veg->v2B4, 1);
    } else {
        nz = 0;
    }
    if (flags & 0x200) {
        MTH_Matrix44InvertOrtho(&inv, (MTH_tt_Matrix44*)((char*)&veg->mtx + 0x40));
        MTH_tt_Matrix44* m = fn_802A2B1C(lbl_8054E178 + 0x5DC);
        MTH_Matrix33MulTr(&cam, m, (MTH_tt_Vector3*)((char*)m + 0x30), &inv);
    }

    for (unsigned long i = 0; i < nGizmos; i++) {
        float k = 0.003921569f;
        float twist;
        K3D_VertexGizmo* gz = &gizmos[i];
        float size = fE4;
        if (flags & 0x8) size *= (float)gz->size * k;
        float bend = (128.0f - (float)gz->bend) * (2.0f * k);
        if (gz->bend != 0 && (flags & 0x4)) size = bend * f100 + size;
        MTH_Vec3UncompressNormal(&n, gz->normal);
        MTH_Vec3NormalizeEqual(&n);
        twist = SPG_ComputePointVectors(veg, this, gz, n, B, C, D, E, F, bend, nz, zones);

        if (flags & 0x40) {
            MTH_Vec3AddScale(&p0, &gz->pos, &F, size * fEC + fE8);
            float w = size * fEC;
            fn_80015FD4(&t0, &B, size);
            fn_80015FD4(&t1, &E, w);
            MTH_Vec3Add(&p1, &p0, &t1);
            SPGUpdateVertex(&p1, &t0);
            if (flags & 0x400) {
                fn_80015FD4(&t1, &E, size);
                MTH_Vec3AddScale(&p0, &gz->pos, &F, fE8 + f10C + f110 * (size * fEC));
                fn_80015FD4(&t1, &t1, f110);
                fn_80015FD4(&t2, &C, -size * f118);
                MTH_Vec3Add(&p1, &p0, &t1);
                MTH_Vec3Add(&p0, &p1, &t2);
                SPGUpdateVertex(&p0, &t0);
                fn_80010CE0(&p0, &p1, &t2);
                SPGUpdateVertex(&p0, &t0);
            }
        }
        if (flags & 0x80) {
            MTH_Vec3AddScale(&p0, &gz->pos, &F, size * fF0 + fE8);
            fn_80015FD4(&t0, &C, size);
            fn_80015FD4(&t1, &E, size * fF0);
            MTH_Vec3Add(&p1, &p0, &t1);
            SPGUpdateVertex(&p1, &t0);
            if (flags & 0x4000) {
                fn_80015FD4(&t1, &E, size);
                MTH_Vec3AddScale(&p0, &gz->pos, &F, fE8 + f11C + f120 * (size * fF0));
                fn_80015FD4(&t1, &t1, f120);
                fn_80015FD4(&t2, &B, -size * f128);
                MTH_Vec3Add(&p1, &p0, &t1);
                MTH_Vec3Add(&p0, &p1, &t2);
                SPGUpdateVertex(&p0, &t0);
                fn_80010CE0(&p0, &p1, &t2);
                SPGUpdateVertex(&p0, &t0);
            }
        }
        if (flags & 0x100) {
            float h = fE8 + f12C + bend * f134;
            if (twist) {
                fn_8003B650(&dRot, &D, twist, &F);
            } else {
                VEG_M_VecCopy2(&dRot, &D);
            }
            MTH_Vec3AddScale(&p0, &gz->pos, &F, h);
            MTH_Vec3CrossProduct(&cr, &dRot, &F);
            fn_80015FD4(&t0, &cr, size);
            {
                // p0 += dRot * (size * fF4), paired-single
                register float s = size * fF4;
                register float* pp = &p0.x;
                register float* pr = &dRot.x;
                register float a0, a1, z0, z1;
                asm {
                    psq_l a0, 0(pp), 0, 0
                    psq_l a1, 0(pr), 0, 0
                    lfs z0, 8(pp)
                    lfs z1, 8(pr)
                    ps_madds0 a0, a1, s, a0
                    fmadds z0, z1, s, z0
                    psq_st a0, 0(pp), 0, 0
                    stfs z0, 8(pp)
                }
            }
            SPGUpdateVertex(&p0, &t0);
        }
        if (flags & 0x200) {
            MTH_Vec3AddScale(&p0, &gz->pos, &E, fE8 + size + f130 + f13C * bend);
            if (gz->bend != 0 && (flags & 0x8000)) {
                bend = 1.5707964f * bend * f138;
                MTH_Vec3Rotate(&t0, (MTH_tt_Vector3*)&cam.m[0][0], bend, (MTH_tt_Vector3*)&cam.m[2][0]);
                MTH_Vec3Rotate(&t1, (MTH_tt_Vector3*)&cam.m[1][0], bend, (MTH_tt_Vector3*)&cam.m[2][0]);
                fn_80015FD4(&t0, &t0, -size);
                fn_80015FD4(&t1, &t1, -size * fF8);
            } else {
                fn_80015FD4(&t0, (MTH_tt_Vector3*)&cam.m[0][0], -size);
                fn_80015FD4(&t1, (MTH_tt_Vector3*)&cam.m[1][0], -size * fF8);
            }
            SPGUpdateVertexSprite(&p0, &t0, &t1);
        }
    }
    fn_80245BF4(*(void**)(lbl_8054E178 + 0x8E0), (SPGRange_*)u0, 0);
}

bool K3D_VertexBufferManager_Base::bAreFrameAndLODValid(K3D_VertexBuffer* vb, unsigned long frame)
{
    if (vb == 0) return 0;
    unsigned long stamp = vb->u20;
    unsigned long m = this->m0;
    if (stamp != frame) return 0;
    return (vb->u1C & 0x3FFFFFFF) == (m & 0x00FFFFFF);
}

extern "C" void fn_80245AD0(unsigned long* src, SPGRange_* r, unsigned long* out, long flag)
{
    unsigned long zero = 0;
    *out = r->u28;
    r->u2C = zero;
    r->u30 = r->u14;
    if (flag == 0) return;
    unsigned long w = src[0];
    unsigned long old = r->u1C;
    r->u20 = zero;
    r->u1C = (old & 0xC0000000) | (w & 0x00FFFFFF);
}

// Decodes a packed normal (three 8-bit components) into floats in [-1, 1).
void MTH_Vec3UncompressNormal(MTH_tt_Vector3* v, unsigned long n)
{
    v->x = (float)(n & 0xFF) / 128.0f - 1.0f;
    v->y = (float)((n >> 8) & 0xFF) / 128.0f - 1.0f;
    v->z = (float)((n >> 16) & 0xFF) / 128.0f - 1.0f;
}

// NONMATCHING: 93.1% scheduling and register allocation differ
void SPGUpdateVertex(MTH_tt_Vector3* a, MTH_tt_Vector3* b)
{
    MTH_tt_Vector3* p = (MTH_tt_Vector3*)(lbl_804C1650.base + (lbl_804C1650.count + 1) * 12);
    fn_80010CE0(p, a, b);
    MTH_Vec3Add(p + 1, a, b);
    lbl_804C1650.count += 4;
}

extern "C" void fn_80245BF4(void* a, SPGRange_* r, long flag)
{
    if (flag == 0) {
        *(unsigned long*)((char*)a + 0x1C) = 1;
        DCFlushRangeNoSync((void*)(r->u28 + r->u2C), r->u30);
    }
    r->u30 = 0;
}

// Generic engine object seen through its vtable (slot offset = 8 + 4 * index).
class VegVObj_ {
public:
    virtual void v0();
    virtual void v1();
    virtual void* v2(long a);        // +0x10
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();               // +0x20
    virtual void v7();               // +0x24 release
    virtual void v8();
    virtual void v9(void* vi, long z);   // +0x2C
};
// Same slots, called through a volatile object (the vptr is re-read from memory after being stored).
class VegVolObj_ {
public:
    virtual void v0() volatile;
    virtual void v1() volatile;
    virtual void v2() volatile;
    virtual void v3() volatile;
    virtual void v4() volatile;
    virtual void v5() volatile;
    virtual void v6() volatile;
    virtual void v7() volatile;      // +0x24 release
};
// Object released with `delete` (virtual deleting destructor in slot 0x08).
class VegDel_ {
public:
    virtual ~VegDel_();
};

extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void fn_8024A668(K3D_VegUnit* unit, void* a, long b, void (*cb)(K3D_VegUnit*, void*), K3D_veg* ctx);
extern "C" void fn_8028006C(void* a, void* b);

// Per-frame vegetation update (unnamed): wind phase, then one pass over the units.
// NONMATCHING: 95.6% logic verified block by block; GPR numbering differs (target keeps self in r30 and the flag in r31)
extern "C" void fn_80245C48(K3D_veg* self)
{
    long flag = (long)((VegVObj_*)*(void**)((char*)self + 0x23C))->v2(0);
    if (flag != 0) {
        unsigned long sel = 0;
        *(unsigned long*)((char*)self + 0x2C8) = sel;
        *(unsigned long*)((char*)self + 0x2CC) = sel;
        float y, z;
        self->time = self->time + lbl_8054DBB8;
        self->f24C = self->f270 * fn_8018D758(self->time * self->f26C);
        y = self->f270 * fn_8018D758(self->time * self->f26C);
        z = 0.0f;
        self->f24C = self->f24C * UV_CLAMP1(self->f258);
        self->f250 = y * UV_CLAMP1(self->f25C);
        self->f254 = z * UV_CLAMP1(self->f260);
        *(void**)(lbl_8054E178 + 0x430) = (char*)self + 0x2C;
        char* k3d = lbl_8054E178;
        void* g = *(void**)(k3d + 0x430);
        if (g != 0) {
            sel = *(unsigned char*)((char*)g + 0xCC);
        }
        *(unsigned long*)(k3d + 0x428) = sel;
        fn_8028006C(lbl_8054E178, *(void**)((char*)self + 0xEC));
        unsigned long i = 0;
        unsigned long off = 0;
        if (self->count != 0) {
        for (; i < self->count; i++, off += 0x144) {
            K3D_VegUnit* u = (K3D_VegUnit*)((char*)self->units + off);
            u->vClearPoints();
            if ((char*)u + 0x40 != (char*)self + 0x54) {
                memcpy((char*)u + 0x40, (char*)self + 0x54, 0x90);
            }
            unsigned long e0 = u->flags;
            if (e0 & 0x20) {
                if (e0 & 0x200) {
                    *(unsigned long*)((char*)self + 0x2CC) = 1;
                }
                fn_8024A668(u, *(void**)((char*)self + 0x240), flag, K3D_veg::VGCallbackSPG, self);
            } else if (u->u18 != 0) {
                fn_8024A668(u, *(void**)((char*)self + 0x240), flag, K3D_veg::VGCallbackGEO, self);
            } else if (u->u20 != 0) {
                ((VegVObj_*)u->u20)->v7();
                u->u20 = 0;
            }
        }
        }
        *(void**)(lbl_8054E178 + 0x430) = 0;
    }
}

void K3D_veg::VGCallbackSPG(K3D_VegUnit* unit, void* user)
{
    ((K3D_veg*)user)->SPGRender(unit);
    if (*(void**)((char*)unit + 0x18) != 0) {
        VGCallbackGEO(unit, user);
    }
}


// Geometry instancing mesh list (0x44 bytes): +0x24 instance count, +0x28 instances, +0x34 source mesh.
struct K3D_VegInstance_ {
    float r0[4];             // row 0 * size, pos.x
    float r1[4];             // row 1 * size, pos.y
    float r2[4];             // row 2 * size, pos.z
    unsigned long color;     // +0x30
};
class K3D_MeshList {
public:
    enum eInstanceColorUsage { eColor0, eColor1, eColor2 };
    void Init(unsigned long n, eInstanceColorUsage usage, unsigned long a, unsigned long b);
};
extern "C" void* __ct__12K3D_MeshListFv(void* self);
extern "C" unsigned long* fn_802CC540(long);
extern "C" unsigned long fn_8028259C(char* k3d);                  // K3D render flags (+0x414)
extern "C" void fn_802825BC(char* k3d, unsigned long f);          // set K3D render flags (+0x418)
extern "C" void fn_80280074(char* k3d, unsigned long c);          // +0x480
extern "C" void fn_80280030(char* k3d, unsigned long v);
extern "C" void fn_80280048(char* k3d, float f);
extern MTH_tt_Vector3 lbl_804241E8;                               // (1, 0, 0)
extern MTH_tt_Vector3 lbl_804241F4;                               // (0, 1, 0)
void MTH_Matrix44RotateAroundGlobalZAxis(MTH_tt_Matrix44* m, float a);

// Vegetation drawn as geometry instances: render state from the veg's visual instance, then one K3D_MeshList
// instance (3x4 matrix scaled by the point size, plus a color) per point. The point frame is the identity, or
// built from the packed normal (flag 0x10), twisted around Z by the random twist angle (flag 1).
// NONMATCHING: 98.3% logic verified block by block; GPR/FPR numbering differs (1/255 constant vs int->float magic, asm pointer registers)
void K3D_veg::VGCallbackGEO(K3D_VegUnit* unit, void* user)
{
    MTH_tt_Vector3 n;          // 0x08
    MTH_tt_Matrix44 m;         // 0x18

    if (unit->nGizmos == 0) {
        if (unit->u20 != 0) {
            ((VegVObj_*)unit->u20)->v7();
            unit->u20 = 0;
        }
        return;
    }
    fn_8028259C(lbl_8054E178);
    fn_8028259C(lbl_8054E178);
    unsigned long keep = ((K3D_veg*)user)->flags40 & fn_8028259C(lbl_8054E178) & 0x442F5;
    fn_802825BC(lbl_8054E178, keep | ((((K3D_veg*)user)->flags40 | fn_8028259C(lbl_8054E178)) & ~0x442F5));
    fn_80280074(lbl_8054E178, 0xFF00FF00);
    (*(K3D_VisualInstance**)(lbl_8054E178 + 0x430))->SetOneRLI(unit->rli);
    fn_80280030(lbl_8054E178, 0);
    ((K3D*)lbl_8054E178)->VGFlagsOr((unit->flags & 1) ? 2 : 0);
    ((K3D*)lbl_8054E178)->VGFlagsOr((unit->flags & 4) ? 4 : 0);
    ((K3D*)lbl_8054E178)->VGFlagsOr((unit->flags & 8) ? 0x10 : 0);
    ((K3D*)lbl_8054E178)->VGFlagsOr((unit->flags & 0x10) ? 8 : 0);
    ((K3D*)lbl_8054E178)->VGFlagsOr(0x80);
    fn_80280048(lbl_8054E178, unit->f100);

    if (unit->u20 != 0) {
        ((VegVObj_*)unit->u20)->v7();
        unit->u20 = 0;
    }
    unsigned long* tbl = fn_802CC540(0);
    char* heap = lbl_804A807C;
    unsigned long own = (tbl != 0) ? tbl[*(unsigned long*)(heap + 0x388)] : 0;
    void* mem = fn_800400DC(heap, 0x44, *(void**)(heap + own * 0x2C + 0x3C));
    if (mem != 0) mem = __ct__12K3D_MeshListFv(mem);
    unit->u20 = mem;
    ((K3D_MeshList*)mem)->Init(unit->nGizmos,
                               (unit->flags & 0x1000) ? K3D_MeshList::eColor2 : K3D_MeshList::eColor1, 0, 1);

    char* ml = (char*)unit->u20;
    if (ml == 0) return;
    K3D_VegInstance_* inst = *(K3D_VegInstance_**)(ml + 0x28);
    if (inst == 0) return;
    for (unsigned long i = 0; i < unit->nGizmos; i++, inst++) {
        float k = 0.003921569f;
        K3D_VertexGizmo* gz = &unit->gizmos[i];
        float size = unit->fE4;
        if (unit->flags & 0x8) size *= (float)gz->size * k;
        float twist = 0.0f;
        float bend = (128.0f - (float)gz->bend) * (2.0f * k);
        if (gz->bend != 0) {
            if (unit->flags & 0x4) size = bend * unit->f100 + size;
            if (unit->flags & 0x1) twist = fn_800ECD38(bend * unit->f104, 6.2831855f);
        }
        {
            // 3x3 identity in m (paired singles)
            register float* pm = &m.m[0][0];
            register float zo;
            register float z = 0.0f;
            register float o = 1.0f;
            asm {
                psq_st z, 8(pm), 1, 0
                ps_merge00 zo, z, o
                ps_merge00 o, o, z
                psq_st z, 0x18(pm), 1, 0
                psq_st o, 0(pm), 0, 0
                psq_st zo, 0x10(pm), 0, 0
                psq_st z, 0x20(pm), 0, 0
                psq_st o, 0x28(pm), 1, 0
            }
        }
        if (unit->flags & 0x10) {
            MTH_Vec3UncompressNormal(&n, gz->normal);
            MTH_Vec3NormalizeEqual(&n);
            VEG_M_VecCopy2((MTH_tt_Vector3*)m.m[2], &n);
            if (fn_80016250(MTH_f32_Vec3DotProduct(&lbl_804241F4, (MTH_tt_Vector3*)m.m[2])) > 0.9999f) {
                VEG_M_VecCopy2((MTH_tt_Vector3*)m.m[0], &lbl_804241E8);
            } else {
                MTH_Vec3CrossProduct((MTH_tt_Vector3*)m.m[0], &lbl_804241F4, (MTH_tt_Vector3*)m.m[2]);
            }
            MTH_Vec3NormalizeEqual((MTH_tt_Vector3*)m.m[0]);
            MTH_Vec3CrossProduct((MTH_tt_Vector3*)m.m[1], (MTH_tt_Vector3*)m.m[2], (MTH_tt_Vector3*)m.m[0]);
            MTH_Vec3NormalizeEqual((MTH_tt_Vector3*)m.m[1]);
        }
        if (twist) MTH_Matrix44RotateAroundGlobalZAxis(&m, twist);
        inst->r0[0] = m.m[0][0];
        inst->r0[1] = m.m[1][0];
        inst->r0[2] = m.m[2][0];
        inst->r0[3] = gz->pos.x;
        fn_80015FD4((MTH_tt_Vector3*)inst->r0, (MTH_tt_Vector3*)inst->r0, size);
        inst->r1[0] = m.m[0][1];
        inst->r1[1] = m.m[1][1];
        inst->r1[2] = m.m[2][1];
        inst->r1[3] = gz->pos.y;
        fn_80015FD4((MTH_tt_Vector3*)inst->r1, (MTH_tt_Vector3*)inst->r1, size);
        inst->r2[0] = m.m[0][2];
        inst->r2[1] = m.m[1][2];
        inst->r2[2] = m.m[2][2];
        inst->r2[3] = gz->pos.z;
        fn_80015FD4((MTH_tt_Vector3*)inst->r2, (MTH_tt_Vector3*)inst->r2, size);
        inst->color = unit->u38 ? *(unsigned long*)((char*)gz + 0x14) : unit->colorFC;
    }
    ml = (char*)unit->u20;
    *(long*)(ml + 0x24) = inst - *(K3D_VegInstance_**)(ml + 0x28);
    void* src = ((VegVObj_*)unit->u18)->v2(-1);
    VegVObj_* ml2 = (VegVObj_*)unit->u20;
    *(void**)((char*)ml2 + 0x34) = src;
    ml2->v6();
}

// NONMATCHING: 99.7% register allocation of the pointer chain differs
// Adds 4 quads (5 vertices, 4 pointer outputs) to the SPG stream; the index words go to base + idxOff.
void SPGAddVertex(K3D_VegUnit* unit, MTH_tt_Vector3* v1, MTH_tt_Vector3* v2, MTH_tt_Vector3* v3,
                  MTH_tt_Vector3* v4, MTH_tt_Vector3* v5, unsigned long ul1, unsigned long ul2,
                  MTH_tt_Vector3** pp1, MTH_tt_Vector3** pp2, MTH_tt_Vector3** pp3, MTH_tt_Vector3** pp4)
{
    MTH_tt_Vector3* p = (MTH_tt_Vector3*)(lbl_804C1650.base + lbl_804C1650.count * 12);
    fn_80010CE0(p, v1, v4);
    fn_80010CE0(p, p, v5);
    *pp1 = p;
    MTH_tt_Vector3* q = p + 1;
    fn_80010CE0(q, v1, v2);
    MTH_Vec3Add(q, q, v3);
    *pp2 = q;
    MTH_tt_Vector3* r = q + 1;
    MTH_Vec3Add(r, v1, v2);
    MTH_Vec3Add(r, r, v3);
    *pp3 = r;
    MTH_tt_Vector3* s = r + 1;
    MTH_Vec3Add(s, v1, v4);
    fn_80010CE0(s, s, v5);
    *pp4 = s;
    unsigned long sel = ul2;
    if ((*(unsigned long*)((char*)unit + 0xE0) & 0x2000) != 0) sel = ul1;
    unsigned long* idx = (unsigned long*)(lbl_804C1650.base + lbl_804C1650.idxOff + lbl_804C1650.count * 2);
    idx[0] = ul1 | 0xFF;
    idx[1] = sel | 0xFF;
}

// Index buffer set element refs: 4 (index, vertex) pairs, 16-byte stride, the refs are 16-bit.
struct K3D_IndexBufferElem { char p0[4]; unsigned short ref0; unsigned short ref1; char p8[8]; };
struct K3D_IndexBufferSet { char p0[0x8]; K3D_IndexBufferElem* elements; };
void SPGSetElementRefData(K3D_IndexBufferSet* set, unsigned long* refs, unsigned long scale)
{
    unsigned long acc = 0;
    for (int i = 0; i < 4; i++) {
        unsigned long w = scale * refs[i];
        K3D_IndexBufferElem* e = &set->elements[i];
        e->ref0 = (unsigned short)acc;
        w <<= 2;
        e->ref1 = (unsigned short)w;
        acc += w;
    }
}

// Index buffer set seen through its vtable: +0x0C the per-attribute index buffers (+0x14 data), +0x10 count.
class K3D_IndexBufferSetV_ {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void SetBuffer(unsigned long i, unsigned long n, unsigned long fmt, unsigned long attr, unsigned long b);   // +0x14
};
struct K3D_IndexBuf_ { char p0[0x14]; unsigned long* data; };
struct K3D_IndexBufferSetD_ { void* vt; char p4[0x8]; K3D_IndexBuf_** bufs; unsigned short n; };
class K3D_VertexBufferManager_WII {
public:
    K3D_VertexBuffer* CreateStatic(unsigned long size, unsigned long flags);
};
extern "C" void fn_80276278(void* set, unsigned long n);
extern "C" void fn_800D196C(const char* fmt, ...);             // error report

// Allocates the SPG stream of a unit: quads per point from the flags (blade b: 1 or 3, blade c: 1 or 3, twisted
// blade, sprite), index buffers (8-bit indices below 255 vertices, else 16-bit; position, UV, normal and color
// sets), the static vertex buffer (positions, 4 UVs, then one normal per point) and the index data.
// Returns 0 when there is nothing to draw or more than 40000 vertices.
// NONMATCHING: 96.2% logic verified block by block; GPR numbering of the index-fill loops differs (target keeps the four index pointers in r7-r10)
extern "C" long fn_802465FC(K3D_VegUnit* unit, char* gen, K3D_VertexFormat* fmtv)
{
    unsigned long counts[4];
    unsigned long *d0, *d1, *d2, *d3;
    unsigned long n = *(unsigned long*)(gen + 0xB0);
    if (n == 0) return 0;
    lbl_804C1650.count = 0;
    if (unit->flags & 0x40) {
        counts[0] = ((unit->flags & 0x400) ? 2 : 0) + 1;
    } else {
        counts[0] = 0;
    }
    if (unit->flags & 0x80) {
        counts[1] = ((unit->flags & 0x4000) ? 2 : 0) + 1;
    } else {
        counts[1] = 0;
    }
    counts[2] = (unit->flags & 0x100) != 0;
    counts[3] = (unit->flags & 0x200) != 0;
    unsigned long total = 0;
    for (int i = 0; i < 4; i++) {
        *(unsigned short*)((char*)unit + 0xA + i * 4) = (unsigned short)(n * counts[i]);
        total += counts[i];
    }
    unsigned long quads = total * n;
    unsigned long verts = quads * 4;
    if (verts >= 40000) {
        fn_800D196C("[K3D]ERR0920: Vegetation cannot accept more than 40000 vertices per unit\n");
        return 0;
    }
    if (quads == 0 || verts == 0) return 0;
    long ok = unit->bSetNumPoints(verts);
    unsigned long fmt = (verts < 0xFF) ? 1 : 2;
    if (((K3D_IndexBufferSetD_*)unit->u4)->n == 0) {
        fn_80276278(unit->u4, 4);
        ((K3D_IndexBufferSetV_*)unit->u4)->SetBuffer(0, verts, fmt, 1, 0);
        ((K3D_IndexBufferSetV_*)unit->u4)->SetBuffer(1, verts, fmt, 2, 0);
        ((K3D_IndexBufferSetV_*)unit->u4)->SetBuffer(2, verts, fmt, 8, 0);
        ((K3D_IndexBufferSetV_*)unit->u4)->SetBuffer(3, verts, fmt, 0x20, 0);
    }
    unsigned long size = n * 12 + quads * 0x38 + 0x20;
    if (unit->u0 == 0) {
        unit->u0 = ((K3D_VertexBufferManager_WII*)*(void**)(lbl_8054E178 + 0x8E0))->CreateStatic(size, 0);
    }
    fn_80245AD0(*(unsigned long**)(lbl_8054E178 + 0x8E0), (SPGRange_*)unit->u0, (unsigned long*)&lbl_804C1650, 1);
    unsigned long vsz = verts * 12;
    lbl_804C1650.u8 = vsz;
    lbl_804C1650.idxOff = vsz + 0x20;
    lbl_804C1650.u10 = quads * 8 + lbl_804C1650.idxOff;
    *(unsigned long*)((char*)unit->u0 + 0x0) = vsz;
    *(unsigned long*)((char*)unit->u0 + 0x8) = lbl_804C1650.idxOff;
    *(unsigned long*)((char*)unit->u0 + 0x10) = lbl_804C1650.u10;
    float* uv = (float*)(lbl_804C1650.count * 8 + (lbl_804C1650.base + lbl_804C1650.u8));
    uv[0] = 1.0f;
    uv[1] = 0.0f;
    uv[2] = 1.0f;
    uv[3] = 1.0f;
    uv[4] = 0.0f;
    uv[5] = 1.0f;
    uv[6] = 0.0f;
    uv[7] = 0.0f;
    if (ok != 0) {
        K3D_IndexBuf_** b = ((K3D_IndexBufferSetD_*)unit->u4)->bufs;
        d0 = b[0]->data;
        d1 = b[1]->data;
        d2 = b[2]->data;
        d3 = b[3]->data;
        if (fmt == 1) {
            // 8-bit indices, one word per quad: positions 4k..4k+3, UVs 0..3, normals 2k,2k+1,2k+1,2k, color = point
            unsigned long u, left, a, c, x;
            unsigned long* e;
            e = (unsigned long*)((char*)d0 + (verts & ~3));
            a = 0x00010203;
            u = a;
            c = 0x00010100;
            x = 0;
            left = total;
            while (d0 < e) {
                *d0++ = a;
                left--;
                a += 0x04040404;
                *d1++ = u;
                *d2++ = c;
                c += 0x02020202;
                *d3++ = x;
                if (left == 0) {
                    x += 0x01010101;
                    left = total;
                }
            }
        } else {
            // 16-bit indices, two words per quad
            unsigned long* e = (unsigned long*)((char*)d0 + (verts >> 1) * 4);
            unsigned long left = total;
            unsigned long a1 = 0x00020003;
            unsigned long a0 = 1;
            unsigned long c0 = 1;
            unsigned long c1 = 0x00010000;
            unsigned long x = 0;
            unsigned long u0 = 1;
            unsigned long u1 = a1;
            while (d0 < e) {
                d0[0] = a0;
                left--;
                a0 += 0x00040004;
                d0[1] = a1;
                a1 += 0x00040004;
                d0 += 2;
                d1[0] = u0;
                d1[1] = u1;
                d1 += 2;
                d2[0] = c0;
                c0 += 0x00020002;
                d2[1] = c1;
                c1 += 0x00020002;
                d2 += 2;
                d3[0] = x;
                d3[1] = x;
                d3 += 2;
                if (left == 0) {
                    x += 0x00010001;
                    left = total;
                }
            }
        }
        SPGSetElementRefData((K3D_IndexBufferSet*)unit->u4, counts, n);
    }
    return 1;
}

// Root object seen through its vtable at +4 (slot +0x34: bounding box of the veg in world space).
class VegRootObj_ {
public:
    long u0;
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10(void* bv);          // +0x30
    virtual void GetBox(void* box);      // +0x34
};
struct VegBox_ { MTH_tt_Vector3 a, b, c; };
extern "C" MTH_tt_Vector3* fn_802A2B20(void* view);                   // camera position of a view
void SPGAddVertex(K3D_VegUnit* unit, MTH_tt_Vector3* v1, MTH_tt_Vector3* v2, MTH_tt_Vector3* v3,
                  MTH_tt_Vector3* v4, MTH_tt_Vector3* v5, unsigned long ul1, unsigned long ul2,
                  MTH_tt_Vector3** pp1, MTH_tt_Vector3** pp2, MTH_tt_Vector3** pp3, MTH_tt_Vector3** pp4);

// Builds the SPG quads of a unit (SPGAddVertex per blade, 4 vertices each; blades with the 0x400/0x4000 flags
// get two more bent copies), point normals in the stream's normal area, then closes the vertex buffer.
// Camera-facing sprites (flag 0x200) use the camera matrix (fn_802A2B1C of K3D+0x5DC) in the veg's local frame:
// a VR port must feed the eye/head camera here.
// NONMATCHING: 99.5% logic verified block by block; GPR/FPR numbering differs (1/255 constant vs int->float magic, asm pointer registers)
void K3D_veg::SPGRender(K3D_VegUnit* unit)
{
    unsigned long nz;
    MTH_tt_Matrix44 camL;      // 0x150
    MTH_tt_Matrix44 inv;       // 0x110
    VegBox_ box;               // 0xE8
    MTH_tt_Vector3 n;          // 0xDC
    MTH_tt_Vector3 p0;         // 0xD0
    MTH_tt_Vector3 t4;         // 0xC4
    MTH_tt_Vector3 t5;         // 0xB8
    MTH_tt_Vector3 E;          // 0xAC
    MTH_tt_Vector3 C;          // 0xA0
    MTH_tt_Vector3 B;          // 0x94
    MTH_tt_Vector3 D;          // 0x88
    MTH_tt_Vector3 F;          // 0x7C
    MTH_tt_Vector3 cr;         // 0x70
    MTH_tt_Vector3 dRot;       // 0x64
    MTH_tt_Vector3 q0;         // 0x58
    MTH_tt_Vector3 q1;         // 0x4C
    MTH_tt_Vector3 q2;         // 0x40
    MTH_tt_Vector3 q3;         // 0x34
    MTH_tt_Vector3 toCam;      // 0x28
    MTH_tt_Vector3* pp1;       // 0x24
    MTH_tt_Vector3* pp2;       // 0x20
    MTH_tt_Vector3* pp3;       // 0x1C
    MTH_tt_Vector3* pp4;       // 0x18
    K3D_tt_GZone zones[32];    // 0x190

    if (unit->nGizmos == 0) return;
    if (zoneA != (unsigned long)-1) {
        (*(VegRootObj_**)(*(char**)((char*)this + 0x23C) + 0x14))->GetBox(&box);
        nz = ((K3D*)lbl_8054E178)->GZone_GetForMatrixTransform(zones, zoneA, zoneB, zoneC, &mtx, &box.b, &box.c, 1);
    } else {
        nz = 0;
    }
    if (((K3D_VertexBufferManager_Base*)*(void**)(lbl_8054E178 + 0x8E0))->bAreFrameAndLODValid((K3D_VertexBuffer*)unit->u0, 0)) return;
    fn_80010CE0(&toCam, fn_802A2B20(lbl_8054E178 + 0x5DC), (MTH_tt_Vector3*)((char*)&mtx + 0x80));
    MTH_Matrix44InvertOrtho(&inv, (MTH_tt_Matrix44*)((char*)&mtx + 0x40));
    MTH_tt_Matrix44* m = fn_802A2B1C(lbl_8054E178 + 0x5DC);
    MTH_Matrix33MulTr(&camL, m, (MTH_tt_Vector3*)((char*)m + 0x30), &inv);
    if (fn_802465FC(unit, (char*)unit + 0x24, *(K3D_VertexFormat**)((char*)this + 0x28)) == 0) return;

    for (unsigned long i = 0; i < unit->nGizmos; i++) {
        float k = 0.003921569f;
        K3D_VertexGizmo* gz = &unit->gizmos[i];
        float size = unit->fE4;
        if (unit->flags & 0x8) size *= (float)gz->size * k;
        float bend = (128.0f - (float)gz->bend) * (2.0f * k);
        if (gz->bend != 0 && (unit->flags & 0x4)) size = bend * unit->f100 + size;
        unsigned long c1 = unit->u38 ? *(unsigned long*)((char*)gz + 0x14) : unit->colorFC;
        unsigned long c2 = *(unsigned long*)((char*)unit + 0x3C) ? *(unsigned long*)((char*)gz + 0x18) : unit->colorFC;
        MTH_Vec3UncompressNormal(&n, gz->normal);
        MTH_Vec3NormalizeEqual(&n);
        VEG_M_VecCopy((MTH_tt_Vector3*)(lbl_804C1650.base + lbl_804C1650.u10 + i * 12), &n);
        float twist = SPG_ComputePointVectors(this, unit, gz, n, B, C, D, E, F, bend, nz, zones);
        if (twist) {
            fn_8003B650(&dRot, &D, twist, &F);
        } else {
            VEG_M_VecCopy2(&dRot, &D);
        }
        MTH_Vec3CrossProduct(&cr, &dRot, &F);

        if (unit->flags & 0x40) {
            MTH_Vec3AddScale(&p0, &gz->pos, &F, size * unit->fEC + unit->fE8);
            float w = size * unit->fEC;
            fn_80015FD4(&q0, &B, size);
            fn_80015FD4(&q1, &E, w);
            fn_80015FD4(&q2, &dRot, size);
            fn_80015FD4(&q3, &F, w);
            SPGAddVertex(unit, &p0, &q0, &q1, &q2, &q3, c1, c2, &pp1, &pp2, &pp3, &pp4);
            lbl_804C1650.count += 4;
            if (unit->flags & 0x400) {
                fn_80015FD4(&q1, &E, size);
                MTH_Vec3AddScale(&p0, &gz->pos, &F, unit->fE8 + unit->f10C + unit->f110 * (size * unit->fEC));
                fn_80015FD4(&q1, &q1, unit->f110);
                fn_80015FD4(&q3, &q3, unit->f110);
                fn_80015FD4(&t4, &C, size * unit->f114);
                fn_80015FD4(&t5, &C, -size * unit->f118);
                SPGAddVertex(unit, &p0, &q0, &q1, &q2, &q3, c1, c2, &pp1, &pp2, &pp3, &pp4);
                MTH_Vec3Add(pp1, pp1, &t4);
                MTH_Vec3Add(pp4, pp4, &t4);
                MTH_Vec3Add(pp2, pp2, &t5);
                MTH_Vec3Add(pp3, pp3, &t5);
                lbl_804C1650.count += 4;
                SPGAddVertex(unit, &p0, &q0, &q1, &q2, &q3, c1, c2, &pp1, &pp2, &pp3, &pp4);
                fn_80010CE0(pp1, pp1, &t4);
                fn_80010CE0(pp4, pp4, &t4);
                fn_80010CE0(pp2, pp2, &t5);
                fn_80010CE0(pp3, pp3, &t5);
                lbl_804C1650.count += 4;
            }
        }
        if (unit->flags & 0x80) {
            MTH_Vec3AddScale(&p0, &gz->pos, &F, size * unit->fF0 + unit->fE8);
            fn_80015FD4(&q0, &C, size);
            fn_80015FD4(&q1, &E, size * unit->fF0);
            fn_80015FD4(&q2, &cr, size);
            fn_80015FD4(&q3, &F, size * unit->fF0);
            SPGAddVertex(unit, &p0, &q0, &q1, &q2, &q3, c1, c2, &pp1, &pp2, &pp3, &pp4);
            lbl_804C1650.count += 4;
            if (unit->flags & 0x4000) {
                fn_80015FD4(&q1, &E, size);
                MTH_Vec3AddScale(&p0, &gz->pos, &F, unit->fE8 + unit->f11C + unit->f120 * (size * unit->fF0));
                fn_80015FD4(&q1, &q1, unit->f120);
                fn_80015FD4(&q3, &q3, unit->f120);
                fn_80015FD4(&t4, &B, size * unit->f124);
                fn_80015FD4(&t5, &B, -size * unit->f128);
                SPGAddVertex(unit, &p0, &q0, &q1, &q2, &q3, c1, c2, &pp1, &pp2, &pp3, &pp4);
                MTH_Vec3Add(pp1, pp1, &t4);
                MTH_Vec3Add(pp4, pp4, &t4);
                MTH_Vec3Add(pp2, pp2, &t5);
                MTH_Vec3Add(pp3, pp3, &t5);
                lbl_804C1650.count += 4;
                SPGAddVertex(unit, &p0, &q0, &q1, &q2, &q3, c1, c2, &pp1, &pp2, &pp3, &pp4);
                fn_80010CE0(pp1, pp1, &t4);
                fn_80010CE0(pp4, pp4, &t4);
                fn_80010CE0(pp2, pp2, &t5);
                fn_80010CE0(pp3, pp3, &t5);
                lbl_804C1650.count += 4;
            }
        }
        if (unit->flags & 0x100) {
            MTH_Vec3AddScale(&p0, &gz->pos, &F, unit->fE8 + unit->f12C + bend * unit->f134);
            fn_80015FD4(&q0, &cr, size);
            fn_80015FD4(&q1, &dRot, size * unit->fF4);
            SPGAddVertex(unit, &p0, &q0, &q1, &q0, &q1, c1, c1, &pp1, &pp2, &pp3, &pp4);
            lbl_804C1650.count += 4;
        }
        if (unit->flags & 0x200) {
            MTH_Vec3AddScale(&p0, &gz->pos, &E, unit->fE8 + size + unit->f130 + unit->f13C * bend);
            if (gz->bend != 0 && (unit->flags & 0x8000)) {
                bend = 1.5707964f * bend * unit->f138;
                MTH_Vec3Rotate(&q0, (MTH_tt_Vector3*)camL.m[0], bend, (MTH_tt_Vector3*)camL.m[2]);
                MTH_Vec3Rotate(&q1, (MTH_tt_Vector3*)camL.m[1], bend, (MTH_tt_Vector3*)camL.m[2]);
                fn_80015FD4(&q0, &q0, -size);
                fn_80015FD4(&q1, &q1, -size * unit->fF8);
            } else {
                fn_80015FD4(&q0, (MTH_tt_Vector3*)camL.m[0], -size);
                fn_80015FD4(&q1, (MTH_tt_Vector3*)camL.m[1], -size * unit->fF8);
            }
            SPGAddVertex(unit, &p0, &q0, &q1, &q0, &q1, c1, c2, &pp1, &pp2, &pp3, &pp4);
            lbl_804C1650.count += 4;
        }
    }
    fn_80245BF4(*(void**)(lbl_8054E178 + 0x8E0), (SPGRange_*)unit->u0, 0);
}

// Pool of BV_OOBox pages (TOOdynpool<BV_OOBox>::PoolHeader is one page, TOOdynpool<BV_OOBox> the page vector).
struct BV_OOBox {
    BV_OOBox();
    static inline void* operator new(unsigned long);   // TOOdynpool<BV_OOBox>::po_Alloc (lbl_8054DB48)
};
template <class T> struct TOOdynpool {
    struct PoolHeader {
        unsigned long freeHead;   // 0x00
        unsigned long capacity;   // 0x04
        unsigned long used;       // 0x08
        char* items;              // 0x0C
        T* po_AllocItem();
        inline PoolHeader(T* buf, unsigned long cnt);       // builds the free list 0, 1, .., cnt-1, -1
        static void* operator new(unsigned long, void* p) { return p; }
    };
    PoolHeader** pages;       // 0x00
    unsigned long count;      // 0x04
    unsigned long capacity;   // 0x08
    unsigned long perPage;    // 0x0C
    unsigned long align;      // 0x10
    inline T* po_Alloc();     // operator new of the pooled class
};
extern TOOdynpool<BV_OOBox>* lbl_8054DB48;     // BV_OOBox pool
extern float lbl_8054F07C;        // 2.0f
extern float lbl_8054F320;        // 0.1f
extern float lbl_8054F574;        // 100000.0f
extern float lbl_8054FEC0;        // 200000.0f
extern "C" void __ct__10K3D_visualFv(void* self);
extern "C" void __ct__18K3D_VisualInstanceFv(void* self);
extern "C" void fn_8001594C(void* p);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* __ct__8BV_OOBoxFv(void* self);
extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, void* owner);
extern "C" long fn_800179D0(void* pool, unsigned long n);

// TOOdynpool<T>::po_Alloc (the pooled class's operator new): an item from the first page with a free one, otherwise
// a new page (header padded to the pool alignment + perPage items) on the K3D heap, its PoolHeader constructed in
// place (free list 0, 1, .., n-1, -1) and appended to the page vector (grow x1.5+4, at most x2, at least 4).
// The original nests inline functions (heap wrapper, PoolHeader constructor in po_Alloc, po_Alloc in operator new);
// CodeWarrior inlines nested functions with branches/loops only inside an always_inline region, which covers the
// helpers and their caller. Locals are declared up front in the order the allocator needs; the constructor's
// first argument is the named local `buf` (an argument held in a named local of po_Alloc gives the original
// argument registers, r4 = buf / r5 = n). Same text in every unit (math_8025C6F0.cpp form): shared-header material.
#pragma push
#pragma always_inline on
inline void* K3D_HeapAlloc(void* heap, unsigned long size, unsigned long align) {
    return fn_800401B0(heap, size, align, *(void**)((char*)fn_80007368(heap) + 0x24));
}
template <> inline TOOdynpool<BV_OOBox>::PoolHeader::PoolHeader(BV_OOBox* buf, unsigned long cnt) {
    unsigned long k;
    char* it;
    freeHead = 0;
    capacity = cnt;
    used = 0;
    if (buf != 0) {
        items = (char*)buf;
    } else {
        items = (char*)(this + 1);
    }
    it = items;
    for (k = 0; k < cnt - 1; k++) {
        *(unsigned long*)it = k + 1;
        it += 0x28;
    }
    *(long*)it = -1;
}
template <> inline BV_OOBox* TOOdynpool<BV_OOBox>::po_Alloc() {
    unsigned long al;
    unsigned long hdr;
    void* page;
    unsigned long size;
    unsigned long c;
    unsigned long i;
    unsigned long rem;
    BV_OOBox* buf;
    PoolHeader* ph;
    unsigned long last;
    for (i = 0; i < count; i++) {
        BV_OOBox* p = pages[i]->po_AllocItem();
        if (p != 0) {
            return p;
        }
    }
    al = align;
    rem = 0x10 % al;
    hdr = ((rem != 0) ? al - rem : 0) + 0x10;
    size = hdr + perPage * 0x28;
    page = K3D_HeapAlloc(lbl_804A807C, size, al);
    ph = new (page) PoolHeader(buf = (BV_OOBox*)((char*)page + hdr), perPage);
    long ok;
    if (pages == 0 || count == capacity) {
        unsigned long want = (capacity * 3) / 2 + 4;
        if (want > capacity * 2) {
            want = capacity * 2;
        }
        if (want < 4) {
            want = 4;
        }
        ok = fn_800179D0(this, want);
    } else {
        ok = 1;
    }
    if (ok != 0) {
        pages[count] = ph;
        c = count + 1;
        if (c > capacity) {
            fn_800179D0(this, c);
        }
        count = c;
    }
    last = count - 1;
    return pages[last]->po_AllocItem();
}
inline void* BV_OOBox::operator new(unsigned long) {
    return lbl_8054DB48->po_Alloc();
}

// K3D_veg constructor: base constructors, vtable, default fields and parameters, then one BV_OOBox from the pool.
extern "C" void* __ct__7K3D_vegFv(K3D_veg* self)
{
    BV_OOBox* item;
    __ct__10K3D_visualFv(self);
    *(void**)self = __vt__7K3D_veg;
    __ct__18K3D_VisualInstanceFv(self->vi);
    self->selfE4 = self;
    self->units = 0;
    self->count = 0;
    self->u28 = 0;
    self->o23C = 0;
    self->u240 = 0;
    self->l244 = -1;
    self->flags40 = 0xC42F5;
    self->flags40 &= ~0x4UL;
    self->time = 0.0f;
    fn_8001594C(&self->f24C);
    fn_8001594C(&self->f258);
    self->zoneA = -1;
    self->zoneB = -1;
    self->zoneC = 0;
    self->f268 = 0.1f;
    self->f264 = 2.0f;
    self->f26C = 0.0f;
    self->f270 = 0.0f;
    self->f27C = 0.0f;
    self->u2C8 = 1;
    self->f274 = 0.0f;
    self->f278 = 0.0f;
    self->f280 = 100000.0f;
    self->f284 = 200000.0f;
    memset(self->p29C, 0, 0x24);

    item = new BV_OOBox;
    self->bv = (BV_BoundingVolume*)item;
    ((K3D_GraphicInstance*)self->vi)->SetBV((BV_BoundingVolume*)item);
    self->bFA = 1;
    self->u2C0 = 0;
    self->u2C4 = 0;
    return self;
}
#pragma pop

// K3D_veg destructor (deleting form): restores the vtable, runs the virtual slot 0x24, then the base destructors.
extern "C" void* __dt__7K3D_vegFv(void* self, short flag)
{
    if (self) {
        *(void**)self = __vt__7K3D_veg;
        ((volatile VegVolObj_*)self)->v7();
        __dt__18K3D_VisualInstanceFv((char*)self + 0x2C, -1);
        __dt__10K3D_visualFv(self, 0);
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

void K3D_veg::CreateUnits(unsigned long n)
{
    if (n == this->count) return;
    if (this->units) {
        __destroy_new_array3(this->units, (void*)__dt__11K3D_VegUnitFv, (void*)__dla__15MEM_Allocator_SFPv, 0);
    }
    this->count = n;
    void* heap = fn_80007368(lbl_804A807C);
    void* mem = fn_800400DC(lbl_804A807C, n * 0x144 + 0x10, *(void**)((char*)heap + 0x24));
    this->units = (K3D_VegUnit*)__construct_new_array(mem, (void*)__ct__11K3D_VegUnitFv, (void*)__dt__11K3D_VegUnitFv, 0x144, n);
}

void K3D_veg::Destroy()
{
    void* mgr = *(void**)(lbl_8054E178 + 0x19E58);
    ((K3D_VertexFormatManager*)mgr)->ReleaseVertexFormat(*(K3D_VertexFormat**)((char*)this + 0x28));
    BV_BoundingVolume* bvp = this->bv;
    *(void**)((char*)this + 0x28) = 0;
    if (bvp) {
        bvp->Release();
        this->bv = 0;
    }
    void* ec = *(void**)((char*)this + 0xEC);
    if (ec) {
        fn_8022A8A8(ec);
        *(void**)((char*)this + 0xEC) = 0;
    }
    if (*(void**)((char*)this + 0x23C)) {
        ((VegVObj_*)*(void**)((char*)this + 0x23C))->v9(this->vi, 0);
        ((VegVObj_*)*(void**)((char*)this + 0x23C))->v7();
        *(void**)((char*)this + 0x23C) = 0;
    }
    ((K3D_GraphicInstance*)this->vi)->SetBV(0);
    for (unsigned long i = 0; i < this->count; i++) {
        ((K3D_VegUnit*)((char*)this->units + i * 0x144))->ReleaseContent((K3D_VisualInstance*)this->vi);
    }
    if (this->units) {
        __destroy_new_array3(this->units, (void*)__dt__11K3D_VegUnitFv, (void*)__dla__15MEM_Allocator_SFPv, 0);
        this->units = 0;
        this->count = 0;
    }
}

unsigned long K3D_veg::UpdateVertexFormat()
{
    K3D_VertexFormatManager* mgr = *(K3D_VertexFormatManager**)(lbl_8054E178 + 0x19E58);
    mgr->SetVertexFormat((K3D_VertexFormat**)((char*)this + 0x28), 0x1b);
    return 0x1b;
}

void K3D_veg::OnChangeRootVisual()
{
    char* a = *(char**)((char*)this + 0x23C);
    if (a) {
        (*(VegRootObj_**)(a + 0x14))->v10(*(void**)((char*)this + 0x14));
    }
    (*(VegRootObj_**)((char*)this + 0x14))->GetBox((char*)this + 0x29C);
}

// K3D_VegUnit constructor: zeroes the header fields, builds the generator, the default parameters and a helper object.
extern "C" void* __ct__11K3D_VegUnitFv(void* self)
{
    *(unsigned long*)((char*)self + 0x00) = 0;
    *(unsigned long*)((char*)self + 0x18) = 0;
    *(unsigned long*)((char*)self + 0x1C) = 0;
    *(unsigned long*)((char*)self + 0x20) = 0;
    fn_8024A918((char*)self + 0x24);
    *(unsigned long*)((char*)self + 0x140) = 0;
    SetDefaultParameters__11K3D_VegUnitFv(self);
    char* heap = (char*)fn_80007368(lbl_804A807C);
    void* p = fn_800400DC(lbl_804A807C, 0x2C, *(void**)(heap + 0x24));
    if (p) p = fn_80275D18(p, 4, 0, 3);
    *(void**)((char*)self + 0x04) = p;
    return self;
}

// K3D_VegUnit destructor (deleting form: flag > 0 frees the unit through the heap).
extern "C" void* __dt__11K3D_VegUnitFv(void* self, short flag)
{
    if (self) {
        __dt__16K3D_vg_generatorFv((char*)self + 0x24, -1);
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

extern "C" void fn_80275464(void* root_obj, void* p);
extern "C" void fn_8024AA1C(void* generator);

// Releases the SPG stream, the index buffer set (`delete`), the geometry visual and the mesh list of a unit.
void K3D_VegUnit::ReleaseContent(K3D_VisualInstance* vi)
{
    vClearPoints();
    void* a = this->u0;
    if (a) {
        fn_80275464(*(void**)(lbl_8054E178 + 0x8E0), a);
        this->u0 = 0;
    }
    if (this->u4) {
        delete (VegDel_*)this->u4;
        this->u4 = 0;
    }
    if (this->u18) {
        ((VegVObj_*)this->u18)->v9(vi, 0);
        ((VegVObj_*)this->u18)->v7();
        this->u18 = 0;
        if (this->u20) {
            ((VegVObj_*)this->u20)->v7();
            this->u20 = 0;
        }
        if (this->u1C) {
            delete (VegDel_*)this->u1C;
            this->u1C = 0;
        }
    }
    fn_8024AA1C((char*)this + 0x24);
}
