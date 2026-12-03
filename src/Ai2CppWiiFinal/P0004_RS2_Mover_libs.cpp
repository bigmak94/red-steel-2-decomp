#include "ai2cpp/scr2cpp.h"

struct MDF;
struct ACT;
struct SNK;
void* OBJ_MDFGet_C(OBJ* obj, long a, long b);
void OBJ_BankingGet_C(OBJ* obj, MTH_tt_Vector3* out);
void OBJ_SightGet_C(OBJ* obj, MTH_tt_Vector3* out);
void OBJ_SightSet_C(OBJ* obj, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void OBJ_PosGet_C(OBJ* obj, MTH_tt_Vector3* out);
void OBJ_PosSet_C(OBJ* obj, MTH_tt_Vector3* pos);
OBJ* SCR_ObjMe_C();
void SND_Play_C(SNK* snk, long id, OBJ* obj, long v);
void SND_Stop_C(SNK* snk, long id, OBJ* obj, long v);
void MDF_ControlApplySet_C(MDF* mdf, long v);
void ACT_CurSet_C(ACT* act, long a, long b);
extern long lbl_1_bss_28;

#define SV(off) (*(long*)((char*)m_staticVars + (off)))
#define SVF(off) (*(float*)((char*)m_staticVars + (off)))

class RS2_Mover_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;        // 0x8
    void* m_initVars;    // 0xC
    void* m_staticVars;  // 0x10
    void* m_keyObjs;     // 0x14

    RS2_Mover_libs(SCR* scr);
    ~RS2_Mover_libs();
    static void Mover_Public_StaticInit();
    long Mover_Public_Init(SCR* scr);
    void Mover_CountKey();
    void Mover_Reset();
    void Mover_UnlockWay();
    long Mover_IsOnLastKey();
    long Mover_IsOnFirstKey();
    void Mover_SetDirectionNormal(long b);
    void Mover_PlayAnim();
    void Mover_PlayNormal();
    void Mover_PlayReverse();
    void Mover_GoTo(long k);
    float Mover_GetDuration(long i);
    void Mover_SetDuration(long i, float v);
    long Mover_GetCurve(long i);
    void Mover_SetCurve(long i, long v);
    static void Mover_Base_StaticInit();
    long Mover_Base_Init(SCR* scr);
    long TExec_Mover_Activate(ViD_tt_Stock_& stk);
    long TExec_Mover_DeactivateOnPlace(ViD_tt_Stock_& stk);
    long TExec_Mover_PlayReverse(ViD_tt_Stock_& stk);
    void Mover_InDirection(long d);
    void Mover_OnLeaveKeyPlaySound();
    void Mover_OnLeaveStopSound();
    void Mover_OnArriveKeyPlaySound();
    void Mover_SetCurrentKey(long k);
    long Mover_IsEnemyOn(object obj);
    long Mover_IsPickUpOn(object obj);
    void Mover_ComputePositionAndRotation(long k);
    void Mover_LeaveCurrentKey();
    void Mover_TeleportTo(long a, long b);
    void Mover_AttachObjectToBone(object obj, long bone, vector off);
    void Mover_AddImpactArea(long a, long b, long c, vector p, vector q, vector r);
    void Mover_AnimInitializeColMap();
};

void RS2_Mover_libs::Mover_Public_StaticInit() {}

long RS2_Mover_libs::Mover_Public_Init(SCR* scr) {
    return 0;
}

void RS2_Mover_libs::Mover_CountKey() {
    SCR2CPP_Context ctx(m_scr);
    SV(0x3a4) = 0;
    for (long i = 0; i < 16; i++) {
        if (((long*)((char*)m_keyObjs + 0x454))[i] != 0) {
            SV(0x3a4)++;
        } else {
            i = 16;
        }
    }
}

// NONMATCHING: 99.7% only the float constant label differs (@208 vs @F_0000803f)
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
        *(long*)((char*)m_staticVars + i * 4 + 0x21c) = 0;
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

void RS2_Mover_libs::Mover_SetDirectionNormal(long b) {
    SCR2CPP_Context ctx(m_scr);
    if (b != 0) {
        SV(0x3b0) = 0;
    } else {
        SV(0x3b0) = 1;
    }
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

float RS2_Mover_libs::Mover_GetDuration(long i) {
    SCR2CPP_Context ctx(m_scr);
    return *(float*)((char*)m_staticVars + i * 4 + 0x1dc);
}

void RS2_Mover_libs::Mover_SetDuration(long i, float v) {
    SCR2CPP_Context ctx(m_scr);
    *(float*)((char*)m_staticVars + i * 4 + 0x1dc) = v;
}

long RS2_Mover_libs::Mover_GetCurve(long i) {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_staticVars + i * 4 + 0x25c);
}

void RS2_Mover_libs::Mover_SetCurve(long i, long v) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_staticVars + i * 4 + 0x25c) = v;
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

void RS2_Mover_libs::Mover_OnLeaveKeyPlaySound() {
    SCR2CPP_Context ctx(m_scr);
    void* mdf = OBJ_MDFGet_C(m_obj, 0x16, 0);
    if (mdf != 0) {
        SND_Play_C((SNK*)mdf, *(long*)((char*)m_staticVars + SV(0x3a0) * 4 + 0x2e0), SCR_ObjMe_C(), 0);
        SND_Play_C((SNK*)mdf, *(long*)((char*)m_staticVars + SV(0x3a0) * 4 + 0x2a0), SCR_ObjMe_C(), 0);
    }
}

void RS2_Mover_libs::Mover_OnLeaveStopSound() {
    SCR2CPP_Context ctx(m_scr);
    void* mdf = OBJ_MDFGet_C(m_obj, 0x16, 0);
    if (mdf != 0) {
        SND_Stop_C((SNK*)mdf, *(long*)((char*)m_staticVars + SV(0x3a0) * 4 + 0x2e0), SCR_ObjMe_C(), 0);
    }
}

void RS2_Mover_libs::Mover_OnArriveKeyPlaySound() {
    SCR2CPP_Context ctx(m_scr);
    void* mdf = OBJ_MDFGet_C(m_obj, 0x16, 0);
    if (mdf != 0) {
        SND_Play_C((SNK*)mdf, *(long*)((char*)m_staticVars + SV(0x3a0) * 4 + 0x320), SCR_ObjMe_C(), 0);
    }
}

// NONMATCHING: 100.0% stack slot of SetCurrentKey ctx guard differs (0x30 vs 0x2c)
void RS2_Mover_libs::Mover_SetCurrentKey(long k) {
    SCR2CPP_Context ctx(m_scr);
    Mover_CountKey();
    if (k < SV(0x3a4) && k > -1) {
        MTH_tt_Vector3 sight;
        MTH_tt_Vector3 banking;
        MTH_tt_Vector3 pos;
        OBJ_BankingGet_C((OBJ*)((long*)((char*)m_keyObjs + 0x454))[k], &banking);
        OBJ_SightGet_C((OBJ*)((long*)((char*)m_keyObjs + 0x454))[k], &sight);
        OBJ_SightSet_C(SCR_ObjMe_C(), &sight, &banking);
        OBJ_PosGet_C((OBJ*)((long*)((char*)m_keyObjs + 0x454))[k], &pos);
        OBJ_PosSet_C(SCR_ObjMe_C(), &pos);
        SV(0x3a0) = k;
        SV(0x3a8) = 1;
        SV(0x3c0) = 1;
    }
}

// ---- Not attempted yet (placed last so they are not inlined into earlier callers) ----
// NONMATCHING: 0% not attempted
void RS2_Mover_libs::Mover_InDirection(long d) {}
// NONMATCHING: 0% not attempted
long RS2_Mover_libs::Mover_IsEnemyOn(object obj) { return 0; }
// NONMATCHING: 0% not attempted
long RS2_Mover_libs::Mover_IsPickUpOn(object obj) { return 0; }
// NONMATCHING: 0% not attempted
void RS2_Mover_libs::Mover_ComputePositionAndRotation(long k) {}
// NONMATCHING: 0% not attempted
void RS2_Mover_libs::Mover_LeaveCurrentKey() {}
// NONMATCHING: 0% not attempted
void RS2_Mover_libs::Mover_TeleportTo(long a, long b) {}
// NONMATCHING: 0% not attempted
void RS2_Mover_libs::Mover_AttachObjectToBone(object obj, long bone, vector off) {}
// NONMATCHING: 0% not attempted
void RS2_Mover_libs::Mover_AddImpactArea(long a, long b, long c, vector p, vector q, vector r) {}
// NONMATCHING: 0% not attempted
void RS2_Mover_libs::Mover_AnimInitializeColMap() {}
