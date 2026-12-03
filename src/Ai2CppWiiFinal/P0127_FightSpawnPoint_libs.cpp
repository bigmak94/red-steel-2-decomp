#include "ai2cpp/interfaces.h"
#include "ai2cpp/vector_ops.h"

struct MDF;
struct ZDE;
struct SCR_tt_Function_;
struct SCR_tt_Signal_ { long a, b, c; char pad[0x54 - 12]; };

long SCR_ObjMe_C();
void SCR_TrackCurStop_C();
MDF* SCR_MdfMe_C();
MDF* OBJ_MDFGet_C(OBJ* o, long a, long b);
void* SCR_go_GetNativeObject(SCR* s);
void* SCR_go_GetUniverseInit();
void* LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);
long SCR_CBAdd_C(SCR* s, long id, SCR_tt_Signal_* sig);
long SCR_CreateSignal(SCR* scr, char* name, long (*cb)(void*, ViD_tt_Stock_&));
OBJ* SCR_MainActorGet_C(long a);
void SCR_TrackChange_C(long a, SCR_tt_Function_* f);
long SCR_IsValidTrigger_C(SCR_tt_Trigger_* t);
void SCR_CallTrigger_C(SCR_tt_Trigger_* t);
void SCR_AddFilter_C(long a, long b, long c, long d, long e);
MDF* RAY_CastWorld_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b, long c);
OBJ* MDF_OwnerGet_C(MDF* m);
long MDF_IsApply_C(MDF* m);
void MDF_ControlApplySet_C(MDF* m, long v);
long OBJ_IsApply_C(OBJ* o);
long OBJ_IsRender_C(OBJ* o);
void OBJ_ControlApplySet_C(OBJ* o, long v);
void OBJ_ControlRenderSet_C(OBJ* o, long v);
void OBJ_ControlSet_C(OBJ* o, long a, long b);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* p);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* p);
long ZDE_ZdePosOverlap_C(ZDE* z, MTH_tt_Vector3* p);
long MTH_IntRand_C(long a, long b);
float MTH_FloatMax_C(float a, float b);
float MTH_FloatCos_C(float a);
float MTH_VecNorm_C(MTH_tt_Vector3* v);
void MTH_VecNormalize_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
float MTH_VecDotProduct_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);

class RS2_EnemyManager_libs {
public:
    long EnemyManager_IsFightingInProgress();
};
class RS2_DoorSimple_libs {
public:
    long DoorSimple_IsClosed();
    void DoorSimple_Open();
    void DoorSimple_Close();
};
class RS2_Breakable_libs {
public:
    long Breakable_IsDestroyed();
};

extern void* lbl_1_bss_488;

class FightSpawnPoint_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0xC
    void* m_initVars;   // 0x10
    void* m_staticVars;   // 0x14
    char m_pad18[0x18];   // unknown members up to 0x30
    FightSpawnPoint_libs(SCR* scr);
    virtual ~FightSpawnPoint_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    static void FightSpawnPoint_Public_StaticInit();
    long FightSpawnPoint_Public_Init(SCR* scr);
    void FightSpawnPoint_Checkpoints_StaticInit();
    long FightSpawnPoint_Checkpoints_Init(SCR* scr);
    void FightSpawnPoint_Enable();
    void FightSpawnPoint_Disable();
    void FightSpawnPoint_DoorOpen();
    void FightSpawnPoint_DoorClose();
    void FightSpawnPoint_Activate();
    void FightSpawnPoint_Deactivate();
    long FightSpawnPoint_HasSentinel();
    object FightSpawnPoint_GetSentinel();
    void FightSpawnPoint_SetSentinel(object o);
    void FightSpawnPoint_InitLocal();
    void FightSpawnPoint_InitGlobal();
    long FightSpawnPoint_IsNotBackSpawn();
    long FightSpawnPoint_IsVisibleSpawnReady();
    long FightSpawnPoint_IsSpawnTimeReady(long a);
    long FightSpawnPoint_IsSpawnReady(long a, long b);
    long FightSpawnPoint_IsSpawnReadyForEnemyType(long a, long b, long c);
    void FightSpawnPoint_Spawn(object o);
    object FightSpawnPoint_GetNextSpawnPoint();
    void FightSpawnPoint_ReleaseSentinelPosition();
    long FightSpawnPoint_IsInside(object a, object b);
    long FightSpawnPoint_AllBreakableAreBroken();
    long FightSpawnPoint_IsPlayerInsideZone();
    void FightSpawnPoint_UpdateAdvance();
    void FightSpawnPoint_CallTrigger(const SCR_tt_Trigger_& t);
    void FightSpawnPoint_SendEntrySignal();
    static void FightSpawnPoint_Base_StaticInit();
    long FightSpawnPoint_Base_Init(SCR* scr);
    long FightSpawnPoint_Activate_CB(ViD_tt_Stock_& stk);
    long FightSpawnPoint_Deactivate_CB(ViD_tt_Stock_& stk);
    long FightSpawnPoint_IfDeactivate_CB(ViD_tt_Stock_& stk);
    static long TRIGGER_FightSpawnPoint_Activate_CB(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_FightSpawnPoint_Deactivate_CB(void* self, ViD_tt_Stock_& stk);
};

// ---- helpers (declared locally; inline like the original SCR2CPP macros) ----
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
static inline void* FSP_EnemyMgr() {
    return SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c));
}

// Public_StaticInit / Public_Init (body: li r3,0 ; blr)
void FightSpawnPoint_libs::FightSpawnPoint_Public_StaticInit() {}
long FightSpawnPoint_libs::FightSpawnPoint_Public_Init(SCR* scr) { return 0; }

// Actor_CheckpointPersistancy
long FightSpawnPoint_libs::Actor_CheckpointPersistancy() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0x14);
}

void FightSpawnPoint_libs::FightSpawnPoint_Checkpoints_StaticInit() {}

long FightSpawnPoint_libs::FightSpawnPoint_Checkpoints_Init(SCR* scr) { return 0; }

void FightSpawnPoint_libs::FightSpawnPoint_Enable() {
    SCR2CPP_Context ctx(m_scr);
    OBJ_ControlApplySet_C(m_obj, 1);
    OBJ_ControlSet_C(m_obj, 0x40000, 0);
}

void FightSpawnPoint_libs::FightSpawnPoint_Disable() {
    SCR2CPP_Context ctx(m_scr);
    OBJ_ControlApplySet_C(m_obj, 0);
    OBJ_ControlSet_C(m_obj, 0, 0x40000);
}

void FightSpawnPoint_libs::FightSpawnPoint_DoorOpen() {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 2; i++) {
        void* v = *(void**)((char*)m_initVars + 0x438 + i * 4);
        if (v != 0) {
            if (((RS2_DoorSimple_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)v, 0, 0)))->DoorSimple_IsClosed() == 1) {
                ((RS2_DoorSimple_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)*(void**)((char*)m_initVars + 0x438 + i * 4), 0, 0)))->DoorSimple_Open();
            }
        }
    }
}

void FightSpawnPoint_libs::FightSpawnPoint_DoorClose() {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 2; i++) {
        void* v = *(void**)((char*)m_initVars + 0x438 + i * 4);
        if (v != 0) {
            if (((RS2_DoorSimple_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)v, 0, 0)))->DoorSimple_IsClosed() == 0) {
                ((RS2_DoorSimple_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)*(void**)((char*)m_initVars + 0x438 + i * 4), 0, 0)))->DoorSimple_Close();
            }
        }
    }
}

void FightSpawnPoint_libs::FightSpawnPoint_Activate() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 0x40c) = 0;
    *(long*)((char*)m_initVars + 0x410) = 0;
    *(long*)((char*)m_initVars + 0x440) = 0;
    FightSpawnPoint_Enable();
}

void FightSpawnPoint_libs::FightSpawnPoint_Deactivate() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 0x440) = 0;
    FightSpawnPoint_DoorClose();
    FightSpawnPoint_Disable();
}

long FightSpawnPoint_libs::FightSpawnPoint_HasSentinel() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0x440) != 0;
}

object FightSpawnPoint_libs::FightSpawnPoint_GetSentinel() {
    SCR2CPP_Context ctx(m_scr);
    return *(object*)((char*)m_initVars + 0x440);
}

void FightSpawnPoint_libs::FightSpawnPoint_SetSentinel(object o) {
    SCR2CPP_Context ctx(m_scr);
    *(void**)((char*)m_initVars + 0x440) = o.m_handle;
}

void FightSpawnPoint_libs::FightSpawnPoint_InitLocal() {
    SCR2CPP_Context ctx(m_scr);
    *(float*)((char*)m_initVars + 0x41c) = 0.0f;
    *(long*)((char*)m_initVars + 0x410) = 0;
    *(long*)((char*)m_initVars + 0x40c) = 0;
    *(long*)((char*)m_initVars + 0x30) = 0;
    for (long i = 0; i < 3; i++) {
        if (*(long*)((char*)m_initVars + 0x24 + i * 4) != 0) {
            *(long*)((char*)m_initVars + 0x30) = *(long*)((char*)m_initVars + 0x30) + 1;
        }
    }
    FightSpawnPoint_Deactivate();
}

void FightSpawnPoint_libs::FightSpawnPoint_InitGlobal() {
    SCR2CPP_Context ctx(m_scr);
    ((CheckPoint_LIB*)this)->Actor_UpdateDataFromLastCheckpoint(ObjFromHandle(SCR_ObjMe_C()));
}

// NONMATCHING: 99.4% stack frame locals differ by 0x10 (vector temps)
long FightSpawnPoint_libs::FightSpawnPoint_IsNotBackSpawn() {
    vector pos_me;
    vector sight;
    vector pos_obj;
    SCR2CPP_Context ctx(m_scr);
    OBJ* me = SCR_MainActorGet_C(0);
    if (me == 0) {
        return 0;
    }
    OBJ_PosGet_C(me, &pos_me);
    OBJ_SightGet_C(me, &sight);
    OBJ_PosGet_C(m_obj, &pos_obj);
    if (*(long*)((char*)m_initVars + 0x3dc) == 1) {
        if (((RS2_EnemyManager_libs*)FSP_EnemyMgr())->EnemyManager_IsFightingInProgress() == 1) {
            vector d = pos_obj - pos_me;
            float n = MTH_VecNorm_C(&d);
            if (*(float*)((char*)m_initVars + 0x3e8) < n) {
                *(float*)((char*)m_initVars + 0x41c) = 0.5f;
                return 0;
            }
        }
    }
    if (((RS2_EnemyManager_libs*)FSP_EnemyMgr())->EnemyManager_IsFightingInProgress() == 1) {
        vector d2 = pos_obj - pos_me;
        vector nrm;
        MTH_VecNormalize_C(&d2, &nrm);
        vector t;
        t = nrm;
        float dp = MTH_VecDotProduct_C(&sight, &t);
        if (dp < MTH_FloatCos_C(0.7853981852531433f)) {
            *(float*)((char*)m_initVars + 0x41c) = 0.5f;
            return 0;
        }
    }
    if (*(long*)((char*)m_initVars + 0x3dc) == 1) {
        pos_me.z += 1.7f;
        pos_obj.z += 1.7f;
        vector d3 = pos_obj - pos_me;
        vector dir;
        dir = d3;
        SCR_AddFilter_C(0x10001, 0x14, 0, 0, 0);
        MDF* hit = RAY_CastWorld_C(&pos_me, &dir, 0);
        if (hit == 0 || MDF_OwnerGet_C(hit) == me) {
            *(float*)((char*)m_initVars + 0x41c) = 0.5f;
            return 0;
        }
    }
    return 1;
}

long FightSpawnPoint_libs::FightSpawnPoint_IsVisibleSpawnReady() {
    SCR2CPP_Context ctx(m_scr);
    OBJ* me = SCR_MainActorGet_C(0);
    if (me == 0) {
        return 0;
    }
    if (*(long*)((char*)m_initVars + 0x3e4) == 1) {
        if (((RS2_EnemyManager_libs*)FSP_EnemyMgr())->EnemyManager_IsFightingInProgress() == 1) {
            vector pos_me;
            vector sight;
            vector pos_obj;
            OBJ_PosGet_C(me, &pos_me);
            OBJ_SightGet_C(me, &sight);
            OBJ_PosGet_C(m_obj, &pos_obj);
            vector n;
            vector d = pos_obj - pos_me;
            MTH_VecNormalize_C(&d, &n);
            float dp = MTH_VecDotProduct_C(&sight, &n);
            if (dp >= MTH_FloatCos_C(0.7853981852531433f)) {
                *(float*)((char*)m_initVars + 0x41c) = 0.5f;
                return 1;
            }
        }
    }
    return 0;
}

// NONMATCHING: 99.2% register allocation of m_initVars loads
long FightSpawnPoint_libs::FightSpawnPoint_IsSpawnTimeReady(long a) {
    SCR2CPP_Context ctx(m_scr);
    long v408 = *(long*)((char*)m_initVars + 0x408);
    if (v408 != 0 && *(long*)((char*)m_initVars + 0x40c) >= v408) {
        return 0;
    }
    if (*(long*)((char*)m_initVars + 0x414) == 1 || *(long*)((char*)m_initVars + 0x418) == 1) {
        return 0;
    }
    if (*(long*)((char*)m_initVars + 0x410) == 1) {
        return 0;
    }
    if (a == 0) {
        if (!FightSpawnPoint_IsNotBackSpawn()) {
            return 0;
        }
    }
    return *(long*)((char*)m_vars + 0x10);
}

long FightSpawnPoint_libs::FightSpawnPoint_IsSpawnReady(long a, long b) {
    SCR2CPP_Context ctx(m_scr);
    if (FightSpawnPoint_IsSpawnTimeReady(0) != 1) {
        goto R0;
    }
    if (b != 0) {
        goto R1;
    }
    if (*(long*)((char*)m_initVars + 0x3ec) == 0) {
        goto R1;
    }
    if (a != *(long*)((char*)m_initVars + 0x3ec)) {
        goto R0;
    }
R1:
    return 1;
R0:
    return 0;
}

long FightSpawnPoint_libs::FightSpawnPoint_IsSpawnReadyForEnemyType(long a, long b, long c) {
    SCR2CPP_Context ctx(m_scr);
    long t = *(long*)((char*)m_initVars + 0x3e0);
    if (t == 0) {
        t = b;
    }
    if (FightSpawnPoint_IsSpawnTimeReady(t) != 1) {
        goto R0;
    }
    if (*(long*)((char*)m_initVars + 0x3ec) == a) {
        goto R1;
    }
    if (c == 0) {
        goto L;
    }
R1:
    return 1;
L:
    if (*(long*)((char*)m_initVars + 0x3ec) != 0) {
        goto R0;
    }
    for (long i = 0; i < 5; i++) {
        if (a == *(long*)((char*)m_initVars + 0x3f4 + i * 4)) {
            return 0;
        }
    }
    return 1;
R0:
    return 0;
}

void FightSpawnPoint_libs::FightSpawnPoint_Spawn(object o) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 0x40c) = *(long*)((char*)m_initVars + 0x40c) + 1;
    if (((RS2_EnemyManager_libs*)FSP_EnemyMgr())->EnemyManager_IsFightingInProgress() == 0) {
        FightSpawnPoint_SetSentinel(o);
    }
    FightSpawnPoint_DoorOpen();
    *(long*)((char*)m_initVars + 0x410) = 1;
    float f = MTH_FloatMax_C(0.5f, *(float*)((char*)m_initVars + 0x3f0));
    *(float*)((char*)m_initVars + 0x41c) = f;
    SCR_TrackChange_C(0, (SCR_tt_Function_*)lbl_1_bss_488);
}

// NONMATCHING: 93.0% extra instruction in the no-candidate path, registers
object FightSpawnPoint_libs::FightSpawnPoint_GetNextSpawnPoint() {
    SCR2CPP_Context ctx(m_scr);
    long cur = 0;
    long freeCnt = 0;
    for (long i = 0; i < 3; i++) {
        void* v = *(void**)((char*)m_initVars + 0x24 + i * 4);
        if (v != 0) {
            if (((FightSpawnPoint_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)v, 0, 0)))->FightSpawnPoint_HasSentinel() == 0) {
                freeCnt++;
            }
        }
    }
    object ret;
    if (freeCnt == 0) {
        ret.m_handle = 0;
        return ret;
    }
    long pick = MTH_IntRand_C(0, freeCnt);
    cur = 0;
    for (long i = 0; i < 3; i++) {
        void* v = *(void**)((char*)m_initVars + 0x24 + i * 4);
        if (v != 0) {
            if (((FightSpawnPoint_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)v, 0, 0)))->FightSpawnPoint_HasSentinel() == 0) {
                if (cur >= pick) {
                    ret.m_handle = *(void**)((char*)m_initVars + 0x24 + i * 4);
                    return ret;
                }
                cur++;
            }
        }
    }
    ret.m_handle = 0;
    return ret;
}

void FightSpawnPoint_libs::FightSpawnPoint_ReleaseSentinelPosition() {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 3; i++) {
        if (*(long*)((char*)m_initVars + 0x24 + i * 4) != 0) {
            object zero;
            zero.m_handle = 0;
            ((FightSpawnPoint_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)*(void**)((char*)m_initVars + 0x24 + i * 4), 0, 0)))->FightSpawnPoint_SetSentinel(zero);
        }
    }
}

long FightSpawnPoint_libs::FightSpawnPoint_IsInside(object a, object b) {
    SCR2CPP_Context ctx(m_scr);
    if (a.m_handle != 0) {
        MTH_tt_Vector3 pos;
        OBJ_PosGet_C((OBJ*)a.m_handle, &pos);
        long r = ZDE_ZdePosOverlap_C((ZDE*)OBJ_MDFGet_C((OBJ*)b.m_handle, 0x13, 0), &pos);
        return r;
    }
    return 0;
}

long FightSpawnPoint_libs::FightSpawnPoint_AllBreakableAreBroken() {
    SCR2CPP_Context ctx(m_scr);
    long res = 1;
    long allZero = 1;
    for (long i = 0; i < 4; i++) {
        void* v = *(void**)((char*)m_initVars + 0x420 + i * 4);
        if (v != 0) {
            allZero = 0;
            if (((RS2_Breakable_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)v, 0, 0)))->Breakable_IsDestroyed() == 0) {
                res = 0;
            }
        }
    }
    if (allZero == 1) {
        return 0;
    }
    return res;
}

long FightSpawnPoint_libs::FightSpawnPoint_IsPlayerInsideZone() {
    SCR2CPP_Context ctx(m_scr);
    long res = 0;
    for (long i = 0; i < 2; i++) {
        void* v = *(void**)((char*)m_initVars + 0x430 + i * 4);
        if (v != 0) {
            if (FightSpawnPoint_IsInside(ObjFromHandle((long)SCR_MainActorGet_C(0)), ObjFromHandle((long)v)) == 1) {
                res = 1;
            }
        }
    }
    return res;
}

void FightSpawnPoint_libs::FightSpawnPoint_UpdateAdvance() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_vars + 0x10) == 1) {
        if (FightSpawnPoint_AllBreakableAreBroken() == 1) {
            *(long*)((char*)m_initVars + 0x414) = 1;
        }
    }
    if (*(long*)((char*)m_initVars + 0x414) == 0) {
        if (FightSpawnPoint_IsPlayerInsideZone() == 1) {
            *(long*)((char*)m_initVars + 0x418) = 1;
        } else {
            *(long*)((char*)m_initVars + 0x418) = 0;
        }
    }
}

void FightSpawnPoint_libs::FightSpawnPoint_CallTrigger(const SCR_tt_Trigger_& t) {
    SCR2CPP_Context ctx(m_scr);
    if (SCR_IsValidTrigger_C((SCR_tt_Trigger_*)&t) == 1) {
        SCR_CallTrigger_C((SCR_tt_Trigger_*)&t);
    }
}

// NONMATCHING: 99.6% register allocation of loop counters
void FightSpawnPoint_libs::FightSpawnPoint_SendEntrySignal() {
    SCR2CPP_Context ctx(m_scr);
    for (long off = 0, i = 0; i < 4; i++, off += 0xe0) {
        FightSpawnPoint_CallTrigger(*(SCR_tt_Trigger_*)((char*)m_initVars + 0x5c + off));
    }
}

void FightSpawnPoint_libs::FightSpawnPoint_Base_StaticInit() {
    lbl_1_bss_488 = LOA_pt_KeySearchRealAddress(0x1c30015c, 0);
}

long FightSpawnPoint_libs::FightSpawnPoint_Base_Init(SCR* scr) { return 0; }

long FightSpawnPoint_libs::FightSpawnPoint_Activate_CB(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_vars + 0x10) = 1;
    FightSpawnPoint_Activate();
    return 0;
}

long FightSpawnPoint_libs::FightSpawnPoint_Deactivate_CB(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_vars + 0x10) = 0;
    FightSpawnPoint_Deactivate();
    return 0;
}

// NONMATCHING: 99.7% return block layout
long FightSpawnPoint_libs::FightSpawnPoint_IfDeactivate_CB(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0x414) == 1) {
        goto R0;
    }
    if (*(long*)((char*)m_initVars + 0x418) == 1) {
        goto R0;
    }
    if (*(long*)((char*)m_vars + 0x10) != 0) {
        goto R0;
    }
    return 1;
R0:
    return 0;
}

long FightSpawnPoint_libs::TRIGGER_FightSpawnPoint_Activate_CB(void* self, ViD_tt_Stock_& stk) {
    return ((FightSpawnPoint_libs*)self)->FightSpawnPoint_Activate_CB(stk);
}

long FightSpawnPoint_libs::TRIGGER_FightSpawnPoint_Deactivate_CB(void* self, ViD_tt_Stock_& stk) {
    return ((FightSpawnPoint_libs*)self)->FightSpawnPoint_Deactivate_CB(stk);
}

void FightSpawnPoint_libs::Actor_CheckpointExchange(long* data, long mode) {
    SCR2CPP_Context ctx(m_scr);
    if (mode != 0) {
        OBJ_ControlApplySet_C(m_obj, (data[0] & 0x80000000) != 0);
        OBJ_ControlRenderSet_C(m_obj, (data[0] & 0x40000000) != 0);
        MDF* m;
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 0);
        if (m != 0) {
            MDF_ControlApplySet_C(m, (data[0] & 0x20000000) != 0);
        }
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 1);
        if (m != 0) {
            MDF_ControlApplySet_C(m, (data[0] & 0x10000000) != 0);
        }
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 2);
        if (m != 0) {
            MDF_ControlApplySet_C(m, (data[0] & 0x08000000) != 0);
        }
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0);
        if (m != 0) {
            MDF_ControlApplySet_C(m, (data[0] & 0x04000000) != 0);
        }
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1);
        if (m != 0) {
            MDF_ControlApplySet_C(m, (data[0] & 0x02000000) != 0);
        }
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2);
        if (m != 0) {
            MDF_ControlApplySet_C(m, (data[0] & 0x01000000) != 0);
        }
        *(unsigned long*)((char*)m_initVars + 0x410) = (unsigned long)data[1] >> 31;
        *(unsigned long*)((char*)m_initVars + 0x414) = ((unsigned long)data[1] >> 30) & 1;
        *(unsigned long*)((char*)m_initVars + 0x418) = ((unsigned long)data[1] >> 29) & 1;
        *(unsigned long*)((char*)m_initVars + 0x40c) = (unsigned long)data[1] & 0xFFFFFF;
    } else {
        if (OBJ_IsApply_C(m_obj) != 0) {
            data[0] = data[0] | 0x80000000;
        }
        if (OBJ_IsRender_C(m_obj) != 0) {
            data[0] = data[0] | 0x40000000;
        }
        MDF* m;
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 0);
        if (m != 0 && MDF_IsApply_C(m) != 0) {
            data[0] = data[0] | 0x20000000;
        }
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 1);
        if (m != 0 && MDF_IsApply_C(m) != 0) {
            data[0] = data[0] | 0x10000000;
        }
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 2);
        if (m != 0 && MDF_IsApply_C(m) != 0) {
            data[0] = data[0] | 0x08000000;
        }
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0);
        if (m != 0 && MDF_IsApply_C(m) != 0) {
            data[0] = data[0] | 0x04000000;
        }
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1);
        if (m != 0 && MDF_IsApply_C(m) != 0) {
            data[0] = data[0] | 0x02000000;
        }
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2);
        if (m != 0 && MDF_IsApply_C(m) != 0) {
            data[0] = data[0] | 0x01000000;
        }
        data[1] = data[1] | ((*(unsigned long*)((char*)m_initVars + 0x410) & 1) << 31);
        data[1] = data[1] | ((*(unsigned long*)((char*)m_initVars + 0x414) & 1) << 30);
        data[1] = data[1] | ((*(unsigned long*)((char*)m_initVars + 0x418) & 1) << 29);
        data[1] = data[1] | (*(unsigned long*)((char*)m_initVars + 0x40c) & 0xFFFFFF);
    }
}
