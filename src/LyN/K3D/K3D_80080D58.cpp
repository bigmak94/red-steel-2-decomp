// K3D Bink video player script API, 0x80080D58-0x800810E0: K3D_Bink*_C wrappers and their VM natives.
// The wrappers are tail calls into the Bink player (0x8026FE80-0x802701CC); the natives call them inlined.
#include "LyN/lyn.h"

// VM stack helpers (declared, defined elsewhere)
extern "C" long fn_8007E2C0();                  // pop long
extern "C" void fn_8007E434(long v);            // push long
extern "C" void fn_8007F298(float f);           // push float

// Bink player (declared, defined elsewhere)
extern "C" long fn_80270030(long a);
extern "C" long fn_8026FEFC(long a);
extern "C" long fn_8026FF34(long a);
extern "C" long fn_8026FF68();
extern "C" long fn_8026FE80();
extern "C" long fn_8026FEA0(long a);
extern "C" long fn_80270068(long a, long b);
extern "C" void fn_802700F0(long a, float* out);
extern "C" long fn_802700B0(long a);
extern "C" void fn_80270138(float* out);
extern "C" long fn_80270184();
extern "C" long fn_802701A0();
extern "C" long fn_802701AC(long a);
extern "C" long fn_802701B4();
extern "C" long fn_802701BC();
extern "C" long fn_802701C4();
extern "C" void fn_802701CC(long a, long b);

long K3D_BinkForcePlay_C(long a) { return fn_80270030(a); }

extern "C" char* fn_80080D5C(char* pc) {
    K3D_BinkForcePlay_C(fn_8007E2C0());
    return pc + 4;
}

extern "C" char* fn_80080D90(char* pc) {
    fn_8026FEFC(fn_8007E2C0());
    return pc + 4;
}

long K3D_BinkIsInPause_C(long a) { return fn_8026FF34(a); }

extern "C" char* fn_80080DC8(char* pc) {
    fn_8007E434(K3D_BinkIsInPause_C(fn_8007E2C0()));
    return pc + 4;
}

extern "C" char* fn_80080E00(char* pc) {
    long b = fn_8007E2C0();
    long a = fn_8007E2C0();
    fn_80270068(a, b);
    return pc + 4;
}

extern "C" char* fn_80080E40(char* pc) {
    float f;
    fn_802700F0(fn_8007E2C0(), &f);
    fn_8007F298(f);
    return pc + 4;
}

long K3D_BinkPauseCurrentVideo_C() { return fn_8026FF68(); }

extern "C" char* fn_80080E84(char* pc) {
    fn_8007E434(K3D_BinkPauseCurrentVideo_C());
    return pc + 4;
}

extern "C" char* fn_80080EB8(char* pc) {
    fn_8007E434(fn_802700B0(fn_8007E2C0()));
    return pc + 4;
}

extern "C" char* fn_80080EF0(char* pc) {
    float f;
    fn_80270138(&f);
    fn_8007F298(f);
    return pc + 4;
}

long K3D_BinkStopCurrentVideo_C() { return fn_8026FE80(); }

extern "C" char* fn_80080F30(char* pc) {
    fn_8007E434(K3D_BinkStopCurrentVideo_C());
    return pc + 4;
}

extern "C" char* fn_80080F64(char* pc) {
    fn_8007E434(fn_8026FEA0(fn_8007E2C0()));
    return pc + 4;
}

long K3D_BinkIsRunning_C() { return fn_80270184(); }

extern "C" char* fn_80080FA0(char* pc) {
    fn_8007E434(K3D_BinkIsRunning_C());
    return pc + 4;
}

extern "C" char* fn_80080FD4(char* pc) {
    fn_802701A0();
    return pc + 4;
}

long K3D_BinkPreload_C(long a) { return fn_802701AC(a); }

extern "C" char* fn_80081008(char* pc) {
    fn_8007E434(K3D_BinkPreload_C(fn_8007E2C0()));
    return pc + 4;
}

long K3D_BinkIsPreloadFinished_C() { return fn_802701B4(); }

extern "C" char* fn_80081044(char* pc) {
    fn_8007E434(K3D_BinkIsPreloadFinished_C());
    return pc + 4;
}

extern "C" char* fn_80081078(char* pc) {
    fn_8007E434(fn_802701BC());
    return pc + 4;
}

extern "C" char* fn_800810AC(char* pc) {
    fn_8007E434(fn_802701C4());
    return pc + 4;
}

void K3D_BinkSwitchToKey_C(long a, long b) { fn_802701CC(a, b); }
