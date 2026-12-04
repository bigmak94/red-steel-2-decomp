#include "ai2cpp/interfaces.h"

struct MDF;
struct ACT;
struct SNK;
struct SKL;
struct ZDE;
struct MTH_tt_Curve;
struct MTH_tt_Matrix44 { float m[16]; };
struct S_Message { SCR_tt_StringID_ id; long arg; };
void* OBJ_MDFGet_C(OBJ* obj, long a, long b);
void OBJ_BankingGet_C(OBJ* obj, MTH_tt_Vector3* out);
void OBJ_SightGet_C(OBJ* obj, MTH_tt_Vector3* out);
void OBJ_SightSet_C(OBJ* obj, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void OBJ_PosGet_C(OBJ* obj, MTH_tt_Vector3* out);
void OBJ_PosSet_C(OBJ* obj, MTH_tt_Vector3* pos);
void OBJ_local_PosSet_C(OBJ* obj, MTH_tt_Vector3* pos);
void OBJ_HieSetFather_C(OBJ* o, OBJ* f);
void OBJ_RotationGetM44_C(OBJ* o, MTH_tt_Matrix44* m);
void OBJ_RotationSetM44_C(OBJ* o, MTH_tt_Matrix44* m);
OBJ* SKL_ObjGetByChannel_C(SKL* s, long ch);
long SCR_ObjMe_C();
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }
void SND_Play_C(SNK* snk, long id, OBJ* obj, long v);
void SND_Stop_C(SNK* snk, long id, OBJ* obj, long v);
void MDF_ControlApplySet_C(MDF* mdf, long v);
void ACT_CurSet_C(ACT* act, long a, long b);
long SCR_IsValidTrigger_C(SCR_tt_Trigger_* t);
void SCR_CallTrigger_C(SCR_tt_Trigger_* t);
long SCR_StringIDIsValid_C(SCR_tt_StringID_& id);
long SCR_IsModel_C(SCR* s, unsigned long id);
long ZDE_ZdeMdfGetAllOverlaps_C(ZDE* z, OBJ** arr, long a, long b);
float MTH_FloatCurve_C(MTH_tt_Curve* c, float t);
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
object Global_DuplicateInMyWorld(SCR* scr, object a, object b, object c);
extern long lbl_1_bss_28;

class RS2_EnemyManager_libs {
public:
    object EnemyManager_GetEnemyActive(long i);
};
class RS2_Enemy_libs {
public:
    void Enemy_SetEnemyGround(float z);
};
class RS2_PickUp_libs {
public:
    void RS2_PickUp_UpdateZMin(float z);
    void RS2_PickUp_ExternalVelocity(vector v);
};

inline vector BankingOf(OBJ* o) { vector r; OBJ_BankingGet_C(o, (MTH_tt_Vector3*)&r); return r; }
inline vector SightOf(OBJ* o) { vector r; OBJ_SightGet_C(o, (MTH_tt_Vector3*)&r); return r; }
inline const vector& Ref(const vector& v) { return v; }
inline vector PosOf(OBJ* o) { vector r; OBJ_PosGet_C(o, (MTH_tt_Vector3*)&r); return r; }

#define SV(off) (*(long*)((char*)m_vars + (off)))
#define SVF(off) (*(float*)((char*)m_vars + (off)))
#define VAR(T, off) (*(T*)((char*)m_vars + (off)))
#define KEY(i) (*(OBJ**)((char*)m_initVars + (i) * 4 + 0x454))

#define MOVER_LEAVE_KEY() \
    Mover_OnLeaveKeyPlaySound(); \
    if (SCR_IsValidTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + SV(0x3a0) * 0xe0 + 0x12d4))) { \
        SCR_CallTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + SV(0x3a0) * 0xe0 + 0x12d4)); \
    } \
    if (SCR_StringIDIsValid_C(*(SCR_tt_StringID_*)((char*)m_initVars + SV(0x3a0) * 0xc + 0x21d4))) { \
        ((Message_LIB*)this)->MSGLIB_SendMessage(*(S_Message*)((char*)m_initVars + SV(0x3a0) * 0xc + 0x21d4)); \
    }

class RS2_Mover_libs : public SCR2CPP_BaseModel, public virtual Message_LIB, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0x10
    void* m_initVars;   // 0x14
    void* m_staticVars;   // 0x18
    char m_pad1C[0x18];   // unknown members up to 0x34
    RS2_Mover_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Mover_libs();
    virtual void Mover_AddImpactArea(long, long, long, vector, vector, vector);
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_);
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    long CB_Mover_Sfx(ViD_tt_Stock_&);
    void Mover_AnimInitializeColMap();
    void Mover_AttachObjectToBone(object, long, vector);
    long Mover_Base_Init(SCR*);
    static void Mover_Base_StaticInit();
    long Mover_Callbacks_Init(SCR*);
    static void Mover_Callbacks_StaticInit();
    long Mover_Checkpoints_Init(SCR*);
    static void Mover_Checkpoints_StaticInit();
    void Mover_ComputePositionAndRotation(long);
    void Mover_CountKey();
    long Mover_FirstInit(ViD_tt_Stock_&);
    long Mover_GetCurve(long);
    float Mover_GetDuration(long);
    void Mover_GoToNextBlockNormal();
    void Mover_GoToNextBlockReverse();
    void Mover_GoTo(long);
    void Mover_InDirection(long);
    long Mover_InitCallback_Init(SCR*);
    static void Mover_InitCallback_StaticInit();
    long Mover_IsEnemyOn(object);
    long Mover_IsOnFirstKey();
    long Mover_IsOnLastKey();
    void Mover_IsPickUpOn(object);
    void Mover_LeaveCurrentKey();
    long Mover_MessageImplementation_Init(SCR*);
    static void Mover_MessageImplementation_StaticInit();
    void Mover_OnArriveKeyPlaySound();
    void Mover_OnLeaveKeyPlaySound();
    void Mover_OnLeaveStopSound();
    void Mover_PlayAnim();
    void Mover_PlayNormal();
    void Mover_PlayReverse();
    long Mover_Public_Init(SCR*);
    static void Mover_Public_StaticInit();
    void Mover_Reset();
    void Mover_SetCurrentKey(long);
    void Mover_SetCurve(long, long);
    void Mover_SetDirectionNormal(long);
    void Mover_SetDuration(long, float);
    void Mover_TeleportTo(long, long);
    void Mover_UnlockWay();
    long TExec_Mover_Activate(ViD_tt_Stock_&);
    long TExec_Mover_DeactivateOnPlace(ViD_tt_Stock_&);
    long TExec_Mover_GoNextBlockNormal(ViD_tt_Stock_&);
    long TExec_Mover_GoNextBlockReverse(ViD_tt_Stock_&);
    long TExec_Mover_GoToThroughtBlock(ViD_tt_Stock_&);
    long TExec_Mover_LockKey(ViD_tt_Stock_&);
    long TExec_Mover_PauseAnim(ViD_tt_Stock_&);
    long TExec_Mover_PlayAnim(ViD_tt_Stock_&);
    long TExec_Mover_PlayFromStart(ViD_tt_Stock_&);
    long TExec_Mover_PlayNormal(ViD_tt_Stock_&);
    long TExec_Mover_PlayReverse(ViD_tt_Stock_&);
    long TExec_Mover_StopAnim(ViD_tt_Stock_&);
    long TExec_Mover_SwitchDirection(ViD_tt_Stock_&);
    long TExec_Mover_TeleportTo(ViD_tt_Stock_&);
    long TExec_Mover_UnlockKey(ViD_tt_Stock_&);
    static long TRIGGER_CB_Mover_Sfx(void*, ViD_tt_Stock_&);
    static long TRIGGER_Mover_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_Activate(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_DeactivateOnPlace(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_GoNextBlockNormal(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_GoNextBlockReverse(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_GoToThroughtBlock(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_LockKey(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_PauseAnim(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_PlayAnim(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_PlayFromStart(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_PlayNormal(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_PlayReverse(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_StopAnim(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_SwitchDirection(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_TeleportTo(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_UnlockKey(void*, ViD_tt_Stock_&);
};

void RS2_Mover_libs::Mover_Public_StaticInit() {}

long RS2_Mover_libs::Mover_Public_Init(SCR* scr) {
    return 0;
}

void RS2_Mover_libs::Mover_CountKey() {
    SCR2CPP_Context ctx(m_scr);
    SV(0x3a4) = 0;
    for (long i = 0; i < 16; i++) {
        if (((long*)((char*)m_initVars + 0x454))[i] != 0) {
            SV(0x3a4)++;
        } else {
            i = 16;
        }
    }
}

void RS2_Mover_libs::Mover_Reset() {
    SCR2CPP_Context ctx(m_scr);
    SV(0x3a0) = 0;
    SV(0x3a8) = 2;
    SV(0x3ac) = 0;
    SV(0x3b0) = 0;
    SVF(0x3b4) = 1.0f;
}

void RS2_Mover_libs::Mover_UnlockWay() {
    SCR2CPP_Context ctx(m_scr);
    Mover_CountKey();
    for (long i = 0; i < SV(0x3a4); i++) {
        *(long*)((char*)m_vars + i * 4 + 0x21c) = 0;
    }
}

long RS2_Mover_libs::Mover_IsOnLastKey() {
    SCR2CPP_Context ctx(m_scr);
    Mover_CountKey();
    if (SV(0x3a0) + 1 == SV(0x3a4)) {
        return 1;
    }
    return 0;
}

long RS2_Mover_libs::Mover_IsOnFirstKey() {
    SCR2CPP_Context ctx(m_scr);
    if (SV(0x3a0) == 0 && SV(0x3a8) == 1) {
        return 1;
    }
    return 0;
}

long RS2_Mover_libs::Mover_IsEnemyOn(object o) {
    SCR2CPP_Context ctx(m_scr);
    object tab[5];
    long n = ZDE_ZdeMdfGetAllOverlaps_C(VAR(ZDE*, 0x3c4), (OBJ**)tab, 5, 4);
    if (n > 0) {
        for (long i = 0; i < n; i++) {
            if ((unsigned long)o.m_handle == (unsigned long)tab[i].m_handle) {
                return 1;
            }
        }
    }
    return 0;
}

void RS2_Mover_libs::Mover_IsPickUpOn(object o) {
    SCR2CPP_Context ctx(m_scr);
    object tab[5];
    long n = ZDE_ZdeMdfGetAllOverlaps_C(VAR(ZDE*, 0x3c4), (OBJ**)tab, 5, 4);
    if (n > 0) {
        for (long i = 0; i < n; i++) {
            void* mdf = OBJ_MDFGet_C((OBJ*)tab[i].m_handle, 0, 0);
            if (mdf != 0 && SCR_IsModel_C((SCR*)mdf, lbl_1_bss_28)) {
                ((RS2_PickUp_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(*(OBJ**)((char*)m_vars + i * 4 + 0x3d0), 0, 0)))
                    ->RS2_PickUp_UpdateZMin(PosOf(m_obj).z);
            }
        }
    }
}

void RS2_Mover_libs::Mover_ComputePositionAndRotation(long k) {
    SCR2CPP_Context ctx(m_scr);
    vector bA;
    vector bB;
    vector bBlend;
    vector sA;
    vector sB;
    vector sBlend;
    vector pA;
    vector pB;
    vector pBlend;
    float t;
    long curve;
    long i;
    if (SV(0x3b0) == 0) {
        curve = *(long*)((char*)m_vars + k * 4 + 0x25c);
        bA = BankingOf(KEY(SV(0x3a0)));
        sA = SightOf(KEY(SV(0x3a0)));
        pA = PosOf(KEY(SV(0x3a0)));
        bB = BankingOf(KEY(k));
        sB = SightOf(KEY(k));
        pB = PosOf(KEY(k));
        t = 1.0f - SVF(0x3b4);
    } else {
        curve = *(long*)((char*)m_vars + SV(0x3a0) * 4 + 0x25c);
        bA = BankingOf(KEY(k));
        sA = SightOf(KEY(k));
        pA = PosOf(KEY(k));
        bB = BankingOf(KEY(SV(0x3a0)));
        sB = SightOf(KEY(SV(0x3a0)));
        pB = PosOf(KEY(SV(0x3a0)));
        t = SVF(0x3b4);
    }
    switch (curve) {
    case 0:
        t = t;
        break;
    case 1:
        t = t * t;
        break;
    case 2:
        t = t * (t * t);
        break;
    case 3:
        t = 2.0f * t - t * t;
        break;
    case 4:
        t = MTH_FloatCurve_C(VAR(MTH_tt_Curve*, 0x3b8), t);
        break;
    default:
        break;
    }
    bBlend = vector(bA.x * (1.0f - t) + bB.x * t, bA.y * (1.0f - t) + bB.y * t, bA.z * (1.0f - t) + bB.z * t);
    sBlend = vector(sA.x * (1.0f - t) + sB.x * t, sA.y * (1.0f - t) + sB.y * t, sA.z * (1.0f - t) + sB.z * t);
    pBlend = vector(pA.x * (1.0f - t) + pB.x * t, pA.y * (1.0f - t) + pB.y * t, pA.z * (1.0f - t) + pB.z * t);
    if (SV(0x1d8) >= 2) {
        for (i = 0; i < 6; i++) {
            object e = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))
                ->EnemyManager_GetEnemyActive(i);
            long h = (long)e.m_handle;
            if (*(volatile long*)&e.m_handle != 0 && Mover_IsEnemyOn(ObjFromHandle(h))) {
                ((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)h, 0, 0)))
                    ->Enemy_SetEnemyGround(PosOf(m_obj).z);
            }
        }
    }
    if (SV(0x1d8) >= 2) {
        object tab[30];
        long n = ZDE_ZdeMdfGetAllOverlaps_C(VAR(ZDE*, 0x3c4), (OBJ**)((char*)m_vars + 0x3d0), 30, 4);
        if (n > 0) {
            for (i = 0; i < n; i++) {
                void* mdf = OBJ_MDFGet_C(*(OBJ**)((char*)m_vars + i * 4 + 0x3d0), 0, 0);
                if (mdf != 0 && SCR_IsModel_C((SCR*)mdf, lbl_1_bss_28)) {
                    vector* p;
                    ((RS2_PickUp_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(*(OBJ**)((char*)m_vars + i * 4 + 0x3d0), 0, 0)))
                        ->RS2_PickUp_ExternalVelocity(Ref(vector(pBlend.x - p->x, pBlend.y - p->y, pBlend.z - (p = &PosOf(m_obj))->z)));
                    ((RS2_PickUp_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(*(OBJ**)((char*)m_vars + i * 4 + 0x3d0), 0, 0)))
                        ->RS2_PickUp_UpdateZMin(PosOf(m_obj).z);
                }
            }
        }
    }
    OBJ_SightSet_C((OBJ*)SCR_ObjMe_C(), (MTH_tt_Vector3*)&sBlend, (MTH_tt_Vector3*)&bBlend);
    OBJ_PosSet_C((OBJ*)SCR_ObjMe_C(), (MTH_tt_Vector3*)&pBlend);
}

void RS2_Mover_libs::Mover_OnLeaveKeyPlaySound() {
    SCR2CPP_Context ctx(m_scr);
    void* mdf = OBJ_MDFGet_C(m_obj, 0x16, 0);
    if (mdf != 0) {
        SND_Play_C((SNK*)mdf, *(long*)((char*)m_vars + SV(0x3a0) * 4 + 0x2e0), (OBJ*)SCR_ObjMe_C(), 0);
        SND_Play_C((SNK*)mdf, *(long*)((char*)m_vars + SV(0x3a0) * 4 + 0x2a0), (OBJ*)SCR_ObjMe_C(), 0);
    }
}

void RS2_Mover_libs::Mover_OnLeaveStopSound() {
    SCR2CPP_Context ctx(m_scr);
    void* mdf = OBJ_MDFGet_C(m_obj, 0x16, 0);
    if (mdf != 0) {
        SND_Stop_C((SNK*)mdf, *(long*)((char*)m_vars + SV(0x3a0) * 4 + 0x2e0), (OBJ*)SCR_ObjMe_C(), 0);
    }
}

void RS2_Mover_libs::Mover_OnArriveKeyPlaySound() {
    SCR2CPP_Context ctx(m_scr);
    void* mdf = OBJ_MDFGet_C(m_obj, 0x16, 0);
    if (mdf != 0) {
        SND_Play_C((SNK*)mdf, *(long*)((char*)m_vars + SV(0x3a0) * 4 + 0x320), (OBJ*)SCR_ObjMe_C(), 0);
    }
}

void RS2_Mover_libs::Mover_LeaveCurrentKey() {
    SCR2CPP_Context ctx(m_scr);
    Mover_CountKey();
    if (SV(0x3bc) != -1) {
        if (SV(0x3bc) > SV(0x3a0)) {
            if (SV(0x3b0) != 0) {
                SV(0x3b0) = 0;
            }
            SV(0x3a8) = 2;
            MOVER_LEAVE_KEY();
        } else if (SV(0x3bc) < SV(0x3a0)) {
            if (SV(0x3b0) == 0) {
                SV(0x3b0) = 1;
            }
            SV(0x3a8) = 2;
            MOVER_LEAVE_KEY();
        } else {
            SV(0x3c0) = 1;
        }
    } else if (SV(0x3b0) == 0) {
        if (SV(0x3a0) + 1 < SV(0x3a4)) {
            SV(0x3a8) = 2;
            MOVER_LEAVE_KEY();
        } else if (SV(0xe4) == 1) {
            SV(0x3ac) = SV(0x3ac) + 1;
            if (SV(0xe8) == -1 || SV(0x3ac) <= SV(0xe8)) {
                SV(0x3a8) = 2;
                SV(0x3a0) = 0;
                MOVER_LEAVE_KEY();
            } else {
                SV(0x3c0) = 1;
                SV(0x3a8) = 1;
            }
        } else if (SV(0xe4) == 2) {
            SV(0x3b0) = 1;
            SV(0x3a8) = 2;
            MOVER_LEAVE_KEY();
        } else {
            SV(0x3c0) = 1;
            SV(0x3a8) = 1;
        }
    } else {
        if (SV(0x3a0) != 0) {
            SV(0x3a8) = 2;
            MOVER_LEAVE_KEY();
        } else {
            SV(0x3ac) = SV(0x3ac) + 1;
            SV(0x3b0) = 0;
            SV(0x3a0) = 0;
            if (SV(0xe8) == -1 || SV(0x3ac) <= SV(0xe8)) {
                SV(0x3a8) = 2;
                MOVER_LEAVE_KEY();
            } else {
                SV(0x3c0) = 1;
                SV(0x3a8) = 1;
            }
        }
    }
    SVF(0x3b4) = 1.0f;
}

void RS2_Mover_libs::Mover_SetDirectionNormal(long b) {
    SCR2CPP_Context ctx(m_scr);
    if (b != 0) {
        SV(0x3b0) = 0;
    } else {
        SV(0x3b0) = 1;
    }
}

void RS2_Mover_libs::Mover_InDirection(long d) {
    SCR2CPP_Context ctx(m_scr);
    if (SV(0x3b0) != d) {
        SV(0x3b0) = d;
        if (SV(0x3a8) == 2) {
            if (d == 0) {
                SV(0x3a0) = SV(0x3a0) - 1;
            } else {
                SV(0x3a0) = SV(0x3a0) + 1;
            }
        } else {
            MOVER_LEAVE_KEY();
        }
        SVF(0x3b4) = 1.0f - SVF(0x3b4);
    }
    SV(0x3c0) = 0;
    SV(0x3bc) = -1;
}

void RS2_Mover_libs::Mover_PlayAnim() {
    SCR2CPP_Context ctx(m_scr);
    if (SV(0x368) != 0) {
        MDF_ControlApplySet_C((MDF*)SV(0x368), 1);
        ACT_CurSet_C((ACT*)SV(0x368), SV(0x36c), 0);
    }
}

void RS2_Mover_libs::Mover_PlayNormal() {
    SCR2CPP_Context ctx(m_scr);
    if (SV(0x364) == 0) {
        Mover_InDirection(0);
    } else {
        Mover_PlayAnim();
    }
}

void RS2_Mover_libs::Mover_PlayReverse() {
    SCR2CPP_Context ctx(m_scr);
    Mover_InDirection(1);
}

void RS2_Mover_libs::Mover_GoTo(long k) {
    SCR2CPP_Context ctx(m_scr);
    Mover_CountKey();
    if (k < SV(0x3a4) && k > -1) {
        SV(0x3bc) = k;
        SV(0x3c0) = 0;
    }
}

void RS2_Mover_libs::Mover_SetCurrentKey(long k) {
    SCR2CPP_Context ctx(m_scr);
    Mover_CountKey();
    if (k < SV(0x3a4) && k > -1) {
        MTH_tt_Vector3 sight;
        MTH_tt_Vector3 banking;
        MTH_tt_Vector3 pos;
        OBJ_BankingGet_C((OBJ*)((long*)((char*)m_initVars + 0x454))[k], &banking);
        OBJ_SightGet_C((OBJ*)((long*)((char*)m_initVars + 0x454))[k], &sight);
        OBJ_SightSet_C((OBJ*)SCR_ObjMe_C(), &sight, &banking);
        OBJ_PosGet_C((OBJ*)((long*)((char*)m_initVars + 0x454))[k], &pos);
        OBJ_PosSet_C((OBJ*)SCR_ObjMe_C(), &pos);
        SV(0x3a0) = k;
        SV(0x3a8) = 1;
        SV(0x3c0) = 1;
    }
}

void RS2_Mover_libs::Mover_TeleportTo(long k, long f) {
    SCR2CPP_Context ctx(m_scr);
    Mover_CountKey();
    if (k < SV(0x3a4) && k > -1) {
        MTH_tt_Vector3 s, b, p;
        OBJ_BankingGet_C(*(OBJ**)((char*)m_initVars + 0x454 + k * 4), &b);
        OBJ_SightGet_C(*(OBJ**)((char*)m_initVars + 0x454 + k * 4), &s);
        OBJ_SightSet_C((OBJ*)SCR_ObjMe_C(), &s, &b);
        OBJ_PosGet_C(*(OBJ**)((char*)m_initVars + 0x454 + k * 4), &p);
        OBJ_PosSet_C((OBJ*)SCR_ObjMe_C(), &p);
        SV(0x3a0) = k;
        SV(0x3a8) = 1;
        SV(0x3c0) = 1;
        if (f != 0) {
            Mover_OnArriveKeyPlaySound();
            if (SCR_IsValidTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + SV(0x3a0) * 0xe0 + 0x4d4))) {
                SCR_CallTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + SV(0x3a0) * 0xe0 + 0x4d4));
            }
            if (SCR_StringIDIsValid_C(*(SCR_tt_StringID_*)((char*)m_initVars + SV(0x3a0) * 0xc + 0x2114))) {
                ((Message_LIB*)this)->MSGLIB_SendMessage(*(S_Message*)((char*)m_initVars + SV(0x3a0) * 0xc + 0x2114));
            }
        }
    }
}

float RS2_Mover_libs::Mover_GetDuration(long i) {
    SCR2CPP_Context ctx(m_scr);
    return *(float*)((char*)m_vars + i * 4 + 0x1dc);
}

void RS2_Mover_libs::Mover_SetDuration(long i, float v) {
    SCR2CPP_Context ctx(m_scr);
    *(float*)((char*)m_vars + i * 4 + 0x1dc) = v;
}

long RS2_Mover_libs::Mover_GetCurve(long i) {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_vars + i * 4 + 0x25c);
}

void RS2_Mover_libs::Mover_SetCurve(long i, long v) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_vars + i * 4 + 0x25c) = v;
}

void RS2_Mover_libs::Mover_AttachObjectToBone(object o, long ch, vector off) {
    SCR2CPP_Context ctx(m_scr);
    void* mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 6, 0);
    if (mdf != 0) {
        OBJ* bone = SKL_ObjGetByChannel_C((SKL*)mdf, ch);
        if (bone != 0) {
            OBJ_HieSetFather_C((OBJ*)o.m_handle, bone);
            MTH_tt_Matrix44 m;
            OBJ_RotationGetM44_C(bone, &m);
            OBJ_RotationSetM44_C((OBJ*)o.m_handle, &m);
            vector p;
            OBJ_PosGet_C(bone, (MTH_tt_Vector3*)&p);
            OBJ_PosSet_C((OBJ*)o.m_handle, (MTH_tt_Vector3*)&p);
            OBJ_local_PosSet_C((OBJ*)o.m_handle, (MTH_tt_Vector3*)&off);
        }
    }
}

void RS2_Mover_libs::Mover_AddImpactArea(long a, long b, long c, const vector p, vector q, vector r) {
    SCR2CPP_Context ctx(m_scr);
    object o = Global_DuplicateInMyWorld(m_scr, *(object*)&m_obj, *(object*)((char*)m_vars + a * 4 + 0x388), ObjMe());
    object o2 = o;
    if (*(volatile long*)&o.m_handle != 0) {
        Mover_AttachObjectToBone(o2, c, p);
    }
}

void RS2_Mover_libs::Mover_AnimInitializeColMap() {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 5; i++) {
        if (*(long*)((char*)m_vars + i * 4 + 0x388) != 0) {
            Mover_AddImpactArea(i, 0, *(long*)((char*)m_vars + i * 4 + 0x374),
                vector(0.0f, 0.0f, 0.0f), vector(0.5f, 0.75f, 0.0f), vector(0.0f, 0.0f, 0.0f));
        }
    }
}

void RS2_Mover_libs::Mover_Base_StaticInit() {
    lbl_1_bss_28 = 0x83016da;
}

long RS2_Mover_libs::Mover_Base_Init(SCR* scr) {
    return 0;
}

long RS2_Mover_libs::TExec_Mover_Activate(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    SV(0xe0) = 1;
    return 0;
}

long RS2_Mover_libs::TExec_Mover_DeactivateOnPlace(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    SV(0xe0) = 0;
    return 0;
}

long RS2_Mover_libs::TExec_Mover_PlayReverse(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    Mover_PlayReverse();
    return 0;
}
