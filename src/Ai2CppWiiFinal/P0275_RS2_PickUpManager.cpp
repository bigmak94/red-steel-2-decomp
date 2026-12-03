#include "ai2cpp/interfaces.h"

class RS2_PickUpManager_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    void* m_PickUpManager_Functions_Init_14;
    void* m_PickUpManager_Public_Init_18;
    RS2_PickUpManager_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_PickUpManager_libs();
    void PickUpManager_Init();
};

struct MDF;
void MDF_ControlApplySet_C(MDF* mdf, long v);
void SCR_TrackStop_C(long t);

class RS2_PickUpManager : public RS2_PickUpManager_libs {
public:
    void* m_vars;      // 0x1C
    void* m_initVars;  // 0x20
    void* m_staticVars;// 0x24
    RS2_PickUpManager(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_PickUpManager();
    static RS2_PickUpManager* Create(SCR*);
    static long TRACK_PickUpManager_Init(void*, unsigned long);
    long _PickUpManager_Init();
};

long RS2_PickUpManager::_PickUpManager_Init() {
    RS2_PickUpManager_libs::PickUpManager_Init();
    MDF_ControlApplySet_C((MDF*)m_scr, 0);
    SCR_TrackStop_C(0);
    return 2;
}

long RS2_PickUpManager::TRACK_PickUpManager_Init(void* self, unsigned long) {
    return ((RS2_PickUpManager*)self)->_PickUpManager_Init();
}

RS2_PickUpManager::RS2_PickUpManager(SCR* scr) : RS2_PickUpManager_libs(scr) {
    m_scr = scr; m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr); m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}
RS2_PickUpManager::~RS2_PickUpManager() {}
RS2_PickUpManager* RS2_PickUpManager::Create(SCR* scr) { return new RS2_PickUpManager(scr); }
void RS2_PickUpManager::StaticInit() { RS2_PickUpManager_libs::StaticInit(); }
void RS2_PickUpManager::Init(SCR* scr) {}
Quest_LIB* RS2_PickUpManager::Cast_Quest_LIB() {}
Ingredient_LIB* RS2_PickUpManager::Cast_Ingredient_LIB() {}
Message_LIB* RS2_PickUpManager::Cast_Message_LIB() {}
CheckPoint_LIB* RS2_PickUpManager::Cast_CheckPoint_LIB() {}
Damage_LIB* RS2_PickUpManager::Cast_Damage_LIB() {}
