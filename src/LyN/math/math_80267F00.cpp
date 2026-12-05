// K3D light functions (main.dol 0x80267F00-0x8026954C, packet D0277, part of a larger TU).
// Not written yet: fn_80268ED4 (K3D::LIG_Compute, 1532 bytes) and fn_8026954C (ScanModifiersLights, 1944 bytes).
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
extern "C" unsigned long fn_80268BCC(unsigned long c, unsigned long kk);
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

// NONMATCHING: 84% stack layout and branch shape of the flag blend (logic verified)
// 0x80267F40
long InitLightColorAndPos(K3D_LightInstance* light, unsigned long flags) {
    char* L = (char*)light;
    unsigned long c;
    if (lbl_8054E10C >= 8) return 0;
    c = fn_80026B40(*(unsigned long*)(L + 0xC0));
    if (!(*(unsigned long*)(L + 0xBC) & 0x10)) c &= 0xFFFFFF00;
    if (!(*(unsigned long*)(L + 0xBC) & 0x20)) c &= 0xFF;
    if (flags == 0xFFFFFFFF) {
    } else if (flags == 0) {
        c = 0;
    } else {
        c = (((((c & 0xFF000000) >> 8) * ((flags & 0xFF000000) >> 24)) & 0xFF000000)) +
            (((((c & 0xFF0000) * ((flags & 0xFF0000) >> 16)) >> 8) & 0xFF0000)) +
            (((((c & 0xFF00) * ((flags & 0xFF00) >> 8)) >> 8) & 0xFF00)) +
            (((c & 0xFF) * (flags & 0xFF)) >> 8);
    }
    {
        float s = *(float*)(L + 0xC8);
        if (s <= lbl_8054F078) {
            unsigned char k = (unsigned char)(long)(lbl_8054F1B0 * s);
            if (k == 0xFF) {
            } else if (k == 0) {
                c = 0;
            } else {
                c = (((((c & 0xFF000000) >> 8) * k) & 0xFF000000)) +
                    (((((c & 0xFF0000) * k) >> 8) & 0xFF0000)) +
                    (((((c & 0xFF00) * k) >> 8) & 0xFF00)) +
                    (((c & 0xFF) * k) >> 8);
            }
        } else {
            float fb = (float)(c & 0xFF) * s;
            float fg = (float)((c & 0xFF00) >> 8) * s;
            float fr = (float)((c & 0xFF0000) >> 16) * s;
            float fa = (float)((c & 0xFF000000) >> 24) * s;
            if (fb > lbl_8054F1B0) fb = lbl_8054F1B0;
            if (fg > lbl_8054F1B0) fg = lbl_8054F1B0;
            if (fr > lbl_8054F1B0) fr = lbl_8054F1B0;
            if (fa > lbl_8054F1B0) fa = lbl_8054F1B0;
            unsigned long g = fn_802A61DC(fg);
            unsigned long b = fn_802A61DC(fb);
            unsigned long r = fn_802A61DC(fr);
            unsigned long a = fn_802A61DC(fa);
            c = (a << 24) + ((r & 0xFF) << 16) + ((g & 0xFF) << 8) + b;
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
    GXInitLightPos((char*)lbl_8054E178 + 0x20000 + ((lbl_8054E10C - 1) << 6) - 0x4F40, lbl_804C1938.x, lbl_804C1938.y, lbl_804C1938.z);
    GXInitLightDir((char*)lbl_8054E178 + 0x20000 + ((lbl_8054E10C - 1) << 6) - 0x4F40, lbl_804C1944.x, lbl_804C1944.y, lbl_804C1944.z);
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
extern "C" void fn_80268450(K3D_S* self, K3D_LightInstance* light) {
    self->LIG_SetSpotWiiHW(light);
}

// NONMATCHING: 97% stack slot order of the attn struct (logic verified)
// 0x80268454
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
    GXInitLightAttn(LIG_ObjPtr(), lbl_8054F078, lbl_8054F060, lbl_8054F060, attn.aC, attn.a10, attn.a14);
}

// 0x80268534 (thunk: tail call to K3D_S::LIG_SetOmniWiiHW)
extern "C" void fn_80268534(K3D_S* self, K3D_LightInstance* light) {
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
extern "C" void fn_802685AC(K3D_S* self, K3D_LightInstance* light) {
    self->LIG_SetDirectAttenuateWiiHW(light);
}

// NONMATCHING: 99% register order of the paired-single position math (logic verified)
// 0x802685B0
void K3D_S::LIG_SetDirectWiiHW(K3D_LightInstance* light) {
    WII_tt_LightAttn_ attn;
    ComputeCommon(light);
    {
        register char* dirp = (char*)&lbl_804C1944;
        register char* posp = (char*)&lbl_804C1938;
        register float kk = lbl_8054FB98;
        asm {
            psq_l f2, 0(dirp), 0, 0
            psq_l f1, 8(dirp), 1, 0
            ps_muls0 f2, f2, kk
            ps_muls0 f0, f1, kk
            psq_st f2, 0(posp), 0, 0
            psq_st f0, 8(posp), 1, 0
        }
    }
    {
        register char* posp = (char*)&lbl_804C1938;
        register char* cp = (char*)fn_802A2B20(lbl_8054E194);
        asm {
            psq_l f0, 0(posp), 0, 0
            psq_l f2, 0(cp), 0, 0
            psq_l f1, 8(posp), 1, 0
            ps_add f0, f0, f2
            psq_st f0, 0(posp), 0, 0
            psq_l f0, 8(cp), 1, 0
            ps_add f0, f1, f0
            psq_st f0, 8(posp), 1, 0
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
extern "C" void fn_80268680(K3D_S* self, K3D_LightInstance* light) {
    self->LIG_SetDirectWiiHW(light);
}

// NONMATCHING: 74% extra 5 instructions in the cone branch, register allocation (logic verified)
// 0x80268684
void LIG_ComputeSpot_Wii(K3D_LightInstance* light, WII_tt_LightAttn_* attn) {
    float zero = lbl_8054F060;
    float one = lbl_8054F078;
    char* P = *(char**)((char*)light + 0xD0);
    float t = lbl_804C18E8[2] + (lbl_804C18E8[0] + lbl_804C18E8[1]);
    float R = *(float*)(P + 0x1C) * (lbl_8054FCBC * t);
    float h = lbl_8054F0DC * R;
    float Q = h * h;
    float c;
    if (Q <= zero) return;
    if (lbl_8054E178->b0BE == 0) {
        attn->aC = one;
        attn->a10 = zero;
        attn->a14 = one / Q;
    } else {
        float R2 = R * R;
        float k2 = lbl_8054F07C / R;
        float k8 = lbl_8054F1F0 / R2;
        attn->aC = one;
        attn->a10 = k2;
        attn->a14 = k8;
    }
    if (*(float*)(P + 0x20) <= lbl_8054F260) {
        c = fn_8018D6BC(*(float*)(P + 0x24));
        {
            float om = one - c;
            if (om != zero) {
                float inv = one / om;
                attn->a8 = zero;
                attn->a4 = inv;
                attn->a0 = -c * inv;
            } else {
                attn->a0 = lbl_8054FB98;
                attn->a4 = lbl_8054F8AC;
                attn->a8 = zero;
            }
        }
        return;
    }
    if (*(float*)(P + 0x20) < *(float*)(P + 0x24)) {
        float x = lbl_8054FF20 + *(float*)(P + 0x20);
        if (x <= lbl_8054F354) {
            c = fn_8018D6BC(x);
            {
                float om = one - c;
                float om2 = om * om;
                if (om2 != zero) {
                    float k = one / om2;
                    float cm2 = c - lbl_8054F07C;
                    attn->a4 = lbl_8054F07C * k;
                    attn->a0 = cm2 * (k * c);
                    attn->a8 = -k;
                } else {
                    attn->a0 = lbl_8054FB98;
                    attn->a4 = lbl_8054FCA8;
                    attn->a8 = lbl_8054FB98;
                }
            }
            return;
        }
    }
    c = fn_8018D6BC(*(float*)(P + 0x20));
    attn->a0 = lbl_8054FA84 * c;
    attn->a4 = lbl_8054F8F8;
    attn->a8 = zero;
}

// NONMATCHING: 75% constant reloads at the tail and register allocation (logic verified)
// 0x80268850
void LIG_ComputeDirectAttenuate_Wii(K3D_LightInstance* light, WII_tt_LightAttn_* attn) {
    float zero = lbl_8054F060;
    float one = lbl_8054F078;
    char* ld = *(char**)((char*)light + 0xD0);
    float t = lbl_804C18E8[2] + (lbl_804C18E8[0] + lbl_804C18E8[1]);
    float R = *(float*)(ld + 0x1C) * (lbl_8054FCBC * t);
    float h, Q;
    if (R <= zero) return;
    h = lbl_8054F0DC * R;
    Q = h * h;
    if (lbl_8054E178->b0BE == 0) {
        attn->aC = one;
        attn->a10 = zero;
        if (zero != Q) attn->a14 = one / Q;
        else attn->a14 = lbl_8054F8AC;
    } else {
        attn->aC = one;
        if (zero != Q) {
            attn->a10 = lbl_8054F07C / R;
            attn->a14 = lbl_8054F1F0 / (R * R);
        } else {
            attn->a10 = lbl_8054F258;
            attn->a14 = lbl_8054F8AC;
        }
    }
    if (lbl_8054F060 != Q) attn->a14 = lbl_8054F078 / Q;
    else attn->a14 = lbl_8054F8AC;
    attn->a0 = lbl_8054F060;
    attn->a4 = lbl_8054F078;
    attn->a8 = lbl_8054F060;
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

// NONMATCHING: 74% register allocation and constant schedule (logic verified)
// 0x80268978
void LIG_ComputeOmni_Wii(K3D_LightInstance* light, WII_tt_LightAttn_* attn) {
    float zero = lbl_8054F060;
    float one = lbl_8054F078;
    char* ld = *(char**)((char*)light + 0xD0);
    float t = lbl_804C18E8[2] + (lbl_804C18E8[0] + lbl_804C18E8[1]);
    float R = *(float*)(ld + 0xC) * (lbl_8054FCBC * t);
    float q;
    if (R <= zero) return;
    attn->a0 = one;
    attn->a4 = zero;
    attn->a8 = zero;
    q = lbl_8054F0DC * R;
    if (lbl_8054E178->b0BE == 0) {
        float qq = q * q;
        attn->aC = one;
        attn->a10 = zero;
        if (zero != qq) attn->a14 = one / qq;
        else attn->a14 = lbl_8054F8AC;
    } else {
        attn->aC = one;
        if (zero != R) {
            attn->a10 = lbl_8054F07C / R;
            attn->a14 = lbl_8054F1F0 / (R * R);
        } else {
            attn->a10 = lbl_8054F258;
            attn->a14 = lbl_8054F8AC;
        }
    }
}

// NONMATCHING: 72% branch layout and register allocation of the distance terms (logic verified)
// 0x80268A4C
extern "C" unsigned long fn_80268A4C(K3D_LightInstance* light) {
    char* L = (char*)light;
    char* S = lbl_8054E178->p430;
    float range;
    float dist;
    unsigned long r31;
    if (S == 0) return lbl_8054E108;
    if (*(unsigned long*)(S + 0x14) & 0x02000000) {
        unsigned char kind = *(unsigned char*)(L + 0xB8);
        if (kind == 2 || kind == 0xD || kind == 0) {
            return fn_80268BCC(lbl_8054E108, *(unsigned char*)(S + 0xD0));
        }
        if (kind != 3 && kind != 0xC && kind != 4) return lbl_8054E108;
    } else {
        return fn_80268BCC(lbl_8054E108, *(unsigned char*)(S + 0xD0));
    }
    range = *(float*)(*(char**)(L + 0xD0) + 0x1C);
    {
        MTH_tt_Vector3 tmp;
        tmp.x = *(float*)(L + 0xA8) - *(float*)(S + 0xA8);
        tmp.y = *(float*)(L + 0xAC) - *(float*)(S + 0xAC);
        tmp.z = *(float*)(L + 0xB0) - *(float*)(S + 0xB0);
        r31 = *(unsigned char*)(S + 0xD0);
        dist = PSVECMag(&tmp);
    }
    if (dist < range) return 0;
    if (dist < lbl_8054FF24 * range) return fn_80268BCC(lbl_8054E108, r31);
    {
        float v = lbl_8054FF28;
        float f = (float)r31;
        return fn_80268BCC(lbl_8054E108, (unsigned char)(long)(f * (v + dist * (-v / range))));
    }
}

// NONMATCHING: 86% register allocation of the blend terms (logic verified)
// 0x80268BCC
extern "C" unsigned long fn_80268BCC(unsigned long c, unsigned long kk) {
    unsigned char k = (unsigned char)kk;
    if (k == 0xFF) return c;
    if (k == 0) return 0;
    return (((((c & 0xFF000000) >> 8) * k) & 0xFF000000)) +
           (((((c & 0xFF0000) * k) >> 8) & 0xFF0000)) +
           (((((c & 0xFF00) * k) >> 8) & 0xFF00)) +
           (((c & 0xFF) * k) >> 8);
}

// NONMATCHING: 74% branch layout and register allocation; 44 bytes short (logic verified)
// 0x80268C2C
long LIG_ObjAcceptHWL() {
    K3D_S* S = lbl_8054E178;
    K3D_Src* src;
    unsigned long* P;
    long r8 = -1;
    if (((K3D_Fld18*)S->p8E4)->u18 != 0) {
        unsigned long k = ((K3D_Fld38*)S->p42C)->u38;
        if (k == 0) {
            S->f4D8 = 0;
            return 1;
        }
        if (k == 2) {
            S->f4D8 = 1;
            return 1;
        }
    }
    S->f4D8 = 0;
    src = (K3D_Src*)S->p430;
    if (src == 0) goto E00;
    if (!(src->u10 & 0x40000000)) goto E00;
    P = S->p19E5C;
    if (P == 0) goto E00;
    if (!(S->f418 & 0x40)) goto E00;
    if ((S->f424 & 0x08) && src->s104 != -1 && (*P & 0x00801008)) {
        r8 = (src->uD3 & 1) == 0;
        S->f4D8 = S->f4D8 + 2;
    }
    if ((S->f424 & 0x10) && src->s108 != -1) {
        unsigned long p = *P;
        if ((p & 0x2000) || (p & 0x01000000)) {
            r8 = (S->f4D8 == 2) ? -1 : 1;
            S->f4D8 = S->f4D8 + 3;
        }
    }
    if (r8 != -1) {
        long s5 = r8 * 0xFF;
        if (src->s114 == 0) r8 = 1;
        {
            float f3 = lbl_8054F1B0;
            float f1 = lbl_8054F0DC;
            float f2 = ((float*)((char*)src + 0x10C))[r8];
            float f0 = src->f118;
            long v1 = (long)(f3 * f0 + f1);
            long v2 = (long)(f3 * f2 + f1);
            if (v1 == s5) {
                if (v2 == 0) S->f4D8 = 4;
                else if (v2 == 0xFF) S->f4D8 = 1;
            }
        }
    }
E00:
    if (src->uCE == 0) {
        if (!(src->u10 & 0x20000000)) return 0;
    }
    if (S->f418 & 0x01000000) return 0;
    return 1;
}

// 0x80268E60
unsigned long K3D::LIG_u32_ComputeSelectLight(K3D_LightInstance*** pp) {
    if (lbl_8054E178->n19E6C == 0) {
        if (!LIG_ObjAcceptHWL()) return 0;
    }
    return LIG_u32_Select(*pp, 8, 0, 0x3c1d, 0, 0);
}

// NONMATCHING: 81% register allocation of the blend terms (logic verified)
// 0x802694D0
unsigned long K3D_u32MulColor(unsigned long c, unsigned long m) {
    if (m == 0xFFFFFFFF) return c;
    if (m == 0) return 0;
    return (((((c & 0xFF000000) >> 8) * ((m & 0xFF000000) >> 24)) & 0xFF000000)) +
           (((((c & 0xFF0000) * ((m & 0xFF0000) >> 16)) >> 8) & 0xFF0000)) +
           (((((c & 0xFF00) * ((m & 0xFF00) >> 8)) >> 8) & 0xFF00)) +
           (((c & 0xFF) * (m & 0xFF)) >> 8);
}
