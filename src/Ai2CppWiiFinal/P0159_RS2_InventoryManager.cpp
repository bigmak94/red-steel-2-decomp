#include "ai2cpp/interfaces.h"

class RS2_InventoryManager_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0xC
    void* m_initVars;   // 0x10
    void* m_staticVars;   // 0x14
    char m_pad18[0x10];   // unknown members up to 0x28
    RS2_InventoryManager_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_InventoryManager_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
};

class RS2_InventoryManager : public RS2_InventoryManager_libs {
public:
    void* m_vars;   // 0x28
    void* m_initVars;   // 0x2C
    void* m_staticVars;   // 0x30
    RS2_InventoryManager(SCR* scr);
    static RS2_InventoryManager* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_InventoryManager();
};

RS2_InventoryManager::RS2_InventoryManager(SCR* scr) : RS2_InventoryManager_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}
RS2_InventoryManager::~RS2_InventoryManager() {}
RS2_InventoryManager* RS2_InventoryManager::Create(SCR* scr) { return new RS2_InventoryManager(scr); }
void RS2_InventoryManager::StaticInit() { RS2_InventoryManager_libs::StaticInit(); }
void RS2_InventoryManager::Init(SCR* scr) {}
Quest_LIB* RS2_InventoryManager::Cast_Quest_LIB() {}
Ingredient_LIB* RS2_InventoryManager::Cast_Ingredient_LIB() {}
Message_LIB* RS2_InventoryManager::Cast_Message_LIB() {}
CheckPoint_LIB* RS2_InventoryManager::Cast_CheckPoint_LIB() { return this; }
Damage_LIB* RS2_InventoryManager::Cast_Damage_LIB() {}
