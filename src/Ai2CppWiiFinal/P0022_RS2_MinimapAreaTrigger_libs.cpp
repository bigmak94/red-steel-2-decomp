#include "ai2cpp/scr2cpp.h"

struct ViD_tt_Stock_;
OBJ* SCR_ObjMe_C();
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
void* OBJ_MDFGet_C(OBJ* obj, long a, long b);
void DBG_TraceString_C(SCR* scr, long a, char* s);

class RS2_MinimapManager_libs {
public:
    void MinimapManager_SetCurrentMapArea(long a, long b, object o);
    void MinimapManager_UpdateIcons();
};

class RS2_Minimap_libs {
public:
    long Minimap_GetMapPart(long a, long b);
};

class RS2_MinimapAreaTrigger_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;        // 0x8
    void* m_initVars;    // 0xC
    void* m_staticVars;  // 0x10
    long m_cbVal;        // 0x14
    long m_publicVal;    // 0x18
    long m_baseVal;      // 0x1C
    RS2_MinimapAreaTrigger_libs(SCR* scr);
    virtual ~RS2_MinimapAreaTrigger_libs();
    long TExec_MinimapAreaTrigger_GotoPartBeforeTrigger(ViD_tt_Stock_& stk);
    long TExec_MinimapAreaTrigger_GotoPartAfterTrigger(ViD_tt_Stock_& stk);
    long TExec_MinimapAeraTrigger_SetClosed(ViD_tt_Stock_& stk);
    long MinimapAeraTrigger_LastInit(ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_MinimapAreaTrigger_GotoPartBeforeTrigger(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_MinimapAreaTrigger_GotoPartAfterTrigger(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_MinimapAeraTrigger_SetClosed(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_MinimapAeraTrigger_LastInit(void* self, ViD_tt_Stock_& stk);
    static void MinimapAreaTrigger_CB_StaticInit();
    long MinimapAreaTrigger_CB_Init(SCR* scr);
    static void MinimapAreaTrigger_Public_StaticInit();
    long MinimapAreaTrigger_Public_Init(SCR* scr);
    long MinimapAreaTrigger_GetMapPartBeforeTrigger(object o);
    long MinimapAreaTrigger_GetMapPartAfterTrigger(object o);
    void MinimapAeraTrigger_SetClosed(long v);
    long MinimapAreaTrigger_IsClosed();
    void MinimapAeraTrigger_SetLeadToObjective(long v);
    long MinimapAreaTrigger_CanLeadToObjective();
    static void MinimapAreaTrigger_Base_StaticInit();
    long MinimapAreaTrigger_Base_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

long RS2_MinimapAreaTrigger_libs::TExec_MinimapAreaTrigger_GotoPartBeforeTrigger(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    OBJ* me = SCR_ObjMe_C();
    ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13ea8)))
        ->MinimapManager_SetCurrentMapArea(((long*)m_initVars)[2], ((long*)m_initVars)[3], *(object*)&me);
    return 0;
}

long RS2_MinimapAreaTrigger_libs::TExec_MinimapAreaTrigger_GotoPartAfterTrigger(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    OBJ* me = SCR_ObjMe_C();
    ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13ea8)))
        ->MinimapManager_SetCurrentMapArea(((long*)m_initVars)[4], ((long*)m_initVars)[5], *(object*)&me);
    return 0;
}

long RS2_MinimapAreaTrigger_libs::TExec_MinimapAeraTrigger_SetClosed(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    MinimapAeraTrigger_SetClosed(*(long*)&stk);
    return 0;
}

// NONMATCHING: 99.6% string literal label (lbl_1_rodata_638) is a named rodata symbol; string contents unknown
long RS2_MinimapAreaTrigger_libs::MinimapAeraTrigger_LastInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    DBG_TraceString_C(m_scr, 0, "WARNING : THIS IA SHOULDN'T BE USED ANYMORE");
    return 0;
}

long RS2_MinimapAreaTrigger_libs::TRIGGER_TExec_MinimapAreaTrigger_GotoPartBeforeTrigger(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_MinimapAreaTrigger_libs*)self)->TExec_MinimapAreaTrigger_GotoPartBeforeTrigger(stk);
}

long RS2_MinimapAreaTrigger_libs::TRIGGER_TExec_MinimapAreaTrigger_GotoPartAfterTrigger(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_MinimapAreaTrigger_libs*)self)->TExec_MinimapAreaTrigger_GotoPartAfterTrigger(stk);
}

long RS2_MinimapAreaTrigger_libs::TRIGGER_TExec_MinimapAeraTrigger_SetClosed(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_MinimapAreaTrigger_libs*)self)->TExec_MinimapAeraTrigger_SetClosed(stk);
}

long RS2_MinimapAreaTrigger_libs::TRIGGER_MinimapAeraTrigger_LastInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_MinimapAreaTrigger_libs*)self)->MinimapAeraTrigger_LastInit(stk);
}

long RS2_MinimapAreaTrigger_libs::MinimapAreaTrigger_GetMapPartBeforeTrigger(object o) {
    SCR2CPP_Context ctx(m_scr);
    long* iv = (long*)m_initVars;
    long r = ((RS2_Minimap_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0)))
        ->Minimap_GetMapPart(iv[2], iv[3]);
    return r;
}

long RS2_MinimapAreaTrigger_libs::MinimapAreaTrigger_GetMapPartAfterTrigger(object o) {
    SCR2CPP_Context ctx(m_scr);
    long* iv = (long*)m_initVars;
    long r = ((RS2_Minimap_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0)))
        ->Minimap_GetMapPart(iv[4], iv[5]);
    return r;
}

void RS2_MinimapAreaTrigger_libs::MinimapAeraTrigger_SetClosed(long v) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)m_vars = v;
    ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13ea8)))
        ->MinimapManager_UpdateIcons();
}

long RS2_MinimapAreaTrigger_libs::MinimapAreaTrigger_IsClosed() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)m_vars;
}

void RS2_MinimapAreaTrigger_libs::MinimapAeraTrigger_SetLeadToObjective(long v) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_vars + 4) = v;
}

long RS2_MinimapAreaTrigger_libs::MinimapAreaTrigger_CanLeadToObjective() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_vars + 4);
}

RS2_MinimapAreaTrigger_libs::RS2_MinimapAreaTrigger_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

RS2_MinimapAreaTrigger_libs::~RS2_MinimapAreaTrigger_libs() {}

void RS2_MinimapAreaTrigger_libs::StaticInit() {
    MinimapAreaTrigger_CB_StaticInit();
    MinimapAreaTrigger_Public_StaticInit();
    MinimapAreaTrigger_Base_StaticInit();
}

void RS2_MinimapAreaTrigger_libs::Init(SCR* scr) {
    m_cbVal = MinimapAreaTrigger_CB_Init(scr);
    m_publicVal = MinimapAreaTrigger_Public_Init(scr);
    m_baseVal = MinimapAreaTrigger_Base_Init(scr);
}

void RS2_MinimapAreaTrigger_libs::MinimapAreaTrigger_CB_StaticInit() {}

long RS2_MinimapAreaTrigger_libs::MinimapAreaTrigger_CB_Init(SCR* scr) { return 0; }

void RS2_MinimapAreaTrigger_libs::MinimapAreaTrigger_Public_StaticInit() {}

long RS2_MinimapAreaTrigger_libs::MinimapAreaTrigger_Public_Init(SCR* scr) { return 0; }

void RS2_MinimapAreaTrigger_libs::MinimapAreaTrigger_Base_StaticInit() {}

long RS2_MinimapAreaTrigger_libs::MinimapAreaTrigger_Base_Init(SCR* scr) { return 0; }
