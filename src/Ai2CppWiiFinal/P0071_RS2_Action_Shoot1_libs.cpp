#include "ai2cpp/interfaces.h"

class RS2_Action_Template_libs : public SCR2CPP_BaseModel {
public:
    char m_pad8[0x20];   // 0x8
    RS2_Action_Template_libs(SCR* scr);
    virtual ~RS2_Action_Template_libs();
    virtual void Action_Init();
    virtual void Action_NotifyNewAction(long);
    virtual void Action_NotifyNewIdle(long);
    virtual vector Action_OnEnter();
    virtual long Action_bUpdate();
    virtual void Action_Reinit();
    virtual long Action_GetNextState();
    virtual long Action_GetInterruptingAction(long);
};

class RS2_Action_Template : public RS2_Action_Template_libs {
public:
    RS2_Action_Template(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Action_Template();
};

void* SCR_go_GetNativeObject(SCR* scr);

class RS2_PlayerController_libs {
public:
    void* PC_GetCamera();
};

class RS2_Pawn_Player_libs {
public:
    void* PawnPlr_GetGun();
};

class RS2_Weapon_libs {
public:
    float Weapon_GetRateOfFire();
    long Weapon_IsAuto();
};

class RS2_Action_Shoot1_libs : public RS2_Action_Template {
public:
    void* m_vars;          // 0x28
    void* m_initVars;      // 0x2C
    void* m_staticVars;    // 0x30
    void* m_functions;     // 0x34
    RS2_Action_Shoot1_libs(SCR* scr);
    virtual ~RS2_Action_Shoot1_libs();
    virtual void Action_Init();
    virtual void Action_NotifyNewAction(long);
    virtual vector Action_OnEnter();
    virtual long Action_bUpdate();
    virtual void Action_Reinit();
    virtual long Action_GetNextState();
    static void Shoot1_Functions_StaticInit();
    void* Shoot1_Functions_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

#define SH1_VAR(off) (*(long*)((char*)m_vars + (off)))
#define SH1_PLAYER() ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)SH1_VAR(0xe4)))
#define SH1_WEAPON(pl) ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)(pl)->PawnPlr_GetGun()))

// Action_Init__22RS2_Action_Shoot1_libsFv
void RS2_Action_Shoot1_libs::Action_Init() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Init();
    SH1_VAR(0x1c) = 0;
    SH1_VAR(0x34) = 0x1c;
    SH1_VAR(0x28) = 2;
    SH1_VAR(0x20) = 0;
    SH1_VAR(0x40) = 0x1e;
    SH1_VAR(0x50) = 0x23;
    SH1_VAR(0x4c) = 0x1d;
    SH1_VAR(0x54) = 0x1d;
    SH1_VAR(0x60) = 2;
    SH1_VAR(0x64) = 0x29;
    SH1_VAR(0x84) = 0x13;
    SH1_VAR(0x70) = 0x2c;
    SH1_VAR(0x30) = 0x12;
    SH1_VAR(0x88) = 0x30;
    SH1_VAR(0x78) = 0x35;
    SH1_VAR(0xb0) = 3;
    SH1_VAR(0xb4) = 5;
    SH1_VAR(0x74) = 0x2d;
    SH1_VAR(0xec) = (long)((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)SH1_VAR(0xe8)))->PC_GetCamera();
}

// Action_Reinit__22RS2_Action_Shoot1_libsFv
void RS2_Action_Shoot1_libs::Action_Reinit() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Reinit();
    SH1_VAR(0xfc) = 0;
    SH1_VAR(0xf8) = 0;
}

// Action_NotifyNewAction__22RS2_Action_Shoot1_libsFl
void RS2_Action_Shoot1_libs::Action_NotifyNewAction(long a) {
    SCR2CPP_Context ctx(m_scr);
    float rof = SH1_WEAPON(SH1_PLAYER())->Weapon_GetRateOfFire();
    if (a != -1) {
        if (((long*)((char*)m_vars + 0x1c))[a] != -1) {
            if (*(float*)((char*)m_vars + 0x18) >= rof - 0.2f) {
                long isAuto = SH1_WEAPON(SH1_PLAYER())->Weapon_IsAuto();
                if (a == 0x11 && isAuto) goto set;
                if (a == 0x11) goto end;
                set:
                SH1_VAR(0x10) = a;
                end:;
            }
        }
    }
}
