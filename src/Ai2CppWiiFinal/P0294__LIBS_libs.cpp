#include "ai2cpp/interfaces.h"

class _LIBS_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB, public virtual Message_LIB, public virtual Damage_LIB, public virtual Ingredient_LIB, public virtual Quest_LIB {
public:
    void* m_vars;          // 0x1C
    void* m_initVars;      // 0x20
    void* m_staticVars;    // 0x24
    long m__LIBS_Functions_Init_28;           // 0x28
    long m__LIBS_Ingredient_Public_Init_2c;   // 0x2C
    // own part ends at 0x30 (virtual Root starts there)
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

// __ct__10_LIBS_libsFP3SCR
_LIBS_libs::_LIBS_libs(SCR* scr) {
    CheckPoint_LIB::Init(scr);
    Message_LIB::Init(scr);
    Damage_LIB::Init(scr);
    Ingredient_LIB::Init(scr);
    Quest_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m__LIBS_Functions_Init_28 = _LIBS_Functions_Init(scr);
    m__LIBS_Ingredient_Public_Init_2c = _LIBS_Ingredient_Public_Init(scr);
}

// __dt__10_LIBS_libsFv
_LIBS_libs::~_LIBS_libs() {}

void _LIBS_libs::Actor_CheckpointExchange(long*, long) {
    SCR2CPP_Context ctx(m_scr);
}

void _LIBS_libs::MSGLIB_ParseMessage(SCR_tt_StringID_, long) {
    SCR2CPP_Context ctx(m_scr);
}

void _LIBS_libs::MSGLIB_RegisterMe() {
    SCR2CPP_Context ctx(m_scr);
}

// Empty helpers are defined after their callers so they are not inlined into them.
void _LIBS_libs::StaticInit() {
    _LIBS_Functions_StaticInit();
    _LIBS_Ingredient_Public_StaticInit();
}

void _LIBS_libs::Init(SCR* scr) {
    m__LIBS_Functions_Init_28 = _LIBS_Functions_Init(scr);
    m__LIBS_Ingredient_Public_Init_2c = _LIBS_Ingredient_Public_Init(scr);
}

void _LIBS_libs::_LIBS_Functions_StaticInit() {}

long _LIBS_libs::_LIBS_Functions_Init(SCR*) {
    return 0;
}

void _LIBS_libs::_LIBS_Ingredient_Public_StaticInit() {}

long _LIBS_libs::_LIBS_Ingredient_Public_Init(SCR*) {
    return 0;
}
