#include "ai2cpp/scr2cpp.h"

class RS2_Quest_Special_Challenge_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;        // 0x8
    void* m_initVars;    // 0xC
    void* m_staticVars;  // 0x10
    RS2_Quest_Special_Challenge_libs(SCR* scr);
    virtual ~RS2_Quest_Special_Challenge_libs();
    static void StaticInit();
    void Init(SCR* scr);
};

class RS2_Quest_Special_Challenge : public RS2_Quest_Special_Challenge_libs {
public:
    void* m_vars;        // 0x14
    void* m_initVars;    // 0x18
    void* m_staticVars;  // 0x1C
    RS2_Quest_Special_Challenge(SCR* scr);
    virtual ~RS2_Quest_Special_Challenge();
    static RS2_Quest_Special_Challenge* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB() {}
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() {}
    virtual Message_LIB* Cast_Message_LIB() {}
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Quest_LIB* Cast_Quest_LIB() {}
};

// __ct__27RS2_Quest_Special_ChallengeFP3SCR
RS2_Quest_Special_Challenge::RS2_Quest_Special_Challenge(SCR* scr) : RS2_Quest_Special_Challenge_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}
// __dt__27RS2_Quest_Special_ChallengeFv
RS2_Quest_Special_Challenge::~RS2_Quest_Special_Challenge() {}
// Create__27RS2_Quest_Special_ChallengeFP3SCR
RS2_Quest_Special_Challenge* RS2_Quest_Special_Challenge::Create(SCR* scr) { return new RS2_Quest_Special_Challenge(scr); }
// StaticInit__27RS2_Quest_Special_ChallengeFv
void RS2_Quest_Special_Challenge::StaticInit() { RS2_Quest_Special_Challenge_libs::StaticInit(); }
// Init__27RS2_Quest_Special_ChallengeFP3SCR
void RS2_Quest_Special_Challenge::Init(SCR* scr) {}
