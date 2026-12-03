#include "ai2cpp/interfaces.h"
#include "ai2cpp/vector_ops.h"

// ---- externs / helper declarations (declared, defined in other files) ----
struct MTH_tt_Curve;
struct SNK;
struct ZDE;
struct ViD_tt_Stock_;

extern long lbl_1_bss_340[];

OBJ* SCR_MainActorGet_C(long);
void* SCR_go_GetNativeObject(SCR*);
void* SCR_go_GetUniverseInit();
long SCR_ObjMe_C();
OBJ* OBJ_MDFGet_C(OBJ*, long, long);
void OBJ_PosGet_C(OBJ*, MTH_tt_Vector3*);
void OBJ_PosSet_C(OBJ*, MTH_tt_Vector3*);
void OBJ_SightGet_C(OBJ*, MTH_tt_Vector3*);
void OBJ_HorizonGet_C(OBJ*, MTH_tt_Vector3*);
void OBJ_RotateAroundLocalAxis_C(OBJ*, MTH_tt_Vector3*, float);
void MTH_VecLocalToGlobal_C(OBJ*, MTH_tt_Vector3*, MTH_tt_Vector3*);
float MTH_VecDotProduct_C(MTH_tt_Vector3*, MTH_tt_Vector3*);
void MTH_VecNormalize_C(MTH_tt_Vector3*, MTH_tt_Vector3*);
float MTH_FloatCurve_C(MTH_tt_Curve*, float);
float MTH_FloatRand_C(float, float);
long MTH_FloatNullToler_C(float, float);
long MTH_FloatNullEpsilon_C(float);
float TIME_GetDT_C();
float SlowMotion_GetRealDT(SCR*, object);
long SCR_IsModel_C(SCR*, unsigned long);
long ZDE_ZdeMdfGetAllOverlaps_C(ZDE*, OBJ**, long, long);
long ZDE_ZdePosOverlap_C(ZDE*, MTH_tt_Vector3*);
void SND_Play_C(SNK*, long, OBJ*, long);
void SCR2CPP_PushContext(SCR_tt_MemoContext_&, SCR*);
void* LOA_pt_KeySearchRealAddress(unsigned long, unsigned long);

class RS2_Mover_libs {
public:
    float Mover_GetDuration(long);
    MTH_tt_Curve* Mover_GetCurve(long);
    void Mover_SetCurve(long, long);
    void Mover_SetDuration(long, float);
    void Mover_SetCurrentKey(long);
    void Mover_Reset();
    void Mover_PlayReverse();
    void Mover_PlayNormal();
};
class RS2_Pawn_Player_libs {
public:
    long PawnPlr_IsCombatModeActive();
    long PawnPlr_GetAttackPower();
    object PawnPlr_GetKatanaObj();
};
class RS2_PlayerController_libs {
public:
    void PC_NotifyNearIngredient(object);
    void PC_UnregisterNearIngredient(object);
    SCR* PC_GetTargettingManager();
    long PC_GetAction();
};
class RS2_InputManager_libs {
public:
    long InputManager_GetSpecialMoveDirection();
};
class RS2_TutorialManager_libs {
public:
    long RS2_TutorialManager_IsDummyTutorialStarted();
};
class Trigger_Gateway_libs {
public:
    long Trigger_IsLoadingInProgress();
};
class RS2_Targetting_Manager_libs {
public:
    object TgtMgr_GetPointedObject();
};
class RS2_Hud_libs {
public:
    void Hud_SetSlashHint(long, long);
};
class RS2_SfxManager_libs {
public:
    void SfxManager_Fx_Fire_AtPosition(object, long, object, vector, vector, vector);
};

// Object built from a raw handle without the default-constructor store.
struct ObjFromHandle : object {
    ObjFromHandle(long h) { m_handle = (void*)h; }
};
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }

// ---- class declarations (generated chain + own members) ----
class RS2_Actor_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    RS2_Actor_libs(SCR* scr);
    virtual ~RS2_Actor_libs();
    virtual long Actor_IsActive();
    virtual long Actor_IsDead();
    virtual float Actor_GetHealth();
    virtual vector Actor_SetHealth(long);
    virtual long Actor_GetAutoDamageFromSlash();
    virtual void Actor_Activate(long);
    virtual void Actor_TakeDamage(S_DamageContext);
    virtual void Actor_DamageContextOut_Reset();
    virtual void Actor_DamageContextOut_SetResult(long);
    virtual long Actor_DamageContextIn_GetResult();
    virtual void Actor_SetGameMatId(long);
    virtual vector Actor_GetPosition();
    virtual vector Actor_GetSpecialMoveStartPos();
    virtual vector Actor_GetLookAtPos();
    virtual vector Actor_GetPointingZoneCenter();
    virtual vector Actor_GetTargettingFeedbackCenter();
    virtual long Actor_CanFeedbackTargetting();
    virtual float Actor_GetSnapDistance();
    virtual float Actor_GetColDistance();
    virtual float Actor_GetAutoLockingRange();
    virtual float Actor_GetPointingZoneRadius();
    virtual float Actor_GetCursorAttractionPower();
    virtual long Actor_IsPlayerDetected();
    virtual float Actor_GetTimeOfDeath();
    virtual float Actor_GetDeathLatency();
    virtual long Actor_GetNumImpactAreas();
    virtual object Actor_GetImpactAreaObject(long);
    virtual object Actor_GetHeadImpactAreaObject();
    virtual long Actor_IsFightingTarget();
    virtual float Actor_GetShootAssistRange();
    virtual long Actor_HasToCheckWall();
    virtual float Actor_GetLastCheckWall();
    virtual void Actor_SetLastCheckWall(float);
};

class RS2_Actor : public RS2_Actor_libs {
public:
    RS2_Actor(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Actor();
};

class RS2_LoadingDoor_libs : public RS2_Actor, public virtual Ingredient_LIB, public virtual Message_LIB, public virtual CheckPoint_LIB {
public:
    RS2_LoadingDoor_libs(SCR* scr);
    virtual ~RS2_LoadingDoor_libs();
    virtual long Actor_GetAutoDamageFromSlash();
    virtual void LoadingDoor_UpdateWaitDLU();
    virtual void LoadingDoor_NotifyGoodHit();
    virtual void LoadingDoor_NotifyWrongHit(long);
    virtual void LoadingDoor_CheckQTEInput();
    virtual void LoadingDoor_CheckPlayerPresence();
    virtual void LoadingDoor_DoComplete();
    virtual void LoadingDoor_DoReset();
    virtual void LoadingDoor_DoErrors();
    virtual long LoadingDoor_IsPlayerLookingAtMe();
    virtual long LibIngredient_IsSnapNeeded();
    virtual long LibIngredient_IsPosLockNeeded();
    virtual long LibIngredient_IsComplete();
    virtual void LibIngredient_MinigameStart();
    virtual void LibIngredient_MinigameStop();
    virtual void LibIngredient_MinigameEnter();
    virtual void LibIngredient_MinigameExit();
    virtual object LibIngredient_GetSnapObj();
    virtual void LibIngredient_Hit();
    virtual long LibIngredient_IsCamSnapNeeded();
    virtual long LibIngredient_IsCamLockNeeded();
    virtual long LibIngredient_IsSlashNeeded();
    virtual long LibIngredient_IsShootNeeded();
    virtual long LibIngredient_IsLiftNeeded();
    virtual long LibIngredient_GetWMPAnimType();
    virtual long LibIngredient_IsNewSnapNeeded();
    virtual long LibIngredient_IsSnapOnExitNeeded();
    virtual vector LibIngredient_GetSnapPos();
    virtual vector LibIngredient_GetSnapSight();
    virtual void LibIngredient_DisplayHint(long, long);
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    // non-virtual members of LoadingDoor_libs used by the BashDoor code (defined elsewhere)
    object LoadingDoor_GetFrontDoor();
    object LoadingDoor_GetBackDoor();
    vector LoadingDoor_GetFrontLookAtpoint();
    vector LoadingDoor_GetBackLookAtpoint();
    void LoadingDoor_LoadDLU();
    void LoadingDoor_PlaySound(long, long);
    void TExec_NotifyDluLoading(ViD_tt_Stock_&);
    void LoadingDoor_DoReset_base();
};

class RS2_LoadingDoor : public RS2_LoadingDoor_libs {
public:
    RS2_LoadingDoor(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_LoadingDoor();
    virtual long _LoadingDoor_Loop();
    virtual long _LoadingDoor_Init_Child();
};

class RS2_BashDoor_libs : public RS2_LoadingDoor {
public:
    char pad_18[0x54];      // own members start at 0x18
    void* m_vars;           // 0x6C
    void* m_initVars;       // 0x70

    RS2_BashDoor_libs(SCR* scr);
    virtual ~RS2_BashDoor_libs();
    virtual void LoadingDoor_UpdateWaitDLU();
    virtual void LoadingDoor_NotifyGoodHit();
    virtual void LoadingDoor_NotifyWrongHit(long);
    virtual void LoadingDoor_CheckQTEInput();
    virtual void LoadingDoor_CheckPlayerPresence();
    virtual void LoadingDoor_DoReset();
    virtual long LoadingDoor_IsPlayerLookingAtMe();
    virtual long LibIngredient_IsSnapNeeded();
    virtual long LibIngredient_IsComplete();
    virtual void LibIngredient_MinigameStart();
    virtual void LibIngredient_MinigameStop();
    virtual void LibIngredient_MinigameEnter();
    virtual void LibIngredient_MinigameExit();
    virtual void LibIngredient_Hit();
    virtual long LibIngredient_IsCamSnapNeeded();
    virtual long LibIngredient_IsCamLockNeeded();
    virtual long LibIngredient_IsSlashNeeded();
    virtual long LibIngredient_IsShootNeeded();
    virtual long LibIngredient_IsNewSnapNeeded();
    virtual long LibIngredient_IsSnapOnExitNeeded();
    virtual vector LibIngredient_GetSnapPos();
    virtual vector LibIngredient_GetSnapSight();
    virtual long LibIngredient_IsManualSnapAllowed();
    virtual long LibIngredient_GetSide();

    // non-virtual BashDoor methods
    long BashDoor_UpdatePlayerLocation();
    void BashDoor_GetFrontKeyDoor(object&, object&);
    void BashDoor_GetBackKeyDoor(object&, object&);
    long BashDoor_ShakeFrontDoor();
    void BashDoor_PlayFinalTransition();
    void BashDoor_UpdateDoor();
    void BashDoor_OpenInstantenously();
    void BashDoor_OpenFast();
    void BashDoor_ManageDoorTimer();
    long BashDoor_GetContextDirection();
    long BashDoor_GetDirection(long);
    static long BashDoor_Base_StaticInit();
    long BashDoor_Base_Init(SCR*);
    long BashDoor_NotifyDluLoading(ViD_tt_Stock_&);
    long TExec_BashDoor_TriggerClose(ViD_tt_Stock_&);
    long TExec_BashDoor_TriggerOpen(ViD_tt_Stock_&);
    static long TRIGGER_BashDoor_NotifyDluLoading(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_BashDoor_TriggerClose(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_BashDoor_TriggerOpen(void*, ViD_tt_Stock_&);
    static void BashDoor_Callbacks_StaticInit();
    long BashDoor_Callbacks_Init(SCR*);
    void LoadingDoor_NotifyWrongHit_dummy();
    long LoadingDoor_CheckPlayerPresence_dummy();
    bool LoadingDoor_GetKeyDummy();
    void BashDoor_Dummy();
    void LoadingDoor_CheckQTEInput_dummy();
};

#define BDV_L(o) (*(long*)((char*)m_vars + (o)))
#define BDV_F(o) (*(float*)((char*)m_vars + (o)))
#define BDV_P(o) (*(void**)((char*)m_vars + (o)))

// ---------------------------------------------------------------------------
long RS2_BashDoor_libs::BashDoor_UpdatePlayerLocation() {
    SCR2CPP_Context ctx(m_scr);
    vector cur;
    vector prev;
    OBJ_PosGet_C(SCR_MainActorGet_C(0), &cur);
    OBJ_PosGet_C(m_obj, &prev);
    prev.z = cur.z;
    vector d(cur.x - prev.x, cur.y - prev.y, cur.z - cur.z);
    if (BDV_L(0x100) != 0) {
        return 0;
    }
    vector sight;
    OBJ_SightGet_C(m_obj, &sight);
    float dot = MTH_VecDotProduct_C(&d, &sight);
    if (dot > 0.0f) {
        if (BDV_L(0xb0) == 1) return 0;
        BDV_L(0xb0) = 1;
        return 1;
    }
    if (BDV_L(0xb0) == -1) return 0;
    BDV_L(0xb0) = -1;
    return 1;
}

void RS2_BashDoor_libs::BashDoor_GetFrontKeyDoor(object& a, object& b) {
    SCR2CPP_Context ctx(m_scr);
    if (BDV_L(0xb0) == 1) {
        *(long*)&a = BDV_L(0x2c);
        *(long*)&b = BDV_L(0x30);
    } else {
        *(long*)&a = BDV_L(0x3c);
        *(long*)&b = BDV_L(0x40);
    }
}

void RS2_BashDoor_libs::BashDoor_GetBackKeyDoor(object& a, object& b) {
    SCR2CPP_Context ctx(m_scr);
    if (BDV_L(0xb0) == 1) {
        *(long*)&a = BDV_L(0x3c);
        *(long*)&b = BDV_L(0x40);
    } else {
        *(long*)&a = BDV_L(0x2c);
        *(long*)&b = BDV_L(0x30);
    }
}

long RS2_BashDoor_libs::BashDoor_ShakeFrontDoor() {
    SCR2CPP_Context ctx(m_scr);
    if (BDV_L(0x168) == 0) {
        return 0;
    }
    float t = MTH_FloatCurve_C((MTH_tt_Curve*)BDV_P(0x17c), BDV_F(0x178));
    vector up(0.0f, 1.0f, 0.0f);
    vector out;
    MTH_VecLocalToGlobal_C((OBJ*)*(void**)((char*)m_initVars + 0x960), &up, &out);
    out *= t;
    float r = MTH_FloatRand_C(1.0f, 1.5f);
    t = r * t;
    vector axis(0.0f, 1.0f, 0.0f);
    OBJ_RotateAroundLocalAxis_C((OBJ*)*(void**)((char*)m_initVars + 0x960), &axis, t);
    (void)out;
    float dt = SlowMotion_GetRealDT(m_scr, ObjFromHandle((long)m_obj));
    BDV_F(0x178) = BDV_F(0x178) + dt / 0.5f;
    if (BDV_F(0x178) >= 1.0f) {
        return 1;
    }
    BDV_F(0x178) = 0.0f;
    return 0;
}

void RS2_BashDoor_libs::BashDoor_PlayFinalTransition() {
    SCR2CPP_Context ctx(m_scr);
    DoComplete_dummy:
    ;
}
