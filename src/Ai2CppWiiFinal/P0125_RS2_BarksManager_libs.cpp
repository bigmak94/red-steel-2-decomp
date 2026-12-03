#include "ai2cpp/interfaces.h"

// Helpers (local to this translation unit).
static inline long& W(void* base, long off) { return *(long*)((char*)base + off); }

// Shared debug string pool (exact bytes of the original string block).
static const char kBarksStr[296] = {
    0x42, 0x61, 0x72, 0x6B, 0x73, 0x4D, 0x61, 0x6E, 0x61, 0x67, 0x65, 0x72, 0x20, 0x3A, 0x20, 0x52,
    0x65, 0x67, 0x69, 0x73, 0x74, 0x65, 0x72, 0x20, 0x65, 0x6E, 0x65, 0x6D, 0x79, 0x20, 0x00, 0x00,
    0x42, 0x61, 0x72, 0x6B, 0x73, 0x4D, 0x61, 0x6E, 0x61, 0x67, 0x65, 0x72, 0x20, 0x3A, 0x20, 0x41,
    0x73, 0x73, 0x69, 0x67, 0x6E, 0x20, 0x6C, 0x6F, 0x61, 0x64, 0x65, 0x64, 0x20, 0x62, 0x61, 0x6E,
    0x6B, 0x20, 0x00, 0x00, 0x20, 0x74, 0x6F, 0x20, 0x00, 0x00, 0x00, 0x00, 0x42, 0x61, 0x72, 0x6B,
    0x73, 0x4D, 0x61, 0x6E, 0x61, 0x67, 0x65, 0x72, 0x20, 0x3A, 0x20, 0x41, 0x73, 0x73, 0x69, 0x67,
    0x6E, 0x20, 0x62, 0x61, 0x6E, 0x6B, 0x20, 0x77, 0x69, 0x74, 0x68, 0x20, 0x6B, 0x65, 0x79, 0x20,
    0x00, 0x00, 0x00, 0x00, 0x20, 0x28, 0x00, 0x00, 0x29, 0x20, 0x74, 0x6F, 0x20, 0x00, 0x00, 0x00,
    0x42, 0x61, 0x72, 0x6B, 0x73, 0x4D, 0x61, 0x6E, 0x61, 0x67, 0x65, 0x72, 0x20, 0x3A, 0x20, 0x52,
    0x65, 0x67, 0x69, 0x73, 0x74, 0x65, 0x72, 0x20, 0x62, 0x61, 0x6E, 0x6B, 0x20, 0x00, 0x00, 0x00,
    0x42, 0x61, 0x72, 0x6B, 0x73, 0x4D, 0x61, 0x6E, 0x61, 0x67, 0x65, 0x72, 0x20, 0x3A, 0x20, 0x43,
    0x61, 0x6E, 0x6E, 0x6F, 0x74, 0x20, 0x72, 0x65, 0x67, 0x69, 0x73, 0x74, 0x65, 0x72, 0x20, 0x62,
    0x61, 0x6E, 0x6B, 0x20, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00, 0x00, 0x29, 0x00, 0x00, 0x00,
    0x42, 0x61, 0x72, 0x6B, 0x73, 0x4D, 0x61, 0x6E, 0x61, 0x67, 0x65, 0x72, 0x20, 0x3A, 0x20, 0x55,
    0x6E, 0x72, 0x65, 0x67, 0x69, 0x73, 0x74, 0x65, 0x72, 0x20, 0x62, 0x61, 0x6E, 0x6B, 0x20, 0x77,
    0x69, 0x74, 0x68, 0x20, 0x6B, 0x65, 0x79, 0x20, 0x00, 0x00, 0x00, 0x00, 0x42, 0x41, 0x52, 0x4B,
    0x53, 0x4D, 0x41, 0x4E, 0x41, 0x47, 0x45, 0x52, 0x20, 0x3A, 0x20, 0x42, 0x61, 0x6E, 0x6B, 0x20,
    0x77, 0x69, 0x74, 0x68, 0x20, 0x49, 0x64, 0x20, 0x00, 0x00, 0x00, 0x00, 0x20, 0x6E, 0x6F, 0x74,
    0x20, 0x66, 0x6F, 0x75, 0x6E, 0x64, 0x00, 0x00,
};

struct SCR_tt_Signal_ { long a, b, c; char pad[0x54 - 12]; };
struct MDF;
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
// NONMATCHING: 94.2% loop/register allocation differs from the original (bank/slot pointer form)
long RS2_BarksManager_libs::BarksManager_KeyToIndexes(long key, long enemy, long& outBank, long& outSlot) {
    SCR2CPP_Context ctx(m_scr);
    char* e = (char*)m_vars + enemy * 0x128;
    long n = W(e, 0xc);
    long bo = 0;
    long b = 0;
    for (; b < n; b++, bo += 0x30) {
        long s = 0;
        long so = 0;
        for (; s < 3; s++, so += 0x10) {
            if (W(e + bo + so, 0x14) == key) {
                outBank = b;
                outSlot = s;
                return 1;
            }
        }
    }
    return 0;
}

// BarksManager_AddTrace__21RS2_BarksManager_libsF6object
// NONMATCHING: 89.8% loop shape matches; reload and register pattern of the trace-record update differs
void RS2_BarksManager_libs::BarksManager_AddTrace(object o) {
    SCR2CPP_Context ctx(m_scr);
    void* obj = OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0);
    long type = BarksManager_EnemyTypeToBarksEnemyType(((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)obj))->Enemy_iGetPawnType());
    char* mv = (char*)m_vars;
    long n = W(mv, 0xa70);
    long off = 0, i = 0;
    while (i < n && W(mv, off + 0xa7c) != type) {
        i++;
        off += 0x34;
    }
    if (i == n) {
        W(mv, i * 0x34 + 0xa94) = (long)o.m_handle;
        W(m_vars, i * 0x34 + 0xa80) = 0;
        W(m_vars, i * 0x34 + 0xa78) = 1;
        W(m_vars, i * 0x34 + 0xa7c) = type;
        W(m_vars, 0xa70) = W(m_vars, 0xa70) + 1;
    } else {
        long pos = i * 0x34;
        long cnt = W(m_vars, pos + 0xa78);
        W(m_vars, pos + 0xa94 + cnt * 4) = (long)o.m_handle;
        long tone = ((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)obj))->Enemy_ToneGet();
        W(m_vars, pos + 0xa80 + cnt * 4) = tone;
        W(m_vars, pos + 0xa78) = W(m_vars, pos + 0xa78) + 1;
        W(m_vars, pos + 0xa7c) = type;
        W(m_vars, 0xa70) = W(m_vars, 0xa70) + 1;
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
    DBG_TraceString_C(m_scr, 7, (char*)(kBarksStr + 0x0));
    DBG_TraceEOL_C(m_scr, 7);
    BarksManager_AssignNewBank2(t, p, 0);
}

// BarksManager_AssignNewBank__21RS2_BarksManager_libsFlPll
// NONMATCHING: 80.0% min-usage selection; frame is one GPR larger (extra callee-saved reg), register allocation differs
void RS2_BarksManager_libs::BarksManager_AssignNewBank(long t, long* p, long x) {
    const char* S = kBarksStr;
    SCR2CPP_Context ctx(m_scr);
    long idx = BarksManager_EnemyTypeToBarksEnemyType(t);
    if (idx == -1) {
        return;
    }
    long eo = idx * 0x128;
    long cnt = W(m_vars, eo + 0xc);
    W(m_vars, eo + 0x118) = -1;
    long minv = W(m_vars, eo + 0x10);
    long ties = 1;
    for (long j = 1; j < cnt; j++) {
        long v = W(m_vars, eo + j * 0x30 + 0x10);
        if (v < minv) {
            minv = v;
            ties = 1;
        } else if (v == minv) {
            ties++;
        }
    }
    long pick = 0;
    if (ties != 1) {
        pick = MTH_IntRand_C(0, ties - 1);
    }
    for (long j = 0; j < cnt; j++) {
        if (W(m_vars, eo + j * 0x30 + 0x10) == minv) {
            if (pick == 0) {
                W(m_vars, eo + j * 0x30 + 0x10) = W(m_vars, eo + j * 0x30 + 0x10) + 1;
                W(m_vars, eo + 0x118) = W(m_vars, eo + j * 0x30 + 0x14);
                for (long k = 0; k < cnt; k++) {
                    long key = W(m_vars, eo + k * 0x30 + 0x14);
                    if (key != -1) p[key] = 0;
                }
                long key = W(m_vars, eo + j * 0x30 + 0x14);
                p[key] = 1;
                if (W(m_vars, eo + j * 0x30 + 0x1c) == 2) {
                    W(m_vars, eo + 0x10c) = W(m_vars, eo + j * 0x30 + 0x18);
                    DBG_TraceString_C(m_scr, 7, (char*)(S + 0x20));
                    DBG_TraceObj_C(m_scr, 7, MDF_OwnerGet_C((MDF*)W(m_vars, eo + 0x10c)));
                    DBG_TraceString_C(m_scr, 7, (char*)(S + 0x44));
                    DBG_TraceEOL_C(m_scr, 7);
                } else {
                    W(m_vars, eo + j * 0x30 + 0x1c) = 1;
                    W(m_vars, eo + 0x100) = 1;
                    DBG_TraceString_C(m_scr, 7, (char*)(S + 0x4c));
                    DBG_TraceInt_C(m_scr, 7, W(m_vars, eo + j * 0x30 + 0x14));
                    DBG_TraceString_C(m_scr, 7, (char*)(S + 0x44));
                    DBG_TraceEOL_C(m_scr, 7);
                }
                return;
            }
            pick--;
        }
    }
}

// BarksManager_AssignNewBank2__21RS2_BarksManager_libsFlPll
// NONMATCHING: 89.1% pick selection and 3-slot update loop register allocation differ; original keeps m_vars reloads in other registers
void RS2_BarksManager_libs::BarksManager_AssignNewBank2(long t, long* p, long x) {
    const char* S = kBarksStr;
    SCR2CPP_Context ctx(m_scr);
    long idx = BarksManager_EnemyTypeToBarksEnemyType(t);
    if (idx == -1) {
        return;
    }
    long eo = idx * 0x128;
    long cnt = W(m_vars, eo + 0xc);
    W(m_vars, eo + 0x118) = -1;
    long minv = W(m_vars, eo + 0x10);
    long ties = 1;
    for (long j = 1; j < cnt; j++) {
        long v = W(m_vars, eo + j * 0x30 + 0x10);
        if (v < minv) {
            minv = v;
            ties = 1;
        } else if (v == minv) {
            ties++;
        }
    }
    long pick = 0;
    if (ties != 1) {
        pick = MTH_IntRand_C(0, ties - 1);
    }
    long sel = -1;
    for (long j = 0; j < cnt && sel == -1; j++) {
        if (W(m_vars, eo + j * 0x30 + 0x10) == minv) {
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
            long key = W(m_vars, eo + b * 0x30 + s * 0x10 + 0x14);
            if (key != -1) p[key] = 0;
        }
    }
    for (long i = 0; i < 3; i++) {
        long b = (sel + i) % cnt;
        long key = W(m_vars, eo + b * 0x30 + i * 0x10 + 0x14);
        W(m_vars, eo + b * 0x30 + i * 0x10 + 0x10) = W(m_vars, eo + b * 0x30 + i * 0x10 + 0x10) + 1;
        W(m_vars, eo + 0x118 + i * 4) = key;
        p[key] = 1;
        if (W(m_vars, eo + b * 0x30 + i * 0x10 + 0x1c) == 2) {
            W(m_vars, eo + 0x10c + i * 4) = W(m_vars, eo + b * 0x30 + i * 0x10 + 0x18);
            DBG_TraceString_C(m_scr, 7, (char*)(S + 0x20));
            DBG_TraceObj_C(m_scr, 7, MDF_OwnerGet_C((MDF*)W(m_vars, eo + 0x10c + i * 4)));
            DBG_TraceString_C(m_scr, 7, (char*)(S + 0x74));
            DBG_TraceInt_C(m_scr, 7, key);
            DBG_TraceString_C(m_scr, 7, (char*)(S + 0x78));
            DBG_TraceEOL_C(m_scr, 7);
        } else {
            W(m_vars, eo + b * 0x30 + i * 0x10 + 0x1c) = 1;
            W(m_vars, eo + 0x100 + i * 4) = 1;
            DBG_TraceString_C(m_scr, 7, (char*)(S + 0x4c));
            DBG_TraceInt_C(m_scr, 7, key);
            DBG_TraceString_C(m_scr, 7, (char*)(S + 0x44));
            DBG_TraceEOL_C(m_scr, 7);
        }
    }
}

// BarksManager_RegisterBank__21RS2_BarksManager_libsFlP3MDF
// NONMATCHING: 84.4% bank scan matches in shape; offset-add ordering and register allocation differ
void RS2_BarksManager_libs::BarksManager_RegisterBank(long t, MDF* mdf) {
    const char* S = kBarksStr;
    SCR2CPP_Context ctx(m_scr);
    long idx = BarksManager_EnemyTypeToBarksEnemyType(t);
    if (idx == -1) {
        return;
    }
    long mask = ((RS2_BarksBank_libs*)SCR_go_GetNativeObject((SCR*)mdf))->BarksBank_GetLoadingMask();
    long eo = idx * 0x128;
    long cnt = W(m_vars, eo + 0xc);
    for (long b = 0; b < cnt; b++) {
        for (long s = 0; s < 3; s++) {
            if (mask == W(m_vars, eo + b * 0x30 + s * 0x10 + 0x14)) {
                W(m_vars, eo + b * 0x30 + s * 0x10 + 0x18) = (long)mdf;
                W(m_vars, eo + b * 0x30 + s * 0x10 + 0x1c) = 2;
                W(m_vars, eo + 0x8) = W(m_vars, eo + 0x8) + 1;
                if (W(m_vars, eo + b * 0x30 + s * 0x10 + 0x14) == W(m_vars, eo + 0x118 + s * 4)) {
                    W(m_vars, eo + 0x100 + s * 4) = 2;
                    W(m_vars, eo + 0x10c + s * 4) = W(m_vars, eo + b * 0x30 + s * 0x10 + 0x18);
                }
                DBG_TraceString_C(m_scr, 7, (char*)(S + 0x80));
                DBG_TraceObj_C(m_scr, 7, MDF_OwnerGet_C(mdf));
                DBG_TraceEOL_C(m_scr, 7);
                return;
            }
        }
    }
    DBG_TraceString_C(m_scr, 7, (char*)(S + 0xa0));
    DBG_TraceObj_C(m_scr, 7, MDF_OwnerGet_C(mdf));
    DBG_TraceString_C(m_scr, 7, (char*)(S + 0xc8));
    DBG_TraceInt_C(m_scr, 7, mask);
    DBG_TraceString_C(m_scr, 7, (char*)(S + 0xcc));
    DBG_TraceEOL_C(m_scr, 7);
}

// BarksManager_UnregisterBank__21RS2_BarksManager_libsFlP3MDF
// NONMATCHING: 87.9% search loop and cleanup register allocation differ slightly (break-form search is worse)
void RS2_BarksManager_libs::BarksManager_UnregisterBank(long t, MDF* mdf) {
    const char* S = kBarksStr;
    SCR2CPP_Context ctx(m_scr);
    long idx = BarksManager_EnemyTypeToBarksEnemyType(t);
    if (idx == -1) {
        return;
    }
    long mask = ((RS2_BarksBank_libs*)SCR_go_GetNativeObject((SCR*)mdf))->BarksBank_GetLoadingMask();
    DBG_TraceString_C(m_scr, 7, (char*)(S + 0xd0));
    DBG_TraceInt_C(m_scr, 7, mask);
    DBG_TraceEOL_C(m_scr, 7);
    long eo = idx * 0x128;
    long cnt = W(m_vars, eo + 0xc);
    long fb = 0, fs = 0, found = 0;
    for (long b = 0; b < cnt && !found; b++) {
        for (long s = 0; s < 3 && !found; s++) {
            if (mask == W(m_vars, eo + b * 0x30 + s * 0x10 + 0x14)) {
                fb = b;
                fs = s;
                found = 1;
            }
        }
    }
    if (!found) {
        DBG_TraceString_C(m_scr, 7, (char*)(S + 0xfc));
        DBG_TraceInt_C(m_scr, 7, mask);
        DBG_TraceString_C(m_scr, 7, (char*)(S + 0x11c));
        DBG_TraceEOL_C(m_scr, 7);
        return;
    }
    W(m_vars, eo + fb * 0x30 + fs * 0x10 + 0x18) = 0;
    W(m_vars, eo + fb * 0x30 + fs * 0x10 + 0x1c) = 0;
    W(m_vars, eo + 0x8) = W(m_vars, eo + 0x8) - 1;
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
// NONMATCHING: 95.2% register allocation of the nested bank loops differs
void RS2_BarksManager_libs::BarksManager_SetupMasks(long* p) {
    SCR2CPP_Context ctx(m_scr);
    for (long off = 0x190, i = 0; i < 15; i++, off += 4) {
        *(long*)((char*)p + off) = 0;
    }
    DBG_TraceString_C(m_scr, 7, "BarksManager: Remove all banks except ");
    long eo = 0;
    for (long i = 0; i < 9; i++, eo += 0x128) {
        long jo = 0;
        for (long j = 0; j < 5; j++, jo += 0x30) {
            long bank = eo + jo;
            long so = 0, s4 = 0;
            for (long k = 0; k < 3; k++, so += 0x10, s4 += 4) {
                long st = W(m_vars, bank + so + 0x1c);
                if ((unsigned long)(st - 1) <= 1) {
                    long id = W(m_vars, eo + 0x118 + s4);
                    if (id == W(m_vars, bank + so + 0x14)) {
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
