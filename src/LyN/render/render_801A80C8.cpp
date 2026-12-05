// Render object script natives, 0x801A80C8-0x801A8538 (packet D0051).
// Script natives pop their arguments (last first), call the render object helpers (fn_801A7D8C() returns the
// single REN object), push the result when they have one, and return pc + 4.
// lbl_8054DDE8 is a RND_Holder (buffer pointer at +0) read by fn_8027193C (table lookup by key).
#include "LyN/lyn.h"

struct REN_Rec8_ { long w0; long w1; };                 // 8-byte record read from the pointer stack

extern void* lbl_8054DDE8;                              // table holder, passed by address

extern "C" long fn_8007E2C0();                          // VM pop (long)
extern "C" void* fn_8007E2EC();                         // VM pop (pointer-stack entry)
extern "C" void fn_8007E434(long v);                    // VM push (long)

extern "C" void* fn_801A7D8C();                         // render object
extern "C" long fn_801A7E00(void* o, long v);
extern "C" long fn_801A7E24(void* o, const REN_Rec8_* r);
extern "C" long fn_801A7E2C(void* o, const char* s);
extern "C" long fn_801A7E84(void* o, const unsigned short* s);
extern "C" long fn_801A7EE0(void* o, long a, unsigned long b);
extern "C" void fn_801A7EE8(void* o, long v);
extern "C" long fn_801A7EEC(void* o);
extern "C" void fn_801A7EF4(void* o);
extern "C" long fn_801A7F04(void* o);
extern "C" long fn_801A7F0C(void* o, long a, long b, long c);
extern "C" void fn_801A7F70(void* o, const unsigned short* s);
extern "C" long fn_801A7DD8(void* o, long mode);
extern "C" void fn_801A7DF4(void* o);
extern "C" long fn_801A7E08(void* o);
extern "C" long fn_801A8058(void* o);
extern "C" long fn_801A8060(void* o);

extern "C" void* fn_8027193C(void* h, long key, unsigned long* out);   // table lookup, payload or 0

extern "C" long fn_801A80C8() { return 0; }
extern "C" long fn_801A80D0() { return 0; }
extern "C" long fn_801A80D8() { return 0; }
extern "C" long fn_801A80E0() { return 0; }
extern "C" long fn_801A80E8() { return 0; }

extern "C" char* fn_801A80F0(char* pc) {
    long v = fn_8007E2C0();
    fn_8007E434(fn_801A7E00(fn_801A7D8C(), v));
    return pc + 4;
}

extern "C" char* fn_801A8134(char* pc) {
    REN_Rec8_ r = *(REN_Rec8_*)fn_8007E2EC();
    fn_8007E434(fn_801A7E24(fn_801A7D8C(), &r));
    return pc + 4;
}

extern "C" char* fn_801A8184(char* pc) {
    return fn_801A8134(pc);
}

extern "C" char* fn_801A8188(char* pc) {
    long s = fn_8007E2C0();
    fn_8007E434(fn_801A7E2C(fn_801A7D8C(), (const char*)s));
    return pc + 4;
}

extern "C" char* fn_801A81CC(char* pc) {
    long s = fn_8007E2C0();
    fn_8007E434(fn_801A7E84(fn_801A7D8C(), (const unsigned short*)s));
    return pc + 4;
}

extern "C" long fn_801A8210(long s) {
    unsigned long tmp;
    long r = (long)fn_8027193C(&lbl_8054DDE8, s, &tmp);
    if (r != 0) return fn_801A7EE0(fn_801A7D8C(), r, tmp);
    return 1;
}

extern "C" char* fn_801A8268(char* pc) {
    fn_8007E434(fn_801A8210(fn_8007E2C0()));
    return pc + 4;
}

extern "C" char* fn_801A82A0(char* pc) {
    long v = fn_8007E2C0();
    fn_801A7EE8(fn_801A7D8C(), v);
    return pc + 4;
}

extern "C" char* fn_801A82E0(char* pc) {
    fn_8007E434(fn_801A7EEC(fn_801A7D8C()));
    return pc + 4;
}

extern "C" char* fn_801A8318(char* pc) {
    fn_801A7EF4(fn_801A7D8C());
    return pc + 4;
}

extern "C" char* fn_801A834C(char* pc) {
    fn_8007E434(fn_801A7E08(fn_801A7D8C()));
    return pc + 4;
}

extern "C" char* fn_801A8384(char* pc) {
    fn_8007E434(fn_801A7F04(fn_801A7D8C()));
    return pc + 4;
}

extern "C" char* fn_801A83BC(char* pc) {
    long a;
    long b;
    long c;
    c = fn_8007E2C0();
    b = (long)fn_8007E2EC();
    a = (long)fn_8007E2EC();
    fn_8007E434(fn_801A7F0C(fn_801A7D8C(), a, b, c));
    return pc + 4;
}

extern "C" char* fn_801A8418(char* pc) {
    return fn_801A83BC(pc);
}

extern "C" char* fn_801A841C(char* pc) {
    const unsigned short* s = (const unsigned short*)fn_8007E2EC();
    fn_801A7F70(fn_801A7D8C(), s);
    return pc + 4;
}

extern "C" char* fn_801A845C(char* pc) {
    fn_8007E434(fn_801A7DD8(fn_801A7D8C(), 0));
    return pc + 4;
}

extern "C" char* fn_801A8498(char* pc) {
    fn_801A7DF4(fn_801A7D8C());
    return pc + 4;
}

extern "C" char* fn_801A84CC(char* pc) {
    fn_8007E434(fn_801A8058(fn_801A7D8C()));
    return pc + 4;
}

extern "C" char* fn_801A8504(char* pc) {
    fn_8007E434(fn_801A8060(fn_801A7D8C()));
    return pc + 4;
}
