#include "ai2cpp/interfaces.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))
#define IV(T, off) FLD(T, m_initVars, off)
#define VV(T, off) FLD(T, m_vars, off)
#define ELEM(off) FLD(long, (char*)m_initVars + IV(long, 0x120) * 4, off)

struct SCR_tt_Signal_ { long a, b, c; char pad[0x54 - 12]; };
struct SCR_tt_Function_;
struct MDF;
struct ACT;
struct SNK;

struct S_DamageContext {
    long f00; long f04; long f08; long f0C; long f10; long f14;
    long f18; long f1C; long f20; long f24; long f28; long f2C;
    float f30; float f34; float f38; float f3C;
    vector v40;
    vector v4C;
    vector v58;
    float f64;
    long f68; long f6C;
    long result;   // 0x70
};

#define OBJV(off) (*(object*)((char*)m_initVars + (off)))
void OBJ_ControlRenderSet_C(OBJ* o, long v);
void ACT_CurSet_C(ACT* a, long x, long y);
long ACT_CurFinished_C(ACT* a);
void* ZDE_GetMax_C(ZDE* z, MTH_tt_Vector3* v);
long SCR_ObjMe_C();
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);
extern long lbl_1_bss_B0;
extern SCR_tt_Function_* lbl_1_bss_B4;
extern OBJ* lbl_1_bss_B8;
float TIME_GetDT_C();
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
void VIS_DrawMaskSet_C(VIS* v, long a, long b);
long MATANIM_CreateInstanceAnim_C(VIS* v, long a);
void MATANIM_SetInt_C(long a, long b, long c, long d);
long MATANIM_GetInt_C(long a, long b, long c);
void MDF_ControlApplySet_C(MDF* m, long a);
void MDF_IDSet_C(MDF* m, long a);
void COB_SetRaycastSensitive_C(MDF* m, long a, long b);
long SCR_CBAdd_C(SCR* scr, long n, SCR_tt_Signal_* sig);
long SCR_CreateSignal(SCR* scr, char* name, long (*cb)(void*, ViD_tt_Stock_&));
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_PosSet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_BankingGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightSet_C(OBJ* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void OBJ_RotateLocalX_C(OBJ* o, float f);
void* SCR_go_GetNativeObject(SCR* scr);
void SCR_TrackCurChange_C(SCR_tt_Function_* f);
void SCR_TrackCurStop_C();
long SCR_ObjMe_C();
void SND_Play_C(SNK* s, long a, OBJ* o, long b);
float ZDE_GetMin_C(ZDE* z, MTH_tt_Vector3* v);
float MTH_FloatRand_C(float a, float b);
float MTH_FloatModulo_C(float a, float b);
float MTH_FloatCos_C(float a);
void OBJ_HorizonGet_C(OBJ* o, MTH_tt_Vector3* v);
vector operator*(const vector& v, float f);

class RS2_FenceUP_libs {
public:
    void FenceUP_Init(object a, object b, object c);
    void FenceUP_Fade(long v);
    void FenceUP_Hide();
    long FenceUP_ComputeFall();
    long FenceUP_ComputeVFall();
    long FenceUP_ComputeWFall();
    long FenceUP_ComputeFFall();
};

class RS2_SliceVolumeManager_libs {
public:
    void SliceVolumeManager_Register(object o, long v);
};

class RS2_Actor_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    char pad0C[0x30 - 0x0C];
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
    virtual long Actor_GetLastCheckWall();
    virtual void Actor_SetLastCheckWall(float);
};

class RS2_Fence_libs : public RS2_Actor_libs {
public:
    char pad44[0x44 - 0x30];
    RS2_Fence_libs(SCR* scr);
    virtual ~RS2_Fence_libs();
    virtual void Actor_TakeDamage(S_DamageContext);
    virtual vector Actor_GetLookAtPos();
    virtual vector Actor_GetPointingZoneCenter();
    virtual vector Actor_GetTargettingFeedbackCenter();
    virtual long Actor_CanFeedbackTargetting();
    virtual float Actor_GetSnapDistance();
    virtual float Actor_GetColDistance();
    virtual float Actor_GetAutoLockingRange();
    virtual float Actor_GetPointingZoneRadius();
    virtual float Actor_GetCursorAttractionPower();
    static void StaticInit();
    void Init(SCR* scr);
    void Fence_UpdateTargetting();
    static long TRIGGER_Fence_DestroyUnregister(void* self, ViD_tt_Stock_& stk);
};

class RS2_Fence : public RS2_Fence_libs {
public:
    void* m_vars;        // 0x44
    void* m_initVars;    // 0x48
    void* m_staticVars;  // 0x4C
    RS2_Fence(SCR* scr);
    virtual ~RS2_Fence();
    static RS2_Fence* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    long _Fence_Init();
    long _Fence_FallH();
    long _Fence_Shake();
    long _Fence_Fade();
    long _Fence_FallV();
    long _Fence_FallW();
    long _Fence_Loop();
    long _Fence_FallF();
    long _Fence_FadeF();
    static long TRACK_Fence_Init(void* self, unsigned long);
    static long TRACK_Fence_FallH(void* self, unsigned long);
    static long TRACK_Fence_Shake(void* self, unsigned long);
    static long TRACK_Fence_Fade(void* self, unsigned long);
    static long TRACK_Fence_FallV(void* self, unsigned long);
    static long TRACK_Fence_FallW(void* self, unsigned long);
    static long TRACK_Fence_Loop(void* self, unsigned long);
    static long TRACK_Fence_FallF(void* self, unsigned long);
    static long TRACK_Fence_FadeF(void* self, unsigned long);
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Damage_LIB* Cast_Damage_LIB();
};

struct RS2_Fence_Tbl_ { long a, b, c; };

RS2_Fence::RS2_Fence(SCR* scr) : RS2_Fence_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_Fence::~RS2_Fence() {}

RS2_Fence* RS2_Fence::Create(SCR* scr) {
    return new RS2_Fence(scr);
}

void RS2_Fence::StaticInit() {
    RS2_Fence_Tbl_* tb = (RS2_Fence_Tbl_*)&lbl_1_bss_B0;
    RS2_Fence_libs::StaticInit();
    tb->c = (long)LOA_pt_KeySearchRealAddress(0x1d301111, 0);
    tb->b = (long)LOA_pt_KeySearchRealAddress(0x1d30147e, 0);
    tb->a = (long)LOA_pt_KeySearchRealAddress(0x1d300e5b, 0);
}

long RS2_Fence::TRACK_Fence_Init(void* self, unsigned long) {
    return ((RS2_Fence*)self)->_Fence_Init();
}

long RS2_Fence::TRACK_Fence_FallH(void* self, unsigned long) {
    return ((RS2_Fence*)self)->_Fence_FallH();
}

long RS2_Fence::TRACK_Fence_Shake(void* self, unsigned long) {
    return ((RS2_Fence*)self)->_Fence_Shake();
}

long RS2_Fence::TRACK_Fence_Fade(void* self, unsigned long) {
    return ((RS2_Fence*)self)->_Fence_Fade();
}

long RS2_Fence::TRACK_Fence_FallV(void* self, unsigned long) {
    return ((RS2_Fence*)self)->_Fence_FallV();
}

long RS2_Fence::TRACK_Fence_FallW(void* self, unsigned long) {
    return ((RS2_Fence*)self)->_Fence_FallW();
}

long RS2_Fence::TRACK_Fence_Loop(void* self, unsigned long) {
    ((RS2_Fence*)self)->Fence_UpdateTargetting();
    return 2;
}

long RS2_Fence::TRACK_Fence_FallF(void* self, unsigned long) {
    return ((RS2_Fence*)self)->_Fence_FallF();
}

long RS2_Fence::TRACK_Fence_FadeF(void* self, unsigned long) {
    return ((RS2_Fence*)self)->_Fence_FadeF();
}

// NONMATCHING: 95.7% register allocation of loop vars/this and local vector stack slots differ
long RS2_Fence::_Fence_Init() {
    long ok = 1;
    long i;
    long off;
    if (IV(long, 0x18) == 2 || IV(long, 0x18) == 3 || (unsigned long)(IV(long, 0x20) - 9) <= 1) {
        IV(long, 0x124) = 1;
    } else {
        IV(long, 0x124) = 2;
    }
    i = 0;
    off = 0;
    long neg = -1;
    while (ok) {
        MDF* mdf = (MDF*)OBJ_MDFGet_C(m_obj, 3, i);
        if (mdf != 0) {
            if (i > 0) {
                VIS_DrawMaskSet_C((VIS*)mdf, 0, 1);
                FLD(long, (char*)m_initVars + off, 0x12c) = MATANIM_CreateInstanceAnim_C((VIS*)mdf, 0);
                if (IV(long, 0x124) > 1) {
                    FLD(long, (char*)m_initVars + off, 0x16c) = MATANIM_CreateInstanceAnim_C((VIS*)mdf, 1);
                } else {
                    FLD(long, (char*)m_initVars + off, 0x16c) = neg;
                }
            } else {
                VIS_DrawMaskSet_C((VIS*)mdf, 1, 0);
                FLD(long, (char*)m_initVars + off, 0x12c) = MATANIM_CreateInstanceAnim_C((VIS*)mdf, 0);
                if (IV(long, 0x124) > 1) {
                    FLD(long, (char*)m_initVars + off, 0x16c) = MATANIM_CreateInstanceAnim_C((VIS*)mdf, 1);
                } else {
                    FLD(long, (char*)m_initVars + off, 0x16c) = neg;
                }
                IV(long, 0x128) = MATANIM_GetInt_C(IV(long, 0x12c), 0, 1);
            }
            i++;
            off += 4;
        } else {
            ok = 0;
        }
    }
    MDF* m = (MDF*)OBJ_MDFGet_C(m_obj, 0x14, 0);
    if (m != 0) {
        MDF_ControlApplySet_C(m, 1);
        MDF_IDSet_C(m, 0);
    }
    m = (MDF*)OBJ_MDFGet_C(m_obj, 0x14, 1);
    if (m != 0) {
        COB_SetRaycastSensitive_C(m, 1, 1);
        MDF_IDSet_C(m, 0x17);
        MDF_ControlApplySet_C(m, 0);
    }
    SCR_tt_Signal_ sig;
    ((long (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(&sig, m_scr, "Fence_DestroyUnregister", RS2_Fence_libs::TRIGGER_Fence_DestroyUnregister);
    SCR_CBAdd_C(m_scr, 0xdffff, &sig);
    if (IV(long, 0x18) == 1) {
        if (IV(void*, 0x38) != 0) {
            vector a, b, c;
            OBJ_PosGet_C((OBJ*)IV(void*, 0x38), &a);
            OBJ_PosSet_C(m_obj, &a);
            OBJ_BankingGet_C((OBJ*)IV(void*, 0x38), &b);
            OBJ_SightGet_C((OBJ*)IV(void*, 0x38), &c);
            OBJ_SightSet_C(m_obj, &c, &b);
        }
        if (IV(void*, 0x34) != 0) {
            vector b, c;
            OBJ_BankingGet_C((OBJ*)IV(void*, 0x38), &b);
            OBJ_SightGet_C((OBJ*)IV(void*, 0x38), &c);
            OBJ_SightSet_C((OBJ*)IV(void*, 0x34), &c, &b);
        }
        if (IV(void*, 0x14) != 0) {
            IV(void*, 0x11c) = OBJ_MDFGet_C((OBJ*)IV(void*, 0x14), 0, 0);
            if (IV(void*, 0x11c) != 0) {
                ((RS2_FenceUP_libs*)SCR_go_GetNativeObject((SCR*)IV(void*, 0x11c)))->FenceUP_Init(OBJV(0x30), OBJV(0x34), OBJV(0x38));
            }
        }
    } else if (IV(long, 0x18) == 0) {
        if (IV(void*, 0x34) != 0) {
            vector b, c;
            OBJ_BankingGet_C(m_obj, &b);
            OBJ_SightGet_C(m_obj, &c);
            OBJ_SightSet_C((OBJ*)IV(void*, 0x34), &c, &b);
        }
        if (IV(void*, 0x38) != 0) {
            vector a, b, c, d, e, f, g, h;
            OBJ_PosGet_C((OBJ*)IV(void*, 0x34), &a);
            OBJ_PosGet_C((OBJ*)IV(void*, 0x30), &b);
            c = b - a;
            d = c;
            OBJ_PosGet_C((OBJ*)IV(void*, 0x34), &e);
            f = e - d;
            OBJ_PosSet_C((OBJ*)IV(void*, 0x38), &f);
            OBJ_BankingGet_C((OBJ*)IV(void*, 0x34), &g);
            OBJ_SightGet_C((OBJ*)IV(void*, 0x34), &h);
            OBJ_SightSet_C((OBJ*)IV(void*, 0x38), &h, &g);
        }
        if (IV(void*, 0x14) != 0) {
            IV(void*, 0x11c) = OBJ_MDFGet_C((OBJ*)IV(void*, 0x14), 0, 0);
            if (IV(void*, 0x11c) != 0) {
                ((RS2_FenceUP_libs*)SCR_go_GetNativeObject((SCR*)IV(void*, 0x11c)))->FenceUP_Init(OBJV(0x30), OBJV(0x34), OBJV(0x38));
            }
        }
    } else if (IV(long, 0x18) == 2) {
        if (IV(void*, 0x38) != 0) {
            vector a, b, c;
            OBJ_PosGet_C((OBJ*)IV(void*, 0x38), &a);
            OBJ_PosSet_C(m_obj, &a);
            OBJ_BankingGet_C((OBJ*)IV(void*, 0x38), &b);
            OBJ_SightGet_C((OBJ*)IV(void*, 0x38), &c);
            OBJ_SightSet_C(m_obj, &c, &b);
        }
        if (IV(void*, 0x34) != 0) {
            vector a, b, c;
            OBJ_PosGet_C((OBJ*)IV(void*, 0x30), &a);
            OBJ_PosSet_C((OBJ*)IV(void*, 0x34), &a);
            OBJ_BankingGet_C((OBJ*)IV(void*, 0x30), &b);
            OBJ_SightGet_C((OBJ*)IV(void*, 0x30), &c);
            OBJ_SightSet_C((OBJ*)IV(void*, 0x34), &c, &b);
        }
        if (IV(void*, 0x14) != 0) {
            IV(void*, 0x11c) = OBJ_MDFGet_C((OBJ*)IV(void*, 0x14), 0, 0);
            if (IV(void*, 0x11c) != 0) {
                ((RS2_FenceUP_libs*)SCR_go_GetNativeObject((SCR*)IV(void*, 0x11c)))->FenceUP_Init(OBJV(0x30), OBJV(0x34), OBJV(0x38));
            }
        }
    } else {
        if (IV(void*, 0x38) != 0) {
            vector a, b, c;
            OBJ_PosGet_C((OBJ*)IV(void*, 0x38), &a);
            OBJ_PosSet_C(m_obj, &a);
            OBJ_BankingGet_C((OBJ*)IV(void*, 0x38), &b);
            OBJ_SightGet_C((OBJ*)IV(void*, 0x38), &c);
            OBJ_SightSet_C(m_obj, &c, &b);
        }
        if (IV(void*, 0x14) != 0) {
            IV(void*, 0x11c) = OBJ_MDFGet_C((OBJ*)IV(void*, 0x14), 0, 0);
            if (IV(void*, 0x11c) != 0) {
                ((RS2_FenceUP_libs*)SCR_go_GetNativeObject((SCR*)IV(void*, 0x11c)))->FenceUP_Init(OBJV(0x30), OBJV(0x34), OBJV(0x38));
            }
        }
        if (IV(void*, 0x24) != 0) {
            OBJ_ControlRenderSet_C((OBJ*)IV(void*, 0x24), 0);
            IV(void*, 0x28) = OBJ_MDFGet_C((OBJ*)IV(void*, 0x24), 0xf, 0);
            if (IV(void*, 0x28) != 0) {
                ACT_CurSet_C((ACT*)IV(void*, 0x28), 0, 0);
            }
            IV(void*, 0x2c) = OBJ_MDFGet_C((OBJ*)IV(void*, 0x24), 7, 0);
        }
    }
    IV(void*, 0x118) = OBJ_MDFGet_C(m_obj, 0x13, 0);
    vector m1, m2, m3;
    ZDE_GetMin_C((ZDE*)IV(void*, 0x118), &m1);
    ZDE_GetMax_C((ZDE*)IV(void*, 0x118), &m2);
    m3 = m2 - m1;
    vector sz = m3;
    IV(float, 0x10c) = sz.y * 0.5f;
    IV(float, 0x110) = sz.z;
    MDF* mb = (MDF*)OBJ_MDFGet_C(lbl_1_bss_B8, 0, 0);
    if (mb != 0) {
        long me = SCR_ObjMe_C();
        object ov = *(object*)&me;
        ((RS2_SliceVolumeManager_libs*)SCR_go_GetNativeObject((SCR*)mb))->SliceVolumeManager_Register(ov, IV(long, 0x20));
    }
    SCR_TrackCurChange_C(lbl_1_bss_B4);
    return 2;
}

// NONMATCHING: 100% by score; one conditional branch has the opposite sense (bne vs beq)
long RS2_Fence::_Fence_FallH() {
    if (IV(long, 0x114) == 0) {
        float dt = TIME_GetDT_C();
        IV(float, 0x108) = IV(float, 0x108) + dt;
        if (IV(float, 0x108) >= VV(float, 0x8)) {
        } else {
            IV(float, 0x108) = VV(float, 0x8);
            IV(long, 0x114) = 1;
            OBJ* o = m_obj;
            MDF* mdf = (MDF*)OBJ_MDFGet_C(o, 0x16, 0);
            if (mdf != 0) {
                SND_Play_C((SNK*)mdf, IV(long, 0x50), (OBJ*)SCR_ObjMe_C(), 0);
            }
        }
        float f2;
        float f3;
        float f31;
        float f30;
        f3 = IV(float, 0x108) / VV(float, 0x8);
        f2 = f3 * f3;
        f30 = f3 * f2;
        f31 = VV(float, 0x4) * f30;
        OBJ_RotateLocalX_C(m_obj, f31 - IV(float, 0x104));
        IV(float, 0x104) = f31;
        vector v14;
        vector v8;
        OBJ_PosGet_C((OBJ*)IV(void*, 0x38), &v8);
        v14 = v8;
        v14.z = IV(float, 0x10c) * f30 + v14.z;
        OBJ_PosSet_C(m_obj, &v14);
    }
    Fence_UpdateTargetting();
    if (((RS2_FenceUP_libs*)SCR_go_GetNativeObject((SCR*)IV(void*, 0x11c)))->FenceUP_ComputeFall() != 0) {
        if (IV(long, 0x114) != 0) {
            IV(float, 0x1b0) = VV(float, 0x10);
            VV(long, 0x0) = 0;
            SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_B0);
        }
    }
    return 2;
}

// NONMATCHING: 100% by score; one conditional branch has the opposite sense (bne vs beq)
long RS2_Fence::_Fence_FallW() {
    if (IV(long, 0x114) == 0) {
        float dt = TIME_GetDT_C();
        IV(float, 0x108) = IV(float, 0x108) + dt;
        if (IV(float, 0x108) >= VV(float, 0x8)) {
        } else {
            IV(float, 0x108) = VV(float, 0x8);
            IV(long, 0x114) = 1;
            OBJ* o = m_obj;
            MDF* mdf = (MDF*)OBJ_MDFGet_C(o, 0x16, 0);
            if (mdf != 0) {
                SND_Play_C((SNK*)mdf, IV(long, 0x50), (OBJ*)SCR_ObjMe_C(), 0);
            }
        }
        float f2;
        float f3;
        float f31;
        float f30;
        f3 = IV(float, 0x108) / VV(float, 0x8);
        f2 = f3 * f3;
        f30 = f3 * f2;
        f31 = VV(float, 0x4) * f30;
        OBJ_RotateLocalX_C(m_obj, f31 - IV(float, 0x104));
        IV(float, 0x104) = f31;
        vector v14;
        vector v8;
        OBJ_PosGet_C((OBJ*)IV(void*, 0x38), &v8);
        v14 = v8;
        v14.z = IV(float, 0x10c) * f30 + v14.z;
        OBJ_PosSet_C(m_obj, &v14);
    }
    Fence_UpdateTargetting();
    if (((RS2_FenceUP_libs*)SCR_go_GetNativeObject((SCR*)IV(void*, 0x11c)))->FenceUP_ComputeWFall() != 0) {
        if (IV(long, 0x114) != 0) {
            IV(float, 0x1b0) = VV(float, 0x10);
            VV(long, 0x0) = 0;
            SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_B0);
        }
    }
    return 2;
}

// NONMATCHING: 91.6% vector temporary stack slots and sum codegen differ
long RS2_Fence::_Fence_FallV() {
    if (IV(long, 0x114) == 0) {
        float dt = TIME_GetDT_C();
        IV(float, 0x108) = IV(float, 0x108) + dt;
        if (IV(float, 0x108) >= VV(float, 0x8)) {
        } else {
            IV(float, 0x108) = VV(float, 0x8);
            IV(long, 0x114) = 1;
            OBJ* o = m_obj;
            MDF* mdf = (MDF*)OBJ_MDFGet_C(o, 0x16, 0);
            if (mdf != 0) {
                SND_Play_C((SNK*)mdf, IV(long, 0x50), (OBJ*)SCR_ObjMe_C(), 0);
            }
        }
        float f2;
        float f3;
        float f31;
        float f30;
        f3 = IV(float, 0x108) / VV(float, 0x8);
        f2 = f3 * f3;
        f30 = f3 * f2;
        f31 = VV(float, 0x4) * f30;
        OBJ_RotateLocalX_C(m_obj, f31 - IV(float, 0x104));
        IV(float, 0x104) = f31;
        vector v2c;
        vector v20;
        vector v8;
        OBJ_PosGet_C((OBJ*)IV(void*, 0x38), &v20);
        v2c = v20;
        v2c.z = IV(float, 0x10c) * f30 + v2c.z;
        OBJ_HorizonGet_C(m_obj, &v8);
        vector v14(v8.x * 0.03f, v8.y * 0.03f, v8.z * 0.03f);
        v2c = v2c + v14;
        OBJ_PosSet_C(m_obj, &v2c);
    }
    if (((RS2_FenceUP_libs*)SCR_go_GetNativeObject((SCR*)IV(void*, 0x11c)))->FenceUP_ComputeVFall() != 0) {
        if (IV(long, 0x114) != 0) {
            IV(float, 0x1b0) = VV(float, 0x10);
            VV(long, 0x0) = 0;
            SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_B0);
        }
    }
    return 2;
}

// NONMATCHING: 100% by score; one conditional branch has the opposite sense (bne vs beq)
long RS2_Fence::_Fence_FallF() {
    if (IV(long, 0x114) == 0) {
        float dt = TIME_GetDT_C();
        IV(float, 0x108) = IV(float, 0x108) + dt;
        if (IV(float, 0x108) >= VV(float, 0x8)) {
        } else {
            IV(float, 0x108) = VV(float, 0x8);
            IV(long, 0x114) = 1;
            OBJ* o = m_obj;
            MDF* mdf = (MDF*)OBJ_MDFGet_C(o, 0x16, 0);
            if (mdf != 0) {
                SND_Play_C((SNK*)mdf, IV(long, 0x50), (OBJ*)SCR_ObjMe_C(), 0);
            }
        }
        float f2;
        float f3;
        float f31;
        float f30;
        f3 = IV(float, 0x108) / VV(float, 0x8);
        f2 = f3 * f3;
        f30 = f3 * f2;
        f31 = VV(float, 0x4) * f30;
        OBJ_RotateLocalX_C(m_obj, f31 - IV(float, 0x104));
        IV(float, 0x104) = f31;
        vector v14;
        vector v8;
        OBJ_PosGet_C((OBJ*)IV(void*, 0x38), &v8);
        v14 = v8;
        v14.z = v14.z - IV(float, 0x10c) * f30;
        OBJ_PosSet_C(m_obj, &v14);
    }
    if (((RS2_FenceUP_libs*)SCR_go_GetNativeObject((SCR*)IV(void*, 0x11c)))->FenceUP_ComputeFFall() != 0) {
        IV(float, 0x1b0) = VV(float, 0x10);
        VV(long, 0x0) = 0;
        SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_B0);
    }
    return 2;
}

// NONMATCHING: 68.9% float compare/constant hoisting and vector temporaries differ
long RS2_Fence::_Fence_Shake() {
    float dt = TIME_GetDT_C();
    IV(float, 0x1ac) = IV(float, 0x1ac) - dt;
    if (IV(float, 0x1ac) > 0.0f) {
        if (IV(long, 0x18) == 0) {
            vector v80;
            v80.x = 0.0f;
            v80.y = 0.0f;
            v80.z = IV(float, 0x110) * 0.5f;
            vector v8c;
            OBJ_PosGet_C((OBJ*)IV(void*, 0x34), &v8c);
            vector v98 = v8c - v80;
            OBJ_PosSet_C(m_obj, &v98);
        } else {
            vector va4;
            OBJ_PosGet_C((OBJ*)IV(void*, 0x38), &va4);
            OBJ_PosSet_C(m_obj, &va4);
        }
        SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_B4);
    } else {
        float rnd = MTH_FloatRand_C(-0.03f, 0.03f);
        float f3 = 1.8f - IV(float, 0x1ac);
        float a = (f3 + rnd) / 0.14f;
        float ang = MTH_FloatModulo_C(6.2831855f * a, 6.2831855f);
        float c = MTH_FloatCos_C(ang);
        float q = IV(float, 0x1ac) / 1.8f;
        float t = q * c;
        t = q * t;
        float f31 = 0.05f * t;
        if (IV(long, 0x18) == 0) {
            vector v8;
            OBJ_SightGet_C(m_obj, &v8);
            vector v2c;
            vector v20;
            v20.x = 0.0f;
            v20.y = 0.0f;
            v20.z = IV(float, 0x110) * 0.5f;
            OBJ_PosGet_C((OBJ*)IV(void*, 0x34), &v2c);
            vector v14 = v8 * f31;
            vector v38 = v2c - v20;
            vector v44 = v38 + v14;
            OBJ_PosSet_C(m_obj, &v44);
        } else {
            vector v74;
            vector v68;
            vector v50;
            OBJ_SightGet_C(m_obj, &v50);
            OBJ_PosGet_C((OBJ*)IV(void*, 0x38), &v68);
            vector v5c = v50 * f31;
            v74 = v68 + v5c;
            OBJ_PosSet_C(m_obj, &v74);
        }
    }
    Fence_UpdateTargetting();
    return 2;
}

// NONMATCHING: 96.8% stack slots of vector temporaries and one compare branch sense differ
long RS2_Fence::_Fence_FadeF() {
    if (ACT_CurFinished_C((ACT*)IV(void*, 0x28)) != 0) {
        float dt = TIME_GetDT_C();
        IV(float, 0x1b0) = IV(float, 0x1b0) - dt;
        if (IV(float, 0x1b0) > 0.0f) {
            vector v20;
            OBJ_PosGet_C((OBJ*)IV(void*, 0x38), &v20);
            vector v8(0.0f, 0.0f, 1.6f);
            vector v14 = v8 * (1.0f - IV(float, 0x1b0) / VV(float, 0x10));
            vector v2c = v20 - v14;
            OBJ_PosSet_C((OBJ*)IV(void*, 0x24), &v2c);
        } else {
            OBJ_ControlRenderSet_C((OBJ*)IV(void*, 0x24), 0);
            SCR_TrackCurStop_C();
        }
    } else {
        if (IV(float, 0x1b0) > VV(float, 0x10)) {
            float dt2 = TIME_GetDT_C();
            IV(float, 0x1b0) = IV(float, 0x1b0) - dt2;
            if (IV(float, 0x1b0) <= VV(float, 0x10)) {
            } else {
                MDF* mdf = (MDF*)OBJ_MDFGet_C(m_obj, 0x16, 0);
                if (mdf != 0) {
                    SND_Play_C((SNK*)mdf, IV(long, 0x50), (OBJ*)SCR_ObjMe_C(), 0);
                }
            }
        }
    }
    return 2;
}

long RS2_Fence::_Fence_Loop() {
    Fence_UpdateTargetting();
    return 2;
}

// NONMATCHING: 99.8% only the float literal pool labels differ (@F_ names)
long RS2_Fence::_Fence_Fade() {
    long rgb;
    float dt = TIME_GetDT_C();
    IV(float, 0x1b0) = IV(float, 0x1b0) - dt;
    if (IV(float, 0x1b0) > 0.0f) {
        if (ELEM(0x12c) != -1 && ELEM(0x16c) != -1) {
            float f = 255.0f * (IV(float, 0x1b0) / VV(float, 0x10));
            rgb = (long)f;
            long t = (rgb << 16) + rgb; rgb = t + (rgb << 8);
            MATANIM_SetInt_C(ELEM(0x12c), 0, 1, rgb);
            MATANIM_SetInt_C(ELEM(0x12c), 0, 2, rgb >> 16);
            if (ELEM(0x16c) != -1) {
                MATANIM_SetInt_C(ELEM(0x16c), 0, 1, rgb);
                MATANIM_SetInt_C(ELEM(0x16c), 0, 2, rgb);
            }
        }
        ((RS2_FenceUP_libs*)SCR_go_GetNativeObject((SCR*)IV(void*, 0x11c)))->FenceUP_Fade(rgb);
    } else {
        VIS_DrawMaskSet_C((VIS*)OBJ_MDFGet_C(m_obj, 3, IV(long, 0x120)), 0, 1);
        ((RS2_FenceUP_libs*)SCR_go_GetNativeObject((SCR*)IV(void*, 0x11c)))->FenceUP_Hide();
        SCR_TrackCurStop_C();
    }
    return 2;
}

void RS2_Fence::Init(SCR* scr) {}

Quest_LIB* RS2_Fence::Cast_Quest_LIB() {}
Ingredient_LIB* RS2_Fence::Cast_Ingredient_LIB() {}
Message_LIB* RS2_Fence::Cast_Message_LIB() {}
CheckPoint_LIB* RS2_Fence::Cast_CheckPoint_LIB() {}
Damage_LIB* RS2_Fence::Cast_Damage_LIB() {
    return this;
}
