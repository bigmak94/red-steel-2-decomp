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

class RS2_Action_Door_Device : public RS2_Action_Door_Device_libs {
public:
    void* m_vars;   // 0x38
    void* m_initVars;   // 0x3C
    void* m_staticVars;   // 0x40
    RS2_Action_Door_Device(SCR* scr);
    virtual ~RS2_Action_Door_Device();
    static RS2_Action_Door_Device* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB() {}
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() {}
    virtual Message_LIB* Cast_Message_LIB() {}
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Quest_LIB* Cast_Quest_LIB() {}
};

// __ct__22RS2_Action_Door_DeviceFP3SCR
RS2_Action_Door_Device::RS2_Action_Door_Device(SCR* scr) : RS2_Action_Door_Device_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__22RS2_Action_Door_DeviceFv
RS2_Action_Door_Device::~RS2_Action_Door_Device() {
}

// Create__22RS2_Action_Door_DeviceFP3SCR
RS2_Action_Door_Device* RS2_Action_Door_Device::Create(SCR* scr) {
    return new RS2_Action_Door_Device(scr);
}

// StaticInit__22RS2_Action_Door_DeviceFv
void RS2_Action_Door_Device::StaticInit() {
    RS2_Action_Door_Device_libs::StaticInit();
}

// Init__22RS2_Action_Door_DeviceFP3SCR
void RS2_Action_Door_Device::Init(SCR* scr) {
}
