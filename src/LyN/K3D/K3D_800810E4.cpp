// K3D script API natives and helpers (K3D_WidthGet_C, K3D_SplashTexture_*, ...), 0x800810E4-0x80081690.
// K3D state object (pointer in lbl_8054E178): +0x85C long, +0x8D8 long (flag), +0x8DC long, +0x19E74 pointer
// (splash texture object), +0x1ABC4 long, +0x1ABC8 float, +0x1AABC long (bool).
#include "LyN/lyn.h"

struct K3D_State_ {
    char p000[0x85C];
    long f085C;                  // +0x85C
    char p001[0x8D8 - 0x860];
    long f08D8;                  // +0x8D8 (nonzero: skip the splash draw)
    long f08DC;                  // +0x8DC
    char p002[0x19E74 - 0x8E0];
    void* f19E74;                // +0x19E74 splash texture object
    char p003[0x1AABC - 0x19E78];
    long f1AABC;                 // +0x1AABC (bool)
    char p004[0x1ABC4 - 0x1AAC0];
    long f1ABC4;                 // +0x1ABC4
    float f1ABC8;                // +0x1ABC8
};

extern K3D_State_* lbl_8054E178;               // the K3D state object
extern long lbl_8054D170;                      // index into the name table below
extern const char* lbl_8044CCE0[];             // table of name strings
extern float** lbl_8054DE1C;                   // array of float-triple pointers
extern long lbl_8054DE20;                      // byte counter, steps of 12
extern long lbl_8054DE24;                      // element count

// VM stack and runtime helpers (declared, defined elsewhere)
extern "C" long fn_8007E2C0();                  // pop long
extern "C" float fn_8007F238();                 // pop float
extern "C" void fn_8007E434(long v);            // push long
extern "C" void fn_802701CC(long a, long b);
extern "C" void fn_80270214(long a, long b);
extern "C" unsigned long fn_80282F08(K3D_State_* k);
extern "C" unsigned long fn_80282F18(K3D_State_* k);
extern "C" long fn_8026FFB0();
extern "C" long fn_8027D1E8(void* obj);
extern "C" long fn_8027CE90(void* obj, long flag);
extern "C" void fn_8027CD78(void* obj, const char* name, float f);
extern "C" void fn_8028258C(K3D_State_* k, unsigned long x, unsigned long y, void (*cb)(long));
extern "C" int fn_8003C908(char* buf, unsigned long size, const char* fmt, ...);

extern "C" char* fn_800810E4(char* pc) {
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    fn_802701CC(b, a);
    return pc + 4;
}

extern "C" char* fn_80081124(char* pc) {
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    fn_80270214(b, a);
    return pc + 4;
}

extern "C" char* fn_80081164(char* pc) {
    long v = fn_8007E2C0();
    lbl_8054E178->f085C = v;
    return pc + 4;
}

extern "C" char* fn_8008119C(char* pc) {
    fn_8007E434(lbl_8054E178->f085C);
    return pc + 4;
}

unsigned long K3D_WidthGet_C() { return fn_80282F08(lbl_8054E178); }

extern "C" char* fn_800811DC(char* pc) {
    fn_8007E434(K3D_WidthGet_C());
    return pc + 4;
}

unsigned long K3D_HeightGet_C() { return fn_80282F18(lbl_8054E178); }

extern "C" char* fn_8008121C(char* pc) {
    fn_8007E434(K3D_HeightGet_C());
    return pc + 4;
}

extern "C" void fn_80081254(long v) {
    lbl_8054E178->f08DC = v;
}

// NONMATCHING: 99.5% only the float -> unsigned helper name differs (fn_802A61DC = __cvt_fp2unsigned); logic verified
extern "C" void fn_80081260(float* p) {
    unsigned long x = p[0] * (float)K3D_WidthGet_C();
    unsigned long y = p[1] * (float)K3D_HeightGet_C();
    K3D_State_* k = lbl_8054E178;
    if (k->f08D8 == 0) {
        fn_8028258C(k, x, y, fn_80081254);
    }
}

extern "C" char* fn_80081310(char* pc) {
    long a = lbl_8054DE20;
    long b = lbl_8054DE24;
    lbl_8054DE20 = a - 12;
    float** arr = lbl_8054DE1C;
    long n = b - 1;
    lbl_8054DE24 = n;
    fn_80081260(arr[n]);
    return pc + 4;
}

extern "C" char* fn_80081364(char* pc) {
    fn_8007E434(lbl_8054E178->f08DC);
    return pc + 4;
}

extern "C" char* fn_8008139C(char* pc) {
    long v = fn_8007E2C0();
    lbl_8054E178->f1ABC4 = v;
    return pc + 4;
}

extern "C" char* fn_800813D8(char* pc) {
    fn_8007E434(lbl_8054E178->f1AABC);
    return pc + 4;
}

extern "C" char* fn_80081414(char* pc) {
    long v = fn_8007E2C0();
    lbl_8054E178->f1AABC = (v != 0);
    return pc + 4;
}

extern "C" char* fn_80081458(char* pc) {
    long v = fn_8007E2C0();
    K3D_State_* k = lbl_8054E178;
    k->f1ABC8 = (v != 0) ? 1.0f : 2.0f;
    return pc + 4;
}

long K3D_BinkResumeCurrentVideo_C() { return fn_8026FFB0(); }

extern "C" char* fn_800814AC(char* pc) {
    fn_8007E434(K3D_BinkResumeCurrentVideo_C());
    return pc + 4;
}

void K3D_SplashTexture_Display_C(char* name, long n, float f) {
    char buf[0x400];
    fn_8003C908(buf, 0x400, "/%s_%s_%i", name, lbl_8044CCE0[lbl_8054D170], n);
    fn_8027CD78(lbl_8054E178->f19E74, buf, f);
}

extern "C" char* fn_80081554(char* pc) {
    float f = fn_8007F238();
    long n = fn_8007E2C0();
    char* name = (char*)fn_8007E2C0();
    K3D_SplashTexture_Display_C(name, n, f);
    return pc + 4;
}

extern "C" char* fn_800815A8(char* pc) {
    float f = fn_8007F238();
    long n = fn_8007E2C0();
    char* name = (char*)fn_8007E2C0();
    K3D_SplashTexture_Display_C(name, n, f);
    return pc + 4;
}

long K3D_SplashTexture_Hide_C() { return fn_8027CE90(lbl_8054E178->f19E74, 0); }

extern "C" char* fn_80081610(char* pc) {
    fn_8027CE90(lbl_8054E178->f19E74, 0);
    return pc + 4;
}

extern "C" char* fn_80081650(char* pc) {
    fn_8007E434(fn_8027D1E8(lbl_8054E178->f19E74));
    return pc + 4;
}
