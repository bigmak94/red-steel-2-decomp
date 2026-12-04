#pragma pool_data on
#pragma readonly_strings on
#pragma merge_float_consts on
#include "ai2cpp/interfaces.h"

// Helpers (local to this translation unit).
static inline long& W(void* base, long off) { return *(long*)((char*)base + off); }

struct SCR_tt_Signal_ { long a, b, c; char pad[0x54 - 12]; };
struct MDF;

// Per-enemy-type barks bank table at m_vars (9 records of 0x128 bytes).
struct BkSlot { long use; long key; MDF* mdf; long state; };
struct BkEnemy { long h0; long h4; long loaded; long nbanks; BkSlot bank[5][3]; long curState[3]; MDF* curMdf[3]; long curKey[3]; long pad; };
#define BK(i) (((BkEnemy*)m_vars)[i])
struct BkTrace { long f0; long cnt; long type; long tone[5]; long obj[5]; };
struct BkVars { BkEnemy e[9]; long a68; long a6c; long ntrace; BkTrace tr[16]; };
#define TR(i) (((BkVars*)m_vars)->tr[i])
#define NTR (((BkVars*)m_vars)->ntrace)
inline BkEnemy& BkE(void* v, long i) { return ((BkEnemy*)v)[i]; }
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };

void* SCR_go_GetNativeObject(SCR* scr);
void* SCR_go_GetUniverseInit();
long SCR_ObjMe_C();
void* OBJ_MDFGet_C(OBJ* h, long a, long b);
OBJ* MDF_OwnerGet_C(MDF* mdf);
long MTH_IntRand_C(long a, long b);
void DBG_TraceString_C(SCR* scr, long lvl, char* s);
void DBG_TraceInt_C(SCR* scr, long lvl, long v);
void DBG_TraceObj_C(SCR* scr, long lvl, OBJ* o);
void DBG_TraceEOL_C(SCR* scr, long lvl);
long SCR_CreateSignal(SCR* scr, char* name, long (*fn)(void*, ViD_tt_Stock_&));

class RS2_Enemy_libs {
public:
    long Enemy_iGetPawnType();
    long Enemy_ToneGet();
    void Enemy_ToneSet();
};
class RS2_BarksBank_libs {
public:
    long BarksBank_GetLoadingMask();
};
class RS2_LoadingManager_libs {
public:
    void RS2_LoadingManager_Flush(object o);
    void RS2_LoadingManager_RegisterMasksSetup(SCR_tt_Signal_ s, long n);
};

class RS2_BarksManager_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    long m_BarksManager_Functions_Init_14;   // 0x14
    RS2_BarksManager_libs(SCR* scr);
    virtual ~RS2_BarksManager_libs();
    long BarksManager_KeyToIndexes(long key, long enemy, long& outBank, long& outSlot);
    void BarksManager_AddTrace(object o);
    long BarksManager_EnemyTypeToBarksEnemyType(long t);
    long BarksManager_LoadingCallback(ViD_tt_Stock_& stk);
    void BarksManager_RegisterEnemy(long t, long* p);
    void BarksManager_AssignNewBank(long t, long* p, long x);
    void BarksManager_AssignNewBank2(long t, long* p, long x);
    void BarksManager_RegisterBank(long t, MDF* mdf);
    void BarksManager_UnregisterBank(long t, MDF* mdf);
    void BarksManager_Play(long t, long code, object o);
    void BarksManager_SetupMasks(long* p);
    void BarksManager_EnemySpawned(object o);
    void BarksManager_EnemyDespawned(object o);
    long BarksManager_DoSetup(ViD_tt_Stock_& stk);
    long BarksManager_FirstInit(ViD_tt_Stock_& stk);
    static long TRIGGER_BarksManager_LoadingCallback(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_BarksManager_DoSetup(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_BarksManager_FirstInit(void* self, ViD_tt_Stock_& stk);
    static void BarksManager_Functions_StaticInit();
    long BarksManager_Functions_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

// __ct__21RS2_BarksManager_libsFP3SCR
RS2_BarksManager_libs::RS2_BarksManager_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_BarksManager_Functions_Init_14 = BarksManager_Functions_Init(scr);
}

// __dt__21RS2_BarksManager_libsFv
RS2_BarksManager_libs::~RS2_BarksManager_libs() {}

// BarksManager_KeyToIndexes__21RS2_BarksManager_libsFllRlRl
long RS2_BarksManager_libs::BarksManager_KeyToIndexes(long key, long enemy, long& outBank, long& outSlot) {
    SCR2CPP_Context ctx(m_scr);
    long b, s, cnt;
    cnt = BK(enemy).nbanks;
    for (b = 0; b < cnt; b++) {
        for (s = 0; s < 3; s++) {
            if (key == BK(enemy).bank[b][s].key) {
                outBank = b;
                outSlot = s;
                return 1;
            }
        }
    }
    return 0;
}

// BarksManager_AddTrace__21RS2_BarksManager_libsF6object
void RS2_BarksManager_libs::BarksManager_AddTrace(object o) {
    SCR2CPP_Context ctx(m_scr);
    void* obj = OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0);
    long type = BarksManager_EnemyTypeToBarksEnemyType(((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)obj))->Enemy_iGetPawnType());
    long i = 0;
    while (i < NTR && type != TR(i).type) {
        i++;
    }
    if (i == NTR) {
        TR(i).obj[0] = (long)o.m_handle;
        TR(i).tone[0] = 0;
        TR(i).cnt = 1;
        TR(i).type = type;
        NTR++;
    } else {
        TR(i).obj[TR(i).cnt] = (long)o.m_handle;
        *(long*)((char*)m_vars + i * 0x34 + 0xa80 + TR(i).cnt * 4) = ((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)obj))->Enemy_ToneGet();
        TR(i).cnt++;
        TR(i).type = type;
        NTR++;
    }
}

// BarksManager_EnemyTypeToBarksEnemyType__21RS2_BarksManager_libsFl
long RS2_BarksManager_libs::BarksManager_EnemyTypeToBarksEnemyType(long t) {
    SCR2CPP_Context ctx(m_scr);
    switch (t) {
    case 0: case 1: case 2: case 3:
        return -1;
    case 4: case 5: case 8: case 24: case 25: case 26: case 27: case 28: case 29: case 33: case 34: case 35:
        return 0;
    case 6: case 36: case 37: case 38:
        return 1;
    case 7: case 30: case 31: case 32:
        return 2;
    case 9:
        return -1;
    case 10: case 11: case 13: case 39: case 40: case 41: case 42: case 43: case 44: case 48: case 49: case 50:
        return 3;
    case 12: case 51: case 52: case 53:
        return 4;
    case 14: case 45: case 46: case 47:
        return 5;
    case 15:
        return -1;
    case 16: case 17: case 19: case 54: case 55: case 56: case 57: case 58: case 59: case 63: case 64: case 65:
        return 6;
    case 18: case 66: case 67: case 68:
        return 7;
    case 20: case 60: case 61: case 62:
        return 8;
    case 21:
        return -1;
    case 22: case 23:
    default:
        return -1;
    }
}

// BarksManager_LoadingCallback__21RS2_BarksManager_libsFR13ViD_tt_Stock_
long RS2_BarksManager_libs::BarksManager_LoadingCallback(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)&stk == 1) {
        object o = ObjFromHandle(SCR_ObjMe_C());
        ((RS2_LoadingManager_libs*)SCR_go_GetNativeObject((SCR*)W(SCR_go_GetUniverseInit(), 0x13e88)))->RS2_LoadingManager_Flush(o);
    }
    return 0;
}

// TRIGGER_BarksManager_LoadingCallback__21RS2_BarksManager_libsFPvR13ViD_tt_Stock_
long RS2_BarksManager_libs::TRIGGER_BarksManager_LoadingCallback(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_BarksManager_libs*)self)->BarksManager_LoadingCallback(stk);
}

// BarksManager_RegisterEnemy__21RS2_BarksManager_libsFlPl
void RS2_BarksManager_libs::BarksManager_RegisterEnemy(long t, long* p) {
    SCR2CPP_Context ctx(m_scr);
    long idx = BarksManager_EnemyTypeToBarksEnemyType(t);
    if (idx == -1) {
        return;
    }
    MTH_IntRand_C(0, 3);
    char* e = (char*)m_vars + idx * 0x128;
    if (W(e, 0xc) == 0) {
        return;
    }
    if (W(e, 0x118) != -1) {
        return;
    }
    DBG_TraceString_C(m_scr, 7, (char*)"BarksManager : Register enemy ");
    DBG_TraceEOL_C(m_scr, 7);
    BarksManager_AssignNewBank2(t, p, 0);
}

// BarksManager_AssignNewBank__21RS2_BarksManager_libsFlPll
void RS2_BarksManager_libs::BarksManager_AssignNewBank(long t, long* p, long x) {
    SCR2CPP_Context ctx(m_scr);
    long idx = BarksManager_EnemyTypeToBarksEnemyType(t);
    if (idx == -1) {
        return;
    }
    long cnt = BK(idx).nbanks;
    BK(idx).curKey[0] = -1;
    long minv = BK(idx).bank[0][0].use;
    long ties = 1;
    for (long j = 1; j < cnt; j++) {
        long v = BK(idx).bank[j][0].use;
        if (v < minv) {
            minv = v;
            ties = 1;
        } else if (minv == v) {
            ties++;
        }
    }
    long pick;
    if (ties == 1) {
        pick = 0;
    } else {
        pick = MTH_IntRand_C(0, ties - 1);
    }
    for (long j = 0; j < cnt; j++) {
        if (minv == BK(idx).bank[j][0].use) {
            if (pick == 0) {
                long key = *(long*)((char*)m_vars + idx * 0x128 + 0x14 + j * 0x30);
                (*(long*)((char*)m_vars + idx * 0x128 + 0x10 + j * 0x30))++;
                BK(idx).curKey[0] = key;
                for (long k = 0; k < cnt; k++) {
                    if (BK(idx).bank[k][0].key != -1) p[BK(idx).bank[k][0].key] = 0;
                }
                p[key] = 1;
                BK(idx).curKey[0] = *(long*)((char*)m_vars + idx * 0x128 + 0x14 + j * 0x30);
                if (*(long*)((char*)m_vars + idx * 0x128 + 0x1c + j * 0x30) == 2) {
                    BK(idx).curMdf[0] = *(MDF**)((char*)m_vars + idx * 0x128 + 0x18 + j * 0x30);
                    DBG_TraceString_C(m_scr, 7, (char*)"BarksManager : Assign loaded bank ");
                    DBG_TraceObj_C(m_scr, 7, MDF_OwnerGet_C(BK(idx).curMdf[0]));
                    DBG_TraceString_C(m_scr, 7, (char*)" to ");
                    DBG_TraceEOL_C(m_scr, 7);
                } else {
                    *(long*)((char*)m_vars + idx * 0x128 + 0x1c + j * 0x30) = 1;
                    BK(idx).curState[0] = 1;
                    DBG_TraceString_C(m_scr, 7, (char*)"BarksManager : Assign bank with key ");
                    DBG_TraceInt_C(m_scr, 7, *(long*)((char*)m_vars + idx * 0x128 + 0x14 + j * 0x30));
                    DBG_TraceString_C(m_scr, 7, (char*)" to ");
                    DBG_TraceEOL_C(m_scr, 7);
                }
                return;
            }
            pick--;
        }
    }
}

// BarksManager_AssignNewBank2__21RS2_BarksManager_libsFlPll
void RS2_BarksManager_libs::BarksManager_AssignNewBank2(long t, long* p, long x) {
    SCR2CPP_Context ctx(m_scr);
    long idx = BarksManager_EnemyTypeToBarksEnemyType(t);
    if (idx == -1) {
        return;
    }
    long cnt = BK(idx).nbanks;
    BK(idx).curKey[0] = -1;
    long minv = BK(idx).bank[0][0].use;
    long ties = 1;
    for (long j = 1; j < cnt; j++) {
        long v = BK(idx).bank[j][0].use;
        if (v < minv) {
            minv = v;
            ties = 1;
        } else if (minv == v) {
            ties++;
        }
    }
    long pick;
    if (ties == 1) {
        pick = 0;
    } else {
        pick = MTH_IntRand_C(0, ties - 1);
    }
    long sel = -1;
    for (long j = 0; j < cnt && sel == -1; j++) {
        if (minv == BK(idx).bank[j][0].use) {
            if (pick != 0) {
                pick--;
            } else {
                sel = j;
            }
        }
    }
    if (sel == -1) {
        return;
    }
    for (long b = 0; b < cnt; b++) {
        for (long s = 0; s < 3; s++) {
            if (BK(idx).bank[b][s].key != -1) p[BK(idx).bank[b][s].key] = 0;
        }
    }
    long key;
    for (long i = 0; i < 3; i++) {
        long b = (sel + i) % cnt;
        key = BK(idx).bank[b][i].key;
        BK(idx).bank[b][i].use++;
        BK(idx).curKey[i] = key;
        p[key] = 1;
        if (BK(idx).bank[b][i].state == 2) {
            BK(idx).curMdf[i] = BK(idx).bank[b][i].mdf;
            DBG_TraceString_C(m_scr, 7, (char*)"BarksManager : Assign loaded bank ");
            DBG_TraceObj_C(m_scr, 7, MDF_OwnerGet_C(BK(idx).curMdf[i]));
            DBG_TraceString_C(m_scr, 7, (char*)" (");
            DBG_TraceInt_C(m_scr, 7, key);
            DBG_TraceString_C(m_scr, 7, (char*)") to ");
            DBG_TraceEOL_C(m_scr, 7);
        } else {
            BK(idx).bank[b][i].state = 1;
            BK(idx).curState[i] = 1;
            DBG_TraceString_C(m_scr, 7, (char*)"BarksManager : Assign bank with key ");
            DBG_TraceInt_C(m_scr, 7, BK(idx).bank[b][i].key);
            DBG_TraceString_C(m_scr, 7, (char*)" to ");
            DBG_TraceEOL_C(m_scr, 7);
        }
    }
}

// BarksManager_RegisterBank__21RS2_BarksManager_libsFlP3MDF
void RS2_BarksManager_libs::BarksManager_RegisterBank(long t, MDF* mdf) {
    long idx;
    long mask;
    long b;
    long s;
    SCR2CPP_Context ctx(m_scr);
    idx = BarksManager_EnemyTypeToBarksEnemyType(t);
    if (idx == -1) {
        return;
    }
    mask = ((RS2_BarksBank_libs*)SCR_go_GetNativeObject((SCR*)mdf))->BarksBank_GetLoadingMask();
    for (b = 0; b < BK(idx).nbanks; b++) {
        for (s = 0; s < 3; s++) {
            if (mask == BK(idx).bank[b][s].key) {
                *(MDF**)((char*)m_vars + idx * 0x128 + 0x18 + b * 0x30 + s * 0x10) = mdf;
                *(long*)((char*)m_vars + idx * 0x128 + 0x1c + b * 0x30 + s * 0x10) = 2;
                BkE(m_vars, idx).loaded++;
                if (*(long*)((char*)m_vars + idx * 0x128 + 0x14 + b * 0x30 + s * 0x10) == BkE(m_vars, idx).curKey[s]) {
                    BkE(m_vars, idx).curState[s] = 2;
                    BkE(m_vars, idx).curMdf[s] = *(MDF**)((char*)m_vars + idx * 0x128 + 0x18 + b * 0x30 + s * 0x10);
                }
                DBG_TraceString_C(m_scr, 7, (char*)"BarksManager : Register bank ");
                DBG_TraceObj_C(m_scr, 7, MDF_OwnerGet_C(mdf));
                DBG_TraceEOL_C(m_scr, 7);
                return;
            }
        }
    }
    DBG_TraceString_C(m_scr, 7, (char*)"BarksManager : Cannot register bank ");
    DBG_TraceObj_C(m_scr, 7, MDF_OwnerGet_C(mdf));
    DBG_TraceString_C(m_scr, 7, (char*)"(");
    DBG_TraceInt_C(m_scr, 7, mask);
    DBG_TraceString_C(m_scr, 7, (char*)")");
    DBG_TraceEOL_C(m_scr, 7);
}

// BarksManager_UnregisterBank__21RS2_BarksManager_libsFlP3MDF
void RS2_BarksManager_libs::BarksManager_UnregisterBank(long t, MDF* mdf) {
    long b;
    long mask;
    long idx;
    long s;
    long fb;
    long fs;
    long cnt;
    long found;
    SCR2CPP_Context ctx(m_scr);
    idx = BarksManager_EnemyTypeToBarksEnemyType(t);
    if (idx == -1) {
        return;
    }
    mask = ((RS2_BarksBank_libs*)SCR_go_GetNativeObject((SCR*)mdf))->BarksBank_GetLoadingMask();
    DBG_TraceString_C(m_scr, 7, (char*)"BarksManager : Unregister bank with key ");
    DBG_TraceInt_C(m_scr, 7, mask);
    DBG_TraceEOL_C(m_scr, 7);
    found = 0;
    cnt = BK(idx).nbanks;
    for (b = 0; b < cnt && !found; b++) {
        for (s = 0; s < 3 && !found; s++) {
            if (mask == BK(idx).bank[b][s].key) {
                fb = b;
                fs = s;
                found = 1;
            }
        }
    }
    if (!found) {
        DBG_TraceString_C(m_scr, 7, (char*)"BARKSMANAGER : Bank with Id ");
        DBG_TraceInt_C(m_scr, 7, mask);
        DBG_TraceString_C(m_scr, 7, (char*)" not found");
        DBG_TraceEOL_C(m_scr, 7);
        return;
    }
    *(long*)((char*)m_vars + idx * 0x128 + 0x18 + fb * 0x30 + fs * 0x10) = 0;
    *(long*)((char*)m_vars + idx * 0x128 + 0x1c + fb * 0x30 + fs * 0x10) = 0;
    BK(idx).loaded--;
}

// BarksManager_Play__21RS2_BarksManager_libsFll6object
void RS2_BarksManager_libs::BarksManager_Play(long t, long code, object o) {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0)))->Enemy_ToneGet();
    long idx = BarksManager_EnemyTypeToBarksEnemyType(t);
    if (idx == -1) {
        return;
    }
}

// BarksManager_SetupMasks__21RS2_BarksManager_libsFPl
void RS2_BarksManager_libs::BarksManager_SetupMasks(long* p) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 100; i < 115; i++) {
        p[i] = 0;
    }
    DBG_TraceString_C(m_scr, 7, (char*)"BarksManager: Remove all banks except ");
    for (long e = 0; e < 9; e++) {
        for (long b = 0; b < 5; b++) {
            for (long s = 0; s < 3; s++) {
                if (BK(e).bank[b][s].state == 1 || BK(e).bank[b][s].state == 2) {
                    long id = BK(e).curKey[s];
                    if (id == BK(e).bank[b][s].key) {
                        DBG_TraceInt_C(m_scr, 7, id);
                        DBG_TraceEOL_C(m_scr, 7);
                        p[id] = 1;
                    }
                }
            }
        }
    }
}

// BarksManager_EnemySpawned__21RS2_BarksManager_libsF6object
void RS2_BarksManager_libs::BarksManager_EnemySpawned(object o) {
    SCR2CPP_Context ctx(m_scr);
    void* obj = OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0);
    ((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)obj))->Enemy_ToneSet();
    long pawn = ((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)obj))->Enemy_iGetPawnType();
    BarksManager_Play(pawn, 0x36, o);
}

// BarksManager_EnemyDespawned__21RS2_BarksManager_libsF6object
void RS2_BarksManager_libs::BarksManager_EnemyDespawned(object o) {
    SCR2CPP_Context ctx(m_scr);
    void* obj = OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0);
    long pawn = ((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)obj))->Enemy_iGetPawnType();
    BarksManager_Play(pawn, 0x37, o);
}

// BarksManager_DoSetup__21RS2_BarksManager_libsFR13ViD_tt_Stock_
long RS2_BarksManager_libs::BarksManager_DoSetup(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    BarksManager_SetupMasks((long*)((char*)SCR_go_GetUniverseInit() + 0x13934));
    return 0;
}

// TRIGGER_BarksManager_DoSetup__21RS2_BarksManager_libsFPvR13ViD_tt_Stock_
long RS2_BarksManager_libs::TRIGGER_BarksManager_DoSetup(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_BarksManager_libs*)self)->BarksManager_DoSetup(stk);
}

inline SCR_tt_Signal_ MakeBarksSig(SCR* scr) { SCR_tt_Signal_ s; ((long (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(&s, scr, "BarksManager_DoSetup", &RS2_BarksManager_libs::TRIGGER_BarksManager_DoSetup); return s; }

// BarksManager_FirstInit__21RS2_BarksManager_libsFR13ViD_tt_Stock_
long RS2_BarksManager_libs::BarksManager_FirstInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    SCR_tt_Signal_ sig = MakeBarksSig(m_scr);
    ((RS2_LoadingManager_libs*)SCR_go_GetNativeObject((SCR*)W(SCR_go_GetUniverseInit(), 0x13e88)))->RS2_LoadingManager_RegisterMasksSetup(sig, 2);
    return 0;
}

// TRIGGER_BarksManager_FirstInit__21RS2_BarksManager_libsFPvR13ViD_tt_Stock_
long RS2_BarksManager_libs::TRIGGER_BarksManager_FirstInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_BarksManager_libs*)self)->BarksManager_FirstInit(stk);
}

// StaticInit__21RS2_BarksManager_libsFv
void RS2_BarksManager_libs::StaticInit() { BarksManager_Functions_StaticInit(); }

// Init__21RS2_BarksManager_libsFP3SCR
void RS2_BarksManager_libs::Init(SCR* scr) {
    m_BarksManager_Functions_Init_14 = BarksManager_Functions_Init(scr);
}

// BarksManager_Functions_StaticInit__21RS2_BarksManager_libsFv
void RS2_BarksManager_libs::BarksManager_Functions_StaticInit() {}

// BarksManager_Functions_Init__21RS2_BarksManager_libsFP3SCR
long RS2_BarksManager_libs::BarksManager_Functions_Init(SCR* scr) { return 0; }
