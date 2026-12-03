#include "ai2cpp/interfaces.h"

void OBJ_ControlApplySet_C(OBJ* obj, long v);
long OBJ_IsApply_C(OBJ* obj);

class FightWave_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_initVars;   // 0xC
    void* m_vars;       // 0x10
    FightWave_libs(SCR* scr);
    virtual ~FightWave_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    static void FightWave_Public_StaticInit();
    long FightWave_Public_Init(SCR* scr);
    long FightWave_IsFinished();
    long FightWave_IsActivated();
    long FightWave_GetIsInfinite();
    void FightWave_SetIsInfinite(long);
    float FightWave_GetTicketTime();
    long FightWave_GetFirstTicketNumber();
    long FightWave_GetSecondTicketNumber();
    long FightWave_GetShootPointNumber();
    long FightWave_GetCoverPointNumber();
    void FightWave_Enable();
    void FightWave_Disable();
    long FightWave_IsEnabled();
    long FightWave_IsBackSpawnAllowed();
    long FightWave_Group_GetCount();
    long FightWave_Group_PickUp_GetEnemyNumber(long g, long p);
    long FightWave_Group_PickUp_GetType(long g, long p);
    long FightWave_Group_PickUp_GetNumber(long g, long p);
    object FightWave_Group_PickUp_GetSpec(long g, long p);
    long FightWave_Group_GetAuthoriseStrongSlash(long g);
    long FightWave_Group_GetTurret(long g);
    float FightWave_Group_GetTurretBehaviourDistMin_Init(long g);
    long FightWave_Group_GetEnemyType_Init(long g);
    long FightWave_Group_GetEnemyNumber_Total_Init(long g);
    long FightWave_Group_GetEnemyNumber_Max_Init(long g);
    long FightWave_Group_GetKilledEnemyForSpawn(long g);
    float FightWave_Group_GetDelayBeforeSpawn(long g);
    long FightWave_Group_GetEGConditionForSpawn(long g, long idx);
    long FightWave_Group_IsNotPresentAtStart(long g);
    object FightWave_GetCoverPointsGroup(long a, long b);
    object FightWave_GetShootPointsGroup(long a, long b);
};

void FightWave_libs::FightWave_Public_StaticInit() {}

long FightWave_libs::FightWave_Public_Init(SCR* scr) { return 0; }

long FightWave_libs::FightWave_IsFinished() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_vars + 0x720);
}

long FightWave_libs::FightWave_IsActivated() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)m_initVars;
}

long FightWave_libs::FightWave_GetIsInfinite() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 4);
}

void FightWave_libs::FightWave_SetIsInfinite(long v) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 4) = 0;
}

float FightWave_libs::FightWave_GetTicketTime() {
    SCR2CPP_Context ctx(m_scr);
    return *(float*)((char*)m_vars + 0x744);
}

long FightWave_libs::FightWave_GetFirstTicketNumber() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_vars + 0x73c);
}

long FightWave_libs::FightWave_GetSecondTicketNumber() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_vars + 0x740);
}

long FightWave_libs::FightWave_GetShootPointNumber() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_vars + 0x7c4);
}

long FightWave_libs::FightWave_GetCoverPointNumber() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_vars + 0x7c8);
}

void FightWave_libs::FightWave_Enable() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)m_initVars == 1) {
        OBJ_ControlApplySet_C(m_obj, 1);
    }
}

void FightWave_libs::FightWave_Disable() {
    SCR2CPP_Context ctx(m_scr);
    OBJ_ControlApplySet_C(m_obj, 0);
}

long FightWave_libs::FightWave_IsEnabled() {
    SCR2CPP_Context ctx(m_scr);
    return OBJ_IsApply_C(m_obj);
}

long FightWave_libs::FightWave_IsBackSpawnAllowed() {
    SCR2CPP_Context ctx(m_scr);
    if (*(float*)((char*)m_vars + 0x798) <= 0.0f) {
        return 1;
    }
    return 0;
}

// NONMATCHING: 99% first mulli goes to r0 instead of r4 (register choice in vars+g*0x2f4+p*0x18 expression)
long FightWave_libs::FightWave_Group_PickUp_GetEnemyNumber(long g, long p) {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_vars + g * 0x2f4 + p * 0x18 + 0x808);
}

// NONMATCHING: 99% first mulli goes to r0 instead of r4 (register choice in vars+g*0x2f4+p*0x18 expression)
long FightWave_libs::FightWave_Group_PickUp_GetType(long g, long p) {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_vars + g * 0x2f4 + p * 0x18 + 0x80c);
}

// NONMATCHING: 99% first mulli goes to r0 instead of r4 (register choice in vars+g*0x2f4+p*0x18 expression)
long FightWave_libs::FightWave_Group_PickUp_GetNumber(long g, long p) {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_vars + g * 0x2f4 + p * 0x18 + 0x810);
}

// NONMATCHING: 99% first mulli goes to r0 instead of r4 (register choice in vars+g*0x2f4+p*0x18 expression)
object FightWave_libs::FightWave_Group_PickUp_GetSpec(long g, long p) {
    SCR2CPP_Context ctx(m_scr);
    return *(object*)((char*)m_vars + g * 0x2f4 + p * 0x18 + 0x814);
}

long FightWave_libs::FightWave_Group_GetAuthoriseStrongSlash(long g) {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_vars + g * 0x2f4 + 0x880);
}

long FightWave_libs::FightWave_Group_GetTurret(long g) {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_vars + g * 0x2f4 + 0xae8);
}

float FightWave_libs::FightWave_Group_GetTurretBehaviourDistMin_Init(long g) {
    SCR2CPP_Context ctx(m_scr);
    return *(float*)((char*)m_vars + g * 0x2f4 + 0xae4);
}

long FightWave_libs::FightWave_Group_GetEnemyType_Init(long g) {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_vars + g * 0x2f4 + 0x804);
}

long FightWave_libs::FightWave_Group_GetEnemyNumber_Total_Init(long g) {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_vars + g * 0x2f4 + 0x800);
}

long FightWave_libs::FightWave_Group_GetEnemyNumber_Max_Init(long g) {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_vars + g * 0x2f4 + 0x7fc);
}

long FightWave_libs::FightWave_Group_GetKilledEnemyForSpawn(long g) {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_vars + g * 0x2f4 + 0x888);
}

float FightWave_libs::FightWave_Group_GetDelayBeforeSpawn(long g) {
    SCR2CPP_Context ctx(m_scr);
    return *(float*)((char*)m_vars + g * 0x2f4 + 0x88c);
}

// NONMATCHING: 99.6% g*0x2f4 and idx*4 temporaries swapped between r0 and r4
long FightWave_libs::FightWave_Group_GetEGConditionForSpawn(long g, long idx) {
    SCR2CPP_Context ctx(m_scr);
    long off = idx * 4;
    return *(long*)((char*)m_vars + off + g * 0x2f4 + 0x970);
}

long FightWave_libs::FightWave_Group_IsNotPresentAtStart(long g) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_vars + 0x72c) != 0) {
        return 0;
    }
    return *(long*)((char*)m_vars + g * 0x2f4 + 0x884);
}

// NONMATCHING: 99.7% mulli/slwi temporaries still swapped between r0 and r4 (operand order tried)
object FightWave_libs::FightWave_GetCoverPointsGroup(long a, long b) {
    SCR2CPP_Context ctx(m_scr);
    object r;
    if ((unsigned long)a <= 9 && b >= 0 && b < FightWave_Group_GetCount()) {
        r.m_handle = *(void**)((char*)m_vars + a * 4 + b * 0x2f4 + 0xa8c);
        return r;
    }
    return object();
}

// NONMATCHING: 99.7% mulli/slwi temporaries still swapped between r0 and r4 (operand order tried)
object FightWave_libs::FightWave_GetShootPointsGroup(long a, long b) {
    SCR2CPP_Context ctx(m_scr);
    object r;
    if ((unsigned long)a <= 9 && b >= 0 && b < FightWave_Group_GetCount()) {
        r.m_handle = *(void**)((char*)m_vars + a * 4 + b * 0x2f4 + 0xab4);
        return r;
    }
    return object();
}

long FightWave_libs::FightWave_Group_GetCount() {
    SCR2CPP_Context ctx(m_scr);
    return 10;
}
