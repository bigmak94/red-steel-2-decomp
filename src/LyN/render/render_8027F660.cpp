// Render K3D camera (0x8027FB2C-0x80280260): the K3D_Camera projection/visibility code and the K3D renderer
// parameter setters (cartoon, Wii glow/params, shadow, colours, VG flags and the VG reference matrix).
#include "LyN/lyn.h"

struct MTH_tt_TrMatrix;

struct K3D_tt_WiiGlow { unsigned long f00; unsigned long f04; float f08; float f0c; };
// GZone: an oriented box, centre at +0x1C and three half-axis end points at +0x28, +0x34, +0x40
struct K3D_tt_GZone { char p00[0x1C]; MTH_tt_Vector3 center; MTH_tt_Vector3 e0; MTH_tt_Vector3 e1; MTH_tt_Vector3 e2; };
struct GZ_TabA { float v[8][3]; };          // lbl_8042CC58: the 8 corner signs of the box
struct GZ_TabB { unsigned long t[12][3]; }; // lbl_8042CCB8: the 12 triangles (corner indices)
struct K3D_tt_WiiParams { unsigned long f00; };
struct K3D_tt_CartoonParams { unsigned long a00[5]; float f14; char p18[0x18]; unsigned long f30; };
class K3D_VisualInstance { public: void ForceUseFirstRLI(); char p00[0x14]; unsigned long flags14; };
class K3D_BasicCamera { public: bool b_IsPerspective() const; };
class K3D_S { public: void CreateCartoonTexture(unsigned short n, float* a, unsigned long* b, unsigned long c, unsigned long d, unsigned char e); };

class K3D_Camera {
  public:
    K3D_Camera();
    void SetNearAndFarPlane(float nearP, float farP);
    unsigned char u8_ComputeVisibilityLODVP(MTH_tt_Vector3* a, MTH_tt_Vector3* b, const MTH_tt_TrMatrix* c,
                                            const MTH_tt_Matrix44* d, float s);
    float f32_ComputeVisibilityDistance(MTH_tt_Vector3* a, MTH_tt_Vector3* b, const MTH_tt_TrMatrix* c);
    void UpdateParams();
    char p000[0x10c];
    float projX;        // 0x10C
    float projY;        // 0x110
    float projY2;       // 0x114 (projY or projX, see UpdateParams)
    float nearPlane;    // 0x118
    float farPlane;     // 0x11C
};

// the K3D renderer (global lbl_8054E178); only the fields this file touches
class K3D {
  public:
    void SetDefaultColorAmbiant(unsigned long c);
    void SetDefaultColorAmbiant2(unsigned long c);
    void VGFlagsOr(unsigned long f);
    void DrawInitForSprites(K3D_VisualInstance* vi);
    void SetWiiGlowParams(K3D_tt_WiiGlow* p);
    void SetWiiParams(K3D_tt_WiiParams* p);
    void SetCartoonParams(K3D_tt_CartoonParams* p);
    void SetSdwParams(float a, float b);
    int GZone_IntersectBox(K3D_tt_GZone* zone, MTH_tt_Vector3* start, MTH_tt_Vector3* delta,
                           MTH_tt_Vector3* outHit, MTH_tt_Vector3* outNormal, unsigned long flags);
    char p000[0x0A8];
    long cartoonOn;             // 0x0A8
    unsigned long cartoonCount; // 0x0AC
    float* cartoonB0;           // 0x0B0
    unsigned long* cartoonB4;   // 0x0B4
    float cartoonB8;            // 0x0B8
    char p0BC[0x08];
    unsigned long glowA;        // 0x0C4
    unsigned long glowB;        // 0x0C8
    float glowC;                // 0x0CC
    float glowD;                // 0x0D0
    float sdwA;                 // 0x0D4
    float sdwB;                 // 0x0D8
    unsigned long wiiParams;    // 0x0DC
    char p0E0[0x414 - 0x0E0];
    unsigned long f414;         // 0x414
    char p418[0x454 - 0x418];
    void* curMaterial;          // 0x454
    char p458[0x468 - 0x458];
    unsigned long colBack;      // 0x468
    unsigned long colAmb;       // 0x46C
    unsigned long colAmb2a;     // 0x470
    unsigned long colAmb2b;     // 0x474
    unsigned long colAmb2c;     // 0x478
    unsigned long colSHV;       // 0x47C
    unsigned long colObject;    // 0x480
    char p484[0x5C0 - 0x484];
    unsigned long screenW;      // 0x5C0
    unsigned long screenH;      // 0x5C4
    char p5C8[0x860 - 0x5C8];
    long f860;                  // 0x860
};

extern K3D* lbl_8054E178;               // the K3D renderer
extern unsigned long lbl_8054E0C8;      // VG flags
extern float lbl_8054E0CC;              // VG factor size
extern char mt_VGizmosRefMatrix[0x90];  // VG reference matrix
extern char lbl_804A807C[0x480];        // heap of the render buffers
extern char lbl_8042CC58[0x60];         // box corner signs
extern char lbl_8042CCB8[0x90];         // box triangles
extern float lbl_8054F158;              // FLT_MAX
extern float lbl_8054F270;              // 0.001

extern "C" void fn_802A26F0(void* o);
extern "C" float fn_802A2B3C(void* o);
extern "C" float fn_802A2B70(void* o);
extern "C" void fn_80010CE0(void* dst, const void* a, const void* b);   // dst = a - b
extern "C" void fn_800BAEF0(void* dst, const void* m);                  // dst transformed by matrix m
extern "C" float fn_8001B77C(const void* v);
extern "C" float PSVECMag(const void* v);
extern "C" long fn_8003BD54(const void* a, const void* b, unsigned long n);   // compare, 0 when equal
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" double tan(double x);
int INT_b_FullRayTriangle(MTH_tt_Vector3* origin, MTH_tt_Vector3* dir, MTH_tt_Vector3* v0, MTH_tt_Vector3* v1,
                          MTH_tt_Vector3* v2, float* t, MTH_tt_Vector3* point);
void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3AddScaleEqual(MTH_tt_Vector3* v, const MTH_tt_Vector3* a, float s);
void MTH_Vec3ProjSegmentOnSegment(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_8001594C(MTH_tt_Vector3* v);                 // zero the vector
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);   // out = in * s
extern "C" void fn_80033584(void* dst, const void* src);         // normalise src into dst
extern float f32_Sqrt(float x);

// ---- K3D::GZone_IntersectBox ----
// Segment start -> start+delta against an oriented box. Only a segment with exactly one end point inside the box
// counts (both-in or both-out returns 0). The 8 box corners are tested against the 12 triangles with a ray from
// start along delta; the closest hit nearer than the segment end wins. outHit = hit point pushed 0.001 along the
// face normal, outNormal = cross of the two triangle edges (sign and fn_80033584 semantics not verified).
// NONMATCHING: 77% logic decoded from asm; paired-single cross product sign and fn_80033584 semantics unverified, frame size differs
int K3D::GZone_IntersectBox(K3D_tt_GZone* zone, MTH_tt_Vector3* start, MTH_tt_Vector3* delta,
                            MTH_tt_Vector3* outHit, MTH_tt_Vector3* outNormal, unsigned long flags) {
    GZ_TabA sA = *(const GZ_TabA*)lbl_8042CC58;
    GZ_TabB sB = *(const GZ_TabB*)lbl_8042CCB8;
    MTH_tt_Vector3 endp, axis0, axis1, axis2, tmp, proj, corner[8], dirv, hitp, e01, e21, normal, hitOut;
    float tval;
    float deltaLen2 = fn_8001B77C(delta);
    MTH_Vec3Add(&endp, delta, start);
    fn_80010CE0(&axis0, &zone->e0, &zone->center);
    fn_80010CE0(&axis1, &zone->e1, &zone->center);
    fn_80010CE0(&axis2, &zone->e2, &zone->center);

    // inside test for the start point
    unsigned long startIn = 0;
    unsigned long endIn = 0;
    fn_80010CE0(&tmp, start, &zone->center);
    {
        float a0 = fn_8001B77C(&axis0);
        MTH_tt_Vector3 q0, q1, q2;
        MTH_Vec3ProjSegmentOnSegment(&q0, &tmp, &axis0);
        MTH_Vec3ProjSegmentOnSegment(&q1, &tmp, &axis1);
        MTH_Vec3ProjSegmentOnSegment(&q2, &tmp, &axis2);
        if (fn_8001B77C(&q0) < a0) {
            float a1 = fn_8001B77C(&axis1);
            if (fn_8001B77C(&q1) < a1) {
                float a2 = fn_8001B77C(&axis2);
                if (fn_8001B77C(&q2) < a2) {
                    startIn = 1;
                }
            }
        }
    }

    // inside test for the end point
    fn_80010CE0(&tmp, &endp, &zone->center);
    {
        float a0 = fn_8001B77C(&axis0);
        MTH_tt_Vector3 q0, q1, q2;
        MTH_Vec3ProjSegmentOnSegment(&q0, &tmp, &axis0);
        MTH_Vec3ProjSegmentOnSegment(&q1, &tmp, &axis1);
        MTH_Vec3ProjSegmentOnSegment(&q2, &tmp, &axis2);
        if (fn_8001B77C(&q0) < a0) {
            float a1 = fn_8001B77C(&axis1);
            if (fn_8001B77C(&q1) < a1) {
                float a2 = fn_8001B77C(&axis2);
                if (fn_8001B77C(&q2) < a2) {
                    endIn = 1;
                }
            }
        }
    }
    if (startIn == endIn) {
        return 0;
    }
    if (endIn != 0 && flags == 2) {
        return 0;
    }

    // the 8 corners of the box, world space
    for (int i = 0; i < 8; i++) {
        fn_8001594C(&corner[i]);
        MTH_Vec3AddScaleEqual(&corner[i], &axis0, sA.v[i][0]);
        MTH_Vec3AddScaleEqual(&corner[i], &axis1, sA.v[i][1]);
        MTH_Vec3AddScaleEqual(&corner[i], &axis2, sA.v[i][2]);
        MTH_Vec3Add(&corner[i], &corner[i], &zone->center);
    }

    float best = lbl_8054F158;
    float eps = lbl_8054F270;
    unsigned long hit = 0;
    for (int t = 0; t < 12; t++) {
        fn_80010CE0(&dirv, &endp, start);
        MTH_tt_Vector3* v0 = &corner[sB.t[t][0]];
        MTH_tt_Vector3* v1 = &corner[sB.t[t][1]];
        MTH_tt_Vector3* v2 = &corner[sB.t[t][2]];
        if (INT_b_FullRayTriangle(start, &dirv, v0, v1, v2, &tval, &hitp) != 0) {
            fn_80010CE0(&tmp, start, &hitp);
            float d2 = fn_8001B77C(&tmp);
            if (d2 < best && d2 < deltaLen2 - eps) {
                best = d2;
                hit = 1;
                MTH_M_VecCopy(&hitOut, &hitp);
                fn_80010CE0(&e01, v0, v1);
                fn_80010CE0(&e21, v2, v1);
                fn_80033584(&e01, &e01);
                fn_80033584(&e21, &e21);
                normal.x = e21.y * e01.z - e21.z * e01.y;
                normal.y = e21.z * e01.x - e21.x * e01.z;
                normal.z = e21.x * e01.y - e21.y * e01.x;
                fn_80033584(&e01, &normal);
                fn_80015FD4(&e01, &e01, eps);
                MTH_Vec3Add(&hitOut, &hitOut, &e01);
            }
        }
    }
    if (hit != 0) {
        MTH_M_VecCopy(outHit, &hitOut);
        MTH_M_VecCopy(outNormal, &normal);
        return 1;
    }
    return 0;
}

// ---- K3D_Camera ----
K3D_Camera::K3D_Camera() {
    fn_802A26F0(this);
    float t = tan(0.5f * fn_802A2B3C(this));
    float inv = 1.0f / (float)t;
    nearPlane = 0.05f;
    farPlane = 10000.0f;
    projX = inv;
    projY = inv;
}

// NONMATCHING: 92% max() is a branch here, the target uses fsel on a double 0.0
float K3D_Camera::f32_ComputeVisibilityDistance(MTH_tt_Vector3* a, MTH_tt_Vector3* b, const MTH_tt_TrMatrix* c) {
    MTH_tt_Vector3 t;
    fn_80010CE0(&t, (const char*)c + 0x80, (const char*)this + 0xBC);
    float d0 = PSVECMag(&t);
    fn_80010CE0(&t, b, a);
    fn_800BAEF0(&t, c);
    float d1 = PSVECMag(&t);
    float sc = fn_802A2B3C(this);
    float diff = d0 - d1;
    float m = diff > 0.0f ? diff : 0.0f;
    return m * sc;
}

// fn_8027FC58: the same visibility distance measure as above, on the other (unnamed) owner
// NONMATCHING: 87% max() is a branch here, the target uses fsel; the unnamed owner is not identified
extern "C" float fn_8027FC58(void* self, MTH_tt_Vector3* a1, const MTH_tt_TrMatrix* a2, const MTH_tt_Matrix44* a3, float s) {
    MTH_tt_Vector3 t;
    fn_80010CE0(&t, (const char*)a2 + 0x80, (const char*)a3 + 0x30);
    float d0 = PSVECMag(&t);
    fn_80010CE0(&t, a1, self);
    fn_800BAEF0(&t, a2);
    float d1 = PSVECMag(&t);
    float diff = d0 - d1;
    float m = (float)(diff >= 0.0f ? (double)diff : 0.0);
    return s * m;
}

// NONMATCHING: 89% register order of ratio/d0 and the final clamp (fsel) differ
unsigned char K3D_Camera::u8_ComputeVisibilityLODVP(MTH_tt_Vector3* a, MTH_tt_Vector3* b, const MTH_tt_TrMatrix* c,
                                                    const MTH_tt_Matrix44* d, float s) {
    MTH_tt_Vector3 t;
    float ratio;
    fn_80010CE0(&t, (const char*)b + 0x80, (const char*)c + 0x30);
    float d0 = fn_8001B77C(&t);
    if (d0 == 0.0f) {
        return 0xFF;
    }
    fn_80010CE0(&t, a, this);
    fn_800BAEF0(&t, b);
    ratio = 0.0f;
    if (0.0f != d0) {
        ratio = fn_8001B77C(&t) / d0;
    }
    float tanv = (float)tan(0.5f * s);
    float x0 = (255.0f * f32_Sqrt(ratio)) / tanv;
    float x = (float)(x0 - 255.0f >= 0.0f ? 255.0 : (double)x0);
    union { float f; unsigned long u; } cvt;
    cvt.f = 12533760.0f + x;
    unsigned char r = (unsigned char)cvt.u;
    if (r == 0) {
        r = 1;
    }
    return r;
}

// NONMATCHING: 98% register allocation of the tan/scale products differs
void K3D_Camera::UpdateParams() {
    if (((K3D_BasicCamera*)this)->b_IsPerspective()) {
        projX = (float)lbl_8054E178->screenW / (2.0f * (float)tan(0.5f * fn_802A2B3C(this)));
        projY = (float)lbl_8054E178->screenH / (2.0f * (float)tan(0.5f * fn_802A2B3C(this)));
    } else {
        projX = (float)lbl_8054E178->screenW / (2.0f * fn_802A2B70(this));
        projY = (float)lbl_8054E178->screenH / (2.0f * fn_802A2B70(this));
    }
    if (lbl_8054E178->f860 != 0) {
        projY2 = projY;
    } else {
        projY2 = projX;
    }
}

extern "C" float fn_8027FF90(const K3D_Camera* c) { return c->nearPlane; }
extern "C" float fn_8027FF98(const K3D_Camera* c) { return c->farPlane; }

void K3D_Camera::SetNearAndFarPlane(float nearP, float farP) {
    if (farP > 0.0f) {
        farPlane = farP;
    }
    float lo = 0.000005f * farPlane;
    if (nearP < lo) {
        nearPlane = lo;
        return;
    }
    float hi = 0.999f * farPlane;
    if (nearP > hi) {
        nearPlane = hi;
        return;
    }
    nearPlane = nearP;
}

// ---- K3D renderer setters ----
// NONMATCHING: 93% the two rlwinm masks of the target are folded into one li/and
void K3D::DrawInitForSprites(K3D_VisualInstance* vi) {
    vi->ForceUseFirstRLI();
    unsigned long t = f414;
    t &= ~0x4u;
    t &= ~0x80u;
    vi->flags14 = t;
}

extern "C" void fn_80280030(void* unused, unsigned long v) { lbl_8054E0C8 = v; }
extern "C" void fn_80280048(float v) { lbl_8054E0CC = v; }

void K3D::VGFlagsOr(unsigned long f) { lbl_8054E0C8 |= f; }

extern "C" void fn_80280050(void* unused, const MTH_tt_TrMatrix* m) {
    if ((char*)mt_VGizmosRefMatrix != (const char*)m) {
        memcpy(mt_VGizmosRefMatrix, m, 0x90);
    }
}

extern "C" void fn_8028006C(K3D* k, void* m) { k->curMaterial = m; }
extern "C" void fn_80280074(K3D* k, unsigned long c) { k->colObject = c; }
extern "C" void fn_80280094(K3D* k, unsigned long c) { k->colBack = c; }
extern "C" void fn_8028009C(K3D* k, unsigned long c) { k->colSHV = c; }

// NONMATCHING: 99% register allocation
void K3D::SetDefaultColorAmbiant(unsigned long c) {
    colAmb = c;
    colAmb2c = c;
}

// NONMATCHING: 99% register allocation
void K3D::SetDefaultColorAmbiant2(unsigned long c) {
    colAmb2a = c;
    colAmb2b = c;
}

void K3D::SetWiiGlowParams(K3D_tt_WiiGlow* p) {
    glowA = p->f00;
    glowB = p->f04;
    glowC = p->f08;
    glowD = p->f0c;
}

void K3D::SetWiiParams(K3D_tt_WiiParams* p) { wiiParams = p->f00; }

void K3D::SetCartoonParams(K3D_tt_CartoonParams* p) {
    if (cartoonOn == 0) {
        return;
    }
    unsigned long oldCount = cartoonCount;
    long changed = 0;
    if (oldCount != p->f30) {
        changed = 1;
    }
    if (oldCount != 0) {
        if (!changed) {
            if (fn_8003BD54(cartoonB0, p, (cartoonCount - 1) * 4) != 0 ||
                fn_8003BD54(cartoonB4, (const char*)p + 0x18, cartoonCount * 4) != 0) {
                changed = 1;
            }
        }
        if (changed) {
            fn_800403C4(lbl_804A807C, cartoonB0);
            fn_800403C4(lbl_804A807C, cartoonB4);
        }
    }
    if (!changed) {
        return;
    }
    cartoonCount = p->f30;
    if (cartoonCount < 1) {
        cartoonCount = 1;
    }
    if (cartoonCount > 6) {
        cartoonCount = 6;
    }
    cartoonB0 = (float*)fn_8001CBD8(lbl_804A807C, (cartoonCount - 1) * 4);
    cartoonB4 = (unsigned long*)fn_8001CBD8(lbl_804A807C, cartoonCount * 4);
    memcpy(cartoonB0, p, (cartoonCount - 1) * 4);
    memcpy(cartoonB4, (const char*)p + 0x18, cartoonCount * 4);
    cartoonB8 = p->f14;
    ((K3D_S*)this)->CreateCartoonTexture(0x20, cartoonB0, cartoonB4, cartoonCount, 0, 0);
}


void K3D::SetSdwParams(float a, float b) {
    sdwA = a;
    sdwB = b;
}

