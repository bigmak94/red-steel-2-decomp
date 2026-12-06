// SNF helpers, main.dol 0x80177A84-0x8017AA1C (continues BVO_80176688.cpp): channel panning, door / occluder /
// bind geometry tests, proximity, cylinder progression, active-bind registration, occluder frequency.
#include "LyN/lyn.h"

struct MTH_tt_Curve;
struct SLib_instance;
struct ZON_tt_Area;
struct SNF;
struct K3D_geometric;
struct MTH_tt_TrMatrix { char m[0x80]; MTH_tt_Vector3 t; char pad[4]; };   // translation at +0x80
struct ViD_tt_RayCast { MTH_tt_Vector3 hit; char pad0c[0x30 - 0x0c]; unsigned long a30; unsigned long a34; };
struct MTH_tt_Vector2 { float x; float y; };

// Zone bind (ZON_ASlot_SNDFxBind), same layout as BVO_80176688.cpp
struct MTH_tt_Box { float f[9]; };   // 0x24 bytes
struct K3D_geometric { unsigned short GMatID(unsigned long, unsigned long, unsigned long); };
struct ZON_tt_Area;
struct ZON_Zon {
    char pad_0000[0x30];
    K3D_geometric* x30;
    ZON_tt_Area* pt_GetArea(unsigned long, unsigned long);
};
class ViD { public: void InitRayCast(ViD_tt_RayCast* ray, unsigned long mask, MTH_tt_Vector3* from, unsigned long flags); };
extern void* lbl_8054DD84;                // ViD universe
extern void* lbl_8054DE88[2];             // active bind per slot
extern char lbl_804B2A28[0x30];           // proximity table (2 x 2 entries of 0x0C per slot)
extern "C" void fn_8006C02C(void* universe);

struct ZON_ASlot_SNDFxBind {
    char p0[8];
    unsigned long type8;          // 0x08
    char pc[4];
    unsigned long n10;            // 0x10
    MTH_tt_Vector3* pts14;        // 0x14
    char p18[0x34 - 0x18];
    float* f34;                   // 0x34: 4 scale floats (door offsets)
    float* f38;                   // 0x38: 4 scale floats (door offsets)
    char p3c[0x50 - 0x3c];        // 0x3C: start of the 0x24-byte box copied by b_PointInBind
    float f50;
    MTH_tt_Vector3 pos54;
    void* tree60;                 // 0x60: root of the bind tree (SNF_Node)
};

extern "C" float fn_80016250(float f);                                       // fabs
extern "C" float fn_80032FAC(float f);                                       // sqrt helper (returns d * rsqrt-like factor)
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);   // out = a - b
extern "C" void fn_80033584(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src);   // normalise
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" float fn_8001B77C(MTH_tt_Vector3* v);                             // dot(v, v)
extern "C" MTH_tt_TrMatrix* fn_80128430(void* obj);
void MTH_TrMatrixVec3Transform(MTH_tt_Vector3* out, const MTH_tt_TrMatrix* m, const MTH_tt_Vector3* in);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* out, const MTH_tt_TrMatrix* m);
void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3AddScaleEqual(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
float MTH_f32_CurveInterpolate(const MTH_tt_Curve* c, float f);
float SNF_f32_Modulo360(float a);
long SNF_i32_DefaultAngleVolume(float a);
template <class T> T SLib_Blend(T a, T b, float t);
float MTH_f32_Vec2Distance(const MTH_tt_Vector2* a, const MTH_tt_Vector2* b);
float MTH_Vec2CrossProduct(const MTH_tt_Vector2* a, const MTH_tt_Vector2* b);

extern char lbl_804A807C[0x480];          // engine heap
extern MTH_tt_Vector3 lbl_80424200;       // reference axis (0, 0, 1)
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" void fn_8012AB60(MTH_tt_Vector3* v, float s);                     // normalise v by length s
extern "C" long fn_8003AE74(MTH_tt_Vector3* p, MTH_tt_Vector3* a, MTH_tt_Vector3* b, float* k, float f1, float f2);
long MTH_b_PointInBox(const MTH_tt_Box* box, const MTH_tt_Vector3* p);
unsigned long MTH_u32_InsideQuad2D(const MTH_tt_Vector2* p, const MTH_tt_Vector2* a, const MTH_tt_Vector2* b, const MTH_tt_Vector2* c, const MTH_tt_Vector2* d);
void MTH_Vec3AddScale(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float s);

class SNF {
public:
    void GetBestVector(MTH_tt_Vector3* p, MTH_tt_Vector3* outA, MTH_tt_Vector3* outB, ZON_ASlot_SNDFxBind* bind);
    void LocalToGlobal(MTH_tt_Vector3* out, MTH_tt_Vector3* in);
    void Assert(unsigned long cond, const char* fmt, ...) const;
    float GetAxisProgression(MTH_tt_Vector3* p, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
    float GetDoorAngle(MTH_tt_Vector3* a0, MTH_tt_Vector3* b0, MTH_tt_Vector3* c0, MTH_tt_Vector3* d0, float s);
    void CalcChannelPanning(const SLib_instance* inst, long* out, const MTH_tt_Curve* c1, float angle, const MTH_tt_Curve* c2, float v) const;
    float GetDoorProgression(ZON_ASlot_SNDFxBind* bind);
    float GetOccluderDoorProgression(ZON_ASlot_SNDFxBind* bind);
    float GetOccluder(MTH_tt_Vector3* p, MTH_tt_Vector3* a, MTH_tt_Vector3* b, float* outA, float* outB, MTH_tt_Vector3* out);
    long b_PointInBind(ZON_ASlot_SNDFxBind* bind);
    long b_PointInDoor(MTH_tt_Vector3* p, ZON_ASlot_SNDFxBind* bind);
    long b_PointInBorder(MTH_tt_Vector3* p, ZON_ASlot_SNDFxBind* bind);
    long b_PointInOccluderDoor(MTH_tt_Vector3* p, ZON_ASlot_SNDFxBind* bind);
    void GetProximity(unsigned long idx, ZON_tt_Area** a, ZON_tt_Area** b);
    long b_CalcProximityTestPoint(ZON_ASlot_SNDFxBind* bind, MTH_tt_Vector3* p, MTH_tt_Vector3* out);
    long b_GeometryHitTest(MTH_tt_Vector3* p, ViD_tt_RayCast* ray);
    long b_PointInPerimeter(MTH_tt_Vector3* p, ZON_ASlot_SNDFxBind* bind);
    float GetPerimeterProgression(ZON_ASlot_SNDFxBind* bind);
    long b_PointInzCylinder(MTH_tt_Vector3* p, ZON_ASlot_SNDFxBind* bind);
    void Global_RegisterActiveBind(unsigned long idx);
    void Global_UnregisterActiveBind(unsigned long idx);
    void ClearCurrentResult(unsigned long k);
    static unsigned long Occluder_u_GetFrequencyFromGlobalPosition(const SLib_instance* inst);

    char p0[0x24];
    ZON_Zon* zon;                 // 0x24 (zone manager, its +0x30 is the K3D geometry)
    char p28[0x168 - 0x28];
    MTH_tt_Vector3 pos168;        // 0x168 (z at 0x170)
    char p174[0x184 - 0x174];
    MTH_tt_Vector3 pos184;        // 0x184
    char p190[0x1b8 - 0x190];
    unsigned long cur1b8;         // 0x1B8
    unsigned long b1bc[2];        // 0x1BC
    unsigned long cnt1c4[2];      // 0x1C4
    float* f1cc[2];               // 0x1CC
    unsigned long* u1d4[2];       // 0x1D4
};

// ---- 0x80177A84 ----
// NONMATCHING: 99.1% float scheduling of the four channel terms
void SNF::CalcChannelPanning(const SLib_instance* inst, long* out, const MTH_tt_Curve* c1, float angle, const MTH_tt_Curve* c2, float v) const {
    if (inst == 0) return;
    if (c1 != 0) {
        out[0] = (long)(100.0f * MTH_f32_CurveInterpolate(c1, SNF_f32_Modulo360(angle)) + 0.5f);
        out[1] = (long)(100.0f * MTH_f32_CurveInterpolate(c1, SNF_f32_Modulo360(90.0f + angle)) + 0.5f);
        out[3] = (long)(100.0f * MTH_f32_CurveInterpolate(c1, SNF_f32_Modulo360(180.0f + angle)) + 0.5f);
        out[2] = (long)(100.0f * MTH_f32_CurveInterpolate(c1, SNF_f32_Modulo360(270.0f + angle)) + 0.5f);
    } else {
        out[0] = SNF_i32_DefaultAngleVolume(SNF_f32_Modulo360(angle));
        out[1] = SNF_i32_DefaultAngleVolume(SNF_f32_Modulo360(90.0f + angle));
        out[3] = SNF_i32_DefaultAngleVolume(SNF_f32_Modulo360(180.0f + angle));
        out[2] = SNF_i32_DefaultAngleVolume(SNF_f32_Modulo360(270.0f + angle));
    }
    float f = v;
    if (c2 != 0) {
        f = MTH_f32_CurveInterpolate(c2, v);
    } else if (v < 0.5f) {
        f = 0.0f;
    } else {
        f = 2.0f * (v - 0.5f);
    }
    out[0] = SLib_Blend<long>(0, out[0], f);
    out[1] = SLib_Blend<long>(0, out[1], f);
    out[2] = SLib_Blend<long>(0, out[2], f);
    out[3] = SLib_Blend<long>(0, out[3], f);
}

// ---- 0x80177C8C ----
float SNF_f32_Modulo360(float a) {
    while (a > 360.0f) a -= 360.0f;
    while (a < 0.0f) a += 360.0f;
    return a;
}

// ---- 0x80177CBC ----
long SNF_i32_DefaultAngleVolume(float a) {
    a = SNF_f32_Modulo360(a);
    float x;
    if (a < 90.0f) {
        x = -10000.0f;
    } else if (a < 180.0f) {
        x = 10000.0f * (a - 90.0f) / 90.0f - 10000.0f;
    } else if (a < 270.0f) {
        x = 0.0f;
    } else {
        x = 10000.0f * (270.0f - a) / 90.0f;
    }
    return (long)(0.5f + x);
}

// ---- 0x80177D4C ----
template <class T> T SLib_Blend(T a, T b, float t) {
    return (T)(long)(0.5f + (t * ((float)b - (float)a) + (float)a));
}
template long SLib_Blend<long>(long a, long b, float t);

static inline const MTH_tt_Vector2* V2(const MTH_tt_Vector3* v) { return (const MTH_tt_Vector2*)v; }

extern "C" void* memset(void* dst, int c, unsigned long n);

template <class T> void SLib_Clamp(T& v, T lo, T hi) {
    if (v < lo) v = lo;
    else if (v > hi) v = hi;
}

extern "C" float fn_800D65D8(float f);
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);
extern "C" float fn_80038310(float f);
extern "C" double fn_802B8440(double d);

struct SNF_Node { MTH_tt_Box box; SNF_Node* kid[2]; unsigned short* x2c; };   // 0x34 bytes: box, two children, u16 table
// ---- 0x80177DB4 ----
// NONMATCHING: 82.9% branch tree follows the asm; register and stack order of the temporaries differ
float SNF::GetDoorProgression(ZON_ASlot_SNDFxBind* bind) {
    MTH_tt_Vector3 pos = pos168;
    pos.z = 0.0f;
    MTH_tt_Vector3* pts = bind->pts14;
    MTH_tt_Vector3 P0 = pts[0];
    P0.z = 0.0f;
    MTH_tt_Vector3 P1 = pts[1];
    P1.z = 0.0f;
    MTH_tt_Vector3 P2 = pts[2];
    P2.z = 0.0f;
    MTH_tt_Vector3 P3 = pts[3];
    P3.z = 0.0f;

    float f31;
    if (MTH_u32_InsideQuad2D(V2(&pos), V2(&P0), V2(&P1), V2(&P3), V2(&P2)) != 0) {
        f31 = 0.5f;
    } else {
        MTH_tt_Vector3 e;
        fn_80010CE0(&e, &P1, &P0);
        float len = PSVECMag(&e);
        f31 = len;
        if (0.0f == len) f31 = 0.00001f;
        fn_8012AB60(&e, f31);
        MTH_tt_Vector3 n;
        MTH_Vec3CrossProduct(&n, &lbl_80424200, &e);
        n.z = 0.0f;
        MTH_tt_Vector3 q0;
        MTH_Vec3AddScale(&q0, &P0, &n, bind->f34[0]);
        MTH_tt_Vector3 q1;
        MTH_Vec3AddScale(&q1, &P1, &n, bind->f34[1]);
        if (MTH_u32_InsideQuad2D(V2(&pos), V2(&P0), V2(&q0), V2(&q1), V2(&P1)) != 0) {
            MTH_tt_Vector3 w;
            fn_80010CE0(&w, &pos, &P0);
            float t = MTH_f32_Vec3DotProduct(&w, &e) / f31;
            if (t < 0.0f) {
                t = 0.0f;
            } else if (t > 1.0f) {
                t = 1.0f;
            }
            MTH_tt_Vector3* slot = (MTH_tt_Vector3*)((char*)this + cur1b8 * 0x90 + 0x9c);
            fn_80015FD4(slot, &P0, 1.0f - t);
            MTH_Vec3AddScaleEqual(slot, &P1, t);
            MTH_tt_TrMatrix* m = fn_80128430(zon);
            MTH_tt_Vector3 o;
            MTH_TrMatrixVec3Transform(&o, m, slot);
            MTH_Vec3Add(&o, &o, &m->t);
            MTH_M_VecCopy(slot, &o);
            float d = MTH_f32_Vec3DotProduct(&w, &n);
            float den = bind->f34[0] * (1.0f - t) + bind->f34[1] * t;
            if (0.0f == den) den = 0.00001f;
            float v = d / den;
            if (v < 0.0f) {
                v = 0.0f;
            } else if (v > 1.0f) {
                v = 1.0f;
            }
            f31 = 0.5f * (1.0f - v);
        } else {
            fn_80010CE0(&e, &P2, &P3);
            float len2 = PSVECMag(&e);
            f31 = len2;
            if (0.0f == len2) f31 = 0.00001f;
            fn_8012AB60(&e, f31);
            MTH_Vec3CrossProduct(&n, &lbl_80424200, &e);
            n.z = 0.0f;
            MTH_tt_Vector3 q2;
            MTH_Vec3AddScale(&q2, &P2, &n, bind->f34[2]);
            MTH_tt_Vector3 q3;
            MTH_Vec3AddScale(&q3, &P3, &n, bind->f34[3]);
            if (MTH_u32_InsideQuad2D(V2(&pos), V2(&q2), V2(&P2), V2(&P3), V2(&q3)) != 0) {
                MTH_tt_Vector3 w;
                fn_80010CE0(&w, &pos, &P3);
                float t = MTH_f32_Vec3DotProduct(&w, &e) / f31;
                if (t < 0.0f) {
                    t = 0.0f;
                } else if (t > 1.0f) {
                    t = 1.0f;
                }
                MTH_tt_Vector3* slot = (MTH_tt_Vector3*)((char*)this + cur1b8 * 0x90 + 0x90);
                fn_80015FD4(slot, &P3, 1.0f - t);
                MTH_Vec3AddScaleEqual(slot, &P2, t);
                MTH_tt_TrMatrix* m = fn_80128430(zon);
                MTH_tt_Vector3 o;
                MTH_TrMatrixVec3Transform(&o, m, slot);
                MTH_Vec3Add(&o, &o, &m->t);
                MTH_M_VecCopy(slot, &o);
                float d = MTH_f32_Vec3DotProduct(&w, &n);
                float den = bind->f34[3] * (1.0f - t) + bind->f34[2] * t;
                if (0.0f == den) den = 0.00001f;
                float v = d / den;
                if (v < 0.0f) {
                    v = 0.0f;
                } else if (v > 1.0f) {
                    v = 1.0f;
                }
                f31 = (0.5f * v) + 0.5f;
            } else {
                if (fn_8003AE74(&pos, &P0, &q0, bind->f38, bind->f34[0], bind->f38[0]) != 0) {
                    MTH_tt_Vector3 w;
                    fn_80010CE0(&w, &P0, &pos);
                    float t = 1.0f - (PSVECMag(&w) / bind->f34[0]);
                    f31 = 0.5f * t;
                    MTH_tt_Vector3* slot = (MTH_tt_Vector3*)((char*)this + cur1b8 * 0x90 + 0x9c);
                    MTH_tt_TrMatrix* m = fn_80128430(zon);
                    MTH_TrMatrixVec3Transform(slot, m, &P0);
                    MTH_Vec3Add(slot, slot, &m->t);
                } else if (fn_8003AE74(&pos, &P1, &q1, bind->f34, bind->f34[1], -bind->f38[1]) != 0) {
                    MTH_tt_Vector3 w;
                    fn_80010CE0(&w, &P1, &pos);
                    float t = 1.0f - (PSVECMag(&w) / bind->f34[1]);
                    f31 = 0.5f * t;
                    MTH_tt_Vector3* slot = (MTH_tt_Vector3*)((char*)this + cur1b8 * 0x90 + 0x9c);
                    MTH_tt_TrMatrix* m = fn_80128430(zon);
                    MTH_TrMatrixVec3Transform(slot, m, &P1);
                    MTH_Vec3Add(slot, slot, &m->t);
                } else if (fn_8003AE74(&pos, &P2, &q2, bind->f34, bind->f34[2], -bind->f38[2]) != 0) {
                    MTH_tt_Vector3 w;
                    fn_80010CE0(&w, &P2, &pos);
                    float t = PSVECMag(&w) / bind->f34[2];
                    f31 = (0.5f * t) + 0.5f;
                    MTH_tt_Vector3* slot = (MTH_tt_Vector3*)((char*)this + cur1b8 * 0x90 + 0x90);
                    MTH_tt_TrMatrix* m = fn_80128430(zon);
                    MTH_TrMatrixVec3Transform(slot, m, &P2);
                    MTH_Vec3Add(slot, slot, &m->t);
                } else if (fn_8003AE74(&pos, &P3, &q3, bind->f38, bind->f34[3], bind->f38[3]) != 0) {
                    MTH_tt_Vector3 w;
                    fn_80010CE0(&w, &P3, &pos);
                    float t = PSVECMag(&w) / bind->f34[3];
                    f31 = (0.5f * t) + 0.5f;
                    MTH_tt_Vector3* slot = (MTH_tt_Vector3*)((char*)this + cur1b8 * 0x90 + 0x90);
                    MTH_tt_TrMatrix* m = fn_80128430(zon);
                    MTH_TrMatrixVec3Transform(slot, m, &P3);
                    MTH_Vec3Add(slot, slot, &m->t);
                } else {
                    MTH_tt_Vector3 mid1;
                    MTH_Vec3Add(&mid1, &P0, &P2);
                    fn_80015FD4(&mid1, &mid1, 0.5f);
                    MTH_tt_Vector3 mid2;
                    MTH_Vec3Add(&mid2, &P1, &P3);
                    fn_80015FD4(&mid2, &mid2, 0.5f);
                    fn_80010CE0(&e, &mid2, &mid1);
                    fn_80033584(&e, &e);
                    MTH_Vec3CrossProduct(&n, &lbl_80424200, &e);
                    n.z = 0.0f;
                    MTH_tt_Vector3 w;
                    fn_80010CE0(&w, &pos, &mid1);
                    f31 = 0.0f;
                    if (MTH_f32_Vec3DotProduct(&w, &n) > f31) {
                    } else {
                        f31 = 1.0f;
                    }
                }
            }
        }
    }
    if ((*(unsigned long*)((char*)bind + 0xc) & 1) != 0) {
        MTH_tt_Vector3* pp = bind->pts14;
        *(float*)((char*)this + cur1b8 * 0x90 + 0x5c) = GetDoorAngle(&pp[0], &pp[1], &pp[2], &pp[3], f31);
    }
    *(float*)((char*)this + cur1b8 * 0x90 + 0x38) = f31;
    return f31;
}

// ---- 0x801785D8 ----
// NONMATCHING: 58.9% vector copies via stack and call order differ
float SNF::GetOccluderDoorProgression(ZON_ASlot_SNDFxBind* bind) {
    MTH_tt_Vector3 pos;
    MTH_M_VecCopy(&pos, &pos168);
    MTH_tt_Vector3* pts = bind->pts14;
    MTH_tt_Vector3 P0 = {pts[0].x, pts[0].y, 0.0f};
    MTH_tt_Vector3 P1 = {pts[1].x, pts[1].y, 0.0f};
    MTH_tt_Vector3 P2 = {pts[2].x, pts[2].y, 0.0f};
    MTH_tt_Vector3 P3 = {pts[3].x, pts[3].y, 0.0f};

    MTH_tt_Vector3 e;
    fn_80010CE0(&e, &P1, &P0);
    fn_80033584(&e, &e);
    MTH_tt_Vector3 q0;
    MTH_tt_Vector3 q1;
    MTH_Vec3AddScale(&q0, &P0, &e, -bind->f34[1]);
    MTH_Vec3AddScale(&q1, &P1, &e, bind->f34[1]);
    MTH_tt_Vector3 e2;
    fn_80010CE0(&e2, &P2, &P3);
    fn_80033584(&e2, &e2);
    MTH_tt_Vector3 q2;
    MTH_tt_Vector3 q3;
    MTH_Vec3AddScale(&q3, &P3, &e2, -bind->f34[3]);
    MTH_Vec3AddScale(&q2, &P2, &e2, bind->f34[3]);

    float f31;
    MTH_tt_Vector3 o;
    unsigned long cur = cur1b8;
    if (MTH_u32_InsideQuad2D(V2(&pos), V2(&q0), V2(&q1), V2(&q2), V2(&q3)) != 0) {
        f31 = 0.5f;
    } else {
        MTH_tt_Vector3 ma;
        MTH_tt_Vector3 mb;
        MTH_Vec3Add(&ma, &P3, &P0);
        fn_80015FD4(&ma, &ma, 0.5f);
        MTH_Vec3Add(&mb, &P2, &P1);
        fn_80015FD4(&mb, &mb, 0.5f);
        MTH_tt_Vector3 d;
        fn_80010CE0(&d, &ma, &mb);
        MTH_tt_Vector3 v;
        fn_80010CE0(&v, &pos, &mb);
        MTH_tt_Vector3 c;
        MTH_Vec3CrossProduct(&c, &d, &v);
        if (c.z >= -0.0000001f) {
            float w = GetOccluder(&pos, &P0, &P1, bind->f34, bind->f38, &o);
            f31 = 0.5f * w;
            MTH_tt_TrMatrix* m = fn_80128430(zon);
            MTH_tt_Vector3* out = (MTH_tt_Vector3*)((char*)this + cur * 0x90 + 0x9c);
            MTH_TrMatrixVec3Transform(out, m, &o);
            MTH_Vec3Add(out, out, &m->t);
        } else {
            float w = GetOccluder(&pos, &P2, &P3, bind->f34 + 2, bind->f38 + 2, &o);
            f31 = 1.0f - 0.5f * w;
            MTH_tt_TrMatrix* m = fn_80128430(zon);
            MTH_tt_Vector3* out = (MTH_tt_Vector3*)((char*)this + cur * 0x90 + 0x90);
            MTH_TrMatrixVec3Transform(out, m, &o);
            MTH_Vec3Add(out, out, &m->t);
        }
    }
    if (*(unsigned long*)((char*)bind + 0xc) & 1) {
        *(float*)((char*)this + cur1b8 * 0x90 + 0x5c) = GetDoorAngle(&pts[1], &pts[0], &pts[2], &pts[3], f31);
    }
    *(float*)((char*)this + cur1b8 * 0x90 + 0x38) = f31;
    return f31;
}

// ---- 0x80178914 ----
// NONMATCHING: 94.9% register allocation of the vector temporaries
float SNF::GetOccluder(MTH_tt_Vector3* p, MTH_tt_Vector3* a, MTH_tt_Vector3* b, float* outA, float* outB, MTH_tt_Vector3* out) {
    MTH_tt_Vector3 d;
    fn_80010CE0(&d, b, a);
    float len = PSVECMag(&d);
    if (len != 0.0f) {
        fn_80015FD4(&d, &d, fn_800D65D8(len));
    } else {
        fn_80017540(&d, 0.0f, 0.0f, 0.0f);
    }
    MTH_tt_Vector3 e;
    fn_80010CE0(&e, p, a);
    float t = MTH_f32_Vec3DotProduct(&d, &e);
    SLib_Clamp<float>(t, 0.0f, len);
    MTH_Vec3AddScale(out, a, &d, t);
    fn_80033584(&e, &e);
    float ang1 = (float)fn_802B8440((double)MTH_f32_Vec3DotProduct(&d, &e));

    MTH_tt_Vector3 f;
    fn_80010CE0(&f, p, b);
    fn_80033584(&f, &f);
    float ang2 = (float)fn_802B8440((double)MTH_f32_Vec3DotProduct(&d, &f));
    float span = fn_80016250(ang2 - ang1) / 3.1415927f;

    MTH_tt_Vector3 m;
    MTH_Vec3Add(&m, a, b);
    fn_80015FD4(&m, &m, 0.5f);
    MTH_tt_Vector3 v;
    fn_80010CE0(&v, p, &m);
    float len2 = PSVECMag(&v);
    float w;
    if (len2 <= outA[0]) {
        w = 1.0f;
    } else if (len2 < outA[1]) {
        w = (len2 - outA[1]) / (outA[0] - outA[1]);
    } else {
        w = 0.0f;
    }
    fn_80033584(&v, &v);
    float dv = fn_80016250(MTH_f32_Vec3DotProduct(&d, &v));
    float s;
    if (dv <= fn_80038310(0.5f * outB[0])) {
        s = 1.0f;
    } else if (dv < fn_80038310(0.5f * outB[1])) {
        float hi = fn_80038310(0.5f * outB[1]);
        float lo = fn_80038310(0.5f * outB[0]);
        s = (dv - fn_80038310(0.5f * outB[1])) / (lo - hi);
    } else {
        s = 0.0f;
    }
    return w * ((1.0f - s) * span + s);
}

// ---- 0x80178BB8 ----
// NONMATCHING: 97.6% one extra instruction in the tail
long SNF::b_PointInBind(ZON_ASlot_SNDFxBind* bind) {
    if (!(pos168.z >= bind->f50)) return 0;
    MTH_tt_Vector3 pos;
    MTH_M_VecCopy(&pos, &pos168);
    pos.z = 0.0f;
    MTH_tt_Box box;
    memcpy(&box, (char*)bind + 0x3C, 0x24);
    box.f[5] = -1.0f;
    box.f[8] = 1.0f;
    if (MTH_b_PointInBox(&box, &pos) == 0) return 0;
    if (bind->type8 == 2) return b_PointInDoor(&pos, bind);
    if (bind->type8 == 3) return b_PointInOccluderDoor(&pos, bind);
    if (bind->type8 == 0) return b_PointInBorder(&pos, bind);
    if (bind->type8 == 4) return b_PointInPerimeter(&pos, bind);
    if (bind->type8 == 5) return b_PointInzCylinder(&pos168, bind);
    return 0;
}

// ---- 0x80178CF0 ----
// NONMATCHING: 72.6% vector copies and stack layout differ
long SNF::b_PointInDoor(MTH_tt_Vector3* p, ZON_ASlot_SNDFxBind* bind) {
    MTH_tt_Vector3 pt = {p->x, p->y, 0.0f};
    MTH_tt_Vector3* pts = bind->pts14;
    MTH_tt_Vector3 P0 = {pts[0].x, pts[0].y, 0.0f};
    MTH_tt_Vector3 P1 = {pts[1].x, pts[1].y, 0.0f};
    MTH_tt_Vector3 P2 = {pts[2].x, pts[2].y, 0.0f};
    MTH_tt_Vector3 P3 = {pts[3].x, pts[3].y, 0.0f};
    MTH_tt_Vector3 E;
    MTH_tt_Vector3 N;
    MTH_tt_Vector3 Q0;
    MTH_tt_Vector3 Q1;
    MTH_tt_Vector3 Q2;
    MTH_tt_Vector3 Q3;

    if (MTH_u32_InsideQuad2D(V2(&pt), V2(&P0), V2(&P1), V2(&P3), V2(&P2)) != 0) return 1;

    fn_80010CE0(&E, &P1, &P0);
    float len = PSVECMag(&E);
    if (0.0f == len) len = 0.00001f;
    fn_8012AB60(&E, len);
    MTH_Vec3CrossProduct(&N, &lbl_80424200, &E);
    MTH_Vec3AddScale(&Q0, &P0, &N, bind->f34[0]);
    MTH_Vec3AddScale(&Q1, &P1, &N, bind->f34[1]);
    if (MTH_u32_InsideQuad2D(V2(&pt), V2(&P0), V2(&Q0), V2(&Q1), V2(&P1)) != 0) return 1;

    fn_80010CE0(&E, &P2, &P3);
    len = PSVECMag(&E);
    if (0.0f == len) len = 0.00001f;
    fn_8012AB60(&E, len);
    MTH_Vec3CrossProduct(&N, &lbl_80424200, &E);
    MTH_Vec3AddScale(&Q2, &P2, &N, bind->f34[2]);
    MTH_Vec3AddScale(&Q3, &P3, &N, bind->f34[3]);
    if (MTH_u32_InsideQuad2D(V2(&pt), V2(&Q2), V2(&P2), V2(&P3), V2(&Q3)) != 0) return 1;

    if (fn_8003AE74(&pt, &P0, &Q0, bind->f38, bind->f34[0], bind->f38[0]) != 0) return 1;
    if (fn_8003AE74(&pt, &P1, &Q1, bind->f34, bind->f34[1], -bind->f38[1]) != 0) return 1;
    if (fn_8003AE74(&pt, &P2, &Q2, bind->f34, bind->f34[2], -bind->f38[2]) != 0) return 1;
    return fn_8003AE74(&pt, &P3, &Q3, bind->f38, bind->f34[3], bind->f38[3]) != 0;
}

// ---- 0x80178FB4 ----
long SNF::b_PointInBorder(MTH_tt_Vector3* p, ZON_ASlot_SNDFxBind* bind) {
    MTH_tt_Vector3 a;
    MTH_tt_Vector3 b;
    GetBestVector(p, &a, &b, bind);
    float prog = GetAxisProgression(p, &a, &b);
    if (0.0f <= prog && prog <= 1.0f) return 1;
    return 0;
}

// ---- 0x80179038 ----
// NONMATCHING: 56.2% stack layout and register order of the point copies (logic follows the asm)
long SNF::b_PointInOccluderDoor(MTH_tt_Vector3* p, ZON_ASlot_SNDFxBind* bind) {
    MTH_tt_Vector3 pt = *p;
    pt.z = 0.0f;
    MTH_tt_Vector3* pts = bind->pts14;
    MTH_tt_Vector3 P0 = pts[0];
    P0.z = 0.0f;
    MTH_tt_Vector3 P1 = pts[1];
    P1.z = 0.0f;
    MTH_tt_Vector3 P2 = pts[2];
    P2.z = 0.0f;
    MTH_tt_Vector3 P3 = pts[3];
    P3.z = 0.0f;

    MTH_tt_Vector3 e;
    fn_80010CE0(&e, &P1, &P0);
    fn_80033584(&e, &e);
    MTH_tt_Vector3 q0;
    MTH_tt_Vector3 q1;
    MTH_Vec3AddScale(&q0, &P0, &e, -bind->f34[1]);
    MTH_Vec3AddScale(&q1, &P1, &e, bind->f34[1]);

    MTH_tt_Vector3 e2;
    fn_80010CE0(&e2, &P2, &P3);
    fn_80033584(&e2, &e2);
    MTH_tt_Vector3 q2;
    MTH_tt_Vector3 q3;
    MTH_Vec3AddScale(&q3, &P3, &e2, -bind->f34[3]);
    MTH_Vec3AddScale(&q2, &P2, &e2, bind->f34[3]);
    if (MTH_u32_InsideQuad2D(V2(&pt), V2(&q0), V2(&q1), V2(&q2), V2(&q3)) != 0) return 1;

    MTH_tt_Vector3 ma;
    MTH_tt_Vector3 mb;
    MTH_Vec3Add(&ma, &P3, &P0);
    fn_80015FD4(&ma, &ma, 0.5f);
    MTH_Vec3Add(&mb, &P2, &P1);
    fn_80015FD4(&mb, &mb, 0.5f);
    MTH_tt_Vector3 d;
    fn_80010CE0(&d, &ma, &mb);
    MTH_tt_Vector3 v;
    fn_80010CE0(&v, &pt, &mb);
    MTH_tt_Vector3 c;
    MTH_Vec3CrossProduct(&c, &d, &v);

    MTH_tt_Vector3 w;
    if (c.z >= -0.0000001f) {
        MTH_Vec3Add(&ma, &P1, &P0);
        fn_80015FD4(&ma, &ma, 0.5f);
        fn_80010CE0(&w, &ma, &pt);
        return PSVECMag(&w) <= bind->f34[1];
    }
    MTH_Vec3Add(&mb, &P2, &P3);
    fn_80015FD4(&mb, &mb, 0.5f);
    fn_80010CE0(&w, &mb, &pt);
    return PSVECMag(&w) <= bind->f34[3];
}

// ---- 0x801792E0 ----
// NONMATCHING: 97.3% register choice in the two loops
void SNF::GetProximity(unsigned long idx, ZON_tt_Area** out1, ZON_tt_Area** out2) {
    ZON_tt_Area* res[2] = {0, 0};
    if (*(unsigned long*)((char*)this + 0x20) & 1) {
        char* table = lbl_804B2A28 + idx * 0x18;
        for (unsigned long j = 0; j < 2; j++) {
            char* e = table + j * 0xc;
            if (*(SNF**)e == this) res[j] = zon->pt_GetArea((unsigned long)*(unsigned short*)(e + 0xa), idx);
        }
    } else {
        char* s = (char*)this + 0x90 * idx;
        void* ref = *(void**)(s + 0x54);
        ZON_ASlot_SNDFxBind* bind = *(ZON_ASlot_SNDFxBind**)(*(char**)((char*)ref + 8));
        MTH_tt_Vector3 v[2];
        ViD_tt_RayCast ray;
        if (b_CalcProximityTestPoint(bind, &v[0], &v[1]) != 0) {
            for (unsigned long k = 0; k < 2; k++) {
                if (b_GeometryHitTest(&v[k], &ray) != 0) {
                    unsigned long mat = zon->x30->GMatID(idx, ray.a30, ray.a34);
                    res[k] = zon->pt_GetArea((unsigned short)mat, idx);
                }
            }
        }
    }
    *out1 = res[0];
    *out2 = res[1];
}

// ---- 0x80179430 ----
// NONMATCHING: 75.3% copy style and bind-type temporaries
long SNF::b_CalcProximityTestPoint(ZON_ASlot_SNDFxBind* bind, MTH_tt_Vector3* outA, MTH_tt_Vector3* outB) {
    if (zon == 0) return 0;
    if (zon->x30 == 0) return 0;
    if (bind == 0) return 0;
    if (bind->n10 == 0) return 0;
    MTH_tt_Vector3* pts = bind->pts14;
    MTH_tt_Vector3 a;
    MTH_tt_Vector3 b;
    unsigned long type = bind->type8;
    if (type == 2) {
        MTH_tt_Vector3 e1, e2, n, m, e3, n2, m2, p0, p1, q0, q1;
        fn_80010CE0(&e1, &pts[1], &pts[0]);
        fn_80033584(&e1, &e1);
        fn_80010CE0(&e2, &pts[3], &pts[1]);
        fn_80033584(&e2, &e2);
        MTH_Vec3CrossProduct(&n, &e1, &e2);
        fn_80033584(&n, &n);
        MTH_Vec3CrossProduct(&m, &e1, &n);
        MTH_Vec3AddScale(&p0, &pts[0], &m, bind->f34[0]);
        MTH_Vec3AddScale(&p1, &pts[1], &m, bind->f34[1]);
        MTH_Vec3Add(&a, &p0, &p1);
        fn_80015FD4(&a, &a, 0.5f);
        fn_80010CE0(&e3, &pts[3], &pts[2]);
        fn_80033584(&e3, &e3);
        MTH_Vec3CrossProduct(&n2, &e3, &e2);
        fn_80033584(&n2, &n2);
        MTH_Vec3CrossProduct(&m2, &e3, &n2);
        MTH_Vec3AddScale(&q0, &pts[2], &m2, -bind->f34[2]);
        MTH_Vec3AddScale(&q1, &pts[3], &m2, -bind->f34[3]);
        MTH_Vec3Add(&b, &q0, &q1);
        fn_80015FD4(&b, &b, 0.5f);
    } else if (type == 3) {
        MTH_tt_Vector3 e1, e2, n, m, e3, n2, m2, p0, p1, q0, q1;
        fn_80010CE0(&e1, &pts[0], &pts[1]);
        fn_80033584(&e1, &e1);
        fn_80010CE0(&e2, &pts[3], &pts[0]);
        fn_80033584(&e2, &e2);
        MTH_Vec3CrossProduct(&n, &e1, &e2);
        fn_80033584(&n, &n);
        MTH_Vec3CrossProduct(&m, &e1, &n);
        MTH_Vec3AddScale(&p0, &pts[0], &m, bind->f34[1]);
        MTH_Vec3AddScale(&p1, &pts[1], &m, bind->f34[1]);
        MTH_Vec3Add(&a, &p0, &p1);
        fn_80015FD4(&a, &a, 0.5f);
        fn_80010CE0(&e3, &pts[3], &pts[2]);
        fn_80033584(&e3, &e3);
        MTH_Vec3CrossProduct(&n2, &e3, &e2);
        fn_80033584(&n2, &n2);
        MTH_Vec3CrossProduct(&m2, &e3, &n2);
        MTH_Vec3AddScale(&q0, &pts[2], &m2, -bind->f34[3]);
        MTH_Vec3AddScale(&q1, &pts[3], &m2, -bind->f34[3]);
        MTH_Vec3Add(&b, &q0, &q1);
        fn_80015FD4(&b, &b, 0.5f);
    } else if (type == 5) {
        MTH_M_VecCopy(&a, &pts[2]);
        MTH_M_VecCopy(&b, &pts[3]);
    } else if (type == 0) {
        MTH_M_VecCopy(&a, &pts[0]);
        MTH_M_VecCopy(&b, &pts[1]);
    } else if (type == 4) {
        MTH_tt_Vector3 e, g, n1, n2, bis, nb;
        fn_80010CE0(&e, &pts[1], &pts[0]);
        fn_80033584(&e, &e);
        fn_80010CE0(&g, &pts[0], &pts[bind->n10 - 1]);
        fn_80033584(&g, &g);
        MTH_Vec3CrossProduct(&n1, &lbl_80424200, &e);
        fn_80033584(&n1, &n1);
        MTH_Vec3CrossProduct(&n2, &lbl_80424200, &g);
        fn_80033584(&n2, &n2);
        MTH_Vec3Add(&bis, &n1, &n2);
        fn_80033584(&bis, &bis);
        fn_80015FD4(&bis, &bis, -bind->f34[1]);
        fn_80015FD4(&nb, &bis, -1.0f);
        MTH_Vec3Add(&a, &bis, &pts[0]);
        MTH_Vec3Add(&b, &nb, &pts[0]);
    } else {
        return 0;
    }
    MTH_M_VecCopy(outA, &a);
    MTH_M_VecCopy(outB, &b);
    return 1;
}

// ---- 0x80179980 ----
// NONMATCHING: 89.8% virtual-call argument setup
long SNF::b_GeometryHitTest(MTH_tt_Vector3* p, ViD_tt_RayCast* ray) {
    MTH_tt_TrMatrix* m = fn_80128430(zon);
    MTH_tt_Vector3 pt;
    MTH_TrMatrixVec3Transform(&pt, m, p);
    MTH_Vec3Add(&pt, &pt, &m->t);
    ((ViD*)lbl_8054DD84)->InitRayCast(ray, 0, (MTH_tt_Vector3*)((char*)this + 0x150), 1);
    typedef long (*RayFn)(SNF*, MTH_tt_Vector3*, MTH_tt_Vector3*, ViD_tt_RayCast*);
    void** vt = *(void***)this;
    RayFn fn = (RayFn)(*(void**)((char*)vt + 0x78));
    long hit = fn(this, &pt, (MTH_tt_Vector3*)((char*)this + 0x15c), ray);
    fn_8006C02C(lbl_8054DD84);
    return hit;
}

// ---- 0x80179A24 ----
// NONMATCHING: 69.7% edge and vertex loops scheduled differently, logic verified
long SNF::b_PointInPerimeter(MTH_tt_Vector3* p, ZON_ASlot_SNDFxBind* bind) {
    if (bind->n10 > 2) {
        unsigned long cnt = cnt1c4[cur1b8];
        memset(f1cc[cur1b8], 0, cnt * 4);
        memset(u1d4[cur1b8], 0, cnt * 4);
    }
    MTH_tt_Vector3 pt;
    MTH_M_VecCopy(&pt, p);
    SNF_Node* node = (SNF_Node*)bind->tree60;
    for (;;) {
        unsigned long side = (node->kid[0] == 0) ? 1 : 0;
        SNF_Node* child = node->kid[side];
        if (child == 0) break;
        pt.z = 0.5f * (child->box.f[5] + child->box.f[8]);
        if (MTH_b_PointInBox(&child->box, &pt) != 0) {
            node = child;
            continue;
        }
        SNF_Node* other = node->kid[1 - side];
        if (other == 0) break;
        node = other;
    }
    if (node->x2c == 0) return 0;

    unsigned long cur = cur1b8;
    u1d4[cur][0] = (unsigned long)-1;
    float mx = bind->f34[1] >= bind->f34[3] ? bind->f34[1] : bind->f34[3];
    float r2 = mx * mx;
    unsigned short* tbl = node->x2c;
    unsigned long count = tbl[0];
    unsigned long n = bind->n10;
    MTH_tt_Vector3* pts = bind->pts14;

    for (unsigned long k = 0; k < count; k++) {
        unsigned long j = tbl[k + 1];
        unsigned long j2 = (j + 1) % n;
        MTH_tt_Vector3 e;
        fn_80010CE0(&e, &pts[j], &pts[j2]);
        e.z = 0.0f;
        fn_80033584(&e, &e);
        MTH_tt_Vector3 w;
        fn_80010CE0(&w, &pts[j], p);
        w.z = 0.0f;
        MTH_tt_Vector3 c;
        MTH_Vec3CrossProduct(&c, &w, &e);
        float d2 = fn_8001B77C(&c);
        if (d2 > r2) continue;
        float t = GetAxisProgression(p, &pts[j], &pts[j2]);
        if (0.0f <= t && t <= 1.0f) {
            u1d4[cur][0] = 1;
            u1d4[cur][1] = k;
            b1bc[cur] = (unsigned long)node;
            return 1;
        }
    }

    float m = bind->f34[1] >= bind->f34[3] ? bind->f34[1] : bind->f34[3];
    for (unsigned long k = 0; k < count; k++) {
        unsigned long j = tbl[k + 1];
        if (MTH_f32_Vec2Distance(V2(p), V2(&pts[j])) <= m) {
            u1d4[cur][0] = 2;
            u1d4[cur][1] = k;
            b1bc[cur] = (unsigned long)node;
            return 1;
        }
        unsigned long j2 = (j + 1) % n;
        if (MTH_f32_Vec2Distance(V2(p), V2(&pts[j2])) <= m) {
            u1d4[cur][0] = 2;
            u1d4[cur][1] = k;
            b1bc[cur] = (unsigned long)node;
            return 1;
        }
    }
    return 0;
}

// ---- 0x80179E1C ----
float MTH_f32_Vec2Distance(const MTH_tt_Vector2* a, const MTH_tt_Vector2* b) {
    register float d2;
    register float t0, t2;
    register const MTH_tt_Vector2* pa = a;
    register const MTH_tt_Vector2* pb = b;
    asm {
        psq_l t0, 0(pa), 0, 0
        psq_l t2, 0(pb), 0, 0
        ps_sub t0, t0, t2
        ps_mul t0, t0, t0
        ps_sum0 d2, t0, t2, t0
    }
    if (d2 > 0.0f) {
        float r = fn_80032FAC(d2);
        return d2 * r;
    }
    return 0.0f;
}

// ---- 0x80179E78 ----
// NONMATCHING: 76.1% call order matches; extra register saves and vertex-slot reloads differ
float MTH_f32_Vec3Angle(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, const MTH_tt_Vector3* c);
float SNF::GetPerimeterProgression(ZON_ASlot_SNDFxBind* bind) {
    unsigned long cur = cur1b8;
    SNF_Node* node = (SNF_Node*)b1bc[cur];
    unsigned long* u = u1d4[cur];
    MTH_tt_Vector3 pt;
    MTH_M_VecCopy(&pt, &pos168);
    pt.z = 0.0f;
    unsigned short* tbl = node->x2c;
    MTH_tt_Vector3* pts = bind->pts14;
    unsigned long n = bind->n10;
    float f29 = 0.0f;

    if (u[0] == 1) {
        float mx = (float)__fsel(bind->f34[1] - bind->f34[3], bind->f34[1], bind->f34[3]);
        float r2 = mx * mx;
        float bestD2 = 0.0f;
        float bestCz = 0.0f;
        float bestT = 0.0f;
        unsigned long bestJ = (unsigned long)-1;
        for (unsigned long k = u[1]; k < tbl[0]; k++) {
            unsigned long j = tbl[k + 1];
            unsigned long j2 = (j + 1) % n;
            MTH_tt_Vector3 e;
            fn_80010CE0(&e, &pts[j], &pts[j2]);
            e.z = 0.0f;
            fn_80033584(&e, &e);
            MTH_tt_Vector3 w;
            fn_80010CE0(&w, &pts[j], &pt);
            w.z = 0.0f;
            MTH_tt_Vector3 c;
            MTH_Vec3CrossProduct(&c, &w, &e);
            float d2 = fn_8001B77C(&c);
            if (d2 > r2) continue;
            float t = GetAxisProgression(&pt, &pts[j], &pts[j2]);
            if (0.0f <= t && t <= 1.0f) {
                if (bestJ == (unsigned long)-1) {
                    bestD2 = d2;
                    bestCz = c.z;
                    bestT = t;
                    bestJ = j;
                } else if (d2 < bestD2) {
                    bestD2 = d2;
                    bestCz = c.z;
                    bestT = t;
                    bestJ = j;
                }
            }
        }
        float dist = 0.0f;
        if (bestD2 > 0.0f) dist = bestD2 * fn_80032FAC(bestD2);
        float f27;
        float f28;
        if (bestCz > 0.0f) {
            f27 = bind->f34[2];
            f28 = bind->f34[3];
        } else {
            f27 = bind->f34[0];
            f28 = bind->f34[1];
        }
        unsigned long jn = (bestJ + 1) % n;
        MTH_tt_Vector3 wa;
        fn_80010CE0(&wa, &pt, &pts[bestJ]);
        MTH_tt_Vector3 wb;
        fn_80010CE0(&wb, &pts[jn], &pts[bestJ]);
        if (MTH_Vec2CrossProduct(V2(&wa), V2(&wb)) > 0.0f) {
            if (dist > f28) {
            } else if (dist < f27) {
                f29 = 0.5f;
            } else {
                f29 = (f28 - dist) / (2.0f * (f28 - f27));
                MTH_tt_Vector3 p8c;
                MTH_Vec3AddScale(&p8c, &pts[bestJ], &wb, bestT);
                MTH_tt_Vector3 n80;
                MTH_Vec3CrossProduct(&n80, &lbl_80424200, &wb);
                fn_80033584(&n80, &n80);
                fn_80015FD4(&n80, &n80, f27);
                fn_80010CE0(&p8c, &p8c, &n80);
                MTH_tt_TrMatrix* m = fn_80128430(zon);
                MTH_tt_Vector3* slot = (MTH_tt_Vector3*)((char*)this + cur * 0x90 + 0x9c);
                MTH_TrMatrixVec3Transform(slot, m, &p8c);
                MTH_Vec3Add(slot, slot, &m->t);
            }
        } else {
            if (dist > f28) {
                f29 = 1.0f;
            } else if (dist < f27) {
                f29 = 0.5f;
            } else {
                f29 = ((f28 + dist) - 2.0f * f27) / (2.0f * (f28 - f27));
                MTH_tt_Vector3 p74;
                MTH_Vec3AddScale(&p74, &pts[bestJ], &wb, bestT);
                MTH_tt_Vector3 n68;
                MTH_Vec3CrossProduct(&n68, &lbl_80424200, &wb);
                fn_80033584(&n68, &n68);
                fn_80015FD4(&n68, &n68, f27);
                MTH_Vec3Add(&p74, &p74, &n68);
                MTH_tt_TrMatrix* m = fn_80128430(zon);
                MTH_tt_Vector3* slot = (MTH_tt_Vector3*)((char*)this + cur * 0x90 + 0x90);
                MTH_TrMatrixVec3Transform(slot, m, &p74);
                MTH_Vec3Add(slot, slot, &m->t);
            }
        }
        if ((*(unsigned long*)((char*)bind + 0xc) & 1) != 0) {
            MTH_tt_Vector3 p44;
            MTH_M_VecCopy(&p44, &pos184);
            MTH_tt_TrMatrix inv;
            MTH_TrMatrixInvert(&inv, fn_80128430(zon));
            MTH_tt_Vector3 p50;
            MTH_TrMatrixVec3Transform(&p50, &inv, &p44);
            p50.z = 0.0f;
            MTH_tt_Vector3 p5c;
            MTH_Vec3CrossProduct(&p5c, &lbl_80424200, &wb);
            p5c.z = 0.0f;
            *(float*)((char*)this + cur * 0x90 + 0x5c) = 57.29578f * MTH_f32_Vec3Angle(&p50, &p5c, &lbl_80424200);
        }
    } else {
        float mx = (bind->f34[1] >= bind->f34[3]) ? bind->f34[1] : bind->f34[3];
        float bestD = 0.0f;
        unsigned long bestJ = (unsigned long)-1;
        for (unsigned long k = u[1]; k < tbl[0]; k++) {
            unsigned long j = tbl[k + 1];
            float d = MTH_f32_Vec2Distance(V2(&pt), V2(&pts[j]));
            if (d <= mx) {
                if (bestJ == (unsigned long)-1) {
                    bestD = d;
                    bestJ = j;
                } else if (d < bestD) {
                    bestJ = j;
                    bestD = d;
                }
            }
            unsigned long j2 = (j + 1) % n;
            float d2 = MTH_f32_Vec2Distance(V2(&pt), V2(&pts[j2]));
            if (d2 <= mx) {
                if (bestJ == (unsigned long)-1) {
                    bestD = d2;
                    bestJ = j2;
                } else if (d2 < bestD) {
                    bestJ = j2;
                    bestD = d2;
                }
            }
        }
        MTH_tt_Vector3 wa;
        fn_80010CE0(&wa, &pt, &pts[bestJ]);
        wa.z = 0.0f;
        fn_80033584(&wa, &wa);
        unsigned long jn = (bestJ + 1) % n;
        unsigned long jp = (bestJ + n - 1) % n;
        MTH_tt_Vector3 wb;
        fn_80010CE0(&wb, &pts[jn], &pts[jp]);
        wb.z = 0.0f;
        fn_80033584(&wb, &wb);
        unsigned long r28 = 0;
        f29 = 0.0f;
        if (MTH_Vec2CrossProduct(V2(&wa), V2(&wb)) > 0.0f) {
            if (bestD > bind->f34[3]) {
            } else if (bestD < bind->f34[2]) {
                f29 = 0.5f;
            } else {
                f29 = (bind->f34[3] - bestD) / (2.0f * (bind->f34[3] - bind->f34[2]));
                MTH_tt_Vector3 p38;
                MTH_Vec3AddScale(&p38, &pts[bestJ], &wa, bind->f34[2]);
                MTH_tt_TrMatrix* m = fn_80128430(zon);
                MTH_tt_Vector3* slot = (MTH_tt_Vector3*)((char*)this + cur * 0x90 + 0x9c);
                MTH_TrMatrixVec3Transform(slot, m, &p38);
                MTH_Vec3Add(slot, slot, &m->t);
            }
        } else {
            r28 = 1;
            if (bestD > bind->f34[1]) {
                f29 = 1.0f;
            } else if (bestD < bind->f34[0]) {
                f29 = 0.5f;
            } else {
                f29 = ((bind->f34[1] + bestD) - 2.0f * bind->f34[0]) / (2.0f * (bind->f34[1] - bind->f34[0]));
                MTH_tt_Vector3 p2c;
                MTH_Vec3AddScale(&p2c, &pts[bestJ], &wa, bind->f34[0]);
                MTH_tt_TrMatrix* m = fn_80128430(zon);
                MTH_tt_Vector3* slot = (MTH_tt_Vector3*)((char*)this + cur * 0x90 + 0x90);
                MTH_TrMatrixVec3Transform(slot, m, &p2c);
                MTH_Vec3Add(slot, slot, &m->t);
            }
        }
        if ((*(unsigned long*)((char*)bind + 0xc) & 1) != 0) {
            MTH_tt_Vector3 p8;
            MTH_M_VecCopy(&p8, &pos184);
            MTH_tt_TrMatrix inv;
            MTH_TrMatrixInvert(&inv, fn_80128430(zon));
            MTH_tt_Vector3 p14;
            MTH_TrMatrixVec3Transform(&p14, &inv, &p8);
            p14.z = 0.0f;
            MTH_tt_Vector3 wa2;
            fn_80010CE0(&wa2, &pt, &pts[bestJ]);
            MTH_tt_Vector3 p20;
            if (r28 != 0) {
                p20.x = -wa2.x;
                p20.y = -wa2.y;
            } else {
                p20.x = wa2.x;
                p20.y = wa2.y;
            }
            p20.z = 0.0f;
            *(float*)((char*)this + cur * 0x90 + 0x5c) = (57.29578f * MTH_f32_Vec3Angle(&p14, &p20, &lbl_80424200)) + -180.0f;
        }
    }
    *(float*)((char*)this + cur * 0x90 + 0x38) = f29;
    return f29;
}

// ---- 0x8017A740 ----
float MTH_Vec2CrossProduct(const MTH_tt_Vector2* a, const MTH_tt_Vector2* b) {
    register float r;
    register float t0, t1, t2;
    register const MTH_tt_Vector2* pa = a;
    register const MTH_tt_Vector2* pb = b;
    asm {
        psq_l t0, 0(pa), 0, 0
        psq_l t1, 0(pb), 0, 0
        ps_muls1 t2, t0, t1
        ps_muls1 t1, t1, t0
        fsubs r, t2, t1
    }
    return r;
}

// ---- 0x8017A758 ----
// NONMATCHING: 86.3% cross and dot temporaries
long SNF::b_PointInzCylinder(MTH_tt_Vector3* p, ZON_ASlot_SNDFxBind* bind) {
    MTH_tt_Vector3* pts = bind->pts14;
    MTH_tt_Vector3 axis;
    fn_80010CE0(&axis, &pts[1], &pts[0]);
    fn_80033584(&axis, &axis);
    MTH_tt_Vector3 v;
    fn_80010CE0(&v, p, &pts[0]);
    MTH_tt_Vector3 c;
    MTH_Vec3CrossProduct(&c, &v, &axis);
    float d2 = fn_8001B77C(&c);
    float r = bind->f34[0];
    if (d2 >= r * r) return 0;
    float t = GetAxisProgression(p, &pts[0], &pts[1]);
    if (t <= 0.0f) return 0;
    return t < 1.0f;
}

// ---- 0x8017A840 ----
extern "C" float fn_8017A840(SNF* self, ZON_ASlot_SNDFxBind* bind) {
    MTH_tt_Vector3* pts = bind->pts14;
    float t = self->GetAxisProgression(&self->pos168, &pts[0], &pts[1]);
    SLib_Clamp<float>(t, 0.0f, 1.0f);
    self->LocalToGlobal((MTH_tt_Vector3*)((char*)self + self->cur1b8 * 0x90 + 0x90), &bind->pts14[0]);
    self->LocalToGlobal((MTH_tt_Vector3*)((char*)self + self->cur1b8 * 0x90 + 0x9c), &bind->pts14[1]);
    *(float*)((char*)self + self->cur1b8 * 0x90 + 0x38) = t;
    return t;
}

// ---- 0x8017A8EC ----
// NONMATCHING: 82.2% stack layout of the Assert varargs
void SNF::Global_RegisterActiveBind(unsigned long idx) {
    char* slot = (char*)this + idx * 0x90;
    unsigned long* ref = *(unsigned long**)(slot + 0x54);
    unsigned long id = ref != 0 ? *ref : (unsigned long)-1;
    SNF* cur = (SNF*)lbl_8054DE88[idx];
    unsigned long other = 0;
    if (cur != 0 && *(void**)((char*)cur + idx * 0x90 + 0x54) != 0) {
        other = **(unsigned long**)((char*)cur + idx * 0x90 + 0x54);
    }
    unsigned long ok = (cur == 0 || cur == this);
    Assert(ok, "[SNF]ERR1004: 2 global binds are overlapping on ID%d : $k%x bind %s (UID %d) and $k%x bind %s (UID %d) !\n",
           idx, 0UL, 0UL, other, 0UL, 0UL, id);
    lbl_8054DE88[idx] = this;
}

// ---- 0x8017A9C4 ----
void SNF::Global_UnregisterActiveBind(unsigned long idx) {
    if (lbl_8054DE88[idx] == this) lbl_8054DE88[idx] = 0;
}

// ---- 0x8017A9E4 ----
void SNF::ClearCurrentResult(unsigned long k) {
    char* slot = (char*)this + k * 0x90;
    *(float*)(slot + 0x38) = 0.0f;
    *(float*)(slot + 0x5c) = 0.0f;
    *(unsigned long*)(slot + 0x68) = 0;
    *(unsigned long*)(slot + 0x6c) = 0;
    *(unsigned long*)(slot + 0x60) = 0;
    *(unsigned long*)(slot + 0x64) = 0;
    memset(slot + 0x70, 0, 0x20);
}


// ---- 0x8017AA1C ----
// NONMATCHING: 84.6% logic follows the asm; stack and register layout of the search loop differ
// static: the instance arrives in r3 (no this pointer)
struct SNF_Rec { void* p; long a; unsigned long b; unsigned long c; };          // lookup record (count at +0xC)
struct SNF_Ent { void* p; long idx; unsigned long mat; unsigned long cnt; };     // 16-byte result on the stack
struct SNF_Tab { char* base; unsigned long stride; char p8[4]; unsigned long count; };   // table: base, stride, count (+0xC)
extern "C" void* fn_80025A9C(void* tbl, void* key, long create);
extern "C" void fn_80025B18(void* tbl, void* key, void* ent);
extern "C" void fn_80025C5C(void* tbl, void* key);
extern SNF_Tab lbl_804B2A84;
extern char lbl_804B2AAC[0x1C];
extern unsigned long lbl_8054D180;
extern unsigned long lbl_8054D184;
template unsigned long SLib_Blend<unsigned long>(unsigned long a, unsigned long b, float t);

unsigned long SNF::Occluder_u_GetFrequencyFromGlobalPosition(const SLib_instance* inst) {
    unsigned long var27 = 0;
    SNF_Ent ent;
    ent.p = 0;
    ent.idx = -1;
    ent.mat = (unsigned long)-1;
    ent.cnt = lbl_8054D184;
    SNF_Rec* found = (SNF_Rec*)fn_80025A9C(lbl_804B2AAC, (void*)inst, 0);
    if (found != 0 && found->c != 0) {
        if (fn_80025A9C(&lbl_804B2A84, found->p, 0) != 0) {
            ent.p = found->p;
            ent.idx = found->a;
            ent.mat = found->b;
            ent.cnt = found->c;
        } else {
            fn_80025C5C(lbl_804B2AAC, (void*)inst);
        }
    }
    if (ent.p == 0) {
        long var26 = 1;
        MTH_tt_Vector3 sp14;
        fn_80017540(&sp14, 0.0f, 0.0f, -500.0f);
        MTH_tt_Vector3 sp8;
        fn_80033584(&sp8, &sp14);
        MTH_tt_Vector3 sp20;
        fn_80017540(&sp20, 0.0f, 0.0f, 0.0f);
        for (unsigned long i = 0; i < lbl_804B2A84.count; i++) {
            SNF* e = *(SNF**)(lbl_804B2A84.base + i * lbl_804B2A84.stride);
            unsigned long fl = *(unsigned long*)((char*)e + 0x20);
            long var21;
            if (fl & 4) {
                var21 = 0;
            } else if (fl & 8) {
                var21 = 1;
            } else {
                continue;
            }
            char* slot = (char*)e + var21 * 0x90;
            if (*(unsigned long*)(slot + 0x3c) != (unsigned long)inst && *(unsigned long*)(slot + 0x40) != (unsigned long)inst) {
                ViD_tt_RayCast ray;
                ((ViD*)lbl_8054DD84)->InitRayCast(&ray, 0, &sp14, 1);
                typedef long (*OccFn)(SNF*, MTH_tt_Vector3*, MTH_tt_Vector3*, ViD_tt_RayCast*);
                void** vt = *(void***)e;
                OccFn vf = (OccFn)(vt[0x78 / 4]);
                long hit = vf(e, (MTH_tt_Vector3*)((char*)inst + 0xd8), &sp8, &ray);
                fn_8006C02C(lbl_8054DD84);
                if (hit != 0 && (var26 != 0 || ray.hit.z >= sp20.z)) {
                    ent.p = e;
                    var26 = 0;
                    ent.idx = var21;
                    ent.mat = e->zon->x30->GMatID(var21, ray.a30, ray.a34);
                    MTH_M_VecCopy(&sp20, &ray.hit);
                }
                continue;
            }
            ent.p = e;
            ent.idx = var21;
            unsigned short t = *(unsigned short*)(slot + 0x4c);
            if (t == 1) {
                ent.mat = *(unsigned short*)(slot + 0x4e);
            } else if (*(unsigned long*)(slot + 0x3c) == (unsigned long)inst) {
                ent.mat = **(unsigned long**)(slot + 0x44);
            } else {
                ent.mat = **(unsigned long**)(slot + 0x48);
            }
            break;
        }
    }
    if (ent.p != 0) {
        char* slot = (char*)ent.p + ent.idx * 0x90;
        unsigned short t = *(unsigned short*)(slot + 0x4c);
        if (t != 0 && ent.mat != (unsigned long)*(unsigned short*)(slot + 0x4e)) {
            if (t == 1) {
                var27 = lbl_8054D180;
            } else if (t == 2) {
                unsigned long* p44 = *(unsigned long**)(slot + 0x44);
                if (p44 != 0 && ent.mat == *p44) {
                    var27 = SLib_Blend<unsigned long>(lbl_8054D180, 0x4E20UL, 1.0f - *(float*)(slot + 0x38));
                } else {
                    unsigned long* p48 = *(unsigned long**)(slot + 0x48);
                    if (p48 != 0 && ent.mat == *p48) {
                        var27 = SLib_Blend<unsigned long>(lbl_8054D180, 0x4E20UL, *(float*)(slot + 0x38));
                    } else {
                        var27 = lbl_8054D180;
                    }
                }
            } else if (t == 3) {
                unsigned long* p44 = *(unsigned long**)(slot + 0x44);
                if (p44 != 0 && ent.mat == *p44) {
                    var27 = SLib_Blend<unsigned long>(lbl_8054D180, 0x4E20UL, 1.0f - *(float*)(slot + 0x38));
                } else {
                    unsigned long* p48 = *(unsigned long**)(slot + 0x48);
                    if (p48 != 0 && ent.mat == *p48) {
                        var27 = SLib_Blend<unsigned long>(lbl_8054D180, 0x4E20UL, *(float*)(slot + 0x38));
                    } else {
                        var27 = lbl_8054D180;
                    }
                }
            }
        }
    }
    fn_80025B18(lbl_804B2AAC, (void*)inst, &ent);
    return var27;
}
