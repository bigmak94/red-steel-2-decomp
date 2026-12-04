// Input (IO) layer: per-pad slot accessors for the KPAD / MotionPlus calls. Each slot is 0x1580 bytes in the
// array at lbl_8054DBF0; the pad index is normalised by fn_80028A94 (index % 10, valid when <= 3).
#include "LyN/lyn.h"

struct IO_PadSlot_ { char pad0[8]; long handle; char rest[0x1580 - 12]; };

extern char* lbl_8054DBF0;                  // pointer to the pad slot array (sda21)
extern float lbl_8054DC10[2];               // two floats, written by fn_8002A9F0
extern unsigned char lbl_8054DC0C;          // one byte flag (sda21)

extern "C" long fn_80028A94(long* pad);     // normalise pad index in place, returns 1 when valid
extern "C" float fn_8036AEA0(long handle);
extern "C" float fn_8036ADD0(long handle);
extern "C" void fn_8036AF30(long handle, float* out);
extern "C" void fn_8036AEE0(long handle, float v);
extern "C" void fn_8036AF70(long handle);
extern "C" void fn_8036ADC0(long handle);
extern "C" void fn_8036ADE0(long handle);
extern "C" void fn_8036ADB0(long handle, MTH_tt_Vector3* p);
extern "C" void fn_8036ADA0(long handle, float x, float y, float z);

inline long IO_PadHandle(long pad) { return ((IO_PadSlot_*)lbl_8054DBF0)[pad].handle; }

extern "C" long fn_8002A698(long pad) {
    if (!fn_80028A94(&pad)) return 0;
    return fn_8036AEA0(IO_PadHandle(pad)) >= 0.0f;
}

extern "C" float fn_8002A6FC(long pad) {
    float out;
    if (!fn_80028A94(&pad)) return -1.0f;
    fn_8036AF30(IO_PadHandle(pad), &out);
    return out;
}

extern "C" void fn_8002A754(long pad, float v) {
    if (fn_80028A94(&pad)) fn_8036AEE0(IO_PadHandle(pad), v);
}

extern "C" void fn_8002A7AC(long pad) {
    if (fn_80028A94(&pad)) fn_8036AF70(IO_PadHandle(pad));
}

extern "C" void fn_8002A7F4() {}

extern "C" void fn_8002A7F8(long pad) {
    if (fn_80028A94(&pad)) fn_8036ADC0(IO_PadHandle(pad));
}

extern "C" float fn_8002A840(long pad) {
    if (fn_80028A94(&pad)) return fn_8036ADD0(IO_PadHandle(pad));
    return 0.0f;
}

extern "C" void fn_8002A890(long pad) {
    if (fn_80028A94(&pad)) fn_8036ADE0(IO_PadHandle(pad));
}

extern "C" void fn_8002A8D8(long pad, MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c) {
    MTH_tt_Vector3 p[3];
    if (!fn_80028A94(&pad)) return;
    p[0].x = a->x; p[0].y = a->y; p[0].z = a->z;
    p[1].x = b->x; p[1].y = b->y; p[1].z = b->z;
    p[2].x = c->x; p[2].y = c->y; p[2].z = c->z;
    fn_8036ADB0(IO_PadHandle(pad), p);
}

extern "C" void fn_8002A988(long pad, MTH_tt_Vector3* v) {
    if (fn_80028A94(&pad)) fn_8036ADA0(IO_PadHandle(pad), v->x, v->y, v->z);
}

extern "C" long fn_8002A9E8() { return lbl_8054DC0C; }

extern "C" void fn_8002A9F0(long flag, float v) { lbl_8054DC10[flag == 0] = v; }

extern "C" void fn_8002AA08() {}
extern "C" void fn_8002AA0C() {}
extern "C" long fn_8002AA10(unsigned char key) { return 0; }
extern "C" long fn_8002AA18(unsigned char key) { return 0; }
extern "C" long fn_8002AA20(unsigned char key) { return 0; }
extern "C" void fn_8002AA28() {}
extern "C" void fn_8002AA2C() {}
extern "C" void fn_8002AA30() {}
extern "C" void fn_8002AA34() {}
extern "C" void fn_8002AA38(MTH_tt_Vector3* out) {}
extern "C" void fn_8002AA3C() {}
extern "C" long fn_8002AA40() { return 0; }
