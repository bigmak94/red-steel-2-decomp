#include "ai2cpp/scr2cpp.h"

// Free functions of the TRIGGER_EXEC_LIB translation unit (no owning class).

long SCR_ObjMe_C();                 // scalar handle in r3
SCR* SCR_MdfMe_C();
void* SCR_go_GetUniverseInit();
void* SCR_go_GetGlobalLibVars(unsigned long);
void K3D_BinkPreload_C(long);
void WOR_FlushList_C();
void DoPlayVideo(SCR* scr, object o, long a, long b, long c);
void TExec_Teleport(SCR* scr, object o, ViD_tt_Stock_& stk);
void TExec_ResetEvent(SCR* scr, object o, ViD_tt_Stock_& stk);
void TExec_PreLoadGroupWithStartPoint(SCR* scr, object o, ViD_tt_Stock_& stk);
void TExec_PreLoadGroupWiideo(SCR* scr, object o, ViD_tt_Stock_& stk);
void TExec_MergeActionKits(SCR* scr, object o, ViD_tt_Stock_& stk);
void TExec_RumbleOnWiimote(SCR* scr, object o, ViD_tt_Stock_& stk);

void* _TRIGGER_EXEC_LIB_vars;

struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }

void TRIGGER_TExec_Teleport(void* self, ViD_tt_Stock_& stk) {
    TExec_Teleport(SCR_MdfMe_C(), ObjMe(), stk);
}

long TRIGGER_TExec_PreloadBink(void* self, ViD_tt_Stock_& stk) {
    SCR_ObjMe_C();
    SCR_MdfMe_C();
    K3D_BinkPreload_C(*(long*)&stk);
    return 1;
}

long TRIGGER_TExec_PlayIngameVideo(void* self, ViD_tt_Stock_& stk) {
    long h = SCR_ObjMe_C();
    SCR* s = SCR_MdfMe_C();
    ObjFromHandle o(h);
    DoPlayVideo(s, o, 2, *(long*)&stk, *((long*)&stk + 1));
    return 1;
}

long TRIGGER_TExec_PlayRodeoVideo(void* self, ViD_tt_Stock_& stk) {
    long h = SCR_ObjMe_C();
    SCR* s = SCR_MdfMe_C();
    ObjFromHandle o(h);
    DoPlayVideo(s, o, 7, *(long*)&stk, *((long*)&stk + 1));
    return 1;
}

long TRIGGER_TExec_PlayIntroVideo(void* self, ViD_tt_Stock_& stk) {
    long h = SCR_ObjMe_C();
    SCR* s = SCR_MdfMe_C();
    ObjFromHandle o(h);
    DoPlayVideo(s, o, 0, *(long*)&stk, *((long*)&stk + 1));
    return 1;
}

long TRIGGER_TExec_PlayLoopVideo(void* self, ViD_tt_Stock_& stk) {
    long h = SCR_ObjMe_C();
    SCR* s = SCR_MdfMe_C();
    ObjFromHandle o(h);
    DoPlayVideo(s, o, 1, *(long*)&stk, *((long*)&stk + 1));
    return 1;
}

void TRIGGER_TExec_ResetEvent(void* self, ViD_tt_Stock_& stk) {
    TExec_ResetEvent(SCR_MdfMe_C(), ObjMe(), stk);
}

long TRIGGER_TExec_LoadWorld(void* self, ViD_tt_Stock_& stk) {
    SCR_ObjMe_C();
    SCR_MdfMe_C();
    long v = *(long*)&stk;
    *(long*)((char*)SCR_go_GetUniverseInit() + 0x13c58) = v;
    return 1;
}

long TRIGGER_TExec_GameFinished(void* self, ViD_tt_Stock_& stk) {
    SCR_ObjMe_C();
    SCR_MdfMe_C();
    *(long*)((char*)SCR_go_GetUniverseInit() + 0x13d24) = 1;
    return 1;
}

void TRIGGER_TExec_PreLoadGroupWithStartPoint(void* self, ViD_tt_Stock_& stk) {
    TExec_PreLoadGroupWithStartPoint(SCR_MdfMe_C(), ObjMe(), stk);
}

void TRIGGER_TExec_PreLoadGroupWiideo(void* self, ViD_tt_Stock_& stk) {
    TExec_PreLoadGroupWiideo(SCR_MdfMe_C(), ObjMe(), stk);
}

long TRIGGER_TExec_FlushLevel(void* self, ViD_tt_Stock_& stk) {
    SCR_ObjMe_C();
    SCR_MdfMe_C();
    WOR_FlushList_C();
    return 1;
}

void TRIGGER_TExec_MergeActionKits(void* self, ViD_tt_Stock_& stk) {
    TExec_MergeActionKits(SCR_MdfMe_C(), ObjMe(), stk);
}

void TRIGGER_TExec_RumbleOnWiimote(void* self, ViD_tt_Stock_& stk) {
    TExec_RumbleOnWiimote(SCR_MdfMe_C(), ObjMe(), stk);
}

void TRIGGER_EXEC_LIB_StaticInit() {}

void TRIGGER_EXEC_LIB_Init() {
    _TRIGGER_EXEC_LIB_vars = SCR_go_GetGlobalLibVars(0xF3042A6);
}
