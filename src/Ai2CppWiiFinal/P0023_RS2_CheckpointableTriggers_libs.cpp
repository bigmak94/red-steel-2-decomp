#include "ai2cpp/interfaces.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

struct ViD_tt_Stock_;

OBJ* SCR_ObjMe_C();
long OBJ_IsApply_C(OBJ* obj);
long OBJ_IsRender_C(OBJ* obj);
void OBJ_ControlApplySet_C(OBJ* obj, long v);
void OBJ_ControlRenderSet_C(OBJ* obj, long v);
long SCR_IsValidTrigger_C(SCR_tt_Trigger_* trig);
void SCR_CallTrigger_C(SCR_tt_Trigger_* trig);

class RS2_CheckpointableTriggers_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_vars;        // 0xC
    void* m_initVars;    // 0x10
    void* m_staticVars;  // 0x14
    void* m_funcs;       // 0x18
    RS2_CheckpointableTriggers_libs(SCR* scr);
    virtual ~RS2_CheckpointableTriggers_libs();
    virtual long Actor_CheckpointPersistancy();
    virtual void Actor_CheckpointExchange(long* data, long mode);
    void CheckpointableTrigger_Reinit();
    long TExec_CallTrigger(ViD_tt_Stock_& stk);
    long CheckpointableTrigger_FirstInit(ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_CallTrigger(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_CheckpointableTrigger_FirstInit(void* self, ViD_tt_Stock_& stk);
    static void CheckpointableTriggers_Functions_StaticInit();
    void* CheckpointableTriggers_Functions_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

long RS2_CheckpointableTriggers_libs::Actor_CheckpointPersistancy() {
    SCR2CPP_Context ctx(m_scr);
    long v = FLD(long, m_initVars, 0x8c4);
    return v;
}

// NONMATCHING: 92.7% vcall loads the vptr before the this-register move (register allocation)
void RS2_CheckpointableTriggers_libs::CheckpointableTrigger_Reinit() {
    SCR2CPP_Context ctx(m_scr);
    if (OBJ_IsApply_C(m_obj)) {
        long bit = 1;
        long off = 0;
        for (long i = 0; i < 10; i++) {
            if (SCR_IsValidTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + off))) {
                if (FLD(long, m_initVars, 0x8c0) & (bit << i)) {
                    SCR_CallTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + off));
                }
            }
            off += 0xe0;
        }
    }
}

long RS2_CheckpointableTriggers_libs::TExec_CallTrigger(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (SCR_IsValidTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + *(long*)&stk * 0xe0))) {
        SCR_CallTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + *(long*)&stk * 0xe0));
        FLD(long, m_initVars, 0x8c0) |= 1 << *(long*)&stk;
    }
    return 0;
}

void RS2_CheckpointableTriggers_libs::Actor_CheckpointExchange(long* data, long mode) {
    SCR2CPP_Context ctx(m_scr);
    if (mode != 0) {
        OBJ_ControlApplySet_C(m_obj, (data[0] & 0x80000000) != 0);
        OBJ_ControlRenderSet_C(m_obj, (data[0] & 0x40000000) != 0);
        FLD(long, m_initVars, 0x8c0) = data[1];
        CheckpointableTrigger_Reinit();
    } else {
        if (OBJ_IsApply_C(m_obj)) {
            data[0] |= 0x80000000;
        }
        if (OBJ_IsRender_C(m_obj)) {
            data[0] |= 0x40000000;
        }
        data[1] = FLD(long, m_initVars, 0x8c0);
    }
}

// NONMATCHING: 90.5% virtual call target/handle address scheduling differs (vtable load order)
long RS2_CheckpointableTriggers_libs::CheckpointableTrigger_FirstInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    void* h = SCR_ObjMe_C();
    object* ph = (object*)&h;
    void* cp = (void*)this;
    if (this) {
        cp = FLD(void*, this, 0x8);
    }
    typedef void (*Fn)(void*, object*);
    ((Fn)((void**)*(void**)((char*)cp + 4))[6])(cp, ph);
    return 0;
}

long RS2_CheckpointableTriggers_libs::TRIGGER_TExec_CallTrigger(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_CheckpointableTriggers_libs*)self)->TExec_CallTrigger(stk);
}

long RS2_CheckpointableTriggers_libs::TRIGGER_CheckpointableTrigger_FirstInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_CheckpointableTriggers_libs*)self)->CheckpointableTrigger_FirstInit(stk);
}

RS2_CheckpointableTriggers_libs::RS2_CheckpointableTriggers_libs(SCR* scr) {
    CheckPoint_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_funcs = CheckpointableTriggers_Functions_Init(scr);
}

RS2_CheckpointableTriggers_libs::~RS2_CheckpointableTriggers_libs() {}

void RS2_CheckpointableTriggers_libs::StaticInit() {
    CheckpointableTriggers_Functions_StaticInit();
}

void RS2_CheckpointableTriggers_libs::Init(SCR* scr) {
    m_funcs = CheckpointableTriggers_Functions_Init(scr);
}

void RS2_CheckpointableTriggers_libs::CheckpointableTriggers_Functions_StaticInit() {}

void* RS2_CheckpointableTriggers_libs::CheckpointableTriggers_Functions_Init(SCR* scr) {
    return 0;
}
