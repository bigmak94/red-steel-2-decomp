#include "ai2cpp/interfaces.h"

struct FightShootPoint_Vars_ {
    float m_f0;        // 0x0
    void* m_owner;     // 0x4
    float m_maxDist;   // 0x8
    long m_orient;     // 0xC
};

class FightShootPoint_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    long m_FightShootPoint_Base_Init_14;   // 0x14
    long m_FightShootPoint_Public_Init_18;   // 0x18
    // own part ends at 0x1C (virtual Root starts there in a standalone object)
    FightShootPoint_libs(SCR* scr);
    virtual ~FightShootPoint_libs();
    void FightShootPoint_InitLocal();
    long FightShootPoint_IsAvailable();
    object FightShootPoint_GetOwner();
    long FightShootPoint_Lock(object o);
    void FightShootPoint_Release();
    float FightShootPoint_GedMaxDistFromShootPoint();
    long FightShootPoint_CheckOrientToChoose();
    static void FightShootPoint_Base_StaticInit();
    long FightShootPoint_Base_Init(SCR* scr);
    static void FightShootPoint_Public_StaticInit();
    long FightShootPoint_Public_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

void SCR_TrackStop_C(long a);

void FightShootPoint_libs::FightShootPoint_InitLocal() {
    SCR2CPP_Context ctx(m_scr);
    ((FightShootPoint_Vars_*)m_vars)->m_f0 = 1.0f;
    SCR_TrackStop_C(0);
}

long FightShootPoint_libs::FightShootPoint_IsAvailable() {
    SCR2CPP_Context ctx(m_scr);
    return ((FightShootPoint_Vars_*)m_vars)->m_owner == 0;
}

object FightShootPoint_libs::FightShootPoint_GetOwner() {
    SCR2CPP_Context ctx(m_scr);
    return *(object*)&((FightShootPoint_Vars_*)m_vars)->m_owner;
}

// NONMATCHING: 91% target reloads the object handle from the arg (lwz r0,0(r31)) for the store; ours keeps it in r3
long FightShootPoint_libs::FightShootPoint_Lock(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (o.m_handle != 0) {
        FightShootPoint_Vars_* v = (FightShootPoint_Vars_*)m_vars;
        if (v->m_owner != 0) {
            return 0;
        }
        v->m_owner = o.m_handle;
        return 1;
    }
    return 0;
}

void FightShootPoint_libs::FightShootPoint_Release() {
    SCR2CPP_Context ctx(m_scr);
    ((FightShootPoint_Vars_*)m_vars)->m_owner = 0;
}

float FightShootPoint_libs::FightShootPoint_GedMaxDistFromShootPoint() {
    SCR2CPP_Context ctx(m_scr);
    return ((FightShootPoint_Vars_*)m_vars)->m_maxDist;
}

long FightShootPoint_libs::FightShootPoint_CheckOrientToChoose() {
    SCR2CPP_Context ctx(m_scr);
    return ((FightShootPoint_Vars_*)m_vars)->m_orient;
}

FightShootPoint_libs::FightShootPoint_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_FightShootPoint_Base_Init_14 = FightShootPoint_Base_Init(scr);
    m_FightShootPoint_Public_Init_18 = FightShootPoint_Public_Init(scr);
}

FightShootPoint_libs::~FightShootPoint_libs() {}

void FightShootPoint_libs::StaticInit() {
    FightShootPoint_Base_StaticInit();
    FightShootPoint_Public_StaticInit();
}

void FightShootPoint_libs::Init(SCR* scr) {
    m_FightShootPoint_Base_Init_14 = FightShootPoint_Base_Init(scr);
    m_FightShootPoint_Public_Init_18 = FightShootPoint_Public_Init(scr);
}

void FightShootPoint_libs::FightShootPoint_Base_StaticInit() {}

long FightShootPoint_libs::FightShootPoint_Base_Init(SCR* scr) { return 0; }

void FightShootPoint_libs::FightShootPoint_Public_StaticInit() {}

long FightShootPoint_libs::FightShootPoint_Public_Init(SCR* scr) { return 0; }
