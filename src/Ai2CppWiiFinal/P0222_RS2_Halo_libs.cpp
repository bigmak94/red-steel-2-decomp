// Packet P0222 - RS2_Halo_libs
#include "ai2cpp/interfaces.h"

struct SCR_tt_Function_;
struct MDF;

void OBJ_ScaleSet_C(OBJ* o, float x, float y, float z);
void OBJ_ControlRenderSet_C(OBJ* o, long v);
void MDF_ControlApplySet_C(MDF* m, long v);
void SCR_TrackChange_C(long, SCR_tt_Function_* f);
void* LOA_pt_KeySearchRealAddress(unsigned long, unsigned long);

static void* lbl_1_bss_7CC;
static void* lbl_1_bss_7C8;

class RS2_Halo_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_Halo_Functions_Init_14;   // 0x14
    void* m_Halo_Public_Init_18;   // 0x18
    RS2_Halo_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Halo_libs();
    long Halo_Functions_Init(SCR*);
    static void Halo_Functions_StaticInit();
    void Halo_Hide();
    long Halo_Public_Init(SCR*);
    static void Halo_Public_StaticInit();
    void Halo_Show();
};

struct RS2_Halo_vars_ { char pad[4]; float f4; };

void RS2_Halo_libs::Halo_Show() {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_Halo_vars_*)m_vars)->f4 = 0.0f;
    OBJ_ScaleSet_C(m_obj, 1.0f, 1.0f, 0.0f);
    OBJ_ControlRenderSet_C(m_obj, 1);
    MDF_ControlApplySet_C((MDF*)m_scr, 1);
    SCR_TrackChange_C(0, (SCR_tt_Function_*)lbl_1_bss_7C8);
}

void RS2_Halo_libs::Halo_Hide() {
    SCR2CPP_Context ctx(m_scr);
    MDF_ControlApplySet_C((MDF*)m_scr, 1);
    SCR_TrackChange_C(0, (SCR_tt_Function_*)lbl_1_bss_7CC);
}

RS2_Halo_libs::RS2_Halo_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_Halo_Functions_Init_14 = (void*)Halo_Functions_Init(scr);
    m_Halo_Public_Init_18 = (void*)Halo_Public_Init(scr);
}

RS2_Halo_libs::~RS2_Halo_libs() {}

void RS2_Halo_libs::StaticInit() {
    Halo_Functions_StaticInit();
    Halo_Public_StaticInit();
}

void RS2_Halo_libs::Init(SCR* scr) {
    m_Halo_Functions_Init_14 = (void*)Halo_Functions_Init(scr);
    m_Halo_Public_Init_18 = (void*)Halo_Public_Init(scr);
}

void RS2_Halo_libs::Halo_Functions_StaticInit() {
    lbl_1_bss_7CC = LOA_pt_KeySearchRealAddress(0x1d30110a, 0);
    lbl_1_bss_7C8 = LOA_pt_KeySearchRealAddress(0x1d301106, 0);
}

long RS2_Halo_libs::Halo_Functions_Init(SCR*) {
    return 0;
}

void RS2_Halo_libs::Halo_Public_StaticInit() {}

long RS2_Halo_libs::Halo_Public_Init(SCR*) {
    return 0;
}
