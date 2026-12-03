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

class RS2_Enemy_libs {
public:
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
    long FightWave_Spawn_SpawnPoints(long, long&, long, long);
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
    long h = *(long*)((char*)m_vars + g * 0x2f4 + i * 4 + 0xa7c);
    if (h != 0) {
        return (long)OBJ_MDFGet_C((OBJ*)h, 0, 0);
    }
    return 0;
}

long FightWave_libs::FightWave_Group_GetPickupEnemySpawned(long g, long j) {
    SCR2CPP_Context ctx(m_scr);
    long r = *(long*)((char*)m_vars + g * 0x48 + j * 8 + 0x2594);
    return r;
}

object FightWave_libs::FightWave_Group_GetPickupEnemy(long g, long j) {
    SCR2CPP_Context ctx(m_scr);
    object r;
    r.m_handle = *(void**)((char*)m_vars + g * 0x48 + j * 8 + 0x2590);
    return r;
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
    *(long*)((char*)m_vars + g * 0x48 + j * 8 + 0x2594) = v;
}

void FightWave_libs::FightWave_Group_SetPickupEnemy(long g, long j, object o) {
    SCR2CPP_Context ctx(m_scr);
    *(void**)((char*)m_vars + g * 0x48 + j * 8 + 0x2590) = o.m_handle;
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

void FightWave_libs::FightWave_Group_Init() {
    SCR2CPP_Context ctx(m_scr);
    long g = 0;
    long off = 0;
    while (g < FightWave_Group_GetCount()) {
        *(float*)((char*)m_vars + off + 0x25b8) = FightWave_Group_GetTurretBehaviourDistMin_Init(g);
        *(long*)((char*)m_vars + off + 0x25bc) = FightWave_Group_GetEnemyType_Init(g);
        *(long*)((char*)m_vars + off + 0x25c0) = FightWave_Group_GetEnemyNumber_Total_Init(g);
        *(long*)((char*)m_vars + off + 0x25c4) = FightWave_Group_GetEnemyNumber_Max_Init(g);
        *(long*)((char*)m_vars + off + 0x2580) = 0;
        *(long*)((char*)m_vars + off + 0x2588) = FightWave_Group_GetKilledEnemyForSpawn(g);
        *(float*)((char*)m_vars + off + 0x258c) = FightWave_Group_GetDelayBeforeSpawn(g);
        for (long j = 0; j < 5; j++) {
            *(long*)((char*)m_vars + off + j * 8 + 0x2594) = 0;
            *(long*)((char*)m_vars + off + j * 8 + 0x2590) = 0;
        }
        if (FightWave_Group_IsNotPresentAtStart(g)) {
            *(long*)((char*)m_vars + 0x724) = 1;
        }
        g++;
        off += 0x48;
    }
}
