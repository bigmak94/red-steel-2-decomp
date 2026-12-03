#include "ai2cpp/interfaces.h"

struct SCR_tt_Function_;
extern void* lbl_1_bss_490;
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);
void SCR_TrackChange_C(long a, SCR_tt_Function_* fn);
float TIME_GetDT_C();

class FightSpawnPoint_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0xC
    void* m_initVars;   // 0x10
    void* m_staticVars;   // 0x14
    char m_pad18[0x18];   // unknown members up to 0x30
    // own part ends at 0x30 (virtual Root starts there in a standalone object)
    FightSpawnPoint_libs(SCR* scr);
    virtual ~FightSpawnPoint_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    void FightSpawnPoint_UpdateAdvance();
    void FightSpawnPoint_DoorClose();
    static void StaticInit();
    void Init(SCR* scr);
};

class FightSpawnPoint : public FightSpawnPoint_libs {
public:
    void* m_vars;   // 0x30
    void* m_initVars;   // 0x34
    void* m_staticVars;   // 0x38
    // own part ends at 0x3C (virtual Root starts there in a standalone object)
    FightSpawnPoint(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~FightSpawnPoint();
    long _FightSpawnPoint_Activate();
    long _FightSpawnPoint_Wait();
    static long TRACK_FightSpawnPoint_Activate(void* self, unsigned long);
    static long TRACK_FightSpawnPoint_Wait(void* self, unsigned long);
    static FightSpawnPoint* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

// NONMATCHING: 98.5% the 0.5f constant is loaded into f0 before the 0x41c load (ours loads the member first); no source form reorders it
long FightSpawnPoint::_FightSpawnPoint_Activate() {
    FightSpawnPoint_UpdateAdvance();
    if (*(float*)((char*)m_initVars + 0x41c) > 0.0f) {
        float dt = TIME_GetDT_C();
        *(float*)((char*)m_initVars + 0x41c) -= dt;
        if (*(float*)((char*)m_initVars + 0x41c) < *(float*)((char*)m_initVars + 0x3f0) * 0.5f) {
            FightSpawnPoint_DoorClose();
        }
    } else {
        FightSpawnPoint_DoorClose();
        *(float*)((char*)m_initVars + 0x41c) = 0.0f;
        *(long*)((char*)m_initVars + 0x410) = 0;
        SCR_TrackChange_C(0, (SCR_tt_Function_*)lbl_1_bss_490);
    }
    return 2;
}

long FightSpawnPoint::_FightSpawnPoint_Wait() {
    FightSpawnPoint_UpdateAdvance();
    return 2;
}

long FightSpawnPoint::TRACK_FightSpawnPoint_Activate(void* self, unsigned long) {
    return ((FightSpawnPoint*)self)->_FightSpawnPoint_Activate();
}

long FightSpawnPoint::TRACK_FightSpawnPoint_Wait(void* self, unsigned long) {
    ((FightSpawnPoint*)self)->FightSpawnPoint_UpdateAdvance();
    return 2;
}

FightSpawnPoint::FightSpawnPoint(SCR* scr) : FightSpawnPoint_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

FightSpawnPoint::~FightSpawnPoint() {}

FightSpawnPoint* FightSpawnPoint::Create(SCR* scr) { return new FightSpawnPoint(scr); }

void FightSpawnPoint::StaticInit() {
    FightSpawnPoint_libs::StaticInit();
    lbl_1_bss_490 = LOA_pt_KeySearchRealAddress(0x1c30015e, 0);
}

void FightSpawnPoint::Init(SCR* scr) {}

Damage_LIB* FightSpawnPoint::Cast_Damage_LIB() {}
CheckPoint_LIB* FightSpawnPoint::Cast_CheckPoint_LIB() { return this; }
Message_LIB* FightSpawnPoint::Cast_Message_LIB() {}
Ingredient_LIB* FightSpawnPoint::Cast_Ingredient_LIB() {}
Quest_LIB* FightSpawnPoint::Cast_Quest_LIB() {}
