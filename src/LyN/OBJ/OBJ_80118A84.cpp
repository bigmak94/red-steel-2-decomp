// Script API: OBJ. Pilot: only some functions done.
#include "LyN/lyn.h"

struct OBJ_Matrix { char pad[0x80]; MTH_tt_Vector3 pos; };
extern "C" OBJ_Matrix* fn_8006D108(OBJ* obj, long, long);           // world matrix of an object
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, MTH_tt_Vector3* a, MTH_tt_Vector3* b);   // out = a - b
extern "C" float fn_8001B77C(MTH_tt_Vector3* v);                    // squared norm

inline MTH_tt_Vector3* OBJ_WorldPos(OBJ* obj) { return &fn_8006D108(obj, 1, 1)->pos; }

float OBJ_SqrHorzDist_C(OBJ* a, OBJ* b) {
    MTH_tt_Vector3 d;
    fn_80010CE0(&d, OBJ_WorldPos(a), OBJ_WorldPos(b));
    d.z = 0.0f;
    return fn_8001B77C(&d);
}
