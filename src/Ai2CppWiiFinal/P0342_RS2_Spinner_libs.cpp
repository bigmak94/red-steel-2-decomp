#include "ai2cpp/interfaces.h"

struct ViD_tt_Stock_;
struct SNK;
struct MDF;

#define F(T, base, off) (*(T*)((char*)(base) + (off)))

long SCR_ObjMe_C();
void* LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);
float MTH_FloatBlend_C(float a, float b, float c);
void OBJ_ControlApplySet_C(OBJ* o, long v);
void OBJ_ControlRenderSet_C(OBJ* o, long v);
long OBJ_IsApply_C(OBJ* o);
long OBJ_IsRender_C(OBJ* o);
MDF* OBJ_MDFGet_C(OBJ* o, long a, long b);
void MDF_ControlApplySet_C(MDF* m, long v);
long MDF_IsApply_C(MDF* m);
long SND_Play_C(SNK* s, long a, OBJ* o, long b);
void SND_InstanceParamSet_C(long h, long a, float f);
void OBJ_RotateLocalX_C(OBJ* o, float a);
void OBJ_RotateLocalY_C(OBJ* o, float a);
void OBJ_RotateLocalZ_C(OBJ* o, float a);

struct ObjFromHandle : object {
    ObjFromHandle(long h) { m_handle = (void*)h; }
};
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }

#pragma push
#pragma warning off (10184)
class RS2_Spinner_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0xC
    void* m_initVars;   // 0x10
    void* m_staticVars;   // 0x14
    char m_pad18[0x10];   // 0x18..0x27
    RS2_Spinner_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Spinner_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    void Spinner_Activate(long);
    long Spinner_Base_Init(SCR*);
    static void Spinner_Base_StaticInit();
    long Spinner_Callbacks_Init(SCR*);
    static void Spinner_Callbacks_StaticInit();
    long Spinner_Checkpoints_Init(SCR*);
    static void Spinner_Checkpoints_StaticInit();
    void Spinner_ComputeSoundParam(float);
    float Spinner_ComputeSpeedX(float, long);
    float Spinner_ComputeSpeedY(float, long);
    float Spinner_ComputeSpeedZ(float, long);
    long Spinner_FirstInit(ViD_tt_Stock_&);
    long Spinner_InitCallback_Init(SCR*);
    static void Spinner_InitCallback_StaticInit();
    long Spinner_LastInit(ViD_tt_Stock_&);
    void Spinner_Rotate(long, float, long);
    void Spinner_SetRotationX(float, float, float);
    void Spinner_SetRotationY(float, float, float);
    void Spinner_SetRotationZ(float, float, float);
    long TExec_Spinner_Activate(ViD_tt_Stock_&);
    long TExec_Spinner_RotationChangeOrder(ViD_tt_Stock_&);
    long TExec_Spinner_SetRotationX(ViD_tt_Stock_&);
    long TExec_Spinner_SetRotationY(ViD_tt_Stock_&);
    long TExec_Spinner_SetRotationZ(ViD_tt_Stock_&);
    static long TRIGGER_Spinner_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_Spinner_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Spinner_Activate(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Spinner_RotationChangeOrder(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Spinner_SetRotationX(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Spinner_SetRotationY(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Spinner_SetRotationZ(void*, ViD_tt_Stock_&);
};
#pragma pop

// ---- Spinner_ComputeSoundParam ----
void RS2_Spinner_libs::Spinner_ComputeSoundParam(float v) {
    SCR2CPP_Context ctx(m_scr);
    if (F(long, m_initVars, 0x34) != 0) {
        if (1.0f == v) {
            F(float, m_vars, 0x1c) = F(float, m_initVars, 0x30);
            SND_InstanceParamSet_C(F(long, m_initVars, 0x38), 0x6e, F(float, m_vars, 0x1c));
        } else {
            float b = MTH_FloatBlend_C(F(float, m_vars, 0x1c), F(float, m_initVars, 0x30), v);
            SND_InstanceParamSet_C(F(long, m_initVars, 0x38), 0x6e, b);
        }
    }
}

// ---- Spinner_ComputeSpeedX / Y / Z ----
float RS2_Spinner_libs::Spinner_ComputeSpeedX(float v, long flag) {
    SCR2CPP_Context ctx(m_scr);
    F(float, m_initVars, 0x54) += v;
    if (F(float, m_initVars, 0x54) >= F(float, m_initVars, 0x48)) {
        if (flag != 0) Spinner_ComputeSoundParam(1.0f);
        F(float, m_vars, 0x4) = F(float, m_initVars, 0x3c);
        F(long, m_vars, 0x20) = 1;
        float rv = F(float, m_vars, 0x4);
        return rv;
    }
    if (flag != 0) Spinner_ComputeSoundParam(F(float, m_initVars, 0x54) / F(float, m_initVars, 0x48));
    float rv2 = MTH_FloatBlend_C(F(float, m_vars, 0x4), F(float, m_initVars, 0x3c), F(float, m_initVars, 0x54) / F(float, m_initVars, 0x48));
    return rv2;
}

float RS2_Spinner_libs::Spinner_ComputeSpeedY(float v, long flag) {
    SCR2CPP_Context ctx(m_scr);
    F(float, m_initVars, 0x58) += v;
    if (F(float, m_initVars, 0x58) >= F(float, m_initVars, 0x4c)) {
        if (flag != 0) Spinner_ComputeSoundParam(1.0f);
        F(float, m_vars, 0x8) = F(float, m_initVars, 0x40);
        F(long, m_vars, 0x24) = 1;
        float rv = F(float, m_vars, 0x8);
        return rv;
    }
    if (flag != 0) Spinner_ComputeSoundParam(F(float, m_initVars, 0x58) / F(float, m_initVars, 0x4c));
    float rv2 = MTH_FloatBlend_C(F(float, m_vars, 0x8), F(float, m_initVars, 0x40), F(float, m_initVars, 0x58) / F(float, m_initVars, 0x4c));
    return rv2;
}

float RS2_Spinner_libs::Spinner_ComputeSpeedZ(float v, long flag) {
    SCR2CPP_Context ctx(m_scr);
    F(float, m_initVars, 0x5c) += v;
    if (F(float, m_initVars, 0x5c) >= F(float, m_initVars, 0x50)) {
        if (flag != 0) Spinner_ComputeSoundParam(1.0f);
        F(float, m_vars, 0xc) = F(float, m_initVars, 0x44);
        F(long, m_vars, 0x28) = 1;
        float rv = F(float, m_vars, 0xc);
        return rv;
    }
    if (flag != 0) Spinner_ComputeSoundParam(F(float, m_initVars, 0x5c) / F(float, m_initVars, 0x50));
    float rv2 = MTH_FloatBlend_C(F(float, m_vars, 0xc), F(float, m_initVars, 0x44), F(float, m_initVars, 0x5c) / F(float, m_initVars, 0x50));
    return rv2;
}

// ---- Spinner_Rotate ----
void RS2_Spinner_libs::Spinner_Rotate(long axis, float v, long flag) {
    SCR2CPP_Context ctx(m_scr);
    switch (axis) {
    case 1:
        if (F(long, m_vars, 0x20) == 0) {
            OBJ* o = m_obj;
            float s = Spinner_ComputeSpeedX(v, flag);
            OBJ_RotateLocalX_C(o, 6.2831853f * (v * s));
        } else {
            OBJ_RotateLocalX_C(m_obj, 6.2831853f * (F(float, m_vars, 0x4) * v));
        }
        break;
    case 2:
        if (F(long, m_vars, 0x24) == 0) {
            OBJ* o = m_obj;
            float s = Spinner_ComputeSpeedY(v, flag);
            OBJ_RotateLocalY_C(o, 6.2831853f * (v * s));
        } else {
            OBJ_RotateLocalY_C(m_obj, 6.2831853f * (F(float, m_vars, 0x8) * v));
        }
        break;
    case 3:
        if (F(long, m_vars, 0x28) == 0) {
            OBJ* o = m_obj;
            float s = Spinner_ComputeSpeedZ(v, flag);
            OBJ_RotateLocalZ_C(o, 6.2831853f * (v * s));
        } else {
            OBJ_RotateLocalZ_C(m_obj, 6.2831853f * (F(float, m_vars, 0xc) * v));
        }
        break;
    }
}

// ---- Spinner_SetRotationX / Y / Z ----
void RS2_Spinner_libs::Spinner_SetRotationX(float a, float b, float c) {
    SCR2CPP_Context ctx(m_scr);
    F(float, m_initVars, 0x30) = c;
    if (0.0f == b) {
        F(float, m_vars, 0x4) = a;
        Spinner_ComputeSoundParam(1.0f);
    } else {
        F(long, m_vars, 0x20) = 0;
        F(float, m_initVars, 0x3c) = a;
        F(float, m_initVars, 0x48) = b;
        F(float, m_initVars, 0x54) = 0.0f;
    }
}

void RS2_Spinner_libs::Spinner_SetRotationY(float a, float b, float c) {
    SCR2CPP_Context ctx(m_scr);
    F(float, m_initVars, 0x30) = c;
    if (0.0f == b) {
        F(float, m_vars, 0x8) = a;
        Spinner_ComputeSoundParam(1.0f);
    } else {
        F(long, m_vars, 0x24) = 0;
        F(float, m_initVars, 0x40) = a;
        F(float, m_initVars, 0x4c) = b;
        F(float, m_initVars, 0x58) = 0.0f;
    }
}

void RS2_Spinner_libs::Spinner_SetRotationZ(float a, float b, float c) {
    SCR2CPP_Context ctx(m_scr);
    F(float, m_initVars, 0x30) = c;
    if (0.0f == b) {
        F(float, m_vars, 0xc) = a;
        Spinner_ComputeSoundParam(1.0f);
    } else {
        F(long, m_vars, 0x28) = 0;
        F(float, m_initVars, 0x44) = a;
        F(float, m_initVars, 0x50) = b;
        F(float, m_initVars, 0x5c) = 0.0f;
    }
}

// ---- Spinner_Activate ----
void RS2_Spinner_libs::Spinner_Activate(long v) {
    SCR2CPP_Context ctx(m_scr);
    F(long, m_vars, 0x0) = v;
}

// ---- StaticInit helpers (empty, kept in address order) ----
#pragma dont_inline on
void RS2_Spinner_libs::Spinner_Base_StaticInit() {}

long RS2_Spinner_libs::Spinner_Base_Init(SCR* scr) {
    return 0;
}
#pragma dont_inline off

// ---- TExec / TRIGGER ----
long RS2_Spinner_libs::TExec_Spinner_SetRotationX(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    Spinner_SetRotationX(F(float, &stk, 0x14), F(float, &stk, 0x18), F(float, &stk, 0x1c));
    return 0;
}

long RS2_Spinner_libs::TExec_Spinner_SetRotationY(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    Spinner_SetRotationY(F(float, &stk, 0x14), F(float, &stk, 0x18), F(float, &stk, 0x1c));
    return 0;
}

long RS2_Spinner_libs::TExec_Spinner_SetRotationZ(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    Spinner_SetRotationZ(F(float, &stk, 0x14), F(float, &stk, 0x18), F(float, &stk, 0x1c));
    return 0;
}

long RS2_Spinner_libs::TExec_Spinner_RotationChangeOrder(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    F(long, m_vars, 0x10) = F(long, &stk, 0x0);
    F(long, m_vars, 0x14) = F(long, &stk, 0x4);
    F(long, m_vars, 0x18) = F(long, &stk, 0x8);
    return 0;
}

long RS2_Spinner_libs::TExec_Spinner_Activate(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    Spinner_Activate(F(long, &stk, 0x0));
    return 0;
}

long RS2_Spinner_libs::TRIGGER_TExec_Spinner_SetRotationX(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Spinner_libs*)self)->TExec_Spinner_SetRotationX(stk);
}

long RS2_Spinner_libs::TRIGGER_TExec_Spinner_SetRotationY(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Spinner_libs*)self)->TExec_Spinner_SetRotationY(stk);
}

long RS2_Spinner_libs::TRIGGER_TExec_Spinner_SetRotationZ(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Spinner_libs*)self)->TExec_Spinner_SetRotationZ(stk);
}

long RS2_Spinner_libs::TRIGGER_TExec_Spinner_RotationChangeOrder(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Spinner_libs*)self)->TExec_Spinner_RotationChangeOrder(stk);
}

long RS2_Spinner_libs::TRIGGER_TExec_Spinner_Activate(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Spinner_libs*)self)->TExec_Spinner_Activate(stk);
}

// ---- Callbacks / InitCallback / Checkpoints helpers ----
#pragma dont_inline on
void RS2_Spinner_libs::Spinner_Callbacks_StaticInit() {}

long RS2_Spinner_libs::Spinner_Callbacks_Init(SCR* scr) {
    return 0;
}
#pragma dont_inline off

// ---- FirstInit / LastInit ----
long RS2_Spinner_libs::Spinner_FirstInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    ((CheckPoint_LIB*)this)->Actor_UpdateDataFromLastCheckpoint(ObjMe());
    return 0;
}

long RS2_Spinner_libs::Spinner_LastInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    F(long, m_initVars, 0x34) = (long)OBJ_MDFGet_C(m_obj, 0x16, 0);
    if (F(long, m_initVars, 0x34) != 0) {
        F(long, m_initVars, 0x38) = SND_Play_C((SNK*)F(long, m_initVars, 0x34), 1, (OBJ*)SCR_ObjMe_C(), 0);
        SND_InstanceParamSet_C(F(long, m_initVars, 0x38), 0x6e, F(float, m_vars, 0x1c));
    }
    return 0;
}

long RS2_Spinner_libs::TRIGGER_Spinner_FirstInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Spinner_libs*)self)->Spinner_FirstInit(stk);
}

long RS2_Spinner_libs::TRIGGER_Spinner_LastInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Spinner_libs*)self)->Spinner_LastInit(stk);
}

// ---- InitCallback / Actor_CheckpointExchange / Persistancy / Checkpoints ----
#pragma dont_inline on
void RS2_Spinner_libs::Spinner_InitCallback_StaticInit() {}

long RS2_Spinner_libs::Spinner_InitCallback_Init(SCR* scr) {
    return 0;
}
#pragma dont_inline off

void RS2_Spinner_libs::Actor_CheckpointExchange(long* data, long mode) {
    SCR2CPP_Context ctx(m_scr);
    if (mode != 0) {
        OBJ_ControlApplySet_C(m_obj, (data[0] & 0x80000000) != 0);
        OBJ_ControlRenderSet_C(m_obj, (data[0] & 0x40000000) != 0);
        MDF* m;
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 0);
        if (m != 0) MDF_ControlApplySet_C(m, (data[0] & 0x20000000) != 0);
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 1);
        if (m != 0) MDF_ControlApplySet_C(m, (data[0] & 0x10000000) != 0);
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 2);
        if (m != 0) MDF_ControlApplySet_C(m, (data[0] & 0x08000000) != 0);
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0);
        if (m != 0) MDF_ControlApplySet_C(m, (data[0] & 0x04000000) != 0);
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1);
        if (m != 0) MDF_ControlApplySet_C(m, (data[0] & 0x02000000) != 0);
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2);
        if (m != 0) MDF_ControlApplySet_C(m, (data[0] & 0x01000000) != 0);
        F(long, m_vars, 0) = (unsigned long)data[1] >> 31;
    } else {
        if (OBJ_IsApply_C(m_obj) != 0) data[0] |= 0x80000000;
        if (OBJ_IsRender_C(m_obj) != 0) data[0] |= 0x40000000;
        MDF* m;
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 0);
        if (m != 0) {
            if (MDF_IsApply_C(m) != 0) data[0] |= 0x20000000;
        }
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 1);
        if (m != 0) {
            if (MDF_IsApply_C(m) != 0) data[0] |= 0x10000000;
        }
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 2);
        if (m != 0) {
            if (MDF_IsApply_C(m) != 0) data[0] |= 0x08000000;
        }
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0);
        if (m != 0) {
            if (MDF_IsApply_C(m) != 0) data[0] |= 0x04000000;
        }
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1);
        if (m != 0) {
            if (MDF_IsApply_C(m) != 0) data[0] |= 0x02000000;
        }
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2);
        if (m != 0) {
            if (MDF_IsApply_C(m) != 0) data[0] |= 0x01000000;
        }
        data[1] |= (F(long, m_vars, 0) & 1) << 31;
    }
}

long RS2_Spinner_libs::Actor_CheckpointPersistancy() {
    SCR2CPP_Context ctx(m_scr);
    long r = F(long, m_initVars, 0x2c);
    return r;
}

#pragma dont_inline on
void RS2_Spinner_libs::Spinner_Checkpoints_StaticInit() {}

long RS2_Spinner_libs::Spinner_Checkpoints_Init(SCR* scr) {
    return 0;
}
#pragma dont_inline off

// ---- ctor / dtor / StaticInit ----
RS2_Spinner_libs::RS2_Spinner_libs(SCR* scr) {
    CheckPoint_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

RS2_Spinner_libs::~RS2_Spinner_libs() {}

void RS2_Spinner_libs::StaticInit() {
    Spinner_Base_StaticInit();
    Spinner_Callbacks_StaticInit();
    Spinner_InitCallback_StaticInit();
    Spinner_Checkpoints_StaticInit();
}
