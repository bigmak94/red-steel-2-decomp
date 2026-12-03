#include "ai2cpp/scr2cpp.h"

struct MTH_tt_Matrix44 {
    float f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10, f11;
    unsigned long w0, w1, w2;
    float f12;
    MTH_tt_Matrix44() {}
    MTH_tt_Matrix44(const MTH_tt_Matrix44& o);
};

MTH_tt_Matrix44::MTH_tt_Matrix44(const MTH_tt_Matrix44& o) {
    f0 = o.f0; f1 = o.f1; f2 = o.f2; f3 = o.f3; f4 = o.f4; f5 = o.f5;
    f6 = o.f6; f7 = o.f7; f8 = o.f8; f9 = o.f9; f10 = o.f10; f11 = o.f11;
    w0 = o.w0; w1 = o.w1; w2 = o.w2;
    f12 = o.f12;
}
