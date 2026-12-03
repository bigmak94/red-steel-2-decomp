#include "ai2cpp/interfaces.h"

class FightShootPoint_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_FightShootPoint_Base_Init_14;   // 0x14
    void* m_FightShootPoint_Public_Init_18;   // 0x18
    FightShootPoint_libs(SCR* scr);
    virtual ~FightShootPoint_libs();
    void FightShootPoint_InitLocal();
    static void StaticInit();
};

class FightShootPoint : public FightShootPoint_libs {
public:
    void* m_vars;   // 0x1C
    void* m_initVars;   // 0x20
    void* m_staticVars;   // 0x24
    FightShootPoint(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~FightShootPoint();
    static FightShootPoint* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    long _FightShootPoint_InitLocal();
    static long TRACK_FightShootPoint_InitLocal(void* self, unsigned long);
};

// _FightShootPoint_InitLocal__15FightShootPointFv
long FightShootPoint::_FightShootPoint_InitLocal() {
    FightShootPoint_InitLocal();
    return 2;
}

// TRACK_FightShootPoint_InitLocal__15FightShootPointFPvUl
long FightShootPoint::TRACK_FightShootPoint_InitLocal(void* self, unsigned long) {
    return ((FightShootPoint*)self)->_FightShootPoint_InitLocal();
}

// __ct__15FightShootPointFP3SCR
FightShootPoint::FightShootPoint(SCR* scr) : FightShootPoint_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__15FightShootPointFv
FightShootPoint::~FightShootPoint() {}

// Create__15FightShootPointFP3SCR
FightShootPoint* FightShootPoint::Create(SCR* scr) { return new FightShootPoint(scr); }

// StaticInit__15FightShootPointFv
void FightShootPoint::StaticInit() { FightShootPoint_libs::StaticInit(); }

// Init__15FightShootPointFP3SCR
void FightShootPoint::Init(SCR* scr) {}

// Cast_*_LIB__15FightShootPointFv
Damage_LIB* FightShootPoint::Cast_Damage_LIB() {}
CheckPoint_LIB* FightShootPoint::Cast_CheckPoint_LIB() {}
Message_LIB* FightShootPoint::Cast_Message_LIB() {}
Ingredient_LIB* FightShootPoint::Cast_Ingredient_LIB() {}
Quest_LIB* FightShootPoint::Cast_Quest_LIB() {}
