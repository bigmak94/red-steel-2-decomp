#include "ai2cpp/interfaces.h"

// Base class lives in another translation unit: declare only.
class RS2_BigDestroyablePrefab_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB, public virtual Message_LIB {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    char m_pad1C[0x18];
    RS2_BigDestroyablePrefab_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_BigDestroyablePrefab_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_);
};

class RS2_BigDestroyablePrefab : public RS2_BigDestroyablePrefab_libs {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    RS2_BigDestroyablePrefab(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_BigDestroyablePrefab();
    static RS2_BigDestroyablePrefab* Create(SCR* scr);
};

// __ct__24RS2_BigDestroyablePrefabFP3SCR
RS2_BigDestroyablePrefab::RS2_BigDestroyablePrefab(SCR* scr) : RS2_BigDestroyablePrefab_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__24RS2_BigDestroyablePrefabFv
RS2_BigDestroyablePrefab::~RS2_BigDestroyablePrefab() {}

// Create__24RS2_BigDestroyablePrefabFP3SCR
RS2_BigDestroyablePrefab* RS2_BigDestroyablePrefab::Create(SCR* scr) { return new RS2_BigDestroyablePrefab(scr); }

// StaticInit__24RS2_BigDestroyablePrefabFv
void RS2_BigDestroyablePrefab::StaticInit() { RS2_BigDestroyablePrefab_libs::StaticInit(); }

// Init__24RS2_BigDestroyablePrefabFP3SCR
void RS2_BigDestroyablePrefab::Init(SCR* scr) {}

#pragma push
#pragma warning off (10184)
// Cast_Quest_LIB__24RS2_BigDestroyablePrefabFv
Quest_LIB* RS2_BigDestroyablePrefab::Cast_Quest_LIB() {}

// Cast_Ingredient_LIB__24RS2_BigDestroyablePrefabFv
Ingredient_LIB* RS2_BigDestroyablePrefab::Cast_Ingredient_LIB() {}

// Cast_Message_LIB__24RS2_BigDestroyablePrefabFv
Message_LIB* RS2_BigDestroyablePrefab::Cast_Message_LIB() { return this; }

// Cast_CheckPoint_LIB__24RS2_BigDestroyablePrefabFv
CheckPoint_LIB* RS2_BigDestroyablePrefab::Cast_CheckPoint_LIB() { return this; }

// Cast_Damage_LIB__24RS2_BigDestroyablePrefabFv
Damage_LIB* RS2_BigDestroyablePrefab::Cast_Damage_LIB() {}
#pragma pop
