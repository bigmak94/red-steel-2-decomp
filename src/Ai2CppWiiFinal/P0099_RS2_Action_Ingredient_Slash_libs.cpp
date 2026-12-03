#include "ai2cpp/interfaces.h"

// Layout chain (classgen + vtables), declared locally.
class RS2_Action_Template_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    void* m_Action_functions_Init_14;
    void* m_Action_Public_Init_18;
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
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    virtual ~RS2_Action_Template();
};

class RS2_Action_Ingredient_libs : public RS2_Action_Template {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    void* m_Ingredient_Functions_Init_34;
    RS2_Action_Ingredient_libs(SCR* scr);
    virtual ~RS2_Action_Ingredient_libs();
    virtual void Action_Init();
    virtual void Action_NotifyNewAction(long);
    virtual void Action_NotifyNewIdle(long);
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual void Action_Reinit();
    virtual long Action_GetNextState();
    void Action_Ingredient_EditSnap();
    void Action_Ingredient_StopControlled();
    void Action_Ingredient_StartSnap(long, long);
};

class RS2_Action_Ingredient : public RS2_Action_Ingredient_libs {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    RS2_Action_Ingredient(SCR* scr);
    virtual ~RS2_Action_Ingredient();
};

// External helpers (declared only).
extern unsigned long lbl_1_bss_390;
void* SCR_go_GetNativeObject(SCR* scr);
long SCR_HasLib_C(SCR* scr, unsigned long lib);
void Debug_TraceString(SCR* scr, object o, char* s);
struct MDF;
OBJ* MDF_OwnerGet_C(MDF* mdf);
long OBJ_MDFGet_C(OBJ* o, long a, long b);

class RS2_PlayerController_libs {
public:
    void PC_SetLockIngredient(long);
    void PC_AttackStart();
    SCR* PC_GetNearIngredient();
    long PC_IsSynchroFinished();
    void PC_LockStick(long);
    void PC_CancelSynchro();
    SCR* PC_GetCamera();
    void PC_DisableSwordCursor();
};

class RS2_Pawn_Player_libs {
public:
    void PawnPlr_SlashIngredientStart();
    void PawnPlr_SlashUpdate();
    void PawnPlr_SlashEnd();
    long PawnPlr_IsSlashFinished();
    void PawnPlr_DeactivateArmProceduralRotation();
    void PawnPlr_ResetKatanaPosing();
    void PawnPlr_DeactivatePosingBreath();
    void PawnPlr_WaitKatanaEnd();
};

class RS2_Cam_FPS_libs {
public:
    void CamFPS_StopProceduralSlash(float);
};

// Accessors into the vars block (m_vars = object word at 0x44 of the model).
#define VARL(off) (*(long*)((char*)m_vars + (off)))
#define VARF(off) (*(float*)((char*)m_vars + (off)))
#define NATIVE(h) SCR_go_GetNativeObject((SCR*)(h))
#define PCO(h) ((RS2_PlayerController_libs*)NATIVE(h))
#define PAWN(h) ((RS2_Pawn_Player_libs*)NATIVE(h))
#define CAM(h) ((RS2_Cam_FPS_libs*)NATIVE(h))
#define INGR(h) (((SCR2CPP_BaseModel*)NATIVE(h))->Cast_Ingredient_LIB())
static char lbl_1_rodata_1C50[] = "ERROR: RS2_Action_Ingredient::m_mCurIngredient has no Ingredient Lib";
#define ERR_INGR lbl_1_rodata_1C50

class RS2_Action_Ingredient_Slash_libs : public RS2_Action_Ingredient {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    long m_Ingredient_Slash_Functions_Init_50;
    RS2_Action_Ingredient_Slash_libs(SCR* scr);
    virtual ~RS2_Action_Ingredient_Slash_libs();
    virtual void Action_Init();
    virtual void Action_NotifyNewAction(long);
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual void Action_Reinit();
    virtual long Action_GetNextState();
    static void Ingredient_Slash_Functions_StaticInit();
    long Ingredient_Slash_Functions_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

// Action_Init__32RS2_Action_Ingredient_Slash_libsFv
void RS2_Action_Ingredient_Slash_libs::Action_Init() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Init();
    VARL(0x1c) = 0x30;
    VARL(0x34) = 0x31;
    VARL(0x88) = 0x30;
    VARL(0x8c) = 0x1f;
    VARL(0xa0) = 0x1f;
    VARL(0xf0) = OBJ_MDFGet_C(MDF_OwnerGet_C((MDF*)VARL(0xe4)), 0x15, 0);
    VARF(0x4) = 0.3f;
    VARF(0x0) = 0.6f;
}

// Action_OnEnter__32RS2_Action_Ingredient_Slash_libsFv
void RS2_Action_Ingredient_Slash_libs::Action_OnEnter() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_OnEnter();
    PCO(VARL(0xe8))->PC_SetLockIngredient(1);
    PCO(VARL(0xe8))->PC_AttackStart();
    PAWN(VARL(0xe4))->PawnPlr_SlashIngredientStart();
    SCR* ing = PCO(VARL(0xe8))->PC_GetNearIngredient();
    VARL(0xf8) = (long)ing;
    if (VARL(0xf8) == 0 || !SCR_HasLib_C((SCR*)VARL(0xf8), lbl_1_bss_390)) {
        Debug_TraceString(m_scr, *(object*)&m_obj, ERR_INGR);
        return;
    }
    if (!PCO(VARL(0xe8))->PC_IsSynchroFinished()) {
        Action_Ingredient_EditSnap();
        VARL(0x128) = 1;
    }
    PCO(VARL(0xe8))->PC_LockStick(1);
    if (INGR(VARL(0xf8))->LibIngredient_IsSnapNeeded()) {
        VARL(0x12c) = 1;
    }
    if (INGR(VARL(0xf8))->LibIngredient_IsCamSnapNeeded()) {
        VARL(0x130) = 1;
    }
    if (INGR(VARL(0xf8))->LibIngredient_IsCamLockNeeded()) {
        VARL(0x138) = 1;
    }
    if (INGR(VARL(0xf8))->LibIngredient_IsPosLockNeeded()) {
        VARL(0x134) = 1;
    }
}

// NONMATCHING: 99.9% branch sense on the (ge) float compare of the early-out; other code matches
// Action_NotifyNewAction__32RS2_Action_Ingredient_Slash_libsFl
void RS2_Action_Ingredient_Slash_libs::Action_NotifyNewAction(long a) {
    SCR2CPP_Context ctx(m_scr);
    if (VARL(0xf8) == 0 || !SCR_HasLib_C((SCR*)VARL(0xf8), lbl_1_bss_390)) {
        Debug_TraceString(m_scr, *(object*)&m_obj, ERR_INGR);
        return;
    }
    if (a == 6) {
        if (INGR(VARL(0xf8))->LibIngredient_IsComplete()) {
            return;
        }
    }
    if (a != -1) {
        if (((long*)((char*)m_vars + 0x1c))[a] != -1) {
            if (VARF(0x18) >= VARF(0x4)) {
                goto NOTIFY_END;
            }
            if (a == 6 && VARL(0x128) != 0) {
                return;
            }
            VARL(0x10) = a;
        }
    }
NOTIFY_END:
    ;
}

// NONMATCHING: 99.8% float constant pool labels (@F_cdcc4c3e named by value in the original)
// Action_bUpdate__32RS2_Action_Ingredient_Slash_libsFv
long RS2_Action_Ingredient_Slash_libs::Action_bUpdate() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_bUpdate();
    if (VARL(0xf8) == 0 || !SCR_HasLib_C((SCR*)VARL(0xf8), lbl_1_bss_390)) {
        Debug_TraceString(m_scr, *(object*)&m_obj, ERR_INGR);
        return 0;
    }
    if (VARL(0x10) == 0x1b || VARL(0x10) == -1) {
        goto CONT_UPDATE;
    }
    if (VARF(0x18) >= VARF(0x0)) {
        goto CONT_UPDATE;
    }
    return 0;
CONT_UPDATE:
    PAWN(VARL(0xe4))->PawnPlr_SlashUpdate();
    if (VARF(0x18) > 0.2f && VARL(0x140) == 0) {
        PAWN(VARL(0xe4))->PawnPlr_SlashEnd();
        VARL(0x140) = 1;
    }
    if (VARL(0x140) == 0) {
        if (PAWN(VARL(0xe4))->PawnPlr_IsSlashFinished() && VARF(0x18) > 0.2f) {
            goto END_SLASH;
        }
    }
    if (VARL(0x140) == 0) {
        goto AFTER_SLASH;
    }
    if (!(VARF(0x18) > 0.6f)) {
        goto AFTER_SLASH;
    }
END_SLASH:
    PAWN(VARL(0xe4))->PawnPlr_SlashEnd();
    VARL(0x140) = 0;
    return 0;
AFTER_SLASH:
    if (PCO(VARL(0xe8))->PC_IsSynchroFinished() && VARL(0x128) != 0) {
        VARL(0x128) = 0;
    }
    if (INGR(VARL(0xf8))->LibIngredient_IsNewSnapNeeded() && VARL(0x128) == 0) {
        Action_Ingredient_StartSnap(VARL(0x12c), VARL(0x130));
        VARL(0x128) = 1;
    }
    return 1;
}

// Action_Reinit__32RS2_Action_Ingredient_Slash_libsFv
void RS2_Action_Ingredient_Slash_libs::Action_Reinit() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Ingredient_libs::Action_Reinit();
    VARL(0x140) = 0;
}

// Action_GetNextState__32RS2_Action_Ingredient_Slash_libsFv
long RS2_Action_Ingredient_Slash_libs::Action_GetNextState() {
    SCR2CPP_Context ctx(m_scr);
    if (VARL(0xf8) == 0 || !SCR_HasLib_C((SCR*)VARL(0xf8), lbl_1_bss_390)) {
        Debug_TraceString(m_scr, *(object*)&m_obj, ERR_INGR);
        return -1;
    }
    Action_Reinit();
    PAWN(VARL(0xe4))->PawnPlr_SlashEnd();
    PAWN(VARL(0xe4))->PawnPlr_DeactivateArmProceduralRotation();
    CAM(PCO(VARL(0xe8))->PC_GetCamera())->CamFPS_StopProceduralSlash(0.5f);
    if (INGR(VARL(0xf8))->LibIngredient_IsComplete()) {
        PCO(VARL(0xe8))->PC_CancelSynchro();
        Action_Ingredient_StopControlled();
        INGR(VARL(0xf8))->LibIngredient_MinigameStop();
        PCO(VARL(0xe8))->PC_SetLockIngredient(0);
    }
    if (VARL(0x10) == 0x1c) {
        PCO(VARL(0xe8))->PC_CancelSynchro();
        Action_Ingredient_StopControlled();
        INGR(VARL(0xf8))->LibIngredient_MinigameExit();
        PCO(VARL(0xe8))->PC_SetLockIngredient(0);
    }
    PAWN(VARL(0xe4))->PawnPlr_ResetKatanaPosing();
    PCO(VARL(0xe8))->PC_DisableSwordCursor();
    PAWN(VARL(0xe4))->PawnPlr_DeactivatePosingBreath();
    PAWN(VARL(0xe4))->PawnPlr_WaitKatanaEnd();
    if (VARL(0x10) != 6 && VARL(0x10) != 0x1b && VARL(0x10) != -1) {
        PCO(VARL(0xe8))->PC_CancelSynchro();
        Action_Ingredient_StopControlled();
    }
    long next = RS2_Action_Template_libs::Action_GetNextState();
    return next;
}

// __ct__32RS2_Action_Ingredient_Slash_libsFP3SCR
RS2_Action_Ingredient_Slash_libs::RS2_Action_Ingredient_Slash_libs(SCR* scr) : RS2_Action_Ingredient(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_Ingredient_Slash_Functions_Init_50 = Ingredient_Slash_Functions_Init(scr);
}

// __dt__32RS2_Action_Ingredient_Slash_libsFv
RS2_Action_Ingredient_Slash_libs::~RS2_Action_Ingredient_Slash_libs() {}

// StaticInit__32RS2_Action_Ingredient_Slash_libsFv
void RS2_Action_Ingredient_Slash_libs::StaticInit() { Ingredient_Slash_Functions_StaticInit(); }

// Init__32RS2_Action_Ingredient_Slash_libsFP3SCR
void RS2_Action_Ingredient_Slash_libs::Init(SCR* scr) {
    m_Ingredient_Slash_Functions_Init_50 = Ingredient_Slash_Functions_Init(scr);
}

// Ingredient_Slash_Functions_StaticInit__32RS2_Action_Ingredient_Slash_libsFv
void RS2_Action_Ingredient_Slash_libs::Ingredient_Slash_Functions_StaticInit() {
    lbl_1_bss_390 = 0x1a3039f8;
}

// Ingredient_Slash_Functions_Init__32RS2_Action_Ingredient_Slash_libsFP3SCR
long RS2_Action_Ingredient_Slash_libs::Ingredient_Slash_Functions_Init(SCR* scr) {
    return 0;
}
