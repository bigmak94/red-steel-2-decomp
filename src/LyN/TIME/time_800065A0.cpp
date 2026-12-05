// Frame pacing and error-stall watchdog of the main loop (OSGetTick based, 60.75 MHz timebase).
// TIME globals: lbl_8054DAEC = tick of the last frame gate, lbl_8054DAF4 = tick of the last watchdog check.

extern "C" unsigned long OSGetTick();
extern "C" void fn_8027CFD4(void*);
extern "C" void fn_802969A8(void*);
extern "C" void fn_80296C2C(void*);
extern "C" void fn_80385F80();
extern "C" void fn_8033FE50(long, unsigned char*, float, float, float, float);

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

// Object behind lbl_8054E1C8: cached arguments of the last fn_8033FE50 call.
struct D71Cache_ {
    unsigned long w0;                // 0x000: flag checked against zero
    char pad0[0x1cc];
    long a;                          // 0x1D0
    unsigned char col[4];            // 0x1D4
    float f1, f2, f3, f4;            // 0x1D8..0x1E4
};
extern D71Cache_* lbl_8054E1C8;

struct D71Dbg_ { char pad0[4]; long f4; };

// Frame gate: runs one main-loop frame at most every 66.8 ms.
// NONMATCHING: 74.0% constant loads (67.8, 66.8, 2^52) and tick divisor scheduled differently
extern "C" void fn_800065A0() {
    unsigned long t = OSGetTick();
    if (lbl_8054DAF0 == 0) {
        lbl_8054DAF0 = 1;
        unsigned long tpm = (*(unsigned long*)0x800000F8 >> 2) / 1000;   // ticks per ms
        double ms = (double)tpm;
        lbl_8054DAEC = (long)t - (long)(67.8 * ms);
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

// Watchdog: prints an error message when more than 250 ms passed since the last check.
extern "C" void fn_80006778(long a, float f1, float f2, float f3, float f4);

// NONMATCHING: 82.9% tick divisor and constant loads scheduled differently
extern "C" void fn_800066B8() {
    D71Dbg_* hold = (D71Dbg_*)lbl_8054EB00;
    if (hold != 0 && hold->f4 != 0) {
        return;
    }
    unsigned long t = OSGetTick();
    if (lbl_8054DAF8 == 0) {
        lbl_8054DAF8 = 1;
        unsigned long tpm = (*(unsigned long*)0x800000F8 >> 2) / 1000;
        lbl_8054DAF4 = (long)t - (long)(tpm * 251);
    }
    unsigned long tpm = (*(unsigned long*)0x800000F8 >> 2) / 1000;
    unsigned long elapsed = (t - (unsigned long)lbl_8054DAF4) / tpm;
    if (elapsed > 250) {
        lbl_8054DAF4 = (long)t;
        fn_80006778(0, 0.0f, 0.0f, 0.0f, 0.0f);
        lbl_8054E178->OSFontPrintErrorMsg("");
    }
}

// Caches the last arguments (long + 4 floats) and calls fn_8033FE50 when they change.
// NONMATCHING: 84.0% byte copy-back uses other registers and the cached word is stored later
extern "C" void fn_80006778(long a, float f1, float f2, float f3, float f4) {
    D71Cache_* c = lbl_8054E1C8;
    unsigned long w = *(unsigned long*)c->col;
    if (!(c->a == a && c->f1 == f1 && c->f2 == f2 && c->f3 == f3 && c->f4 == f4 &&
          *(unsigned long*)c->col == w && c->w0 == 0)) {
        unsigned char buf[8];
        *(unsigned long*)&buf[0] = w;
        *(unsigned long*)&buf[4] = w;
        fn_8033FE50(a, buf, f1, f2, f3, f4);
        c->a = a;
        c->f1 = f1;
        c->f2 = f2;
        c->f3 = f3;
        c->f4 = f4;
        c->col[0] = buf[4];
        c->col[1] = buf[5];
        c->col[2] = buf[6];
        c->col[3] = buf[7];
    }
}
