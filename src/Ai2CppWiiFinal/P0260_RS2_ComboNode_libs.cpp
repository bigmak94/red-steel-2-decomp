#include "ai2cpp/interfaces.h"

class RS2_ComboNode_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    long m_ComboNode_Functions_Init_14;   // 0x14
    long m_ComboNode_Public_Init_18;   // 0x18
    RS2_ComboNode_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_ComboNode_libs();
    long ComboNode_Functions_Init(SCR*);
    static void ComboNode_Functions_StaticInit();
    long ComboNode_Public_Init(SCR*);
    static void ComboNode_Public_StaticInit();
};

// Constructor: __ct__18RS2_ComboNode_libsFP3SCR
RS2_ComboNode_libs::RS2_ComboNode_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_ComboNode_Functions_Init_14 = ComboNode_Functions_Init(scr);
    m_ComboNode_Public_Init_18 = ComboNode_Public_Init(scr);
}

// __dt__18RS2_ComboNode_libsFv
RS2_ComboNode_libs::~RS2_ComboNode_libs() {}

// StaticInit__18RS2_ComboNode_libsFv
void RS2_ComboNode_libs::StaticInit() {
    ComboNode_Functions_StaticInit();
    ComboNode_Public_StaticInit();
}

// Init__18RS2_ComboNode_libsFP3SCR
void RS2_ComboNode_libs::Init(SCR* scr) {
    m_ComboNode_Functions_Init_14 = ComboNode_Functions_Init(scr);
    m_ComboNode_Public_Init_18 = ComboNode_Public_Init(scr);
}

// Helpers defined after their callers so the callers keep the real bl.
// ComboNode_Functions_Init__18RS2_ComboNode_libsFP3SCR
long RS2_ComboNode_libs::ComboNode_Functions_Init(SCR*) { return 0; }
// ComboNode_Functions_StaticInit__18RS2_ComboNode_libsFv
void RS2_ComboNode_libs::ComboNode_Functions_StaticInit() {}
// ComboNode_Public_Init__18RS2_ComboNode_libsFP3SCR
long RS2_ComboNode_libs::ComboNode_Public_Init(SCR*) { return 0; }
// ComboNode_Public_StaticInit__18RS2_ComboNode_libsFv
void RS2_ComboNode_libs::ComboNode_Public_StaticInit() {}
