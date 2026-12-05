// K3D refraction and water renderers plus the WGL UV / depth-dark helpers, 0x8020CA78-0x8020EBE8
// (part of the renderer TU).
// lbl_8054E178 = K3D_S (render root): +0x41C render flags, +0x420/+0x424 feature flags, +0x430 current object,
// +0x440 view matrix pointer, +0x5BC fog state, +0x870/+0x874 viewport width/height, +0xD28 UV source,
// +0x1AF18 projection, +0x1AF58 position matrix, +0x1AF94 light-map desc pointer, +0x1AFB4 init flag,
// +0x1AFBC AFX_S slot table, +0x1AFD4 slot counter.
// lbl_8054E1C8 = render-state block (WGL_HW_States), +0x0 word, +0x1C4 dither flag, +0x1E8..0x1F0 fog state.
// Virtual calls use the binary's offsets (vptr + off) through VCall0 / VCallA / VCallL.
#include "LyN/lyn.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

enum _GXTexCoordID { _GX_TEXCOORD_NONE = 0 };

struct K3D_RenderList { char p0[4]; void** items; unsigned long count; };
struct WGL_tt_2DBV_ { float minX, minY, maxX, maxY; };
struct WGL_tt_Viewport_ { unsigned short x, y, w, h; };
struct AfxRefracParams { long a, b, c; unsigned short x, y, w, h; };
struct WGL_HW_States { unsigned char w[0x200]; void Apply(unsigned long flags); };
struct MTH_tt_TrMatrix;
struct K3D_material_atomic;
struct K3D_S {
    void SetWorldMatrix(const MTH_tt_TrMatrix* m);
    void RSFogged(unsigned long on);
    unsigned long AFX_u32_PerObjectGetTypeIdx(unsigned long slot);
    long AFX_b_PerObjectInit(unsigned long slot);
};
struct AFX_S_Water {
    void RetrieveIndTexture();
    void RetrieveDiff();
    long b_Prepare();
};
struct K3D_renderer_WiiRefractionOnce {
    void DrawElement(unsigned long id, K3D_material_atomic* mat);
};

// Material element: +0x04 flags (bit 0 hidden), +0x14 flags (0x04000010 refraction, 0x00200000 water),
// +0x0A0 bit 31 = draw first, +0xF0/+0x100 refraction floats, +0x108 shininess block.
struct K3D_material_template {
    char p0[4];
    unsigned long flags;
    char p8[0xc];
    unsigned long flags14;
    char p18[0x88];
    unsigned long flagsA0;
    char pA4[0x4c];
    float f0F0;
    char pF4[0xc];
    float f100;
    char p104[4];
    unsigned char shin[0x10];
};
struct K3D_material_atomic {
    char p0[2];
    unsigned short count;          // 0x02
    char p4[8];
    K3D_material_template** elems; // 0x0C
};
// UV parameter block: word +0x00 (bit 2 = flag), mode +0x04, flags +0x05 (low nibble type, high nibble),
// +0x06 byte, count +0x07, items +0x08 (objects with a vptr at +0x0C).
struct K3D_material_tt_UVParams {
    unsigned long w00;
    unsigned char b04;
    unsigned char b05;
    unsigned char b06;
    unsigned char count;
    void* items[8];
};

typedef void (*VFnV)(void* self);
typedef void (*VFnVA)(void* self, void* a, float* out, float f);
typedef long (*VFnL)(void* self);
typedef long (*VFnLA)(void* self, void* a);
inline void VCall0(void* self, unsigned long off) { (*(VFnV*)(*(char**)self + off))(self); }
inline long VCallL(void* self, unsigned long off) { return (*(VFnL*)(*(char**)self + off))(self); }
inline long VCallA(void* self, unsigned long off, void* a) { return (*(VFnLA*)(*(char**)self + off))(self, a); }

extern K3D_S* lbl_8054E178;
extern void* lbl_8054E1C8;
extern long lbl_8054E080;
extern char lbl_804A807C[0x480];
extern char __vt__26K3D_renderer_WiiRefraction[];
extern char __vt__21K3D_renderer_WiiWater[];
extern float lbl_8054F060;     // 0.0f
extern float lbl_8054F078;     // 1.0f
extern float lbl_8054F080;     // -1.0f
extern float lbl_8054F0DC;     // 0.5f
extern float lbl_8054F158;     // +3.4e38 (min seed)
extern float lbl_8054F200;     // -3.4e38 (max seed)
extern float lbl_8054F07C;     // 2.0f
extern float lbl_8054FDF0;     // 0.0015625f
extern float lbl_8054DBB8;     // UV callback scale argument
extern float lbl_804C1530[16]; // 4x4 subsurface table

extern "C" void* fn_80076B78(unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_8020F354(void* self, short del);
extern "C" void fn_8020F3C8(void* self, void* list);
extern "C" void fn_8020C3A4();
extern "C" void fn_802904E0(AfxRefracParams* prm);
extern "C" void fn_80290438(AfxRefracParams* prm);
extern "C" void fn_802905F0(AfxRefracParams* prm, float f);
extern "C" void AFX_Refract_End__FP15AfxRefracParams(AfxRefracParams* prm);
extern "C" long AFX_Refract_Start__FP15AfxRefracParamsb(AfxRefracParams* prm, unsigned long b);
extern "C" void AFX_SaveRS__FP13WGL_HW_States(WGL_HW_States* rs);
extern "C" void AFX_RestoreRS__FP13WGL_HW_States(WGL_HW_States* rs);
extern "C" void fn_8029B568(void* k3d, void* mat);
extern "C" void fn_8029B41C(void* k3d, unsigned long id);
extern "C" long fn_80291F24(void* afx, void* a, void* b, unsigned long x, unsigned long y, unsigned long w,
                            unsigned long h);
extern "C" void fn_8033FC30(unsigned long a, long b, long c);
extern "C" void fn_80267E68();
extern "C" void fn_80036CC0(float (&t)[3][4], const void* m);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" void fn_800865BC(MTH_tt_Vector3* v, float s);
extern "C" void GXSetProjection(void* mtx, unsigned long type);
extern "C" void GXLoadPosMtxImm(void* mtx, unsigned long id);
extern "C" void GXLoadTexMtxImm(const void* mtx, unsigned long id, unsigned long type);
extern "C" void GXSetTexCoordGen2(unsigned long coord, unsigned long fn, unsigned long src, unsigned long mtx,
                                  unsigned long norm, unsigned long post);
extern "C" void GXSetDither(unsigned char on);
extern "C" void PSMTXIdentity(void* m);
extern "C" void PSMTXConcat(const void* a, const void* b, void* ab);
extern "C" void GXGetViewportv(float* vp);
extern "C" void GXGetProjectionv(float* pj);
extern "C" void PSMTXMultVec(const void* m, const MTH_tt_Vector3* src, MTH_tt_Vector3* dst);
extern "C" void fn_8033D240(unsigned long a);
extern "C" void fn_80340370(long a);
extern "C" void fn_803403A0(long a);
extern "C" void fn_80340410(long a);
extern "C" void fn_80340080(unsigned long* a);
extern "C" void fn_8020A71C(void* dst, unsigned long* src);
extern "C" void fn_80006778(unsigned long a, float b, float c, float d, float e);
extern "C" void fn_8033FBF0(unsigned long a, unsigned long b, unsigned long c, unsigned long d, unsigned long e);
extern "C" void memset(void* p, int c, unsigned long n);

void WGL_ComputeViewportFrom2DBV(WGL_tt_2DBV_* bv, WGL_tt_Viewport_* vp, float f);
extern "C" void fn_8020DD54(WGL_tt_2DBV_* bv);
long WGL_ComputeUVMtx(float (&m)[3][4], const K3D_material_tt_UVParams* p, float a, float b);
void WGL_ComputeUVPlanarMtx(const K3D_material_tt_UVParams* p, float (&out)[3][4], const float (*in)[4]);
extern "C" void fn_8020D69C(float (&m)[3][4], unsigned long flag);
void WGL_ComputeUVSubsurface(float (&m)[3][4]);

// ---------------------------------------------------------------------------------------------------------------
// Refraction "once" pass: draws the refraction effect over the visible objects of the render list.
// NONMATCHING: 58% float-to-int and branch-layout codegen differ; logic follows the asm
extern "C" void fn_8020CA78(void* self, K3D_RenderList* list) {
    AfxRefracParams prm;
    WGL_HW_States saved;
    prm.a = -1;
    prm.b = -1;
    prm.c = -1;
    FLD(unsigned long, lbl_8054E178, 0x41c) |= 0x100;
    AFX_SaveRS__FP13WGL_HW_States(&saved);
    float bbA = lbl_8054F158, bbB = lbl_8054F200, bbC = lbl_8054F158, bbD = lbl_8054F200;
    unsigned long n = list->count;
    for (unsigned long i = 0; i < n; i++) {
        void* obj = list->items[i];
        if (FLD(unsigned long, obj, 0xbc) == 0) continue;
        if (VCallA(self, 0x0c, obj) == 0) continue;
        FLD(void*, lbl_8054E178, 0x430) = obj;
        lbl_8054E178->SetWorldMatrix((const MTH_tt_TrMatrix*)((char*)obj + 0x28));
        WGL_tt_2DBV_ bv;
        fn_8020DD54(&bv);
        if (bbB < bv.minY) bbB = bv.minY;
        if (bbD < bv.maxY) bbD = bv.maxY;
        if (bbA > bv.minX) bbA = bv.minX;
        if (bbC > bv.maxX) bbC = bv.maxX;
    }
    FLD(void*, lbl_8054E178, 0x430) = 0;
    WGL_tt_2DBV_ box = {bbA, bbB, bbC, bbD};
    WGL_tt_Viewport_ vp;
    WGL_ComputeViewportFrom2DBV(&box, &vp, lbl_8054F060);
    unsigned long x = ((unsigned long)vp.x + 1) & 0xFFFE;
    unsigned long y = ((unsigned long)vp.y + 1) & 0xFFFE;
    unsigned long w = (((unsigned long)vp.w & ~31UL) + 0x20) & 0xFFFF;
    unsigned long h = (((unsigned long)vp.h & ~31UL) + 0x20) & 0xFFFF;
    unsigned long W = FLD(unsigned long, lbl_8054E178, 0x870);
    unsigned long H = FLD(unsigned long, lbl_8054E178, 0x874);
    prm.x = (unsigned short)x;
    prm.y = (unsigned short)y;
    prm.w = (unsigned short)w;
    prm.h = (unsigned short)h;
    if (x < W && y < H && w != 0 && h != 0) {
        if (x + w > W) {
            w = (W - x) & 0xFFFF;
            prm.w = (unsigned short)w;
        }
        if (y + h > H) {
            h = (H - y) & 0xFFFF;
            prm.h = (unsigned short)h;
        }
        if (prm.w != 0 && prm.h != 0) {
            if (AFX_Refract_Start__FP15AfxRefracParamsb(&prm, H)) {
                fn_80290438(&prm);
                fn_8020F3C8(self, list);
                fn_8020C3A4();
                fn_802904E0(&prm);
                fn_802905F0(&prm, *(float*)((char*)self + 0x54));
                AFX_Refract_End__FP15AfxRefracParams(&prm);
                FLD(unsigned long, lbl_8054E178, 0x41c) &= ~0x100UL;
                AFX_RestoreRS__FP13WGL_HW_States(&saved);
                lbl_8054E080 = 1;
                fn_8020C3A4();
            }
        }
    }
}

// NONMATCHING: 84% temporaries around the material loop differ
void K3D_renderer_WiiRefractionOnce::DrawElement(unsigned long id, K3D_material_atomic* mat) {
    if (mat == 0) return;
    for (unsigned long i = 0; i < mat->count; i++) {
        K3D_material_template* t = mat->elems[i];
        if (t && !(t->flags & 1) && (t->flags14 & 0x04000010)) {
            FLD(unsigned long, lbl_8054E178, 0x424) = FLD(unsigned long, lbl_8054E178, 0x420);
            fn_8029B568(lbl_8054E178, mat);
            VCall0(t, 0x1c);
            fn_8029B41C(lbl_8054E178, id);
            VCall0(t, 0x20);
        }
    }
}

// Deleting destructor of the refraction renderer (vptr store, virtual slot 0x18, base dtor, optional free).
// NONMATCHING: 94% frame size (120 vs 124 bytes)
extern "C" void* __dt__26K3D_renderer_WiiRefractionFv(void* self, short del) {
    if (self != 0) {
        *(void**)self = __vt__26K3D_renderer_WiiRefraction;
        VCall0(self, 0x18);
        fn_8020F354(self, 0);
        if (del > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

extern "C" void* __dt__30K3D_renderer_WiiRefractionOnceFv(void* self, short del) {
    if (self != 0) {
        __dt__26K3D_renderer_WiiRefractionFv(self, 0);
        if (del > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// NONMATCHING: 87% stack/loop layout of the callback array differs
long WGL_ComputeUVMtx(float (&m)[3][4], const K3D_material_tt_UVParams* p, float a, float b) {
    if (p->count != 0) {
        float e[9] = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f};
        for (unsigned long i = 0; i < p->count; i++) {
            void* ent = p->items[i];
            void** vt = *(void***)((char*)ent + 0xc);
            ((VFnVA)vt[5])(ent, FLD(void*, lbl_8054E178, 0xd28), &e[1], lbl_8054DBB8);
        }
        m[0][0] = e[1];
        m[0][1] = e[2];
        m[0][2] = lbl_8054F060;
        m[0][3] = e[4] + a;
        m[1][0] = e[5];
        m[1][1] = e[6];
        m[1][2] = lbl_8054F060;
        m[1][3] = e[8] + b;
        m[2][0] = lbl_8054F060;
        m[2][1] = lbl_8054F060;
        m[2][2] = lbl_8054F078;
        m[2][3] = lbl_8054F060;
        return 1;
    }
    if (a != lbl_8054F060 || b != lbl_8054F060) {
        PSMTXIdentity(m);
        m[0][3] = a;
        m[1][3] = b;
        return 1;
    }
    return 0;
}

// Not attempted: WGL_ComputeUVPlanarMtx at 0x8020D020 (1660 bytes, paired-single matrix code) is not written.
// NONMATCHING: 54% normalisation path codegen differs
extern "C" void fn_8020D69C(float (&m)[3][4], unsigned long flag) {
    float t[3][4];
    fn_80036CC0(t, (const char*)lbl_8054E178 + 0x350);
    MTH_tt_Vector3 A = {t[0][0], t[1][0], t[2][0]};
    MTH_tt_Vector3 B = {t[0][1], t[1][1], t[2][1]};
    if (flag) {
        fn_800865BC(&A, lbl_8054F0DC / PSVECMag(&A));
        fn_800865BC(&B, lbl_8054F0DC / PSVECMag(&B));
    } else {
        A.x = lbl_8054F0DC * t[0][0];
        A.y = lbl_8054F0DC * t[1][0];
        A.z = lbl_8054F0DC * t[2][0];
        B.x = lbl_8054F0DC * t[0][1];
        B.y = lbl_8054F0DC * t[1][1];
        B.z = lbl_8054F0DC * t[2][1];
    }
    FLD(unsigned long, lbl_8054E178, 0x41c) |= 1;
    m[0][0] = A.x;
    m[0][1] = A.y;
    m[0][2] = A.z;
    m[0][3] = lbl_8054F0DC;
    m[1][0] = B.x;
    m[1][1] = B.y;
    m[1][2] = B.z;
    m[1][3] = lbl_8054F0DC;
    m[2][0] = lbl_8054F060;
    m[2][1] = lbl_8054F060;
    m[2][2] = lbl_8054F060;
    m[2][3] = lbl_8054F060;
}

// NONMATCHING: 79% store order and temporaries differ
void WGL_ComputeUVSubsurface(float (&m)[3][4]) {
    FLD(unsigned long, lbl_8054E178, 0x41c) |= 1;
    m[0][0] = lbl_804C1530[0];
    m[0][1] = lbl_804C1530[4];
    m[0][2] = lbl_804C1530[8];
    m[0][3] = lbl_804C1530[12];
    m[1][0] = lbl_804C1530[1];
    m[1][1] = lbl_804C1530[5];
    m[1][2] = lbl_804C1530[9];
    m[1][3] = lbl_804C1530[13];
    m[2][0] = lbl_8054F060;
    m[2][1] = lbl_8054F060;
    m[2][2] = lbl_8054F060;
    m[2][3] = lbl_8054F060;
}

unsigned long WGL_StartLevel_SetUV(const K3D_material_tt_UVParams* p, _GXTexCoordID id, float a, float b);

// NONMATCHING: 91% switch layout and temporaries differ; WGL_ComputeUVPlanarMtx (0x8020D020) is not written
unsigned long WGL_StartLevel_SetUV(const K3D_material_tt_UVParams* p, _GXTexCoordID id, float a, float b) {
    float m1[3][4];
    float t[3][4];
    float m3[3][4];
    unsigned long ID = (unsigned long)id;
    unsigned long r31 = 1, r30 = 1, r29 = 0x7d, r28 = 0x3c, r26 = 0, r25 = 4;
    long r27 = WGL_ComputeUVMtx(m1, p, a, b) != 0;
    switch (p->b04) {
    case 1:
        WGL_ComputeUVPlanarMtx(p, t, r27 ? (const float(*)[4])m1 : (const float(*)[4])0);
        r25 = 0;
        r28 = ID * 3 + 0x1e;
        if ((p->b05 & 0xF) == 4) {
            r31 = 0;
            r30 = 0;
            r27 = 0;
        }
        break;
    case 2:
        if (FLD(unsigned long, lbl_8054E178, 0x424) & 0x200) {
            t[0][0] = lbl_8054F0DC; t[0][1] = lbl_8054F060; t[0][2] = lbl_8054F060; t[0][3] = lbl_8054F0DC;
            t[1][0] = lbl_8054F060; t[1][1] = lbl_8054F0DC; t[1][2] = lbl_8054F060; t[1][3] = lbl_8054F0DC;
            t[2][0] = lbl_8054F060; t[2][1] = lbl_8054F060; t[2][2] = lbl_8054F078; t[2][3] = lbl_8054F060;
            r26 = (0x1000UL << ID) & 0xFF000;
            r29 = ID * 3 + 0x40;
        } else {
            fn_8020D69C(t, (p->w00 & 4) != 0);
            r28 = ID * 3 + 0x1e;
        }
        r26 |= 0x20;
        r25 = 1;
        break;
    case 4:
        WGL_ComputeUVSubsurface(t);
        r26 = 1;
        r25 = 0;
        r28 = ID * 3 + 0x1e;
        break;
    case 3:
        if (FLD(unsigned long, lbl_8054E178, 0x424) & 4) {
            r26 = 6;
            r25 = 5;
            FLD(unsigned long, lbl_8054E178, 0x41c) &= ~1UL;
        } else {
            r25 = 0;
            r28 = ID * 3 + 0x1e;
            memset(t, 0, 0x30);
        }
        break;
    default:
        r26 = 2;
        FLD(unsigned long, lbl_8054E178, 0x41c) &= ~1UL;
        break;
    }
    if (FLD(unsigned long, lbl_8054E178, 0x424) & 0x200) {
        if (r27) {
            if (r29 != 0x7d) {
                PSMTXConcat(m1, t, m3);
                GXLoadTexMtxImm(m3, r29, 0);
            } else {
                r29 = ID * 3 + 0x40;
                GXLoadTexMtxImm(m1, r29, 0);
            }
        } else if (r29 != 0x7d) {
            GXLoadTexMtxImm(t, r29, 0);
        }
        if (r28 != 0x3c) GXLoadTexMtxImm(t, r28, r30);
    } else if (r27) {
        if (r28 != 0x3c) {
            PSMTXConcat(m1, t, m3);
            GXLoadTexMtxImm(m3, r28, r30);
        } else {
            r28 = ID * 3 + 0x1e;
            GXLoadTexMtxImm(m1, r28, r30);
        }
    } else if (r28 != 0x3c) {
        GXLoadTexMtxImm(t, r28, r30);
    }
    GXSetTexCoordGen2(ID, r31, r25, r28, 0, r29);
    return r26;
}

// NONMATCHING: 75% branch layout differs
long WGL_StartLevel_SetUVLightMap(_GXTexCoordID id) {
    long ok = 0;
    if (FLD(unsigned long, lbl_8054E178, 0x424) & 4) {
        void* p = FLD(void*, lbl_8054E178, 0x1AF94);
        unsigned long v = p ? FLD(unsigned long, p, 0x14) : 0;
        if (v != 0) {
            GXSetTexCoordGen2((unsigned long)id, 1, 5, 0x3c, 0, 0x7d);
            ok = 1;
        }
    }
    return ok;
}

// NONMATCHING: 59% uses 1/x division where the target uses fres; matrix temporaries differ
void WGL_DepthDark(_GXTexCoordID id, float a, float b) {
    unsigned long ID = (unsigned long)id;
    float d = b - a;
    float f3 = lbl_8054F060;
    if (d != lbl_8054F060) f3 = 1.0f / d;
    float t1[3][4] = {{0.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, f3, b * f3}, {0.0f, 0.0f, 0.0f, lbl_8054F078}};
    float* M = (float*)FLD(void*, lbl_8054E178, 0x440);
    float t2[3][4] = {{M[0], M[4], M[8], M[32]},
                      {-M[1], -M[5], -M[9], -M[33]},
                      {-M[2], -M[6], -M[10], -M[34]}};
    unsigned long m1 = ID * 3 + 0x40;
    unsigned long m2 = ID * 3 + 0x1e;
    GXLoadTexMtxImm(t1, m1, 0);
    GXLoadTexMtxImm(t2, m2, 0);
    GXSetTexCoordGen2(ID, 0, 0, m2, 0, m1);
}

extern float lbl_8054F178;     // +3.4e38 (bounds seed)
extern float lbl_8054FC18;     // ~1.2e-38 (bounds seed)

// Screen bounds of the current object: 8 corners of its box (matrix at +0x68..0xA7 from the object's helper),
// projected with the position matrix and the projection (GXGetProjectionv: type, 6 values).
// Output layout (floats): [0] min x, [1] max x, [2] min y, [3] max y.
// NONMATCHING: 70% projection arithmetic order differs; logic follows the asm
extern "C" void fn_8020DD54(WGL_tt_2DBV_* bv) {
    float* o = (float*)bv;
    float M[16];
    float V[6];
    float P[7];
    void* O = FLD(void*, lbl_8054E178, 0x430);
    void* Pp = *(void**)((char*)O + 4);
    void** vt = *(void***)((char*)Pp + 4);
    ((void (*)(void*, float*))vt[13])(Pp, M);
    GXGetViewportv(V);
    float f29 = V[2] * lbl_8054F0DC;
    float f28 = V[3] * lbl_8054F0DC;
    float f27 = V[2] * lbl_8054F0DC + V[0];
    float f26 = V[3] * lbl_8054F0DC + V[1];
    GXGetProjectionv(P);
    o[0] = lbl_8054F178;
    o[1] = lbl_8054FC18;
    o[2] = lbl_8054F178;
    o[3] = lbl_8054FC18;
    for (unsigned long i = 0; i < 8; i++) {
        MTH_tt_Vector3 src;
        src.x = (i & 1) ? M[6] : M[3];
        src.y = (i & 2) ? M[7] : M[4];
        src.z = (i & 4) ? M[8] : M[5];
        MTH_tt_Vector3 dst;
        PSMTXMultVec((char*)lbl_8054E178 + 0x1AF58, &src, &dst);
        float z = dst.z;
        if (z >= lbl_8054F060) {
            o[0] = lbl_8054F060;
            o[1] = (float)FLD(unsigned long, lbl_8054E178, 0x870);
            o[2] = lbl_8054F060;
            o[3] = (float)FLD(unsigned long, lbl_8054E178, 0x874);
            return;
        }
        float xc, yc, wc;
        if (P[0] == lbl_8054F060) {
            xc = dst.x * P[1] + z * P[2];
            yc = dst.y * P[3] + z * P[4];
            wc = -z;
        } else {
            xc = dst.x * P[1] + P[2];
            yc = dst.y * P[3] + P[4];
            wc = lbl_8054F078;
        }
        float xn = lbl_8054F060, yn = lbl_8054F060;
        if (wc != lbl_8054F060) {
            xn = xc / wc;
            yn = yc / wc;
        }
        float sx = xn * f29 + f27;
        float sy = f26 - yn * f28;
        if (sx > o[1]) o[1] = sx;
        if (sx < o[0]) o[0] = sx;
        if (sy > o[3]) o[3] = sy;
        if (sy < o[2]) o[2] = sy;
    }
}

// Clips the 2D bounds to the viewport (W = +0x870, H = +0x874) and writes the viewport rectangle.
// bv offsets: [0] x0, [4] x1, [8] y0, [C] y1 (the names in WGL_tt_2DBV_ are only labels).
// NONMATCHING: 56% float-to-int conversions and branch layout differ; logic follows the asm
void WGL_ComputeViewportFrom2DBV(WGL_tt_2DBV_* bv, WGL_tt_Viewport_* vp, float f) {
    float* b = (float*)bv;
    vp->x = 0;
    vp->y = 0;
    float fW = (float)FLD(unsigned long, lbl_8054E178, 0x870);
    float f0;
    if (b[1] > fW && b[0] < lbl_8054F060) {
        f0 = fW;
    } else if (b[0] < lbl_8054F060) {
        float f3 = f * fW;
        f0 = 2.0f * f3 + b[1];
    } else {
        float minX = b[0];
        float minY = b[1];
        float f5 = f * fW;
        float nx = minX - f5;
        f0 = 2.0f * f5 + (minY - minX);
        b[0] = nx;
        if (nx > 0.0f) vp->x = (unsigned short)(int)nx;
        else vp->x = 0;
    }
    if (f0 < lbl_8054F060) f0 = lbl_8054F060;
    else if (f0 > fW) f0 = fW;

    float fH = (float)FLD(unsigned long, lbl_8054E178, 0x874);
    float f3;
    if (b[3] > fH && b[2] < lbl_8054F060) {
        f3 = fH;
    } else if (b[2] < lbl_8054F060) {
        f3 = 2.0f * (f * fH) + b[3];
    } else {
        float maxX = b[2];
        float maxY = b[3];
        float f5 = f * fH;
        float nx = maxX - f5;
        f3 = 2.0f * f5 + (maxY - maxX);
        b[2] = nx;
        if (nx > 0.0f) vp->y = (unsigned short)(int)nx;
        else vp->y = 0;
    }
    if (f3 < lbl_8054F060) f3 = lbl_8054F060;
    else if (f3 > fH) f3 = fH;
    vp->w = (unsigned short)(int)f0;
    vp->h = (unsigned short)(int)f3;
}

// ---------------------------------------------------------------------------------------------------------------
extern "C" long fn_8020E2C8() { return 1; }     // b_Init
extern "C" long fn_8020E2D0() { return 1; }     // b_InitHlsl
extern "C" void fn_8020E2D8() { }               // StartGlobals

struct K3D_renderer_WiiWater {
    struct WiiWater_RefractionParams_ { float a, b; };
    struct WiiWater_ShininessParams_ { unsigned char d[0x10]; };
    void StartObject();
    void RenderPass(K3D_RenderList* list);
    void DrawElement(unsigned long id, K3D_material_atomic* mat);
    unsigned long u32_PrepareWiiWaterElement(WiiWater_RefractionParams_* a, WiiWater_ShininessParams_* b);
    void RefracElement(unsigned long idx);
};

// NONMATCHING: 77% fog and state branch layout differs
void K3D_renderer_WiiWater::StartObject() {
    unsigned long fog = 0;
    if ((FLD(unsigned long, lbl_8054E178, 0x418) & 0x10) && FLD(unsigned long, lbl_8054E178, 0x5bc) != 0) fog = 1;
    lbl_8054E178->RSFogged(fog);
    void* st = lbl_8054E1C8;
    long a = FLD(long, st, 0x1f0);
    long b = FLD(long, st, 0x1ec);
    if (FLD(unsigned long, st, 0x1e8) != 0 || FLD(unsigned long, st, 0) != 0) {
        fn_8033FC30(0, b, a);
        FLD(unsigned long, st, 0x1e8) = 0;
    }
    FLD(unsigned long, lbl_8054E178, 0x4d8) = 0;
    if (FLD(void*, lbl_8054E178, 0x430) != 0) fn_80267E68();
}

extern "C" void fn_8020E3A0() { }               // RestoreGlobals

void K3D_renderer_WiiWater::RenderPass(K3D_RenderList* list) {
    if (list->count != 0) fn_8020F3C8(this, list);
}

void WGL_SetDither(unsigned char on) {
    void* st = lbl_8054E1C8;
    if (FLD(unsigned char, st, 0x1c4) != on || FLD(unsigned long, st, 0) != 0) {
        GXSetDither(on);
        FLD(unsigned char, st, 0x1c4) = on;
    }
}

// NONMATCHING: 85% temporaries around the element loop differ
void K3D_renderer_WiiWater::DrawElement(unsigned long id, K3D_material_atomic* mat) {
    if (mat == 0) return;
    unsigned char saved = FLD(unsigned char, lbl_8054E1C8, 0x1c4);
    for (unsigned long i = 0; i < mat->count; i++) {
        K3D_material_template* t = mat->elems[i];
        if (!t || (t->flags & 1) || !(t->flags14 & 0x00200000)) continue;
        WiiWater_RefractionParams_ A = {t->f0F0, t->f100};
        WiiWater_ShininessParams_ B;
        for (int k = 0; k < 0x10; k++) B.d[k] = t->shin[k];
        fn_8029B568(lbl_8054E178, mat);
        FLD(unsigned long, this, 0x68) = 0;
        if ((t->flagsA0 >> 31) != 0) {
            VCall0(t, 0x1c);
            fn_8029B41C(lbl_8054E178, id);
        }
        unsigned long idx = u32_PrepareWiiWaterElement(&A, &B);
        if (idx == 0xffffffff) break;
        unsigned char dither = FLD(unsigned char, lbl_8054E1C8, 0x1c4);
        WGL_SetDither(0);
        FLD(unsigned long, this, 0x68) = 1;
        VCall0(t, 0x1c);
        fn_8029B41C(lbl_8054E178, id);
        fn_8020C3A4();
        AFX_S_Water* afx = *(AFX_S_Water**)((char*)lbl_8054E178 + 0x1AFBC + idx * 4);
        afx->RetrieveIndTexture();
        if (*(float*)&B >= lbl_8054FDF0) {
            FLD(unsigned long, this, 0x68) = 2;
            VCall0(t, 0x1c);
            fn_8029B41C(lbl_8054E178, id);
            fn_8020C3A4();
            afx->RetrieveDiff();
        }
        RefracElement(idx);
        WGL_SetDither(dither);
        break;
    }
    WGL_SetDither(saved);
}

// NONMATCHING: 78% call order and temporaries differ
unsigned long K3D_renderer_WiiWater::u32_PrepareWiiWaterElement(WiiWater_RefractionParams_* a,
                                                                WiiWater_ShininessParams_* b) {
    if (FLD(unsigned long, lbl_8054E178, 0x1AFB4) == 0) return 0xffffffff;
    unsigned long idx = lbl_8054E178->AFX_u32_PerObjectGetTypeIdx(9);
    if (idx == 0xffffffff) {
        if (lbl_8054E178->AFX_b_PerObjectInit(9) == 0) return 0xffffffff;
        idx = FLD(unsigned long, lbl_8054E178, 0x1AFD4);
        FLD(unsigned long, lbl_8054E178, 0x1AFD4) = idx + 1;
    }
    AFX_S_Water* o = *(AFX_S_Water**)((char*)lbl_8054E178 + 0x1AFBC + idx * 4);
    FLD(unsigned long, o, 0x10) = FLD(unsigned long, lbl_8054E178, 0x870);
    FLD(unsigned long, o, 0x14) = FLD(unsigned long, lbl_8054E178, 0x874);
    WGL_tt_2DBV_ bv;
    WGL_tt_Viewport_ vp;
    fn_8020DD54(&bv);
    WGL_ComputeViewportFrom2DBV(&bv, &vp, lbl_8054F060);
    unsigned long x = vp.x >= 2 ? vp.x - 2 : 0;
    unsigned long y = vp.y >= 2 ? vp.y - 2 : 0;
    unsigned long w = (vp.w + 4) & 0xFFFF;
    unsigned long h = (vp.h + 4) & 0xFFFF;
    fn_80291F24(o, a, b, x, y, w, h);
    VCall0(o, 0x1c);
    long rb = VCallL(o, 0x18);
    long prep = 0;
    if (rb != 0) prep = o->b_Prepare();
    if (prep == 0) return 0xffffffff;
    return idx;
}

// Refraction element: snapshot of the render state, the refraction draw through the object's effect, restore.
// NONMATCHING: 0% state snapshot is one struct copy; the target copies field groups into locals
void K3D_renderer_WiiWater::RefracElement(unsigned long idx) {
    WGL_HW_States snap = *(WGL_HW_States*)lbl_8054E1C8;
    void* st = lbl_8054E1C8;
    if (FLD(long, st, 0xac) != 0 || FLD(long, st, 0) != 0) {
        FLD(long, st, 0xac) = 0;
        fn_8033D240(0);
    }
    if (FLD(unsigned char, st, 0x130) != 1 || FLD(long, st, 0) != 0) {
        fn_80340370(1);
        FLD(unsigned char, st, 0x130) = 1;
    }
    if (FLD(unsigned char, st, 0x131) != 0 || FLD(long, st, 0) != 0) {
        fn_803403A0(0);
        FLD(unsigned char, st, 0x131) = 0;
    }
    fn_80006778(0, lbl_8054F060, lbl_8054F060, lbl_8054F060, lbl_8054F060);
    if (FLD(long, st, 0x84) != 7 || FLD(long, st, 0x88) != 0 || FLD(long, st, 0x8c) != 1 ||
        FLD(long, st, 0x90) != 7 || FLD(long, st, 0x94) != 0 || FLD(long, st, 0) != 0) {
        fn_8033FBF0(7, 0, 1, 7, 0);
        FLD(long, st, 0x84) = 7;
        FLD(long, st, 0x88) = 0;
        FLD(long, st, 0x8c) = 1;
        FLD(long, st, 0x90) = 7;
        FLD(long, st, 0x94) = 0;
    }
    if (FLD(unsigned char, st, 0x95) != 0 || FLD(long, st, 0) != 0) {
        FLD(unsigned char, st, 0x95) = 0;
        fn_80340410(0);
    }
    void* afx = *(void**)((char*)lbl_8054E178 + 0x1AFBC + idx * 4);
    VCall0(afx, 0x0c);
    GXSetProjection((char*)lbl_8054E178 + 0x1AF18, 0);
    GXLoadPosMtxImm((char*)lbl_8054E178 + 0x1AF58, 0);
    snap.Apply(1);
    unsigned long fog = FLD(unsigned long, lbl_8054E178, 0x1AE0C);
    if (FLD(unsigned long, st, 0x1d4) != fog || FLD(long, st, 0) != 0) {
        unsigned long tmp = fog;
        fn_80340080(&tmp);
        fn_8020A71C((char*)st + 0x1d4, &fog);
    }
    lbl_8054E178->RSFogged(FLD(unsigned long, lbl_8054E178, 0x5bc));
}

extern "C" void fn_8020EBDC() { }               // Destroy

// Deleting destructor of the water renderer.
// NONMATCHING: 94% frame size (120 vs 124 bytes)
extern "C" void* __dt__21K3D_renderer_WiiWaterFv(void* self, short del) {
    if (self != 0) {
        *(void**)self = __vt__21K3D_renderer_WiiWater;
        VCall0(self, 0x18);
        fn_8020F354(self, 0);
        if (del > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}
