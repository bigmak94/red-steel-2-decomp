#include "ai2cpp/interfaces.h"

struct ViD_tt_Stock_;
void* SCR_go_GetUniverseInit();

class RS2_PathKey_libs : public SCR2CPP_BaseModel, public virtual Message_LIB, public virtual CheckPoint_LIB {
public:
    void* m_vars;        // 0x10
    void* m_initVars;    // 0x14
    void* m_staticVars;  // 0x18
    long m_pkFunctions;  // 0x1C
    long m_pkPublic;     // 0x20
    long m_pkMsgImpl;    // 0x24
    long m_pkAreaCB;     // 0x28
    long m_pkCheckPoint; // 0x2C
    RS2_PathKey_libs(SCR* scr);
    virtual ~RS2_PathKey_libs();
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    static void StaticInit();
    void Init(SCR* scr);
};

class RS2_PathKey : public RS2_PathKey_libs {
public:
    void* m_vars;        // 0x30
    void* m_initVars;    // 0x34
    void* m_staticVars;  // 0x38
    RS2_PathKey(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_PathKey();
    static RS2_PathKey* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

RS2_PathKey::RS2_PathKey(SCR* scr) : RS2_PathKey_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_PathKey::~RS2_PathKey() {}

RS2_PathKey* RS2_PathKey::Create(SCR* scr) {
    return new RS2_PathKey(scr);
}

void RS2_PathKey::StaticInit() {
    RS2_PathKey_libs::StaticInit();
}

void RS2_PathKey::Init(SCR* scr) {}

Quest_LIB* RS2_PathKey::Cast_Quest_LIB() {}

Ingredient_LIB* RS2_PathKey::Cast_Ingredient_LIB() {}

Message_LIB* RS2_PathKey::Cast_Message_LIB() {
    return this;
}

CheckPoint_LIB* RS2_PathKey::Cast_CheckPoint_LIB() {
    return this;
}

Damage_LIB* RS2_PathKey::Cast_Damage_LIB() {}
