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

// __ct__32RS2_Quest_Special_Challenge_libsFP3SCR
RS2_Quest_Special_Challenge_libs::RS2_Quest_Special_Challenge_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}
// __dt__32RS2_Quest_Special_Challenge_libsFv
RS2_Quest_Special_Challenge_libs::~RS2_Quest_Special_Challenge_libs() {}
// StaticInit__32RS2_Quest_Special_Challenge_libsFv
void RS2_Quest_Special_Challenge_libs::StaticInit() {}
// Init__32RS2_Quest_Special_Challenge_libsFP3SCR
void RS2_Quest_Special_Challenge_libs::Init(SCR* scr) {}
