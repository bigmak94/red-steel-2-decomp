#include "ai2cpp/interfaces.h"

struct SCR_tt_Function_;
struct ViD_tt_Stock_;

void* LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);
void OBJ_ControlApplySet_C(OBJ* o, long v);
void SCR_TrackCurChangeNow_C(SCR_tt_Function_* f);

static SCR_tt_Function_* lbl_1_bss_C80;

class Geea_Repulseur_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_Geea_Repulseur_Functions_Init_14;   // 0x14
    Geea_Repulseur_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~Geea_Repulseur_libs();
    long Geea_Repulseur_Functions_Init(SCR*);
    static void Geea_Repulseur_Functions_StaticInit();
    long Geea_Repulseur_Initialize();
    void Geea_Repulseur_Update();
    long TExec_Geea_Repulseur_Activate(ViD_tt_Stock_&);
    long TExec_Geea_Repulseur_UnActivate(ViD_tt_Stock_&);
    static long TRIGGER_TExec_Geea_Repulseur_Activate(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Geea_Repulseur_UnActivate(void*, ViD_tt_Stock_&);
};

#pragma push
#pragma warning off (10184)
class Geea_Repulseur : public Geea_Repulseur_libs {
public:
    void* m_vars;   // 0x18
    void* m_initVars;   // 0x1C
    void* m_staticVars;   // 0x20
    Geea_Repulseur(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB() {}
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() {}
    virtual Message_LIB* Cast_Message_LIB() {}
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Quest_LIB* Cast_Quest_LIB() {}
    virtual ~Geea_Repulseur();
    static Geea_Repulseur* Create(SCR*);
    static long TRACK_Geea_Repulseur_Init(void*, unsigned long);
    static long TRACK_Geea_Repulseur_Update(void*, unsigned long);
    long _Geea_Repulseur_Init();
    long _Geea_Repulseur_Update();
};
#pragma pop

long Geea_Repulseur::_Geea_Repulseur_Init() {
    if (Geea_Repulseur_Initialize()) {
        SCR_TrackCurChangeNow_C(lbl_1_bss_C80);
        return 5;
    }
    OBJ_ControlApplySet_C(m_obj, 0);
    return 2;
}

long Geea_Repulseur::_Geea_Repulseur_Update() {
    Geea_Repulseur_Update();
    return 2;
}

long Geea_Repulseur::TRACK_Geea_Repulseur_Init(void* self, unsigned long) {
    return ((Geea_Repulseur*)self)->_Geea_Repulseur_Init();
}

long Geea_Repulseur::TRACK_Geea_Repulseur_Update(void* self, unsigned long) {
    ((Geea_Repulseur_libs*)self)->Geea_Repulseur_Update();
    return 2;
}

Geea_Repulseur::Geea_Repulseur(SCR* scr) : Geea_Repulseur_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

Geea_Repulseur::~Geea_Repulseur() {}

Geea_Repulseur* Geea_Repulseur::Create(SCR* scr) {
    return new Geea_Repulseur(scr);
}

void Geea_Repulseur::StaticInit() {
    Geea_Repulseur_libs::StaticInit();
    lbl_1_bss_C80 = (SCR_tt_Function_*)LOA_pt_KeySearchRealAddress(0x09300C33, 0);
}

void Geea_Repulseur::Init(SCR* scr) {}
