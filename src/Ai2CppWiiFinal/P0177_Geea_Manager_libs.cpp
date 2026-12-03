#include "ai2cpp/interfaces.h"

long SCR_ObjMe_C();
void* SCR_go_GetNativeObject(SCR* scr);
struct MDF;
void Debug_Assert(SCR* scr, object o, long cond, char* msg);
struct ObjFromPtr : object { ObjFromPtr(OBJ* p) { m_handle = (void*)p; } };
OBJ* OBJ_MDFGet_C(OBJ* o, long a, long b);
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }
void* SCR_go_GetUniverseInit();
OBJ* SCR_MainActorGet_C(long a);
void OBJ_ControlRenderSet_C(OBJ* o, long a);
void OBJ_ControlApplySet_C(OBJ* o, long a);
void MDF_ControlApplySet_C(MDF* m, long a);
void OBJ_PosSet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightSet_C(OBJ* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
float MTH_VecNorm_C(MTH_tt_Vector3* v);
float TIME_Get_C();

class GEEA_Mover_libs {
public:
    object GEEA_Mover_GetSpawner();
    void GEEA_Mover_CleanUp();
    void GEEA_Mover_SetPaused(long v);
    void GEEA_Mover_Function_CleanAttackAnim();
    void GEEA_Mover_Ticket_CleanTicket();
    void GEEA_Mover_Functions_RemoveTargetting();
    void GEEA_Mover_SetSpawner(object o);
    void Geea_Mover_FirstInitialize();
    long GEEA_Mover_GetType();
    long GEEA_Mover_IsPaused();
    void GEEA_Mover_Reinit();
    void GEEA_Mover_AttackAllowed();
    void GEEA_Mover_SetType(long t);
    void GEEA_Mover_Create();
};
class Geea_Spawner_libs {
public:
    void Geea_Spawner_RemoveEntity(object o);
};
class RS2_EnemyManager_libs {
public:
    long EnemyManager_IsFightingInProgress();
    long EnemyManager_DroneCanAttack();
};
class RS2_Pawn_Player_libs {
public:
    void PawnPlr_SetGeeaManager(object o);
};

class RS2_Actor_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    char m_pad18[0xC];
    RS2_Actor_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Actor_libs();
    virtual long Actor_IsActive();
    virtual long Actor_IsDead();
    virtual float Actor_GetHealth();
    virtual long Actor_SetHealth(long);
    virtual long Actor_GetAutoDamageFromSlash();
    virtual long Actor_Activate(long);
};

class Geea_Manager_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    char m_pad14[0x18];   // unknown members up to 0x2C
    Geea_Manager_libs(SCR* scr);
    virtual ~Geea_Manager_libs();
    void Geea_Manager_Public_StaticInit();
    long Geea_Manager_Public_Init(SCR* scr);
    void GeeaManager_Init();
    object GeeaManager_GetEnemyActive(long n);
    long GeeaManager_GetEnemyActiveCountByType(long t);
    vector GeeaManager_GetPlayerPosition();
    long GeeaManager_GetEnemyCountAroundPlayer(float r);
    void GeeaManager_UnactiveEnemy(object o);
    void GeeaManager_PauseEnemy(object o);
    void GeeaManager_UnPauseEnemy(object o);
    void GeeaManager_ActiveEnemy(object o);
    void GeeaManager_DisableAll();
    long GeeaManager_GetEnemyActiveCount();
    void Geea_Manager_Functions_Ticket_LeaveAttackState(object o);
    void Geea_Manager_Functions_StaticInit();
    long Geea_Manager_Functions_Init(SCR* scr);
    long Geea_Manager_Functions_Ticket_FindObject(object o);
    long Geea_Manager_Functions_Ticket_InAttackState(object o);
    void Geea_Manager_Functions_Ticket_FrameAttack(object o, long v);
    void Geea_Manager_Functions_Ticket_CallBackObject();
    void Geea_Manager_Functions_Ticket_StaticInit();
    long Geea_Manager_Functions_Ticket_Init(SCR* scr);
    object GeeaManager_GetEnemyToSpawn(long type);
    object GeeaManager_SpawnEnemy(long type, object spawner, vector pos, vector sight);
    long GeeaManager_UnactivateAllMoverOf(object s);
    void GeeaManager_KillEnemy(object o);
    long GeeaManager_KillAllMoverOf(object s);
    long GeeaManager_PauseAllMoverOf(object s);
    long GeeaManager_UnPauseAllMoverOf(object s);
    long GeeaManager_IsFightingInProgress();
    long GeeaManager_ShouldKeepInteraction();
    long GeeaManager_IsDroneFightingInProgress();
    long GeeaManager_IsNotDroneFightingInProgress();
    long GeeaManager_IsOtherFightingInProgress();
    void GeeaManager_InformFightingInProgress(long b, long c);
    long GeeaManager_IsDroneFightingPrioritary();
    long GeeaManager_IsDroneFightingNotPrioritary();
    long GeeaManager_EnemyManagerAuthorization();
    long GeeaManager_IsDroneFightingAuthorized();
    object GeeaManager_GetTargetToParry();
    long GeeaManager_IsTargetToParry(object o);
    long GeeaManager_SetTargetToParry(object o);
    void GeeaManager_ResetTargetToParry(object o);
    // END-MEMBERS
};

object Global_DuplicateInGlobal(SCR* scr, object a, object b);

#define GIV(o) (*(long*)((char*)m_initVars + (o)))

void Geea_Manager_libs::Geea_Manager_Public_StaticInit() {}

long Geea_Manager_libs::Geea_Manager_Public_Init(SCR* scr) { return 0; }

void Geea_Manager_libs::GeeaManager_Init() {
    SCR2CPP_Context ctx(m_scr);
    long i;
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_SetGeeaManager(ObjMe());
    GIV(0x8) = 1;
    GIV(0xBC) = 0;
    GIV(0xC0) = 0;
    GIV(0xC4) = 0;
    GIV(0xA00) = 0;
    GIV(0xA04) = 0;
    GIV(0xCF8) = 0;
    GIV(0xCFC) = 0;
    GIV(0xD00) = 0;
    for (i = 0; i < GIV(0x14); i++) {
        OBJ* e = *(OBJ**)((char*)m_initVars + 0x18 + 4 * i);
        if (e != 0) {
            OBJ* o = OBJ_MDFGet_C(e, 0, 0);
            ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)o))->Geea_Mover_FirstInitialize();
        }
    }
    for (i = 0; i < 4; i++) {
        *(long*)((char*)m_initVars + 0xD04 + 0x10 * i) = -1;
    }
    for (i = 0; i < 2; i++) {
        *(long*)((char*)m_initVars + 0xD44 + 0x10 * i) = -1;
    }
}

object Geea_Manager_libs::GeeaManager_GetEnemyActive(long n) {
    SCR2CPP_Context ctx(m_scr);
    long k = n;
    for (long i = 0; i < GIV(0xBC); i++) {
        OBJ* e = *(OBJ**)((char*)m_initVars + 0xC8 + 4 * i);
        OBJ* o = OBJ_MDFGet_C(e, 0, 0);
        if (((RS2_Actor_libs*)SCR_go_GetNativeObject((SCR*)o))->Actor_IsActive() == 1) {
            k--;
            if (k < 0) {
                return *(object*)((char*)m_initVars + 0xC8 + 4 * i);
            }
        }
    }
    return object();
}

// NONMATCHING: 99.4% register allocation of the count and loop index differs
long Geea_Manager_libs::GeeaManager_GetEnemyActiveCountByType(long t) {
    SCR2CPP_Context ctx(m_scr);
    long i;
    long cnt = 0;
    for (i = 0; i < GIV(0xBC); i++) {
        OBJ* e = *(OBJ**)((char*)m_initVars + 0xC8 + 4 * i);
        OBJ* o = OBJ_MDFGet_C(e, 0, 0);
        if (((RS2_Actor_libs*)SCR_go_GetNativeObject((SCR*)o))->Actor_IsActive() == 1) {
            if (((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)o))->GEEA_Mover_GetType() == t) {
                cnt++;
            }
        }
    }
    return cnt;
}

vector Geea_Manager_libs::GeeaManager_GetPlayerPosition() {
    SCR2CPP_Context ctx(m_scr);
    vector p;
    OBJ_PosGet_C(SCR_MainActorGet_C(0), &p);
    return p;
}

// NONMATCHING: 99.9% register/stack slot of the player and enemy vectors differs
long Geea_Manager_libs::GeeaManager_GetEnemyCountAroundPlayer(float r) {
    SCR2CPP_Context ctx(m_scr);
    long i;
    long cnt = 0;
    for (i = 0; i < GIV(0xBC); i++) {
        OBJ* e = *(OBJ**)((char*)m_initVars + 0xC8 + 4 * i);
        OBJ* o = OBJ_MDFGet_C(e, 0, 0);
        if (((RS2_Actor_libs*)SCR_go_GetNativeObject((SCR*)o))->Actor_IsActive() == 1) {
            vector pl = GeeaManager_GetPlayerPosition();
            vector en;
            OBJ_PosGet_C(*(OBJ**)((char*)m_initVars + 0xC8 + 4 * i), &en);
            vector d(en.x - pl.x, en.y - pl.y, en.z - pl.z);
            if (MTH_VecNorm_C(&d) < r) {
                cnt++;
            }
        }
    }
    return cnt;
}

void Geea_Manager_libs::GeeaManager_UnactiveEnemy(object o) {
    SCR2CPP_Context ctx(m_scr);
    OBJ* m = OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0);
    if (((RS2_Actor_libs*)SCR_go_GetNativeObject((SCR*)m))->Actor_IsActive() == 1) {
        ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)m))->GEEA_Mover_CleanUp();
        ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)m))->GEEA_Mover_SetPaused(0);
        GIV(0xC0) = GIV(0xC0) - 1;
        ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)m))->GEEA_Mover_Function_CleanAttackAnim();
        ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)m))->GEEA_Mover_Ticket_CleanTicket();
        ((RS2_Actor_libs*)SCR_go_GetNativeObject((SCR*)m))->Actor_Activate(0);
        OBJ_ControlRenderSet_C((OBJ*)o.m_handle, 0);
        OBJ_ControlApplySet_C((OBJ*)o.m_handle, 0);
        MDF_ControlApplySet_C((MDF*)OBJ_MDFGet_C((OBJ*)o.m_handle, 0x14, 0), 0);
        ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)m))->GEEA_Mover_Functions_RemoveTargetting();
        object sp = ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)m))->GEEA_Mover_GetSpawner();
        OBJ* sm = OBJ_MDFGet_C((OBJ*)sp.m_handle, 0, 0);
        object tmp = o;
        ((Geea_Spawner_libs*)SCR_go_GetNativeObject((SCR*)sm))->Geea_Spawner_RemoveEntity(tmp);
        Geea_Manager_Functions_Ticket_LeaveAttackState(o);
        object nul;
        ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)m))->GEEA_Mover_SetSpawner(nul);
    }
}

void Geea_Manager_libs::GeeaManager_PauseEnemy(object o) {
    SCR2CPP_Context ctx(m_scr);
    OBJ* m = OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0);
    if (((RS2_Actor_libs*)SCR_go_GetNativeObject((SCR*)m))->Actor_IsActive() == 1) {
        if (((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)m))->GEEA_Mover_IsPaused() == 0) {
            ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)m))->GEEA_Mover_SetPaused(1);
            ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)m))->GEEA_Mover_Function_CleanAttackAnim();
            ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)m))->GEEA_Mover_Ticket_CleanTicket();
            OBJ_ControlRenderSet_C((OBJ*)o.m_handle, 0);
            OBJ_ControlApplySet_C((OBJ*)o.m_handle, 0);
            MDF_ControlApplySet_C((MDF*)OBJ_MDFGet_C((OBJ*)o.m_handle, 0x14, 0), 0);
            ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)m))->GEEA_Mover_Functions_RemoveTargetting();
        }
    }
}

void Geea_Manager_libs::GeeaManager_UnPauseEnemy(object o) {
    SCR2CPP_Context ctx(m_scr);
    OBJ* m = OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0);
    if (((RS2_Actor_libs*)SCR_go_GetNativeObject((SCR*)m))->Actor_IsActive() == 1) {
        if (((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)m))->GEEA_Mover_IsPaused() != 0) {
            ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)m))->GEEA_Mover_SetPaused(0);
            OBJ_ControlRenderSet_C((OBJ*)o.m_handle, 1);
            OBJ_ControlApplySet_C((OBJ*)o.m_handle, 1);
            MDF_ControlApplySet_C((MDF*)OBJ_MDFGet_C((OBJ*)o.m_handle, 0x14, 0), 1);
        }
    }
}

void Geea_Manager_libs::GeeaManager_ActiveEnemy(object o) {
    SCR2CPP_Context ctx(m_scr);
    OBJ* m = OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0);
    if (((RS2_Actor_libs*)SCR_go_GetNativeObject((SCR*)m))->Actor_IsActive() != 1) {
        OBJ_ControlRenderSet_C((OBJ*)o.m_handle, 1);
        OBJ_ControlApplySet_C((OBJ*)o.m_handle, 1);
        MDF_ControlApplySet_C((MDF*)OBJ_MDFGet_C((OBJ*)o.m_handle, 0x14, 0), 1);
        ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)m))->GEEA_Mover_Reinit();
        GIV(0xC0) = GIV(0xC0) + 1;
        ((RS2_Actor_libs*)SCR_go_GetNativeObject((SCR*)m))->Actor_Activate(1);
    }
}

void Geea_Manager_libs::GeeaManager_DisableAll() {
    SCR2CPP_Context ctx(m_scr);
    long i = 0;
    for (long k = 0; k < GIV(0xBC); k++) {
        GeeaManager_UnactiveEnemy(*(object*)((char*)m_initVars + 0xC8 + 4 * k));
        i++;
    }
    Debug_Assert(m_scr, ObjFromPtr(m_obj), GIV(0xC0) == 0, "[Geea Manager] m_iNbEnemyInstanciedActive is disynchronised.");
}

long Geea_Manager_libs::GeeaManager_GetEnemyActiveCount() {
    SCR2CPP_Context ctx(m_scr);
    return GIV(0xC0);
}

object Geea_Manager_libs::GeeaManager_GetEnemyToSpawn(long type) {
    SCR2CPP_Context ctx(m_scr);
    object ret;
    long f = 1;
    Debug_Assert(m_scr, ObjFromPtr(m_obj), GIV(0x14) > type, "inexistant enemy type");
    for (long i = 0; i < GIV(0xBC); i++) {
        OBJ* e = OBJ_MDFGet_C(*(OBJ**)((char*)m_initVars + 0xC8 + 4 * i), 0, 0);
        if (((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)e))->GEEA_Mover_GetType() == type) {
            f = 0;
            if (((RS2_Actor_libs*)SCR_go_GetNativeObject((SCR*)e))->Actor_IsActive() == 0) {
                ret = *(object*)((char*)m_initVars + 0xC8 + 4 * i);
                break;
            }
        }
    }
    if (ret.m_handle == 0) {
        if (f != 0) {
            ret = *(object*)((char*)m_initVars + 0x18 + 4 * type);
            *(object*)((char*)m_initVars + 0xC8 + 4 * GIV(0xBC)) = ret;
            GIV(0xBC) = GIV(0xBC) + 1;
            GIV(0xC4) = GIV(0xC4) + 1;
        } else {
            ret = Global_DuplicateInGlobal(m_scr, ObjFromPtr(m_obj), *(object*)((char*)m_initVars + 0x18 + 4 * type));
            *(object*)((char*)m_initVars + 0xC8 + 4 * GIV(0xBC)) = ret;
            GIV(0xBC) = GIV(0xBC) + 1;
            ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)ret.m_handle, 0, 0)))->GEEA_Mover_Create();
        }
    }
    return ret;
}

object Geea_Manager_libs::GeeaManager_SpawnEnemy(long type, object spawner, vector pos, vector sight) {
    SCR2CPP_Context ctx(m_scr);
    Debug_Assert(m_scr, ObjFromPtr(m_obj), GIV(0x14) > type, "inexistant enemy type");
    object ret;
    ret = GeeaManager_GetEnemyToSpawn(type);
    OBJ* m = OBJ_MDFGet_C((OBJ*)ret.m_handle, 0, 0);
    ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)m))->GEEA_Mover_SetType(type);
    ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)m))->GEEA_Mover_SetSpawner(spawner);
    OBJ_PosSet_C((OBJ*)ret.m_handle, (MTH_tt_Vector3*)&pos);
    vector up(0.0f, 0.0f, 1.0f);
    OBJ_SightSet_C((OBJ*)ret.m_handle, (MTH_tt_Vector3*)&sight, (MTH_tt_Vector3*)&up);
    GeeaManager_ActiveEnemy(ret);
    return ret;
}

long Geea_Manager_libs::GeeaManager_UnactivateAllMoverOf(object s) {
    SCR2CPP_Context ctx(m_scr);
    long i;
    long cnt = 0;
    for (i = 0; i < GIV(0xBC); i++) {
        OBJ* e = OBJ_MDFGet_C(*(OBJ**)((char*)m_initVars + 0xC8 + 4 * i), 0, 0);
        object sp = ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)e))->GEEA_Mover_GetSpawner();
        if (sp.m_handle == s.m_handle) {
            cnt++;
            GeeaManager_UnactiveEnemy(*(object*)((char*)m_initVars + 0xC8 + 4 * i));
        }
    }
    return cnt;
}

void Geea_Manager_libs::GeeaManager_KillEnemy(object o) {
    SCR2CPP_Context ctx(m_scr);
    OBJ* m = OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0);
    if (((RS2_Actor_libs*)SCR_go_GetNativeObject((SCR*)m))->Actor_IsActive() != 0) {
        ((RS2_Actor_libs*)SCR_go_GetNativeObject((SCR*)m))->Actor_SetHealth(0);
    }
}

long Geea_Manager_libs::GeeaManager_KillAllMoverOf(object s) {
    SCR2CPP_Context ctx(m_scr);
    long i;
    long cnt = 0;
    for (i = 0; i < GIV(0xBC); i++) {
        OBJ* e = OBJ_MDFGet_C(*(OBJ**)((char*)m_initVars + 0xC8 + 4 * i), 0, 0);
        object sp = ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)e))->GEEA_Mover_GetSpawner();
        if (sp.m_handle == s.m_handle) {
            cnt++;
            GeeaManager_KillEnemy(*(object*)((char*)m_initVars + 0xC8 + 4 * i));
        }
    }
    return cnt;
}

long Geea_Manager_libs::GeeaManager_PauseAllMoverOf(object s) {
    SCR2CPP_Context ctx(m_scr);
    long i;
    long cnt = 0;
    for (i = 0; i < GIV(0xBC); i++) {
        OBJ* e = OBJ_MDFGet_C(*(OBJ**)((char*)m_initVars + 0xC8 + 4 * i), 0, 0);
        object sp = ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)e))->GEEA_Mover_GetSpawner();
        if (sp.m_handle == s.m_handle) {
            cnt++;
            GeeaManager_PauseEnemy(*(object*)((char*)m_initVars + 0xC8 + 4 * i));
        }
    }
    return cnt;
}

long Geea_Manager_libs::GeeaManager_UnPauseAllMoverOf(object s) {
    SCR2CPP_Context ctx(m_scr);
    long i;
    long cnt = 0;
    for (i = 0; i < GIV(0xBC); i++) {
        OBJ* e = OBJ_MDFGet_C(*(OBJ**)((char*)m_initVars + 0xC8 + 4 * i), 0, 0);
        object sp = ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)e))->GEEA_Mover_GetSpawner();
        if (sp.m_handle == s.m_handle) {
            cnt++;
            GeeaManager_UnPauseEnemy(*(object*)((char*)m_initVars + 0xC8 + 4 * i));
        }
    }
    return cnt;
}

object Geea_Manager_libs::GeeaManager_GetTargetToParry() {
    SCR2CPP_Context ctx(m_scr);
    return *(object*)((char*)m_initVars + 0xC);
}

long Geea_Manager_libs::GeeaManager_IsTargetToParry(object o) {
    SCR2CPP_Context ctx(m_scr);
    if ((unsigned long)GIV(0xC) == (unsigned long)o.m_handle) {
        return 1;
    }
    return 0;
}

long Geea_Manager_libs::GeeaManager_SetTargetToParry(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (GIV(0xC) == 0) {
        GIV(0xC) = (long)o.m_handle;
    }
    if (GeeaManager_IsTargetToParry(o)) {
        return 1;
    }
    return 0;
}

void Geea_Manager_libs::GeeaManager_ResetTargetToParry(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (GeeaManager_IsTargetToParry(o)) {
        GIV(0xC) = 0;
    }
}

long Geea_Manager_libs::GeeaManager_IsFightingInProgress() {
    SCR2CPP_Context ctx(m_scr);
    return GIV(0xCFC) > 0;
}

long Geea_Manager_libs::GeeaManager_ShouldKeepInteraction() {
    SCR2CPP_Context ctx(m_scr);
    if (GIV(0xCFC) > 0) {
        return GIV(0xD00) - GIV(0xCFC) == 0;
    }
    return 0;
}

void Geea_Manager_libs::Geea_Manager_Functions_StaticInit() {}

long Geea_Manager_libs::Geea_Manager_Functions_Init(SCR* scr) { return 0; }

// NONMATCHING: 99.6% loop register allocation differs
long Geea_Manager_libs::Geea_Manager_Functions_Ticket_FindObject(object o) {
    SCR2CPP_Context ctx(m_scr);
    long idx = -1;
    long i = 0;
    long n = 0;
    for (; i < 0x80 && n < GIV(0x2C8) && idx == -1; i++) {
        long h = *(long*)((char*)m_initVars + 0x2D0 + 12 * i);
        if (h != 0) {
            n++;
            if ((unsigned long)h == (unsigned long)o.m_handle) {
                idx = i;
            }
        }
    }
    return idx;
}

long Geea_Manager_libs::Geea_Manager_Functions_Ticket_InAttackState(object o) {
    SCR2CPP_Context ctx(m_scr);
    long idx = Geea_Manager_Functions_Ticket_FindObject(object());
    if (idx == -1) {
        idx = GIV(0x2C8);
        GIV(0x2C8) = idx + 1;
    }
    *(long*)((char*)m_initVars + 12 * idx + 0x2D0) = (long)o.m_handle;
    *(float*)((char*)m_initVars + 12 * idx + 0x2D4) = 0.0f;
    *(long*)((char*)m_initVars + 12 * idx + 0x2D8) = 0;
    return idx;
}

void Geea_Manager_libs::Geea_Manager_Functions_Ticket_LeaveAttackState(object o) {
    SCR2CPP_Context ctx(m_scr);
}

void Geea_Manager_libs::Geea_Manager_Functions_Ticket_FrameAttack(object o, long v) {
    SCR2CPP_Context ctx(m_scr);
    long idx = Geea_Manager_Functions_Ticket_FindObject(o);
    if (idx == -1) {
        idx = Geea_Manager_Functions_Ticket_InAttackState(o);
    }
    *(long*)((char*)m_initVars + 12 * idx + 0x2D8) = v;
}

// NONMATCHING: 98.6% register allocation of best/index/count differs
void Geea_Manager_libs::Geea_Manager_Functions_Ticket_CallBackObject() {
    SCR2CPP_Context ctx(m_scr);
    if (*(float*)((char*)m_initVars + 0x2CC) > *(float*)((char*)m_initVars + 0x8D0)) {
        float best = -1.0f;
        long bi = -1;
        long i = 0;
        long n = 0;
        for (i = 0; i < 0x80 && n < GIV(0x2C8); i++) {
            if (*(long*)((char*)m_initVars + 0x2D0 + 12 * i) != 0) {
                long fl = *(long*)((char*)m_initVars + 0x2D8 + 12 * i);
                n++;
                if (fl != 0) {
                    float f = *(float*)((char*)m_initVars + 0x2D4 + 12 * i);
                    if (f < best) {
                        bi = i;
                        best = f;
                    }
                }
            }
        }
        if (bi >= 0) {
            OBJ* m = OBJ_MDFGet_C((OBJ*)*(long*)((char*)m_initVars + 0x2D0 + 12 * bi), 0, 0);
            *(float*)((char*)m_initVars + 0x2CC) = 0.0f;
            *(float*)((char*)m_initVars + 0x2D4 + 12 * bi) = TIME_Get_C();
            ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)m))->GEEA_Mover_AttackAllowed();
        }
    }
}

void Geea_Manager_libs::Geea_Manager_Functions_Ticket_StaticInit() {}

long Geea_Manager_libs::Geea_Manager_Functions_Ticket_Init(SCR* scr) { return 0; }

long Geea_Manager_libs::GeeaManager_IsDroneFightingInProgress() {
    SCR2CPP_Context ctx(m_scr);
    return GIV(0xCFC) > 0;
}

long Geea_Manager_libs::GeeaManager_IsNotDroneFightingInProgress() {
    SCR2CPP_Context ctx(m_scr);
    return ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_IsFightingInProgress();
}

long Geea_Manager_libs::GeeaManager_IsOtherFightingInProgress() {
    SCR2CPP_Context ctx(m_scr);
    long r = 0;
    if (GeeaManager_IsNotDroneFightingInProgress() != 0) goto S;
    if (GeeaManager_IsDroneFightingInProgress() == 0) goto E;
S:
    r = 1;
E:
    return r;
}

void Geea_Manager_libs::GeeaManager_InformFightingInProgress(long b, long c) {
    SCR2CPP_Context ctx(m_scr);
    if (b != 0) {
        GIV(0xCFC) = GIV(0xCFC) + 1;
        if (c != 0) {
            GIV(0xD00) = GIV(0xD00) + 1;
        }
    } else {
        GIV(0xCFC) = GIV(0xCFC) - 1;
        if (c != 0) {
            GIV(0xD00) = GIV(0xD00) - 1;
        }
    }
}

long Geea_Manager_libs::GeeaManager_IsDroneFightingPrioritary() {
    SCR2CPP_Context ctx(m_scr);
    long v = *(long*)((char*)m_initVars + GIV(0xA04) * 0xBC + 0xA0C);
    return v >= 10;
}

long Geea_Manager_libs::GeeaManager_IsDroneFightingNotPrioritary() {
    SCR2CPP_Context ctx(m_scr);
    long v = *(long*)((char*)m_initVars + GIV(0xA04) * 0xBC + 0xA0C);
    return (unsigned long)v >> 31;
}

long Geea_Manager_libs::GeeaManager_EnemyManagerAuthorization() {
    SCR2CPP_Context ctx(m_scr);
    long r = 0;
    if (GeeaManager_IsNotDroneFightingInProgress() == 0) goto S;
    if (((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_DroneCanAttack() == 0) goto E;
S:
    r = 1;
E:
    return r;
}

long Geea_Manager_libs::GeeaManager_IsDroneFightingAuthorized() {
    SCR2CPP_Context ctx(m_scr);
    if (GeeaManager_IsDroneFightingNotPrioritary() != 0) {
        return GeeaManager_IsNotDroneFightingInProgress() == 0;
    }
    if (GeeaManager_IsDroneFightingPrioritary() != 0) {
        return GeeaManager_EnemyManagerAuthorization();
    }
    return 1;
}
