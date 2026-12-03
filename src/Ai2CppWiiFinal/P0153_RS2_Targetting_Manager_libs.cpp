#include "ai2cpp/interfaces.h"

struct MDF;
struct ViD_tt_Stock_;
struct MTH_tt_Matrix44 { char pad[0x40]; };
struct MTH_tt_Vector3;

// external engine functions (declared locally)
MDF* OBJ_MDFGet_C(OBJ* o, long a, long b);
void* SCR_go_GetUniverseInit();
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
unsigned long LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);
unsigned long SCR_ObjRefResolve_C(unsigned long h);
float SlowMotion_GetRealDT(SCR* scr, object o);
void SCR_AddFilter_C(long a, long b, long c, long d, long e);
void MTH_VecSetNorm_C(MTH_tt_Vector3* v, float f);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void* RAY_CastWorld_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b, long c);
OBJ* OBJ_HieGetFather_C(OBJ* o);
void vAvgInit(SCR* scr, object o, MTH_tt_Matrix44& m, vector v);
long OBJ_ObjRefGet_C(OBJ* o);
long OBJ_GetModifier(SCR* scr, object a, object b, unsigned long c);
void Debug_Assert(SCR* scr, object o, long v, char* msg);
void* SCR_go_GetNativeObject(SCR* scr);
MDF* MDF_OwnerGet_C(MDF* m);

struct RS2_EnemyManager_libs { long IsFightingInProgress(); };
struct Geea_Manager_libs { long IsFightingInProgress(); };
struct RS2_Pawn_Player_libs {
    object GetGeeaManager();
    vector GetOldPos();
    vector GetCurPos();
};
long OBJ_IsApply_C(OBJ* o);
long SCR_IsModel_C(SCR* scr, unsigned long h);
float OBJ_Dist_C(OBJ* a, OBJ* b);
float MTH_VecNorm_C(MTH_tt_Vector3* v);
float MTH_FloatMax_C(float a, float b);
long MTH_FloatNullToler_C(float a, float b);
vector vAvgUpdate(SCR* scr, object o, MTH_tt_Matrix44& m, vector a, vector b, float f);
struct RS2_PlayerController_libs {
    object PC_GetPawnObj();
    void* PC_GetCamera();
};

// object built straight from a handle (no extra copies)
struct ObjFromHandle : object { ObjFromHandle(void* h) { m_handle = h; } };

class sRegisteredTarget {
public:
    unsigned long w0;       // 0x0
    unsigned long handle;   // 0x4
    unsigned long w8;       // 0x8
    unsigned long flags;    // 0xC
    unsigned long w10;      // 0x10
    unsigned long w14;      // 0x14
    unsigned long w18;      // 0x18
    sRegisteredTarget& operator=(const sRegisteredTarget& o);
};

class RS2_Targetting_Manager_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    char m_pad14[0x10];   // unknown members up to 0x24
    RS2_Targetting_Manager_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Targetting_Manager_libs();
    virtual MDF* TgtMgr_GetOwner();
    static void TargetMgr_Public_StaticInit();
    long TargetMgr_Public_Init(SCR* scr);
    long TgtMgr_LastInit(ViD_tt_Stock_& stk);
    void TgtMgr_SetOwner(MDF* owner);
    long TgtMgr_IsServiceValid(long svc);
    void TgtMgr_AddTarget(object o, long flags);
    void TgtMgr_RemoveTarget(object o);
    void TgtMgr_ResetBrowsingMode();
    void TgtMgr_FilterTargets();
    long TgtMgr_IsTargetActive(object o);
    long TgtMgr_IsTargetInTargettingRange(object o);
    long TgtMgr_IsTargetDead(object o);
    long TgtMgr_IsTargetVisible(object o);
    long TgtMgr_IsTargetInLockingRange(object o);
    object TgtMgr_GetMostFocusedTarget();
    object TgtMgr_UpdatePointing(vector v);
    void TgtMgr_UpdateLock();
    void TgtMgr_Update(vector v);
    void TgtMgr_RemoveTargetByIndex(long idx);
    long TgtMgr_IsTargetRegistered(object o, long flags);
    object TgtMgr_GetPointedTarget();
    object TgtMgr_GetPrelockTarget();
    object TgtMgr_GetPointedObject();
    long TgtMgr_IsShootAssisted();
    vector TgtMgr_GetShootAssistedPointer();
    float TgtMgr_GetPointingZonePenetretationFactor();
    float TgtMgr_GetShootAssistCircleRadius();
    static long TRIGGER_TgtMgr_LastInit(void* self, ViD_tt_Stock_& stk);
    static void TargetMgr_Functions_StaticInit();
    long TargetMgr_Functions_Init(SCR* scr);
};

// Static block lbl_1_bss_558 (words at 0x0..0x20) and single-word statics
static unsigned long lbl_1_bss_558[9];
static unsigned long lbl_1_bss_564;
static unsigned long lbl_1_bss_580[6];
static unsigned long lbl_1_bss_568;
static const char sb6110[] = "Trying to add a NULL target\000Trying to register a target without a valid service request\000Target Manager is not allowed to register something that isn't an Actor\000Max targets registered\000\000";
static const char sb61C8[] = "Trying to remove a NULL target\000\000Trying to remove at an invalid i";
static const char sb61E8[] = "Trying to remove at an invalid index";

#define TGT_ENTRIES(p) ((sRegisteredTarget*)((char*)(p)->m_initVars + 0x74))
#define TGT_COUNT(p) (*(long*)((char*)(p)->m_initVars + 0x3bc))
#define TGT_OBJ(p, off) (*(object*)((char*)(p)->m_initVars + (off)))
#define TGT_WORD(p, off) (*(unsigned long*)((char*)(p)->m_initVars + (off)))
#define TGT_F(p, off) (*(float*)((char*)(p)->m_initVars + (off)))

void RS2_Targetting_Manager_libs::TargetMgr_Public_StaticInit() {}

long RS2_Targetting_Manager_libs::TargetMgr_Public_Init(SCR* scr) { return 0; }

// TgtMgr_LastInit__27RS2_Targetting_Manager_libsFR13ViD_tt_Stock_
long RS2_Targetting_Manager_libs::TgtMgr_LastInit(ViD_tt_Stock_& stk) {
    unsigned long* b = lbl_1_bss_558;
    vector sight;
    SCR2CPP_Context ctx(m_scr);
    MDF* mdf = OBJ_MDFGet_C((OBJ*)b[1], 0, 0);
    *(MDF**)((char*)SCR_go_GetUniverseInit() + 0x13ea4) = mdf;
    *(void**)((char*)m_initVars + 0x18) = *(void**)((char*)SCR_go_GetUniverseInit() + 0x13e70);
    *(unsigned long*)((char*)m_initVars + 0x20) = b[2];
    *(unsigned long*)((char*)m_initVars + 0x24) = b[6];
    OBJ_SightGet_C((OBJ*)*(void**)((char*)m_initVars + 0x24), &sight);
    vAvgInit(m_scr, ObjFromHandle(m_obj), *(MTH_tt_Matrix44*)((char*)m_initVars + 0x28), sight);
    return 0;
}

// TgtMgr_GetOwner__27RS2_Targetting_Manager_libsFv
MDF* RS2_Targetting_Manager_libs::TgtMgr_GetOwner() {
    SCR2CPP_Context ctx(m_scr);
    return *(MDF**)((char*)m_initVars + 0x18);
}

// TgtMgr_SetOwner__27RS2_Targetting_Manager_libsFP3MDF
void RS2_Targetting_Manager_libs::TgtMgr_SetOwner(MDF* owner) {
    SCR2CPP_Context ctx(m_scr);
    *(MDF**)((char*)m_initVars + 0x18) = owner;
    object pawn = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x18)))->PC_GetPawnObj();
    *(object*)((char*)m_initVars + 0x20) = pawn;
    void* cam = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x18)))->PC_GetCamera();
    *(MDF**)((char*)m_initVars + 0x24) = MDF_OwnerGet_C((MDF*)cam);
    vector sight;
    OBJ_SightGet_C((OBJ*)*(void**)((char*)m_initVars + 0x24), &sight);
    vAvgInit(m_scr, ObjFromHandle(m_obj), *(MTH_tt_Matrix44*)((char*)m_initVars + 0x28), sight);
}

// TgtMgr_IsServiceValid__27RS2_Targetting_Manager_libsFl
long RS2_Targetting_Manager_libs::TgtMgr_IsServiceValid(long svc) {
    SCR2CPP_Context ctx(m_scr);
    long r = 0;
    if ((svc & 1) != 0 || (svc & 2) != 0) r = 1;
    return r;
}

// TgtMgr_AddTarget__27RS2_Targetting_Manager_libsF6objectl
void RS2_Targetting_Manager_libs::TgtMgr_AddTarget(object o, long flags) {
    char* base = (char*)sb6110;
    SCR2CPP_Context ctx(m_scr);
    if (o.m_handle == 0) {
        Debug_Assert(m_scr, ObjFromHandle(m_obj), 0, base);
        return;
    }
    if (!TgtMgr_IsServiceValid(flags)) {
        Debug_Assert(m_scr, ObjFromHandle(m_obj), 0, base + 0x1c);
        return;
    }
    if (OBJ_GetModifier(m_scr, ObjFromHandle(m_obj), o, lbl_1_bss_568) == 0) {
        Debug_Assert(m_scr, ObjFromHandle(m_obj), 0, base + 0x58);
        return;
    }
    long n = TGT_COUNT(this);
    for (long i = 0; i < n; i++) {
        sRegisteredTarget* e = &TGT_ENTRIES(this)[i];
        if (e->handle == (unsigned long)o.m_handle) {
            e->flags = flags;
            return;
        }
    }
    if (n == 0x1e) {
        Debug_Assert(m_scr, ObjFromHandle(m_obj), 0, base + 0xa0);
        return;
    }
    TGT_ENTRIES(this)[n].handle = (unsigned long)o.m_handle;
    TGT_ENTRIES(this)[TGT_COUNT(this)].w0 = OBJ_ObjRefGet_C((OBJ*)o.m_handle);
    TGT_ENTRIES(this)[TGT_COUNT(this)].w8 = OBJ_GetModifier(m_scr, ObjFromHandle(m_obj), o, lbl_1_bss_564);
    TGT_ENTRIES(this)[TGT_COUNT(this)].flags = flags;
    TGT_ENTRIES(this)[TGT_COUNT(this)].w18 = 0;
    TGT_COUNT(this) = TGT_COUNT(this) + 1;
}

// TgtMgr_RemoveTarget__27RS2_Targetting_Manager_libsF6object
void RS2_Targetting_Manager_libs::TgtMgr_RemoveTarget(object o) {
    SCR2CPP_Context ctx(m_scr);
    Debug_Assert(m_scr, ObjFromHandle(m_obj), o.m_handle != 0, (char*)sb61C8);
    long idx = -1;
    long n = TGT_COUNT(this);
    for (long i = 0; i < n; i++) {
        if (TGT_ENTRIES(this)[i].handle == (unsigned long)o.m_handle) {
            idx = i;
            break;
        }
    }
    if (idx != -1) {
        TGT_ENTRIES(this)[idx] = TGT_ENTRIES(this)[TGT_COUNT(this) - 1];
        TGT_COUNT(this) = TGT_COUNT(this) - 1;
    }
    if (TGT_WORD(this, 0x3d4) == (unsigned long)o.m_handle) TGT_WORD(this, 0x3d4) = 0;
    if (TGT_WORD(this, 0x3d8) == (unsigned long)o.m_handle) TGT_WORD(this, 0x3d8) = 0;
    if (TGT_WORD(this, 0x3dc) == (unsigned long)o.m_handle) TGT_WORD(this, 0x3dc) = 0;
}

// TgtMgr_RemoveTargetByIndex__27RS2_Targetting_Manager_libsFl
void RS2_Targetting_Manager_libs::TgtMgr_RemoveTargetByIndex(long idx) {
    SCR2CPP_Context ctx(m_scr);
    long ok = 0;
    if (idx >= 0 && idx < TGT_COUNT(this)) ok = 1;
    Debug_Assert(m_scr, ObjFromHandle(m_obj), ok, (char*)sb61E8);
    TGT_ENTRIES(this)[idx] = TGT_ENTRIES(this)[TGT_COUNT(this) - 1];
    TGT_COUNT(this) = TGT_COUNT(this) - 1;
}

// TgtMgr_IsTargetRegistered__27RS2_Targetting_Manager_libsF6objectl
long RS2_Targetting_Manager_libs::TgtMgr_IsTargetRegistered(object o, long flags) {
    SCR2CPP_Context ctx(m_scr);
    long n = TGT_COUNT(this);
    for (long i = 0; i < n; i++) {
        if (TGT_ENTRIES(this)[i].handle == (unsigned long)o.m_handle && (TGT_ENTRIES(this)[i].flags & flags)) {
            return 1;
        }
    }
    return 0;
}

// TgtMgr_GetPointedTarget__27RS2_Targetting_Manager_libsFv
object RS2_Targetting_Manager_libs::TgtMgr_GetPointedTarget() {
    SCR2CPP_Context ctx(m_scr);
    return *(object*)((char*)m_initVars + 0x3d0);
}

// TgtMgr_GetPrelockTarget__27RS2_Targetting_Manager_libsFv
object RS2_Targetting_Manager_libs::TgtMgr_GetPrelockTarget() {
    SCR2CPP_Context ctx(m_scr);
    return *(object*)((char*)m_initVars + 0x3d8);
}

// TgtMgr_GetPointedObject__27RS2_Targetting_Manager_libsFv
object RS2_Targetting_Manager_libs::TgtMgr_GetPointedObject() {
    SCR2CPP_Context ctx(m_scr);
    return *(object*)((char*)m_initVars + 0x3f8);
}

// TgtMgr_IsShootAssisted__27RS2_Targetting_Manager_libsFv
long RS2_Targetting_Manager_libs::TgtMgr_IsShootAssisted() {
    SCR2CPP_Context ctx(m_scr);
    return TGT_WORD(this, 0x3e8);
}

// TgtMgr_GetShootAssistedPointer__27RS2_Targetting_Manager_libsFv
vector RS2_Targetting_Manager_libs::TgtMgr_GetShootAssistedPointer() {
    SCR2CPP_Context ctx(m_scr);
    return *(vector*)((char*)m_initVars + 0x3ec);
}

// TgtMgr_GetPointingZonePenetretationFactor__27RS2_Targetting_Manager_libsFv
float RS2_Targetting_Manager_libs::TgtMgr_GetPointingZonePenetretationFactor() {
    SCR2CPP_Context ctx(m_scr);
    return *(float*)((char*)m_initVars + 0x1c);
}

// TgtMgr_GetShootAssistCircleRadius__27RS2_Targetting_Manager_libsFv
float RS2_Targetting_Manager_libs::TgtMgr_GetShootAssistCircleRadius() {
    SCR2CPP_Context ctx(m_scr);
    return *(float*)((char*)m_vars + 0xc);
}

// TRIGGER_TgtMgr_LastInit__27RS2_Targetting_Manager_libsFPvR13ViD_tt_Stock_
long RS2_Targetting_Manager_libs::TRIGGER_TgtMgr_LastInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Targetting_Manager_libs*)self)->TgtMgr_LastInit(stk);
}

// TargetMgr_Functions_StaticInit__27RS2_Targetting_Manager_libsFv
void RS2_Targetting_Manager_libs::TargetMgr_Functions_StaticInit() {
    unsigned long* p = lbl_1_bss_558;
    p[8] = 0x7e305fea;
    p[7] = 0x0b30c878;
    p[6] = LOA_pt_KeySearchRealAddress(0x1000014e, 0);
    p[5] = 0xa930001a;
    p[4] = 0x073001d0;
    p[3] = 0x100004cd;
    p[2] = LOA_pt_KeySearchRealAddress(0x0830030c, 0);
    p[1] = LOA_pt_KeySearchRealAddress(0x100004e7, 0);
    p[0] = 0x0e304b09;
}

// TargetMgr_Functions_Init__27RS2_Targetting_Manager_libsFP3SCR
long RS2_Targetting_Manager_libs::TargetMgr_Functions_Init(SCR* scr) { return 0; }

// TgtMgr_Update__27RS2_Targetting_Manager_libsF6vector
void RS2_Targetting_Manager_libs::TgtMgr_Update(vector v) {
    vector sight;
    vector pos;
    SCR2CPP_Context ctx(m_scr);
    TgtMgr_FilterTargets();
    if (TGT_F(this, 0x3fc) > 0.0f) {
        float dt = SlowMotion_GetRealDT(m_scr, ObjFromHandle(m_obj));
        TGT_F(this, 0x3fc) = TGT_F(this, 0x3fc) - dt;
        if (TGT_F(this, 0x3fc) < 0.0f) {
            TGT_F(this, 0x3fc) = 0.0f;
            TgtMgr_ResetBrowsingMode();
        }
    }
    object pt = TgtMgr_UpdatePointing(v);
    if (pt.m_handle != 0) {
        TGT_OBJ(this, 0x3d0) = pt;
        TGT_F(this, 0x3e4) = 0.2f;
    } else {
        if (TGT_F(this, 0x3e4) > 0.0f) {
            float dt = SlowMotion_GetRealDT(m_scr, ObjFromHandle(m_obj));
            TGT_F(this, 0x3e4) = TGT_F(this, 0x3e4) - dt;
        } else {
            TGT_OBJ(this, 0x3d0) = pt;
        }
    }
    if (TGT_WORD(this, 0x3dc) != 0) {
        TGT_WORD(this, 0x3d8) = TGT_WORD(this, 0x3dc);
    } else {
        object mf = TgtMgr_GetMostFocusedTarget();
        TGT_WORD(this, 0x3d8) = (unsigned long)mf.m_handle;
    }
    TgtMgr_UpdateLock();
    SCR_AddFilter_C(0x10001, 0x14, 0, 0, 0);
    SCR_AddFilter_C(0x90001, 0x17, 0, 0, 0);
    OBJ* p30 = (OBJ*)MDF_OwnerGet_C((MDF*)((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x18)))->PC_GetCamera());
    OBJ_SightGet_C(p30, &sight);
    MTH_VecSetNorm_C(&sight, 10.0f);
    TGT_WORD(this, 0x3e0) = 0;
    OBJ_PosGet_C(p30, &pos);
    void* hit = RAY_CastWorld_C(&pos, &sight, 0);
    if (hit != 0) {
        OBJ* r30 = (OBJ*)MDF_OwnerGet_C((MDF*)hit);
        OBJ* f = OBJ_HieGetFather_C((OBJ*)r30);
        while (f != 0) {
            r30 = f;
            f = OBJ_HieGetFather_C(f);
        }
        TGT_WORD(this, 0x3e0) = (unsigned long)r30;
    }
}

// TgtMgr_FilterTargets__27RS2_Targetting_Manager_libsFv
void RS2_Targetting_Manager_libs::TgtMgr_FilterTargets() {
    unsigned long* L = lbl_1_bss_580;
    SCR2CPP_Context ctx(m_scr);
    long r28 = 0;
    long r27 = 1;
    long fight = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->IsFightingInProgress();
    long r26 = fight;
    object gm = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->GetGeeaManager();
    if (gm.m_handle != 0) {
        long f = r26;
        r26 = 0;
        if (f == 0) {
            MDF* m = OBJ_MDFGet_C((OBJ*)gm.m_handle, 0, 0);
            if (((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)m))->IsFightingInProgress() == 0) goto keep;
        }
        r26 = 1;
    keep:;
    }
    vector one(1.0f, 1.0f, 1.0f);
    vector sight;
    OBJ_SightGet_C((OBJ*)*(void**)((char*)m_initVars + 0x24), &sight);
    float dt = SlowMotion_GetRealDT(m_scr, ObjFromHandle(m_obj));
    *(vector*)((char*)m_initVars + 0x68) = vAvgUpdate(m_scr, ObjFromHandle(m_obj), *(MTH_tt_Matrix44*)((char*)m_initVars + 0x28), sight, one, dt);
    for (long i = 0; i < TGT_COUNT(this); i++) {
        sRegisteredTarget* e = &TGT_ENTRIES(this)[i];
        unsigned long h = SCR_ObjRefResolve_C(e->w0);
        if (h == 0) {
            TgtMgr_RemoveTargetByIndex(i);
            i--;
            continue;
        }
        if (!OBJ_IsApply_C((OBJ*)h)) {
            if (OBJ_GetModifier(m_scr, ObjFromHandle(m_obj), ObjFromHandle((void*)h), L[5]) == 0) {
                TgtMgr_RemoveTargetByIndex(i);
                i--;
                continue;
            }
        }
        long r24 = 0;
        long r20 = 0;
        long r19 = 0;
        if (TgtMgr_IsTargetActive(ObjFromHandle((void*)h))) {
            if (TgtMgr_IsTargetInTargettingRange(ObjFromHandle((void*)h))) r19 = 1;
        }
        if (r19) {
            if (!TgtMgr_IsTargetDead(ObjFromHandle((void*)h))) r20 = 1;
        }
        if (r20) {
            if (TgtMgr_IsTargetVisible(ObjFromHandle((void*)h))) r24 = 1;
        }
        e->w10 = r24;
        r19 = 0;
        r20 = 0;
        r24 = 0;
        if (TgtMgr_IsTargetActive(ObjFromHandle((void*)h))) {
            if (TgtMgr_IsTargetInLockingRange(ObjFromHandle((void*)h))) r24 = 1;
        }
        if (r24) {
            if (!TgtMgr_IsTargetDead(ObjFromHandle((void*)h))) r20 = 1;
        }
        if (r20) {
            if (TgtMgr_IsTargetVisible(ObjFromHandle((void*)h))) r19 = 1;
        }
        e->w14 = r19;
        MDF* mdf = OBJ_MDFGet_C((OBJ*)h, 0, 0);
        if ((e->flags & 2) != 0 && e->w14 != 0) {
            bool skip = false;
            if (r26 != 0) {
                if (e->w8 == 0 && !SCR_IsModel_C((SCR*)mdf, L[3])) {
                    if (!SCR_IsModel_C((SCR*)mdf, L[0])) skip = true;
                }
            }
            if (!skip && e->w18 == 0) r27 = 0;
        }
        if (e->handle == TGT_WORD(this, 0x3d4)) {
            if (SCR_IsModel_C((SCR*)mdf, L[4]) || SCR_IsModel_C((SCR*)mdf, L[3]) ||
                SCR_IsModel_C((SCR*)mdf, L[0]) || SCR_IsModel_C((SCR*)mdf, L[5])) {
                r28 = 1;
            } else {
                vector pos1;
                vector oldpos;
                vector d1;
                vector pos2;
                vector cur;
                vector d2;
                OBJ_PosGet_C((OBJ*)h, &pos1);
                oldpos = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->GetOldPos();
                d1 = pos1 - oldpos;
                float f29 = MTH_VecNorm_C(&d1);
                OBJ_PosGet_C((OBJ*)h, &pos2);
                cur = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->GetCurPos();
                d2 = pos2 - cur;
                float f30 = MTH_VecNorm_C(&d2);
                float f31 = OBJ_Dist_C((OBJ*)*(void**)((char*)m_initVars + 0x20), (OBJ*)h);
                void* nat = SCR_go_GetNativeObject((SCR*)mdf);
                float vc = ((float (*)(void*))(*(void**)((char*)*(void**)((char*)nat + 4) + 0x6c)))(nat);
                if (MTH_FloatMax_C(vc, 2.7f) > f31) {
                    r28 = 1;
                } else if (MTH_FloatNullToler_C(f29 - f30, 0.05f) != 0) {
                    r28 = 1;
                } else if (f29 < f30) {
                    r28 = 1;
                }
            }
        }
    }
    if (r28 == 0) {
        TGT_WORD(this, 0x3d4) = 0;
    }
    if (r27 != 0) {
        TgtMgr_ResetBrowsingMode();
    }
}

// TgtMgr_ResetBrowsingMode__27RS2_Targetting_Manager_libsFv
void RS2_Targetting_Manager_libs::TgtMgr_ResetBrowsingMode() {
    SCR2CPP_Context ctx(m_scr);
    long n = TGT_COUNT(this);
    for (long i = 0; i < n; i++) {
        if (SCR_ObjRefResolve_C(TGT_ENTRIES(this)[i].w0) != TGT_WORD(this, 0x3d4)) {
            TGT_ENTRIES(this)[i].w18 = 0;
        }
    }
}
