#include "ai2cpp/interfaces.h"
#include "ai2cpp/vector_ops.h"

void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);
object lbl_1_bss_2A0;  // constructed by this unit's static initializer (fn_1_5E0A8)
#define lbl_1_bss_2A0 (*(void**)&lbl_1_bss_2A0)
OBJ* OBJ_MDFGet_C(OBJ* obj, long a, long b);
void* SCR_go_GetNativeObject(SCR* scr);

class RS2_PathKey_libs {
public:
    void PathKey_SetClosed(long v);
};

class RS2_MinimapManager_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;        // 0x8
    void* m_initVars;    // 0xC
    void* m_staticVars;  // 0x10
    long m_f14;          // 0x14 (result of MinimapManager_Base_Init)
    long m_f18;          // 0x18 (result of MinimapManager_CB_Init)
    long m_f1c;          // 0x1C (result of MinimapManager_Public_Init)

    RS2_MinimapManager_libs(SCR* scr);
    virtual ~RS2_MinimapManager_libs();
    static void StaticInit();
    void Init(SCR* scr);
    static void MinimapManager_Base_StaticInit();      // defined in another packet
    long MinimapManager_Base_Init(SCR* scr);           // defined in another packet
    static void MinimapManager_CB_StaticInit();
    long MinimapManager_CB_Init(SCR* scr);
    static void MinimapManager_Public_StaticInit();
    long MinimapManager_Public_Init(SCR* scr);
    void MinimapManager_Hide();                        // defined in another packet
    void MinimapManager_Show();                        // defined in another packet
    void MinimapManager_PathGoalRemove(object o);      // defined in another packet
    long MinimapManager_FirstInit(ViD_tt_Stock_& stk);     // defined in another packet
    long MinimapManager_LastInit(ViD_tt_Stock_& stk);      // defined in another packet
    long TExec_MinimapManager_ChangeMapPart(ViD_tt_Stock_& stk);   // defined in another packet
    long TExec_MinimapManager_FightModeOn(ViD_tt_Stock_& stk);     // defined in another packet
    long TExec_MinimapManager_FightModeOff(ViD_tt_Stock_& stk);    // defined in another packet
    long TExec_MinimapManager_Hide(ViD_tt_Stock_& stk);            // defined in another packet
    long TExec_MinimapManager_Show(ViD_tt_Stock_& stk);            // defined in another packet
    long TExec_MinimapManager_ShowForced(ViD_tt_Stock_& stk);      // defined in another packet
    long TMinimapManager_PathGoalAdd(ViD_tt_Stock_& stk);          // defined in another packet
    long TMinimapManager_PathGoalRemove(ViD_tt_Stock_& stk);
    long TMinimapManager_PathKey_Open(ViD_tt_Stock_& stk);
    long TMinimapManager_PathKey_Close(ViD_tt_Stock_& stk);
    static long TRIGGER_MinimapManager_FirstInit(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_MinimapManager_LastInit(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_MinimapManager_ChangeMapPart(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_MinimapManager_FightModeOn(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_MinimapManager_FightModeOff(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_MinimapManager_Hide(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_MinimapManager_Show(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_MinimapManager_ShowForced(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TMinimapManager_PathGoalAdd(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TMinimapManager_PathGoalRemove(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TMinimapManager_PathKey_Open(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TMinimapManager_PathKey_Close(void* self, ViD_tt_Stock_& stk);
};

long RS2_MinimapManager_libs::TMinimapManager_PathGoalRemove(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    MinimapManager_PathGoalRemove(*(object*)((char*)&stk + 0x28));
    return 0;
}

long RS2_MinimapManager_libs::TMinimapManager_PathKey_Open(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_PathKey_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(*(OBJ**)((char*)&stk + 0x28), 0, 0)))->PathKey_SetClosed(0);
    return 0;
}

long RS2_MinimapManager_libs::TMinimapManager_PathKey_Close(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_PathKey_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(*(OBJ**)((char*)&stk + 0x28), 0, 0)))->PathKey_SetClosed(1);
    return 0;
}

long RS2_MinimapManager_libs::TRIGGER_MinimapManager_FirstInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_MinimapManager_libs*)self)->MinimapManager_FirstInit(stk);
}
long RS2_MinimapManager_libs::TRIGGER_MinimapManager_LastInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_MinimapManager_libs*)self)->MinimapManager_LastInit(stk);
}
long RS2_MinimapManager_libs::TRIGGER_TExec_MinimapManager_ChangeMapPart(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_MinimapManager_libs*)self)->TExec_MinimapManager_ChangeMapPart(stk);
}
long RS2_MinimapManager_libs::TRIGGER_TExec_MinimapManager_FightModeOn(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_MinimapManager_libs*)self)->TExec_MinimapManager_FightModeOn(stk);
}
long RS2_MinimapManager_libs::TRIGGER_TExec_MinimapManager_FightModeOff(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_MinimapManager_libs*)self)->TExec_MinimapManager_FightModeOff(stk);
}
long RS2_MinimapManager_libs::TRIGGER_TExec_MinimapManager_Hide(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_MinimapManager_libs*)self)->TExec_MinimapManager_Hide(stk);
}
long RS2_MinimapManager_libs::TRIGGER_TExec_MinimapManager_Show(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_MinimapManager_libs*)self)->TExec_MinimapManager_Show(stk);
}
long RS2_MinimapManager_libs::TRIGGER_TExec_MinimapManager_ShowForced(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_MinimapManager_libs*)self)->TExec_MinimapManager_ShowForced(stk);
}
long RS2_MinimapManager_libs::TRIGGER_TMinimapManager_PathGoalAdd(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_MinimapManager_libs*)self)->TMinimapManager_PathGoalAdd(stk);
}
long RS2_MinimapManager_libs::TRIGGER_TMinimapManager_PathGoalRemove(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_MinimapManager_libs*)self)->TMinimapManager_PathGoalRemove(stk);
}
long RS2_MinimapManager_libs::TRIGGER_TMinimapManager_PathKey_Open(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_MinimapManager_libs*)self)->TMinimapManager_PathKey_Open(stk);
}
long RS2_MinimapManager_libs::TRIGGER_TMinimapManager_PathKey_Close(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_MinimapManager_libs*)self)->TMinimapManager_PathKey_Close(stk);
}

RS2_MinimapManager_libs::RS2_MinimapManager_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

RS2_MinimapManager_libs::~RS2_MinimapManager_libs() {}

void RS2_MinimapManager_libs::StaticInit() {
    MinimapManager_Base_StaticInit();
    MinimapManager_CB_StaticInit();
    MinimapManager_Public_StaticInit();
}

void RS2_MinimapManager_libs::Init(SCR* scr) {
    m_f14 = MinimapManager_Base_Init(scr);
    m_f18 = MinimapManager_CB_Init(scr);
    m_f1c = MinimapManager_Public_Init(scr);
}

void RS2_MinimapManager_libs::MinimapManager_CB_StaticInit() {
    lbl_1_bss_2A0 = LOA_pt_KeySearchRealAddress(0x1d3007d6, 0);
}

long RS2_MinimapManager_libs::MinimapManager_CB_Init(SCR* scr) {
    return 0;
}

void RS2_MinimapManager_libs::MinimapManager_Public_StaticInit() {}

long RS2_MinimapManager_libs::MinimapManager_Public_Init(SCR* scr) {
    return 0;
}
