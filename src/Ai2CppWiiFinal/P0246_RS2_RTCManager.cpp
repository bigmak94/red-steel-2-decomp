#include "ai2cpp/interfaces.h"
struct MDF;

class RS2_RTCManager_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    long m_RS2_RTCManager_Proc_Init_14;
    RS2_RTCManager_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_RTCManager_libs();
    void RS2_RTCManager_ActiveSet(MDF*, long);
    long RS2_RTCManager_CurrentFreezeGet();
    long RS2_RTCManager_CurrentPrioGet();
    long RS2_RTCManager_Proc_Init(SCR*);
    static void RS2_RTCManager_Proc_StaticInit();
};

class RS2_RTCManager : public RS2_RTCManager_libs {
public:
    void* m_vars;   // 0x18
    void* m_initVars;   // 0x1C
    void* m_staticVars;   // 0x20
    RS2_RTCManager(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_RTCManager();
    static RS2_RTCManager* Create(SCR*);
};

RS2_RTCManager::RS2_RTCManager(SCR* scr) : RS2_RTCManager_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_RTCManager::~RS2_RTCManager() {}

RS2_RTCManager* RS2_RTCManager::Create(SCR* scr) { return new RS2_RTCManager(scr); }

void RS2_RTCManager::StaticInit() { RS2_RTCManager_libs::StaticInit(); }

void RS2_RTCManager::Init(SCR* scr) {}

Damage_LIB* RS2_RTCManager::Cast_Damage_LIB() {}
CheckPoint_LIB* RS2_RTCManager::Cast_CheckPoint_LIB() {}
Message_LIB* RS2_RTCManager::Cast_Message_LIB() {}
Ingredient_LIB* RS2_RTCManager::Cast_Ingredient_LIB() {}
Quest_LIB* RS2_RTCManager::Cast_Quest_LIB() {}
