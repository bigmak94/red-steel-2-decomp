#include "ai2cpp/interfaces.h"

struct MDF;
struct SCR_tt_Function_;
struct SCR_tt_Trigger_ { char pad[0xe0]; };

MDF* OBJ_MDFGet_C(OBJ*, long, long);
void OBJ_PosGet_C(OBJ*, MTH_tt_Vector3*);
void OBJ_SightGet_C(OBJ*, MTH_tt_Vector3*);
float MTH_VecDistance_C(MTH_tt_Vector3*, MTH_tt_Vector3*);
void* SCR_go_GetNativeObject(SCR*);
void* SCR_go_GetUniverseInit();
float TIME_GetDT_C();
long SCR_IsValidTrigger_C(SCR_tt_Trigger_*);
void SCR_CallTrigger_C(SCR_tt_Trigger_*);
void DBG_TraceString_C(SCR*, long, char*);
void DBG_TraceObj_C(SCR*, long, OBJ*);
void DBG_TraceInt_C(SCR*, long, long);
void DBG_TraceEOL_C(SCR*, long);
void Debug_TraceEnemyTypeName(SCR*, object, long, long);
void SCR_TrackChange_C(long, SCR_tt_Function_*);
long SCR_ObjMe_C();
long MTH_IntMin_C(long, long);
long MTH_IntMax_C(long, long);
OBJ* MDF_OwnerGet_C(MDF*);

extern void* lbl_1_bss_2B8;
extern void* lbl_1_bss_2BC;
extern void* lbl_1_bss_2C0;
extern void* lbl_1_bss_2C4;

class RS2_EnemyManager_libs {
public:
    long EnemyManager_GetEnemyActiveCount();
    long EnemyManager_GetEnemyActiveCountByType(long);
    long EnemyManager_IsFightingInProgress();
    object EnemyManager_GetEnemyActive(long);
    object EnemyManager_SpawnEnemy(long, object, vector, vector);
    long EnemyManager_FS_Backup_Index();
    long EnemyManager_FS_Backup_Type(long, long);
    vector EnemyManager_FS_Backup_Position(long, long);
    vector EnemyManager_FS_Backup_Direction(long, long);
};

class RS2_Enemy_libs : public SCR2CPP_BaseModel {
public:
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual void f25();
    virtual void f26();
    virtual void f27();
    virtual void f28();
    virtual void f29();
    virtual void f30();
    virtual void f31();
    virtual void f32();
    virtual void f33();
    virtual void f34();
    virtual void f35();
    virtual void f36();
    virtual void f37();
    virtual void f38();
    virtual void f39();
    virtual void f40();
    virtual void f41();
    virtual void f42();
    virtual void f43();
    virtual void f44();
    virtual void f45();
    virtual void f46();
    virtual void f47();
    virtual void f48();
    virtual void f49();
    virtual void f50();
    virtual void f51();
    virtual void f52();
    virtual void f53();
    virtual void f54();
    virtual void f55();
    virtual void f56();
    virtual void f57();
    virtual void f58();
    virtual void f59();
    virtual void Enemy_AddInTargettingManager();
    virtual void f61();
    virtual void f62();
    virtual void f63();
    virtual void f64();
    virtual void f65();
    virtual void f66();
    virtual void f67();
    virtual void f68();
    virtual void f69();
    virtual void f70();
    virtual void f71();
    virtual void f72();
    virtual void f73();
    virtual void f74();
    virtual void f75();
    virtual void f76();
    virtual void f77();
    virtual void f78();
    virtual void f79();
    virtual void f80();
    virtual void f81();
    virtual void f82();
    virtual void f83();
    virtual void Enemy_SetTurret(long);
    virtual void Enemy_SetTurretBehaviourDist(float);
    void Enemy_SetStrongGBAuthorise(long);
    long Enemy_iGetPawnType();
    void Enemy_SetWaveAndGroup(object, long);
    void Enemy_AddPickUps(long, long, object);
    void Enemy_SetCoverGroupId(long);
    void Enemy_SetShootGroupId(long);
};

class FightSpawnPoint_libs {
public:
    void FightSpawnPoint_Spawn(object);
    void FightSpawnPoint_Activate();
    void FightSpawnPoint_Deactivate();
    long FightSpawnPoint_IsVisibleSpawnReady();
    long FightSpawnPoint_IsSpawnReadyForEnemyType(long, long, long);
};

class RS2_EnemyPositioningManager_libs {
public:
    void EPM_Activate(long);
};

class RS2_PlayerController_libs {
public:
    void PC_SetFightingTurrets(long);
};

class FightWave_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    char pad8[0x4];
    void* m_vars;   // 0x10
    FightWave_libs(SCR* scr);
    virtual ~FightWave_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    long FightWave_Group_GetCount();
    long FightWave_Group_GetSpawnPoint(long, long);
    long FightWave_Group_GetPickupEnemySpawned(long, long);
    object FightWave_Group_GetPickupEnemy(long, long);
    long FightWave_Group_GetEnemyCount(long);
    long FightWave_Group_GetEnemyDead(long);
    long FightWave_Group_GetCurrentlyNeeded(long);
    float FightWave_Group_GetDelayTimer(long);
    float FightWave_Group_GetTurretBehaviourDistMin(long);
    long FightWave_Group_GetEnemyType(long);
    long FightWave_Group_GetEnemyNumber_Total(long);
    long FightWave_Group_GetEnemyNumber_Max(long);
    void FightWave_Group_SetPickupEnemySpawned(long, long, long);
    void FightWave_Group_SetPickupEnemy(long, long, object);
    void FightWave_Group_SetEnemyCount(long, long);
    void FightWave_Group_SetEnemyDead(long, long);
    void FightWave_Group_SetCurrentlyNeeded(long, long);
    void FightWave_Group_SetDelayTimer(long, float);
    void FightWave_Group_SetTurretBehaviourDistMin(long, float);
    void FightWave_Group_SetEnemyType(long, long);
    void FightWave_Group_SetEnemyNumber_Total(long, long);
    void FightWave_Group_SetEnemyNumber_Max(long, long);
    void FightWave_Group_Init();
    void FightWave_CheckPickupCarrier(object);
    void FightWave_InitializeEnemyCount();
    long FightWave_Group_GetAllEnemyCounts();
    long FightWave_GroupSpawnConditionMet(long);
    void FightWave_Group_CallSpawnedTrigger(long);
    void FightWave_EnemyGotKilled(long);
    void FightWave_Accessors_StaticInit();
    long FightWave_Accessors_Init(SCR*);
    void FightWave_Checkpoints_StaticInit();
    long FightWave_Checkpoints_Init(SCR*);
    void FightWave_PickupInit(long);
    void FightWave_CallTrigger(const SCR_tt_Trigger_&);
    void FightWave_CheckSpawnEnemyTriggers(long);
    void FightWave_CheckKilledEnemyTriggers(long);
    long FightWave_IsSpawnPosReady(vector);
    object FightWave_SpawnEnemy(long, object, vector, vector);
    void FightWave_GetInitializeNumberRemain(long);
    void FightWave_CheckEnemyNumbers(long, long&, long&, long&, long);
    long FightWave_SpawnOneEnemyOnSP(long, object, long&, long&);
    long FightWave_SpawnOneEnemy_SpawnPoints(long, const object*, long&, long&, long&);
    void FightWave_Spawn_SpawnPoints(long, long&, long, long);
    void FightWave_Spawn_Groups(long);
    void FightWave_Activate(long, long);
    void FightWave_Deactivate(long, long);
    long FightWave_UpdateOnSP(long, long&);
    long FightWave_UpdateWithGroups();
    object FightWave_GetShootPointByIndex(long);

    // declared only: defined in other translation units
    long FightWave_Group_GetKilledEnemyForSpawn(long);
    float FightWave_Group_GetDelayBeforeSpawn(long);
    long FightWave_Group_GetEGConditionForSpawn(long, long);
    long FightWave_Group_GetTurret(long);
    long FightWave_Group_GetAuthoriseStrongSlash(long);
    long FightWave_Group_IsNotPresentAtStart(long);
    long FightWave_Group_PickUp_GetEnemyNumber(long, long);
    object FightWave_Group_PickUp_GetSpec(long, long);
    long FightWave_Group_PickUp_GetNumber(long, long);
    long FightWave_Group_PickUp_GetType(long, long);
    float FightWave_Group_GetTurretBehaviourDistMin_Init(long);
    long FightWave_Group_GetEnemyType_Init(long);
    long FightWave_Group_GetEnemyNumber_Total_Init(long);
    long FightWave_Group_GetEnemyNumber_Max_Init(long);
    long FightWave_IsBackSpawnAllowed();
    object FightWave_GetCoverPointsGroup(long, long);
    object FightWave_GetShootPointsGroup(long, long);
    void FightWave_Enable();
    void FightWave_Disable();
    void FightWave_ReleaseAllSentinelPosition();
};

// ---- Group accessors (stride 0x48 per group, base 0x2580 in m_vars) ----

long FightWave_libs::FightWave_Group_GetSpawnPoint(long g, long i) {
    SCR2CPP_Context ctx(m_scr);
    long h = *(long*)((char*)m_vars + g * 0x2f4 + 0xa7c + i * 4);
    if (h != 0) {
        return (long)OBJ_MDFGet_C((OBJ*)h, 0, 0);
    }
    return 0;
}

long FightWave_libs::FightWave_Group_GetPickupEnemySpawned(long g, long j) {
    SCR2CPP_Context ctx(m_scr);
    long r = *(long*)((char*)m_vars + g * 0x48 + 0x2594 + j * 8);
    return r;
}

object FightWave_libs::FightWave_Group_GetPickupEnemy(long g, long j) {
    SCR2CPP_Context ctx(m_scr);
    void* h = *(void**)((char*)m_vars + g * 0x48 + 0x2590 + j * 8);
    return *(object*)&h;
}

long FightWave_libs::FightWave_Group_GetEnemyCount(long g) {
    SCR2CPP_Context ctx(m_scr);
    long r = *(long*)((char*)m_vars + g * 0x48 + 0x2580);
    return r;
}

long FightWave_libs::FightWave_Group_GetEnemyDead(long g) {
    SCR2CPP_Context ctx(m_scr);
    long r = *(long*)((char*)m_vars + g * 0x48 + 0x2584);
    return r;
}

long FightWave_libs::FightWave_Group_GetCurrentlyNeeded(long g) {
    SCR2CPP_Context ctx(m_scr);
    long r = *(long*)((char*)m_vars + g * 0x48 + 0x2588);
    return r;
}

float FightWave_libs::FightWave_Group_GetDelayTimer(long g) {
    SCR2CPP_Context ctx(m_scr);
    float r = *(float*)((char*)m_vars + g * 0x48 + 0x258c);
    return r;
}

float FightWave_libs::FightWave_Group_GetTurretBehaviourDistMin(long g) {
    SCR2CPP_Context ctx(m_scr);
    float r = *(float*)((char*)m_vars + g * 0x48 + 0x25b8);
    return r;
}

long FightWave_libs::FightWave_Group_GetEnemyType(long g) {
    SCR2CPP_Context ctx(m_scr);
    long r = *(long*)((char*)m_vars + g * 0x48 + 0x25bc);
    return r;
}

long FightWave_libs::FightWave_Group_GetEnemyNumber_Total(long g) {
    SCR2CPP_Context ctx(m_scr);
    long r = *(long*)((char*)m_vars + g * 0x48 + 0x25c0);
    return r;
}

long FightWave_libs::FightWave_Group_GetEnemyNumber_Max(long g) {
    SCR2CPP_Context ctx(m_scr);
    long r = *(long*)((char*)m_vars + g * 0x48 + 0x25c4);
    return r;
}

void FightWave_libs::FightWave_Group_SetPickupEnemySpawned(long g, long j, long v) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_vars + g * 0x48 + 0x2594 + j * 8) = v;
}

void FightWave_libs::FightWave_Group_SetPickupEnemy(long g, long j, object o) {
    SCR2CPP_Context ctx(m_scr);
    *(void**)((char*)m_vars + g * 0x48 + 0x2590 + j * 8) = o.m_handle;
}

void FightWave_libs::FightWave_Group_SetEnemyCount(long g, long v) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_vars + g * 0x48 + 0x2580) = v;
}

void FightWave_libs::FightWave_Group_SetEnemyDead(long g, long v) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_vars + g * 0x48 + 0x2584) = v;
}

void FightWave_libs::FightWave_Group_SetCurrentlyNeeded(long g, long v) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_vars + g * 0x48 + 0x2588) = v;
}

void FightWave_libs::FightWave_Group_SetDelayTimer(long g, float v) {
    SCR2CPP_Context ctx(m_scr);
    *(float*)((char*)m_vars + g * 0x48 + 0x258c) = v;
}

void FightWave_libs::FightWave_Group_SetTurretBehaviourDistMin(long g, float v) {
    SCR2CPP_Context ctx(m_scr);
    *(float*)((char*)m_vars + g * 0x48 + 0x25b8) = v;
}

void FightWave_libs::FightWave_Group_SetEnemyType(long g, long v) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_vars + g * 0x48 + 0x25bc) = v;
}

void FightWave_libs::FightWave_Group_SetEnemyNumber_Total(long g, long v) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_vars + g * 0x48 + 0x25c0) = v;
}

void FightWave_libs::FightWave_Group_SetEnemyNumber_Max(long g, long v) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_vars + g * 0x48 + 0x25c4) = v;
}

// NONMATCHING: 96.0% ctr-loop register allocation and hoisted constant
void FightWave_libs::FightWave_Group_Init() {
    SCR2CPP_Context ctx(m_scr);
    for (long g = 0; g < FightWave_Group_GetCount(); g++) {
        long off = g * 0x48;
        *(float*)((char*)m_vars + off + 0x25b8) = FightWave_Group_GetTurretBehaviourDistMin_Init(g);
        *(long*)((char*)m_vars + off + 0x25bc) = FightWave_Group_GetEnemyType_Init(g);
        *(long*)((char*)m_vars + off + 0x25c0) = FightWave_Group_GetEnemyNumber_Total_Init(g);
        *(long*)((char*)m_vars + off + 0x25c4) = FightWave_Group_GetEnemyNumber_Max_Init(g);
        *(long*)((char*)m_vars + off + 0x2580) = 0;
        *(long*)((char*)m_vars + off + 0x2588) = FightWave_Group_GetKilledEnemyForSpawn(g);
        *(float*)((char*)m_vars + off + 0x258c) = FightWave_Group_GetDelayBeforeSpawn(g);
        for (long j = 0; j < 5; j++) {
            *(long*)((char*)m_vars + (off + j * 8) + 0x2594) = 0;
            *(long*)((char*)m_vars + off + j * 8 + 0x2590) = 0;
        }
        if (FightWave_Group_IsNotPresentAtStart(g)) {
            *(long*)((char*)m_vars + 0x724) = 1;
        }
    }
}

// NONMATCHING: 96.8% original reloads the carrier handle each loop pass (4 bytes short)
void FightWave_libs::FightWave_CheckPickupCarrier(object o) {
    SCR2CPP_Context ctx(m_scr);
    for (long g = 0; g < FightWave_Group_GetCount(); g++) {
        long off = g * 0x48;
        for (long j = 0; j < 5; j++) {
            if (*(void**)((char*)m_vars + off + j * 8 + 0x2590) == o.m_handle) {
                *(long*)((char*)m_vars + off + j * 8 + 0x2594) = 1;
                *(void**)((char*)m_vars + off + j * 8 + 0x2590) = 0;
            }
        }
    }
}

// NONMATCHING: 94.5% register allocation in the group loop (4 bytes short; off-loop store order tried)
void FightWave_libs::FightWave_InitializeEnemyCount() {
    SCR2CPP_Context ctx(m_scr);
    for (long g = 0; g < FightWave_Group_GetCount(); g++) {
        long off = g * 0x48;
        *(long*)((char*)m_vars + off + 0x2580) = 0;
        *(long*)((char*)m_vars + off + 0x2584) = 0;
        *(long*)((char*)m_vars + off + 0x2588) = FightWave_Group_GetKilledEnemyForSpawn(g);
        *(float*)((char*)m_vars + off + 0x258c) = FightWave_Group_GetDelayBeforeSpawn(g);
        for (long j = 0; j < 5; j++) {
            *(long*)((char*)m_vars + off + j * 8 + 0x2590) = 0;
            *(long*)((char*)m_vars + (off + j * 8) + 0x2594) = 0;
        }
    }
    *(long*)((char*)m_vars + 0x728) = 0;
}

long FightWave_libs::FightWave_Group_GetAllEnemyCounts() {
    SCR2CPP_Context ctx(m_scr);
    long total = 0;
    for (long g = 0; g < FightWave_Group_GetCount(); g++) {
        long o = g * 0x48;
        if (*(long*)((char*)m_vars + o + 0x25c4) > 0) {
            total += *(long*)((char*)m_vars + o + 0x2580);
        }
    }
    return total;
}

long FightWave_libs::FightWave_GroupSpawnConditionMet(long g) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_vars + g * 0x48 + 0x2588) > 0) {
        return 0;
    }
    for (long i = 0; i < 10; i++) {
        long c = FightWave_Group_GetEGConditionForSpawn(g, i);
        if (c > 0 && c > FightWave_Group_GetEnemyDead(i)) {
            return 0;
        }
    }
    return 1;
}

void FightWave_libs::FightWave_Group_CallSpawnedTrigger(long g) {
    SCR2CPP_Context ctx(m_scr);
    long off = g * 0x2f4;
    if (SCR_IsValidTrigger_C((SCR_tt_Trigger_*)((char*)m_vars + off + 0x890))) {
        SCR_CallTrigger_C((SCR_tt_Trigger_*)((char*)m_vars + off + 0x890));
    }
}

void FightWave_libs::FightWave_EnemyGotKilled(long g) {
    SCR2CPP_Context ctx(m_scr);
    if (g >= 0 && g < FightWave_Group_GetCount()) {
        FightWave_Group_SetEnemyDead(g, FightWave_Group_GetEnemyDead(g) + 1);
        if (FightWave_Group_GetEnemyDead(g) >= FightWave_Group_GetEnemyNumber_Total(g)) {
            long off = g * 0x2f4;
            if (SCR_IsValidTrigger_C((SCR_tt_Trigger_*)((char*)m_vars + off + 0x99c))) {
                SCR_CallTrigger_C((SCR_tt_Trigger_*)((char*)m_vars + off + 0x99c));
            }
        }
    }
    long i = 0;
    while (i < FightWave_Group_GetCount()) {
        if (*(long*)((char*)m_vars + 0x724) == 1 && i != g) {
            if (FightWave_Group_GetCurrentlyNeeded(i) > 0) {
                FightWave_Group_SetCurrentlyNeeded(i, FightWave_Group_GetCurrentlyNeeded(i) - 1);
            }
        }
        i++;
    }
}

void FightWave_libs::FightWave_Accessors_StaticInit() {}

long FightWave_libs::FightWave_Accessors_Init(SCR* scr) {
    return 0;
}

void FightWave_libs::Actor_CheckpointExchange(long* data, long mode) {
    SCR2CPP_Context ctx(m_scr);
    if (mode != 0) {
        *(float*)((char*)m_vars + 0x738) = (float)data[0];
        *(long*)((char*)m_vars + 0x720) = (unsigned long)data[1] >> 31;
        *(long*)(*(void**)((char*)this + 0xc)) = ((unsigned long)data[1] >> 30) & 1;
        *(long*)((char*)m_vars + 0x7c4) = data[1] & 0x3fffffff;
    } else {
        long r4 = data[1];
        data[0] = (long)*(float*)((char*)m_vars + 0x738);
        r4 = r4 | ((*(long*)((char*)m_vars + 0x720) & 1) << 31);
        data[1] = r4;
        r4 = r4 | ((*(long*)(*(void**)((char*)this + 0xc)) & 1) << 30);
        data[1] = r4;
        data[1] = r4 | (*(long*)((char*)m_vars + 0x7c4) & 0x3fffffff);
    }
}

void FightWave_libs::FightWave_Checkpoints_StaticInit() {}

long FightWave_libs::FightWave_Checkpoints_Init(SCR* scr) {
    return 0;
}

void FightWave_libs::FightWave_PickupInit(long g) {
    SCR2CPP_Context ctx(m_scr);
    for (long j = 0; j < 5; j++) {
        FightWave_Group_SetPickupEnemySpawned(g, j, 0);
        object o;
        FightWave_Group_SetPickupEnemy(g, j, o);
    }
}

void FightWave_libs::FightWave_CallTrigger(const SCR_tt_Trigger_& t) {
    SCR2CPP_Context ctx(m_scr);
    if (SCR_IsValidTrigger_C((SCR_tt_Trigger_*)&t) == 1) {
        SCR_CallTrigger_C((SCR_tt_Trigger_*)&t);
    }
}

void FightWave_libs::FightWave_CheckSpawnEnemyTriggers(long id) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 2; i++) {
        long o = i * 0xe4;
        if (id == *(long*)((char*)m_vars + o + 0x2a8)) {
            FightWave_CallTrigger(*(SCR_tt_Trigger_*)((char*)m_vars + o + 0x1c8));
        }
    }
}

void FightWave_libs::FightWave_CheckKilledEnemyTriggers(long id) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 4; i++) {
        long o = i * 0xe4;
        if (id == *(long*)((char*)m_vars + o + 0x470)) {
            FightWave_CallTrigger(*(SCR_tt_Trigger_*)((char*)m_vars + o + 0x390));
        }
    }
}

long FightWave_libs::FightWave_IsSpawnPosReady(vector v) {
    SCR2CPP_Context ctx(m_scr);
    MTH_tt_Vector3 p18;
    OBJ_PosGet_C((OBJ*)lbl_1_bss_2C0, &p18);
    if (MTH_VecDistance_C((MTH_tt_Vector3*)&v, &p18) <= 3.0f) {
        return 0;
    }
    long count = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(
        *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_GetEnemyActiveCount();
    for (long i = 0; i < count; i++) {
        object e = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(
            *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_GetEnemyActive(i);
        MTH_tt_Vector3 p0c;
        OBJ_PosGet_C((OBJ*)e.m_handle, &p0c);
        if (MTH_VecDistance_C((MTH_tt_Vector3*)&v, &p0c) <= 2.0f) {
            return 0;
        }
    }
    return 1;
}

// NONMATCHING: 88.7% temp layout of the EnemyManager_SpawnEnemy argument copies
object FightWave_libs::FightWave_SpawnEnemy(long g, object o, vector a, vector b) {
    SCR2CPP_Context ctx(m_scr);
    object ret;
    long ok = 0;
    if (((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_GetEnemyActiveCount() < 6) {
        if (FightWave_IsSpawnPosReady(a) == 1) {
            ok = 1;
        }
    }
    if (ok) {
        long type = FightWave_Group_GetEnemyType(g);
        ret = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_SpawnEnemy(type, o, a, b);
        if (ret.m_handle != 0) {
            FightWave_Group_SetEnemyCount(g, FightWave_Group_GetEnemyCount(g) + 1);
            MDF* mdf = OBJ_MDFGet_C((OBJ*)ret.m_handle, 0, 0);
            long strong = FightWave_Group_GetAuthoriseStrongSlash(g);
            ((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)mdf))->Enemy_SetStrongGBAuthorise(strong);
            ((RS2_EnemyPositioningManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_2C4, 0, 0)))->EPM_Activate(1);
            for (long j = 0; j < 5; j++) {
                long cnt = FightWave_Group_GetEnemyCount(g);
                if (FightWave_Group_PickUp_GetEnemyNumber(g, j) == cnt) {
                    if (FightWave_Group_GetPickupEnemySpawned(g, j) == 0) {
                        object spec = FightWave_Group_PickUp_GetSpec(g, j);
                        long num = FightWave_Group_PickUp_GetNumber(g, j);
                        long typ = FightWave_Group_PickUp_GetType(g, j);
                        ((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)mdf))->Enemy_AddPickUps(typ, num, spec);
                        FightWave_Group_SetPickupEnemy(g, j, ret);
                    }
                }
            }
        }
    }
    return ret;
}

void FightWave_libs::FightWave_GetInitializeNumberRemain(long g) {
    SCR2CPP_Context ctx(m_scr);
    long t = FightWave_Group_GetEnemyType(g);
    long n = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_GetEnemyActiveCountByType(t);
    long rem = FightWave_Group_GetEnemyCount(g) - n;
    FightWave_Group_SetEnemyCount(g, MTH_IntMax_C(0, rem));
}

// NONMATCHING: 99.5% register order of active and r26 (loop temps)
void FightWave_libs::FightWave_CheckEnemyNumbers(long g, long& a, long& b, long& c, long flag) {
    SCR2CPP_Context ctx(m_scr);
    long active;
    if (flag == 1) {
        active = 0;
    } else {
        long t = FightWave_Group_GetEnemyType(g);
        active = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_GetEnemyActiveCountByType(t);
    }
    b = 0;
    b += FightWave_Group_GetAllEnemyCounts();
    a = 0;
    if (c < 6) {
        long r26;
        if (*(long*)((char*)m_vars + 0x724) == 0) {
            r26 = FightWave_Group_GetEnemyNumber_Max(g) - active;
        } else {
            long r27 = FightWave_Group_GetEnemyNumber_Max(g) - FightWave_Group_GetEnemyCount(g);
            r26 = FightWave_Group_GetEnemyDead(g) + r27;
        }
        a = MTH_IntMin_C(r26, FightWave_Group_GetEnemyNumber_Total(g) - FightWave_Group_GetEnemyCount(g));
        a = MTH_IntMin_C(a, 6 - c);
        a = MTH_IntMax_C(a, 0);
    }
}

// NONMATCHING: 98.5% by-value pos/sight/sp argument copies: original loads all 7 words before storing (known open problem)
long FightWave_libs::FightWave_SpawnOneEnemyOnSP(long g, object sp, long& p6, long& p7) {
    SCR2CPP_Context ctx(m_scr);
    vector pos;
    vector sight;
    OBJ_PosGet_C((OBJ*)sp.m_handle, (MTH_tt_Vector3*)&pos);
    OBJ_SightGet_C((OBJ*)sp.m_handle, (MTH_tt_Vector3*)&sight);
    object ret = FightWave_SpawnEnemy(g, sp, pos, sight);
    if (ret.m_handle != 0) {
        MDF* m = OBJ_MDFGet_C((OBJ*)ret.m_handle, 0, 0);
        if (m != 0) {
            long pt = ((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)m))->Enemy_iGetPawnType();
            if (((unsigned long)(pt - 0x27) <= 2) || ((unsigned long)(pt - 0x18) <= 2) || pt == 10 || pt == 4) {
                ((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)m))->Enemy_SetTurret(FightWave_Group_GetTurret(g));
                if (FightWave_Group_GetTurret(g) != 0) {
                    ((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)m))->Enemy_AddInTargettingManager();
                    if (FightWave_Group_GetTurretBehaviourDistMin(g) > 0.0f) {
                        float d = FightWave_Group_GetTurretBehaviourDistMin(g);
                        ((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)m))->Enemy_SetTurretBehaviourDist(d);
                    } else {
                        FightWave_Group_SetTurretBehaviourDistMin(g, 12.0f);
                    }
                    if (FightWave_GetCoverPointsGroup(0, g).m_handle != 0) {
                        ((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)m))->Enemy_SetCoverGroupId(g);
                    } else {
                        ((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)m))->Enemy_SetCoverGroupId(-1);
                    }
                    if (FightWave_GetShootPointsGroup(0, g).m_handle != 0) {
                        ((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)m))->Enemy_SetShootGroupId(g);
                    } else {
                        ((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)m))->Enemy_SetShootGroupId(-1);
                    }
                }
            }
        }
        ((FightSpawnPoint_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)sp.m_handle, 0, 0)))->FightSpawnPoint_Spawn(ret);
        p6 += 1;
        p7 += 1;
        FightWave_CheckSpawnEnemyTriggers(p7);
        object me;
        me.m_handle = (void*)SCR_ObjMe_C();
        ((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)ret.m_handle, 0, 0)))->Enemy_SetWaveAndGroup(me, g);
        return 1;
    }
    return 0;
}

// NONMATCHING: 99.7% register order of the loop temps i/sp/back (r17/r18/r20 in the original)
long FightWave_libs::FightWave_SpawnOneEnemy_SpawnPoints(long g, const object* arr, long& p1, long& p2, long& p3) {
    SCR2CPP_Context ctx(m_scr);
    long flag = 0;
    long type = FightWave_Group_GetEnemyType(g);
    long A[10];
    long i;
    long k;
    long sp;
    long back;
    long cnt;
    if (FightWave_Group_GetSpawnPoint(g, 0) != 0) {
        for (i = 0; i < 10; i++) {
            A[i] = -1;
        }
        cnt = 0;
        for (i = 0; i < 4; i++) {
            sp = FightWave_Group_GetSpawnPoint(g, i);
            if (sp != 0) {
                back = FightWave_IsBackSpawnAllowed();
                long ok = ((FightSpawnPoint_libs*)SCR_go_GetNativeObject((SCR*)sp))->FightSpawnPoint_IsSpawnReadyForEnemyType(type, back, *(long*)((char*)m_vars + 0x72c));
                if (ok == 1) {
                    A[cnt] = i;
                    cnt++;
                }
            }
        }
        for (k = 0; k < cnt; k++) {
            if (A[k] != -1) {
                sp = FightWave_Group_GetSpawnPoint(g, A[k]);
                if (((FightSpawnPoint_libs*)SCR_go_GetNativeObject((SCR*)sp))->FightSpawnPoint_IsVisibleSpawnReady()) {
                    object own;
                    own.m_handle = (void*)MDF_OwnerGet_C((MDF*)sp);
                    long r = FightWave_SpawnOneEnemyOnSP(g, own, p1, p3);
                    if (r == 1) {
                        *(long*)((char*)m_vars + 0x728) = *(long*)((char*)m_vars + 0x728) + 1;
                        flag = 1;
                    }
                    A[k] = -1;
                    if (p1 == p2) {
                        FightWave_Group_CallSpawnedTrigger(g);
                        return flag;
                    }
                }
            }
        }
        for (k = 0; k < cnt; k++) {
            if (A[k] != -1) {
                object own;
                own.m_handle = (void*)MDF_OwnerGet_C((MDF*)FightWave_Group_GetSpawnPoint(g, A[k]));
                long r = FightWave_SpawnOneEnemyOnSP(g, own, p1, p3);
                if (r == 1) {
                    *(long*)((char*)m_vars + 0x728) = *(long*)((char*)m_vars + 0x728) + 1;
                    flag = 1;
                }
                if (p1 == p2) {
                    FightWave_Group_CallSpawnedTrigger(g);
                    return flag;
                }
            }
        }
        return flag;
    }
    if (arr[0].m_handle == 0) {
        return 0;
    }
    for (i = 0; i < 10; i++) {
        A[i] = -1;
    }
    cnt = 0;
    for (i = 0; i < 10; i++) {
        sp = (long)arr[i].m_handle;
        if (sp != 0) {
            back = FightWave_IsBackSpawnAllowed();
            void* mdf = OBJ_MDFGet_C((OBJ*)sp, 0, 0);
            long ok = ((FightSpawnPoint_libs*)SCR_go_GetNativeObject((SCR*)mdf))->FightSpawnPoint_IsSpawnReadyForEnemyType(type, back, *(long*)((char*)m_vars + 0x72c));
            if (ok == 1) {
                A[cnt] = i;
                cnt++;
            }
        }
    }
    if (cnt == 0) {
        DBG_TraceString_C(m_scr, 4, " Can't find a spawn point in Wave ");
        DBG_TraceObj_C(m_scr, 4, (OBJ*)SCR_ObjMe_C());
        DBG_TraceString_C(m_scr, 4, "\xB0");
        DBG_TraceInt_C(m_scr, 4, g);
        DBG_TraceString_C(m_scr, 4, " And type : ");
        object dbg;
        dbg.m_handle = m_obj;
        Debug_TraceEnemyTypeName(m_scr, dbg, 4, type);
        DBG_TraceEOL_C(m_scr, 4);
    }
    for (k = 0; k < cnt; k++) {
        if (A[k] != -1) {
            if (((FightSpawnPoint_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)arr[A[k]].m_handle, 0, 0)))->FightSpawnPoint_IsVisibleSpawnReady()) {
                object own = arr[A[k]];
                long r = FightWave_SpawnOneEnemyOnSP(g, own, p1, p3);
                if (r == 1) {
                    *(long*)((char*)m_vars + 0x728) = *(long*)((char*)m_vars + 0x728) + 1;
                    flag = 1;
                }
                A[k] = -1;
                if (p1 == p2) {
                    FightWave_Group_CallSpawnedTrigger(g);
                    return flag;
                }
            }
        }
    }
    for (i = 0; i < cnt; i++) {
        if (A[i] != -1) {
            object own = arr[A[i]];
            long r = FightWave_SpawnOneEnemyOnSP(g, own, p1, p3);
            if (r == 1) {
                *(long*)((char*)m_vars + 0x728) = *(long*)((char*)m_vars + 0x728) + 1;
                flag = 1;
            }
            if (p1 == p2) {
                FightWave_Group_CallSpawnedTrigger(g);
                return flag;
            }
        }
    }
    return flag;
}

void FightWave_libs::FightWave_Spawn_SpawnPoints(long g, long& out, long p6, long p7) {
    SCR2CPP_Context ctx(m_scr);
    if (FightWave_Group_GetEnemyNumber_Max(g) <= 0) {
        return;
    }
    long a18 = 0;
    long c14 = 0;
    long c10;
    FightWave_CheckEnemyNumbers(g, a18, c14, out, p7);
    c10 = 0;
    long type = FightWave_Group_GetEnemyType(g);
    if (a18 > 0) {
        long s;
        RS2_EnemyManager_libs* mgr = (RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c));
        long idx = mgr->EnemyManager_FS_Backup_Index();
        if (p6 == 1 && idx >= 0) {
            for (s = 0; s < 6; s++) {
                if (c10 < a18) {
                    RS2_EnemyManager_libs* m2 = (RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c));
                    if (m2->EnemyManager_FS_Backup_Type(idx, s) == type) {
                        RS2_EnemyManager_libs* m3 = (RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c));
                        vector pos;
                        pos = m3->EnemyManager_FS_Backup_Position(idx, s);
                        RS2_EnemyManager_libs* m4 = (RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c));
                        vector dir;
                        dir = m4->EnemyManager_FS_Backup_Direction(idx, s);
                        object none;
                        object sp = FightWave_SpawnEnemy(g, none, pos, dir);
                        if (sp.m_handle != 0) {
                            c10 = c10 + 1;
                            c14 = c14 + 1;
                            FightWave_CheckSpawnEnemyTriggers(c14);
                        }
                    }
                }
            }
        } else {
            long r3 = 0;
            if (p6 == 1) {
                if (*(long*)((char*)m_vars + 0x72c) == 0) {
                    r3 = FightWave_SpawnOneEnemy_SpawnPoints(g, (const object*)((char*)m_vars + 0x748), c10, a18, c14);
                }
            }
            if (r3 == 0) {
                r3 = FightWave_SpawnOneEnemy_SpawnPoints(g, (const object*)((char*)m_vars + 0x770), c10, a18, c14);
            }
            if (r3 == 1) {
                *(float*)((char*)m_vars + 0x798) = 0.5f;
            } else {
                if (*(float*)((char*)m_vars + 0x798) > 0.0f) {
                    float dt = TIME_GetDT_C();
                    *(float*)((char*)m_vars + 0x798) = *(float*)((char*)m_vars + 0x798) - dt;
                }
            }
        }
    }
    out = out + c10;
}

void FightWave_libs::FightWave_Spawn_Groups(long p) {
    SCR2CPP_Context ctx(m_scr);
    long tmp = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_GetEnemyActiveCount();
    for (long g = 0; g < FightWave_Group_GetCount(); g++) {
        if (FightWave_Group_IsNotPresentAtStart(g) == 0) {
            FightWave_Spawn_SpawnPoints(g, tmp, p, 1);
        }
        if (FightWave_Group_GetEnemyNumber_Max(g) > 0) {
            for (long k = 0; k < 4; k++) {
                void* sp = (void*)FightWave_Group_GetSpawnPoint(g, k);
                if (sp != 0) {
                    ((FightSpawnPoint_libs*)SCR_go_GetNativeObject((SCR*)sp))->FightSpawnPoint_Activate();
                }
            }
        }
    }
}

void FightWave_libs::FightWave_Activate(long a, long b) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_vars + 0x720) = 0;
    *(float*)((char*)m_vars + 0x738) = *(float*)((char*)m_vars + 0x734);
    *(float*)((char*)m_vars + 0x798) = 0.5f;
    FightWave_Enable();
    *(long*)((char*)m_vars + 0x72c) = b;
    if (*(long*)((char*)m_vars + 0x7f4) != 0) {
        ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e70)))->PC_SetFightingTurrets(1);
    }
    long off;
    long k;
    k = 0;
    off = 0;
    while (k < 10) {
        if (*(long*)((char*)m_vars + 0x72c) == 0) {
            void* h = *(void**)((char*)m_vars + off + 0x748);
            if (h != 0) {
                ((FightSpawnPoint_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)h, 0, 0)))->FightSpawnPoint_Activate();
            }
        }
        void* h2 = *(void**)((char*)m_vars + off + 0x770);
        if (h2 != 0) {
            ((FightSpawnPoint_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)h2, 0, 0)))->FightSpawnPoint_Activate();
        }
        k++;
        off += 4;
    }
    FightWave_Spawn_Groups(a);
    SCR_TrackChange_C(0, (SCR_tt_Function_*)lbl_1_bss_2B8);
}

void FightWave_libs::FightWave_Deactivate(long a, long b) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_vars + 0x7f4) != 0) {
        ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e70)))->PC_SetFightingTurrets(0);
    }
    if (a == 1) {
        long off;
        long k = 0;
        off = 0;
        while (k < 2) {
            FightWave_CallTrigger(*(SCR_tt_Trigger_*)((char*)m_vars + off + 8));
            k++;
            off += 0xe0;
        }
        FightWave_InitializeEnemyCount();
        if (*(long*)(*(char**)((char*)this + 0xc) + 4) == 0) {
            goto SET;
        }
        if (b != 0) {
            goto SET;
        }
        FightWave_ReleaseAllSentinelPosition();
        return;
    SET:
        *(long*)((char*)m_vars + 0x720) = 1;
    } else {
        long k = 0;
        while (k < FightWave_Group_GetCount()) {
            if (FightWave_Group_GetEnemyNumber_Max(k) > 0) {
                FightWave_GetInitializeNumberRemain(k);
            }
            k++;
        }
    }
    long k2 = 0;
    long off2 = 0;
    while (k2 < 10) {
        if (*(long*)((char*)m_vars + 0x72c) == 0) {
            void* h = *(void**)((char*)m_vars + off2 + 0x748);
            if (h != 0) {
                ((FightSpawnPoint_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)h, 0, 0)))->FightSpawnPoint_Deactivate();
            }
        }
        void* h2 = *(void**)((char*)m_vars + off2 + 0x770);
        if (h2 != 0) {
            ((FightSpawnPoint_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)h2, 0, 0)))->FightSpawnPoint_Deactivate();
        }
        k2++;
        off2 += 4;
    }
    long k3;
    long g = 0;
    while (g < FightWave_Group_GetCount()) {
        if (FightWave_Group_GetEnemyNumber_Max(g) > 0) {
            for (k3 = 0; k3 < 4; k3++) {
                void* sp = (void*)FightWave_Group_GetSpawnPoint(g, k3);
                if (sp != 0) {
                    ((FightSpawnPoint_libs*)SCR_go_GetNativeObject((SCR*)sp))->FightSpawnPoint_Deactivate();
                }
            }
        }
        g++;
    }
    if (b == 1) {
        FightWave_Disable();
    }
    FightWave_ReleaseAllSentinelPosition();
    SCR_TrackChange_C(0, (SCR_tt_Function_*)lbl_1_bss_2BC);
}

long FightWave_libs::FightWave_UpdateOnSP(long g, long& out) {
    SCR2CPP_Context ctx(m_scr);
    if (FightWave_Group_GetEnemyNumber_Max(g) <= 0) {
        return 1;
    }
    long type = FightWave_Group_GetEnemyType(g);
    long active = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_GetEnemyActiveCountByType(type);
    if (FightWave_Group_GetEnemyCount(g) == FightWave_Group_GetEnemyNumber_Total(g) && FightWave_Group_GetEnemyNumber_Total(g) > 0) {
        long act = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_GetEnemyActiveCount();
        if (act <= 0) {
            goto RET1;
        }
        if (*(long*)(*(char**)((char*)this + 0xc) + 4) == 0) {
            goto RET0;
        }
    RET1:
        return 1;
    }
    if (*(long*)((char*)m_vars + 0x724) == 0) {
        if (active < FightWave_Group_GetEnemyNumber_Max(g)) {
            goto L_C;
        }
    }
    if (*(long*)((char*)m_vars + 0x724) == 0) {
        goto RET0;
    }
    if (FightWave_Group_GetEnemyCount(g) >= FightWave_Group_GetEnemyNumber_Total(g)) {
        goto RET0;
    }
L_C:
    if (FightWave_Group_GetEnemyCount(g) == FightWave_Group_GetEnemyNumber_Total(g)) {
        goto RET0;
    }
    if (*(long*)((char*)m_vars + 0x724) == 0) {
        goto SPAWN;
    }
    if (FightWave_GroupSpawnConditionMet(g) == 0) {
        goto RET0;
    }
    if (!(FightWave_Group_GetDelayTimer(g) <= 0.0f)) {
        goto RET0;
    }
    if (((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_IsFightingInProgress() == 0) {
        goto RET0;
    }
SPAWN:
    FightWave_Spawn_SpawnPoints(g, out, 0, 0);
RET0:
    return 0;
}

long FightWave_libs::FightWave_UpdateWithGroups() {
    SCR2CPP_Context ctx(m_scr);
    long g;
    long ret = 1;
    long out = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_GetEnemyActiveCount();
    for (g = 0; g < FightWave_Group_GetCount(); g++) {
        if (*(long*)((char*)m_vars + 0x724) == 1) {
            if (FightWave_GroupSpawnConditionMet(g) != 0) {
                if (FightWave_Group_GetDelayTimer(g) > 0.0f) {
                    if (((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_IsFightingInProgress() != 0) {
                        float dt = TIME_GetDT_C();
                        float d = FightWave_Group_GetDelayTimer(g);
                        FightWave_Group_SetDelayTimer(g, d - dt);
                    }
                }
            }
        }
        if (FightWave_UpdateOnSP(g, out) == 0) {
            ret = 0;
        }
    }
    return ret;
}

object FightWave_libs::FightWave_GetShootPointByIndex(long i) {
    SCR2CPP_Context ctx(m_scr);
    if ((unsigned long)i <= 9) {
        void* h = *(void**)((char*)m_vars + i * 4 + 0x79c);
        return *(object*)&h;
    }
    object z;
    return z;
}
