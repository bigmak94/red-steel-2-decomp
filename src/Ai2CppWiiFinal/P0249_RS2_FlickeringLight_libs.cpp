#include "ai2cpp/scr2cpp.h"

struct MDF;
void DBG_TraceError_C(SCR* scr, long a, char* msg);
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
void MDF_ControlRenderSet_C(MDF* m, long a);
long COLOR_GetRed_C(unsigned long c);
long COLOR_GetGreen_C(unsigned long c);
long COLOR_GetBlue_C(unsigned long c);
long COLOR_SetRGBA_C(long r, long g, long b, long a);
float MTH_FloatRand_C(float a, float b);
float MTH_FloatLimit_C(float v, float lo, float hi);
float TIME_GetDT_C();

// Layout of RS2_FlickeringLight_libs::m_vars (the modifier light state).
struct RS2_FlickeringLight_vars {
    long w0;        // 0x00 state (1 = started, 3 = stopped)
    char p4[0x18];
    float f1C;      // 0x1C
    float f20;      // 0x20 timer
    long w24;       // 0x24 packed colour
    MDF* m28;       // 0x28 modifier light MDF
    float f2C;      // 0x2C
    float f30;      // 0x30
};

class RS2_FlickeringLight_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;          // 0x8
    void* m_initVars;      // 0xC
    void* m_staticVars;    // 0x10
    long m_functionsInit;  // 0x14
    // own part ends at 0x18 (virtual Root starts there)
    RS2_FlickeringLight_libs(SCR* scr);
    virtual ~RS2_FlickeringLight_libs();
    static void StaticInit();
    void Init(SCR* scr);
    long RS2_FlickeringLight_Functions_Init(SCR* scr);
    static void RS2_FlickeringLight_Functions_StaticInit();
    void RS2_FlickeringLight_Start();
    void RS2_FlickeringLight_Stop();
    long RS2_Flickering_NoisedColor(unsigned long color);
};

void RS2_FlickeringLight_libs::RS2_FlickeringLight_Start() {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_FlickeringLight_vars*)m_vars)->m28 = (MDF*)OBJ_MDFGet_C(m_obj, 9, 0);
    if (((RS2_FlickeringLight_vars*)m_vars)->m28 == 0) {
        DBG_TraceError_C(m_scr, 0, (char*)"RS2_FlickeringLight_Start : Modifier light introuvable\n");
        return;
    }
    ((RS2_FlickeringLight_vars*)m_vars)->f1C = 0.0f;
    ((RS2_FlickeringLight_vars*)m_vars)->w0 = 1;
    MDF_ControlRenderSet_C(((RS2_FlickeringLight_vars*)m_vars)->m28, 1);
}

void RS2_FlickeringLight_libs::RS2_FlickeringLight_Stop() {
    SCR2CPP_Context ctx(m_scr);
    if (((RS2_FlickeringLight_vars*)m_vars)->m28 == 0) {
        DBG_TraceError_C(m_scr, 0, (char*)"RS2_FlickeringLight_Stop : Modifier light introuvable\n");
        return;
    }
    ((RS2_FlickeringLight_vars*)m_vars)->f1C = 0.0f;
    ((RS2_FlickeringLight_vars*)m_vars)->w0 = 3;
}

long RS2_FlickeringLight_libs::RS2_Flickering_NoisedColor(unsigned long color) {
    SCR2CPP_Context ctx(m_scr);
    if (((RS2_FlickeringLight_vars*)m_vars)->f20 > ((RS2_FlickeringLight_vars*)m_vars)->f2C) {
        ((RS2_FlickeringLight_vars*)m_vars)->f20 = 0.0f;
        float rnd = MTH_FloatRand_C((-1.0f * ((RS2_FlickeringLight_vars*)m_vars)->f30) / 100.0f,
                                    ((RS2_FlickeringLight_vars*)m_vars)->f30 / 100.0f);
        long b = COLOR_GetBlue_C(color);
        long g = COLOR_GetGreen_C(color);
        long r = COLOR_GetRed_C(color);
        float fb = MTH_FloatLimit_C((float)b * (1.0f + rnd), 0.0f, 255.0f);
        float fg = MTH_FloatLimit_C((float)g * (1.0f + rnd), 0.0f, 255.0f);
        float fr = MTH_FloatLimit_C((float)r * (1.0f + rnd), 0.0f, 255.0f);
        long rv = COLOR_SetRGBA_C((long)fr, (long)fg, (long)fb, 0xff);
        ((RS2_FlickeringLight_vars*)m_vars)->w24 = rv;
        return rv;
    } else {
        float dt = TIME_GetDT_C();
        ((RS2_FlickeringLight_vars*)m_vars)->f20 = ((RS2_FlickeringLight_vars*)m_vars)->f20 + dt;
        long rv2 = ((RS2_FlickeringLight_vars*)m_vars)->w24;
        return rv2;
    }
}

RS2_FlickeringLight_libs::RS2_FlickeringLight_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_functionsInit = RS2_FlickeringLight_Functions_Init(scr);
}

RS2_FlickeringLight_libs::~RS2_FlickeringLight_libs() {}

void RS2_FlickeringLight_libs::StaticInit() {
    RS2_FlickeringLight_Functions_StaticInit();
}

void RS2_FlickeringLight_libs::Init(SCR* scr) {
    m_functionsInit = RS2_FlickeringLight_Functions_Init(scr);
}

// Empty helpers are defined last so they are not inlined into their callers.
void RS2_FlickeringLight_libs::RS2_FlickeringLight_Functions_StaticInit() {}

long RS2_FlickeringLight_libs::RS2_FlickeringLight_Functions_Init(SCR* scr) {
    return 0;
}
