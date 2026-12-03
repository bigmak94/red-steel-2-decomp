#include "ai2cpp/interfaces.h"

void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);
struct SCR_tt_Function_;
void SCR_TrackCurChangeNow_C(SCR_tt_Function_* fn);

extern void* lbl_1_bss_FE4;
extern void* lbl_1_bss_FE0;
extern void* lbl_1_bss_FE8;
object lbl_1_bss_FF0;  // constructed by this unit's static initializer (fn_1_2683A0)
#define lbl_1_bss_FF0 (*(void**)&lbl_1_bss_FF0)
extern SCR_tt_Function_* lbl_1_bss_FF4;

class Geea_Spawner_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    long m_sndInit;      // 0x14
    long m_funcInit;     // 0x18
    long m_publicInit;   // 0x1C
    long m_callbackInit; // 0x20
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

class Geea_Manager_libs {
public:
    long GeeaManager_ShouldKeepInteraction();
};

class RS2_Pawn_Player_libs {
public:
    void PawnPlr_SetKeepInteractionMode(long v);
};

void* SCR_go_GetNativeObject(SCR* scr);
void* SCR_go_GetUniverseInit();
OBJ* OBJ_MDFGet_C(OBJ* o, long a, long b);
void OBJ_ControlApplySet_C(OBJ* o, long a);

class Geea_Spawner : public Geea_Spawner_libs {
public:
    void* m_vars;   // 0x24
    void* m_initVars;   // 0x28
    void* m_staticVars;   // 0x2C
    Geea_Spawner(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~Geea_Spawner();
    static Geea_Spawner* Create(SCR*);
    static long TRACK_Geea_Spawner_Track_Init(void*, unsigned long);
    static long TRACK_Geea_Spawner_Track_Loop(void*, unsigned long);
    long _Geea_Spawner_Track_Init();
    long _Geea_Spawner_Track_Loop();
};

long Geea_Spawner::_Geea_Spawner_Track_Init() {
    Geea_Spawner_Initialize();
    SCR_TrackCurChangeNow_C(lbl_1_bss_FF4);
    return 5;
}

long Geea_Spawner::_Geea_Spawner_Track_Loop() {
    if (((long*)m_vars)[0] != 0) {
        Geea_Spawner_Update();
    } else {
        long keep = ((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_FF0, 0, 0)))->GeeaManager_ShouldKeepInteraction();
        ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_SetKeepInteractionMode(keep);
        OBJ_ControlApplySet_C(m_obj, 0);
    }
    return 2;
}

long Geea_Spawner::TRACK_Geea_Spawner_Track_Init(void* self, unsigned long) {
    return ((Geea_Spawner*)self)->_Geea_Spawner_Track_Init();
}

long Geea_Spawner::TRACK_Geea_Spawner_Track_Loop(void* self, unsigned long) {
    return ((Geea_Spawner*)self)->_Geea_Spawner_Track_Loop();
}

Geea_Spawner::Geea_Spawner(SCR* scr) : Geea_Spawner_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

Geea_Spawner::~Geea_Spawner() {}

Geea_Spawner* Geea_Spawner::Create(SCR* scr) {
    return new Geea_Spawner(scr);
}

void Geea_Spawner::StaticInit() {
    Geea_Spawner_libs::StaticInit();
    lbl_1_bss_FF4 = (SCR_tt_Function_*)LOA_pt_KeySearchRealAddress(0xa9300073, 0);
    lbl_1_bss_FF0 = LOA_pt_KeySearchRealAddress(0xa9300199, 0);
}

void Geea_Spawner::Init(SCR* scr) {}

#pragma push
#pragma warning off (10184)
Damage_LIB* Geea_Spawner::Cast_Damage_LIB() {}
CheckPoint_LIB* Geea_Spawner::Cast_CheckPoint_LIB() {}
Message_LIB* Geea_Spawner::Cast_Message_LIB() {}
Ingredient_LIB* Geea_Spawner::Cast_Ingredient_LIB() {}
Quest_LIB* Geea_Spawner::Cast_Quest_LIB() {}
#pragma pop
