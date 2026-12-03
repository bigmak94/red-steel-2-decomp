#include "ai2cpp/interfaces.h"

class RS2_Pawn_Player_libs {
public:
    void PawnPlr_WMPMixOFF();
    void PawnPlr_SwitchToWeapon(long);
    void PawnPlr_Play_Draw();
    void PawnPlr_ResetUpdatePanGun();
    void PawnPlr_DisplaySword(long);
    void PawnPlr_DisplayGun(long);
};

class RS2_PlayerController_libs {
public:
    long PC_GetGunSelectionRequest();
};

class RS2_Pawn_libs {
public:
    long Pawn_IsAnimFinished();
};

void* SCR_go_GetNativeObject(SCR* scr);

// Base classes (defined in other translation units).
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

class RS2_Action_DrawGun_libs : public RS2_Action_Template {
public:
    void* m_vars;          // 0x28
    void* m_initVars;      // 0x2C
    void* m_staticVars;    // 0x30
    void* m_functions;     // 0x34
    RS2_Action_DrawGun_libs(SCR* scr);
    virtual ~RS2_Action_DrawGun_libs();
    virtual void Action_Init();
    virtual void Action_NotifyNewAction(long);
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    static void DrawGun_Functions_StaticInit();
    void* DrawGun_Functions_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

#define VW(off) (*(long*)((char*)m_vars + (off)))
#define VF(off) (*(float*)((char*)m_vars + (off)))
#define NAT(off) (SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_vars + (off))))

void RS2_Action_DrawGun_libs::Action_Init() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Init();
    VW(0x1c) = 0;
    VW(0x20) = 1;
    VW(0x40) = 0x1e;
    VW(0x54) = 0x22;
    VW(0x28) = 2;
    VW(0x2c) = 0xf;
    VW(0x4c) = 0x1d;
    VW(0x34) = 0x1c;
    VW(0x74) = 0x2d;
    VW(0x5c) = 0x28;
    VW(0x44) = 0x20;
    VW(0x64) = 0x29;
    VW(0x70) = 0x2c;
    VW(0x84) = 0x13;
    VW(0x30) = 0x12;
    VW(0x88) = 0x30;
    VW(0x78) = 0x35;
    VW(0xc0) = 0x3b;
}

void RS2_Action_DrawGun_libs::Action_OnEnter() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_OnEnter();
    ((RS2_Pawn_Player_libs*)NAT(0xe4))->PawnPlr_WMPMixOFF();
    long req = ((RS2_PlayerController_libs*)NAT(0xe8))->PC_GetGunSelectionRequest();
    ((RS2_Pawn_Player_libs*)NAT(0xe4))->PawnPlr_SwitchToWeapon(req);
    ((RS2_Pawn_Player_libs*)NAT(0xe4))->PawnPlr_Play_Draw();
    ((RS2_Pawn_Player_libs*)NAT(0xe4))->PawnPlr_ResetUpdatePanGun();
    ((RS2_Pawn_Player_libs*)NAT(0xe4))->PawnPlr_DisplaySword(0);
    ((RS2_Pawn_Player_libs*)NAT(0xe4))->PawnPlr_DisplayGun(1);
}

long RS2_Action_DrawGun_libs::Action_bUpdate() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_bUpdate();
    if (VW(0x10) != -1 || ((RS2_Pawn_libs*)NAT(0xe4))->Pawn_IsAnimFinished()) {
        return 0;
    }
    return 1;
}

// NONMATCHING: 99% first float compare branch sense (bne/beq) differs
void RS2_Action_DrawGun_libs::Action_NotifyNewAction(long a) {
    SCR2CPP_Context ctx(m_scr);
    if (a != -1) {
        if (*(long*)((char*)m_vars + 0x1c + a * 4) != -1) {
            float v = VF(0x18);
            if (v >= VF(0x4)) {
            } else {
                if (a == 0x26) {
                    if (v > 0.8f) {
                        VW(0x10) = a;
                    }
                }
            }
        }
    }
}

RS2_Action_DrawGun_libs::RS2_Action_DrawGun_libs(SCR* scr) : RS2_Action_Template(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_functions = DrawGun_Functions_Init(scr);
}

RS2_Action_DrawGun_libs::~RS2_Action_DrawGun_libs() {
}

void RS2_Action_DrawGun_libs::StaticInit() {
    DrawGun_Functions_StaticInit();
}

void RS2_Action_DrawGun_libs::Init(SCR* scr) {
    m_functions = DrawGun_Functions_Init(scr);
}

void RS2_Action_DrawGun_libs::DrawGun_Functions_StaticInit() {
}

void* RS2_Action_DrawGun_libs::DrawGun_Functions_Init(SCR* scr) {
    return 0;
}
