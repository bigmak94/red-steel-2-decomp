// K3D light functions (main.dol 0x80267F00-0x8026954C, packet D0277, part of a larger TU).
#include "LyN/lyn.h"

struct K3D_LightInstance;
struct WII_tt_LightAttn_ { float a0, a4, a8, aC, a10, a14; };
struct K3D_S {                                                  // render root (lbl_8054E178), only the fields used here
    char p0[0xBE];
    unsigned char b0BE;                                         // +0xBE
    char p1[0x418 - 0xBF];
    unsigned long f418;                                         // +0x418
    char p2[0x424 - 0x41C];
    unsigned long f424;                                         // +0x424
    char p3[0x42C - 0x428];
    void* p42C;                                                 // +0x42C
    char* p430;                                                 // +0x430 (K3D_LightSrc* current source)
    char p4[0x4D8 - 0x434];
    unsigned long f4D8;                                         // +0x4D8
    char p5[0x8E4 - 0x4DC];
    void* p8E4;                                                 // +0x8E4
    char p6[0x19E5C - 0x8E8];
    unsigned long* p19E5C;                                      // +0x19E5C (flags word pointer)
    char p7[0x19E6C - 0x19E60];
    unsigned long n19E6C;                                       // +0x19E6C
    char p8[0x1B2C0 - 0x19E70];
    unsigned long nB2C0;                                        // +0x1B2C0
    unsigned long nB2C4;                                        // +0x1B2C4
    void LIG_SetSpotWiiHW(K3D_LightInstance* light);            // math_80266CB8.cpp
    void LIG_SetOmniWiiHW(K3D_LightInstance* light);
    void LIG_SetDirectAttenuateWiiHW(K3D_LightInstance* light);
    void LIG_SetDirectWiiHW(K3D_LightInstance* light);
    void LIG_SetNoLight();
};
struct K3D_Fld18 { char p[0x18]; unsigned long u18; };
struct K3D_Fld38 { char p[0x38]; unsigned long u38; };
struct K3D_Src {                                                // K3D_LightSrc fields used by LIG_ObjAcceptHWL / fn_80268A4C
    char p0[0x10];
    unsigned long u10;
    char p1[0xCE - 0x14];
    unsigned char uCE;
    char p2[0xD3 - 0xCF];
    unsigned char uD3;
    char p3[0x104 - 0xD4];
    long s104;
    long s108;
    float f10C;
    float f110;
    long s114;
    float f118;
};
class K3D {
public:
    unsigned long LIG_u32_Select(K3D_LightInstance** pp, unsigned long a2, unsigned long a3, unsigned long a4,
                                 unsigned long a5, unsigned long a6);
    unsigned long LIG_u32_ComputeSelectLight(K3D_LightInstance*** pp);
    unsigned long LIG_u32_Select(unsigned long* a, K3D_LightInstance** b, unsigned long* c, K3D_LightInstance** d,
                                 unsigned long e, unsigned long f, unsigned long g, unsigned long h, unsigned long i,
                                 unsigned long j, float* k);
};
extern K3D_S* lbl_8054E178;
extern unsigned long lbl_8054E10C;                              // light count
extern unsigned char lbl_8054E100;                              // light attenuation dirty flag
extern unsigned long lbl_8054E108;                              // default light colour
extern MTH_tt_Vector3 lbl_804C1938;                             // light position
extern MTH_tt_Vector3 lbl_804C1944;                             // light direction
extern float lbl_804C18E8[4];
extern float lbl_8054F060;                                      // 0.0f
extern float lbl_8054F078;                                      // 1.0f
extern float lbl_8054F07C;                                      // 2.0f
extern float lbl_8054F0DC;                                      // 0.5f
extern float lbl_8054F080;                                      // -1.0f
extern float lbl_8054F1B0;                                      // 255.0f
extern float lbl_8054F1F0;                                      // 8.0f
extern float lbl_8054F258;                                      // 100.0f
extern float lbl_8054F8AC;                                      // 10000.0f
extern float lbl_8054FB98;                                      // -10000.0f
extern float lbl_8054FCBC;                                      // 0.333f
extern void* lbl_8054E194;                                      // basic camera

extern "C" unsigned long fn_80026B40(unsigned long v);          // 32-bit byte swap
extern "C" void* fn_802A2B8C(void* p);                          // camera -> world matrix (float 4x4)
extern "C" MTH_tt_Vector3* fn_802A2B20(void* cam);              // camera position
extern "C" unsigned long fn_802A61DC(float f);                  // __cvt_fp2unsigned
extern "C" unsigned long fn_80268A4C(K3D_LightInstance* light);
extern "C" unsigned long fn_80268BCC(unsigned long c, unsigned char kk);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" float fn_8018D6BC(float x);
long LIG_ObjAcceptHWL();
extern float lbl_8054FF24;
extern float lbl_8054FF28;
extern float lbl_8054FF20;
extern float lbl_8054F260;
extern float lbl_8054F354;
extern float lbl_8054FCA8;
extern float lbl_8054FA84;
extern float lbl_8054F8F8;

extern "C" void GXInitLightColor(void* obj, void* color);
extern "C" void GXInitLightPos(void* obj, float x, float y, float z);
extern "C" void GXInitLightDir(void* obj, float x, float y, float z);
extern "C" void GXInitLightAttn(void* obj, float a0, float a1, float a2, float a3, float a4, float a5);
extern "C" void PSMTXMultVec(float* m, MTH_tt_Vector3* src, MTH_tt_Vector3* dst);
extern "C" void PSMTXMultVecSR(float* m, MTH_tt_Vector3* src, MTH_tt_Vector3* dst);

struct GXColor4 { unsigned char r, g, b, a; };
struct MTH_tt_TrMatrix { MTH_tt_Matrix44 m; MTH_tt_Matrix44 inv; MTH_tt_Vector3 t; unsigned long flags; };   // 0x90, flags at +0x8C
struct MTH_tt_Box { MTH_tt_Vector3 center; MTH_tt_Vector3 lo; MTH_tt_Vector3 hi; MTH_tt_Box& operator=(const MTH_tt_Box& o); };
struct ABGR_ { unsigned long v; ABGR_& operator=(const ABGR_& o); };   // operator= out of line (__as__5ABGR_FRC5ABGR_)
ABGR_ ABGR_Min(ABGR_ a, ABGR_ b);
unsigned long ABGR_u32_Interpol2ColorsLerp(unsigned long a, unsigned long b, float t);
bool MTH_b_PointInBox(const MTH_tt_Box* b, const MTH_tt_Vector3* p);
float MTH_f32_BoxSqDistToInPoint(const MTH_tt_Box* b, const MTH_tt_Vector3* p);
float MTH_f32_BoxSqDistToOutPoint(const MTH_tt_Box* b, const MTH_tt_Vector3* p);
extern "C" float fn_80016250(float f);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_8003A818(void* d, const void* s);
extern "C" void fn_8026A560(void* arg0, void* a, float* b, unsigned long c, unsigned long d, void* e, void* f);
extern "C" unsigned long fn_80268BCC(unsigned long c, unsigned char kk);
unsigned long K3D_u32MulColor(unsigned long c, unsigned long m);

void LIG_ComputeOmni_Wii(K3D_LightInstance* light, WII_tt_LightAttn_* attn);
void LIG_ComputeDirectAttenuate_Wii(K3D_LightInstance* light, WII_tt_LightAttn_* attn);
void LIG_ComputeDirect_Wii(K3D_LightInstance* light, WII_tt_LightAttn_* attn);
void WII_ComputeAngleDist(K3D_LightInstance* light, const WII_tt_LightAttn_& attn);
long InitLightColorAndPos(K3D_LightInstance* light, unsigned long flags);
void ComputeCommon(const K3D_LightInstance* light);

// current light's GX object: render root + 0x20000 + (count-1)*0x40 - 0x4F40
static inline char* LIG_ObjPtr() {
    return (char*)lbl_8054E178 + 0x20000 + ((lbl_8054E10C - 1) << 6) - 0x4F40;
}

// 0x80267F00
void ComputeCommon(const K3D_LightInstance* light) {
    unsigned long n = lbl_8054E10C;
    register char* pL = (char*)light;
    register MTH_tt_Vector3* d1 = &lbl_804C1938;
    register MTH_tt_Vector3* d2 = &lbl_804C1944;
    asm {
        psq_l f1, 0xa8(pL), 0, 0
        psq_l f0, 0xb0(pL), 1, 0
        psq_l f3, 0x38(pL), 0, 0
        psq_l f2, 0x40(pL), 1, 0
        psq_st f1, 0(d1), 0, 0
        psq_st f0, 8(d1), 1, 0
        psq_st f3, 0(d2), 0, 0
        psq_st f2, 8(d2), 1, 0
    }
    lbl_8054E10C = n + 1;
}

// 0x80267F40 (GXInitLightPos/Dir arguments read z, y, x into named floats: the target loads them right to left)
long InitLightColorAndPos(K3D_LightInstance* light, unsigned long flags) {
    char* L = (char*)light;
    unsigned long c;
    unsigned long r1, r2;   // results of the inlined colour blends (K3D_u32MulColor / fn_80268BCC)
    if (lbl_8054E10C >= 8) return 0;
    c = fn_80026B40(*(unsigned long*)(L + 0xC0));
    if (!(*(unsigned long*)(L + 0xBC) & 0x10)) c &= 0xFFFFFF00;
    if (!(*(unsigned long*)(L + 0xBC) & 0x20)) c &= 0xFF;
    if (flags == 0xFFFFFFFF) { r1 = c; }
    else if (flags == 0) { r1 = 0; }
    else r1 = ((((c & 0xFF000000) >> 8) * ((flags & 0xFF000000) >> 24)) & 0xFF000000) +
           (((((c & 0xFF0000) * ((flags & 0xFF0000) >> 16)) >> 8) & 0xFF0000) +
            ((((c & 0xFF) * (flags & 0xFF)) >> 8) + ((((c & 0xFF00) * ((flags & 0xFF00) >> 8)) >> 8) & 0xFF00)));
    c = r1;
    {
        float s = *(float*)(L + 0xC8);
        if (s <= lbl_8054F078) {
            unsigned char k = (unsigned char)(long)(lbl_8054F1B0 * s);
            if (k == 0xFF) { r2 = c; }
            else if (k == 0) { r2 = 0; }
            else r2 = ((((c & 0xFF000000) >> 8) * k) & 0xFF000000) +
           (((((c & 0xFF0000) * k) >> 8) & 0xFF0000) +
            ((((c & 0xFF) * k) >> 8) + ((((c & 0xFF00) * k) >> 8) & 0xFF00)));
            c = r2;
        } else {
            float xb = (float)(c & 0xFF) * s;
            float xg = (float)((c & 0xFF00) >> 8) * s;
            float xr = (float)((c & 0xFF0000) >> 16) * s;
            float xa = (float)((c & 0xFF000000) >> 24) * s;
            float fa, fb, fg, fr;
            if (xb > lbl_8054F1B0) fb = lbl_8054F1B0; else fb = xb;
            if (xg > lbl_8054F1B0) fg = lbl_8054F1B0; else fg = xg;
            if (xr > lbl_8054F1B0) fr = lbl_8054F1B0; else fr = xr;
            if (xa > lbl_8054F1B0) fa = lbl_8054F1B0; else fa = xa;
            unsigned long tg = (fn_802A61DC(fg) << 8) & 0xFF00;
            unsigned long tb = fn_802A61DC(fb);
            c = (fn_802A61DC(fa) << 24) + (((fn_802A61DC(fr) << 16) & 0xFF0000) + (tg + tb));
        }
    }
    if ((c & 0xFFFFFF00) == 0) return 0;
    {
        GXColor4 sp10;
        volatile unsigned long spC = c;
        {
            GXColor4* s = (GXColor4*)&spC;
            sp10.r = s->r;
            sp10.g = s->g;
            sp10.b = s->b;
            sp10.a = s->a;
        }
        GXColor4 sp8 = sp10;
        GXInitLightColor((char*)lbl_8054E178 + 0x20000 + ((lbl_8054E10C - 1) << 6) - 0x4F40, &sp8);
    }
    {
        float M[12];
        float* cam = (float*)fn_802A2B8C(lbl_8054E194);
        M[0] = cam[0x0 / 4];
        M[4] = cam[0x4 / 4];
        M[8] = -cam[0x8 / 4];
        M[3] = cam[0x30 / 4];
        M[1] = cam[0x10 / 4];
        M[5] = cam[0x14 / 4];
        M[9] = -cam[0x18 / 4];
        M[7] = cam[0x34 / 4];
        M[2] = cam[0x20 / 4];
        M[6] = cam[0x24 / 4];
        M[10] = -cam[0x28 / 4];
        M[11] = -cam[0x38 / 4];
        PSMTXMultVec(M, &lbl_804C1938, &lbl_804C1938);
        PSMTXMultVecSR(M, &lbl_804C1944, &lbl_804C1944);
    }
    {
        float pz = lbl_804C1938.z, py = lbl_804C1938.y, px = lbl_804C1938.x;
        GXInitLightPos(LIG_ObjPtr(), px, py, pz);
    }
    {
        float dz = lbl_804C1944.z, dy = lbl_804C1944.y, dx = lbl_804C1944.x;
        GXInitLightDir(LIG_ObjPtr(), dx, dy, dz);
    }
    {
        unsigned long bit = 1UL << (lbl_8054E10C - 1);
        if (*(unsigned long*)(L + 0xBC) & 2) {
            lbl_8054E178->nB2C4 |= bit;
        } else {
            lbl_8054E178->nB2C0 |= bit;
        }
    }
    return 1;
}

// NONMATCHING: 97% float constant reloads and the else-if layout (logic verified)
// 0x802683A4
void WII_ComputeAngleDist(K3D_LightInstance* light, const WII_tt_LightAttn_& attn) {
    if (lbl_8054E100 == 0) {
        if (lbl_8054F060 != attn.a8 || lbl_8054F060 != attn.a4 || lbl_8054F078 != attn.a0) {
            lbl_8054E100 = 1;
        } else if (lbl_8054F060 != attn.a14 || lbl_8054F060 != attn.a10 || lbl_8054F078 != attn.aC) {
            lbl_8054E100 = 1;
        }
    }
    GXInitLightAttn(LIG_ObjPtr(), attn.a0, attn.a4, attn.a8, attn.aC, attn.a10, attn.a14);
}

// 0x80268450 (thunk: tail call to K3D_S::LIG_SetSpotWiiHW)
extern "C" void fn_80268450(K3D_S* self, K3D_LightInstance* light, unsigned long a5, void* a6, unsigned long a7) {
    self->LIG_SetSpotWiiHW(light);
}

// 0x80268454 (the named temporaries read attn.a14, a10, aC in that order, as the target loads them)
void K3D_S::LIG_SetOmniWiiHW(K3D_LightInstance* light) {
    WII_tt_LightAttn_ attn;
    ComputeCommon(light);
    if (InitLightColorAndPos(light, fn_80268A4C(light)) == 0) {
        lbl_8054E10C -= 1;
        return;
    }
    LIG_ComputeOmni_Wii(light, &attn);
    if (lbl_8054E100 == 0) {
        if (lbl_8054F060 != attn.a14 || lbl_8054F060 != attn.a10 || lbl_8054F078 != attn.aC) {
            lbl_8054E100 = 1;
        }
    }
    {
        float t14 = attn.a14, t10 = attn.a10, tC = attn.aC;
        GXInitLightAttn(LIG_ObjPtr(), lbl_8054F078, lbl_8054F060, lbl_8054F060, tC, t10, t14);
    }
}

// 0x80268534 (thunk: tail call to K3D_S::LIG_SetOmniWiiHW)
extern "C" void fn_80268534(K3D_S* self, K3D_LightInstance* light, unsigned long a5, void* a6, unsigned long a7) {
    self->LIG_SetOmniWiiHW(light);
}

// 0x80268538
void K3D_S::LIG_SetDirectAttenuateWiiHW(K3D_LightInstance* light) {
    WII_tt_LightAttn_ attn;
    ComputeCommon(light);
    if (InitLightColorAndPos(light, fn_80268A4C(light)) == 0) {
        lbl_8054E10C -= 1;
        return;
    }
    LIG_ComputeDirectAttenuate_Wii(light, &attn);
    WII_ComputeAngleDist(light, attn);
}

// 0x802685AC (thunk: tail call to K3D_S::LIG_SetDirectAttenuateWiiHW)
extern "C" void fn_802685AC(K3D_S* self, K3D_LightInstance* light, unsigned long a5, void* a6, unsigned long a7) {
    self->LIG_SetDirectAttenuateWiiHW(light);
}

// 0x802685B0 (the three function-scope register floats give the target's f0/f1/f2 use across both asm blocks)
void K3D_S::LIG_SetDirectWiiHW(K3D_LightInstance* light) {
    WII_tt_LightAttn_ attn;
    register float x0, x1, x2;
    ComputeCommon(light);
    {
        register char* dirp = (char*)&lbl_804C1944;
        register char* posp = (char*)&lbl_804C1938;
        x0 = lbl_8054FB98;
        asm {
            psq_l x2, 0(dirp), 0, 0
            psq_l x1, 8(dirp), 1, 0
            ps_muls0 x2, x2, x0
            ps_muls0 x0, x1, x0
            psq_st x2, 0(posp), 0, 0
            psq_st x0, 8(posp), 1, 0
        }
    }
    {
        register char* posp = (char*)&lbl_804C1938;
        register char* cp = (char*)fn_802A2B20(lbl_8054E194);
        asm {
            psq_l x0, 0(posp), 0, 0
            psq_l x2, 0(cp), 0, 0
            psq_l x1, 8(posp), 1, 0
            ps_add x0, x0, x2
            psq_st x0, 0(posp), 0, 0
            psq_l x0, 8(cp), 1, 0
            ps_add x0, x1, x0
            psq_st x0, 8(posp), 1, 0
        }
    }
    if (InitLightColorAndPos(light, fn_80268A4C(light)) == 0) {
        lbl_8054E10C -= 1;
        return;
    }
    LIG_ComputeDirect_Wii(light, &attn);
    WII_ComputeAngleDist(light, attn);
}

// 0x80268680 (thunk: tail call to K3D_S::LIG_SetDirectWiiHW)
extern "C" void fn_80268680(K3D_S* self, K3D_LightInstance* light, unsigned long a5, void* a6, unsigned long a7) {
    self->LIG_SetDirectWiiHW(light);
}

// 0x80268684
void LIG_ComputeSpot_Wii(K3D_LightInstance* light, WII_tt_LightAttn_* attn) {
    char* P = *(char**)((char*)light + 0xD0);
    float t = lbl_804C18E8[2] + (lbl_804C18E8[0] + lbl_804C18E8[1]);
    float R = *(float*)(P + 0x1C) * (0.333f * t);
    float h = 0.5f * R;
    float Q = h * h;
    float c;
    if (Q <= 0.0f) return;
    if (lbl_8054E178->b0BE == 0) {
        attn->aC = 1.0f;
        attn->a10 = 0.0f;
        attn->a14 = 1.0f / Q;
    } else {
        attn->aC = 1.0f;
        attn->a10 = 2.0f / R;
        attn->a14 = 8.0f / (R * R);
    }
    if (*(float*)(P + 0x20) <= 0.01f) {
        c = fn_8018D6BC(*(float*)(P + 0x24));
        {
            float om = 1.0f - c;
            if (0.0f != om) {
                float inv = 1.0f / om;
                attn->a8 = 0.0f;
                attn->a4 = inv;
                attn->a0 = -c * inv;
            } else {
                attn->a0 = -10000.0f;
                attn->a4 = 10000.0f;
                attn->a8 = 0.0f;
            }
        }
        return;
    }
    if (*(float*)(P + 0x20) < *(float*)(P + 0x24)) {
        float x = 0.5235988f + *(float*)(P + 0x20);
        if (x <= 1.5707964f) {
            c = fn_8018D6BC(x);
            {
                float om = 1.0f - c;
                float om2 = om * om;
                if (0.0f != om2) {
                    float k = 1.0f / om2;
                    attn->a0 = (c - 2.0f) * (k * c);
                    attn->a4 = 2.0f * k;
                    attn->a8 = -k;
                } else {
                    attn->a0 = -10000.0f;
                    attn->a4 = 20000.0f;
                    attn->a8 = -10000.0f;
                }
            }
            return;
        }
    }
    c = fn_8018D6BC(*(float*)(P + 0x20));
    attn->a0 = -1000.0f * c;
    attn->a4 = 1000.0f;
    attn->a8 = 0.0f;
}

// 0x80268850
void LIG_ComputeDirectAttenuate_Wii(K3D_LightInstance* light, WII_tt_LightAttn_* attn) {
    char* ld = *(char**)((char*)light + 0xD0);
    float t = lbl_804C18E8[2] + (lbl_804C18E8[0] + lbl_804C18E8[1]);
    float R = *(float*)(ld + 0x1C) * (0.333f * t);
    float h, Q;
    if (R <= 0.0f) return;
    h = 0.5f * R;
    Q = h * h;
    if (lbl_8054E178->b0BE == 0) {
        attn->aC = 1.0f;
        attn->a10 = 0.0f;
        if (0.0f != Q) attn->a14 = 1.0f / Q;
        else attn->a14 = 10000.0f;
    } else {
        attn->aC = 1.0f;
        if (0.0f != Q) {
            attn->a10 = 2.0f / R;
            attn->a14 = 8.0f / (R * R);
        } else {
            attn->a10 = 100.0f;
            attn->a14 = 10000.0f;
        }
    }
    if (0.0f != Q) attn->a14 = 1.0f / Q;
    else attn->a14 = 10000.0f;
    attn->a0 = 0.0f;
    attn->a4 = 1.0f;
    attn->a8 = 0.0f;
}

// 0x80268954
void LIG_ComputeDirect_Wii(K3D_LightInstance* light, WII_tt_LightAttn_* attn) {
    float zero = lbl_8054F060;
    float one = lbl_8054F078;
    attn->aC = one;
    attn->a10 = zero;
    attn->a14 = zero;
    attn->a0 = zero;
    attn->a4 = one;
    attn->a8 = zero;
}

// NONMATCHING: 97.9% f0/f1 swapped between 1.0f and the half range (logic verified)
// 0x80268978
void LIG_ComputeOmni_Wii(K3D_LightInstance* light, WII_tt_LightAttn_* attn) {
    char* ld = *(char**)((char*)light + 0xD0);
    float t = lbl_804C18E8[2] + (lbl_804C18E8[0] + lbl_804C18E8[1]);
    float R = *(float*)(ld + 0xC) * (0.333f * t);
    float q;
    if (R <= 0.0f) return;
    attn->a0 = 1.0f;
    attn->a4 = 0.0f;
    attn->a8 = 0.0f;
    q = 0.5f * R;
    if (lbl_8054E178->b0BE == 0) {
        attn->aC = 1.0f;
        attn->a10 = 0.0f;
        if (0.0f != q * q) attn->a14 = 1.0f / (q * q);
        else attn->a14 = 10000.0f;
    } else {
        attn->aC = 1.0f;
        if (0.0f != R) {
            attn->a10 = 2.0f / R;
            attn->a14 = 8.0f / (R * R);
        } else {
            attn->a10 = 100.0f;
            attn->a14 = 10000.0f;
        }
    }
}

// 0x80268A4C (fn_80268BCC takes an unsigned char: the float converts straight to it, no (long) in between)
extern "C" unsigned long fn_80268A4C(K3D_LightInstance* light) {
    char* L = (char*)light;
    char* S = lbl_8054E178->p430;
    float range;
    float dist;
    unsigned char k;
    unsigned char kind;
    if (S == 0) return lbl_8054E108;
    if ((*(unsigned long*)(S + 0x14) & 0x02000000) != 0x02000000 || (kind = *(unsigned char*)(L + 0xB8)) == 2 || kind == 0xD || kind == 0) {
        return fn_80268BCC(lbl_8054E108, *(unsigned char*)(S + 0xD0));
    }
    switch (kind) {
    case 3:
        range = *(float*)(*(char**)(L + 0xD0) + 0x1C);
        break;
    case 0xC:
        range = *(float*)(*(char**)(L + 0xD0) + 0x1C);
        break;
    case 4:
        range = *(float*)(*(char**)(L + 0xD0) + 0x1C);
        break;
    default:
        return lbl_8054E108;
    }
    {
        MTH_tt_Vector3 tmp;
        k = *(unsigned char*)(S + 0xD0);
        {
            register char* a = L;
            register char* b = S;
            register MTH_tt_Vector3* d = &tmp;
            register float x0, x1;
            asm {
                psq_l x0, 0xa8(a), 0, 0
                psq_l x1, 0xa8(b), 0, 0
                ps_sub x0, x0, x1
                psq_st x0, 0(d), 0, 0
                psq_l x0, 0xb0(a), 1, 0
                psq_l x1, 0xb0(b), 1, 0
                ps_sub x0, x0, x1
                psq_st x0, 8(d), 1, 0
            }
        }
        dist = PSVECMag(&tmp);
    }
    if (dist >= range) return 0;
    if (dist < 0.9f * range) return fn_80268BCC(lbl_8054E108, k);
    {
        float v = 9.999998f;
        float sl = -v / range;
        return fn_80268BCC(lbl_8054E108, (unsigned char)((float)k * (dist * sl + v)));
    }
}

// 0x80268BCC
extern "C" unsigned long fn_80268BCC(unsigned long c, unsigned char k) {
    if (k == 0xFF) return c;
    if (k == 0) return 0;
    return ((((c & 0xFF000000) >> 8) * k) & 0xFF000000) +
           (((((c & 0xFF0000) * k) >> 8) & 0xFF0000) +
            ((((c & 0xFF) * k) >> 8) + ((((c & 0xFF00) * k) >> 8) & 0xFF00)));
}

// NONMATCHING: 99.5% cmplwi vs cmpwi on the case 4 of the final mode switch (logic verified)
// 0x80268C2C
long LIG_ObjAcceptHWL() {
    K3D_Src* src;
    unsigned long* P;
    long r8;
    if (((K3D_Fld18*)lbl_8054E178->p8E4)->u18 != 0) {
        switch ((long)((K3D_Fld38*)lbl_8054E178->p42C)->u38) {
        case 0:
            lbl_8054E178->f4D8 = 0;
            return 1;
        case 2:
            lbl_8054E178->f4D8 = 1;
            return 1;
        }
    }
    src = (K3D_Src*)lbl_8054E178->p430;
    P = lbl_8054E178->p19E5C;
    lbl_8054E178->f4D8 = 0;
    if (src && (src->u10 & 0x40000000) && lbl_8054E178->p19E5C && (lbl_8054E178->f418 & 0x40)) {
        r8 = -1;
        if ((lbl_8054E178->f424 & 0x08) && src->s104 != -1 && (*P & 0x00801008)) {
            r8 = (src->uD3 & 1) == 0;
            lbl_8054E178->f4D8 += 2;
        }
        if ((lbl_8054E178->f424 & 0x10) && src->s108 != -1) {
            unsigned long p = *P;
            unsigned long m = (p & 0x2000) | (p & 0x01000000);
            if (m) {
                long v = (long)lbl_8054E178->f4D8;
                r8 = 1;
                if (v == 2) r8 = -1;
                lbl_8054E178->f4D8 = v + 3;
            }
        }
        if (r8 != -1) {
            long s5 = r8 * 0xFF;
            long v1, v2;
            if (src->s114 == 0) r8 = 1;
            v2 = (long)(255.0f * (&src->f10C)[r8] + 0.5f);
            v1 = (long)(255.0f * src->f118 + 0.5f);
            if (v1 == s5) {
                if (v2 == 0) lbl_8054E178->f4D8 = 4;
                else if (v2 == 0xFF) lbl_8054E178->f4D8 = 1;
            }
        }
    }
    if ((src->uCE != 0 || (src->u10 & 0x20000000)) && !(lbl_8054E178->f418 & 0x01000000)) {
        switch (lbl_8054E178->f4D8) {
        case 0:
        case 1:
        case 4:
            return 1;
        default:
            return 1;
        }
    }
    return 0;
}

// 0x80268E60
unsigned long K3D::LIG_u32_ComputeSelectLight(K3D_LightInstance*** pp) {
    if (lbl_8054E178->n19E6C == 0) {
        if (!LIG_ObjAcceptHWL()) return 0;
    }
    return LIG_u32_Select(*pp, 8, 0, 0x3c1d, 0, 0);
}


// ---- LIG_Compute (fn_80268ED4) helpers ----
struct K3D_Obj {                                                // K3D object (this of K3D::LIG_Compute / ScanModifiersLights)
    char p0[0x70];
    float f70[8];                                               // per-modifier scale table
    unsigned long u90;
    unsigned long u94;
    float f98;
    float f9C;
    unsigned long uA0;
    char p1a[0xA8 - 0xA4];
    unsigned long uA8;
    char p1b[0xBC - 0xAC];
    unsigned char uBC;
    char p1[0x434 - 0xBD];
    unsigned long n434;
    unsigned long n438;
    char p1c[0x440 - 0x43C];
    char* p440;                                                 // node: Matrix44 at 0, vector at +0x80, flags at +0x8C
    char* p444;
    char* p448;
    char p2[0x464 - 0x44C];
    unsigned long n464;
    char p3[0x46C - 0x468];
    unsigned long n46C;
    unsigned long n470;
    unsigned long n474;
    unsigned long n478;
};
extern char lbl_804A807C[];                                     // K3D heap
extern MTH_tt_Matrix44 lbl_804C18F8;                            // light matrix
extern void* lbl_8054DBD8;                                      // current table pointer
extern unsigned long ABGR_gau32_LinearTable[];
extern "C" void* fn_80040290(void* heap, unsigned long size);
extern "C" void fn_80040488(void* heap, void* p);
extern "C" void fn_800BA048(void* dst, const void* src);
extern "C" void fn_80036CC0(MTH_tt_Matrix44* dst, const MTH_tt_Matrix44* src);
void MTH_Matrix44Vec3Transform(MTH_tt_Vector3* out, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* v);
void MTH_Vec3AddEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* out, const MTH_tt_TrMatrix* in);
void MTH_Matrix33MulTr(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* a, const MTH_tt_Vector3* b, const MTH_tt_Matrix44* c);
unsigned long ABGR_u32_Mul(unsigned long c, float t);
extern "C" float fn_80032FAC(float x);
extern "C" void fn_802685AC(K3D_S* self, K3D_LightInstance* light, unsigned long a5, void* a6, unsigned long a7);
extern "C" void fn_80268534(K3D_S* self, K3D_LightInstance* light, unsigned long a5, void* a6, unsigned long a7);
extern "C" void fn_80268680(K3D_S* self, K3D_LightInstance* light, unsigned long a5, void* a6, unsigned long a7);
extern "C" void fn_80268450(K3D_S* self, K3D_LightInstance* light, unsigned long a5, void* a6, unsigned long a7);
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);
extern "C" unsigned long fn_80026B40(unsigned long v);

struct K3D_Xf_ { float m[3][4]; MTH_tt_Vector3 t; float w; };     // Matrix44 viewed as rotation rows + translation row
struct K3D_LightCube_ { unsigned long c[6]; };
struct K3D_LightCube2_ { char p[0x20]; unsigned long c[6]; };

// NONMATCHING: 99.0% register allocation only (logic verified block by block): the loop counters n/noff and the hoisted
// heap/table bases land in other callee-saved registers than the target
// 0x80268ED4 (K3D::LIG_Compute); dont_inline keeps the fn_80268450 thunk out of line as in the target
#pragma dont_inline on
extern "C" void fn_80268ED4(K3D_Obj* arg0) {
    MTH_tt_TrMatrix sp150;
    K3D_LightInstance* lights[9] = {0};
    MTH_tt_Matrix44 spE8;
    K3D_Xf_ spA8;
    MTH_tt_Matrix44 sp68;
    MTH_tt_Matrix44 sp28;
    MTH_tt_Vector3 sp18;
    MTH_tt_Vector3 spC;
    K3D_LightInstance** sp8;
    unsigned long n;
    unsigned long count;
    unsigned long flags;
    unsigned long i;
    char* m;
    char* t;
    MTH_tt_Vector3* d;
    unsigned long noff;
    float sq;
    char* saved444;
    unsigned long off;
    char* saved448;
    lbl_8054E178->LIG_SetNoLight();
    lbl_8054E108 = 0xFFFFFFFF;
    arg0->n474 = arg0->n46C;
    arg0->n478 = arg0->n470;
    lbl_8054DBD8 = ABGR_gau32_LinearTable;
    sp8 = lights;
    arg0->f98 = arg0->f9C = 0.0f;
    count = ((K3D*)arg0)->LIG_u32_ComputeSelectLight(&sp8);
    if (count == 0) return;
    saved444 = arg0->p444;
    saved448 = arg0->p448;
    flags = *(unsigned long*)(arg0->p440 + 0x8C) & 1;
    if (flags) {
        arg0->p444 = (char*)fn_80040290(lbl_804A807C, arg0->n434 * 12);
        arg0->p448 = (char*)fn_80040290(lbl_804A807C, arg0->n438 * 12);
        for (i = 0, off = 0; i < arg0->n434; i++, off += 12) {
            d = (MTH_tt_Vector3*)(arg0->p444 + off);
            m = arg0->p440;
            MTH_Matrix44Vec3Transform(d, (const MTH_tt_Matrix44*)m, (const MTH_tt_Vector3*)(saved444 + off));
            MTH_Vec3AddEqual(d, (const MTH_tt_Vector3*)(m + 0x80));
        }
        for (i = 0, off = 0; i < arg0->n438; i++, off += 12) {
            MTH_tt_Vector3* v;
            MTH_Matrix44Vec3Transform((MTH_tt_Vector3*)(arg0->p448 + off), (const MTH_tt_Matrix44*)arg0->p440,
                                      (const MTH_tt_Vector3*)(saved448 + off));
            v = (MTH_tt_Vector3*)(arg0->p448 + off);
            {
                register MTH_tt_Vector3* pv = v;
                register float a, b;
                asm {
                    psq_l a, 0(pv), 0, 0
                    lfs b, 8(pv)
                    ps_mul a, a, a
                    ps_madd b, b, b, a
                    ps_sum0 a, b, a, a
                }
                sq = a;
            }
            if (0.0f != sq) {
                register float s = fn_80032FAC(sq);
                register MTH_tt_Vector3* pv = v;
                register float a;
                asm {
                    psq_l a, 0(pv), 0, 0
                    ps_muls0 a, a, s
                    psq_st a, 0(pv), 0, 0
                    psq_l a, 8(pv), 1, 0
                    ps_muls0 a, a, s
                    psq_st a, 8(pv), 1, 0
                }
            } else {
                v->x = v->y = v->z = 0.0f;
            }
        }
    } else {
        MTH_TrMatrixInvert(&sp150, (const MTH_tt_TrMatrix*)arg0->p440);
        fn_800BA048(&spE8, &sp150);
    }
    lbl_804C18E8[0] = 1.0f;
    lbl_804C18E8[2] = 1.0f;
    lbl_804C18E8[1] = 1.0f;
    for (noff = 0, n = 0; n < count; noff += 4, n++) {
        K3D_LightInstance* light = *(K3D_LightInstance**)((char*)sp8 + noff);
        char* L = (char*)light;
        if (flags) {
            fn_800BA048(&lbl_804C18F8, L + 0x28);
        } else {
            fn_800BA048(&spA8, L + 0x28);
            MTH_Matrix33MulTr(&lbl_804C18F8, (const MTH_tt_Matrix44*)&spA8.m, &spA8.t, &spE8);
        }
        switch (*(unsigned char*)(L + 0xB8)) {
        case 0:
            lbl_8054DBD8 = ABGR_gau32_LinearTable;
            fn_80268534((K3D_S*)arg0, light, arg0->n464, arg0->p448, 0);
            break;
        case 3:
            lbl_8054DBD8 = ABGR_gau32_LinearTable;
            fn_802685AC((K3D_S*)arg0, light, arg0->n464, arg0->p448, 0);
            break;
        case 12: {
            K3D_LightCube2_* tbl = *(K3D_LightCube2_**)(L + 0xD0);
            unsigned long c0 = *(unsigned long*)(L + 0xC0);
            long j;
            lbl_8054DBD8 = ABGR_gau32_LinearTable;
            fn_80036CC0(&sp68, &lbl_804C18F8);
            for (j = 0; j < 6; j++) {
                *(unsigned long*)(L + 0xC0) = K3D_u32MulColor(c0, tbl->c[j]);
                switch (j) {
                case 0: fn_80017540(&sp18, 0.0f, 1.0f, 0.0f); break;
                case 1: fn_80017540(&sp18, -1.0f, 0.0f, 0.0f); break;
                case 2: fn_80017540(&sp18, 0.0f, -1.0f, 0.0f); break;
                case 3: fn_80017540(&sp18, 1.0f, 0.0f, 0.0f); break;
                case 4: fn_80017540(&sp18, 0.0f, 0.0f, 1.0f); break;
                case 5: fn_80017540(&sp18, 0.0f, 0.0f, -1.0f); break;
                }
                MTH_Matrix44Vec3Transform((MTH_tt_Vector3*)((char*)&lbl_804C18F8 + 0x10), &sp68, &sp18);
                fn_802685AC((K3D_S*)arg0, light, arg0->n464, arg0->p448, 0);
            }
            *(unsigned long*)(L + 0xC0) = c0;
            break;
        }
        case 13: {
            K3D_LightCube_* tbl = *(K3D_LightCube_**)(L + 0xD0);
            unsigned long c0 = *(unsigned long*)(L + 0xC0);
            long j;
            lbl_8054DBD8 = ABGR_gau32_LinearTable;
            fn_80036CC0(&sp28, &lbl_804C18F8);
            for (j = 0; j < 6; j++) {
                *(unsigned long*)(L + 0xC0) = K3D_u32MulColor(c0, tbl->c[j]);
                switch (j) {
                case 0: fn_80017540(&spC, 0.0f, 1.0f, 0.0f); break;
                case 1: fn_80017540(&spC, -1.0f, 0.0f, 0.0f); break;
                case 2: fn_80017540(&spC, 0.0f, -1.0f, 0.0f); break;
                case 3: fn_80017540(&spC, 1.0f, 0.0f, 0.0f); break;
                case 4: fn_80017540(&spC, 0.0f, 0.0f, 1.0f); break;
                case 5: fn_80017540(&spC, 0.0f, 0.0f, -1.0f); break;
                }
                MTH_Matrix44Vec3Transform((MTH_tt_Vector3*)((char*)&lbl_804C18F8 + 0x10), &sp28, &spC);
                fn_80268680((K3D_S*)arg0, light, arg0->n464, arg0->p448, 0);
            }
            *(unsigned long*)(L + 0xC0) = c0;
            break;
        }
        case 2:
            lbl_8054DBD8 = ABGR_gau32_LinearTable;
            fn_80268680((K3D_S*)arg0, light, arg0->n464, arg0->p448, 0);
            break;
        case 4:
            lbl_8054DBD8 = ABGR_gau32_LinearTable;
            fn_80268450((K3D_S*)arg0, light, arg0->n464, arg0->p448, 0);
            break;
        case 10: {
            t = *(char**)(L + 0xD0);
            arg0->f98 = *(float*)(t + 0x38) + *(float*)(L + 0xB0);
            arg0->f9C = *(float*)(t + 0x3C) + *(float*)(L + 0xB0);
            arg0->uA0 = ABGR_u32_Mul(*(unsigned long*)(L + 0xC0), *(float*)(L + 0xC8));
            arg0->uA0 = fn_80026B40(arg0->uA0);
            break;
        }
        }
    }
    if (flags) {
        fn_80040488(lbl_804A807C, arg0->p448);
        fn_80040488(lbl_804A807C, arg0->p444);
        arg0->p444 = saved444;
        arg0->p448 = saved448;
    }
}
#pragma dont_inline reset

struct LIG_Mod_ {                                               // modifier data of a type-0xB light (light + 0xD0)
    unsigned long shape;                                        // 0 = sphere, else box
    char p0[0x10 - 0x4];
    float range;
    char p1[0x20 - 0x14];
    float inner;
    MTH_tt_Box outer;                                           // +0x24
    MTH_tt_Box inBox;                                           // +0x48
    unsigned char mask;                                         // +0x6C
    unsigned char flags;                                        // +0x6D
};

// NONMATCHING: 99.0% register allocation only (logic verified block by block): w120/scratch/mod and the b-loop scratch registers
// 0x8026954C (K3D::ScanModifiersLights in R4): modifier lights (type 0xB) tint the ambient colours and the
// selected lights; scratch is an alloca of min(u94, 8) floats.
extern "C" void fn_8026954C(K3D_Obj* arg0) {
    MTH_tt_TrMatrix tr190;
    K3D_LightInstance* lights168[9];
    K3D_LightInstance* lights144[9];
    float w120[9];
    K3D_Xf_ mE0;
    MTH_tt_Box boxBC;
    MTH_tt_Box box98;
    MTH_tt_Matrix44 m58;
    MTH_tt_Vector3 v4C;
    unsigned long cnt48;
    unsigned long cnt44;
    ABGR_ m40;
    ABGR_ m3C;
    char* L;
    K3D_LightInstance* light;
    unsigned long var10;
    float* scratch;
    unsigned long k;
    unsigned long i;
    unsigned long off;
    unsigned long first;
    m40.v = 0xFFFFFFFF;
    m3C.v = 0xFFFFFFFF;
    lbl_8054E178->LIG_SetNoLight();
    lbl_8054E108 = 0xFFFFFFFF;
    arg0->n474 = arg0->n46C;
    arg0->n478 = arg0->n470;
    lbl_8054DBD8 = ABGR_gau32_LinearTable;
    arg0->f98 = arg0->f9C = 0.0f;
    var10 = LIG_ObjAcceptHWL() ? 0x41D : 0x400;
    scratch = (float*)__alloca((arg0->u94 < 8 ? arg0->u94 : 8) * sizeof(float));
    ((K3D*)arg0)->LIG_u32_Select(&cnt48, lights168, &cnt44, lights144, arg0->u94 < 8 ? arg0->u94 : 8, arg0->u90, var10,
                                 0x800, 0, 0xC, scratch);

    // pass 1: modifier lights (type 0xB): weight w120[i] and colour accumulation
    for (i = 0, off = 0; i < cnt44; i++, off += 4) {
        light = lights144[i];
        L = (char*)light;
        LIG_Mod_* mod;
        unsigned char fl;
        if (*(unsigned char*)(L + 0xB8) != 0xB) continue;
        mod = *(LIG_Mod_**)(L + 0xD0);
        fl = mod->flags;
        w120[i] = 1.0f;
        if (fl & 4) {
            if (mod->shape == 0) {
                float d, range;
                fn_80010CE0(&v4C, (const MTH_tt_Vector3*)(lbl_8054E178->p430 + 0xA8), (const MTH_tt_Vector3*)(L + 0xA8));
                d = PSVECMag(&v4C);
                range = mod->range;
                if (d < range) {
                    float inner = mod->inner;
                    float a = d - inner;
                    float b = range - inner;
                    if (a >= 0.0f && b > 0.0f) w120[i] = 1.0f - a / b;
                } else {
                    w120[i] = 0.0f;
                }
            } else {
                boxBC = mod->outer;
                MTH_Vec3AddEqual(&boxBC.lo, (const MTH_tt_Vector3*)((char*)lights144[i] + 0xA8));
                MTH_Vec3AddEqual(&boxBC.hi, (const MTH_tt_Vector3*)((char*)lights144[i] + 0xA8));
                if (MTH_b_PointInBox(&boxBC, (const MTH_tt_Vector3*)(lbl_8054E178->p430 + 0xA8))) {
                    float dIn = MTH_f32_BoxSqDistToInPoint(&boxBC, (const MTH_tt_Vector3*)(lbl_8054E178->p430 + 0xA8));
                    if (dIn) {
                        float dOut;
                        if (dIn > 0.0f) dIn = dIn * fn_80032FAC(dIn);
                        else dIn = 0.0f;
                        box98 = mod->inBox;
                        MTH_Vec3AddEqual(&box98.lo, (const MTH_tt_Vector3*)((char*)lights144[i] + 0xA8));
                        MTH_Vec3AddEqual(&box98.hi, (const MTH_tt_Vector3*)((char*)lights144[i] + 0xA8));
                        dOut = MTH_f32_BoxSqDistToOutPoint(&box98, (const MTH_tt_Vector3*)(lbl_8054E178->p430 + 0xA8));
                        if (dOut) {
                            float sum;
                            if (dOut > 0.0f) dOut = dOut * fn_80032FAC(dOut);
                            else dOut = 0.0f;
                            sum = dOut + dIn;
                            if (sum) w120[i] = 1.0f - dOut / sum;
                            else w120[i] = 1.0f;
                        }
                    }
                } else {
                    w120[i] = 0.0f;
                }
            }
        }
        if (fl & 3) {
            unsigned long col = fn_80026B40(ABGR_u32_Mul(*(unsigned long*)(L + 0xC0), *(float*)(L + 0xC8)));
            if (fl & 0x10) {
                if (fl & 1) arg0->n474 = ABGR_u32_Interpol2ColorsLerp(arg0->n474, col, w120[i]);
                if (fl & 2) arg0->n478 = ABGR_u32_Interpol2ColorsLerp(arg0->n478, col, w120[i]);
            } else {
                ABGR_ t;
                t.v = ABGR_u32_Interpol2ColorsLerp(0xFFFFFFFF, col, w120[i]);
                if (fl & 1) {
                    if (fl & 8) m40 = ABGR_Min(m40, t);
                    else m40.v = K3D_u32MulColor(m40.v, t.v);
                }
                if (fl & 2) {
                    if (fl & 8) m3C = ABGR_Min(m3C, t);
                    else m3C.v = K3D_u32MulColor(m3C.v, t.v);
                }
            }
        }
    }
    arg0->n474 = K3D_u32MulColor(arg0->n474, m40.v);
    arg0->n478 = K3D_u32MulColor(arg0->n478, m3C.v);
    if (arg0->uA8 != 0) {
        fn_8026A560(arg0, lights168, scratch, cnt48, cnt44, lights144, w120);
    }

    // pass 2: each selected light, tinted by the modifiers whose mask matches it
    first = 1;
    for (i = 0, off = 0; i < cnt48; i++, off += 4) {
        light = lights168[i];
        L = (char*)light;
        if (first) {
            first = 0;
            MTH_TrMatrixInvert(&tr190, (const MTH_tt_TrMatrix*)arg0->p440);
            fn_800BA048(&m58, &tr190);
            fn_8003A818(&mE0, &tr190);
            lbl_804C18E8[0] = fn_80016250(mE0.m[0][0]);
            lbl_804C18E8[1] = fn_80016250(mE0.m[1][1]);
            lbl_804C18E8[2] = fn_80016250(mE0.m[2][2]);
        }
        fn_800BA048(&mE0, L + 0x28);
        MTH_Matrix33MulTr(&lbl_804C18F8, (const MTH_tt_Matrix44*)&mE0.m, &mE0.t, &m58);
        lbl_8054E108 = 0xFFFFFFFF;
        for (k = 0; k < cnt44; k++) {
            K3D_LightInstance* mlight = lights144[k];
            char* M = (char*)mlight;
            if (*(unsigned char*)(M + 0xB8) == 0xB) {
                LIG_Mod_* mod = *(LIG_Mod_**)(M + 0xD0);
                unsigned char fl = mod->flags;
                if (!(fl & 0x10) && (mod->mask & *(unsigned char*)(L + 0xC4))) {
                    ABGR_ t;
                    t.v = ABGR_u32_Interpol2ColorsLerp(
                        0xFFFFFFFF, fn_80026B40(ABGR_u32_Mul(*(unsigned long*)(M + 0xC0), *(float*)(M + 0xC8))), w120[k]);
                    if (fl & 8) *(ABGR_*)&lbl_8054E108 = ABGR_Min(*(ABGR_*)&lbl_8054E108, t);
                    else lbl_8054E108 = K3D_u32MulColor(lbl_8054E108, t.v);
                }
            }
        }
        if (*(unsigned char*)(L + 0xC4) & arg0->uBC) {
            unsigned long b;
            for (b = 0; b < 8; b++) {
                if (*(unsigned char*)(L + 0xC4) & (1 << b)) {
                    unsigned long c = lbl_8054E108;
                    unsigned char kk = (unsigned char)(255.0f * arg0->f70[b]);
                    unsigned long r;
                    if (kk == 0xFF) r = c;
                    else if (kk == 0) r = 0;
                    else r = ((((c & 0xFF000000) >> 8) * kk) & 0xFF000000) +
                             (((((c & 0xFF0000) * kk) >> 8) & 0xFF0000) +
                              ((((c & 0xFF) * kk) >> 8) + ((((c & 0xFF00) * kk) >> 8) & 0xFF00)));
                    lbl_8054E108 = r;
                }
            }
        }
        switch (*(unsigned char*)(L + 0xB8)) {
        case 0:
            ((K3D_S*)arg0)->LIG_SetOmniWiiHW(light);
            break;
        case 3:
            ((K3D_S*)arg0)->LIG_SetDirectAttenuateWiiHW(light);
            break;
        case 2:
            ((K3D_S*)arg0)->LIG_SetDirectWiiHW(light);
            break;
        case 4:
            ((K3D_S*)arg0)->LIG_SetSpotWiiHW(light);
            break;
        case 10: {
            char* t3 = *(char**)(L + 0xD0);
            arg0->f98 = *(float*)(t3 + 0x38) + *(float*)(L + 0xB0);
            arg0->f9C = *(float*)(t3 + 0x3C) + *(float*)(L + 0xB0);
            arg0->uA0 = ABGR_u32_Mul(*(unsigned long*)(L + 0xC0), *(float*)(L + 0xC8));
            arg0->uA0 = fn_80026B40(arg0->uA0);
            break;
        }
        }
    }
}

// 0x802694D0
unsigned long K3D_u32MulColor(unsigned long c, unsigned long m) {
    if (m == 0xFFFFFFFF) return c;
    if (m == 0) return 0;
    return ((((c & 0xFF000000) >> 8) * ((m & 0xFF000000) >> 24)) & 0xFF000000) +
           (((((c & 0xFF0000) * ((m & 0xFF0000) >> 16)) >> 8) & 0xFF0000) +
            ((((c & 0xFF) * (m & 0xFF)) >> 8) + ((((c & 0xFF00) * ((m & 0xFF00) >> 8)) >> 8) & 0xFF00)));
}
