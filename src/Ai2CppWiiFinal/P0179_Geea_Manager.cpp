#include "ai2cpp/interfaces.h"

struct SCR_tt_Function_;
float TIME_GetDT_C();
void SCR_TrackCurChangeNow_C(SCR_tt_Function_* fn);
long LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);

class Geea_Manager_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;          // 0x8
    void* m_initVars;      // 0xC
    void* m_staticVars;    // 0x10
    long m_publicInit;     // 0x14
    long m_functionsInit;  // 0x18
    long m_ticketInit;     // 0x1C
    long m_tnfsInit;       // 0x20
    long m_soundInit;      // 0x24
    long m_cheatInit;      // 0x28
    Geea_Manager_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~Geea_Manager_libs();
    void GeeaManager_Init();
    long Geea_Manager_Function_TNFS_Delayed_AllowToShoot();
};

class Geea_Manager : public Geea_Manager_libs {
public:
    void* m_vars;          // 0x2C
    void* m_initVars;      // 0x30
    void* m_staticVars;    // 0x34
    // own part ends at 0x38 (virtual Root starts there in a standalone object)
    Geea_Manager(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB() {}
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() {}
    virtual Message_LIB* Cast_Message_LIB() {}
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Quest_LIB* Cast_Quest_LIB() {}
    virtual ~Geea_Manager();
    static Geea_Manager* Create(SCR* scr);
    static long TRACK_Geea_Manager_Track_Init(void* self, unsigned long);
    static long TRACK_Geea_Manager_Track(void* self, unsigned long);
    long _Geea_Manager_Track_Init();
    long _Geea_Manager_Track();
};

// static (bss) variable, set by StaticInit and read by the track init
static long lbl_1_bss_608;

long Geea_Manager::_Geea_Manager_Track() {
    void* iv = m_initVars;
    float dt = TIME_GetDT_C();
    *(float*)((char*)iv + 0x2cc) += dt;
    Geea_Manager_Function_TNFS_Delayed_AllowToShoot();
    return 2;
}
long Geea_Manager::_Geea_Manager_Track_Init() {
    GeeaManager_Init();
    SCR_TrackCurChangeNow_C((SCR_tt_Function_*)lbl_1_bss_608);
    return 5;
}
long Geea_Manager::TRACK_Geea_Manager_Track(void* self, unsigned long) {
    return ((Geea_Manager*)self)->_Geea_Manager_Track();
}
long Geea_Manager::TRACK_Geea_Manager_Track_Init(void* self, unsigned long) {
    ((Geea_Manager*)self)->GeeaManager_Init();
    SCR_TrackCurChangeNow_C((SCR_tt_Function_*)lbl_1_bss_608);
    return 5;
}
Geea_Manager::Geea_Manager(SCR* scr) : Geea_Manager_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}
Geea_Manager::~Geea_Manager() {}
Geea_Manager* Geea_Manager::Create(SCR* scr) { return new Geea_Manager(scr); }
void Geea_Manager::StaticInit() {
    Geea_Manager_libs::StaticInit();
    lbl_1_bss_608 = LOA_pt_KeySearchRealAddress(0xa9300110, 0);
}
void Geea_Manager::Init(SCR* scr) {}
