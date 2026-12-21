// K3D Wii video / frame-buffer layer (VI side). Pilot: only some functions done.
// VR port: this is where the Wii picks its TV mode and swaps the external frame buffer at retrace.
#include "LyN/lyn.h"

extern "C" void fn_80297510(void* k3d);                   // choose the GXRenderModeObj (SC aspect / progressive / EuRgb60)
extern "C" void fn_802D6B40(void* renderMode);            // VIConfigure
extern "C" void fn_802D7700(long black);                  // VISetBlack
extern "C" void fn_802D7690(void* xfb);                   // VISetNextFrameBuffer
extern "C" void fn_802D7570();                            // VIFlush
extern "C" void WGL_WaitDrawSync__Fv();
extern "C" void WGL_HW_States_Init__Fv();
extern "C" void fn_802D65B0();
extern "C" long fn_802D7790();
extern "C" void fn_80218334(long a, long b);
extern "C" void fn_802182C8(unsigned long* p, unsigned long v);
extern "C" void fn_8033C330();
extern "C" void fn_8033C880();
extern "C" void fn_802C38E0(void* p, unsigned long n);
extern "C" void fn_8028797C(void* mgr, long idx);
extern "C" unsigned long fn_80287638(void* mgr, long slot, unsigned long w, unsigned long h, long fmt);
extern "C" void* fn_800401B0(void* heap, unsigned long size, long align, long flags);
extern "C" void* fn_80007368(void* heap);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" unsigned long GXGetTexBufferSize(unsigned short w, unsigned short h, unsigned long fmt, unsigned long mip, unsigned long x);
extern "C" void DCInvalidateRange(void* p, unsigned long n);
extern "C" void GXSetViewport(float x, float y, float w, float h, float nearz, float farz);
extern "C" void GXSetViewportJitter(float x, float y, float w, float h, float nearz, float farz, unsigned long field);
extern "C" void GXSetScissor(unsigned long x, unsigned long y, unsigned long w, unsigned long h);
extern "C" void GXSetScissorBoxOffset(long x, long y);
extern "C" void GXInitFogAdjTable(void* table, unsigned short width, const void* projmtx);
extern "C" void GXSetFogRangeAdj(unsigned char enable, unsigned short center, void* table);
extern "C" void GXPixModeSync();
extern "C" void GXSetClipMode(unsigned long mode);
extern "C" void GXSetDispCopyGamma(unsigned long g);
extern "C" void GXCopyDisp(void* fb, unsigned char clear);
extern "C" void GXDisableBreakPt();
extern "C" void* GXInit(void* base, unsigned long size);
extern "C" long OSDisableInterrupts();
extern "C" void OSRestoreInterrupts(long level);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void fn_80282494(void* dst, const void* src);
extern "C" void MTH_Matrix44InvertReal__FP15MTH_tt_Matrix44PC15MTH_tt_Matrix44(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* s);
extern "C" void MTH_Matrix44Transpose__FP15MTH_tt_Matrix44PC15MTH_tt_Matrix44(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* s);
extern "C" void MTH_Matrix44RealMul__FP15MTH_tt_Matrix44PC15MTH_tt_Matrix44PC15MTH_tt_Matrix44(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b);
extern "C" void GXLoadPosMtxImm(void* mtx, unsigned long id);
extern "C" void GXSetProjection(void* mtx, unsigned long type);
extern "C" float fn_800D65D8(float x);
extern float lbl_8054F078;             // 1.0f
extern float lbl_8054F080;             // -1.0f
extern float lbl_8054F060;             // 0.0f
extern "C" void GXLoadNrmMtxImm(void* mtx, unsigned long id);
extern "C" void PSMTXInvXpose(void* src, void* dst);
extern "C" void WGL_SetCurrentMtx__FUl(unsigned long id);

extern char lbl_804A807C[0x480];          // K3D heap manager
extern char RenderQ[];
extern char DoneQ[];
extern void* lbl_8054DD84;                // universe
extern void* lbl_8054E178;                // K3D render root (K3D_S)
extern unsigned short lbl_8054D278;       // requested buffer mode
extern unsigned short lbl_8054D27A;       // buffer mode in use
extern long lbl_8054D108;                 // loading flag (bool)
extern long lbl_8054E184;                 // loading value
extern long lbl_8054E1D0;                 // mode == 3
extern long lbl_8054E1D4;                 // request flag
extern void* lbl_8054E1D8;                // front frame buffer
extern void* lbl_8054E1DC;                // back frame buffer (copy)
extern void* lbl_8054E1E0;                // displayed buffer
extern void* lbl_8054E1E4;                // buffer to show
extern volatile unsigned char lbl_8054E1E8;   // render-thread / GX-interrupt flags (volatile)
extern volatile unsigned char lbl_8054E1E9;
extern volatile unsigned char lbl_8054E1EA;

extern "C" void GXEnableBreakPt(void* p);
extern "C" void GXSetVtxAttrFmt(long vtxfmt, long attr, long cnt, long type, long frac);
extern "C" long VIGetTvFormat();
extern "C" long VIGetDTVStatus();
extern "C" unsigned char SCGetProgressiveMode();
extern "C" unsigned char SCGetEuRgb60Mode();
extern "C" unsigned char SCGetAspectRatio();
extern "C" void fn_800073FC(void* p, ...);
extern char lbl_8042D050[];
extern char GXNtsc480ProgSoft[];
extern char GXNtsc480IntDf[];
extern char GXEurgb60Hz480ProgSoft[];
extern char GXEurgb60Hz480IntDf[];
extern float lbl_8054F288;
extern float lbl_8054F950;
extern "C" void OSWakeupThread(void* q);
extern "C" void fn_801A6374(void* d, const void* s);
extern unsigned char lbl_8054E1F8;    // wake-up queue of the render thread (address only)
extern unsigned char lbl_8054E204;    // flag set when the token queue stalls
extern long lbl_8054E208;             // counter of VI retraces since the last break
extern unsigned short lbl_8054E210;   // last token stored by TokenReceivedCallback
extern long lbl_8054D284;             // token-received flag
extern void* lbl_8054EB00;            // thread object A (wait queue at +0x110)
extern void* lbl_8054EB08;            // thread object B (wait queue at +0xEC)

struct QItem_ {
    unsigned long w[3];
    QItem_& operator=(const QItem_& o);
};
struct Queue_ { QItem_ items[5]; unsigned short tail; unsigned short head; };
QItem_ queue_front(Queue_* q);
QItem_ dequeue(Queue_* q);
void enqueue(Queue_* q, QItem_* item);

struct K3D_tt_ViewPoint { char p0[0xdc]; unsigned long w; unsigned long h; char p1[8]; void* tex; };
struct _GXRenderModeObj { char p0[4]; unsigned short fbWidth; unsigned short efbHeight; char p1[0x18 - 8]; unsigned char fieldRendering; unsigned char aa; };
enum _GXTexFmt { GX_TEXFMT_RGBA8_ = 6 };
struct AFX_S_Buffers {
    void FB_CopyEFB(unsigned long id, unsigned char copy, unsigned long a, _GXTexFmt fmt, unsigned long b, unsigned long c);
    void FB_CopyEFB_VP(unsigned long id, unsigned short x, unsigned short y, unsigned short w, unsigned short h,
                       unsigned long a, unsigned long b, _GXTexFmt fmt, unsigned long c, unsigned long d, unsigned long e);
};

struct MTH_tt_TrMatrix;
// Render root (K3D_S). Vtable slot = 8 + 4 * index: slot 0x6C locks a texture for writing, 0x70 unlocks it.
struct K3D_S {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void* LockTexture(void* tex, long a, long b);   // 0x6C
    virtual void UnlockTexture(void* tex);                  // 0x70
    void TexConvertRGBATileToUntile(void* dst, const void* src, unsigned short w, unsigned short h);
    void SetViewport(long a, long b, long c, long d, float n, float f);
    void SetScissor(long a, long b, long c, long d);
    unsigned long u32_PickColor(unsigned long x, unsigned long y);
    void BaseGXInit();
    void SetLoading(unsigned long on);
    void Request_SwitchBufferMode(unsigned long mode, unsigned long flag);
    void SwitchBufferMode(unsigned long mode, unsigned long flag);
    void InitGXWithRenderMode(_GXRenderModeObj* rm, int keep);
    void ResetXFBs();
    void SetProjMatrix(const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b);
    void InitVertexFormats();
    void UpdateViewProjMatrixInternal();
    void UpdateWorldMatrixInternal();
    void SetWorldMatrix(const MTH_tt_TrMatrix* m);
    void SetViewMatrix(MTH_tt_Matrix44* m);
    char pad0_[0x1AE14 - 4];
    unsigned short fogAdj[10];                              // 0x1AE14 GXFogAdjTable
    char pad1_[0x1AF18 - 0x1AE28];
    float projGX[4][4];                                     // 0x1AF18 projection matrix in GX layout
    char pad2_[0x1AFA8 - 0x1AF58];
    AFX_S_Buffers* buffers;                                 // 0x1AFA8 EFB copy buffers
};

struct K3D_Video { char pad[0x86c]; unsigned long x86c; };

// Viewport + fog adjust table. The float args reach GXSetViewport in the order (c, d, a, b).
// Matched once the fog table / GX projection are real members (no CSE of the addis this+0x20000).
void K3D_S::SetViewport(long a, long b, long c, long d, float n, float f) {
    GXSetViewport((float)c, (float)d, (float)a, (float)b, n, f);
    GXInitFogAdjTable(fogAdj, (unsigned short)*(unsigned long*)((char*)this + 0x870), projGX);
    GXSetFogRangeAdj(1, (unsigned short)(c + a / 2), fogAdj);
}

void K3D_S::SetScissor(long a, long b, long c, long d) {
    GXSetScissor(a, b, c - a, d - b);
    GXSetScissorBoxOffset(0, 0);
}

// Screen grab: copies the whole EFB (vp == 0, through an EFB-copy buffer slot) or locks the viewpoint's render
// texture, converts the tiled RGBA8 data to a linear buffer allocated on the K3D heap and returns it (0 if no
// slot / no data). Width, height and byte size go to the optional out pointers; unA/unB are unused.
// Matched once the buffers pointer is read as a real member (self->buffers): with a char* cast CW keeps
// the addis self+0x20000 in a saved register across the calls; as a member it recomputes it each time.
extern "C" void* fn_802970D4(K3D_S* self, K3D_tt_ViewPoint* vp, long* unA, long* unB,
                              long* outW, long* outH, unsigned long* outSize) {
    unsigned long sz, w, h;
    void* ret = 0;
    void* tex = 0;
    unsigned long idx = 0xFFFFFFFF;
    void* src;
    WGL_WaitDrawSync__Fv();
    fn_802D65B0();
    if (vp == 0) {
        w = *(unsigned long*)((char*)self + 0x870);
        h = *(unsigned long*)((char*)self + 0x874);
        sz = GXGetTexBufferSize((unsigned short)w, (unsigned short)h, 6, 0, 0);
        idx = fn_80287638(self->buffers, 0, *(unsigned long*)((char*)lbl_8054E178 + 0x5c0) & 0xFFFF,
                          *(unsigned long*)((char*)lbl_8054E178 + 0x5c4) & 0xFFFF, 6);
        if (idx == 0xFFFFFFFF) return 0;
        self->buffers->FB_CopyEFB(idx, 0, 0, (_GXTexFmt)6, 0, 0);
        src = *(void**)((char*)self->buffers + idx * 0x28 + 0x34);
        DCInvalidateRange(src, sz);
        fn_8033C330();
    } else {
        w = vp->w;
        h = vp->h;
        sz = h * (w * 4);
        tex = vp->tex;
        src = self->LockTexture(tex, 0, 1);
    }
    if (src != 0) {
        ret = fn_800401B0(lbl_804A807C, sz, 0x20, *(long*)((char*)fn_80007368(lbl_804A807C) + 0x24));
        self->TexConvertRGBATileToUntile(ret, src, (unsigned short)w, (unsigned short)h);
    }
    if (tex != 0) self->UnlockTexture(tex);
    if (idx != 0xFFFFFFFF) fn_8028797C(self->buffers, idx);
    if (outSize != 0) *outSize = sz;
    if (outW != 0) *outW = w;
    if (outH != 0) *outH = h;
    return ret;
}

// Picks the color of the pixel (x, y) from a 16x16 EFB copy (window moved inside the screen and onto even
// coordinates). Returns it as (a << 24 | rgb).
unsigned long K3D_S::u32_PickColor(unsigned long x, unsigned long y) {
    unsigned long res = 0;
    unsigned long idx;
    unsigned long dx = 0, dy = 0;
    if (x >= *(unsigned long*)((char*)this + 0x870) || y >= *(unsigned long*)((char*)this + 0x874)) return 0;
    idx = fn_80287638(buffers, 0, 0x10, 0x10, 6);
    if (idx == 0xFFFFFFFF) return 0;
    if (x & 1) dx = 1;
    if (*(unsigned long*)((char*)this + 0x870) - x < 0x10) dx += 0x10 - (*(unsigned long*)((char*)this + 0x870) - x);
    x -= dx;
    if (y & 1) dy = 1;
    if (*(unsigned long*)((char*)this + 0x874) - y < 0x10) dy += 0x10 - (*(unsigned long*)((char*)this + 0x874) - y);
    y -= dy;
    void* data = *(void**)((char*)buffers + idx * 0x28 + 0x34);
    if (data != 0) {
        unsigned long sz = GXGetTexBufferSize(0x10, 0x10, 6, 0, 0);
        DCInvalidateRange(data, sz);
        buffers->FB_CopyEFB_VP(idx, (unsigned short)x, (unsigned short)y, 0x10, 0x10, 0, 0, (_GXTexFmt)6, 0, 0, 0);
        fn_8033C880();
        void* tmp = fn_800401B0(lbl_804A807C, sz, 0x20, *(long*)((char*)fn_80007368(lbl_804A807C) + 0x24));
        this->TexConvertRGBATileToUntile(tmp, data, 0x10, 0x10);
        unsigned long pix = *(unsigned long*)((char*)tmp + dx * 4 + (dy << 4) * 4);
        unsigned long alpha = pix & 0xFF;
        res = (alpha << 24) | ((pix & 0xFFFFFF00) >> 8);
        fn_800403C4(lbl_804A807C, tmp);
    }
    fn_8028797C(buffers, idx);
    return res;
}

// EQUIVALENT: runtime helper not yet named (bl fn_802A61DC = __cvt_fp2unsigned for the float -> unsigned store)
extern "C" void fn_802974AC(K3D_Video* k, long keepBlack) {
    fn_80297510(k);
    fn_802D6B40((char*)k + 0x1AE40);
    if (!keepBlack) fn_802D7700(0);
    k->x86c = *(float*)((char*)k + 0x1AE88);
}

// The three byte flags are volatile (shared with the GX break-point / draw-done callbacks), which keeps their stores
// in source order while the two queue resets (tail = 5 = empty) are scheduled around them.
void K3D_S::BaseGXInit() {
    *(void**)((char*)this + 0x1AE94) = GXInit(*(void**)((char*)this + 0x1AE90), *(unsigned long*)((char*)this + 0x1AE8C));
    GXDisableBreakPt();
    lbl_8054E1E8 = 0;
    lbl_8054E1E9 = 0;
    *(unsigned short*)(RenderQ + 0x3c) = 5;
    *(unsigned short*)(DoneQ + 0x3c) = 5;
    lbl_8054E1EA = 0;
    InitGXWithRenderMode((_GXRenderModeObj*)((char*)this + 0x1AE40), 0);
    GXSetClipMode(0);
    GXSetDispCopyGamma(0);
    unsigned long tmp = 0;
    fn_802182C8(&tmp, 0xFFFFFF);
    GXCopyDisp(lbl_8054E1D8, 1);
    if (lbl_8054E1DC != 0) GXCopyDisp(lbl_8054E1DC, 1);
    GXCopyDisp(lbl_8054E1D8, 1);
    fn_802D7690(lbl_8054E1D8);
}

// Vertex attribute formats for the 8 vertex formats (GXSetVtxAttrFmt table, attributes 9..0x14 are the texcoords).
void K3D_S::InitVertexFormats() {
    long i = 0;
    do {
        GXSetVtxAttrFmt(i, 9, 1, 4, 0);
        GXSetVtxAttrFmt(i, 0xA, 0, 4, 0);
        long j = 0xD;
        do {
            GXSetVtxAttrFmt(i, j, 1, 4, 0);
            j += 1;
        } while (j <= 0x14);
        GXSetVtxAttrFmt(i, 0xB, 1, 5, 0);
        GXSetVtxAttrFmt(i, 0xC, 1, 5, 0);
        i += 1;
    } while (i < 8);
    GXSetVtxAttrFmt(1, 9, 1, 4, 0);
    GXSetVtxAttrFmt(1, 0xA, 0, 4, 0);
    GXSetVtxAttrFmt(1, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(1, 0xC, 1, 5, 0);
    long k = 0xD;
    do {
        GXSetVtxAttrFmt(1, k, 1, 4, 0);
        k += 1;
    } while (k <= 0x14);
    GXSetVtxAttrFmt(2, 9, 1, 4, 0);
    GXSetVtxAttrFmt(2, 0xA, 1, 4, 0);
    GXSetVtxAttrFmt(2, 0xD, 1, 4, 0);
    GXSetVtxAttrFmt(2, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(2, 0xC, 1, 5, 0);
    GXSetVtxAttrFmt(4, 9, 0, 4, 0);
    long m = 0xD;
    do {
        GXSetVtxAttrFmt(4, m, 1, 4, 0);
        m += 1;
    } while (m <= 0x14);
    GXSetVtxAttrFmt(4, 0xB, 0, 1, 0);
    GXSetVtxAttrFmt(4, 0xC, 0, 1, 0);
    GXSetVtxAttrFmt(5, 9, 1, 3, 0);
    GXSetVtxAttrFmt(5, 0xA, 0, 3, 0);
    long n = 0xD;
    do {
        GXSetVtxAttrFmt(5, n, 1, 3, 0);
        n += 1;
    } while (n <= 0x14);
    GXSetVtxAttrFmt(5, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(5, 0xC, 1, 5, 0);
    GXSetVtxAttrFmt(3, 9, 1, 4, 0);
    GXSetVtxAttrFmt(3, 0xD, 1, 4, 0);
    GXSetVtxAttrFmt(3, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(6, 9, 1, 4, 0);
    GXSetVtxAttrFmt(6, 0xA, 0, 1, 6);
    GXSetVtxAttrFmt(6, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(6, 0xC, 1, 5, 0);
    long q = 0xD;
    do {
        GXSetVtxAttrFmt(6, q, 1, 3, 0xA);
        q += 1;
    } while (q <= 0x14);
}

// Video mode selector: copies the default GXRenderModeObj of the TV format into the K3D block (+0x1AE40),
// sets the EFB/XFB sizes, the aspect-dependent VI width (wide screen = 0x2AE/0x2AA), centers the VI window
// and sets the progressive flag. Unsupported TV formats keep the previous render mode.
// VR port: the Wii render mode is 640 x 456 EFB; the aspect only changes the VI (TV) width, not the EFB.
struct RenderMode_ {                      // _GXRenderModeObj (0x3C bytes)
    unsigned long viTVmode;
    unsigned short fbWidth, efbHeight, xfbHeight, viXOrigin, viYOrigin, viWidth, viHeight;
    unsigned long xFBmode;
    unsigned char field_rendering, aa, sample_pattern[12][2], vfilter[7];
};
struct K3D_VideoMode_ {
    char p0[0x868];
    unsigned long x868;                   // 0x868 = efbHeight
    char p1[0x870 - 0x86C];
    unsigned long width;                  // 0x870
    unsigned long height;                 // 0x874 = efbHeight
    char p2[0x884 - 0x878];
    unsigned long x884;                   // 0x884 = efbHeight
    char p3[0x1AE40 - 0x888];
    RenderMode_ rm;                       // 0x1AE40
    char p4[4];
    long ntsc;                            // 0x1AE80 1 for NTSC
    long progressive;                     // 0x1AE84
    float refreshRate;                    // 0x1AE88 (60 or 50)
};
// NONMATCHING: 96.0% (a) the PAL-574 mode source is a pooled OBJECT in the original (addi r3,r31,0x54 then
// subi r4,r3,4 for the copy loop: CW never folds the -4 into a global's address, it does for base+constant, so
// this needs pool_data on with the unit's rodata defined in address order); (b) the original compares the
// progressive flag (r0) before the ntsc/refreshRate stores, ours keeps it in r4; logic verified block by block
extern "C" void fn_80297510(void* k3d) {
    char* tbl = lbl_8042D050;
    K3D_VideoMode_* self = (K3D_VideoMode_*)k3d;
    RenderMode_ pal = *(RenderMode_*)(tbl + 0x54);     // custom PAL 574 interlaced scaled mode
    unsigned long fmt = VIGetTvFormat();
    long level = OSDisableInterrupts();
    unsigned long dtv = VIGetDTVStatus() != 0;
    unsigned char pm = SCGetProgressiveMode();
    self->progressive = pm & dtv;
    switch (fmt) {
    case 0:
        self->refreshRate = lbl_8054F288;
        self->ntsc = 1;
        if (self->progressive != 0) {
            memcpy(&self->rm, GXNtsc480ProgSoft, 0x3C);
            fn_800073FC(tbl + 0x90);
            self->rm.vfilter[0] = 4;
            self->rm.vfilter[1] = 4;
            self->rm.vfilter[2] = 0x10;
            self->rm.vfilter[3] = 0xF;
            self->rm.vfilter[4] = 0x10;
            self->rm.vfilter[5] = 4;
            self->rm.vfilter[6] = 4;
        } else {
            memcpy(&self->rm, GXNtsc480IntDf, 0x3C);
            fn_800073FC(tbl + 0xC4);
        }
        self->rm.efbHeight = 0x1C8;
        self->rm.xfbHeight = 0x1C8;
        self->rm.viWidth = (SCGetAspectRatio() == 1) ? 0x2AE : 0x29E;
        self->rm.viHeight = 0x1C8;
        self->rm.viXOrigin = (0x2D0 - self->rm.viWidth) / 2;
        self->rm.viYOrigin = (0x1E0 - self->rm.viHeight) / 2;
        break;
    case 1:
        self->refreshRate = lbl_8054F950;
        self->ntsc = 0;
        if (self->progressive != 0) {
            memcpy(&self->rm, GXEurgb60Hz480ProgSoft, 0x3C);
            fn_800073FC(tbl + 0xF8);
            self->rm.efbHeight = 0x1C8;
            self->rm.xfbHeight = 0x1C8;
            self->rm.viWidth = (SCGetAspectRatio() == 1) ? 0x2AE : 0x29E;
            self->rm.viHeight = 0x1C8;
            self->rm.viXOrigin = (0x2D0 - self->rm.viWidth) / 2;
            self->rm.viYOrigin = (0x1E0 - self->rm.viHeight) / 2;
            self->rm.vfilter[0] = 4;
            self->rm.vfilter[1] = 4;
            self->rm.vfilter[2] = 0x10;
            self->rm.vfilter[3] = 0xF;
            self->rm.vfilter[4] = 0x10;
            self->rm.vfilter[5] = 4;
            self->rm.vfilter[6] = 4;
        } else if (SCGetEuRgb60Mode() == 1) {
            memcpy(&self->rm, GXEurgb60Hz480IntDf, 0x3C);
            fn_800073FC(tbl + 0x130);
            self->rm.efbHeight = 0x1C8;
            self->rm.xfbHeight = 0x1C8;
            self->rm.viWidth = (SCGetAspectRatio() == 1) ? 0x2AE : 0x29E;
            self->rm.viHeight = 0x1C8;
            self->rm.viXOrigin = (0x2D0 - self->rm.viWidth) / 2;
            self->rm.viYOrigin = (0x1E0 - self->rm.viHeight) / 2;
        } else {
            memcpy(&self->rm, &pal, 0x3C);
            fn_800073FC(tbl + 0x168);
            self->rm.efbHeight = 0x1C8;
            self->rm.xfbHeight = 0x21E;
            self->rm.viWidth = (SCGetAspectRatio() == 1) ? 0x2AA : 0x29A;
            self->rm.viHeight = 0x21E;
            self->rm.viXOrigin = (0x2D0 - self->rm.viWidth) / 2;
            self->rm.viYOrigin = (0x23E - self->rm.viHeight) / 2;
        }
        break;
    case 5:
        self->refreshRate = lbl_8054F288;
        self->ntsc = 0;
        if (self->progressive != 0) {
            memcpy(&self->rm, GXEurgb60Hz480ProgSoft, 0x3C);
            fn_800073FC(tbl + 0x19C);
            self->rm.vfilter[0] = 4;
            self->rm.vfilter[1] = 4;
            self->rm.vfilter[2] = 0x10;
            self->rm.vfilter[3] = 0xF;
            self->rm.vfilter[4] = 0x10;
            self->rm.vfilter[5] = 4;
            self->rm.vfilter[6] = 4;
        } else {
            memcpy(&self->rm, GXEurgb60Hz480IntDf, 0x3C);
            fn_800073FC(tbl + 0x1D8);
        }
        self->rm.efbHeight = 0x1C8;
        self->rm.xfbHeight = 0x1C8;
        self->rm.viWidth = (SCGetAspectRatio() == 1) ? 0x2AE : 0x29E;
        self->rm.viHeight = 0x1C8;
        self->rm.viXOrigin = (0x2D0 - self->rm.viWidth) / 2;
        self->rm.viYOrigin = (0x1E0 - self->rm.viHeight) / 2;
        break;
    }
    self->rm.fbWidth = self->width;
    self->height = self->rm.efbHeight;
    self->x884 = self->rm.efbHeight;
    self->x868 = self->rm.efbHeight;
    OSRestoreInterrupts(level);
}

// Loading flag: on = 1 switches the buffer mode to 1 (only while the universe flag 0x2018 is clear).
void K3D_S::SetLoading(unsigned long on) {
    if (on != 0) {
        if (*(unsigned long*)((char*)lbl_8054DD84 + 0x2018) == 0) {
            lbl_8054D27A = 1;
            lbl_8054E1D4 = 0;
        }
    } else {
        lbl_8054D27A = lbl_8054D278;
        lbl_8054E1D4 = 0;
    }
    lbl_8054E184 = on;
    lbl_8054D108 = (on != 0);
}

void K3D_S::Request_SwitchBufferMode(unsigned long mode, unsigned long flag) {
    lbl_8054D27A = (unsigned short)mode;
    lbl_8054E1D4 = flag;
}

// Swaps the front/back frame buffers for the given mode. Mode 3 is recorded in lbl_8054E1D0.
void K3D_S::SwitchBufferMode(unsigned long mode, unsigned long flag) {
    if (flag != 0) lbl_8054D278 = (unsigned short)mode;
    lbl_8054E1D0 = (mode == 3);
    if (mode <= 1) {
        if (lbl_8054E1D8 != 0 && lbl_8054E1DC == 0) return;
    } else {
        if (lbl_8054E1D8 != 0 && lbl_8054E1DC != 0) return;
    }
    if (mode > 1) {
        if (lbl_8054E1DC != 0) return;
        lbl_8054E1DC = fn_800401B0(lbl_804A807C, 0xB3620, 0x20, 2);
        if (lbl_8054E1DC != 0) {
            memcpy(lbl_8054E1DC, lbl_8054E1D8, 0xB3620);
            fn_802C38E0(lbl_8054E1DC, 0xB3620);
        } else {
            SwitchBufferMode(1, flag);
        }
        return;
    }
    WGL_WaitDrawSync__Fv();
    fn_802D65B0();
    if (lbl_8054E1E4 == lbl_8054E1DC) {
        fn_800403C4(lbl_804A807C, lbl_8054E1D8);
        lbl_8054E1D8 = lbl_8054E1DC;
    } else {
        fn_800403C4(lbl_804A807C, lbl_8054E1DC);
    }
    lbl_8054E1E4 = lbl_8054E1D8;
    lbl_8054E1E0 = lbl_8054E1D8;
    lbl_8054E1DC = 0;
}

void K3D_S::InitGXWithRenderMode(_GXRenderModeObj* rm, int keep) {
    WGL_HW_States_Init__Fv();
    if (rm->fieldRendering != 0) {
        long field = (fn_802D7790() == 1);
        if (keep != 0) field = (field == 0);
        float h = rm->efbHeight;
        float w = rm->fbWidth;
        GXSetViewportJitter(0.0f, 0.0f, w, h, 0.0f, 1.0f, field);
    } else {
        float h = rm->efbHeight;
        float w = rm->fbWidth;
        GXSetViewport(0.0f, 0.0f, w, h, 0.0f, 1.0f);
    }
    GXSetScissor(0, 0, rm->fbWidth, rm->efbHeight);
    GXSetScissorBoxOffset(0, 0);
    if (rm->aa != 0) {
        fn_80218334(2, 0);
    } else {
        fn_80218334(*(unsigned long*)((char*)lbl_8054E178 + 0x890) != 0, 0);
    }
    GXPixModeSync();
}

void K3D_S::ResetXFBs() {
    long level = OSDisableInterrupts();
    lbl_8054E1E4 = lbl_8054E1D8;
    lbl_8054E1E0 = (lbl_8054E1DC != 0) ? lbl_8054E1DC : lbl_8054E1D8;
    OSRestoreInterrupts(level);
}

// World matrix: view part of the world matrix at +0x2D0 times +0x210, then the 3x4 GX position matrix
// at +0x1AF58 (negated rotation rows) and its inverse-transpose for normals.
void K3D_S::UpdateWorldMatrixInternal() {
    char* self = (char*)this;
    MTH_Matrix44RealMul__FP15MTH_tt_Matrix44PC15MTH_tt_Matrix44PC15MTH_tt_Matrix44(
        (MTH_tt_Matrix44*)(self + 0x350), (const MTH_tt_Matrix44*)(self + 0x2D0), (const MTH_tt_Matrix44*)(self + 0x210));
    float* m = (float*)(self + 0x350);
    *(float*)(self + 0x1AF58) = m[0];
    *(float*)(self + 0x1AF68) = -m[1];
    *(float*)(self + 0x1AF78) = -m[2];
    *(float*)(self + 0x1AF64) = m[12];
    *(float*)(self + 0x1AF5C) = m[4];
    *(float*)(self + 0x1AF6C) = -m[5];
    *(float*)(self + 0x1AF7C) = -m[6];
    *(float*)(self + 0x1AF74) = -m[13];
    *(float*)(self + 0x1AF60) = m[8];
    *(float*)(self + 0x1AF70) = -m[9];
    *(float*)(self + 0x1AF80) = -m[10];
    *(float*)(self + 0x1AF84) = -m[14];
    GXLoadPosMtxImm(self + 0x1AF58, 0);
    float sp8[12];
    PSMTXInvXpose(self + 0x1AF58, sp8);
    GXLoadNrmMtxImm(sp8, 0);
    WGL_SetCurrentMtx__FUl(0);
}

// View-projection matrix: concatenates view and projection, transposes both and rebuilds the projection
// parameters of +0x1AF50..+0x1AF44 (a perspective or orthographic case depending on the value at +0x1AF50).
// Projection type select: the GX matrix pointer is taken first, and the type is set through a reference, which keeps
// the target's branch diamond (a plain local becomes mfcr+extrwi).
void K3D_S::UpdateViewProjMatrixInternal() {
    char* s = (char*)this;
    MTH_Matrix44RealMul__FP15MTH_tt_Matrix44PC15MTH_tt_Matrix44PC15MTH_tt_Matrix44(
        (MTH_tt_Matrix44*)(s + 0x310), (const MTH_tt_Matrix44*)(s + 0x210), (const MTH_tt_Matrix44*)(s + 0x150));
    MTH_Matrix44RealMul__FP15MTH_tt_Matrix44PC15MTH_tt_Matrix44PC15MTH_tt_Matrix44(
        (MTH_tt_Matrix44*)(s + 0x390), (const MTH_tt_Matrix44*)(s + 0x190), (const MTH_tt_Matrix44*)(s + 0x250));
    MTH_Matrix44Transpose__FP15MTH_tt_Matrix44PC15MTH_tt_Matrix44((MTH_tt_Matrix44*)(s + 0x3D0), (const MTH_tt_Matrix44*)(s + 0x390));
    MTH_Matrix44Transpose__FP15MTH_tt_Matrix44PC15MTH_tt_Matrix44((MTH_tt_Matrix44*)(s + 0x1AF18), (const MTH_tt_Matrix44*)(s + 0x150));
    if (*(float*)(s + 0x1AF50) != lbl_8054F060) {
        float b = *(float*)(s + 0x1AF40);
        float c = -*(float*)(s + 0x1AF44);
        float f31 = c / b;
        float f30 = (b * f31) / (b - lbl_8054F078);
        float r = fn_800D65D8(f30 - f31);
        float m = lbl_8054F080;
        *(float*)(s + 0x1AF50) = m;
        *(float*)(s + 0x1AF2C) = *(float*)(s + 0x1AF2C) * m;
        *(float*)(s + 0x1AF40) = -f31 * r;
        *(float*)(s + 0x1AF44) = -(f30 * f31) * r;
    } else {
        float b = *(float*)(s + 0x1AF40);
        float f30 = -*(float*)(s + 0x1AF44) / b;
        float r = fn_800D65D8(b);
        float f3 = f30 + r;
        *(float*)(s + 0x1AF40) = *(float*)(s + 0x1AF40) * lbl_8054F080;
        *(float*)(s + 0x1AF44) = f3 / (f30 - f3);
    }
    float (*m)[4] = projGX;
    unsigned long type;
    unsigned long& t = type;
    if (projGX[3][2] != lbl_8054F060) t = 0;
    else t = 1;
    GXSetProjection(m, type);
}

// View matrix: copies the input to +0x210, stores its rigid inverse at +0x250 (inlined MTH_Matrix44InvertOrtho:
// 3x3 transpose, column 3 = (0,0,0,1), translation row = -(t * R^T) via the inlined MTH_Matrix44Vec3Transform)
// and the transpose of that inverse at +0x290. Paired-single asm of register variables: CW schedules it and
// forwards the stores of the first part into the loads of the second (ps_mr). The variables are shared the way
// the original shares them (a5/X, b5 reused for the sum, ...) and declared in the order that gives its f-registers
// (greedy lowest-free colouring in declaration order, found by simulation).
void K3D_S::SetViewMatrix(MTH_tt_Matrix44* m) {
    char* s = (char*)this;
    fn_80282494(s + 0x210, m);
    register const float* i = (const float*)(s + 0x210);
    register float* o = (float*)(s + 0x250);
    register float a0;
    register float z = lbl_8054F060;
    register float one = 1.0f;
    register float b5;
    register float a1;
    register float a5;
    register float b2y;
    register float a7;
    register float X;
    register float b3;
    register float b1;
    register float b2;
    register float a3;
    register float a8;
    register float c0;
    register float a6;
    register float a4;
    register float b0;
    register float b2z;
    asm {
        psq_l a5, 0x30(i), 0, 0
        psq_l a7, 0x0(i), 0, 0
        psq_l a1, 0x10(i), 0, 0
        ps_neg a8, a5
        lfs a0, 0x38(i)
        ps_merge00 a4, a7, a1
        psq_l a6, 0x8(i), 0, 0
        ps_merge11 a3, a7, a1
        psq_l a7, 0x20(i), 0, 0
        fneg a0, a0
        psq_st a3, 0x10(o), 0, 0
        ps_merge11 a3, a7, a7
        psq_l X, 0x18(i), 0, 0
        psq_st a4, 0x0(o), 0, 0
        ps_merge00 a4, a6, X
        psq_l a6, 0x28(i), 0, 0
        stfs one, 0x3c(o)
        stfs z, 0xc(o)
        stfs z, 0x1c(o)
        stfs z, 0x2c(o)
        psq_st a4, 0x20(o), 0, 0
        stfs a7, 0x8(o)
        stfs a3, 0x18(o)
        stfs a6, 0x28(o)
        stfs a0, 0x38(o)
        psq_st a8, 0x30(o), 0, 0
        psq_l b0, 0x30(o), 0, 0
        psq_l b2, 0x0(o), 0, 0
        psq_l b1, 0x38(o), 1, 0
        ps_muls0 b3, b2, b0
        psq_l b2, 0x10(o), 0, 0
        psq_l b5, 0x18(o), 1, 0
        ps_madds1 X, b2, b0, b3
        psq_l b2z, 0x20(o), 0, 0
        ps_madds0 b3, b2z, b1, X
        psq_l X, 0x8(o), 1, 0
        ps_merge00 b2y, X, b5
        psq_l b5, 0x28(o), 1, 0
        psq_st b3, 0x30(o), 0, 0
        ps_mul X, b0, b2y
        ps_mul b2y, b1, b5
        ps_sum0 b5, X, b5, X
        ps_add c0, b2y, b5
        psq_st c0, 0x38(o), 1, 0
    }
    MTH_Matrix44Transpose__FP15MTH_tt_Matrix44PC15MTH_tt_Matrix44((MTH_tt_Matrix44*)(s + 0x290), (const MTH_tt_Matrix44*)(s + 0x250));
}

// 4x4 transpose with paired-single merges (the target has no stack frame and no calls).
extern "C" void MTH_Matrix44Transpose__FP15MTH_tt_Matrix44PC15MTH_tt_Matrix44(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* s) {
    register float* _d = (float*)d;
    register const float* _s = (const float*)s;
    asm {
        psq_l f0, 0x0(_s), 0, 0
        psq_l f1, 0x10(_s), 0, 0
        psq_l f2, 0x8(_s), 0, 0
        ps_merge00 f4, f0, f1
        psq_l f3, 0x18(_s), 0, 0
        ps_merge11 f5, f0, f1
        psq_l f0, 0x20(_s), 0, 0
        psq_st f4, 0x0(_d), 0, 0
        ps_merge00 f4, f2, f3
        psq_st f5, 0x10(_d), 0, 0
        ps_merge11 f5, f2, f3
        psq_l f1, 0x30(_s), 0, 0
        psq_st f4, 0x20(_d), 0, 0
        ps_merge00 f4, f0, f1
        psq_l f2, 0x28(_s), 0, 0
        psq_st f5, 0x30(_d), 0, 0
        ps_merge11 f5, f0, f1
        psq_l f3, 0x38(_s), 0, 0
        psq_st f4, 0x8(_d), 0, 0
        ps_merge00 f4, f2, f3
        psq_st f5, 0x18(_d), 0, 0
        ps_merge11 f5, f2, f3
        psq_st f4, 0x28(_d), 0, 0
        psq_st f5, 0x38(_d), 0, 0
    }
}

// Builds the 4x4 world matrix at +0x2D0 from a TrMatrix (paired-single asm), then updates the GX matrices.
void K3D_S::SetWorldMatrix(const MTH_tt_TrMatrix* m) {
    register char* _t = (char*)this;
    register const char* _m = (const char*)m;
    asm {
        psq_l f7, 0x0(_m), 0, 0
        psq_l f5, 0x10(_m), 0, 0
        ps_sub f8, f7, f7
        psq_l f2, 0x8(_m), 1, 0
        psq_l f1, 0x18(_m), 1, 0
        psq_l f0, 0x28(_m), 1, 0
        ps_merge00 f6, f2, f8
        psq_l f3, 0x20(_m), 0, 0
        ps_merge00 f4, f1, f8
        psq_l f1, 0x80(_m), 0, 0
        ps_merge00 f2, f0, f8
        psq_l f0, 0x88(_m), 1, 0
        psq_st f7, 0x2d0(_t), 0, 0
        psq_st f6, 0x2d8(_t), 0, 0
        psq_st f5, 0x2e0(_t), 0, 0
        psq_st f4, 0x2e8(_t), 0, 0
        psq_st f3, 0x2f0(_t), 0, 0
        psq_st f2, 0x2f8(_t), 0, 0
        psq_st f1, 0x300(_t), 0, 0
        psq_st f0, 0x308(_t), 0, 0
    }
    UpdateWorldMatrixInternal();
}

// Copies a 4x4 matrix into the world block at +0x2D0 (first 16 bytes with indexed paired-single loads/stores,
// the other three rows with fn_801A6374, the paired-single 16-byte copy) and rebuilds the GX world matrices.
// The first row is copied as two compiler paired-single values (__vec2x32float__ loads/stores give the indexed
// psq_lx/psq_stx with li-loaded offsets; plain C equivalent: copy the 4 floats m[0..3] to self+0x2D0). The source
// pointer is non-const: through a const pointer the second load moves above the first store.
extern "C" void fn_80298524(K3D_S* self, MTH_tt_Matrix44* m) {
    *(__vec2x32float__*)((char*)self + 0x2d0) = *(__vec2x32float__*)m;
    *(__vec2x32float__*)((char*)self + 0x2d8) = *(__vec2x32float__*)((char*)m + 8);
    fn_801A6374((char*)self + 0x2e0, (const char*)m + 0x10);
    fn_801A6374((char*)self + 0x2f0, (const char*)m + 0x20);
    fn_801A6374((char*)self + 0x300, (const char*)m + 0x30);
    self->UpdateWorldMatrixInternal();
}

// Projection matrix: stores the matrix, its inverse and the transpose of the inverse.
void K3D_S::SetProjMatrix(const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b) {
    char* p = (char*)this;
    fn_80282494(p + 0x150, a);
    fn_80282494(p + 0x6fc, b);
    MTH_Matrix44InvertReal__FP15MTH_tt_Matrix44PC15MTH_tt_Matrix44((MTH_tt_Matrix44*)(p + 0x190), (const MTH_tt_Matrix44*)(p + 0x150));
    MTH_Matrix44Transpose__FP15MTH_tt_Matrix44PC15MTH_tt_Matrix44((MTH_tt_Matrix44*)(p + 0x1d0), (const MTH_tt_Matrix44*)(p + 0x190));
}

// GX breakpoint hook: when the queue head is the frame on screen, mark it, else arm the next break.
void SetNextBreakPt();
void BPCallback() {
    QItem_ item;
    item = queue_front((Queue_*)RenderQ);
    if (lbl_8054E1DC != 0 && (void*)item.w[2] == lbl_8054E1E4) {
        lbl_8054E1E9 = 1;
    } else {
        SetNextBreakPt();
    }
}

// Moves the finished render item to DoneQ, wakes the render thread and arms the next GX break point.
// One QItem_ local is reused for the dequeued item and for the next queue head.
void SetNextBreakPt() {
    QItem_ item;
    item = dequeue((Queue_*)RenderQ);
    enqueue((Queue_*)DoneQ, &item);
    OSWakeupThread(&lbl_8054E1F8);
    if (((Queue_*)RenderQ)->tail == 5) {
        GXDisableBreakPt();
        lbl_8054E1E8 = 0;
    } else {
        item = queue_front((Queue_*)RenderQ);
        GXEnableBreakPt((void*)item.w[0]);
    }
}

extern unsigned short lbl_8054E1EC;   // draw-sync token of the last finished frame
extern unsigned short lbl_8054D27E;   // token of the frame on screen
extern void* lbl_8054E1DC;            // external frame buffers (double/triple buffering)
extern void* lbl_8054E1D8;
extern void* lbl_8054E1E4;            // frame buffer to show
extern volatile unsigned char lbl_8054E1EA;    // "swapped" flag

// VI post-retrace callback: show the newly finished frame buffer.
extern "C" void fn_802986F0(unsigned long retraceCount) {
    unsigned short tok = lbl_8054E1EC;
    if (tok > 0xBFFF) return;
    if (tok <= lbl_8054D27E && (long)(lbl_8054D27E - tok) <= 0xBFE1) return;
    lbl_8054D27E = tok;
    if (lbl_8054E1DC) lbl_8054E1E4 = (lbl_8054E1E4 == lbl_8054E1D8) ? lbl_8054E1DC : lbl_8054E1D8;
    fn_802D7690(lbl_8054E1E4);
    fn_802D7570();
    lbl_8054E1EA = 1;
}

// VI post-retrace callback: wakes the waiting threads, counts retraces and advances the break state.
extern "C" void fn_80298778(unsigned long retraceCount) {
    char* a = (char*)lbl_8054EB00;
    if (a != 0 && *(unsigned long*)(a + 0x10c) != 0) OSWakeupThread(a + 0x110);
    char* b = (char*)lbl_8054EB08;
    if (b != 0 && *(unsigned long*)(b + 0xe8) != 0) OSWakeupThread(b + 0xec);
    lbl_8054E208 += 1;
    if (lbl_8054E1E9 != 0 && lbl_8054E1EA != 0) {
        lbl_8054E1E9 = 0;
        lbl_8054E1EA = 0;
        SetNextBreakPt();
    } else if (lbl_8054E1E8 != 0 && (unsigned long)lbl_8054E208 >= 0x12C) {
        lbl_8054E204 = 1;
        OSWakeupThread(&lbl_8054E1F8);
    }
}

// Token from the GPU: tokens up to 0xBFFF go to lbl_8054E1EC; higher ones are stored in lbl_8054E210.
void TokenReceivedCallback(unsigned short tok) {
    unsigned long t = tok;
    if (t <= 0xBFFF) {
        lbl_8054D284 = 1;
        lbl_8054E1EC = tok;
        return;
    }
    if ((unsigned short)(tok + 0x3000) > 0xFFF) return;
    lbl_8054E210 = t;
}
