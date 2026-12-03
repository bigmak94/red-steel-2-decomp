#include "ai2cpp/interfaces.h"

struct ViD_tt_Stock_;
struct SCR_tt_Signal_ { long a, b, c; char pad[0x54 - 12]; };
struct PUS_Vars {
    long l0;
    long l4, l8, lC, l10;
    float f14;
    long l18;
    float f1C;
    char p20[0x4];
    unsigned long token24;
    long l28;
    float f2C;
};
struct PUS_Init {
    char p0[0x30];
    long l30;
};
long SCR_ObjMe_C();
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }
OBJ* OBJ_MDFGet_C(OBJ* o, long a, long b);
void* SCR_go_GetNativeObject(SCR* scr);
long OBJ_ListGet_C(OBJ* o);
void OBJ_ListSet_C(OBJ* o, long v);
void* LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);
SCR_tt_Signal_ SCR_CreateSignal(SCR* scr, char* name, long (*fn)(void*, ViD_tt_Stock_&));
void SCR_CBAdd_C(SCR* scr, long a, SCR_tt_Signal_* sig);
class RS2_PickUp_libs { public: void PickUp_ForceDeActivate(); };
class RS2_PickUpManager_libs { public: void PickUpManager_SetPickUpDelayed(float); void PickUpManager_Use(object a, long b, long c, long d, long e, float f, object g, object h, long i); };
class RS2_Pawn_Player_libs { public: long PawnPlr_IsGunActivated(long); };
struct MDF;
void OBJ_ControlApplySet_C(OBJ* o, long v);
void MDF_ControlApplySet_C(MDF* m, long v);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_PosSet_C(OBJ* o, MTH_tt_Vector3* v);
float MTH_FloatRand_C(float a, float b);
long MTH_IntRand_C(long a, long b);
void* SCR_go_GetUniverseInit();
inline long GunActivated_(long g) {
    return ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13E6C)))->PawnPlr_IsGunActivated(g);
}

class RS2_PickUpSpawner_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_vars;          // 0xC
    void* m_initVars;      // 0x10
    void* m_staticVars;    // 0x14
    long m_resFunctions;   // 0x18
    long m_resCallBacks;   // 0x1C
    long m_resCheckpoints; // 0x20
    long m_resPublic;      // 0x24
    RS2_PickUpSpawner_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_PickUpSpawner_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    void PickUpSpawner_Token_RegisterToken(object o);
    void PickUpSpawner_Token_UnregisterToken(object o);
    long PickUpSpawner_Token_DestroyToken(ViD_tt_Stock_& stk);
    void PickUpSpawner_Spawn();
    void PickUpSpawner_SetUsed(long v);
    float PickUpSpawner_GetSpecDistForAspiration();
    static long TRIGGER_PickUpSpawner_Token_DestroyToken(void* self, ViD_tt_Stock_& stk);
    static void RS2_PickUpSpawner_Functions_StaticInit();
    long RS2_PickUpSpawner_Functions_Init(SCR* scr);
    long TExec_PickUpSpawner_Spawn(ViD_tt_Stock_& stk);
    long PickUpSpawner_FirstInit(ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_PickUpSpawner_Spawn(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_PickUpSpawner_FirstInit(void* self, ViD_tt_Stock_& stk);
    static void RS2_PickUpSpawner_CallBacks_StaticInit();
    long RS2_PickUpSpawner_CallBacks_Init(SCR* scr);
    static void RS2_PickUpSpawner_Checkpoints_StaticInit();
    long RS2_PickUpSpawner_Checkpoints_Init(SCR* scr);
    static void RS2_PickUpSpawner_Public_StaticInit();
    long RS2_PickUpSpawner_Public_Init(SCR* scr);
};

static void* lbl_1_bss_520;

void RS2_PickUpSpawner_libs::PickUpSpawner_Token_RegisterToken(object o) {
    SCR2CPP_Context ctx(m_scr);
    ((PUS_Vars*)m_vars)->token24 = (unsigned long)o.m_handle;
}

void RS2_PickUpSpawner_libs::PickUpSpawner_Token_UnregisterToken(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (((PUS_Vars*)m_vars)->token24 == (unsigned long)o.m_handle) {
        ((PUS_Vars*)m_vars)->token24 = 0;
    }
}

long RS2_PickUpSpawner_libs::PickUpSpawner_Token_DestroyToken(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (((PUS_Vars*)m_vars)->token24) {
        ((RS2_PickUp_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)((PUS_Vars*)m_vars)->token24, 0, 0)))->PickUp_ForceDeActivate();
    }
    return 1;
}

// NONMATCHING: 99% vector temporaries/locals stack slots differ (instructions and size match)
void RS2_PickUpSpawner_libs::PickUpSpawner_Spawn() {
    SCR2CPP_Context ctx(m_scr);
    long arr[3];
    long r31;
    long r30;
    long r29;
    long n;
    long r25;
    vector v100;
    vector f4;
    vector e8;
    vector dc;
    if (((PUS_Vars*)m_vars)->l0 == 0) {
        if (((PUS_Vars*)m_vars)->f1C < 0.0f) {
            ((PUS_Vars*)m_vars)->f1C = 0.0f;
        }
        ((RS2_PickUpManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_520, 0, 0)))->PickUpManager_SetPickUpDelayed(((PUS_Vars*)m_vars)->f1C);
        ((RS2_PickUpManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_520, 0, 0)))->PickUpManager_Use(ObjMe(), ((PUS_Vars*)m_vars)->l4, ((PUS_Vars*)m_vars)->l8, ((PUS_Vars*)m_vars)->lC, ((PUS_Vars*)m_vars)->l10, ((PUS_Vars*)m_vars)->f14, ObjFromHandle(((PUS_Vars*)m_vars)->l18), ObjFromHandle(((PUS_Vars*)m_vars)->token24), ((PUS_Vars*)m_vars)->l28);
        if (OBJ_MDFGet_C(m_obj, 0x13, 0) == 0) {
            OBJ_ControlApplySet_C(m_obj, 0);
        } else {
            MDF_ControlApplySet_C((MDF*)m_scr, 0);
        }
    } else {
        r31 = 0;
        r30 = 0;
        float f = MTH_FloatRand_C(0.0f, 1.0f);
        if (((PUS_Vars*)m_vars)->l0 == 1) {
            if (f > 0.75f) {
                r31 = 1;
            }
        } else {
            if (f > 0.75f) {
                r31 = 2;
            } else if (f > 0.25f) {
                r31 = 1;
            }
        }
        if (r31 != 0) {
            n = 0;
            if (GunActivated_(1)) {
                arr[n] = 1;
                n++;
            }
            if (GunActivated_(2)) {
                arr[n] = 2;
                n++;
            }
            if (GunActivated_(3)) {
                arr[n] = 3;
                n++;
            }
            if (n == 0) {
                r31 = 0;
            } else if (n == 1) {
                r30 = arr[0];
            } else if (n == 2) {
                if (MTH_FloatRand_C(0.0f, 1.0f) > 0.5f) {
                    r30 = arr[0];
                } else {
                    r30 = arr[1];
                }
            } else {
                float g = MTH_FloatRand_C(0.0f, 1.0f);
                if (g < 0.33f) {
                    r30 = arr[0];
                } else if (g < 0.66f) {
                    r30 = arr[1];
                } else {
                    r30 = arr[2];
                }
            }
        }
        OBJ_PosGet_C(m_obj, &v100);
        if (r31 == 1) {
            vector c4;
            OBJ_PosGet_C(m_obj, &c4);
            vector d0 = c4 + vector(0.1f, 0.0f, 0.0f);
            f4 = d0;
            vector a0;
            OBJ_PosGet_C(m_obj, &a0);
            vector ac = a0 - vector(0.1f, 0.0f, 0.0f);
            e8 = ac;
            dc = v100;
        } else {
            vector p88;
            OBJ_PosGet_C(m_obj, &p88);
            f4 = p88;
            vector p70;
            OBJ_PosGet_C(m_obj, &p70);
            vector p7c = p70 + vector(0.2f, 0.0f, 0.0f);
            e8 = p7c;
            vector p4c;
            OBJ_PosGet_C(m_obj, &p4c);
            vector p58 = p4c - vector(0.2f, 0.0f, 0.0f);
            dc = p58;
        }
        OBJ_PosSet_C(m_obj, &f4);
        if (((PUS_Vars*)m_vars)->l0 == 1) {
            r25 = MTH_IntRand_C(500, 600);
        } else {
            r25 = MTH_IntRand_C(1200, 1500);
        }
        if (((PUS_Vars*)m_vars)->f1C < 0.0f) {
            ((PUS_Vars*)m_vars)->f1C = 0.0f;
        }
        ((RS2_PickUpManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_520, 0, 0)))->PickUpManager_SetPickUpDelayed(((PUS_Vars*)m_vars)->f1C);
        ((RS2_PickUpManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_520, 0, 0)))->PickUpManager_Use(ObjMe(), 1, r25, 1, 0xC, 0.0f, object(), object(), 0);
        OBJ_PosSet_C(m_obj, &e8);
        switch (r30) {
        case 1:
            r29 = 5;
            break;
        case 3:
            r29 = 9;
            break;
        case 2:
            r29 = 8;
            break;
        }
        if (r31 > 0) {
            ((RS2_PickUpManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_520, 0, 0)))->PickUpManager_SetPickUpDelayed(((PUS_Vars*)m_vars)->f1C);
            r30 = 0;
            ((RS2_PickUpManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_520, 0, 0)))->PickUpManager_Use(ObjMe(), r29, 0xA, 0, 0xB, 0.0f, object(), object(), r30);
        }
        OBJ_PosSet_C(m_obj, &dc);
        if (r31 == 2) {
            ((RS2_PickUpManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_520, 0, 0)))->PickUpManager_SetPickUpDelayed(((PUS_Vars*)m_vars)->f1C);
            r30 = 0;
            ((RS2_PickUpManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_520, 0, 0)))->PickUpManager_Use(ObjMe(), r29, 0xA, 0, 0xB, 0.0f, object(), object(), r30);
        }
        OBJ_ControlApplySet_C(m_obj, 0);
        OBJ_PosSet_C(m_obj, &v100);
    }
}

void RS2_PickUpSpawner_libs::PickUpSpawner_SetUsed(long v) {
    SCR2CPP_Context ctx(m_scr);
    ((PUS_Init*)m_initVars)->l30 = v;
}

float RS2_PickUpSpawner_libs::PickUpSpawner_GetSpecDistForAspiration() {
    SCR2CPP_Context ctx(m_scr);
    return ((PUS_Vars*)m_vars)->f2C;
}

long RS2_PickUpSpawner_libs::TRIGGER_PickUpSpawner_Token_DestroyToken(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_PickUpSpawner_libs*)self)->PickUpSpawner_Token_DestroyToken(stk);
}

long RS2_PickUpSpawner_libs::TExec_PickUpSpawner_Spawn(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    PickUpSpawner_Spawn();
    return 0;
}

long RS2_PickUpSpawner_libs::PickUpSpawner_FirstInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (((PUS_Vars*)m_vars)->l4 == 7) {
        SCR_tt_Signal_ sig;
        ((long (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(&sig, m_scr, "PickUpSpawner_Token_DestroyToken", &TRIGGER_PickUpSpawner_Token_DestroyToken);
        SCR_CBAdd_C(m_scr, 0xDFFFF, &sig);
        ((CheckPoint_LIB*)this)->Actor_UpdateDataFromLastCheckpoint(ObjMe());
    }
    OBJ* obj = m_obj;
    OBJ_ListSet_C(obj, OBJ_ListGet_C(obj) | 0x1000);
    return 0;
}

long RS2_PickUpSpawner_libs::TRIGGER_TExec_PickUpSpawner_Spawn(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_PickUpSpawner_libs*)self)->TExec_PickUpSpawner_Spawn(stk);
}

long RS2_PickUpSpawner_libs::TRIGGER_PickUpSpawner_FirstInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_PickUpSpawner_libs*)self)->PickUpSpawner_FirstInit(stk);
}

void RS2_PickUpSpawner_libs::Actor_CheckpointExchange(long* data, long mode) {
    SCR2CPP_Context ctx(m_scr);
    if (mode) {
        ((PUS_Init*)m_initVars)->l30 = (unsigned long)data[1] >> 31;
    } else {
        data[1] = data[1] | ((((PUS_Init*)m_initVars)->l30 & 1) << 31);
    }
}

long RS2_PickUpSpawner_libs::Actor_CheckpointPersistancy() {
    SCR2CPP_Context ctx(m_scr);
    return 4;
}

RS2_PickUpSpawner_libs::RS2_PickUpSpawner_libs(SCR* scr) {
    CheckPoint_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

RS2_PickUpSpawner_libs::~RS2_PickUpSpawner_libs() {}

void RS2_PickUpSpawner_libs::StaticInit() {
    RS2_PickUpSpawner_Functions_StaticInit();
    RS2_PickUpSpawner_CallBacks_StaticInit();
    RS2_PickUpSpawner_Checkpoints_StaticInit();
    RS2_PickUpSpawner_Public_StaticInit();
}

void RS2_PickUpSpawner_libs::Init(SCR* scr) {
    m_resFunctions = RS2_PickUpSpawner_Functions_Init(scr);
    m_resCallBacks = RS2_PickUpSpawner_CallBacks_Init(scr);
    m_resCheckpoints = RS2_PickUpSpawner_Checkpoints_Init(scr);
    m_resPublic = RS2_PickUpSpawner_Public_Init(scr);
}

// Helpers: defined after their callers so they are not inlined into StaticInit/Init.
void RS2_PickUpSpawner_libs::RS2_PickUpSpawner_Functions_StaticInit() {
    lbl_1_bss_520 = LOA_pt_KeySearchRealAddress(0x083016F3, 0);
}

long RS2_PickUpSpawner_libs::RS2_PickUpSpawner_Functions_Init(SCR* scr) {
    return 0;
}

void RS2_PickUpSpawner_libs::RS2_PickUpSpawner_CallBacks_StaticInit() {
}

long RS2_PickUpSpawner_libs::RS2_PickUpSpawner_CallBacks_Init(SCR* scr) {
    return 0;
}

void RS2_PickUpSpawner_libs::RS2_PickUpSpawner_Checkpoints_StaticInit() {
}

long RS2_PickUpSpawner_libs::RS2_PickUpSpawner_Checkpoints_Init(SCR* scr) {
    return 0;
}

void RS2_PickUpSpawner_libs::RS2_PickUpSpawner_Public_StaticInit() {
}

long RS2_PickUpSpawner_libs::RS2_PickUpSpawner_Public_Init(SCR* scr) {
    return 0;
}
