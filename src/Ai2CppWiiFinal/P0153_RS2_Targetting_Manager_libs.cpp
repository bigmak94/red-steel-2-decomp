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

struct RS2_EnemyManager_libs { long EnemyManager_IsFightingInProgress(); long EnemyManager_IsTargetToParry(object o); };
struct Geea_Manager_libs { long GeeaManager_IsFightingInProgress(); long GeeaManager_IsTargetToParry(object o); };
struct GEEA_Mover_libs { long GEEA_Mover_IsExtraPriority(); long GEEA_Mover_IsAttacking(); };
struct MTH_tt_Curve;
float MTH_FloatCurve_C(MTH_tt_Curve* c, float f);
float MTH_VecDotProduct_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
float MTH_FloatAbs_C(float f);
float TIME_Get_C();
void MTH_VecNormalize_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
#define VFN(obj, off) (*(void**)(*(char**)((char*)(obj) + 4) + (off)))
struct RS2_Pawn_Player_libs {
    object PawnPlr_GetGeeaManager();
    vector PawnPlr_GetOldPos();
    vector PawnPlr_GetCurPos();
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
    long PC_Get3CMode();
    vector PC_ComputePointedDirection(vector v);
};
void CAM_View3Dto2D_C(long a, MTH_tt_Vector3* b, MTH_tt_Vector3* c);
float MTH_VecDistance_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
float MTH_FloatMin_C(float a, float b);
float K3D_HeightGet_C();
float K3D_WidthGet_C();
long VIS_BVView3Dto2DRect_C(VIS* vis, long a, MTH_tt_Vector3* b, MTH_tt_Vector3* c);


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
    object TgtMgr_GetFFAutoAndPaintTarget(vector v, object a1, object a2, object a3, object a4, object a5, object a6, object a7, object a8, object a9, float radius);
    long TgtMgr_GetFFAutoTargets(long a, long b, object& o1, object& o2, object& o3, object& o4, object& o5, object& o6, object& o7, object& o8, object& o9, float radius);
    object TgtMgr_GetFFPaintingTarget(vector v, object a1, object a2, object a3, object a4, object a5, object a6, object a7, object a8, object a9);
    void TgtMgr_ComputeShootAssistedPointer(vector v);
    long TgtMgr_IsTargetActive(object o);
    long TgtMgr_IsTargetInTargettingRange(object o);
    long TgtMgr_IsTargetDead(object o);
    long TgtMgr_IsTargetVisible(object o);
    long TgtMgr_IsTargetInLockingRange(object o);
    long TgtMgr_IsTargetInFrustrum(object o);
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
static const char lbl_1_rodata_61C8[] = "Trying to remove a NULL target\000\000Trying to remove at an invalid i";
static const char lbl_1_rodata_61E8[] = "Trying to remove at an invalid index";

#define TGT_ENTRIES(p) ((sRegisteredTarget*)((char*)(p)->m_initVars + 0x74))
#define TGT_COUNT(p) (*(long*)((char*)(p)->m_initVars + 0x3bc))
#define TGT_OBJ(p, off) (*(object*)((char*)(p)->m_initVars + (off)))
#define TGT_WORD(p, off) (*(unsigned long*)((char*)(p)->m_initVars + (off)))
#define TGT_F(p, off) (*(float*)((char*)(p)->m_initVars + (off)))

// TargetMgr_Public_StaticInit__27RS2_Targetting_Manager_libsFv
void RS2_Targetting_Manager_libs::TargetMgr_Public_StaticInit() {}

// TargetMgr_Public_Init__27RS2_Targetting_Manager_libsFP3SCR
long RS2_Targetting_Manager_libs::TargetMgr_Public_Init(SCR* scr) { return 0; }

// TgtMgr_LastInit__27RS2_Targetting_Manager_libsFR13ViD_tt_Stock_
// NONMATCHING: 89.7% static block base and register order differ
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
inline vector SightOfTgt(OBJ* o) { vector r; OBJ_SightGet_C(o, (MTH_tt_Vector3*)&r); return r; }

void RS2_Targetting_Manager_libs::TgtMgr_SetOwner(MDF* owner) {
    SCR2CPP_Context ctx(m_scr);
    *(MDF**)((char*)m_initVars + 0x18) = owner;
    object pawn = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x18)))->PC_GetPawnObj();
    *(object*)((char*)m_initVars + 0x20) = pawn;
    void* cam = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x18)))->PC_GetCamera();
    *(MDF**)((char*)m_initVars + 0x24) = MDF_OwnerGet_C((MDF*)cam);
    vAvgInit(m_scr, ObjFromHandle(m_obj), *(MTH_tt_Matrix44*)((char*)m_initVars + 0x28), SightOfTgt((OBJ*)*(void**)((char*)m_initVars + 0x24)));
}

// TgtMgr_IsServiceValid__27RS2_Targetting_Manager_libsFl
long RS2_Targetting_Manager_libs::TgtMgr_IsServiceValid(long svc) {
    SCR2CPP_Context ctx(m_scr);
    long r = 0;
    if ((svc & 1) != 0 || (svc & 2) != 0) r = 1;
    return r;
}

// TgtMgr_AddTarget__27RS2_Targetting_Manager_libsF6objectl
// NONMATCHING: 97.9% register allocation of the entry pointers
void RS2_Targetting_Manager_libs::TgtMgr_AddTarget(const object o, long flags) {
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
// NONMATCHING: 98.4% argument evaluation order of the assert
void RS2_Targetting_Manager_libs::TgtMgr_RemoveTarget(const object o) {
    SCR2CPP_Context ctx(m_scr);
    Debug_Assert(m_scr, ObjFromHandle(m_obj), o.m_handle != 0, (char*)lbl_1_rodata_61C8);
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
    Debug_Assert(m_scr, ObjFromHandle(m_obj), ok, (char*)lbl_1_rodata_61E8);
    TGT_ENTRIES(this)[idx] = TGT_ENTRIES(this)[TGT_COUNT(this) - 1];
    TGT_COUNT(this) = TGT_COUNT(this) - 1;
}

// TgtMgr_IsTargetRegistered__27RS2_Targetting_Manager_libsF6objectl
// NONMATCHING: 99.0% loop codegen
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

// TgtMgr_GetMostFocusedTarget__27RS2_Targetting_Manager_libsFv
// NONMATCHING: 86.4% branch layout and temporaries differ
object RS2_Targetting_Manager_libs::TgtMgr_GetMostFocusedTarget() {
    object ret;
    SCR2CPP_Context ctx(m_scr);
    unsigned long* L = lbl_1_bss_558;
    MDF* owner = *(MDF**)((char*)m_initVars + 0x18);
    vector sightA;
    OBJ_SightGet_C((OBJ*)MDF_OwnerGet_C((MDF*)((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)owner))->PC_GetCamera()), &sightA);
    vector nrmA;
    MTH_VecNormalize_C(&sightA, &nrmA);
    vector posB;
    OBJ_PosGet_C((OBJ*)MDF_OwnerGet_C((MDF*)((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)owner))->PC_GetCamera()), &posB);
    vector posA;
    OBJ_PosGet_C((OBJ*)MDF_OwnerGet_C(owner), &posA);
    float bestF = -1.0f;
    long fight = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_IsFightingInProgress();
    long r28 = fight;
    object gm = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetGeeaManager();
    if (gm.m_handle != 0) {
        long r22 = 0;
        if (fight == 0) {
            MDF* m = OBJ_MDFGet_C((OBJ*)gm.m_handle, 0, 0);
            if (((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)m))->GeeaManager_IsFightingInProgress() != 0) r22 = 1;
        } else {
            r22 = 1;
        }
        r28 = r22;
    }
    ret.m_handle = 0;
    long i = 0;
    long off = 0;
    for (; i < TGT_COUNT(this); i++, off += 0x1c) {
        sRegisteredTarget* e = (sRegisteredTarget*)((char*)m_initVars + 0x74 + off);
        if ((e->flags & 2) == 0) continue;
        unsigned long h = e->handle;
        if (h == TGT_WORD(this, 0x3d4)) continue;
        if (e->w14 == 0) continue;
        MDF* m26 = OBJ_MDFGet_C((OBJ*)h, 0, 0);
        if (r28 != 0) {
            if (e->w8 == 0 && !SCR_IsModel_C((SCR*)m26, L[5])) {
                if (!SCR_IsModel_C((SCR*)m26, L[0])) continue;
            }
        } else {
            if (!TgtMgr_IsTargetInFrustrum(ObjFromHandle((void*)h))) continue;
        }
        long mod = OBJ_GetModifier(m_scr, ObjFromHandle(m_obj), ObjFromHandle((void*)h), L[4]);
        void* nat = SCR_go_GetNativeObject((SCR*)mod);
        vector dirA = ((vector (*)(void*))VFN(nat, 0x54))(nat);
        vector d78 = dirA - posB;
        vector n84;
        MTH_VecNormalize_C(&d78, &n84);
        vector v9c = n84;
        v9c.z = 0.0f;
        vector p54;
        OBJ_PosGet_C((OBJ*)h, &p54);
        vector d60 = posA - p54;
        float f22 = MTH_FloatAbs_C(MTH_VecNorm_C(&d60));
        float dot = MTH_VecDotProduct_C(&nrmA, &v9c);
        float f25 = MTH_FloatCurve_C((MTH_tt_Curve*)((char*)m_initVars + 0x408), dot);
        float c2 = MTH_FloatCurve_C((MTH_tt_Curve*)((char*)m_initVars + 0x404), f22);
        f25 = (c2 + f25) * 0.5f;
        if (e->w8 != 0) {
            if (((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_IsTargetToParry(ObjFromHandle((void*)h))) e->w18 = 0;
            bool done = false;
            if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)owner))->PC_Get3CMode() != 2) {
                if (((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_IsTargetToParry(ObjFromHandle((void*)h))) {
                    f25 = f25 + 4.0f;
                    done = true;
                }
            }
            if (!done) {
                void* nw = SCR_go_GetNativeObject((SCR*)e->w8);
                if (((long (*)(void*))VFN(nw, 0x50c))(nw) != 0) {
                    if (TgtMgr_IsTargetInFrustrum(ObjFromHandle((void*)h))) {
                        if (f22 < 5.0f) f25 = f25 + 2.0f;
                    }
                }
            }
        } else {
            if (SCR_IsModel_C((SCR*)m26, L[0])) {
                f25 = f25 + 2.0f;
            } else if (SCR_IsModel_C((SCR*)m26, L[5])) {
                if (((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)m26))->GEEA_Mover_IsExtraPriority()) {
                    f25 = f25 + 6.0f;
                } else {
                    MDF* gmd = OBJ_MDFGet_C((OBJ*)gm.m_handle, 0, 0);
                    if (((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)gmd))->GeeaManager_IsTargetToParry(ObjFromHandle((void*)h))) {
                        f25 = f25 + 4.0f;
                        e->w18 = 0;
                    } else {
                        if (((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)m26))->GEEA_Mover_IsAttacking()) f25 = f25 + 1.0f;
                    }
                }
            }
        }
        if (h == TGT_WORD(this, 0x3d0)) f25 = f25 + 1.0f;
        if (f25 > bestF) {
            if (e->w18 == 0) {
                bestF = f25;
                ret.m_handle = (void*)h;
            }
        }
    }
    if (ret.m_handle != 0) {
        long mod = OBJ_GetModifier(m_scr, ObjFromHandle(m_obj), ret, L[4]);
        void* nat = SCR_go_GetNativeObject((SCR*)mod);
        if (((long (*)(void*))VFN(nat, 0x98))(nat) != 0) {
            void* nat2 = SCR_go_GetNativeObject((SCR*)mod);
            float vf = ((float (*)(void*))VFN(nat2, 0x9c))(nat2);
            if (TIME_Get_C() - vf > 0.5f) {
                float tt = TIME_Get_C();
                void* nat3 = SCR_go_GetNativeObject((SCR*)mod);
                ((void (*)(void*, float))VFN(nat3, 0xa0))(nat3, tt);
                SCR_AddFilter_C(0x10001, 0x14, 0, 0, 0);
                SCR_AddFilter_C(0x90001, 0x17, 0, 0, 0);
                void* nat4 = SCR_go_GetNativeObject((SCR*)mod);
                vector p30 = ((vector (*)(void*))VFN(nat4, 0x54))(nat4);
                vector d3c = p30 - posB;
                vector v48(d3c.x * 1.25f, d3c.y * 1.25f, d3c.z * 1.25f);
                void* ray = RAY_CastWorld_C(&posB, &v48, 0);
                if (ray != 0) {
                    MDF* ow = MDF_OwnerGet_C((MDF*)ray);
                    if ((unsigned long)ow != (unsigned long)ret.m_handle) {
                        TGT_WORD(this, 0x3c4) = 0;
                        ret.m_handle = 0;
                    } else {
                        TGT_WORD(this, 0x3c4) = (unsigned long)ret.m_handle;
                    }
                } else {
                    TGT_WORD(this, 0x3c4) = (unsigned long)ret.m_handle;
                }
            } else {
                if (TGT_WORD(this, 0x3c4) != (unsigned long)ret.m_handle) ret.m_handle = 0;
            }
        }
    }
    return ret;
}

// TgtMgr_GetPointingZonePenetretationFactor__27RS2_Targetting_Manager_libsFv
float RS2_Targetting_Manager_libs::TgtMgr_GetPointingZonePenetretationFactor() {
    SCR2CPP_Context ctx(m_scr);
    return *(float*)((char*)m_initVars + 0x1c);
}

// TgtMgr_GetPointedObject__27RS2_Targetting_Manager_libsFv
object RS2_Targetting_Manager_libs::TgtMgr_GetPointedObject() {
    SCR2CPP_Context ctx(m_scr);
    return *(object*)((char*)m_initVars + 0x3f8);
}

// TgtMgr_ComputeShootAssistedPointer__27RS2_Targetting_Manager_libsF6vector
// NONMATCHING: 79.8% K3D rectangle scaling order differs
void RS2_Targetting_Manager_libs::TgtMgr_ComputeShootAssistedPointer(vector v) {
    SCR2CPP_Context ctx(m_scr);
    TGT_WORD(this, 0x3f8) = 0;
    TGT_WORD(this, 0x3e8) = 0;
    *(vector*)((char*)m_initVars + 0x3ec) = v;
    float bestD = 1000.0f;
    unsigned long bestH = 0;
    unsigned long bestMod = 0;
    long fight = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_IsFightingInProgress();
    long r25 = fight;
    object gm = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetGeeaManager();
    if (gm.m_handle != 0) {
        long r19 = 0;
        if (fight == 0) {
            MDF* m = OBJ_MDFGet_C((OBJ*)gm.m_handle, 0, 0);
            if (((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)m))->GeeaManager_IsFightingInProgress() != 0) r19 = 1;
        } else {
            r19 = 1;
        }
        r25 = r19;
    }
    vector pos114;
    vector sight108;
    OBJ_PosGet_C((OBJ*)*(void**)((char*)m_initVars + 0x24), &pos114);
    OBJ_SightGet_C((OBJ*)*(void**)((char*)m_initVars + 0x24), &sight108);
    SCR_AddFilter_C(0x10001, 0x14, 0, 0, 0);
    SCR_AddFilter_C(0x90001, 0x17, 0, 0, 0);
    vector dir = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x18)))->PC_ComputePointedDirection(v);
    MTH_VecSetNorm_C(&dir, *(float*)((char*)m_vars + 0x10));
    void* ray = RAY_CastWorld_C(&pos114, &dir, 0);
    if (ray != 0) {
        MDF* ow = MDF_OwnerGet_C((MDF*)ray);
        unsigned long r22 = (unsigned long)ow;
        unsigned long r27 = r22;
        TGT_WORD(this, 0x3f8) = r22;
        OBJ* f = OBJ_HieGetFather_C((OBJ*)ow);
        while (f != 0) {
            if (OBJ_GetModifier(m_scr, ObjFromHandle(m_obj), ObjFromHandle((void*)r27), lbl_1_bss_568) != 0) break;
            r27 = (unsigned long)f;
            f = OBJ_HieGetFather_C(f);
        }
        long m2 = OBJ_GetModifier(m_scr, ObjFromHandle(m_obj), ObjFromHandle((void*)r27), lbl_1_bss_568);
        if (m2 != 0) {
            TGT_WORD(this, 0x3e8) = 1;
            void* nat = SCR_go_GetNativeObject((SCR*)m2);
            object t14 = ((object (*)(void*))VFN(nat, 0x8c))(nat);
            if (r22 == (unsigned long)t14.m_handle) {
                vector p90;
                OBJ_PosGet_C((OBJ*)r22, &p90);
                vector o9c;
                CAM_View3Dto2D_C(0, &p90, &o9c);
                *(vector*)((char*)m_initVars + 0x3ec) = o9c;
                return;
            }
        }
    }
    float f30 = 0.0f;
    float f31 = 0.5f;
    long i = 0;
    long off = 0;
    for (; i < TGT_COUNT(this); i++, off += 0x1c) {
        sRegisteredTarget* e = (sRegisteredTarget*)((char*)m_initVars + 0x74 + off);
        if ((e->flags & 1) == 0) continue;
        if (e->w8 == 0) continue;
        unsigned long h = e->handle;
        long mod = OBJ_GetModifier(m_scr, ObjFromHandle(m_obj), ObjFromHandle((void*)h), lbl_1_bss_568);
        if (r25 != 0) {
            void* nm = SCR_go_GetNativeObject((SCR*)mod);
            if (((long (*)(void*))VFN(nm, 0x90))(nm) == 0) continue;
        }
        vector p84;
        OBJ_PosGet_C((OBJ*)h, &p84);
        float f28 = MTH_VecDistance_C(&p84, &pos114);
        void* nm2 = SCR_go_GetNativeObject((SCR*)mod);
        if (f28 > ((float (*)(void*))VFN(nm2, 0x94))(nm2)) continue;
        void* nm3 = SCR_go_GetNativeObject((SCR*)mod);
        vector p6c = ((vector (*)(void*))VFN(nm3, 0x54))(nm3);
        vector d78 = p6c - pos114;
        vector n0f0;
        MTH_VecNormalize_C(&d78, &n0f0);
        float dot = MTH_VecDotProduct_C(&sight108, &n0f0);
        if (!(dot > f30)) continue;
        void* nm4 = SCR_go_GetNativeObject((SCR*)mod);
        long cnt = ((long (*)(void*))VFN(nm4, 0x84))(nm4);
        for (long j = 0; j < cnt; j++) {
            void* nm5 = SCR_go_GetNativeObject((SCR*)mod);
            object k = ((object (*)(void*, long))VFN(nm5, 0x88))(nm5, j);
            MDF* vis = OBJ_MDFGet_C((OBJ*)k.m_handle, 3, 0);
            vector e4;
            vector d8;
            if (VIS_BVView3Dto2DRect_C((VIS*)vis, 0, &e4, &d8) != 0) {
                e4.z = 0.0f;
                d8.z = 0.0f;
                vector s60 = e4 + d8;
                vector cc(s60.x * f31, s60.y * f31, s60.z * f31);
                float H = K3D_HeightGet_C();
                float W = K3D_WidthGet_C();
                float ratio = W / H;
                vector c0 = v;
                c0.x = v.x * ratio;
                cc.x = cc.x * ratio;
                e4.x = e4.x * ratio;
                vector b4;
                b4.x = cc.x;
                b4.y = e4.y;
                b4.z = e4.z;
                float f28b = MTH_VecDistance_C(&cc, &b4);
                b4 = e4;
                b4.y = cc.y;
                float f2 = MTH_VecDistance_C(&cc, &b4);
                float f28c = MTH_FloatMin_C(f28b, f2);
                float dA = MTH_VecDistance_C(&c0, &cc);
                float radius = *(float*)((char*)m_vars + 0xc);
                if (dA > f28c + radius) {
                    float dB = MTH_VecDistance_C(&c0, &cc);
                    if (dB < bestD) {
                        bestD = dB;
                        bestH = (unsigned long)k.m_handle;
                        bestMod = (unsigned long)mod;
                    }
                }
            }
        }
    }
    if (bestH != 0) {
        if (SCR_IsModel_C((SCR*)bestMod, lbl_1_bss_564) != 0) {
            void* nm6 = SCR_go_GetNativeObject((SCR*)bestMod);
            object o8 = ((object (*)(void*))VFN(nm6, 0x8c))(nm6);
            if (bestH != (unsigned long)o8.m_handle) {
                vector p48;
                OBJ_PosGet_C((OBJ*)bestH, &p48);
                vector o54;
                CAM_View3Dto2D_C(0, &p48, &o54);
                *(vector*)((char*)m_initVars + 0x3ec) = o54;
            }
        } else {
            if (bestMod == bestH) {
                *(vector*)((char*)m_initVars + 0x3ec) = v;
            } else {
                void* nm7 = SCR_go_GetNativeObject((SCR*)bestMod);
                vector p30 = ((vector (*)(void*))VFN(nm7, 0x58))(nm7);
                vector o3c;
                CAM_View3Dto2D_C(0, &p30, &o3c);
                *(vector*)((char*)m_initVars + 0x3ec) = o3c;
            }
        }
    }
}

// TgtMgr_GetFFAutoTargets__27RS2_Targetting_Manager_libsFllR6objectR6objectR6objectR6objectR6objectR6objectR6objectR6objectR6objectf
// NONMATCHING: 66.4% K3D rectangle scaling and loop order differ
long RS2_Targetting_Manager_libs::TgtMgr_GetFFAutoTargets(long a, long b, object& o1, object& o2, object& o3, object& o4, object& o5, object& o6, object& o7, object& o8, object& o9, float radius) {
    SCR2CPP_Context ctx(m_scr);
    unsigned long* L = lbl_1_bss_558;
    unsigned long arr[9];
    for (long k = 0; k < 9; k++) arr[k] = 0;
    long count = 0;
    long fight = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_IsFightingInProgress();
    vector pos98;
    OBJ_PosGet_C((OBJ*)*(void**)((char*)m_initVars + 0x24), &pos98);
    vector sight8c;
    OBJ_SightGet_C((OBJ*)*(void**)((char*)m_initVars + 0x24), &sight8c);
    long i = 0;
    long off = 0;
    for (; i < TGT_COUNT(this) && count < a; i++, off += 0x1c) {
        sRegisteredTarget* e = (sRegisteredTarget*)((char*)m_initVars + 0x74 + off);
        if ((e->flags & 1) == 0) continue;
        if (e->w8 == 0) continue;
        unsigned long h = e->handle;
        vector p44;
        OBJ_PosGet_C((OBJ*)h, &p44);
        if (MTH_VecDistance_C(&p44, &pos98) > *(float*)((char*)m_vars + 0x10)) continue;
        long mod = OBJ_GetModifier(m_scr, ObjFromHandle(m_obj), ObjFromHandle((void*)h), L[4]);
        if (fight != 0) {
            if (e->w8 == 0) {
                if (!SCR_IsModel_C((SCR*)mod, L[7])) continue;
            }
        } else {
            if (!SCR_IsModel_C((SCR*)mod, L[7]) && !SCR_IsModel_C((SCR*)mod, L[5]) && !SCR_IsModel_C((SCR*)mod, L[8])) continue;
        }
        void* nm = SCR_go_GetNativeObject((SCR*)mod);
        vector p2c = ((vector (*)(void*))VFN(nm, 0x54))(nm);
        vector d38 = p2c - pos98;
        vector n80;
        MTH_VecNormalize_C(&d38, &n80);
        float dot = MTH_VecDotProduct_C(&sight8c, &n80);
        if (!(dot > 0.0f)) continue;
        void* nm2 = SCR_go_GetNativeObject((SCR*)mod);
        long cnt = ((long (*)(void*))VFN(nm2, 0x84))(nm2);
        for (long j = 0; j < cnt && count < a; j++) {
            void* nm3 = SCR_go_GetNativeObject((SCR*)mod);
            object k = ((object (*)(void*, long))VFN(nm3, 0x88))(nm3, j);
            unsigned long kh = (unsigned long)k.m_handle;
            if (kh == (unsigned long)o1.m_handle || kh == (unsigned long)o2.m_handle || kh == (unsigned long)o3.m_handle ||
                kh == (unsigned long)o4.m_handle || kh == (unsigned long)o5.m_handle || kh == (unsigned long)o6.m_handle ||
                kh == (unsigned long)o7.m_handle || kh == (unsigned long)o8.m_handle || kh == (unsigned long)o9.m_handle) continue;
            MDF* vis = OBJ_MDFGet_C((OBJ*)kh, 3, 0);
            vector e74;
            vector e68;
            if (VIS_BVView3Dto2DRect_C((VIS*)vis, 0, &e74, &e68) == 0) continue;
            e74.z = 0.0f;
            e68.z = 0.0f;
            vector s20 = e74 + e68;
            vector cc(s20.x * 0.5f, s20.y * 0.5f, s20.z * 0.5f);
            float H = K3D_HeightGet_C();
            float W = K3D_WidthGet_C();
            float ratio = W / H;
            e74.x = e74.x * ratio;
            cc.x = cc.x * ratio;
            vector b50;
            b50.x = cc.x;
            b50.y = e74.y;
            b50.z = e74.z;
            float f30 = MTH_VecDistance_C(&cc, &b50);
            b50 = e74;
            b50.y = cc.y;
            float f2 = MTH_VecDistance_C(&cc, &b50);
            f30 = MTH_FloatMin_C(f30, f2);
            vector ref14(0.5f, 0.5f, 0.0f);
            if (MTH_VecDistance_C(&ref14, &cc) > f30 + radius) {
                arr[b + count] = kh;
                count++;
            }
        }
    }
    for (long k = 0; k < 9; k++) {
        if (b > k) continue;
        if (count < (k + 1) - b) continue;
        switch (k) {
            case 0: o1.m_handle = (void*)arr[0]; break;
            case 1: o2.m_handle = (void*)arr[1]; break;
            case 2: o3.m_handle = (void*)arr[2]; break;
            case 3: o4.m_handle = (void*)arr[3]; break;
            case 4: o5.m_handle = (void*)arr[4]; break;
            case 5: o6.m_handle = (void*)arr[5]; break;
            case 6: o7.m_handle = (void*)arr[6]; break;
            case 7: o8.m_handle = (void*)arr[7]; break;
            default: o9.m_handle = (void*)arr[8]; break;
        }
    }
    return count;
}

// TgtMgr_GetFFPaintingTarget__27RS2_Targetting_Manager_libsF6vector6object6object6object6object6object6object6object6object6object
// NONMATCHING: 77.4% K3D rectangle scaling order differs
object RS2_Targetting_Manager_libs::TgtMgr_GetFFPaintingTarget(const vector v, const object a1, const object a2, const object a3, const object a4, const object a5, const object a6, const object a7, const object a8, const object a9) {
    object ret;
    SCR2CPP_Context ctx(m_scr);
    unsigned long* L = lbl_1_bss_558;
    float bestD = 1000.0f;
    ret.m_handle = 0;
    long fight = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_IsFightingInProgress();
    vector pos98;
    OBJ_PosGet_C((OBJ*)*(void**)((char*)m_initVars + 0x24), &pos98);
    vector sight8c;
    OBJ_SightGet_C((OBJ*)*(void**)((char*)m_initVars + 0x24), &sight8c);
    long i = 0;
    long off = 0;
    for (; i < TGT_COUNT(this); i++, off += 0x1c) {
        sRegisteredTarget* e = (sRegisteredTarget*)((char*)m_initVars + 0x74 + off);
        if ((e->flags & 1) == 0) continue;
        if (e->w8 == 0) continue;
        unsigned long h = e->handle;
        vector p38;
        OBJ_PosGet_C((OBJ*)h, &p38);
        if (MTH_VecDistance_C(&p38, &pos98) > *(float*)((char*)m_vars + 0x10)) continue;
        long mod = OBJ_GetModifier(m_scr, ObjFromHandle(m_obj), ObjFromHandle((void*)h), L[4]);
        bool check = true;
        if (fight != 0) {
            if (e->w8 == 0) {
                if (!SCR_IsModel_C((SCR*)mod, L[7])) continue;
            }
            // falls through to the target check below
        } else {
            if (!SCR_IsModel_C((SCR*)mod, L[7]) && !SCR_IsModel_C((SCR*)mod, L[5]) && !SCR_IsModel_C((SCR*)mod, L[8])) continue;
        }
        (void)check;
        void* nm = SCR_go_GetNativeObject((SCR*)mod);
        vector p20 = ((vector (*)(void*))VFN(nm, 0x54))(nm);
        vector d2c = p20 - pos98;
        vector n80;
        MTH_VecNormalize_C(&d2c, &n80);
        float dot = MTH_VecDotProduct_C(&sight8c, &n80);
        if (!(dot > 0.0f)) continue;
        void* nm2 = SCR_go_GetNativeObject((SCR*)mod);
        long cnt = ((long (*)(void*))VFN(nm2, 0x84))(nm2);
        for (long j = 0; j < cnt; j++) {
            void* nm3 = SCR_go_GetNativeObject((SCR*)mod);
            object k = ((object (*)(void*, long))VFN(nm3, 0x88))(nm3, j);
            unsigned long kh = (unsigned long)k.m_handle;
            if (kh == (unsigned long)a1.m_handle || kh == (unsigned long)a2.m_handle || kh == (unsigned long)a3.m_handle ||
                kh == (unsigned long)a4.m_handle || kh == (unsigned long)a5.m_handle || kh == (unsigned long)a6.m_handle ||
                kh == (unsigned long)a7.m_handle || kh == (unsigned long)a8.m_handle || kh == (unsigned long)a9.m_handle) continue;
            MDF* vis = OBJ_MDFGet_C((OBJ*)kh, 3, 0);
            vector e74;
            vector e68;
            if (VIS_BVView3Dto2DRect_C((VIS*)vis, 0, &e74, &e68) == 0) continue;
            e74.z = 0.0f;
            e68.z = 0.0f;
            vector s14 = e74 + e68;
            vector cc(s14.x * 0.5f, s14.y * 0.5f, s14.z * 0.5f);
            float H = K3D_HeightGet_C();
            float W = K3D_WidthGet_C();
            float ratio = W / H;
            vector c0 = v;
            c0.x = v.x * ratio;
            cc.x = cc.x * ratio;
            e74.x = e74.x * ratio;
            vector b44;
            b44.x = cc.x;
            b44.y = e74.y;
            b44.z = e74.z;
            float f29 = MTH_VecDistance_C(&cc, &b44);
            b44 = e74;
            b44.y = cc.y;
            float f2 = MTH_VecDistance_C(&cc, &b44);
            f29 = MTH_FloatMin_C(f29, f2);
            float dA = MTH_VecDistance_C(&c0, &cc);
            if (dA > f29) {
                float dB = MTH_VecDistance_C(&c0, &cc);
                if (dB < bestD) {
                    bestD = dB;
                    ret.m_handle = k.m_handle;
                }
            }
        }
    }
    return ret;
}

// TgtMgr_GetFFAutoAndPaintTarget__27RS2_Targetting_Manager_libsF6vector6object6object6object6object6object6object6object6object6objectf
// NONMATCHING: 71.3% K3D rectangle scaling and loop order differ
object RS2_Targetting_Manager_libs::TgtMgr_GetFFAutoAndPaintTarget(const vector v, const object a1, const object a2, const object a3, const object a4, const object a5, const object a6, const object a7, const object a8, const object a9, float radius) {
    object ret;
    SCR2CPP_Context ctx(m_scr);
    unsigned long* L = lbl_1_bss_558;
    ret.m_handle = 0;
    float bestD = 1000.0f;
    long fight = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_IsFightingInProgress();
    vector pos98;
    OBJ_PosGet_C((OBJ*)*(void**)((char*)m_initVars + 0x24), &pos98);
    vector sight8c;
    OBJ_SightGet_C((OBJ*)*(void**)((char*)m_initVars + 0x24), &sight8c);
    long i = 0;
    long off = 0;
    for (; i < TGT_COUNT(this); i++, off += 0x1c) {
        sRegisteredTarget* e = (sRegisteredTarget*)((char*)m_initVars + 0x74 + off);
        if ((e->flags & 1) == 0) continue;
        if (e->w8 == 0) continue;
        unsigned long h = e->handle;
        long mod = OBJ_GetModifier(m_scr, ObjFromHandle(m_obj), ObjFromHandle((void*)h), L[4]);
        vector p38;
        OBJ_PosGet_C((OBJ*)h, &p38);
        float dpos = MTH_VecDistance_C(&p38, &pos98);
        if (e->w8 != 0) {
            if (dpos > 40.0f) continue;
        } else {
            if (dpos > *(float*)((char*)m_vars + 0x10)) continue;
        }
        if (fight == 0) {
            if (!SCR_IsModel_C((SCR*)mod, L[7]) && !SCR_IsModel_C((SCR*)mod, L[5]) && !SCR_IsModel_C((SCR*)mod, L[8])) continue;
        }
        void* nm = SCR_go_GetNativeObject((SCR*)mod);
        vector p2c = ((vector (*)(void*))VFN(nm, 0x54))(nm);
        vector d38 = p2c - pos98;
        vector n80;
        MTH_VecNormalize_C(&d38, &n80);
        float dot = MTH_VecDotProduct_C(&sight8c, &n80);
        if (!(dot > 0.0f)) continue;
        void* nm2 = SCR_go_GetNativeObject((SCR*)mod);
        long cnt = ((long (*)(void*))VFN(nm2, 0x84))(nm2);
        for (long j = 0; j < cnt; j++) {
            void* nm3 = SCR_go_GetNativeObject((SCR*)mod);
            object k = ((object (*)(void*, long))VFN(nm3, 0x88))(nm3, j);
            unsigned long kh = (unsigned long)k.m_handle;
            if (kh == (unsigned long)a1.m_handle || kh == (unsigned long)a2.m_handle || kh == (unsigned long)a3.m_handle ||
                kh == (unsigned long)a4.m_handle || kh == (unsigned long)a5.m_handle || kh == (unsigned long)a6.m_handle ||
                kh == (unsigned long)a7.m_handle || kh == (unsigned long)a8.m_handle || kh == (unsigned long)a9.m_handle) continue;
            MDF* vis = OBJ_MDFGet_C((OBJ*)kh, 3, 0);
            vector e74;
            vector e68;
            if (VIS_BVView3Dto2DRect_C((VIS*)vis, 0, &e74, &e68) == 0) continue;
            e74.z = 0.0f;
            e68.z = 0.0f;
            vector s14 = e74 + e68;
            vector cc(s14.x * 0.5f, s14.y * 0.5f, s14.z * 0.5f);
            float H = K3D_HeightGet_C();
            float W = K3D_WidthGet_C();
            float ratio = W / H;
            vector c0 = v;
            c0.x = v.x * ratio;
            cc.x = cc.x * ratio;
            e74.x = e74.x * ratio;
            vector b44;
            b44.x = cc.x;
            b44.y = e74.y;
            b44.z = e74.z;
            float f29 = MTH_VecDistance_C(&cc, &b44);
            b44 = e74;
            b44.y = cc.y;
            float f2 = MTH_VecDistance_C(&cc, &b44);
            f29 = MTH_FloatMin_C(f29, f2);
            vector ref14(0.5f, 0.5f, 0.0f);
            if (MTH_VecDistance_C(&ref14, &cc) > f29 + radius) {
                float dB = MTH_VecDistance_C(&c0, &cc);
                if (dB < bestD) {
                    bestD = dB;
                    ret.m_handle = k.m_handle;
                }
            }
        }
    }
    return ret;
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
// NONMATCHING: 98.0% stack frame and base register differ
#pragma push
#pragma opt_propagation off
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
#pragma pop

// TargetMgr_Functions_Init__27RS2_Targetting_Manager_libsFP3SCR
long RS2_Targetting_Manager_libs::TargetMgr_Functions_Init(SCR* scr) { return 0; }

// TgtMgr_Update__27RS2_Targetting_Manager_libsF6vector
// NONMATCHING: 96.2% stack slot order of the locals
void RS2_Targetting_Manager_libs::TgtMgr_Update(const vector v) {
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

// TgtMgr_ResetBrowsingMode__27RS2_Targetting_Manager_libsFv
// NONMATCHING: 94.6% register allocation of the loop registers
void RS2_Targetting_Manager_libs::TgtMgr_ResetBrowsingMode() {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < TGT_COUNT(this); i++) {
        if (SCR_ObjRefResolve_C(TGT_ENTRIES(this)[i].w0) != TGT_WORD(this, 0x3d4)) {
            TGT_ENTRIES(this)[i].w18 = 0;
        }
    }
}

// TgtMgr_FilterTargets__27RS2_Targetting_Manager_libsFv
// NONMATCHING: 82.3% branch layout and temporaries differ
void RS2_Targetting_Manager_libs::TgtMgr_FilterTargets() {
    unsigned long* L = lbl_1_bss_580;
    SCR2CPP_Context ctx(m_scr);
    long r28 = 0;
    long r27 = 1;
    long fight = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_IsFightingInProgress();
    long r26 = fight;
    object gm = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetGeeaManager();
    if (gm.m_handle != 0) {
        long f = r26;
        r26 = 0;
        if (f == 0) {
            MDF* m = OBJ_MDFGet_C((OBJ*)gm.m_handle, 0, 0);
            if (((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)m))->GeeaManager_IsFightingInProgress() == 0) goto keep;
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
                oldpos = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetOldPos();
                d1 = pos1 - oldpos;
                float f29 = MTH_VecNorm_C(&d1);
                OBJ_PosGet_C((OBJ*)h, &pos2);
                cur = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetCurPos();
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
