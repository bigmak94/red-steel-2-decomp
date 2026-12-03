#include "ai2cpp/interfaces.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

extern unsigned long lbl_1_bss_2E0;
long OBJ_GetModifier(SCR* scr, object a, object b, unsigned long mask);
void* SCR_go_GetNativeObject(SCR* scr);

class RS2_PlayerController_libs {
public:
    void PC_LockStick(long);
    void PC_TriggerLock_Forced(object o);
};

class RS2_Pawn_Player_libs {
public:
    void PawnPlr_CounteredStart();
    void PawnPlr_WMPMixOFF();
    void PawnPlr_Attackable(long a, float b);
};

class RS2_Pawn_libs {
public:
    object Pawn_GetLastDamageInstigator();
    long Pawn_IsAnimFinished();
};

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

class RS2_Action_CounteredAttack_libs : public RS2_Action_Template {
public:
    void* m_vars;        // 0x28
    void* m_initVars;    // 0x2C
    void* m_staticVars;  // 0x30
    long m_countered;    // 0x34
    RS2_Action_CounteredAttack_libs(SCR* scr);
    virtual ~RS2_Action_CounteredAttack_libs();
    virtual void Action_Init();
    virtual void Action_NotifyNewAction(long a);
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual void Action_Reinit();
    virtual long Action_GetNextState();
    static void CounteredAttack_Functions_StaticInit();
    long CounteredAttack_Functions_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

void RS2_Action_CounteredAttack_libs::Action_Init() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Init();
    FLD(long, m_vars, 0x1c) = 1;
    FLD(long, m_vars, 0x78) = 0x35;
    FLD(long, m_vars, 0x28) = 2;
    FLD(long, m_vars, 0x20) = -1;
}

void RS2_Action_CounteredAttack_libs::Action_OnEnter() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_OnEnter();
    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe8)))->PC_LockStick(1);
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_CounteredStart();
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_WMPMixOFF();
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_Attackable(0, 0.0f);
    object instig = ((RS2_Pawn_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->Pawn_GetLastDamageInstigator();
    if (OBJ_GetModifier(m_scr, *(object*)&m_obj, instig, lbl_1_bss_2E0)) {
        ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe8)))->PC_TriggerLock_Forced(instig);
    }
}

long RS2_Action_CounteredAttack_libs::Action_bUpdate() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_bUpdate();
    if (((RS2_Pawn_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->Pawn_IsAnimFinished()) {
        return 0;
    }
    return 1;
}

void RS2_Action_CounteredAttack_libs::Action_Reinit() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Reinit();
    FLD(long, m_vars, 0xec) = 0;
    FLD(float, m_vars, 0xf4) = 0.0f;
    FLD(long, m_vars, 0xf0) = 0;
    FLD(float, m_vars, 0xf8) = 0.0f;
    FLD(long, m_vars, 0xfc) = 0;
}

// NONMATCHING: 99.1% idx/vars register assignment swapped (r3/r4) in the m_vars[0x10] read
long RS2_Action_CounteredAttack_libs::Action_GetNextState() {
    SCR2CPP_Context ctx(m_scr);
    long old;
    long nxt;
    Action_Reinit();
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, m_vars, 0xe4)))->PawnPlr_Attackable(1, 0.0f);
    if (FLD(long, m_vars, 0x10) != -1) {
        old = FLD(long, m_vars, 0x10);
        FLD(long, m_vars, 0x10) = -1;
        nxt = *(long*)((char*)m_vars + 0x1c + old * 4);
        return nxt;
    }
    return 0;
}

void RS2_Action_CounteredAttack_libs::Action_NotifyNewAction(long a) {
    SCR2CPP_Context ctx(m_scr);
    if (a != -1) {
        if (*(long*)((char*)m_vars + a * 4 + 0x1c) != -1) {
            if (FLD(float, m_vars, 0x18) > FLD(float, m_vars, 0x4)) {
                if (a == 1 && FLD(long, m_vars, 0x10) == -1) goto STORE_A;
                if (a == 1) goto END_A;
            STORE_A:
                FLD(long, m_vars, 0x10) = a;
            END_A:;
            }
        }
    }
}

RS2_Action_CounteredAttack_libs::RS2_Action_CounteredAttack_libs(SCR* scr) : RS2_Action_Template(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_countered = CounteredAttack_Functions_Init(scr);
}

RS2_Action_CounteredAttack_libs::~RS2_Action_CounteredAttack_libs() {}

void RS2_Action_CounteredAttack_libs::StaticInit() {
    CounteredAttack_Functions_StaticInit();
}

void RS2_Action_CounteredAttack_libs::Init(SCR* scr) {
    m_countered = CounteredAttack_Functions_Init(scr);
}

void RS2_Action_CounteredAttack_libs::CounteredAttack_Functions_StaticInit() {
    lbl_1_bss_2E0 = 0x10000119;
}

long RS2_Action_CounteredAttack_libs::CounteredAttack_Functions_Init(SCR* scr) {
    return 0;
}
