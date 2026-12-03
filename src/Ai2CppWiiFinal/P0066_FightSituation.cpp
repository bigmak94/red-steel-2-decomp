#include "ai2cpp/interfaces.h"

// Declarations of FightSituation_libs (defined in another packet's file; do not define here).
class FightSituation_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB, public virtual Message_LIB {
public:
    char pad10[0x38 - 0x10];
    FightSituation_libs(SCR* scr);
    virtual ~FightSituation_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_);
    static void StaticInit();
    void Init(SCR* scr);
    long FightSituation_IsLaunchAllowed();
    void FightSituation_Activate();
    void FightSituation_Deactivate(long);
    long FightSituation_IsCurrentWaveFinished();
    void FightSituation_StartNextWave();
    object FightSituation_GetCurrentWave();
};

class FightWave_libs {
public:
    long FightWave_GetIsInfinite();
    void FightWave_SetIsInfinite(long);
    void FightWave_Deactivate(long, long);
};

class RS2_EnemyManager_libs {
public:
    long EnemyManager_GetEnemyActiveCount();
    void EnemyManager_DisableAll();
};

void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
long SCR_i_GetMetaLabel();
void SCR_SetMetaLabel(long v);
OBJ* SCR_MainActorGet_C(long a);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* out);
float MTH_VecDistance_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
SCR* OBJ_MDFGet_C(OBJ* o, long a, long b);

class FightSituation : public FightSituation_libs {
public:
    void* m_vars;        // 0x38
    void* m_initVars;    // 0x3C
    void* m_staticVars;  // 0x40
    FightSituation(SCR* scr);
    virtual ~FightSituation();
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    static FightSituation* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    long _FightSituation_Wait();
    long _FightSituation_Activate();
    long _FightSituation_Loop();
    static long TRACK_FightSituation_Wait(void* self, unsigned long);
    static long TRACK_FightSituation_Activate(void* self, unsigned long);
    static long TRACK_FightSituation_Loop(void* self, unsigned long);
};

long FightSituation::_FightSituation_Wait() {
    if (SCR_i_GetMetaLabel() == 1) goto launch;
    if (*(long*)((char*)m_vars + 0x8) != 1) goto elsePart;
    {
        if (!(*(float*)((char*)m_initVars + 0xC8) > 0.0f)) goto done;
        OBJ* ma = SCR_MainActorGet_C(0);
        if (ma == 0) return 2;
        MTH_tt_Vector3 pMa, pSelf;
        OBJ_PosGet_C(m_obj, &pSelf);
        OBJ_PosGet_C(ma, &pMa);
        float d = MTH_VecDistance_C(&pMa, &pSelf);
        if (!(d <= *(float*)((char*)m_initVars + 0xC8))) goto done;
        SCR_SetMetaLabel(1);
    }
launch:
    if (FightSituation_IsLaunchAllowed() == 0) return 1;
    SCR_SetMetaLabel(0);
    FightSituation_Activate();
    goto done;
elsePart:
    {
        if (!(*(float*)((char*)m_initVars + 0xCC) > 0.0f)) goto done;
        OBJ* ma = SCR_MainActorGet_C(0);
        if (ma == 0) return 2;
        MTH_tt_Vector3 pMa, pSelf;
        OBJ_PosGet_C(m_obj, &pSelf);
        OBJ_PosGet_C(ma, &pMa);
        float d = MTH_VecDistance_C(&pMa, &pSelf);
        if (!(d >= *(float*)((char*)m_initVars + 0xCC))) goto done;
        *(long*)((char*)m_vars + 0x8) = 1;
    }
done:
    return 2;
}

long FightSituation::_FightSituation_Activate() {
    if (*(float*)((char*)m_initVars + 0xCC) > 0.0f) {
        OBJ* ma = SCR_MainActorGet_C(0);
        if (ma == 0) return 2;
        MTH_tt_Vector3 pMa, pSelf;
        OBJ_PosGet_C(m_obj, &pSelf);
        OBJ_PosGet_C(ma, &pMa);
        float d = MTH_VecDistance_C(&pMa, &pSelf);
        if (!(d >= *(float*)((char*)m_initVars + 0xCC))) goto afterDeact;
        FightSituation_Deactivate(0);
    }
afterDeact:
    if (*(long*)((char*)m_initVars + 0xBC) == 1) {
        RS2_EnemyManager_libs* em = (RS2_EnemyManager_libs*)SCR_go_GetNativeObject(
            *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c));
        if (em->EnemyManager_GetEnemyActiveCount() > 0) goto done;
        FightSituation_Deactivate(1);
        goto done;
    }
    if (FightSituation_IsCurrentWaveFinished() == 1) {
        if (*(long*)((char*)m_initVars + 0xB4) == 0) FightSituation_StartNextWave();
    }
done:
    return 2;
}

long FightSituation::_FightSituation_Loop() {
    long s;
    if (SCR_i_GetMetaLabel() != 2) {
        s = *(long*)((char*)m_initVars + 0x13E8);
        if (s == 0) goto afterStore;
        if (s != 1) goto deactPart;
        SCR_SetMetaLabel(2);
    }
    if (FightSituation_IsLaunchAllowed() == 0) return 1;
    SCR_SetMetaLabel(0);
    FightSituation_Activate();
    goto storeZero;
deactPart:
    if (s == 2 || s == 4) {
        FightSituation_Deactivate(0);
    } else {
        FightSituation_Deactivate(1);
    }
storeZero:
    *(long*)((char*)m_initVars + 0x13E8) = 0;
afterStore:
    {
        long r0 = *(long*)((char*)m_initVars + 0x13EC);
        if (r0 == 0) goto done;
        if (r0 != 1) goto blockB;
        {
            object t2c = FightSituation_GetCurrentWave();
            if (t2c.m_handle == 0) goto noWave;
            object t28 = FightSituation_GetCurrentWave();
            long inf = ((FightWave_libs*)SCR_go_GetNativeObject(OBJ_MDFGet_C((OBJ*)t28.m_handle, 0, 0)))->FightWave_GetIsInfinite();
            object t24 = FightSituation_GetCurrentWave();
            ((FightWave_libs*)SCR_go_GetNativeObject(OBJ_MDFGet_C((OBJ*)t24.m_handle, 0, 0)))->FightWave_SetIsInfinite(0);
            object t20 = FightSituation_GetCurrentWave();
            ((FightWave_libs*)SCR_go_GetNativeObject(OBJ_MDFGet_C((OBJ*)t20.m_handle, 0, 0)))->FightWave_Deactivate(1, 0);
            object t1c = FightSituation_GetCurrentWave();
            ((FightWave_libs*)SCR_go_GetNativeObject(OBJ_MDFGet_C((OBJ*)t1c.m_handle, 0, 0)))->FightWave_SetIsInfinite(inf);
        }
    noWave:
        ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(
            *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_DisableAll();
        FightSituation_StartNextWave();
        goto clearFlag;
    blockB:
        {
            object t18 = FightSituation_GetCurrentWave();
            if (t18.m_handle == 0) goto startWave;
            object t14 = FightSituation_GetCurrentWave();
            long inf = ((FightWave_libs*)SCR_go_GetNativeObject(OBJ_MDFGet_C((OBJ*)t14.m_handle, 0, 0)))->FightWave_GetIsInfinite();
            object t10 = FightSituation_GetCurrentWave();
            ((FightWave_libs*)SCR_go_GetNativeObject(OBJ_MDFGet_C((OBJ*)t10.m_handle, 0, 0)))->FightWave_SetIsInfinite(0);
            object t0c = FightSituation_GetCurrentWave();
            ((FightWave_libs*)SCR_go_GetNativeObject(OBJ_MDFGet_C((OBJ*)t0c.m_handle, 0, 0)))->FightWave_Deactivate(1, 0);
            object t08 = FightSituation_GetCurrentWave();
            ((FightWave_libs*)SCR_go_GetNativeObject(OBJ_MDFGet_C((OBJ*)t08.m_handle, 0, 0)))->FightWave_SetIsInfinite(inf);
        }
    startWave:
        FightSituation_StartNextWave();
    }
clearFlag:
    *(long*)((char*)m_initVars + 0x13EC) = 0;
done:
    return 2;
}

long FightSituation::TRACK_FightSituation_Wait(void* self, unsigned long) {
    return ((FightSituation*)self)->_FightSituation_Wait();
}

long FightSituation::TRACK_FightSituation_Activate(void* self, unsigned long) {
    return ((FightSituation*)self)->_FightSituation_Activate();
}

long FightSituation::TRACK_FightSituation_Loop(void* self, unsigned long) {
    return ((FightSituation*)self)->_FightSituation_Loop();
}

FightSituation::FightSituation(SCR* scr) : FightSituation_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

FightSituation::~FightSituation() {}

FightSituation* FightSituation::Create(SCR* scr) { return new FightSituation(scr); }

void FightSituation::StaticInit() { FightSituation_libs::StaticInit(); }

void FightSituation::Init(SCR* scr) {}

Quest_LIB* FightSituation::Cast_Quest_LIB() {}
Ingredient_LIB* FightSituation::Cast_Ingredient_LIB() {}
Message_LIB* FightSituation::Cast_Message_LIB() { return this; }
CheckPoint_LIB* FightSituation::Cast_CheckPoint_LIB() { return this; }
Damage_LIB* FightSituation::Cast_Damage_LIB() {}
