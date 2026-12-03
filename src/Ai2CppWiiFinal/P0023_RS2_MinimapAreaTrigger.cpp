#include "ai2cpp/interfaces.h"

// Base class lives in another packet's translation unit: declare only.
// Non-virtual part is 0x20 bytes (vbptr 0x0, vptr 0x4, base data 0x8..0x1F); its Root is at 0x20.
class RS2_MinimapAreaTrigger_libs : public SCR2CPP_BaseModel {
public:
    char m_padBase8[0x18];
    RS2_MinimapAreaTrigger_libs(SCR* scr);
    virtual ~RS2_MinimapAreaTrigger_libs();
    static void StaticInit();
};

class RS2_MinimapAreaTrigger : public RS2_MinimapAreaTrigger_libs {
public:
    void* m_vars;        // 0x20
    void* m_initVars;    // 0x24
    void* m_staticVars;  // 0x28
    RS2_MinimapAreaTrigger(SCR* scr);
    virtual ~RS2_MinimapAreaTrigger();
    virtual Damage_LIB* Cast_Damage_LIB() {}
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() {}
    virtual Message_LIB* Cast_Message_LIB() {}
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Quest_LIB* Cast_Quest_LIB() {}
    long _MinimapAreaTrigger_Init();
    static long TRACK_MinimapAreaTrigger_Init(void* self, unsigned long);
    static RS2_MinimapAreaTrigger* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

long RS2_MinimapAreaTrigger::_MinimapAreaTrigger_Init() {
    return 2;
}

long RS2_MinimapAreaTrigger::TRACK_MinimapAreaTrigger_Init(void* self, unsigned long) {
    return 2;
}

RS2_MinimapAreaTrigger::RS2_MinimapAreaTrigger(SCR* scr) : RS2_MinimapAreaTrigger_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_MinimapAreaTrigger::~RS2_MinimapAreaTrigger() {}

RS2_MinimapAreaTrigger* RS2_MinimapAreaTrigger::Create(SCR* scr) {
    return new RS2_MinimapAreaTrigger(scr);
}

void RS2_MinimapAreaTrigger::StaticInit() {
    RS2_MinimapAreaTrigger_libs::StaticInit();
}

void RS2_MinimapAreaTrigger::Init(SCR* scr) {}
