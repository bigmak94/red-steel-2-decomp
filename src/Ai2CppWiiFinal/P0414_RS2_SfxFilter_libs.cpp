#include "ai2cpp/interfaces.h"

class RS2_SfxFilter_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;        // 0x8
    void* m_initVars;    // 0xC
    void* m_staticVars;  // 0x10
    RS2_SfxFilter_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_SfxFilter_libs();
};

// __ct__18RS2_SfxFilter_libsFP3SCR
RS2_SfxFilter_libs::RS2_SfxFilter_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__18RS2_SfxFilter_libsFv
RS2_SfxFilter_libs::~RS2_SfxFilter_libs() {}

// StaticInit__18RS2_SfxFilter_libsFv
void RS2_SfxFilter_libs::StaticInit() {}

// Init__18RS2_SfxFilter_libsFP3SCR
void RS2_SfxFilter_libs::Init(SCR* scr) {}
