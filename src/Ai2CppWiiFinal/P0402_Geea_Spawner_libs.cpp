#include "ai2cpp/interfaces.h"

void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);
struct SCR_tt_Function_;
void SCR_TrackCurChangeNow_C(SCR_tt_Function_* fn);
void* SCR_go_GetNativeObject(SCR* scr);
void* SCR_go_GetUniverseInit();
OBJ* OBJ_MDFGet_C(OBJ* o, long a, long b);
void OBJ_ControlApplySet_C(OBJ* o, long a);

extern void* lbl_1_bss_FE4;
extern void* lbl_1_bss_FE0;
object lbl_1_bss_FE8;  // constructed by this unit's static initializer (fn_1_267F80)
#define lbl_1_bss_FE8 (*(void**)&lbl_1_bss_FE8)
extern void* lbl_1_bss_FF0;
extern SCR_tt_Function_* lbl_1_bss_FF4;

class Geea_Manager_libs {
public:
    void Geea_Manager_Function_TNFS_SetNbTicket(long v);
    void Geea_Manager_Function_TNFS_SetTimeToWaitBtShoot(float v);
    long GeeaManager_ShouldKeepInteraction();
};

class RS2_Pawn_Player_libs {
public:
    void PawnPlr_SetKeepInteractionMode(long v);
};

class Geea_Spawner_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    long m_sndInit;      // 0x14 result of Geea_Spawner_Functions_Sounds_Init
    long m_funcInit;     // 0x18 result of Geea_Spawner_Functions_Init
    long m_publicInit;   // 0x1C result of Geea_Spawner_Public_Init
    long m_callbackInit; // 0x20 result of Geea_Spawner_Callback_Init
    // own part ends at 0x24 (virtual Root starts there in a standalone object)
    Geea_Spawner_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~Geea_Spawner_libs();
    void GEEA_Spawner_Functions_Sound_OnBeginWaitingBeforeASpawn();
    void GEEA_Spawner_Functions_Sound_OnBeginWaitingBeforeFirstSpawn();
    void GEEA_Spawner_Functions_Sound_OnEndWaitingBeforeASpawn();
    void GEEA_Spawner_Functions_Sound_SafePlaySound(long, long);
    void GEEA_Spawner_Functions_Sound_SafeStopSound(long, long);
    void GEEA_Spawner_Functions_StopSound_OnEndWaitingBeforeASpawn();
    long GEEA_Spawner_GetDefaultZDENum();
    object GEEA_Spawner_GetFloorReference();
    long GEEA_Spawner_GetShadowState();
    long GEEA_Spawner_GetZDENum(long);
    long GEEA_Spawner_GetZDEOver(vector);
    long GEEA_Spawner_GetZDE();
    float GEEA_Spawner_HeightBall();
    void GEEA_Spawner_SetHeightBall(float);
    long GEEA_Spawner_UseMultiZDE();
    void Geea_Spawner_Activate(long);
    void Geea_Spawner_AddTimerToGoTimeBeetwenSpawn();
    void Geea_Spawner_AddTimerToGoTimeBeforeSpawn();
    void Geea_Spawner_AddTimerToGo(float);
    long Geea_Spawner_Callback_Init(SCR*);
    static void Geea_Spawner_Callback_StaticInit();
    void Geea_Spawner_Detection_Update();
    float Geea_Spawner_FirstSpawnTps();
    long Geea_Spawner_Functions_Init(SCR*);
    long Geea_Spawner_Functions_Sounds_Init(SCR*);
    static void Geea_Spawner_Functions_Sounds_StaticInit();
    static void Geea_Spawner_Functions_StaticInit();
    long Geea_Spawner_GetNbSpawnedElement();
    vector Geea_Spawner_GetPos();
    vector Geea_Spawner_GetSight();
    long Geea_Spawner_GetSpawnId();
    vector Geea_Spawner_GetSpawnPointPos(object);
    vector Geea_Spawner_GetSpawnPointSight(object);
    object Geea_Spawner_GetSpawnPoint(long);
    object Geea_Spawner_GetSpawnWayPoint(long, long);
    object Geea_Spawner_GetSpawnedElement(long);
    float Geea_Spawner_GetTimerBeforeSpawn();
    void Geea_Spawner_Initialize();
    void Geea_Spawner_KillAllMyMover();
    long Geea_Spawner_OnDestroy(ViD_tt_Stock_&);
    void Geea_Spawner_Pause(long);
    long Geea_Spawner_PlayerHasBeenDetected();
    void Geea_Spawner_PlayerHasBeenSeen();
    long Geea_Spawner_Public_Init(SCR*);
    static void Geea_Spawner_Public_StaticInit();
    void Geea_Spawner_RemoveEntity(object);
    void Geea_Spawner_ReportMoveOnEntity();
    long Geea_Spawner_ShouldPause();
    void Geea_Spawner_SpawnEntity();
    void Geea_Spawner_UnPause();
    void Geea_Spawner_UnactivateAllMyMover();
    void Geea_Spawner_Update();
    long TExec_Geea_Spawner_ActivateWave(ViD_tt_Stock_&);
    long TExec_Geea_Spawner_Activate(ViD_tt_Stock_&);
    long TExec_Geea_Spawner_MakePlayerIsSeen(ViD_tt_Stock_&);
    long TExec_Geea_Spawner_PauseFight(ViD_tt_Stock_&);
    long TExec_Geea_Spawner_UnPauseFight(ViD_tt_Stock_&);
    long TExec_Geea_Spawner_UnactivateAllMyMover(ViD_tt_Stock_&);
    static long TRIGGER_Geea_Spawner_OnDestroy(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Geea_Spawner_ActivateWave(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Geea_Spawner_Activate(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Geea_Spawner_MakePlayerIsSeen(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Geea_Spawner_PauseFight(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Geea_Spawner_UnPauseFight(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Geea_Spawner_UnactivateAllMyMover(void*, ViD_tt_Stock_&);
};

#pragma dont_inline on
void Geea_Spawner_libs::Geea_Spawner_Functions_StaticInit() {
    lbl_1_bss_FE4 = LOA_pt_KeySearchRealAddress(0x0830030c, 0);
    lbl_1_bss_FE0 = LOA_pt_KeySearchRealAddress(0xa9300199, 0);
}
long Geea_Spawner_libs::Geea_Spawner_Functions_Init(SCR* scr) { return 0; }
void Geea_Spawner_libs::Geea_Spawner_Public_StaticInit() {}
long Geea_Spawner_libs::Geea_Spawner_Public_Init(SCR* scr) { return 0; }
#pragma dont_inline off

void Geea_Spawner_libs::Geea_Spawner_Activate(long v) {
    SCR2CPP_Context ctx(m_scr);
    ((long*)m_vars)[0] = 1;
    ((long*)m_vars)[2] = ((long*)m_vars)[2] + v;
    if (((long*)m_vars)[2] < -1) {
        ((long*)m_vars)[2] = -1;
    }
    OBJ_ControlApplySet_C(m_obj, 1);
}

long Geea_Spawner_libs::TExec_Geea_Spawner_Activate(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    Geea_Spawner_Activate(*(long*)&stk);
    OBJ_ControlApplySet_C(m_obj, 1);
    return 0;
}

long Geea_Spawner_libs::TExec_Geea_Spawner_UnactivateAllMyMover(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    Geea_Spawner_UnactivateAllMyMover();
    OBJ_ControlApplySet_C(m_obj, 0);
    return 0;
}

long Geea_Spawner_libs::TExec_Geea_Spawner_ActivateWave(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (((long*)m_vars)[0] == 0) {
        long nb = ((long*)m_vars)[4];
        if (nb >= 0) {
            ((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_FE8, 0, 0)))->Geea_Manager_Function_TNFS_SetNbTicket(nb);
        }
        if (*(float*)((char*)m_vars + 0x14) >= -1.0f) {
            ((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_FE8, 0, 0)))->Geea_Manager_Function_TNFS_SetTimeToWaitBtShoot(*(float*)((char*)m_vars + 0x14));
        }
        if (((long*)m_vars)[1] != 0) {
            ((long*)m_initVars)[0xae8 / 4] = 0;
        }
        if (!(((long*)m_vars)[2] > 0 && ((long*)m_initVars)[0xae8 / 4] >= ((long*)m_vars)[2] && ((long*)m_initVars)[0xae4 / 4] <= 0)) {
            ((long*)m_vars)[0] = 1;
            OBJ_ControlApplySet_C(m_obj, 1);
        }
    }
    return 0;
}

long Geea_Spawner_libs::TExec_Geea_Spawner_MakePlayerIsSeen(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    Geea_Spawner_PlayerHasBeenSeen();
    return 0;
}

long Geea_Spawner_libs::TExec_Geea_Spawner_PauseFight(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (((long*)m_initVars)[0x18 / 4] == 0) {
        Geea_Spawner_Pause(1);
    } else {
        ((long*)m_initVars)[0x18 / 4] = 1;
    }
    return 0;
}

long Geea_Spawner_libs::TExec_Geea_Spawner_UnPauseFight(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (((long*)m_initVars)[0x18 / 4] != 0) {
        if (Geea_Spawner_ShouldPause()) {
            ((long*)m_initVars)[0x18 / 4] = 2;
        } else {
            Geea_Spawner_UnPause();
        }
    }
    return 0;
}

long Geea_Spawner_libs::TRIGGER_TExec_Geea_Spawner_Activate(void* self, ViD_tt_Stock_& stk) {
    return ((Geea_Spawner_libs*)self)->TExec_Geea_Spawner_Activate(stk);
}
long Geea_Spawner_libs::TRIGGER_TExec_Geea_Spawner_UnactivateAllMyMover(void* self, ViD_tt_Stock_& stk) {
    return ((Geea_Spawner_libs*)self)->TExec_Geea_Spawner_UnactivateAllMyMover(stk);
}
long Geea_Spawner_libs::TRIGGER_TExec_Geea_Spawner_ActivateWave(void* self, ViD_tt_Stock_& stk) {
    return ((Geea_Spawner_libs*)self)->TExec_Geea_Spawner_ActivateWave(stk);
}
long Geea_Spawner_libs::TRIGGER_TExec_Geea_Spawner_MakePlayerIsSeen(void* self, ViD_tt_Stock_& stk) {
    return ((Geea_Spawner_libs*)self)->TExec_Geea_Spawner_MakePlayerIsSeen(stk);
}
long Geea_Spawner_libs::TRIGGER_TExec_Geea_Spawner_PauseFight(void* self, ViD_tt_Stock_& stk) {
    return ((Geea_Spawner_libs*)self)->TExec_Geea_Spawner_PauseFight(stk);
}
long Geea_Spawner_libs::TRIGGER_TExec_Geea_Spawner_UnPauseFight(void* self, ViD_tt_Stock_& stk) {
    return ((Geea_Spawner_libs*)self)->TExec_Geea_Spawner_UnPauseFight(stk);
}

#pragma dont_inline on
void Geea_Spawner_libs::Geea_Spawner_Callback_StaticInit() {
    lbl_1_bss_FE8 = LOA_pt_KeySearchRealAddress(0xa9300199, 0);
}
long Geea_Spawner_libs::Geea_Spawner_Callback_Init(SCR* scr) { return 0; }
#pragma dont_inline off

Geea_Spawner_libs::Geea_Spawner_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

Geea_Spawner_libs::~Geea_Spawner_libs() {}

void Geea_Spawner_libs::StaticInit() {
    Geea_Spawner_Functions_Sounds_StaticInit();
    Geea_Spawner_Functions_StaticInit();
    Geea_Spawner_Public_StaticInit();
    Geea_Spawner_Callback_StaticInit();
}

void Geea_Spawner_libs::Init(SCR* scr) {
    m_sndInit = Geea_Spawner_Functions_Sounds_Init(scr);
    m_funcInit = Geea_Spawner_Functions_Init(scr);
    m_publicInit = Geea_Spawner_Public_Init(scr);
    m_callbackInit = Geea_Spawner_Callback_Init(scr);
}
