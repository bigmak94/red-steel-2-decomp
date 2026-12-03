#include "ai2cpp/interfaces.h"
struct Root;
struct MDF;
void OBJ_ControlApplySet_C(OBJ* o, long v);
void OBJ_ControlRenderSet_C(OBJ* o, long v);
long OBJ_IsApply_C(OBJ* o);
long OBJ_IsRender_C(OBJ* o);
MDF* OBJ_MDFGet_C(OBJ* o, long a, long b);
void MDF_ControlApplySet_C(MDF* m, long v);
long MDF_IsApply_C(MDF* m);
OBJ* SCR_ObjMe_C();

// Parent chain copied from P0317_RS2_DoorDevice_libs.cpp (declarations only, no bodies).

class RS2_Actor_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    void* m_vars;   // 0xC
    void* m_initVars;   // 0x10
    void* m_staticVars;   // 0x14
    char m_pad18[0xC];   // unknown members up to 0x24
    RS2_Actor_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Actor_libs();
    virtual long Actor_IsActive();
    virtual long Actor_IsDead();
    virtual float Actor_GetHealth();
    virtual void Actor_SetHealth(long);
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
    long Actor_Base_Init(SCR*);
    static void Actor_Base_StaticInit();
    void Actor_DEBUG_DoNotCall();
    long Actor_Public_Init(SCR*);
    static void Actor_Public_StaticInit();
    long Actor_Triggers_Init(SCR*);
    static void Actor_Triggers_StaticInit();
    void TExec_Activate(ViD_tt_Stock_&);
    long TExec_GiveDamage(ViD_tt_Stock_&);
    long TExec_RegisterForTargetting(ViD_tt_Stock_&);
    void TExec_SetCurrentHealth(ViD_tt_Stock_&);
    static long TRIGGER_TExec_Activate(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_GiveDamage(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_RegisterForTargetting(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_SetCurrentHealth(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_IsActive(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_IsDead(void*, ViD_tt_Stock_&);
    long TTest_IsActive(ViD_tt_Stock_&);
    long TTest_IsDead(ViD_tt_Stock_&);
};

class RS2_Actor : public RS2_Actor_libs {
public:
    void* m_vars;   // 0x24
    void* m_initVars;   // 0x28
    void* m_staticVars;   // 0x2C
    RS2_Actor(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Actor();
    static RS2_Actor* Create(SCR*);
};

class RS2_DoorDevice_libs : public RS2_Actor, public virtual Message_LIB, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0x38
    void* m_initVars;   // 0x3C
    void* m_staticVars;   // 0x40
    long m_init44;   // 0x44  (Base_Init result)
    long m_init48;   // 0x48  (Callbacks_Init result)
    long m_init4C;   // 0x4C  (Public_Init result)
    long m_init50;   // 0x50  (MessageImplementation_Init result)
    long m_init54;   // 0x54  (InitCallback_Init result)
    long m_init58;   // 0x58  (Checkpoints_Init result)
    RS2_DoorDevice_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_DoorDevice_libs();
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_);
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    void DoorDevice_AttachKey(object);
    void DoorDevice_AttachToDoorMover();
    long DoorDevice_Base_Init(SCR*);
    static void DoorDevice_Base_StaticInit();
    long DoorDevice_Callbacks_Init(SCR*);
    static void DoorDevice_Callbacks_StaticInit();
    void DoorDevice_CheckPlayerPresence();
    long DoorDevice_Checkpoints_Init(SCR*);
    static void DoorDevice_Checkpoints_StaticInit();
    long DoorDevice_DoesStartLoadingBeforeHacking();
    long DoorDevice_FirstInit(ViD_tt_Stock_&);
    object DoorDevice_GetIngredientToUnlock();
    long DoorDevice_GetStateAfterIngredientReset();
    long DoorDevice_GetState();
    object DoorDevice_GetSynchroCloseObject();
    object DoorDevice_GetSynchroFarObject();
    long DoorDevice_GetType();
    void DoorDevice_GotoStateWithoutTriggers(long, long);
    void DoorDevice_GotoState(long, long);
    long DoorDevice_InitCallback_Init(SCR*);
    static void DoorDevice_InitCallback_StaticInit();
    long DoorDevice_IsAnimInterrupted();
    long DoorDevice_IsInitialised();
    long DoorDevice_IsNewTechDesk();
    long DoorDevice_IsNewTechDoor();
    long DoorDevice_IsPlayerLookingAtMe();
    long DoorDevice_MessageImplementation_Init(SCR*);
    static void DoorDevice_MessageImplementation_StaticInit();
    void DoorDevice_MoveToDeskButton();
    void DoorDevice_MoveToDoorSide(long);
    void DoorDevice_MoveTo(object);
    void DoorDevice_NotifyIngredientReset();
    void DoorDevice_PlayHackingAnim();
    long DoorDevice_Public_Init(SCR*);
    static void DoorDevice_Public_StaticInit();
    void DoorDevice_SetButtonState(long);
    void DoorDevice_SetCurrentFeedback(long);
    void DoorDevice_SetLocked(long);
    vector DoorDevice_TechDesk_GetButtonGao();
    object DoorDevice_TechDesk_GetPDAHoleGao();
    float DoorDevice_TechDoorGetFeedbackAlpha();
    void DoorDevice_TechDoorSetFeedbackAlpha(float);
    object DoorDevice_TechDoor_GetPlayerSideButtonGao();
    object DoorDevice_TechDoor_GetPlayerSidePDAHoleGao();
    long TExec_DoorDevice_SetHacked(ViD_tt_Stock_&);
    void TExec_DoorDevice_SetLocked(ViD_tt_Stock_&);
    static long TRIGGER_DoorDevice_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_DoorDevice_SetHacked(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_DoorDevice_SetLocked(void*, ViD_tt_Stock_&);
};

void* LOA_pt_KeySearchRealAddress(unsigned long, unsigned long);

class RS2_DoorDevice : public RS2_DoorDevice_libs {
public:
    void* m_vars;   // 0x5C
    void* m_initVars;   // 0x60
    void* m_staticVars;   // 0x64
    RS2_DoorDevice(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_DoorDevice();
    static RS2_DoorDevice* Create(SCR*);
    static long TRACK_DoorDevice_Init(void*, unsigned long);
    static long TRACK_DoorDevice_Loop(void*, unsigned long);
    long _DoorDevice_Init();
    long _DoorDevice_Loop();
};


void* SCR_go_GetNativeObject(SCR* scr);
float TIME_GetDT_C();
struct ACT;
long ACT_ItemCurFrameGet_C(ACT* a);
class RS2_CrossDoor_PullLat_libs {
public:
    object CrossDoor_PullLat_GetPull(long);
};

long SCR_i_GetMetaLabel();
void SCR_SetMetaLabel(long);
struct SKL; struct VIS;
OBJ* SKL_ObjGetByChannel_C(SKL* s, long c);
long MATANIM_CreateInstanceAnim_C(VIS* v, long c);
void MATANIM_SUBTEX_SetInt_C(long a, long b, long c, long d, long e);
void* SCR_go_GetUniverseInit();
long MDF_OwnerGet_C(MDF* m);
void MDF_ControlApplySet_C(MDF* m, long v);
struct SCR_tt_Function_;
void SCR_TrackCurChange_C(SCR_tt_Function_* f);
class RS2_CrossDoor_libs {
public:
    long CrossDoor_IsInitialised();
};
class RS2_Actionnable_libs {
public:
    long Actionnable_IsInitialised();
};
object lbl_1_bss_B84;  // constructed by this unit's static initializer (fn_1_1E1078)
#define lbl_1_bss_B84 (*(long*)&lbl_1_bss_B84)
static long lbl_1_bss_B80;

#define VI(o) (*(long*)((char*)m_vars + (o)))
#define II(o) (*(long*)((char*)m_initVars + (o)))
#define NATIVE_OF_ME() ((RS2_DoorDevice_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)II(0x370), 0, 0)))
long RS2_DoorDevice::_DoorDevice_Init() {
    long r30;
    long ml = SCR_i_GetMetaLabel();
    if (ml == 1) goto C1;
    if (ml == 2) goto C2;
    if (ml == 3) goto C3;
    if (ml == 4) goto C4;
    if (ml == 5) goto C5;
    if (II(0x34c) != 0) goto X660;
    if (II(0x374) != 0) goto X5D0;
    if (VI(0x30) == 0) goto L6EC;
X5D0:
    SCR_SetMetaLabel(1);
C1:
    r30 = 0;
    goto L650;
L5E0:
    if (r30++ == 0) goto L644;
    return 1;
L5F8:
    if (((RS2_CrossDoor_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)VI(0x4), 0, 0)))->CrossDoor_IsInitialised() != 0) {
        SCR_SetMetaLabel(0);
        goto L650;
    }
    MDF_ControlApplySet_C(OBJ_MDFGet_C((OBJ*)VI(0x4), 0, 0), 1);
L644:
    if (r30-- != 0) goto L5F8;
L650:
    if (SCR_i_GetMetaLabel() != 0) goto L5E0;
    goto L6EC;
X660:
    SCR_SetMetaLabel(2);
C2:
    r30 = 0;
    goto L6E0;
L670:
    if (r30++ == 0) goto L6D4;
    return 1;
L688:
    if (((RS2_Actionnable_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)VI(0x4), 0, 0)))->Actionnable_IsInitialised() != 0) {
        SCR_SetMetaLabel(0);
        goto L6E0;
    }
    MDF_ControlApplySet_C(OBJ_MDFGet_C((OBJ*)VI(0x4), 0, 0), 1);
L6D4:
    if (r30-- != 0) goto L688;
L6E0:
    if (SCR_i_GetMetaLabel() != 0) goto L670;
L6EC:
    if (II(0x374) == 0) goto L880;
    {
        object o10 = ((RS2_CrossDoor_PullLat_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)VI(0x4), 0, 0)))->CrossDoor_PullLat_GetPull(1);
        MDF* m6 = OBJ_MDFGet_C((OBJ*)o10.m_handle, 6, 0);
        OBJ* s6 = SKL_ObjGetByChannel_C((SKL*)m6, 6);
        VI(0x58) = MATANIM_CreateInstanceAnim_C((VIS*)OBJ_MDFGet_C(s6, 3, 0), 0);
        MATANIM_SUBTEX_SetInt_C(VI(0x58), 0, 2, 0x1a, 1);
        OBJ* s2 = SKL_ObjGetByChannel_C((SKL*)m6, 2);
        VI(0x5c) = MATANIM_CreateInstanceAnim_C((VIS*)OBJ_MDFGet_C(s2, 3, 0), 1);
        MATANIM_SUBTEX_SetInt_C(VI(0x5c), 0, 1, 0x1a, 1);
        object o0c = ((RS2_CrossDoor_PullLat_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)VI(0x4), 0, 0)))->CrossDoor_PullLat_GetPull(0);
        o10.m_handle = o0c.m_handle;
        MDF* m6b = OBJ_MDFGet_C((OBJ*)o10.m_handle, 6, 0);
        OBJ* s6b = SKL_ObjGetByChannel_C((SKL*)m6b, 6);
        VI(0x60) = MATANIM_CreateInstanceAnim_C((VIS*)OBJ_MDFGet_C(s6b, 3, 0), 0);
        MATANIM_SUBTEX_SetInt_C(VI(0x60), 0, 2, 0x1a, 1);
        OBJ* s2b = SKL_ObjGetByChannel_C((SKL*)m6b, 2);
        VI(0x64) = MATANIM_CreateInstanceAnim_C((VIS*)OBJ_MDFGet_C(s2b, 3, 0), 1);
        MATANIM_SUBTEX_SetInt_C(VI(0x64), 0, 1, 0x1a, 1);
    }
L880:
    if (II(0x378) == 0) goto L8E4;
    {
        MDF* m = OBJ_MDFGet_C((OBJ*)VI(0x4), 6, 0);
        OBJ* s = SKL_ObjGetByChannel_C((SKL*)m, 6);
        VI(0x68) = MATANIM_CreateInstanceAnim_C((VIS*)OBJ_MDFGet_C(s, 3, 0), 1);
        MATANIM_SUBTEX_SetInt_C(VI(0x68), 0, 1, 0x1a, 1);
    }
L8E4:
    SCR_SetMetaLabel(3);
C3:
    r30 = 0;
    goto L97C;
L8F4:
    if (r30++ == 0) goto L970;
    return 1;
L90C:
    if (VI(0x3c) != 0 && VI(0x44) != 0) {
        SCR_SetMetaLabel(0);
        goto L97C;
    }
    VI(0x3c) = *(long*)((char*)SCR_go_GetUniverseInit() + 0x13e6c);
    VI(0x40) = MDF_OwnerGet_C((MDF*)VI(0x3c));
    VI(0x44) = *(long*)((char*)SCR_go_GetUniverseInit() + 0x13e70);
L970:
    if (r30-- != 0) goto L90C;
L97C:
    if (SCR_i_GetMetaLabel() != 0) goto L8F4;
    if (II(0x34c) != 0) goto LAD4;
    if (VI(0x30) != 0) goto L9B4;
    if (II(0x374) == 0) goto L9EC;
L9B4:
    MDF_ControlApplySet_C(OBJ_MDFGet_C((OBJ*)VI(0x4), 0, 0), 0);
    if (II(0x374) != 0) goto LAE8;
    DoorDevice_MoveToDoorSide(0);
    goto LAE8;
L9EC:
    SCR_SetMetaLabel(4);
C4:
    if (NATIVE_OF_ME()->DoorDevice_IsInitialised() != 0) goto LA20;
    return 1;
LA20:
    SCR_SetMetaLabel(0);
    {
        object o08 = NATIVE_OF_ME()->DoorDevice_GetIngredientToUnlock();
        VI(0x4) = (long)o08.m_handle;
    }
    VI(0x8) = NATIVE_OF_ME()->DoorDevice_GetStateAfterIngredientReset();
    VI(0xc) = NATIVE_OF_ME()->DoorDevice_IsAnimInterrupted();
    VI(0x24) = NATIVE_OF_ME()->DoorDevice_GetState();
    DoorDevice_MoveToDoorSide(1);
    goto LAE8;
LAD4:
    if (II(0x378) != 0) goto LAE8;
    DoorDevice_MoveToDeskButton();
LAE8:
    VI(0x54) = 1;
    if (II(0x350) == -1) goto LB44;
    if (II(0x354) == 0) goto LB20;
    DoorDevice_GotoStateWithoutTriggers(II(0x350), 0);
    goto LB2C;
LB20:
    DoorDevice_GotoState(II(0x350), 0);
LB2C:
    II(0x354) = 0;
    II(0x350) = -1;
LB44:
    if (II(0x34c) != 0) goto LBAC;
    if (VI(0x30) == 0) goto LBAC;
    if (II(0x374) != 0) goto LBAC;
    SCR_SetMetaLabel(5);
C5:
    if (NATIVE_OF_ME()->DoorDevice_IsInitialised() != 0) goto LBA4;
    return 1;
LBA4:
    SCR_SetMetaLabel(0);
LBAC:
    if (VI(0x24) == 0) goto LBCC;
    DoorDevice_GotoStateWithoutTriggers(VI(0x24), 0);
    goto LBD8;
LBCC:
    DoorDevice_SetLocked(1);
LBD8:
    if (VI(0x24) != 4) goto LBF8;
    MDF_ControlApplySet_C((MDF*)m_scr, 0);
LBF8:
    SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_B80);
    return 2;
}

long RS2_DoorDevice::_DoorDevice_Loop() {
    long st;
    if (*(long*)m_vars == 0) goto END;
    st = *(long*)((char*)m_vars + 0x24);
    switch (st) {
    case 1:
        if (*(long*)((char*)m_initVars + 0x370) != 0 && *(long*)((char*)m_initVars + 0x374) == 0) {
            if (((RS2_DoorDevice_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)*(long*)((char*)m_initVars + 0x370), 0, 0)))->DoorDevice_GetState() == 3) goto END;
        }
        DoorDevice_CheckPlayerPresence();
        break;
    case 3:
        DoorDevice_CheckPlayerPresence();
        break;
    case 2:
        if (*(long*)((char*)m_initVars + 0x374) != 0) {
            OBJ* pull = (OBJ*)((RS2_CrossDoor_PullLat_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)*(long*)((char*)m_vars + 0x4), 0, 0)))->CrossDoor_PullLat_GetPull(1).m_handle;
            if (ACT_ItemCurFrameGet_C((ACT*)OBJ_MDFGet_C(pull, 0xf, 0)) >= 0x2d) DoorDevice_GotoState(3, 0);
        } else if (*(long*)((char*)m_initVars + 0x378) != 0) {
            if (ACT_ItemCurFrameGet_C((ACT*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_B84, 0xf, 0)) >= 0x2d) DoorDevice_GotoState(3, 0);
        } else {
            float dt = TIME_GetDT_C();
            *(float*)((char*)m_vars + 0x2c) = *(float*)((char*)m_vars + 0x2c) - dt;
            if (*(float*)((char*)m_vars + 0x2c) <= 0.0f) DoorDevice_GotoState(3, 0);
        }
        break;
    }
END:
    return 2;
}

#pragma dont_inline on
long RS2_DoorDevice::TRACK_DoorDevice_Init(void* self, unsigned long) {
    return ((RS2_DoorDevice*)self)->_DoorDevice_Init();
}
long RS2_DoorDevice::TRACK_DoorDevice_Loop(void* self, unsigned long) {
    return ((RS2_DoorDevice*)self)->_DoorDevice_Loop();
}
#pragma dont_inline off

RS2_DoorDevice::RS2_DoorDevice(SCR* scr) : RS2_DoorDevice_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_DoorDevice::~RS2_DoorDevice() {}

RS2_DoorDevice* RS2_DoorDevice::Create(SCR* scr) {
    return new RS2_DoorDevice(scr);
}

void RS2_DoorDevice::StaticInit() {
    RS2_DoorDevice_libs::StaticInit();
    lbl_1_bss_B84 = (long)LOA_pt_KeySearchRealAddress(0x0830030c, 0);
    lbl_1_bss_B80 = (long)LOA_pt_KeySearchRealAddress(0xaa3016b4, 0);
}


#pragma dont_inline on
void RS2_DoorDevice::Init(SCR* scr) {
}
#pragma dont_inline off

#pragma push
#pragma warning off (10184)
Damage_LIB* RS2_DoorDevice::Cast_Damage_LIB() {
    return this;
}
CheckPoint_LIB* RS2_DoorDevice::Cast_CheckPoint_LIB() {
    return this;
}
Message_LIB* RS2_DoorDevice::Cast_Message_LIB() {
    return this;
}
Ingredient_LIB* RS2_DoorDevice::Cast_Ingredient_LIB() {
}
Quest_LIB* RS2_DoorDevice::Cast_Quest_LIB() {
}
#pragma pop

