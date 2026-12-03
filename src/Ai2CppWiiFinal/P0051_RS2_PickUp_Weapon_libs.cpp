#include "ai2cpp/interfaces.h"

struct SCR_tt_Function_;
struct MDF;
struct TXT_tt_TextEval_ { long a; long b; };
#define PU_IN() ((PU_Init_*)m_initVars)
inline object PU_ObjFromHandle(long h) { object o; o.m_handle = (void*)h; return o; }
struct PU_Init_ {
    char pad0[0x8];
    long state;        // 0x08
    long f0C;          // 0x0C
    char pad10[0x4];
    long f14;          // 0x14 object
    long f18;          // 0x18 object
    long f1C;          // 0x1C object
    long f20;          // 0x20 sound instance
    long f24;          // 0x24 flag
    long w[10];        // 0x28 .. 0x4C wall blockers
    long count;        // 0x50
};

extern long lbl_1_bss_268[3];
extern long lbl_1_bss_26C;
extern long lbl_1_bss_270;

void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
long SCR_ObjMe_C();
OBJ* SCR_MainActorGet_C(long);
long SCR_ObjByKeyGet_C(unsigned long key);
void SCR_TrackCurChange_C(SCR_tt_Function_* fn);
void SCR_TrackCurStop_C();
void* LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_PosSet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_BankingGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightSet_C(OBJ* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void OBJ_BankingSet_C(OBJ* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void OBJ_ScaleSet_C(OBJ* o, float x, float y, float z);
void OBJ_ControlApplySet_C(OBJ* o, long v);
void OBJ_ControlRenderSet_C(OBJ* o, long v);
void OBJ_Destroy_C(OBJ* o);
MDF* OBJ_MDFGet_C(OBJ* o, long a, long b);
void MDF_ControlApplySet_C(MDF* m, long v);
void* OBJ_GetModifier(SCR* scr, object a, object b, unsigned long c);
float MTH_VecNorm_C(MTH_tt_Vector3* v);
void TXT_GetByRank_C(long a, long b, TXT_tt_TextEval_* t);
unsigned short* TXT_cwstr_C(TXT_tt_TextEval_* t);
long SND_InstanceIsAlive_C(long h);
long SND_InstanceIsPlaying_C(long h);
void SND_InstanceStop_C(long h);
object Global_DuplicateInGlobal(SCR* scr, object a, object b);

class RS2_Hud_libs {
public:
    void Hud_RegisterForTooltip(object o, long l);
    void Hud_TutorialTooltips_Disable();
    void Hud_TutorialTooltips_AddToStack(long a, long b, unsigned short* s, float f);
};

class RS2_Targetting_Manager_libs {
public:
    void TgtMgr_AddTarget(object o, long l);
    void TgtMgr_RemoveTarget(object o);
    object TgtMgr_GetLockTarget();
};

class RS2_PickUpManager_libs {
public:
    long PickUpManager_PickUpSound(long a, object o);
};

class RS2_Pawn_Player_libs {
public:
    object PawnPlr_GetCurrentMagnum();
    object PawnPlr_GetCurrentKatana();
};

// Native object with a virtual function at vtable slot 0x34 (called with arg 1).
class PU_NativeVirt : public virtual SCR2CPP_Root {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11(long);
};

class RS2_Actor_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    char pad0C[0x30 - 0xC];
    RS2_Actor_libs(SCR* scr);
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
    virtual void Actor_GetPosition();
    virtual void Actor_GetSpecialMoveStartPos();
    virtual vector Actor_GetLookAtPos();
    virtual void Actor_GetPointingZoneCenter();
    virtual void Actor_GetTargettingFeedbackCenter();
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
    virtual void Actor_GetImpactAreaObject(long);
    virtual void Actor_GetHeadImpactAreaObject();
    virtual long Actor_IsFightingTarget();
    virtual float Actor_GetShootAssistRange();
    virtual long Actor_HasToCheckWall();
    virtual float Actor_GetLastCheckWall();
    virtual void Actor_SetLastCheckWall(float);
};

class RS2_Actor : public RS2_Actor_libs {
public:
    RS2_Actor(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Actor();
};

class RS2_PickUp_Weapon_libs : public RS2_Actor {
public:
    void* m_vars;          // 0x30
    void* m_initVars;      // 0x34
    void* m_staticVars;    // 0x38
    long m_fnInit;         // 0x3C
    long m_pubInit;        // 0x40

    RS2_PickUp_Weapon_libs(SCR* scr);
    virtual ~RS2_PickUp_Weapon_libs();
    virtual vector Actor_GetLookAtPos();
    virtual long Actor_IsPlayerDetected();
    void PickUp_Weapon_Enable(vector pos);
    void PickUp_Weapon_Disable();
    long PickUp_Weapon_Drop();
    float PickUp_Weapon_CheckDist();
    void PickUpCallSound();
    long PickUp_Weapon_Update();
    long PickUp_Weapon_Disable_CB(ViD_tt_Stock_& stk);
    long PickUp_Weapon_BossStop_CB(ViD_tt_Stock_& stk);
    void PickUp_Weapon_BossPickUpStart();
    void PickUp_StopBlocker();
    void PickUp_Weapon_WallBlockerAdd(object o);
    static long TRIGGER_PickUp_Weapon_Disable_CB(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_PickUp_Weapon_BossStop_CB(void* self, ViD_tt_Stock_& stk);
    static void PickUp_Weapon_Functions_StaticInit();
    long PickUp_Weapon_Functions_Init(SCR* scr);
    static void RS2_PickUp_Weapon_Public_StaticInit();
    long RS2_PickUp_Weapon_Public_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

// Actor_IsPlayerDetected: if the pickup is registered (m_vars->h4 != -1) return 1, else base.
long RS2_PickUp_Weapon_libs::Actor_IsPlayerDetected() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_vars + 4) != -1) {
        return 1;
    }
    return RS2_Actor_libs::Actor_IsPlayerDetected();
}

vector RS2_PickUp_Weapon_libs::Actor_GetLookAtPos() {
    SCR2CPP_Context ctx(m_scr);
    vector pos;
    OBJ_PosGet_C((OBJ*)m_obj, &pos);
    return pos + vector(0.0f, 0.0f, 1.5f);
}

// NONMATCHING: 93% object-local stack store timing and flag/string register allocation
void RS2_PickUp_Weapon_libs::PickUp_Weapon_Enable(vector pos) {
    SCR2CPP_Context ctx(m_scr);
    OBJ_PosSet_C((OBJ*)m_obj, &pos);
    OBJ_ControlApplySet_C((OBJ*)m_obj, 1);
    SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_268[0]);
    if (*(long*)((char*)m_vars + 4) != -1) {
        *(long*)m_vars = 1;
        object me = PU_ObjFromHandle(SCR_ObjMe_C());
        RS2_Hud_libs* hud = (RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84));
        hud->Hud_RegisterForTooltip(me, *(long*)((char*)m_vars + 4));
        TXT_tt_TextEval_ t2;
        TXT_tt_TextEval_ t1;
        TXT_GetByRank_C(0x95302fd5, 0, &t1);
        t2 = t1;
        unsigned short* s = TXT_cwstr_C(&t2);
        ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_TutorialTooltips_AddToStack(*(long*)((char*)m_vars + 4), 0x168, s, -1.0f);
        PU_IN()->f24 = 1;
        object me2 = PU_ObjFromHandle(SCR_ObjMe_C());
        RS2_Targetting_Manager_libs* tm = (RS2_Targetting_Manager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13ea4));
        tm->TgtMgr_AddTarget(me2, 3);
        object me3 = PU_ObjFromHandle(SCR_ObjMe_C());
        object self;
        self.m_handle = m_obj;
        void* mod = OBJ_GetModifier(m_scr, self, me3, (unsigned long)lbl_1_bss_26C);
        if (mod != 0) {
            ((PU_NativeVirt*)SCR_go_GetNativeObject((SCR*)mod))->v11(1);
        }
    }
}

// NONMATCHING: 98% object local stored to stack late (register allocation)
void RS2_PickUp_Weapon_libs::PickUp_Weapon_Disable() {
    SCR2CPP_Context ctx(m_scr);
    SCR_TrackCurStop_C();
    if (SND_InstanceIsAlive_C(PU_IN()->f20) != 0) {
        SND_InstanceStop_C(PU_IN()->f20);
    }
    switch (PU_IN()->state) {
    case 0:
        if (PU_IN()->f14 != 0) {
            OBJ_ControlRenderSet_C((OBJ*)PU_IN()->f14, 0);
            OBJ_Destroy_C((OBJ*)PU_IN()->f14);
        }
        break;
    case 1:
        break;
    case 2:
        if (PU_IN()->f18 != 0) {
            OBJ_ControlRenderSet_C((OBJ*)PU_IN()->f18, 0);
            OBJ_Destroy_C((OBJ*)PU_IN()->f18);
        }
        break;
    default:
        if (PU_IN()->f1C != 0) {
            OBJ_Destroy_C((OBJ*)PU_IN()->f1C);
        }
        break;
    }
    OBJ_ControlApplySet_C((OBJ*)m_obj, 0);
    if (*(long*)((char*)m_vars + 4) != -1) {
        *(long*)m_vars = 0;
        RS2_Hud_libs* hud = (RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84));
        hud->Hud_TutorialTooltips_Disable();
        PU_IN()->f24 = 0;
        object me = PU_ObjFromHandle(SCR_ObjMe_C());
        RS2_Targetting_Manager_libs* tm = (RS2_Targetting_Manager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13ea4));
        tm->TgtMgr_RemoveTarget(me);
    }
}

// NONMATCHING: 95% stack slot layout of temporaries and vector locals
long RS2_PickUp_Weapon_libs::PickUp_Weapon_Drop() {
    SCR2CPP_Context ctx(m_scr);
    switch (PU_IN()->state) {
    case 0: {
        object self;
        object mag = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetCurrentMagnum();
        if (mag.m_handle == 0) {
            return 0;
        }
        self.m_handle = m_obj;
        object d = Global_DuplicateInGlobal(m_scr, self, mag);
        PU_IN()->f14 = (long)d.m_handle;
        OBJ_ScaleSet_C((OBJ*)PU_IN()->f14, 1.5f, 1.5f, 1.5f);
        OBJ_ControlApplySet_C((OBJ*)PU_IN()->f14, 0);
        vector pos;
        vector sight;
        vector banking;
        OBJ_SightGet_C((OBJ*)m_obj, &sight);
        OBJ_BankingGet_C((OBJ*)m_obj, &banking);
        vector negb(-banking.x, -banking.y, -banking.z);
        OBJ_SightSet_C((OBJ*)PU_IN()->f14, &negb, &sight);
        OBJ_ControlRenderSet_C((OBJ*)PU_IN()->f14, 1);
        OBJ_PosGet_C((OBJ*)m_obj, &pos);
        OBJ_PosSet_C((OBJ*)PU_IN()->f14, &pos);
    } break;
    case 2: {
        object katana = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetCurrentKatana();
        if (katana.m_handle == 0) {
            return 0;
        }
        object self;
        self.m_handle = m_obj;
        object d = Global_DuplicateInGlobal(m_scr, self, katana);
        PU_IN()->f18 = (long)d.m_handle;
        OBJ_ScaleSet_C((OBJ*)PU_IN()->f18, 2.5f, 2.5f, 2.5f);
        vector sight;
        OBJ_SightGet_C((OBJ*)PU_IN()->f18, &sight);
        vector dir(0.0f, 0.0f, -1.0f);
        OBJ_BankingSet_C((OBJ*)PU_IN()->f18, &dir, &sight);
        OBJ_ControlRenderSet_C((OBJ*)PU_IN()->f18, 1);
        vector pos;
        OBJ_PosGet_C((OBJ*)m_obj, &pos);
        vector off(0.0f, 0.0f, 1.5f);
        vector np = pos + off;
        OBJ_PosSet_C((OBJ*)PU_IN()->f18, &np);
    } break;
    default: break;
    }
    return 1;
}

// NONMATCHING: 99.9% last float temporary register differs
float RS2_PickUp_Weapon_libs::PickUp_Weapon_CheckDist() {
    SCR2CPP_Context ctx(m_scr);
    OBJ* me = SCR_MainActorGet_C(0);
    vector a;
    OBJ_PosGet_C((OBJ*)m_obj, &a);
    vector b;
    OBJ_PosGet_C(me, &b);
    vector d(b.x - a.x, b.y - a.y, b.z - a.z);
    float r = MTH_VecNorm_C(&d);
    return r;
}

// NONMATCHING: 93% register choice for this pointer and local object
void RS2_PickUp_Weapon_libs::PickUpCallSound() {
    SCR2CPP_Context ctx(m_scr);
    if (PU_IN()->f0C != 0) {
        float d = PickUp_Weapon_CheckDist();
        if (d < 10.0f) {
            if (!SND_InstanceIsAlive_C(PU_IN()->f20) || PU_IN()->f20 == 0) {
                if (!SND_InstanceIsPlaying_C(PU_IN()->f20)) {
                    object me = PU_ObjFromHandle(SCR_ObjMe_C());
                    void* mdf = OBJ_MDFGet_C((OBJ*)lbl_1_bss_270, 0, 0);
                    PU_IN()->f20 = ((RS2_PickUpManager_libs*)SCR_go_GetNativeObject((SCR*)mdf))->PickUpManager_PickUpSound(0x34, me);
                }
            }
        } else {
            SND_InstanceStop_C(PU_IN()->f20);
        }
    }
}

// NONMATCHING: 99% temporary text-object stack slot order
long RS2_PickUp_Weapon_libs::PickUp_Weapon_Update() {
    SCR2CPP_Context ctx(m_scr);
    PickUpCallSound();
    if (PU_IN()->state == 2) {
        RS2_Targetting_Manager_libs* tm = (RS2_Targetting_Manager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13ea4));
        object lock = tm->TgtMgr_GetLockTarget();
        unsigned long lh = (unsigned long)lock.m_handle;
        if (lh == (unsigned long)SCR_ObjMe_C()) {
            if (PU_IN()->f24 != 2) {
                TXT_tt_TextEval_ t2;
                TXT_tt_TextEval_ t1;
                TXT_GetByRank_C(0x95302fd5, 1, &t1);
                t2 = t1;
                unsigned short* s = TXT_cwstr_C(&t2);
                ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_TutorialTooltips_AddToStack(*(long*)((char*)m_vars + 4), 0x168, s, -1.0f);
                PU_IN()->f24 = 2;
            }
        } else {
            if (PU_IN()->f24 != 1) {
                TXT_tt_TextEval_ t2;
                TXT_tt_TextEval_ t1;
                TXT_GetByRank_C(0x95302fd5, 0, &t1);
                t2 = t1;
                unsigned short* s = TXT_cwstr_C(&t2);
                ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_TutorialTooltips_AddToStack(*(long*)((char*)m_vars + 4), 0x168, s, -1.0f);
                PU_IN()->f24 = 1;
            }
        }
    }
    return 1;
}

long RS2_PickUp_Weapon_libs::PickUp_Weapon_Disable_CB(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    PickUp_Weapon_Disable();
    return 0;
}

long RS2_PickUp_Weapon_libs::PickUp_Weapon_BossStop_CB(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    PickUp_StopBlocker();
    PickUp_Weapon_Disable();
    return 0;
}

// NONMATCHING: 91% register allocation of switch result and vector temporaries
void RS2_PickUp_Weapon_libs::PickUp_Weapon_BossPickUpStart() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)m_vars = 1;
    long o = 0;
    switch (PU_IN()->state) {
    case 3: o = SCR_ObjByKeyGet_C(0x1b308b68); break;
    case 4: o = SCR_ObjByKeyGet_C(0x7b3046e2); break;
    case 5: o = SCR_ObjByKeyGet_C(0x7b3046e8); break;
    case 6: o = SCR_ObjByKeyGet_C(0x7b3046f0); break;
    case 7: o = SCR_ObjByKeyGet_C(0x7b3046f7); break;
    default: break;
    }
    if (o != 0) {
        object h;
        h.m_handle = (void*)o;
        object self;
        self.m_handle = m_obj;
        object d = Global_DuplicateInGlobal(m_scr, self, h);
        PU_IN()->f1C = (long)d.m_handle;
        if (PU_IN()->f1C != 0) {
            OBJ_ScaleSet_C((OBJ*)PU_IN()->f1C, 1.5f, 1.5f, 1.5f);
            vector sight;
            OBJ_SightGet_C((OBJ*)PU_IN()->f1C, &sight);
            vector dir(0.0f, 0.0f, -1.0f);
            OBJ_BankingSet_C((OBJ*)PU_IN()->f1C, &dir, &sight);
            vector pos;
            OBJ_PosGet_C((OBJ*)m_obj, &pos);
            vector off(0.0f, 0.0f, 1.5f);
            vector np = pos + off;
            OBJ_PosSet_C((OBJ*)PU_IN()->f1C, &np);
            MDF* mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1);
            MDF_ControlApplySet_C(mdf, 1);
            OBJ_ControlRenderSet_C((OBJ*)PU_IN()->f1C, 1);
        }
    }
}

void RS2_PickUp_Weapon_libs::PickUp_StopBlocker() {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < PU_IN()->count; i++) {
        if (PU_IN()->w[i] != 0) {
            MDF* mdf = OBJ_MDFGet_C((OBJ*)PU_IN()->w[i], 0x14, 0);
            MDF_ControlApplySet_C(mdf, 0);
            OBJ_ControlRenderSet_C((OBJ*)PU_IN()->w[i], 0);
        }
    }
}

void RS2_PickUp_Weapon_libs::PickUp_Weapon_WallBlockerAdd(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (PU_IN()->count < 10) {
        PU_IN()->w[PU_IN()->count] = (long)o.m_handle;
        PU_IN()->count++;
    }
}

long RS2_PickUp_Weapon_libs::TRIGGER_PickUp_Weapon_Disable_CB(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_PickUp_Weapon_libs*)self)->PickUp_Weapon_Disable_CB(stk);
}

long RS2_PickUp_Weapon_libs::TRIGGER_PickUp_Weapon_BossStop_CB(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_PickUp_Weapon_libs*)self)->PickUp_Weapon_BossStop_CB(stk);
}

RS2_PickUp_Weapon_libs::RS2_PickUp_Weapon_libs(SCR* scr) : RS2_Actor(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_fnInit = PickUp_Weapon_Functions_Init(scr);
    m_pubInit = RS2_PickUp_Weapon_Public_Init(scr);
}

RS2_PickUp_Weapon_libs::~RS2_PickUp_Weapon_libs() {}

void RS2_PickUp_Weapon_libs::StaticInit() {
    PickUp_Weapon_Functions_StaticInit();
    RS2_PickUp_Weapon_Public_StaticInit();
}

void RS2_PickUp_Weapon_libs::Init(SCR* scr) {
    m_fnInit = PickUp_Weapon_Functions_Init(scr);
    m_pubInit = RS2_PickUp_Weapon_Public_Init(scr);
}

// NONMATCHING: 73% base address of lbl_1_bss_268 is hoisted before the first call in original
#pragma push
#pragma opt_propagation off
void RS2_PickUp_Weapon_libs::PickUp_Weapon_Functions_StaticInit() {
    long* k = lbl_1_bss_268;
    k[2] = (long)LOA_pt_KeySearchRealAddress(0x083016f3, 0);
    k[1] = 0x0f3037b2;
    k[0] = (long)LOA_pt_KeySearchRealAddress(0x0e304b0e, 0);
}
#pragma pop

long RS2_PickUp_Weapon_libs::PickUp_Weapon_Functions_Init(SCR* scr) {
    return 0;
}

void RS2_PickUp_Weapon_libs::RS2_PickUp_Weapon_Public_StaticInit() {}

long RS2_PickUp_Weapon_libs::RS2_PickUp_Weapon_Public_Init(SCR* scr) {
    return 0;
}
