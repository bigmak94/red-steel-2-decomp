#include "ai2cpp/interfaces.h"
#include "ai2cpp/vector_ops.h"

class RS2_Actor_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    void* m_vars;   // 0xC
    void* m_initVars;   // 0x10
    void* m_staticVars;   // 0x14
    char m_pad18[0xC];   // unknown members up to 0x24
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
};

class RS2_Actor : public RS2_Actor_libs {
public:
    void* m_vars;   // 0x24
    void* m_initVars;   // 0x28
    void* m_staticVars;   // 0x2C
    RS2_Actor(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Actor();
};

class RS2_Actor_Enhanced_libs : public RS2_Actor {
public:
    void* m_vars;   // 0x30
    void* m_initVars;   // 0x34
    void* m_staticVars;   // 0x38
    void* m_Actor_Enhanced_Functions_Init_3c;   // 0x3C
    void* m_Actor_Enhanced_Public_Init_40;   // 0x40
    RS2_Actor_Enhanced_libs(SCR* scr);
    virtual ~RS2_Actor_Enhanced_libs();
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
    virtual long Actor_CanFeedbackTargetting();
    virtual void Actor_DamageContext_Reset(S_DamageContext&);
};

class RS2_Actor_Enhanced : public RS2_Actor_Enhanced_libs {
public:
    void* m_vars;   // 0x44
    void* m_initVars;   // 0x48
    void* m_staticVars;   // 0x4C
    RS2_Actor_Enhanced(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Actor_Enhanced();
};

class RS2_Tutorial_Dummy_libs : public RS2_Actor_Enhanced {
public:
    void* m_vars;   // 0x50
    void* m_initVars;   // 0x54
    void* m_staticVars;   // 0x58
    long m_tutFuncInit;   // 0x5C  (RS2_Tutorial_Dummy_Tutorials_Functions_Init result)
    long m_funcInit;      // 0x60  (RS2_Tutorial_Dummy_Functions_Init result)
    long m_publicInit;    // 0x64  (RS2_Tutorial_Dummy_Public_Init result)
    RS2_Tutorial_Dummy_libs(SCR* scr);
    virtual ~RS2_Tutorial_Dummy_libs();
    virtual long Actor_IsActive();
    virtual void Actor_TakeDamage(S_DamageContext);
    virtual vector Actor_GetLookAtPos();
    virtual vector Actor_GetPointingZoneCenter();
    virtual vector Actor_GetTargettingFeedbackCenter();
    virtual long Actor_CanFeedbackTargetting();
    virtual float Actor_GetSnapDistance();
    virtual float Actor_GetColDistance();
    virtual float Actor_GetAutoLockingRange();
    virtual long Actor_GetNumImpactAreas();
    virtual object Actor_GetImpactAreaObject(long);
    static long TRIGGER_Tutorial_Dummy_OnDestroy(void* self, ViD_tt_Stock_& stk);
    long Tutorial_Dummy_OnDestroy(ViD_tt_Stock_& stk);
    static void RS2_Tutorial_Dummy_Tutorials_Functions_StaticInit();
    long RS2_Tutorial_Dummy_Tutorials_Functions_Init(SCR* scr);
    static void RS2_Tutorial_Dummy_Functions_StaticInit();
    long RS2_Tutorial_Dummy_Functions_Init(SCR* scr);
    static void RS2_Tutorial_Dummy_Public_StaticInit();
    long RS2_Tutorial_Dummy_Public_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);

    void DummyTuto_Init();
    void DummyTuto_UpdateTargetting();
    void DummyTuto_FinishKillUpdate();
    void DummyTuto_Kill();
    void DummyTuto_Shockwave_FakeDeath();
    long DummyTuto_IsAnimFinished();
    void DummyTuto_PlayAnim(long, long, float);
    long DummyTuto_AnimDealDamage();
    void DummyTuto_Parry_GoToStateReset(long, long);
    long DummyTuto_Parry_Dir_FacePlayer();
    long DummyTuto_Parry_PlayerReady();
    void DummyTuto_Parry_GoToStateWait();
    void DummyTuto_Parry_BuildAttack();
    void DummyTuto_Parry_Attack();
    void DummyTuto_Parry_Attack_DealDamage();
    long DummyTuto_Parry_Dir_PlayerReady();
    void DummyTuto_Parry_Dir_GoToStateReset(long, long);
    void DummyTuto_Parry_Dir_GoToStateStun(long);
    void DummyTuto_Parry_Dir_GoToStateWait();
    void DummyTuto_Parry_Dir_BuildAttack();
    void DummyTuto_Parry_Dir_Attack();
    void DummyTuto_Parry_Dir_Attack_DealDamage();
    void DummyTuto_Parry_Dir_SetNextAttack();
    long RS2_Tutorial_Dummy_IsPlayerInRange();
    void Dummy_DisplayWeapon(long, long);
};


class RS2_Tutorial_Dummy : public RS2_Tutorial_Dummy_libs {
public:
    void* m_vars;   // 0x68
    void* m_initVars;   // 0x6C
    void* m_staticVars;   // 0x70
    RS2_Tutorial_Dummy(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Tutorial_Dummy();
    long _RS2_Tutorial_Dummy_Init();
    long _RS2_Tutorial_Dummy_Dodge();
    long _RS2_Tutorial_Dummy_Targetting();
    long _RS2_Tutorial_Dummy_Death();
    long _RS2_Tutorial_Dummy_Parry();
    long _RS2_Tutorial_Dummy_Parry_Directional();
    long _RS2_Tutorial_Dummy_Lift();
    long _RS2_Tutorial_Dummy_StrongSlash();
    long _RS2_Tutorial_Dummy_HiddenMove();
    long _RS2_Tutorial_Dummy_ImpactAdd();
    long _RS2_Tutorial_Dummy_Slash();
    long _RS2_Tutorial_Dummy_Slash_Directional();
    long _RS2_Tutorial_Dummy_WaitForSplashScreenEnd();
    long _RS2_Tutorial_Dummy_SuperBlock();
    long _RS2_Tutorial_Dummy_EarthQuake();
    long _RS2_Tutorial_Dummy_Shockwave();
    long _RS2_Tutorial_Dummy_Block();
    long _RS2_Tutorial_Dummy_FandF();
    static long TRACK_RS2_Tutorial_Dummy_Init(void* self, unsigned long);
    static long TRACK_RS2_Tutorial_Dummy_Dodge(void* self, unsigned long);
    static long TRACK_RS2_Tutorial_Dummy_Targetting(void* self, unsigned long);
    static long TRACK_RS2_Tutorial_Dummy_Death(void* self, unsigned long);
    static long TRACK_RS2_Tutorial_Dummy_Parry(void* self, unsigned long);
    static long TRACK_RS2_Tutorial_Dummy_Parry_Directional(void* self, unsigned long);
    static long TRACK_RS2_Tutorial_Dummy_Lift(void* self, unsigned long);
    static long TRACK_RS2_Tutorial_Dummy_StrongSlash(void* self, unsigned long);
    static long TRACK_RS2_Tutorial_Dummy_HiddenMove(void* self, unsigned long);
    static long TRACK_RS2_Tutorial_Dummy_ImpactAdd(void* self, unsigned long);
    static long TRACK_RS2_Tutorial_Dummy_Slash(void* self, unsigned long);
    static long TRACK_RS2_Tutorial_Dummy_Slash_Directional(void* self, unsigned long);
    static long TRACK_RS2_Tutorial_Dummy_WaitForSplashScreenEnd(void* self, unsigned long);
    static long TRACK_RS2_Tutorial_Dummy_SuperBlock(void* self, unsigned long);
    static long TRACK_RS2_Tutorial_Dummy_EarthQuake(void* self, unsigned long);
    static long TRACK_RS2_Tutorial_Dummy_Shockwave(void* self, unsigned long);
};

// ---- RS2_Tutorial_Dummy (model class) ----
#define IVL(o) (*(long*)((char*)m_initVars + (o)))
#define IVF(o) (*(float*)((char*)m_initVars + (o)))
struct SCR_tt_Signal_ { long a, b, c; char pad[0x54 - 12]; };
struct ObjFromPtr : object { ObjFromPtr(void* h) { m_handle = h; } };
struct RS2_TutorialManager_libs {
    void RS2_TutorialManager_NotifyGoodHit();
};
extern OBJ* lbl_1_bss_504;
extern OBJ* lbl_1_bss_500;
struct DYN;
struct RS2_SfxManager_libs {
    long SfxManager_Fx_Launch(object, long, object, long, object, vector, vector, vector, vector, long, float, float, long);
    void SfxManager_Fx_SetId_Free(object, long);
};
long SCR_ObjMe_C();
float OBJ_Dist_C(OBJ* a, OBJ* b);
struct RS2_Pawn_Player_libs {
    long PawnPlr_IsDodging();
    long PawnPlr_GetDodgeDir();
};
void OBJ_BankingGet_C(OBJ* obj, MTH_tt_Vector3* v);
void MTH_VecNormalize_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
float MTH_VecAngle_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c);
float MTH_FloatSign_C(float f);
float MTH_FloatAbs_C(float f);
float TIME_Get_C();
void OBJ_RotateLocalZ_C(OBJ* obj, float f);
void OBJ_PosGet_C(OBJ* obj, MTH_tt_Vector3* pos);
void OBJ_SightGet_C(OBJ* obj, MTH_tt_Vector3* pos);
long MTH_VecNullEpsilon_C(MTH_tt_Vector3* v);
void MTH_VecSetNormalize_C(MTH_tt_Vector3* v);
void DYN_SpeedSet_C(DYN* dyn, MTH_tt_Vector3* v);
float SlowMotion_GetRealDT(SCR* scr, object o);
void* OBJ_MDFGet_C(OBJ* obj, long, long);
inline vector TDM_PosOf(OBJ* o) { vector r; OBJ_PosGet_C(o, &r); return r; }
inline vector TDM_SightOf(OBJ* o) { vector r; OBJ_SightGet_C(o, &r); return r; }
inline vector TDM_BankOf(OBJ* o) { vector r; OBJ_BankingGet_C(o, &r); return r; }
inline vector TDM_Normed(vector& v) { vector r; MTH_VecNormalize_C(&v, &r); return r; }
inline const vector& TDM_Ref(const vector& v) { return v; }
inline void TDM_SpeedSet(DYN* d, const vector& v) { DYN_SpeedSet_C(d, (MTH_tt_Vector3*)&v); }
float TIME_GetDT_C();
inline void TDM_Rot2(float a, OBJ* o) { OBJ_RotateLocalZ_C(o, a); }
inline void TDM_NormTo(const vector& v, vector& d) { MTH_VecNormalize_C((MTH_tt_Vector3*)&v, &d); }
inline float TDM_Angle(const vector& a, vector& b, const vector& c) { return MTH_VecAngle_C((MTH_tt_Vector3*)&a, &b, (MTH_tt_Vector3*)&c); }
#define DUMMY_NOTIFY_GOOD_HIT() ((RS2_TutorialManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(lbl_1_bss_504, 0, 0)))->RS2_TutorialManager_NotifyGoodHit()
struct SCR_tt_Function_;
struct RS2_Hud_libs {
    long Hud_TutorialText_SplashScreen_IsOpen();
    void Hud_TutorialTooltips_Warning(long);
    void Hud_TutorialTooltips_Failed(long);
};
void SCR_CreateSignal(SCR* scr, char* name, long (*fn)(void*, ViD_tt_Stock_&));
void SCR_CBAdd_C(SCR* scr, long, SCR_tt_Signal_* sig);
long SCR_MainActorGet_C(long);
long OBJ_IsDuplicated_C(OBJ* obj);
void OBJ_ControlRenderSet_C(OBJ* obj, long);
void SCR_TrackCurStop_C();
void SCR_TrackCurChange_C(SCR_tt_Function_* fn);
void* SCR_go_GetNativeObject(SCR* scr);
char* SCR_go_GetUniverseInit();
struct RS2_PlayerController_libs {
    long PC_GetAction();
};
struct MDF;
void MDF_ControlApplySet_C(MDF* mdf, long);
float TIME_GetDT_C();
struct ACT;
long ACT_MixFinished_C(ACT* act, long);
void ACT_MixOff_C(ACT* act, long);

// NONMATCHING: 99.7% prologue stack frame is 0x70 in the original (0x20 here); extra unknown local
long RS2_Tutorial_Dummy::_RS2_Tutorial_Dummy_Init() {
    SCR_tt_Signal_ sig;
    ((long (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(&sig, m_scr, (char*)"Tutorial_Dummy_OnDestroy", &RS2_Tutorial_Dummy_libs::TRIGGER_Tutorial_Dummy_OnDestroy);
    SCR_CBAdd_C(m_scr, 0xE0000 - 1, &sig);
    if (SCR_MainActorGet_C(0) == 0) {
        return 4;
    }
    if (!OBJ_IsDuplicated_C(m_obj)) {
        OBJ_ControlRenderSet_C(m_obj, 0);
    } else {
        OBJ_ControlRenderSet_C(m_obj, 1);
    }
    if (*(long*)m_vars == 0) {
        DummyTuto_Init();
    }
    SCR_TrackCurStop_C();
    return 2;
}

long RS2_Tutorial_Dummy::_RS2_Tutorial_Dummy_Targetting() {
    DummyTuto_UpdateTargetting();
    if (*(long*)((char*)m_initVars + 0x244) != 0) {
        *(long*)((char*)m_initVars + 0x148) = 0;
        DummyTuto_FinishKillUpdate();
    }
    return 2;
}

long RS2_Tutorial_Dummy::_RS2_Tutorial_Dummy_Death() {
    return 2;
}

long RS2_Tutorial_Dummy::_RS2_Tutorial_Dummy_StrongSlash() {
    return 2;
}

long RS2_Tutorial_Dummy::_RS2_Tutorial_Dummy_WaitForSplashScreenEnd() {
    RS2_Hud_libs* hud = (RS2_Hud_libs*)SCR_go_GetNativeObject(*(SCR**)(SCR_go_GetUniverseInit() + 0x13e84));
    if (!hud->Hud_TutorialText_SplashScreen_IsOpen()) {
        if (*(long*)((char*)m_initVars + 0x360) != 0) {
            SCR_TrackCurChange_C((SCR_tt_Function_*)*(long*)((char*)m_initVars + 0x360));
        }
    }
    return 2;
}

long RS2_Tutorial_Dummy::_RS2_Tutorial_Dummy_ImpactAdd() {
    if (*(long*)((char*)m_initVars + 0x35c) != -1) {
        if (ACT_MixFinished_C((ACT*)*(long*)((char*)m_initVars + 0x354), *(long*)((char*)m_initVars + 0x35c))) {
            ACT_MixOff_C((ACT*)*(long*)((char*)m_initVars + 0x354), *(long*)((char*)m_initVars + 0x35c));
            *(long*)((char*)m_initVars + 0x35c) = -1;
            SCR_TrackCurStop_C();
        }
    }
    return 2;
}

long RS2_Tutorial_Dummy::_RS2_Tutorial_Dummy_Lift() {
    switch (IVL(0x1d0)) {
    case 1:
        IVL(0x168) = 0;
        if (IVL(0x16c) == 0 && IVL(0xa0) == 5) {
            IVL(0x16c) = 1;
            IVL(0x1d0) = 3;
        }
        break;
    case 2:
        IVL(0x168) = 0;
        IVL(0x198) = 1;
        if (IVL(0x16c) == 0 && IVL(0xa0) == 5) {
            IVL(0x16c) = 1;
            if (IVL(0xb0) == 4) {
                IVL(0x1d0) = 3;
            }
        }
        break;
    case 3:
        IVL(0x168) = 1;
        break;
    case 4:
        IVL(0x168) = 1;
        DummyTuto_Kill();
        break;
    }
    return 2;
}

long RS2_Tutorial_Dummy::_RS2_Tutorial_Dummy_HiddenMove() {
    switch (IVL(0x1d0)) {
    case 1:
        if (IVL(0x1d8) == 0) {
            if (IVL(0x16c) == 0 && IVL(0xc0) == IVL(0x20c)) {
                IVL(0x16c) = 1;
                IVL(0x1d0) = 3;
            }
        } else if (IVL(0x1d8) == 1) {
            if (IVL(0x16c) == 0 && IVL(0xc0) == IVL(0x20c)) {
                IVL(0x16c) = 1;
                IVL(0x1d0) = 2;
            }
        } else {
            IVL(0x148) = 1;
            if (IVL(0x16c) == 0) {
                IVL(0x16c) = 1;
            }
            if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)(SCR_go_GetUniverseInit() + 0x13e70)))->PC_GetAction() == 0x2c) {
                IVL(0x1d0) = 3;
            }
        }
        break;
    case 2:
        IVL(0x1a0) = 1;
        IVL(0x148) = 1;
        if (IVL(0x16c) == 0) {
            IVL(0x16c) = 1;
        }
        if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)(SCR_go_GetUniverseInit() + 0x13e70)))->PC_GetAction() == 0x2c) {
            IVL(0x1a0) = 0;
            IVL(0x1d0) = 3;
        }
        break;
    }
    return 2;
}

long RS2_Tutorial_Dummy::_RS2_Tutorial_Dummy_FandF() {
    switch (IVL(0x1d0)) {
    case 1:
        IVL(0x168) = 0;
        MDF_ControlApplySet_C((MDF*)IVL(0x358), 0);
        if (IVL(0x16c) == 0 && IVL(0xa0) == 0xd) {
            IVL(0x16c) = 1;
            IVL(0x1d0) = 2;
            IVF(0x1dc) = 2.0f;
        }
        break;
    case 2:
        IVL(0x168) = 1;
        {
            float dt = TIME_GetDT_C();
            IVF(0x1dc) = IVF(0x1dc) - dt;
        }
        if (IVF(0x1dc) <= 0.0f) {
            DummyTuto_PlayAnim(0, 0, 1.0f);
            IVL(0x1d0) = 1;
        }
        break;
    case 3:
        IVL(0x168) = 1;
        DummyTuto_Kill();
        break;
    }
    return 2;
}

long RS2_Tutorial_Dummy::_RS2_Tutorial_Dummy_EarthQuake() {
    switch (IVL(0x1d0)) {
    case 1:
        IVL(0x168) = 0;
        if (IVL(0x16c) == 0 && IVL(0xa0) == 0xb) {
            IVL(0x16c) = 1;
            IVL(0x1d0) = 3;
        }
        break;
    case 2:
        IVL(0x168) = 0;
        if (IVL(0x16c) == 0 && IVL(0xa0) == 0xb) {
            IVL(0x16c) = 1;
            if (IVL(0xb0) == 4) {
                IVL(0x1d0) = 3;
                IVL(0x168) = 1;
            } else {
                IVL(0x1d0) = 5;
                IVF(0x1dc) = 2.0f;
            }
        }
        break;
    case 3:
        IVL(0x168) = 1;
        break;
    case 4:
        IVL(0x168) = 1;
        DummyTuto_Kill();
        break;
    case 5:
        {
            float dt = TIME_GetDT_C();
            IVF(0x1dc) = IVF(0x1dc) - dt;
        }
        IVL(0x168) = 0;
        if (IVL(0x16c) == 0 && IVL(0xb0) == 4) {
            IVL(0x1d0) = 3;
            IVL(0x16c) = 1;
        }
        if (IVF(0x1dc) <= 0.0f) {
            DummyTuto_PlayAnim(0, 0, 1.0f);
            IVL(0x1d0) = 2;
        }
        break;
    }
    return 2;
}

long RS2_Tutorial_Dummy::_RS2_Tutorial_Dummy_Slash_Directional() {
    switch (IVL(0x1d0)) {
    case 1:
    case 4:
    case 7:
    case 10:
        DummyTuto_Parry_Dir_FacePlayer();
        break;
    case 13:
        if (DummyTuto_IsAnimFinished() == 0) {
            break;
        }
        switch (IVL(0x1d8)) {
        case 0:
            IVL(0x1d0) = 1;
            DummyTuto_PlayAnim(0x3e, 0, 1.0f);
            break;
        case 1:
            IVL(0x1d0) = 4;
            DummyTuto_PlayAnim(0x3f, 0, 1.0f);
            break;
        case 2:
            IVL(0x1d0) = 7;
            if (IVL(0x1f4) == 0) {
                DummyTuto_PlayAnim(3, 0, 1.0f);
            } else {
                DummyTuto_PlayAnim(4, 0, 1.0f);
            }
            break;
        case 3:
            IVL(0x1d0) = 10;
            if (IVL(0x1f4) == 0) {
                DummyTuto_PlayAnim(3, 0, 1.0f);
            } else {
                DummyTuto_PlayAnim(4, 0, 1.0f);
            }
            break;
        }
        break;
    case 14:
        if (DummyTuto_IsAnimFinished() != 0) {
            DummyTuto_PlayAnim(5, 0, 1.0f);
        }
        if (IVL(0x1d8) == 2) {
            return 2;
        }
        {
            float dt = TIME_GetDT_C();
            IVF(0x1dc) = IVF(0x1dc) - dt;
        }
        if (IVF(0x1dc) < 0.0f) {
            IVL(0x1f4) = 0;
            IVL(0x1d0) = 13;
        }
        break;
    }
    return 2;
}

long RS2_Tutorial_Dummy::_RS2_Tutorial_Dummy_Slash() {
    if (IVL(0x170) > 1) {
        IVL(0x170) = 0;
        IVL(0x1cc) = IVL(0x1d0);
        IVL(0x1d0) = 5;
        IVF(0x1dc) = 3.0f;
    }
    switch (IVL(0x1d0)) {
    case 5:
        IVL(0x168) = 1;
        {
            float dt = SlowMotion_GetRealDT(m_scr, ObjFromPtr(m_obj));
            IVF(0x1dc) = IVF(0x1dc) - dt;
        }
        if (IVF(0x1dc) < 0.0f) {
            IVL(0x1d0) = IVL(0x1cc);
            if (IVL(0x1d0) == 7) {
                IVL(0x1d0) = 6;
            }
        }
        break;
    case 1:
        IVL(0x168) = 0;
        IVL(0x14c) = 0;
        IVL(0x18c) = 1;
        IVL(0x190) = 1;
        if (IVL(0x16c) == 0) {
            IVL(0x16c) = 1;
        }
        break;
    case 2:
        IVL(0x168) = 0;
        IVL(0x14c) = 0;
        IVL(0x18c) = 0;
        IVL(0x190) = 0;
        if (IVL(0x16c) == 0 && IVL(0xa0) == 1) {
            if ((unsigned long)(IVL(0xac) - 1) <= 1) {
                IVL(0x16c) = 1;
                DUMMY_NOTIFY_GOOD_HIT();
            }
        }
        break;
    case 3:
        IVL(0x168) = 0;
        IVL(0x14c) = 0;
        IVL(0x18c) = 0;
        IVL(0x190) = 0;
        if (IVL(0x16c) == 0 && IVL(0xa0) == 1) {
            if (IVL(0xac) == 4 || IVL(0xac) == 8) {
                IVL(0x16c) = 1;
                DUMMY_NOTIFY_GOOD_HIT();
            }
        }
        break;
    case 4:
        IVL(0x168) = 0;
        IVL(0x14c) = 0;
        if (IVL(0x16c) == 0 && IVL(0xa0) == 1 && IVL(0xac) == 0x100) {
            IVL(0x16c) = 1;
            DUMMY_NOTIFY_GOOD_HIT();
        }
        break;
    case 8:
        IVL(0x168) = 0;
        IVL(0x14c) = 1;
        IVL(0x18c) = 0;
        IVL(0x190) = 0;
        if (IVL(0x16c) == 0 && IVL(0xa0) == 1 && IVL(0xb0) == 4 && IVL(0xac) != 0x100) {
            IVL(0x16c) = 1;
            DUMMY_NOTIFY_GOOD_HIT();
        }
        break;
    }
    return 2;
}

long RS2_Tutorial_Dummy::_RS2_Tutorial_Dummy_Shockwave() {
    switch (IVL(0x1d0)) {
    case 1:
        IVL(0x168) = 0;
        IVL(0x1ac) = 0;
        MDF_ControlApplySet_C((MDF*)IVL(0x358), 0);
        if (IVL(0x16c) == 0 && IVL(0xa0) == 0xa) {
            IVL(0x16c) = 1;
            IVL(0x1d0) = 3;
        }
        break;
    case 2:
        IVL(0x168) = 0;
        IVL(0x1ac) = 1;
        MDF_ControlApplySet_C((MDF*)IVL(0x358), 0);
        Dummy_DisplayWeapon(1, 1);
        DummyTuto_PlayAnim(3, 0, 1.0f);
        if (IVL(0x16c) == 0 && IVL(0xa0) == 0xa) {
            IVL(0x16c) = 1;
            if (IVL(0xb0) == 4) {
                IVL(0x1d0) = 3;
            }
        }
        break;
    case 3:
        if (IVL(0x1ac) != 0) {
            DummyTuto_PlayAnim(4, 0, 1.0f);
            IVL(0x14c) = 1;
            IVL(0x18c) = 0;
            IVL(0x190) = 0;
            break;
        }
        if (IVL(0x168) == 0) {
            DummyTuto_PlayAnim(0x53, 0, 1.0f);
            IVF(0x1dc) = 1.0f;
            MDF_ControlApplySet_C((MDF*)IVL(0x358), 1);
            IVL(0x168) = 1;
        }
        if (IVL(0x168) != 0) {
            if (DummyTuto_IsAnimFinished() != 0) {
                DummyTuto_PlayAnim(5, 0, 1.0f);
                MDF_ControlApplySet_C((MDF*)IVL(0x358), 0);
            }
        }
        if (IVF(0x1dc) > 0.0f) {
            {
                float dt = TIME_GetDT_C();
                IVF(0x1dc) = IVF(0x1dc) - dt;
            }
            vector d = TDM_PosOf(lbl_1_bss_500) - TDM_PosOf(m_obj);
            if (MTH_VecNullEpsilon_C(&d)) {
                const vector& sight = TDM_Ref(TDM_SightOf(m_obj));
                d.x = sight.x; d.y = sight.y; d.z = sight.z;
            }
            MTH_VecSetNormalize_C(&d);
            if (IVL(0xb0) == 4) {
                TDM_SpeedSet((DYN*)IVL(0x358), d * -6.0f);
            } else {
                TDM_SpeedSet((DYN*)IVL(0x358), d * -3.0f);
            }
        } else {
            if (IVF(0x1dc) != -1.0f) {
                IVF(0x1dc) = -1.0f;
                DummyTuto_Shockwave_FakeDeath();
                IVL(0x148) = 0;
            }
        }
        if (IVL(0x12c) != 0) {
            MDF_ControlApplySet_C((MDF*)IVL(0x358), 0);
        }
        break;
    case 4:
        IVL(0x168) = 1;
        DummyTuto_Kill();
        break;
    }
    return 2;
}

long RS2_Tutorial_Dummy::_RS2_Tutorial_Dummy_Dodge() {
    vector n;
    TDM_NormTo(TDM_PosOf((OBJ*)IVL(0x1e0)) - TDM_PosOf(m_obj), n);
    float angle = TDM_Angle(TDM_SightOf(m_obj), n, TDM_BankOf(m_obj));
    float f29 = 3.1415927f;
    switch (IVL(0x1d0)) {
    case 1:
        if (((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)(SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_IsDodging() == 0) {
            break;
        }
        if (((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)(SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetDodgeDir() == 0
            || ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)(SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetDodgeDir() == 1) {
            if (RS2_Tutorial_Dummy_IsPlayerInRange() == 0) {
                break;
            }
            IVF(0x1f8) = TIME_Get_C();
            IVL(0x1f4) = 0;
            IVL(0x1d0) = 2;
            f29 = 0.0f;
        }
        break;
    case 2:
        if (TIME_Get_C() - IVF(0x1f8) < 8.0f) {
            f29 = 0.0f;
            if (IVL(0x1f4) != 0) {
                IVL(0x1d0) = 3;
            }
        } else {
            DummyTuto_PlayAnim(1, 0, 1.0f);
            IVL(0x1d0) = 1;
        }
        break;
    case 3:
        if (DummyTuto_IsAnimFinished() != 0) {
            DummyTuto_PlayAnim(1, 0, 1.0f);
        }
        if (IVL(0x1f4) == 3 || TIME_Get_C() - IVF(0x1f8) > 10.0f) {
            IVL(0x168) = 1;
            IVL(0x1f4) = 0;
            f29 = 3.1415927f;
            IVF(0x1f8) = 0.0f;
            IVL(0x1d0) = 4;
            DummyTuto_PlayAnim(1, 0, 1.0f);
        } else {
            f29 = 0.0f;
        }
        break;
    case 4:
        {
            float dt = TIME_GetDT_C();
            float lim = f29 * dt;
            if (MTH_FloatAbs_C(angle) < lim) {
                IVL(0x168) = 0;
                IVL(0x1d0) = 1;
            }
        }
        break;
    }
    if (MTH_FloatAbs_C(angle) > 1.5707964f) {
        if (IVL(0x1fc) == 1 || IVL(0x1fc) == -1) {
            if (-1.0f == (float)IVL(0x1fc) * MTH_FloatSign_C(angle)) {
                angle = -angle;
            }
        } else {
            IVL(0x1fc) = (long)MTH_FloatSign_C(angle);
        }
    } else {
        IVL(0x1fc) = (long)MTH_FloatSign_C(angle);
    }
    if (MTH_FloatAbs_C(angle) < f29 * TIME_GetDT_C()) {
        OBJ_RotateLocalZ_C(m_obj, angle);
    } else {
        TDM_Rot2(f29 * TIME_GetDT_C() * MTH_FloatSign_C(angle), m_obj);
    }
    return 2;
}

#define DUMMY_HUD() ((RS2_Hud_libs*)SCR_go_GetNativeObject(*(SCR**)(SCR_go_GetUniverseInit() + 0x13e84)))

long RS2_Tutorial_Dummy::_RS2_Tutorial_Dummy_Parry() {
    switch (IVL(0x1d0)) {
    case 1: {
        float dt = TIME_GetDT_C();
        IVF(0x1f8) = IVF(0x1f8) - dt;
        if (DummyTuto_Parry_Dir_FacePlayer() == 0) {
            break;
        }
        if (DummyTuto_Parry_PlayerReady() == 0) {
            break;
        }
        if (IVF(0x1f8) <= 0.0f) {
            DummyTuto_Parry_BuildAttack();
        }
        break;
    }
    case 2: {
        float dt = TIME_GetDT_C();
        IVF(0x1f8) = IVF(0x1f8) - dt;
        DummyTuto_Parry_Dir_FacePlayer();
        if (DummyTuto_IsAnimFinished() != 0) {
            DummyTuto_Parry_Attack();
        }
        break;
    }
    case 3:
        if (DummyTuto_AnimDealDamage() == 0) {
            break;
        }
        if (OBJ_Dist_C(m_obj, (OBJ*)IVL(0x1e0)) < 3.1f) {
            DummyTuto_Parry_Attack_DealDamage();
            IVL(0x1d0) = 7;
            IVF(0x1f8) = 2.0f;
        } else {
            DummyTuto_Parry_GoToStateReset(0, 1);
        }
        break;
    case 8:
        if (DummyTuto_IsAnimFinished() != 0) {
            DummyTuto_PlayAnim(2, 1, 1.0f);
            IVL(0x200) = 0;
            IVF(0x1f8) = 10.0f;
            IVL(0x14c) = 1;
            IVL(0x1d0) = 4;
        }
        break;
    case 4: {
        float dt = TIME_GetDT_C();
        IVF(0x1f8) = IVF(0x1f8) - dt;
        if (IVF(0x1f8) <= 0.0f || IVL(0x1f4) > 2) {
            DummyTuto_Parry_GoToStateReset(1, 0);
            DUMMY_HUD()->Hud_TutorialTooltips_Warning(0);
            IVF(0x1f8) = 2.0f;
            IVL(0x1f4) = 0;
            IVL(0x14c) = 0;
        }
        break;
    }
    case 10:
        if (DummyTuto_IsAnimFinished() != 0) {
            DummyTuto_PlayAnim(2, 1, 1.0f);
            IVL(0x200) = 0;
            IVF(0x1f8) = 10.0f;
            IVL(0x14c) = 1;
            IVL(0x1d0) = 0xb;
        }
        break;
    case 11:
        if (IVL(0x1f4) > 0) {
            IVF(0x1f8) = 2.0f;
            IVL(0x1f4) = 0;
            IVL(0x14c) = 0;
            IVL(0x1d0) = 0xc;
        }
        break;
    case 12:
        if (DummyTuto_IsAnimFinished() != 0) {
            DummyTuto_PlayAnim(2, 1, 1.0f);
        }
        break;
    case 5:
    case 6:
        DummyTuto_Parry_Dir_FacePlayer();
        if (TIME_Get_C() - IVF(0x1f8) > 0.5f) {
            DummyTuto_Parry_GoToStateWait();
        }
        break;
    case 7:
        if (IVL(0x94) == 4) {
            IVL(0x208) = 0;
            IVL(0x200) = IVL(0x200) + 1;
            DummyTuto_PlayAnim(0xd, 1, 1.0f);
            DummyTuto_Parry_GoToStateReset(1, 1);
        } else {
            if (IVF(0x1f8) <= 0.0f) {
                IVL(0x200) = 0;
                DummyTuto_Parry_GoToStateReset(0, 1);
                DUMMY_HUD()->Hud_TutorialTooltips_Failed(0);
            } else {
                IVF(0x1f8) = IVF(0x1f8) - 1.0f;
            }
        }
        break;
    case 13:
        DummyTuto_PlayAnim(0xd, 1, 1.0f);
        IVL(0x1d0) = 8;
        break;
    case 14:
        DummyTuto_PlayAnim(0xd, 1, 1.0f);
        IVL(0x1d0) = 0xa;
        break;
    }
    return 2;
}

long RS2_Tutorial_Dummy::_RS2_Tutorial_Dummy_Parry_Directional() {
    switch (IVL(0x1d0)) {
    case 1:
        {
            float dt = TIME_GetDT_C();
            IVF(0x1f8) = IVF(0x1f8) - dt;
        }
        if (DummyTuto_Parry_Dir_FacePlayer() == 0) {
            break;
        }
        if (DummyTuto_Parry_Dir_PlayerReady() == 0) {
            break;
        }
        if (IVF(0x1f8) <= 0.0f && IVL(0x150) != 0) {
            DummyTuto_Parry_Dir_BuildAttack();
        }
        break;
    case 2:
        {
            float dt = TIME_GetDT_C();
            IVF(0x1f8) = IVF(0x1f8) - dt;
        }
        DummyTuto_Parry_Dir_FacePlayer();
        if (DummyTuto_IsAnimFinished() != 0) {
            if (IVF(0x1f8) < 0.0f) {
                DummyTuto_Parry_Dir_Attack();
            }
        }
        break;
    case 3:
        if (DummyTuto_AnimDealDamage() == 0) {
            break;
        }
        if (OBJ_Dist_C(m_obj, (OBJ*)IVL(0x1e0)) < 3.1f) {
            DummyTuto_Parry_Dir_Attack_DealDamage();
            DummyTuto_Parry_Dir_SetNextAttack();
            IVL(0x1d0) = 8;
            IVF(0x1f8) = 2.0f;
        } else {
            DummyTuto_Parry_Dir_GoToStateReset(0, 0);
        }
        break;
    case 10:
        if (DummyTuto_IsAnimFinished() != 0) {
            DummyTuto_Parry_Dir_GoToStateStun(1);
        }
        break;
    case 11:
        if (DummyTuto_IsAnimFinished() != 0) {
            DummyTuto_Parry_Dir_GoToStateStun(0);
        }
        break;
    case 4:
        {
            float dt = TIME_GetDT_C();
            IVF(0x1f8) = IVF(0x1f8) - dt;
        }
        if (IVF(0x1f8) <= 0.0f) {
            IVL(0x1d0) = 9;
        }
        break;
    case 9:
        IVL(0x14c) = 0;
        if (DummyTuto_IsAnimFinished() != 0) {
            DummyTuto_Parry_Dir_GoToStateReset(0, 1);
        }
        break;
    case 6:
    case 7:
        DummyTuto_Parry_Dir_FacePlayer();
        {
            float dt = TIME_GetDT_C();
            IVF(0x1f8) = IVF(0x1f8) - dt;
        }
        if (IVF(0x1f8) <= 0.0f) {
            DummyTuto_Parry_Dir_GoToStateWait();
        }
        break;
    case 8:
        if (IVL(0x94) == 4) {
            IVL(0x208) = 0;
            IVL(0x200) = IVL(0x200) + 1;
            IVL(0x1f0) = 1;
            DummyTuto_Parry_Dir_GoToStateReset(1, 0);
        } else {
            if (IVF(0x1f8) <= 0.0f) {
                IVL(0x200) = 0;
                IVL(0x1f0) = 1;
                IVL(0x188) = 1;
                DummyTuto_Parry_Dir_GoToStateReset(0, 0);
            } else {
                IVF(0x1f8) = IVF(0x1f8) - 1.0f;
            }
        }
        break;
    case 12:
        DummyTuto_PlayAnim(0xd, 1, 1.0f);
        IVL(0x1d0) = 0xa;
        break;
    case 13:
        DummyTuto_PlayAnim(0xd, 1, 1.0f);
        IVL(0x1d0) = 0xb;
        break;
    }
    return 2;
}

long RS2_Tutorial_Dummy::_RS2_Tutorial_Dummy_SuperBlock() {
    switch (IVL(0x1d0)) {
    case 1: {
        float dt = TIME_GetDT_C();
        IVF(0x1f8) = IVF(0x1f8) - dt;
        if (DummyTuto_Parry_Dir_FacePlayer() == 0) {
            break;
        }
        if (DummyTuto_Parry_PlayerReady() == 0) {
            break;
        }
        if (IVF(0x1f8) <= 0.0f) {
            DummyTuto_Parry_BuildAttack();
        }
        break;
    }
    case 2: {
        float dt = TIME_GetDT_C();
        IVF(0x1f8) = IVF(0x1f8) - dt;
        DummyTuto_Parry_Dir_FacePlayer();
        if (DummyTuto_IsAnimFinished() != 0) {
            DummyTuto_Parry_Attack();
        }
        break;
    }
    case 3:
        if (DummyTuto_AnimDealDamage() == 0) {
            break;
        }
        if (OBJ_Dist_C(m_obj, (OBJ*)IVL(0x1e0)) < 3.1f) {
            DummyTuto_Parry_Attack_DealDamage();
            IVL(0x1d0) = 7;
            IVF(0x1f8) = 2.0f;
        } else {
            DummyTuto_Parry_GoToStateReset(0, 1);
        }
        break;
    case 8:
        if (DummyTuto_IsAnimFinished() != 0) {
            DummyTuto_PlayAnim(2, 1, 1.0f);
            IVL(0x200) = 0;
            IVF(0x1f8) = 10.0f;
            IVL(0x14c) = 1;
            IVL(0x1d0) = 4;
        }
        break;
    case 4: {
        float dt = TIME_GetDT_C();
        IVF(0x1f8) = IVF(0x1f8) - dt;
        if (IVF(0x1f8) <= 0.0f || IVL(0x1f4) > 2) {
            DummyTuto_Parry_GoToStateReset(1, 0);
            DUMMY_HUD()->Hud_TutorialTooltips_Warning(0);
            IVF(0x1f8) = 2.0f;
            IVL(0x1f4) = 0;
            IVL(0x14c) = 0;
        }
        break;
    }
    case 10:
        if (DummyTuto_IsAnimFinished() != 0) {
            DummyTuto_PlayAnim(2, 1, 1.0f);
            IVL(0x200) = 0;
            IVF(0x1f8) = 10.0f;
            IVL(0x14c) = 1;
            IVL(0x1d0) = 0xb;
        }
        break;
    case 11:
        if (IVL(0x1f4) > 0) {
            IVF(0x1f8) = 2.0f;
            IVL(0x1f4) = 0;
            IVL(0x14c) = 0;
            IVL(0x1d0) = 0xc;
        }
        break;
    case 12:
        if (DummyTuto_IsAnimFinished() != 0) {
            DummyTuto_PlayAnim(2, 1, 1.0f);
        }
        break;
    case 5:
    case 6:
        DummyTuto_Parry_Dir_FacePlayer();
        if (TIME_Get_C() - IVF(0x1f8) > 0.5f) {
            DummyTuto_Parry_GoToStateWait();
        }
        break;
    case 7:
        if (IVL(0x94) == 4) {
            IVL(0x208) = 0;
            IVL(0x200) = IVL(0x200) + 1;
            DummyTuto_PlayAnim(0xd, 1, 1.0f);
            DummyTuto_Parry_GoToStateReset(1, 1);
        } else {
            if (IVF(0x1f8) <= 0.0f) {
                IVL(0x200) = 0;
                DummyTuto_Parry_GoToStateReset(0, 1);
                DUMMY_HUD()->Hud_TutorialTooltips_Failed(0);
            } else {
                IVF(0x1f8) = IVF(0x1f8) - 1.0f;
            }
        }
        break;
    case 13:
        DummyTuto_PlayAnim(0xd, 1, 1.0f);
        IVL(0x1d0) = 8;
        break;
    case 14:
        DummyTuto_PlayAnim(0xd, 1, 1.0f);
        IVL(0x1d0) = 0xa;
        break;
    }
    return 2;
}

long RS2_Tutorial_Dummy::_RS2_Tutorial_Dummy_Block() {
    switch (IVL(0x1d0)) {
    case 1:
        {
            float dt = TIME_GetDT_C();
            IVF(0x1f8) = IVF(0x1f8) - dt;
        }
        if (DummyTuto_Parry_Dir_FacePlayer() == 0) {
            break;
        }
        if (DummyTuto_Parry_PlayerReady() == 0) {
            break;
        }
        if (IVF(0x1f8) <= 0.0f) {
            DummyTuto_Parry_BuildAttack();
        }
        break;
    case 2:
        DummyTuto_Parry_Dir_FacePlayer();
        if (DummyTuto_IsAnimFinished() != 0) {
            IVL(0x1d0) = 0x11;
            IVF(0x1f8) = 0.6f;
            IVL(0x178) = ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)(SCR_go_GetUniverseInit() + 0x13e90)))->SfxManager_Fx_Launch(
                ObjFromPtr((void*)SCR_ObjMe_C()), 0x30016, object(), -1, ObjFromPtr(*(void**)((char*)m_initVars + 0x1bc)),
                vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f),
                1, 0.0f, 1.0f, 0);
        }
        break;
    case 18:
        {
            float dt = TIME_GetDT_C();
            IVF(0x1f8) = IVF(0x1f8) - dt;
        }
        if (IVF(0x1f8) <= 0.0f) {
            DummyTuto_Parry_Attack();
        }
        break;
    case 3:
        if (DummyTuto_AnimDealDamage() == 0) {
            break;
        }
        if (OBJ_Dist_C(m_obj, (OBJ*)IVL(0x1e0)) < 3.1f) {
            DummyTuto_Parry_Attack_DealDamage();
            IVL(0x1d0) = 7;
            IVF(0x1f8) = 2.0f;
        } else {
            DummyTuto_Parry_GoToStateReset(0, 1);
        }
        ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)(SCR_go_GetUniverseInit() + 0x13e90)))->SfxManager_Fx_SetId_Free(
            ObjFromPtr((void*)SCR_ObjMe_C()), IVL(0x178));
        IVL(0x178) = -1;
        break;
    case 8:
        if (DummyTuto_IsAnimFinished() != 0) {
            DummyTuto_PlayAnim(2, 1, 1.0f);
            IVL(0x200) = 0;
            IVF(0x1f8) = 10.0f;
            IVL(0x14c) = 1;
            IVL(0x1d0) = 4;
        }
        break;
    case 4:
        {
            float dt = TIME_GetDT_C();
            IVF(0x1f8) = IVF(0x1f8) - dt;
        }
        if (IVF(0x1f8) <= 0.0f || IVL(0x1f4) > 2) {
            DummyTuto_Parry_GoToStateReset(1, 0);
            DUMMY_HUD()->Hud_TutorialTooltips_Warning(0);
            IVF(0x1f8) = 2.0f;
            IVL(0x1f4) = 0;
            IVL(0x14c) = 0;
        }
        break;
    case 10:
        if (DummyTuto_IsAnimFinished() != 0) {
            DummyTuto_PlayAnim(2, 1, 1.0f);
            IVL(0x200) = 0;
            IVF(0x1f8) = 10.0f;
            if (IVL(0x1d8) > 0) {
                IVL(0x14c) = 1;
            }
            IVL(0x1d0) = 0xb;
        }
        break;
    case 11:
        if (IVL(0x1f4) > 0) {
            IVF(0x1f8) = 2.0f;
            IVL(0x1f4) = 0;
            IVL(0x14c) = 0;
            IVL(0x1d0) = 0xc;
        }
        break;
    case 12:
        if (DummyTuto_IsAnimFinished() != 0) {
            DummyTuto_PlayAnim(2, 1, 1.0f);
        }
        break;
    case 15:
        DummyTuto_PlayAnim(0xd, 1, 1.0f);
        DummyTuto_Parry_GoToStateReset(1, 1);
        IVL(0x200) = IVL(0x200) + 1;
        break;
    case 5:
    case 6:
        DummyTuto_Parry_Dir_FacePlayer();
        if (TIME_Get_C() - IVF(0x1f8) > 0.5f) {
            DummyTuto_Parry_GoToStateWait();
        }
        break;
    case 7:
        if (IVL(0x94) == 4) {
            IVL(0x208) = 0;
            DummyTuto_PlayAnim(0xd, 1, 1.0f);
            DummyTuto_Parry_GoToStateReset(0, 1);
        } else {
            if (IVF(0x1f8) <= 0.0f) {
                IVL(0x200) = 0;
                DummyTuto_Parry_GoToStateReset(0, 1);
            } else {
                IVF(0x1f8) = IVF(0x1f8) - 1.0f;
            }
        }
        break;
    case 13:
        DummyTuto_PlayAnim(0xd, 1, 1.0f);
        IVL(0x1d0) = 8;
        break;
    case 14:
        DummyTuto_PlayAnim(0xd, 1, 1.0f);
        IVL(0x1d0) = 0xa;
        break;
    }
    return 2;
}

long RS2_Tutorial_Dummy::TRACK_RS2_Tutorial_Dummy_Init(void* self, unsigned long) {
    return ((RS2_Tutorial_Dummy*)self)->_RS2_Tutorial_Dummy_Init();
}

long RS2_Tutorial_Dummy::TRACK_RS2_Tutorial_Dummy_Dodge(void* self, unsigned long) {
    return ((RS2_Tutorial_Dummy*)self)->_RS2_Tutorial_Dummy_Dodge();
}

long RS2_Tutorial_Dummy::TRACK_RS2_Tutorial_Dummy_Targetting(void* self, unsigned long) {
    return ((RS2_Tutorial_Dummy*)self)->_RS2_Tutorial_Dummy_Targetting();
}

long RS2_Tutorial_Dummy::TRACK_RS2_Tutorial_Dummy_Death(void* self, unsigned long) {
    return ((RS2_Tutorial_Dummy*)self)->_RS2_Tutorial_Dummy_Death();
}

long RS2_Tutorial_Dummy::TRACK_RS2_Tutorial_Dummy_Parry(void* self, unsigned long) {
    return ((RS2_Tutorial_Dummy*)self)->_RS2_Tutorial_Dummy_Parry();
}

long RS2_Tutorial_Dummy::TRACK_RS2_Tutorial_Dummy_Parry_Directional(void* self, unsigned long) {
    return ((RS2_Tutorial_Dummy*)self)->_RS2_Tutorial_Dummy_Parry_Directional();
}

long RS2_Tutorial_Dummy::TRACK_RS2_Tutorial_Dummy_Lift(void* self, unsigned long) {
    return ((RS2_Tutorial_Dummy*)self)->_RS2_Tutorial_Dummy_Lift();
}

long RS2_Tutorial_Dummy::TRACK_RS2_Tutorial_Dummy_StrongSlash(void* self, unsigned long) {
    return ((RS2_Tutorial_Dummy*)self)->_RS2_Tutorial_Dummy_StrongSlash();
}

long RS2_Tutorial_Dummy::TRACK_RS2_Tutorial_Dummy_HiddenMove(void* self, unsigned long) {
    return ((RS2_Tutorial_Dummy*)self)->_RS2_Tutorial_Dummy_HiddenMove();
}

long RS2_Tutorial_Dummy::TRACK_RS2_Tutorial_Dummy_ImpactAdd(void* self, unsigned long) {
    return ((RS2_Tutorial_Dummy*)self)->_RS2_Tutorial_Dummy_ImpactAdd();
}

long RS2_Tutorial_Dummy::TRACK_RS2_Tutorial_Dummy_Slash(void* self, unsigned long) {
    return ((RS2_Tutorial_Dummy*)self)->_RS2_Tutorial_Dummy_Slash();
}

long RS2_Tutorial_Dummy::TRACK_RS2_Tutorial_Dummy_Slash_Directional(void* self, unsigned long) {
    return ((RS2_Tutorial_Dummy*)self)->_RS2_Tutorial_Dummy_Slash_Directional();
}

long RS2_Tutorial_Dummy::TRACK_RS2_Tutorial_Dummy_WaitForSplashScreenEnd(void* self, unsigned long) {
    return ((RS2_Tutorial_Dummy*)self)->_RS2_Tutorial_Dummy_WaitForSplashScreenEnd();
}

long RS2_Tutorial_Dummy::TRACK_RS2_Tutorial_Dummy_SuperBlock(void* self, unsigned long) {
    return ((RS2_Tutorial_Dummy*)self)->_RS2_Tutorial_Dummy_SuperBlock();
}

long RS2_Tutorial_Dummy::TRACK_RS2_Tutorial_Dummy_EarthQuake(void* self, unsigned long) {
    return ((RS2_Tutorial_Dummy*)self)->_RS2_Tutorial_Dummy_EarthQuake();
}

long RS2_Tutorial_Dummy::TRACK_RS2_Tutorial_Dummy_Shockwave(void* self, unsigned long) {
    return ((RS2_Tutorial_Dummy*)self)->_RS2_Tutorial_Dummy_Shockwave();
}

