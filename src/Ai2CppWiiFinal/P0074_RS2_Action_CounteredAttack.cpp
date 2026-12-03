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

class RS2_Action_CounteredAttack : public RS2_Action_CounteredAttack_libs {
public:
    void* m_vars;        // 0x38
    void* m_initVars;    // 0x3C
    void* m_staticVars;  // 0x40
    RS2_Action_CounteredAttack(SCR* scr);
    virtual ~RS2_Action_CounteredAttack();
    static RS2_Action_CounteredAttack* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
};

RS2_Action_CounteredAttack::RS2_Action_CounteredAttack(SCR* scr) : RS2_Action_CounteredAttack_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_Action_CounteredAttack::~RS2_Action_CounteredAttack() {}

RS2_Action_CounteredAttack* RS2_Action_CounteredAttack::Create(SCR* scr) {
    return new RS2_Action_CounteredAttack(scr);
}

void RS2_Action_CounteredAttack::StaticInit() {
    RS2_Action_CounteredAttack_libs::StaticInit();
}

void RS2_Action_CounteredAttack::Init(SCR* scr) {}

Damage_LIB* RS2_Action_CounteredAttack::Cast_Damage_LIB() {}
CheckPoint_LIB* RS2_Action_CounteredAttack::Cast_CheckPoint_LIB() {}
Message_LIB* RS2_Action_CounteredAttack::Cast_Message_LIB() {}
Ingredient_LIB* RS2_Action_CounteredAttack::Cast_Ingredient_LIB() {}
Quest_LIB* RS2_Action_CounteredAttack::Cast_Quest_LIB() {}
