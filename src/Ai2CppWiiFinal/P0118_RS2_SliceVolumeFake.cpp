#include "ai2cpp/interfaces.h"

// Parent chain (declarations only, from tools/classgen.py RS2_SliceVolumeFake)
class RS2_Actor_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    void* m_vars;   // 0xC
    void* m_initVars;   // 0x10
    void* m_staticVars;   // 0x14
    char m_pad18[0xC];
    RS2_Actor_libs(SCR* scr);
    virtual ~RS2_Actor_libs();
    virtual long Actor_IsActive();
    virtual long Actor_IsDead();
    virtual float Actor_GetHealth();
    virtual void Actor_SetHealth(long);
    virtual long Actor_GetAutoDamageFromSlash();
    virtual void Actor_Activate(long);
    virtual void Actor_TakeDamage(S_DamageContext);
    virtual void Actor_DamageContextOut_Reset();
    virtual void Actor_DamageContextOut_SetResult(long);
    virtual long Actor_DamageContextIn_GetResult();
    virtual void Actor_SetGameMatId(long);
    virtual vector Actor_GetPosition();
    virtual vector Actor_GetSpecialMoveStartPos();
    virtual vector Actor_GetLookAtPos();
    virtual vector Actor_GetPointingZoneCenter();
    virtual vector Actor_GetTargettingFeedbackCenter();
    virtual long Actor_CanFeedbackTargetting();
    virtual float Actor_GetSnapDistance();
    virtual float Actor_GetColDistance();
    virtual float Actor_GetAutoLockingRange();
    virtual float Actor_GetPointingZoneRadius();
    virtual float Actor_GetCursorAttractionPower();
    virtual long Actor_IsPlayerDetected();
    virtual float Actor_GetTimeOfDeath();
    virtual float Actor_GetDeathLatency();
    virtual long Actor_GetNumImpactAreas();
    virtual object Actor_GetImpactAreaObject(long);
    virtual object Actor_GetHeadImpactAreaObject();
    virtual long Actor_IsFightingTarget();
    virtual float Actor_GetShootAssistRange();
    virtual long Actor_HasToCheckWall();
    virtual float Actor_GetLastCheckWall();
    virtual void Actor_SetLastCheckWall(float);
};

class RS2_Actor : public RS2_Actor_libs {
public:
    void* m_vars;   // 0x24
    void* m_initVars;   // 0x28
    void* m_staticVars;   // 0x2C
    RS2_Actor(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Actor();
};

class RS2_SliceVolumeFake_libs : public RS2_Actor, public virtual CheckPoint_LIB, public virtual Message_LIB {
public:
    void* m_vars;   // 0x38
    void* m_initVars;   // 0x3C
    void* m_staticVars;   // 0x40
    char m_pad44[0x10];
    RS2_SliceVolumeFake_libs(SCR* scr);
    virtual ~RS2_SliceVolumeFake_libs();
    virtual long Actor_GetAutoDamageFromSlash();
    virtual void Actor_TakeDamage(S_DamageContext);
    virtual vector Actor_GetLookAtPos();
    virtual vector Actor_GetPointingZoneCenter();
    virtual vector Actor_GetTargettingFeedbackCenter();
    virtual long Actor_CanFeedbackTargetting();
    virtual float Actor_GetSnapDistance();
    virtual float Actor_GetColDistance();
    virtual float Actor_GetAutoLockingRange();
    virtual float Actor_GetPointingZoneRadius();
    virtual float Actor_GetCursorAttractionPower();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    void SVF_UpdateTargetting();
    static void StaticInit();
};

class RS2_SliceVolumeFake : public RS2_SliceVolumeFake_libs {
public:
    void* m_vars;   // 0x54
    void* m_initVars;   // 0x58
    void* m_staticVars;   // 0x5C
    RS2_SliceVolumeFake(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_SliceVolumeFake();
    static RS2_SliceVolumeFake* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    long _SliceVolumeFake_Loop();
    static long TRACK_SliceVolumeFake_Loop(void* self, unsigned long);
    long _SliceVolumeFake_AccessoriesUpdate();
    static long TRACK_SliceVolumeFake_AccessoriesUpdate(void* self, unsigned long);
};

extern void* lbl_1_bss_43C;
extern void* lbl_1_bss_438;
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);

long RS2_SliceVolumeFake::_SliceVolumeFake_Loop() {
    SVF_UpdateTargetting();
    return 2;
}

long RS2_SliceVolumeFake::TRACK_SliceVolumeFake_Loop(void* self, unsigned long) {
    ((RS2_SliceVolumeFake*)self)->SVF_UpdateTargetting();
    return 2;
}

long RS2_SliceVolumeFake::TRACK_SliceVolumeFake_AccessoriesUpdate(void* self, unsigned long) {
    return ((RS2_SliceVolumeFake*)self)->_SliceVolumeFake_AccessoriesUpdate();
}

RS2_SliceVolumeFake::RS2_SliceVolumeFake(SCR* scr) : RS2_SliceVolumeFake_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_SliceVolumeFake::~RS2_SliceVolumeFake() {}

RS2_SliceVolumeFake* RS2_SliceVolumeFake::Create(SCR* scr) { return new RS2_SliceVolumeFake(scr); }

void RS2_SliceVolumeFake::StaticInit() {
    RS2_SliceVolumeFake_libs::StaticInit();
    lbl_1_bss_43C = LOA_pt_KeySearchRealAddress(0x1d301197, 0);
    lbl_1_bss_438 = LOA_pt_KeySearchRealAddress(0x1d301111, 0);
}

void RS2_SliceVolumeFake::Init(SCR* scr) {}

Damage_LIB* RS2_SliceVolumeFake::Cast_Damage_LIB() { return this; }
CheckPoint_LIB* RS2_SliceVolumeFake::Cast_CheckPoint_LIB() { return this; }
Message_LIB* RS2_SliceVolumeFake::Cast_Message_LIB() { return this; }
Ingredient_LIB* RS2_SliceVolumeFake::Cast_Ingredient_LIB() {}
Quest_LIB* RS2_SliceVolumeFake::Cast_Quest_LIB() {}
