#include "ai2cpp/interfaces.h"
#include "ai2cpp/damage.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

struct ViD_tt_Stock_;
struct MDF;
struct DYN;
struct VIS;
struct SCR_tt_Function_;
extern void* lbl_1_bss_60;
extern void* lbl_1_bss_64;
object lbl_1_bss_68;  // constructed by this unit's static initializer (fn_1_1385C)
#define lbl_1_bss_68 (*(void**)&lbl_1_bss_68)
object lbl_1_bss_6C;  // constructed by this unit's static initializer (fn_1_1385C)
#define lbl_1_bss_6C (*(void**)&lbl_1_bss_6C)
void* LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);
void MDF_ControlApplySet_C(MDF* m, long v);
void OBJ_ControlApplySet_C(OBJ* o, long v);
void OBJ_ControlRenderSet_C(OBJ* o, long v);
void SCR_TrackChange_C(long a, SCR_tt_Function_* f);
OBJ* SCR_ObjMe_C();
void OBJ_HieSetFather_C(OBJ* a, OBJ* b);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_PosSet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_BankingGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightSet_C(OBJ* o, MTH_tt_Vector3* v, MTH_tt_Vector3* w);
MDF* OBJ_MDFGet_C(OBJ* o, long a, long b);
VIS* MATANIM_CreateInstanceAnim_C(VIS* v, long a);
void MDF_Reinit_C(MDF* m);
void DYN_SpeedSet_C(DYN* d, MTH_tt_Vector3* v);
void DYN_GravitySet_C(DYN* d, MTH_tt_Vector3* v);
void DYN_CrossableSet_C(DYN* d, long a, long b);
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
vector operator*(const vector& v, float f);
float MTH_FloatAbs_C(float f);
float MTH_VecAngle_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c);
float MTH_VecNorm_C(MTH_tt_Vector3* v);
void MTH_VecNormalize_C(MTH_tt_Vector3* in, MTH_tt_Vector3* out);

struct ZDE;
void OBJ_HorizonGet_C(OBJ* o, MTH_tt_Vector3* v);
float TIME_Get_C();
void ZDE_SetMinMax_C(ZDE* z, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void OBJ_ScaleSet_C(OBJ* o, float x, float y, float z);
void OBJ_PosSetCut_C(OBJ* o, MTH_tt_Vector3* v);
float MTH_FloatLimit_C(float v, float lo, float hi);
void MTH_VecRotate_C(MTH_tt_Vector3* a, float f, MTH_tt_Vector3* b, MTH_tt_Vector3* c);
void MATANIM_SUBTEX_SetInt_C(long a, long b, long c, long d, long e);
long OBJ_GetModifier(SCR* scr, object a, object b, unsigned long c);
OBJ* SCR_MainActorGet_C(long i);
class RS2_SfxManager_libs {
public:
    void SfxManager_Fx_Launch(object a, long b, object c, long d, object e, vector f, vector g, vector h, vector i, long j, float k, float l, long m);
};
class RS2_Pawn_Player_libs {
public:
    SCR* PawnPlr_GetController();
};
class RS2_PlayerController_libs {
public:
    object PC_GetLockedTarget();
};
struct SW_ObjFromHandle : object { SW_ObjFromHandle(OBJ* h) { m_handle = (void*)h; } };
inline object SW_ObjMe() { return SW_ObjFromHandle(SCR_ObjMe_C()); }
inline vector SW_PosOf(OBJ* o) { vector r; OBJ_PosGet_C(o, &r); return r; }
inline vector SW_SightOf(OBJ* o) { vector r; OBJ_SightGet_C(o, &r); return r; }
inline vector SW_BankOf(OBJ* o) { vector r; OBJ_BankingGet_C(o, &r); return r; }
inline vector SW_HorizonOf(OBJ* o) { vector r; OBJ_HorizonGet_C(o, &r); return r; }
inline float SW_Angle(vector& a, const vector& b, const vector& c) { return MTH_VecAngle_C(&a, (MTH_tt_Vector3*)&b, (MTH_tt_Vector3*)&c); }
inline void SW_SightSet(OBJ* o, const vector& a, const vector& b) { OBJ_SightSet_C(o, (MTH_tt_Vector3*)&a, (MTH_tt_Vector3*)&b); }
inline void SW_PosSetCut(OBJ* o, const vector& a) { OBJ_PosSetCut_C(o, (MTH_tt_Vector3*)&a); }
inline vector SW_Rotate(vector& a, float f, vector& b) { vector r; MTH_VecRotate_C(&a, f, &b, &r); return r; }
inline void SW_SetMinMax(ZDE* z, const vector& a, const vector& b) { ZDE_SetMinMax_C(z, (MTH_tt_Vector3*)&a, (MTH_tt_Vector3*)&b); }

class RS2_EnemyManager_libs {
public:
    long EnemyManager_GetEnemyActiveCount();
    object EnemyManager_GetEnemyActive(long i);
    void EnemyManager_NotifyPlayerPowerAction(object o, long a);
};

class RS2_PlrPower_Shockwave_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    void* m_vars;        // 0xC
    void* m_initVars;    // 0x10
    void* m_staticVars;  // 0x14
    void* m_fnInit;      // 0x18
    void* m_publicInit;  // 0x1C
    RS2_PlrPower_Shockwave_libs(SCR* scr);
    virtual ~RS2_PlrPower_Shockwave_libs();
    static void StaticInit();
    void Init(SCR* scr);
    static void TRIGGER_PlrPower_Shockwave_LastInit(void* self, ViD_tt_Stock_& stk);
    long PlrPower_Shockwave_LastInit(ViD_tt_Stock_& stk);
    void PlrPower_Shockwave_ResetDyn();
    long PlrPower_Shockwave_CheckNewNPC(object o);
    void PlrPower_Shockwave_RegisterNPC(object o);
    long PlrPower_Shockwave_CheckPosNPC(object o);
    void PlrPower_Shockwave_NotifyEnemyManagerStart();
    void PlrPower_Shockwave_NotifyEnemyManagerEnd();
    void PlrPower_Shockwave_FindBestNPCToAim();
    void PlrPower_Shockwave_CheckSightAndDust();
    void PlrPower_Shockwave_PlayHit();
    void PlrPower_Shockwave_Init(S_DamageContext ctx, vector a, vector b, vector c, float f1, float f2);
    void PlrPower_Shockwave_Launch();
    void PlrPower_Shockwave_End();
    vector PlrPower_Shockwave_GetSight();
    static void PlrPower_Shockwave_Functions_StaticInit();
    void* PlrPower_Shockwave_Functions_Init(SCR* scr);
    static void PlrPower_Shockwave_Public_StaticInit();
    void* PlrPower_Shockwave_Public_Init(SCR* scr);
};

RS2_PlrPower_Shockwave_libs::RS2_PlrPower_Shockwave_libs(SCR* scr) {
    Damage_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_fnInit = PlrPower_Shockwave_Functions_Init(scr);
    m_publicInit = PlrPower_Shockwave_Public_Init(scr);
}
RS2_PlrPower_Shockwave_libs::~RS2_PlrPower_Shockwave_libs() {}
void RS2_PlrPower_Shockwave_libs::StaticInit() {
    PlrPower_Shockwave_Functions_StaticInit();
    PlrPower_Shockwave_Public_StaticInit();
}
void RS2_PlrPower_Shockwave_libs::Init(SCR* scr) {
    m_fnInit = PlrPower_Shockwave_Functions_Init(scr);
    m_publicInit = PlrPower_Shockwave_Public_Init(scr);
}
// NONMATCHING: 92% constant materialization / store order (lis r4 0x1000 scheduled after the third call)
void RS2_PlrPower_Shockwave_libs::PlrPower_Shockwave_Functions_StaticInit() {
    unsigned long* b = (unsigned long*)&lbl_1_bss_60;
    b[3] = (unsigned long)LOA_pt_KeySearchRealAddress(0x3c301c59, 0);
    b[2] = (unsigned long)LOA_pt_KeySearchRealAddress(0x3c301c55, 0);
    b[1] = (unsigned long)LOA_pt_KeySearchRealAddress(0x1d301a86, 0);
    unsigned long k = 0x10000000;
    b[0] = k + 0x4cd;
}
void* RS2_PlrPower_Shockwave_libs::PlrPower_Shockwave_Functions_Init(SCR* scr) { return 0; }
void RS2_PlrPower_Shockwave_libs::PlrPower_Shockwave_Public_StaticInit() {}
void* RS2_PlrPower_Shockwave_libs::PlrPower_Shockwave_Public_Init(SCR* scr) { return 0; }
void RS2_PlrPower_Shockwave_libs::TRIGGER_PlrPower_Shockwave_LastInit(void* self, ViD_tt_Stock_& stk) {
    ((RS2_PlrPower_Shockwave_libs*)self)->PlrPower_Shockwave_LastInit(stk);
}
long RS2_PlrPower_Shockwave_libs::PlrPower_Shockwave_LastInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    MDF_ControlApplySet_C((MDF*)m_scr, 0);
    FLD(void*, m_initVars, 0xb8) = lbl_1_bss_68;
    OBJ* o1 = FLD(OBJ*, m_initVars, 0xb8);
    OBJ_HieSetFather_C(o1, SCR_ObjMe_C());
    MTH_tt_Vector3 pos;
    OBJ_PosGet_C(m_obj, &pos);
    OBJ_PosSet_C(FLD(OBJ*, m_initVars, 0xb8), &pos);
    MTH_tt_Vector3 sight;
    MTH_tt_Vector3 bank;
    OBJ_BankingGet_C(m_obj, &bank);
    OBJ_SightGet_C(m_obj, &sight);
    OBJ_SightSet_C(FLD(OBJ*, m_initVars, 0xb8), &sight, &bank);
    OBJ_ControlRenderSet_C(FLD(OBJ*, m_initVars, 0xb8), 0);
    FLD(void*, m_initVars, 0xdc) = MATANIM_CreateInstanceAnim_C((VIS*)OBJ_MDFGet_C(FLD(OBJ*, m_initVars, 0xb8), 3, 0), 0);
    FLD(void*, m_initVars, 0xbc) = lbl_1_bss_6C;
    OBJ* o2 = FLD(OBJ*, m_initVars, 0xbc);
    OBJ_HieSetFather_C(o2, SCR_ObjMe_C());
    MTH_tt_Vector3 pos2;
    OBJ_PosGet_C(m_obj, &pos2);
    OBJ_PosSet_C(FLD(OBJ*, m_initVars, 0xbc), &pos2);
    MTH_tt_Vector3 sight2;
    MTH_tt_Vector3 bank2;
    OBJ_BankingGet_C(m_obj, &bank2);
    OBJ_SightGet_C(m_obj, &sight2);
    OBJ_SightSet_C(FLD(OBJ*, m_initVars, 0xbc), &sight2, &bank2);
    OBJ_ControlRenderSet_C(FLD(OBJ*, m_initVars, 0xbc), 0);
    FLD(void*, m_initVars, 0xe0) = MATANIM_CreateInstanceAnim_C((VIS*)OBJ_MDFGet_C(FLD(OBJ*, m_initVars, 0xbc), 3, 0), 0);
    FLD(void*, m_initVars, 0x100) = OBJ_MDFGet_C(m_obj, 0x15, 0);
    MDF_ControlApplySet_C(FLD(MDF*, m_initVars, 0x100), 0);
    OBJ_ControlApplySet_C(m_obj, 0);
    return 0;
}
// NONMATCHING: 99% stack slot assignment of the local vectors
void RS2_PlrPower_Shockwave_libs::PlrPower_Shockwave_ResetDyn() {
    SCR2CPP_Context ctx(m_scr);
    MDF_Reinit_C(FLD(MDF*, m_initVars, 0x100));
    vector sight;
    OBJ_SightGet_C(m_obj, &sight);
    float ratio = FLD(float, m_initVars, 0x10) / FLD(float, m_initVars, 0xc);
    vector speed = sight * ratio;
    DYN_SpeedSet_C(FLD(DYN*, m_initVars, 0x100), &speed);
    vector grav(0.0f, 0.0f, 0.0f);
    DYN_GravitySet_C(FLD(DYN*, m_initVars, 0x100), &grav);
    DYN_CrossableSet_C(FLD(DYN*, m_initVars, 0x100), 1, 0);
}
// NONMATCHING: 99% loop register allocation (initVars kept in r6 instead of r5)
long RS2_PlrPower_Shockwave_libs::PlrPower_Shockwave_CheckNewNPC(object o) {
    SCR2CPP_Context ctx(m_scr);
    long n = FLD(long, m_initVars, 0x18);
    for (long i = 0; i < n; i++) {
        if (FLD(unsigned long, m_initVars, 0xc0 + i * 4) == (unsigned long)o.m_handle) {
            return 0;
        }
    }
    return 1;
}
void RS2_PlrPower_Shockwave_libs::PlrPower_Shockwave_RegisterNPC(object o) {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, (char*)m_initVars + FLD(long, m_initVars, 0x18) * 4, 0xc0) = (long)o.m_handle;
    FLD(long, m_initVars, 0x18) = FLD(long, m_initVars, 0x18) + 1;
}
// NONMATCHING: 99% stack slot assignment of the local vectors
long RS2_PlrPower_Shockwave_libs::PlrPower_Shockwave_CheckPosNPC(object o) {
    SCR2CPP_Context ctx(m_scr);
    vector p;
    vector d;
    OBJ_PosGet_C((OBJ*)o.m_handle, &p);
    d = p - *(vector*)((char*)m_initVars + 0x1c);
    vector up(0.0f, 0.0f, 1.0f);
    float ang = MTH_FloatAbs_C(MTH_VecAngle_C((MTH_tt_Vector3*)((char*)m_initVars + 0x28), &d, &up));
    float len = MTH_VecNorm_C(&d);
    if (len > 30.0f) {
        return 0;
    }
    if (ang > 0.52359879f) {
        return 0;
    }
    return 1;
}
void RS2_PlrPower_Shockwave_libs::PlrPower_Shockwave_NotifyEnemyManagerStart() {
    SCR2CPP_Context ctx(m_scr);
    long n = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_GetEnemyActiveCount();
    for (long i = 0; i < n; i++) {
        object o = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_GetEnemyActive(i);
        ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_NotifyPlayerPowerAction(o, 0x12);
    }
}
// NONMATCHING: 99% stack frame size (0x40 vs 0x30)
void RS2_PlrPower_Shockwave_libs::PlrPower_Shockwave_NotifyEnemyManagerEnd() {
    SCR2CPP_Context ctx(m_scr);
    long n = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_GetEnemyActiveCount();
    object t = *(object*)((char*)m_initVars + 0xf4);
    long act = 0x13 + (PlrPower_Shockwave_CheckNewNPC(t) != 0);
    for (long i = 0; i < n; i++) {
        object o = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_GetEnemyActive(i);
        ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_NotifyPlayerPowerAction(o, act);
    }
}
// NONMATCHING: 94% float register assignment (aimScale/minDist) and loop-local stack slot order
void RS2_PlrPower_Shockwave_libs::PlrPower_Shockwave_FindBestNPCToAim() {
    SCR2CPP_Context ctx(m_scr);
    long count = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_GetEnemyActiveCount();
    float minLimit = -368.39251708984375f;
    float minDist = 99.0f;

    long best = 0;
    vector dir;
    long i = 0;
    float aimScale = 1.2f;
    for (; i < count; i++) {
        object tmp = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e7c)))->EnemyManager_GetEnemyActive(i);
        unsigned long h = (unsigned long)tmp.m_handle;
        vector pos;
        OBJ_PosGet_C((OBJ*)tmp.m_handle, &pos);
        vector t58 = pos - *(vector*)((char*)m_initVars + 0x1c);
        vector n64;
        MTH_VecNormalize_C(&t58, &n64);
        dir = n64;
        MTH_tt_Vector3 sight;
        MTH_tt_Vector3 bank;
        OBJ_BankingGet_C(m_obj, &bank);
        OBJ_SightGet_C(m_obj, &sight);
        float a = MTH_VecAngle_C(&dir, &sight, &bank);
        if ((unsigned long)h == FLD(unsigned long, m_initVars, 0xf4)) {
            a = a / aimScale;
        }
        float absA = MTH_FloatAbs_C(a);
        if (absA < minDist) {
            object t8 = *(object*)&h;
            if (PlrPower_Shockwave_CheckPosNPC(t8)) {
                best = (long)h;
                minDist = absA;
            }
        }
    }
    if (minDist <= minLimit && best != 0) {
        vector pos2;
        OBJ_PosGet_C((OBJ*)best, &pos2);
        vector t1c = pos2 - *(vector*)((char*)m_initVars + 0x1c);
        vector n28;
        MTH_VecNormalize_C(&t1c, &n28);
        dir = n28;
        OBJ_SightSet_C(m_obj, &dir, (MTH_tt_Vector3*)((char*)m_initVars + 0x34));
    }
}
// NONMATCHING: 99.3% the original inlines the vector negation (fneg+ctor) as a temp below the other
// temps; our compiler refuses to inline any 3-negation wrapper, so it is a named local here (stack slots)
void RS2_PlrPower_Shockwave_libs::PlrPower_Shockwave_CheckSightAndDust() {
    SCR2CPP_Context ctx(m_scr);
    vector sight;
    OBJ_SightGet_C(m_obj, &sight);
    if (sight.z < 0.08f) {
        sight.z = 0.0f;
        SW_SightSet(m_obj, sight, vector(0.0f, 0.0f, 1.0f));
    }
    if (MTH_FloatAbs_C(sight.z) < 0.2f) {
        if (1.0f == FLD(float, m_initVars, 0xe8)) {
            ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e90)))
                ->SfxManager_Fx_Launch(SW_ObjMe(), 0x4000a, object(), -1, *(object*)((char*)m_initVars + 0xb4),
                    SW_PosOf(m_obj), SW_SightOf(m_obj), SW_BankOf(m_obj), vector(0.0f, 0.0f, 0.0f), 1, 1.0f, 1.0f, 0);
        }
        if (MTH_FloatAbs_C(SW_Angle(sight, SW_SightOf(m_obj), SW_HorizonOf(m_obj))) < 0.2617994f) {
            vector n(-((vector*)m_initVars)->x, -((vector*)m_initVars)->y, -((vector*)m_initVars)->z);
            ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e90)))
                ->SfxManager_Fx_Launch(SW_ObjMe(), 0x40009, object(), -1, SW_ObjMe(),
                    SW_PosOf(m_obj), SW_SightOf(m_obj), SW_BankOf(m_obj), n, 1, 1.0f, 1.0f, 0);
        }
    }
}
void RS2_PlrPower_Shockwave_libs::PlrPower_Shockwave_PlayHit() {
    SCR2CPP_Context ctx(m_scr);
    vector pos;
    if (FLD(OBJ*, m_initVars, 0xec) == 0) {
        FLD(OBJ*, m_initVars, 0xec) = SCR_ObjMe_C();
        pos = SW_PosOf(m_obj);
    } else {
        pos = SW_PosOf(FLD(OBJ*, m_initVars, 0xec)) + *(vector*)m_initVars;
    }
    if (FLD(long, m_initVars, 0x58) == 4) {
        ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e90)))
            ->SfxManager_Fx_Launch(SW_ObjMe(), 0x30000, object(), -1, SW_ObjMe(),
                pos, SW_SightOf(m_obj), SW_BankOf(m_obj), vector(0.0f, 0.0f, 0.0f), 0, 1.0f, 0.8f, 0);
    } else if (FLD(long, m_initVars, 0x58) != 1) {
        ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e90)))
            ->SfxManager_Fx_Launch(SW_ObjMe(), 0x30000, object(), -1, SW_ObjMe(),
                pos, SW_SightOf(m_obj), SW_BankOf(m_obj), vector(0.0f, 0.0f, 0.0f), 0, 1.0f, 0.2f, 0);
    }
}
void RS2_PlrPower_Shockwave_libs::PlrPower_Shockwave_Init(S_DamageContext dc, vector a, vector b, vector c, float f1, float f2) {
    SCR2CPP_Context ctx(m_scr);
    *(vector*)((char*)m_initVars + 0x1c) = a;
    *(vector*)((char*)m_initVars + 0x28) = b;
    *(vector*)((char*)m_initVars + 0x34) = c;
    S_DamageContext& d = *(S_DamageContext*)((char*)m_initVars + 0x40);
    d.o0.m_handle = dc.o0.m_handle; d.w04 = dc.w04; d.w08 = dc.w08; d.w0C = dc.w0C; d.w10 = dc.w10; d.w14 = dc.w14;
    d.w18 = dc.w18; d.w1C = dc.w1C; d.w20 = dc.w20; d.w24 = dc.w24; d.w28 = dc.w28; d.w2C = dc.w2C;
    d.f30 = dc.f30; d.f34 = dc.f34; d.f38 = dc.f38; d.f3C = dc.f3C;
    d.v40 = dc.v40; d.v4C = dc.v4C; d.v58 = dc.v58;
    d.f64 = dc.f64; d.w68 = dc.w68; d.w6C = dc.w6C; d.result = dc.result;
    if (TIME_Get_C() - FLD(float, m_initVars, 0xf8) < 1.5f) {
        FLD(long, m_initVars, 0xfc)++;
        if (FLD(long, m_initVars, 0xfc) > 2) {
            FLD(long, m_initVars, 0x58) = 1;
        }
    } else {
        FLD(long, m_initVars, 0xfc) = 0;
    }
    FLD(float, m_initVars, 0xf8) = TIME_Get_C();
    if (FLD(long, m_initVars, 0x58) == 4) {
        FLD(float, m_initVars, 0xc) = 0.2f;
        FLD(float, m_initVars, 0x10) = 30.0f * f2;
        FLD(float, m_initVars, 0xe8) = 1.0f;
        FLD(long, m_initVars, 0xb4) = FLD(long, m_initVars, 0xb8);
        FLD(long, m_initVars, 0xd8) = FLD(long, m_initVars, 0xdc);
        OBJ_ControlRenderSet_C(FLD(OBJ*, m_initVars, 0xbc), 0);
        SW_SetMinMax((ZDE*)OBJ_MDFGet_C(m_obj, 0x13, 0), vector(-1.0f, -22.0f, -1.0f), vector(1.0f, 0.0f, 1.0f));
    } else {
        FLD(float, m_initVars, 0xc) = 0.1f;
        FLD(float, m_initVars, 0x10) = 12.0f * f2;
        FLD(float, m_initVars, 0xe8) = 0.5f;
        FLD(long, m_initVars, 0xb4) = FLD(long, m_initVars, 0xbc);
        FLD(long, m_initVars, 0xd8) = FLD(long, m_initVars, 0xe0);
        OBJ_ControlRenderSet_C(FLD(OBJ*, m_initVars, 0xb8), 0);
        SW_SetMinMax((ZDE*)OBJ_MDFGet_C(m_obj, 0x13, 0), vector(-0.25f, -15.0f, -0.25f), vector(0.25f, 0.0f, 0.25f));
    }
    OBJ_ScaleSet_C(FLD(OBJ*, m_initVars, 0xb4), FLD(float, m_initVars, 0xe8), FLD(float, m_initVars, 0xe8), FLD(float, m_initVars, 0xe8));
    FLD(float, m_initVars, 0x14) = 0.0f;
    FLD(long, m_initVars, 0x18) = 0;
    FLD(float, m_initVars, 0xf0) = 0.0f;
    FLD(long, m_initVars, 0xe4) = 0;
    FLD(long, m_initVars, 0xec) = 0;
    SW_PosSetCut(m_obj, a + *(vector*)m_initVars);
    if (f1 < -0.2f) {
        FLD(long, m_initVars, 0x54) = 0x40;
    } else if (f1 > 0.4f) {
        FLD(long, m_initVars, 0x54) = 0x80;
    } else {
        FLD(long, m_initVars, 0x54) = 2;
    }
    f1 = f1 / 0.7f;
    object tgt = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(SCR_MainActorGet_C(0), 0, 0)))->PawnPlr_GetController()))->PC_GetLockedTarget();
    long ok = 0;
    if (tgt.m_handle != 0) {
        ok = OBJ_GetModifier(m_scr, *(object*)&m_obj, tgt, (unsigned long)lbl_1_bss_60);
    }
    if (ok) {
        FLD(long, m_initVars, 0xf4) = (long)tgt.m_handle;
    } else {
        FLD(long, m_initVars, 0xf4) = 0;
    }
    SW_SightSet(m_obj, SW_Rotate(b, 0.44879895f * MTH_FloatLimit_C(f1, -1.0f, 1.0f), c), c);
    *(vector*)((char*)m_initVars + 0x28) = SW_SightOf(m_obj);
    MATANIM_SUBTEX_SetInt_C(FLD(long, m_initVars, 0xd8), 0, 0, 1, -1);
    MATANIM_SUBTEX_SetInt_C(FLD(long, m_initVars, 0xd8), 0, 1, 1, -1);
    MATANIM_SUBTEX_SetInt_C(FLD(long, m_initVars, 0xd8), 0, 2, 1, -1);
    for (long i = 0; i < 6; i++) {
        ((long*)((char*)m_initVars + 0xc0))[i] = 0;
    }
    PlrPower_Shockwave_FindBestNPCToAim();
    *(vector*)((char*)m_initVars + 0x8c) = SW_SightOf(m_obj) * FLD(float, m_initVars, 0x10);
}
void RS2_PlrPower_Shockwave_libs::PlrPower_Shockwave_Launch() {
    SCR2CPP_Context ctx(m_scr);
    PlrPower_Shockwave_CheckSightAndDust();
    PlrPower_Shockwave_NotifyEnemyManagerStart();
    PlrPower_Shockwave_ResetDyn();
    MDF_ControlApplySet_C(FLD(MDF*, m_initVars, 0x100), 1);
    OBJ_ControlApplySet_C(m_obj, 1);
    SCR_TrackChange_C(0, (SCR_tt_Function_*)lbl_1_bss_64);
    MDF_ControlApplySet_C((MDF*)m_scr, 1);
    OBJ_ControlRenderSet_C(FLD(OBJ*, m_initVars, 0xb4), 1);
}
void RS2_PlrPower_Shockwave_libs::PlrPower_Shockwave_End() {
    SCR2CPP_Context ctx(m_scr);
    PlrPower_Shockwave_NotifyEnemyManagerEnd();
    MDF_ControlApplySet_C(FLD(MDF*, m_initVars, 0x100), 0);
}
vector RS2_PlrPower_Shockwave_libs::PlrPower_Shockwave_GetSight() {
    SCR2CPP_Context ctx(m_scr);
    return *(vector*)((char*)m_initVars + 0x28);
}
