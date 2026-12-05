// GRID callbacks: pop one VM value (long or float), then return the object at +4 (packet D0482).
#include "LyN/lyn.h"

extern "C" long fn_8007E2C0();                 // VM pop (long)

// ---- 0x80173610: pops a long, returns self + 4
extern "C" char* fn_80173610(char* self) {
    fn_8007E2C0();
    return self + 4;
}

// ---- 0x80173640: pops a long, returns self + 4
extern "C" char* fn_80173640(char* self) {
    fn_8007E2C0();
    return self + 4;
}

// ---- 0x80173670: pops a long, returns self + 4
extern "C" char* fn_80173670(char* self) {
    fn_8007E2C0();
    return self + 4;
}
