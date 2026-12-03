#include "ai2cpp/interfaces.h"
struct MDF;
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
void SCR_CreateSignal(SCR* scr, char* name, long (*fn)(void*, ViD_tt_Stock_&));
struct SCR_tt_Signal_ { long a, b, c; char pad[0x54 - 12]; };
void SCR_CBGlobalAdd_C(SCR* scr, long a, long b, SCR_tt_Signal_* sig);
OBJ* OBJ_MDFGet_C(OBJ* obj, long a, long b);
OBJ* LST_ObjectGet_C(long, long);
long LST_ObjectNbGet_C(long);
void DBG_TraceString_C(SCR* scr, long lvl, char* s);
void DBG_TraceObj_C(SCR* scr, long lvl, OBJ* o);
void DBG_TraceEOL_C(SCR* scr, long lvl);
void DBG_TraceFloat_C(SCR* scr, long lvl, float f);
void DBG_TraceInt_C(SCR* scr, long lvl, long v);
float MTH_FloatRand_C(float a, float b);
long MTH_IntRand_C(long a, long b);
OBJ* MDF_OwnerGet_C(MDF* m);

class RS2_LoadingManager_libs {
public:
    long RS2_LoadingManager_IsBarksMode();
    long RS2_LoadingManager_GetLastLoaded();
    void LoadingMgr_SetBarksMode(long);
    void RS2_LoadingManager_RegisterMasksSetup(SCR_tt_Signal_, long);
    long RS2_LoadingManager_GetLoadedAIType(long);
};
class FightSituation_libs {
public:
    void FightSituation_StartTick(long);
    void FightSituation_StopTick();
    long FightSituation_GetLoadingUnitKey();
    long FightSituation_IsValidForPlayerWalkthroughLevel(long);
    long FightSituation_IsRepopValidForPlayerWalkthroughLevel(long);
    float FightSituation_GetRepopProbability();
    void FightSituation_SetEnemyRepopInfos(long, long, long);
};
class RS2_Spawner_Player_libs {
public:
    long Spawner_IsAIStreamingEnabled();
    long Spawner_IsLoadingUnitInGroup(unsigned long, unsigned long);
};
class RS2_EnemyManager_libs {
public:
    object EnemyManager_GetCurrentFightSituation();
};
inline RS2_LoadingManager_libs* LoadingMgr() {
    return (RS2_LoadingManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e88));
}

class RS2_FightsBoard_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    long m_functions;   // 0x14
    long m_public;      // 0x18
    long m_callbacks;   // 0x1C
    // own part ends at 0x20 (virtual Root starts there)
    RS2_FightsBoard_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_FightsBoard_libs();
    long FightBoard_IsEnemyTypeAllowedForRepop(long);
    long FightBoard_Randomize(MDF*, unsigned long);
    long FightsBoard_AfterLoad(ViD_tt_Stock_&);
    long FightsBoard_AtLoad(ViD_tt_Stock_&);
    long FightsBoard_Callbacks_Init(SCR*);
    static void FightsBoard_Callbacks_StaticInit();
    long FightsBoard_FirstInit(ViD_tt_Stock_&);
    long FightsBoard_Functions_Init(SCR*);
    static void FightsBoard_Functions_StaticInit();
    long FightsBoard_LastInit(ViD_tt_Stock_&);
    long FightsBoard_Public_Init(SCR*);
    static void FightsBoard_Public_StaticInit();
    void FightsBoard_UpdateAllSituations(unsigned long);
    long TExec_Repop(ViD_tt_Stock_&);
    static long TRIGGER_FightsBoard_AfterLoad(void*, ViD_tt_Stock_&);
    static long TRIGGER_FightsBoard_AtLoad(void*, ViD_tt_Stock_&);
    static long TRIGGER_FightsBoard_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_FightsBoard_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Repop(void*, ViD_tt_Stock_&);
};

#pragma dont_inline on
void RS2_FightsBoard_libs::FightsBoard_Functions_StaticInit() {}
long RS2_FightsBoard_libs::FightsBoard_Functions_Init(SCR* scr) { return 0; }
void RS2_FightsBoard_libs::FightsBoard_Public_StaticInit() {}
long RS2_FightsBoard_libs::FightsBoard_Public_Init(SCR* scr) { return 0; }
#pragma dont_inline off

long RS2_FightsBoard_libs::TRIGGER_FightsBoard_AfterLoad(void* self, ViD_tt_Stock_& s) {
    return ((RS2_FightsBoard_libs*)self)->FightsBoard_AfterLoad(s);
}
long RS2_FightsBoard_libs::TRIGGER_FightsBoard_AtLoad(void* self, ViD_tt_Stock_& s) {
    return ((RS2_FightsBoard_libs*)self)->FightsBoard_AtLoad(s);
}
long RS2_FightsBoard_libs::TRIGGER_FightsBoard_FirstInit(void* self, ViD_tt_Stock_& s) {
    return ((RS2_FightsBoard_libs*)self)->FightsBoard_FirstInit(s);
}
long RS2_FightsBoard_libs::TRIGGER_FightsBoard_LastInit(void* self, ViD_tt_Stock_& s) {
    return ((RS2_FightsBoard_libs*)self)->FightsBoard_LastInit(s);
}
long RS2_FightsBoard_libs::TRIGGER_TExec_Repop(void* self, ViD_tt_Stock_& s) {
    return ((RS2_FightsBoard_libs*)self)->TExec_Repop(s);
}

#pragma dont_inline on
void RS2_FightsBoard_libs::FightsBoard_Callbacks_StaticInit() {}
long RS2_FightsBoard_libs::FightsBoard_Callbacks_Init(SCR* scr) { return 0; }
#pragma dont_inline off

RS2_FightsBoard_libs::RS2_FightsBoard_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}
RS2_FightsBoard_libs::~RS2_FightsBoard_libs() {}
void RS2_FightsBoard_libs::StaticInit() {
    FightsBoard_Functions_StaticInit();
    FightsBoard_Public_StaticInit();
    FightsBoard_Callbacks_StaticInit();
}
void RS2_FightsBoard_libs::Init(SCR* scr) {
    m_functions = FightsBoard_Functions_Init(scr);
    m_public = FightsBoard_Public_Init(scr);
    m_callbacks = FightsBoard_Callbacks_Init(scr);
}

// ---- FightsBoard (script-side bodies; see the decls above) ----

long RS2_FightsBoard_libs::FightsBoard_AfterLoad(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (!LoadingMgr()->RS2_LoadingManager_IsBarksMode()) {
        FightsBoard_UpdateAllSituations(LoadingMgr()->RS2_LoadingManager_GetLastLoaded());
    }
    LoadingMgr()->LoadingMgr_SetBarksMode(0);
    return 0;
}

long RS2_FightsBoard_libs::FightsBoard_AtLoad(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (!LoadingMgr()->RS2_LoadingManager_IsBarksMode()) {
        FightsBoard_UpdateAllSituations(*(unsigned long*)&stk);
    }
    LoadingMgr()->LoadingMgr_SetBarksMode(0);
    return 0;
}

long RS2_FightsBoard_libs::TExec_Repop(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (*(void**)((char*)&stk + 0x28) == 0) {
        return 0;
    }
    OBJ* m = OBJ_MDFGet_C((OBJ*)*(void**)((char*)&stk + 0x28), 0, 0);
    long r = FightBoard_Randomize((MDF*)m, LoadingMgr()->RS2_LoadingManager_GetLastLoaded());
    return r;
}

// NONMATCHING: 99.6% stack slot of the second signal (sig2 vs. call temporary)
long RS2_FightsBoard_libs::FightsBoard_FirstInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    SCR_tt_Signal_ sig1;
    ((long (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(&sig1, m_scr, "FightsBoard_AfterLoad", &RS2_FightsBoard_libs::TRIGGER_FightsBoard_AfterLoad);
    SCR_CBGlobalAdd_C(m_scr, 0, 7, &sig1);
    SCR_tt_Signal_ sig2;
    ((long (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(&sig2, m_scr, "FightsBoard_AtLoad", &RS2_FightsBoard_libs::TRIGGER_FightsBoard_AtLoad);
    LoadingMgr()->RS2_LoadingManager_RegisterMasksSetup(sig2, 1);
    return 0;
}

long RS2_FightsBoard_libs::FightsBoard_LastInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)SCR_go_GetUniverseInit() + 0x13e68) == 0) {
        DBG_TraceString_C(m_scr, 4, "FATAL : SpawnerPlayer is not registered yet ! - check your data\n");
        return 0;
    }
    if (!((RS2_Spawner_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e68)))->Spawner_IsAIStreamingEnabled()) {
        long n = LST_ObjectNbGet_C(15);
        for (long i = 0; i < n; i++) {
            OBJ* o = LST_ObjectGet_C(15, i);
            OBJ* m = OBJ_MDFGet_C(o, 0, 0);
            ((FightSituation_libs*)SCR_go_GetNativeObject((SCR*)m))->FightSituation_StartTick(0);
        }
    } else {
        if (*(long*)((char*)SCR_go_GetUniverseInit() + 0x13c80) != 0 || *(long*)((char*)SCR_go_GetUniverseInit() + 0x13c84) != 0) {
            FightsBoard_UpdateAllSituations(*(unsigned long*)((char*)SCR_go_GetUniverseInit() + 0x13c5c));
        }
    }
    return 0;
}

long RS2_FightsBoard_libs::FightBoard_IsEnemyTypeAllowedForRepop(long type) {
    SCR2CPP_Context ctx(m_scr);
    switch (type) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 6:
    case 7:
    case 9:
    case 12:
    case 14:
    case 15:
    case 18:
    case 20:
    case 21:
    case 22:
    case 23:
    case 30:
    case 31:
    case 32:
    case 36:
    case 37:
    case 38:
    case 45:
    case 46:
    case 47:
    case 51:
    case 52:
    case 53:
    case 60:
    case 61:
    case 62:
    case 66:
    case 67:
    case 68:
    case 69:
        goto ZERO;
    case 4:
    case 5:
    case 8:
    case 10:
    case 11:
    case 13:
    case 16:
    case 17:
    case 19:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 33:
    case 34:
    case 35:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
    case 44:
    case 48:
    case 49:
    case 50:
    case 54:
    case 55:
    case 56:
    case 57:
    case 58:
    case 59:
    case 63:
    case 64:
    case 65:
    default:
        goto ONE;
    }
ZERO:
    return 0;
ONE:
    return 1;
}

// NONMATCHING: 97.9% loop-variable register allocation in the candidate-pick loop
long RS2_FightsBoard_libs::FightBoard_Randomize(MDF* m, unsigned long unit) {
    SCR2CPP_Context ctx(m_scr);
    float r = MTH_FloatRand_C(0.0f, 1.0f);
    if (r > ((FightSituation_libs*)SCR_go_GetNativeObject((SCR*)m))->FightSituation_GetRepopProbability()) {
        DBG_TraceString_C(m_scr, 4, " No Repop for ");
        DBG_TraceObj_C(m_scr, 4, MDF_OwnerGet_C(m));
        DBG_TraceString_C(m_scr, 4, " : ");
        DBG_TraceFloat_C(m_scr, 4, 100.0f * r);
        DBG_TraceString_C(m_scr, 4, " is out or range (0:");
        DBG_TraceFloat_C(m_scr, 4, 100.0f * ((FightSituation_libs*)SCR_go_GetNativeObject((SCR*)m))->FightSituation_GetRepopProbability());
        DBG_TraceString_C(m_scr, 4, ")");
        DBG_TraceEOL_C(m_scr, 4);
        return 0;
    }
    long arr[4];
    long out[3];
    long cnt = 0;
    for (long i = 0; i < 4; i++) {
        long t = ((RS2_LoadingManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e88)))->RS2_LoadingManager_GetLoadedAIType(i);
        if (FightBoard_IsEnemyTypeAllowedForRepop(t)) {
            arr[cnt] = t;
            cnt++;
        }
    }
    long n = MTH_IntRand_C(1, 4);
    for (long i = 0; i < 3; i++) {
        if (i < n && cnt != 0) {
            out[i] = arr[MTH_IntRand_C(0, cnt)];
        } else {
            out[i] = 0;
        }
    }
    DBG_TraceString_C(m_scr, 4, " Starting Repop for ");
    DBG_TraceObj_C(m_scr, 4, MDF_OwnerGet_C(m));
    DBG_TraceString_C(m_scr, 4, " With types ");
    DBG_TraceInt_C(m_scr, 4, out[0]);
    DBG_TraceString_C(m_scr, 4, " , ");
    DBG_TraceInt_C(m_scr, 4, out[1]);
    DBG_TraceString_C(m_scr, 4, " , ");
    DBG_TraceInt_C(m_scr, 4, out[2]);
    DBG_TraceEOL_C(m_scr, 4);
    ((FightSituation_libs*)SCR_go_GetNativeObject((SCR*)m))->FightSituation_SetEnemyRepopInfos(out[0], out[1], out[2]);
    return 1;
}

void RS2_FightsBoard_libs::FightsBoard_UpdateAllSituations(unsigned long unit) {
    SCR2CPP_Context ctx(m_scr);
    long n = LST_ObjectNbGet_C(15);
    for (long i = 0; i < n; i++) {
        OBJ* o = LST_ObjectGet_C(15, i);
        MDF* m = (MDF*)OBJ_MDFGet_C(o, 0, 0);
        if (!((RS2_Spawner_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e68)))->Spawner_IsAIStreamingEnabled()) {
            ((FightSituation_libs*)SCR_go_GetNativeObject((SCR*)m))->FightSituation_StartTick(0);
            continue;
        }
        long key = ((FightSituation_libs*)SCR_go_GetNativeObject((SCR*)m))->FightSituation_GetLoadingUnitKey();
        if (key == 0) {
            DBG_TraceString_C(m_scr, 4, "Please specify DLU Group key for FS ");
            DBG_TraceObj_C(m_scr, 4, MDF_OwnerGet_C(m));
            DBG_TraceEOL_C(m_scr, 4);
            continue;
        }
        if (((RS2_Spawner_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e68)))->Spawner_IsLoadingUnitInGroup(key, unit)) {
            object cur = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_GetCurrentFightSituation();
            unsigned long curH = (unsigned long)cur.m_handle;
            if (curH == (unsigned long)MDF_OwnerGet_C(m)) {
                continue;
            }
            if (((FightSituation_libs*)SCR_go_GetNativeObject((SCR*)m))->FightSituation_IsValidForPlayerWalkthroughLevel(*(long*)((char*)SCR_go_GetUniverseInit() + 0x9C74))) {
                ((FightSituation_libs*)SCR_go_GetNativeObject((SCR*)m))->FightSituation_StartTick(0);
                continue;
            }
            if (((FightSituation_libs*)SCR_go_GetNativeObject((SCR*)m))->FightSituation_IsRepopValidForPlayerWalkthroughLevel(*(long*)((char*)SCR_go_GetUniverseInit() + 0x9C74)) && FightBoard_Randomize(m, unit)) {
                ((FightSituation_libs*)SCR_go_GetNativeObject((SCR*)m))->FightSituation_StartTick(1);
                continue;
            }
        }
        ((FightSituation_libs*)SCR_go_GetNativeObject((SCR*)m))->FightSituation_StopTick();
    }
}
