#include "ai2cpp/interfaces.h"

struct ViD_tt_Stock_;
struct VIF;
struct SCR_tt_Function_;
struct SCR_tt_Signal_ { long a, b, c; char pad[0x54 - 12]; };

struct RS2_PatternGenerator_vars {
    void* vif;          // 0x00
    long numVisuals;    // 0x04
    void* father;       // 0x08
    float rndA;         // 0x0C
    float rndB;         // 0x10
    long flag;          // 0x14
    float prob;         // 0x18
    long count;         // 0x1C
    void* handles[50];  // 0x20
};

void* OBJ_MDFGet_C(OBJ* o, long a, long b);
long VIF_NumberVisualsGet_C(VIF* v);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_PosInitGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
float MTH_FloatRand_C(float a, float b);
long MTH_IntRand_C(long a, long b);
void MTH_VecGlobalToLocal_C(OBJ* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void VIF_AddMatrixScale_C(VIF* v, long i, MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c, MTH_tt_Vector3* d);
void OBJ_HieSetFather_C(OBJ* a, OBJ* b);
void* LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);
SCR_tt_Signal_ SCR_CreateSignal(SCR* s, char* n, long (*f)(void*, ViD_tt_Stock_&));
long SCR_CBAdd_C(SCR* scr, long n, SCR_tt_Signal_* sig);
void SCR_TrackCurChange_C(SCR_tt_Function_* f);
void SCR_TrackCurStop_C();

extern void* lbl_1_bss_258;

class RS2_PatternGenerator_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;            // 0x8
    void* m_initVars;        // 0xC
    void* m_staticVars;      // 0x10
    long m_functionsInit;    // 0x14
    RS2_PatternGenerator_libs(SCR* scr);
    virtual ~RS2_PatternGenerator_libs();
    static void StaticInit();
    void Init(SCR* scr);
    long CB_Destroy(ViD_tt_Stock_& stk);
    static long TRIGGER_CB_Destroy(void* self, ViD_tt_Stock_& stk);
    void VIF_List_Init();
    static void RS2_PatternGenerator_Functions_StaticInit();
    long RS2_PatternGenerator_Functions_Init(SCR* scr);
};

static inline RS2_PatternGenerator_vars* PGV(void* p) { return (RS2_PatternGenerator_vars*)p; }

// NONMATCHING: 99.6% stack slot order of the vector locals (pos/posInit/v38/v44) differs from original
void RS2_PatternGenerator_libs::VIF_List_Init() {
    SCR2CPP_Context ctx(m_scr);
    void* mdf = OBJ_MDFGet_C(m_obj, 0x2a, 0);
    PGV(m_vars)->vif = mdf;
    long nv = VIF_NumberVisualsGet_C((VIF*)PGV(m_vars)->vif);
    PGV(m_vars)->numVisuals = nv;
    for (long i = 0; i < 0x32; i++) {
        if (PGV(m_vars)->handles[i] != 0) {
            PGV(m_vars)->count++;
            RS2_PatternGenerator_vars* v = PGV(m_vars);
            if (v->flag == 0) {
                if (!(MTH_FloatRand_C(0.0f, 1.0f) >= v->prob)) {
                    continue;
                }
            }
            vector sight2;
            vector sight;
            OBJ_SightGet_C((OBJ*)v->handles[i], &sight);
            sight2.x = sight.x;
            sight2.y = sight.y;
            sight2.z = sight.z;
            float r = MTH_FloatRand_C(PGV(m_vars)->rndA, PGV(m_vars)->rndB);
            vector scale(r, r, r);
            vector v14(0.0f, 0.0f, 1.0f);
            vector posInit;
            OBJ_PosInitGet_C(m_obj, &posInit);
            vector pos;
            OBJ_PosGet_C((OBJ*)PGV(m_vars)->handles[i], &pos);
            vector v38(pos.x - posInit.x, pos.y - posInit.y, pos.z - posInit.z);
            vector v44;
            MTH_VecGlobalToLocal_C(m_obj, &v38, &v44);
            long idx = MTH_IntRand_C(0, PGV(m_vars)->numVisuals);
            VIF_AddMatrixScale_C((VIF*)PGV(m_vars)->vif, idx, &v44, &sight2, &v14, &scale);
        }
    }
}

long RS2_PatternGenerator_libs::CB_Destroy(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

long RS2_PatternGenerator_libs::TRIGGER_CB_Destroy(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_PatternGenerator_libs*)self)->CB_Destroy(stk);
}

RS2_PatternGenerator_libs::RS2_PatternGenerator_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_functionsInit = RS2_PatternGenerator_Functions_Init(scr);
}

RS2_PatternGenerator_libs::~RS2_PatternGenerator_libs() {}

void RS2_PatternGenerator_libs::StaticInit() {
    RS2_PatternGenerator_Functions_StaticInit();
}

void RS2_PatternGenerator_libs::Init(SCR* scr) {
    m_functionsInit = RS2_PatternGenerator_Functions_Init(scr);
}

void RS2_PatternGenerator_libs::RS2_PatternGenerator_Functions_StaticInit() {}

long RS2_PatternGenerator_libs::RS2_PatternGenerator_Functions_Init(SCR* scr) {
    return 0;
}
