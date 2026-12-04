#pragma pool_data on
#pragma merge_float_consts on
#include "ai2cpp/damage.h"
#include "ai2cpp/interfaces.h"
#include "ai2cpp/vector_ops.h"

struct MDF;
struct COB;
struct SNK;
struct ViD_tt_Stock_ { char pad[0x10]; };
struct SCR_tt_Signal_ { long a, b, c; char pad[0x54 - 12]; };
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };

long SCR_ObjMe_C();
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
void* LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);
long SCR_CBAdd_C(SCR* scr, long n, SCR_tt_Signal_* sig);
long SCR_CreateSignal(SCR* scr, char* name, long (*cb)(void*, ViD_tt_Stock_&));
void MDF_ControlApplySet_C(MDF* m, long v);
void MDF_ControlRenderSet_C(MDF* m, long v);
void MDF_IDSet_C(MDF* m, long v);
void COB_SetRaycastSensitive_C(MDF* m, long a, long b);
void COB_CrossableSet_C(COB* c, long a, long b);
MDF* OBJ_MDFGet_C(OBJ* o, long a, long b);

// This unit's .bss, in address order; the objects are constructed by its static initializer (fn_1_1BF7C8).
object lbl_1_bss_A68;
object lbl_1_bss_A6C;
object lbl_1_bss_A70;
void OBJ_ControlApplySet_C(OBJ* o, long v);
void OBJ_ControlRenderSet_C(OBJ* o, long v);
long OBJ_IsApply_C(OBJ* o);
long OBJ_IsRender_C(OBJ* o);
long MDF_IsApply_C(MDF* m);
long MDF_IsRender_C(MDF* m);
void SND_Play_C(SNK* s, long a, OBJ* o, long b);
long MTH_IntRand_C(long a, long b);
class RS2_PickUpManager_libs { public: void PickUpManager_SetPickUpDelayed(float f); void PickUpManager_Use(object a, long b, long c, long d, long e, float f, object g, object h, long i); };
class RS2_StatManager_libs { public: void StatManager_NotifySheriffStarShot(); };
class RS2_AutoTracking_libs { public: void RS2_AutoTracking_Notify_SheriffStarShot(); };

class RS2_SfxManager_libs {
public:
    void SfxManager_RemoveBreakable(object o);
    void SfxManager_Fx_Fire_AtFather(object a, long b, object c, object d);
    long SfxManager_Fx_GetImpactSfxType(long a, long b);
    long SfxManager_Fx_Launch(object a, long b, object c, long d, object e, vector f, vector g, vector h, vector i, long j, float k, float l, long m);
};
class RS2_Pawn_Player_libs {
public:
    SCR* PawnPlr_GetController();
};
class RS2_PlayerController_libs {
public:
    MDF* PC_GetCamera();
};
OBJ* SCR_MainActorGet_C(long);
long MTH_VecNullEpsilon_C(MTH_tt_Vector3* v);
void MTH_VecNormalize_C(MTH_tt_Vector3* a, MTH_tt_Vector3* r);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
OBJ* MDF_OwnerGet_C(MDF* m);
MDF* OBJ_MDFGet_C(OBJ* o, long a, long b);

// Actor base (declared only, defined in another translation unit)
class RS2_Actor_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    void* m_vars;   // 0xC
    void* m_initVars;   // 0x10
    void* m_staticVars;   // 0x14
    char m_pad18[0xC];   // unknown members up to 0x24
    RS2_Actor_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Actor_libs();
    virtual long Actor_IsActive();
    virtual long Actor_IsDead();
    virtual float Actor_GetHealth();
    virtual void Actor_SetHealth(long);
    virtual long Actor_GetAutoDamageFromSlash();
    virtual void Actor_Activate(long);
    virtual void Actor_TakeDamage(S_DamageContext);
    virtual void Actor_DamageContextOut_Reset();
    virtual void Actor_DamageContextOut_SetResult(long);
    virtual long Actor_DamageContextIn_GetResult();
    virtual void Actor_SetGameMatId(long);
    virtual vector Actor_GetPosition();
    virtual vector Actor_GetSpecialMoveStartPos();
    virtual vector Actor_GetLookAtPos();
    virtual vector Actor_GetPointingZoneCenter();
    virtual vector Actor_GetTargettingFeedbackCenter();
    virtual long Actor_CanFeedbackTargetting();
    virtual float Actor_GetSnapDistance();
    virtual float Actor_GetColDistance();
    virtual float Actor_GetAutoLockingRange();
    virtual float Actor_GetPointingZoneRadius();
    virtual float Actor_GetCursorAttractionPower();
    virtual long Actor_IsPlayerDetected();
    virtual float Actor_GetTimeOfDeath();
    virtual float Actor_GetDeathLatency();
    virtual long Actor_GetNumImpactAreas();
    virtual object Actor_GetImpactAreaObject(long);
    virtual object Actor_GetHeadImpactAreaObject();
    virtual long Actor_IsFightingTarget();
    virtual float Actor_GetShootAssistRange();
    virtual long Actor_HasToCheckWall();
    virtual float Actor_GetLastCheckWall();
    virtual void Actor_SetLastCheckWall(float);
    long Actor_Base_Init(SCR*);
    static void Actor_Base_StaticInit();
    void Actor_DEBUG_DoNotCall();
    long Actor_Public_Init(SCR*);
    static void Actor_Public_StaticInit();
    long Actor_Triggers_Init(SCR*);
    static void Actor_Triggers_StaticInit();
    void TExec_Activate(ViD_tt_Stock_&);
    long TExec_GiveDamage(ViD_tt_Stock_&);
    long TExec_RegisterForTargetting(ViD_tt_Stock_&);
    void TExec_SetCurrentHealth(ViD_tt_Stock_&);
    static long TRIGGER_TExec_Activate(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_GiveDamage(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_RegisterForTargetting(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_SetCurrentHealth(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_IsActive(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_IsDead(void*, ViD_tt_Stock_&);
    long TTest_IsActive(ViD_tt_Stock_&);
    long TTest_IsDead(ViD_tt_Stock_&);
};

class RS2_Actor : public RS2_Actor_libs {
public:
    void* m_vars;   // 0x24
    void* m_initVars;   // 0x28
    void* m_staticVars;   // 0x2C
    RS2_Actor(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Actor();
    static RS2_Actor* Create(SCR*);
};

class RS2_Breakable_Fake_libs : public RS2_Actor, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0x34
    void* m_initVars;   // 0x38
    void* m_staticVars;   // 0x3C
    long m_f40;   // 0x40 (Breakable_Fake_Functions_Init)
    long m_f44;   // 0x44 (Breakable_Fake_CheckPoint_Init)
    long m_f48;   // 0x48 (Breakable_Fake_Public_Init)
    RS2_Breakable_Fake_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Breakable_Fake_libs();
    virtual long Actor_IsDead();
    virtual void Actor_TakeDamage(S_DamageContext);
    virtual void Actor_SetGameMatId(long);
    virtual void BreakableFake_Init();
    virtual void BreakableFake_PlaySfx();
    virtual long Breakable_Fake_IsDashable();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    long BreakableFake_Destroy(ViD_tt_Stock_&);
    long BreakableFake_LastInit(ViD_tt_Stock_&);
    long BreakableFake_OnUnload(ViD_tt_Stock_&);
    void BreakableFake_PlayImpact(S_DamageContext);
    long Breakable_Fake_CheckPoint_Init(SCR*);
    static void Breakable_Fake_CheckPoint_StaticInit();
    void Breakable_Fake_Destroy();
    long Breakable_Fake_Functions_Init(SCR*);
    static void Breakable_Fake_Functions_StaticInit();
    long Breakable_Fake_Public_Init(SCR*);
    static void Breakable_Fake_Public_StaticInit();
    static long TRIGGER_BreakableFake_Destroy(void*, ViD_tt_Stock_&);
    static long TRIGGER_BreakableFake_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_BreakableFake_OnUnload(void*, ViD_tt_Stock_&);
};

// BreakableFake_OnUnload__23RS2_Breakable_Fake_libsFR13ViD_tt_Stock_
long RS2_Breakable_Fake_libs::BreakableFake_OnUnload(ViD_tt_Stock_&) {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90)))->SfxManager_RemoveBreakable(ObjMe());
    return 1;
}

// BreakableFake_LastInit__23RS2_Breakable_Fake_libsFR13ViD_tt_Stock_
static char lbl_1_rodata_9B28[] = "BreakableFake_OnUnload";
long RS2_Breakable_Fake_libs::BreakableFake_LastInit(ViD_tt_Stock_&) {
    SCR2CPP_Context ctx(m_scr);
    BreakableFake_Init();
    SCR_tt_Signal_ sig;
    ((long (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(&sig, m_scr, lbl_1_rodata_9B28, &RS2_Breakable_Fake_libs::TRIGGER_BreakableFake_OnUnload);
    long n = 0xE0000;
    SCR_CBAdd_C(m_scr, n - 1, &sig);
    return 1;
}

// BreakableFake_PlaySfx__23RS2_Breakable_Fake_libsFv
void RS2_Breakable_Fake_libs::BreakableFake_PlaySfx() {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90)))->SfxManager_Fx_Fire_AtFather(ObjMe(), *(long*)((char*)m_initVars + 8), object(), ObjMe());
}

// Actor_TakeDamage__23RS2_Breakable_Fake_libsF15S_DamageContext
// NONMATCHING: 98.1% register allocation only (pooled bss now; K[2] load scheduled one slot later): target K base r31 / src+o r30 (ours r30 / r31, o r27), m_vars ptr/value r4/r3 swapped
#define BF_IV(o) (*(unsigned long*)((char*)m_initVars + (o)))
inline OBJ* BF_KAt(OBJ** K, long i) { return K[i]; }
#define BF_PICKUP() ((RS2_PickUpManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(BF_KAt(K, 2), 0, 0)))
void RS2_Breakable_Fake_libs::Actor_TakeDamage(S_DamageContext c) {
    OBJ** K = (OBJ**)&lbl_1_bss_A68;
    long src;
    SCR2CPP_Context ctx(m_scr);
    BreakableFake_PlayImpact(c);
    long v = *(long*)m_vars;
    if ((v & 1) || (v & 4)) {
        *(long*)m_vars = v & ~1;
        if (BF_IV(4) & 1) {
            MDF_ControlRenderSet_C(OBJ_MDFGet_C(m_obj, 3, 0), 0);
            MDF_ControlRenderSet_C(OBJ_MDFGet_C(m_obj, 3, 1), 1);
        }
        if (BF_IV(4) & 2) {
            MDF_ControlRenderSet_C(OBJ_MDFGet_C(m_obj, 3, 0), 0);
        }
        if (BF_IV(4) & 4) {
            MDF* m = OBJ_MDFGet_C(m_obj, 0x14, 0);
            MDF_ControlApplySet_C(m, 0);
            MDF_IDSet_C(m, 0);
            COB_SetRaycastSensitive_C(m, 0, 0);
        }
        if (BF_IV(4) & 8) {
            MDF* m = OBJ_MDFGet_C(m_obj, 0x14, 1);
            MDF_ControlApplySet_C(m, 0);
            MDF_IDSet_C(m, 0);
            COB_SetRaycastSensitive_C(m, 0, 0);
        }
        if ((BF_IV(4) & 0x20) && (BF_IV(4) & 0x800)) {
            MDF* m = OBJ_MDFGet_C(m_obj, 0x14, 1);
            MDF_ControlApplySet_C(m, 1);
            MDF_IDSet_C(m, 0x17);
            COB_SetRaycastSensitive_C(m, 1, 1);
        } else if (BF_IV(4) & 0x800) {
            MDF* m = OBJ_MDFGet_C(m_obj, 0x14, 1);
            MDF_ControlApplySet_C(m, 0);
            MDF_IDSet_C(m, 0x17);
            COB_SetRaycastSensitive_C(m, 1, 1);
        } else if (BF_IV(4) & 0x20) {
            MDF* m = OBJ_MDFGet_C(m_obj, 0x14, 1);
            MDF_ControlApplySet_C(m, 1);
            MDF_IDSet_C(m, 0);
            COB_SetRaycastSensitive_C(m, 0, 0);
        }
        if (BF_IV(4) & 0x10000000) {
            MDF* m = OBJ_MDFGet_C(m_obj, 0x14, 2);
            MDF_ControlApplySet_C(m, 0);
            MDF_IDSet_C(m, 0x17);
            COB_SetRaycastSensitive_C(m, 1, 1);
        }
        if (BF_IV(4) & 0x200) {
            MDF_ControlApplySet_C(OBJ_MDFGet_C(m_obj, 0x13, 0), 0);
        }
        if (BF_IV(4) & 0x10) {
            if (OBJ_MDFGet_C(m_obj, 0x16, 0)) {
                src = (long)m_obj;
                SND_Play_C((SNK*)OBJ_MDFGet_C((OBJ*)src, 0x16, 0), 0, (OBJ*)SCR_ObjMe_C(), 0);
            }
        }
        if (!(*(long*)m_vars & 4)) {
            *(long*)m_vars &= ~4;
            if (BF_IV(8)) BreakableFake_PlaySfx();
            float scale = 2.0f;
            long cnt = 8;
            if (BF_IV(4) & 0x8000) src = BF_IV(0xC);
            else src = SCR_ObjMe_C();
            if (BF_IV(4) & 0x1000) {
                if (BF_IV(4) & 2) { cnt = 9; scale = 0.04f; }
                BF_PICKUP()->PickUpManager_SetPickUpDelayed(0.0f);
                BF_PICKUP()->PickUpManager_Use(ObjMe(), 1, MTH_IntRand_C(6, 8), 1, cnt, scale, ObjFromHandle(src), object(), 1);
            } else if (BF_IV(4) & 0x2000) {
                if (BF_IV(4) & 2) { cnt = 9; scale = 0.04f; }
                BF_PICKUP()->PickUpManager_SetPickUpDelayed(0.0f);
                BF_PICKUP()->PickUpManager_Use(ObjMe(), 1, MTH_IntRand_C(0x28, 0x32), 1, cnt, scale, ObjFromHandle(src), object(), 1);
            } else if (BF_IV(4) & 0x4000) {
                BF_PICKUP()->PickUpManager_SetPickUpDelayed(0.0f);
                BF_PICKUP()->PickUpManager_Use(ObjMe(), 1, MTH_IntRand_C(0x96, 0xc8), 1, cnt, scale, ObjFromHandle(src), object(), 1);
            }
            if (BF_IV(4) & 0x80000) {
                ((RS2_StatManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(K[1], 0, 0)))->StatManager_NotifySheriffStarShot();
                ((RS2_AutoTracking_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(K[0], 0, 0)))->RS2_AutoTracking_Notify_SheriffStarShot();
            }
        }
    }
}
#undef BF_PICKUP
#undef BF_IV

// Actor_SetGameMatId__23RS2_Breakable_Fake_libsFl
void RS2_Breakable_Fake_libs::Actor_SetGameMatId(long id) {
    SCR2CPP_Context ctx(m_scr);
    long* p = (long*)m_vars;
    *p = (*p & 0x0FFFFFFF) + (id << 28);
}

// Actor_IsDead__23RS2_Breakable_Fake_libsFv
long RS2_Breakable_Fake_libs::Actor_IsDead() {
    SCR2CPP_Context ctx(m_scr);
    return !(*(long*)m_vars & 1);
}

// Breakable_Fake_IsDashable__23RS2_Breakable_Fake_libsFv
long RS2_Breakable_Fake_libs::Breakable_Fake_IsDashable() {
    SCR2CPP_Context ctx(m_scr);
    return 1;
}

// BreakableFake_Destroy__23RS2_Breakable_Fake_libsFR13ViD_tt_Stock_
long RS2_Breakable_Fake_libs::BreakableFake_Destroy(ViD_tt_Stock_&) {
    SCR2CPP_Context ctx(m_scr);
    S_DamageContext c88;
    ((Damage_LIB*)this)->Actor_DamageContext_Reset(c88);
    *(long*)m_vars |= 2;
    Actor_TakeDamage(c88);
    return 1;
}

// Breakable_Fake_Destroy__23RS2_Breakable_Fake_libsFv
void RS2_Breakable_Fake_libs::Breakable_Fake_Destroy() {
    SCR2CPP_Context ctx(m_scr);
    S_DamageContext c88;
    ((Damage_LIB*)this)->Actor_DamageContext_Reset(c88);
    *(long*)m_vars |= 2;
    Actor_TakeDamage(c88);
}

// TRIGGER_BreakableFake_OnUnload__23RS2_Breakable_Fake_libsFPvR13ViD_tt_Stock_
long RS2_Breakable_Fake_libs::TRIGGER_BreakableFake_OnUnload(void* self, ViD_tt_Stock_& s) {
    return ((RS2_Breakable_Fake_libs*)self)->BreakableFake_OnUnload(s);
}

// TRIGGER_BreakableFake_LastInit__23RS2_Breakable_Fake_libsFPvR13ViD_tt_Stock_
long RS2_Breakable_Fake_libs::TRIGGER_BreakableFake_LastInit(void* self, ViD_tt_Stock_& s) {
    return ((RS2_Breakable_Fake_libs*)self)->BreakableFake_LastInit(s);
}

// TRIGGER_BreakableFake_Destroy__23RS2_Breakable_Fake_libsFPvR13ViD_tt_Stock_
long RS2_Breakable_Fake_libs::TRIGGER_BreakableFake_Destroy(void* self, ViD_tt_Stock_& s) {
    return ((RS2_Breakable_Fake_libs*)self)->BreakableFake_Destroy(s);
}

// Breakable_Fake_Functions_StaticInit__23RS2_Breakable_Fake_libsFv
#pragma push
#pragma opt_propagation off
void RS2_Breakable_Fake_libs::Breakable_Fake_Functions_StaticInit() {
    lbl_1_bss_A70.m_handle = LOA_pt_KeySearchRealAddress(0x083016f3, 0);
    lbl_1_bss_A6C.m_handle = LOA_pt_KeySearchRealAddress(0xaa302788, 0);
    lbl_1_bss_A68.m_handle = LOA_pt_KeySearchRealAddress(0x06001962, 0);
}
#pragma pop

#pragma push
#pragma always_inline on
// Actor_CheckpointExchange__23RS2_Breakable_Fake_libsFPll
// always_inline (push/pop) reproduces the inline S_DamageContext copy: the copy ctor is already instantiated by Breakable_Fake_Destroy above
void RS2_Breakable_Fake_libs::Actor_CheckpointExchange(long* data, long mode) {
    SCR2CPP_Context ctx(m_scr);
    if (mode != 0) {
        MDF* m;
        OBJ_ControlApplySet_C(m_obj, (data[1] & 0x80000000) != 0);
        OBJ_ControlRenderSet_C(m_obj, (data[1] & 0x40000000) != 0);
        if ((m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 0)) != 0) MDF_ControlApplySet_C(m, (data[1] & 0x20000000) != 0);
        if ((m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 1)) != 0) MDF_ControlApplySet_C(m, (data[1] & 0x10000000) != 0);
        if ((m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 2)) != 0) MDF_ControlApplySet_C(m, (data[1] & 0x08000000) != 0);
        if ((m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0)) != 0) MDF_ControlApplySet_C(m, (data[1] & 0x04000000) != 0);
        if ((m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1)) != 0) MDF_ControlApplySet_C(m, (data[1] & 0x02000000) != 0);
        if ((m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2)) != 0) MDF_ControlApplySet_C(m, (data[1] & 0x01000000) != 0);
        if ((m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 3, 0)) != 0) MDF_ControlRenderSet_C(m, (data[1] & 0x00800000) != 0);
        if ((m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 3, 1)) != 0) MDF_ControlRenderSet_C(m, (data[1] & 0x00400000) != 0);
        if ((m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 3, 2)) != 0) MDF_ControlRenderSet_C(m, (data[1] & 0x00200000) != 0);
        *(long*)m_vars = data[0];
        if (!(*(long*)m_vars & 1)) {
            *(long*)m_vars += 4;
            S_DamageContext c;
            ((Damage_LIB*)this)->Actor_DamageContext_Reset(c);
            Actor_TakeDamage(c);
        }
    } else {
        MDF* m;
        if (OBJ_IsApply_C(m_obj)) data[1] |= 0x80000000;
        if (OBJ_IsRender_C(m_obj)) data[1] |= 0x40000000;
        if ((m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 0)) != 0 && MDF_IsApply_C(m)) data[1] |= 0x20000000;
        if ((m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 1)) != 0 && MDF_IsApply_C(m)) data[1] |= 0x10000000;
        if ((m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 2)) != 0 && MDF_IsApply_C(m)) data[1] |= 0x08000000;
        if ((m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0)) != 0 && MDF_IsApply_C(m)) data[1] |= 0x04000000;
        if ((m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1)) != 0 && MDF_IsApply_C(m)) data[1] |= 0x02000000;
        if ((m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2)) != 0 && MDF_IsApply_C(m)) data[1] |= 0x01000000;
        if ((m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 3, 0)) != 0 && MDF_IsRender_C(m)) data[1] |= 0x00800000;
        if ((m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 3, 1)) != 0 && MDF_IsRender_C(m)) data[1] |= 0x00400000;
        if ((m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 3, 2)) != 0 && MDF_IsRender_C(m)) data[1] |= 0x00200000;
        data[0] = *(long*)m_vars & ~4;
    }
}

#pragma pop
// Actor_CheckpointPersistancy__23RS2_Breakable_Fake_libsFv
long RS2_Breakable_Fake_libs::Actor_CheckpointPersistancy() {
    SCR2CPP_Context ctx(m_scr);
    if (((unsigned long*)m_initVars)[1] & 0x00100000) return 4;
    if (((unsigned long*)m_initVars)[1] & 0x00200000) return 3;
    return 0;
}

#define SFX_NATIVE() ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90)))
inline vector BF_PosOf(OBJ* o) { vector r; OBJ_PosGet_C(o, &r); return r; }
inline vector BF_Normed(const vector& a) { vector r; MTH_VecNormalize_C((MTH_tt_Vector3*)&a, &r); return r; }
// BreakableFake_PlayImpact__23RS2_Breakable_Fake_libsF15S_DamageContext
void RS2_Breakable_Fake_libs::BreakableFake_PlayImpact(S_DamageContext c) {
    SCR2CPP_Context ctx(m_scr);
    vector t150;
    vector t144;
    vector sight;
    vector pos;
    unsigned long f = *(unsigned long*)((char*)m_initVars + 4);
    if (f & 0x40000000) {
        unsigned long v = *(unsigned long*)m_vars;
        if (!(v & 2) && !(v & 4) && ((v & 1) || !(f & 2))) {
            OBJ* cam = MDF_OwnerGet_C(((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(SCR_MainActorGet_C(0), 0, 0)))->PawnPlr_GetController()))->PC_GetCamera());
            OBJ_SightGet_C(cam, &sight);
            OBJ_PosGet_C(cam, &pos);
            long type = SFX_NATIVE()->SfxManager_Fx_GetImpactSfxType(c.w08, *(long*)m_vars >> 28);
            switch (c.w08) {
            case 1:
                t144 = c.v4C;
                if (MTH_VecNullEpsilon_C(&t144)) return;
                t150 = BF_PosOf(m_obj);
                t150.z = pos.z;
                t150 = t150 - sight * 0.5f - t144 * 0.2f;
                t144 = BF_Normed(t144);
                SFX_NATIVE()->SfxManager_Fx_Launch(ObjMe(), type, object(), -1, object(), t150, t144, -sight, vector(0.0f, 0.0f, 0.0f), 0, 1.0f, 1.0f, 0);
                break;
            case 2:
                t150 = c.v40;
                t144 = BF_Normed(pos - c.v40);
                SFX_NATIVE()->SfxManager_Fx_Launch(ObjMe(), type, object(), -1, object(), t150, t144, -vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), 0, 1.0f, 1.0f, 0);
                break;
            }
        }
    }
}
// BreakableFake_Init__23RS2_Breakable_Fake_libsFv
#define BF_IVF (*(unsigned long*)((char*)m_initVars + 4))
void RS2_Breakable_Fake_libs::BreakableFake_Init() {
    SCR2CPP_Context ctx(m_scr);
    MDF_ControlApplySet_C((MDF*)m_scr, 0);
    if (BF_IVF & 1) {
        MDF_ControlRenderSet_C(OBJ_MDFGet_C(m_obj, 3, 0), 1);
        MDF_ControlRenderSet_C(OBJ_MDFGet_C(m_obj, 3, 1), 0);
    }
    if ((BF_IVF & 0x40) && (BF_IVF & 0x80)) {
        MDF* m = OBJ_MDFGet_C(m_obj, 0x14, 0);
        MDF_ControlApplySet_C(m, 1);
        MDF_IDSet_C(m, 0x17);
        COB_SetRaycastSensitive_C(m, 1, 1);
        if (BF_IVF & 2) COB_CrossableSet_C((COB*)m, 4, 0);
    } else if (BF_IVF & 0x40) {
        MDF* m = OBJ_MDFGet_C(m_obj, 0x14, 0);
        MDF_ControlApplySet_C(m, 1);
        MDF_IDSet_C(m, 0);
        COB_SetRaycastSensitive_C(m, 0, 0);
        if (BF_IVF & 2) COB_CrossableSet_C((COB*)m, 4, 0);
    } else if (BF_IVF & 0x80) {
        MDF* m = OBJ_MDFGet_C(m_obj, 0x14, 0);
        MDF_ControlApplySet_C(m, 0);
        MDF_IDSet_C(m, 0x17);
        COB_SetRaycastSensitive_C(m, 1, 1);
    }
    if (BF_IVF & 0x100) {
        MDF* m = OBJ_MDFGet_C(m_obj, 0x14, 1);
        MDF_ControlApplySet_C(m, 0);
        MDF_IDSet_C(m, 0x17);
        COB_SetRaycastSensitive_C(m, 1, 1);
    } else if ((BF_IVF & 0x20) || (BF_IVF & 0x800)) {
        MDF* m = OBJ_MDFGet_C(m_obj, 0x14, 1);
        MDF_ControlApplySet_C(m, 0);
        MDF_IDSet_C(m, 0);
        COB_SetRaycastSensitive_C(m, 0, 0);
    }
    if (BF_IVF & 0x10000000) {
        MDF* m = OBJ_MDFGet_C(m_obj, 0x14, 2);
        MDF_ControlApplySet_C(m, 0);
        MDF_IDSet_C(m, 0);
        COB_SetRaycastSensitive_C(m, 0, 0);
    }
    if (BF_IVF & 0x00300000) {
        object me = ObjMe();
        ((CheckPoint_LIB*)this)->Actor_UpdateDataFromLastCheckpoint(me);
    }
}
#undef BF_IVF

// __ct__23RS2_Breakable_Fake_libsFP3SCR
RS2_Breakable_Fake_libs::RS2_Breakable_Fake_libs(SCR* scr) : RS2_Actor(scr) {
    CheckPoint_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

// __dt__23RS2_Breakable_Fake_libsFv
RS2_Breakable_Fake_libs::~RS2_Breakable_Fake_libs() {}

// StaticInit__23RS2_Breakable_Fake_libsFv
void RS2_Breakable_Fake_libs::StaticInit() {
    Breakable_Fake_Functions_StaticInit();
    Breakable_Fake_CheckPoint_StaticInit();
    Breakable_Fake_Public_StaticInit();
}

// Init__23RS2_Breakable_Fake_libsFP3SCR
void RS2_Breakable_Fake_libs::Init(SCR* scr) {
    m_f40 = Breakable_Fake_Functions_Init(scr);
    m_f44 = Breakable_Fake_CheckPoint_Init(scr);
    m_f48 = Breakable_Fake_Public_Init(scr);
}

// Breakable_Fake_Functions_Init__23RS2_Breakable_Fake_libsFP3SCR
long RS2_Breakable_Fake_libs::Breakable_Fake_Functions_Init(SCR*) {
    return 0;
}

// Breakable_Fake_CheckPoint_StaticInit__23RS2_Breakable_Fake_libsFv
void RS2_Breakable_Fake_libs::Breakable_Fake_CheckPoint_StaticInit() {}

// Breakable_Fake_CheckPoint_Init__23RS2_Breakable_Fake_libsFP3SCR
long RS2_Breakable_Fake_libs::Breakable_Fake_CheckPoint_Init(SCR*) {
    return 0;
}

// Breakable_Fake_Public_StaticInit__23RS2_Breakable_Fake_libsFv
void RS2_Breakable_Fake_libs::Breakable_Fake_Public_StaticInit() {}

// Breakable_Fake_Public_Init__23RS2_Breakable_Fake_libsFP3SCR
long RS2_Breakable_Fake_libs::Breakable_Fake_Public_Init(SCR*) {
    return 0;
}

