#include "ai2cpp/interfaces.h"
#include "ai2cpp/vector_ops.h"

#define RS2_FLD(T, base, off) (*(T*)((char*)(base) + (off)))

struct MDF;
struct S_Message { unsigned long a; unsigned long b; unsigned long c; };
extern void* lbl_1_bss_9B4;
extern void* lbl_1_bss_9C4;
extern void* lbl_1_bss_9C0;
extern unsigned long lbl_1_bss_9B0[];
OBJ* SCR_MainActorGet_C(long a);
long SCR_StringIDIsValid_C(SCR_tt_StringID_& id);
unsigned long OBJ_KeyGet_C(OBJ* o);
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
float MTH_FloatRand_C(float a, float b);
float TIME_GetDT_C();
void DBG_TraceString_C(SCR* scr, long a, char* s);
OBJ* SCR_MainActorGet_C(long a);
ZDE* SCR_MdfRefResolve_C(unsigned long id);
long ZDE_ZdePosOverlap_C(ZDE* z, MTH_tt_Vector3* p);
float MTH_VecSqrDistance_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
float MTH_VecDistance_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
float MTH_FloatAbs_C(float f);
void OBJ_ScaleSet_C(OBJ* o, float x, float y, float z);
void OBJ_ControlRenderSet_C(OBJ* o, long v);
class RS2_Pawn_Player_libs {
public:
    void PawnPlr_GotPickUpSpec(long);
    void PawnPlr_AddPickUp(long, long);
};
class RS2_AutoTracking_libs {
public:
    void RS2_AutoTracking_Notify_Pickup(long, long, long);
};
class RS2_QuestManager_libs {
public:
    void QuestManager_ByPickUpAddMessage(long, unsigned long, long);
};
class RS2_EnemyManager_libs {
public:
    long EnemyManager_IsFightingInProgress();
};
class RS2_StatManager_libs {
public:
    void StatManager_NotifyTokenGot();
};
class RS2_PickUpSpawner_libs {
public:
    float PickUpSpawner_GetSpecDistForAspiration();
    void PickUpSpawner_SetUsed(long);
};
struct SfxSelf;

struct SCR_tt_Function_;
extern void* lbl_1_bss_9CC;
void SCR_TrackChange_C(long a, SCR_tt_Function_* fn);
void SCR_TrackStop_C(long t);
void OBJ_ScaleSet_C(OBJ* o, float x, float y, float z);
void OBJ_ControlRenderSet_C(OBJ* o, long v);
struct ViD_tt_Stock_;
MDF* OBJ_MDFGet_C(OBJ* o, long a, long b);
void MDF_ControlApplySet_C(MDF* mdf, long v);
float MTH_FloatAbs_C(float f);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* out);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* out);
void OBJ_PosSetCut_C(OBJ* o, MTH_tt_Vector3* in);
void OBJ_PosSet_C(OBJ* o, MTH_tt_Vector3* in);
void OBJ_SightSet_C(OBJ* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void OBJ_BankingGet_C(OBJ* o, MTH_tt_Vector3* out);
float MTH_FloatRand_C(float a, float b);
float TIME_Get_C();
float TIME_GetDT_C();
void MTH_VecBlend_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b, float t, MTH_tt_Vector3* out);
void OBJ_RotateGlobalZ_C(OBJ* o, float f);
void OBJ_RotateGlobalY_C(OBJ* o, float f);
void OBJ_RotateGlobalX_C(OBJ* o, float f);
void OBJ_RotateLocalY_C(OBJ* o, float f);
void OBJ_HorizonGet_C(OBJ* o, MTH_tt_Vector3* out);
void MTH_VecRotate_C(MTH_tt_Vector3* a, float f, MTH_tt_Vector3* b, MTH_tt_Vector3* out);
long OBJ_GetModifier(SCR* scr, object a, object b, unsigned long c);
unsigned long MDF_MdfRefGet_C(MDF* m);
void MTH_VecNormalize_C(MTH_tt_Vector3* a, MTH_tt_Vector3* out);
void VIS_BVMinGet_C(VIS* vis, MTH_tt_Vector3* out);
void OBJ_BankingSet_C(OBJ* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
float MTH_FloatMin_C(float a, float b);
long MTH_IntRand_C(long a, long b);
void CAM_View2Dto3D_C(long a, MTH_tt_Vector3* in, MTH_tt_Vector3* out);
long MTH_VecIsValid_C(MTH_tt_Vector3* v);
float MTH_VecNorm_C(MTH_tt_Vector3* v);
void OBJ_BankingGet_C(OBJ* o, MTH_tt_Vector3* out);
void OBJ_ControlRenderSet_C(OBJ* o, long v);
void OBJ_ControlApplySet_C(OBJ* o, long v);
void SCR_TrackStop_C(long t);
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
class RS2_SfxManager_libs {
public:
    void SfxManager_Sfx_SheriffStarHaloGiveBack(object o);
    vector SfxManager_GetFxPosition(long id);
    object SfxManager_Sfx_SheriffStarHaloGet(object o);
    void SfxManager_Fx_SetId_SetAttractorOffset(object o, long id, vector v);
    long SfxManager_Fx_Launch(object a, long b, object c, long d, object e, vector f, vector g, vector h, vector i, long j, float k, float l, long m);
};
class RS2_PickUpManager_libs {
public:
    long PickUpManager_IsBlingBlingAvailable();
    long PickUpManager_PickUpSound(long, object);
    void PickUpManager_PlayMoneyRecoilSound(object);
};
float TIME_Get_C();
float OBJ_Dist_C(OBJ* a, OBJ* b);
long SCR_ObjMe_C();
float MTH_FloatRand_C(float a, float b);

class RS2_PickUp_libs : public SCR2CPP_BaseModel, public virtual Message_LIB, public virtual CheckPoint_LIB {
public:
    void* m_vars;        // 0x10
    void* m_initVars;    // 0x14
    void* m_staticVars;  // 0x18
    char m_pad1C[0x14];  // 0x1C..0x30
    RS2_PickUp_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_PickUp_libs();
    virtual void PickUp_GiveToPlayer();
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_);
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    long PickUp_IsActive();
    float PickUp_GetZFloor();
    long PickUp_isCoin();
    long PickUp_GetPickUpSpecIndex();
    void SwitchZDE(long);
    void PickUp_SetQuantity(long);
    void PickUp_SetSfxIndex(long);
    void PickUp_SetPickUpDelayed(float);
    void PickUp_SetHudDest();
    void PickUp_SetFinalPos();
    long PickUp_Activate();
    void PickUp_Slide();
    void PickUp_Blink();
    void PickUp_CheckDist();
    void PickUp_UpdateBling();
    void PickUp_Turn();
    void PickUp_MoveToPlayer();
    void PickUp_DropManager();
    void PickUp_Drop(long);
    void PickUp_Update();
    void PickUp_SetDropEffet(object, long, float, float, float);
    void PickUp_SpawnStatic(vector, vector, vector, float);
    void RandomRotation();
    long PickUp_CallbackUnApply(ViD_tt_Stock_&);
    void RS2_PickUp_UpdateZMin(float);
    void RS2_PickUp_ExternalVelocity(vector);
    long PickUp_DeActivate();
    long PickUp_ForceDeActivate();
};

long RS2_PickUp_libs::PickUp_IsActive() {
    SCR2CPP_Context ctx(m_scr);
    return RS2_FLD(long, m_initVars, 0xbc);
}

float RS2_PickUp_libs::PickUp_GetZFloor() {
    SCR2CPP_Context ctx(m_scr);
    if (RS2_FLD(long, m_initVars, 0x150) != 0) {
        float d = MTH_FloatAbs_C(RS2_FLD(float, m_initVars, 0x134) - RS2_FLD(float, m_initVars, 0x130));
        MTH_tt_Vector3 s;
        OBJ_SightGet_C(m_obj, &s);
        float r = d * (1.0f - MTH_FloatAbs_C(s.z)) + RS2_FLD(float, m_initVars, 0x130);
        return r;
    }
    return RS2_FLD(float, m_initVars, 0x130);
}

long RS2_PickUp_libs::PickUp_isCoin() {
    SCR2CPP_Context ctx(m_scr);
    if (RS2_FLD(long, m_initVars, 0x14) == 1) {
        if (RS2_FLD(long, m_vars, 0) <= 100) {
            if (RS2_FLD(long, m_initVars, 0x148) == 0xb) {
                return 2;
            }
            return 1;
        }
    }
    return 0;
}

long RS2_PickUp_libs::PickUp_GetPickUpSpecIndex() {
    SCR2CPP_Context ctx(m_scr);
    return RS2_FLD(long, m_initVars, 0x10);
}

void RS2_PickUp_libs::SwitchZDE(long v) {
    SCR2CPP_Context ctx(m_scr);
    MDF* mdf = OBJ_MDFGet_C(m_obj, 0x13, 0);
    if (mdf != 0) {
        MDF_ControlApplySet_C(mdf, v);
        RS2_FLD(long, m_initVars, 0x144) = v;
    }
}

void RS2_PickUp_libs::PickUp_SetQuantity(long v) {
    SCR2CPP_Context ctx(m_scr);
    RS2_FLD(long, m_vars, 0) = v;
}

void RS2_PickUp_libs::PickUp_SetSfxIndex(long v) {
    SCR2CPP_Context ctx(m_scr);
    RS2_FLD(long, m_initVars, 0x178) = v;
}

void RS2_PickUp_libs::PickUp_SetPickUpDelayed(float f) {
    SCR2CPP_Context ctx(m_scr);
    RS2_FLD(float, m_initVars, 0x108) = f;
}

long RS2_PickUp_libs::PickUp_CallbackUnApply(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    PickUp_DeActivate();
    return 0;
}

void RS2_PickUp_libs::RS2_PickUp_UpdateZMin(float z) {
    SCR2CPP_Context ctx(m_scr);
    RS2_FLD(float, m_initVars, 0x130) = z - RS2_FLD(float, m_initVars, 0xe8);
    RS2_FLD(float, m_initVars, 0x134) = z - RS2_FLD(float, m_initVars, 0xec);
}

inline MTH_tt_Vector3* PtrOfV(const vector& x) { return (MTH_tt_Vector3*)&x; }
inline vector PosW(OBJ* o) { vector r; OBJ_PosGet_C(o, (MTH_tt_Vector3*)&r); return r; }
void RS2_PickUp_libs::RS2_PickUp_ExternalVelocity(vector v) {
    SCR2CPP_Context ctx(m_scr);
    vector q = PosW(m_obj) + v;
    OBJ_PosSetCut_C(m_obj, PtrOfV(q));
    RS2_FLD(float, m_initVars, 0x140) = 1.0f;
}

long RS2_PickUp_libs::PickUp_DeActivate() {
    SCR2CPP_Context ctx(m_scr);
    if (RS2_FLD(long, m_initVars, 0xbc) == 0) {
        return 0;
    }
    return PickUp_ForceDeActivate();
}

long RS2_PickUp_libs::PickUp_ForceDeActivate() {
    SCR2CPP_Context ctx(m_scr);
    RS2_FLD(long, m_initVars, 0xbc) = 0;
    RS2_FLD(long, m_initVars, 0x104) = 0;
    RS2_FLD(long, m_initVars, 0xb8) = 0;
    SCR_TrackStop_C(0);
    OBJ_ControlRenderSet_C(m_obj, 0);
    OBJ_ControlApplySet_C(m_obj, 0);
    SwitchZDE(0);
    if (RS2_FLD(long, m_initVars, 0x14) == 7) {
        if (RS2_FLD(long, m_initVars, 0x180) != 0) {
            ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90)))->SfxManager_Sfx_SheriffStarHaloGiveBack(ObjFromHandle(RS2_FLD(long, m_initVars, 0x180)));
        }
    }
    return 1;
}

void RS2_PickUp_libs::PickUp_SetHudDest() {
    SCR2CPP_Context ctx(m_scr);
    switch (RS2_FLD(long, m_initVars, 0x14)) {
    case 0:
        RS2_FLD(vector, m_initVars, 0xd8) = vector(0.0f, 0.0f, 1.0f);
        break;
    case 1:
        RS2_FLD(vector, m_initVars, 0xd8) = vector(0.2f, 0.15f, 1.0f);
        break;
    case 7:
        RS2_FLD(vector, m_initVars, 0xd8) = vector(0.09f, 0.24f, 1.0f);
        break;
    case 2:
        RS2_FLD(vector, m_initVars, 0xd8) = vector(0.0f, 0.15f, 1.0f);
        break;
    case 3:
        RS2_FLD(vector, m_initVars, 0xd8) = vector(0.0f, 0.15f, 1.0f);
        break;
    case 4:
        RS2_FLD(vector, m_initVars, 0xd8) = vector(0.8f, 0.15f, 1.0f);
        break;
    case 5:
        RS2_FLD(vector, m_initVars, 0xd8) = vector(0.8f, 0.15f, 1.0f);
        break;
    default:
        RS2_FLD(vector, m_initVars, 0x118) = vector(0.0f, 0.0f, 1.0f);
        break;
    }
}

inline MTH_tt_Vector3* PtrV(const vector& x) { return (MTH_tt_Vector3*)&x; }
void RS2_PickUp_libs::PickUp_SetFinalPos() {
    SCR2CPP_Context ctx(m_scr);
    if (RS2_FLD(long, m_initVars, 0x104) == 0) {
        RS2_FLD(long, m_initVars, 0x104) = 1;
        RS2_FLD(long, m_initVars, 0xb8) = 4;
        if ((unsigned long)(RS2_FLD(long, m_initVars, 0x14) - 11) <= 2) {
            MTH_tt_Vector3 pos;
            OBJ_PosGet_C((OBJ*)RS2_FLD(void*, m_initVars, 0xcc), &pos);
            OBJ_PosSet_C(m_obj, &pos);
            if (RS2_FLD(long, m_initVars, 0x14) == 0xb) {
                MTH_tt_Vector3 banking;
                MTH_tt_Vector3 sight;
                OBJ_SightGet_C((OBJ*)RS2_FLD(void*, m_initVars, 0xcc), &sight);
                OBJ_BankingGet_C((OBJ*)RS2_FLD(void*, m_initVars, 0xcc), &banking);
                OBJ_SightSet_C(m_obj, &banking, &sight);
            } else {
                MTH_tt_Vector3 sight;
                MTH_tt_Vector3 banking;
                OBJ_BankingGet_C((OBJ*)RS2_FLD(void*, m_initVars, 0xcc), &banking);
                OBJ_SightGet_C((OBJ*)RS2_FLD(void*, m_initVars, 0xcc), &sight);
                OBJ_SightSet_C(m_obj, &sight, &banking);
            }
        } else {
            RS2_FLD(float, m_initVars, 0x114) = PickUp_GetZFloor();
            OBJ_PosSet_C(m_obj, (MTH_tt_Vector3*)((char*)m_initVars + 0x10c));
            if (PickUp_isCoin() != 0) {
                OBJ_SightSet_C(m_obj, PtrV(vector(0.0f, 0.0f, 1.0f)), PtrV(vector(1.0f, 0.0f, 0.0f)));
            }
        }
        if (PickUp_isCoin() != 0) {
            float r = MTH_FloatRand_C(0.0f, 1.0f);
            float t = TIME_Get_C();
            RS2_FLD(float, m_initVars, 0x17c) = t + r;
        }
    }
}

long RS2_PickUp_libs::PickUp_Activate() {
    SCR2CPP_Context ctx(m_scr);
    if (RS2_FLD(long, m_initVars, 0xc0) != 0) {
        if (RS2_FLD(long, m_initVars, 0x14) == 6) {
            goto ZERO_EXIT;
        }
    }
    if (RS2_FLD(long, m_initVars, 0xbc) != 0) {
        PickUp_ForceDeActivate();
    }
    RS2_FLD(long, m_initVars, 0xbc) = 1;
    RS2_FLD(long, m_initVars, 0xb8) = 0;
    RS2_FLD(long, m_initVars, 0xc4) = 0;
    RS2_FLD(long, m_initVars, 0x174) = 0;
    RS2_FLD(float, m_initVars, 0xd4) = 0.0f;
    if (RS2_FLD(long, m_initVars, 0x14) == 0xb) {
        OBJ_ScaleSet_C(m_obj, 2.0f, 2.0f, 2.0f);
    } else {
        OBJ_ScaleSet_C(m_obj, 1.0f, 1.0f, 1.0f);
    }
    PickUp_SetHudDest();
    OBJ_ControlRenderSet_C(m_obj, 1);
    OBJ_ControlApplySet_C(m_obj, 1);
    SCR_TrackChange_C(0, (SCR_tt_Function_*)lbl_1_bss_9CC);
    SwitchZDE(1);
    return 1;
ZERO_EXIT:
    return 0;
}

void RS2_PickUp_libs::PickUp_Slide() {
    SCR2CPP_Context ctx(m_scr);
    if (RS2_FLD(float, m_initVars, 0x118) > -0.3f) {
        if (RS2_FLD(float, m_initVars, 0x118) < 0.3f) {
            if (RS2_FLD(float, m_initVars, 0x11c) > -0.3f) {
                if (RS2_FLD(float, m_initVars, 0x11c) < 0.3f) {
                    RS2_FLD(long, m_initVars, 0x170) = 0;
                }
            }
        }
    }
}

void RS2_PickUp_libs::PickUp_GiveToPlayer() {
    SCR2CPP_Context ctx(m_scr);
    if (RS2_FLD(long, m_initVars, 0x10) != 0) {
        ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GotPickUpSpec(RS2_FLD(long, m_initVars, 0x10));
    } else {
        ((RS2_AutoTracking_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_9B4, 0, 0)))->RS2_AutoTracking_Notify_Pickup(RS2_FLD(long, m_initVars, 0x188), *(long*)m_vars, RS2_FLD(long, m_initVars, 0x14));
        ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(SCR_MainActorGet_C(0), 0, 0)))->PawnPlr_AddPickUp(RS2_FLD(long, m_initVars, 0x14), *(long*)m_vars);
        if (RS2_FLD(long, m_initVars, 0x14) == 6) {
            unsigned long key;
            for (long i = 0; i < 5; i++) {
                long off = i * 4;
                if (RS2_FLD(long, (char*)m_initVars + off, 0x18) != -1) {
                    key = OBJ_KeyGet_C(m_obj);
                    ((RS2_QuestManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e94)))->QuestManager_ByPickUpAddMessage(RS2_FLD(long, (char*)m_initVars + off, 0x18), key, 0);
                }
            }
        } else if (RS2_FLD(long, m_initVars, 0x14) == 7) {
            ((RS2_PickUpSpawner_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(RS2_FLD(OBJ*, m_initVars, 0xcc), 0, 0)))->PickUpSpawner_SetUsed(1);
        }
    }
    for (long i = 0; i < 5; i++) {
        long off = i * 12;
        if (SCR_StringIDIsValid_C(*(SCR_tt_StringID_*)((char*)m_initVars + off + 0x6c)) != 0) {
            ((Message_LIB*)this)->MSGLIB_SendMessage(*(S_Message*)((char*)m_initVars + off + 0x6c));
        }
    }
    RS2_FLD(long, m_initVars, 0xc0) = 1;
}

#pragma dont_inline on
void RS2_PickUp_libs::RandomRotation() {
    SCR_tt_MemoContext_ ctx;
    SCR2CPP_PushContext(ctx, m_scr);
    float a = MTH_FloatRand_C(-20.0f, 20.0f);
    float b = MTH_FloatRand_C(-20.0f, 20.0f);
    float c = MTH_FloatRand_C(-15.0f, 15.0f);
    RS2_FLD(vector, m_initVars, 0x124) = vector(c, b, a);
    float d = MTH_FloatRand_C(-15.0f, 15.0f);
    float e = MTH_FloatRand_C(-90.0f, 90.0f);
    float g = MTH_FloatRand_C(-90.0f, 90.0f);
    RS2_FLD(vector, m_initVars, 0x158) = vector(g, e, d);
    SCR2CPP_PopContext(ctx);
}
#pragma dont_inline off

void RS2_PickUp_libs::PickUp_Blink() {
    SCR2CPP_Context ctx(m_scr);
    if (-1.0f != RS2_FLD(float, m_vars, 0x8)) {
        if (RS2_FLD(long, m_initVars, 0xb8) != 1) {
            if (RS2_FLD(float, m_initVars, 0xd4) >= RS2_FLD(float, m_vars, 0x8)) {
                PickUp_DeActivate();
            } else {
                RS2_FLD(float, m_initVars, 0xd4) += TIME_GetDT_C();
                if (RS2_FLD(float, m_initVars, 0xd4) >= RS2_FLD(float, m_vars, 0x8) - 6.0f) {
                    OBJ_ControlRenderSet_C(m_obj, RS2_FLD(long, m_initVars, 0xf8) == 0);
                    RS2_FLD(float, m_initVars, 0x100) += TIME_GetDT_C();
                }
                if (RS2_FLD(float, m_initVars, 0xd4) >= RS2_FLD(float, m_vars, 0x8) - 3.0f) {
                    RS2_FLD(float, m_initVars, 0xfc) = 10.0f;
                } else {
                    RS2_FLD(float, m_initVars, 0xfc) = 50.0f;
                }
                if (RS2_FLD(float, m_initVars, 0x100) >= RS2_FLD(float, m_initVars, 0xfc) * TIME_GetDT_C()) {
                    RS2_FLD(long, m_initVars, 0xf8) = RS2_FLD(long, m_initVars, 0xf8) == 0;
                    RS2_FLD(float, m_initVars, 0x100) = 0.0f;
                }
            }
        }
    }
}

static char lbl_1_rodata_8514[] = "PickUp : shouldn't be there";
void RS2_PickUp_libs::PickUp_CheckDist() {
    SCR2CPP_Context ctx(m_scr);
    OBJ* actor = SCR_MainActorGet_C(0);
    if (actor != 0) {
        ZDE* zde = SCR_MdfRefResolve_C(RS2_FLD(unsigned long, m_initVars, 0xd0));
        if (zde != 0) {
            MTH_tt_Vector3 p;
            OBJ_PosGet_C(actor, &p);
            RS2_FLD(long, m_initVars, 0xc4) = ZDE_ZdePosOverlap_C(zde, &p);
            return;
        }
        if (RS2_FLD(long, m_initVars, 0xb8) != 1) {
            MTH_tt_Vector3 p2c;
            MTH_tt_Vector3 p20;
            OBJ_PosGet_C(m_obj, &p20);
            OBJ_PosGet_C(actor, &p2c);
            float d = MTH_VecSqrDistance_C(&p2c, &p20);
            RS2_FLD(long, m_initVars, 0xc4) = (RS2_FLD(long, m_initVars, 0xa8) != 0 || (d < RS2_FLD(float, m_vars, 0x4) * RS2_FLD(float, m_vars, 0x4)) != 0);
        } else {
            DBG_TraceString_C(m_scr, 0, lbl_1_rodata_8514);
            MTH_tt_Vector3 p14;
            MTH_tt_Vector3 p8;
            OBJ_PosGet_C(m_obj, &p8);
            OBJ_PosGet_C(actor, &p14);
            if (MTH_FloatAbs_C(MTH_VecDistance_C(&p14, &p8)) > 100.0f) {
                PickUp_GiveToPlayer();
                OBJ_ScaleSet_C(m_obj, 1.0f, 1.0f, 1.0f);
                PickUp_DeActivate();
                return;
            }
        }
    } else {
        return;
    }
}

void RS2_PickUp_libs::PickUp_UpdateBling() {
    SCR2CPP_Context ctx(m_scr);
    if (PickUp_isCoin() != 0) {
        if (RS2_FLD(float, m_initVars, 0x17c) <= TIME_Get_C()) {
            if (((RS2_PickUpManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_9C4, 0, 0)))->PickUpManager_IsBlingBlingAvailable() != 0) {
                long id;
                if (RS2_FLD(long, m_vars, 0) == 100) {
                    id = 0xFF1F4B6D;
                } else {
                    id = 0xFF665D56;
                    if (RS2_FLD(long, m_vars, 0) == 1) {
                        id = 0xFF142C4C;
                    }
                }
                OBJ* me = m_obj;
                float dist = OBJ_Dist_C(me, SCR_MainActorGet_C(0));
                if (dist > 40.0f) {
                    dist = 40.0f;
                }
                float s = dist;
                s *= 0.125f;
                if (s < 1.0f) {
                    s = 1.0f;
                }
                ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90)))->SfxManager_Fx_Launch(ObjFromHandle(SCR_ObjMe_C()), 0x50000, object(), -1, ObjFromHandle(SCR_ObjMe_C()), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), 1, 1.0f, s, id);
            }
            float r = MTH_FloatRand_C(2.0f, 4.0f);
            float t = TIME_Get_C();
            RS2_FLD(float, m_initVars, 0x17c) = t + r;
        }
    }
}

inline vector PU_Blend(vector& a, vector& b, float f) { vector r; MTH_VecBlend_C((MTH_tt_Vector3*)&a, (MTH_tt_Vector3*)&b, f, (MTH_tt_Vector3*)&r); return r; }
inline vector PU_Bank(OBJ* o) { vector r; OBJ_BankingGet_C(o, (MTH_tt_Vector3*)&r); return r; }
inline void PU_SightSet(OBJ* o, vector& s, const vector& b) { OBJ_SightSet_C(o, (MTH_tt_Vector3*)&s, (MTH_tt_Vector3*)&b); }
inline void PU_RotZ(float f, OBJ* o) { OBJ_RotateGlobalZ_C(o, f); }
void RS2_PickUp_libs::PickUp_Turn() {
    SCR2CPP_Context ctx(m_scr);
    vector sight;
    OBJ_SightGet_C(m_obj, (MTH_tt_Vector3*)&sight);
    vector up(0.0f, 0.0f, 1.0f);
    if (sight.z < 0.0f) {
        up = vector(0.0f, 0.0f, -1.0f);
    }
    if (MTH_FloatAbs_C(sight.z) >= 0.8f) {
        RS2_FLD(float, m_initVars, 0x168) += 30.0f * TIME_GetDT_C();
    } else {
        RS2_FLD(float, m_initVars, 0x168) = RS2_FLD(float, m_initVars, 0x168) - RS2_FLD(float, m_initVars, 0x164) * TIME_GetDT_C();
    }
    RS2_FLD(float, m_initVars, 0x14c) = (0.004f * RS2_FLD(float, m_initVars, 0x164)) * TIME_GetDT_C() + RS2_FLD(float, m_initVars, 0x14c);
    sight = PU_Blend(sight, up, RS2_FLD(float, m_initVars, 0x14c));
    PU_SightSet(m_obj, sight, PU_Bank(m_obj));
    PU_RotZ((float)RS2_FLD(long, m_initVars, 0x16c) * RS2_FLD(float, m_initVars, 0x168) * TIME_GetDT_C(), m_obj);
    if (MTH_FloatAbs_C(sight.z) >= 0.99f) {
        sight.z = 1.0f;
        PU_SightSet(m_obj, sight, PU_Bank(m_obj));
        RS2_FLD(long, m_initVars, 0x150) = 0;
    }
}

inline vector View2Dto3dW(MTH_tt_Vector3* p) { vector r; CAM_View2Dto3D_C(0, p, (MTH_tt_Vector3*)&r); return r; }
void RS2_PickUp_libs::PickUp_MoveToPlayer() {
    SCR2CPP_Context ctx(m_scr);
    float dt = TIME_GetDT_C();
    if (RS2_FLD(float, m_initVars, 0x108) <= 0.0f) {
        if (RS2_FLD(float, m_initVars, 0x108) != -1.0f) {
            ((RS2_PickUpManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_9C4, 0, 0)))->PickUpManager_PickUpSound(0x3f, ObjFromHandle(SCR_ObjMe_C()));
            RS2_FLD(float, m_initVars, 0x108) = -1.0f;
        }
        vector dir;
        dir = View2Dto3dW((MTH_tt_Vector3*)((char*)m_initVars + 0xd8)) - PosW(m_obj);
        float len;
        if (MTH_VecIsValid_C((MTH_tt_Vector3*)&dir) != 0) {
            len = MTH_VecNorm_C((MTH_tt_Vector3*)&dir);
        } else {
            PickUp_GiveToPlayer();
            OBJ_ScaleSet_C(m_obj, 1.0f, 1.0f, 1.0f);
            PickUp_DeActivate();
            return;
        }
        if (len <= 0.2f) {
            PickUp_GiveToPlayer();
            OBJ_ScaleSet_C(m_obj, 1.0f, 1.0f, 1.0f);
            PickUp_DeActivate();
            return;
        }
        float spd = RS2_FLD(float, m_initVars, 0xac) * dt;
        if (len > spd) {
            float k = spd / len;
            dir.x = dir.x * k;
            dir.y = dir.y * k;
            dir.z = dir.z * k;
        } else {
            PickUp_GiveToPlayer();
            OBJ_ScaleSet_C(m_obj, 1.0f, 1.0f, 1.0f);
            PickUp_DeActivate();
            return;
        }
        RS2_FLD(float, m_initVars, 0xac) = RS2_FLD(float, m_initVars, 0xac) * (1.0f + dt);
        if (len <= 2.0f) {
            float s = len / 2.0f;
            if (s >= 0.4f) {
                OBJ_ScaleSet_C(m_obj, s, s, s);
            }
        }
        OBJ_PosSet_C(m_obj, (MTH_tt_Vector3*)&(PosW(m_obj) + dir));
        OBJ* o1 = m_obj;
        OBJ_RotateGlobalY_C(o1, RS2_FLD(float, m_initVars, 0x128) * TIME_GetDT_C());
        OBJ* o2 = m_obj;
        OBJ_RotateGlobalZ_C(o2, RS2_FLD(float, m_initVars, 0x12c) * TIME_GetDT_C());
    } else {
        RS2_FLD(float, m_initVars, 0x108) = RS2_FLD(float, m_initVars, 0x108) - dt;
    }
}

inline void PU_Scale3(float* v, float k) { v[0] *= k; v[1] *= k; v[2] *= k; }
void RS2_PickUp_libs::PickUp_DropManager() {
    SCR2CPP_Context ctx(m_scr);
    MTH_tt_Vector3 p;
    OBJ_PosGet_C(m_obj, &p);
    float z = PickUp_GetZFloor();
    float lim = z + 0.1f;
    if (p.z >= lim) {
        PickUp_Drop(0);
    } else if (RS2_FLD(float, m_initVars, 0x120) < -0.1f) {
        if (RS2_FLD(long, m_initVars, 0x174) == 0) {
            RS2_FLD(float, m_initVars, 0x120) = MTH_FloatMin_C(-0.95f * RS2_FLD(float, m_initVars, 0x120), 4.0f);
            RS2_FLD(long, m_initVars, 0x174) = 1;
        } else {
            RS2_FLD(float, m_initVars, 0x120) *= -0.5f;
        }
        RS2_FLD(float, m_initVars, 0x118) *= 0.95f;
        RS2_FLD(float, m_initVars, 0x11c) *= 0.95f;
        PU_Scale3(&RS2_FLD(float, m_initVars, 0x124), 0.5f);
        if (PickUp_isCoin() == 1) {
            ((RS2_PickUpManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_9C4, 0, 0)))->PickUpManager_PlayMoneyRecoilSound(ObjFromHandle(SCR_ObjMe_C()));
        }
        PickUp_Drop(1);
    } else {
        PickUp_Drop(2);
        MTH_tt_Vector3 q;
        OBJ_PosGet_C(m_obj, &q);
        *(vector*)((char*)m_initVars + 0x10c) = *(vector*)&q;
        RS2_FLD(float, m_initVars, 0x114) = PickUp_GetZFloor();
        OBJ_PosSet_C(m_obj, (MTH_tt_Vector3*)((char*)m_initVars + 0x10c));
    }
}

void RS2_PickUp_libs::PickUp_SpawnStatic(vector a, vector b, vector c, float f) {
    SCR2CPP_Context ctx(m_scr);
    RS2_FLD(float, m_initVars, 0xac) = RS2_FLD(float, m_initVars, 0xb0);
    RS2_FLD(long, m_initVars, 0xb8) = 0;
    RS2_FLD(long, m_initVars, 0xf4) = MTH_IntRand_C(0, 3);
    RS2_FLD(float, m_initVars, 0x108) = 0.0f;
    RS2_FLD(float, m_initVars, 0xf0) = f;
    RS2_FLD(float, m_vars, 0x8) = -1.0f;
    RS2_FLD(long, m_initVars, 0xc8) = 0;
    RS2_FLD(float, m_initVars, 0x130) = a.z;
    RS2_FLD(float, m_initVars, 0x134) = a.z;
    RS2_FLD(float, m_initVars, 0x138) = RS2_FLD(float, m_initVars, 0x130);
    RS2_FLD(float, m_initVars, 0x13c) = RS2_FLD(float, m_initVars, 0x134);
    OBJ_PosSet_C(m_obj, (MTH_tt_Vector3*)&a);
    if (PickUp_isCoin() != 0) {
        OBJ_BankingSet_C(m_obj, PtrV(vector(0.0f, 1.0f, 0.0f)), PtrV(vector(0.0f, 0.0f, 1.0f)));
    } else {
        OBJ_SightSet_C(m_obj, (MTH_tt_Vector3*)&b, (MTH_tt_Vector3*)&c);
    }
    RandomRotation();
    RS2_FLD(long, m_initVars, 0x150) = 0;
    RS2_FLD(long, m_initVars, 0x170) = 0;
    RS2_FLD(long, m_initVars, 0x104) = 1;
    float r = MTH_FloatRand_C(0.0f, 1.0f);
    float t = TIME_Get_C();
    RS2_FLD(float, m_initVars, 0x17c) = t + r;
    RS2_FLD(long, m_initVars, 0x188) = 8;
}

inline void PU_AddX(float* d, const float* s) { d[0] += s[0]; }
inline void PU_AddY(float* d, const float* s) { d[1] += s[1]; }
inline void PU_AddZ(float* d, const float* s) { d[2] += s[2]; }
inline void PU_VAdd(vector& d, const vector& s) { PU_AddX(&d.x, &s.x); PU_AddY(&d.x, &s.x); PU_AddZ(&d.x, &s.x); }
inline void PU_RotX(float f, OBJ* o) { OBJ_RotateGlobalX_C(o, f); }
inline void PU_RotY(float f, OBJ* o) { OBJ_RotateGlobalY_C(o, f); }
inline vector PU_Blend2(vector& a, const vector& b, float f) { vector r; MTH_VecBlend_C((MTH_tt_Vector3*)&a, (MTH_tt_Vector3*)&b, f, (MTH_tt_Vector3*)&r); return r; }
void RS2_PickUp_libs::PickUp_Drop(long mode) {
    SCR2CPP_Context ctx(m_scr);
    vector s;
    RS2_FLD(vector, m_initVars, 0x10c) = PosW(m_obj);
    if (PosW((OBJ*)SCR_ObjMe_C()).z > PickUp_GetZFloor()) {
        PU_VAdd(RS2_FLD(vector, m_initVars, 0x118), vector(0.0f, 0.0f, -9.81f) * TIME_GetDT_C());
        RS2_FLD(vector, m_initVars, 0x10c) = PosW(m_obj) + RS2_FLD(vector, m_initVars, 0x118) * TIME_GetDT_C();
    } else {
        RS2_FLD(float, m_initVars, 0x120) = 0.0f;
        RS2_FLD(vector, m_initVars, 0x10c) = PosW(m_obj) + RS2_FLD(vector, m_initVars, 0x118) * TIME_GetDT_C();
    }
    OBJ_PosSet_C(m_obj, (MTH_tt_Vector3*)((char*)m_initVars + 0x10c));
    PU_RotX(RS2_FLD(float, m_initVars, 0x124) * TIME_GetDT_C(), m_obj);
    PU_RotY(RS2_FLD(float, m_initVars, 0x128) * TIME_GetDT_C(), m_obj);
    PU_RotZ(RS2_FLD(float, m_initVars, 0x12c) * TIME_GetDT_C(), m_obj);
    if (mode == 1 || mode == 2) {
        if (RS2_FLD(long, m_initVars, 0x154) != 0 && RS2_FLD(float, m_initVars, 0x114) <= PickUp_GetZFloor()) {
            RS2_FLD(long, m_initVars, 0xb8) = 3;
            RS2_FLD(long, m_initVars, 0x150) = 1;
            RS2_FLD(float, m_initVars, 0x14c) = 0.0f;
            RS2_FLD(float, m_initVars, 0x164) = RS2_FLD(float, m_initVars, 0x168) / 20.0f;
        } else if (RS2_FLD(long, m_initVars, 0x154) == 0 && RS2_FLD(float, m_initVars, 0x114) <= PickUp_GetZFloor()) {
            OBJ_SightGet_C(m_obj, (MTH_tt_Vector3*)&s);
            s = PU_Blend2(s, vector(0.0f, 0.0f, 1.0f), RS2_FLD(float, m_initVars, 0x14c));
            OBJ_SightSet_C(m_obj, (MTH_tt_Vector3*)&s, PtrV(vector(RS2_FLD(float, m_initVars, 0x158), RS2_FLD(float, m_initVars, 0x15c), 1.0f)));
            if (RS2_FLD(float, m_initVars, 0x14c) >= 1.0f && RS2_FLD(float, m_initVars, 0x114) <= PickUp_GetZFloor()) {
                RS2_FLD(long, m_initVars, 0xb8) = 3;
            } else {
                RS2_FLD(float, m_initVars, 0x14c) += 4.0f * TIME_GetDT_C();
            }
        }
    }
}

void RS2_PickUp_libs::PickUp_Update() {
    SCR2CPP_Context ctx(m_scr);
    vector off;
    if (RS2_FLD(long, m_initVars, 0x14) == 6) {
        if (((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_IsFightingInProgress() != 0) {
            return;
        }
    }
    if (RS2_FLD(long, m_initVars, 0xb8) != 1 && RS2_FLD(float, m_initVars, 0xf0) >= 0.0f) {
        if (RS2_FLD(float, m_initVars, 0xf0) < TIME_GetDT_C()) {
            RS2_FLD(long, m_initVars, 0xb8) = 1;
        } else {
            RS2_FLD(float, m_initVars, 0xf0) -= TIME_GetDT_C();
        }
    }
    switch (RS2_FLD(long, m_initVars, 0xb8)) {
    case 1:
        OBJ_ControlRenderSet_C(m_obj, 1);
        RS2_FLD(float, m_initVars, 0xd4) += TIME_GetDT_C();
        if (RS2_FLD(float, m_initVars, 0xd4) > RS2_FLD(float, m_initVars, 0xb4)) {
            OBJ_ScaleSet_C(m_obj, 1.0f, 1.0f, 1.0f);
            PickUp_DeActivate();
            return;
        }
        PickUp_MoveToPlayer();
        break;
    case 5:
        if (RS2_FLD(long, m_initVars, 0x178) != -1) {
            off = View2Dto3dW((MTH_tt_Vector3*)((char*)m_initVars + 0xd8)) - ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90)))->SfxManager_GetFxPosition(RS2_FLD(long, m_initVars, 0x178));
            ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90)))->SfxManager_Fx_SetId_SetAttractorOffset(ObjFromHandle(SCR_ObjMe_C()), RS2_FLD(long, m_initVars, 0x178), off);
        }
        RS2_FLD(float, m_initVars, 0x184) += TIME_GetDT_C();
        if (RS2_FLD(float, m_initVars, 0x184) >= 1.0f) {
            PickUp_DeActivate();
        }
        break;
    case 2:
        PickUp_DropManager();
        if (RS2_FLD(long, m_initVars, 0x148) == 0) {
            RS2_FLD(long, m_initVars, 0x150) = 0;
            RS2_FLD(long, m_initVars, 0x170) = 0;
            PickUp_SetFinalPos();
        }
        RS2_FLD(float, m_initVars, 0x130) = RS2_FLD(float, m_initVars, 0x138);
        RS2_FLD(float, m_initVars, 0x134) = RS2_FLD(float, m_initVars, 0x13c);
        break;
    case 3:
        if (RS2_FLD(long, m_initVars, 0x144) != 0) {
            if (RS2_FLD(float, m_initVars, 0x140) <= 0.0f) {
                SwitchZDE(0);
            } else {
                RS2_FLD(float, m_initVars, 0x140) -= TIME_GetDT_C();
            }
        }
        if (RS2_FLD(long, m_initVars, 0x150) != 0) {
            PickUp_Turn();
        }
        if (RS2_FLD(long, m_initVars, 0x170) != 0) {
            PickUp_Slide();
        } else if (RS2_FLD(long, m_initVars, 0x150) == 0) {
            PickUp_SetFinalPos();
        }
        if (0.0f != RS2_FLD(float, m_initVars, 0x120)) {
            RS2_FLD(float, m_initVars, 0x120) = 0.0f;
        }
        RS2_FLD(float, m_initVars, 0x118) *= 0.95f;
        RS2_FLD(float, m_initVars, 0x11c) *= 0.95f;
        if (RS2_FLD(long, m_initVars, 0x104) != 0) {
            if (RS2_FLD(float, m_initVars, 0x130) != PosW(m_obj).z) {
                RS2_FLD(vector, m_initVars, 0x10c) = PosW(m_obj);
                RS2_FLD(float, m_initVars, 0x114) = RS2_FLD(float, m_initVars, 0x130);
                OBJ_PosSet_C(m_obj, (MTH_tt_Vector3*)((char*)m_initVars + 0x10c));
            }
        }
        PickUp_CheckDist();
        if (RS2_FLD(long, m_initVars, 0xc4) != 0) {
            RS2_FLD(float, m_initVars, 0xd4) = 0.0f;
            RS2_FLD(float, m_initVars, 0xac) = RS2_FLD(float, m_initVars, 0xb0);
            RS2_FLD(long, m_initVars, 0xb8) = 1;
            RandomRotation();
        }
        break;
    case 4:
        PickUp_Blink();
        if (RS2_FLD(long, m_initVars, 0x14) == 7) {
            OBJ_RotateLocalY_C(m_obj, 0.025f);
        }
        if (RS2_FLD(long, m_initVars, 0xf4) == 0) {
            PickUp_UpdateBling();
            PickUp_CheckDist();
            if (RS2_FLD(long, m_initVars, 0xc4) != 0) {
                if ((unsigned long)(RS2_FLD(long, m_initVars, 0x14) - 11) > 2) {
                    if (RS2_FLD(long, m_initVars, 0x14) == 7) {
                        if (RS2_FLD(long, m_initVars, 0x180) != 0) {
                            ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90)))->SfxManager_Sfx_SheriffStarHaloGiveBack(ObjFromHandle(RS2_FLD(long, m_initVars, 0x180)));
                        }
                        OBJ_ControlRenderSet_C(m_obj, 0);
                        ((RS2_StatManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_9C0, 0, 0)))->StatManager_NotifyTokenGot();
                        vector p = PosW(m_obj) + vector(0.0f, 0.0f, 1.2f);
                        PickUp_SetHudDest();
                        RS2_FLD(long, m_initVars, 0x178) = ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90)))->SfxManager_Fx_Launch(ObjFromHandle(SCR_ObjMe_C()), 0x6000b, object(), -1, ObjFromHandle(SCR_ObjMe_C()), p, vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), 1, 1.0f, 1.0f, 0);
                        off = View2Dto3dW((MTH_tt_Vector3*)((char*)m_initVars + 0xd8)) - p;
                        ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90)))->SfxManager_Fx_SetId_SetAttractorOffset(ObjFromHandle(SCR_ObjMe_C()), RS2_FLD(long, m_initVars, 0x178), off);
                        RS2_FLD(long, m_initVars, 0xb8) = 5;
                        RS2_FLD(float, m_initVars, 0x184) = 0.0f;
                        PickUp_GiveToPlayer();
                        return;
                    }
                } else {
                    PickUp_DeActivate();
                }
                RS2_FLD(float, m_initVars, 0xd4) = 0.0f;
                RS2_FLD(float, m_initVars, 0xac) = RS2_FLD(float, m_initVars, 0xb0);
                RS2_FLD(long, m_initVars, 0xb8) = 1;
                RandomRotation();
            }
        }
        RS2_FLD(long, m_initVars, 0xf4) = (RS2_FLD(long, m_initVars, 0xf4) + 1) % 3;
        break;
    }
}

inline vector SDE_Pos(OBJ* o) { vector r; OBJ_PosGet_C(o, (MTH_tt_Vector3*)&r); return r; }
inline vector SDE_Sight(OBJ* o) { vector r; OBJ_SightGet_C(o, (MTH_tt_Vector3*)&r); return r; }
inline vector SDE_Horizon(OBJ* o) { vector r; OBJ_HorizonGet_C(o, (MTH_tt_Vector3*)&r); return r; }
inline vector SDE_Bank(OBJ* o) { vector r; OBJ_BankingGet_C(o, (MTH_tt_Vector3*)&r); return r; }
inline vector SDE_BVMin(VIS* v) { vector r; VIS_BVMinGet_C(v, (MTH_tt_Vector3*)&r); return r; }
inline vector SDE_Normed(const vector& a) { vector r; MTH_VecNormalize_C((MTH_tt_Vector3*)&a, (MTH_tt_Vector3*)&r); return r; }
inline vector SDE_Rotate(const vector& a, float f, const vector& b) { vector r; MTH_VecRotate_C((MTH_tt_Vector3*)&a, f, (MTH_tt_Vector3*)&b, (MTH_tt_Vector3*)&r); return r; }
inline vector SDE_Blend(vector& a, const vector& b, float f) { vector r; MTH_VecBlend_C((MTH_tt_Vector3*)&a, (MTH_tt_Vector3*)&b, f, (MTH_tt_Vector3*)&r); return r; }
inline void SDE_PosSet(OBJ* o, const vector& p) { OBJ_PosSet_C(o, (MTH_tt_Vector3*)&p); }
inline void SDE_BankSet(OBJ* o, const vector& a, const vector& b) { OBJ_BankingSet_C(o, (MTH_tt_Vector3*)&a, (MTH_tt_Vector3*)&b); }
#define SDE_IV(T, off) (*(T*)((char*)m_initVars + (off)))
void RS2_PickUp_libs::PickUp_SetDropEffet(object who, long type, float f1, float f2, float f3) {
    unsigned long* K = lbl_1_bss_9B0;
    SCR2CPP_Context ctx(m_scr);
    vector wp;
    vector dir;
    SDE_IV(long, 0x148) = type;
    SDE_IV(float, 0xac) = SDE_IV(float, 0xb0);
    SDE_IV(long, 0xb8) = 0;
    SDE_IV(long, 0xf4) = MTH_IntRand_C(0, 3);
    if ((type & 0x40) != 0) {
        SDE_IV(float, 0xf0) = 0.9f + MTH_FloatRand_C(0.0f, 0.8f);
    } else {
        SDE_IV(float, 0xf0) = -1.0f;
    }
    type = type & 0x3f;
    if (who.m_handle != 0) {
    if (SDE_IV(long, 0x14) == 1) {
        if (OBJ_GetModifier(m_scr, ObjFromHandle((long)m_obj), who, K[0]) != 0) {
            SDE_IV(long, 0x188) = 2;
        } else if (OBJ_GetModifier(m_scr, ObjFromHandle((long)m_obj), who, K[3]) != 0) {
            SDE_IV(long, 0x188) = 2;
        } else if (OBJ_GetModifier(m_scr, ObjFromHandle((long)m_obj), who, K[2]) != 0) {
            SDE_IV(long, 0x188) = 1;
        } else if (OBJ_GetModifier(m_scr, ObjFromHandle((long)m_obj), who, K[8]) != 0) {
            SDE_IV(long, 0x188) = 3;
        } else if (OBJ_GetModifier(m_scr, ObjFromHandle((long)m_obj), who, K[6]) != 0) {
            SDE_IV(long, 0x188) = 7;
        } else if (OBJ_GetModifier(m_scr, ObjFromHandle((long)m_obj), who, K[9]) != 0) {
            SDE_IV(long, 0x188) = 8;
        } else {
            SDE_IV(long, 0x188) = 6;
        }
    } else if (SDE_IV(long, 0x14) == 7) {
        SDE_IV(long, 0x188) = 10;
    }
    wp = SDE_Pos((OBJ*)who.m_handle);
    if (SDE_IV(long, 0x14) == 7) {
        SDE_IV(long, 0x180) = (long)((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90)))->SfxManager_Sfx_SheriffStarHaloGet(ObjFromHandle(SCR_ObjMe_C())).m_handle;
        if (SDE_IV(long, 0x180) != 0) {
            SDE_PosSet((OBJ*)SDE_IV(long, 0x180), SDE_Pos(m_obj) + vector(0.0f, 0.0f, 0.5f));
            OBJ_ControlApplySet_C((OBJ*)SDE_IV(long, 0x180), 1);
            OBJ_ControlRenderSet_C((OBJ*)SDE_IV(long, 0x180), 1);
        }
    }
    } else {
        return;
    }
    if (SDE_IV(long, 0xb8) == 0) {
        SDE_IV(long, 0xb8) = 2;
    }
    SDE_IV(long, 0xcc) = (long)who.m_handle;
    if (SDE_IV(long, 0xcc) != 0) {
        if (OBJ_GetModifier(m_scr, ObjFromHandle((long)m_obj), ObjFromHandle(SDE_IV(long, 0xcc)), K[9]) != 0) {
            MDF* mdf = OBJ_MDFGet_C(SDE_IV(OBJ*, 0xcc), 0x13, 0);
            if (mdf != 0) {
                SDE_IV(unsigned long, 0xd0) = MDF_MdfRefGet_C(mdf);
            }
        }
    }
    if ((unsigned long)(SDE_IV(long, 0x14) - 11) <= 1) {
        float dist = ((RS2_PickUpSpawner_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(SDE_IV(OBJ*, 0xcc), 0, 0)))->PickUpSpawner_GetSpecDistForAspiration();
        if (dist >= 0.0f) {
            RS2_FLD(float, m_vars, 0x4) = dist;
        }
    }
    SDE_IV(float, 0x108) = f3;
    SDE_IV(vector, 0xe4) = SDE_BVMin((VIS*)OBJ_MDFGet_C(m_obj, 3, 0));
    SDE_IV(float, 0x130) = f2 - SDE_IV(float, 0xe8);
    SDE_IV(float, 0x134) = f2 - SDE_IV(float, 0xec);
    SDE_IV(float, 0x138) = SDE_IV(float, 0x130);
    SDE_IV(float, 0x13c) = SDE_IV(float, 0x134);
    if (f1 != 0.0f && type != 12 && SDE_IV(long, 0x14) != 7) {
        RandomRotation();
    } else {
        SDE_IV(vector, 0x124) = vector(0.0f, 0.0f, 0.0f);
        SDE_IV(vector, 0x158) = vector(0.0f, 0.0f, 0.0f);
    }
    if (type == 0) {
        wp.z = PickUp_GetZFloor();
        SDE_PosSet(m_obj, wp);
        SDE_BankSet(m_obj, SDE_Sight((OBJ*)who.m_handle), vector(0.0f, 0.0f, 1.0f));
        return;
    }
    wp.z = 0.5f + wp.z;
    SDE_PosSet(m_obj, wp);
    if (MTH_IntRand_C(1, 10) <= 1 && PickUp_isCoin() != 0) {
        SDE_IV(long, 0x154) = 1;
        SDE_IV(long, 0x16c) = MTH_IntRand_C(1, 10);
        if (SDE_IV(long, 0x16c) >= 6) {
            SDE_IV(long, 0x16c) = -1;
        } else {
            SDE_IV(long, 0x16c) = 1;
        }
    } else {
        SDE_IV(long, 0x154) = 0;
    }
    if ((unsigned long)(type - 11) <= 1) {
        RS2_FLD(float, m_vars, 0x8) = -1.0f;
        SDE_IV(long, 0xc8) = 0;
        if (type == 11) {
            type = 9;
        }
    }
    switch (type) {
    case 1:
        SDE_IV(vector, 0x118) = vector(MTH_FloatRand_C(-0.5f, 0.5f), MTH_FloatRand_C(-0.5f, 0.5f), f1 * MTH_FloatRand_C(0.5f, 1.0f));
        break;
    case 2:
        dir = SDE_Horizon(SDE_IV(OBJ*, 0xcc));
        break;
    case 3:
        dir = -SDE_Horizon(SDE_IV(OBJ*, 0xcc));
        break;
    case 4:
        dir = SDE_Sight(SDE_IV(OBJ*, 0xcc));
        break;
    case 5:
        dir = -SDE_Sight(SDE_IV(OBJ*, 0xcc));
        break;
    case 6:
        dir = SDE_Bank(SDE_IV(OBJ*, 0xcc));
        break;
    case 7:
        dir = -SDE_Bank(SDE_IV(OBJ*, 0xcc));
        break;
    case 8:
        dir = SDE_Normed(SDE_Pos(SCR_MainActorGet_C(0)) - SDE_Pos(m_obj));
        break;
    case 9:
        SDE_IV(vector, 0x118) = vector(MTH_FloatRand_C(-0.4f, 0.4f), MTH_FloatRand_C(-0.4f, 0.4f), f1 * MTH_FloatRand_C(-0.5f, -1.0f));
        if (f1 < 1.0f) {
            float* d = &SDE_IV(float, 0x118);
            d[0] = d[0] / 1.5f;
            d[1] = d[1] / 1.5f;
            d[2] = d[2] / 1.5f;
        }
        break;
    case 10:
        SDE_IV(vector, 0x118) = vector(f1 * MTH_FloatRand_C(-1.0f, 1.0f) / 2.0f, f1 * MTH_FloatRand_C(-1.0f, 1.0f) / 2.0f, f1 * MTH_FloatRand_C(-0.5f, 1.0f));
        break;
    case 12:
        dir = SDE_Rotate(SDE_Sight((OBJ*)who.m_handle), 2.0943952f * (float)((long)f1 % 10 % 3), vector(0.0f, 0.0f, 1.0f));
        wp = wp + dir * 0.1f;
        wp.z = 0.02f * (float)((long)f1 / 10) + SDE_IV(float, 0x130);
        SDE_IV(float, 0x130) = wp.z;
        SDE_IV(float, 0x138) = wp.z;
        SDE_PosSet(m_obj, wp);
        SDE_BankSet(m_obj, vector(0.0f, 1.0f, 0.0f), vector(0.0f, 0.0f, 1.0f));
        SDE_IV(long, 0x150) = 0;
        SDE_IV(long, 0x170) = 0;
        SDE_IV(long, 0x104) = 1;
        SDE_IV(long, 0xb8) = 4;
        {
            float r = MTH_FloatRand_C(0.0f, 1.0f);
            float t = TIME_Get_C();
            SDE_IV(float, 0x17c) = t + r;
        }
        break;
    default:
        wp.z = PickUp_GetZFloor();
        SDE_PosSet(m_obj, wp);
        SDE_BankSet(m_obj, SDE_Sight((OBJ*)who.m_handle), vector(0.0f, 0.0f, 1.0f));
        break;
    }
    if ((unsigned long)(type - 2) <= 6) {
        SDE_IV(vector, 0x118) = SDE_Blend(dir, vector(dir.x + MTH_FloatRand_C(-0.25f, 0.25f), dir.y + MTH_FloatRand_C(-0.25f, 0.25f), -0.75f), MTH_FloatRand_C(0.5f, 1.0f)) * f1;
    }
}
