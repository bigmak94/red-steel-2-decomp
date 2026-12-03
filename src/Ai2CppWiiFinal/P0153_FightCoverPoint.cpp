#include "ai2cpp/interfaces.h"

class FightCoverPoint_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_FightCoverPoint_Public_Init_14;   // 0x14
    void* m_FightCoverPoint_Base_Init_18;   // 0x18
    FightCoverPoint_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~FightCoverPoint_libs();
};

class FightCoverPoint : public FightCoverPoint_libs {
public:
    void* m_vars;   // 0x1C
    void* m_initVars;   // 0x20
    void* m_staticVars;   // 0x24
    FightCoverPoint(SCR* scr);
    static FightCoverPoint* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB() {}
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() {}
    virtual Message_LIB* Cast_Message_LIB() {}
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Quest_LIB* Cast_Quest_LIB() {}
    virtual ~FightCoverPoint();
};

// __ct__15FightCoverPointFP3SCR
FightCoverPoint::FightCoverPoint(SCR* scr) : FightCoverPoint_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__15FightCoverPointFv
FightCoverPoint::~FightCoverPoint() {}

// Create__15FightCoverPointFP3SCR
FightCoverPoint* FightCoverPoint::Create(SCR* scr) { return new FightCoverPoint(scr); }

// StaticInit__15FightCoverPointFv
void FightCoverPoint::StaticInit() { FightCoverPoint_libs::StaticInit(); }

// Init__15FightCoverPointFP3SCR
void FightCoverPoint::Init(SCR* scr) {}
