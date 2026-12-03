#include "ai2cpp/interfaces.h"

struct S_Message { long a, b, c; };
struct SCR_tt_Function_;
extern unsigned long lbl_1_bss_2CC;

unsigned long SCR_TrackGet_C(long t);
long SCR_StringIDIsValid_C(SCR_tt_StringID_& id);
void SCR_CallTrigger_C(SCR_tt_Trigger_* t);
void SCR_TrackChange_C(long a, SCR_tt_Function_* f);
long SCR_IsValidTrigger_C(SCR_tt_Trigger_* t);
long SCR_ObjMe_C();
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
long OBJ_ListGet_C(OBJ* o);
void OBJ_ListSet_C(OBJ* o, long v);

class FightWave_libs {
public:
    long FightWave_IsFinished();
    long FightWave_IsActivated();
    void FightWave_Enable();
    void FightWave_Disable();
    void FightWave_InitializeEnemyCount();
    void FightWave_Activate(long, long);
    void FightWave_GetEnemySpawnInfos(long, long&, long&, long&);
    void FightWave_SetEnemySpawnInfos(long, long, long, long);
    void FightWave_Deactivate(long, long);
    long FightWave_HasPayneIn();
    long FightWave_AreAllEnemiesSpawned();
};

void Debug_SetOutputNum(SCR* s, object o, long v);
void Debug_TraceString(SCR* s, object o, char* str);
void Debug_TraceObj(SCR* s, object o, object v);
void Debug_TraceEOL(SCR* s, object o);

class RS2_EnemyPositioningManager_libs {
public:
    void EPM_Activate(long);
};

struct FS_Bss_ { SCR_tt_Function_* f0; unsigned long track; SCR_tt_Function_* fn; OBJ* obj; };
extern FS_Bss_ lbl_1_bss_2C8;
extern SCR_tt_Function_* lbl_1_bss_2D0;
void SCR_TrackStop_C(long t);
struct MDF;
void OBJ_ControlApplySet_C(OBJ* o, long v);
void OBJ_ControlRenderSet_C(OBJ* o, long v);
void MDF_ControlApplySet_C(MDF* m, long v);
long OBJ_IsApply_C(OBJ* o);
long OBJ_IsRender_C(OBJ* o);
long MDF_IsApply_C(MDF* m);

class RS2_EnemyManager_libs {
public:
    long EnemyManager_PlayerLostKatana();
    void EnemyManager_FS_Backup_Reset();
    void EnemyManager_DisableAll();
    void EnemyManager_StopFighting(object o);
    long EnemyManager_GetEnemyActiveCount();
    void EnemyManager_InformLasEnemy();
    void EnemyManager_FS_Backup_Update();
    long EnemyManager_FightSituationActivate(object o);
};

class FightSituation_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB, public virtual Message_LIB {
public:
    void* m_initVars;   // 0x10
    void* m_vars;       // 0x14
    FightSituation_libs(SCR* scr);
    virtual ~FightSituation_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_);
    static void FightSituation_Public_StaticInit();
    long FightSituation_Public_Init(SCR* scr);
    static void FightSituation_Checkpoints_StaticInit();
    long FightSituation_Checkpoints_Init(SCR* scr);
    void FightSituation_Reset();
    void FightSituation_Enable();
    void FightSituation_EnableCritical(long v);
    void FightSituation_EnableRepop(long v);
    void FightSituation_DisableInit();
    void FightSituation_SetEnemyRepopInfos(long a, long b, long c);
    void FightSituation_Disable();
    void FightSituation_InitializeEnemyCount();
    void FightSituation_InitLocal();
    void FightSituation_InitGlobal();
    object FightSituation_GetCurrentWave();
    long FightSituation_IsLastWaveRunning();
    long FightSituation_IsCurrentWaveFinished();
    void FightSituation_CallTrigger(const SCR_tt_Trigger_& t, long);
    void FightSituation_CallSituationDoneTriggers();
    void FightSituation_CallChallengeFailedTriggers();
    void FightSituation_CallFightingStartTriggers();
    void FightSituation_CallArenaClosedTriggers();
    void FightSituation_StartWave(long w);
    long FightSituation_IsActivated();
    void FightSituation_Activate();
    void FightSituation_Backup_Update();
    void FightSituation_Deactivate(long a);
    void FightSituation_SetupForRepop(long a);
    void FightSituation_StartTick(long a);
    void FightSituation_StopTick();
    void FightSituation_StartNextWave();
    void FightSituation_InformLastEnemyIsAlone();
};

void FightSituation_libs::FightSituation_Public_StaticInit() {}

long FightSituation_libs::FightSituation_Public_Init(SCR* scr) { return 0; }

void FightSituation_libs::Actor_CheckpointExchange(long* data, long mode) {
    SCR2CPP_Context ctx(m_scr);
    if (mode != 0) {
        OBJ_ControlApplySet_C(m_obj, (((unsigned long)data[0]) & 0x80000000UL) != 0);
        OBJ_ControlRenderSet_C(m_obj, (((unsigned long)data[0]) & 0x40000000UL) != 0);
        {
            void* mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 0);
            if (mdf != 0) {
                MDF_ControlApplySet_C((MDF*)mdf, (((unsigned long)data[0]) & 0x20000000UL) != 0);
            }
        }
        {
            void* mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 1);
            if (mdf != 0) {
                MDF_ControlApplySet_C((MDF*)mdf, (((unsigned long)data[0]) & 0x10000000UL) != 0);
            }
        }
        {
            void* mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 2);
            if (mdf != 0) {
                MDF_ControlApplySet_C((MDF*)mdf, (((unsigned long)data[0]) & 0x08000000UL) != 0);
            }
        }
        {
            void* mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0);
            if (mdf != 0) {
                MDF_ControlApplySet_C((MDF*)mdf, (((unsigned long)data[0]) & 0x04000000UL) != 0);
            }
        }
        {
            void* mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1);
            if (mdf != 0) {
                MDF_ControlApplySet_C((MDF*)mdf, (((unsigned long)data[0]) & 0x02000000UL) != 0);
            }
        }
        {
            void* mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2);
            if (mdf != 0) {
                MDF_ControlApplySet_C((MDF*)mdf, (((unsigned long)data[0]) & 0x01000000UL) != 0);
            }
        }
        *(long*)((char*)m_vars + 0xe8) = ((unsigned long)data[1]) >> 31;
        *(long*)((char*)m_initVars + 0xc) = (((unsigned long)data[1]) >> 30) & 1;
        *(long*)((char*)m_initVars + 0x4) = (((unsigned long)data[1]) >> 29) & 1;
        *(long*)((char*)m_initVars + 0x8) = (((unsigned long)data[1]) >> 28) & 1;
        *(long*)((char*)m_vars + 0xb8) = (((unsigned long)data[1]) >> 21) & 0x7F;
        *(long*)((char*)m_vars + 0xe4) = (((unsigned long)data[1]) >> 17) & 0xF;
        *(long*)((char*)m_vars + 0xec) = (((unsigned long)data[1]) >> 16) & 1;
        *(long*)((char*)m_vars + 0x142c) = ((unsigned long)data[1]) & 0x1F;
    } else {
        if (OBJ_IsApply_C(m_obj) != 0) {
            data[0] = data[0] | 0x80000000;
        }
        if (OBJ_IsRender_C(m_obj) != 0) {
            data[0] = data[0] | 0x40000000;
        }
        {
            void* mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 0);
            if (mdf != 0 && MDF_IsApply_C((MDF*)mdf) != 0) {
                data[0] = data[0] | 0x20000000;
            }
        }
        {
            void* mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 1);
            if (mdf != 0 && MDF_IsApply_C((MDF*)mdf) != 0) {
                data[0] = data[0] | 0x10000000;
            }
        }
        {
            void* mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 2);
            if (mdf != 0 && MDF_IsApply_C((MDF*)mdf) != 0) {
                data[0] = data[0] | 0x08000000;
            }
        }
        {
            void* mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0);
            if (mdf != 0 && MDF_IsApply_C((MDF*)mdf) != 0) {
                data[0] = data[0] | 0x04000000;
            }
        }
        {
            void* mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1);
            if (mdf != 0 && MDF_IsApply_C((MDF*)mdf) != 0) {
                data[0] = data[0] | 0x02000000;
            }
        }
        {
            void* mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2);
            if (mdf != 0 && MDF_IsApply_C((MDF*)mdf) != 0) {
                data[0] = data[0] | 0x01000000;
            }
        }
        data[1] = data[1] | ((((unsigned long)*(long*)((char*)m_vars + 0xe8)) & 1) << 31);
        data[1] = data[1] | ((((unsigned long)*(long*)((char*)m_initVars + 0xc)) & 1) << 30);
        data[1] = data[1] | ((((unsigned long)*(long*)((char*)m_initVars + 0x4)) & 1) << 29);
        data[1] = data[1] | ((((unsigned long)*(long*)((char*)m_initVars + 0x8)) & 1) << 28);
        data[1] = data[1] | ((((unsigned long)*(long*)((char*)m_vars + 0xb8)) & 0x7F) << 21);
        data[1] = data[1] | ((((unsigned long)*(long*)((char*)m_vars + 0xe4)) & 0xF) << 17);
        data[1] = data[1] | ((((unsigned long)*(long*)((char*)m_vars + 0xec)) & 1) << 16);
        data[1] = data[1] | (((unsigned long)*(long*)((char*)m_vars + 0x142c)) & 0x1F);
    }
}

long FightSituation_libs::Actor_CheckpointPersistancy() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_vars + 0x1c);
}

void FightSituation_libs::FightSituation_Checkpoints_StaticInit() {}

long FightSituation_libs::FightSituation_Checkpoints_Init(SCR* scr) { return 0; }

void FightSituation_libs::FightSituation_Reset() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 0x8) = 1;
    *(long*)((char*)m_vars + 0xe8) = 0;
    *(long*)((char*)m_vars + 0xec) = 0;
    *(long*)((char*)m_vars + 0xb8) = 0;
    *(long*)((char*)m_vars + 0xe4) = 0;
}

void FightSituation_libs::FightSituation_Enable() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_vars + 0xbc) = 0;
}

void FightSituation_libs::FightSituation_EnableCritical(long v) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 0xc) = v;
}

void FightSituation_libs::FightSituation_EnableRepop(long v) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 0x4) = v;
}

void FightSituation_libs::FightSituation_DisableInit() {
    SCR2CPP_Context ctx(m_scr);
}

// NONMATCHING: 91.0% callee-saved register set and loop register order differ
void FightSituation_libs::FightSituation_SetEnemyRepopInfos(long a, long b, long c) {
    SCR2CPP_Context ctx(m_scr);
    long arr[3];
    *(long*)((char*)m_vars + 0xb0) = *(long*)m_initVars;
    arr[0] = a;
    arr[1] = b;
    arr[2] = c;
    *(long*)m_initVars = 1;
    for (long k = 0, off = 0; k < 4; k++, off += 4) {
        if (*(long*)((char*)m_vars + off + 0xd4) != 0) {
            long* pa = arr;
            for (long j = 0, joff = 0, aoff = 0; j < 10; j++, joff += 0xc, aoff += 4) {
                if (*(long*)((char*)m_vars + 0x34) == 0) {
                    ((FightWave_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)*(long*)((char*)m_vars + off + 0xd4), 0, 0)))
                        ->FightWave_GetEnemySpawnInfos(j, *(long*)((char*)m_vars + joff + 0x38), *(long*)((char*)m_vars + joff + 0x40), *(long*)((char*)m_vars + joff + 0x3c));
                }
                if (j < 3 && *(long*)((char*)pa + aoff) != 0) {
                    ((FightWave_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)*(long*)((char*)m_vars + off + 0xd4), 0, 0)))->FightWave_SetEnemySpawnInfos(j, *(long*)((char*)pa + aoff), 1, 1);
                } else {
                    ((FightWave_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)*(long*)((char*)m_vars + off + 0xd4), 0, 0)))->FightWave_SetEnemySpawnInfos(j, 0, 0, 0);
                }
            }
            break;
        }
    }
}

// NONMATCHING: 97.1% zero store uses a register, not a constant
void FightSituation_libs::FightSituation_Disable() {
    SCR2CPP_Context ctx(m_scr);
    {
        SCR2CPP_Context tmp(m_scr);
    }
    long off = 0;
    long i = 0;
    *(long*)((char*)m_vars + 0x13e4) = off;
    for (; i < 4; i++, off += 4) {
        if (*(long*)((char*)m_vars + off + 0xd4) != 0) {
            ((FightWave_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)*(long*)((char*)m_vars + off + 0xd4), 0, 0)))->FightWave_Disable();
        }
    }
}

// NONMATCHING: 99.7% loop counter/offset li order differs
void FightSituation_libs::FightSituation_InitializeEnemyCount() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_vars + 0xe8) == 0) {
        long off = 0;
        for (long i = 0; i < 4; i++, off += 4) {
            if (*(long*)((char*)m_vars + off + 0xd4) != 0) {
                ((FightWave_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)*(long*)((char*)m_vars + off + 0xd4), 0, 0)))->FightWave_InitializeEnemyCount();
            }
        }
    }
}

void FightSituation_libs::FightSituation_InitLocal() {
    SCR2CPP_Context ctx(m_scr);
    OBJ* o = m_obj;
    OBJ_ListSet_C(o, OBJ_ListGet_C(o) | 0x8000);
}

void FightSituation_libs::FightSituation_InitGlobal() {
    SCR2CPP_Context ctx(m_scr);
    {
        SCR2CPP_Context tmp(m_scr);
    }
    object me;
    me.m_handle = (void*)SCR_ObjMe_C();
    ((CheckPoint_LIB*)this)->Actor_UpdateDataFromLastCheckpoint(me);
    ((Message_LIB*)this)->MSGLIB_RegisterMe();
}

object FightSituation_libs::FightSituation_GetCurrentWave() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_vars + 0xe8) == 0) {
        long idx = *(long*)((char*)m_vars + 0xe4);
        object o = *(object*)((char*)m_vars + 0xd4 + idx * 4);
        return o;
    }
    return object();
}

// NONMATCHING: 99.1% register choice for the m_vars pointer
long FightSituation_libs::FightSituation_IsLastWaveRunning() {
    SCR2CPP_Context ctx(m_scr);
    char* p = (char*)m_vars;
    long n = *(long*)(p + 0xe4);
    if (n >= 3) {
        return 1;
    }
    if (*(long*)(p + 0xe8) == 0) {
        if (*(long*)(p + 0xd4 + (n + 1) * 4) == 0) {
            return 1;
        }
    }
    return 0;
}

long FightSituation_libs::FightSituation_IsCurrentWaveFinished() {
    SCR2CPP_Context ctx(m_scr);
    object w1 = FightSituation_GetCurrentWave();
    if (w1.m_handle != 0) {
        object w2 = FightSituation_GetCurrentWave();
        OBJ* mdf = (OBJ*)OBJ_MDFGet_C((OBJ*)w2.m_handle, 0, 0);
        return ((FightWave_libs*)SCR_go_GetNativeObject((SCR*)mdf))->FightWave_IsFinished();
    }
    return 1;
}

void FightSituation_libs::FightSituation_CallTrigger(const SCR_tt_Trigger_& t, long v) {
    SCR2CPP_Context ctx(m_scr);
    if (SCR_IsValidTrigger_C((SCR_tt_Trigger_*)&t) == 1) {
        SCR_CallTrigger_C((SCR_tt_Trigger_*)&t);
    }
}

// NONMATCHING: 99.0% loop counter/offset register numbering
void FightSituation_libs::FightSituation_CallSituationDoneTriggers() {
    SCR2CPP_Context ctx(m_scr);
    long i = 0; long off = 0;
    for (; i < 5; i++, off += 0xe0) {
        FightSituation_CallTrigger(*(SCR_tt_Trigger_*)((char*)m_vars + off + 0xf0), 1);
    }
    long j = 0; off = 0;
    for (; j < 5; j++, off += 0xc) {
        if (SCR_StringIDIsValid_C(*(SCR_tt_StringID_*)((char*)m_vars + off + 0x1270))) {
            S_Message msg = *(S_Message*)((char*)m_vars + off + 0x1270);
            ((Message_LIB*)this)->MSGLIB_SendMessage(msg);
        }
    }
}

// NONMATCHING: 99.0% loop counter/offset register numbering
void FightSituation_libs::FightSituation_CallChallengeFailedTriggers() {
    SCR2CPP_Context ctx(m_scr);
    long i = 0; long off = 0;
    for (; i < 5; i++, off += 0xe0) {
        FightSituation_CallTrigger(*(SCR_tt_Trigger_*)((char*)m_vars + off + 0xe10), 4);
    }
    long j = 0; off = 0;
    for (; j < 5; j++, off += 0xc) {
        if (SCR_StringIDIsValid_C(*(SCR_tt_StringID_*)((char*)m_vars + off + 0x1324))) {
            S_Message msg = *(S_Message*)((char*)m_vars + off + 0x1324);
            ((Message_LIB*)this)->MSGLIB_SendMessage(msg);
        }
    }
}

// NONMATCHING: 99.0% loop counter/offset register numbering
void FightSituation_libs::FightSituation_CallFightingStartTriggers() {
    SCR2CPP_Context ctx(m_scr);
    long i = 0; long off = 0;
    for (; i < 5; i++, off += 0xe0) {
        FightSituation_CallTrigger(*(SCR_tt_Trigger_*)((char*)m_vars + off + 0x9b0), 3);
    }
    long j = 0; off = 0;
    for (; j < 5; j++, off += 0xc) {
        if (SCR_StringIDIsValid_C(*(SCR_tt_StringID_*)((char*)m_vars + off + 0x12e8))) {
            S_Message msg = *(S_Message*)((char*)m_vars + off + 0x12e8);
            ((Message_LIB*)this)->MSGLIB_SendMessage(msg);
        }
    }
}

// NONMATCHING: 99.0% loop counter/offset register numbering
void FightSituation_libs::FightSituation_CallArenaClosedTriggers() {
    SCR2CPP_Context ctx(m_scr);
    long i = 0; long off = 0;
    for (; i < 5; i++, off += 0xe0) {
        FightSituation_CallTrigger(*(SCR_tt_Trigger_*)((char*)m_vars + off + 0x550), 2);
    }
    long j = 0; off = 0;
    for (; j < 5; j++, off += 0xc) {
        if (SCR_StringIDIsValid_C(*(SCR_tt_StringID_*)((char*)m_vars + off + 0x12ac))) {
            S_Message msg = *(S_Message*)((char*)m_vars + off + 0x12ac);
            ((Message_LIB*)this)->MSGLIB_SendMessage(msg);
        }
    }
}

void FightSituation_libs::FightSituation_StartWave(long w) {
    SCR2CPP_Context ctx(m_scr);
    object w1 = FightSituation_GetCurrentWave();
    if (w1.m_handle != 0) {
        object w2 = FightSituation_GetCurrentWave();
        void* mdf = OBJ_MDFGet_C((OBJ*)w2.m_handle, 0, 0);
        ((FightWave_libs*)SCR_go_GetNativeObject((SCR*)mdf))->FightWave_Enable();
        ((FightWave_libs*)SCR_go_GetNativeObject((SCR*)mdf))->FightWave_Activate(w, *(long*)((char*)m_vars + 0x34));
    }
}

long FightSituation_libs::FightSituation_IsActivated() {
    SCR2CPP_Context ctx(m_scr);
    unsigned long t = SCR_TrackGet_C(0);
    if (t == lbl_1_bss_2CC) {
        return 1;
    }
    return 0;
}

// NONMATCHING: 88.9% debug string blob base (lbl_1_rodata_14F0/1514) and temporary/register layout
void FightSituation_libs::FightSituation_Activate() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_vars + 0xe8) != 0) {
        {
            object t;
            t.m_handle = m_obj;
            Debug_SetOutputNum(m_scr, t, 3);
        }
        {
            object t;
            t.m_handle = m_obj;
            Debug_TraceString(m_scr, t, "Fight Situation : Already done : ");
        }
        {
            object me;
            me.m_handle = (void*)SCR_ObjMe_C();
            object t;
            t.m_handle = m_obj;
            Debug_TraceObj(m_scr, t, me);
        }
        {
            object t;
            t.m_handle = m_obj;
            Debug_TraceEOL(m_scr, t);
        }
        {
            object t;
            t.m_handle = m_obj;
            Debug_SetOutputNum(m_scr, t, 0);
        }
        return;
    }
    if (lbl_1_bss_2CC != SCR_TrackGet_C(0)) {
        object me;
        me.m_handle = (void*)SCR_ObjMe_C();
        RS2_EnemyManager_libs* em = (RS2_EnemyManager_libs*)SCR_go_GetNativeObject(
            *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c));
        if (em->EnemyManager_FightSituationActivate(me) == 1) {
            {
                object t;
                t.m_handle = m_obj;
                Debug_SetOutputNum(m_scr, t, 3);
            }
            if (*(long*)((char*)m_vars + 0xe8) != 0) {
                object t;
                t.m_handle = m_obj;
                Debug_TraceString(m_scr, t, "Fight Situation : Already done : ");
            } else {
                object t;
                t.m_handle = m_obj;
                Debug_TraceString(m_scr, t, "Fight Situation : Activation  : ");
            }
            {
                object me2;
                me2.m_handle = (void*)SCR_ObjMe_C();
                object t;
                t.m_handle = m_obj;
                Debug_TraceObj(m_scr, t, me2);
            }
            {
                object t;
                t.m_handle = m_obj;
                Debug_TraceEOL(m_scr, t);
            }
            {
                object t;
                t.m_handle = m_obj;
                Debug_SetOutputNum(m_scr, t, 0);
            }
            FightSituation_Enable();
            if (*(long*)((char*)m_vars + 0xe8) != 0) {
                *(long*)((char*)m_vars + 0xe4) = 0;
                *(long*)((char*)m_vars + 0xb8) = 0;
                FightSituation_InitializeEnemyCount();
            }
            for (;;) {
                if (*(long*)((char*)m_vars + 0xe4) == 4) {
                    break;
                }
                object cur1 = FightSituation_GetCurrentWave();
                if (cur1.m_handle == 0) {
                    break;
                }
                object cur2 = FightSituation_GetCurrentWave();
                void* mdf = OBJ_MDFGet_C((OBJ*)cur2.m_handle, 0, 0);
                if (((FightWave_libs*)SCR_go_GetNativeObject((SCR*)mdf))->FightWave_IsActivated() != 0) {
                    break;
                }
                *(long*)((char*)m_vars + 0xe4) = *(long*)((char*)m_vars + 0xe4) + 1;
            }
            if (*(long*)((char*)m_vars + 0xe4) == 4) {
                *(long*)((char*)m_vars + 0xe4) = 0;
            }
            FightSituation_StartWave(1);
            SCR_TrackChange_C(0, (SCR_tt_Function_*)lbl_1_bss_2CC);
        }
    }
}

void FightSituation_libs::FightSituation_Backup_Update() {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_FS_Backup_Update();
}

// NONMATCHING: 96.6% debug blob base hoisted in r31; remaining: object copy ordering and register layout
static char fs_blob[] = "Fight Situation : Already done : \000\000\000Fight Situation : Activation  : \000\000\000\000Fight Situation : Deactivation (First Waves) with Validation  : \000\000\000\000Fight Situation : Deactivation (First Waves) without Validation : \000\000Fight Situation : Deactivation (Second Waves) : ";
void FightSituation_libs::FightSituation_Deactivate(long a) {
    char* sb = fs_blob;
    FS_Bss_* bs = &lbl_1_bss_2C8;
    SCR2CPP_Context ctx(m_scr);
    long r29;
    unsigned long tk = SCR_TrackGet_C(0);
    if (tk == bs->track) {
        if (((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_PlayerLostKatana() == 0) {
            r29 = 0;
            *(long*)((char*)m_initVars + 0x8) = (a == 0);
            if (*(long*)((char*)m_vars + 0xe8) == 0) {
                if (a == 1) {
                    {
                        object t;
                        t.m_handle = m_obj;
                        Debug_SetOutputNum(m_scr, t, 3);
                    }
                    {
                        object t;
                        t.m_handle = m_obj;
                        Debug_TraceString(m_scr, t, sb + 0x48);
                    }
                    {
                        object me;
                        me.m_handle = (void*)SCR_ObjMe_C();
                        object t;
                        t.m_handle = m_obj;
                        Debug_TraceObj(m_scr, t, me);
                    }
                    {
                        object t;
                        t.m_handle = m_obj;
                        Debug_TraceEOL(m_scr, t);
                    }
                    {
                        object t;
                        t.m_handle = m_obj;
                        Debug_SetOutputNum(m_scr, t, 0);
                    }
                    *(long*)((char*)m_vars + 0xe8) = 1;
                    if (*(long*)((char*)m_vars + 0x34) == 0) {
                        *(long*)((char*)m_vars + 0xec) = 1;
                    }
                    r29 = 1;
                    ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_FS_Backup_Reset();
                } else {
                    {
                        object t;
                        t.m_handle = m_obj;
                        Debug_SetOutputNum(m_scr, t, 3);
                    }
                    {
                        object t;
                        t.m_handle = m_obj;
                        Debug_TraceString(m_scr, t, sb + 0x8c);
                    }
                    {
                        object me;
                        me.m_handle = (void*)SCR_ObjMe_C();
                        object t;
                        t.m_handle = m_obj;
                        Debug_TraceObj(m_scr, t, me);
                    }
                    {
                        object t;
                        t.m_handle = m_obj;
                        Debug_TraceEOL(m_scr, t);
                    }
                    {
                        object t;
                        t.m_handle = m_obj;
                        Debug_SetOutputNum(m_scr, t, 0);
                    }
                    FightSituation_Backup_Update();
                    object w = FightSituation_GetCurrentWave();
                    if (w.m_handle != 0) {
                        object w2 = FightSituation_GetCurrentWave();
                        void* mdf = OBJ_MDFGet_C((OBJ*)w2.m_handle, 0, 0);
                        ((FightWave_libs*)SCR_go_GetNativeObject((SCR*)mdf))->FightWave_Deactivate(0, 1);
                    }
                }
            } else {
                {
                    object t;
                    t.m_handle = m_obj;
                    Debug_SetOutputNum(m_scr, t, 3);
                }
                {
                    object t;
                    t.m_handle = m_obj;
                    Debug_TraceString(m_scr, t, sb + 0xd0);
                }
                {
                    object me;
                    me.m_handle = (void*)SCR_ObjMe_C();
                    object t;
                    t.m_handle = m_obj;
                    Debug_TraceObj(m_scr, t, me);
                }
                {
                    object t;
                    t.m_handle = m_obj;
                    Debug_TraceEOL(m_scr, t);
                }
                {
                    object t;
                    t.m_handle = m_obj;
                    Debug_SetOutputNum(m_scr, t, 0);
                }
                FightSituation_Backup_Update();
                object w = FightSituation_GetCurrentWave();
                if (w.m_handle != 0) {
                    object w2 = FightSituation_GetCurrentWave();
                    void* mdf = OBJ_MDFGet_C((OBJ*)w2.m_handle, 0, 0);
                    ((FightWave_libs*)SCR_go_GetNativeObject((SCR*)mdf))->FightWave_Deactivate(1, 1);
                }
            }
            if (a == 0) {
                ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_DisableAll();
            }
            ((RS2_EnemyPositioningManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(bs->obj, 0, 0)))->EPM_Activate(0);
            FightSituation_Disable();
            if (a == 0) {
                object me;
                me.m_handle = (void*)SCR_ObjMe_C();
                ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_StopFighting(me);
                if (r29 == 1) {
                    FightSituation_CallSituationDoneTriggers();
                }
                if (*(long*)((char*)m_vars + 0x13e8) == 4) {
                    FightSituation_InitializeEnemyCount();
                    FightSituation_CallChallengeFailedTriggers();
                }
                SCR_TrackChange_C(0, (SCR_tt_Function_*)bs->fn);
            } else {
                object me;
                me.m_handle = (void*)SCR_ObjMe_C();
                ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_StopFighting(me);
                if (r29 == 1) {
                    FightSituation_CallSituationDoneTriggers();
                }
                SCR_TrackChange_C(0, (SCR_tt_Function_*)bs->fn);
            }
        }
    }
}

// NONMATCHING: 98.7% register choice for loop state (outer offset / inner joff register order)
void FightSituation_libs::FightSituation_SetupForRepop(long a) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_vars + 0x34) != 0 && a == 0) {
        *(long*)m_initVars = *(long*)((char*)m_vars + 0xb0);
        for (long k = 0, off = 0; k < 4; k++, off += 4) {
            if (*(long*)((char*)m_vars + off + 0xd4) != 0) {
                long joff = 0;
                for (long j = 0; j < 10; j++, joff += 0xc) {
                    ((FightWave_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)*(long*)((char*)m_vars + off + 0xd4), 0, 0)))
                        ->FightWave_SetEnemySpawnInfos(j, *(long*)((char*)m_vars + joff + 0x38), *(long*)((char*)m_vars + joff + 0x40), *(long*)((char*)m_vars + joff + 0x3c));
                }
                break;
            }
        }
    }
    *(long*)((char*)m_vars + 0x34) = a;
}

// NONMATCHING: 98.3% store of the zero counter uses r0 and the loop counter init is sunk after the call
void FightSituation_libs::FightSituation_StartTick(long a) {
    SCR2CPP_Context ctx(m_scr);
    SCR_TrackChange_C(0, lbl_1_bss_2D0);
    SCR_TrackChange_C(1, lbl_1_bss_2C8.f0);
    *(long*)((char*)m_initVars + 0x8) = 1;
    *(long*)((char*)m_vars + 0xe8) = 0;
    *(long*)((char*)m_vars + 0xb8) = 0;
    *(long*)((char*)m_vars + 0xe4) = 0;
    if (*(long*)((char*)m_vars + 0x13e8) != 1) {
        *(long*)((char*)m_vars + 0x13e8) = 0;
    }
    long off = 0;
    *(long*)((char*)m_vars + 0xb4) = off;
    FightSituation_SetupForRepop(a);
    for (long i = 0; i < 4; i++, off += 4) {
        if (*(long*)((char*)m_vars + off + 0xd4) != 0) {
            if (((FightWave_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)*(long*)((char*)m_vars + off + 0xd4), 0, 0)))->FightWave_HasPayneIn() != 0) {
                *(long*)((char*)m_vars + 0xb4) = 1;
            }
        }
    }
}

void FightSituation_libs::FightSituation_StopTick() {
    SCR2CPP_Context ctx(m_scr);
    FightSituation_Deactivate(0);
    SCR_TrackStop_C(0);
    SCR_TrackStop_C(1);
    *(long*)((char*)m_initVars + 0x8) = 1;
    *(long*)((char*)m_vars + 0xb8) = 0;
    *(long*)((char*)m_vars + 0xe4) = 0;
    *(long*)((char*)m_vars + 0x13e8) = 0;
    *(long*)((char*)m_vars + 0xb4) = 0;
}

// NONMATCHING: 71.8% loop/FIN block placement (the wave-activated path is laid out inline; original places it after FIN)
void FightSituation_libs::FightSituation_StartNextWave() {
    SCR2CPP_Context ctx(m_scr);
    unsigned long t = SCR_TrackGet_C(0);
    if (t == lbl_1_bss_2CC) {
        {
            object w1 = FightSituation_GetCurrentWave();
            if (w1.m_handle != 0) {
                object w2 = FightSituation_GetCurrentWave();
                void* mdf = OBJ_MDFGet_C((OBJ*)w2.m_handle, 0, 0);
                ((FightWave_libs*)SCR_go_GetNativeObject((SCR*)mdf))->FightWave_Disable();
            }
        }
        while (*(long*)((char*)m_vars + 0xe4) != 4) {
            *(long*)((char*)m_vars + 0xe4) = *(long*)((char*)m_vars + 0xe4) + 1;
            if (*(long*)((char*)m_vars + 0xe4) == 4) {
                goto FIN;
            }
            object w = FightSituation_GetCurrentWave();
            if (w.m_handle == 0) {
                goto FIN;
            }
            object w2 = FightSituation_GetCurrentWave();
            void* mdf = OBJ_MDFGet_C((OBJ*)w2.m_handle, 0, 0);
            if (((FightWave_libs*)SCR_go_GetNativeObject((SCR*)mdf))->FightWave_IsActivated() == 1) {
                FightSituation_StartWave(0);
                return;
            }
        }
        goto DONE;
    FIN:
        *(long*)((char*)m_vars + 0xe4) = 0;
        if (((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_GetEnemyActiveCount() > 0) {
            *(long*)((char*)m_vars + 0xbc) = 1;
        } else {
            FightSituation_Deactivate(1);
        }
        return;
    DONE:
        ;
    }
}

void FightSituation_libs::FightSituation_InformLastEnemyIsAlone() {
    SCR2CPP_Context ctx(m_scr);
    if (FightSituation_IsLastWaveRunning() == 1) {
        if (((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_GetEnemyActiveCount() == 1) {
            object w = FightSituation_GetCurrentWave();
            void* mdf = OBJ_MDFGet_C((OBJ*)w.m_handle, 0, 0);
            if (((FightWave_libs*)SCR_go_GetNativeObject((SCR*)mdf))->FightWave_AreAllEnemiesSpawned() == 1) {
                ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_InformLasEnemy();
            }
        }
    }
}
