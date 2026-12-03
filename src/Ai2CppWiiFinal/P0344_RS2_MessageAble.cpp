#include "ai2cpp/interfaces.h"

class RS2_MessageAble_libs : public SCR2CPP_BaseModel, public virtual Message_LIB, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0x10
    void* m_initVars;   // 0x14
    void* m_staticVars;   // 0x18
    char m_pad1C[0xC];
    RS2_MessageAble_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_MessageAble_libs();
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_);
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
};

class RS2_MessageAble : public RS2_MessageAble_libs {
public:
    void* m_vars;   // 0x28
    void* m_initVars;   // 0x2C
    void* m_staticVars;   // 0x30
    RS2_MessageAble(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_MessageAble();
    static RS2_MessageAble* Create(SCR* scr);
};

RS2_MessageAble::RS2_MessageAble(SCR* scr) : RS2_MessageAble_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}
RS2_MessageAble::~RS2_MessageAble() {}
RS2_MessageAble* RS2_MessageAble::Create(SCR* scr) { return new RS2_MessageAble(scr); }
void RS2_MessageAble::StaticInit() { RS2_MessageAble_libs::StaticInit(); }
void RS2_MessageAble::Init(SCR* scr) {}
Damage_LIB* RS2_MessageAble::Cast_Damage_LIB() {}
CheckPoint_LIB* RS2_MessageAble::Cast_CheckPoint_LIB() { return this; }
Message_LIB* RS2_MessageAble::Cast_Message_LIB() { return this; }
Ingredient_LIB* RS2_MessageAble::Cast_Ingredient_LIB() {}
Quest_LIB* RS2_MessageAble::Cast_Quest_LIB() {}
