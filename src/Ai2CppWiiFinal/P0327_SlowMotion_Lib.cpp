#include "ai2cpp/scr2cpp.h"

extern void* _LD_LIB_vars;
extern void* _SlowMotion_Lib_vars;
void* SCR_go_GetGlobalLibVars(unsigned long idx);
float TIME_GetDT_C();
long MTH_FloatNullEpsilon_C(float f);

void LD_LIB_Init() {
    _LD_LIB_vars = SCR_go_GetGlobalLibVars(0x4d310182);
}

void SlowMotion_SetFactor(SCR* scr, object o, float f) {
    *(float*)_SlowMotion_Lib_vars = f;
}

float SlowMotion_GetFactor(SCR* scr, object o) {
    return *(float*)_SlowMotion_Lib_vars;
}

float SlowMotion_GetRealDT(SCR* scr, object o) {
    if (MTH_FloatNullEpsilon_C(*(float*)_SlowMotion_Lib_vars)) {
        *(float*)_SlowMotion_Lib_vars = 1.0f;
    }
    return TIME_GetDT_C() / *(float*)_SlowMotion_Lib_vars;
}

void SlowMotion_Lib_StaticInit() {}

void SlowMotion_Lib_Init() {
    _SlowMotion_Lib_vars = SCR_go_GetGlobalLibVars(0x4d31039d);
}
