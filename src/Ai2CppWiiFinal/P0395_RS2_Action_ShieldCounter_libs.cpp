#include "ai2cpp/interfaces.h"

void* SCR_go_GetNativeObject(SCR* scr);
float TIME_GetDT_C();

class RS2_Pawn_Player_libs {
public:
    long PawnPlr_GetUseAnimForSlash();
    void PawnPlr_WMPMixOFF();
    void PawnPlr_ShieldCounterStart();
    void PawnPlr_ShieldCounterUpdate();
    float PawnPlr_ShieldCounterPowerGet();
    void PawnPlr_ShieldCounterEnd();
    long PawnPlr_IsMyDamageInstigatorInSight();
};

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
    float Action_GetTimer();
    long Action_Public_Init(SCR*);
    static void Action_Public_StaticInit();
    void Action_ResetStackedAction();
    long Action_functions_Init(SCR*);
    static void Action_functions_StaticInit();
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

class RS2_Action_ShieldCounter_libs : public RS2_Action_Template {
public:
    void* m_vars;   // 0x28
    void* m_initVars;   // 0x2C
    void* m_staticVars;   // 0x30
    long m_ShieldCounter_Functions_Init_34;   // 0x34
    RS2_Action_ShieldCounter_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Action_ShieldCounter_libs();
    virtual void Action_Init();
    virtual void Action_NotifyNewAction(long);
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual void Action_Reinit();
    virtual long Action_GetNextState();
    virtual long Action_GetInterruptingAction(long);
    long Action_ShieldCounter_Functions_Init(SCR*);
    static void Action_ShieldCounter_Functions_StaticInit();
};

void RS2_Action_ShieldCounter_libs::Action_Init() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Init();
    ((long*)m_vars)[7] = 1;
    ((long*)m_vars)[13] = 0x1c;
    ((long*)m_vars)[8] = -1;
    ((long*)m_vars)[19] = 0x26;
    ((long*)m_vars)[32] = 0x2e;
    ((long*)m_vars)[21] = 0x26;
    ((long*)m_vars)[37] = 0x26;
    ((long*)m_vars)[50] = 0x26;
    ((long*)m_vars)[36] = 0x32;
}

void RS2_Action_ShieldCounter_libs::Action_OnEnter() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_OnEnter();
    if (((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0xE4)))->PawnPlr_GetUseAnimForSlash()) {
        ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0xE4)))->PawnPlr_WMPMixOFF();
    }
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0xE4)))->PawnPlr_ShieldCounterStart();
}

long RS2_Action_ShieldCounter_libs::Action_bUpdate() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_bUpdate();
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0xE4)))->PawnPlr_ShieldCounterUpdate();
    *(float*)((char*)m_vars + 0xF8) -= TIME_GetDT_C();
    float power = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0xE4)))->PawnPlr_ShieldCounterPowerGet();
    if (power < 0.0f) {
        return 0;
    }
    if (((long*)m_vars)[4] == 0xc) {
        return 0;
    }
    return 1;
}

void RS2_Action_ShieldCounter_libs::Action_Reinit() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Reinit();
    *(long*)((char*)m_vars + 0xF0) = 0;
    *(long*)((char*)m_vars + 0xF4) = 0;
    *(float*)((char*)m_vars + 0xF8) = 0.0f;
}

long RS2_Action_ShieldCounter_libs::Action_GetNextState() {
    SCR2CPP_Context ctx(m_scr);
    Action_Reinit();
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0xE4)))->PawnPlr_ShieldCounterEnd();
    if (((long*)m_vars)[4] != -1) {
        long old = ((long*)m_vars)[4];
        ((long*)m_vars)[4] = -1;
        long nxt = *(long*)((char*)m_vars + 0x1c + old * 4);
        return nxt;
    }
    return 0x1e;
}

// NONMATCHING: 99.9% cror/bne vs beq opcode only at the float compare
void RS2_Action_ShieldCounter_libs::Action_NotifyNewAction(long id) {
    SCR2CPP_Context ctx(m_scr);
    if (id != -1) {
        if (((long*)m_vars)[7 + id] != -1) {
            if (*(float*)((char*)m_vars + 0x18) >= *(float*)((char*)m_vars + 0x4)) {
            } else {
                if (id == 1) {
                    if (((long*)m_vars)[4] == -1) {
                        goto SETIT;
                    }
                }
                if (id == 1 || id == 6) {
                    goto DONE;
                }
            SETIT:
                ((long*)m_vars)[4] = id;
            DONE:;
            }
        }
    }
}

long RS2_Action_ShieldCounter_libs::Action_GetInterruptingAction(long id) {
    SCR2CPP_Context ctx(m_scr);
    long v = *(long*)((char*)m_vars + 0x1c + id * 4);
    if (v != -1) {
        if (v == 0x26) {
            if (((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_vars + 0xE4)))->PawnPlr_IsMyDamageInstigatorInSight()) {
                return 0x26;
            }
            if (id == 0x1e) {
                return 0x25;
            }
            if (id == 0x2b) {
                return 0xa;
            }
            return 0x1d;
        }
        return v;
    }
    long rv = RS2_Action_Template_libs::Action_GetInterruptingAction(id);
    return rv;
}

// __ct__29RS2_Action_ShieldCounter_libsFP3SCR
RS2_Action_ShieldCounter_libs::RS2_Action_ShieldCounter_libs(SCR* scr) : RS2_Action_Template(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_ShieldCounter_Functions_Init_34 = Action_ShieldCounter_Functions_Init(scr);
}

// __dt__29RS2_Action_ShieldCounter_libsFv
RS2_Action_ShieldCounter_libs::~RS2_Action_ShieldCounter_libs() {}

// StaticInit__29RS2_Action_ShieldCounter_libsFv
void RS2_Action_ShieldCounter_libs::StaticInit() {
    Action_ShieldCounter_Functions_StaticInit();
}

// Init__29RS2_Action_ShieldCounter_libsFP3SCR
void RS2_Action_ShieldCounter_libs::Init(SCR* scr) {
    m_ShieldCounter_Functions_Init_34 = Action_ShieldCounter_Functions_Init(scr);
}

// Action_ShieldCounter_Functions_StaticInit__29RS2_Action_ShieldCounter_libsFv
void RS2_Action_ShieldCounter_libs::Action_ShieldCounter_Functions_StaticInit() {
}

// Action_ShieldCounter_Functions_Init__29RS2_Action_ShieldCounter_libsFP3SCR
long RS2_Action_ShieldCounter_libs::Action_ShieldCounter_Functions_Init(SCR* scr) {
    return 0;
}
