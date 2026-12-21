// K3D_S render root (lbl_8054E178): ctor, global geometry buffers, heap/engine textures, frame begin/end, the GX clear quad,
// the cartoon ramp texture and the per-frame aspect/ratio viewport words. 0x80295754-0x80296FC0.
// Heap = lbl_804A807C (its tag word at +0x24 is passed to every fn_800400DC allocation).
// Virtual calls use the asm slot offset (vptr + off, off = 8 + 4*index) through VSLOT.
// The K3D_S layout below is the one used by the render TU (verified from the asm offsets of this packet).
#include "LyN/lyn.h"

enum K3D_Ratio_ { K3D_Ratio_0 = 0, K3D_Ratio_1, K3D_Ratio_2, K3D_Ratio_3, K3D_Ratio_4, K3D_Ratio_5, K3D_Ratio_6, K3D_Ratio_7 };

extern char lbl_804A807C[];                    // engine heap (bss)
extern char lbl_80471450[];                    // K3D_S vtable
extern char lbl_8042D098[];                    // thread argument block
extern char CUThread[];                        // thread object
extern char RenderQ[];                         // render queue
extern char DoneQ[];                           // done queue
extern char __vt__25K3D_VertexFormatManager_S[];
extern unsigned char lbl_8054E1F8[8];          // thread queue (OSSleepThread)
extern const float lbl_8054F950;                     // 50.0f (an extern const: not folded, but its load may move above stores)
extern void* lbl_8054E1D8;
extern void* lbl_8054E1DC;
extern void* lbl_8054E1F0;
extern void* lbl_8054E1C8;                     // render-state block (WGL states)
extern void* lbl_8054E200;                     // thread pointer
extern void* lbl_8054E090;                     // visibility manager
extern void* lbl_8054DCF8;                     // AFX alloc callback
extern void* lbl_8054DCFC;                     // AFX free callback
extern unsigned long lbl_8054E1D0;
extern unsigned short lbl_8054D278;
extern unsigned char lbl_8054D27C[2];          // dirty flags for the ratio viewport
extern unsigned long lbl_8054D270;
extern unsigned long lbl_8054D28C;             // pointer to the clear colour word
extern unsigned long lbl_8054E20C;             // clear colour word

extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long tag);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, unsigned long tag);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void memset_generic(void* p, long c, unsigned long n);
extern "C" void* memset(void* p, long c, unsigned long n);

// Heap allocation with the heap's own tag word (+0x24 of fn_80007368's result).
inline void* K3D_Alloc(unsigned long size) {
    return fn_800400DC(lbl_804A807C, size, *(unsigned long*)((char*)fn_80007368(lbl_804A807C) + 0x24));
}
inline void* K3D_AllocAligned(unsigned long size, unsigned long align) {
    return fn_800401B0(lbl_804A807C, size, align, *(unsigned long*)((char*)fn_80007368(lbl_804A807C) + 0x24));
}
inline void K3D_Free(void* p) { fn_800403C4(lbl_804A807C, p); }

// First virtual (vtable offset 8) = deleting destructor with flag 1.
struct K3D_Del { virtual void Dtor(long flag); };
// Virtual view of the K3D_S object itself (vptr at +0, slot N at vtable offset 8 + 4*N): slots 48 (+0xC8), 49 (+0xCC)
// and 50 (+0xD0) are the end-of-frame hooks used by AfterFrame.
#define K3D_V4(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
struct K3D_VView {
    K3D_V4(fa) K3D_V4(fb) K3D_V4(fc) K3D_V4(fd) K3D_V4(fe) K3D_V4(ff) K3D_V4(fg) K3D_V4(fh) K3D_V4(fi) K3D_V4(fj) K3D_V4(fk) K3D_V4(fl)
    virtual void FlushFrame();        // slot 48 (+0xC8)
    virtual void EndFrameMode0();     // slot 49 (+0xCC)
    virtual long NeedsEndFrame();     // slot 50 (+0xD0)
};

// Geometry buffer object: slot 0 (+0x8) virtual deleting destructor (`delete` keeps its own null test), slot 3 (+0x14) allocates
// the index/vertex storage.
struct K3D_GeomBuf { virtual ~K3D_GeomBuf(); virtual void f1(); virtual void f2(); virtual void Init(long a, long b, long c, long d, long e); };

// Render-target manager: slot 1 (+0xC) attaches the renderer, slot 2 (+0x10) releases, slot 3 (+0x14) cleans.
struct K3D_RTMgr { virtual void f0(); virtual void Attach(void* r); virtual void Release(); virtual void Clean(); };

// Virtual slot at byte offset off of obj (the function pointer, as read by lwz r12,off(r12)).
#define VSLOT(obj, off) (*(void**)((char*)*(void**)(obj) + (off)))

extern "C" void __ct__3K3DFv(void* self);
extern "C" void Destroy__3K3DFv(void* self);
extern "C" void Render_BeginScene__3K3DFv(void* self);
extern "C" void Render_EndScene__3K3DFv(void* self);
extern "C" void Renderer_b_Create__3K3DFv(void* self);

extern "C" long fn_80281188(void* self);
extern "C" void fn_80024D18(void* p);
extern "C" void fn_80024D1C(void* p);
extern "C" void fn_80024D20(void* p);
extern "C" void fn_80024D24(void* p);
extern "C" long fn_80024D34();
extern "C" void fn_80024C10(void* p, long a);
extern "C" void* fn_80024A9C(void* t, void* fn, void* stk, void* cleanup, void* data, long a, long b, long size, long c);
extern "C" void fn_8033B2B0();
extern "C" void fn_802974AC(void* self, long a);
extern "C" void fn_802D65B0();
extern "C" void fn_802D5CA0(void (*f)());
extern "C" void fn_802D5CF0(void (*f)());
extern "C" void fn_802D7700(long a);
extern "C" void fn_8033CAB0(void (*f)(unsigned short));
extern "C" void VISetVSyncTimingTest();
extern "C" void VIGetVSyncTimingTest();
extern "C" void fn_802986F0();
extern "C" void fn_80298778();
extern "C" void TokenReceivedCallback__FUs(unsigned short t);
extern "C" void BPCallback__Fv();
extern "C" void CleanupThread__FPv(void* p);
extern "C" void GXSetBreakPtCallback(void (*f)());
extern "C" void fn_80276F50(void* mgr);
extern "C" void fn_80276F94(void* mgr);
extern "C" void fn_80067E34();
extern "C" void fn_80245AD0(void* mgr, void* vb, void** out, long z);
extern "C" void fn_80245BF4(void* mgr, void* vb, long z);
extern "C" void* fn_80275D18(void* obj, long a, long b, long c);
extern "C" void* CreateStatic__27K3D_VertexBufferManager_WIIFUlUl(void* mgr, unsigned long a, unsigned long b);
extern "C" void DestroyStatic__27K3D_VertexBufferManager_WIIFP16K3D_VertexBuffer(void* mgr, void* vb);
extern "C" void* __ct__25K3D_RenderTargetManager_SFv(void* self);
extern "C" void __ct__23K3D_VertexFormatManagerFv(void* self);
extern "C" void* __ct__14K3D_2DRendererFv(void* self);
extern "C" void Release__14K3D_2DRendererFv(void* self);
extern "C" void Clean__14K3D_2DRendererFv(void* self);
extern "C" void Clean__24K3D_renderer_ApplyShadowFv(void* self);
extern "C" void Clean__21K3D_VisibilityManagerFv(void* self);
extern "C" void* po_GetManager__11SnP_ManagerFv();
extern "C" void CleanAllInactiveRef__11SnP_ManagerFv(void* mgr);
extern "C" void fn_802940BC(void* self);
extern "C" void fn_8003C6B4();
extern "C" void ReleaseShadowStack__24K3D_renderer_BasicShadowFP5K3D_S(void* self);
extern "C" void fn_802821F0(void* self);
extern "C" void fn_802824D8(void* self);
extern "C" void fn_80283304(void* self);
extern "C" void fn_8027B374(void* r);
extern "C" void MEM_M_PushExt__FUl(unsigned long n);
extern "C" void MEM_M_PopExt__Fv();
extern "C" void fn_802955F4();
extern "C" unsigned long OSDisableInterrupts();
extern "C" void OSEnableInterrupts();
extern "C" void OSRestoreInterrupts(unsigned long level);
extern "C" unsigned long OSGetTick();
extern "C" void OSInitThreadQueue(void* q);
extern "C" void OSSleepThread(void* q);
extern "C" int queue_length__FP6Queue_(void* q);
extern "C" void GXSetDrawSync(unsigned short tok);
extern "C" void GXSetCurrentMtx(unsigned long m);
extern "C" void GXInvalidateVtxCache();
extern "C" void GXInvalidateTexAll();
extern "C" void GXClearVtxDesc();
extern "C" void GXBegin(unsigned long prim, unsigned long fmt, unsigned long n);
extern "C" void GXSetTevOp(long stage, long mode);
extern "C" void GXLoadPosMtxImm(void* m, unsigned long id);
extern "C" void GXSetProjection(void* m, unsigned long type);
extern "C" void GXSetProjectionv(float* v);
extern "C" void GXGetProjectionv(float* v);
extern "C" unsigned long GXGetTexBufferSize(unsigned long w, unsigned long h, unsigned long fmt, unsigned long mip, unsigned long maxlod);
extern "C" void GXInitTexObj(void* obj, void* data, unsigned long w, unsigned long h, unsigned long fmt, unsigned long ws, unsigned long wt, unsigned long mip);
extern "C" void GXInitTexObjLOD(void* obj, long minf, long magf, float minl, float maxl, float bias, long clamp, long edge, long aniso);
extern "C" void DCFlushRange(void* p, unsigned long n);
extern "C" void C_MTXOrtho(float m[4][4], float t, float b, float l, float r, float n, float f);
extern "C" void PSMTXIdentity(float m[3][4]);
extern "C" unsigned char SCGetAspectRatio();
extern "C" float fn_800D65D8(float f);
extern "C" unsigned long fn_80026B40(unsigned long c);
extern "C" void fn_8020A71C(unsigned long* dst, unsigned long* src);
extern "C" void fn_802182C8(unsigned long* p, unsigned long mask);
extern "C" void fn_80006778(long a, float f1, float f2, float f3, float f4);
extern "C" void fn_8021814C(long a);
extern "C" void fn_8033C280(long a);
extern "C" void fn_8033FCC0(long a, long b, long c, long d);
extern "C" void fn_8033DF50(long a, unsigned long* p);
extern "C" void fn_8033E060(long a, long b, long c, long d, long e, long f, long g);
extern "C" void fn_8020A740(unsigned char a, long b, unsigned char c);
extern "C" void fn_8020AD6C(long a);
extern "C" void fn_8020B190(long a, long b, long c, long d, long e);
extern "C" void fn_8020B248(long a);
extern "C" void fn_802C38E0(void* p, unsigned long n);
extern "C" void WGL_SetColorUpdate__FUc(unsigned char v);
extern "C" void WGL_SetAlphaUpdate__FUc(unsigned char v);
extern "C" void WGL_SetNumChans__FUc(unsigned char v);
extern "C" void WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(long mode, long src, long dst, long op);
extern "C" void WGL_SetVtxDesc__F7_GXAttr11_GXAttrType(long attr, long type);
extern "C" void fn_8033C330();
extern "C" unsigned long fn_8033C7C0();
extern "C" void* AFXAlloc__5K3D_SFUl(unsigned long n);
extern "C" void AFXFree__5K3D_SFPv(void* p);
extern "C" void fn_802961C4();
extern "C" void fn_802969A8();
extern "C" void fn_80296C2C();

void GetNbTexelsPerTile(int fmt, int& w, int& h);
float f32_ComputeRatio(K3D_Ratio_ r);
void WGL_SetCurrentMtx(unsigned long m);

// Word at +0x14 of the geometry buffer object: top byte = mode.
struct GeomFlags { unsigned long type : 8; unsigned long rest : 24; };

struct K3D_S {
    void* vptr;  // +0x0
    unsigned char p00004[0xDC];
    void* vbGeomA;  // +0xE0
    void* vbGeomB;  // +0xE4
    void* vbGeomC;  // +0xE8
    unsigned char p000EC[0x8];
    void* geomBuf;  // +0xF4
    unsigned char p000F8[0x1C];
    void* shadowApply;  // +0x114
    unsigned char p00118[0x378];
    unsigned long renderMode;  // +0x490
    unsigned char p00494[0x2AC];
    unsigned long u740;  // +0x740
    unsigned char p00744[0x118];
    K3D_Ratio_ ratio85C;  // +0x85C
    unsigned char p00860[0x4];
    unsigned long u864;  // +0x864
    unsigned char p00868[0x4];
    unsigned long u86C;  // +0x86C
    unsigned long u870;  // +0x870
    unsigned long u874;  // +0x874
    unsigned long u878;  // +0x878
    unsigned long u87C;  // +0x87C
    unsigned long u880;  // +0x880
    unsigned long u884;  // +0x884
    unsigned char p00888[0x58];
    void* vbMgr;  // +0x8E0
    unsigned char p008E4[0x1955C];
    unsigned long u19E40;  // +0x19E40
    unsigned long u19E44;  // +0x19E44
    unsigned char p19E48[0x8];
    unsigned long u19E50;  // +0x19E50
    void* rtMgr;  // +0x19E54
    void* vfMgr;  // +0x19E58
    unsigned char p19E5C[0x18];
    void* renderer2D;  // +0x19E74
    unsigned char p19E78[0xD54];
    unsigned char block1ABCC[0x40];  // +0x1ABCC
    unsigned char p1AC0C[0x118];
    float mtxOrtho[4][4];  // +0x1AD24
    float mtxIdent[3][4];  // +0x1AD64
    void* u1AD94;  // +0x1AD94
    unsigned char p1AD98[0x3C];
    unsigned char lock1ADD4[0x18];  // +0x1ADD4
    void* u1ADEC;  // +0x1ADEC
    void* texObj0;  // +0x1ADF0
    void* texData0;  // +0x1ADF4
    void* texObj1;  // +0x1ADF8
    void* texData1;  // +0x1ADFC
    void* texObj2;  // +0x1AE00
    void* texData2;  // +0x1AE04
    unsigned char p1AE08[0x4];
    unsigned long u1AE0C;  // +0x1AE0C
    unsigned long u1AE10;  // +0x1AE10
    unsigned char p1AE14[0x14];
    unsigned long f1AE28;  // +0x1AE28
    unsigned long f1AE2C;  // +0x1AE2C
    unsigned long f1AE30;  // +0x1AE30
    unsigned long f1AE34;  // +0x1AE34
    unsigned long u1AE38;  // +0x1AE38
    unsigned long frameCount;  // +0x1AE3C
    unsigned char block1AE40[0x3C];  // +0x1AE40
    long u1AE7C;  // +0x1AE7C
    unsigned long u1AE80;  // +0x1AE80
    unsigned long u1AE84;  // +0x1AE84
    float f1AE88;  // +0x1AE88
    unsigned long heapSize;  // +0x1AE8C
    void* heapBuf;  // +0x1AE90
    unsigned long u1AE94;  // +0x1AE94
    float mtxOrtho2[4][4];  // +0x1AE98
    float mtxIdent2[3][4];  // +0x1AED8
    unsigned char p1AF08[0xA0];
    void* u1AFA8;  // +0x1AFA8
    unsigned long u1AFAC;  // +0x1AFAC
    unsigned long u1AFB0;  // +0x1AFB0
    unsigned char p1AFB4[0x4];
    unsigned long u1AFB8;  // +0x1AFB8
    unsigned char block1AFBC[0x10];  // +0x1AFBC
    unsigned char block1AFCC[0x4];  // +0x1AFCC
    unsigned long u1AFD0;  // +0x1AFD0
    unsigned long u1AFD4;  // +0x1AFD4
    unsigned long u1AFD8;  // +0x1AFD8
    long u1AFDC;  // +0x1AFDC
    long u1AFE0;  // +0x1AFE0
    long b_Create(unsigned long a, unsigned long);
    void Destroy();
    void DestroyRessources();
    void DestroyEngineTexture();
    void DestroyGlobalGeomBuffer();
    void CreateEngineTexture();
    void CreateCartoonTexture(unsigned short us, float* floats, unsigned long* colors, unsigned long count, unsigned long, unsigned char);
    void Render_BeginScene();
    void BeforeFrame();
    void AfterFrame();
    void Render_BeginNonEngineScene();
    void BeforeNonEngineFrame();
    void CleanBeforeLoading(unsigned long a);
    void Clear(unsigned long flags, unsigned long color);
    void b_CreateDriver(unsigned long a);
    void OSFontInit();
    void BaseGXInit();
    void ResetXFBs();
    void SwitchBufferMode(unsigned long a, unsigned long b);
    void InitVertexFormats();
    void AFX_Destroy();
};

// EQUIVALENT: runtime helper not yet named (bl fn_802A61DC = __cvt_fp2unsigned for the float -> unsigned cast)
extern "C" K3D_S* fn_80295754(K3D_S* self) {
    __ct__3K3DFv(self);
    self->vptr = (void*)lbl_80471450;
    self->heapSize = 0x40000;
    self->u1AE0C = 0;
    self->u1AE10 = 0;
    self->f1AE2C = 0;
    self->u870 = 0x280;
    self->u880 = 0x280;
    self->u864 = 0x280;
    self->u874 = 0;
    self->u878 = 0;
    self->u87C = 0;
    self->u1AE38 = 0;
    self->frameCount = 0;
    memset_generic(self->block1AE40, 0, 0x3C);
    self->u1AE7C = 1;
    self->u1AE80 = 0;
    self->u1AE84 = 0;
    float v50 = lbl_8054F950;
    self->f1AE88 = v50;
    self->u86C = (unsigned long)v50;
    self->heapBuf = 0;
    self->u1AE94 = 0;
    self->texObj0 = 0;
    self->texObj1 = 0;
    self->texObj2 = 0;
    self->texData2 = 0;
    C_MTXOrtho(self->mtxOrtho, -1.0f, 1.0f, -1.0f, 1.0f, 0.0f, 1.0f);
    PSMTXIdentity(self->mtxIdent);
    self->u1AFA8 = 0;
    self->u1AFB8 = 0;
    self->u19E40 = 0;
    self->u19E44 = 0;
    self->u1AFAC = 0;
    self->u1AFB0 = 0;
    self->u1AFD0 = 0;
    self->u1AFD4 = 0;
    self->u1AFD8 = 0;
    self->u1AFDC = -1;
    self->u1AFE0 = -1;
    memset(self->block1AFBC, 0, 0x10);
    memset(self->block1AFCC, 0, 4);
    self->u1AD94 = 0;
    memset(self->block1ABCC, 0, 0x40);
    self->rtMgr = 0;
    self->u1ADEC = 0;
    return self;
}

// 0x802958DC: the three static vertex buffers of the global geometry (quad index buffers), and the 1000-quad index array.
// NONMATCHING: 98% index loop: the original clips the quad base to u16 once more (clrlwi) and copies the running value; logic verified
extern "C" void fn_802958DC(K3D_S* self) {
    void* ptr;
    self->vbGeomA = CreateStatic__27K3D_VertexBufferManager_WIIFUlUl(self->vbMgr, 4, 0);
    *(unsigned char*)((char*)self->vbGeomA + 0x24) |= 1;
    fn_80245AD0(self->vbMgr, self->vbGeomA, (void**)&ptr, 0);
    *(long*)ptr = -1;
    fn_80245BF4(self->vbMgr, self->vbGeomA, 0);

    self->vbGeomB = CreateStatic__27K3D_VertexBufferManager_WIIFUlUl(self->vbMgr, 4, 0);
    *(unsigned char*)((char*)self->vbGeomB + 0x24) |= 1;
    fn_80245AD0(self->vbMgr, self->vbGeomB, (void**)&ptr, 0);
    *(unsigned long*)ptr = 0x80808080;
    fn_80245BF4(self->vbMgr, self->vbGeomB, 0);

    self->vbGeomC = CreateStatic__27K3D_VertexBufferManager_WIIFUlUl(self->vbMgr, 4, 0);
    *(unsigned char*)((char*)self->vbGeomC + 0x24) |= 1;
    fn_80245AD0(self->vbMgr, self->vbGeomC, (void**)&ptr, 0);
    *(unsigned long*)ptr = 0xFF;
    fn_80245BF4(self->vbMgr, self->vbGeomC, 0);

    void* g = K3D_Alloc(0x2C);
    if (g != 0) {
        g = fn_80275D18(g, 0x14, 1, 0);
    }
    self->geomBuf = g;
    ((GeomFlags*)((char*)self->geomBuf + 0x14))->type = 0;
    ((K3D_GeomBuf*)self->geomBuf)->Init(0, 0x1770, 2, -1, 0);

    // quad index array: per record two triangles (i, i+1, i+2) and (i, i+2, i+3), i = 4*record, as u16
    unsigned short* idx = *(unsigned short**)(*(char**)(*(char**)((char*)self->geomBuf + 0xC)) + 0x14);
    unsigned long base = 0;
    for (int k = 0; k < 1000; k++) {
        unsigned long i = base;
        base += 4;
        idx[0] = idx[3] = i;
        idx[1] = ++i;
        idx[2] = idx[4] = ++i;
        idx[5] = ++i;
        idx += 6;
    }
}

void K3D_S::DestroyGlobalGeomBuffer() {
    if (this->vbGeomA != 0) {
        DestroyStatic__27K3D_VertexBufferManager_WIIFP16K3D_VertexBuffer(this->vbMgr, this->vbGeomA);
        this->vbGeomA = 0;
    }
    if (this->geomBuf != 0) {
        delete (K3D_GeomBuf*)this->geomBuf;
        this->geomBuf = 0;
    }
}

long K3D_S::b_Create(unsigned long a, unsigned long) {
    if (fn_80281188(this) == 0) {
        return 0;
    }
    fn_80024D18(this->lock1ADD4);
    fn_80024D20(this->lock1ADD4);
    fn_8033B2B0();
    this->f1AE34 = 1;
    this->f1AE2C = 1;
    this->f1AE30 = 1;
    this->f1AE28 = 1;
    this->b_CreateDriver(a);
    VISetVSyncTimingTest();
    fn_802974AC(this, 1);
    fn_802D65B0();
    fn_802D65B0();
    VIGetVSyncTimingTest();
    this->u1AE94 = 0;
    if (this->heapBuf == 0) {
        this->heapBuf = fn_800401B0(lbl_804A807C, this->heapSize, 0x20, 0x15);
    }
    if (this->rtMgr == 0) {
        void* p = K3D_Alloc(0x80);
        if (p != 0) {
            p = __ct__25K3D_RenderTargetManager_SFv(p);
        }
        this->rtMgr = p;
    }
    ((K3D_RTMgr*)this->rtMgr)->Attach(this);

    lbl_8054E1D8 = fn_800401B0(lbl_804A807C, 0xB3620, 0x20, 2);
    memset_generic(lbl_8054E1D8, 0x10801080, 0xB3620);
    fn_802C38E0(lbl_8054E1D8, 0xB3620);
    this->SwitchBufferMode(lbl_8054D278, 1);
    this->OSFontInit();
    this->BaseGXInit();
    this->ResetXFBs();
    OSInitThreadQueue(lbl_8054E1F8);
    if (lbl_8054E1F0 == 0) {
        lbl_8054E1F0 = fn_800401B0(lbl_804A807C, 0x2000, 0x20, 0x11);
    }
    {
        void* p = K3D_Alloc(0x64);
        if (p != 0) {
            p = fn_80024A9C(p, CUThread, lbl_8054E1F0, (void*)CleanupThread__FPv, lbl_8042D098, 0, 0, 0x2000, 0);
        }
        lbl_8054E200 = p;
    }
    fn_802D5CA0(fn_802986F0);
    fn_802D5CF0(fn_80298778);
    fn_8033CAB0(TokenReceivedCallback__FUs);
    GXSetBreakPtCallback(BPCallback__Fv);
    C_MTXOrtho(this->mtxOrtho2, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f);
    PSMTXIdentity(this->mtxIdent2);
    this->InitVertexFormats();
    MEM_M_PushExt__FUl(2);
    {
        void* p = K3D_Alloc(0x84);
        if (p != 0) {
            __ct__23K3D_VertexFormatManagerFv(p);
            *(void**)p = (void*)__vt__25K3D_VertexFormatManager_S;
        }
        this->vfMgr = p;
    }
    fn_80276F50(this->vbMgr);
    MEM_M_PopExt__Fv();
    MEM_M_PushExt__FUl(1);
    if (this->renderer2D == 0) {
        void* p = K3D_Alloc(0x21BC);
        if (p != 0) {
            p = __ct__14K3D_2DRendererFv(p);
        }
        this->renderer2D = p;
    }
    MEM_M_PopExt__Fv();
    MEM_M_PushExt__FUl(2);
    fn_8027B374(this->renderer2D);
    fn_802958DC(this);
    this->CreateEngineTexture();
    fn_802D7700(0);
    Renderer_b_Create__3K3DFv(this);
    MEM_M_PopExt__Fv();
    fn_80024D24(this->lock1ADD4);
    lbl_8054DCF8 = (void*)AFXAlloc__5K3D_SFUl;
    lbl_8054DCFC = (void*)AFXFree__5K3D_SFPv;
    return 1;
}

void K3D_S::Destroy() {
    this->DestroyRessources();
    this->AFX_Destroy();
    fn_80276F94(this->vbMgr);
    if (lbl_8054E200 != 0) {
        fn_80024C10(lbl_8054E200, 1);
        lbl_8054E200 = 0;
    }
    fn_80067E34();
    this->DestroyGlobalGeomBuffer();
    if (this->heapBuf != 0) {
        K3D_Free(this->heapBuf);
    }
    if (this->u1AD94 != 0) {
        K3D_Free(this->u1AD94);
    }
    if (lbl_8054E1C8 != 0) {
        K3D_Free(lbl_8054E1C8);
    }
    if (lbl_8054E1F0 != 0) {
        K3D_Free(lbl_8054E1F0);
    }
    // NOTE (as in the binary): the test is inverted, Release runs with a null renderer2D and the delete below never fires.
    if (this->renderer2D == 0) {
        Release__14K3D_2DRendererFv(this->renderer2D);
        if (this->renderer2D != 0) {
            ((K3D_Del*)this->renderer2D)->Dtor(1);
        }
    }
    fn_80024D1C(this->lock1ADD4);
    Destroy__3K3DFv(this);
}

void K3D_S::DestroyRessources() {
    ((K3D_RTMgr*)this->rtMgr)->Release();
    if (lbl_8054E1D8 != 0) {
        K3D_Free(lbl_8054E1D8);
    }
    if (lbl_8054E1DC != 0) {
        K3D_Free(lbl_8054E1DC);
    }
    lbl_8054E1DC = 0;
    lbl_8054E1D8 = 0;
    this->DestroyEngineTexture();
}

void K3D_S::DestroyEngineTexture() {
    if (this->texObj0 != 0) {
        K3D_Free(this->texObj0);
        K3D_Free(this->texData0);
        this->texObj0 = 0;
    }
    if (this->texObj1 != 0) {
        K3D_Free(this->texObj1);
        K3D_Free(this->texData1);
        this->texObj1 = 0;
    }
    if (this->texObj2 != 0) {
        K3D_Free(this->texObj2);
        this->texObj2 = 0;
    }
    if (this->texData2 != 0) {
        K3D_Free(this->texData2);
        this->texData2 = 0;
    }
}

// Declared here, defined after CreateCartoonTexture (the original calls it out of line).
void GetNbTexelsPerTile(int fmt, int& w, int& h) {
    h = 0;
    w = 0;
    switch (fmt) {
    case 0:
        w = 2;
        h = 2;
        return;
    case 8:
        w = 8;
        h = 4;
        return;
    case 0x10:
    case 0x20:
        w = 4;
        h = 4;
        return;
    }
}

extern "C" void fn_802961C4() {
}

// Cartoon ramp: a 0x20 x 0x20 RGBA8 texture (4x4 texel blocks of 0x40 bytes: AR plane then GB plane). Each texel column
// takes the colour of colors[count-1], blended with colors[j] for every threshold levels[j] the column is below.
// NONMATCHING: 98.8% the original has no entry test before the innermost (texel column) loop (logic verified); fn_8020A71C is the _GXColor copy
void K3D_S::CreateCartoonTexture(unsigned short us, float* floats, unsigned long* colors, unsigned long count,
                                 unsigned long, unsigned char) {
    unsigned long size = GXGetTexBufferSize(0x20, 0x20, 6, 1, 0xFF);
    if (this->texData2 == 0) {
        this->texData2 = K3D_AllocAligned(size, 0x20);
    }
    unsigned long* levels = (unsigned long*)K3D_Alloc((count - 1) * 4);
    for (unsigned long i = 0; i < count - 1; i++) {
        levels[i] = (unsigned long)((float)us * floats[i] + 0.5f);
    }
    int bw;
    int bh;
    GetNbTexelsPerTile(0x20, bw, bh);
    int nx = 0x20 / bw;
    int ny = 0x20 / bh;
    if (0x20 % bw != 0) {
        nx++;
    }
    if (0x20 % bh != 0) {
        ny++;
    }
    unsigned char* ar = (unsigned char*)this->texData2;
    unsigned char* gb = ar + 0x20;
    unsigned long x;
    int by;
    int bx;
    int tx;
    int ty;
    for (by = 0; by < ny; by++) {
        for (bx = 0; bx < nx; bx++) {
            for (ty = 0; ty < bh; ty++) {
                for (tx = 0; tx < bw; tx++) {
                    x = tx + bx * bw;
                    unsigned long tmp = fn_80026B40(colors[count - 1]);
                    unsigned long c = tmp;
                    unsigned char* cb = (unsigned char*)&c;
                    ar[0] = 0xFF;
                    ar[1] = cb[0];
                    gb[0] = cb[1];
                    gb[1] = cb[2];
                    for (long j = (long)count - 2; j >= 0; j--) {
                        if (x < levels[j]) {
                            tmp = fn_80026B40(colors[j]);
                            fn_8020A71C(&c, &tmp);
                            ar[0] = 0xFF;
                            ar[1] = cb[0];
                            gb[0] = cb[1];
                            gb[1] = cb[2];
                        }
                    }
                    ar += 2;
                    gb += 2;
                }
            }
            ar += 0x20;
            gb += 0x20;
        }
    }
    unsigned long size2 = GXGetTexBufferSize(0x20, 0x20, 6, 0, 1);
    DCFlushRange(this->texData2, size2);
    if (this->texObj2 == 0) {
        this->texObj2 = K3D_Alloc(0x20);
    }
    GXInitTexObj(this->texObj2, this->texData2, 0x20, 0x20, 6, 0, 0, 0);
    GXInitTexObjLOD(this->texObj2, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    K3D_Free(levels);
}

void K3D_S::CreateEngineTexture() {
    if (this->texObj0 == 0) {
        unsigned long size = GXGetTexBufferSize(1, 1, 6, 0, 0xFF);
        this->texData0 = K3D_AllocAligned(size, 0x20);
        memset_generic(this->texData0, -1, size);
        this->texObj0 = K3D_Alloc(0x20);
        GXInitTexObj(this->texObj0, this->texData0, 1, 1, 6, 0, 0, 0);
    }
    if (this->texObj1 == 0) {
        unsigned long size = GXGetTexBufferSize(4, 0x100, 3, 0, 0);
        this->texData1 = K3D_AllocAligned(size, 0x20);
        unsigned short* p = (unsigned short*)this->texData1;
        for (unsigned long i = 0; i < 0x100; i++) {
            unsigned short v = (unsigned short)(i | (i << 8));
            p[0] = v;
            p[1] = v;
            p[2] = v;
            p[3] = v;
            p += 4;
        }
        this->texObj1 = K3D_Alloc(0x20);
        GXInitTexObj(this->texObj1, this->texData1, 4, 0x100, 3, 0, 0, 0);
        GXInitTexObjLOD(this->texObj1, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    }
}

// Waits for the GPU fence (0xCAFE); returns 0 after a 200 ms timeout, counted in frameCount.
extern "C" long fn_802966F8(K3D_S* self) {
    unsigned long start = OSGetTick();
    GXSetDrawSync(0xCAFE);
    fn_8033C330();
    while ((unsigned short)fn_8033C7C0() != 0xCAFE) {
        unsigned long now = OSGetTick();
        unsigned long ticksPerMs = (*(unsigned long*)(0x80000000 + 0xF8) >> 2) / 1000;
        if ((now - start) / ticksPerMs > 0xC8) {
            self->frameCount++;
            GXSetDrawSync(0xCAFF);
            return 0;
        }
    }
    GXSetDrawSync(0xCAFF);
    return 1;
}

void K3D_S::Render_BeginScene() {
    this->Render_BeginNonEngineScene();
    Render_BeginScene__3K3DFv(this);
}

extern "C" void fn_802967E8(K3D_S* self) {
    Render_EndScene__3K3DFv(self);
}

void K3D_S::BeforeFrame() {
    this->BeforeNonEngineFrame();
    fn_802821F0(this);
}

void K3D_S::AfterFrame() {
    if (this->renderMode == 1) {
        if (this->u740 == 5) {
            ((K3D_VView*)this)->FlushFrame();
        } else {
            fn_80283304(this);
        }
    } else {
        if (((K3D_VView*)this)->NeedsEndFrame() != 0) {
            ((K3D_VView*)this)->EndFrameMode0();
        }
    }
    fn_802824D8(this);
    ReleaseShadowStack__24K3D_renderer_BasicShadowFP5K3D_S(this);
}

void K3D_S::Render_BeginNonEngineScene() {
    fn_80024D20(this->lock1ADD4);
    fn_8033B2B0();
    unsigned long level = OSDisableInterrupts();
    if (fn_80024D34() == 0) {
        unsigned long t0 = OSGetTick();
        queue_length__FP6Queue_(RenderQ);
        OSEnableInterrupts();
        while (queue_length__FP6Queue_(RenderQ) != 0 && (long)(OSGetTick() - t0) < 200) {
        }
        unsigned long t1 = OSGetTick();
        while (queue_length__FP6Queue_(DoneQ) != 0 && (long)(OSGetTick() - t1) < 200) {
            fn_802955F4();
        }
        fn_802966F8(this);
    } else {
        while ((unsigned long)queue_length__FP6Queue_(RenderQ) > lbl_8054E1D0) {
            OSSleepThread(lbl_8054E1F8);
        }
    }
    OSRestoreInterrupts(level);
}

extern "C" void fn_802969A8() {
}

// Ratio viewport: picks the 0x870..0x87C word pairs from the screen aspect (SCGetAspectRatio) and the ratio mode.
// NONMATCHING: 98.4% saved register allocation (and the runtime helper fn_802A61DC name); logic verified
void K3D_S::BeforeNonEngineFrame() {
    unsigned long old87C = this->u87C;
    unsigned long old878 = this->u878;
    if (this->renderMode == 0) {
        float f29 = f32_ComputeRatio(this->ratio85C);
        if (f29 == 0.0f) {
            f29 = 1.3333334f;
        }
        float k = fn_800D65D8(f29);
        this->u870 = this->u880;
        this->u874 = this->u884;
        this->u878 = 0;
        this->u87C = 0;
        int mode = ((unsigned char)SCGetAspectRatio() == 1) ? 3 : 1;
        float f31 = f32_ComputeRatio((K3D_Ratio_)mode);
        if (f32_ComputeRatio(this->ratio85C) > f31) {
            unsigned long d880 = this->u880;
            unsigned long v1 = (unsigned long)((float)d880 * k + 0.5f);
            unsigned long t = this->u884 - v1;
            this->u874 = v1;
            this->u87C = (unsigned long)(0.5f * (float)t + 0.5f);
        } else if (f32_ComputeRatio(this->ratio85C) < f31) {
            unsigned long d884 = this->u884;
            unsigned long v3 = (unsigned long)((float)d884 * f29 + 0.5f);
            unsigned long t = this->u880 - v3;
            this->u870 = v3;
            this->u878 = (unsigned long)(0.5f * (float)t + 0.5f);
        }
        if (mode == 3) {
            this->u87C = 0;
        } else {
            this->u878 = 0;
        }
    }
    if (old87C != this->u87C || old878 != this->u878) {
        lbl_8054D27C[0] = 1;
        lbl_8054D27C[1] = 1;
    }
    GXInvalidateVtxCache();
    GXInvalidateTexAll();
    WGL_SetColorUpdate__FUc(1);
    WGL_SetAlphaUpdate__FUc(1);
    this->CreateEngineTexture();
}


// Aspect ratio of a K3D_Ratio_ mode (case blocks in the original's code order: 6, 1..5, 7, 0, default).
float f32_ComputeRatio(K3D_Ratio_ r) {
    switch (r) {
    case K3D_Ratio_6:
        return 1.0f;
    case K3D_Ratio_1:
        return 1.3333334f;
    case K3D_Ratio_2:
        return 2.4f;
    case K3D_Ratio_3:
        return 1.7777778f;
    case K3D_Ratio_4:
        return 1.6f;
    case K3D_Ratio_5:
        return 1.25f;
    case K3D_Ratio_7:
        return 1.5f;
    case K3D_Ratio_0:
        return 0.0f;
    default:
        return 0.0f;
    }
}

extern "C" void fn_80296C2C() {
}

void K3D_S::CleanBeforeLoading(unsigned long a) {
    if (a == 0 && this->u19E50 == 0) {
        return;
    }
    Clean__24K3D_renderer_ApplyShadowFv(this->shadowApply);
    Clean__14K3D_2DRendererFv(this->renderer2D);
    ReleaseShadowStack__24K3D_renderer_BasicShadowFP5K3D_S(this);
    ((K3D_RTMgr*)this->rtMgr)->Clean();
    Clean__21K3D_VisibilityManagerFv(lbl_8054E090);
    CleanAllInactiveRef__11SnP_ManagerFv(po_GetManager__11SnP_ManagerFv());
    fn_802940BC(this);
    fn_8003C6B4();
}

// NONMATCHING: 99.5% the two evaluations of the colour-write flag swap result registers (arguments 1 and 3)
void K3D_S::Clear(unsigned long flags, unsigned long color) {
    fn_8020A740((flags & 0x20) != 0, 7, (flags & 0x20) != 0);
    if (flags & 0x10) {
        lbl_8054E20C = color;
        lbl_8054D28C = (unsigned long)&lbl_8054E20C;
    }
    ((unsigned char*)lbl_8054D28C)[3] = 0;
    lbl_8054D270 = *(unsigned long*)lbl_8054D28C;
    unsigned long tmp = *(unsigned long*)lbl_8054D28C;
    fn_802182C8(&tmp, 0xFFFFFF);
    if (flags & 0x80) {
        return;
    }
    if (flags & 0x10) {
        WGL_SetColorUpdate__FUc(1);
        WGL_SetAlphaUpdate__FUc(1);
    } else {
        WGL_SetColorUpdate__FUc(0);
        WGL_SetAlphaUpdate__FUc(0);
    }
    fn_80006778(0, 0.0f, 0.0f, 0.0f, 0.0f);
    float proj[7];
    GXGetProjectionv(proj);
    float m44[4][4];
    C_MTXOrtho(m44, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 4096.0f);
    GXSetProjection(m44, 1);
    float m34[3][4];
    PSMTXIdentity(m34);
    GXLoadPosMtxImm(m34, 0);
    WGL_SetCurrentMtx(0);
    fn_8020AD6C(0);
    WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(0, 1, 0, 5);
    fn_8020B190(0, 0, 1, 7, 0);
    fn_8020B248(1);
    WGL_SetNumChans__FUc(1);
    fn_8033E060(4, 0, 0, 0, 0, 0, 2);
    unsigned long tmp8 = *(unsigned long*)lbl_8054D28C;
    fn_8033DF50(4, &tmp8);
    fn_8021814C(1);
    ((unsigned char*)lbl_8054E1C8)[0xA9] = 0;
    fn_8033C280(0);
    GXSetTevOp(0, 4);
    fn_8033FCC0(0, 0xFF, 0xFF, 4);
    memset((char*)lbl_8054E1C8 + 0x34, 0, 0x50);
    GXClearVtxDesc();
    WGL_SetVtxDesc__F7_GXAttr11_GXAttrType(9, 1);
    GXBegin(0x80, 2, 4);
    volatile float* fifo = (volatile float*)0xCC008000;
    *fifo = 0.0f;
    *fifo = 0.0f;
    *fifo = -4095.0f;
    *fifo = 0.0f;
    *fifo = 1.0f;
    *fifo = -4095.0f;
    *fifo = 1.0f;
    *fifo = 1.0f;
    *fifo = -4095.0f;
    *fifo = 1.0f;
    *fifo = 0.0f;
    *fifo = -4095.0f;
    GXSetProjectionv(proj);
    WGL_SetColorUpdate__FUc(1);
    WGL_SetAlphaUpdate__FUc(1);
}

// Skips the GX state set when the cached matrix is current (force flag at +0 of the render-state block, matrix at +0x1B8).
void WGL_SetCurrentMtx(unsigned long m) {
    unsigned char* st = (unsigned char*)lbl_8054E1C8;
    if (*(unsigned long*)(st + 0x1B8) != m || *(unsigned long*)st != 0) {
        GXSetCurrentMtx(m);
        *(unsigned long*)(st + 0x1B8) = m;
    }
}

extern "C" long fn_80296FB8(void* self, unsigned long dev) {
    return 1;
}
