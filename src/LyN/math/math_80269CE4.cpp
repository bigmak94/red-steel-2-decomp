// Light (LIG / K3D_light) functions and small MTH/ABGR helpers, main.dol 0x80269CE4-0x8026BB98 (packet D0269,
// part of a larger TU).
// K3D_light record layout (0x28 bytes, from the ctor and Duplicate):
//   +0x00 u8 kind (switch selector for the parameter block), +0x04 u32 flags (0x10000 = has secondary record),
//   +0x08 u32, +0x0C u8, +0x10 float (1.0 in the ctor), +0x14 u32, +0x18 data (per-kind parameter block),
//   +0x1C secondary record pointer (0x18 bytes: flags, +4, u8 +8, float +0xC, u32 +0x10, data +0x14).
// Per-kind block sizes: 0,2,3 -> 0x20 (kind 2 = none), 4 -> 0x28, 5/13 -> 0x18, 6 -> 0x48, 7 -> 0x50, 9 -> 0xA0,
// 10 -> 0x40, 11 -> 0x70, 12 -> 0x38; kinds 1 and 8 have no block. Kinds 6 and 7 zero one word of the block.
#include "LyN/lyn.h"

extern "C" void* memset(void*, int, unsigned long);
extern "C" void* memcpy(void*, const void*, unsigned long);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long flags);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_80268ED4(void* self);
extern char lbl_804A807C[0x480];

// 0x80269CE4: component-wise minimum of two ABGR colours (one byte per channel).
struct ABGR_ {
    unsigned char b[4];        // +0 low byte .. +3 top byte
    ABGR_& operator=(const ABGR_& o);   // out of line (__as__5ABGR_FRC5ABGR_)
};
ABGR_ ABGR_Min(ABGR_ a, ABGR_ b) {
    ABGR_ r;
    unsigned char v;
    v = b.b[0]; if (a.b[0] < v) v = a.b[0]; r.b[0] = v;
    v = b.b[1]; if (a.b[1] < v) v = a.b[1]; r.b[1] = v;
    v = b.b[2]; if (a.b[2] < v) v = a.b[2]; r.b[2] = v;
    v = b.b[3]; if (a.b[3] < v) v = a.b[3]; r.b[3] = v;
    return r;
}

// 0x80269D54: MTH_tt_Box copy (9 words)
struct MTH_tt_Box {
    unsigned long w[9];
    MTH_tt_Box& operator=(const MTH_tt_Box& o);
};
MTH_tt_Box& MTH_tt_Box::operator=(const MTH_tt_Box& o) {
    unsigned long* d = w;
    const unsigned long* s = o.w;
    d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3]; d[4] = s[4];
    d[5] = s[5]; d[6] = s[6]; d[7] = s[7]; d[8] = s[8];
    return *this;
}

struct MTH_tt_Sphere { unsigned long w[4]; };
struct K3D_LightInstance {
    char p0[4];
    void* obj;                 // +0x04 shape object (vptr at obj+4)
    char p1[0x28 - 0x08];
    char pos[0xB8 - 0x28];     // +0x28 position passed to the shape query
    unsigned char b8;          // +0xB8 light type (shift count into the mask)
    unsigned char b9;          // +0xB9 group
    char pBA[2];
    unsigned long bc;          // +0xBC exclusion mask
    char pC0[1];
    unsigned char c1;          // +0xC1 (score weights: c1 + c2 + c3)
    unsigned char c2;          // +0xC2
    unsigned char c3;          // +0xC3
    unsigned char c4;          // +0xC4 flags
    char pC5[3];
    float c8;                  // +0xC8 score scale
    char pCC[4];
    void* d0;                  // +0xD0 type data (first word 100 = skip)
};
struct K3D_RenderList { char p0[4]; K3D_LightInstance** arr; unsigned long count; };

class K3D {
public:
    void LIG_InitLights();
    void LIG_InitColors(unsigned long c);
    K3D_LightInstance* LIG_EnumBy_(const K3D_RenderList& rl, unsigned long* idx, unsigned long a6, unsigned long a7,
                                   unsigned long a8, unsigned short a9) const;
    // NOTE: EnumBy's a9 and FindMostInfluentLights' d are unsigned char in RS2 (see FindMostInfluentLights).
    unsigned long LIG_u32_Select(K3D_LightInstance** pp, unsigned long a2, unsigned long a3, unsigned long a4,
                                 unsigned long a5, unsigned long a6);
    unsigned long LIG_u32_Select(unsigned long* n1, K3D_LightInstance** p1, unsigned long* n2, K3D_LightInstance** p2,
                                 unsigned long maxc, unsigned long flag, unsigned long mask, unsigned long c4,
                                 unsigned long c5, unsigned long c6, float* out);
    unsigned long LIG_u32_FindMostInfluentLights(const K3D_RenderList& rl, unsigned long a, unsigned long b,
                                                 unsigned long c, unsigned short d, MTH_tt_Box box,
                                                 K3D_LightInstance** out, unsigned long e, unsigned long f, float* g);
    unsigned long LIG_u32_FindMostInfluentLights(const K3D_RenderList& rl, unsigned long a, unsigned long b,
                                                 unsigned long c, unsigned short d, MTH_tt_Sphere sph,
                                                 K3D_LightInstance** out, unsigned long e, unsigned long f, float* g);
    char p0[0xBD];
    unsigned char bd;          // +0xBD
    char pBE[0xC1 - 0xBE];
    unsigned char c1;          // +0xC1
    unsigned char c2;          // +0xC2
    char pC3[0x430 - 0xC3];
    void* r430;                // light source of the current view (K3D_LightSrc)
    char p1[0x45C - 0x434];
    unsigned long r45C;
    unsigned long r460;
    unsigned long r464;
    char p2[0x89C - 0x468];
    unsigned long r89C;
    char p3[0x8E8 - 0x8A0];
    void* r8E8;                // render list owner (render list at +0x3F8)
};

// Light source record at K3D+0x430 (the query shape comes from the object at +4).
struct K3D_LightSrc {
    char p0[4];
    void* obj;                 // +0x04 shape object (vptr at obj+4, flags at obj+8)
    unsigned long flags;       // +0x08 bits 0/1/2: negate the box axes x/y/z
    char p1[0x28 - 0x0C];
    char pos[0xCE - 0x28];     // +0x28 centre/position passed by pointer to the shape query
    unsigned char ce;          // +0xCE light group mask (passed as ce & 0xFF: no clrlwi 16 for the u16 parameter)
};
struct K3D_LightObj_ { char p0[4]; void* vptr; unsigned long flags; };

extern K3D* lbl_8054E178;

// Light volume object (a K3D_light's bounding shape): one header word, then the vtable pointer at +4 and flags at
// +8 (bit 0 = sphere volume, else box). Slots used here: 0x40 box of a position, 0x4C sphere of a position,
// 0x50 / 0x54 "position inside box / sphere" tests (slot offset = 8 + 4 * index).
struct LIG_VolumeHdr_ { unsigned long w0; };
class LIG_Volume_ : public LIG_VolumeHdr_ {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void GetBox(void* pos, void* out);                // 0x40
    virtual void v15(); virtual void v16();
    virtual void GetSphere(void* pos, void* out);             // 0x4C
    virtual unsigned long IsInBox(void* pos, void* box);      // 0x50
    virtual unsigned long IsInSphere(void* pos, void* sph);   // 0x54
    unsigned long flags;                                      // +0x08
};

// Virtual shape test (slot 0x50): nonzero when the light's position is inside the box.
inline unsigned long LIG_ShapeTest(void* obj, void* pos, void* box) {
    return ((LIG_Volume_*)obj)->IsInBox(pos, box);
}

// Virtual shape query: 0x40 box, 0x4C sphere.
inline void LIG_ShapeQuery(void* obj, unsigned long slot, void* in, void* out) {
    if (slot == 0x40) ((LIG_Volume_*)obj)->GetBox(in, out);
    else ((LIG_Volume_*)obj)->GetSphere(in, out);
}

// Virtual shape test (slot 0x54): the sphere variant of LIG_ShapeTest.
inline unsigned long LIG_SphereTest(void* obj, void* pos, void* sph) {
    return ((LIG_Volume_*)obj)->IsInSphere(pos, sph);
}

// NONMATCHING: 98.4% the global load is scheduled after the +0xCE byte load (logic verified)
// 0x80269DA0 (sphere or box from the source, then FindMostInfluentLights)
unsigned long K3D::LIG_u32_Select(K3D_LightInstance** pp, unsigned long a2, unsigned long a3, unsigned long a4,
                                  unsigned long a5, unsigned long a6) {
    K3D_LightSrc* src = (K3D_LightSrc*)lbl_8054E178->r430;
    const K3D_RenderList* list = (const K3D_RenderList*)((char*)lbl_8054E178->r8E8 + 0x3F8);
    unsigned long r29 = a6 | 0xC;
    if (src == 0) return 0;
    void* obj = src->obj;
    if (obj == 0) return 0;
    if (((K3D_LightObj_*)obj)->flags & 1) {
        MTH_tt_Sphere sph;
        LIG_ShapeQuery(obj, 0x4C, src->pos, &sph);
        MTH_tt_Sphere copy = sph;
        return lbl_8054E178->LIG_u32_FindMostInfluentLights(*list, a4, a5, r29, (src->ce & 0xFF), copy, pp, a2, a3, 0);
    }
    MTH_tt_Box box;
    LIG_ShapeQuery(obj, 0x40, src->pos, &box);
    float* f = (float*)&box;
    K3D* k = lbl_8054E178;
    if (((K3D_LightSrc*)k->r430)->flags & 1) {
        float t = f[6];
        f[6] = -f[3];
        f[3] = -t;
    }
    if (((K3D_LightSrc*)k->r430)->flags & 2) {
        float t = f[7];
        f[7] = -f[4];
        f[4] = -t;
    }
    if (((K3D_LightSrc*)k->r430)->flags & 4) {
        float t = f[8];
        f[8] = -f[5];
        f[5] = -t;
    }
    MTH_tt_Box boxCopy = box;
    return k->LIG_u32_FindMostInfluentLights(*list, a4, a5, r29, (src->ce & 0xFF), boxCopy, pp, a2, a3, 0);
}

// NONMATCHING: 98.4% the global load is scheduled after the +0xCE byte load (logic verified block by block)
// 0x80269F94: two-list selection of the lights of the current source. flag == 0: collect the lights that pass the
// shape test into p1 (mask bit set in mask) or p2; otherwise score the lights (FindMostInfluentLights) into both.
unsigned long K3D::LIG_u32_Select(unsigned long* n1, K3D_LightInstance** p1, unsigned long* n2, K3D_LightInstance** p2,
                                  unsigned long maxc, unsigned long flag, unsigned long mask, unsigned long c4,
                                  unsigned long c5, unsigned long c6, float* out) {
    MTH_tt_Sphere sph;
    MTH_tt_Box box;
    K3D_LightSrc* src = (K3D_LightSrc*)lbl_8054E178->r430;
    *n1 = 0;
    *n2 = 0;
    const K3D_RenderList* list = (const K3D_RenderList*)((char*)lbl_8054E178->r8E8 + 0x3F8);
    unsigned long rmask = mask | c4;
    c6 |= 0xC;
    if (src == 0) return 0;
    if (flag == 0) {
        unsigned long idx = 0;
        K3D_LightInstance* L = LIG_EnumBy_(*list, &idx, rmask, (unsigned char)c5, c6, (src->ce & 0xFF));
        if (L == 0) return 0;
        void* obj = src->obj;
        if (obj == 0) return 0;
        if (((LIG_Volume_*)obj)->flags & 1) {
            ((LIG_Volume_*)obj)->GetSphere(src->pos, &sph);
            for (; L != 0; L = LIG_EnumBy_(*list, &idx, rmask, (unsigned char)c5, c6, (src->ce & 0xFF))) {
                if (L->obj != 0 && !((LIG_Volume_*)L->obj)->IsInSphere(L->pos, &sph)) continue;
                if ((1UL << L->b8) & mask) {
                    if (*n1 < maxc) p1[(*n1)++] = L;
                } else {
                    if (*n2 < maxc) p2[(*n2)++] = L;
                }
                if (*n1 >= maxc && *n2 >= maxc) return *n1 + *n2;
            }
        } else {
            ((LIG_Volume_*)obj)->GetBox(src->pos, &box);
            float* f = (float*)&box;
            K3D* k = lbl_8054E178;
            if (((K3D_LightSrc*)k->r430)->flags & 1) {
                float t = f[6];
                f[6] = -f[3];
                f[3] = -t;
            }
            if (((K3D_LightSrc*)k->r430)->flags & 2) {
                float t = f[7];
                f[7] = -f[4];
                f[4] = -t;
            }
            if (((K3D_LightSrc*)k->r430)->flags & 4) {
                float t = f[8];
                f[8] = -f[5];
                f[5] = -t;
            }
            for (; L != 0; L = LIG_EnumBy_(*list, &idx, rmask, (unsigned char)c5, c6, (src->ce & 0xFF))) {
                if (L->obj != 0 && !((LIG_Volume_*)L->obj)->IsInBox(L->pos, &box)) continue;
                if ((1UL << L->b8) & mask) {
                    if (*n1 < maxc) p1[(*n1)++] = L;
                } else {
                    if (*n2 < maxc) p2[(*n2)++] = L;
                }
                if (*n1 >= maxc && *n2 >= maxc) return *n1 + *n2;
            }
        }
        return *n1 + *n2;
    }
    void* obj = src->obj;
    if (obj == 0) return 0;
    if (((LIG_Volume_*)obj)->flags & 1) {
        ((LIG_Volume_*)obj)->GetSphere(src->pos, &sph);
        *n1 = lbl_8054E178->LIG_u32_FindMostInfluentLights(*list, mask, c5, c6, (src->ce & 0xFF), sph, p1, maxc, flag, out);
        *n2 = lbl_8054E178->LIG_u32_FindMostInfluentLights(*list, c4, c5, c6, (src->ce & 0xFF), sph, p2, maxc, flag, 0);
    } else {
        ((LIG_Volume_*)obj)->GetBox(src->pos, &box);
        float* f = (float*)&box;
        K3D* k = lbl_8054E178;
        if (((K3D_LightSrc*)k->r430)->flags & 1) {
            float t = f[6];
            f[6] = -f[3];
            f[3] = -t;
        }
        if (((K3D_LightSrc*)k->r430)->flags & 2) {
            float t = f[7];
            f[7] = -f[4];
            f[4] = -t;
        }
        if (((K3D_LightSrc*)k->r430)->flags & 4) {
            float t = f[8];
            f[8] = -f[5];
            f[5] = -t;
        }
        *n1 = k->LIG_u32_FindMostInfluentLights(*list, mask, c5, c6, (src->ce & 0xFF), box, p1, maxc, flag, out);
        *n2 = lbl_8054E178->LIG_u32_FindMostInfluentLights(*list, c4, c5, c6, (src->ce & 0xFF), box, p2, maxc, flag, 0);
    }
    return *n1 + *n2;
}

// 0x8026A550
void K3D::LIG_InitLights() {
    r464 = r460;
    r45C = r460;
    fn_80268ED4(this);
}

// Light attenuation block filled by the LIG_Compute*_Wii helpers (0x18 bytes on the stack): coefficients at +0xC/+0x10/+0x14.
struct WII_tt_LightAttn_ { char p0[0xC]; float a0; float a1; float a2; };   // 0x18 bytes (math_80267F00.cpp)
struct LIG_TypeData_ { char p0[0x6C]; unsigned char b6C; unsigned char b6D; };
extern unsigned long lbl_8054E108;        // accumulated ABGR colour of the current light (4 bytes)
extern "C" unsigned long fn_80026B40(unsigned long c);
unsigned long ABGR_u32_Mul(unsigned long c, float t);
unsigned long ABGR_u32_Interpol2ColorsLerp(unsigned long a, unsigned long b, float t);
unsigned long K3D_u32MulColor(unsigned long a, unsigned long b);
void LIG_ComputeOmni_Wii(K3D_LightInstance* light, WII_tt_LightAttn_* out);
void LIG_ComputeDirectAttenuate_Wii(K3D_LightInstance* light, WII_tt_LightAttn_* out);
void LIG_ComputeDirect_Wii(K3D_LightInstance* light, WII_tt_LightAttn_* out);
void LIG_ComputeSpot_Wii(K3D_LightInstance* light, WII_tt_LightAttn_* out);

// 0x8026A560: accumulates the lights of one object (per light: the emissive/colour objects in objs, then the
// attenuation of the light at dist[k]) into four float channels and stores the packed ABGR result at self+0xA4.
extern "C" void fn_8026A560(void* self, K3D_LightInstance** lights, float* dist, unsigned long nLights,
                            unsigned long nObj, K3D_LightInstance** objs, float* t) {
    unsigned long outw = 0;
    float sf[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    unsigned long k = 0;
    unsigned long j;
    if (nLights != 0) {
        for (; k < nLights; k++) {
            unsigned char* col = (unsigned char*)&lbl_8054E108;   // hoisted into a callee-saved register
            lbl_8054E108 = 0xFFFFFFFF;
            for (j = 0; j < nObj; j++) {
                K3D_LightInstance* o = objs[j];
                if (o->b8 == 0xB) {
                    LIG_TypeData_* d = (LIG_TypeData_*)o->d0;
                    unsigned char fl = d->b6D;
                    if (((fl & 0x10) == 0) && ((d->b6C & lights[k]->c4) != 0)) {
                        unsigned long m = ABGR_u32_Mul(*(unsigned long*)((char*)o + 0xC0), o->c8);
                        unsigned long tmp = ABGR_u32_Interpol2ColorsLerp(0xFFFFFFFF, fn_80026B40(m), t[j]);
                        if ((fl & 8) != 0) {
                            unsigned long mn = *(unsigned long*)&lbl_8054E108;
                            *(ABGR_*)&lbl_8054E108 = ABGR_Min(*(ABGR_*)&mn, *(ABGR_*)&tmp);
                        } else {
                            lbl_8054E108 = K3D_u32MulColor(lbl_8054E108, tmp);
                        }
                    }
                }
            }
            float att;
            if (dist[k] <= 0.0f) {
                att = 0.0f;
            } else {
                WII_tt_LightAttn_ a;
                switch (lights[k]->b8) {
                case 0:
                    LIG_ComputeOmni_Wii(lights[k], &a);
                    break;
                case 3:
                case 12:
                    LIG_ComputeDirectAttenuate_Wii(lights[k], &a);
                    break;
                case 4:
                    LIG_ComputeSpot_Wii(lights[k], &a);
                    break;
                default:
                    LIG_ComputeDirect_Wii(lights[k], &a);
                    break;
                }
                if (0.0f == a.a0 && 0.0f == a.a1 && 0.0f == a.a2) {
                    att = 1.0f;
                } else {
                    att = 1.0f / (a.a2 * dist[k] * dist[k] + (a.a1 * dist[k] + a.a0));
                }
            }
            lbl_8054E108 = K3D_u32MulColor(fn_80026B40(*(unsigned long*)((char*)lights[k] + 0xC0)), lbl_8054E108);
            for (int i = 0; i < 4; i++) {
                sf[i] = att * (float)col[i] + sf[i];
            }
        }
    }
    for (int i = 0; i < 4; i++) {
        float v = sf[i];
        unsigned char c;
        if (v > 255.0f) {
            c = 0xFF;
        } else {
            c = (int)v;
        }
        ((unsigned char*)&outw)[i] = c;
    }
    *(unsigned long*)((char*)self + 0xA4) = outw;
}

// NONMATCHING: 94.9% register allocation of the count and the light pointer (logic verified)
// 0x8026A880 (const member; scans the render list from *idx with a group/flag filter)
K3D_LightInstance* K3D::LIG_EnumBy_(const K3D_RenderList& rl, unsigned long* idx, unsigned long a6, unsigned long a7,
                                    unsigned long a8, unsigned short a9) const {
    unsigned long c = (unsigned char)(c2 | ~c1);
    unsigned long n = rl.count;
    while (*idx < n) {
        K3D_LightInstance* L = rl.arr[(*idx)++];
        if (L->c4 & bd) continue;
        if (!((1UL << L->b8) & a6)) continue;
        if (L->b9 != a7) continue;
        if (L->bc & a8) continue;
        if (!(L->c4 & c & (unsigned char)a9)) continue;
        return L;
    }
    *idx = 0;
    return 0;
}

extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);  // out = a - b
extern "C" float PSVECMag(const MTH_tt_Vector3* v);   // SDK: f32 PSVECMag(const Vec*)
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

// NONMATCHING: 93.6% the target stores *out straight from the call result (stfs) and rounds a separate copy (frsp) for the
// division; here the two share one value. Also the FPR numbers of s/q/cap differ (logic verified block by block)
// 0x8026A940 (light score by the kind in +0xB8; writes the distance to *out; returns the score, FLT_MAX = none).
// Kind 0/7: distance / type radius / scale; 4: radial with a dot-product falloff; 5: distance offset by a
// radius; 6: largest of three extents; 10/11: distance over a stored radius; default: 1/scale, *out = 1.
float f32_ComputeLightScore(K3D_LightInstance* L, const MTH_tt_Vector3* v, float* out) {
    float res = 3.402822e38f;
    MTH_tt_Vector3 d;
    switch (L->b8) {
    case 0: {
        float s = L->c8 * (float)(L->c1 + L->c2 + L->c3);
        if (s) {
            fn_80010CE0(&d, (const MTH_tt_Vector3*)((char*)L + 0xA8), v);
            float dist = PSVECMag(&d);
            *out = dist;
            float den = *(float*)((char*)L->d0 + 0x1C);
            if (0.0f != den) {
                res = ((float)dist / den) / s;
            } else {
                *out = 3.402822e38f;
            }
        }
    break;
    }
    case 4: {
        float s = L->c8 * (float)(L->c1 + L->c2 + L->c3);
        if (s) {
            fn_80010CE0(&d, (const MTH_tt_Vector3*)((char*)L + 0xA8), v);
            float dist = PSVECMag(&d);
            *out = dist;
            float den = *(float*)((char*)L->d0 + 0x1C);
            if (den) {
                float q = (float)dist / den;
                float dot = MTH_f32_Vec3DotProduct((const MTH_tt_Vector3*)((char*)L + 0x78), &d);
                float m = (float)__fsel(-dot, 0.0, dot);
                res = (q / s) * (1.0f - m);
            } else {
                *out = 3.402822e38f;
            }
        }
    break;
    }
    case 5: {
        float s = L->c8 * (float)(L->c1 + L->c2 + L->c3);
        if (s) {
            fn_80010CE0(&d, (const MTH_tt_Vector3*)((char*)L + 0xA8), v);
            float dist = PSVECMag(&d);
            *out = dist;
            float q = (float)dist - *(float*)((char*)L->d0 + 0x10);
            float dot = MTH_f32_Vec3DotProduct((const MTH_tt_Vector3*)((char*)L + 0x78), &d);
            if (0.0f != *(float*)((char*)L->d0 + 0x10)) {
                float m = (float)__fsel(-dot, 0.0, dot);
                res = (q / s) * (1.0f - m);
            } else {
                *out = 3.402822e38f;
            }
        }
    break;
    }
    case 7: {
        float s = L->c8 * (float)(L->c1 + L->c2 + L->c3);
        if (s) {
            fn_80010CE0(&d, (const MTH_tt_Vector3*)((char*)L + 0xA8), v);
            float dist = PSVECMag(&d);
            *out = dist;
            float den = *(float*)((char*)L->d0 + 0x1C);
            if (den) {
                res = ((float)dist / den) / s;
            } else {
                *out = 3.402822e38f;
            }
        }
    break;
    }
    case 6: {
        float s = L->c8 * (float)(L->c1 + L->c2 + L->c3);
        if (s) {
            char* D = (char*)L->d0;
            fn_80010CE0(&d, (const MTH_tt_Vector3*)((char*)L + 0xA8), v);
            float a = *(float*)(D + 0xC);
            float b = *(float*)(D + 0x10);
            float c = *(float*)(D + 0x14);
            float mx = (float)__fsel(a - b, a, b);
            float ext = (float)__fsel(mx - c, mx, c);
            float dist = PSVECMag(&d);
            *out = dist;
            if (ext) {
                res = ((float)dist / ext) / s;
            } else {
                *out = 3.402822e38f;
            }
        }
    break;
    }
    case 0xB: {
        char* D = (char*)L->d0;
        float cap;
        if (*(unsigned long*)D == 0) {
            cap = *(float*)(D + 0x10);
        } else {
            cap = PSVECMag((const MTH_tt_Vector3*)(D + 0x3C));
        }
        if (cap) {
            fn_80010CE0(&d, (const MTH_tt_Vector3*)((char*)L + 0xA8), v);
            float dist = PSVECMag(&d);
            *out = dist;
            res = (float)dist / cap;
        } else {
            *out = 3.402822e38f;
        }
    break;
    }
    case 0xA: {
        char* D = (char*)L->d0;
        float cap;
        if (*(unsigned long*)D == 0) {
            cap = *(float*)(D + 0x10);
        } else {
            cap = PSVECMag((const MTH_tt_Vector3*)(D + 0x2C));
        }
        if (cap) {
            fn_80010CE0(&d, (const MTH_tt_Vector3*)((char*)L + 0xA8), v);
            float dist = PSVECMag(&d);
            *out = dist;
            res = (float)dist / cap;
        } else {
            *out = 3.402822e38f;
        }
    break;
    }
    default: {
        float s = L->c8 * (float)(L->c1 + L->c2 + L->c3);
        if (s) {
            res = (s != 0.0f) ? (float)__fres(s) : 0.0f;
        }
        *out = 1.0f;
    }
    }
    return res;
}

// NONMATCHING: 98.5% register numbers only: the target keeps n in r9 (the register of the loaded *cnt) and the two offset
// temps in r10/r11; here n lands in r11 and the temps in r9/r10 (logic verified)
// 0x8026AE34 (sorted insert by key a into three parallel arrays, capped at max)
void LIG_InsertLight(K3D_LightInstance* L, float a, float b, unsigned long* cnt, K3D_LightInstance** arr, float* fa,
                     float* fb, unsigned long max) {
    if (*cnt != 0) {
        unsigned long n = *cnt + 1;
        if (max <= n) n = max;
        for (unsigned long i = 0; i < n; i++) {
            if (a >= fa[i]) continue;
            unsigned long j = n - 1;
            while (j > i) {
                unsigned long k = j - 1;
                arr[j] = arr[k];
                fa[j] = fa[k];
                fb[j] = fb[k];
                j = k;
            }
            arr[i] = L;
            fa[i] = a;
            fb[i] = b;
            *cnt = n;
            return;
        }
    } else {
        arr[0] = L;
        fa[0] = a;
        fb[0] = b;
        *cnt = 1;
    }
}

// NONMATCHING: 99.8% clrlwi 16 instead of 24 on d at each EnumBy call: the real type of d (and of EnumBy's last
// parameter) is unsigned char; the R4 symbol names say Us. With both declared unsigned char (symbols ...Uc) this
// function, the other overload and both LIG_u32_Select (passing src->ce) match (logic verified).
// 0x8026AF00 (box query; the scored branch is taken when a3 != 0, otherwise lights are collected as they come)
unsigned long K3D::LIG_u32_FindMostInfluentLights(const K3D_RenderList& rl, unsigned long a, unsigned long b,
                                                  unsigned long c, unsigned short d, MTH_tt_Box box,
                                                  K3D_LightInstance** pp, unsigned long e, unsigned long f, float* g) {
    unsigned long idx = 0;
    unsigned long cnt = 0;
    float sc;
    K3D_LightInstance* L = LIG_EnumBy_(rl, &idx, a, (unsigned char)b, c, d);
    if (f != 0) {
        float* A = (float*)__alloca(e * 4);
        float* B = g;
        if (g == 0) {
            B = (float*)__alloca(e * 4);
        }
        for (unsigned long i = 0; i < e; i++) {
            A[i] = 3.402822e38f;
            B[i] = 3.402822e38f;
        }
        if (a & 0x800) {
            K3D_LightInstance* top = *(K3D_LightInstance**)((char*)lbl_8054E178->r430 + 0x174);
            if (top != 0) {
                LIG_InsertLight(top, 0.0f, 0.0f, &cnt, pp, A, B, e);
            }
        }
        for (; L != 0; L = LIG_EnumBy_(rl, &idx, a, (unsigned char)b, c, d)) {
            if (L->obj != 0) {
                if (!LIG_ShapeTest(L->obj, L->pos, &box)) continue;
            }
            if (L->b8 == 0xB) {
                if (*(unsigned long*)L->d0 == 0x64) continue;
            }
            float ret = f32_ComputeLightScore(L, (const MTH_tt_Vector3*)&box, &sc);
            LIG_InsertLight(L, ret, sc, &cnt, pp, A, B, e);
        }
    } else {
        for (; L != 0; L = LIG_EnumBy_(rl, &idx, a, (unsigned char)b, c, d)) {
            if (L->obj != 0) {
                if (!LIG_ShapeTest(L->obj, L->pos, &box)) continue;
            }
            pp[cnt++] = L;
            if (cnt >= e) return cnt;
        }
    }
    return cnt;
}

// NONMATCHING: 99.8% clrlwi 16 instead of 24 on d at each EnumBy call: the real type of d (and of EnumBy's last
// parameter) is unsigned char; the R4 symbol names say Us. With both declared unsigned char (symbols ...Uc) this
// function, the other overload and both LIG_u32_Select (passing src->ce) match (logic verified).
// 0x8026B160 (sphere query; same shape as the box variant without the axis flips and the type-11 skip)
unsigned long K3D::LIG_u32_FindMostInfluentLights(const K3D_RenderList& rl, unsigned long a, unsigned long b,
                                                  unsigned long c, unsigned short d, MTH_tt_Sphere sph,
                                                  K3D_LightInstance** pp, unsigned long e, unsigned long f, float* g) {
    unsigned long idx = 0;
    unsigned long cnt = 0;
    float sc;
    K3D_LightInstance* L = LIG_EnumBy_(rl, &idx, a, (unsigned char)b, c, d);
    if (f != 0) {
        float* A = (float*)__alloca(e * 4);
        float* B = g;
        if (g == 0) {
            B = (float*)__alloca(e * 4);
        }
        for (unsigned long i = 0; i < e; i++) {
            A[i] = 3.402822e38f;
            B[i] = 3.402822e38f;
        }
        for (; L != 0; L = LIG_EnumBy_(rl, &idx, a, (unsigned char)b, c, d)) {
            if (L->obj != 0) {
                if (!LIG_SphereTest(L->obj, L->pos, &sph)) continue;
            }
            float ret = f32_ComputeLightScore(L, (const MTH_tt_Vector3*)&sph, &sc);
            LIG_InsertLight(L, ret, sc, &cnt, pp, A, B, e);
        }
    } else {
        for (; L != 0; L = LIG_EnumBy_(rl, &idx, a, (unsigned char)b, c, d)) {
            if (L->obj != 0) {
                if (!LIG_SphereTest(L->obj, L->pos, &sph)) continue;
            }
            pp[cnt++] = L;
            if (cnt >= e) return cnt;
        }
    }
    return cnt;
}

// 0x8026B364
void K3D::LIG_InitColors(unsigned long) {
    if (r460 != 0) {
        r464 = r460;
    } else if (r89C != 0) {
        r464 = r89C;
    }
    r45C = r464;
}

// Secondary record (0x18 bytes) pointed to by K3D_light::sub.
struct K3D_light_Rec {
    unsigned long flags;       // +0x00
    unsigned long f04;         // +0x04
    unsigned char b08;         // +0x08
    float f0C;                 // +0x0C
    unsigned long f10;         // +0x10
    void* data;                // +0x14
};

struct K3D_light {
    unsigned char kind;        // +0x00
    unsigned char b1;          // +0x01
    unsigned char b2;          // +0x02
    signed char b3;            // +0x03
    unsigned long flags;       // +0x04
    unsigned long f08;         // +0x08
    unsigned char b0C;         // +0x0C
    unsigned char b0D;         // +0x0D (cleared by the loader)
    unsigned short h0E;        // +0x0E (cleared by the loader)
    float f10;                 // +0x10
    unsigned long f14;         // +0x14
    void* data;                // +0x18 per-kind parameter block
    K3D_light_Rec* sub;        // +0x1C secondary record
    unsigned long f20;         // +0x20
    unsigned long f24;         // +0x24

    K3D_light();
    ~K3D_light();
    void DestroyParams();
    static void Duplicate(K3D_light* dst, const K3D_light* src);
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

extern "C" void fn_8026B4FC(K3D_light* self);
extern "C" void fn_8026B650(K3D_light* self);
extern "C" void fn_8026B814(K3D_light* self);
extern "C" unsigned long fn_8026B818(K3D_light* self, unsigned long which);

// 0x8026B394
K3D_light::K3D_light() {
    kind = 2;
    b2 = 1;
    b3 = -1;
    b1 = 0;
    memset((char*)this + 4, 0, 0x18);
    flags = 0x21;
    f10 = 1.0f;
    f08 = 0xFFFFFF00;
    f14 = 0;
    b0C = 1;
    sub = 0;
    f20 = 0;
    f24 = 0;
    fn_8026B818(this, 0);
}

// 0x8026B430 (deleting destructor: the operator delete above is the heap free)
K3D_light::~K3D_light() {
    DestroyParams();
}

// 0x8026B488
void K3D_light::DestroyParams() {
    if (data != 0) {
        fn_800403C4(lbl_804A807C, data);
    }
    if (sub != 0) {
        if (sub->data != 0) {
            fn_800403C4(lbl_804A807C, sub->data);
        }
        fn_800403C4(lbl_804A807C, sub);
    }
}

// 0x8026B4FC (unnamed; R4: Reinit). Without a saved secondary record only kinds 6/7 clear one block word; with one,
// the header and the per-kind block are restored from it.
extern "C" void fn_8026B4FC(K3D_light* self) {
    K3D_light_Rec* s;
    if (!(self->flags & 0x10000) || (s = self->sub) == 0) {
        switch (self->kind) {
        case 6:
            *(unsigned long*)((char*)self->data + 0x40) = 0;
            break;
        case 7:
            *(unsigned long*)((char*)self->data + 0x48) = 0;
            break;
        }
    } else {
        self->flags = s->flags;
        self->f08 = s->f04;
        self->b0C = s->b08;
        self->f10 = s->f0C;
        self->f14 = s->f10;
        switch (self->kind) {
        case 0:  memcpy(self->data, s->data, 0x20); return;
        case 3:  memcpy(self->data, s->data, 0x20); return;
        case 12: memcpy(self->data, s->data, 0x38); return;
        case 13: memcpy(self->data, s->data, 0x18); return;
        case 4:  memcpy(self->data, s->data, 0x28); return;
        case 5:  memcpy(self->data, s->data, 0x18); return;
        case 6:  memcpy(self->data, s->data, 0x48); return;
        case 7:  memcpy(self->data, s->data, 0x50); return;
        case 9:  memcpy(self->data, s->data, 0xA0); return;
        case 10: memcpy(self->data, s->data, 0x40); return;
        case 11: memcpy(self->data, s->data, 0x70); return;
        default: return;
        }
    }
}

// 0x8026B650 (unnamed; R4: Uninit): saves this record and the block into the secondary record.
extern "C" void fn_8026B650(K3D_light* self) {
    if (!(self->flags & 0x10000) || self->sub == 0) return;
    self->sub->flags = self->flags;
    self->sub->f04 = self->f08;
    self->sub->b08 = self->b0C;
    self->sub->f0C = self->f10;
    self->sub->f10 = self->f14;
    switch (self->kind) {
    case 0:  memcpy(self->sub->data, self->data, 0x20); break;
    case 13: memcpy(self->sub->data, self->data, 0x18); break;
    case 3:  memcpy(self->sub->data, self->data, 0x20); break;
    case 12: memcpy(self->sub->data, self->data, 0x38); break;
    case 4:  memcpy(self->sub->data, self->data, 0x28); break;
    case 5:  memcpy(self->sub->data, self->data, 0x18); break;
    case 6:
        memcpy(self->sub->data, self->data, 0x48);
        *(unsigned long*)((char*)self->sub->data + 0x40) = 0;
        break;
    case 7:
        memcpy(self->sub->data, self->data, 0x50);
        *(unsigned long*)((char*)self->sub->data + 0x48) = 0;
        break;
    case 9:  memcpy(self->sub->data, self->data, 0xA0); break;
    case 10: memcpy(self->sub->data, self->data, 0x40); break;
    case 11: memcpy(self->sub->data, self->data, 0x70); break;
    default: break;
    }
}

// 0x8026B814 (unnamed; R4: AfterLoading), empty
extern "C" void fn_8026B814(K3D_light*) {
}

// 0x8026B818 (unnamed; R4: u32_AllocateSpecificData). which == 0: the primary record (this+4), else the secondary
// record. Frees the old block, allocates the block of the current kind and returns its size (0 = none).
extern "C" unsigned long fn_8026B818(K3D_light* self, unsigned long which) {
    K3D_light_Rec* r;
    if (which == 0) {
        r = (K3D_light_Rec*)&self->flags;
    } else {
        r = self->sub;
        if (r == 0) return 0;
    }
    if (r->data != 0) {
        fn_800403C4(lbl_804A807C, r->data);
    }
    switch (self->kind) {
    case 0:
        r->data = fn_800400DC(lbl_804A807C, 0x20, 1);
        memset(r->data, 0, 0x20);
        return 0x20;
    case 2:
        r->data = 0;
        break;
    case 3:
        r->data = fn_800400DC(lbl_804A807C, 0x20, 1);
        memset(r->data, 0, 0x20);
        return 0x20;
    case 12:
        r->data = fn_800400DC(lbl_804A807C, 0x38, 1);
        memset(r->data, 0, 0x38);
        return 0x38;
    case 13:
        r->data = fn_800400DC(lbl_804A807C, 0x18, 1);
        memset(r->data, 0, 0x18);
        return 0x18;
    case 4:
        r->data = fn_800400DC(lbl_804A807C, 0x28, 1);
        memset(r->data, 0, 0x28);
        return 0x28;
    case 5:
        r->data = fn_800400DC(lbl_804A807C, 0x18, 1);
        memset(r->data, 0, 0x18);
        return 0x18;
    case 6:
        r->data = fn_800400DC(lbl_804A807C, 0x48, 1);
        memset(r->data, 0, 0x48);
        return 0x48;
    case 7:
        r->data = fn_800400DC(lbl_804A807C, 0x50, 1);
        memset(r->data, 0, 0x50);
        return 0x50;
    case 9:
        r->data = fn_800400DC(lbl_804A807C, 0xA0, 1);
        memset(r->data, 0, 0xA0);
        return 0xA0;
    case 10:
        r->data = fn_800400DC(lbl_804A807C, 0x40, 1);
        memset(r->data, 0, 0x40);
        return 0x40;
    case 11:
        r->data = fn_800400DC(lbl_804A807C, 0x70, 1);
        memset(r->data, 0, 0x70);
        return 0x70;
    default:
        break;
    }
    return 0;
}

// 0x8026BAC0 (R4: Duplicate). Static: the mangled name has no implicit this.
void K3D_light::Duplicate(K3D_light* dst, const K3D_light* src) {
    dst->DestroyParams();
    memcpy(dst, src, 0x28);
    dst->data = 0;
    dst->sub = 0;
    unsigned long size = fn_8026B818(dst, 0);
    memcpy(dst->data, src->data, size);
    switch (dst->kind) {
    case 6:
        *(unsigned long*)((char*)dst->data + 0x40) = 0;
        break;
    case 7:
        *(unsigned long*)((char*)dst->data + 0x48) = 0;
        break;
    }
    if (dst->flags & 0x10000) {
        dst->sub = (K3D_light_Rec*)fn_8001CBD8(lbl_804A807C, 0x18);
        memset(dst->sub, 0, 0x18);
        fn_8026B818(dst, 1);
        fn_8026B650(dst);
    }
}

// Buffer readers (cursor, mode 2, flags 0): u8 / u16 / u32 / float / vector3 / array of n floats.
struct LOA_tt_Ref;
void MTH_p_Callback_CurveLoad(LOA_tt_Ref* r);
extern "C" unsigned char fn_8002C964(void* cur, long kind, long flags);
extern "C" unsigned short fn_8002CC1C(void* cur, long kind, long flags);
extern "C" unsigned long fn_8002CCDC(void* cur, long kind, long flags, long pad);
extern "C" float fn_8002CE54(void* cur, long kind, long flags);
extern "C" void fn_8002CE84(void* dst, void* cur, long kind, long flags);
extern "C" void fn_8002DA90(void* dst, void* cur, unsigned long n, long kind, long flags);
extern "C" void fn_800312A4(unsigned long id, void* slot, void (*cb)(LOA_tt_Ref*), void* ctx, long flags);
extern "C" void fn_80083024(const char* fmt, ...);
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);

// 0x8026BB98 (unnamed; R4: K3D_light::pu32_LoadFromBuffer). Reads one light record from the cursor and returns
// the advanced cursor (0 when the data is too recent). Format: u32 header = 0x56xxxxxx (version in the low 24 bits,
// then a u8 kind) or, in version-0 data, the kind itself. Kinds 1 and 8 are loaded as kind 0. Versions 0..2 only
// know kinds 0/3/4; from version 3 every kind has its own block (layouts in the per-kind comments).
extern "C" unsigned long* fn_8026BB98(K3D_light* self, unsigned long* buf) {
    char* d;                   // per-kind block (one variable for kinds 0-9: matches the register allocation)
    unsigned long ver = fn_8002CCDC(&buf, 2, 0, 0);
    if ((ver >> 24) == 0x56) {
        ver &= 0xFFFFFF;
        self->kind = fn_8002C964(&buf, 2, 0);
    } else {
        unsigned long k = ver;
        ver = 0;
        self->kind = k;
    }
    if (ver > 0x12) {
        fn_80083024("[K3D]FAT0014: Can't load %s info, too recent for this LyN version (data version : %d, max supported : %d). \n",
                    "Light", ver, 0x12);
        return 0;
    }
    if (self->kind == 1) self->kind = 0;
    if (self->kind == 8) self->kind = 0;
    fn_8026B818(self, 0);
    self->b0D = 0;
    self->h0E = 0;
    self->b1 = fn_8002C964(&buf, 2, 0);
    self->b0C = fn_8002C964(&buf, 2, 0);
    self->b2 = fn_8002C964(&buf, 2, 0);
    self->b3 = fn_8002C964(&buf, 2, 0);
    self->flags = fn_8002CCDC(&buf, 2, 0, 0);
    self->f08 = fn_8002CCDC(&buf, 2, 0, 0);
    self->f10 = fn_8002CE54(&buf, 2, 0);
    if (ver >= 0x11) {
        unsigned long id = fn_8002CCDC(&buf, 2, 0, 0);
        if (id != 0) {
            fn_800312A4(id, &self->f14, MTH_p_Callback_CurveLoad, buf, 0);
        }
    }
    if (ver == 0) {
        switch (self->kind) {
        case 0: {
            char* d = (char*)self->data;
            *(float*)(d + 0xC) = fn_8002CE54(&buf, 2, 0);
            *(float*)(d + 0x1C) = fn_8002CE54(&buf, 2, 0);
            break;
        }
        case 3: {
            char* d = (char*)self->data;
            *(float*)(d + 0xC) = fn_8002CE54(&buf, 2, 0);
            *(float*)(d + 0x1C) = fn_8002CE54(&buf, 2, 0);
            break;
        }
        }
    } else if (ver == 1) {
        switch (self->kind) {
        case 0: {
            char* d = (char*)self->data;
            *(float*)(d + 0xC) = fn_8002CE54(&buf, 2, 0);
            *(float*)(d + 0x1C) = fn_8002CE54(&buf, 2, 0);
            break;
        }
        case 3: {
            char* d = (char*)self->data;
            *(float*)(d + 0xC) = fn_8002CE54(&buf, 2, 0);
            *(float*)(d + 0x1C) = fn_8002CE54(&buf, 2, 0);
            break;
        }
        case 4: {
            char* d = (char*)self->data;
            *(float*)(d + 0xC) = fn_8002CE54(&buf, 2, 0);
            *(float*)(d + 0x1C) = fn_8002CE54(&buf, 2, 0);
            *(float*)(d + 0x20) = fn_8002CE54(&buf, 2, 0);
            *(float*)(d + 0x24) = fn_8002CE54(&buf, 2, 0);
            break;
        }
        }
    } else if (ver == 2) {
        fn_8002CC1C(&buf, 2, 0);
        fn_8002CC1C(&buf, 2, 0);
        switch (self->kind) {
        case 0: {
            char* d = (char*)self->data;
            *(float*)(d + 0xC) = fn_8002CE54(&buf, 2, 0);
            *(float*)(d + 0x1C) = fn_8002CE54(&buf, 2, 0);
            break;
        }
        case 3: {
            char* d = (char*)self->data;
            *(float*)(d + 0xC) = fn_8002CE54(&buf, 2, 0);
            *(float*)(d + 0x1C) = fn_8002CE54(&buf, 2, 0);
            break;
        }
        case 4: {
            char* d = (char*)self->data;
            *(float*)(d + 0xC) = fn_8002CE54(&buf, 2, 0);
            *(float*)(d + 0x1C) = fn_8002CE54(&buf, 2, 0);
            *(float*)(d + 0x20) = fn_8002CE54(&buf, 2, 0);
            *(float*)(d + 0x24) = fn_8002CE54(&buf, 2, 0);
            break;
        }
        }
    } else if (ver >= 3) {
        if (ver <= 7) {
            unsigned short opt = fn_8002CC1C(&buf, 2, 0);
            if (opt & 1) self->flags |= 0x40;
            if (opt & 2) self->flags |= 0x100;
        }
        if (ver < 0x10) {
            fn_8002C964(&buf, 2, 0);
            fn_8002C964(&buf, 2, 0);
            fn_8002C964(&buf, 2, 0);
            fn_8002C964(&buf, 2, 0);
        } else {
            fn_8002C964(&buf, 2, 0);
            fn_8002C964(&buf, 2, 0);
            fn_8002C964(&buf, 2, 0);
        }
        if (ver >= 0xB) {
            self->f20 = fn_8002CCDC(&buf, 2, 0, 0);
        } else if (self->flags & 0x80) {
            self->flags &= ~0x80;
            self->f20 = 0x8000;
        }
        if (ver >= 9) {
            fn_8002CCDC(&buf, 2, 0, 0);
            fn_8002CCDC(&buf, 2, 0, 0);
        }
        switch (self->kind) {
        case 0: {   // omni: +0xC, +0x1C (data older than 0x12 stored one range: +0xC = it, +0x1C = 3 * it)
            d = (char*)self->data;
            *(float*)(d + 0xC) = fn_8002CE54(&buf, 2, 0);
            *(float*)(d + 0x1C) = fn_8002CE54(&buf, 2, 0);
            if (ver < 0x12) {
                *(float*)(d + 0xC) = *(float*)(d + 0x1C);
                *(float*)(d + 0x1C) = 3.0f * *(float*)(d + 0xC);
            }
            break;
        }
        case 3: {
            d = (char*)self->data;
            *(float*)(d + 0xC) = fn_8002CE54(&buf, 2, 0);
            *(float*)(d + 0x1C) = fn_8002CE54(&buf, 2, 0);
            break;
        }
        case 12: {  // +0xC, +0x1C, six words at +0x20
            float* d = (float*)self->data;
            d[3] = fn_8002CE54(&buf, 2, 0);
            d[7] = fn_8002CE54(&buf, 2, 0);
            for (unsigned long i = 0; i < 6; i++) {
                ((unsigned long*)(d + 8))[i] = fn_8002CCDC(&buf, 2, 0, 0);
            }
            break;
        }
        case 13: {  // six words
            unsigned long* d = (unsigned long*)self->data;
            for (unsigned long i = 0; i < 6; i++) {
                d[i] = fn_8002CCDC(&buf, 2, 0, 0);
            }
            break;
        }
        case 4: {   // spot: +0xC, +0x1C, +0x20, +0x24 (three obsolete floats from version 9)
            d = (char*)self->data;
            *(float*)(d + 0xC) = fn_8002CE54(&buf, 2, 0);
            *(float*)(d + 0x1C) = fn_8002CE54(&buf, 2, 0);
            *(float*)(d + 0x20) = fn_8002CE54(&buf, 2, 0);
            *(float*)(d + 0x24) = fn_8002CE54(&buf, 2, 0);
            if (ver >= 9) {
                fn_8002CE54(&buf, 2, 0);
                fn_8002CE54(&buf, 2, 0);
                fn_8002CE54(&buf, 2, 0);
            }
            break;
        }
        case 5: {   // two vectors (+0, +0xC); three obsolete floats from version 10
            d = (char*)self->data;
            fn_8002CE84(d, &buf, 2, 0);
            fn_8002CE84(d + 0xC, &buf, 2, 0);
            if (ver >= 0xA) {
                fn_8002CE54(&buf, 2, 0);
                fn_8002CE54(&buf, 2, 0);
                fn_8002CE54(&buf, 2, 0);
            }
            break;
        }
        case 6: {   // vectors +0/+0xC, float +0x18, vector +0x2C, float +0x38, u32 +0x3C, runtime +0x40/+0x44
            d = (char*)self->data;
            fn_8002CE84(d, &buf, 2, 0);
            fn_8002CE84(d + 0xC, &buf, 2, 0);
            *(float*)(d + 0x18) = fn_8002CE54(&buf, 2, 0);
            fn_8002CE84(d + 0x2C, &buf, 2, 0);
            *(float*)(d + 0x38) = fn_8002CE54(&buf, 2, 0);
            *(unsigned long*)(d + 0x3C) = fn_8002CCDC(&buf, 2, 0, 0);
            *(unsigned long*)(d + 0x40) = 0;
            *(unsigned long*)(d + 0x44) = 0;
            if (ver >= 6) {
                *(float*)(d + 0x1C) = fn_8002CE54(&buf, 2, 0);
                *(float*)(d + 0x20) = fn_8002CE54(&buf, 2, 0);
                *(float*)(d + 0x24) = fn_8002CE54(&buf, 2, 0);
                *(float*)(d + 0x28) = fn_8002CE54(&buf, 2, 0);
            }
            break;
        }
        case 7: {   // floats +0xC/+0x1C/+0x20, vector +0x34, float +0x40, u32 +0x44, runtime +0x48/+0x4C
            d = (char*)self->data;
            *(float*)(d + 0xC) = fn_8002CE54(&buf, 2, 0);
            *(float*)(d + 0x1C) = fn_8002CE54(&buf, 2, 0);
            *(float*)(d + 0x20) = fn_8002CE54(&buf, 2, 0);
            fn_8002CE84(d + 0x34, &buf, 2, 0);
            *(float*)(d + 0x40) = fn_8002CE54(&buf, 2, 0);
            *(unsigned long*)(d + 0x44) = fn_8002CCDC(&buf, 2, 0, 0);
            *(unsigned long*)(d + 0x48) = 0;
            *(unsigned long*)(d + 0x4C) = 0;
            if (ver >= 6) {
                *(float*)(d + 0x24) = fn_8002CE54(&buf, 2, 0);
                *(float*)(d + 0x28) = fn_8002CE54(&buf, 2, 0);
                *(float*)(d + 0x2C) = fn_8002CE54(&buf, 2, 0);
                *(float*)(d + 0x30) = fn_8002CE54(&buf, 2, 0);
            }
            break;
        }
        case 9: {   // floats +0/+4, bytes +0x20/+0x21, box min/max +8/+0x14, float +0x24, five 6-float tables at +0x28
            d = (char*)self->data;
            *(float*)(d + 0) = fn_8002CE54(&buf, 2, 0);
            *(float*)(d + 4) = fn_8002CE54(&buf, 2, 0);
            if (ver >= 4) {
                *(unsigned char*)(d + 0x20) = fn_8002C964(&buf, 2, 0);
                *(unsigned char*)(d + 0x21) = fn_8002C964(&buf, 2, 0);
            } else {
                *(unsigned char*)(d + 0x20) = 0xFF;
                *(unsigned char*)(d + 0x21) = 4;
            }
            if (ver >= 5) {
                fn_8002CE84(d + 8, &buf, 2, 0);
                fn_8002CE84(d + 0x14, &buf, 2, 0);
            } else {
                fn_80017540((MTH_tt_Vector3*)(d + 8), -10.0f, -10.0f, -10.0f);
                fn_80017540((MTH_tt_Vector3*)(d + 0x14), 10.0f, 10.0f, 10.0f);
            }
            if (ver >= 0xC) {
                *(float*)(d + 0x24) = fn_8002CE54(&buf, 2, 0);
                if (ver < 0xD) {
                    *(float*)(d + 0x24) = 7.0f;
                }
            } else {
                *(float*)(d + 0x24) = 7.0f;
            }
            if (ver >= 0xF) {
                fn_8002DA90(d + 0x28, &buf, 6, 2, 0);
                fn_8002DA90(d + 0x40, &buf, 6, 2, 0);
                fn_8002DA90(d + 0x58, &buf, 6, 2, 0);
                fn_8002DA90(d + 0x70, &buf, 6, 2, 0);
                fn_8002DA90(d + 0x88, &buf, 6, 2, 0);
            } else {
                for (int i = 0; i < 6; i++) {
                    ((float*)(d + 0x28))[i] = 1.0f;
                    ((float*)(d + 0x40))[i] = 1.0f;
                    ((float*)(d + 0x58))[i] = 1.0f;
                    ((float*)(d + 0x70))[i] = 1.0f;
                    ((float*)(d + 0x88))[i] = 1.0f;
                }
            }
            break;
        }
        case 10: {  // u32 shape +0 (0: radius +0x10, else vectors +0x20/+0x2C), floats +0x38/+0x3C
            char* d = (char*)self->data;
            memset(d + 4, 0, 0x10);
            memset(d + 0x14, 0, 0x24);
            *(unsigned long*)d = 0;
            *(float*)(d + 0x10) = 1.0f;
            fn_80017540((MTH_tt_Vector3*)(d + 0x2C), 0.8660254f, 0.8660254f, 0.8660254f);
            fn_80015FD4((MTH_tt_Vector3*)(d + 0x20), (MTH_tt_Vector3*)(d + 0x2C), -1.0f);
            *(float*)(d + 0x3C) = 0.0f;
            *(float*)(d + 0x38) = 0.0f;
            if (ver >= 0xE) {
                *(unsigned long*)d = fn_8002CCDC(&buf, 2, 0, 0);
                if (*(unsigned long*)d == 0) {
                    *(float*)(d + 0x10) = fn_8002CE54(&buf, 2, 0);
                } else {
                    fn_8002CE84(d + 0x20, &buf, 2, 0);
                    fn_8002CE84(d + 0x2C, &buf, 2, 0);
                }
            } else {
                *(unsigned long*)d = 0;
                *(float*)(d + 0x10) = fn_8002CE54(&buf, 2, 0);
            }
            *(float*)(d + 0x38) = fn_8002CE54(&buf, 2, 0);
            *(float*)(d + 0x3C) = fn_8002CE54(&buf, 2, 0);
            break;
        }
        case 11: {  // two shape records (+0x4/+0x14 0x10 bytes, +0x24/+0x48 0x24 bytes), bytes +0x6C/+0x6D
            char* d = (char*)self->data;
            *(unsigned long*)d = 0;
            memset(d + 4, 0, 0x10);
            *(float*)(d + 0x10) = 1.0f;
            memcpy(d + 0x14, d + 4, 0x10);
            memset(d + 0x24, 0, 0x24);
            fn_80017540((MTH_tt_Vector3*)(d + 0x3C), 0.8660254f, 0.8660254f, 0.8660254f);
            fn_80015FD4((MTH_tt_Vector3*)(d + 0x30), (MTH_tt_Vector3*)(d + 0x3C), -1.0f);
            memcpy(d + 0x48, d + 0x24, 0x24);
            *(unsigned char*)(d + 0x6C) = 1;
            *(unsigned char*)(d + 0x6D) = 0xF;
            unsigned long sub = fn_8002CCDC(&buf, 2, 0, 0);
            *(unsigned long*)d = fn_8002CCDC(&buf, 2, 0, 0);
            if (sub < 1) {
                if (*(unsigned long*)d == 0) {
                    *(float*)(d + 0x10) = fn_8002CE54(&buf, 2, 0);
                } else {
                    fn_8002CE84(d + 0x30, &buf, 2, 0);
                    fn_8002CE84(d + 0x3C, &buf, 2, 0);
                }
                *(unsigned char*)(d + 0x6C) = fn_8002C964(&buf, 2, 0);
                memcpy(d + 0x14, d + 4, 0x10);
                memcpy(d + 0x48, d + 0x24, 0x24);
            } else {
                if (*(unsigned long*)d == 0) {
                    *(float*)(d + 0x10) = fn_8002CE54(&buf, 2, 0);
                    *(float*)(d + 0x20) = fn_8002CE54(&buf, 2, 0);
                } else {
                    fn_8002CE84(d + 0x30, &buf, 2, 0);
                    fn_8002CE84(d + 0x3C, &buf, 2, 0);
                    fn_8002CE84(d + 0x54, &buf, 2, 0);
                    fn_8002CE84(d + 0x60, &buf, 2, 0);
                }
                *(unsigned char*)(d + 0x6C) = fn_8002C964(&buf, 2, 0);
                *(unsigned char*)(d + 0x6D) = fn_8002C964(&buf, 2, 0);
            }
            break;
        }
        }
    }
    self->sub = 0;
    if (self->flags & 0x10000) {
        self->sub = (K3D_light_Rec*)fn_8001CBD8(lbl_804A807C, 0x18);
        memset(self->sub, 0, 0x18);
        fn_8026B818(self, 1);
        fn_8026B650(self);
    }
    return buf;
}
