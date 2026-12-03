#include "ai2cpp/interfaces.h"

class _LIBS_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB, public virtual Message_LIB, public virtual Damage_LIB, public virtual Ingredient_LIB, public virtual Quest_LIB {
public:
    void* m_vars;   // 0x1C
    void* m_initVars;   // 0x20
    void* m_staticVars;   // 0x24
    void* m__LIBS_Functions_Init_28;   // 0x28
    void* m__LIBS_Ingredient_Public_Init_2c;   // 0x2C
    _LIBS_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~_LIBS_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    long _LIBS_Functions_Init(SCR*);
    static void _LIBS_Functions_StaticInit();
    long _LIBS_Ingredient_Public_Init(SCR*);
    static void _LIBS_Ingredient_Public_StaticInit();
};

class _LIBS : public _LIBS_libs {
public:
    void* m_vars;   // 0x30
    void* m_initVars;   // 0x34
    void* m_staticVars;   // 0x38
    _LIBS(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~_LIBS();
    static _LIBS* Create(SCR*);
};

// Constructor: __ct__5_LIBSFP3SCR
_LIBS::_LIBS(SCR* scr) : _LIBS_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// Destructor: __dt__5_LIBSFv
_LIBS::~_LIBS() {}

// Create: __ct__... via __nw__FUl (size 0x94)
_LIBS* _LIBS::Create(SCR* scr) { return new _LIBS(scr); }

void _LIBS::StaticInit() { _LIBS_libs::StaticInit(); }

void _LIBS::Init(SCR* scr) {}

Quest_LIB* _LIBS::Cast_Quest_LIB() { return this; }
Ingredient_LIB* _LIBS::Cast_Ingredient_LIB() { return this; }
Message_LIB* _LIBS::Cast_Message_LIB() { return this; }
CheckPoint_LIB* _LIBS::Cast_CheckPoint_LIB() { return this; }
Damage_LIB* _LIBS::Cast_Damage_LIB() { return this; }
