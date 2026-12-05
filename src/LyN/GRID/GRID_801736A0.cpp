// GRID callbacks: pop one VM value (long or float), then return the object at +4 (packet D0482).
#include "LyN/lyn.h"

extern "C" long fn_8007E2C0();                 // VM pop (long)
extern "C" float fn_8007F238();                // VM pop (float)

// ---- 0x801736A0: pops a float, returns self + 4
extern "C" char* fn_801736A0(char* self) {
    fn_8007F238();
    return self + 4;
}

// ---- 0x801736D0: pops a float, returns self + 4
extern "C" char* fn_801736D0(char* self) {
    fn_8007F238();
    return self + 4;
}

// ---- 0x80173700: pops a float, returns self + 4
extern "C" char* fn_80173700(char* self) {
    fn_8007F238();
    return self + 4;
}

// ---- 0x80173730: pops a float, returns self + 4
extern "C" char* fn_80173730(char* self) {
    fn_8007F238();
    return self + 4;
}

// ---- 0x80173760: pops a float, returns self + 4
extern "C" char* fn_80173760(char* self) {
    fn_8007F238();
    return self + 4;
}

// ---- 0x80173790: pops a float, returns self + 4
extern "C" char* fn_80173790(char* self) {
    fn_8007F238();
    return self + 4;
}

// ---- 0x801737C0: pops a float, returns self + 4
extern "C" char* fn_801737C0(char* self) {
    fn_8007F238();
    return self + 4;
}

// ---- 0x801737F0: pops a float, returns self + 4
extern "C" char* fn_801737F0(char* self) {
    fn_8007F238();
    return self + 4;
}

// ---- 0x80173820: pops a long, returns self + 4
extern "C" char* fn_80173820(char* self) {
    fn_8007E2C0();
    return self + 4;
}

// ---- 0x80173850: pops a float, returns self + 4
extern "C" char* fn_80173850(char* self) {
    fn_8007F238();
    return self + 4;
}

// ---- 0x80173880: pops a long, returns self + 4
extern "C" char* fn_80173880(char* self) {
    fn_8007E2C0();
    return self + 4;
}

// ---- 0x801738B0: pops a long, returns self + 4
extern "C" char* fn_801738B0(char* self) {
    fn_8007E2C0();
    return self + 4;
}

// ---- 0x801738E0: pops a float, returns self + 4
extern "C" char* fn_801738E0(char* self) {
    fn_8007F238();
    return self + 4;
}

// ---- 0x80173910: pops a long, returns self + 4
extern "C" char* fn_80173910(char* self) {
    fn_8007E2C0();
    return self + 4;
}

// ---- 0x80173940: pops a float, returns self + 4
extern "C" char* fn_80173940(char* self) {
    fn_8007F238();
    return self + 4;
}

// ---- 0x80173970: pops a long, returns self + 4
extern "C" char* fn_80173970(char* self) {
    fn_8007E2C0();
    return self + 4;
}

// ---- 0x801739A0: pops a long, returns self + 4
extern "C" char* fn_801739A0(char* self) {
    fn_8007E2C0();
    return self + 4;
}

// ---- 0x801739D0: pops a float, returns self + 4
extern "C" char* fn_801739D0(char* self) {
    fn_8007F238();
    return self + 4;
}
