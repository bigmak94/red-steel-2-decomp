// Script API: TIME (frame time, time factor, real-time elapsed checks) and their script-VM natives.
#include "LyN/lyn.h"

// VM stack helpers (declared, defined in other modules)
extern "C" float fn_800279B0();                 // real time in seconds
extern "C" float fn_8007F238();                 // VM pop float
extern "C" void fn_8007E434(long v);            // VM push long
extern "C" void fn_8007F298(float v);           // VM push float
extern "C" long fn_8003DDF0(void);              // seconds of the OS clock (low byte used)

// frame time globals (set by the frame update in IO_800249D0)
extern float lbl_8054DBAC;                      // game clock (seconds)
extern float lbl_8054DBB8;                      // frame step (scaled dt)
extern float lbl_8054DBBC;                      // raw frame dt
extern float lbl_8054DBC0;                      // dt * time scale
extern float lbl_8054D0D4;                      // time factor
extern float lbl_8054D0D8;                      // 1.0f
extern long lbl_8054DBC8;

extern "C" void* fn_800F4C74();
extern "C" void fn_800F4C9C(float amount, float* x);
long TIME_RealElapsed_C(float start, float duration);
long TIME_Elapsed_C(float start, float duration);

// pointer stack used by the VM natives (base, byte count, element count)
extern void* lbl_8054DE1C;
extern long lbl_8054DE20;
extern long lbl_8054DE24;

float TIME_RealGet_C() { return fn_800279B0(); }

extern "C" char* fn_800F4AC4(char* pc) {
    fn_8007F298(fn_800279B0());
    return pc + 4;
}

extern "C" char* fn_800F4B5C(char* pc) {
    float duration = fn_8007F238();
    float start = fn_8007F238();
    fn_8007E434(TIME_RealElapsed_C(start, duration));
    return pc + 4;
}

long TIME_RealElapsed_C(float start, float duration) {
    return fn_800279B0() - start >= duration;
}

float TIME_Get_C() { return lbl_8054DBAC; }

extern "C" char* fn_800F4BB0(char* pc) {
    fn_8007F298(lbl_8054DBAC);
    return pc + 4;
}

float TIME_GetDT_C() { return lbl_8054DBB8; }

unsigned long* TIME_GetDT(unsigned long* pc) {
    fn_8007F298(lbl_8054DBB8);
    return pc + 1;
}

void TIME_FloatDtDiminution_C(float& x);

extern "C" char* fn_800F4C40(char* pc) {
    TIME_FloatDtDiminution_C(*(float*)fn_800F4C74());
    return pc + 4;
}

// x -= min(x, dt)  (fsel on dt - x)
// NONMATCHING: 31% target uses fsel (no branch) for the min; logic verified
void TIME_FloatDtDiminution_C(float& x) {
    float v = x;
    float dt = lbl_8054DBB8;
    float d = dt - v;
    float m = (d < 0.0f) ? dt : v;
    x = v - m;
}

// pop an element of the pointer stack
extern "C" void* fn_800F4C74() {
    lbl_8054DE20 = lbl_8054DE20 - 4;
    long n = lbl_8054DE24 - 1;
    lbl_8054DE24 = n;
    return ((void**)lbl_8054DE1C)[n];
}

// x -= min(x, amount * dt)
// NONMATCHING: 49% target uses fsel (no branch) for the min; logic verified
extern "C" void fn_800F4C9C(float amount, float* x) {
    float v = *x;
    float p = amount * lbl_8054DBB8;
    float m = ((amount * lbl_8054DBB8 - v) >= 0.0f) ? v : p;
    *x = v - m;
}

extern "C" char* fn_800F4CC0(char* pc) {
    float amount = fn_8007F238();
    fn_800F4C9C(amount, (float*)fn_800F4C74());
    return pc + 4;
}

extern "C" char* fn_800F4D24(char* pc) {
    float duration = fn_8007F238();
    float start = fn_8007F238();
    fn_8007E434(TIME_Elapsed_C(start, duration));
    return pc + 4;
}

long TIME_Elapsed_C(float start, float duration) {
    return (lbl_8054DBAC - start) >= duration;
}

extern "C" char* fn_800F4D70(char* pc) {
    char* r = pc + 4;
    lbl_8054DE20 = lbl_8054DE20 - 4;
    long n = lbl_8054DE24 - 1;
    lbl_8054DE24 = n;
    lbl_8054DBC8 = *(long*)((void**)lbl_8054DE1C)[n];
    return r;
}

extern "C" char* fn_800F4DA4(char* pc) {
    lbl_8054DBAC = fn_8007F238();
    return pc + 4;
}

// NONMATCHING: 92% register allocation / load order differs; logic verified
void TIME_SetFactor_C(float f) {
    if (f == lbl_8054D0D4) return;
    lbl_8054D0D4 = f;
    lbl_8054DBC0 = f * (lbl_8054DBBC * lbl_8054D0D8);
    if (lbl_8054DBB8 == 0.0f) return;
    lbl_8054DBB8 = lbl_8054DBC0;
}

extern "C" char* fn_800F4E18(char* pc) {
    TIME_SetFactor_C(fn_8007F238());
    return pc + 4;
}

float TIME_GetFactor_C() { return lbl_8054D0D4; }

extern "C" char* fn_800F4E54(char* pc) {
    fn_8007F298(lbl_8054D0D4);
    return pc + 4;
}

long TIME_SecondGet_C() { return (unsigned char)fn_8003DDF0(); }
