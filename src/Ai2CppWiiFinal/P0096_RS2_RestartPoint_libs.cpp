#include "ai2cpp/interfaces.h"

struct ViD_tt_Stock_;
char* SCR_go_GetUniverseInit();
OBJ* SCR_go_GetObject(SCR* scr);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);

class RS2_RestartPoint_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_RestartPoint_Functions_Init_14;   // 0x14
    void* m_RestartPoint_Public_Init_18;   // 0x18
    RS2_RestartPoint_libs(SCR* scr);
    virtual ~RS2_RestartPoint_libs();
    void RestartPoint_UpdateUniverse();
    long RestartPoint_UpdateUniverseValue(ViD_tt_Stock_& stk);
    static long TRIGGER_RestartPoint_UpdateUniverseValue(void* self, ViD_tt_Stock_& stk);
    static void StaticInit();
    void Init(SCR* scr);
    static void RestartPoint_Functions_StaticInit();
    void* RestartPoint_Functions_Init(SCR* scr);
    static void RestartPoint_Public_StaticInit();
    void* RestartPoint_Public_Init(SCR* scr);
};

// NONMATCHING: 99.6% pointer temp register (r4 vs r3) for m_initVars loads
// RestartPoint_UpdateUniverse__21RS2_RestartPoint_libsFv
void RS2_RestartPoint_libs::RestartPoint_UpdateUniverse() {
    SCR2CPP_Context ctx(m_scr);
    long idx = ((long*)m_initVars)[2];
    if ((unsigned long)(idx - 1) <= 3) {
        long v0 = ((long*)m_initVars)[0];
        vector pos;
        vector sight;
        char* u = SCR_go_GetUniverseInit();
        *(long*)(u + (((long*)m_initVars)[2] * 4) + 0x13d90) = v0;
        OBJ_PosGet_C(m_obj, &pos);
        *(vector*)(SCR_go_GetUniverseInit() + 0x13dbc + ((long*)m_initVars)[2] * 12) = pos;
        OBJ_SightGet_C(m_obj, &sight);
        *(vector*)(SCR_go_GetUniverseInit() + 0x13dfc + ((long*)m_initVars)[2] * 12) = sight;
        long v4 = ((long*)m_initVars)[1];
        *(long*)(SCR_go_GetUniverseInit() + (((long*)m_initVars)[2] * 4) + 0x13da4) = v4;
    }
}

// RestartPoint_UpdateUniverseValue__21RS2_RestartPoint_libsFR13ViD_tt_Stock_
long RS2_RestartPoint_libs::RestartPoint_UpdateUniverseValue(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    RestartPoint_UpdateUniverse();
    return 1;
}

// TRIGGER_RestartPoint_UpdateUniverseValue__21RS2_RestartPoint_libsFPvR13ViD_tt_Stock_
long RS2_RestartPoint_libs::TRIGGER_RestartPoint_UpdateUniverseValue(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_RestartPoint_libs*)self)->RestartPoint_UpdateUniverseValue(stk);
}

// __ct__21RS2_RestartPoint_libsFP3SCR
RS2_RestartPoint_libs::RS2_RestartPoint_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_RestartPoint_Functions_Init_14 = RestartPoint_Functions_Init(scr);
    m_RestartPoint_Public_Init_18 = RestartPoint_Public_Init(scr);
}

// __dt__21RS2_RestartPoint_libsFv
RS2_RestartPoint_libs::~RS2_RestartPoint_libs() {}

// StaticInit__21RS2_RestartPoint_libsFv
void RS2_RestartPoint_libs::StaticInit() {
    RestartPoint_Functions_StaticInit();
    RestartPoint_Public_StaticInit();
}

// Init__21RS2_RestartPoint_libsFP3SCR
void RS2_RestartPoint_libs::Init(SCR* scr) {
    m_RestartPoint_Functions_Init_14 = RestartPoint_Functions_Init(scr);
    m_RestartPoint_Public_Init_18 = RestartPoint_Public_Init(scr);
}

// RestartPoint_Functions_StaticInit__21RS2_RestartPoint_libsFv
void RS2_RestartPoint_libs::RestartPoint_Functions_StaticInit() {}

// RestartPoint_Functions_Init__21RS2_RestartPoint_libsFP3SCR
void* RS2_RestartPoint_libs::RestartPoint_Functions_Init(SCR* scr) { return 0; }

// RestartPoint_Public_StaticInit__21RS2_RestartPoint_libsFv
void RS2_RestartPoint_libs::RestartPoint_Public_StaticInit() {}

// RestartPoint_Public_Init__21RS2_RestartPoint_libsFP3SCR
void* RS2_RestartPoint_libs::RestartPoint_Public_Init(SCR* scr) { return 0; }
