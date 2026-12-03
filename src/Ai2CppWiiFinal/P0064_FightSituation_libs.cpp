#include "ai2cpp/interfaces.h"
object lbl_1_bss_2D4;  // constructed by this unit's static initializer (fn_1_6A050)

#define FLD_L(p, o) (*(long*)((char*)(p) + (o)))
#define FLD_P(p, o) (*(void**)((char*)(p) + (o)))

struct ViD_tt_Stock_;
struct GRP;
extern char lbl_1_bss_2C8[];

void* OBJ_MDFGet_C(OBJ* o, long a, long b);
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
long SCR_ObjMe_C();
void* LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);
void* GRP_ObjGetByRank_C(GRP* g, long r);
void Debug_SetOutputNum(SCR* scr, object o, long v);
void Debug_TraceString(SCR* scr, object o, char* s);
void Debug_TraceObj(SCR* scr, object a, object b);
void Debug_TraceEOL(SCR* scr, object o);

// Methods of other classes (declared only, defined in other translation units)
class FightWave_libs {
public:
    float FightWave_GetTicketTime();
    long FightWave_GetFirstTicketNumber();
    long FightWave_GetSecondTicketNumber();
    void FightWave_CheckKilledEnemyTriggers(long n);
    void FightWave_CheckPickupCarrier(object o);
    object FightWave_TakeSentinelPosition(object a, object b);
    void FightWave_ReleaseSentinelPosition(object o);
    long FightWave_GetIsInfinite();
    long FightWave_HasPayneIn();
    long FightWave_GetTotalEnemyNumber();
};
class RS2_Hud_libs {
public:
    long Hud_IsInitMagmaDone();
    void Hud_UpdateEnemyCounter(long n);
};
class RS2_EnemyManager_libs {
public:
    void EnemyManager_StartFightingBySituation(object o);
};

class FightSituation_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB, public virtual Message_LIB {
public:
    void* m_vars;        // 0x10
    void* m_initVars;    // 0x14
    void* m_staticVars;  // 0x18
    FightSituation_libs(SCR* scr);
    virtual ~FightSituation_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_);

    // functions of this packet
    void FightSituation_InformSpawnedEnemyDeath(object o);
    void FightSituation_InformArenaClosed();
    void FightSituation_InformFightStart();
    float FightSituation_GetTicketTime();
    long FightSituation_GetFirstTicketNumber();
    long FightSituation_GetSecondTicketNumber();
    object FightSituation_TakeSentinelPosition(object a, object b);
    void FightSituation_ReleaseSentinelPosition(object o);
    long FightSituation_IsLaunchAllowed();
    object FightSituation_GetWallAnchor(long i);
    long FightSituation_GetWallType(long i);
    void FightSituation_RegisterAsCliffNotifier(object o);
    void FightSituation_UnregisterAsCliffNotifier(object o);
    object FightSituation_GetCliffNotifier(long i);
    long FightSituation_IsValidForPlayerWalkthroughLevel(long i);
    long FightSituation_IsRepopValidForPlayerWalkthroughLevel(long i);
    void FightSituation_UpdateHUDCounter();
    void* FightSituation_GetSpecialPickUpToActivate();
    static void FightSituation_Base_StaticInit();
    long FightSituation_Base_Init(SCR* scr);
    long FightSituation_EnableCritical_CB(ViD_tt_Stock_& stk);
    long FightSituation_EnableCriticalAndRepop_CB(ViD_tt_Stock_& stk);
    long FightSituation_EnableForWalkthroughLevel_CB(ViD_tt_Stock_& stk);
    long FightSituation_Activate_CB(ViD_tt_Stock_& stk);
    long FightSituation_Activate_Proxied();
    long FightSituation_Deactivate_CB(ViD_tt_Stock_& stk);
    long FightSituation_Deactivate_Proxied();
    long FightSituation_FinishSituation_CB(ViD_tt_Stock_& stk);
    long FightSituation_FinishSituation_Proxied();
    long FightSituation_ChallengeFailed_CB(ViD_tt_Stock_& stk);
    long FightSituation_ChallengeFailed_Proxied();
    long FightSituation_FinishWaveWithDespawn_CB(ViD_tt_Stock_& stk);
    long FightSituation_FinishWaveWithDespawn_Proxied();
    long FightSituation_FinishWaveWithoutDespawn_CB(ViD_tt_Stock_& stk);
    long FightSituation_FinishWaveWithoutDespawn_Proxied();
    long FightSituation_StartFighting_CB(ViD_tt_Stock_& stk);
    long FightSituation_StartFighting_Proxied();
    long FightSituation_ReInit_CB(ViD_tt_Stock_& stk);
    long FightSituation_ReInit_Proxied();
    static long TRIGGER_FightSituation_EnableCritical_CB(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_FightSituation_EnableCriticalAndRepop_CB(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_FightSituation_EnableForWalkthroughLevel_CB(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_FightSituation_Activate_CB(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_FightSituation_Deactivate_CB(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_FightSituation_FinishSituation_CB(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_FightSituation_ChallengeFailed_CB(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_FightSituation_FinishWaveWithDespawn_CB(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_FightSituation_FinishWaveWithoutDespawn_CB(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_FightSituation_StartFighting_CB(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_FightSituation_ReInit_CB(void* self, ViD_tt_Stock_& stk);

    // functions defined in other packets
    void FightSituation_CallArenaClosedTriggers();
    void FightSituation_CallFightingStartTriggers();
    object FightSituation_GetCurrentWave();
    void FightSituation_EnableCritical(long v);
    void FightSituation_EnableRepop(long v);
    void FightSituation_Reset();
};

void FightSituation_libs::FightSituation_InformSpawnedEnemyDeath(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (!o.m_handle) return;
    FLD_L(m_initVars, 0xb8) = FLD_L(m_initVars, 0xb8) + 1;
    object c = FightSituation_GetCurrentWave();
    if (c.m_handle) {
        object w = FightSituation_GetCurrentWave();
        ((FightWave_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)w.m_handle, 0, 0)))->FightWave_CheckKilledEnemyTriggers(FLD_L(m_initVars, 0xb8));
    }
    for (long i = 0; i < 4; i++) {
        if (FLD_P((char*)m_initVars + i * 4, 0xd4)) {
            object t = o;
            ((FightWave_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)FLD_P((char*)m_initVars + i * 4, 0xd4), 0, 0)))->FightWave_CheckPickupCarrier(t);
        }
    }
}

void FightSituation_libs::FightSituation_InformArenaClosed() {
    SCR2CPP_Context ctx(m_scr);
    FightSituation_CallArenaClosedTriggers();
}

void FightSituation_libs::FightSituation_InformFightStart() {
    SCR2CPP_Context ctx(m_scr);
    if (!FLD_L(m_initVars, 0x13e4)) {
        FightSituation_CallFightingStartTriggers();
        FLD_L(m_initVars, 0x13e4) = 1;
    }
}

float FightSituation_libs::FightSituation_GetTicketTime() {
    SCR2CPP_Context ctx(m_scr);
    object c = FightSituation_GetCurrentWave();
    if (c.m_handle) {
        object w = FightSituation_GetCurrentWave();
        return ((FightWave_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)w.m_handle, 0, 0)))->FightWave_GetTicketTime();
    }
    return 4.0f;
}

long FightSituation_libs::FightSituation_GetFirstTicketNumber() {
    SCR2CPP_Context ctx(m_scr);
    object c = FightSituation_GetCurrentWave();
    if (c.m_handle) {
        object w = FightSituation_GetCurrentWave();
        return ((FightWave_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)w.m_handle, 0, 0)))->FightWave_GetFirstTicketNumber();
    }
    return 1;
}

long FightSituation_libs::FightSituation_GetSecondTicketNumber() {
    SCR2CPP_Context ctx(m_scr);
    object c = FightSituation_GetCurrentWave();
    if (c.m_handle) {
        object w = FightSituation_GetCurrentWave();
        return ((FightWave_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)w.m_handle, 0, 0)))->FightWave_GetSecondTicketNumber();
    }
    return 1;
}

// NONMATCHING: 99.6% register choice of the arg copies (target loads b into r5 first; copies made inside the if)
object FightSituation_libs::FightSituation_TakeSentinelPosition(object a, object b) {
    SCR2CPP_Context ctx(m_scr);
    if (FightSituation_GetCurrentWave().m_handle) {
        object lb = b;
        object la = a;
        return ((FightWave_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)FightSituation_GetCurrentWave().m_handle, 0, 0)))->FightWave_TakeSentinelPosition(la, lb);
    }
    return object();
}

void FightSituation_libs::FightSituation_ReleaseSentinelPosition(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (FightSituation_GetCurrentWave().m_handle) {
        ((FightWave_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)FightSituation_GetCurrentWave().m_handle, 0, 0)))->FightWave_ReleaseSentinelPosition(o);
    }
}

long FightSituation_libs::FightSituation_IsLaunchAllowed() {
    SCR2CPP_Context ctx(m_scr);
    return ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)FLD_P(SCR_go_GetUniverseInit(), 0x13e84)))->Hud_IsInitMagmaDone();
}

object FightSituation_libs::FightSituation_GetWallAnchor(long i) {
    SCR2CPP_Context ctx(m_scr);
    if (i < 10) {
        return *(object*)((char*)m_initVars + i * 4 + 0x1360);
    }
    return object();
}

long FightSituation_libs::FightSituation_GetWallType(long i) {
    SCR2CPP_Context ctx(m_scr);
    if (i < 10) {
        long v = FLD_L((char*)m_initVars + i * 4, 0x1388);
        return v;
    }
    return -1;
}

void FightSituation_libs::FightSituation_RegisterAsCliffNotifier(object o) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < FLD_L(m_initVars, 0x13e0); i++) {
        object t = *(object*)((char*)m_initVars + i * 4 + 0x13b0);
        if (t.m_handle == o.m_handle) return;
    }
    if (FLD_L(m_initVars, 0x13e0) < 12) {
        FLD_L((char*)m_initVars + FLD_L(m_initVars, 0x13e0) * 4, 0x13b0) = (long)o.m_handle;
        FLD_L(m_initVars, 0x13e0) = FLD_L(m_initVars, 0x13e0) + 1;
    }
}

void FightSituation_libs::FightSituation_UnregisterAsCliffNotifier(object o) {
    SCR2CPP_Context ctx(m_scr);
    long i;
    long found = 0;
    for (i = 0; i < FLD_L(m_initVars, 0x13e0); i++) {
        if (found) {
            FLD_L((char*)m_initVars + (i - 1) * 4, 0x13b0) = FLD_L((char*)m_initVars + i * 4, 0x13b0);
        } else {
            object t = *(object*)((char*)m_initVars + i * 4 + 0x13b0);
            if (t.m_handle == o.m_handle) {
                found = 1;
            }
        }
    }
    if (found) {
        FLD_L(m_initVars, 0x13e0) = FLD_L(m_initVars, 0x13e0) - 1;
    }
}

object FightSituation_libs::FightSituation_GetCliffNotifier(long i) {
    SCR2CPP_Context ctx(m_scr);
    if (i < 12) {
        return *(object*)((char*)m_initVars + i * 4 + 0x13b0);
    }
    return object();
}

long FightSituation_libs::FightSituation_IsValidForPlayerWalkthroughLevel(long i) {
    SCR2CPP_Context ctx(m_scr);
    if (FLD_L(m_vars, 0xc) == 0) return 0;
    if (FLD_L(m_initVars, 0xec) != 0) return 0;
    long flags = FLD_L(m_initVars, 0xd0);
    if (flags == 0) {
        Debug_SetOutputNum(m_scr, (*(object*)&m_obj), 0);
        Debug_TraceString(m_scr, (*(object*)&m_obj), "WARNING: walkthrough level flags are not set. Situation is spawned anyway. FIX THIS:");
        object me;
        me.m_handle = (void*)SCR_ObjMe_C();
        Debug_TraceObj(m_scr, (*(object*)&m_obj), me);
        Debug_TraceEOL(m_scr, (*(object*)&m_obj));
        return 1;
    }
    if (flags & (1 << i)) return 1;
    return 0;
}

long FightSituation_libs::FightSituation_IsRepopValidForPlayerWalkthroughLevel(long i) {
    SCR2CPP_Context ctx(m_scr);
    if (FLD_L(m_vars, 0x4) == 0) return 0;
    long flags = FLD_L(m_initVars, 0xd0);
    if (flags == 0) {
        Debug_SetOutputNum(m_scr, (*(object*)&m_obj), 0);
        Debug_TraceString(m_scr, (*(object*)&m_obj), "WARNING: walkthrough level flags are not set. Repop disabled. FIX THIS:");
        object me;
        me.m_handle = (void*)SCR_ObjMe_C();
        Debug_TraceObj(m_scr, (*(object*)&m_obj), me);
        Debug_TraceEOL(m_scr, (*(object*)&m_obj));
        return 1;
    }
    if (flags & (1 << (i + 5))) return 1;
    return 0;
}

void FightSituation_libs::FightSituation_UpdateHUDCounter() {
    SCR2CPP_Context ctx(m_scr);
    long i;
    long total = 0;
    for (i = 0; i < 4; i++) {
        void* h = FLD_P((char*)m_initVars + i * 4, 0xd4);
        if (h) {
            if (((FightWave_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)FLD_P((char*)m_initVars + i * 4, 0xd4), 0, 0)))->FightWave_GetIsInfinite()
                || ((FightWave_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)FLD_P((char*)m_initVars + i * 4, 0xd4), 0, 0)))->FightWave_HasPayneIn()) {
                ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)FLD_P(SCR_go_GetUniverseInit(), 0x13e84)))->Hud_UpdateEnemyCounter(-1);
                return;
            }
            total += ((FightWave_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)FLD_P((char*)m_initVars + i * 4, 0xd4), 0, 0)))->FightWave_GetTotalEnemyNumber();
        }
    }
    ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)FLD_P(SCR_go_GetUniverseInit(), 0x13e84)))->Hud_UpdateEnemyCounter(total - FLD_L(m_initVars, 0xb8));
}

void* FightSituation_libs::FightSituation_GetSpecialPickUpToActivate() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD_P(m_vars, 0x18)) {
        void* p = OBJ_MDFGet_C((OBJ*)FLD_P(m_vars, 0x18), 4, 0);
        if (p) {
            void* g = GRP_ObjGetByRank_C((GRP*)p, 0);
            void* r = OBJ_MDFGet_C((OBJ*)g, 0, 0);
            if (r) return r;
        } else {
            void* q = OBJ_MDFGet_C((OBJ*)FLD_P(m_vars, 0x18), 0, 0);
            if (q) return q;
        }
    }
    return 0;
}

void FightSituation_libs::FightSituation_Base_StaticInit() {
    void** p = (void**)lbl_1_bss_2C8;
    p[3] = LOA_pt_KeySearchRealAddress(0x0b303a07, 0);
    p[2] = LOA_pt_KeySearchRealAddress(0x1c3000cf, 0);
    p[1] = LOA_pt_KeySearchRealAddress(0x1c3000dd, 0);
    p[0] = LOA_pt_KeySearchRealAddress(0x1c300757, 0);
}

long FightSituation_libs::FightSituation_Base_Init(SCR* scr) {
    return 0;
}

long FightSituation_libs::FightSituation_EnableCritical_CB(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    FightSituation_EnableCritical(*(long*)&stk);
    return 0;
}

long FightSituation_libs::FightSituation_EnableCriticalAndRepop_CB(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    FightSituation_EnableCritical(*(long*)&stk);
    FightSituation_EnableRepop(*((long*)&stk + 1));
    return 0;
}

long FightSituation_libs::FightSituation_EnableForWalkthroughLevel_CB(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    FightSituation_EnableCritical(*((long*)&stk + 2));
    FightSituation_EnableRepop(*((long*)&stk + 3));
    FightSituation_Reset();
    return 0;
}

long FightSituation_libs::FightSituation_Activate_CB(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    FLD_L(m_initVars, 0x13e8) = 1;
    return 0;
}

long FightSituation_libs::FightSituation_Activate_Proxied() {
    SCR2CPP_Context ctx(m_scr);
    FLD_L(m_initVars, 0x13e8) = 1;
    return 0;
}

long FightSituation_libs::FightSituation_Deactivate_CB(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    FLD_L(m_initVars, 0x13e8) = 2;
    return 0;
}

long FightSituation_libs::FightSituation_Deactivate_Proxied() {
    SCR2CPP_Context ctx(m_scr);
    FLD_L(m_initVars, 0x13e8) = 2;
    return 0;
}

long FightSituation_libs::FightSituation_FinishSituation_CB(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    FLD_L(m_initVars, 0x13e8) = 3;
    return 0;
}

long FightSituation_libs::FightSituation_FinishSituation_Proxied() {
    SCR2CPP_Context ctx(m_scr);
    FLD_L(m_initVars, 0x13e8) = 3;
    return 0;
}

long FightSituation_libs::FightSituation_ChallengeFailed_CB(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    FLD_L(m_initVars, 0x13e8) = 4;
    return 0;
}

long FightSituation_libs::FightSituation_ChallengeFailed_Proxied() {
    SCR2CPP_Context ctx(m_scr);
    FLD_L(m_initVars, 0x13e8) = 4;
    return 0;
}

long FightSituation_libs::FightSituation_FinishWaveWithDespawn_CB(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    FLD_L(m_initVars, 0x13ec) = 1;
    return 0;
}

long FightSituation_libs::FightSituation_FinishWaveWithDespawn_Proxied() {
    SCR2CPP_Context ctx(m_scr);
    FLD_L(m_initVars, 0x13ec) = 1;
    return 0;
}

long FightSituation_libs::FightSituation_FinishWaveWithoutDespawn_CB(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    FLD_L(m_initVars, 0x13ec) = 2;
    return 0;
}

long FightSituation_libs::FightSituation_FinishWaveWithoutDespawn_Proxied() {
    SCR2CPP_Context ctx(m_scr);
    FLD_L(m_initVars, 0x13ec) = 2;
    return 0;
}

long FightSituation_libs::FightSituation_StartFighting_CB(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    object me;
    me.m_handle = (void*)SCR_ObjMe_C();
    ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD_P(SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_StartFightingBySituation(me);
    return 0;
}

long FightSituation_libs::FightSituation_StartFighting_Proxied() {
    SCR2CPP_Context ctx(m_scr);
    object me;
    me.m_handle = (void*)SCR_ObjMe_C();
    ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD_P(SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_StartFightingBySituation(me);
    return 0;
}

long FightSituation_libs::FightSituation_ReInit_CB(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    FLD_L(m_initVars, 0xe8) = 0;
    FLD_L(m_initVars, 0xb8) = 0;
    return 0;
}

long FightSituation_libs::FightSituation_ReInit_Proxied() {
    SCR2CPP_Context ctx(m_scr);
    FLD_L(m_initVars, 0xe8) = 0;
    FLD_L(m_initVars, 0xb8) = 0;
    return 0;
}

long FightSituation_libs::TRIGGER_FightSituation_EnableCritical_CB(void* self, ViD_tt_Stock_& stk) {
    return ((FightSituation_libs*)self)->FightSituation_EnableCritical_CB(stk);
}
long FightSituation_libs::TRIGGER_FightSituation_EnableCriticalAndRepop_CB(void* self, ViD_tt_Stock_& stk) {
    return ((FightSituation_libs*)self)->FightSituation_EnableCriticalAndRepop_CB(stk);
}
long FightSituation_libs::TRIGGER_FightSituation_EnableForWalkthroughLevel_CB(void* self, ViD_tt_Stock_& stk) {
    return ((FightSituation_libs*)self)->FightSituation_EnableForWalkthroughLevel_CB(stk);
}
long FightSituation_libs::TRIGGER_FightSituation_Activate_CB(void* self, ViD_tt_Stock_& stk) {
    return ((FightSituation_libs*)self)->FightSituation_Activate_CB(stk);
}
long FightSituation_libs::TRIGGER_FightSituation_Deactivate_CB(void* self, ViD_tt_Stock_& stk) {
    return ((FightSituation_libs*)self)->FightSituation_Deactivate_CB(stk);
}
long FightSituation_libs::TRIGGER_FightSituation_FinishSituation_CB(void* self, ViD_tt_Stock_& stk) {
    return ((FightSituation_libs*)self)->FightSituation_FinishSituation_CB(stk);
}
long FightSituation_libs::TRIGGER_FightSituation_ChallengeFailed_CB(void* self, ViD_tt_Stock_& stk) {
    return ((FightSituation_libs*)self)->FightSituation_ChallengeFailed_CB(stk);
}
long FightSituation_libs::TRIGGER_FightSituation_FinishWaveWithDespawn_CB(void* self, ViD_tt_Stock_& stk) {
    return ((FightSituation_libs*)self)->FightSituation_FinishWaveWithDespawn_CB(stk);
}
long FightSituation_libs::TRIGGER_FightSituation_FinishWaveWithoutDespawn_CB(void* self, ViD_tt_Stock_& stk) {
    return ((FightSituation_libs*)self)->FightSituation_FinishWaveWithoutDespawn_CB(stk);
}
long FightSituation_libs::TRIGGER_FightSituation_StartFighting_CB(void* self, ViD_tt_Stock_& stk) {
    return ((FightSituation_libs*)self)->FightSituation_StartFighting_CB(stk);
}
long FightSituation_libs::TRIGGER_FightSituation_ReInit_CB(void* self, ViD_tt_Stock_& stk) {
    return ((FightSituation_libs*)self)->FightSituation_ReInit_CB(stk);
}
