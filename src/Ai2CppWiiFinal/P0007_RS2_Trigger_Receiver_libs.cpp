#include "ai2cpp/interfaces.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

struct ViD_tt_Stock_;

OBJ* SCR_ObjMe_C();
struct MDF;
MDF* OBJ_MDFGet_C(OBJ* obj, long a, long b);
void OBJ_ControlApplySet_C(OBJ* obj, long v);
void OBJ_ControlRenderSet_C(OBJ* obj, long v);
long OBJ_IsApply_C(OBJ* obj);
long OBJ_IsRender_C(OBJ* obj);
void MDF_ControlApplySet_C(MDF* mdf, long v);
long MDF_IsApply_C(MDF* mdf);

struct RS2_Trigger_Base_pad24 { char m_pad[0x24]; };

class RS2_Trigger_Base : public SCR2CPP_BaseModel, public virtual Damage_LIB, public RS2_Trigger_Base_pad24, public virtual Message_LIB {
public:
    RS2_Trigger_Base(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
};

class RS2_Trigger_Receiver_libs : public RS2_Trigger_Base, public virtual CheckPoint_LIB {
public:
    RS2_Trigger_Receiver_libs(SCR* scr);
    virtual ~RS2_Trigger_Receiver_libs();
    static void StaticInit();
    void Init(SCR* scr);
    static void Trigger_Receiver_CB_StaticInit();
    void* Trigger_Receiver_CB_Init(SCR* scr);
    static void Trigger_Receiver_Checkpoints_StaticInit();
    void* Trigger_Receiver_Checkpoints_Init(SCR* scr);
    static void Trigger_Receiver_InitCallback_StaticInit();
    void* Trigger_Receiver_InitCallback_Init(SCR* scr);
    long Trigger_Receiver_Increase(ViD_tt_Stock_& stk);
    long Trigger_Receiver_Decrease(ViD_tt_Stock_& stk);
    long Trigger_Receiver_Reset(ViD_tt_Stock_& stk);
    long Trigger_Receiver_FirstInit(ViD_tt_Stock_& stk);
    static long TRIGGER_Trigger_Receiver_Increase(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_Trigger_Receiver_Decrease(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_Trigger_Receiver_Reset(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_Trigger_Receiver_FirstInit(void* self, ViD_tt_Stock_& stk);
    virtual void Actor_CheckpointExchange(long* data, long mode);
    virtual long Actor_CheckpointPersistancy();
};

// NONMATCHING: 99.6% RS2_Trigger_Base vbase slots at +0x2c/+0x34 instead of +0x8/+0x50 (base layout not reproduced)
RS2_Trigger_Receiver_libs::RS2_Trigger_Receiver_libs(SCR* scr) : RS2_Trigger_Base(scr) {
    CheckPoint_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    FLD(void*, this, 0x54) = SCR_go_GetVars(scr);
    FLD(void*, this, 0x58) = SCR_go_GetInitVars(scr);
    FLD(void*, this, 0x5c) = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

// NONMATCHING: 99.8% same base-layout offset difference as the constructor
RS2_Trigger_Receiver_libs::~RS2_Trigger_Receiver_libs() {}

void RS2_Trigger_Receiver_libs::StaticInit() {
    Trigger_Receiver_CB_StaticInit();
    Trigger_Receiver_Checkpoints_StaticInit();
    Trigger_Receiver_InitCallback_StaticInit();
}

void RS2_Trigger_Receiver_libs::Init(SCR* scr) {
    FLD(void*, this, 0x60) = Trigger_Receiver_CB_Init(scr);
    FLD(void*, this, 0x64) = Trigger_Receiver_Checkpoints_Init(scr);
    FLD(void*, this, 0x68) = Trigger_Receiver_InitCallback_Init(scr);
}

void RS2_Trigger_Receiver_libs::Trigger_Receiver_CB_StaticInit() {}

void* RS2_Trigger_Receiver_libs::Trigger_Receiver_CB_Init(SCR* scr) {
    return 0;
}

void RS2_Trigger_Receiver_libs::Trigger_Receiver_Checkpoints_StaticInit() {}

void* RS2_Trigger_Receiver_libs::Trigger_Receiver_Checkpoints_Init(SCR* scr) {
    return 0;
}

void RS2_Trigger_Receiver_libs::Trigger_Receiver_InitCallback_StaticInit() {}

void* RS2_Trigger_Receiver_libs::Trigger_Receiver_InitCallback_Init(SCR* scr) {
    return 0;
}

long RS2_Trigger_Receiver_libs::Trigger_Receiver_Increase(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, FLD(void*, this, 0x58), 0x4) != 0 && FLD(long, FLD(void*, this, 0x58), 0x8) != 0) {
        return 0;
    }
    FLD(long, FLD(void*, this, 0x54), 0x10) = FLD(long, FLD(void*, this, 0x54), 0x10) + 1;
    if (FLD(long, FLD(void*, this, 0x54), 0x14) == 0) {
        FLD(long, FLD(void*, this, 0x54), 0x14) = 1;
        FLD(float, FLD(void*, this, 0x54), 0x18) = FLD(float, FLD(void*, this, 0x54), 0xc);
    }
    return 1;
}

long RS2_Trigger_Receiver_libs::Trigger_Receiver_Decrease(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, FLD(void*, this, 0x54), 0x10) = FLD(long, FLD(void*, this, 0x54), 0x10) - 1;
    return 1;
}

long RS2_Trigger_Receiver_libs::Trigger_Receiver_Reset(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, FLD(void*, this, 0x54), 0x10) = 0;
    FLD(float, FLD(void*, this, 0x54), 0x18) = 0.0f;
    FLD(long, FLD(void*, this, 0x54), 0x14) = 0;
    FLD(long, FLD(void*, this, 0x58), 0x8) = 0;
    return 1;
}

long RS2_Trigger_Receiver_libs::TRIGGER_Trigger_Receiver_Increase(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Trigger_Receiver_libs*)self)->Trigger_Receiver_Increase(stk);
}

long RS2_Trigger_Receiver_libs::TRIGGER_Trigger_Receiver_Decrease(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Trigger_Receiver_libs*)self)->Trigger_Receiver_Decrease(stk);
}

long RS2_Trigger_Receiver_libs::TRIGGER_Trigger_Receiver_Reset(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Trigger_Receiver_libs*)self)->Trigger_Receiver_Reset(stk);
}

// NONMATCHING: 90.2% stack frame and virtual-call register scheduling differ; vtable slot 6 call emitted
long RS2_Trigger_Receiver_libs::Trigger_Receiver_FirstInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    void* h = SCR_ObjMe_C();
    void* cp = (void*)this;
    if (this) {
        cp = FLD(void*, this, 0x50);
    }
    typedef void (*Fn)(void*, object*);
    ((Fn)((void**)*(void**)((char*)cp + 4))[6])(cp, (object*)&h);
    return 0;
}

long RS2_Trigger_Receiver_libs::TRIGGER_Trigger_Receiver_FirstInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Trigger_Receiver_libs*)self)->Trigger_Receiver_FirstInit(stk);
}

// NONMATCHING: 72.8% original returns the m_initVars+0xa10 word (value return), but CheckPoint_LIB declares void
long RS2_Trigger_Receiver_libs::Actor_CheckpointPersistancy() {
    SCR2CPP_Context ctx(m_scr);
    return FLD(long, FLD(void*, this, 0x58), 0xa10);
}

// NONMATCHING: 99.6% operand order of two add instructions in the read loops
void RS2_Trigger_Receiver_libs::Actor_CheckpointExchange(long* data, long mode) {
    SCR2CPP_Context ctx(m_scr);
    if (mode) {
        OBJ_ControlApplySet_C(m_obj, (data[0] & 0x80000000) != 0);
        OBJ_ControlRenderSet_C(m_obj, (data[0] & 0x40000000) != 0);
        MDF* mdf = (MDF*)OBJ_MDFGet_C(SCR_ObjMe_C(), 0x14, 0);
        if (mdf) MDF_ControlApplySet_C(mdf, (data[0] & 0x20000000) != 0);
        mdf = (MDF*)OBJ_MDFGet_C(SCR_ObjMe_C(), 0x14, 1);
        if (mdf) MDF_ControlApplySet_C(mdf, (data[0] & 0x10000000) != 0);
        mdf = (MDF*)OBJ_MDFGet_C(SCR_ObjMe_C(), 0x14, 2);
        if (mdf) MDF_ControlApplySet_C(mdf, (data[0] & 0x08000000) != 0);
        mdf = (MDF*)OBJ_MDFGet_C(SCR_ObjMe_C(), 0, 0);
        if (mdf) MDF_ControlApplySet_C(mdf, (data[0] & 0x04000000) != 0);
        mdf = (MDF*)OBJ_MDFGet_C(SCR_ObjMe_C(), 0, 1);
        if (mdf) MDF_ControlApplySet_C(mdf, (data[0] & 0x02000000) != 0);
        mdf = (MDF*)OBJ_MDFGet_C(SCR_ObjMe_C(), 0, 2);
        if (mdf) MDF_ControlApplySet_C(mdf, (data[0] & 0x01000000) != 0);
        FLD(float, FLD(void*, this, 0x54), 0x18) = (float)(unsigned long)(((unsigned long)data[0] << 8) >> 16);
        for (long i = 0; i < 10; i++) {
            FLD(long, (char*)FLD(void*, this, 0x58) + i * 4, 0x9a4) = (data[1] >> (31 - i)) & 1;
        }
        for (long i = 0; i < 10; i++) {
            FLD(long, (char*)FLD(void*, this, 0x58) + i * 4, 0x9cc) = (data[1] >> (21 - i)) & 1;
        }
        FLD(long, FLD(void*, this, 0x54), 0x10) = (unsigned long)data[1] >> 25;
        FLD(long, FLD(void*, this, 0x54), 0x14) = (data[1] >> 24) & 1;
    } else {
        if (OBJ_IsApply_C(m_obj)) data[0] |= 0x80000000;
        if (OBJ_IsRender_C(m_obj)) data[0] |= 0x40000000;
        MDF* mdf = (MDF*)OBJ_MDFGet_C(SCR_ObjMe_C(), 0x14, 0);
        if (mdf && MDF_IsApply_C(mdf)) data[0] |= 0x20000000;
        mdf = (MDF*)OBJ_MDFGet_C(SCR_ObjMe_C(), 0x14, 1);
        if (mdf && MDF_IsApply_C(mdf)) data[0] |= 0x10000000;
        mdf = (MDF*)OBJ_MDFGet_C(SCR_ObjMe_C(), 0x14, 2);
        if (mdf && MDF_IsApply_C(mdf)) data[0] |= 0x08000000;
        mdf = (MDF*)OBJ_MDFGet_C(SCR_ObjMe_C(), 0, 0);
        if (mdf && MDF_IsApply_C(mdf)) data[0] |= 0x04000000;
        mdf = (MDF*)OBJ_MDFGet_C(SCR_ObjMe_C(), 0, 1);
        if (mdf && MDF_IsApply_C(mdf)) data[0] |= 0x02000000;
        mdf = (MDF*)OBJ_MDFGet_C(SCR_ObjMe_C(), 0, 2);
        if (mdf && MDF_IsApply_C(mdf)) data[0] |= 0x01000000;
        data[0] = data[0] | ((((long)FLD(float, FLD(void*, this, 0x54), 0x18)) & 0xFFFF) << 8);
        for (long i = 0; i < 10; i++) {
            data[1] |= (FLD(long, (i * 4) + (char*)FLD(void*, this, 0x58), 0x9a4) & 1) << (31 - i);
        }
        for (long i = 0; i < 10; i++) {
            data[1] |= (FLD(long, (i * 4) + (char*)FLD(void*, this, 0x58), 0x9cc) & 1) << (21 - i);
        }
        data[1] |= (FLD(long, FLD(void*, this, 0x54), 0x10) & 0x7f) << 25;
        data[1] |= (FLD(long, FLD(void*, this, 0x54), 0x14) & 1) << 24;
    }
}
