// Script API: MTH curve (MTH_tt_Curve) natives and array-clear / keyed-set natives. Packet D0188.
#include "LyN/lyn.h"

extern "C" long fn_8007E2C0();                                       // VM pop (long)
extern "C" float fn_8007F238();                                      // VM pop (float)
extern "C" void* fn_8007E2EC();                                      // VM pop (pointer-stack entry)
extern "C" void fn_8007E434(long v);                                 // VM push (long)
extern "C" void fn_8007F298(float f);                                // VM push (float)
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_8001594C(MTH_tt_Vector3* v);                      // set vector to zero

extern "C" void fn_80035D14(void* obj, long a);
extern "C" void fn_80035D58(void* obj, long a);
extern "C" void fn_80035D80(void* obj, long a);
extern "C" long fn_80035DAC(void* obj, long a);
extern "C" void fn_80035DD8(void* obj, long a, long b);
extern "C" void fn_80035E94(void* obj, long a, long b);
extern "C" long fn_80035F40(void* a, void* b, void* c, long d, long e);
extern "C" long fn_80035FC8(void* a, void* b, void* c, long d, long e);
extern "C" long fn_80035308(MTH_tt_Curve* c, float t);

float MTH_FloatCurve_C(MTH_tt_Curve* c, float t);
float MTH_FloatCurveMaxXGet_C(MTH_tt_Curve* c);
extern "C" float fn_800EE530(MTH_tt_Curve* c);
extern "C" float fn_800EE580(MTH_tt_Curve* c);
extern "C" float fn_800EE5D0(MTH_tt_Curve* c);
float MTH_f32_CurveInterpolate(const MTH_tt_Curve* c, float t);

// Curve record: four bounds floats, then the key count and the key array (stride 0x14).
struct MTH_Curve_ {
    float minX;      // 0x00
    float maxX;      // 0x04
    float minY;      // 0x08
    float maxY;      // 0x0C
    long count;      // 0x10
    char* keys;      // 0x14
};

extern "C" char* fn_800EE1A8(char* pc) {
    long count = fn_8007E2C0();
    memset(fn_8007E2EC(), 0, count * 12);
    return pc + 4;
}

extern "C" char* fn_800EE1EC(char* pc) {
    long count = fn_8007E2C0();
    memset(fn_8007E2EC(), 0, count * 4);
    return pc + 4;
}

extern "C" char* fn_800EE230(char* pc) {
    long count = fn_8007E2C0();
    memset(fn_8007E2EC(), 0, count * 4);
    return pc + 4;
}

extern "C" char* fn_800EE274(char* pc) {
    fn_80035D14(fn_8007E2EC(), fn_8007E2C0());
    return pc + 4;
}

extern "C" char* fn_800EE2B4(char* pc) {
    fn_80035D58(fn_8007E2EC(), fn_8007E2C0());
    return pc + 4;
}

extern "C" char* fn_800EE2F4(char* pc) {
    fn_80035D80(fn_8007E2EC(), fn_8007E2C0());
    return pc + 4;
}

extern "C" char* fn_800EE334(char* pc) {
    fn_8007E434(fn_80035DAC(fn_8007E2EC(), fn_8007E2C0()));
    return pc + 4;
}

extern "C" char* fn_800EE378(char* pc) {
    fn_80035E94(fn_8007E2EC(), fn_8007E2C0(), fn_8007E2C0());
    return pc + 4;
}

extern "C" char* fn_800EE3C4(char* pc) {
    fn_80035DD8(fn_8007E2EC(), fn_8007E2C0(), fn_8007E2C0());
    return pc + 4;
}

extern "C" char* fn_800EE410(char* pc) {
    long l1;
    long l2;
    void* p4;
    void* p3;
    l1 = fn_8007E2C0();
    l2 = fn_8007E2C0();
    p3 = fn_8007E2EC();
    p4 = fn_8007E2EC();
    fn_8007E434(fn_80035F40(fn_8007E2EC(), p4, p3, l2, l1));
    return pc + 4;
}

extern "C" char* fn_800EE478(char* pc) {
    long l1;
    long l2;
    void* p4;
    void* p3;
    l1 = fn_8007E2C0();
    l2 = fn_8007E2C0();
    p3 = fn_8007E2EC();
    p4 = fn_8007E2EC();
    fn_8007E434(fn_80035FC8(fn_8007E2EC(), p4, p3, l2, l1));
    return pc + 4;
}

float MTH_FloatCurveMaxXGet_C(MTH_tt_Curve* c) {
    if (c != 0) return ((MTH_Curve_*)c)->maxX;
    return 0.0f;
}

extern "C" char* fn_800EE4F8(char* pc) {
    fn_8007F298(MTH_FloatCurveMaxXGet_C((MTH_tt_Curve*)fn_8007E2C0()));
    return pc + 4;
}

extern "C" float fn_800EE530(MTH_tt_Curve* c) {
    if (c != 0) return ((MTH_Curve_*)c)->maxY;
    return 0.0f;
}

extern "C" char* fn_800EE548(char* pc) {
    fn_8007F298(fn_800EE530((MTH_tt_Curve*)fn_8007E2C0()));
    return pc + 4;
}

extern "C" float fn_800EE580(MTH_tt_Curve* c) {
    if (c != 0) return ((MTH_Curve_*)c)->minX;
    return 0.0f;
}

extern "C" char* fn_800EE598(char* pc) {
    fn_8007F298(fn_800EE580((MTH_tt_Curve*)fn_8007E2C0()));
    return pc + 4;
}

extern "C" float fn_800EE5D0(MTH_tt_Curve* c) {
    if (c != 0) return ((MTH_Curve_*)c)->minY;
    return 0.0f;
}

extern "C" char* fn_800EE5E8(char* pc) {
    fn_8007F298(fn_800EE5D0((MTH_tt_Curve*)fn_8007E2C0()));
    return pc + 4;
}

float MTH_FloatCurve_C(MTH_tt_Curve* c, float t) {
    if (c != 0) return MTH_f32_CurveInterpolate(c, t);
    return 0.0f;
}

extern "C" char* fn_800EE634(char* pc) {
    fn_8007F298(MTH_FloatCurve_C((MTH_tt_Curve*)fn_8007E2C0(), fn_8007F238()));
    return pc + 4;
}

extern "C" char* fn_800EE680(char* pc) {
    float t = fn_8007F238();
    MTH_tt_Curve* c = (MTH_tt_Curve*)fn_8007E2C0();
    fn_8007E434(c ? fn_80035308(c, t) : 0);
    return pc + 4;
}

extern "C" char* fn_800EE6DC(char* pc) {
    fn_8007F238();
    fn_8007E2C0();
    return pc + 4;
}

extern "C" char* fn_800EE710(char* pc) {
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007F238();
    fn_8007E2C0();
    return pc + 4;
}

// Samples the curve at key index: x = lerp(minX, maxX, key.x), y = lerp(minY, maxY, key.y), z = 0.
// Out of range keys give the zero vector (tail call).
extern "C" void fn_800EE74C(MTH_tt_Curve* c, long index, MTH_tt_Vector3* out) {
    MTH_Curve_* cv = (MTH_Curve_*)c;
    if (!(index * 5 + 1 < cv->count)) {
        return fn_8001594C(out);
    }
    float zero = 0.0f;
    float ky;
    float kx = *(float*)(cv->keys + index * 0x14);
    out->x = kx;
    ky = *(float*)(cv->keys + index * 0x14 + 4);
    out->y = ky;
    out->z = zero;
    out->x = kx * (cv->maxX - cv->minX) + cv->minX;
    out->y = ky * (cv->maxY - cv->minY) + cv->minY;
}
