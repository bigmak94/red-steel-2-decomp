#include "ai2cpp/interfaces.h"

// ---- chain (tools/classgen.py RS2_BashDoor) ----
class RS2_Actor_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    char padAL[0x30 - 0xC];   // own non-virtual part is 0x30 bytes (DISCOVERIES)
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
    // members: (unknown) - own fields go here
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
    // members: (unknown) - own fields go here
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
};

class RS2_LoadingDoor : public RS2_LoadingDoor_libs {
public:
    // members: (unknown) - own fields go here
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
    char padBL[0x88 - 0x3C];   // RS2_BashDoor_libs own fields (layout guess, ends where RS2_BashDoor's fields start)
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
    static void StaticInit();
};

// Blocks of the model's own vars: m_vars/m_initVars/m_staticVars at 0x88/0x8C/0x90.
#define BV(T, off) (*(T*)((char*)m_vars + (off)))

class RS2_BashDoor : public RS2_BashDoor_libs {
public:
    void* m_vars;        // 0x88
    void* m_initVars;    // 0x8C
    void* m_staticVars;  // 0x90
    RS2_BashDoor(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_BashDoor();
    virtual long _LoadingDoor_Loop();
    virtual long _LoadingDoor_Init_Child();
    long _BashDoor_Loop();
    long _BashDoor_Init();
    static RS2_BashDoor* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    static long TRACK_BashDoor_Loop(void* self, unsigned long);
    static long TRACK_BashDoor_Init(void* self, unsigned long);
    static long TRACK_LoadingDoor_Loop(void* self, unsigned long);
    static long TRACK_LoadingDoor_Init_Child(void* self, unsigned long);
};

// ---- externs ----
struct SCR_tt_Function_;
extern SCR_tt_Function_* lbl_1_bss_350;
extern SCR_tt_Function_* lbl_1_bss_354;
void* LOA_pt_KeySearchRealAddress(unsigned long, unsigned long);
void SCR_TrackCurChange_C(SCR_tt_Function_* fn);
void OBJ_PosGet_C(OBJ* obj, MTH_tt_Vector3* out);
float MTH_VecDistance_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
OBJ* OBJ_MDFGet_C(OBJ* obj, long a, long b);
long SCR_i_GetMetaLabel();
void SCR_SetMetaLabel(long);
void Debug_Assert(SCR* scr, object o, long c, char* msg);
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
float TIME_GetDT_C();

// ---- RS2_BashDoor ----

// __ct__12RS2_BashDoorFP3SCR
RS2_BashDoor::RS2_BashDoor(SCR* scr) : RS2_BashDoor_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__12RS2_BashDoorFv
RS2_BashDoor::~RS2_BashDoor() {}

// Create__12RS2_BashDoorFP3SCR
RS2_BashDoor* RS2_BashDoor::Create(SCR* scr) { return new RS2_BashDoor(scr); }

// StaticInit__12RS2_BashDoorFv
void RS2_BashDoor::StaticInit() {
    RS2_BashDoor_libs::StaticInit();
    lbl_1_bss_354 = (SCR_tt_Function_*)LOA_pt_KeySearchRealAddress(0x0E304C3B, 0);
    lbl_1_bss_350 = (SCR_tt_Function_*)LOA_pt_KeySearchRealAddress(0x1A303A14, 0);
}

// Init__12RS2_BashDoorFP3SCR
void RS2_BashDoor::Init(SCR* scr) {}

// Cast_Quest_LIB__12RS2_BashDoorFv
Quest_LIB* RS2_BashDoor::Cast_Quest_LIB() {}

// Cast_Ingredient_LIB__12RS2_BashDoorFv
Ingredient_LIB* RS2_BashDoor::Cast_Ingredient_LIB() { return this; }

// Cast_Message_LIB__12RS2_BashDoorFv
Message_LIB* RS2_BashDoor::Cast_Message_LIB() { return this; }

// Cast_CheckPoint_LIB__12RS2_BashDoorFv
CheckPoint_LIB* RS2_BashDoor::Cast_CheckPoint_LIB() { return this; }

// Cast_Damage_LIB__12RS2_BashDoorFv
Damage_LIB* RS2_BashDoor::Cast_Damage_LIB() { return this; }

// TRACK_BashDoor_Loop__12RS2_BashDoorFPvUl
long RS2_BashDoor::TRACK_BashDoor_Loop(void* self, unsigned long) {
    return ((RS2_BashDoor*)self)->_BashDoor_Loop();
}

// TRACK_BashDoor_Init__12RS2_BashDoorFPvUl
long RS2_BashDoor::TRACK_BashDoor_Init(void* self, unsigned long) {
    return ((RS2_BashDoor*)self)->_BashDoor_Init();
}

// TRACK_LoadingDoor_Loop__12RS2_BashDoorFPvUl
long RS2_BashDoor::TRACK_LoadingDoor_Loop(void* self, unsigned long a) {
    if (a) return ((RS2_BashDoor*)self)->_LoadingDoor_Loop();
    return ((RS2_BashDoor*)self)->RS2_BashDoor::_LoadingDoor_Loop();
}

// TRACK_LoadingDoor_Init_Child__12RS2_BashDoorFPvUl
long RS2_BashDoor::TRACK_LoadingDoor_Init_Child(void* self, unsigned long a) {
    if (a) return ((RS2_BashDoor*)self)->_LoadingDoor_Init_Child();
    return ((RS2_BashDoor*)self)->RS2_BashDoor::_LoadingDoor_Init_Child();
}

// _BashDoor_Loop__12RS2_BashDoorFv   (2268 bytes, not attempted yet)
long RS2_BashDoor::_BashDoor_Loop() { return 0; }

class RS2_PlayerController_libs {
public:
    void* PC_GetCamera();
    void* PC_GetInput();
};
struct MDF;
OBJ* MDF_OwnerGet_C(MDF* mdf);
void OBJ_PosSet_C(OBJ* obj, MTH_tt_Vector3* pos);
void ViD_SectoSetPortalOpen_C(unsigned long, long);
void SCR_SetMetaLabel(long);

// _BashDoor_Init__12RS2_BashDoorFv
long RS2_BashDoor::_BashDoor_Init() {
    if (SCR_i_GetMetaLabel() != 1) {
        BV(OBJ*, 0x68) = OBJ_MDFGet_C(m_obj, 0x13, 0);
        Debug_Assert(m_scr, *(object*)&m_obj, BV(long, 0x68) != 0, "Bash door : Need a Zde");
        BV(OBJ*, 0x64) = OBJ_MDFGet_C(m_obj, 0x16, 0);
        if (BV(long, 0xE0)) {
            BV(float, 0xF8) = BV(float, 0xE4);
        }
        SCR_SetMetaLabel(1);
    }
    long cnt = 0;
    goto L98C;
L918:
    if (cnt++ == 0) goto L980;
    return 1;
L930:
    if (BV(long, 0x6C) && BV(long, 0x74)) {
        SCR_SetMetaLabel(0);
        goto L98C;
    }
    BV(long, 0x6C) = *(long*)((char*)SCR_go_GetUniverseInit() + 0x13E6C);
    BV(long, 0x74) = *(long*)((char*)SCR_go_GetUniverseInit() + 0x13E70);
L980:
    if (cnt-- != 0) goto L930;
L98C:
    if (SCR_i_GetMetaLabel() != 0) goto L918;
    BV(void*, 0x78) = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(BV(SCR*, 0x74)))->PC_GetCamera();
    BV(OBJ*, 0x70) = OBJ_MDFGet_C(MDF_OwnerGet_C(BV(MDF*, 0x6C)), 0x15, 0);
    BV(void*, 0x7C) = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(BV(SCR*, 0x74)))->PC_GetInput();
    BV(long, 0x58) = 0;
    MTH_tt_Vector3 v18;
    MTH_tt_Vector3 vc;
    OBJ_PosGet_C(BV(OBJ*, 0x30), &vc);
    OBJ_PosGet_C(BV(OBJ*, 0x2C), &v18);
    float d = MTH_VecDistance_C(&v18, &vc);
    BV(float, 0x84) = d;
    BV(float, 0x110) = BV(float, 0x84) / 3.0f;
    BV(float, 0x114) = BV(float, 0x84);
    BV(vector, 0x8C) = BV(vector, 0xC);
    BV(vector, 0x98) = BV(vector, 0x18);
    ViD_SectoSetPortalOpen_C(*(unsigned long*)((char*)m_initVars + 0x940), 0);
    SCR_TrackCurChange_C(lbl_1_bss_354);
    return 2;
}

// _LoadingDoor_Loop__12RS2_BashDoorFv   (3588 bytes, not attempted yet)
long RS2_BashDoor::_LoadingDoor_Loop() { return 0; }

// _LoadingDoor_Init_Child__12RS2_BashDoorFv
long RS2_BashDoor::_LoadingDoor_Init_Child() {
    if (BV(long, 0xE0)) {
        BV(float, 0xF8) = BV(float, 0xE4);
    }
    BV(long, 0x50) = 0;
    MTH_tt_Vector3 b, a;
    OBJ_PosGet_C(BV(OBJ*, 0x30), &a);
    OBJ_PosGet_C(BV(OBJ*, 0x2C), &b);
    float d = MTH_VecDistance_C(&b, &a);
    BV(float, 0x84) = d;
    BV(float, 0x110) = BV(float, 0x84) / 3.0f;
    BV(float, 0x114) = BV(float, 0x84);
    SCR_TrackCurChange_C(lbl_1_bss_350);
    return 2;
}
