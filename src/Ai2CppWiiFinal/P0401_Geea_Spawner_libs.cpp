#include "ai2cpp/interfaces.h"
#include "ai2cpp/vector_ops.h"

struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
long SCR_ObjMe_C();
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }
void* SCR_go_GetNativeObject(SCR* scr);
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
void ZDE_GetMin_C(ZDE* z, MTH_tt_Vector3* v);
void ZDE_GetMax_C(ZDE* z, MTH_tt_Vector3* v);
void ZDE_LocalPosGet_C(ZDE* z, MTH_tt_Vector3* v);
void MTH_VecLocalToGlobal_C(OBJ* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
float MTH_FloatRand_C(float a, float b);
long MTH_IntRand_C(long a, long b);
long MTH_VecNullEpsilon_C(MTH_tt_Vector3* v);
void OBJ_PosSet_C(OBJ* o, MTH_tt_Vector3* v);
long SCR_IsValidTrigger_C(SCR_tt_Trigger_* t);
void SCR_CallTrigger_C(SCR_tt_Trigger_* t);
struct SCR_tt_Signal_ { long a, b, c; char pad[0x54 - 12]; };
long SCR_CreateSignal(SCR* scr, char* name, long (*cb)(void*, ViD_tt_Stock_&));
long SCR_CBAdd_C(SCR* scr, long n, SCR_tt_Signal_* sig);
float TIME_GetDT_C();
void* SCR_go_GetUniverseInit();
unsigned long LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);
long ZDE_ZdePosOverlap_C(ZDE* z, MTH_tt_Vector3* v);


class Geea_Manager_libs {
public:
    void GeeaManager_InformFightingInProgress(long a, long b);
    long GeeaManager_IsOtherFightingInProgress();
    long GeeaManager_ShouldKeepInteraction();
    long GeeaManager_IsNotDroneFightingInProgress();
    object GeeaManager_SpawnEnemy(long, object, vector, vector);
    void GeeaManager_PauseAllMoverOf(object o);
    void GeeaManager_UnPauseAllMoverOf(object o);
    void GeeaManager_PlayerIsDetected();
    void GeeaManager_UnactivateAllMoverOf(object o);
    void GeeaManager_KillAllMoverOf(object o);
    void Geea_Manager_Functions_Sound_SafePlaySound(long id, object o, long n);
    void Geea_Manager_Functions_Sound_SafeStopSound(long id, object o, long n);
};
class RS2_PlayerController_libs {
public:
    long PC_IsLockIngredient();
};
class RS2_Pawn_Player_libs {
public:
    long PawnPlr_IsInExplorationMode();
    void PawnPlr_SetExplorationMode();
    void PawnPlr_SetKeepInteractionMode(long v);
    long PawnPlr_IsCombatModeActive();
    void PawnPlr_SetCombatMode();
    long PawnPlr_GetCrossing();
};
class RS2_EnemyManager_libs {
public:
    void EnemyManager_NotifyBreakableExplosion();
};
class RS2_Hud_libs {
public:
    void Hud_UpdateEnemyCounter(long v);
};
class GEEA_Mover_libs {
public:
    void SetSpawnWayPoint(long v);
    void GEEA_Mover_Function_SetSpeed(float v);
    void GEEA_Mover_Function_SetEnterSpeed(float v);
    long GEEA_Mover_Function_GetSpawnerID();
    void GEEA_Mover_Function_SetSpawnerID(long v);
};

class Geea_Spawner_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    char m_pad14[0x10];   // unknown members up to 0x24
    Geea_Spawner_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~Geea_Spawner_libs();
    void GEEA_Spawner_Functions_Sound_OnBeginWaitingBeforeASpawn();
    void GEEA_Spawner_Functions_Sound_OnBeginWaitingBeforeFirstSpawn();
    void GEEA_Spawner_Functions_Sound_OnEndWaitingBeforeASpawn();
    void GEEA_Spawner_Functions_Sound_SafePlaySound(long, long);
    void GEEA_Spawner_Functions_Sound_SafeStopSound(long, long);
    void GEEA_Spawner_Functions_StopSound_OnEndWaitingBeforeASpawn();
    long GEEA_Spawner_GetDefaultZDENum();
    object GEEA_Spawner_GetFloorReference();
    long GEEA_Spawner_GetShadowState();
    long GEEA_Spawner_GetZDENum(long);
    long GEEA_Spawner_GetZDEOver(vector);
    void* GEEA_Spawner_GetZDE();
    float GEEA_Spawner_HeightBall();
    void GEEA_Spawner_SetHeightBall(float);
    long GEEA_Spawner_UseMultiZDE();
    void Geea_Spawner_Activate(long);
    void Geea_Spawner_AddTimerToGoTimeBeetwenSpawn();
    void Geea_Spawner_AddTimerToGoTimeBeforeSpawn();
    void Geea_Spawner_AddTimerToGo(float);
    long Geea_Spawner_Callback_Init(SCR*);
    static void Geea_Spawner_Callback_StaticInit();
    void Geea_Spawner_Detection_Update();
    float Geea_Spawner_FirstSpawnTps();
    long Geea_Spawner_Functions_Init(SCR*);
    long Geea_Spawner_Functions_Sounds_Init(SCR*);
    static void Geea_Spawner_Functions_Sounds_StaticInit();
    static void Geea_Spawner_Functions_StaticInit();
    long Geea_Spawner_GetNbSpawnedElement();
    vector Geea_Spawner_GetPos();
    vector Geea_Spawner_GetSight();
    long Geea_Spawner_GetSpawnId();
    vector Geea_Spawner_GetSpawnPointPos(object);
    vector Geea_Spawner_GetSpawnPointSight(object);
    object Geea_Spawner_GetSpawnPoint(long);
    object Geea_Spawner_GetSpawnWayPoint(long, long);
    object Geea_Spawner_GetSpawnedElement(long);
    float Geea_Spawner_GetTimerBeforeSpawn();
    void Geea_Spawner_Initialize();
    void Geea_Spawner_KillAllMyMover();
    long Geea_Spawner_OnDestroy(ViD_tt_Stock_&);
    void Geea_Spawner_Pause(long);
    long Geea_Spawner_PlayerHasBeenDetected();
    void Geea_Spawner_PlayerHasBeenSeen();
    long Geea_Spawner_Public_Init(SCR*);
    static void Geea_Spawner_Public_StaticInit();
    void Geea_Spawner_RemoveEntity(object);
    void Geea_Spawner_ReportMoveOnEntity();
    long Geea_Spawner_ShouldPause();
    void Geea_Spawner_SpawnEntity();
    void Geea_Spawner_UnPause();
    void Geea_Spawner_UnactivateAllMyMover();
    void Geea_Spawner_Update();
    static long TRIGGER_Geea_Spawner_OnDestroy(void*, ViD_tt_Stock_&);
};

object lbl_1_bss_FD8;  // constructed by this unit's static initializer (fn_1_266074)
#define lbl_1_bss_FD8 (*(void**)&lbl_1_bss_FD8)
static void* lbl_1_bss_FE4;
static void* lbl_1_bss_FE0;

void Geea_Spawner_libs::GEEA_Spawner_Functions_Sound_SafePlaySound(long id, long n) {
    SCR2CPP_Context ctx(m_scr);
    ((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_FD8, 0, 0)))->Geea_Manager_Functions_Sound_SafePlaySound(id, ObjMe(), n);
}
void Geea_Spawner_libs::GEEA_Spawner_Functions_Sound_SafeStopSound(long id, long n) {
    SCR2CPP_Context ctx(m_scr);
    ((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_FD8, 0, 0)))->Geea_Manager_Functions_Sound_SafeStopSound(id, ObjMe(), n);
}
void Geea_Spawner_libs::GEEA_Spawner_Functions_Sound_OnBeginWaitingBeforeASpawn() {
    SCR2CPP_Context ctx(m_scr);
    GEEA_Spawner_Functions_Sound_SafePlaySound(*(long*)((char*)m_initVars + 0xbe4), 0);
}
// NONMATCHING: 99.2% initVars base register chosen differently (r4 vs r3) around the 0x8dc compare
void Geea_Spawner_libs::GEEA_Spawner_Functions_Sound_OnBeginWaitingBeforeFirstSpawn() {
    SCR2CPP_Context ctx(m_scr);
    char* iv = (char*)m_initVars;
    long s = *(long*)(iv + 0x8dc);
    if ((unsigned long)(s - 0x1a) <= 4) {
        GEEA_Spawner_Functions_Sound_SafePlaySound(1, 0);
    } else {
        GEEA_Spawner_Functions_Sound_SafePlaySound(*(long*)(iv + 0xbe0), 0);
    }
}
void Geea_Spawner_libs::GEEA_Spawner_Functions_Sound_OnEndWaitingBeforeASpawn() {
    SCR2CPP_Context ctx(m_scr);
    GEEA_Spawner_Functions_Sound_SafePlaySound(*(long*)((char*)m_initVars + 0xbe8), 0);
}
void Geea_Spawner_libs::GEEA_Spawner_Functions_StopSound_OnEndWaitingBeforeASpawn() {
    SCR2CPP_Context ctx(m_scr);
    GEEA_Spawner_Functions_Sound_SafeStopSound(*(long*)((char*)m_initVars + 0xbec), 0);
}
void Geea_Spawner_libs::Geea_Spawner_Functions_Sounds_StaticInit() {
    lbl_1_bss_FD8 = (void*)LOA_pt_KeySearchRealAddress(0xa9300199, 0);
}
long Geea_Spawner_libs::Geea_Spawner_Functions_Sounds_Init(SCR* scr) {
    return 0;
}
// NONMATCHING: 73.4% out-of-range null return is laid out after the valid path (branch layout)
object Geea_Spawner_libs::Geea_Spawner_GetSpawnWayPoint(long a, long b) {
    SCR2CPP_Context ctx(m_scr);
    if (b >= 6) {
        return object();
    }
    if (a < 6) {
        long ia = a * 0x18;
        long ib = b * 4;
        return *(object*)((char*)m_initVars + ia + ib + 0xb18);
    }
    return object();
}
object Geea_Spawner_libs::GEEA_Spawner_GetFloorReference() {
    SCR2CPP_Context ctx(m_scr);
    return *(object*)((char*)m_initVars + 0xbd0);
}
vector Geea_Spawner_libs::Geea_Spawner_GetPos() {
    SCR2CPP_Context ctx(m_scr);
    vector r;
    OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&r);
    return r;
}
vector Geea_Spawner_libs::Geea_Spawner_GetSight() {
    SCR2CPP_Context ctx(m_scr);
    vector r;
    OBJ_SightGet_C(m_obj, (MTH_tt_Vector3*)&r);
    return r;
}
long Geea_Spawner_libs::Geea_Spawner_GetSpawnId() {
    SCR2CPP_Context ctx(m_scr);
    long cnt = *(long*)((char*)m_initVars + 0xb10);
    if (cnt <= 0) {
        return -1;
    }
    if (*(long*)((char*)m_initVars + 0xb08) != 0) {
        *(long*)((char*)m_initVars + 0xb0c) += 1;
        while (*(long*)((char*)m_initVars + 0xb0c) >= *(long*)((char*)m_initVars + 0xb10)) {
            *(long*)((char*)m_initVars + 0xb0c) -= *(long*)((char*)m_initVars + 0xb10);
        }
        return *(long*)((char*)m_initVars + 0xb0c);
    }
    return MTH_IntRand_C(0, cnt);
}
object Geea_Spawner_libs::Geea_Spawner_GetSpawnPoint(long a) {
    SCR2CPP_Context ctx(m_scr);
    if (a < 0) return object();
    return *(object*)((char*)m_initVars + a * 0x18 + 0xb18);
}
void* Geea_Spawner_libs::GEEA_Spawner_GetZDE() {
    SCR2CPP_Context ctx(m_scr);
    return OBJ_MDFGet_C(m_obj, 0x13, *(long*)((char*)m_initVars + 0xbb8));
}

float Geea_Spawner_libs::GEEA_Spawner_HeightBall() {
    SCR2CPP_Context ctx(m_scr);
    vector b;
    vector a;
    if (*(long*)((char*)m_initVars + 0xc04) != 0) {
        OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&a);
        OBJ_PosGet_C((OBJ*)lbl_1_bss_FE4, (MTH_tt_Vector3*)&b);
        return *(float*)((char*)m_vars + 0xc) + b.z - a.z;
    }
    return *(float*)((char*)m_vars + 0xc);
}
void Geea_Spawner_libs::GEEA_Spawner_SetHeightBall(float f) {
    SCR2CPP_Context ctx(m_scr);
    *(float*)((char*)m_vars + 0xc) = f;
}
long Geea_Spawner_libs::GEEA_Spawner_UseMultiZDE() {
    SCR2CPP_Context ctx(m_scr);
    long r = *(long*)((char*)m_initVars + 0xbbc);
    r = (long)(((unsigned long)(-r) & ~(unsigned long)r) >> 31);
    return r;
}
long Geea_Spawner_libs::GEEA_Spawner_GetZDENum(long idx) {
    SCR2CPP_Context ctx(m_scr);
    return (long)OBJ_MDFGet_C(m_obj, 0x13, *(long*)((char*)m_initVars + idx * 4 + 0xbc0));
}
long Geea_Spawner_libs::GEEA_Spawner_GetZDEOver(vector v) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < *(long*)((char*)m_initVars + 0xbbc); i++) {
        ZDE* z = (ZDE*)OBJ_MDFGet_C(m_obj, 0x13, *(long*)((char*)m_initVars + i * 4 + 0xbc0));
        if (z != 0) {
            if (ZDE_ZdePosOverlap_C(z, (MTH_tt_Vector3*)&v)) {
                return i;
            }
        }
    }
    return -1;
}
long Geea_Spawner_libs::GEEA_Spawner_GetDefaultZDENum() {
    SCR2CPP_Context ctx(m_scr);
    long v = *(long*)((char*)m_initVars + 0xbb8);
    return v;
}
long Geea_Spawner_libs::GEEA_Spawner_GetShadowState() {
    SCR2CPP_Context ctx(m_scr);
    long v = *(long*)((char*)m_initVars + 0xbdc);
    return v;
}

inline vector SightOfObj(OBJ* o) { vector r; OBJ_SightGet_C(o, (MTH_tt_Vector3*)&r); return r; }
vector Geea_Spawner_libs::Geea_Spawner_GetSpawnPointSight(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (o.m_handle != 0) {
        return SightOfObj((OBJ*)o.m_handle);
    }
    return Geea_Spawner_GetSight();
}
void Geea_Spawner_libs::Geea_Spawner_RemoveEntity(object o) {
    SCR2CPP_Context ctx(m_scr);
    long found = 0;
    long i = ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0)))->GEEA_Mover_Function_GetSpawnerID();
    for (; i < *(long*)((char*)m_initVars + 0xae4); i++) {
        if (found != 0) {
            *(long*)((char*)m_initVars + (i - 1) * 4 + 0x8e0) = *(long*)((char*)m_initVars + i * 4 + 0x8e0);
            void* h = OBJ_MDFGet_C((OBJ*)*(long*)((char*)m_initVars + i * 4 + 0x8dc), 0, 0);
            ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)h))->GEEA_Mover_Function_SetSpawnerID(i - 1);
        } else {
            if ((void*)*(long*)((char*)m_initVars + i * 4 + 0x8e0) == o.m_handle) {
                found = 1;
            }
        }
    }
    *(long*)((char*)m_initVars + 0xae4) = *(long*)((char*)m_initVars + 0xae4) - 1;
}

long Geea_Spawner_libs::Geea_Spawner_GetNbSpawnedElement() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0xae4);
}
object Geea_Spawner_libs::Geea_Spawner_GetSpawnedElement(long idx) {
    SCR2CPP_Context ctx(m_scr);
    return *(object*)((char*)m_initVars + idx * 4 + 0x8e0);
}
void Geea_Spawner_libs::Geea_Spawner_PlayerHasBeenSeen() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0xbf8) == 0) {
        ((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_FE0, 0, 0)))->GeeaManager_PlayerIsDetected();
    }
    *(long*)((char*)m_initVars + 0xbfc) = 1;
}
long Geea_Spawner_libs::Geea_Spawner_PlayerHasBeenDetected() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0xbf8);
}
void Geea_Spawner_libs::Geea_Spawner_UnactivateAllMyMover() {
    SCR2CPP_Context ctx(m_scr);
    ((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_FE0, 0, 0)))->GeeaManager_UnactivateAllMoverOf(ObjMe());
    Geea_Spawner_Detection_Update();
    *(long*)m_vars = 0;
}
void Geea_Spawner_libs::Geea_Spawner_KillAllMyMover() {
    SCR2CPP_Context ctx(m_scr);
    ((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_FE0, 0, 0)))->GeeaManager_KillAllMoverOf(ObjMe());
}
long Geea_Spawner_libs::Geea_Spawner_OnDestroy(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    Geea_Spawner_UnactivateAllMyMover();
    return 0;
}
long Geea_Spawner_libs::TRIGGER_Geea_Spawner_OnDestroy(void* self, ViD_tt_Stock_& stk) {
    return ((Geea_Spawner_libs*)self)->Geea_Spawner_OnDestroy(stk);
}

void Geea_Spawner_libs::Geea_Spawner_AddTimerToGo(float f) {
    SCR2CPP_Context ctx(m_scr);
    float dt = TIME_GetDT_C();
    *(float*)((char*)m_initVars + 0xaf0) = *(float*)((char*)m_initVars + 0xaf0) + dt;
    if (*(float*)((char*)m_initVars + 0xaf0) >= f) {
        *(float*)((char*)m_initVars + 0xaf0) = f;
    }
}
void Geea_Spawner_libs::Geea_Spawner_AddTimerToGoTimeBeetwenSpawn() {
    SCR2CPP_Context ctx(m_scr);
    Geea_Spawner_AddTimerToGo(*(float*)((char*)m_initVars + 0xaec));
}
float Geea_Spawner_libs::Geea_Spawner_FirstSpawnTps() {
    SCR2CPP_Context ctx(m_scr);
    if ((unsigned long)(*(long*)((char*)m_initVars + 0x8dc) - 0x1a) <= 4) {
        float v = *(float*)((char*)m_initVars + 0xaf8);
        if (v > 0.0f) {
            return v;
        }
        if (v == 0.0f) {
            return 0.001f;
        }
        return 1.5f;
    }
    return *(float*)((char*)m_initVars + 0xaf8);
}
float Geea_Spawner_libs::Geea_Spawner_GetTimerBeforeSpawn() {
    SCR2CPP_Context ctx(m_scr);
    float t = *(float*)((char*)m_initVars + 0xaec);
    if (*(float*)((char*)m_initVars + 0xaf4) > 0.0f) {
        t = t + *(float*)((char*)m_initVars + 0xaf4);
    }
    if (*(long*)((char*)m_initVars + 0xae8) == 0) {
        if (Geea_Spawner_FirstSpawnTps() > 0.0f) {
            t = t + Geea_Spawner_FirstSpawnTps();
        }
    }
    return t;
}
void Geea_Spawner_libs::Geea_Spawner_AddTimerToGoTimeBeforeSpawn() {
    SCR2CPP_Context ctx(m_scr);
    Geea_Spawner_AddTimerToGo(Geea_Spawner_GetTimerBeforeSpawn());
}
long Geea_Spawner_libs::Geea_Spawner_ShouldPause() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0x8dc) == 0x20) {
        return 0;
    }
    long r = 0;
    if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e70)))->PC_IsLockIngredient() ||
        ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetCrossing()) {
        r = 1;
    }
    return r;
}
void Geea_Spawner_libs::Geea_Spawner_Pause(long v) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 0x18) = v;
    ((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_FE0, 0, 0)))->GeeaManager_PauseAllMoverOf(ObjMe());
}
void Geea_Spawner_libs::Geea_Spawner_UnPause() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 0x18) = 0;
    ((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_FE0, 0, 0)))->GeeaManager_UnPauseAllMoverOf(ObjMe());
}

// NONMATCHING: 99.0% register allocation of the sound flag value and the string literal base
void Geea_Spawner_libs::Geea_Spawner_Initialize() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 0x18) = 0;
    long v = 1;
    if ((unsigned long)(*(long*)((char*)m_initVars + 0x8dc) - 0x1a) <= 5) {
        v = 0;
    }
    *(long*)((char*)m_initVars + 0xb00) = v;
    SCR_tt_Signal_ sig;
    ((long (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(&sig, m_scr, (char*)"Geea_Spawner_OnDestroy", &TRIGGER_Geea_Spawner_OnDestroy);
    SCR_CBAdd_C(m_scr, 0xdffff, &sig);
    *(float*)((char*)m_initVars + 0xaf0) = *(float*)((char*)m_initVars + 0xaec);
    vector t = Geea_Spawner_GetPos();
    *(vector*)((char*)m_initVars + 0xbac) = t;
}
// NONMATCHING: 99.8% one vector temporary stack slot differs at the end
void Geea_Spawner_libs::Geea_Spawner_ReportMoveOnEntity() {
    SCR2CPP_Context ctx(m_scr);
    vector* ini = (vector*)((char*)m_initVars + 0xbac);
    vector cur = Geea_Spawner_GetPos();
    vector delta(cur.x - ini->x, cur.y - ini->y, cur.z - ini->z);
    vector p = Geea_Spawner_GetPos();
    *(vector*)((char*)m_initVars + 0xbac) = p;
    if (!MTH_VecNullEpsilon_C((MTH_tt_Vector3*)&delta)) {
        for (long i = 0; i < *(long*)((char*)m_initVars + 0xae4); i++) {
            void* o = (void*)*(long*)((char*)m_initVars + i * 4 + 0x8e0);
            vector q;
            OBJ_PosGet_C((OBJ*)o, (MTH_tt_Vector3*)&q);
            vector r = q + delta;
            OBJ_PosSet_C((OBJ*)*(long*)((char*)m_initVars + i * 4 + 0x8e0), (MTH_tt_Vector3*)&r);
        }
    }
}

inline vector PosOfObj(OBJ* o) { vector r; OBJ_PosGet_C(o, (MTH_tt_Vector3*)&r); return r; }
vector Geea_Spawner_libs::Geea_Spawner_GetSpawnPointPos(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (o.m_handle != 0) {
        return PosOfObj((OBJ*)o.m_handle);
    }
    ZDE* z = (ZDE*)OBJ_MDFGet_C(m_obj, 0x13, *(long*)((char*)m_initVars + 0xb14));
    if (z != 0) {
        vector mn;
        vector mx;
        ZDE_GetMin_C(z, (MTH_tt_Vector3*)&mn);
        ZDE_GetMax_C(z, (MTH_tt_Vector3*)&mx);
        vector rnd;
        rnd.x = MTH_FloatRand_C(mn.x, mx.x);
        rnd.y = MTH_FloatRand_C(mn.y, mx.y);
        rnd.z = MTH_FloatRand_C(mn.z, mx.z);
        vector lp;
        ZDE_LocalPosGet_C(z, (MTH_tt_Vector3*)&lp);
        rnd.x = rnd.x + lp.x;
        rnd.y = rnd.y + lp.y;
        rnd.z = rnd.z + lp.z;
        vector gl;
        MTH_VecLocalToGlobal_C(m_obj, (MTH_tt_Vector3*)&rnd, (MTH_tt_Vector3*)&gl);
        rnd = gl;
        return rnd + Geea_Spawner_GetPos();
    }
    return Geea_Spawner_GetPos();
}

void Geea_Spawner_libs::Geea_Spawner_SpawnEntity() {
    SCR2CPP_Context ctx(m_scr);
    long id = Geea_Spawner_GetSpawnId();
    object sp = Geea_Spawner_GetSpawnPoint(id);
    vector pos = Geea_Spawner_GetSpawnPointPos(sp);
    vector sight = Geea_Spawner_GetSpawnPointSight(sp);
    object e = ((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_FE0, 0, 0)))->GeeaManager_SpawnEnemy(*(long*)((char*)m_initVars + 0x8dc), ObjMe(), pos, pos);
    void* mdf = OBJ_MDFGet_C((OBJ*)e.m_handle, 0, 0);
    ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)mdf))->SetSpawnWayPoint(id);
    ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)mdf))->GEEA_Mover_Function_SetSpawnerID(*(long*)((char*)m_initVars + 0xae4));
    *(long*)((char*)m_initVars + (*(long*)((char*)m_initVars + 0xae4)) * 4 + 0x8e0) = (long)e.m_handle;
    *(long*)((char*)m_initVars + 0xae4) = *(long*)((char*)m_initVars + 0xae4) + 1;
    *(long*)((char*)m_initVars + 0xae8) = *(long*)((char*)m_initVars + 0xae8) + 1;
    if (*(float*)((char*)m_initVars + 0xbd4) >= 0.0f) {
        ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)mdf))->GEEA_Mover_Function_SetSpeed(*(float*)((char*)m_initVars + 0xbd4));
    }
    if (*(float*)((char*)m_initVars + 0xbd8) >= 0.0f) {
        ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)mdf))->GEEA_Mover_Function_SetEnterSpeed(*(float*)((char*)m_initVars + 0xbd8));
    }
}

// NONMATCHING: 98.8% m_vars base register chosen differently in the trigger loop
void Geea_Spawner_libs::Geea_Spawner_Update() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0xae4) == 0) {
        vector t = Geea_Spawner_GetPos();
        *(vector*)((char*)m_initVars + 0xbac) = t;
    }
    if (Geea_Spawner_ShouldPause()) {
        if (*(long*)((char*)m_initVars + 0x18) == 0) {
            Geea_Spawner_Pause(2);
        }
    } else {
        if (*(long*)((char*)m_initVars + 0x18) == 2) {
            Geea_Spawner_UnPause();
        }
    }
    if (*(long*)((char*)m_initVars + 0x18) != 0) {
        return;
    }
    long cnt = *(long*)((char*)m_vars + 8);
    if (cnt < 0) goto L2B0;
    if (*(long*)((char*)m_initVars + 0xae8) >= cnt) goto L368;
L2B0:
    if (*(long*)((char*)m_initVars + 0xae4) >= *(long*)((char*)m_initVars + 0xae0)) goto L368;
    if (!(*(float*)((char*)m_initVars + 0xaf0) >= *(float*)((char*)m_initVars + 0xaec))) goto L368;
    {
        if (*(float*)((char*)m_initVars + 0xaf0) >= Geea_Spawner_GetTimerBeforeSpawn()) {
            Geea_Spawner_SpawnEntity();
            *(float*)((char*)m_initVars + 0xaf0) = 0.0f;
            *(long*)((char*)m_initVars + 0xafc) = 0;
            GEEA_Spawner_Functions_Sound_OnEndWaitingBeforeASpawn();
            GEEA_Spawner_Functions_StopSound_OnEndWaitingBeforeASpawn();
        } else {
            if (*(long*)((char*)m_initVars + 0xafc) == 0) {
                GEEA_Spawner_Functions_Sound_OnBeginWaitingBeforeASpawn();
                if (*(long*)((char*)m_initVars + 0xae8) == 0) {
                    GEEA_Spawner_Functions_Sound_OnBeginWaitingBeforeFirstSpawn();
                }
            }
            *(long*)((char*)m_initVars + 0xafc) = 1;
            Geea_Spawner_AddTimerToGoTimeBeforeSpawn();
        }
    }
    goto L370;
L368:
    Geea_Spawner_AddTimerToGoTimeBeetwenSpawn();
L370:
    ;
    if (*(long*)((char*)m_initVars + 0xba8) != 0) {
        Geea_Spawner_ReportMoveOnEntity();
    }
    void* mv = m_vars;
    long cnt2 = *(long*)((char*)mv + 8);
    if (cnt2 > 0) {
        if (*(long*)((char*)m_initVars + 0xae8) >= cnt2) {
            if (*(long*)((char*)m_initVars + 0xae4) <= 0) {
                *(long*)mv = 0;
                for (long off = 0, i = 0; i < 5; i++, off += 0xe0) {
                    if (SCR_IsValidTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + off + 0x1c))) {
                        SCR_CallTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + off + 0x1c));
                    }
                }
            }
        }
    }
    Geea_Spawner_Detection_Update();
}

// NONMATCHING: 99.4% initVars base register reuse differs in the fight-state branches
void Geea_Spawner_libs::Geea_Spawner_Detection_Update() {
    SCR2CPP_Context ctx(m_scr);
    if ((*(long*)((char*)m_initVars + 0x18)) != 0) {
        if ((*(long*)((char*)m_initVars + 0xbf8)) != 0) {
            *(long*)((char*)m_initVars + 0xbf8) = 0;
            if ((*(long*)((char*)m_initVars + 0xb00)) != 0) {
                ((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_FE0, 0, 0)))->GeeaManager_InformFightingInProgress(0, (*(long*)((char*)m_initVars + 0xb04)));
                if (((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_FE0, 0, 0)))->GeeaManager_IsOtherFightingInProgress() == 0 && ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_IsInExplorationMode() == 0) {
                    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_SetExplorationMode();
                } else if (((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_FE0, 0, 0)))->GeeaManager_ShouldKeepInteraction() != 0) {
                    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_SetKeepInteractionMode(1);
                }
            }
        }
    } else {
        if ((*(long*)((char*)m_initVars + 0xae4)) > 0) {
            if ((*(long*)((char*)m_initVars + 0xbfc)) != 0) {
                if ((*(long*)((char*)m_initVars + 0xbf8)) == 0) {
                    if ((*(long*)((char*)m_initVars + 0xc00)) != 0 && *(void**)((char*)SCR_go_GetUniverseInit() + 0x13e7c) != 0) {
                        ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_NotifyBreakableExplosion();
                    }
                    *(long*)((char*)m_initVars + 0xbf8) = 1;
                    if ((*(long*)((char*)m_initVars + 0xb00)) != 0) {
                        ((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_FE0, 0, 0)))->GeeaManager_InformFightingInProgress(1, (*(long*)((char*)m_initVars + 0xb04)));
                        if (((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_IsCombatModeActive() == 0) {
                            ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_SetCombatMode();
                            if (((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_FE0, 0, 0)))->GeeaManager_IsNotDroneFightingInProgress() == 0) {
                                if (((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_FE0, 0, 0)))->GeeaManager_ShouldKeepInteraction() != 0) {
                                    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_SetKeepInteractionMode(1);
                                }
                                ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_UpdateEnemyCounter(-1);
                            }
                        } else {
                            if (((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_FE0, 0, 0)))->GeeaManager_ShouldKeepInteraction() == 0) {
                                ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_SetKeepInteractionMode(0);
                            }
                        }
                    }
                    for (long i = 0, off = 0; i < 5; i++, off += 0xe0) {
                        if (SCR_IsValidTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + off + 0x47c))) {
                            SCR_CallTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + off + 0x47c));
                        }
                    }
                }
                (*(float*)((char*)m_initVars + 0xbf4)) = (*(float*)((char*)m_initVars + 0xbf0));
            } else {
                if ((*(long*)((char*)m_initVars + 0xbf8)) != 0) {
                    if ((*(float*)((char*)m_initVars + 0xbf4)) <= 0.0f) {
                        *(long*)((char*)m_initVars + 0xbf8) = 0;
                        if ((*(long*)((char*)m_initVars + 0xb00)) != 0) {
                            ((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_FE0, 0, 0)))->GeeaManager_InformFightingInProgress(0, (*(long*)((char*)m_initVars + 0xb04)));
                            if (((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_FE0, 0, 0)))->GeeaManager_IsOtherFightingInProgress() == 0 && ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_IsInExplorationMode() == 0) {
                                ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_SetExplorationMode();
                            } else if (((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_FE0, 0, 0)))->GeeaManager_ShouldKeepInteraction() != 0) {
                                ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_SetKeepInteractionMode(1);
                            }
                        }
                    } else {
                        (*(float*)((char*)m_initVars + 0xbf4)) = (*(float*)((char*)m_initVars + 0xbf4)) - TIME_GetDT_C();
                    }
                }
            }
        } else {
            if ((*(long*)((char*)m_initVars + 0xbf8)) != 0) {
                *(long*)((char*)m_initVars + 0xbf8) = 0;
                if ((*(long*)((char*)m_initVars + 0xb00)) != 0) {
                    ((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_FE0, 0, 0)))->GeeaManager_InformFightingInProgress(0, (*(long*)((char*)m_initVars + 0xb04)));
                    if (((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_FE0, 0, 0)))->GeeaManager_IsOtherFightingInProgress() == 0 && ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_IsInExplorationMode() == 0) {
                        ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_SetExplorationMode();
                    } else if (((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_FE0, 0, 0)))->GeeaManager_ShouldKeepInteraction() != 0) {
                        ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_SetKeepInteractionMode(1);
                    }
                }
            }
        }
    }
    (*(long*)((char*)m_initVars + 0xbfc)) = 0;
}
