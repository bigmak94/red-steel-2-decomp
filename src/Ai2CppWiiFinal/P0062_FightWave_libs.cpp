#include "ai2cpp/interfaces.h"
object lbl_1_bss_2C0;  // constructed by this unit's static initializer (fn_1_6704C)
object lbl_1_bss_2C4;  // constructed by this unit's static initializer (fn_1_6704C)

class FightSpawnPoint_libs {
public:
    object FightSpawnPoint_GetSentinel();
    void FightSpawnPoint_SetSentinel(object o);
    long FightSpawnPoint_HasSentinel();
    void FightSpawnPoint_ReleaseSentinelPosition();
    long FightSpawnPoint_IsUsingNextSpawnPoint();
    object FightSpawnPoint_GetNextSpawnPoint();
};

extern void* lbl_1_bss_2B8[4];

OBJ* OBJ_MDFGet_C(OBJ* obj, long a, long b);
void* SCR_go_GetNativeObject(SCR* scr);
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);
long SCR_ObjMe_C();

class FightWave_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_vars;            // 0xC
    void* m_initVars;        // 0x10
    void* m_staticVars;      // 0x14
    long m_publicInit;       // 0x18
    long m_accessorsInit;    // 0x1C
    long m_checkpointsInit;  // 0x20
    long m_baseInit;         // 0x24
    long m_commandsInit;     // 0x28
    long m_initInit;         // 0x2C
    FightWave_libs(SCR* scr);
    virtual ~FightWave_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    static void StaticInit();
    void Init(SCR* scr);
    object FightWave_GetSpawnPoint(long idx);
    long FightWave_GetTotalEnemyNumber();
    object FightWave_GetCoverPoints(long idx);
    long FightWave_AreAllEnemiesSpawned();
    long FightWave_AreAllEnemiesKilled();
    long FightWave_HasPayneIn();
    object FightWave_GetSentinelSP(object o);
    void FightWave_ReleaseSentinelPosition(object o);
    void FightWave_ReleaseAllSentinelPosition();
    object FightWave_TakeSentinelPosition(object a, object b);
    void FightWave_SetEnemySpawnInfos(long g, long type, long total, long max);
    void FightWave_GetEnemySpawnInfos(long g, long& type, long& total, long& max);
    static void FightWave_Base_StaticInit();
    long FightWave_Base_Init(SCR* scr);
    long FightWave_Activate_CB(ViD_tt_Stock_& stk);
    long FightWave_Deactivate_CB(ViD_tt_Stock_& stk);
    static long TRIGGER_FightWave_Activate_CB(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_FightWave_Deactivate_CB(void* self, ViD_tt_Stock_& stk);
    static void FightWave_Commands_StaticInit();
    long FightWave_Commands_Init(SCR* scr);
    long FightWave_FirstInit(ViD_tt_Stock_& stk);
    long FightWave_LastInit(ViD_tt_Stock_& stk);
    static long TRIGGER_FightWave_FirstInit(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_FightWave_LastInit(void* self, ViD_tt_Stock_& stk);
    static void FightWave_Init_StaticInit();
    long FightWave_Init_Init(SCR* scr);
    static void FightWave_Public_StaticInit();
    long FightWave_Public_Init(SCR* scr);
    static void FightWave_Accessors_StaticInit();
    long FightWave_Accessors_Init(SCR* scr);
    static void FightWave_Checkpoints_StaticInit();
    long FightWave_Checkpoints_Init(SCR* scr);
    void FightWave_Enable();
    void FightWave_Disable();
    void FightWave_Group_Init();
    long FightWave_Group_GetCount();
    long FightWave_Group_GetEnemyType(long g);
    long FightWave_Group_GetEnemyNumber_Total(long g);
    long FightWave_Group_GetEnemyNumber_Max(long g);
    long FightWave_Group_GetEnemyCount(long g);
    long FightWave_Group_GetEnemyDead(long g);
    void FightWave_Group_SetEnemyType(long g, long v);
    void FightWave_Group_SetEnemyNumber_Total(long g, long v);
    void FightWave_Group_SetEnemyNumber_Max(long g, long v);
};

FightWave_libs::FightWave_libs(SCR* scr) {
    CheckPoint_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

FightWave_libs::~FightWave_libs() {}

object FightWave_libs::FightWave_GetSpawnPoint(long idx) {
    SCR2CPP_Context ctx(m_scr);
    if ((unsigned long)idx <= 9) {
        return *(object*)((char*)m_initVars + idx * 4 + 0x770);
    }
    return object();
}

long FightWave_libs::FightWave_GetTotalEnemyNumber() {
    SCR2CPP_Context ctx(m_scr);
    long total = 0;
    for (long i = 0; i < FightWave_Group_GetCount(); i++) {
        total += FightWave_Group_GetEnemyNumber_Total(i);
    }
    return total;
}

object FightWave_libs::FightWave_GetCoverPoints(long idx) {
    SCR2CPP_Context ctx(m_scr);
    if ((unsigned long)idx <= 9) {
        return *(object*)((char*)m_initVars + idx * 4 + 0x7cc);
    }
    return object();
}

long FightWave_libs::FightWave_AreAllEnemiesSpawned() {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < FightWave_Group_GetCount(); i++) {
        if (FightWave_Group_GetEnemyNumber_Max(i) > 0) {
            long total = FightWave_Group_GetEnemyNumber_Total(i);
            long count = FightWave_Group_GetEnemyCount(i);
            if (count != total) {
                return 0;
            }
        }
    }
    return 1;
}

long FightWave_libs::FightWave_AreAllEnemiesKilled() {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < FightWave_Group_GetCount(); i++) {
        if (FightWave_Group_GetEnemyNumber_Max(i) > 0) {
            long total = FightWave_Group_GetEnemyNumber_Total(i);
            if (FightWave_Group_GetEnemyDead(i) < total) {
                return 0;
            }
        }
    }
    return 1;
}

long FightWave_libs::FightWave_HasPayneIn() {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < FightWave_Group_GetCount(); i++) {
        if (FightWave_Group_GetEnemyType(i) == 9) {
            return 1;
        }
    }
    return 0;
}

object FightWave_libs::FightWave_GetSentinelSP(object o) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 10; i++) {
        if (*(long*)((char*)m_initVars + i * 4 + 0x748) != 0) {
            object s = ((FightSpawnPoint_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)*(void**)((char*)m_initVars + i * 4 + 0x748), 0, 0)))->FightSpawnPoint_GetSentinel();
            if (s.m_handle == o.m_handle) {
                return *(object*)((char*)m_initVars + i * 4 + 0x748);
            }
        }
    }
    return object();
}

void FightWave_libs::FightWave_ReleaseSentinelPosition(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (o.m_handle != 0) {
        object none;
        ((FightSpawnPoint_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0)))->FightSpawnPoint_SetSentinel(none);
    }
}

void FightWave_libs::FightWave_ReleaseAllSentinelPosition() {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 10; i++) {
        if (*(long*)((char*)m_initVars + i * 4 + 0x748) != 0) {
            object none;
            ((FightSpawnPoint_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)*(void**)((char*)m_initVars + i * 4 + 0x748), 0, 0)))->FightSpawnPoint_SetSentinel(none);
            ((FightSpawnPoint_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)*(void**)((char*)m_initVars + i * 4 + 0x748), 0, 0)))->FightSpawnPoint_ReleaseSentinelPosition();
        }
    }
}

object FightWave_libs::FightWave_TakeSentinelPosition(object a, object b) {
    SCR2CPP_Context ctx(m_scr);
    long bh = (long)b.m_handle;
    if (bh == 0) {
        FightWave_GetSentinelSP(a);
    }
    object ret;
    if (bh != 0 && ((FightSpawnPoint_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)bh, 0, 0)))->FightSpawnPoint_IsUsingNextSpawnPoint() == 1) {
        ret = ((FightSpawnPoint_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)bh, 0, 0)))->FightSpawnPoint_GetNextSpawnPoint();
    } else {
        for (long i = 0; i < 10 && ret.m_handle == 0; i++) {
            if (*(void**)((char*)m_initVars + i * 4 + 0x748) != 0 &&
                ((FightSpawnPoint_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)*(void**)((char*)m_initVars + i * 4 + 0x748), 0, 0)))->FightSpawnPoint_HasSentinel() == 0) {
                ret.m_handle = *(void**)((char*)m_initVars + i * 4 + 0x748);
            }
        }
    }
    if (ret.m_handle != 0) {
        object bc;
        bc.m_handle = (void*)bh;
        FightWave_ReleaseSentinelPosition(bc);
        ((FightSpawnPoint_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)ret.m_handle, 0, 0)))->FightSpawnPoint_SetSentinel(a);
    }
    return ret;
}

void FightWave_libs::FightWave_SetEnemySpawnInfos(long g, long type, long total, long max) {
    SCR2CPP_Context ctx(m_scr);
    FightWave_Group_SetEnemyType(g, type);
    FightWave_Group_SetEnemyNumber_Total(g, total);
    FightWave_Group_SetEnemyNumber_Max(g, max);
}

void FightWave_libs::FightWave_GetEnemySpawnInfos(long g, long& type, long& total, long& max) {
    SCR2CPP_Context ctx(m_scr);
    type = FightWave_Group_GetEnemyType(g);
    total = FightWave_Group_GetEnemyNumber_Total(g);
    max = FightWave_Group_GetEnemyNumber_Max(g);
}

// NONMATCHING: 72.9% the table base pointer is materialised after the first call instead of before it, and the frame differs
#pragma push
#pragma opt_propagation off
void FightWave_libs::FightWave_Base_StaticInit() {
    void** p = lbl_1_bss_2B8;
    p[3] = LOA_pt_KeySearchRealAddress(0x0b303a07, 0);
    p[2] = LOA_pt_KeySearchRealAddress(0x0830030c, 0);
    p[1] = LOA_pt_KeySearchRealAddress(0x1c30013c, 0);
    p[0] = LOA_pt_KeySearchRealAddress(0x1c30013e, 0);
}
#pragma pop

long FightWave_libs::FightWave_Activate_CB(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)m_vars = 1;
    FightWave_Enable();
    return 0;
}

long FightWave_libs::FightWave_Deactivate_CB(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)m_vars = 0;
    FightWave_Disable();
    return 0;
}

long FightWave_libs::TRIGGER_FightWave_Activate_CB(void* self, ViD_tt_Stock_& stk) {
    return ((FightWave_libs*)self)->FightWave_Activate_CB(stk);
}

long FightWave_libs::TRIGGER_FightWave_Deactivate_CB(void* self, ViD_tt_Stock_& stk) {
    return ((FightWave_libs*)self)->FightWave_Deactivate_CB(stk);
}

long FightWave_libs::FightWave_FirstInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    FightWave_Group_Init();
    *(long*)((char*)m_initVars + 0x7c4) = 0;
    for (long i = 0; i < 10; i++) {
        if (*(long*)((char*)m_initVars + i * 4 + 0x79c) != 0) {
            *(long*)((char*)m_initVars + 0x7c4) += 1;
        }
    }
    *(long*)((char*)m_initVars + 0x7c8) = 0;
    for (long i = 0; i < 10; i++) {
        if (*(long*)((char*)m_initVars + i * 4 + 0x7cc) != 0) {
            *(long*)((char*)m_initVars + 0x7c8) += 1;
        }
    }
    FightWave_Disable();
    return 0;
}

long FightWave_libs::FightWave_LastInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    object me;
    me.m_handle = (void*)SCR_ObjMe_C();
    ((CheckPoint_LIB*)this)->Actor_UpdateDataFromLastCheckpoint(me);
    return 0;
}

long FightWave_libs::TRIGGER_FightWave_FirstInit(void* self, ViD_tt_Stock_& stk) {
    return ((FightWave_libs*)self)->FightWave_FirstInit(stk);
}

long FightWave_libs::TRIGGER_FightWave_LastInit(void* self, ViD_tt_Stock_& stk) {
    return ((FightWave_libs*)self)->FightWave_LastInit(stk);
}

void FightWave_libs::StaticInit() {
    FightWave_Public_StaticInit();
    FightWave_Accessors_StaticInit();
    FightWave_Checkpoints_StaticInit();
    FightWave_Base_StaticInit();
    FightWave_Commands_StaticInit();
    FightWave_Init_StaticInit();
}

void FightWave_libs::FightWave_Commands_StaticInit() {}

void FightWave_libs::FightWave_Init_StaticInit() {}

void FightWave_libs::Init(SCR* scr) {
    m_publicInit = FightWave_Public_Init(scr);
    m_accessorsInit = FightWave_Accessors_Init(scr);
    m_checkpointsInit = FightWave_Checkpoints_Init(scr);
    m_baseInit = FightWave_Base_Init(scr);
    m_commandsInit = FightWave_Commands_Init(scr);
    m_initInit = FightWave_Init_Init(scr);
}

long FightWave_libs::FightWave_Base_Init(SCR* scr) {
    return 0;
}

long FightWave_libs::FightWave_Commands_Init(SCR* scr) {
    return 0;
}

long FightWave_libs::FightWave_Init_Init(SCR* scr) {
    return 0;
}
