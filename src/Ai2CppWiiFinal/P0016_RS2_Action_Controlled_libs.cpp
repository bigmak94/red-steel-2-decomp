#include "ai2cpp/scr2cpp.h"

// Forward declarations of classes whose members are called from this file.
class RS2_Pawn_Player_libs {
public:
    void PawnPlr_DisplaySword(long);
    void PawnPlr_DisplayGun(long);
    void PawnPlr_StartControlled(long);
    void PawnPlr_StopControlled();
    void PawnPlr_Play_MoveLeverDownUp();
    void PawnPlr_Play_MoveLeverUpDown();
};
class RS2_PlayerController_libs {
public:
    void PC_LockStick(long);
    SCR* PC_GetCamera();
    object PC_GetActionnableObj();
};
class RS2_Cam_FPS_libs {
public:
    void CamFPS_StartControlled(long);
    void CamFPS_StopControlled();
};
class RS2_Pawn_libs {
public:
    long Pawn_IsAnimFinished();
};

// Calls a virtual slot of a native object (vptr at +4): used for the indirect calls.
class RS2_VCall : public SCR2CPP_BaseModel {
public:
    virtual long v0();
    virtual long v1();
    virtual long v2();
    virtual long v3();
    virtual long v4();
    virtual long v5();
    virtual long v6();
    virtual long v7();
    virtual long v8();
    virtual long v9();
    virtual long v10();
    virtual long v11();
    virtual long v12();
    virtual long v13();
    virtual long v14();
    virtual long v15();
    virtual long v16();
    virtual long v17();
    virtual long v18();
    virtual long v19();
    virtual long v20();
    virtual long v21();
    virtual long v22();
    virtual long v23();
    virtual long v24();
    virtual long v25();
    virtual long v26();
    virtual long v27();
    virtual long v28();
    virtual long v29();
    virtual long v30();
    virtual long v31();
    virtual long v32();
    virtual long v33();
    virtual void w34(long);
    virtual long v35();
    virtual long v36();
};

void* SCR_go_GetNativeObject(SCR* scr);
OBJ* OBJ_MDFGet_C(OBJ* o, long a, long b);

// Base classes (declared only; defined in other translation units).
class RS2_Action_Template_libs : public SCR2CPP_BaseModel {
public:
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
};

class RS2_Action_Controlled_libs : public RS2_Action_Template {
public:
    char m_pad8[0x20];     // 0x8: RS2_Action_Template members
    void* m_vars;          // 0x28
    void* m_initVars;      // 0x2C
    void* m_staticVars;    // 0x30
    void* m_functions;     // 0x34
    RS2_Action_Controlled_libs(SCR* scr);
    virtual ~RS2_Action_Controlled_libs();
    virtual void Action_Init();
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    static void Controlled_Functions_StaticInit();
    void* Controlled_Functions_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

#define VW(off) (*(long*)((char*)m_vars + (off)))
#define NAT(off) (SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_vars + (off))))

void RS2_Action_Controlled_libs::Action_Init() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Init();
    VW(0x1c) = 0x1f;
    VW(0x24) = 8;
    VW(0x28) = 2;
    VW(0x2c) = 0xf;
    VW(0x20) = 1;
    *(SCR**)((char*)m_vars + 0xec) = ((RS2_PlayerController_libs*)NAT(0xe8))->PC_GetCamera();
}

// NONMATCHING: 99.9% stack frame 0x30 vs 0x20 (SCR2CPP_Context slot offset); code otherwise identical
void RS2_Action_Controlled_libs::Action_OnEnter() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_OnEnter();
    ((RS2_PlayerController_libs*)NAT(0xe8))->PC_LockStick(1);
    ((RS2_Pawn_Player_libs*)NAT(0xe4))->PawnPlr_DisplaySword(0);
    ((RS2_Pawn_Player_libs*)NAT(0xe4))->PawnPlr_DisplayGun(0);
    ((RS2_Pawn_Player_libs*)NAT(0xe4))->PawnPlr_StartControlled(0);
    ((RS2_Cam_FPS_libs*)NAT(0xec))->CamFPS_StartControlled(0);
    OBJ* ob = OBJ_MDFGet_C((OBJ*)((RS2_PlayerController_libs*)NAT(0xe8))->PC_GetActionnableObj().m_handle, 0, 0);
    if (((RS2_VCall*)SCR_go_GetNativeObject((SCR*)ob))->v36()) {
        ((RS2_Pawn_Player_libs*)NAT(0xe4))->PawnPlr_Play_MoveLeverDownUp();
    } else {
        ((RS2_Pawn_Player_libs*)NAT(0xe4))->PawnPlr_Play_MoveLeverUpDown();
    }
    ((RS2_VCall*)SCR_go_GetNativeObject((SCR*)ob))->w34(1);
}

long RS2_Action_Controlled_libs::Action_bUpdate() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_bUpdate();
    if (((RS2_Pawn_libs*)NAT(0xe4))->Pawn_IsAnimFinished()) {
        ((RS2_Pawn_Player_libs*)NAT(0xe4))->PawnPlr_StopControlled();
        ((RS2_Cam_FPS_libs*)NAT(0xec))->CamFPS_StopControlled();
        return 0;
    }
    return 1;
}

RS2_Action_Controlled_libs::RS2_Action_Controlled_libs(SCR* scr) : RS2_Action_Template(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_functions = Controlled_Functions_Init(scr);
}

RS2_Action_Controlled_libs::~RS2_Action_Controlled_libs() {
}

void RS2_Action_Controlled_libs::StaticInit() {
    Controlled_Functions_StaticInit();
}

void RS2_Action_Controlled_libs::Init(SCR* scr) {
    m_functions = Controlled_Functions_Init(scr);
}

void RS2_Action_Controlled_libs::Controlled_Functions_StaticInit() {
}

void* RS2_Action_Controlled_libs::Controlled_Functions_Init(SCR* scr) {
    return 0;
}
