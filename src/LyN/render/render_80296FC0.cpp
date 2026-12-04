// K3D Wii video / frame-buffer layer (VI side). Pilot: only some functions done.
// VR port: this is where the Wii picks its TV mode and swaps the external frame buffer at retrace.
#include "LyN/lyn.h"

extern "C" void fn_80297510(void* k3d);                   // choose the GXRenderModeObj (SC aspect / progressive / EuRgb60)
extern "C" void fn_802D6B40(void* renderMode);            // VIConfigure
extern "C" void fn_802D7700(long black);                  // VISetBlack
extern "C" void fn_802D7690(void* xfb);                   // VISetNextFrameBuffer
extern "C" void fn_802D7570();                            // VIFlush

struct K3D_Video { char pad[0x86c]; unsigned long x86c; };

// Equivalent: the only difference is the runtime helper fn_802A61DC = __cvt_fp2unsigned (not yet named in config).
extern "C" void fn_802974AC(K3D_Video* k, long keepBlack) {
    fn_80297510(k);
    fn_802D6B40((char*)k + 0x1AE40);
    if (!keepBlack) fn_802D7700(0);
    k->x86c = *(float*)((char*)k + 0x1AE88);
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
