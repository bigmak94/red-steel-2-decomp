#include "ai2cpp/scr2cpp.h"

struct MTH_tt_Matrix44 {
    float m[12];
    vector pos;
    float w;
    MTH_tt_Matrix44& operator=(const MTH_tt_Matrix44& o);
};

// __as__15MTH_tt_Matrix44FRC15MTH_tt_Matrix44
MTH_tt_Matrix44& MTH_tt_Matrix44::operator=(const MTH_tt_Matrix44& o) {
    m[0] = o.m[0];
    m[1] = o.m[1];
    m[2] = o.m[2];
    m[3] = o.m[3];
    m[4] = o.m[4];
    m[5] = o.m[5];
    m[6] = o.m[6];
    m[7] = o.m[7];
    m[8] = o.m[8];
    m[9] = o.m[9];
    m[10] = o.m[10];
    m[11] = o.m[11];
    pos = o.pos;
    w = o.w;
    return *this;
}
