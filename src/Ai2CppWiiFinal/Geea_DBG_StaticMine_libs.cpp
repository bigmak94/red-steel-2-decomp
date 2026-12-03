#include "Geea_DBG_StaticMine_libs.h"

Geea_DBG_StaticMine_libs::Geea_DBG_StaticMine_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

Geea_DBG_StaticMine_libs::~Geea_DBG_StaticMine_libs() {}

void Geea_DBG_StaticMine_libs::StaticInit() {}

void Geea_DBG_StaticMine_libs::Init(SCR* scr) {}
