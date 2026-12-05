// Frame pacing and error-stall watchdog of the main loop (OSGetTick based, 60.75 MHz timebase).
// TIME globals: lbl_8054DAEC = tick of the last frame gate, lbl_8054DAF4 = tick of the last watchdog check.

extern "C" unsigned long OSGetTick();
extern "C" void fn_8027CFD4(void*);
extern "C" void fn_802969A8(void*);
extern "C" void fn_80296C2C(void*);
extern "C" void fn_80385F80();
struct GXColor { unsigned char r, g, b, a; };
extern "C" void fn_8033FE50(long type, float startz, float endz, float nearz, float farz, GXColor color);   // GXSetFog

void IO_Update();

struct RVL_Home { static void ProcessHomeMenu(); };

// K3D render state (root object lbl_8054E178). Virtual slot 6 (offset 0x20) is called by the frame gate.
struct K3D_S {
    virtual void v0();
    virtual long v1(long, long);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    void Render_BeginNonEngineScene();
    void BeforeNonEngineFrame();
    void OSFontPrintErrorMsg(const char*);
};

extern signed char lbl_8054DAF0;     // frame gate: timer initialised
extern long lbl_8054DAEC;            // frame gate: tick of the last frame
extern signed char lbl_8054DAF8;     // watchdog: timer initialised
extern long lbl_8054DAF4;            // watchdog: tick of the last check
extern K3D_S* lbl_8054E178;          // K3D render state
extern void* lbl_8054EB00;           // debug hold object (+0x4: nonzero disables the watchdog)

// WGL_HW_States behind lbl_8054E1C8 (GX state cache): +0x0 force flag, +0x1D0.. last GXSetFog arguments.
struct D71Cache_ {
    unsigned long w0;                // 0x000: flag checked against zero
    char pad0[0x1cc];
    long a;                          // 0x1D0
    unsigned long col;               // 0x1D4 fog colour (GXColor)
    float f1, f2, f3, f4;            // 0x1D8..0x1E4
};
extern D71Cache_* lbl_8054E1C8;

struct D71Dbg_ { char pad0[4]; long f4; };

// Frame gate: runs one main-loop frame at most every 66.8 ms.
extern "C" void fn_800065A0() {
    unsigned long t = OSGetTick();
    if (lbl_8054DAF0 == 0) {
        lbl_8054DAEC = (long)t - (long)(67.8 * (double)((*(unsigned long*)0x800000F8 >> 2) / 1000));
        lbl_8054DAF0 = 1;
    }
    unsigned long tpm = (*(unsigned long*)0x800000F8 >> 2) / 1000;
    unsigned long elapsed = (t - (unsigned long)lbl_8054DAEC) / tpm;
    if ((double)elapsed > 66.8) {
        lbl_8054DAEC = (long)t;
        IO_Update();
        RVL_Home::ProcessHomeMenu();
        fn_80385F80();
        lbl_8054E178->Render_BeginNonEngineScene();
        lbl_8054E178->BeforeNonEngineFrame();
        fn_8027CFD4(*(void**)((char*)lbl_8054E178 + 0x19E74));
        fn_802969A8(lbl_8054E178);
        lbl_8054E178->v6();
        fn_80296C2C(lbl_8054E178);
    }
}

// Watchdog: more than 250 ms since the last check -> fog off (cached GXSetFog type 0) and OS-font error print.
extern "C" void fn_80006778(long a, float f1, float f2, float f3, float f4);

extern "C" void fn_800066B8() {
    D71Dbg_* hold = (D71Dbg_*)lbl_8054EB00;
    if (hold != 0 && hold->f4 != 0) {
        return;
    }
    unsigned long t = OSGetTick();
    if (lbl_8054DAF8 == 0) {
        lbl_8054DAF4 = (long)t - (long)(((*(unsigned long*)0x800000F8 >> 2) / 1000) * 251);
        lbl_8054DAF8 = 1;
    }
    unsigned long tpm = (*(unsigned long*)0x800000F8 >> 2) / 1000;
    unsigned long elapsed = (t - (unsigned long)lbl_8054DAF4) / tpm;
    if (elapsed > 250) {
        lbl_8054DAF4 = (long)t;
        fn_80006778(0, 0.0f, 0.0f, 0.0f, 0.0f);
        lbl_8054E178->OSFontPrintErrorMsg("");
    }
}

// Cached GXSetFog (fn_8033FE50): re-sends the fog only when type/z range/colour changed or the
// render state's force flag (+0x0) is set. The colour is the cached one, so the colour test is always equal.
extern "C" void fn_80006778(long a, float f1, float f2, float f3, float f4) {
    D71Cache_* c = lbl_8054E1C8;
    GXColor col;
    *(unsigned long*)&col = c->col;
    if (c->a != a || c->f1 != f1 || c->f2 != f2 || c->f3 != f3 || c->f4 != f4 ||
        c->col != *(unsigned long*)&col || c->w0 != 0) {
        fn_8033FE50(a, f1, f2, f3, f4, col);
        c->a = a;
        c->f1 = f1;
        c->f2 = f2;
        c->f3 = f3;
        c->f4 = f4;
        GXColor* dst = (GXColor*)&c->col;
        dst->r = col.r;
        dst->g = col.g;
        dst->b = col.b;
        dst->a = col.a;
    }
}
