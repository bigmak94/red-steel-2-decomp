#include "ai2cpp/interfaces.h"

class RS2_Tuto_ObjectWithTooltip_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_Tuto_ObjectWithTooltip_Functions_Init_14;   // 0x14
    void* m_Tuto_ObjectWithTooltip_Public_Init_18;   // 0x18
    RS2_Tuto_ObjectWithTooltip_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Tuto_ObjectWithTooltip_libs();
    long Tuto_ObjectWithTooltip_Functions_Init(SCR*);
    static void Tuto_ObjectWithTooltip_Functions_StaticInit();
    long Tuto_ObjectWithTooltip_GetTXGKey();
    long Tuto_ObjectWithTooltip_GetTextID();
    long Tuto_ObjectWithTooltip_Public_Init(SCR*);
    static void Tuto_ObjectWithTooltip_Public_StaticInit();
    void Tuto_ObjectWithTooltip_SetTXGKey(unsigned long);
    void Tuto_ObjectWithTooltip_SetTextID(long);
};

long RS2_Tuto_ObjectWithTooltip_libs::Tuto_ObjectWithTooltip_GetTXGKey() {
    SCR2CPP_Context ctx(m_scr);
    long v = *(long*)m_vars;
    return v;
}

void RS2_Tuto_ObjectWithTooltip_libs::Tuto_ObjectWithTooltip_SetTXGKey(unsigned long k) {
    SCR2CPP_Context ctx(m_scr);
    *(unsigned long*)m_vars = k;
}

long RS2_Tuto_ObjectWithTooltip_libs::Tuto_ObjectWithTooltip_GetTextID() {
    SCR2CPP_Context ctx(m_scr);
    long v = *(long*)((char*)m_vars + 4);
    return v;
}

void RS2_Tuto_ObjectWithTooltip_libs::Tuto_ObjectWithTooltip_SetTextID(long id) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_vars + 4) = id;
}

#pragma dont_inline on
void RS2_Tuto_ObjectWithTooltip_libs::Tuto_ObjectWithTooltip_Functions_StaticInit() {}
long RS2_Tuto_ObjectWithTooltip_libs::Tuto_ObjectWithTooltip_Functions_Init(SCR*) { return 0; }
void RS2_Tuto_ObjectWithTooltip_libs::Tuto_ObjectWithTooltip_Public_StaticInit() {}
long RS2_Tuto_ObjectWithTooltip_libs::Tuto_ObjectWithTooltip_Public_Init(SCR*) { return 0; }
#pragma dont_inline off

RS2_Tuto_ObjectWithTooltip_libs::RS2_Tuto_ObjectWithTooltip_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_Tuto_ObjectWithTooltip_Functions_Init_14 = (void*)Tuto_ObjectWithTooltip_Functions_Init(scr);
    m_Tuto_ObjectWithTooltip_Public_Init_18 = (void*)Tuto_ObjectWithTooltip_Public_Init(scr);
}

RS2_Tuto_ObjectWithTooltip_libs::~RS2_Tuto_ObjectWithTooltip_libs() {}

void RS2_Tuto_ObjectWithTooltip_libs::StaticInit() {
    Tuto_ObjectWithTooltip_Functions_StaticInit();
    Tuto_ObjectWithTooltip_Public_StaticInit();
}

void RS2_Tuto_ObjectWithTooltip_libs::Init(SCR* scr) {
    m_Tuto_ObjectWithTooltip_Functions_Init_14 = (void*)Tuto_ObjectWithTooltip_Functions_Init(scr);
    m_Tuto_ObjectWithTooltip_Public_Init_18 = (void*)Tuto_ObjectWithTooltip_Public_Init(scr);
}
