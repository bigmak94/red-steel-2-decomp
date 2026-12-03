#include "ai2cpp/interfaces.h"

class RS2_Input_Base_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_InputBase_Functions_Init_14;   // 0x14
    void* m_InputBase_Public_Init_18;   // 0x18
    void* m_InputBase_PointerFunctions_Init_1C;   // 0x1C
    RS2_Input_Base_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Input_Base_libs();
    virtual vector InputBase_GetWiiMotionPlusAngles(long);
    virtual vector InputBase_GetWiiMotionPlusAnglesXYZ(long);
    virtual vector InputBase_GetWiiMotionPlusAnglesXZY(long);
    virtual vector InputBase_GetWiiMotionPlusAnglesYXZ(long);
    virtual void InputBase_TogglePointerscreen();
    virtual void InputBase_UpdatePointerValues(float);
    static void InputBase_Functions_StaticInit();
    static void InputBase_Public_StaticInit();
    static void InputBase_PointerFunctions_StaticInit();
    void* InputBase_Functions_Init(SCR* scr);
    void* InputBase_Public_Init(SCR* scr);
    void* InputBase_PointerFunctions_Init(SCR* scr);
};

class RS2_Input_Base : public RS2_Input_Base_libs {
public:
    void* m_vars;   // 0x20
    void* m_initVars;   // 0x24
    void* m_staticVars;   // 0x28
    RS2_Input_Base(SCR* scr);
    static RS2_Input_Base* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB() {}
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() {}
    virtual Message_LIB* Cast_Message_LIB() {}
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Quest_LIB* Cast_Quest_LIB() {}
    virtual ~RS2_Input_Base();
};

void RS2_Input_Base_libs::Init(SCR* scr) {
    m_InputBase_Functions_Init_14 = InputBase_Functions_Init(scr);
    m_InputBase_Public_Init_18 = InputBase_Public_Init(scr);
    m_InputBase_PointerFunctions_Init_1C = InputBase_PointerFunctions_Init(scr);
}

RS2_Input_Base::RS2_Input_Base(SCR* scr) : RS2_Input_Base_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_Input_Base::~RS2_Input_Base() {}

RS2_Input_Base* RS2_Input_Base::Create(SCR* scr) { return new RS2_Input_Base(scr); }

void RS2_Input_Base::StaticInit() { RS2_Input_Base_libs::StaticInit(); }

void RS2_Input_Base_libs::StaticInit() {
    InputBase_Functions_StaticInit();
    InputBase_Public_StaticInit();
    InputBase_PointerFunctions_StaticInit();
}
void RS2_Input_Base::Init(SCR* scr) {}
