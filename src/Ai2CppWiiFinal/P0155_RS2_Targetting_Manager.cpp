#include "ai2cpp/interfaces.h"

class RS2_Targetting_Manager_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    char m_pad14[0x10];   // unknown members up to 0x24
    RS2_Targetting_Manager_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Targetting_Manager_libs();
    virtual long TgtMgr_GetOwner();
};

class RS2_Targetting_Manager : public RS2_Targetting_Manager_libs {
public:
    void* m_vars;   // 0x24
    void* m_initVars;   // 0x28
    void* m_staticVars;   // 0x2C
    RS2_Targetting_Manager(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Targetting_Manager();
    long _tck_Init();
    static long TRACK_tck_Init(void* self, unsigned long);
    static RS2_Targetting_Manager* Create(SCR* scr);
};

long SCR_TrackCurStop_C();
void OBJ_ControlApplySet_C(OBJ* obj, long v);

long RS2_Targetting_Manager::_tck_Init() {
    SCR_TrackCurStop_C();
    OBJ_ControlApplySet_C(m_obj, 0);
    return 2;
}

long RS2_Targetting_Manager::TRACK_tck_Init(void* self, unsigned long) {
    SCR_TrackCurStop_C();
    OBJ_ControlApplySet_C(((RS2_Targetting_Manager*)self)->m_obj, 0);
    return 2;
}

RS2_Targetting_Manager::RS2_Targetting_Manager(SCR* scr) : RS2_Targetting_Manager_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_Targetting_Manager::~RS2_Targetting_Manager() {}

RS2_Targetting_Manager* RS2_Targetting_Manager::Create(SCR* scr) {
    return new RS2_Targetting_Manager(scr);
}

void RS2_Targetting_Manager::StaticInit() { RS2_Targetting_Manager_libs::StaticInit(); }

void RS2_Targetting_Manager::Init(SCR* scr) {}

Damage_LIB* RS2_Targetting_Manager::Cast_Damage_LIB() {}
CheckPoint_LIB* RS2_Targetting_Manager::Cast_CheckPoint_LIB() {}
Message_LIB* RS2_Targetting_Manager::Cast_Message_LIB() {}
Ingredient_LIB* RS2_Targetting_Manager::Cast_Ingredient_LIB() {}
Quest_LIB* RS2_Targetting_Manager::Cast_Quest_LIB() {}
