#ifndef GEEA_DBG_STATICMINE_LIBS_H
#define GEEA_DBG_STATICMINE_LIBS_H
#include "ai2cpp/scr2cpp.h"

class Geea_DBG_StaticMine_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;        // 0x8
    void* m_initVars;    // 0xC
    void* m_staticVars;  // 0x10

    Geea_DBG_StaticMine_libs(SCR* scr);
    virtual ~Geea_DBG_StaticMine_libs();
    static void StaticInit();
    void Init(SCR* scr);
};

#endif
