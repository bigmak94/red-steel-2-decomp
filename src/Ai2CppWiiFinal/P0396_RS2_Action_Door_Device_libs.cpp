#include "ai2cpp/interfaces.h"

struct MDF;
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
MDF* OBJ_MDFGet_C(OBJ* o, long a, long b);
void MDF_ControlApplySet_C(MDF* m, long v);

class RS2_Action_Template_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_Action_functions_Init_14;   // 0x14
    void* m_Action_Public_Init_18;   // 0x18
    RS2_Action_Template_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Action_Template_libs();
    virtual void Action_Init();
    virtual void Action_NotifyNewAction(long);
    virtual void Action_NotifyNewIdle(long);
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual void Action_Reinit();
    virtual long Action_GetNextState();
    virtual long Action_GetInterruptingAction(long);
};

class RS2_Action_Template : public RS2_Action_Template_libs {
public:
    void* m_vars;   // 0x1C
    void* m_initVars;   // 0x20
    void* m_staticVars;   // 0x24
    RS2_Action_Template(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Action_Template();
    static RS2_Action_Template* Create(SCR*);
};

// external script libraries (methods are defined in other translation units)
class RS2_PlayerController_libs {
public:
    long PC_IsSynchroFinished();
    void* PC_GetCamera();
    void PC_StartSynchro(float, object, vector, vector, long, long, long, long, long);
    object PC_GetNearDoorDevice();
    void PC_NotifyNearCrossDoor(object, long);
    void PC_NotifyNearActionnable(object, long);
};
class RS2_Pawn_Player_libs {
public:
    void PawnPlr_StartControlled(long);
    void PawnPlr_SetInputGiven(long);
    void PawnPlr_SetQTEFailed(long);
    void PawnPlr_LaunchDoorDeviceTrack();
    void PawnPlr_PlayDoorDeviceHack();
    void PawnPlr_Play_TechDeskPDA();
    void PawnPlr_Play_DeskButtonOn();
    void PawnPlr_Play_SynchroDeskButtonOn();
    void PawnPlr_LaunchNormalTrack();
    void PawnPlr_EndSnap();
    void PawnPlr_StopControlled();
    void PawnPlr_WMPMixOFF();
    void PawnPlr_DisplayDoorKey(long);
    void PawnPlr_DisplayGun(long);
    void PawnPlr_DisplaySword(long);
    void PawnPlr_AttachDoorKey(long);
    object PawnPlr_GetDoorKeyObj();
};
class RS2_Pawn_libs {
public:
    long Pawn_GetCurAnimFrame();
    long Pawn_IsAnimFinished();
    float Pawn_GetAnimDuration();
};
class RS2_DoorDevice_libs {
public:
    void DoorDevice_GotoState(long, long);
    long DoorDevice_IsNewTechDoor();
    long DoorDevice_IsNewTechDesk();
    long DoorDevice_GetType();
    long DoorDevice_IsAnimInterrupted();
    long DoorDevice_DoesStartLoadingBeforeHacking();
    object DoorDevice_GetIngredientToUnlock();
    void DoorDevice_PlayHackingAnim();
    long DoorDevice_GetState();
    object DoorDevice_GetSynchroCloseObject();
    object DoorDevice_GetSynchroFarObject();
    void DoorDevice_AttachKey(object);
};
class RS2_Cam_FPS_libs {
public:
    void CamFPS_StartControlled(long);
    void CamFPS_StopControlled();
};
class RS2_CrossDoor_libs {
public:
    void CrossDoor_StartLoading(long);
};
class RS2_Actionnable_libs {
public:
    void Actionnable_DoCheckpoint();
};
class RS2_Hud_libs {
public:
    void RS2_Hud_IngredientTooltips_Off();
};

class RS2_Action_Door_Device_libs : public RS2_Action_Template {
public:
    void* m_vars;   // 0x28
    void* m_initVars;   // 0x2C
    void* m_staticVars;   // 0x30
    void* m_Action_Door_Device_Functions_Init_34;   // 0x34
    RS2_Action_Door_Device_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Action_Door_Device_libs();
    virtual void Action_Init();
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual long Action_GetNextState();
    void Action_Door_Device_Exit(long);
    void* Action_Door_Device_Functions_Init(SCR*);
    static void Action_Door_Device_Functions_StaticInit();
    void Action_Door_Device_Synchro(object, float, long);
};

#define LVAR(off) (*(long*)((char*)m_vars + (off)))
#define VARP(off) (*(void**)((char*)m_vars + (off)))
#define NATIVE(off) ((void*)SCR_go_GetNativeObject((SCR*)VARP(off)))
#define PLR() ((RS2_Pawn_Player_libs*)NATIVE(0xe4))
#define PAWN() ((RS2_Pawn_libs*)NATIVE(0xe4))
#define PCC() ((RS2_PlayerController_libs*)NATIVE(0xe8))
#define DOOR() ((RS2_DoorDevice_libs*)NATIVE(0xf0))

// NONMATCHING: 96.6% object/vector temp copy scheduling differs (register/store order of the 0x38 vector copy and object copy)
// Action_Door_Device_Synchro__27RS2_Action_Door_Device_libsF6objectfl
void RS2_Action_Door_Device_libs::Action_Door_Device_Synchro(object o, float f, long n) {
    SCR2CPP_Context ctx(m_scr);
    LVAR(0xf4) = 1;
    LVAR(0xf8) = n;
    PCC()->PC_StartSynchro(f, o, vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), 1, 1, 0, 0, 0);
}

// Action_Door_Device_Exit__27RS2_Action_Door_Device_libsFl
void RS2_Action_Door_Device_libs::Action_Door_Device_Exit(long a) {
    SCR2CPP_Context ctx(m_scr);
    if (a) {
        LVAR(0xf4) = 5;
        DOOR()->DoorDevice_GotoState(4, 0);
    } else {
        LVAR(0xf4) = 0;
    }
    if (DOOR()->DoorDevice_IsNewTechDoor() || DOOR()->DoorDevice_IsNewTechDesk()) {
        PLR()->PawnPlr_LaunchNormalTrack();
        PLR()->PawnPlr_EndSnap();
    }
    ((RS2_Cam_FPS_libs*)SCR_go_GetNativeObject((SCR*)PCC()->PC_GetCamera()))->CamFPS_StopControlled();
    PLR()->PawnPlr_StopControlled();
}

// Action_Init__27RS2_Action_Door_Device_libsFv
void RS2_Action_Door_Device_libs::Action_Init() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Init();
    LVAR(0x1c) = 0x1f;
    LVAR(0x94) = -2;
    LVAR(0x4c) = -2;
    LVAR(0x90) = -2;
    LVAR(0x54) = -2;
    LVAR(0xc8) = -2;
    LVAR(0x44) = -2;
    LVAR(0x5c) = -2;
    LVAR(0x80) = -2;
    LVAR(0x98) = -2;
    LVAR(0xa8) = -2;
    LVAR(0xc0) = -2;
    LVAR(0xc4) = -2;
    LVAR(0xcc) = -2;
    VARP(0xec) = PCC()->PC_GetCamera();
}

// NONMATCHING: 99.9% two returned-object temps get swapped stack slots
// Action_OnEnter__27RS2_Action_Door_Device_libsFv
void RS2_Action_Door_Device_libs::Action_OnEnter() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_OnEnter();
    ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->RS2_Hud_IngredientTooltips_Off();
    VARP(0xf0) = OBJ_MDFGet_C((OBJ*)PCC()->PC_GetNearDoorDevice().m_handle, 0, 0);
    if (DOOR()->DoorDevice_GetType() == 0) {
        if (!DOOR()->DoorDevice_IsAnimInterrupted() && DOOR()->DoorDevice_DoesStartLoadingBeforeHacking()) {
            ((RS2_CrossDoor_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)DOOR()->DoorDevice_GetIngredientToUnlock().m_handle, 0, 0)))->CrossDoor_StartLoading(0);
        }
    }
    if (DOOR()->DoorDevice_GetType() == 1) {
        ((RS2_Actionnable_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)DOOR()->DoorDevice_GetIngredientToUnlock().m_handle, 0, 0)))->Actionnable_DoCheckpoint();
    }
    PLR()->PawnPlr_WMPMixOFF();
    float f31;
    if (DOOR()->DoorDevice_IsNewTechDoor() || DOOR()->DoorDevice_IsNewTechDesk()) {
        f31 = 0.25f;
    } else {
        f31 = PAWN()->Pawn_GetAnimDuration();
    }
    PLR()->PawnPlr_DisplayDoorKey(1);
    PLR()->PawnPlr_DisplayGun(0);
    PLR()->PawnPlr_DisplaySword(0);
    long stt = DOOR()->DoorDevice_GetState();
    if (stt == 1) {
        Action_Door_Device_Synchro(DOOR()->DoorDevice_GetSynchroCloseObject(), f31, 2);
    } else if (stt == 3) {
        Action_Door_Device_Synchro(DOOR()->DoorDevice_GetSynchroCloseObject(), f31, 4);
    } else {
        LVAR(0xf4) = 0;
    }
}

// NONMATCHING: 99.1% callee-saved registers for this/tDoor/tDesk are permuted
// Action_bUpdate__27RS2_Action_Door_Device_libsFv
long RS2_Action_Door_Device_libs::Action_bUpdate() {
    SCR2CPP_Context ctx(m_scr);
    long tDoor = DOOR()->DoorDevice_IsNewTechDoor();
    long tDesk = DOOR()->DoorDevice_IsNewTechDesk();
    long st = LVAR(0xf4);
    if (st == 1) goto S1;
    if (st == 2) goto S2;
    if (st == 3) goto S3;
    if (st == 4) goto S4;
    goto RET1;
S1:
    if (!PCC()->PC_IsSynchroFinished()) goto RET1;
    ((RS2_Cam_FPS_libs*)SCR_go_GetNativeObject((SCR*)PCC()->PC_GetCamera()))->CamFPS_StartControlled(0);
    PLR()->PawnPlr_StartControlled(0);
    PLR()->PawnPlr_SetInputGiven(0);
    PLR()->PawnPlr_SetQTEFailed(1);
    LVAR(0xf4) = LVAR(0xf8);
    st = LVAR(0xf4);
    if (st == 2) goto A2;
    if (st == 4) goto A4;
    if (st == 3) goto A3;
    if (st == 5) goto A5;
    if (st == 0) goto A0;
    goto RET1;
A2:
    if (tDoor == 0) goto A2b;
    PLR()->PawnPlr_LaunchDoorDeviceTrack();
    PLR()->PawnPlr_PlayDoorDeviceHack();
    DOOR()->DoorDevice_PlayHackingAnim();
    goto RET1;
A2b:
    if (tDesk == 0) goto A2c;
    PLR()->PawnPlr_LaunchDoorDeviceTrack();
    PLR()->PawnPlr_Play_TechDeskPDA();
    DOOR()->DoorDevice_PlayHackingAnim();
    goto RET1;
A2c:
    PLR()->PawnPlr_Play_DeskButtonOn();
    goto RET1;
A4:
    if (tDoor != 0) goto RET1;
    if (tDesk != 0) goto RET1;
    PLR()->PawnPlr_Play_DeskButtonOn();
    goto RET1;
A3:
    DOOR()->DoorDevice_GotoState(2, 0);
    goto RET1;
A5:
    Action_Door_Device_Exit(1);
    return 0;
A0:
    Action_Door_Device_Exit(0);
    return 0;
S2:
    if (LVAR(0xfc) != 0) goto S2b;
    if (PAWN()->Pawn_GetCurAnimFrame() < 15) goto S2b;
    LVAR(0xfc) = 1;
    {
        object k18 = PLR()->PawnPlr_GetDoorKeyObj();
        object k14 = k18;
        DOOR()->DoorDevice_AttachKey(k14);
    }
    if (tDoor == 0 && tDesk == 0) goto RET1;
    LVAR(0xf4) = 3;
    DOOR()->DoorDevice_GotoState(2, 0);
    goto RET1;
S2b:
    if (!PAWN()->Pawn_IsAnimFinished()) goto RET1;
    Action_Door_Device_Synchro(DOOR()->DoorDevice_GetSynchroFarObject(), 0.5f, 3);
    goto RET1;
S3:
    if (DOOR()->DoorDevice_GetState() != 3) goto RET1;
    if (tDoor != 0 || tDesk != 0) {
        LVAR(0xf4) = 4;
        goto RET1;
    }
    PLR()->PawnPlr_Play_SynchroDeskButtonOn();
    {
        float f31 = PAWN()->Pawn_GetAnimDuration();
        Action_Door_Device_Synchro(DOOR()->DoorDevice_GetSynchroCloseObject(), f31, 4);
    }
    goto RET1;
S4:
    {
        long thr = 0x0f;
        if (tDoor != 0) thr = 0x3f;
        long frame = PAWN()->Pawn_GetCurAnimFrame();
        if (LVAR(0xfc) == 0) goto S4b;
        if (frame < thr) goto S4b;
        LVAR(0xfc) = 0;
        PLR()->PawnPlr_AttachDoorKey(1);
        PLR()->PawnPlr_DisplayDoorKey(1);
        goto RET1;
    }
S4b:
    if (!PAWN()->Pawn_IsAnimFinished()) goto RET1;
    PLR()->PawnPlr_DisplayDoorKey(0);
    if (DOOR()->DoorDevice_IsAnimInterrupted() == 0) goto S4c;
    if (tDoor != 0 || tDesk != 0) {
        Action_Door_Device_Exit(1);
        goto RET1;
    }
    Action_Door_Device_Synchro(DOOR()->DoorDevice_GetSynchroFarObject(), 0.5f, 5);
    goto RET1;
S4c:
    Action_Door_Device_Exit(1);
    return 0;
RET1:
    return 1;
}

// Action_GetNextState__27RS2_Action_Door_Device_libsFv
long RS2_Action_Door_Device_libs::Action_GetNextState() {
    SCR2CPP_Context ctx(m_scr);
    if (DOOR()->DoorDevice_IsAnimInterrupted()) {
        long r = RS2_Action_Template_libs::Action_GetNextState();
        return r;
    }
    if (DOOR()->DoorDevice_GetType() == 0) {
        PCC()->PC_NotifyNearCrossDoor(DOOR()->DoorDevice_GetIngredientToUnlock(), 0);
        return 0x3b;
    }
    MDF_ControlApplySet_C(OBJ_MDFGet_C((OBJ*)DOOR()->DoorDevice_GetIngredientToUnlock().m_handle, 0, 0), 1);
    PCC()->PC_NotifyNearActionnable(DOOR()->DoorDevice_GetIngredientToUnlock(), 0);
    return 0x33;
}

// Action_Door_Device_Functions_StaticInit__27RS2_Action_Door_Device_libsFv
#pragma dont_inline on
void RS2_Action_Door_Device_libs::Action_Door_Device_Functions_StaticInit() {
}

// Action_Door_Device_Functions_Init__27RS2_Action_Door_Device_libsFP3SCR
void* RS2_Action_Door_Device_libs::Action_Door_Device_Functions_Init(SCR* scr) {
    return 0;
}
#pragma dont_inline off

// __ct__27RS2_Action_Door_Device_libsFP3SCR
RS2_Action_Door_Device_libs::RS2_Action_Door_Device_libs(SCR* scr) : RS2_Action_Template(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_Action_Door_Device_Functions_Init_34 = Action_Door_Device_Functions_Init(scr);
}

// __dt__27RS2_Action_Door_Device_libsFv
RS2_Action_Door_Device_libs::~RS2_Action_Door_Device_libs() {
}

// StaticInit__27RS2_Action_Door_Device_libsFv
void RS2_Action_Door_Device_libs::StaticInit() {
    Action_Door_Device_Functions_StaticInit();
}

// Init__27RS2_Action_Door_Device_libsFP3SCR
void RS2_Action_Door_Device_libs::Init(SCR* scr) {
    m_Action_Door_Device_Functions_Init_34 = Action_Door_Device_Functions_Init(scr);
}
