#include "ai2cpp/interfaces.h"

struct MDF;
struct VIS;
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
void VIS_DrawMaskSet_C(VIS* v, long a, long b);
void MDF_ControlApplySet_C(MDF* m, long v);
long SCR_i_GetMetaLabel();
void SCR_SetMetaLabel(long v);
float TIME_GetDT_C();
void SCR_TrackCurStop_C();
long SCR_ObjMe_C();
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }

class RS2_Targetting_Manager_libs {
public:
    void TgtMgr_RemoveTarget(object o);
};

#define SMV(T, off) (*(T*)((char*)m_vars + (off)))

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
    long TExec_Activate(ViD_tt_Stock_&);
    long TExec_GiveDamage(ViD_tt_Stock_&);
    long TExec_RegisterForTargetting(ViD_tt_Stock_&);
    long TExec_SetCurrentHealth(ViD_tt_Stock_&);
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

class RS2_SlowMotionBullet_libs : public RS2_Actor {
public:
    void* m_vars;   // 0x30
    void* m_initVars;   // 0x34
    void* m_staticVars;   // 0x38
    void* m_SlowMotionBullet_Functions_Init_3c;   // 0x3C
    void* m_SlowMotionBullet_Public_Init_40;   // 0x40
    RS2_SlowMotionBullet_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_SlowMotionBullet_libs();
    void Shoot(vector, object);
    long SlowMotionBullet_Functions_Init(SCR*);
    static void SlowMotionBullet_Functions_StaticInit();
    long SlowMotionBullet_Public_Init(SCR*);
    static void SlowMotionBullet_Public_StaticInit();
    long UpdateMove(float, float);
};

class RS2_SlowMotionBullet : public RS2_SlowMotionBullet_libs {
public:
    void* m_vars;   // 0x44
    void* m_initVars;   // 0x48
    void* m_staticVars;   // 0x4C
    RS2_SlowMotionBullet(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_SlowMotionBullet();
    static RS2_SlowMotionBullet* Create(SCR*);
    static long TRACK_tck_Loop(void*, unsigned long);
    long _tck_Loop();
};


long RS2_SlowMotionBullet::_tck_Loop() {
    long st1;
    long st2;
    switch (SCR_i_GetMetaLabel()) {
    case 1:
        goto LBL1;
    case 2:
        goto LBL2;
    }
    {
        void* v = OBJ_MDFGet_C(m_obj, 3, 0);
        if (v != 0) {
            VIS_DrawMaskSet_C((VIS*)v, 1, 0);
        }
    }
    SMV(float, 0x1c) = 5.0f;
    SCR_SetMetaLabel(1);
LBL1:
    st1 = 0;
    goto CHECK1;
BODY1:
    if (st1++ == 0) goto TAIL1;
    return 1;
    goto TAIL1;
LOOP1:
    if (!(SMV(float, 0x1c) > 0.0f)) {
        SCR_SetMetaLabel(0);
        goto CHECK1;
    }
    UpdateMove(0.1f, 0.0f);
    SMV(float, 0x1c) -= TIME_GetDT_C();
TAIL1:
    if (st1-- != 0) goto LOOP1;
CHECK1:
    if (SCR_i_GetMetaLabel() != 0) goto BODY1;
    SMV(float, 0x1c) = 60.0f;
    SMV(long, 0x8) = 1;
    SCR_SetMetaLabel(2);
LBL2:
    st2 = 0;
    goto CHECK2;
BODY2:
    if (st2++ == 0) goto TAIL2;
    return 1;
    goto TAIL2;
LOOP2:
    if (SMV(long, 0x8) == 0 || !(SMV(float, 0x1c) > 0.0f)) {
        SCR_SetMetaLabel(0);
        goto CHECK2;
    }
    if (UpdateMove(15.0f, 5.0f)) {
        SMV(long, 0x8) = 0;
    }
    SMV(float, 0x1c) -= TIME_GetDT_C();
TAIL2:
    if (st2-- != 0) goto LOOP2;
CHECK2:
    if (SCR_i_GetMetaLabel() != 0) goto BODY2;
    ((RS2_Targetting_Manager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13ea4)))
        ->TgtMgr_RemoveTarget(ObjMe());
    SMV(long, 0x0) = 0;
    MDF_ControlApplySet_C((MDF*)m_scr, 0);
    {
        void* v = OBJ_MDFGet_C(m_obj, 3, 0);
        if (v != 0) {
            VIS_DrawMaskSet_C((VIS*)v, 0, 1);
        }
    }
    SCR_TrackCurStop_C();
    return 2;
}

long RS2_SlowMotionBullet::TRACK_tck_Loop(void* self, unsigned long) {
    return ((RS2_SlowMotionBullet*)self)->_tck_Loop();
}

RS2_SlowMotionBullet::RS2_SlowMotionBullet(SCR* scr) : RS2_SlowMotionBullet_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_SlowMotionBullet::~RS2_SlowMotionBullet() {}

RS2_SlowMotionBullet* RS2_SlowMotionBullet::Create(SCR* scr) {
    return new RS2_SlowMotionBullet(scr);
}

void RS2_SlowMotionBullet::StaticInit() {
    RS2_SlowMotionBullet_libs::StaticInit();
}

void RS2_SlowMotionBullet::Init(SCR* scr) {}

Damage_LIB* RS2_SlowMotionBullet::Cast_Damage_LIB() { return this; }
CheckPoint_LIB* RS2_SlowMotionBullet::Cast_CheckPoint_LIB() {}
Message_LIB* RS2_SlowMotionBullet::Cast_Message_LIB() {}
Ingredient_LIB* RS2_SlowMotionBullet::Cast_Ingredient_LIB() {}
Quest_LIB* RS2_SlowMotionBullet::Cast_Quest_LIB() {}
