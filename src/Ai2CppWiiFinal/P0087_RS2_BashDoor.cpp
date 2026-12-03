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
    void LoadingDoor_StopSound(long, long);
    void LoadingDoor_PlaySound(long, long);
    long LoadingDoor_SaveFinished();
    void LoadingDoor_LoadDLU();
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
    void BashDoor_ManageDoorTimer();
    long BashDoor_ShakeFrontDoor();
    void BashDoor_OpenInstantenously();
};

// Blocks of the model's own vars: m_vars/m_initVars/m_staticVars at 0x88/0x8C/0x90.
#define BV(T, off) (*(T*)((char*)m_vars + (off)))
#define IV(T, off) (*(T*)((char*)m_initVars + (off)))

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


class RS2_Mover_libs {
public:
    long Mover_IsOnFirstKey();
    long Mover_IsOnLastKey();
    void Mover_SetCurve(long, long);
    void Mover_SetDuration(long, float);
    void Mover_PlayNormal();
};
class RS2_SfxManager_libs {
public:
    long SfxManager_Fx_Launch(object, long, object, long, object, vector, vector, vector, vector, long, float, float, long);
    void SfxManager_Fx_SetId_StopThenFree(object, long);
};
void ViD_SectoSetPortalOpen_C(unsigned long, long);
void OBJ_PosSet_C(OBJ* obj, MTH_tt_Vector3* pos);
class RS2_Pawn_Player_libs {
public:
    long PawnPlr_CurHasSignal(long);
};
float TIME_Get_C();
long TIME_Elapsed_C(float, float);
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
float SlowMotion_GetRealDT(SCR* scr, object o);
long SCR_ObjMe_C();
void OBJ_SightGet_C(OBJ* obj, MTH_tt_Vector3* out);

class RS2_PlayerController_libs {
public:
    void* PC_GetCamera();
    void* PC_GetInput();
};
struct MDF;
OBJ* MDF_OwnerGet_C(MDF* mdf);
void SCR_SetMetaLabel(long);

// ---- RS2_BashDoor ----

// NONMATCHING: 98.9% vector temporaries of the SfxManager_Fx_Launch call are laid out at different stack slots
// _BashDoor_Loop__12RS2_BashDoorFv
long RS2_BashDoor::_BashDoor_Loop() {
    if (BV(long, 0x00) == 0) goto L834;
    if (BV(long, 0xA4) != 0) {
        float dt = TIME_GetDT_C();
        BV(float, 0xA8) = BV(float, 0xA8) - dt;
        if (BV(float, 0xA8) < 0.0f) {
            ViD_SectoSetPortalOpen_C(IV(unsigned long, 0x940), 0);
            BV(long, 0xA4) = 0;
            LoadingDoor_StopSound(0, BV(long, 0xCC));
        }
        if (((RS2_Mover_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(IV(OBJ*, 0x964), 0, 0)))->Mover_IsOnFirstKey() != 0) {
            LoadingDoor_StopSound(0, BV(long, 0xCC));
        }
    }
    if (static_cast<Ingredient_LIB*>(this)->LibIngredient_IsMinigameExited() != 0) {
        if (LibIngredient_IsComplete() == 0) {
            LoadingDoor_CheckPlayerPresence();
        }
    }
    if (BV(long, 0x54) != 0) {
        float rdt = SlowMotion_GetRealDT(m_scr, *(object*)&m_obj);
        BV(float, 0x164) = BV(float, 0x164) - rdt;
    }
    if (BV(long, 0x50) == 0) goto L0F0;
    if (BV(long, 0x50) == 1) goto L1C8;
    goto L848;

L0F0:
    BashDoor_ManageDoorTimer();
    if (BV(long, 0xAC) != 0) {
        if (LibIngredient_IsComplete() == 0) {
            if (BV(long, 0x10C) == 0) goto L848;
            if (((RS2_Mover_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(IV(OBJ*, 0x960), 0, 0)))->Mover_IsOnLastKey() == 0) goto L848;
            BV(long, 0x10C) = 0;
            if (BV(long, 0x168) == 0) goto L188;
            LoadingDoor_StopSound(1, BV(long, 0xBC));
            goto L848;
        }
    }
    goto L19C;
L188:
    LoadingDoor_StopSound(1, BV(long, 0xB8));
    goto L848;
L19C:
    if (LibIngredient_IsComplete() == 0) goto L848;
    BV(long, 0x50) = 1;
    goto L848;

L1C8:
    if (((RS2_Mover_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(IV(OBJ*, 0x960), 0, 0)))->Mover_IsOnLastKey() == 0) goto L458;
    if (BV(long, 0x88) != 0) goto L458;
    if (BV(long, 0x160) != 0) goto L458;
    {
        MTH_tt_Vector3 vf0;
        OBJ_PosGet_C(IV(OBJ*, 0x960), &vf0);
        BV(vector, 0x16C) = *(vector*)&vf0;
    }
    if (BashDoor_ShakeFrontDoor() != 0) goto L848;
    LoadingDoor_StopSound(1, BV(long, 0xBC));
    OBJ_PosSet_C(IV(OBJ*, 0x968), (MTH_tt_Vector3*)((char*)m_vars + 0x124));
    OBJ_PosSet_C(IV(OBJ*, 0x96C), (MTH_tt_Vector3*)((char*)m_vars + 0x118));
    OBJ_PosSet_C(IV(OBJ*, 0x970), (MTH_tt_Vector3*)((char*)m_vars + 0x13C));
    OBJ_PosSet_C(IV(OBJ*, 0x974), (MTH_tt_Vector3*)((char*)m_vars + 0x130));
    BV(long, 0x88) = 1;
    BV(long, 0x158) = 0;
    BV(float, 0x80) = 0.0f;
    BV(vector, 0xC) = BV(vector, 0x8C);
    BV(vector, 0x18) = BV(vector, 0x98);
    BV(float, 0xF8) = BV(float, 0xDC);
    if (BV(long, 0xB4) == 0) {
        if (BV(long, 0x5C) == 0) goto L848;
    }
L30C:
    {
        vector vs1;
        long fx = ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13E90)))->SfxManager_Fx_Launch(
            ObjFromHandle(SCR_ObjMe_C()), 0x50003, object(), -1, *(object*)((char*)m_initVars + 0x964),
            vector(0.0f, 0.0f, 0.0f), (OBJ_SightGet_C(IV(OBJ*, 0x964), (MTH_tt_Vector3*)&vs1), vs1), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.05f, 1.4f),
            0, 0.0f, 1.0f, 0);
        BV(long, 0x180) = fx;
        LoadingDoor_PlaySound(0, BV(long, 0xC8));
    }
    goto L848;

L458:
    if (BV(long, 0x88) == 0) goto L7AC;
    if (BV(long, 0xB4) != 0) goto L480;
    if (BV(long, 0x5C) != 0) goto L480;
    goto L498;
L480:
    LoadingDoor_UpdateWaitDLU();
    goto L848;
L498:
    if (BV(long, 0x180) == -1) goto L4EC;
    {
        ObjFromHandle o28(SCR_ObjMe_C());
        ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13E90)))->SfxManager_Fx_SetId_StopThenFree(o28, BV(long, 0x180));
    }
    BV(long, 0x180) = -1;
    LoadingDoor_StopSound(0, BV(long, 0xC8));
L4EC:
    LoadingDoor_DoComplete();
    {
        OBJ* r29 = OBJ_MDFGet_C(IV(OBJ*, 0x964), 0, 0);
        if (BV(long, 0x158) != 0) goto L73C;
        ((RS2_Mover_libs*)SCR_go_GetNativeObject((SCR*)r29))->Mover_SetCurve(1, 4);
        ((RS2_Mover_libs*)SCR_go_GetNativeObject((SCR*)r29))->Mover_SetDuration(1, 5.0f);
        ((RS2_Mover_libs*)SCR_go_GetNativeObject((SCR*)r29))->Mover_PlayNormal();
    }
    LoadingDoor_PlaySound(0, BV(long, 0xC4));
    BV(long, 0x158) = 1;
    {
        vector vx(1.5f, 0.05f, 1.45f);
        if (BV(long, 0xB0) == 1) {
            if (BV(long, 0xE8) == 2) {
                if (BV(long, 0xEC) == 0) goto L5D8;
            }
            if (BV(long, 0xE8) != 1) goto L5EC;
            if (BV(long, 0xEC) == 0) goto L5EC;
        }
    L5D8:
        vx.x = vx.x * -1.0f;
    L5EC:
        if (BV(long, 0xB0) != -1) goto L61C;
        if (BV(long, 0xE8) != 2) goto L61C;
        vx.x = vx.x * -1.0f;
    L61C:
        ;
    {
        vector vs2;
        ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13E90)))->SfxManager_Fx_Launch(
            ObjFromHandle(SCR_ObjMe_C()), 0x50004, object(), -1, *(object*)((char*)m_initVars + 0x964),
            vector(0.0f, 0.0f, 0.0f), (OBJ_SightGet_C(IV(OBJ*, 0x964), (MTH_tt_Vector3*)&vs2), vs2), vector(0.0f, 0.0f, 0.0f), vx,
            1, 0.0f, 1.0f, 0);
    }
    }
    goto L848;

L73C:
    if (((RS2_Mover_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(IV(OBJ*, 0x964), 0, 0)))->Mover_IsOnLastKey() == 0) goto L848;
    BV(long, 0x160) = 1;
    BV(long, 0x88) = 0;
    BV(long, 0x158) = 0;
    {
        ObjFromHandle o18(SCR_ObjMe_C());
        ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13E90)))->SfxManager_Fx_SetId_StopThenFree(o18, BV(long, 0x184));
    }
    LoadingDoor_StopSound(0, BV(long, 0xC4));
    goto L848;

L7AC:
    if (BV(long, 0x160) == 0) goto L848;
    {
        float dt = TIME_GetDT_C();
        BV(float, 0xF8) = BV(float, 0xF8) - dt;
        if (BV(float, 0xF8) <= 0.0f) goto L848;
    }
    LoadingDoor_DoReset();
    BV(long, 0xA4) = 1;
    LoadingDoor_PlaySound(0, BV(long, 0xCC));
    BV(long, 0x160) = 0;
    BV(long, 0x50) = 0;
    goto L848;

L834:
    if (BV(long, 0x104) != 0) {
        BV(long, 0x104) = 0;
    }
L848:
    return 2;
}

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

// NONMATCHING: 91.6% stack slots of the vector temporaries and the SCR2CPP_Context local differ
// _LoadingDoor_Loop__12RS2_BashDoorFv
long RS2_BashDoor::_LoadingDoor_Loop() {
    OBJ* gr29 = 0;
    if (BV(long, 0x18C) == 0) goto AE8;
    if (BV(long, 0xD4) == 0) goto ADC;
    BashDoor_OpenInstantenously();
ADC:
    BV(long, 0x18C) = 0;
AE8:
    if (BV(long, 0x00) == 0) goto L1878;
    if (BV(long, 0xA4) == 0) goto B98;
    {
        float dt = TIME_GetDT_C();
        BV(float, 0xA8) = BV(float, 0xA8) - dt;
        if (!(BV(float, 0xA8) < 0.0f)) goto B60;
        ViD_SectoSetPortalOpen_C(IV(unsigned long, 0x940), 0);
        BV(long, 0xA4) = 0;
        LoadingDoor_StopSound(0, BV(long, 0xCC));
    }
B60:
    if (((RS2_Mover_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(IV(OBJ*, 0x964), 0, 0)))->Mover_IsOnFirstKey() == 0) goto B98;
    LoadingDoor_StopSound(0, BV(long, 0xCC));
B98:
    if (static_cast<Ingredient_LIB*>(this)->LibIngredient_IsMinigameExited() == 0) goto BF4;
    if (LibIngredient_IsComplete() != 0) goto BF4;
    if (BV(long, 0x50) == 5) goto BF4;
    LoadingDoor_CheckPlayerPresence();
BF4:
    if (BV(long, 0x54) == 0) goto C2C;
    {
        float rdt = SlowMotion_GetRealDT(m_scr, *(object*)&m_obj);
        BV(float, 0x164) = BV(float, 0x164) - rdt;
    }
C2C:
    if (BV(long, 0x50) == 0) goto C50;
    if (BV(long, 0x50) == 1) goto E44;
    if (BV(long, 0x50) == 5) goto L14DC;
    goto L1878R;

C50:
    BashDoor_ManageDoorTimer();
    if (BV(long, 0xAC) == 0) goto DF0;
    if (LibIngredient_IsComplete() != 0) goto DF0;
    if (((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)BV(void*, 0x6C)))->PawnPlr_CurHasSignal(0x118) == 0) goto CB4;
    LibIngredient_Hit();
CB4:
    if (BV(long, 0x10C) == 0) goto D8C;
    if (((RS2_Mover_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(IV(OBJ*, 0x960), 0, 0)))->Mover_IsOnLastKey() == 0) goto D8C;
    if (0.0f != BV(float, 0x188)) goto D20;
    if (LoadingDoor_SaveFinished() == 0) goto D20;
    BV(float, 0x188) = TIME_Get_C();
    goto D8C;
D20:
    if (TIME_Elapsed_C(BV(float, 0x188), 0.1f) == 0) goto D8C;
    BV(float, 0x188) = 0.0f;
    BV(long, 0x10C) = 0;
    if (BV(long, 0x168) == 0) goto D7C;
    LoadingDoor_StopSound(1, BV(long, 0xBC));
    goto D8C;
D7C:
    LoadingDoor_StopSound(1, BV(long, 0xB8));
D8C:
    if (IV(long, 0x944) != 0) goto L1878R;
    {
        Ingredient_LIB* ing = this;
        long r29v;
        {
            SCR2CPP_Context ctx(ing->m_scr);
            r29v = *(long*)(ing->m_ingrUnk8);
        }
        if (r29v == 0) goto L1878R;
    }
    if (LoadingDoor_SaveFinished() == 0) goto L1878R;
    LoadingDoor_LoadDLU();
    goto L1878R;
DF0:
    if (LibIngredient_IsComplete() == 0) goto L1878R;
    if (LoadingDoor_SaveFinished() == 0) goto L1878R;
    if (IV(long, 0x944) == 0) LoadingDoor_LoadDLU();
    BV(long, 0x50) = 1;
    goto L1878R;

E44:
    if (((RS2_Mover_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(IV(OBJ*, 0x960), 0, 0)))->Mover_IsOnLastKey() == 0) goto L10D4;
    if (BV(long, 0x88) != 0) goto L10D4;
    if (BV(long, 0x160) != 0) goto L10D4;
    {
        MTH_tt_Vector3 vf0;
        OBJ_PosGet_C(IV(OBJ*, 0x960), &vf0);
        BV(vector, 0x16C) = *(vector*)&vf0;
    }
    if (BashDoor_ShakeFrontDoor() != 0) goto L1878R;
    LoadingDoor_StopSound(1, BV(long, 0xBC));
    OBJ_PosSet_C(IV(OBJ*, 0x968), (MTH_tt_Vector3*)((char*)m_vars + 0x124));
    OBJ_PosSet_C(IV(OBJ*, 0x96C), (MTH_tt_Vector3*)((char*)m_vars + 0x118));
    OBJ_PosSet_C(IV(OBJ*, 0x970), (MTH_tt_Vector3*)((char*)m_vars + 0x13C));
    OBJ_PosSet_C(IV(OBJ*, 0x974), (MTH_tt_Vector3*)((char*)m_vars + 0x130));
    BV(long, 0x88) = 1;
    BV(long, 0x158) = 0;
    BV(float, 0x80) = 0.0f;
    BV(vector, 0xC) = BV(vector, 0x8C);
    BV(vector, 0x18) = BV(vector, 0x98);
    BV(float, 0xF8) = BV(float, 0xDC);
    if (BV(long, 0xB4) != 0) goto F88;
    if (BV(long, 0x5C) == 0) goto L1878R;
F88:
    {
        vector v10c(0.0f, 0.05f, 1.4f);
        vector v124(0.0f, 0.0f, 0.0f);
        vector vs(0.0f, 0.0f, 0.0f);
        OBJ_SightGet_C(IV(OBJ*, 0x964), (MTH_tt_Vector3*)&vs);
        long fx = ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13E90)))->SfxManager_Fx_Launch(
            ObjFromHandle(SCR_ObjMe_C()), 0x50003, object(), -1, *(object*)((char*)m_initVars + 0x964),
            vector(0.0f, 0.0f, 0.0f), vs, v124, v10c, 0, 0.0f, 1.0f, 0);
        BV(long, 0x180) = fx;
        LoadingDoor_PlaySound(0, BV(long, 0xC8));
    }
    goto L1878R;

L10D4:
    if (BV(long, 0x88) == 0) goto L1454;
    if (BV(long, 0xB4) != 0) goto L10FC;
    if (BV(long, 0x5C) != 0) goto L10FC;
    goto L1114;
L10FC:
    LoadingDoor_UpdateWaitDLU();
    goto L1878R;
L1114:
    if (BV(long, 0x180) == -1) goto L1168;
    {
        ObjFromHandle o38(SCR_ObjMe_C());
        ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13E90)))->SfxManager_Fx_SetId_StopThenFree(o38, BV(long, 0x180));
    }
    BV(long, 0x180) = -1;
    LoadingDoor_StopSound(0, BV(long, 0xC8));
L1168:
    LoadingDoor_DoComplete();
    gr29 = OBJ_MDFGet_C(IV(OBJ*, 0x964), 0, 0);
    if (BV(long, 0x158) != 0) goto L13B8;
    ((RS2_Mover_libs*)SCR_go_GetNativeObject((SCR*)gr29))->Mover_SetCurve(1, 4);
    ((RS2_Mover_libs*)SCR_go_GetNativeObject((SCR*)gr29))->Mover_SetDuration(1, 2.0f);
    ((RS2_Mover_libs*)SCR_go_GetNativeObject((SCR*)gr29))->Mover_PlayNormal();
    LoadingDoor_PlaySound(0, BV(long, 0xC4));
    BV(long, 0x158) = 1;
    {
        vector v178(1.5f, 0.05f, 1.45f);
        if (BV(long, 0xB0) == 1) {
            if (BV(long, 0xE8) == 2) {
                if (BV(long, 0xEC) == 0) goto L1254;
            }
            if (BV(long, 0xE8) != 1) goto L1268;
            if (BV(long, 0xEC) == 0) goto L1268;
        }
    L1254:
        v178.x = v178.x * -1.0f;
    L1268:
        if (BV(long, 0xB0) != -1) goto L1298;
        if (BV(long, 0xE8) != 2) goto L1298;
        v178.x = v178.x * -1.0f;
    L1298:
        {
            vector vs2(0.0f, 0.0f, 0.0f);
            OBJ_SightGet_C(IV(OBJ*, 0x964), (MTH_tt_Vector3*)&vs2);
            long fx = ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13E90)))->SfxManager_Fx_Launch(
                ObjFromHandle(SCR_ObjMe_C()), 0x50004, object(), -1, *(object*)((char*)m_initVars + 0x964),
                vector(0.0f, 0.0f, 0.0f), vs2, vector(0.0f, 0.0f, 0.0f), v178,
                1, 0.0f, 1.0f, 0);
            BV(long, 0x184) = fx;
        }
    }
    goto L1878R;

L13B8:
    if (((RS2_Mover_libs*)SCR_go_GetNativeObject((SCR*)gr29))->Mover_IsOnLastKey() == 0) goto L1878R;
    BV(long, 0x160) = 1;
    BV(long, 0x88) = 0;
    BV(long, 0x158) = 0;
    {
        ObjFromHandle o28(SCR_ObjMe_C());
        ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13E90)))->SfxManager_Fx_SetId_StopThenFree(o28, BV(long, 0x184));
    }
    LoadingDoor_StopSound(0, BV(long, 0xC4));
    if (BV(long, 0xD8) == 0) goto L1878R;
    Actor_Activate(0);
    return 4;

L1454:
    if (BV(long, 0x160) == 0) goto L1878R;
    {
        float dt = TIME_GetDT_C();
        BV(float, 0xF8) = BV(float, 0xF8) - dt;
        if (BV(float, 0xF8) <= 0.0f) goto L1878R;
    }
    LoadingDoor_DoReset();
    BV(long, 0xA4) = 1;
    LoadingDoor_PlaySound(0, BV(long, 0xCC));
    BV(long, 0x160) = 0;
    BV(long, 0x50) = 0;
    goto L1878R;

L14DC:
    if (BV(long, 0x88) == 0) goto L1878R;
    if (BV(long, 0xB4) != 0) goto L1500;
    if (BV(long, 0x5C) == 0) goto L1670;
L1500:
    LoadingDoor_UpdateWaitDLU();
    if (BV(long, 0x180) != -1) goto L1878R;
    {
        vector v58(0.0f, 0.05f, 1.4f);
        vector v70(0.0f, 0.0f, 0.0f);
        vector vs(0.0f, 0.0f, 0.0f);
        OBJ_SightGet_C(IV(OBJ*, 0x964), (MTH_tt_Vector3*)&vs);
        long fx = ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13E90)))->SfxManager_Fx_Launch(
            ObjFromHandle(SCR_ObjMe_C()), 0x50003, object(), -1, *(object*)((char*)m_initVars + 0x964),
            vector(0.0f, 0.0f, 0.0f), vs, v70, v58, 0, 0.0f, 1.0f, 0);
        BV(long, 0x180) = fx;
        LoadingDoor_PlaySound(0, BV(long, 0xC8));
    }
    goto L1878R;

L1670:
    {
        OBJ* r29 = OBJ_MDFGet_C(IV(OBJ*, 0x960), 0, 0);
        OBJ* r31 = OBJ_MDFGet_C(IV(OBJ*, 0x964), 0, 0);
        if (BV(long, 0x158) != 0) goto L17C8;
        if (BV(long, 0x15C) != 0) goto L17C8;
        if (BV(long, 0x180) == -1) goto L1710;
        {
            ObjFromHandle o18(SCR_ObjMe_C());
            ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13E90)))->SfxManager_Fx_SetId_StopThenFree(o18, BV(long, 0x180));
        }
        BV(long, 0x180) = -1;
        LoadingDoor_StopSound(0, BV(long, 0xC8));
    L1710:
        LoadingDoor_DoComplete();
        LoadingDoor_PlaySound(0, BV(long, 0xC4));
        ((RS2_Mover_libs*)SCR_go_GetNativeObject((SCR*)r29))->Mover_SetCurve(1, BV(long, 0x154));
        ((RS2_Mover_libs*)SCR_go_GetNativeObject((SCR*)r29))->Mover_SetDuration(1, BV(float, 0x14C));
        ((RS2_Mover_libs*)SCR_go_GetNativeObject((SCR*)r29))->Mover_PlayNormal();
        BV(long, 0x15C) = 1;
        ((RS2_Mover_libs*)SCR_go_GetNativeObject((SCR*)r31))->Mover_SetCurve(1, BV(long, 0x150));
        ((RS2_Mover_libs*)SCR_go_GetNativeObject((SCR*)r31))->Mover_SetDuration(1, BV(float, 0x148));
        ((RS2_Mover_libs*)SCR_go_GetNativeObject((SCR*)r31))->Mover_PlayNormal();
        BV(long, 0x158) = 1;
        goto L1878R;
    L17C8:
        if (((RS2_Mover_libs*)SCR_go_GetNativeObject((SCR*)r29))->Mover_IsOnLastKey() == 0) goto L1878R;
        if (((RS2_Mover_libs*)SCR_go_GetNativeObject((SCR*)r31))->Mover_IsOnLastKey() == 0) goto L1878R;
        BV(long, 0x160) = 1;
        BV(long, 0x88) = 0;
        BV(long, 0x54) = 1;
        BV(float, 0xF8) = BV(float, 0xDC);
        BV(long, 0x15C) = 0;
        BV(long, 0x158) = 0;
        LoadingDoor_StopSound(0, BV(long, 0xC4));
        BV(long, 0x50) = 1;
        if (BV(long, 0xD8) == 0) goto L1878R;
        Actor_Activate(0);
        return 4;
    }

L1878:
    if (BV(long, 0x104) != 0) {
        BV(long, 0x104) = 0;
    }
L1878R:
    return 2;
}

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

