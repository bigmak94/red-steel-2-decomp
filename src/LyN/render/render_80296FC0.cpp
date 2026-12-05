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
extern unsigned char lbl_8054E1E8;
extern unsigned char lbl_8054E1E9;
extern unsigned char lbl_8054E1EA;

struct K3D_tt_ViewPoint { char p0[0xdc]; unsigned long w; unsigned long h; char p1[8]; void* tex; };
struct _GXRenderModeObj { char p0[4]; unsigned short fbWidth; unsigned short efbHeight; char p1[0x18 - 8]; unsigned char fieldRendering; unsigned char aa; };
enum _GXTexFmt { GX_TEXFMT_RGBA8_ = 6 };
struct AFX_S_Buffers {
    void FB_CopyEFB(unsigned long id, unsigned char copy, unsigned long a, _GXTexFmt fmt, unsigned long b, unsigned long c);
    void FB_CopyEFB_VP(unsigned long id, unsigned short x, unsigned short y, unsigned short w, unsigned short h,
                       unsigned long a, unsigned long b, _GXTexFmt fmt, unsigned long c, unsigned long d, unsigned long e);
};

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
};

struct K3D_Video { char pad[0x86c]; unsigned long x86c; };

// Viewport + fog adjust table. The float args reach GXSetViewport in the order (c, d, a, b).
// NONMATCHING: 90.1% register allocation (saved regs start at r28 instead of r29); logic verified
void K3D_S::SetViewport(long a, long b, long c, long d, float n, float f) {
    GXSetViewport((float)c, (float)d, (float)a, (float)b, n, f);
    GXInitFogAdjTable((char*)this + 0x1AE14, (unsigned short)*(unsigned long*)((char*)this + 0x870), (char*)this + 0x1AF18);
    GXSetFogRangeAdj(1, (unsigned short)(c + a / 2), (char*)this + 0x1AE14);
}

void K3D_S::SetScissor(long a, long b, long c, long d) {
    GXSetScissor(a, b, c - a, d - b);
    GXSetScissorBoxOffset(0, 0);
}

// Reads a rectangle of the EFB (or a locked texture) into a 16x16 tile, converts it and returns the
// pixel at (x, y) as a packed value. Returns the converted buffer pointer, or the tile it used for a
// capture.
// NONMATCHING: 86.0% block order and register allocation; logic verified
extern "C" void* fn_802970D4(K3D_S* self, K3D_tt_ViewPoint* vp, long* unA, long* unB,
                              long* outW, long* outH, unsigned long* outSize) {
    WGL_WaitDrawSync__Fv();
    fn_802D65B0();
    void* ret = 0;
    unsigned long idx = 0xFFFFFFFF;
    void* tex = 0;
    unsigned long w, h, sz;
    void* src;
    if (vp == 0) {
        w = *(unsigned long*)((char*)self + 0x870);
        h = *(unsigned long*)((char*)self + 0x874);
        sz = GXGetTexBufferSize((unsigned short)w, (unsigned short)h, 6, 0, 0);
        char* root = (char*)lbl_8054E178;
        AFX_S_Buffers* recs = *(AFX_S_Buffers**)((char*)self + 0x1AFA8);
        idx = fn_80287638(recs, 0, *(unsigned long*)(root + 0x5c0) & 0xFFFF, *(unsigned long*)(root + 0x5c4) & 0xFFFF, 6);
        if (idx == 0xFFFFFFFF) return 0;
        recs->FB_CopyEFB(idx, 0, 0, (_GXTexFmt)6, 0, 0);
        src = *(void**)((char*)*(char**)((char*)self + 0x1AFA8) + idx * 0x28 + 0x34);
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
    if (idx != 0xFFFFFFFF) fn_8028797C(*(void**)((char*)self + 0x1AFA8), idx);
    if (outSize != 0) *outSize = sz;
    if (outW != 0) *outW = w;
    if (outH != 0) *outH = h;
    return ret;
}

// Picks the color of the pixel (x, y) from a 16x16 EFB copy. Returns it as (a << 24 | rgb).
// NONMATCHING: 92.5% register allocation and temp-index expression order; logic verified
unsigned long K3D_S::u32_PickColor(unsigned long x, unsigned long y) {
    unsigned long res = 0;
    unsigned long dx = 0, dy = 0;
    if (x >= *(unsigned long*)((char*)this + 0x870) || y >= *(unsigned long*)((char*)this + 0x874)) return 0;
    AFX_S_Buffers* recs = *(AFX_S_Buffers**)((char*)this + 0x1AFA8);
    unsigned long idx = fn_80287638(recs, 0, 0x10, 0x10, 6);
    if (idx == 0xFFFFFFFF) return 0;
    if (x & 1) dx = 1;
    if (*(unsigned long*)((char*)this + 0x870) - x < 0x10) dx += 0x10 - (*(unsigned long*)((char*)this + 0x870) - x);
    unsigned long xa = x - dx;
    if (y & 1) dy = 1;
    if (*(unsigned long*)((char*)this + 0x874) - y < 0x10) dy += 0x10 - (*(unsigned long*)((char*)this + 0x874) - y);
    unsigned long ya = y - dy;
    void* data = *(void**)((char*)*(char**)((char*)this + 0x1AFA8) + idx * 0x28 + 0x34);
    if (data != 0) {
        unsigned long sz = GXGetTexBufferSize(0x10, 0x10, 6, 0, 0);
        DCInvalidateRange(data, sz);
        recs->FB_CopyEFB_VP(idx, (unsigned short)xa, (unsigned short)ya, 0x10, 0x10, 0, 0, (_GXTexFmt)6, 0, 0, 0);
        fn_8033C880();
        void* tmp = fn_800401B0(lbl_804A807C, sz, 0x20, *(long*)((char*)fn_80007368(lbl_804A807C) + 0x24));
        this->TexConvertRGBATileToUntile(tmp, data, 0x10, 0x10);
        unsigned long pix = *(unsigned long*)((char*)tmp + dx * 4 + (dy << 4) * 4);
        unsigned long alpha = pix & 0xFF;
        res = (alpha << 24) | ((pix & 0xFFFFFF00) >> 8);
        fn_800403C4(lbl_804A807C, tmp);
    }
    fn_8028797C(recs, idx);
    return res;
}

// NONMATCHING: 99.8% register allocation (pilot code, not re-verified here)
extern "C" void fn_802974AC(K3D_Video* k, long keepBlack) {
    fn_80297510(k);
    fn_802D6B40((char*)k + 0x1AE40);
    if (!keepBlack) fn_802D7700(0);
    k->x86c = *(float*)((char*)k + 0x1AE88);
}

// NONMATCHING: 91.5% register allocation around the GX init calls; logic verified
void K3D_S::BaseGXInit() {
    *(void**)((char*)this + 0x1AE94) = GXInit(*(void**)((char*)this + 0x1AE90), *(unsigned long*)((char*)this + 0x1AE8C));
    GXDisableBreakPt();
    lbl_8054E1E8 = 0;
    *(unsigned short*)(RenderQ + 0x3c) = 5;
    lbl_8054E1E9 = 0;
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
// NONMATCHING: 97.4% block layout of the mode-3 recursion path; logic verified
void K3D_S::SwitchBufferMode(unsigned long mode, unsigned long flag) {
    if (flag != 0) lbl_8054D278 = (unsigned short)mode;
    lbl_8054E1D0 = (mode == 3);
    if (mode <= 1) {
        if (lbl_8054E1D8 != 0 && lbl_8054E1DC == 0) return;
    } else {
        if (lbl_8054E1D8 != 0 && lbl_8054E1DC != 0) return;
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

// NONMATCHING: 93.6% float conversion order and register allocation; logic verified
void K3D_S::InitGXWithRenderMode(_GXRenderModeObj* rm, int keep) {
    WGL_HW_States_Init__Fv();
    if (rm->fieldRendering != 0) {
        long field = (fn_802D7790() == 1);
        if (keep != 0) field = (field == 0);
        GXSetViewportJitter(0.0f, 0.0f, (float)rm->fbWidth, (float)rm->efbHeight, 0.0f, 1.0f, field);
    } else {
        GXSetViewport(0.0f, 0.0f, (float)rm->fbWidth, (float)rm->efbHeight, 0.0f, 1.0f);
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

// Projection matrix: stores the matrix, its inverse and the transpose of the inverse.
// NONMATCHING: 67.1% matrix copy/invert/transpose call sequence and frame size not yet matched
void K3D_S::SetProjMatrix(const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b) {
    fn_80282494((char*)this + 0x150, a);
    fn_80282494((char*)this + 0x6fc, b);
    MTH_Matrix44InvertReal__FP15MTH_tt_Matrix44PC15MTH_tt_Matrix44((MTH_tt_Matrix44*)((char*)this + 0x190), (const MTH_tt_Matrix44*)((char*)this + 0x150));
    MTH_Matrix44Transpose__FP15MTH_tt_Matrix44PC15MTH_tt_Matrix44((MTH_tt_Matrix44*)((char*)this + 0x1d0), (const MTH_tt_Matrix44*)((char*)this + 0x190));
}

extern unsigned short lbl_8054E1EC;   // draw-sync token of the last finished frame
extern unsigned short lbl_8054D27E;   // token of the frame on screen
extern void* lbl_8054E1DC;            // external frame buffers (double/triple buffering)
extern void* lbl_8054E1D8;
extern void* lbl_8054E1E4;            // frame buffer to show
extern unsigned char lbl_8054E1EA;    // "swapped" flag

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
