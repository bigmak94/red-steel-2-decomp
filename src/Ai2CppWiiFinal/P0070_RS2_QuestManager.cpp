#include "ai2cpp/interfaces.h"

void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
long SCR_i_GetMetaLabel();
void SCR_SetMetaLabel(long v);
long SCR_TrackTestTransition_C(long t);
void SCR_InitMetaWait(float t);
long SCR_b_CheckMetaWait();

class RS2_LoadingManager_libs {
public:
    long RS2_LoadingManager_IsLoadingfinished();
};

class RS2_EnemyManager_libs {
public:
    long EnemyManager_IsFightingInProgress();
};

class RS2_Quest_libs {
public:
    void Quest_Update();
};

class RS2_QuestManager_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    char m_libsPad[0x34 - 0xC];
    RS2_QuestManager_libs(SCR* scr);
    virtual ~RS2_QuestManager_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    void QuestManager_Objectives_Update();
    void QuestManager_DisplayLoop();
    static void StaticInit();
};

class RS2_QuestManager : public RS2_QuestManager_libs {
public:
    void* m_vars;        // 0x34
    void* m_initVars;    // 0x38
    void* m_staticVars;  // 0x3C
    RS2_QuestManager(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_QuestManager();
    static RS2_QuestManager* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    long _QuestManager_Loop();
    static long TRACK_QuestManager_Loop(void* self, unsigned long);
};

// _QuestManager_Loop__16RS2_QuestManagerFv
long RS2_QuestManager::_QuestManager_Loop() {
    long st = SCR_i_GetMetaLabel();
    if (st == 1) goto s1;
    if (st == 2) goto s2;
    if (SCR_TrackTestTransition_C(1) == 0) goto s4;
    SCR_SetMetaLabel(1);
s1:
    if (((RS2_LoadingManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e88)))->RS2_LoadingManager_IsLoadingfinished() == 0) {
        return 1;
    }
    SCR_SetMetaLabel(0);
    SCR_SetMetaLabel(2);
    SCR_InitMetaWait(0.2f);
    return 1;
s2:
    if (SCR_b_CheckMetaWait() == 0) {
        return 1;
    }
    SCR_SetMetaLabel(0);
s4:
    if (SCR_TrackTestTransition_C(4) != 0) {
        for (long i = 0; i < 30; i++) {
            void* p = *(void**)((char*)m_initVars + 0x6c + i * 4);
            if (p != 0) {
                ((RS2_Quest_libs*)SCR_go_GetNativeObject((SCR*)p))->Quest_Update();
            }
        }
        QuestManager_Objectives_Update();
        if (*(long*)((char*)m_initVars + 0x640) == 0) {
            if (((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_IsFightingInProgress() == 0) {
                QuestManager_DisplayLoop();
            }
        }
    }
    return 2;
}

// TRACK_QuestManager_Loop__16RS2_QuestManagerFPvUl
long RS2_QuestManager::TRACK_QuestManager_Loop(void* self, unsigned long) {
    return ((RS2_QuestManager*)self)->_QuestManager_Loop();
}

// __ct__16RS2_QuestManagerFP3SCR
RS2_QuestManager::RS2_QuestManager(SCR* scr) : RS2_QuestManager_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__16RS2_QuestManagerFv
RS2_QuestManager::~RS2_QuestManager() {}

// Create__16RS2_QuestManagerFP3SCR
RS2_QuestManager* RS2_QuestManager::Create(SCR* scr) { return new RS2_QuestManager(scr); }

// StaticInit__16RS2_QuestManagerFv
void RS2_QuestManager::StaticInit() { RS2_QuestManager_libs::StaticInit(); }

// Init__16RS2_QuestManagerFP3SCR
void RS2_QuestManager::Init(SCR* scr) {}

// Cast_Quest_LIB__16RS2_QuestManagerFv
Quest_LIB* RS2_QuestManager::Cast_Quest_LIB() {}

// Cast_Ingredient_LIB__16RS2_QuestManagerFv
Ingredient_LIB* RS2_QuestManager::Cast_Ingredient_LIB() {}

// Cast_Message_LIB__16RS2_QuestManagerFv
Message_LIB* RS2_QuestManager::Cast_Message_LIB() {}

// Cast_CheckPoint_LIB__16RS2_QuestManagerFv
CheckPoint_LIB* RS2_QuestManager::Cast_CheckPoint_LIB() { return this; }

// Cast_Damage_LIB__16RS2_QuestManagerFv
Damage_LIB* RS2_QuestManager::Cast_Damage_LIB() {}
