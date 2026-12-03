#include "ai2cpp/interfaces.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

class RS2_Action_Template_libs : public SCR2CPP_BaseModel {
public:
    char m_pad8[0x20];   // 0x8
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
    RS2_Action_Template(SCR* scr);
    virtual ~RS2_Action_Template();
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
};

// Helper classes (defined in other translation units).
class RS2_PlayerController_libs {
public:
    void PC_LockStick(long);
    long PC_IsSynchroFinished();
    long PC_GetCamera();
    object PC_GetNearActionnable();
    void PC_StartSynchro(float, object, vector, vector, long, long, long, long, long);
};
class RS2_Pawn_Player_libs {
public:
    void PawnPlr_Play_MoveLeverDownUp();
    void PawnPlr_Play_MoveLeverUpDown();
    void PawnPlr_Play_MoveDeskLever();
    void PawnPlr_Play_MoveRailSwitchDownUp();
    void PawnPlr_Play_MoveRailSwitchUpDown();
    void PawnPlr_Play_DeskButtonOn();
    void PawnPlr_Play_ButtonOn();
    void PawnPlr_Play_TechDeskButton();
    void PawnPlr_Play_TechDeskButtonBg();
    void PawnPlr_Play_WaitNeutral();
    void PawnPlr_StopControlled();
    void PawnPlr_WMPMixOFF();
    void PawnPlr_Play_SynchroDeskLever();
    void PawnPlr_Play_SynchroRailSwitchDown();
    void PawnPlr_Play_SynchroLeverDown();
    void PawnPlr_Play_SynchroRailSwitchUp();
    void PawnPlr_Play_SynchroLeverUp();
    void PawnPlr_Play_SynchroButtonOn();
    void PawnPlr_Play_SynchroDeskButtonOn();
    void PawnPlr_DisplaySword(long);
    void PawnPlr_DisplayGun(long);
};
class RS2_Pawn_libs {
public:
    long Pawn_IsAnimFinished();
    float Pawn_GetAnimDuration();
};
class RS2_Hud_libs {
public:
    void RS2_Hud_IngredientTooltips_Off();
};
class RS2_Cam_FPS_libs {
public:
    void CamFPS_StopControlled();
};
// View of RS2_Actionnable_libs (the native object): virtual slots 0..44 in order, so
// the calls use the right vtable offsets. Slots 8..40 are placeholders.
class RS2_Actionnable_libs : public SCR2CPP_BaseModel {
public:
    virtual ~RS2_Actionnable_libs();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39();
    virtual void s40();
    virtual void Actionnable_Activate(long);
    virtual void Actionnable_Reset(long);
    virtual long Actionnable_IsOn();
    virtual long Actionnable_GetType();
    long Actionnable_LookAtFinished();
    void Actionnable_TechDeskWaitForButtonPressed();
    void ActionableSetSnapPoint(object);
};

void* SCR_go_GetNativeObject(SCR* scr);
void* SCR_go_GetUniverseInit();
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
void* SKL_ObjGetByChannel_C(SKL* skl, long ch);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* out);

class RS2_Action_Actionnable_libs : public RS2_Action_Template {
public:
    void* m_vars;        // 0x28
    void* m_initVars;    // 0x2C
    void* m_staticVars;  // 0x30
    long m_actionFuncs;  // 0x34
    RS2_Action_Actionnable_libs(SCR* scr);
    virtual ~RS2_Action_Actionnable_libs();
    virtual void Action_Init();
    virtual void Action_NotifyNewAction(long);
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual void Action_Reinit();
    long Action_Actionnable_Functions_Init(SCR* scr);
    static void Action_Actionnable_Functions_StaticInit();
    static void StaticInit();
    void Init(SCR* scr);
};

void RS2_Action_Actionnable_libs::Action_Init() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Init();
    FLD(long, m_vars, 0x1c) = 0x1f;
    FLD(long, m_vars, 0x94) = -2;
    FLD(long, m_vars, 0x4c) = -2;
    FLD(long, m_vars, 0x90) = -2;
    FLD(long, m_vars, 0x54) = -2;
    FLD(long, m_vars, 0xc8) = -2;
    FLD(long, m_vars, 0x44) = -2;
    FLD(long, m_vars, 0x5c) = -2;
    FLD(long, m_vars, 0x80) = -2;
    FLD(long, m_vars, 0x98) = -2;
    FLD(long, m_vars, 0xa8) = -2;
    FLD(long, m_vars, 0xc0) = -2;
    FLD(long, m_vars, 0xc4) = -2;
    FLD(long, m_vars, 0xcc) = -2;
    FLD(long, m_vars, 0xec) = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe8)))->PC_GetCamera();
}

// NONMATCHING: 87.0% stack frame/temporary layout differs (vector temporaries and reloads of m_vars+0xF8 in the D2C branch)
void RS2_Action_Actionnable_libs::Action_OnEnter() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_OnEnter();
    FLD(void*, m_vars, 0xf0) = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe8)))->PC_GetNearActionnable().m_handle;
    if (FLD(void*, m_vars, 0xf0)) {
        FLD(void*, m_vars, 0xf4) = OBJ_MDFGet_C((OBJ*)FLD(void*, m_vars, 0xf0), 0, 0);
    }
    ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e84)))->RS2_Hud_IngredientTooltips_Off();
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_WMPMixOFF();
    if (FLD(void*, m_vars, 0xf4)) {
        FLD(long, m_vars, 0xfc) = ((RS2_Actionnable_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xf4)))->Actionnable_GetType();
        switch (FLD(long, m_vars, 0xfc)) {
        case 1: case 13: case 14: case 15: {
            if (FLD(long, m_vars, 0xfc) == 13) {
                ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_Play_SynchroDeskLever();
            } else if (FLD(long, m_vars, 0xfc) == 15) {
                ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_Play_TechDeskButtonBg();
            } else {
                if (((RS2_Actionnable_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xf4)))->Actionnable_IsOn()) {
                    if (FLD(long, m_vars, 0xfc) == 0xe) {
                        ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_Play_SynchroRailSwitchDown();
                    } else {
                        ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_Play_SynchroLeverDown();
                    }
                } else {
                    if (FLD(long, m_vars, 0xfc) == 0xe) {
                        ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_Play_SynchroRailSwitchUp();
                    } else {
                        ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_Play_SynchroLeverUp();
                    }
                }
            }
            FLD(void*, m_vars, 0xf8) = SKL_ObjGetByChannel_C((SKL*)OBJ_MDFGet_C((OBJ*)FLD(void*, m_vars, 0xf0), 6, 0), 3);
            object o14;
            o14.m_handle = FLD(void*, m_vars, 0xf8);
            float dur = ((RS2_Pawn_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->Pawn_GetAnimDuration();
            MTH_tt_Vector3 sight;
            OBJ_SightGet_C((OBJ*)FLD(void*, m_vars, 0xf8), &sight);
            vector sv = *(vector*)&sight;
            ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe8)))->PC_StartSynchro(dur, o14, vector(0.0f, 0.0f, 0.0f), sv, 1, 1, 1, 1, 0);
            ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_DisplaySword(0);
            ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_DisplayGun(0);
            FLD(long, m_vars, 0x100) = 1;
            goto L_e2c;
        }
        case 0:
            ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_Play_SynchroButtonOn();
            goto L_d00;
        case 2:
            ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_Play_SynchroDeskButtonOn();
            break;
        default:
            goto L_e2c;
        }
L_d00:
        {
            void* o = OBJ_MDFGet_C((OBJ*)FLD(void*, m_vars, 0xf0), 6, 0);
            if (o) {
                FLD(void*, m_vars, 0xf8) = SKL_ObjGetByChannel_C((SKL*)o, 3);
            }
        }
        if (FLD(void*, m_vars, 0xf8)) {
            object o10;
            o10.m_handle = FLD(void*, m_vars, 0xf8);
            float dur = ((RS2_Pawn_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->Pawn_GetAnimDuration();
            ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe8)))->PC_StartSynchro(dur, o10, vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), 1, 1, 1, 1, 0);
            FLD(long, m_vars, 0x100) = 1;
        } else {
            FLD(long, m_vars, 0x100) = 0;
        }
        ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_DisplaySword(0);
        ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_DisplayGun(0);
    }
L_e2c:
    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe8)))->PC_LockStick(1);
}

long RS2_Action_Actionnable_libs::Action_bUpdate() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_bUpdate();
    if (FLD(long, m_vars, 0x100) != 0) {
        if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe8)))->PC_IsSynchroFinished()) {
            FLD(long, m_vars, 0x100) = 0;
        }
    }
    if (FLD(long, m_vars, 0x100) == 0 && FLD(long, m_vars, 0x104) == 0) {
        object snap;
        snap.m_handle = FLD(void*, m_vars, 0xf8);
        ((RS2_Actionnable_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xf4)))->ActionableSetSnapPoint(snap);
        switch (FLD(long, m_vars, 0xfc)) {
        case 1:
            if (((RS2_Actionnable_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xf4)))->Actionnable_IsOn()) {
                ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_Play_MoveLeverDownUp();
            } else {
                ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_Play_MoveLeverUpDown();
            }
            break;
        case 13:
            ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_Play_MoveDeskLever();
            break;
        case 14:
            if (((RS2_Actionnable_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xf4)))->Actionnable_IsOn()) {
                ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_Play_MoveRailSwitchDownUp();
            } else {
                ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_Play_MoveRailSwitchUpDown();
            }
            break;
        case 0:
            ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_Play_ButtonOn();
            break;
        case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12:
            ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_Play_DeskButtonOn();
            break;
        case 15:
            ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_Play_TechDeskButton();
            ((RS2_Actionnable_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xf4)))->Actionnable_TechDeskWaitForButtonPressed();
            break;
        }
        if (FLD(long, m_vars, 0xfc) != 0xf) {
            ((RS2_Actionnable_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xf4)))->Actionnable_Activate(1);
        }
        FLD(long, m_vars, 0x104) = 1;
    }
    if (FLD(long, m_vars, 0x104) != 0) {
        if (((RS2_Pawn_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->Pawn_IsAnimFinished() != 0 || FLD(long, m_vars, 0x108) != 0) {
            FLD(long, m_vars, 0x108) = 1;
            ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e6c)))->PawnPlr_Play_WaitNeutral();
            if (((RS2_Actionnable_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xf4)))->Actionnable_LookAtFinished()) {
                FLD(long, m_vars, 0x108) = 0;
                ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_StopControlled();
                ((RS2_Cam_FPS_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xec)))->CamFPS_StopControlled();
                return 0;
            }
        }
    }
    return 1;
}

void RS2_Action_Actionnable_libs::Action_Reinit() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Reinit();
    FLD(long, m_vars, 0xf0) = 0;
    FLD(long, m_vars, 0xf4) = 0;
    FLD(long, m_vars, 0xfc) = -1;
    FLD(long, m_vars, 0x100) = 0;
    FLD(long, m_vars, 0x104) = 0;
    FLD(long, m_vars, 0xf8) = 0;
    FLD(long, m_vars, 0x108) = 0;
}

void RS2_Action_Actionnable_libs::Action_NotifyNewAction(long) {
    SCR2CPP_Context ctx(m_scr);
}

RS2_Action_Actionnable_libs::RS2_Action_Actionnable_libs(SCR* scr) : RS2_Action_Template(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_actionFuncs = Action_Actionnable_Functions_Init(scr);
}

RS2_Action_Actionnable_libs::~RS2_Action_Actionnable_libs() {}

void RS2_Action_Actionnable_libs::StaticInit() {
    Action_Actionnable_Functions_StaticInit();
}

void RS2_Action_Actionnable_libs::Init(SCR* scr) {
    m_actionFuncs = Action_Actionnable_Functions_Init(scr);
}

void RS2_Action_Actionnable_libs::Action_Actionnable_Functions_StaticInit() {}

long RS2_Action_Actionnable_libs::Action_Actionnable_Functions_Init(SCR* scr) {
    return 0;
}
