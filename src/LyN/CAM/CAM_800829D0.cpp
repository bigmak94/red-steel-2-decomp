// CAM view record reset: clears 0xA4 bytes, runs fn_802A2770, then sets two floats to 1.0 and one word.
#include "LyN/lyn.h"

struct CAM_View { char pad0[0x94]; float f94; float f98; unsigned long f9c; unsigned long fa0; };

extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_802A2770(CAM_View* v);

extern "C" void fn_800829D0(void* unused, CAM_View* v) {
    memset(v, 0, 0xA4);
    fn_802A2770(v);
    v->f98 = 1.0f;
    v->f94 = 1.0f;
    v->fa0 = 0xC42F5;
}
