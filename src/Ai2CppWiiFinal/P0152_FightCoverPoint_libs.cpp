#include "ai2cpp/interfaces.h"
float MTH_FloatRand_C(float a, float b);

// FightCoverPoint_libs: layout from ctor (0x8 m_vars, 0x14/0x18 init results, Root at 0x1C, sizeof 0x24).
class FightCoverPoint_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;        // 0x8
    void* m_initVars;    // 0xC
    void* m_staticVars;  // 0x10
    long m_publicInit;   // 0x14
    long m_baseInit;     // 0x18
    FightCoverPoint_libs(SCR* scr);
    virtual ~FightCoverPoint_libs();
    static void StaticInit();
    void Init(SCR* scr);
    static void FightCoverPoint_Public_StaticInit();
    long FightCoverPoint_Public_Init(SCR* scr);
    long FightCoverPoint_GetCoverType();
    long FightCoverPoint_IsCoverPonctual();
    long FightCoverPoint_Lock(object o);
    void FightCoverPoint_Release();
    long FightCoverPoint_IsAvailable();
    static void FightCoverPoint_Base_StaticInit();
    long FightCoverPoint_Base_Init(SCR* scr);
};

// Constructor: __ct__20FightCoverPoint_libsFP3SCR
FightCoverPoint_libs::FightCoverPoint_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_publicInit = FightCoverPoint_Public_Init(scr);
    m_baseInit = FightCoverPoint_Base_Init(scr);
}
FightCoverPoint_libs::~FightCoverPoint_libs() {}
void FightCoverPoint_libs::StaticInit() {
    FightCoverPoint_Public_StaticInit();
    FightCoverPoint_Base_StaticInit();
}
void FightCoverPoint_libs::Init(SCR* scr) {
    m_publicInit = FightCoverPoint_Public_Init(scr);
    m_baseInit = FightCoverPoint_Base_Init(scr);
}

void FightCoverPoint_libs::FightCoverPoint_Public_StaticInit() {}
long FightCoverPoint_libs::FightCoverPoint_Public_Init(SCR* scr) { return 0; }

long FightCoverPoint_libs::FightCoverPoint_GetCoverType() {
    SCR2CPP_Context ctx(m_scr);
    long t = *(long*)m_vars;
    if (t == 1) {
        if (MTH_FloatRand_C(0.0f, 1.0f) > 0.5f) return 2;
        return 3;
    }
    return t;
}

long FightCoverPoint_libs::FightCoverPoint_IsCoverPonctual() {
    SCR2CPP_Context ctx(m_scr);
    return ((long*)m_vars)[1];
}

// volatile read of the handle in the store forces the reload (matches original)
long FightCoverPoint_libs::FightCoverPoint_Lock(object o) {
    SCR2CPP_Context ctx(m_scr);
    long* v;
    if (*(long*)&o == 0) goto END;
    v = (long*)m_vars;
    if (v[2] != 0) return 0;
    v[2] = *(volatile long*)&o;
    return 1;
END:
    return 0;
}

void FightCoverPoint_libs::FightCoverPoint_Release() {
    SCR2CPP_Context ctx(m_scr);
    ((long*)m_vars)[2] = 0;
}

long FightCoverPoint_libs::FightCoverPoint_IsAvailable() {
    SCR2CPP_Context ctx(m_scr);
    long* v = (long*)m_vars;
    long r = 1;
    if (v[1] != 0 && v[2] != 0) r = 0;
    return r;
}

void FightCoverPoint_libs::FightCoverPoint_Base_StaticInit() {}
long FightCoverPoint_libs::FightCoverPoint_Base_Init(SCR* scr) { return 0; }
