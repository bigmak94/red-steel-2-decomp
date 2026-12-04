#include "ai2cpp/interfaces.h"

struct MDF;
struct ACT;
MDF* OBJ_MDFGet_C(OBJ* o, long a, long b);
void MDF_ControlApplySet_C(MDF* m, long v);
void MDF_IDSet_C(MDF* m, long v);
void ACT_CurSet_C(ACT* a, long x, long y);
long ACT_ItemCurFramesNbGet_C(ACT* a);
void ACT_ItemCurFrameSet_C(ACT* a, long x, long y);
void Debug_Assert(SCR* scr, object o, long b, char* s);
void Debug_TraceString(SCR* scr, object o, char* s);
void Debug_TraceObj(SCR* scr, object a, object b);
void Debug_TraceEOL(SCR* scr, object o);
struct SCR_tt_Function_;
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* s);
void SCR_TrackChange_C(long a, SCR_tt_Function_* f);
void SCR_TrackCurStop_C();
class RS2_PlayerController_libs {
public:
    long PC_IsSynchroFinished();
    void PC_NotifyNotNearActionnable(object o);
    void PC_NotifyNearActionnable(object o, long b);
};
class RS2_Pawn_Player_libs {
public:
    void* PawnPlr_GetController();
    long PawnPlr_IsCombatModeActive();
};
object lbl_1_bss_320;  // constructed by this unit's static initializer (fn_1_7982C)
#define lbl_1_bss_320 (*(OBJ**)&lbl_1_bss_320)
extern unsigned long lbl_1_bss_328;
long SCR_IsModel_C(SCR* s, unsigned long v);
OBJ* SCR_MainActorGet_C(long a);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
long ZDE_ZdePosOverlap_C(ZDE* z, MTH_tt_Vector3* v);
long ZDE_ZdeMdfGetAllOverlaps_C(ZDE* z, OBJ** arr, long a, long b);
float TIME_GetDT_C();
long SCR_ObjMe_C();
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }
inline vector P0078_PosOf(OBJ* o) { vector r; OBJ_PosGet_C(o, &r); return r; }
inline vector P0078_SightOf(OBJ* o) { vector r; OBJ_SightGet_C(o, &r); return r; }
inline const vector& P0078_Ref(const vector& v) { return v; }
inline long P0078_Overlap2(ZDE* z, const vector& v, const vector*) { return ZDE_ZdePosOverlap_C(z, (MTH_tt_Vector3*)&v); }
inline long P0078_Overlap(ZDE* z, const vector& v) { return ZDE_ZdePosOverlap_C(z, (MTH_tt_Vector3*)&v); }
inline void P0078_AddX(vector& a, const vector& b) { a.x = a.x + b.x; }
inline void P0078_AddY(vector& a, const vector& b) { a.y = a.y + b.y; }
inline void P0078_AddZ(vector& a, const vector& b) { a.z = a.z + b.z; }
inline void P0078_VAdd(vector& a, const vector& b) { P0078_AddX(a, b); P0078_AddY(a, b); P0078_AddZ(a, b); }
struct ACT;
long SCR_i_GetMetaLabel();
void SCR_SetMetaLabel(long v);
void DBG_TraceString_C(SCR* scr, long a, char* s);
long ACT_ItemCurFrameGet_C(ACT* a);
struct SCR_tt_Function_;
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);
void SCR_TrackCurChange_C(SCR_tt_Function_* f);
void SCR_TrackCurStop_C();
extern void* lbl_1_bss_324;
extern void* lbl_1_bss_31C;
extern long lbl_1_bss_318[];


struct MDF;
long SCR_ObjMe_C();
MDF* OBJ_MDFGet_C(OBJ* o, long a, long b);
void OBJ_ControlApplySet_C(OBJ* o, long v);
void OBJ_ControlRenderSet_C(OBJ* o, long v);
long OBJ_IsApply_C(OBJ* o);
long OBJ_IsRender_C(OBJ* o);
void MDF_ControlApplySet_C(MDF* m, long v);
long MDF_IsApply_C(MDF* m);

class RS2_Actor_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    char pad0C[0x30 - 0xC];
    RS2_Actor_libs(SCR* scr);
    virtual ~RS2_Actor_libs();
    virtual long Actor_IsActive();
    virtual long Actor_IsDead();
    virtual float Actor_GetHealth();
    virtual vector Actor_SetHealth(long);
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
    RS2_Actor(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Actor();
};

class RS2_Actionnable_libs : public RS2_Actor, public virtual Message_LIB, public virtual CheckPoint_LIB {
public:
    void* m_vars;          // 0x38
    void* m_initVars;      // 0x3C
    void* m_staticVars;    // 0x40
    void* m_pubInit;       // 0x44
    void* m_funcInit;      // 0x48
    void* m_cmdInit;       // 0x4C
    void* m_msgInit;       // 0x50
    void* m_cbInit;        // 0x54
    void* m_chkInit;       // 0x58
    RS2_Actionnable_libs(SCR* scr);
    virtual ~RS2_Actionnable_libs();
    virtual void Actor_TakeDamage(S_DamageContext);
    virtual void Actionnable_Activate(long);
    virtual void Actionnable_Reset(long);
    virtual long Actionnable_IsOn();
    virtual long Actionnable_GetType();
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_);
    virtual void Actor_CheckpointExchange(long*, long);
    void Actionnable_SetGoodVisual();
    void Actionnable_Sfx_Activate();
    long Actionnable_SaveFinished();
    long Actionnable_AnimFinished();
    long Actionnable_LookAtFinished();
    void Actionnable_OnSwitchOn();
    void Actionnable_OnSwitchOff();
    void Actionnable_DoTheSwitch();
    virtual long Actor_CheckpointPersistancy();
    static void Actionnable_InitCallback_StaticInit();
    long Actionnable_InitCallback_Init(SCR* scr);
    static void Actionnable_Checkpoints_StaticInit();
    long Actionnable_Checkpoints_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    static void Actionnable_Public_StaticInit();
    long Actionnable_Public_Init(SCR* scr);
    static void Actionnable_Functions_StaticInit();
    long Actionnable_Functions_Init(SCR* scr);
    static void Actionnable_Commands_StaticInit();
    long Actionnable_Commands_Init(SCR* scr);
    static void Actionnable_MessageImplementation_StaticInit();
    long Actionnable_MessageImplementation_Init(SCR* scr);
};

class RS2_Actionnable : public RS2_Actionnable_libs {
public:
    void* m_vars;          // 0x5C
    void* m_initVars;      // 0x60
    void* m_staticVars;    // 0x64
    RS2_Actionnable(SCR* scr);
    virtual ~RS2_Actionnable();
    static RS2_Actionnable* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    long _Actionnable_CheckZDE();
    long _Actionnable_Init();
    long _Actionnable_Loop();
    long _Actionnable_TimedReset();
    long _Actionnable_Reset();
    long _Actionnable_Saving();
    long _Actionnable_TechDeskWaitBeforeActivate();
    static long TRACK_Actionnable_CheckZDE(void* self, unsigned long);
    static long TRACK_Actionnable_Init(void* self, unsigned long);
    static long TRACK_Actionnable_Loop(void* self, unsigned long);
    static long TRACK_Actionnable_TimedReset(void* self, unsigned long);
    static long TRACK_Actionnable_Reset(void* self, unsigned long);
    static long TRACK_Actionnable_Saving(void* self, unsigned long);
    static long TRACK_Actionnable_TechDeskWaitBeforeActivate(void* self, unsigned long);
    virtual Damage_LIB* Cast_Damage_LIB() { return this; }
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() { return this; }
    virtual Message_LIB* Cast_Message_LIB() { return this; }
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Quest_LIB* Cast_Quest_LIB() {}
};

// _Actionnable_Init (104 bytes): returns 2
long RS2_Actionnable::_Actionnable_Init() {
    Actionnable_Sfx_Activate();
    long s = *(long*)((char*)m_initVars + 0x28);
    if (!((s == 0 || s == 2) && *(long*)((char*)m_initVars + 0x3c) == 0)) {
        SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_324);
    } else {
        SCR_TrackCurStop_C();
    }
    return 2;
}

// _Actionnable_Loop (328 bytes)
long RS2_Actionnable::_Actionnable_Loop() {
    switch (SCR_i_GetMetaLabel()) {
    case 1: goto L_DF0;
    case 2: goto L_E4C;
    case 3: goto L_E80;
    default: break;
    }
    SCR_SetMetaLabel(1);
L_DF0:
    if (!Actionnable_AnimFinished()) {
        return 1;
    }
    SCR_SetMetaLabel(0);
    if (*(long*)((char*)m_initVars + 0x9dc) != 0) {
        Actionnable_OnSwitchOff();
        goto L_ED0;
    }
    Actionnable_OnSwitchOn();
    if (*(long*)((char*)m_vars + 0x10) == 0) {
        goto L_EA0;
    }
    SCR_SetMetaLabel(2);
L_E4C:
    if (!((RS2_PlayerController_libs*)SCR_go_GetNativeObject(
            *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e70)))->PC_IsSynchroFinished()) {
        return 1;
    }
    SCR_SetMetaLabel(0);
    SCR_SetMetaLabel(3);
L_E80:
    if (!Actionnable_LookAtFinished()) {
        return 1;
    }
    SCR_SetMetaLabel(0);
L_EA0:
    if (*(long*)((char*)m_initVars + 0x34) == 0) {
        goto L_ED0;
    }
    *(float*)((char*)m_initVars + 0x9ec) = *(float*)((char*)m_initVars + 0x38);
    SCR_TrackChange_C(1, (SCR_tt_Function_*)lbl_1_bss_318[0]);
    return 4;
L_ED0:
    *(long*)((char*)m_initVars + 0x9cc) = 0;
    *(long*)((char*)m_initVars + 0xa0c) = 0;
    SCR_TrackCurStop_C();
    return 2;
}

// _Actionnable_TimedReset (296 bytes)
long RS2_Actionnable::_Actionnable_TimedReset() {
    if (SCR_i_GetMetaLabel() == 4) goto L_FC4;
    if (*(long*)m_vars == 0) goto L_900C;
    void* pc = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(
        *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetController();
    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)pc))->PC_NotifyNotNearActionnable(ObjMe());
    float dt = TIME_GetDT_C();
    *(float*)((char*)m_initVars + 0x9ec) = *(float*)((char*)m_initVars + 0x9ec) - dt;
    if (*(float*)((char*)m_initVars + 0x9ec) <= 0.0f) {
        Actionnable_Activate(0);
        if (*(long*)((char*)m_initVars + 0xa10) == 0) goto L_9008;
        SCR_SetMetaLabel(4);
    } else {
        goto L_900C;
    }
L_FC4:
    if (!Actionnable_AnimFinished()) {
        return 1;
    }
    SCR_SetMetaLabel(0);
    if (*(long*)((char*)m_initVars + 0x9dc) != 0) {
        Actionnable_OnSwitchOff();
        goto L_9008;
    }
    Actionnable_OnSwitchOn();
L_9008:
    SCR_TrackCurStop_C();
L_900C:
    return 2;
}

// _Actionnable_Reset (964 bytes)
#define P0078_IV(off) (*(long*)((char*)m_initVars + (off)))
#define P0078_VV(off) (*(long*)((char*)m_vars + (off)))

long RS2_Actionnable::_Actionnable_Reset() {
    long i;
    if (SCR_i_GetMetaLabel() == 5) goto L_9324;
    if (P0078_IV(0x28) == 0) goto L_9060;
    if (P0078_IV(0x28) != 2) goto L_906C;
L_9060:
    if (P0078_IV(0x3c) == 0) goto L_90B8;
L_906C:
    P0078_IV(0x9d4) = (long)OBJ_MDFGet_C(m_obj, 0x13, 0);
    Debug_Assert(m_scr, ObjFromHandle((long)m_obj), P0078_IV(0x9d4) != 0, "need a modifier ZDE");
L_90B8:
    if (P0078_IV(0x28) == 0) goto L_90D0;
    if (P0078_IV(0x28) != 2) goto L_9170;
L_90D0:
    if (P0078_IV(0x40) == 0) goto L_9170;
    {
        MDF* m = OBJ_MDFGet_C(m_obj, 0x14, 0);
        if (m == 0) goto L_9104;
        MDF_IDSet_C(m, 0x17);
    }
    goto L_9170;
L_9104:
    i = 0;
    do {
        Debug_TraceString(m_scr, ObjFromHandle((long)m_obj), "/*\\\\ ALERTE LD /*\\\\  Switch/Actionnable : Is damage activable, but no Colmap detected on ");
        Debug_TraceObj(m_scr, ObjFromHandle((long)m_obj), ObjFromHandle(SCR_ObjMe_C()));
        Debug_TraceEOL(m_scr, ObjFromHandle((long)m_obj));
        i++;
    } while (i < 0x32);
L_9170:
    P0078_IV(0x9dc) = P0078_IV(0x2c);
    P0078_IV(0x9d8) = 0;
    Actionnable_Sfx_Activate();
    if ((unsigned long)(P0078_IV(0x28) - 0xd) <= 1) goto L_928C;
    if (P0078_IV(0x28) == 0) goto L_91C8;
    if (P0078_IV(0x28) == 2) goto L_91C8;
    if (P0078_IV(0x28) == 1) goto L_928C;
    if (P0078_IV(0x28) == 0xf) goto L_9358;
    goto L_9390;
L_91C8:
    P0078_IV(0xa10) = (long)OBJ_MDFGet_C(m_obj, 0xf, 0);
    P0078_IV(0xa14) = (long)OBJ_MDFGet_C(m_obj, 0x16, 0);
    if (P0078_IV(0xa10) == 0) goto L_9280;
    MDF_ControlApplySet_C((MDF*)P0078_IV(0xa10), 1);
    if (P0078_IV(0x9dc) == 0) goto L_923C;
    ACT_CurSet_C((ACT*)P0078_IV(0xa10), 2, 1);
    goto L_924C;
L_923C:
    ACT_CurSet_C((ACT*)P0078_IV(0xa10), 0, 1);
L_924C:
    ACT_ItemCurFrameSet_C((ACT*)P0078_IV(0xa10), ACT_ItemCurFramesNbGet_C((ACT*)P0078_IV(0xa10)) - 1, 0);
    MDF_ControlApplySet_C((MDF*)P0078_IV(0xa10), 0);
    goto L_9390;
L_9280:
    Actionnable_SetGoodVisual();
    goto L_9390;
L_928C:
    P0078_IV(0xa10) = (long)OBJ_MDFGet_C(m_obj, 0xf, 0);
    P0078_IV(0xa14) = (long)OBJ_MDFGet_C(m_obj, 0x16, 0);
    if (P0078_IV(0xa10) == 0) goto L_9390;
    if (P0078_IV(0xa14) == 0) goto L_9390;
    MDF_ControlApplySet_C((MDF*)P0078_IV(0xa10), 1);
    if (P0078_IV(0x9dc) == 0) goto L_930C;
    ACT_CurSet_C((ACT*)P0078_IV(0xa10), 2, 1);
    goto L_931C;
L_930C:
    ACT_CurSet_C((ACT*)P0078_IV(0xa10), 0, 1);
L_931C:
    SCR_SetMetaLabel(5);
L_9324:
    if (!Actionnable_AnimFinished()) {
        return 1;
    }
    SCR_SetMetaLabel(0);
    MDF_ControlApplySet_C((MDF*)P0078_IV(0xa10), 0);
    goto L_9390;
L_9358:
    P0078_IV(0xa10) = (long)OBJ_MDFGet_C(m_obj, 0xf, 0);
    P0078_IV(0xa14) = (long)OBJ_MDFGet_C(m_obj, 0x16, 0);
L_9390:
    P0078_VV(0x8) = 1;
    if (P0078_IV(0x28) == 0) goto L_93B4;
    if (P0078_IV(0x28) != 2) goto L_93C0;
L_93B4:
    if (P0078_IV(0x3c) == 0) goto L_93D0;
L_93C0:
    SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_324);
    goto L_93D4;
L_93D0:
    SCR_TrackCurStop_C();
L_93D4:
    return 2;
}

// _Actionnable_CheckZDE (1000 bytes)
#define P0078_PLAYER() ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))
#define P0078_PC_OF_MAIN() ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(SCR_MainActorGet_C(0), 0, 0)))->PawnPlr_GetController()))
long RS2_Actionnable::_Actionnable_CheckZDE() {
    OBJ* arr[5];
    arr[0] = 0; arr[1] = 0; arr[2] = 0; arr[3] = 0; arr[4] = 0;
    long count;
    long hit;
    long i;
    long idx;

    P0078_IV(0x9d4) = (long)OBJ_MDFGet_C(m_obj, 0x13, 0);
    count = ZDE_ZdeMdfGetAllOverlaps_C((ZDE*)P0078_IV(0x9d4), arr, 5, 4);
    hit = 0;
    if (P0078_PLAYER()->PawnPlr_IsCombatModeActive() == 0) goto L_8A3C;
    count = (long)P0078_PLAYER()->PawnPlr_GetController();
    if (count == 0) return 4;
    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)count))->PC_NotifyNotNearActionnable(ObjMe());
    P0078_IV(0x9d8) = 0;
    goto L_8D34;
L_8A3C:
    if (count <= 0) goto L_8B48;
    idx = 0;
    i = 0;
    goto L_8B40;
L_8A58:
    {
        MDF* mo = OBJ_MDFGet_C(arr[i], 0, 0);
        if (mo == 0) goto L_8B38;
        if (SCR_IsModel_C((SCR*)mo, lbl_1_bss_328) == 0) goto L_8B38;
    }
    hit = 1;
    if (P0078_IV(0x9e0) == 0) goto L_8AA0;
    if (P0078_IV(0x30) == 0) goto L_8B00;
L_8AA0:
    if (*(long*)m_vars == 0) goto L_8B00;
    if (P0078_IV(0x9d8) != 0) goto L_8B38;
    P0078_PC_OF_MAIN()->PC_NotifyNearActionnable(ObjMe(), 1);
    P0078_IV(0x9d8) = 1;
    goto L_8B48;
L_8B00:
    P0078_PC_OF_MAIN()->PC_NotifyNotNearActionnable(ObjMe());
    P0078_IV(0x9d8) = 0;
L_8B38:
    i++;
    idx += 4;
L_8B40:
    if (i < count) goto L_8A58;
L_8B48:
    if (hit != 0) goto L_8CE0;
    {
        count = (long)lbl_1_bss_320;
        const vector* s;
        vector A(s->x / 2.0f, s->y / 2.0f, (s = &P0078_SightOf((OBJ*)count))->z / 2.0f);
        P0078_VAdd(A, vector(0.0f, 0.0f, 0.5f));
    if (P0078_Overlap2((ZDE*)P0078_IV(0x9d4), vector(s->x + A.x, s->y + A.y, s->z + A.z), s = &P0078_PosOf((OBJ*)count)) == 0) goto L_8CE0;
    }
    hit = 1;
    if (P0078_IV(0x9e0) == 0) goto L_8C44;
    if (P0078_IV(0x30) == 0) goto L_8CA4;
L_8C44:
    if (*(long*)m_vars == 0) goto L_8CA4;
    if (P0078_IV(0x9d8) != 0) goto L_8CE0;
    P0078_PC_OF_MAIN()->PC_NotifyNearActionnable(ObjMe(), 1);
    P0078_IV(0x9d8) = 1;
    goto L_8CE0;
L_8CA4:
    P0078_PC_OF_MAIN()->PC_NotifyNotNearActionnable(ObjMe());
    P0078_IV(0x9d8) = 0;
L_8CE0:
    if (hit != 0) goto L_8D34;
    if (P0078_IV(0x9d8) == 0) goto L_8D34;
    P0078_PC_OF_MAIN()->PC_NotifyNotNearActionnable(ObjMe());
    P0078_IV(0x9d8) = 0;
L_8D34:
    return 2;
}

// _Actionnable_Saving (188 bytes)
// NONMATCHING: 99.6% only the lbl_1_rodata_1A28/1A44 string label names differ (@438/@439 vs named literals)
long RS2_Actionnable::_Actionnable_Saving() {
    if (SCR_i_GetMetaLabel() != 6) {
        DBG_TraceString_C(m_scr, 0, "Actionnable : Saving... \n");
        SCR_SetMetaLabel(6);
    }
    if (!Actionnable_SaveFinished()) {
        return 1;
    }
    SCR_SetMetaLabel(0);
    DBG_TraceString_C(m_scr, 0, "Actionnable : Saving Finished ! \n");
    if (*(long*)((char*)m_initVars + 0xa10) != 0) {
        SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_31C);
    } else {
        Actionnable_DoTheSwitch();
        SCR_TrackCurStop_C();
    }
    return 2;
}

// _Actionnable_TechDeskWaitBeforeActivate (104 bytes)
long RS2_Actionnable::_Actionnable_TechDeskWaitBeforeActivate() {
    if (*(long*)m_vars != 0) {
        if (ACT_ItemCurFrameGet_C((ACT*)*(long*)((char*)m_initVars + 0xa10)) >= 2) {
            Actionnable_Activate(1);
        }
    }
    return 2;
}

long RS2_Actionnable::TRACK_Actionnable_CheckZDE(void* self, unsigned long) {
    return ((RS2_Actionnable*)self)->_Actionnable_CheckZDE();
}

long RS2_Actionnable::TRACK_Actionnable_Init(void* self, unsigned long) {
    return ((RS2_Actionnable*)self)->_Actionnable_Init();
}

long RS2_Actionnable::TRACK_Actionnable_Loop(void* self, unsigned long) {
    return ((RS2_Actionnable*)self)->_Actionnable_Loop();
}

long RS2_Actionnable::TRACK_Actionnable_TimedReset(void* self, unsigned long) {
    return ((RS2_Actionnable*)self)->_Actionnable_TimedReset();
}

long RS2_Actionnable::TRACK_Actionnable_Reset(void* self, unsigned long) {
    return ((RS2_Actionnable*)self)->_Actionnable_Reset();
}

long RS2_Actionnable::TRACK_Actionnable_Saving(void* self, unsigned long) {
    return ((RS2_Actionnable*)self)->_Actionnable_Saving();
}

long RS2_Actionnable::TRACK_Actionnable_TechDeskWaitBeforeActivate(void* self, unsigned long) {
    return ((RS2_Actionnable*)self)->_Actionnable_TechDeskWaitBeforeActivate();
}

RS2_Actionnable::RS2_Actionnable(SCR* scr) : RS2_Actionnable_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_Actionnable::~RS2_Actionnable() {}

RS2_Actionnable* RS2_Actionnable::Create(SCR* scr) { return new RS2_Actionnable(scr); }

void RS2_Actionnable::StaticInit() {
    long* p = (long*)&lbl_1_bss_318[0];
    RS2_Actionnable_libs::StaticInit();
    p[4] = 0x10000136;
    p[3] = (long)LOA_pt_KeySearchRealAddress(0x0e30322b, 0);
    p[2] = (long)LOA_pt_KeySearchRealAddress(0x0830030c, 0);
    p[1] = (long)LOA_pt_KeySearchRealAddress(0x0e30324a, 0);
    p[0] = (long)LOA_pt_KeySearchRealAddress(0x1d3002a6, 0);
}

void RS2_Actionnable::Init(SCR* scr) {}
