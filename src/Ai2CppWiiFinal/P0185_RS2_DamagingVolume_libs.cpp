#include "ai2cpp/interfaces.h"

struct SNK;
struct MDF;
struct ViD_tt_Stock_;
struct SCR_tt_Function_;
struct RS2_Pawn_Player_libs;
struct ZDE;
struct ACT;
long SND_InstanceIsPlaying_C(long h);
float TIME_Get_C();
OBJ* SCR_MainActorGet_C(long a);
OBJ* OBJ_MDFGet_C(OBJ* o, long a, long b);
long SND_Play_C(SNK* s, long id, OBJ* o, long f);
long SND_Stop_C(SNK* s, long id, OBJ* o, long f);
void SCR2CPP_PushContext(SCR_tt_MemoContext_& ctx, SCR* scr);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* p);
long SCR_ObjMe_C();
long ZDE_ZdePosOverlap_C(ZDE* z, MTH_tt_Vector3* p);
void* SCR_go_GetNativeObject(SCR* scr);

class RS2_Pawn_Player_libs {
public:
    void PawnPlr_SetZoneDamage(float f);
    void PawnPlr_SetInDamageZone(long v);
    long PawnPlr_IsCombatModeActive();
};

class RS2_DamagingVolume_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    void* m_vars;   // 0xC
    void* m_initVars;   // 0x10
    void* m_staticVars;   // 0x14
    void* m_fnInit;   // 0x18
    void* m_pubInit;   // 0x1C
    void* m_cbInit;   // 0x20
    RS2_DamagingVolume_libs(SCR* scr);
    virtual ~RS2_DamagingVolume_libs();
    static void StaticInit();
    void Init(SCR* scr);
    void DV_PlayMinorCough();
    void DV_StopMinorCough();
    void DV_PlayCough();
    void DV_PlayBreath();
    void DV_OnPlayerEnterZone(object o);
    void DV_OnPlayerExitZone(object o);
    long DV_IsInsideArea(object o);
    void DV_CheckPlayerInZone();
    void DV_Activate();
    void DV_Deactivate();
    void DV_DealDamage(long a, MDF* m);
    void DV_CheckCollisions();
    static void DamagingVolume_Functions_StaticInit();
    long DamagingVolume_Functions_Init(SCR* scr);
    static void DamagingVolume_Public_StaticInit();
    long DamagingVolume_Public_Init(SCR* scr);
    long TExec_DamanagingVolume_Activate(ViD_tt_Stock_& s);
    long TExec_DamanagingVolume_Deactivate(ViD_tt_Stock_& s);
    static long TRIGGER_TExec_DamanagingVolume_Activate(void* self, ViD_tt_Stock_& s);
    static long TRIGGER_TExec_DamanagingVolume_Deactivate(void* self, ViD_tt_Stock_& s);
    static void DamagingVolume_Callbacks_StaticInit();
    long DamagingVolume_Callbacks_Init(SCR* scr);
};

static struct { unsigned long w0, w4, w8; } lbl_1_bss_640;

long OBJ_GetModifier(SCR* scr, object a, object b, unsigned long k);
long MTH_IntMin_C(long a, long b);
long ZDE_ZdeMdfGetAllOverlaps_C(ZDE* z, OBJ** out, long a, long b);

struct S_DamageContext { char raw[0x74]; };
static unsigned long lbl_1_bss_648;
long SCR_IsModel_C(SCR* scr, unsigned long m);

struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };

#define DVV(T, off) (*(T*)((char*)m_vars + (off)))

// DV_PlayMinorCough__23RS2_DamagingVolume_libsFv
void RS2_DamagingVolume_libs::DV_PlayMinorCough() {
    SCR2CPP_Context ctx(m_scr);
    if (SND_InstanceIsPlaying_C(DVV(long, 0x58)) < 1) {
    if (TIME_Get_C() - DVV(float, 0x54) > 1.5f) {
        OBJ* actor = SCR_MainActorGet_C(0);
        OBJ* p = OBJ_MDFGet_C(actor, 0x16, 0);
        if (p != 0) {
            if (DVV(long, 0x5c) != 0) {
                DVV(long, 0x58) = SND_Play_C((SNK*)p, 0x23, actor, 0);
            } else {
                DVV(long, 0x58) = SND_Play_C((SNK*)p, 0x21, actor, 0);
            }
        }
    }
    }
}

// DV_StopMinorCough__23RS2_DamagingVolume_libsFv
void RS2_DamagingVolume_libs::DV_StopMinorCough() {
    SCR2CPP_Context ctx(m_scr);
    OBJ* actor = SCR_MainActorGet_C(0);
    OBJ* p = OBJ_MDFGet_C(actor, 0x16, 0);
    if (p != 0) {
        if (DVV(long, 0x5c) != 0) {
            DVV(long, 0x58) = SND_Stop_C((SNK*)p, 0x23, actor, 0);
        } else {
            DVV(long, 0x58) = SND_Stop_C((SNK*)p, 0x21, actor, 0);
        }
    }
}

// DV_PlayCough__23RS2_DamagingVolume_libsFv
void RS2_DamagingVolume_libs::DV_PlayCough() {
    SCR2CPP_Context ctx(m_scr);
    OBJ* actor = SCR_MainActorGet_C(0);
    OBJ* p = OBJ_MDFGet_C(actor, 0x16, 0);
    if (p != 0) {
        SND_Play_C((SNK*)p, 0x20, actor, 0);
        DVV(float, 0x54) = TIME_Get_C();
    }
}

// DV_PlayBreath__23RS2_DamagingVolume_libsFv
void RS2_DamagingVolume_libs::DV_PlayBreath() {
    SCR2CPP_Context ctx(m_scr);
    OBJ* actor = SCR_MainActorGet_C(0);
    OBJ* p = OBJ_MDFGet_C(actor, 0x16, 0);
    if (p != 0) {
        SND_Play_C((SNK*)p, 0x22, actor, 0);
    }
}

// NONMATCHING: 99.2% loop counter/offset register assignment differs
// DV_OnPlayerEnterZone__23RS2_DamagingVolume_libsF6object
void RS2_DamagingVolume_libs::DV_OnPlayerEnterZone(object o) {
    SCR2CPP_Context ctx(m_scr);
    long off = 0;
    for (long i = 0; i < 3; i++) {
        off = i * 4;
        char* e = (char*)m_vars + off;
        if (*(long*)(e + 0x14) == 4) {
            RS2_Pawn_Player_libs* pl = (RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(
                (SCR*)OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0));
            pl->PawnPlr_SetZoneDamage(*(float*)(e + 0x2c));
            pl = (RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(
                (SCR*)OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0));
            pl->PawnPlr_SetInDamageZone(1);
            DV_PlayCough();
        }
    }
}

// DV_OnPlayerExitZone__23RS2_DamagingVolume_libsF6object
void RS2_DamagingVolume_libs::DV_OnPlayerExitZone(object o) {
    SCR2CPP_Context ctx(m_scr);
    long off = 0;
    for (long i = 0; i < 3; i++) {
        off = i * 4;
        char* e = (char*)m_vars + off;
        if (*(long*)(e + 0x14) == 4) {
            RS2_Pawn_Player_libs* pl = (RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(
                (SCR*)OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0));
            pl->PawnPlr_SetInDamageZone(0);
            DV_StopMinorCough();
            DV_PlayBreath();
        }
    }
}

// DV_IsInsideArea__23RS2_DamagingVolume_libsF6object
long RS2_DamagingVolume_libs::DV_IsInsideArea(object o) {
    SCR2CPP_Context ctx(m_scr);
    MTH_tt_Vector3 pos;
    OBJ_PosGet_C((OBJ*)o.m_handle, &pos);
    long r = ZDE_ZdePosOverlap_C((ZDE*)OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x13, 0), &pos);
    return r;
}

// NONMATCHING: 89.3% MainActor temp stored before the old-state load is scheduled differently
// DV_CheckPlayerInZone__23RS2_DamagingVolume_libsFv
void RS2_DamagingVolume_libs::DV_CheckPlayerInZone() {
    SCR2CPP_Context ctx(m_scr);
    long actor = (long)SCR_MainActorGet_C(0);
    long old = DVV(long, 0x48);
    if (old != DV_IsInsideArea(ObjFromHandle(actor))) {
        DVV(long, 0x48) = (old == 0);
        if (DVV(long, 0x48) != 0) {
            DV_OnPlayerEnterZone(ObjFromHandle(actor));
        } else {
            DV_OnPlayerExitZone(ObjFromHandle(actor));
        }
    }
}

// DV_Activate__23RS2_DamagingVolume_libsFv
void RS2_DamagingVolume_libs::DV_Activate() {
    SCR2CPP_Context ctx(m_scr);
    DVV(long, 0x0) = 1;
}

// DV_Deactivate__23RS2_DamagingVolume_libsFv
void RS2_DamagingVolume_libs::DV_Deactivate() {
    SCR2CPP_Context ctx(m_scr);
    DVV(long, 0x0) = 0;
}

// NONMATCHING: 56.6% S_DamageContext stack layout (frame 0x140) and register copy not reproduced
// DV_DealDamage__23RS2_DamagingVolume_libsFlP3MDF
void RS2_DamagingVolume_libs::DV_DealDamage(long a, MDF* m) {
    SCR2CPP_Context ctx(m_scr);
    S_DamageContext s;
    *(long*)&s = 0;
    Damage_LIB* dl = (Damage_LIB*)this;
    dl->Actor_DamageContext_Reset(s);
    *(long*)&s = SCR_ObjMe_C();
    long kind = *(long*)((char*)m_vars + a * 4 + 0x14);
    if (kind == 0) {
        *(long*)((char*)&s + 0x8) = 9;
        *(long*)((char*)&s + 0x18) = 2;
    } else if (kind == 2) {
        *(long*)((char*)&s + 0x8) = 4;
        *(long*)((char*)&s + 0x18) = 4;
    } else if (kind == 3) {
        *(long*)((char*)&s + 0x8) = 4;
        *(long*)((char*)&s + 0x18) = 4;
    } else if (kind == 4) {
        if (SCR_IsModel_C((SCR*)m, lbl_1_bss_648)) {
            if (((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)m))->PawnPlr_IsCombatModeActive() == 0) {
                if (DVV(long, 0x5c) != 0) {
                    DV_StopMinorCough();
                    DVV(long, 0x5c) = 0;
                }
                DV_PlayMinorCough();
            } else {
                if (DVV(long, 0x5c) == 0) {
                    DV_StopMinorCough();
                    DVV(long, 0x5c) = 1;
                }
                DV_PlayMinorCough();
            }
        }
        return;
    }
    float f;
    if (*(long*)((char*)m_vars + a * 4 + 0x20) == 0) {
        f = (1.0f - DVV(float, 0x44)) * *(float*)((char*)m_vars + a * 4 + 0x2c);
    } else {
        f = *(float*)((char*)m_vars + a * 4 + 0x2c);
        DV_Deactivate();
    }
    *(float*)((char*)&s + 0x38) = f;
    ((SCR2CPP_BaseModel*)SCR_go_GetNativeObject((SCR*)m))->Cast_Damage_LIB()->Actor_TakeDamage(s);
}

// NONMATCHING: 95.7% stack frame size / array placement differs (target frame 0x130)
// DV_CheckCollisions__23RS2_DamagingVolume_libsFv
void RS2_DamagingVolume_libs::DV_CheckCollisions() {
    unsigned long* K = (unsigned long*)&lbl_1_bss_640;
    SCR2CPP_Context ctx(m_scr);
    object A[10];
    object B[10];
    object C[10];
    long D[10];
    long E[10];
    long nD = 0;
    long nE = 0;
    DV_CheckPlayerInZone();
    long n = MTH_IntMin_C(ZDE_ZdeMdfGetAllOverlaps_C((ZDE*)DVV(long, 0x40), (OBJ**)A, 10, 1), 10);
    for (long i = 0; i < n; i++) {
        long r = OBJ_GetModifier(m_scr, ObjFromHandle((long)m_obj), A[i], K[1]);
        if (r != 0) {
            D[nD] = r;
            nD++;
        }
    }
    for (long j = 0; j < n; j++) {
        long r = OBJ_GetModifier(m_scr, ObjFromHandle((long)m_obj), A[j], K[0]);
        if (r != 0) {
            E[nE] = r;
            nE++;
        }
    }
    for (long i = 0; i < 3; i++) {
        char* e = (char*)m_vars + i * 4;
        if ((*(long*)(e + 8) & 1) != 0 && DVV(long, 0x48) != 0) {
            DV_DealDamage(i, (MDF*)OBJ_GetModifier(m_scr, ObjFromHandle((long)m_obj),
                                                   ObjFromHandle((long)SCR_MainActorGet_C(0)), K[2]));
        }
        if ((*(long*)(e + 8) & 2) != 0) {
            for (long k = 0; k < nD; k++) {
                DV_DealDamage(i, (MDF*)D[k]);
            }
        }
        if ((*(long*)(e + 8) & 4) != 0) {
            for (long k = 0; k < nE; k++) {
                DV_DealDamage(i, (MDF*)E[k]);
            }
        }
    }
}

// DamagingVolume_Functions_StaticInit__23RS2_DamagingVolume_libsFv
void RS2_DamagingVolume_libs::DamagingVolume_Functions_StaticInit() {
    unsigned long* t = (unsigned long*)&lbl_1_bss_640;
    t[2] = 0x10000136;
    t[1] = 0x100004cd;
    t[0] = 0x0830136f;
}

// TExec_DamanagingVolume_Activate__23RS2_DamagingVolume_libsFR13ViD_tt_Stock_
long RS2_DamagingVolume_libs::TExec_DamanagingVolume_Activate(ViD_tt_Stock_& s) {
    SCR2CPP_Context ctx(m_scr);
    DVV(long, 0x0) = 1;
    return 0;
}

// TExec_DamanagingVolume_Deactivate__23RS2_DamagingVolume_libsFR13ViD_tt_Stock_
long RS2_DamagingVolume_libs::TExec_DamanagingVolume_Deactivate(ViD_tt_Stock_& s) {
    SCR2CPP_Context ctx(m_scr);
    DVV(long, 0x0) = 0;
    return 0;
}

// TRIGGER_TExec_DamanagingVolume_Activate__23RS2_DamagingVolume_libsFPvR13ViD_tt_Stock_
long RS2_DamagingVolume_libs::TRIGGER_TExec_DamanagingVolume_Activate(void* self, ViD_tt_Stock_& s) {
    return ((RS2_DamagingVolume_libs*)self)->TExec_DamanagingVolume_Activate(s);
}

// TRIGGER_TExec_DamanagingVolume_Deactivate__23RS2_DamagingVolume_libsFPvR13ViD_tt_Stock_
long RS2_DamagingVolume_libs::TRIGGER_TExec_DamanagingVolume_Deactivate(void* self, ViD_tt_Stock_& s) {
    return ((RS2_DamagingVolume_libs*)self)->TExec_DamanagingVolume_Deactivate(s);
}

// __ct__23RS2_DamagingVolume_libsFP3SCR
RS2_DamagingVolume_libs::RS2_DamagingVolume_libs(SCR* scr) {
    Damage_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

// __dt__23RS2_DamagingVolume_libsFv
RS2_DamagingVolume_libs::~RS2_DamagingVolume_libs() {}

// StaticInit__23RS2_DamagingVolume_libsFv
void RS2_DamagingVolume_libs::StaticInit() {
    DamagingVolume_Functions_StaticInit();
    DamagingVolume_Public_StaticInit();
    DamagingVolume_Callbacks_StaticInit();
}

// Init__23RS2_DamagingVolume_libsFP3SCR
void RS2_DamagingVolume_libs::Init(SCR* scr) {
    m_fnInit = (void*)DamagingVolume_Functions_Init(scr);
    m_pubInit = (void*)DamagingVolume_Public_Init(scr);
    m_cbInit = (void*)DamagingVolume_Callbacks_Init(scr);
}

// DamagingVolume_Functions_Init__23RS2_DamagingVolume_libsFP3SCR
long RS2_DamagingVolume_libs::DamagingVolume_Functions_Init(SCR* scr) {
    return 0;
}

// DamagingVolume_Public_StaticInit__23RS2_DamagingVolume_libsFv
void RS2_DamagingVolume_libs::DamagingVolume_Public_StaticInit() {
}

// DamagingVolume_Public_Init__23RS2_DamagingVolume_libsFP3SCR
long RS2_DamagingVolume_libs::DamagingVolume_Public_Init(SCR* scr) {
    return 0;
}

// DamagingVolume_Callbacks_StaticInit__23RS2_DamagingVolume_libsFv
void RS2_DamagingVolume_libs::DamagingVolume_Callbacks_StaticInit() {
}

// DamagingVolume_Callbacks_Init__23RS2_DamagingVolume_libsFP3SCR
long RS2_DamagingVolume_libs::DamagingVolume_Callbacks_Init(SCR* scr) {
    return 0;
}
