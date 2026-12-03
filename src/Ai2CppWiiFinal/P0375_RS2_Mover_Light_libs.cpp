#include "ai2cpp/interfaces.h"

struct ViD_tt_Stock_;
struct MDF;
struct SNK;
struct SCR_tt_Function_;
struct MTH_tt_Curve;
struct S_Message { SCR_tt_StringID_ id; long arg; };

long SCR_ObjMe_C();
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
long MDF_ControlApplySet_C(MDF* m, long v);
long MDF_IsApply_C(MDF* m);
long OBJ_IsApply_C(OBJ* o);
long OBJ_IsRender_C(OBJ* o);
void OBJ_ControlApplySet_C(OBJ* o, long v);
void OBJ_ControlRenderSet_C(OBJ* o, long v);
void SND_Play_C(SNK* s, long id, OBJ* o, long v);
void SND_Stop_C(SNK* s, long id, OBJ* o, long v);
long SCR_IsValidTrigger_C(SCR_tt_Trigger_* t);
void SCR_CallTrigger_C(SCR_tt_Trigger_* t);
long SCR_StringIDIsValid_C(SCR_tt_StringID_& id);
long SCR_StringIDIsEqual_C(SCR_tt_StringID_& a, SCR_tt_StringID_& b);
void OBJ_BankingGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightSet_C(OBJ* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void OBJ_PosSet_C(OBJ* o, MTH_tt_Vector3* v);
long OBJ_ListGet_C(OBJ* o);
void OBJ_ListSet_C(OBJ* o, long v);
void MTH_VecBlend_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b, float t, MTH_tt_Vector3* out);
float MTH_FloatCurve_C(MTH_tt_Curve* c, float t);
void SCR_TrackChange_C(long a, SCR_tt_Function_* f);
unsigned long LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);
void DBG_TraceString_C(SCR* scr, long level, char* s);

static void* lbl_1_bss_DF8;

#define IVAR(T, off) (*(T*)((char*)m_initVars + (off)))
#define MREC(i) (*(MLMsgRec*)((char*)m_initVars + 0x3e8 + (i) * 12))

struct MLMsgRec { long arg; SCR_tt_StringID_ id; };

class RS2_Mover_Light_libs : public SCR2CPP_BaseModel, public virtual Message_LIB, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0x10
    void* m_initVars;   // 0x14
    void* m_staticVars;   // 0x18
    char m_pad1C[0x14];   // unknown members up to 0x30
    RS2_Mover_Light_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Mover_Light_libs();
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_);
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    void MoverLight_Activate();
    void MoverLight_ComputePositionAndRotation();
    void MoverLight_CountKey();
    void MoverLight_Deactivate();
    void MoverLight_InDirection(long);
    long MoverLight_IsOnFirstKey();
    long MoverLight_IsOnLastKey();
    long MoverLight_LastInit(ViD_tt_Stock_&);
    void MoverLight_LeaveCurrentKey();
    void MoverLight_OnArriveKeyPlaySound();
    void MoverLight_OnArriveTrigger();
    void MoverLight_OnLeaveKeyPlaySound();
    void MoverLight_OnLeaveStopSound();
    void MoverLight_OnLeaveTrigger();
    void MoverLight_PlayNormal();
    void MoverLight_PlayReverse();
    void MoverLight_Reset();
    void MoverLight_SetCurrentKeyWithTriggers(long);
    void MoverLight_SetCurrentKey(long);
    void MoverLight_SetDirection(long);
    void MoverLight_TeleportTo(long, long);
    long Mover_Light_CB_Init(SCR*);
    static void Mover_Light_CB_StaticInit();
    long Mover_Light_Checkpoints_Init(SCR*);
    static void Mover_Light_Checkpoints_StaticInit();
    long Mover_Light_Functions_Init(SCR*);
    static void Mover_Light_Functions_StaticInit();
    long Mover_Light_Message_Init(SCR*);
    static void Mover_Light_Message_StaticInit();
    long Mover_Light_Public_Init(SCR*);
    static void Mover_Light_Public_StaticInit();
    long TE_MoverLight_Activate(ViD_tt_Stock_&);
    long TE_MoverLight_DeactivateOnPlace(ViD_tt_Stock_&);
    long TE_MoverLight_PlayNormal(ViD_tt_Stock_&);
    long TE_MoverLight_PlayReverse(ViD_tt_Stock_&);
    long TE_MoverLight_SwitchDirection(ViD_tt_Stock_&);
    long TE_MoverLight_TeleportTo(ViD_tt_Stock_&);
    static long TRIGGER_MoverLight_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TE_MoverLight_Activate(void*, ViD_tt_Stock_&);
    static long TRIGGER_TE_MoverLight_DeactivateOnPlace(void*, ViD_tt_Stock_&);
    static long TRIGGER_TE_MoverLight_PlayNormal(void*, ViD_tt_Stock_&);
    static long TRIGGER_TE_MoverLight_PlayReverse(void*, ViD_tt_Stock_&);
    static long TRIGGER_TE_MoverLight_SwitchDirection(void*, ViD_tt_Stock_&);
    static long TRIGGER_TE_MoverLight_TeleportTo(void*, ViD_tt_Stock_&);
};

// MoverLight_Reset__20RS2_Mover_Light_libsFv
void RS2_Mover_Light_libs::MoverLight_Reset() {
    SCR2CPP_Context ctx(m_scr);
    IVAR(long, 0x3cc) = 0;
    IVAR(long, 0x3d0) = 0;
    IVAR(long, 0x3d4) = 0;
    IVAR(long, 0x3d8) = 0;
    IVAR(float, 0x3dc) = 1.0f;
}

// MoverLight_Deactivate__20RS2_Mover_Light_libsFv
void RS2_Mover_Light_libs::MoverLight_Deactivate() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)m_vars = 0;
    MDF_ControlApplySet_C((MDF*)m_scr, 0);
}

// MoverLight_Activate__20RS2_Mover_Light_libsFv
void RS2_Mover_Light_libs::MoverLight_Activate() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)m_vars = 1;
    MDF_ControlApplySet_C((MDF*)m_scr, 1);
}

// MoverLight_IsOnLastKey__20RS2_Mover_Light_libsFv
long RS2_Mover_Light_libs::MoverLight_IsOnLastKey() {
    SCR2CPP_Context ctx(m_scr);
    if (IVAR(long, 0x3cc) == 1) {
        if (IVAR(long, 0x3d0) == 0) {
            return 1;
        }
    }
    return 0;
}

// MoverLight_IsOnFirstKey__20RS2_Mover_Light_libsFv
long RS2_Mover_Light_libs::MoverLight_IsOnFirstKey() {
    SCR2CPP_Context ctx(m_scr);
    if (IVAR(long, 0x3cc) == 0) {
        if (IVAR(long, 0x3d0) == 0) {
            return 1;
        }
    }
    return 0;
}

// NONMATCHING: 96.8% mode-0 compare dropped by the compiler (original keeps cmpwi 0 before the 1..4 chain)
// MoverLight_ComputePositionAndRotation__20RS2_Mover_Light_libsFv
void RS2_Mover_Light_libs::MoverLight_ComputePositionAndRotation() {
    SCR2CPP_Context ctx(m_scr);
    float t;
    if (IVAR(long, 0x3d8) == 0) {
        t = 1.0f - IVAR(float, 0x3dc);
    } else {
        t = IVAR(float, 0x3dc);
    }
    long mode = *(long*)((char*)m_initVars + 0x3a8 + IVAR(long, 0x3cc) * 4);
    switch (mode) {
    case 0:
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
        t = MTH_FloatCurve_C(IVAR(MTH_tt_Curve*, 0x3e4), t);
        break;
    default:
        break;
    }
    MTH_tt_Vector3 sBlend, sB, sA;
    MTH_tt_Vector3 bBlend, bB, bA;
    MTH_tt_Vector3 pBlend, pB, pA;
    OBJ_BankingGet_C(IVAR(OBJ*, 0x14), &bA);
    OBJ_BankingGet_C(IVAR(OBJ*, 0x10), &bB);
    MTH_VecBlend_C(&bB, &bA, t, &bBlend);
    OBJ_SightGet_C(IVAR(OBJ*, 0x14), &sA);
    OBJ_SightGet_C(IVAR(OBJ*, 0x10), &sB);
    MTH_VecBlend_C(&sB, &sA, t, &sBlend);
    OBJ_SightSet_C((OBJ*)SCR_ObjMe_C(), &sBlend, &bBlend);
    OBJ_PosGet_C(IVAR(OBJ*, 0x14), &pA);
    OBJ_PosGet_C(IVAR(OBJ*, 0x10), &pB);
    MTH_VecBlend_C(&pB, &pA, t, &pBlend);
    OBJ_PosSet_C((OBJ*)SCR_ObjMe_C(), &pBlend);
}

// MoverLight_OnLeaveKeyPlaySound__20RS2_Mover_Light_libsFv
void RS2_Mover_Light_libs::MoverLight_OnLeaveKeyPlaySound() {
    SCR2CPP_Context ctx(m_scr);
    void* m = OBJ_MDFGet_C(m_obj, 0x16, 0);
    if (m != 0) {
        SND_Play_C((SNK*)m, *(long*)((char*)m_initVars + IVAR(long, 0x3cc) * 4 + 0x3bc), (OBJ*)SCR_ObjMe_C(), 0);
        SND_Play_C((SNK*)m, *(long*)((char*)m_initVars + IVAR(long, 0x3cc) * 4 + 0x3b4), (OBJ*)SCR_ObjMe_C(), 0);
    }
}

// MoverLight_OnLeaveStopSound__20RS2_Mover_Light_libsFv
void RS2_Mover_Light_libs::MoverLight_OnLeaveStopSound() {
    SCR2CPP_Context ctx(m_scr);
    void* m = OBJ_MDFGet_C(m_obj, 0x16, 0);
    if (m != 0) {
        SND_Stop_C((SNK*)m, *(long*)((char*)m_initVars + IVAR(long, 0x3cc) * 4 + 0x3bc), (OBJ*)SCR_ObjMe_C(), 0);
    }
}

// MoverLight_OnArriveKeyPlaySound__20RS2_Mover_Light_libsFv
void RS2_Mover_Light_libs::MoverLight_OnArriveKeyPlaySound() {
    SCR2CPP_Context ctx(m_scr);
    void* m = OBJ_MDFGet_C(m_obj, 0x16, 0);
    if (m != 0) {
        SND_Play_C((SNK*)m, *(long*)((char*)m_initVars + IVAR(long, 0x3cc) * 4 + 0x3c4), (OBJ*)SCR_ObjMe_C(), 0);
    }
}

// MoverLight_OnLeaveTrigger__20RS2_Mover_Light_libsFv
void RS2_Mover_Light_libs::MoverLight_OnLeaveTrigger() {
    SCR2CPP_Context ctx(m_scr);
    if (SCR_IsValidTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + IVAR(long, 0x3cc) * 0xe0 + 0x1e8))) {
        SCR_CallTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + IVAR(long, 0x3cc) * 0xe0 + 0x1e8));
    }
    if (SCR_StringIDIsValid_C(*(SCR_tt_StringID_*)((char*)m_initVars + IVAR(long, 0x3cc) * 0xc + 0x440))) {
        ((Message_LIB*)this)->MSGLIB_SendMessage(*(S_Message*)((char*)m_initVars + IVAR(long, 0x3cc) * 0xc + 0x440));
    }
}

// MoverLight_OnArriveTrigger__20RS2_Mover_Light_libsFv
void RS2_Mover_Light_libs::MoverLight_OnArriveTrigger() {
    SCR2CPP_Context ctx(m_scr);
    if (SCR_IsValidTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + IVAR(long, 0x3cc) * 0xe0 + 0x28))) {
        SCR_CallTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + IVAR(long, 0x3cc) * 0xe0 + 0x28));
    }
    if (SCR_StringIDIsValid_C(*(SCR_tt_StringID_*)((char*)m_initVars + IVAR(long, 0x3cc) * 0xc + 0x428))) {
        ((Message_LIB*)this)->MSGLIB_SendMessage(*(S_Message*)((char*)m_initVars + IVAR(long, 0x3cc) * 0xc + 0x428));
    }
}

// MoverLight_LeaveCurrentKey__20RS2_Mover_Light_libsFv
void RS2_Mover_Light_libs::MoverLight_LeaveCurrentKey() {
    SCR2CPP_Context ctx(m_scr);
    if (IVAR(long, 0x3cc) != 0) goto L428;
    if (IVAR(long, 0x3d8) != 0) goto L3A4;
    IVAR(long, 0x3d0) = 2;
    MoverLight_OnLeaveKeyPlaySound();
    MoverLight_OnLeaveTrigger();
    goto END;
L3A4:
    if (IVAR(long, 0x8) == 0) goto L414;
    IVAR(long, 0x3d4) = IVAR(long, 0x3d4) + 1;
    if (IVAR(long, 0xc) == -1) goto L3D8;
    if (IVAR(long, 0x3d4) > IVAR(long, 0xc)) goto L400;
L3D8:
    IVAR(long, 0x3d0) = 2;
    IVAR(long, 0x3d8) = 0;
    MoverLight_OnLeaveKeyPlaySound();
    MoverLight_OnLeaveTrigger();
    goto END;
L400:
    IVAR(long, 0x3d0) = 0;
    MoverLight_Deactivate();
    goto END;
L414:
    IVAR(long, 0x3d0) = 0;
    MoverLight_Deactivate();
    goto END;
L428:
    if (IVAR(long, 0x3d8) != 1) goto L450;
    IVAR(long, 0x3d0) = 2;
    MoverLight_OnLeaveKeyPlaySound();
    MoverLight_OnLeaveTrigger();
    goto END;
L450:
    if (IVAR(long, 0x8) != 1) goto L4C8;
    IVAR(long, 0x3d4) = IVAR(long, 0x3d4) + 1;
    if (IVAR(long, 0xc) == -1) goto L484;
    if (IVAR(long, 0x3d4) > IVAR(long, 0xc)) goto L4B4;
L484:
    IVAR(long, 0x3d0) = 2;
    IVAR(long, 0x3d8) = 0;
    IVAR(long, 0x3cc) = 0;
    MoverLight_OnLeaveKeyPlaySound();
    MoverLight_OnLeaveTrigger();
    goto END;
L4B4:
    IVAR(long, 0x3d0) = 0;
    MoverLight_Deactivate();
    goto END;
L4C8:
    if (IVAR(long, 0x8) != 2) goto L4F8;
    IVAR(long, 0x3d0) = 2;
    IVAR(long, 0x3d8) = 1;
    MoverLight_OnLeaveKeyPlaySound();
    MoverLight_OnLeaveTrigger();
    goto END;
L4F8:
    IVAR(long, 0x3d0) = 0;
    MoverLight_Deactivate();
END:
    IVAR(float, 0x3dc) = 1.0f;
}

// MoverLight_InDirection__20RS2_Mover_Light_libsFl
void RS2_Mover_Light_libs::MoverLight_InDirection(long d) {
    SCR2CPP_Context ctx(m_scr);
    if (IVAR(long, 0x3d8) != d) {
        IVAR(long, 0x3d8) = d;
        if (IVAR(long, 0x3d0) == 2) {
            if (d == 0) {
                IVAR(long, 0x3cc) = 0;
            } else {
                IVAR(long, 0x3cc) = 1;
            }
            IVAR(float, 0x3dc) = 1.0f - IVAR(float, 0x3dc);
        } else {
            MoverLight_LeaveCurrentKey();
        }
    } else {
        if (IVAR(long, 0x3d0) != 2) {
            MoverLight_LeaveCurrentKey();
        }
    }
}

// MoverLight_SetDirection__20RS2_Mover_Light_libsFl
void RS2_Mover_Light_libs::MoverLight_SetDirection(long d) {
    SCR2CPP_Context ctx(m_scr);
    IVAR(long, 0x3d8) = d;
}

// MoverLight_PlayNormal__20RS2_Mover_Light_libsFv
void RS2_Mover_Light_libs::MoverLight_PlayNormal() {
    SCR2CPP_Context ctx(m_scr);
    MoverLight_Activate();
    MoverLight_InDirection(0);
}

// MoverLight_PlayReverse__20RS2_Mover_Light_libsFv
void RS2_Mover_Light_libs::MoverLight_PlayReverse() {
    SCR2CPP_Context ctx(m_scr);
    MoverLight_Activate();
    MoverLight_InDirection(1);
}

// MoverLight_SetCurrentKeyWithTriggers__20RS2_Mover_Light_libsFl
void RS2_Mover_Light_libs::MoverLight_SetCurrentKeyWithTriggers(long k) {
    SCR2CPP_Context ctx(m_scr);
    if ((unsigned long)k <= 1) {
    MTH_tt_Vector3 s, b, p;
    OBJ_BankingGet_C(*(OBJ**)((char*)m_initVars + 0x10 + k * 4), &b);
    OBJ_SightGet_C(*(OBJ**)((char*)m_initVars + 0x10 + k * 4), &s);
    OBJ_SightSet_C((OBJ*)SCR_ObjMe_C(), &s, &b);
    OBJ_PosGet_C(*(OBJ**)((char*)m_initVars + 0x10 + k * 4), &p);
    OBJ_PosSet_C((OBJ*)SCR_ObjMe_C(), &p);
    IVAR(long, 0x3cc) = k;
    IVAR(long, 0x3d0) = 1;
    if (SCR_IsValidTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + IVAR(long, 0x3cc) * 0xe0 + 0x28))) {
        SCR_CallTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + IVAR(long, 0x3cc) * 0xe0 + 0x28));
    }
    if (SCR_StringIDIsValid_C(*(SCR_tt_StringID_*)((char*)m_initVars + IVAR(long, 0x3cc) * 0xc + 0x428))) {
        ((Message_LIB*)this)->MSGLIB_SendMessage(*(S_Message*)((char*)m_initVars + IVAR(long, 0x3cc) * 0xc + 0x428));
    }
    }
}

// MoverLight_SetCurrentKey__20RS2_Mover_Light_libsFl
void RS2_Mover_Light_libs::MoverLight_SetCurrentKey(long k) {
    SCR2CPP_Context ctx(m_scr);
    if ((unsigned long)k <= 1) {
    MTH_tt_Vector3 s, b, p;
    OBJ_BankingGet_C(*(OBJ**)((char*)m_initVars + 0x10 + k * 4), &b);
    OBJ_SightGet_C(*(OBJ**)((char*)m_initVars + 0x10 + k * 4), &s);
    OBJ_SightSet_C((OBJ*)SCR_ObjMe_C(), &s, &b);
    OBJ_PosGet_C(*(OBJ**)((char*)m_initVars + 0x10 + k * 4), &p);
    OBJ_PosSet_C((OBJ*)SCR_ObjMe_C(), &p);
    IVAR(long, 0x3cc) = k;
    IVAR(long, 0x3d0) = 1;
    }
}

// MoverLight_CountKey__20RS2_Mover_Light_libsFv
void RS2_Mover_Light_libs::MoverLight_CountKey() {
    SCR2CPP_Context ctx(m_scr);
    IVAR(long, 0x3b0) = 0;
    long i;
    for (i = 0; i < 16; i++) {
        if (*(long*)((char*)m_initVars + 0x10 + i * 4) != 0) {
            IVAR(long, 0x3b0) = IVAR(long, 0x3b0) + 1;
        } else {
            i = 0x10;
        }
    }
}

// NONMATCHING: 87.5% register allocation differs (original: this=r31, k=r28, f=r29); no ordering tried changed it
// MoverLight_TeleportTo__20RS2_Mover_Light_libsFll
void RS2_Mover_Light_libs::MoverLight_TeleportTo(long k, long f) {
    SCR2CPP_Context ctx(m_scr);
    MoverLight_CountKey();
    if (k < IVAR(long, 0x3b0) && k > -1) {
        MTH_tt_Vector3 s, b, p;
        OBJ_BankingGet_C(*(OBJ**)((char*)m_initVars + 0x10 + k * 4), &b);
        OBJ_SightGet_C(*(OBJ**)((char*)m_initVars + 0x10 + k * 4), &s);
        OBJ_SightSet_C((OBJ*)SCR_ObjMe_C(), &s, &b);
        OBJ_PosGet_C(*(OBJ**)((char*)m_initVars + 0x10 + k * 4), &p);
        OBJ_PosSet_C((OBJ*)SCR_ObjMe_C(), &p);
        IVAR(long, 0x3cc) = k;
        IVAR(long, 0x3d0) = 1;
        IVAR(long, 0x3e0) = 1;
        if (f != 0) {
            MoverLight_OnArriveKeyPlaySound();
            if (SCR_IsValidTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + k * 0xe0 + 0x28))) {
                SCR_CallTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + k * 0xe0 + 0x28));
            }
            if (SCR_StringIDIsValid_C(*(SCR_tt_StringID_*)((char*)m_initVars + k * 0xc + 0x428))) {
                ((Message_LIB*)this)->MSGLIB_SendMessage(*(S_Message*)((char*)m_initVars + k * 0xc + 0x428));
            }
        }
    }
}

// Mover_Light_Functions_StaticInit__20RS2_Mover_Light_libsFv
void RS2_Mover_Light_libs::Mover_Light_Functions_StaticInit() {
}

// Mover_Light_Functions_Init__20RS2_Mover_Light_libsFP3SCR
long RS2_Mover_Light_libs::Mover_Light_Functions_Init(SCR* scr) {
    return 0;
}

// MSGLIB_DoAction__20RS2_Mover_Light_libsFl
void RS2_Mover_Light_libs::MSGLIB_DoAction(long action) {
    SCR2CPP_Context ctx(m_scr);
    switch (action) {
    case 21:
        MoverLight_PlayNormal();
        break;
    case 22:
        MoverLight_PlayReverse();
        break;
    case 29:
    case 30:
        MoverLight_SetCurrentKey(action - 29);
        break;
    case 31:
    case 32:
        MoverLight_SetCurrentKeyWithTriggers(action - 31);
        break;
    case 23:
        MoverLight_SetDirection(0);
        break;
    case 24:
        MoverLight_SetDirection(1);
        break;
    case 11:
        OBJ_ControlApplySet_C(m_obj, 1);
        OBJ_ControlRenderSet_C(m_obj, 1);
        break;
    case 12:
        OBJ_ControlApplySet_C(m_obj, 0);
        OBJ_ControlRenderSet_C(m_obj, 0);
        break;
    case 13: {
        void* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 0);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, 1);
    } break;
    case 14: {
        void* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 1);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, 1);
    } break;
    case 15: {
        void* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 2);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, 1);
    } break;
    case 16: {
        void* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 0);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, 0);
    } break;
    case 17: {
        void* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 1);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, 0);
    } break;
    case 18: {
        void* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 2);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, 0);
    } break;
    case 3:
        OBJ_ControlRenderSet_C(m_obj, 1);
        break;
    case 4:
        OBJ_ControlRenderSet_C(m_obj, 0);
        break;
    case 1:
        OBJ_ControlApplySet_C(m_obj, 1);
        break;
    case 2:
        OBJ_ControlApplySet_C(m_obj, 0);
        break;
    case 5: {
        void* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, 1);
    } break;
    case 8: {
        void* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, 0);
    } break;
    case 6: {
        void* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, 1);
    } break;
    case 9: {
        void* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, 0);
    } break;
    case 7: {
        void* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, 1);
    } break;
    case 10: {
        void* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, 0);
    } break;
    default:
        DBG_TraceString_C(m_scr, 4, "Message : The given action is unrecognized for this object");
        break;
    }
}

// MSGLIB_ParseMessage__20RS2_Mover_Light_libsF16SCR_tt_StringID_l
void RS2_Mover_Light_libs::MSGLIB_ParseMessage(SCR_tt_StringID_ id, long arg) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 5; i++) {
        if (SCR_StringIDIsEqual_C(id, *(SCR_tt_StringID_*)((char*)m_initVars + 0x3ec + i * 12))) {
            if (((IVAR(long, 0x424) >> i) & 1) == 0 || arg != 0) {
                SCR_tt_StringID_ idA = id;
                ((Message_LIB*)this)->MSGLIB_DebugReception(ObjMe(), idA, MREC(i).arg, 1);
            } else {
                SCR_tt_StringID_ idB = id;
                ((Message_LIB*)this)->MSGLIB_DebugReception(ObjMe(), idB, MREC(i).arg, 0);
            }
            if (((IVAR(long, 0x424) >> i) & 1) == 0 || arg != 0) {
                IVAR(long, 0x424) |= (1 << (i + 5));
                MSGLIB_DoAction(MREC(i).arg);
            }
        }
    }
}

// MSGLIB_RegisterMe__20RS2_Mover_Light_libsFv
void RS2_Mover_Light_libs::MSGLIB_RegisterMe() {
    SCR_tt_StringID_ ids[5];
    OBJ* o;
    SCR2CPP_Context ctx(m_scr);
    long i;
    long count = 0;
    for (i = 0; i < 5; i++) {
        SCR_tt_StringID_ tmp = MREC(i).id;
        if (((Message_LIB*)this)->MSGLIB_IsValidID(tmp)) {
            ids[count].id = MREC(i).id.id;
            ids[count].id2 = MREC(i).id.id2;
            count++;
        }
    }
    if (count != 0) {
        o = m_obj;
        OBJ_ListSet_C(o, OBJ_ListGet_C(o) | 0x4000);
        object from;
        *(long*)&from = SCR_ObjMe_C();
        ((Message_LIB*)this)->MSGLIB_CheckMessages(from, ids, count);
    }
}

// MSGLIB_FlagMessageNotFound__20RS2_Mover_Light_libsF16SCR_tt_StringID_
void RS2_Mover_Light_libs::MSGLIB_FlagMessageNotFound(SCR_tt_StringID_ id) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 5; i++) {
        if (SCR_StringIDIsEqual_C(id, *(SCR_tt_StringID_*)((char*)m_initVars + 0x3ec + i * 12))) {
            IVAR(long, 0x424) = IVAR(long, 0x424) & ~(1 << i);
        }
    }
}

// Mover_Light_Message_StaticInit__20RS2_Mover_Light_libsFv
void RS2_Mover_Light_libs::Mover_Light_Message_StaticInit() {
}

// Mover_Light_Message_Init__20RS2_Mover_Light_libsFP3SCR
long RS2_Mover_Light_libs::Mover_Light_Message_Init(SCR* scr) {
    return 0;
}

// MoverLight_LastInit__20RS2_Mover_Light_libsFR13ViD_tt_Stock_
long RS2_Mover_Light_libs::MoverLight_LastInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    IVAR(long, 0x3cc) = 0;
    IVAR(long, 0x3d0) = 0;
    IVAR(long, 0x3d4) = 0;
    IVAR(long, 0x3d8) = 0;
    IVAR(float, 0x3dc) = 1.0f;
    MoverLight_ComputePositionAndRotation();
    object me;
    *(long*)&me = SCR_ObjMe_C();
    ((CheckPoint_LIB*)this)->Actor_UpdateDataFromLastCheckpoint(me);
    MSGLIB_RegisterMe();
    if (*(long*)m_vars != 0) {
        MoverLight_Activate();
    } else {
        MoverLight_Deactivate();
    }
    SCR_TrackChange_C(0, (SCR_tt_Function_*)lbl_1_bss_DF8);
    return 1;
}

// TE_MoverLight_TeleportTo__20RS2_Mover_Light_libsFR13ViD_tt_Stock_
long RS2_Mover_Light_libs::TE_MoverLight_TeleportTo(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    MoverLight_TeleportTo(*(long*)&stk, *(long*)((char*)&stk + 4));
    return 0;
}

// TE_MoverLight_Activate__20RS2_Mover_Light_libsFR13ViD_tt_Stock_
long RS2_Mover_Light_libs::TE_MoverLight_Activate(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    MoverLight_Activate();
    return 0;
}

// TE_MoverLight_DeactivateOnPlace__20RS2_Mover_Light_libsFR13ViD_tt_Stock_
long RS2_Mover_Light_libs::TE_MoverLight_DeactivateOnPlace(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    MoverLight_Deactivate();
    return 0;
}

// TE_MoverLight_PlayReverse__20RS2_Mover_Light_libsFR13ViD_tt_Stock_
long RS2_Mover_Light_libs::TE_MoverLight_PlayReverse(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    MoverLight_PlayReverse();
    return 0;
}

// TE_MoverLight_PlayNormal__20RS2_Mover_Light_libsFR13ViD_tt_Stock_
long RS2_Mover_Light_libs::TE_MoverLight_PlayNormal(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    MoverLight_PlayNormal();
    return 0;
}

// TE_MoverLight_SwitchDirection__20RS2_Mover_Light_libsFR13ViD_tt_Stock_
long RS2_Mover_Light_libs::TE_MoverLight_SwitchDirection(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (IVAR(long, 0x3d0) == 2) {
        if (IVAR(long, 0x3d8) == 0) {
            MoverLight_PlayReverse();
        } else {
            MoverLight_PlayNormal();
        }
    } else {
        if (IVAR(long, 0x3d8) == 0) {
            IVAR(long, 0x3d8) = 1;
        } else {
            IVAR(long, 0x3d8) = 0;
        }
    }
    MoverLight_Activate();
    return 0;
}

// TRIGGER_MoverLight_LastInit__20RS2_Mover_Light_libsFPvR13ViD_tt_Stock_
long RS2_Mover_Light_libs::TRIGGER_MoverLight_LastInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_Light_libs*)self)->MoverLight_LastInit(stk);
}

// TRIGGER_TE_MoverLight_TeleportTo__20RS2_Mover_Light_libsFPvR13ViD_tt_Stock_
long RS2_Mover_Light_libs::TRIGGER_TE_MoverLight_TeleportTo(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_Light_libs*)self)->TE_MoverLight_TeleportTo(stk);
}

// TRIGGER_TE_MoverLight_Activate__20RS2_Mover_Light_libsFPvR13ViD_tt_Stock_
long RS2_Mover_Light_libs::TRIGGER_TE_MoverLight_Activate(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_Light_libs*)self)->TE_MoverLight_Activate(stk);
}

// TRIGGER_TE_MoverLight_DeactivateOnPlace__20RS2_Mover_Light_libsFPvR13ViD_tt_Stock_
long RS2_Mover_Light_libs::TRIGGER_TE_MoverLight_DeactivateOnPlace(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_Light_libs*)self)->TE_MoverLight_DeactivateOnPlace(stk);
}

// TRIGGER_TE_MoverLight_PlayReverse__20RS2_Mover_Light_libsFPvR13ViD_tt_Stock_
long RS2_Mover_Light_libs::TRIGGER_TE_MoverLight_PlayReverse(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_Light_libs*)self)->TE_MoverLight_PlayReverse(stk);
}

// TRIGGER_TE_MoverLight_PlayNormal__20RS2_Mover_Light_libsFPvR13ViD_tt_Stock_
long RS2_Mover_Light_libs::TRIGGER_TE_MoverLight_PlayNormal(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_Light_libs*)self)->TE_MoverLight_PlayNormal(stk);
}

// TRIGGER_TE_MoverLight_SwitchDirection__20RS2_Mover_Light_libsFPvR13ViD_tt_Stock_
long RS2_Mover_Light_libs::TRIGGER_TE_MoverLight_SwitchDirection(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_Light_libs*)self)->TE_MoverLight_SwitchDirection(stk);
}

// Mover_Light_CB_StaticInit__20RS2_Mover_Light_libsFv
void RS2_Mover_Light_libs::Mover_Light_CB_StaticInit() {
    lbl_1_bss_DF8 = (void*)LOA_pt_KeySearchRealAddress(0x1d302d9a, 0);
}

// Mover_Light_CB_Init__20RS2_Mover_Light_libsFP3SCR
long RS2_Mover_Light_libs::Mover_Light_CB_Init(SCR* scr) {
    return 0;
}

// Mover_Light_Public_StaticInit__20RS2_Mover_Light_libsFv
void RS2_Mover_Light_libs::Mover_Light_Public_StaticInit() {
}

// Mover_Light_Public_Init__20RS2_Mover_Light_libsFP3SCR
long RS2_Mover_Light_libs::Mover_Light_Public_Init(SCR* scr) {
    return 0;
}

// Actor_CheckpointExchange__20RS2_Mover_Light_libsFPll
void RS2_Mover_Light_libs::Actor_CheckpointExchange(long* d, long mode) {
    SCR2CPP_Context ctx(m_scr);
    if (mode != 0) {
        OBJ_ControlApplySet_C(m_obj, (*d & 0x80000000) != 0);
        OBJ_ControlRenderSet_C(m_obj, (*d & 0x40000000) != 0);
        void* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 0);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, (*d & 0x20000000) != 0);
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 1);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, (*d & 0x10000000) != 0);
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 2);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, (*d & 0x08000000) != 0);
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, (*d & 0x04000000) != 0);
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, (*d & 0x02000000) != 0);
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, (*d & 0x01000000) != 0);
        IVAR(long, 0x3cc) = (long)((unsigned long)d[1] >> 31);
        MoverLight_SetCurrentKey(IVAR(long, 0x3cc));
        IVAR(long, 0x3d0) = (long)(((unsigned long)d[1] >> 29) & 3);
        IVAR(long, 0x3d4) = (long)(((unsigned long)d[1] >> 21) & 0xff);
        IVAR(long, 0x3d8) = (long)(((unsigned long)d[1] >> 20) & 1);
        IVAR(long, 0x3e0) = (long)(((unsigned long)d[1] >> 19) & 1);
        IVAR(long, 0x424) = d[1] & 0x1f;
    } else {
        if (OBJ_IsApply_C(m_obj)) d[0] |= 0x80000000;
        if (OBJ_IsRender_C(m_obj)) d[0] |= 0x40000000;
        void* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 0);
        if (m != 0 && MDF_IsApply_C((MDF*)m)) d[0] |= 0x20000000;
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 1);
        if (m != 0 && MDF_IsApply_C((MDF*)m)) d[0] |= 0x10000000;
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 2);
        if (m != 0 && MDF_IsApply_C((MDF*)m)) d[0] |= 0x08000000;
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0);
        if (m != 0 && MDF_IsApply_C((MDF*)m)) d[0] |= 0x04000000;
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1);
        if (m != 0 && MDF_IsApply_C((MDF*)m)) d[0] |= 0x02000000;
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2);
        if (m != 0 && MDF_IsApply_C((MDF*)m)) d[0] |= 0x01000000;
        d[1] |= (IVAR(long, 0x3cc) & 1) << 31;
        d[1] |= (IVAR(long, 0x3d0) & 3) << 29;
        d[1] |= (IVAR(long, 0x3d4) & 0xff) << 21;
        d[1] |= (IVAR(long, 0x3d8) & 1) << 20;
        d[1] |= (IVAR(long, 0x3e0) & 1) << 19;
        IVAR(long, 0x424) = IVAR(long, 0x424) | (IVAR(long, 0x424) >> 5);
        d[1] |= IVAR(long, 0x424) & 0x1f;
    }
}

// Actor_CheckpointPersistancy__20RS2_Mover_Light_libsFv
long RS2_Mover_Light_libs::Actor_CheckpointPersistancy() {
    SCR2CPP_Context ctx(m_scr);
    long r = IVAR(long, 0x4);
    return r;
}

// Mover_Light_Checkpoints_StaticInit__20RS2_Mover_Light_libsFv
void RS2_Mover_Light_libs::Mover_Light_Checkpoints_StaticInit() {
}

// Mover_Light_Checkpoints_Init__20RS2_Mover_Light_libsFP3SCR
long RS2_Mover_Light_libs::Mover_Light_Checkpoints_Init(SCR* scr) {
    return 0;
}
