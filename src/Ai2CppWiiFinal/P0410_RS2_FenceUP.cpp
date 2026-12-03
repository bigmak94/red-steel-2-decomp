#include "ai2cpp/interfaces.h"

class RS2_FenceUP_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_FenceUP_Base_Init_14;   // 0x14
    void* m_FenceUP_Public_Init_18;   // 0x18
    RS2_FenceUP_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_FenceUP_libs();
    long FenceUP_Base_Init(SCR*);
    static void FenceUP_Base_StaticInit();
    long FenceUP_ComputeFFall();
    long FenceUP_ComputeFall();
    long FenceUP_ComputeVFall();
    long FenceUP_ComputeWFall();
    void FenceUP_Explode();
    void FenceUP_Fade(long);
    void FenceUP_Hide();
    void FenceUP_Init(object, object, object);
    void FenceUP_Launch(float, float, float, float, long, long, long);
    long FenceUP_Public_Init(SCR*);
    static void FenceUP_Public_StaticInit();
    void FenceUP_Reinit();
};

class RS2_FenceUP : public RS2_FenceUP_libs {
public:
    void* m_vars;   // 0x1C
    void* m_initVars;   // 0x20
    void* m_staticVars;   // 0x24
    RS2_FenceUP(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_FenceUP();
    static RS2_FenceUP* Create(SCR*);
    static long TRACK_FenceUP_Fall(void*, unsigned long);
    long _FenceUP_Fall();
};

// _FenceUP_Fall__11RS2_FenceUPFv
long RS2_FenceUP::_FenceUP_Fall() {
    return 2;
}

// TRACK_FenceUP_Fall__11RS2_FenceUPFPvUl
long RS2_FenceUP::TRACK_FenceUP_Fall(void* self, unsigned long) {
    return ((RS2_FenceUP*)self)->_FenceUP_Fall();
}

// __ct__11RS2_FenceUPFP3SCR
RS2_FenceUP::RS2_FenceUP(SCR* scr) : RS2_FenceUP_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__11RS2_FenceUPFv
RS2_FenceUP::~RS2_FenceUP() {}

// Create__11RS2_FenceUPFP3SCR
RS2_FenceUP* RS2_FenceUP::Create(SCR* scr) {
    return new RS2_FenceUP(scr);
}

// StaticInit__11RS2_FenceUPFv
void RS2_FenceUP::StaticInit() {
    RS2_FenceUP_libs::StaticInit();
}

// Init__11RS2_FenceUPFP3SCR
void RS2_FenceUP::Init(SCR* scr) {}

// Cast_Quest_LIB__11RS2_FenceUPFv
#pragma push
#pragma warning off (10184)
Quest_LIB* RS2_FenceUP::Cast_Quest_LIB() {}

// Cast_Ingredient_LIB__11RS2_FenceUPFv
Ingredient_LIB* RS2_FenceUP::Cast_Ingredient_LIB() {}

// Cast_Message_LIB__11RS2_FenceUPFv
Message_LIB* RS2_FenceUP::Cast_Message_LIB() {}

// Cast_CheckPoint_LIB__11RS2_FenceUPFv
CheckPoint_LIB* RS2_FenceUP::Cast_CheckPoint_LIB() {}

// Cast_Damage_LIB__11RS2_FenceUPFv
Damage_LIB* RS2_FenceUP::Cast_Damage_LIB() {}
#pragma pop
