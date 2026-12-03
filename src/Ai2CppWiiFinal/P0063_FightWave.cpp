#include "ai2cpp/interfaces.h"

// Declarations of FightWave_libs (defined in another packet's file; do not define here).
class FightWave_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_initVars;   // 0xC
    void* m_vars;       // 0x10
    char pad14[0x30 - 0x14];
    FightWave_libs(SCR* scr);
    virtual ~FightWave_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    static void StaticInit();
    long FightWave_UpdateWithGroups();
    long FightWave_AreAllEnemiesKilled();
    void FightWave_Deactivate(long, long);
};

class RS2_EnemyManager_libs {
public:
    long EnemyManager_IsFightingInProgress();
};

void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
float TIME_GetDT_C();

class FightWave : public FightWave_libs {
public:
    void* m_vars;        // 0x30
    void* m_initVars;    // 0x34
    void* m_staticVars;  // 0x38
    FightWave(SCR* scr);
    virtual ~FightWave();
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    static FightWave* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    long _FightWave_Wait();
    long _FightWave_Activate();
    static long TRACK_FightWave_Wait(void* self, unsigned long);
    static long TRACK_FightWave_Activate(void* self, unsigned long);
};

long FightWave::_FightWave_Wait() { return 2; }

long FightWave::_FightWave_Activate() {
    if (*(float*)((char*)m_initVars + 0x738) > 0.0f) {
        RS2_EnemyManager_libs* em = (RS2_EnemyManager_libs*)SCR_go_GetNativeObject(
            *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c));
        if (em->EnemyManager_IsFightingInProgress() == 1) {
            float dt = TIME_GetDT_C();
            *(float*)((char*)m_initVars + 0x738) = *(float*)((char*)m_initVars + 0x738) - dt;
        }
    }
    if (FightWave_UpdateWithGroups() == 1 || *(float*)((char*)m_initVars + 0x738) < 0.0f) {
        if (((long*)m_vars)[1] == 0 || FightWave_AreAllEnemiesKilled() != 0) {
            FightWave_Deactivate(1, 0);
        }
    }
    return 2;
}

long FightWave::TRACK_FightWave_Wait(void* self, unsigned long) { return 2; }

long FightWave::TRACK_FightWave_Activate(void* self, unsigned long) {
    return ((FightWave*)self)->_FightWave_Activate();
}

FightWave::FightWave(SCR* scr) : FightWave_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

FightWave::~FightWave() {}

FightWave* FightWave::Create(SCR* scr) { return new FightWave(scr); }

void FightWave::StaticInit() { FightWave_libs::StaticInit(); }

void FightWave::Init(SCR* scr) {}

Quest_LIB* FightWave::Cast_Quest_LIB() {}
Ingredient_LIB* FightWave::Cast_Ingredient_LIB() {}
Message_LIB* FightWave::Cast_Message_LIB() {}
CheckPoint_LIB* FightWave::Cast_CheckPoint_LIB() { return this; }
Damage_LIB* FightWave::Cast_Damage_LIB() {}
