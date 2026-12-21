#include "ai2cpp/interfaces.h"

struct LIG;
struct MDF;
float TIME_GetDT_C();
long COLOR_GetBlue_C(unsigned long);
long COLOR_GetGreen_C(unsigned long);
long COLOR_GetRed_C(unsigned long);
void LIG_ColorSet_C(LIG*, long);
void MDF_ControlRenderSet_C(MDF*, long);

class RS2_FlickeringLight_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    void* m_RS2_FlickeringLight_Functions_Init_14;
    RS2_FlickeringLight_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_FlickeringLight_libs();
    long RS2_FlickeringLight_Functions_Init(SCR*);
    static void RS2_FlickeringLight_Functions_StaticInit();
    void RS2_FlickeringLight_Start();
    void RS2_FlickeringLight_Stop();
    long RS2_Flickering_NoisedColor(unsigned long);
};

class RS2_FlickeringLight : public RS2_FlickeringLight_libs {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    RS2_FlickeringLight(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB() {}
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() {}
    virtual Message_LIB* Cast_Message_LIB() {}
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Quest_LIB* Cast_Quest_LIB() {}
    virtual ~RS2_FlickeringLight();
    static RS2_FlickeringLight* Create(SCR*);
    static long TRACK_RS2_FlickeringLight_Loop(void*, unsigned long);
    long _RS2_FlickeringLight_Loop();
};

// Layout of the flickering-light script variables (m_vars of RS2_FlickeringLight).
struct RS2_FlickeringLight_vars {
    long state;              // 0x00: 0 idle, 1 fade in, 2 flicker, 3 fade out
    float dur;               // 0x04
    unsigned long colA;      // 0x08
    unsigned long colB;      // 0x0C
    float thr;               // 0x10
    float endTime;           // 0x14
    unsigned long colC;      // 0x18
    float time;              // 0x1C
    char pad20[8];           // 0x20
    void* lig;               // 0x28
    char pad2C[4];           // 0x2C
    float amp;               // 0x30
    long flag;               // 0x34
};

// _RS2_FlickeringLight_Loop__19RS2_FlickeringLightFv
// NONMATCHING: 98.7% colour-pack OR operand order and register allocation; logic verified
#define FLV ((RS2_FlickeringLight_vars*)m_vars)
long RS2_FlickeringLight::_RS2_FlickeringLight_Loop() {
    if (FLV->flag != 0 && FLV->state == 0) {
        RS2_FlickeringLight_Start();
    }
    if (FLV->state != 0 && FLV->lig != 0) {
        if (FLV->state == 1) {
            if (FLV->time >= FLV->dur) {
                FLV->state = 2;
            } else {
                float t = FLV->time / FLV->dur;
                long b1 = COLOR_GetBlue_C(FLV->colA);
                long g1 = COLOR_GetGreen_C(FLV->colA);
                long r1 = COLOR_GetRed_C(FLV->colA);
                long b2 = COLOR_GetBlue_C(FLV->colB);
                long g2 = COLOR_GetGreen_C(FLV->colB);
                long r2 = COLOR_GetRed_C(FLV->colB);
                long db = b2 - b1;
                long dg = g2 - g1;
                long dr = r2 - r1;
                long nb = b1 + (long)(t * (float)db);
                long ng = g1 + (long)(t * (float)dg);
                long nr = r1 + (long)(t * (float)dr);
                unsigned long col = ((unsigned long)nb << 16 | 0xff000000) | (((unsigned long)nr) | ((unsigned long)ng << 8));
                if (FLV->amp > 0.0f) {
                    LIG_ColorSet_C((LIG*)FLV->lig, RS2_Flickering_NoisedColor(col));
                } else {
                    LIG_ColorSet_C((LIG*)FLV->lig, (long)col);
                }
                MDF_ControlRenderSet_C((MDF*)FLV->lig, 1);
                float dt = TIME_GetDT_C();
                FLV->time = FLV->time + dt;
            }
        } else if (FLV->state == 2) {
            float dt = TIME_GetDT_C();
            FLV->time = FLV->time + dt;
            if (FLV->amp > 0.0f) {
                long nc = RS2_Flickering_NoisedColor(FLV->colB);
                long b = COLOR_GetBlue_C(nc);
                long g = COLOR_GetGreen_C(nc);
                long r = COLOR_GetRed_C(nc);
                unsigned long col = (unsigned long)r | ((unsigned long)g << 8) | ((unsigned long)b << 16) | 0xff000000;
                LIG_ColorSet_C((LIG*)FLV->lig, (long)col);
                MDF_ControlRenderSet_C((MDF*)FLV->lig, 1);
            }
            if (FLV->thr > 0.0f && FLV->time > FLV->thr) {
                RS2_FlickeringLight_Stop();
            }
        } else if (FLV->state == 3) {
            if (FLV->time > FLV->endTime) {
                FLV->state = 0;
                MDF_ControlRenderSet_C((MDF*)FLV->lig, 0);
            } else {
                float t = FLV->time / FLV->dur;
                long b1 = COLOR_GetBlue_C(FLV->colB);
                long g1 = COLOR_GetGreen_C(FLV->colB);
                long r1 = COLOR_GetRed_C(FLV->colB);
                long b2 = COLOR_GetBlue_C(FLV->colC);
                long g2 = COLOR_GetGreen_C(FLV->colC);
                long r2 = COLOR_GetRed_C(FLV->colC);
                long db = b2 - b1;
                long dg = g2 - g1;
                long dr = r2 - r1;
                long nb = b1 + (long)(t * (float)db);
                long ng = g1 + (long)(t * (float)dg);
                long nr = r1 + (long)(t * (float)dr);
                unsigned long col = ((unsigned long)nb << 16 | 0xff000000) | (((unsigned long)nr) | ((unsigned long)ng << 8));
                if (FLV->amp > 0.0f) {
                    LIG_ColorSet_C((LIG*)FLV->lig, RS2_Flickering_NoisedColor(col));
                } else {
                    LIG_ColorSet_C((LIG*)FLV->lig, (long)col);
                }
                float dt = TIME_GetDT_C();
                FLV->time = FLV->time + dt;
            }
        }
    }
    return 2;
}
#undef FLV

// TRACK_RS2_FlickeringLight_Loop__19RS2_FlickeringLightFPvUl
long RS2_FlickeringLight::TRACK_RS2_FlickeringLight_Loop(void* self, unsigned long) {
    return ((RS2_FlickeringLight*)self)->_RS2_FlickeringLight_Loop();
}
// Constructor: __ct__19RS2_FlickeringLightFP3SCR
RS2_FlickeringLight::RS2_FlickeringLight(SCR* scr) : RS2_FlickeringLight_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}
// Destructor: __dt__19RS2_FlickeringLightFv
RS2_FlickeringLight::~RS2_FlickeringLight() {}
// Create__19RS2_FlickeringLightFP3SCR
RS2_FlickeringLight* RS2_FlickeringLight::Create(SCR* scr) { return new RS2_FlickeringLight(scr); }
// StaticInit__19RS2_FlickeringLightFv
void RS2_FlickeringLight::StaticInit() { RS2_FlickeringLight_libs::StaticInit(); }
// Init__19RS2_FlickeringLightFP3SCR
void RS2_FlickeringLight::Init(SCR* scr) {}

