#include "ai2cpp/interfaces.h"

object lbl_1_bss_518;  // constructed by this unit's static initializer (fn_1_D5C38)
#define lbl_1_bss_518 (*(void**)&lbl_1_bss_518)
extern char lbl_1_rodata_5F50[];
SCR* OBJ_MDFGet_C(OBJ* o, long a, long b);
void OBJ_ControlSet_C(OBJ* o, long a, long b);
void OBJ_ControlApplySet_C(OBJ* o, long v);
void SCR_TrackCurStop_C();
long SCR_i_GetMetaLabel();
void SCR_SetMetaLabel(long v);
long SCR_b_CheckMetaWait();
void SCR_InitMetaWait(float t);
SCR* SCR_go_GetUniverseInit();
SCR* SCR_go_GetNativeObject(SCR* s);
long IO_JoystickButtonPressed_C(long a, long b);
long K3D_BinkIsRunning_C();
void MGM_PushPageFromName_C(char* name, long a, long b);
void MGM_SetVisibility_C(long v);
void WOR_UnPauseRender_C(long v);
void* LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);

class RS2_LoadingManager_libs {
public:
    long RS2_LoadingManager_IsLoadingfinished();
};
class RS2_SaveManager_libs {
public:
    long SaveManager_SaveFinished();
};
class RS2_Hud_libs {
public:
    void Hud_RequestFadeOut();
    void Hud_RequestFadeIn();
    long Hud_IsFadeInFinished();
    long Hud_IsFadeOutFinished();
};

class RS2_WiideoMgr_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_WiideoMgr_Functions_Init_14;   // 0x14
    void* m_WiideoMgr_Public_Init_18;   // 0x18
    RS2_WiideoMgr_libs(SCR* scr);
    virtual ~RS2_WiideoMgr_libs();
    static void StaticInit();
    void WiideoMgr_EndWiideo();
    void WiideoMgr_DoRunWiideo();
};

class RS2_WiideoMgr : public RS2_WiideoMgr_libs {
public:
    void* m_vars;   // 0x1C
    void* m_initVars;   // 0x20
    void* m_staticVars;   // 0x24
    RS2_WiideoMgr(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB() {}
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() {}
    virtual Message_LIB* Cast_Message_LIB() {}
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Quest_LIB* Cast_Quest_LIB() {}
    virtual ~RS2_WiideoMgr();
    static RS2_WiideoMgr* Create(SCR* scr);
    static void StaticInit();
    long _WiideoMgr_Init();
    long _WiideoMgr_Idle();
    long _WiideoMgr_Fade();
    static long TRACK_WiideoMgr_Init(void* self, unsigned long);
    static long TRACK_WiideoMgr_Idle(void* self, unsigned long);
    static long TRACK_WiideoMgr_Fade(void* self, unsigned long);
    void Init(SCR* scr);
};

long RS2_WiideoMgr::_WiideoMgr_Init() {
    OBJ_ControlSet_C(m_obj, 0x8000, 0);
    SCR_TrackCurStop_C();
    OBJ_ControlApplySet_C(m_obj, 0);
    return 2;
}

// NONMATCHING: 99.6% local register allocation differs (loading/saved/flag)
long RS2_WiideoMgr::_WiideoMgr_Idle() {
    long loading;
    long saved;
    long flag;
    if (SCR_i_GetMetaLabel() == 1) {
        goto L5984;
    }
    loading = ((RS2_LoadingManager_libs*)SCR_go_GetNativeObject(
        *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e88)))->RS2_LoadingManager_IsLoadingfinished();
    saved = ((RS2_SaveManager_libs*)SCR_go_GetNativeObject(
        OBJ_MDFGet_C((OBJ*)lbl_1_bss_518, 0, 0)))->SaveManager_SaveFinished();
    if (loading != 0 && saved != 0 && ((long*)m_initVars)[3] == 0 && ((long*)m_initVars)[4] == 0) {
        ((long*)m_initVars)[4] = 1;
        MGM_PushPageFromName_C((char*)lbl_1_rodata_5F50, 0, 0x2d);
    }
    flag = 0;
    if (IO_JoystickButtonPressed_C(0, 0x100) != 0) {
        if (loading != 0 && saved != 0 && ((long*)m_initVars)[3] == 0) {
            flag = 1;
        }
    }
    if (flag == 0) {
        if (K3D_BinkIsRunning_C() != 0) {
            goto RET2;
        }
    }
    WiideoMgr_EndWiideo();
    if (((long*)m_initVars)[7] == 0) {
        goto L59B0;
    }
    MGM_SetVisibility_C(1);
    ((long*)m_initVars)[1] = 3;
    ((RS2_Hud_libs*)SCR_go_GetNativeObject(
        *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_RequestFadeOut();
    ((RS2_Hud_libs*)SCR_go_GetNativeObject(
        *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_RequestFadeIn();
    WOR_UnPauseRender_C(1);
    SCR_SetMetaLabel(1);
L5984:
    if (((RS2_Hud_libs*)SCR_go_GetNativeObject(
            *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_IsFadeInFinished() == 0) {
        return 1;
    }
    SCR_SetMetaLabel(0);
L59B0:
    ((long*)m_initVars)[1] = 0;
    SCR_TrackCurStop_C();
    OBJ_ControlApplySet_C(m_obj, 0);
RET2:
    return 2;
}

long RS2_WiideoMgr::_WiideoMgr_Fade() {
    long m = SCR_i_GetMetaLabel();
    if (m != 2) {
        if (m == 3) {
            goto L_A60;
        }
        SCR_SetMetaLabel(2);
    }
    if (((RS2_Hud_libs*)SCR_go_GetNativeObject(
            *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_IsFadeOutFinished() == 0) {
        return 1;
    }
    SCR_SetMetaLabel(0);
    SCR_SetMetaLabel(3);
    SCR_InitMetaWait(0.2f);
    return 1;
L_A60:
    if (SCR_b_CheckMetaWait() == 0) {
        return 1;
    }
    SCR_SetMetaLabel(0);
    WiideoMgr_DoRunWiideo();
    return 2;
}

long RS2_WiideoMgr::TRACK_WiideoMgr_Init(void* self, unsigned long) {
    return ((RS2_WiideoMgr*)self)->_WiideoMgr_Init();
}
long RS2_WiideoMgr::TRACK_WiideoMgr_Idle(void* self, unsigned long) {
    return ((RS2_WiideoMgr*)self)->_WiideoMgr_Idle();
}
long RS2_WiideoMgr::TRACK_WiideoMgr_Fade(void* self, unsigned long) {
    return ((RS2_WiideoMgr*)self)->_WiideoMgr_Fade();
}

RS2_WiideoMgr::RS2_WiideoMgr(SCR* scr) : RS2_WiideoMgr_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_WiideoMgr::~RS2_WiideoMgr() {}

RS2_WiideoMgr* RS2_WiideoMgr::Create(SCR* scr) { return new RS2_WiideoMgr(scr); }

void RS2_WiideoMgr::StaticInit() {
    RS2_WiideoMgr_libs::StaticInit();
    lbl_1_bss_518 = LOA_pt_KeySearchRealAddress(0x4d317880, 0);
}

void RS2_WiideoMgr::Init(SCR* scr) {}
