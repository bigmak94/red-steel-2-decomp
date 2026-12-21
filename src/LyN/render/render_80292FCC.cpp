// K3D render helpers (0x80292FCC-0x80295754, part of the render TU): GOM_skin vertex components,
// K3D_GizmosArray bone matrix lookup, K3D_S AFX (post-effect) slot management, WGL draw sync, display lock.
// K3D_S layout (this-relative): afx[0..3] at 0x1AFBC (per-object slots), afx[4] at 0x1AFCC (external slot),
// counter 0x1AFD4, external count 0x1AFD8, buffers pointer 0x1AFA8, init flags 0x1AFAC / 0x1AFB4,
// type-slot array pointer 0x1AFB8 (capacity 0x19E44), current slot index 0x1AFD0, instance list 0x19E20,
// black-screen flag 0x1ADEC, display lock 0x1ADD4.
#include "LyN/lyn.h"

#define KF(T, off) (*(T*)((char*)this + (off)))

struct MTH_tt_Matrix44;
struct MTH_tt_Vector2;
struct K3D_HLSL_Instance;

// Virtual slot N of a dummy class lives at vtable +8+4*N.
struct AFX_T {
    virtual ~AFX_T();                       // +0x08 (deleting destructor slot)
    virtual void v1();
    virtual void v2(unsigned long a, unsigned long b, unsigned long flag);   // +0x10
    virtual unsigned long v3();             // +0x14 type id
};

struct AFX_S_CrossFade;
struct AFX_S_Buffers;
struct K3D_VT16 {                           // +0x48 = slot 16
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16();
};

struct MTH_tt_TrMatrix;
struct K3D_GizmosArray {
    bool b_GetGizmosMatrixPtr(unsigned long idx, MTH_tt_Matrix44** out);
    void Compute(unsigned short n);
};
struct GOM_Infl {                                          // 8 bytes: weight, vertex index
    float w;
    unsigned short idx;
};
struct GOM_Bone {
    unsigned short id;                                     // +0x00 gizmo index
    unsigned short nInf;                                   // +0x02
    MTH_tt_Matrix44 m;                                     // +0x04 bind matrix (translation row at +0x34)
    GOM_Infl* infl;                                        // +0x44
};
class GOM_skin {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual bool b_Applyable() const;                      // vtable +0x2C
    unsigned long m_flags;                                 // +0x04
    char pad08[0x1C - 0x08];
    GOM_Bone** m_bones;                                    // +0x1C
    char pad20[0x24 - 0x20];
    unsigned short m_nBones;                               // +0x24
    unsigned long GetVertexComponents() const;
    void Apply();
    void ApplyStitchSoftware();
};

struct QItem_ {
    unsigned long f0, f4, f8;
    QItem_& operator=(const QItem_& o);
};
struct K3D_S;
struct Queue_;
QItem_ dequeue(Queue_* q);

struct K3D_VertexBufferManager_WII {
    void NextGPUFrame();
};

// WGL_HW_States: current render-state block (0x1FC bytes), lbl_8054E1C8.
enum _GXFogType { _GXFogType_Placeholder = 0 };
struct HWS_A9 { unsigned long v[9]; };
struct HWS_A20 { long v[20]; };
struct HWS_A16 { long v[16]; };
struct HWS_A26 { unsigned long v[26]; };
struct HWS_S13 { unsigned short v[13]; };
// Shadow copy of the GX state; m00 != 0 forces every cached setter to re-send its state
// (same layout as render_8020B628.cpp).
struct WGL_HW_States {
    unsigned long m00;              // force flag
    unsigned char m04;              // z mode: compare enable
    long m08;                       // z mode: func
    unsigned char m0c;              // z mode: update enable
    HWS_A9 a10;
    HWS_A20 a34;                    // vertex descriptors (GXSetVtxDesc attr 0..19)
    long m84;                       // 0x84..0x94: fn_8033FBF0 (5 args)
    unsigned char m88;
    long m8c;
    long m90;
    unsigned char m94;
    unsigned char m95;              // fn_80340410
    long m98;                       // blend mode type
    long m9c;                       // blend src factor
    long ma0;                       // blend dst factor
    long ma4;                       // blend logic op
    unsigned char ma8;              // fn_8033E030
    unsigned char ma9;              // fn_8033C280 (always re-sent)
    unsigned char maa;              // fn_8033FE20
    unsigned char mab;              // GXSetNumIndStages
    long mac;                       // fn_8033D240
    HWS_A16 ab0;                    // per TEV stage (fn_8033FB30 arg 2)
    HWS_A16 af0;                    // per TEV stage (fn_8033FB30 arg 3)
    unsigned char m130;             // color update (fn_80340370)
    unsigned char m131;             // alpha update (fn_803403A0)
    HWS_A26 a134;
    HWS_S13 a19c;
    unsigned long m1b8;             // GXSetCurrentMtx
    unsigned long m1bc;
    unsigned long m1c0;
    unsigned char m1c4;             // GXSetDither
    long m1c8;                      // VISetRGBOverDrive
    unsigned char m1cc;
    unsigned char m1cd;
    unsigned long m1d0;
    unsigned long m1d4;             // fog color (GXColor)
    float m1d8, m1dc, m1e0, m1e4;
    long m1e8;                      // fn_8033FC30 arg 1
    long m1ec;                      // fn_8033FC30 arg 2
    unsigned long m1f0;             // fn_8033FC30 arg 3
    unsigned long m1f4;             // copy clear color (GXColor)
    unsigned long m1f8;             // copy clear z
    void Apply(unsigned long flags);
    void SetFog(_GXFogType type, float a, float b, float c, float d, unsigned long e);
};

// Field-by-field copy of the render-state block (as in render_8020B628.cpp).
#define HWS_COPY(d, src)     do {         (d)->m00 = (src)->m00; (d)->m04 = (src)->m04; (d)->m08 = (src)->m08; (d)->m0c = (src)->m0c;         (d)->a10 = (src)->a10; (d)->a34 = (src)->a34;         (d)->m84 = (src)->m84; (d)->m88 = (src)->m88; (d)->m8c = (src)->m8c; (d)->m90 = (src)->m90;         (d)->m94 = (src)->m94; (d)->m95 = (src)->m95;         (d)->m98 = (src)->m98; (d)->m9c = (src)->m9c; (d)->ma0 = (src)->ma0; (d)->ma4 = (src)->ma4;         (d)->ma8 = (src)->ma8; (d)->ma9 = (src)->ma9; (d)->maa = (src)->maa; (d)->mab = (src)->mab;         (d)->mac = (src)->mac; (d)->ab0 = (src)->ab0; (d)->af0 = (src)->af0;         (d)->m130 = (src)->m130; (d)->m131 = (src)->m131; (d)->a134 = (src)->a134; (d)->a19c = (src)->a19c;         (d)->m1b8 = (src)->m1b8; (d)->m1bc = (src)->m1bc; (d)->m1c0 = (src)->m1c0; (d)->m1c4 = (src)->m1c4;         (d)->m1c8 = (src)->m1c8; (d)->m1cc = (src)->m1cc; (d)->m1cd = (src)->m1cd; (d)->m1d0 = (src)->m1d0;         (d)->m1d4 = (src)->m1d4; (d)->m1d8 = (src)->m1d8; (d)->m1dc = (src)->m1dc; (d)->m1e0 = (src)->m1e0;         (d)->m1e4 = (src)->m1e4; (d)->m1e8 = (src)->m1e8; (d)->m1ec = (src)->m1ec; (d)->m1f0 = (src)->m1f0;         (d)->m1f4 = (src)->m1f4; (d)->m1f8 = (src)->m1f8;     } while (0)
extern WGL_HW_States* lbl_8054E1C8;
#define WST ((char*)lbl_8054E1C8)


struct K3D_AFXRec {                                        // 8 bytes
    unsigned short id;                                     // +0 view/pass id
    unsigned char mask;                                    // +2 bit mask of passes
    K3D_HLSL_Instance* inst;                               // +4
};
struct K3D_S {
    char pad0[0x19DE0];
    K3D_AFXRec recs[8];                                    // 0x19DE0

    K3D_HLSL_Instance* list[8];                            // 0x19E20 built instances
    unsigned long recCount;                                // 0x19E40
    unsigned long cap;                                     // 0x19E44
    char pad1[0x1AFA8 - 0x19E48];
    AFX_S_Buffers* buffers;                                // 0x1AFA8
    long initPending;                                      // 0x1AFAC
    long reinitPending;                                    // 0x1AFB0
    long enabled;                                          // 0x1AFB4
    AFX_T** slots;                                         // 0x1AFB8 per-type slots (cap entries)
    AFX_T* afx[5];                                         // 0x1AFBC: 4 per-object + external (afx[4 + n])
    unsigned long slotCount;                               // 0x1AFD0 built per-type slots
    unsigned long m1AFD4;                                  // 0x1AFD4
    unsigned long extCount;                                // 0x1AFD8
    unsigned long AFX_u32_PerObjectGetTypeIdx(unsigned long slot);
    unsigned long AFX_u32_ExternalGetTypeIdx(unsigned long slot);
    long AFX_b_ExternalInit(unsigned long type);
    void LockDisplay();
    void UnlockDisplay();
    void DisplayBlackScreen(unsigned long on);
    void AFX_InitFromType(unsigned long type, unsigned long slot);
    long AFX_b_PerObjectInit(unsigned long type);
    void AFX_Init();
    long AFX_b_Build(K3D_HLSL_Instance* h);
    void AFX_Destroy();
    void AFX_Destroy(K3D_HLSL_Instance* h);
    void BaseGXInit();
    void ResetXFBs();
    void InitVertexFormats();
    void RSFogged(unsigned long v);
    void SetWorldMatrix(const MTH_tt_TrMatrix* m);
    void DrawQuad(MTH_tt_Vector3* pos, MTH_tt_Vector2* uv, unsigned long* colors, unsigned long blend,
                  unsigned long zTest, unsigned long textured);
};
extern K3D_S* lbl_8054E178;

extern "C" long fn_80292550(void* self);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void* memset(void* p, long c, unsigned long n);
extern "C" void* memset_generic(void* p, long c, unsigned long n);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_802873EC(void* buffers, long del);   // AFX_S_Buffers deleting destructor
extern "C" void fn_80287458(void* buffers);
extern "C" void fn_802AB9F8(void* dst, void* src, unsigned long n);
extern "C" void fn_802940BC(void* self);
extern "C" void* fn_800404E8(void* heap, void* p, long size);
extern "C" void fn_8020AD6C(long v);
extern "C" void WGL_SetColorUpdate__FUc(unsigned char c);
extern "C" void fn_803403A0(unsigned long a);
extern "C" void fn_8020B190(long a, unsigned char b, long c, long d, unsigned char e);
extern "C" void fn_8020B248(unsigned char v);
extern "C" void FB_FreeAll__13AFX_S_BuffersFv(void* buffers);
extern "C" void GXSetTevDirect(unsigned long stage);
extern "C" long fn_802825D4(void* self);
extern "C" void fn_80340080(unsigned long* p);
extern "C" void* memcpy(void* d, const void* src, unsigned long n);
extern "C" void fn_8033FB30(unsigned long a, unsigned long b, unsigned long c);
extern "C" void* __ct__13AFX_S_BuffersFv(void* self);
extern "C" void* __ct__13AFX_S_BigBlurFv(void* self);
extern "C" void* __ct__15AFX_S_DepthBlurFv(void* self);
extern "C" void* __ct__21AFX_S_ColorCorrectionFv(void* self);
extern "C" void* __ct__15AFX_S_RemanenceFv(void* self);
extern "C" void* __ct__12AFX_S_GodRayFv(void* self);
extern "C" void* __ct__10AFX_S_GlowFv(void* self);
extern "C" void* __ct__15AFX_S_CrossFadeFv(void* self);
extern "C" void* fn_80291BD0(void* self);
extern "C" void* fn_80292104(void* self);
extern "C" void* fn_80291D28(void* self);
extern "C" void* fn_80291E58(void* self);
extern "C" void* fn_80292038(void* self);
extern "C" void b_Init__5AFX_SFP13AFX_S_Buffers(void* self, void* buffers);
extern "C" long fn_80073E84(long a);
extern "C" void fn_80024D20(void* lock);
extern "C" void fn_80024D24(void* lock);
extern "C" void fn_8033B2B0();
extern "C" void fn_8033C330();
extern "C" unsigned short fn_8033C7C0();
extern "C" unsigned long OSGetTick();
extern "C" void GXSetDrawSync(unsigned short token);
extern "C" void* fn_800400DC(void* heap, unsigned long size, long align);
extern "C" void* memset(void* p, long c, unsigned long n);
extern "C" void GXSetCurrentMtx(unsigned long m);
extern "C" void GXSetVtxAttrFmt(unsigned long fmt, unsigned long attr, unsigned long cnt, unsigned long type, unsigned long frac);
extern "C" void GXSetDstAlpha(unsigned char enable, unsigned char alpha);
struct _GXColor { unsigned char r, g, b, a; };
extern "C" void GXSetCopyClear(_GXColor color, unsigned long zdepth);
extern "C" void fn_8020A71C(void* p, long* out);
extern "C" void fn_8033FC30(unsigned long a, unsigned long b, unsigned long c);
extern "C" void GXSetZMode(unsigned char enable, long func, unsigned char update);
extern "C" void GXSetVtxDesc(long attr, long type);
extern "C" void fn_8033FBF0(long a, unsigned char b, long c, long d, unsigned char e);
extern "C" void fn_80340410(unsigned char v);
extern "C" void GXSetBlendMode(long type, long src, long dst, long op);
extern "C" void fn_8033E030(unsigned char v);
extern "C" void fn_8033C280(unsigned char v);
extern "C" void fn_8033FE20(unsigned char v);
extern "C" void GXSetNumIndStages(unsigned char n);
extern "C" void fn_8033D240(long v);
extern "C" void fn_80340370(unsigned char v);
extern "C" void GXSetDither(unsigned char on);
extern "C" void VISetRGBOverDrive(long level);
extern "C" void fn_802927A0(void* self, long gpu);
extern "C" void DCZeroRange(void* p, unsigned long n);
extern "C" void DCFlushRangeNoSync(void* p, unsigned long n);
extern "C" void LCLoadBlocks(void* dst, void* src, unsigned long nBlocks);
extern "C" void LCQueueWait(unsigned long len);
extern "C" void PPCSync();
void MTH_Matrix33MulTrNoExtra(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* a, const MTH_tt_Vector3* t, const MTH_tt_Matrix44* b);
void MTH_Matrix44SetIdentity(MTH_tt_Matrix44* m);
void MEM_M_clearmemDC(void* p, unsigned long n);
struct MTH_tt_Vector2 { float x, y; };
enum _GXAttr { _GXAttr_Placeholder = 0 };
enum _GXAttrType { _GXAttrType_Placeholder = 0 };
enum _GXBlendMode { _GXBlendMode_Placeholder = 0 };
enum _GXBlendFactor { _GXBlendFactor_Placeholder = 0 };
enum _GXLogicOp { _GXLogicOp_Placeholder = 0 };
void WGL_SetVtxDesc(_GXAttr attr, _GXAttrType type);
void WGL_SetBlendMode(_GXBlendMode mode, _GXBlendFactor src, _GXBlendFactor dst, _GXLogicOp op);
extern "C" void fn_8020A740(unsigned char enable, long func, unsigned char update);   // cached GXSetZMode
extern "C" void fn_8033E060(long, long, long, long, long, long, long);
extern "C" void fn_8033FCC0(unsigned char, long, long, long);
extern "C" void GXSetTevOp(long stage, long mode);
extern "C" void GXBegin(unsigned long prim, unsigned long vtxfmt, unsigned short nverts);
extern "C" void GXClearVtxDesc();
extern "C" void GXSetTexCoordGen2(unsigned long coord, unsigned long func, unsigned long src, unsigned long mtx,
                                  unsigned long normalize, unsigned long postMtx);
extern "C" void GXGetProjectionv(float* v);
extern "C" void GXSetProjectionv(float* v);
extern "C" void GXSetProjection(void* m, unsigned long type);
extern "C" void C_MTXOrtho(void* m, float t, float b, float l, float r, float n, float f);
extern "C" void PSMTXIdentity(void* m);
extern "C" void GXLoadPosMtxImm(void* m, unsigned long id);
#define GX_WG_F32 (*(volatile float*)0xCC008000)
#define GX_WG_U32 (*(volatile unsigned long*)0xCC008000)
inline __attribute__((always_inline)) void GXPosition3f32(float x, float y, float z) {
    GX_WG_F32 = x;
    GX_WG_F32 = y;
    GX_WG_F32 = z;
}
inline __attribute__((always_inline)) void GXColor1u32(unsigned long c) { GX_WG_U32 = c; }
inline __attribute__((always_inline)) void GXTexCoord2f32(float s, float t) {
    GX_WG_F32 = s;
    GX_WG_F32 = t;
}
extern "C" void GXAbortFrame();
extern "C" void GXSetBreakPtCallback(void* cb);
extern "C" long OSDisableInterrupts();
extern "C" void OSRestoreInterrupts(long level);
extern "C" void fn_8033C7D0();
extern "C" long fn_8033CAB0(long a);
extern "C" void fn_8033CB90(long a);
extern "C" void fn_8006D598(void* p, ...);
extern "C" void fn_802D7700(long black);
extern "C" void fn_802D7570();
extern "C" void fn_802D65B0();
typedef void (*K3D_Cb)();
extern "C" void fn_802D5CA0(K3D_Cb cb);
extern "C" void fn_802D5CF0(K3D_Cb cb);
extern "C" void fn_802986F0();
extern "C" void fn_80298778();
void BPCallback();
extern char DoneQ[];
extern char lbl_8042D050[];
extern char lbl_8042D068[];
extern char lbl_804A807C[];                               // K3D heap
extern unsigned char lbl_8054D27C[2];
extern unsigned char lbl_8054E204;
extern unsigned long lbl_8054E208;
extern unsigned long lbl_8054EA98;

// 0x80292FCC: flags word (+4) selects the vertex components returned for the skin.
unsigned long GOM_skin::GetVertexComponents() const {
    if (!b_Applyable()) return 0;
    if (m_flags & 0x2) {
        if (fn_80292550((void*)this) == 0) return 0x20000040;
    }
    unsigned long r = 0x100000;
    if (m_flags & 0x10000) r |= 0x200000;
    return r;
}

// 0x80293058: software skinning (CPU path). Positions: dst = sum over bones of w * (src * boneMatrix), with
// the source vertices (K3D +0x8AC or +0x444) streamed into the locked cache (0xE0000000, first 0x550 vertices =
// 0x3FC0 bytes). Normals (when flags & 0x10000 and the normal count matches): same blend without translation from
// +0x448 (float3, or signed bytes * 1/64 when K3D flags & 0x04000000) into +0x8A0, then renormalised unless
// flags & 0x40000. Stitched skins (flags & 2) go to ApplyStitchSoftware or the GPU path (fn_802927A0).
#define SKIN_LC ((char*)0xE0000000)

// Locked-cache prefetch of len bytes of src (blocks of 32 bytes, at most 128 blocks per DMA).
#define SKIN_LC_LOAD(src, len, off, nb, ex) {                                                    \
    DCFlushRangeNoSync((src), ((len) + 0x1F) & ~0x1F);                                           \
    while ((len) > 0) {                                                                         \
        nb = (len) >> 5;                                                                        \
        ex = 0;                                                                                 \
        if (nb >= 0x80) {                                                                       \
            ex = 0x1000;                                                                        \
            nb = 0;                                                                             \
        } else if (nb == 0) {                                                                   \
            nb = 1;                                                                             \
        }                                                                                       \
        LCLoadBlocks(SKIN_LC + (off), (src) + (off), nb);                                       \
        ex += nb << 5;                                                                          \
        (off) += ex;                                                                            \
        (len) -= ex;                                                                            \
    }                                                                                           \
    LCQueueWait(0);                                                                             \
    PPCSync();                                                                                  \
}

// NONMATCHING: 98.9% logic verified block by block (calls, offsets, loop bounds, paired-single math); GPR coloring differs
// (instruction order now identical; only the callee-saved GPR numbers of blk/aligned/off/blocks and the loop temporaries differ)
void GOM_skin::Apply() {
    MTH_tt_Matrix44* gm;
    MTH_tt_Vector3 nrm;
    MTH_tt_Matrix44 m;
    register float F0, F1, F2, F3, F4, F5, F6, F7, F8, F9, F10;
    char* src;
    long rest;
    char* dst;
    unsigned short nb;
    unsigned long blocks;
    char* blk;
    unsigned long nv;
    unsigned long aligned;
    char* ndst;
    long noCopy;
    MTH_tt_Matrix44* pm;
    unsigned long size;
    long len;
    unsigned long off;
    unsigned long ex;
    unsigned long blocks2;
    unsigned long ex2;
    GOM_Bone* b;
    unsigned short n;
    GOM_Infl* e;
    GOM_Infl* p;
    unsigned long limit;
    long packed;
    long nlen;
    unsigned long noff;
    unsigned short nb2;
    char* nsrc;
    MTH_tt_Vector3* v;
    MTH_tt_Vector3* vend;
    blk = *(char**)((char*)lbl_8054E178 + 0x430);
    pm = &m;
    noCopy = 0;

    if (m_flags & 2) {
        if (fn_80292550(this) != 0) {
            ApplyStitchSoftware();
        } else {
            fn_802927A0(this, 1);
        }
        return;
    }
    if (!b_Applyable()) return;
    if (*(unsigned long*)((char*)lbl_8054E178 + 0x41C) & 4) {
        src = *(char**)((char*)lbl_8054E178 + 0x8AC);
        dst = *(char**)((char*)lbl_8054E178 + 0x8A4);
        if (dst == src) {
            dst = *(char**)((char*)lbl_8054E178 + 0x8B0);
        } else {
            noCopy = 1;
        }
    } else {
        src = *(char**)((char*)lbl_8054E178 + 0x444);
        noCopy = 1;
        dst = *(char**)((char*)lbl_8054E178 + 0x8A4);
    }
    if (*(K3D_GizmosArray**)(blk + 0xF0) != 0) (*(K3D_GizmosArray**)(blk + 0xF0))->Compute(1);
    nv = *(unsigned long*)((char*)lbl_8054E178 + 0x434);
    size = nv * 12;
    aligned = size & ~0x1F;
    DCZeroRange(dst, aligned);
    rest = size - aligned;
    if (rest != 0) memset(dst + aligned, 0, rest);
    nb = m_nBones;
    len = size;
    off = 0;
    if (size > 0x3FC0) len = 0x3FC0;
    SKIN_LC_LOAD(src, len, off, blocks, ex);

    // positions
    while (nb-- != 0) {
        b = m_bones[nb];
        n = b->nInf;
        p = b->infl;
        if ((*(K3D_GizmosArray**)(blk + 0xF0))->b_GetGizmosMatrixPtr(b->id, &gm)) {
            MTH_Matrix33MulTrNoExtra(pm, &b->m, (const MTH_tt_Vector3*)((char*)b + 0x34), gm);
        } else {
            MTH_Matrix44SetIdentity(pm);
        }
        register MTH_tt_Matrix44* _m = pm;
        asm {
            psq_l F7, 0x8(_m), 1, 0
            psq_l F6, 0x18(_m), 1, 0
            psq_l F1, 0x0(_m), 0, 0
            ps_merge00 F4, F7, F6
            psq_l F7, 0x28(_m), 1, 0
            psq_l F6, 0x38(_m), 1, 0
            psq_l F2, 0x10(_m), 0, 0
            ps_merge00 F5, F7, F6
            psq_l F3, 0x20(_m), 0, 0
            psq_l F0, 0x30(_m), 0, 0
        }
        for (e = p + n; p < e; p++) {
            register float w = p->w;
            register char* s;
            register char* d;
            unsigned short idx = p->idx;
            if (idx < 0x550) {
                s = SKIN_LC + idx * 12;
            } else {
                s = src + idx * 12;
            }
            d = dst + idx * 12;
            asm {
                psq_l F6, 0x0(s), 0, 0
                psq_l F7, 0x8(s), 1, 0
                ps_muls0 F9, F1, F6
                psq_l F8, 0x0(d), 0, 0
                ps_mul F10, F4, F6
                ps_madds1 F9, F2, F6, F9
                ps_madds0 F9, F3, F7, F9
                ps_add F9, F0, F9
                ps_madds0 F6, F9, w, F8
                ps_mul F9, F5, F7
                psq_st F6, 0x0(d), 0, 0
                ps_add F8, F10, F9
                psq_l F6, 0x8(d), 1, 0
                ps_sum0 F9, F8, F8, F8
                ps_madds0 F9, F9, w, F6
                psq_st F9, 0x8(d), 1, 0
            }
        }
    }

    // normals
    if ((m_flags & 0x10000) &&
        *(unsigned long*)((char*)lbl_8054E178 + 0x434) == *(unsigned long*)((char*)lbl_8054E178 + 0x438)) {
        limit = 0x550;
        packed = (*(unsigned long*)((char*)lbl_8054E178 + 0x41C) & 0x04000000) != 0;
        if (packed) limit = 0x1540;
        if (packed) {
            nlen = nv * 3;
        } else {
            nlen = (long)nv * 12;
        }
        noff = 0;
        nb2 = m_nBones;
        nsrc = *(char**)((char*)lbl_8054E178 + 0x448);
        ndst = *(char**)((char*)lbl_8054E178 + 0x8A0);
        if (nsrc == (char*)((unsigned long)nsrc & ~0x1F)) {
            if (size > 0x3FC0) nlen = 0x3FC0;
            SKIN_LC_LOAD(nsrc, nlen, noff, blocks2, ex2);
        } else {
            limit = 0;
        }
        *(unsigned long*)((char*)lbl_8054E178 + 0x41C) |= 0x01000000;
        DCZeroRange(ndst, aligned);
        if (rest != 0) memset(ndst + aligned, 0, rest);
        while (nb2-- != 0) {
            b = m_bones[nb2];
            n = b->nInf;
            p = b->infl;
            unsigned short gid = b->id;   // read before the null test of the gizmo array (target schedules the lhz above the branch)
            if (*(K3D_GizmosArray**)(blk + 0xF0) != 0 &&
                (*(K3D_GizmosArray**)(blk + 0xF0))->b_GetGizmosMatrixPtr((unsigned char)gid, &gm)) {
                MTH_tt_Matrix44* bm = &m_bones[nb2]->m;
                MTH_Matrix33MulTrNoExtra(&m, bm, (const MTH_tt_Vector3*)((char*)bm + 0x30), gm);
            } else {
                MTH_Matrix44SetIdentity(&m);
            }
            register MTH_tt_Matrix44* _m = pm;
            asm {
                psq_l F7, 0x8(_m), 1, 0
                psq_l F6, 0x18(_m), 1, 0
                psq_l F1, 0x0(_m), 0, 0
                ps_merge00 F4, F7, F6
                psq_l F2, 0x10(_m), 0, 0
                psq_l F3, 0x20(_m), 0, 0
                psq_l F5, 0x28(_m), 1, 0
            }
            for (e = p + n; p < e; p++) {
                register float w;
                register char* s;
                register char* d;
                unsigned short idx = p->idx;
                w = p->w;
                d = ndst + idx * 12;
                if (packed) {
                    signed char* c;
                    if (idx < limit) {
                        c = (signed char*)(SKIN_LC + idx * 3);
                    } else {
                        c = (signed char*)(nsrc + idx * 3);
                    }
                    nrm.x = c[0] / 64.0f;
                    nrm.y = c[1] / 64.0f;
                    nrm.z = c[2] / 64.0f;
                    s = (char*)&nrm;
                } else if (idx < limit) {
                    s = SKIN_LC + idx * 12;
                } else {
                    s = nsrc + idx * 12;
                }
                asm {
                    psq_l F6, 0x0(s), 0, 0
                    psq_l F7, 0x8(s), 1, 0
                    ps_muls0 F9, F1, F6
                    psq_l F8, 0x0(d), 0, 0
                    ps_mul F10, F4, F6
                    ps_madds1 F9, F2, F6, F9
                    ps_madds0 F9, F3, F7, F9
                    ps_madds0 F6, F9, w, F8
                    ps_mul F9, F5, F7
                    psq_st F6, 0x0(d), 0, 0
                    ps_sum1 F10, F10, F9, F10
                    psq_l F6, 0x8(d), 1, 0
                    ps_sum0 F9, F10, F10, F10
                    ps_madds0 F9, F9, w, F6
                    psq_st F9, 0x8(d), 1, 0
                }
            }
        }
        if (!(m_flags & 0x40000)) {
            v = (MTH_tt_Vector3*)ndst;
            vend = v + *(unsigned long*)((char*)lbl_8054E178 + 0x434);
            while (v < vend) {
                register MTH_tt_Vector3* q = v++;
                register float l2;
                register float c3;
                register float c05;
                asm {
                    psq_l F2, 0x0(q), 0, 0
                    lfs F1, 0x8(q)
                    ps_mul F2, F2, F2
                    ps_madd F1, F1, F1, F2
                    ps_sum0 l2, F1, F2, F2
                }
                if (0.0f != l2) {
                    c05 = 0.5f;
                    c3 = 3.0f;
                    asm {
                        frsqrte F2, l2
                        psq_l F6, 0x0(q), 0, 0
                        fmuls F5, F2, F2
                        fmuls F2, F2, c05
                        fnmsubs F5, F5, l2, c3
                        fmuls F1, F5, F2
                        ps_muls0 F2, F6, F1
                        psq_st F2, 0x0(q), 0, 0
                        psq_l F2, 0x8(q), 1, 0
                        ps_muls0 F1, F2, F1
                        psq_st F1, 0x8(q), 1, 0
                    }
                } else {
                    q->x = q->y = q->z = 0.0f;
                }
            }
        }
        *(char**)((char*)lbl_8054E178 + 0x448) = ndst;
        *(unsigned long*)((char*)lbl_8054E178 + 0x41C) &= ~0x04000000;
    }
    if (!noCopy) {
        MEM_M_clearmemDC(*(void**)((char*)lbl_8054E178 + 0x8A4), *(unsigned long*)((char*)lbl_8054E178 + 0x434) * 12);
        memcpy(*(void**)((char*)lbl_8054E178 + 0x8A4), *(void**)((char*)lbl_8054E178 + 0x8B0),
               *(unsigned long*)((char*)lbl_8054E178 + 0x434) * 12);
    }
    *(unsigned long*)((char*)lbl_8054E178 + 0x41C) |= 0x800000;
    *(void**)((char*)lbl_8054E178 + 0x444) = *(void**)((char*)lbl_8054E178 + 0x8A4);
    lbl_8054E178->SetWorldMatrix((const MTH_tt_TrMatrix*)(*(char**)(blk + 0xF0) + 8));
    *(void**)((char*)lbl_8054E178 + 0x440) = *(char**)(blk + 0xF0) + 8;
}

// 0x80293768
bool K3D_GizmosArray::b_GetGizmosMatrixPtr(unsigned long idx, MTH_tt_Matrix44** out) {
    unsigned char* base = (unsigned char*)this + idx;
    unsigned char v = base[0x128];
    if (v == 0xFF) return false;
    *out = (MTH_tt_Matrix44*)(*(char**)((char*)this + 0x22C) + (v << 6));
    return true;
}

// 0x80293798: clear the type slot, then build the effect object for this type (1..10 selected types).
void K3D_S::AFX_InitFromType(unsigned long type, unsigned long slot) {
    char* self = (char*)this;
    ((void**)*(void**)(self + 0x1AFB8))[slot] = 0;
    switch (type) {
    case 1: {
        void* p = fn_8001CBD8(lbl_804A807C, 0x1C);
        if (p != 0) p = __ct__13AFX_S_BigBlurFv(p);
        ((void**)*(void**)(self + 0x1AFB8))[slot] = p;
    } break;
    case 2: {
        void* p = fn_8001CBD8(lbl_804A807C, 0x28);
        if (p != 0) p = __ct__15AFX_S_DepthBlurFv(p);
        ((void**)*(void**)(self + 0x1AFB8))[slot] = p;
    } break;
    case 3: {
        void* p = fn_8001CBD8(lbl_804A807C, 0x40);
        if (p != 0) p = __ct__21AFX_S_ColorCorrectionFv(p);
        ((void**)*(void**)(self + 0x1AFB8))[slot] = p;
    } break;
    case 4: {
        void* p = fn_8001CBD8(lbl_804A807C, 0x20);
        if (p != 0) p = __ct__15AFX_S_RemanenceFv(p);
        ((void**)*(void**)(self + 0x1AFB8))[slot] = p;
    } break;
    case 5: {
        void* p = fn_8001CBD8(lbl_804A807C, 0x34);
        if (p != 0) p = __ct__12AFX_S_GodRayFv(p);
        ((void**)*(void**)(self + 0x1AFB8))[slot] = p;
    } break;
    case 7: {
        void* p = fn_8001CBD8(lbl_804A807C, 0x34);
        if (p != 0) p = fn_80291BD0(p);
        ((void**)*(void**)(self + 0x1AFB8))[slot] = p;
    } break;
    case 10: {
        void* p = fn_8001CBD8(lbl_804A807C, 0x68);
        if (p != 0) p = fn_80292104(p);
        ((void**)*(void**)(self + 0x1AFB8))[slot] = p;
    } break;
    default:
        ((void**)*(void**)(self + 0x1AFB8))[slot] = 0;
        break;
    }
}

// 0x8029394C
unsigned long K3D_S::AFX_u32_PerObjectGetTypeIdx(unsigned long slot) {
    for (unsigned long i = 0; i < 4; i++) {
        AFX_T* a = afx[i];
        if (a != 0 && a->v3() == slot) return i;
    }
    return -1;
}

// 0x802939C8: per-object effect slots 0..3; the slot is the current count (0x1AFD4). Unknown types store null.
long K3D_S::AFX_b_PerObjectInit(unsigned long type) {
    char* self = (char*)this;
    if (*(unsigned long*)(self + 0x1AFD4) > 4) return 0;
    switch (type) {
    case 6: {
        void* p = fn_8001CBD8(lbl_804A807C, 0x48);
        if (p != 0) p = __ct__10AFX_S_GlowFv(p);
        ((AFX_T**)(self + 0x1AFBC))[*(unsigned long*)(self + 0x1AFD4)] = (AFX_T*)p;
    } break;
    case 8: {
        void* p = fn_8001CBD8(lbl_804A807C, 0x4C);
        if (p != 0) p = fn_80291D28(p);
        ((AFX_T**)(self + 0x1AFBC))[*(unsigned long*)(self + 0x1AFD4)] = (AFX_T*)p;
    } break;
    case 9: {
        void* p = fn_8001CBD8(lbl_804A807C, 0x64);
        if (p != 0) p = fn_80291E58(p);
        ((AFX_T**)(self + 0x1AFBC))[*(unsigned long*)(self + 0x1AFD4)] = (AFX_T*)p;
    } break;
    case 12: {
        void* p = fn_8001CBD8(lbl_804A807C, 0x38);
        if (p != 0) p = fn_80292038(p);
        ((AFX_T**)(self + 0x1AFBC))[*(unsigned long*)(self + 0x1AFD4)] = (AFX_T*)p;
    } break;
    default:
        ((AFX_T**)(self + 0x1AFBC))[*(unsigned long*)(self + 0x1AFD4)] = 0;
        break;
    }
    b_Init__5AFX_SFP13AFX_S_Buffers((void*)((AFX_T**)(self + 0x1AFBC))[*(unsigned long*)(self + 0x1AFD4)], *(void**)(self + 0x1AFA8));
    return 1;
}

// 0x80293B2C
unsigned long K3D_S::AFX_u32_ExternalGetTypeIdx(unsigned long slot) {
    for (unsigned long i = 0; i < 1; i++) {
        AFX_T* a = afx[4 + i];
        if (a != 0 && a->v3() == slot) return i;
    }
    return -1;
}

// 0x80293B90
long K3D_S::AFX_b_ExternalInit(unsigned long type) {
    if (extCount > 1) return 0;
    if (type == 0xB) {
        void* p = fn_8001CBD8(lbl_804A807C, 0x3C);
        if (p != 0) p = __ct__15AFX_S_CrossFadeFv(p);
        afx[4 + extCount] = (AFX_T*)p;
    }
    b_Init__5AFX_SFP13AFX_S_Buffers(afx[4 + extCount], *(void**)((char*)this + 0x1AFA8));
    return 1;
}

// 0x80293C28
void K3D_S::AFX_Init() {
    char* self = (char*)this;
    if (*(void**)(self + 0x1AFB8) == 0 && *(unsigned long*)(self + 0x19E44) != 0) {
        void* p = fn_8001CBD8(lbl_804A807C, *(unsigned long*)(self + 0x19E44) << 2);
        *(void**)(self + 0x1AFB8) = p;
        memset(p, 0, *(unsigned long*)(self + 0x19E44) << 2);
    }
    if (*(void**)(self + 0x1AFA8) == 0) {
        void* b = fn_8001CBD8(lbl_804A807C, 0x160);
        if (b != 0) b = __ct__13AFX_S_BuffersFv(b);
        *(void**)(self + 0x1AFA8) = b;
        fn_80287458(b);
        memset(self + 0x1AFBC, 0, 0x10);
        memset(self + 0x1AFCC, 0, 4);
    }
    *(long*)(self + 0x1AFAC) = 1;
    *(long*)(self + 0x1AFB4) = 1;
}

// 0x80293D04
long K3D_S::AFX_b_Build(K3D_HLSL_Instance* h) {
    char* self = (char*)this;
    char* inst = (char*)h;
    if (*(unsigned long*)(self + 0x19E44) == 0) return 0;
    long slot = *(long*)(inst + 0x24);
    if (slot == -1) {
        unsigned long type = *(unsigned long*)(inst + 0x08);
        if (type != 0xFFFFFFFFUL && type != 0) {
            AFX_InitFromType(type, *(unsigned long*)(self + 0x1AFD0));
            AFX_T* p = (AFX_T*)((void**)*(void**)(self + 0x1AFB8))[*(unsigned long*)(self + 0x1AFD0)];
            if (p != 0) {
                b_Init__5AFX_SFP13AFX_S_Buffers(p, *(void**)(self + 0x1AFA8));
                p = (AFX_T*)((void**)*(void**)(self + 0x1AFB8))[*(unsigned long*)(self + 0x1AFD0)];
                p->v2(*(unsigned long*)(inst + 0x14), *(unsigned long*)(inst + 0x18), 1);
                p = (AFX_T*)((void**)*(void**)(self + 0x1AFB8))[*(unsigned long*)(self + 0x1AFD0)];
                p->v2(*(unsigned long*)(inst + 0x1C), *(unsigned long*)(inst + 0x20), 0);
                return 1;
            }
            return 0;
        }
    } else {
        AFX_T* p = (AFX_T*)((void**)*(void**)(self + 0x1AFB8))[slot];
        p->v2(*(unsigned long*)(inst + 0x14), *(unsigned long*)(inst + 0x18), 1);
        p = (AFX_T*)((void**)*(void**)(self + 0x1AFB8))[*(unsigned long*)(inst + 0x24)];
        p->v2(*(unsigned long*)(inst + 0x1C), *(unsigned long*)(inst + 0x20), 0);
        return 1;
    }
    return 0;
}

// 0x80293E6C
void K3D_S::AFX_Destroy() {
    char* self = (char*)this;
    if (*(void**)(self + 0x1AFB8) != 0) {
        for (unsigned long i = 0; i < *(unsigned long*)(self + 0x19E44); i++) {
            AFX_T* p = ((AFX_T**)*(void**)(self + 0x1AFB8))[i];
            if (p != 0) delete p;
        }
        fn_800403C4(lbl_804A807C, *(void**)(self + 0x1AFB8));
        *(void**)(self + 0x1AFB8) = 0;
    }
    fn_802940BC((void*)this);
    void* buf = *(void**)(self + 0x1AFA8);
    *(unsigned long*)(self + 0x19E44) = 0;
    if (buf != 0) {
        fn_802873EC(buf, 1);
        *(void**)(self + 0x1AFA8) = 0;
    }
}

// 0x80293F38
void K3D_S::AFX_Destroy(K3D_HLSL_Instance* h) {
    char* self = (char*)this;
    char* inst = (char*)h;
    unsigned long idx = *(unsigned long*)(inst + 0x24);
    unsigned long n = *(unsigned long*)(self + 0x1AFD0);
    unsigned long found = -1;
    if (idx != 0xFFFFFFFFUL) {
        AFX_T* p = (AFX_T*)((void**)*(void**)(self + 0x1AFB8))[idx];
        if (p != 0) delete p;
        unsigned long cap = *(unsigned long*)(self + 0x19E44);
        if (cap > 1 && idx < cap - 1) {
            void** arr = (void**)*(void**)(self + 0x1AFB8);
            fn_802AB9F8(&arr[idx], &arr[idx + 1], (cap - (idx + 1)) * 4);
        }
        ((void**)*(void**)(self + 0x1AFB8))[*(unsigned long*)(self + 0x19E44) - 1] = 0;
        *(unsigned long*)(self + 0x1AFD0) = *(unsigned long*)(self + 0x1AFD0) - 1;
    }
    *(unsigned long*)(self + 0x19E44) = *(unsigned long*)(self + 0x19E44) - 1;
    for (unsigned long i = 0; i < n; i++) {
        unsigned long ei;
        char* e = (char*)list[i];
        ei = *(unsigned long*)(e + 0x24);
        if (ei > idx) {
            *(unsigned long*)(e + 0x24) = ei - 1;
        } else if (e == (char*)h) {
            found = i;
        }
    }
    if (found != -1) {
        fn_802AB9F8(&((void**)(self + 0x19E20))[found], &((void**)(self + 0x19E20))[found + 1], (n - (found + 1)) * 4);
    }
    *(long*)(self + 0x19E40) = 0;
    *(long*)(self + 0x1AFAC) = 1;
}

// 0x802940BC (unnamed): release the per-object and external slots.
extern "C" void fn_802940BC(void* self) {
    K3D_S* s = (K3D_S*)self;
    if ((char*)self + 0x1AFBC != 0) {
        for (unsigned long i = 0; i < 4; i++) {
            if (s->afx[i] != 0) {
                delete s->afx[i];
                s->afx[i] = 0;
            }
        }
        s->m1AFD4 = 0;
    }
    if ((char*)self + 0x1AFCC != 0) {
        for (unsigned long i = 0; i < 1; i++) {
            if (s->afx[4 + i] != 0) {
                delete s->afx[4 + i];
                s->afx[4 + i] = 0;
            }
        }
        s->extCount = 0;
    }
}

// 0x802941A0 (AFX_Reinit): virtual slot 16 then flag word
extern "C" void fn_802941A0(void* self) {
    ((K3D_VT16*)self)->s16();
    *(long*)((char*)self + 0x1AFB0) = 1;
}

// 0x802941E4 (unnamed; AFX per-view apply): when a rebuild is pending, rebuilds the per-type effect slots
// (records 0x19DE0, 8 bytes: id, pass mask, instance); then saves the GX state block, resets the TEV/fog/blend
// state, runs every built effect whose record matches the view id and current pass, and restores the state.
extern "C" void fn_802941E4(void* arg0, unsigned long id) {
    K3D_S* s = (K3D_S*)arg0;
    char* self = (char*)arg0;
    if (*(long*)(self + 0x1AFB4) == 0) return;
    if (*(long*)(self + 0x1AFAC) != 0 || *(long*)(self + 0x1AFB0) != 0) {
        s->slots = (AFX_T**)fn_800404E8(lbl_804A807C, s->slots, s->cap * 4);
        for (unsigned long i = 0; i < s->recCount; i++) {
            K3D_HLSL_Instance* inst = s->recs[i].inst;
            long slot = *(long*)((char*)inst + 0x24);
            if (slot == -1) {
                if (s->AFX_b_Build(inst) != 0) {
                    *(unsigned long*)((char*)s->recs[i].inst + 0x24) = *(unsigned long*)(self + 0x1AFD0);
                    s->list[*(unsigned long*)(self + 0x1AFD0)] = s->recs[i].inst;
                    *(unsigned long*)(self + 0x1AFD0) = *(unsigned long*)(self + 0x1AFD0) + 1;
                }
            } else if (*(long*)(self + 0x1AFB0) != 0) {
                AFX_T* p = (AFX_T*)((void**)*(void**)(self + 0x1AFB8))[slot];
                if (p != 0) {
                    p->v2(*(unsigned long*)((char*)inst + 0x1C), *(unsigned long*)((char*)inst + 0x20), 0);
                }
            }
        }
        for (unsigned long k = s->slotCount; k < s->cap; k++) {
            s->slots[k] = 0;
        }
        s->initPending = 0;
        s->reinitPending = 0;
    }
    WGL_HW_States saved;
    WGL_HW_States* cur = lbl_8054E1C8;
    HWS_COPY(&saved, cur);
    fn_8020AD6C(0);
    WGL_SetColorUpdate__FUc(1);
    WGL_HW_States* R = lbl_8054E1C8;
    if (R->m131 != 0 || R->m00 != 0) {
        fn_803403A0(0);
        R->m131 = 0;
    }
    for (unsigned long k = 0; k < 8; k++) {
        R = lbl_8054E1C8;
        if (R->ab0.v[k] != 0 || R->af0.v[k] != 0 || R->m00 != 0) {
            R->ab0.v[k] = 0;
            R->af0.v[k] = 0;
            fn_8033FB30(k, R->ab0.v[k], R->af0.v[k]);
        }
        GXSetTevDirect(k);
    }
    lbl_8054E1C8->SetFog(_GXFogType_Placeholder, 0.0f, 0.0f, 0.0f, 0.0f, lbl_8054E1C8->m1d4);
    fn_8020B190(7, 0, 1, 0, 0);
    fn_8020B248(0);
    if (s->buffers != 0) {
        FB_FreeAll__13AFX_S_BuffersFv(s->buffers);
    }
    for (unsigned long i = 0; i < s->recCount; i++) {
        if (id == s->recs[i].id && (s->recs[i].mask & (1 << fn_802825D4(arg0))) != 0) {
            K3D_HLSL_Instance* inst = s->recs[i].inst;
            if (inst != 0) {
                long slot = *(long*)((char*)inst + 0x24);
                if (slot != -1) {
                    AFX_T* p = (AFX_T*)((void**)*(void**)(self + 0x1AFB8))[slot];
                    if ((*(unsigned long*)((char*)p + 4) & 1) == 0) {
                        *(unsigned long*)((char*)p + 0x10) = *(unsigned long*)(self + 0x870);
                        *(unsigned long*)((char*)p + 0x14) = *(unsigned long*)(self + 0x874);
                        p->v1();
                    }
                }
            }
        }
    }
    saved.Apply(1);
    unsigned long a = *(unsigned long*)((char*)lbl_8054E178 + 0x1AE0C);
    WGL_HW_States* fs = lbl_8054E1C8;
    if (fs->m1d4 != a || fs->m00 != 0) {
        unsigned long b = a;
        fn_80340080(&b);
        fn_8020A71C(&fs->m1d4, (long*)&a);
    }
    lbl_8054E178->RSFogged(*(unsigned long*)((char*)lbl_8054E178 + 0x5BC));
}

// Cached GX setters of the render-state block (inlined into WGL_HW_States::Apply): each one calls GX only when
// the value differs from the current block lbl_8054E1C8 or its force flag (m00) is set.
#define HWS_INLINE inline __attribute__((always_inline))
HWS_INLINE void HWS_SetZMode(unsigned char en, long func, unsigned char upd) {
    WGL_HW_States* R = lbl_8054E1C8;
    if (en != R->m04 || upd != R->m0c || func != R->m08 || R->m00 != 0) {
        GXSetZMode(en, func, upd);
        R->m04 = en;
        R->m0c = upd;
        R->m08 = func;
    }
}
HWS_INLINE void HWS_SetVtxDesc(long attr, long type) {
    WGL_HW_States* R = lbl_8054E1C8;
    if (type != R->a34.v[attr] || R->m00 != 0) {
        GXSetVtxDesc(attr, type);
        R->a34.v[attr] = type;
    }
}
HWS_INLINE void HWS_Set84(long a, unsigned char b, long c, long d, unsigned char e) {
    WGL_HW_States* R = lbl_8054E1C8;
    if (R->m84 != a || R->m88 != b || R->m8c != c || R->m90 != d || R->m94 != e || R->m00 != 0) {
        fn_8033FBF0(a, b, c, d, e);
        R->m84 = a;
        R->m88 = b;
        R->m8c = c;
        R->m90 = d;
        R->m94 = e;
    }
}
HWS_INLINE void HWS_Set95(unsigned char v) {
    WGL_HW_States* R = lbl_8054E1C8;
    if (R->m95 != v || R->m00 != 0) {
        R->m95 = v;
        fn_80340410(v);
    }
}
HWS_INLINE void HWS_SetBlendMode(long type, long src, long dst, long op) {
    WGL_HW_States* R = lbl_8054E1C8;
    if (R->m00 != 0 || R->m98 != type ||
        !((type == 1 && R->m9c == src && R->ma0 == dst) || (type == 2 && R->ma4 == op))) {
        GXSetBlendMode(type, src, dst, op);
        R->m98 = type;
        R->m9c = src;
        R->ma0 = dst;
        R->ma4 = op;
    }
}
HWS_INLINE void HWS_SetA8(unsigned char v) {
    WGL_HW_States* R = lbl_8054E1C8;
    if (R->ma8 != v || R->m00 != 0) {
        R->ma8 = v;
        fn_8033E030(v);
    }
}
HWS_INLINE void HWS_SetA9(unsigned char v) {
    lbl_8054E1C8->ma9 = v;
    fn_8033C280(v);
}
HWS_INLINE void HWS_SetAA(unsigned char v) {
    WGL_HW_States* R = lbl_8054E1C8;
    if (R->maa != v || R->m00 != 0) {
        R->maa = v;
        fn_8033FE20(v);
    }
}
HWS_INLINE void HWS_SetNumIndStages(unsigned char v) {
    WGL_HW_States* R = lbl_8054E1C8;
    if (R->mab != v || R->m00 != 0) {
        R->mab = v;
        GXSetNumIndStages(v);
    }
}
HWS_INLINE void HWS_SetAC(long v) {
    WGL_HW_States* R = lbl_8054E1C8;
    if (R->mac != v || R->m00 != 0) {
        R->mac = v;
        fn_8033D240(v);
    }
}
HWS_INLINE void HWS_SetColorUpdate(unsigned char v) {
    WGL_HW_States* R = lbl_8054E1C8;
    if (R->m130 != v || R->m00 != 0) {
        fn_80340370(v);
        R->m130 = v;
    }
}
HWS_INLINE void HWS_SetAlphaUpdate(unsigned char v) {
    WGL_HW_States* R = lbl_8054E1C8;
    if (R->m131 != v || R->m00 != 0) {
        fn_803403A0(v);
        R->m131 = v;
    }
}
HWS_INLINE void HWS_SetCurrentMtx(unsigned long v) {
    WGL_HW_States* R = lbl_8054E1C8;
    if (R->m1b8 != v || R->m00 != 0) {
        GXSetCurrentMtx(v);
        R->m1b8 = v;
    }
}
HWS_INLINE void HWS_SetDither(unsigned char v) {
    WGL_HW_States* R = lbl_8054E1C8;
    if (R->m1c4 != v || R->m00 != 0) {
        GXSetDither(v);
        R->m1c4 = v;
    }
}
HWS_INLINE void HWS_SetTevStage(long i, long a, long b) {
    WGL_HW_States* R = lbl_8054E1C8;
    if (a != R->ab0.v[i] || b != R->af0.v[i] || R->m00 != 0) {
        R->ab0.v[i] = a;
        R->af0.v[i] = b;
        fn_8033FB30(i, R->ab0.v[i], R->af0.v[i]);
    }
}
HWS_INLINE void HWS_SetRGBOverDrive(long v) {
    WGL_HW_States* R = lbl_8054E1C8;
    if (R->m1c8 != v || R->m00 != 0) {
        VISetRGBOverDrive(v);
        R->m1c8 = v;
    }
}
HWS_INLINE void HWS_Set1E8(long op, long fmt, unsigned long bias) {
    WGL_HW_States* R = lbl_8054E1C8;
    if (op != R->m1e8 || bias != R->m1f0 || fmt != R->m1ec || R->m00 != 0) {
        fn_8033FC30(op, fmt, bias);
        R->m1e8 = op;
        R->m1ec = fmt;
        R->m1f0 = bias;
    }
}
HWS_INLINE void HWS_SetCopyClear(_GXColor c, unsigned long z) {
    WGL_HW_States* R = lbl_8054E1C8;
    if (*(unsigned long*)&c != R->m1f4 || z != R->m1f8) {
        GXSetCopyClear(c, z);
        fn_8020A71C(&R->m1f4, (long*)&c);
        R->m1f8 = z;
    }
}

// 0x80294794: draws a screen quad (4 vertices: position, colour, optional texcoord) with an orthographic
// projection (0..1 x 0..1, near 0, far 1000), identity position matrix and the blend preset `blend`
// (0..6, 0x19..0x1C aliases; others leave the blend state). The previous projection is restored at the end.
void K3D_S::DrawQuad(MTH_tt_Vector3* pos, MTH_tt_Vector2* uv, unsigned long* colors, unsigned long blend,
                     unsigned long zTest, unsigned long textured) {
    float projv[7];
    float ortho[4][4];
    float view[3][4];
    GXGetProjectionv(projv);
    C_MTXOrtho(ortho, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1000.0f);
    GXSetProjection(ortho, 1);
    PSMTXIdentity(view);
    GXLoadPosMtxImm(view, 0);
    HWS_SetAC(0);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    memset(&lbl_8054E1C8->a34, 0, sizeof(HWS_A20));
    GXClearVtxDesc();
    WGL_SetVtxDesc((_GXAttr)9, (_GXAttrType)1);
    WGL_SetVtxDesc((_GXAttr)0xB, (_GXAttrType)1);
    WGL_SetVtxDesc((_GXAttr)0xD, (_GXAttrType)(textured != 0));
    fn_8020A740(0, 7, 0);
    if (zTest != 0) fn_8020A740(1, 7, 1);
    fn_8033E060(4, 0, 1, 1, 0, 2, 2);
    HWS_Set84(0, 0, 1, 7, 0);
    HWS_Set95(0);
    switch (blend) {
    case 0:
    case 0x1A:
    case 0x1C:
        WGL_SetBlendMode((_GXBlendMode)0, (_GXBlendFactor)1, (_GXBlendFactor)0, (_GXLogicOp)5);
        break;
    case 1:
        WGL_SetBlendMode((_GXBlendMode)1, (_GXBlendFactor)4, (_GXBlendFactor)5, (_GXLogicOp)5);
        break;
    case 2:
        WGL_SetBlendMode((_GXBlendMode)1, (_GXBlendFactor)1, (_GXBlendFactor)5, (_GXLogicOp)5);
        break;
    case 3:
        if ((long)lbl_8054E1C8->m1bc == 1) {
            WGL_SetBlendMode((_GXBlendMode)1, (_GXBlendFactor)6, (_GXBlendFactor)7, (_GXLogicOp)5);
        } else {
            WGL_SetBlendMode((_GXBlendMode)1, (_GXBlendFactor)4, (_GXBlendFactor)5, (_GXLogicOp)5);
        }
        break;
    case 4:
    case 0x19:
        if ((long)lbl_8054E1C8->m1bc == 1) {
            WGL_SetBlendMode((_GXBlendMode)1, (_GXBlendFactor)6, (_GXBlendFactor)1, (_GXLogicOp)5);
        } else {
            WGL_SetBlendMode((_GXBlendMode)1, (_GXBlendFactor)4, (_GXBlendFactor)1, (_GXLogicOp)5);
        }
        break;
    case 5:
    case 0x1B:
        WGL_SetBlendMode((_GXBlendMode)1, (_GXBlendFactor)1, (_GXBlendFactor)1, (_GXLogicOp)5);
        break;
    case 6:
        WGL_SetBlendMode((_GXBlendMode)1, (_GXBlendFactor)1, (_GXBlendFactor)1, (_GXLogicOp)0xA);
        break;
    }
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    HWS_SetA8(1);
    HWS_SetAA(1);
    if (textured != 0) {
        HWS_SetA9(1);
        fn_8033FCC0(0, 0, 0, 4);
        GXSetTevOp(0, 0);
    } else {
        HWS_SetA9(0);
        fn_8033FCC0(0, 0xFF, 0xFF, 4);
        GXSetTevOp(0, 4);
    }
    GXBegin(0x80, 0, 4);
    for (long i = 0; i < 4; i++) {
        GXPosition3f32(pos[i].x, pos[i].y, pos[i].z);
        GXColor1u32(colors[i]);
        if (textured != 0) GXTexCoord2f32(uv[i].x, uv[i].y);
    }
    GXSetProjectionv(projv);
}

// 0x80294C48: builds the default render-state block (sizes/offsets as in the stores below).
extern "C" void WGL_HW_States_Init__Fv() {
    if (lbl_8054E1C8 == 0) lbl_8054E1C8 = (WGL_HW_States*)fn_800400DC(lbl_804A807C, 0x1FC, 0x15);
    memset_generic(WST, -1, 0x1FC);
    *(unsigned long*)(WST + 0x00) = 0;
    *(unsigned char*)(WST + 0x04) = 1;
    *(unsigned long*)(WST + 0x08) = 3;
    *(unsigned char*)(WST + 0x0C) = 1;
    memset_generic(WST + 0x10, 0, 0x24);
    memset_generic(WST + 0x34, 0, 0x50);
    *(unsigned long*)(WST + 0x84) = 7;
    *(unsigned char*)(WST + 0x88) = 0;
    *(unsigned long*)(WST + 0x8C) = 1;
    *(unsigned long*)(WST + 0x90) = 7;
    *(unsigned char*)(WST + 0x94) = 0;
    *(unsigned char*)(WST + 0x95) = 0;
    *(unsigned long*)(WST + 0x98) = 0;
    *(unsigned long*)(WST + 0x9C) = 0;
    *(unsigned long*)(WST + 0xA0) = 0;
    *(unsigned long*)(WST + 0xA4) = 5;
    *(unsigned char*)(WST + 0xA8) = 1;
    *(unsigned char*)(WST + 0xA9) = 1;
    *(unsigned char*)(WST + 0xAA) = 1;
    *(unsigned char*)(WST + 0xAB) = 0;
    *(unsigned long*)(WST + 0xAC) = 1;
    *(unsigned char*)(WST + 0x130) = 1;
    *(unsigned char*)(WST + 0x131) = 1;
    *(unsigned char*)(WST + 0x1C4) = 1;
    *(unsigned char*)(WST + 0x1CC) = 1;
    *(unsigned char*)(WST + 0x1CD) = 1;
    for (long i = 0; i < 16; i++) {
        lbl_8054E1C8->ab0.v[i] = 0;
        lbl_8054E1C8->af0.v[i] = 0;
    }
    memset_generic(WST + 0x134, 0, 0x68);
    memset_generic(WST + 0x19C, 0, 0x1A);
    *(unsigned long*)(WST + 0x1B8) = 0;
    GXSetCurrentMtx(0);
    *(unsigned long*)(WST + 0x1BC) = 0;
    *(unsigned long*)(WST + 0x1C0) = 0;
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xA, 0, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xC, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    GXSetDstAlpha(0, 0);
    *(unsigned long*)(WST + 0x1E8) = 0;
    *(unsigned long*)(WST + 0x1EC) = 0x11;
    *(unsigned long*)(WST + 0x1F0) = 0;
    fn_8033FC30(*(unsigned long*)(WST + 0x1E8), *(unsigned long*)(WST + 0x1EC), *(unsigned long*)(WST + 0x1F0));
    long spC = 0;
    fn_8020A71C(WST + 0x1F4, &spC);
    *(unsigned long*)(WST + 0x1F8) = 0x1000000 - 1;
    unsigned long sp8 = *(unsigned long*)(WST + 0x1F4);
    GXSetCopyClear(*(_GXColor*)&sp8, *(unsigned long*)(WST + 0x1F8));
    *(unsigned long*)(WST + 0x1C8) = 0xA;
    lbl_8054E1C8->Apply(0);
}

// 0x80294F1C: send this render-state block to GX. flags != 0: through the cached setters (only what differs
// from the current block lbl_8054E1C8, or everything when its force flag is set, updating the current block);
// flags == 0: every GX setter unconditionally, without touching the current block.
void WGL_HW_States::Apply(unsigned long flags) {
    if (flags != 0) {
        HWS_SetZMode(m04, m08, m0c);
        for (long i = 0; i < 20; i++) HWS_SetVtxDesc(i, a34.v[i]);
        HWS_Set84(m84, m88, m8c, m90, m94);
        HWS_Set95(m95);
        HWS_SetBlendMode(m98, m9c, ma0, ma4);
        HWS_SetA8(ma8);
        HWS_SetA9(ma9);
        HWS_SetAA(maa);
        HWS_SetNumIndStages(mab);
        HWS_SetAC(mac);
        HWS_SetColorUpdate(m130);
        HWS_SetAlphaUpdate(m131);
        HWS_SetCurrentMtx(m1b8);
        HWS_SetDither(m1c4);
        for (long i = 0; i < 16; i++) HWS_SetTevStage(i, ab0.v[i], af0.v[i]);
        HWS_SetRGBOverDrive(m1c8);
        HWS_Set1E8(m1e8, m1ec, m1f0);
        HWS_SetCopyClear(*(_GXColor*)&m1f4, m1f8);
    } else {
        GXSetZMode(m04, m08, m0c);
        for (long i = 0; i < 20; i++) GXSetVtxDesc(i, a34.v[i]);
        fn_8033FBF0(m84, m88, m8c, m90, m94);
        fn_80340410(m95);
        GXSetBlendMode(m98, m9c, ma0, ma4);
        fn_8033E030(ma8);
        fn_8033C280(ma9);
        fn_8033FE20(maa);
        GXSetNumIndStages(mab);
        fn_8033D240(mac);
        fn_80340370(m130);
        fn_803403A0(m131);
        GXSetCurrentMtx(m1b8);
        GXSetDither(m1c4);
        for (long i = 0; i < 16; i++) fn_8033FB30(i, ab0.v[i], af0.v[i]);
        fn_8033FC30(m1e8, m1ec, m1f0);
        GXSetCopyClear(*(_GXColor*)&m1f4, m1f8);
        VISetRGBOverDrive(m1c8);
    }
}

// 0x802954E0
extern "C" void WGL_ClearXFBRq__Fv() {
    lbl_8054D27C[0] = 1;
    lbl_8054D27C[1] = 1;
}

// 0x802954F4
extern "C" void WGL_WaitDrawSync__Fv() {
    OSGetTick();
    GXSetDrawSync(0xC0DE);
    fn_8033C330();
    for (;;) {
        volatile unsigned short t = fn_8033C7C0();
        if (lbl_8054E208 >= 0x12C) {
            lbl_8054E204 = 1;
            break;
        }
        if (t == 0xC0DE) break;
    }
    GXSetDrawSync(0xC1DE);
}

// 0x80295564
void K3D_S::LockDisplay() {
    fn_80024D20((char*)this + 0x1ADD4);
    fn_8033B2B0();
}

// 0x80295590
void K3D_S::UnlockDisplay() {
    fn_80024D24((char*)this + 0x1ADD4);
}

// 0x8029559C
void K3D_S::DisplayBlackScreen(unsigned long on) {
    char* self = (char*)this;
    if (*(long*)(self + 0x1ADEC) == 0 && lbl_8054EA98 == 0) fn_80073E84(1);
    *(unsigned long*)(self + 0x1ADEC) = on;
}

// 0x802955F4 (unnamed; GPU frame-end / reset handler): when the reset flag is set, re-initialises the GX
// state and the vertex formats; otherwise it takes the next finished GPU frame from DoneQ.
extern "C" void fn_802955F4() {
    if (lbl_8054E204 != 0) {
        lbl_8054E204 = 0;
        fn_8006D598(lbl_8042D050, OSGetTick());
        fn_8006D598(lbl_8042D068);
        long saved = fn_8033CAB0(0);
        fn_802D7700(1);
        fn_802D7570();
        fn_802D65B0();
        fn_802D5CA0(0);
        fn_802D5CF0(0);
        GXSetBreakPtCallback(0);
        fn_8033CB90(0);
        GXAbortFrame();
        long level = OSDisableInterrupts();
        lbl_8054E178->BaseGXInit();
        lbl_8054E178->ResetXFBs();
        fn_8033CB90(0);
        fn_8033C330();
        fn_8033C7D0();
        OSRestoreInterrupts(level);
        lbl_8054E178->InitVertexFormats();
        fn_8033CAB0(saved);
        fn_802D5CA0(fn_802986F0);
        fn_802D5CF0(fn_80298778);
        GXSetBreakPtCallback((void*)BPCallback);
        fn_802D7700(0);
        fn_802D7570();
        fn_802D65B0();
        fn_802D65B0();
        return;
    }
    QItem_ item;
    item = dequeue((Queue_*)DoneQ);
    ((K3D_VertexBufferManager_WII*)*(void**)((char*)lbl_8054E178 + 0x8E0))->NextGPUFrame();
}

// 0x80295738: QItem assignment copies three words and returns this.
QItem_& QItem_::operator=(const QItem_& o) {
    f0 = o.f0;
    f4 = o.f4;
    f8 = o.f8;
    return *this;
}
