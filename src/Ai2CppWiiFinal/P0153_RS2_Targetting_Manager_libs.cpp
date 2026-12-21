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
long K3D_HeightGet_C();
long K3D_WidthGet_C();
long VIS_BVView3Dto2DRect_C(VIS* vis, long a, MTH_tt_Vector3* b, MTH_tt_Vector3* c);


// object built straight from a handle (no extra copies)
struct ObjFromHandle : object { ObjFromHandle(void* h) { m_handle = h; } };

// dummy native-object class: vtable slot k lives at byte offset 8 + 4*k
struct TgtNat : public virtual SCR2CPP_Root {
    virtual void a0_0(); virtual void a0_1(); virtual void a0_2(); virtual void a0_3(); virtual void a0_4(); virtual void a0_5(); virtual void a0_6(); virtual void a0_7(); virtual void a0_8(); virtual void a0_9();
    virtual void ar0();
    virtual void ar1();
    virtual void ar2();
    virtual void ar3();
    virtual void ar4();
    virtual void ar5();
    virtual void ar6();
    virtual void ar7();
    virtual void ar8();
    virtual vector m54();
    virtual vector m58();
    virtual void b0_0(); virtual void b0_1(); virtual void b0_2(); virtual void b0_3(); virtual float m6c(); virtual void b0_5(); virtual void b0_6(); virtual void b0_7(); virtual void b0_8(); virtual void b0_9();
    virtual long m84();
    virtual object m88(long j);
    virtual object m8c();
    virtual long m90();
    virtual float m94();
    virtual long m98();
    virtual float m9c();
    virtual void ma0(float f);
    virtual void c0_0(); virtual void c0_1(); virtual void c0_2(); virtual void c0_3(); virtual void c0_4(); virtual void c0_5(); virtual void c0_6(); virtual void c0_7(); virtual void c0_8(); virtual void c0_9();
    virtual void c1_0(); virtual void c1_1(); virtual void c1_2(); virtual void c1_3(); virtual void c1_4(); virtual void c1_5(); virtual void c1_6(); virtual void c1_7(); virtual void c1_8(); virtual void c1_9();
    virtual void c2_0(); virtual void c2_1(); virtual void c2_2(); virtual void c2_3(); virtual void c2_4(); virtual void c2_5(); virtual void c2_6(); virtual void c2_7(); virtual void c2_8(); virtual void c2_9();
    virtual void c3_0(); virtual void c3_1(); virtual void c3_2(); virtual void c3_3(); virtual void c3_4(); virtual void c3_5(); virtual void c3_6(); virtual void c3_7(); virtual void c3_8(); virtual void c3_9();
    virtual void c4_0(); virtual void c4_1(); virtual void c4_2(); virtual void c4_3(); virtual void c4_4(); virtual void c4_5(); virtual void c4_6(); virtual void c4_7(); virtual void c4_8(); virtual void c4_9();
    virtual void c5_0(); virtual void c5_1(); virtual void c5_2(); virtual void c5_3(); virtual void c5_4(); virtual void c5_5(); virtual void c5_6(); virtual void c5_7(); virtual void c5_8(); virtual void c5_9();
    virtual void c6_0(); virtual void c6_1(); virtual void c6_2(); virtual void c6_3(); virtual void c6_4(); virtual void c6_5(); virtual void c6_6(); virtual void c6_7(); virtual void c6_8(); virtual void c6_9();
    virtual void c7_0(); virtual void c7_1(); virtual void c7_2(); virtual void c7_3(); virtual void c7_4(); virtual void c7_5(); virtual void c7_6(); virtual void c7_7(); virtual void c7_8(); virtual void c7_9();
    virtual void c8_0(); virtual void c8_1(); virtual void c8_2(); virtual void c8_3(); virtual void c8_4(); virtual void c8_5(); virtual void c8_6(); virtual void c8_7(); virtual void c8_8(); virtual void c8_9();
    virtual void c9_0(); virtual void c9_1(); virtual void c9_2(); virtual void c9_3(); virtual void c9_4(); virtual void c9_5(); virtual void c9_6(); virtual void c9_7(); virtual void c9_8(); virtual void c9_9();
    virtual void c10_0(); virtual void c10_1(); virtual void c10_2(); virtual void c10_3(); virtual void c10_4(); virtual void c10_5(); virtual void c10_6(); virtual void c10_7(); virtual void c10_8(); virtual void c10_9();
    virtual void c11_0(); virtual void c11_1(); virtual void c11_2(); virtual void c11_3(); virtual void c11_4(); virtual void c11_5(); virtual void c11_6(); virtual void c11_7(); virtual void c11_8(); virtual void c11_9();
    virtual void c12_0(); virtual void c12_1(); virtual void c12_2(); virtual void c12_3(); virtual void c12_4(); virtual void c12_5(); virtual void c12_6(); virtual void c12_7(); virtual void c12_8(); virtual void c12_9();
    virtual void c13_0(); virtual void c13_1(); virtual void c13_2(); virtual void c13_3(); virtual void c13_4(); virtual void c13_5(); virtual void c13_6(); virtual void c13_7(); virtual void c13_8(); virtual void c13_9();
    virtual void c14_0(); virtual void c14_1(); virtual void c14_2(); virtual void c14_3(); virtual void c14_4(); virtual void c14_5(); virtual void c14_6(); virtual void c14_7(); virtual void c14_8(); virtual void c14_9();
    virtual void c15_0(); virtual void c15_1(); virtual void c15_2(); virtual void c15_3(); virtual void c15_4(); virtual void c15_5(); virtual void c15_6(); virtual void c15_7(); virtual void c15_8(); virtual void c15_9();
    virtual void c16_0(); virtual void c16_1(); virtual void c16_2(); virtual void c16_3(); virtual void c16_4(); virtual void c16_5(); virtual void c16_6(); virtual void c16_7(); virtual void c16_8(); virtual void c16_9();
    virtual void c17_0(); virtual void c17_1(); virtual void c17_2(); virtual void c17_3(); virtual void c17_4(); virtual void c17_5(); virtual void c17_6(); virtual void c17_7(); virtual void c17_8(); virtual void c17_9();
    virtual void c18_0(); virtual void c18_1(); virtual void c18_2(); virtual void c18_3(); virtual void c18_4(); virtual void c18_5(); virtual void c18_6(); virtual void c18_7(); virtual void c18_8(); virtual void c18_9();
    virtual void c19_0(); virtual void c19_1(); virtual void c19_2(); virtual void c19_3(); virtual void c19_4(); virtual void c19_5(); virtual void c19_6(); virtual void c19_7(); virtual void c19_8(); virtual void c19_9();
    virtual void c20_0(); virtual void c20_1(); virtual void c20_2(); virtual void c20_3(); virtual void c20_4(); virtual void c20_5(); virtual void c20_6(); virtual void c20_7(); virtual void c20_8(); virtual void c20_9();
    virtual void c21_0(); virtual void c21_1(); virtual void c21_2(); virtual void c21_3(); virtual void c21_4(); virtual void c21_5(); virtual void c21_6(); virtual void c21_7(); virtual void c21_8(); virtual void c21_9();
    virtual void c22_0(); virtual void c22_1(); virtual void c22_2(); virtual void c22_3(); virtual void c22_4(); virtual void c22_5(); virtual void c22_6(); virtual void c22_7(); virtual void c22_8(); virtual void c22_9();
    virtual void c23_0(); virtual void c23_1(); virtual void c23_2(); virtual void c23_3(); virtual void c23_4(); virtual void c23_5(); virtual void c23_6(); virtual void c23_7(); virtual void c23_8(); virtual void c23_9();
    virtual void c24_0(); virtual void c24_1(); virtual void c24_2(); virtual void c24_3(); virtual void c24_4(); virtual void c24_5(); virtual void c24_6(); virtual void c24_7(); virtual void c24_8(); virtual void c24_9();
    virtual void c25_0(); virtual void c25_1(); virtual void c25_2(); virtual void c25_3(); virtual void c25_4(); virtual void c25_5(); virtual void c25_6(); virtual void c25_7(); virtual void c25_8(); virtual void c25_9();
    virtual void c26_0(); virtual void c26_1(); virtual void c26_2(); virtual void c26_3(); virtual void c26_4(); virtual void c26_5(); virtual void c26_6(); virtual void c26_7(); virtual void c26_8(); virtual void c26_9();
    virtual void c27_0(); virtual void c27_1(); virtual void c27_2(); virtual void c27_3(); virtual void c27_4(); virtual void c27_5(); virtual void c27_6(); virtual void c27_7(); virtual void c27_8(); virtual void c27_9();
    virtual void cr0();
    virtual void cr1();
    virtual long m50c();
};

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

// inline wrappers for the engine out-pointer calls (defined first so they inline everywhere)
inline vector PosOfO(OBJ* o) { vector r; OBJ_PosGet_C(o, (MTH_tt_Vector3*)&r); return r; }
inline vector Normed(const vector& a) { vector r; MTH_VecNormalize_C((MTH_tt_Vector3*)&a, (MTH_tt_Vector3*)&r); return r; }
inline float NormOf(const vector& v) { return MTH_VecNorm_C((MTH_tt_Vector3*)&v); }
inline vector Scaled(const vector& d, float k) { return vector(d.x * k, d.y * k, d.z * k); }
inline vector Halved(const vector& d) { return vector(d.x / 2.0f, d.y / 2.0f, d.z / 2.0f); }
inline vector To2D(const vector& p) { vector r; CAM_View3Dto2D_C(0, (MTH_tt_Vector3*)&p, (MTH_tt_Vector3*)&r); return r; }
inline float DistCenter(vector& c) { vector ref(0.5f, 0.5f, 0.0f); return MTH_VecDistance_C((MTH_tt_Vector3*)&ref, (MTH_tt_Vector3*)&c); }
inline vector SightOfTgt(OBJ* o) { vector r; OBJ_SightGet_C(o, (MTH_tt_Vector3*)&r); return r; }

// TgtMgr_LastInit__27RS2_Targetting_Manager_libsFR13ViD_tt_Stock_
long RS2_Targetting_Manager_libs::TgtMgr_LastInit(ViD_tt_Stock_& stk) {
    unsigned long* b = (unsigned long*)&lbl_1_bss_558;
    SCR2CPP_Context ctx(m_scr);
    MDF* mdf = OBJ_MDFGet_C((OBJ*)b[1], 0, 0);
    *(MDF**)((char*)SCR_go_GetUniverseInit() + 0x13ea4) = mdf;
    *(void**)((char*)m_initVars + 0x18) = *(void**)((char*)SCR_go_GetUniverseInit() + 0x13e70);
    *(unsigned long*)((char*)m_initVars + 0x20) = b[2];
    *(unsigned long*)((char*)m_initVars + 0x24) = b[6];
    vAvgInit(m_scr, ObjFromHandle(m_obj), *(MTH_tt_Matrix44*)((char*)m_initVars + 0x28), SightOfTgt((OBJ*)*(void**)((char*)m_initVars + 0x24)));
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
// NONMATCHING: 99.0% only the first debug string differs (`addi r6, r31, 0` in the original, ours `mr`); o.m_handle reload via volatile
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
    for (long i = 0; i < TGT_COUNT(this); i++) {
        sRegisteredTarget* e = &TGT_ENTRIES(this)[i];
        if (e->handle == (unsigned long)o.m_handle) {
            e->flags = flags;
            return;
        }
    }
    if (TGT_COUNT(this) == 0x1e) {
        Debug_Assert(m_scr, ObjFromHandle(m_obj), 0, base + 0xa0);
        return;
    }
    TGT_ENTRIES(this)[TGT_COUNT(this)].handle = (unsigned long)o.m_handle;
    TGT_ENTRIES(this)[TGT_COUNT(this)].w0 = OBJ_ObjRefGet_C(*(OBJ* volatile*)&o.m_handle);
    TGT_ENTRIES(this)[TGT_COUNT(this)].w8 = OBJ_GetModifier(m_scr, ObjFromHandle(m_obj), o, lbl_1_bss_564);
    TGT_ENTRIES(this)[TGT_COUNT(this)].flags = flags;
    TGT_ENTRIES(this)[TGT_COUNT(this)].w18 = 0;
    TGT_COUNT(this) = TGT_COUNT(this) + 1;
}

// TgtMgr_RemoveTarget__27RS2_Targetting_Manager_libsF6object
void RS2_Targetting_Manager_libs::TgtMgr_RemoveTarget(const object o) {
    SCR2CPP_Context ctx(m_scr);
    Debug_Assert(m_scr, ObjFromHandle(m_obj), o.m_handle != 0, (char*)lbl_1_rodata_61C8);
    long idx = -1;
    long n = TGT_COUNT(this);
    for (long i = 0; i < n; i++) {
        unsigned long oh = (unsigned long)o.m_handle;
        unsigned long eh = TGT_ENTRIES(this)[i].handle;
        if (eh == oh) {
            idx = i;
            break;
        }
    }
    if (idx != -1) {
        TGT_ENTRIES(this)[idx] = TGT_ENTRIES(this)[TGT_COUNT(this) - 1];
        TGT_COUNT(this) = TGT_COUNT(this) - 1;
    }
    if ((unsigned long)o.m_handle == TGT_WORD(this, 0x3d4)) TGT_WORD(this, 0x3d4) = 0;
    if ((unsigned long)o.m_handle == TGT_WORD(this, 0x3d8)) TGT_WORD(this, 0x3d8) = 0;
    if ((unsigned long)o.m_handle == TGT_WORD(this, 0x3dc)) TGT_WORD(this, 0x3dc) = 0;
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
long RS2_Targetting_Manager_libs::TgtMgr_IsTargetRegistered(object o, long flags) {
    SCR2CPP_Context ctx(m_scr);
    long n = TGT_COUNT(this);
    for (long i = 0; i < n; i++) {
        unsigned long oh = (unsigned long)o.m_handle;
        unsigned long eh = *(unsigned long*)((char*)m_initVars + i * 0x1c + 0x78);
        if (eh == oh && (*(unsigned long*)((char*)m_initVars + i * 0x1c + 0x80) & flags)) {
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
object RS2_Targetting_Manager_libs::TgtMgr_GetMostFocusedTarget() {
    unsigned long* L = lbl_1_bss_558;
    SCR2CPP_Context ctx(m_scr);
    long t;
    object ret;
    ret.m_handle = (void*)(t = 0);
    vector nrmA = Normed(SightOfTgt((OBJ*)MDF_OwnerGet_C((MDF*)((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x18)))->PC_GetCamera())));
    vector posB = PosOfO((OBJ*)MDF_OwnerGet_C((MDF*)((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x18)))->PC_GetCamera()));
    vector posA = PosOfO((OBJ*)MDF_OwnerGet_C((MDF*)*(void**)((char*)m_initVars + 0x18)));
    unsigned long h;
    float bestF = -1.0f;
    long fight = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_IsFightingInProgress();
    object gm = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetGeeaManager();
    if (gm.m_handle != 0) {
        if (fight != 0 || ((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)gm.m_handle, 0, 0)))->GeeaManager_IsFightingInProgress() != 0) t = 1;
        fight = t;
    }
    for (long i = 0; i < TGT_COUNT(this); i++) {
        if ((TGT_ENTRIES(this)[i].flags & 2) == 0) continue;
        h = TGT_ENTRIES(this)[i].handle;
        if (h == TGT_WORD(this, 0x3d4)) continue;
        if (TGT_ENTRIES(this)[i].w14 == 0) continue;
        MDF* m26 = OBJ_MDFGet_C((OBJ*)h, 0, 0);
        if (fight != 0) {
            if (TGT_ENTRIES(this)[i].w8 == 0 && !SCR_IsModel_C((SCR*)m26, L[5])) {
                if (!SCR_IsModel_C((SCR*)m26, L[0])) continue;
            }
        }
        if (fight == 0) {
            if (!TgtMgr_IsTargetInFrustrum(ObjFromHandle((void*)h))) continue;
        }
        void* nat = SCR_go_GetNativeObject((SCR*)OBJ_GetModifier(m_scr, ObjFromHandle(m_obj), ObjFromHandle((void*)h), L[4]));
        vector v9c;
        v9c = Normed(((TgtNat*)nat)->m54() - posB);
        v9c.z = 0.0f;
        float f22 = MTH_FloatAbs_C(NormOf(posA - PosOfO((OBJ*)h)));
        float f25 = MTH_FloatCurve_C(*(MTH_tt_Curve**)((char*)m_initVars + 0x408), MTH_VecDotProduct_C(&nrmA, &v9c));
        float c2 = MTH_FloatCurve_C(*(MTH_tt_Curve**)((char*)m_initVars + 0x404), f22);
        f25 = (c2 + f25) / 2.0f;
        if (TGT_ENTRIES(this)[i].w8 != 0) {
            if (((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_IsTargetToParry(ObjFromHandle((void*)h))) TGT_ENTRIES(this)[i].w18 = 0;
            if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x18)))->PC_Get3CMode() != 2 && ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_IsTargetToParry(ObjFromHandle((void*)h))) {
                f25 += 4.0f;
            } else {
                void* nw = SCR_go_GetNativeObject((SCR*)TGT_ENTRIES(this)[i].w8);
                if (((TgtNat*)nw)->m50c() != 0) {
                    if (TgtMgr_IsTargetInFrustrum(ObjFromHandle((void*)h))) {
                        if (f22 < 5.0f) f25 += 2.0f;
                    }
                }
            }
        } else {
            if (SCR_IsModel_C((SCR*)m26, L[0])) {
                f25 += 2.0f;
            } else if (SCR_IsModel_C((SCR*)m26, L[5])) {
                if (((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)m26))->GEEA_Mover_IsExtraPriority()) {
                    f25 += 6.0f;
                } else {
                    if (((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)gm.m_handle, 0, 0)))->GeeaManager_IsTargetToParry(ObjFromHandle((void*)h))) {
                        f25 += 4.0f;
                        TGT_ENTRIES(this)[i].w18 = 0;
                    } else if (((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)m26))->GEEA_Mover_IsAttacking()) {
                        f25 += 1.0f;
                    }
                }
            }
        }
        if (h == TGT_WORD(this, 0x3d0)) f25 += 1.0f;
        if (f25 > bestF) {
            if (TGT_ENTRIES(this)[i].w18 == 0) {
                bestF = f25;
                ret.m_handle = (void*)h;
            }
        }
    }
    if (ret.m_handle != 0) {
        long mod = OBJ_GetModifier(m_scr, ObjFromHandle(m_obj), ret, L[4]);
        void* nat = SCR_go_GetNativeObject((SCR*)mod);
        if (((TgtNat*)nat)->m98() != 0) {
            void* nat2 = SCR_go_GetNativeObject((SCR*)mod);
            float vf = ((TgtNat*)nat2)->m9c();
            if (TIME_Get_C() - vf > 0.5f) {
                ((TgtNat*)SCR_go_GetNativeObject((SCR*)mod))->ma0(TIME_Get_C());
                SCR_AddFilter_C(0x10001, 0x14, 0, 0, 0);
                SCR_AddFilter_C(0x90001, 0x17, 0, 0, 0);
                void* nat4 = SCR_go_GetNativeObject((SCR*)mod);
                void* ray = RAY_CastWorld_C(&posB, &Scaled(((TgtNat*)nat4)->m54() - posB, 1.25f), 0);
                if (ray != 0) {
                    MDF* ow = MDF_OwnerGet_C((MDF*)ray);
                    if ((unsigned long)ow != (unsigned long)ret.m_handle) {
                        TGT_WORD(this, 0x3c4) = 0;
                        ret.m_handle = 0;
                    } else {
                        TGT_WORD(this, 0x3c4) = *(volatile unsigned long*)&ret.m_handle;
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
void RS2_Targetting_Manager_libs::TgtMgr_ComputeShootAssistedPointer(const vector v) {
    SCR2CPP_Context ctx(m_scr);
    long t;
    float bestD = 1000.0f;
    unsigned long bestH = 0;
    unsigned long root;
    unsigned long bestMod = 0;
    TGT_WORD(this, 0x3e8) = TGT_WORD(this, 0x3f8) = (t = 0);
    *(vector*)((char*)m_initVars + 0x3ec) = v;
    long fight = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_IsFightingInProgress();
    object gm = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetGeeaManager();
    if (gm.m_handle != 0) {
        if (fight != 0 || ((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)gm.m_handle, 0, 0)))->GeeaManager_IsFightingInProgress() != 0) t = 1;
        fight = t;
    }
    vector pos114;
    OBJ_PosGet_C((OBJ*)*(void**)((char*)m_initVars + 0x24), &pos114);
    vector sight108;
    OBJ_SightGet_C((OBJ*)*(void**)((char*)m_initVars + 0x24), &sight108);
    SCR_AddFilter_C(0x10001, 0x14, 0, 0, 0);
    SCR_AddFilter_C(0x90001, 0x17, 0, 0, 0);
    vector dir = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x18)))->PC_ComputePointedDirection(v);
    MTH_VecSetNorm_C(&dir, *(float*)((char*)m_vars + 0x10));
    void* ray = RAY_CastWorld_C(&pos114, &dir, 0);
    root = 0;
    if (ray != 0) {
        unsigned long ow = (unsigned long)MDF_OwnerGet_C((MDF*)ray);
        root = ow;
        TGT_WORD(this, 0x3f8) = ow;
        OBJ* f = OBJ_HieGetFather_C((OBJ*)ow);
        while (f != 0 && OBJ_GetModifier(m_scr, ObjFromHandle(m_obj), ObjFromHandle((void*)root), lbl_1_bss_568) == 0) {
            root = (unsigned long)f;
            f = OBJ_HieGetFather_C(f);
        }
        long m2 = OBJ_GetModifier(m_scr, ObjFromHandle(m_obj), ObjFromHandle((void*)root), lbl_1_bss_568);
        if (m2 != 0) {
            TGT_WORD(this, 0x3e8) = 1;
            if (ow == (unsigned long)((TgtNat*)SCR_go_GetNativeObject((SCR*)m2))->m8c().m_handle) {
                *(vector*)((char*)m_initVars + 0x3ec) = To2D(PosOfO((OBJ*)ow));
                return;
            }
        }
    }
    for (long i = 0; i < TGT_COUNT(this); i++) {
        if ((TGT_ENTRIES(this)[i].flags & 1) == 0) continue;
        if (TGT_ENTRIES(this)[i].w10 == 0) continue;
        unsigned long h = TGT_ENTRIES(this)[i].handle;
        long mod = OBJ_GetModifier(m_scr, ObjFromHandle(m_obj), ObjFromHandle((void*)h), lbl_1_bss_568);
        if (fight != 0) {
            if (((TgtNat*)SCR_go_GetNativeObject((SCR*)mod))->m90() == 0) continue;
        }
        float f28 = MTH_VecDistance_C((MTH_tt_Vector3*)&PosOfO((OBJ*)h), &pos114);
        if (f28 > ((TgtNat*)SCR_go_GetNativeObject((SCR*)mod))->m94()) continue;
        vector n0f0;
        MTH_VecNormalize_C((MTH_tt_Vector3*)&(((TgtNat*)SCR_go_GetNativeObject((SCR*)mod))->m54() - pos114), &n0f0);
        if (!(MTH_VecDotProduct_C(&sight108, &n0f0) > 0.0f)) continue;
        long cnt = ((TgtNat*)SCR_go_GetNativeObject((SCR*)mod))->m84();
        for (long j = 0; j < cnt; j++) {
            object k = ((TgtNat*)SCR_go_GetNativeObject((SCR*)mod))->m88(j);
            MDF* vis = OBJ_MDFGet_C((OBJ*)k.m_handle, 3, 0);
            vector e4;
            vector d8;
            if (VIS_BVView3Dto2DRect_C((VIS*)vis, 0, &e4, &d8) == 0) continue;
            e4.z = 0.0f;
            d8.z = 0.0f;
            vector cc = Scaled(e4 + d8, 0.5f);
            float ratio = (float)K3D_WidthGet_C() / (float)K3D_HeightGet_C();
            vector c0 = v;
            e4.x = e4.x * ratio;
            cc.x = cc.x * ratio;
            c0.x = c0.x * ratio;
            vector b4 = e4;
            b4.x = cc.x;
            float f28b = MTH_VecDistance_C(&cc, &b4);
            b4 = e4;
            b4.y = cc.y;
            float f2 = MTH_VecDistance_C(&cc, &b4);
            f28b = MTH_FloatMin_C(f28b, f2);
            if (MTH_VecDistance_C(&c0, &cc) <= f28b + *(float*)((char*)m_vars + 0xc)) {
                float dB = MTH_VecDistance_C(&c0, &cc);
                if (dB < bestD) {
                    bestD = dB;
                    bestH = (unsigned long)k.m_handle;
                    bestMod = (unsigned long)mod;
                }
            }
        }
    }
    if (bestH != 0) {
        if (SCR_IsModel_C((SCR*)bestMod, lbl_1_bss_564) != 0) {
            if (bestH != (unsigned long)((TgtNat*)SCR_go_GetNativeObject((SCR*)bestMod))->m8c().m_handle) {
                *(vector*)((char*)m_initVars + 0x3ec) = To2D(PosOfO((OBJ*)bestH));
            }
        } else {
            if (root != bestH) {
                *(vector*)((char*)m_initVars + 0x3ec) = To2D(((TgtNat*)SCR_go_GetNativeObject((SCR*)bestMod))->m58());
            } else {
                *(vector*)((char*)m_initVars + 0x3ec) = v;
            }
        }
    }
}

// TgtMgr_GetFFAutoTargets__27RS2_Targetting_Manager_libsFllR6objectR6objectR6objectR6objectR6objectR6objectR6objectR6objectR6objectf
long RS2_Targetting_Manager_libs::TgtMgr_GetFFAutoTargets(long a, long b, object& o1, object& o2, object& o3, object& o4, object& o5, object& o6, object& o7, object& o8, object& o9, float radius) {
    unsigned long* L = lbl_1_bss_558;
    object* ab;
    SCR2CPP_Context ctx(m_scr);
    object arr[9];
    long i;
    long count = 0;
    long fight = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_IsFightingInProgress();
    vector pos98;
    OBJ_PosGet_C((OBJ*)*(void**)((char*)m_initVars + 0x24), &pos98);
    vector sight8c;
    OBJ_SightGet_C((OBJ*)*(void**)((char*)m_initVars + 0x24), &sight8c);
    for (long k = 0; k < 9; k++) arr[k].m_handle = 0;
    ab = &arr[b];
    for (i = 0; i < TGT_COUNT(this) && count < a; i++) {
        if ((TGT_ENTRIES(this)[i].flags & 1) == 0) continue;
        if (TGT_ENTRIES(this)[i].w10 == 0) continue;
        unsigned long h = TGT_ENTRIES(this)[i].handle;
        if (MTH_VecDistance_C((MTH_tt_Vector3*)&PosOfO((OBJ*)h), &pos98) > *(float*)((char*)m_vars + 0x10)) continue;
        long mod = OBJ_GetModifier(m_scr, ObjFromHandle(m_obj), ObjFromHandle((void*)h), L[4]);
        if (fight != 0) {
            if (TGT_ENTRIES(this)[i].w8 == 0) {
                if (!SCR_IsModel_C((SCR*)mod, L[7])) continue;
            }
        }
        if (fight == 0) {
            if (!SCR_IsModel_C((SCR*)mod, L[7]) && !SCR_IsModel_C((SCR*)mod, L[5]) && !SCR_IsModel_C((SCR*)mod, L[8])) continue;
        }
        vector n80;
        MTH_VecNormalize_C((MTH_tt_Vector3*)&(((TgtNat*)SCR_go_GetNativeObject((SCR*)mod))->m54() - pos98), &n80);
        if (!(MTH_VecDotProduct_C(&sight8c, &n80) > 0.0f)) continue;
        long cnt = ((TgtNat*)SCR_go_GetNativeObject((SCR*)mod))->m84();
        for (long j = 0; j < cnt && count < a; j++) {
            object k = ((TgtNat*)SCR_go_GetNativeObject((SCR*)mod))->m88(j);
            if (k.m_handle == o1.m_handle || k.m_handle == o2.m_handle || k.m_handle == o3.m_handle ||
                k.m_handle == o4.m_handle || k.m_handle == o5.m_handle || k.m_handle == o6.m_handle ||
                k.m_handle == o7.m_handle || k.m_handle == o8.m_handle || k.m_handle == o9.m_handle) continue;
            MDF* vis = OBJ_MDFGet_C((OBJ*)k.m_handle, 3, 0);
            vector e74;
            vector e68;
            if (VIS_BVView3Dto2DRect_C((VIS*)vis, 0, &e74, &e68) == 0) continue;
            e74.z = 0.0f;
            e68.z = 0.0f;
            vector cc = Scaled(e74 + e68, 0.5f);
            float ratio = (float)K3D_WidthGet_C() / (float)K3D_HeightGet_C();
            e74.x = e74.x * ratio;
            cc.x = cc.x * ratio;
            vector b50 = e74;
            b50.x = cc.x;
            float f30 = MTH_VecDistance_C(&cc, &b50);
            b50 = e74;
            b50.y = cc.y;
            float f2 = MTH_VecDistance_C(&cc, &b50);
            f30 = MTH_FloatMin_C(f30, f2);
            if (DistCenter(cc) <= f30 + radius) {
                ab[count].m_handle = k.m_handle;
                count++;
            }
        }
    }
    if (b <= 0 && count >= 1 - b) o1.m_handle = arr[0].m_handle;
    if (b <= 1 && count >= 2 - b) o2.m_handle = arr[1].m_handle;
    if (b <= 2 && count >= 3 - b) o3.m_handle = arr[2].m_handle;
    if (b <= 3 && count >= 4 - b) o4.m_handle = arr[3].m_handle;
    if (b <= 4 && count >= 5 - b) o5.m_handle = arr[4].m_handle;
    if (b <= 5 && count >= 6 - b) o6.m_handle = arr[5].m_handle;
    if (b <= 6 && count >= 7 - b) o7.m_handle = arr[6].m_handle;
    if (b <= 7 && count >= 8 - b) o8.m_handle = arr[7].m_handle;
    if (b <= 8 && count >= 9 - b) o9.m_handle = arr[8].m_handle;
    return count;
}

// TgtMgr_GetFFPaintingTarget__27RS2_Targetting_Manager_libsF6vector6object6object6object6object6object6object6object6object6object
object RS2_Targetting_Manager_libs::TgtMgr_GetFFPaintingTarget(const vector v, const object a1, const object a2, const object a3, const object a4, const object a5, const object a6, const object a7, const object a8, const object a9) {
    unsigned long* L = lbl_1_bss_558;
    SCR2CPP_Context ctx(m_scr);
    object ret;
    float bestD = 1000.0f;
    long fight = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_IsFightingInProgress();
    vector pos98;
    OBJ_PosGet_C((OBJ*)*(void**)((char*)m_initVars + 0x24), &pos98);
    vector sight8c;
    OBJ_SightGet_C((OBJ*)*(void**)((char*)m_initVars + 0x24), &sight8c);
    for (long i = 0; i < TGT_COUNT(this); i++) {
        if ((TGT_ENTRIES(this)[i].flags & 1) == 0) continue;
        if (TGT_ENTRIES(this)[i].w10 == 0) continue;
        unsigned long h = TGT_ENTRIES(this)[i].handle;
        if (MTH_VecDistance_C((MTH_tt_Vector3*)&PosOfO((OBJ*)h), &pos98) > *(float*)((char*)m_vars + 0x10)) continue;
        long mod = OBJ_GetModifier(m_scr, ObjFromHandle(m_obj), ObjFromHandle((void*)h), L[4]);
        if (fight != 0) {
            if (TGT_ENTRIES(this)[i].w8 == 0) {
                if (!SCR_IsModel_C((SCR*)mod, L[7])) continue;
            }
        }
        if (fight == 0) {
            if (!SCR_IsModel_C((SCR*)mod, L[7]) && !SCR_IsModel_C((SCR*)mod, L[5]) && !SCR_IsModel_C((SCR*)mod, L[8])) continue;
        }
        vector n80;
        MTH_VecNormalize_C((MTH_tt_Vector3*)&(((TgtNat*)SCR_go_GetNativeObject((SCR*)mod))->m54() - pos98), &n80);
        if (!(MTH_VecDotProduct_C(&sight8c, &n80) > 0.0f)) continue;
        long cnt = ((TgtNat*)SCR_go_GetNativeObject((SCR*)mod))->m84();
        for (long j = 0; j < cnt; j++) {
            object k = ((TgtNat*)SCR_go_GetNativeObject((SCR*)mod))->m88(j);
            if (k.m_handle == a1.m_handle || k.m_handle == a2.m_handle || k.m_handle == a3.m_handle ||
                k.m_handle == a4.m_handle || k.m_handle == a5.m_handle || k.m_handle == a6.m_handle ||
                k.m_handle == a7.m_handle || k.m_handle == a8.m_handle || k.m_handle == a9.m_handle) continue;
            MDF* vis = OBJ_MDFGet_C((OBJ*)k.m_handle, 3, 0);
            vector e74;
            vector e68;
            if (VIS_BVView3Dto2DRect_C((VIS*)vis, 0, &e74, &e68) == 0) continue;
            e74.z = 0.0f;
            e68.z = 0.0f;
            vector cc = Scaled(e74 + e68, 0.5f);
            float ratio = (float)K3D_WidthGet_C() / (float)K3D_HeightGet_C();
            vector c0 = v;
            e74.x = e74.x * ratio;
            cc.x = cc.x * ratio;
            c0.x = c0.x * ratio;
            vector b44 = e74;
            b44.x = cc.x;
            float f29 = MTH_VecDistance_C(&cc, &b44);
            b44 = e74;
            b44.y = cc.y;
            float f2 = MTH_VecDistance_C(&cc, &b44);
            f29 = MTH_FloatMin_C(f29, f2);
            if (MTH_VecDistance_C(&c0, &cc) <= f29) {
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
object RS2_Targetting_Manager_libs::TgtMgr_GetFFAutoAndPaintTarget(const vector v, const object a1, const object a2, const object a3, const object a4, const object a5, const object a6, const object a7, const object a8, const object a9, float radius) {
    unsigned long* L = lbl_1_bss_558;
    SCR2CPP_Context ctx(m_scr);
    object ret;
    float bestD = 1000.0f;
    long fight = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_IsFightingInProgress();
    vector pos98;
    OBJ_PosGet_C((OBJ*)*(void**)((char*)m_initVars + 0x24), &pos98);
    vector sight8c;
    OBJ_SightGet_C((OBJ*)*(void**)((char*)m_initVars + 0x24), &sight8c);
    for (long i = 0; i < TGT_COUNT(this); i++) {
        if ((TGT_ENTRIES(this)[i].flags & 1) == 0) continue;
        if (TGT_ENTRIES(this)[i].w10 == 0) continue;
        unsigned long h = TGT_ENTRIES(this)[i].handle;
        long mod = OBJ_GetModifier(m_scr, ObjFromHandle(m_obj), ObjFromHandle((void*)h), L[4]);
        if (fight != 0) {
            if (TGT_ENTRIES(this)[i].w8 == 0) {
                if (!SCR_IsModel_C((SCR*)mod, L[7])) continue;
            }
        }
        float dpos = MTH_VecDistance_C((MTH_tt_Vector3*)&PosOfO((OBJ*)h), &pos98);
        if (TGT_ENTRIES(this)[i].w8 != 0) {
            if (dpos > 40.0f) continue;
        }
        if (TGT_ENTRIES(this)[i].w8 == 0) {
            if (dpos > *(float*)((char*)m_vars + 0x10)) continue;
        }
        if (fight == 0) {
            if (!SCR_IsModel_C((SCR*)mod, L[7]) && !SCR_IsModel_C((SCR*)mod, L[5]) && !SCR_IsModel_C((SCR*)mod, L[8])) continue;
        }
        vector n80;
        MTH_VecNormalize_C((MTH_tt_Vector3*)&(((TgtNat*)SCR_go_GetNativeObject((SCR*)mod))->m54() - pos98), &n80);
        if (!(MTH_VecDotProduct_C(&sight8c, &n80) > 0.0f)) continue;
        long cnt = ((TgtNat*)SCR_go_GetNativeObject((SCR*)mod))->m84();
        for (long j = 0; j < cnt; j++) {
            object k = ((TgtNat*)SCR_go_GetNativeObject((SCR*)mod))->m88(j);
            if (k.m_handle == a1.m_handle || k.m_handle == a2.m_handle || k.m_handle == a3.m_handle ||
                k.m_handle == a4.m_handle || k.m_handle == a5.m_handle || k.m_handle == a6.m_handle ||
                k.m_handle == a7.m_handle || k.m_handle == a8.m_handle || k.m_handle == a9.m_handle) continue;
            MDF* vis = OBJ_MDFGet_C((OBJ*)k.m_handle, 3, 0);
            vector e74;
            vector e68;
            if (VIS_BVView3Dto2DRect_C((VIS*)vis, 0, &e74, &e68) == 0) continue;
            e74.z = 0.0f;
            e68.z = 0.0f;
            vector cc = Scaled(e74 + e68, 0.5f);
            float ratio = (float)K3D_WidthGet_C() / (float)K3D_HeightGet_C();
            vector c0 = v;
            e74.x = e74.x * ratio;
            cc.x = cc.x * ratio;
            c0.x = c0.x * ratio;
            vector b44 = e74;
            b44.x = cc.x;
            float f25 = MTH_VecDistance_C(&cc, &b44);
            b44 = e74;
            b44.y = cc.y;
            float f2 = MTH_VecDistance_C(&cc, &b44);
            f25 = MTH_FloatMin_C(f25, f2);
            if (MTH_VecDistance_C(&c0, &cc) <= f25 + radius) {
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
#ifdef RS2_NATIVE
    // Words 3 and 4 of the block are also read by name; a PC compiler gives those names their own storage.
    lbl_1_bss_564 = p[3];
    lbl_1_bss_568 = p[4];
#endif
}
#pragma pop

// TargetMgr_Functions_Init__27RS2_Targetting_Manager_libsFP3SCR
long RS2_Targetting_Manager_libs::TargetMgr_Functions_Init(SCR* scr) { return 0; }

// TgtMgr_Update__27RS2_Targetting_Manager_libsF6vector
void RS2_Targetting_Manager_libs::TgtMgr_Update(const vector v) {
    SCR2CPP_Context ctx(m_scr);
    vector sight;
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
        TGT_WORD(this, 0x3d0) = *(volatile unsigned long*)&pt.m_handle;
        TGT_F(this, 0x3e4) = 0.2f;
    } else {
        if (TGT_F(this, 0x3e4) > 0.0f) {
            float dt = SlowMotion_GetRealDT(m_scr, ObjFromHandle(m_obj));
            TGT_F(this, 0x3e4) = TGT_F(this, 0x3e4) - dt;
        } else {
            TGT_WORD(this, 0x3d0) = *(volatile unsigned long*)&pt.m_handle;
        }
    }
    if (TGT_WORD(this, 0x3dc) != 0) {
        TGT_WORD(this, 0x3d8) = *(volatile unsigned long*)((char*)m_initVars + 0x3dc);
    } else {
        TGT_WORD(this, 0x3d8) = (unsigned long)TgtMgr_GetMostFocusedTarget().m_handle;
    }
    TgtMgr_UpdateLock();
    SCR_AddFilter_C(0x10001, 0x14, 0, 0, 0);
    SCR_AddFilter_C(0x90001, 0x17, 0, 0, 0);
    OBJ* p30 = (OBJ*)MDF_OwnerGet_C((MDF*)((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_initVars + 0x18)))->PC_GetCamera());
    OBJ_SightGet_C(p30, &sight);
    MTH_VecSetNorm_C(&sight, 10.0f);
    TGT_WORD(this, 0x3e0) = 0;
    void* hit = RAY_CastWorld_C((MTH_tt_Vector3*)&PosOfO(p30), &sight, 0);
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
void RS2_Targetting_Manager_libs::TgtMgr_ResetBrowsingMode() {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < TGT_COUNT(this); i++) {
        unsigned long r = SCR_ObjRefResolve_C(TGT_ENTRIES(this)[i].w0);
        if (r != TGT_WORD(this, 0x3d4)) {
            TGT_ENTRIES(this)[i].w18 = 0;
        }
    }
}

// TgtMgr_FilterTargets__27RS2_Targetting_Manager_libsFv
#define FT(d) (*(unsigned long*)((char*)m_initVars + off + (d)))
void RS2_Targetting_Manager_libs::TgtMgr_FilterTargets() {
    unsigned long* L = lbl_1_bss_580;
    SCR2CPP_Context ctx(m_scr);
    unsigned long h;
    long off;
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
    *(vector*)((char*)m_initVars + 0x68) = vAvgUpdate(m_scr, ObjFromHandle(m_obj), *(MTH_tt_Matrix44*)((char*)m_initVars + 0x28), SightOfTgt((OBJ*)*(void**)((char*)m_initVars + 0x24)), vector(1.0f, 1.0f, 1.0f), SlowMotion_GetRealDT(m_scr, ObjFromHandle(m_obj)));
    for (long i = 0; i < TGT_COUNT(this); i++) {
        off = i * 0x1c;
        h = SCR_ObjRefResolve_C(FT(0x74));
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
        FT(0x84) = r24;
        long t19 = 0;
        long t20 = 0;
        long t24 = 0;
        if (TgtMgr_IsTargetActive(ObjFromHandle((void*)h))) {
            if (TgtMgr_IsTargetInLockingRange(ObjFromHandle((void*)h))) t24 = 1;
        }
        if (t24) {
            if (!TgtMgr_IsTargetDead(ObjFromHandle((void*)h))) t20 = 1;
        }
        if (t20) {
            if (TgtMgr_IsTargetVisible(ObjFromHandle((void*)h))) t19 = 1;
        }
        FT(0x88) = t19;
        MDF* mdf = OBJ_MDFGet_C((OBJ*)h, 0, 0);
        if ((FT(0x80) & 2) != 0 && FT(0x88) != 0) {
            if (r26 != 0) {
                if (FT(0x7c) != 0 || SCR_IsModel_C((SCR*)mdf, L[3]) || SCR_IsModel_C((SCR*)mdf, L[0])) {
                    if (FT(0x8c) == 0) r27 = 0;
                }
            } else {
                if (FT(0x8c) == 0) r27 = 0;
            }
        }
        unsigned long eh = FT(0x78);
        if (eh == TGT_WORD(this, 0x3d4)) {
            if (!SCR_IsModel_C((SCR*)mdf, L[4]) && !SCR_IsModel_C((SCR*)mdf, L[3]) &&
                !SCR_IsModel_C((SCR*)mdf, L[0]) && !SCR_IsModel_C((SCR*)mdf, L[5])) {
                float f29 = NormOf(PosOfO((OBJ*)h) - ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetOldPos());
                float f30 = NormOf(PosOfO((OBJ*)h) - ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetCurPos());
                float f31 = OBJ_Dist_C((OBJ*)*(void**)((char*)m_initVars + 0x20), (OBJ*)h);
                if (MTH_FloatMax_C(((TgtNat*)SCR_go_GetNativeObject((SCR*)mdf))->m6c(), 2.7f) > f31 || MTH_FloatNullToler_C(f29 - f30, 0.05f) != 0 || f29 >= f30) {
                    r28 = 1;
                }
            } else {
                r28 = 1;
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

#undef FT
