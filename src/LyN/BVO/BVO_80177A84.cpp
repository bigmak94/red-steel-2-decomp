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
struct K3D_geometric { unsigned long GMatID(unsigned long, unsigned long, unsigned long); };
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
    unsigned long Occluder_u_GetFrequencyFromGlobalPosition(const SLib_instance* inst);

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
// NONMATCHING: 49.0% vector copies done with lwz/stw, logic verified
long SNF::b_PointInOccluderDoor(MTH_tt_Vector3* p, ZON_ASlot_SNDFxBind* bind) {
    MTH_tt_Vector3 pt = {p->x, p->y, 0.0f};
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
// NONMATCHING: 59.1% target uses paired-single ps_ ops
float MTH_f32_Vec2Distance(const MTH_tt_Vector2* a, const MTH_tt_Vector2* b) {
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float d2 = dx * dx + dy * dy;
    if (d2 > 0.0f) {
        float r = fn_80032FAC(d2);
        return d2 * r;
    }
    return 0.0f;
}

// ---- 0x8017A740 ----
// NONMATCHING: 33.3% target uses paired-single ps_muls1
float MTH_Vec2CrossProduct(const MTH_tt_Vector2* a, const MTH_tt_Vector2* b) {
    return a->x * b->y - a->y * b->x;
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
// NONMATCHING: 76.6% extra stack temp for the clamp argument
extern "C" float fn_8017A840(SNF* self, ZON_ASlot_SNDFxBind* bind) {
    MTH_tt_Vector3* pts = bind->pts14;
    float t = self->GetAxisProgression(&self->pos168, &pts[0], &pts[1]);
    SLib_Clamp<float>(t, 0.0f, 1.0f);
    unsigned long cur = self->cur1b8;
    self->LocalToGlobal((MTH_tt_Vector3*)((char*)self + cur * 0x90 + 0x90), &pts[0]);
    self->LocalToGlobal((MTH_tt_Vector3*)((char*)self + cur * 0x90 + 0x9c), &pts[1]);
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


// Not written yet (packet D0340): GetDoorProgression 0x80177DB4, GetPerimeterProgression 0x80179E78,
// Occluder_u_GetFrequencyFromGlobalPosition 0x8017AA1C (large, use the bind tree and the ray/zone helpers).
