#include "ai2cpp/interfaces.h"

struct MDF;
void MDF_ControlApplySet_C(MDF* mdf, long v);
void SCR_TrackCurStop_C();

class RS2_Quest_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB, public virtual Message_LIB {
public:
    void* m_vars;        // 0x10
    void* m_initVars;    // 0x14
    void* m_staticVars;  // 0x18
    long m_baseInit;     // 0x1C
    long m_publicInit;   // 0x20
    long m_checkInit;    // 0x24
    RS2_Quest_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Quest_libs();
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
};

class RS2_Quest : public RS2_Quest_libs {
public:
    void* m_vars;        // 0x28
    void* m_initVars;    // 0x2C
    void* m_staticVars;  // 0x30
    RS2_Quest(SCR* scr);
    static RS2_Quest* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    long _Quest_Init();
    static long TRACK_Quest_Init(void* self, unsigned long);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Quest();
};

long RS2_Quest::_Quest_Init() {
    MDF_ControlApplySet_C((MDF*)m_scr, 0);
    SCR_TrackCurStop_C();
    return 2;
}

long RS2_Quest::TRACK_Quest_Init(void* self, unsigned long) {
    return ((RS2_Quest*)self)->_Quest_Init();
}

RS2_Quest::RS2_Quest(SCR* scr) : RS2_Quest_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_Quest::~RS2_Quest() {}

RS2_Quest* RS2_Quest::Create(SCR* scr) {
    return new RS2_Quest(scr);
}

void RS2_Quest::StaticInit() {
    RS2_Quest_libs::StaticInit();
}

void RS2_Quest::Init(SCR* scr) {}

Damage_LIB* RS2_Quest::Cast_Damage_LIB() {}

CheckPoint_LIB* RS2_Quest::Cast_CheckPoint_LIB() {
    return this;
}

Message_LIB* RS2_Quest::Cast_Message_LIB() {
    return this;
}

Ingredient_LIB* RS2_Quest::Cast_Ingredient_LIB() {}

Quest_LIB* RS2_Quest::Cast_Quest_LIB() {}
