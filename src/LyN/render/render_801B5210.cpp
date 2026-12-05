// SUB (render subsystem object) constructor and Init, 0x801B5210-0x801B5298.
// SUB: +0x00 long, +0x04 long, +0x08 float, +0x0C IO_Buf_ (0x14 bytes, zeroed by fn_80025028 and set up by
// fn_80025094), +0x20 long, +0x24 float, +0x28 long, +0x2C long, +0x30 float.
#include "LyN/lyn.h"

// growable array header (same layout as IO_Buf_ in IO/IO_800249D0.cpp)
struct IO_Buf_ {
    void* data;                // +0x00
    long stride;               // +0x04
    long cap;                  // +0x08
    long count;                // +0x0C
    long allocCap;             // +0x10
};

extern "C" void fn_80025028(IO_Buf_* o);                                   // zeroes the 5 header words
extern "C" long fn_80025094(IO_Buf_* o, long stride, long cap, long dyn);  // buffer init

class SUB {
public:
    SUB();
    void Init();

    long f00;
    long f04;
    float f08;
    IO_Buf_ buf;               // +0x0C
    long f20;
    float f24;
    long f28;
    long f2c;
    float f30;
};

SUB::SUB() {
    fn_80025028(&buf);
    Init();
}

// NONMATCHING: 98.7% the constant 2 is loaded into r4 instead of r5 (register choice only, logic verified)
void SUB::Init() {
    f00 = 2;
    f04 = 0;
    f24 = 1000.0f;
    f08 = 0.0f;
    f28 = 0;
    f2c = 1;
    f30 = 8000.0f;
    f20 = 0;
    fn_80025094(&buf, 4, 1, 1);
}
