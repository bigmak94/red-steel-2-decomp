#include "ai2cpp/interfaces.h"

class RS2_ChestSpawner_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    void* m_ChestSpawner_CB_Init_14;
    void* m_ChestSpawner_Functions_Init_18;
    RS2_ChestSpawner_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_ChestSpawner_libs();
};

class RS2_ChestSpawner : public RS2_ChestSpawner_libs {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    RS2_ChestSpawner(SCR* scr);
    static RS2_ChestSpawner* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB() {}
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() {}
    virtual Message_LIB* Cast_Message_LIB() {}
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Quest_LIB* Cast_Quest_LIB() {}
    virtual ~RS2_ChestSpawner();
};

RS2_ChestSpawner::RS2_ChestSpawner(SCR* scr) : RS2_ChestSpawner_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_ChestSpawner::~RS2_ChestSpawner() {}

RS2_ChestSpawner* RS2_ChestSpawner::Create(SCR* scr) { return new RS2_ChestSpawner(scr); }

void RS2_ChestSpawner::StaticInit() { RS2_ChestSpawner_libs::StaticInit(); }

void RS2_ChestSpawner::Init(SCR* scr) {}
