#include "ai2cpp/interfaces.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

void IO_JoystickStickGet_C(long, long, MTH_tt_Vector3*);

class RS2_Input_Base_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    char m_pad14[0xC];   // unknown members up to 0x20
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
};

class RS2_Input_Base : public RS2_Input_Base_libs {
public:
    void* m_vars;   // 0x20
    void* m_initVars;   // 0x24
    void* m_staticVars;   // 0x28
    RS2_Input_Base(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Input_Base();
    static RS2_Input_Base* Create(SCR*);
};

class RS2_Input_X360_libs : public RS2_Input_Base {
public:
    void* m_vars;   // 0x2C
    void* m_initVars;   // 0x30
    void* m_staticVars;   // 0x34
    long m_X360Init38;   // 0x38 (result of X360_Functions_Init)
    RS2_Input_X360_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Input_X360_libs();
    virtual vector InputBase_GetWiiMotionPlusAngles(long);
    virtual void InputBase_TogglePointerscreen();
    long X360_Functions_Init(SCR*);
    static void X360_Functions_StaticInit();
};

// NONMATCHING: 98.5% register allocation of the clamp/scale tail (f1/f2 swapped, pi constant)
// InputBase_GetWiiMotionPlusAngles__19RS2_Input_X360_libsFl
vector RS2_Input_X360_libs::InputBase_GetWiiMotionPlusAngles(long) {
    SCR2CPP_Context ctx(m_scr);
    vector r;
    IO_JoystickStickGet_C(FLD(long, m_vars, 0x20), 1, &r);
    r.x = r.x / 0.707099974155426f;
    r.y = r.y / 0.707099974155426f;
    float xc;
    if (r.x > 1.0f) { xc = 1.0f; } else { xc = r.x; }
    r.x = xc;
    float yc;
    if (r.y > 1.0f) { yc = 1.0f; } else { yc = r.y; }
    float b = r.x * 1.5707963705062866f;
    float a = (float)(double)yc * 1.5707963705062866f;
    float s = a + b;
    r.x = s - b;
    r.y = s - r.x;
    return r;
}

// InputBase_TogglePointerscreen__19RS2_Input_X360_libsFv
void RS2_Input_X360_libs::InputBase_TogglePointerscreen() {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, m_vars, 0x28) = !FLD(long, m_vars, 0x28);
    FLD(long, m_vars, 0x24) = FLD(long, m_vars, 0x28);
}

// X360_Functions_StaticInit__19RS2_Input_X360_libsFv / X360_Functions_Init__19RS2_Input_X360_libsFP3SCR
// (kept out of line: the original calls them with bl)
#pragma dont_inline on
void RS2_Input_X360_libs::X360_Functions_StaticInit() {}
long RS2_Input_X360_libs::X360_Functions_Init(SCR*) { return 0; }
#pragma dont_inline off

// __ct__19RS2_Input_X360_libsFP3SCR
RS2_Input_X360_libs::RS2_Input_X360_libs(SCR* scr) : RS2_Input_Base(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_X360Init38 = X360_Functions_Init(scr);
}

// __dt__19RS2_Input_X360_libsFv
RS2_Input_X360_libs::~RS2_Input_X360_libs() {}

// StaticInit__19RS2_Input_X360_libsFv
void RS2_Input_X360_libs::StaticInit() { X360_Functions_StaticInit(); }

// Init__19RS2_Input_X360_libsFP3SCR
void RS2_Input_X360_libs::Init(SCR* scr) { m_X360Init38 = X360_Functions_Init(scr); }
