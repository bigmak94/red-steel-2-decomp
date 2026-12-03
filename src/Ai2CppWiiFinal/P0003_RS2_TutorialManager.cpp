#include "ai2cpp/scr2cpp.h"

struct SCR_tt_Function_;
void SCR_TrackCurChange_C(SCR_tt_Function_* fn);
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);
extern SCR_tt_Function_* lbl_1_bss_14;
struct RS2_TutorialTbl_ { void* a; void* b; void* c; };
extern RS2_TutorialTbl_ lbl_1_bss_10;

class RS2_TutorialManager_libs : public SCR2CPP_BaseModel {
public:
    char m_libsPad[0x24];
    RS2_TutorialManager_libs(SCR* scr);
    ~RS2_TutorialManager_libs();
    static void StaticInit();
    void Init(SCR* scr);
};

class RS2_TutorialManager : public RS2_TutorialManager_libs {
public:
    void* m_vars;        // 0x2c
    void* m_initVars;    // 0x30
    void* m_staticVars;  // 0x34

    RS2_TutorialManager(SCR* scr);
    ~RS2_TutorialManager();
    static RS2_TutorialManager* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    long _RS2_TutorialManager_Init();
    long _RS2_TutorialManager_Loop();
    static long TRACK_RS2_TutorialManager_Init(void* self, unsigned long);
    static long TRACK_RS2_TutorialManager_Loop(void* self, unsigned long);
    virtual Quest_LIB* Cast_Quest_LIB() {}
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Message_LIB* Cast_Message_LIB() {}
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() {}
    virtual Damage_LIB* Cast_Damage_LIB() {}
};

long RS2_TutorialManager::_RS2_TutorialManager_Init() {
    SCR_TrackCurChange_C(lbl_1_bss_14);
    return 2;
}

long RS2_TutorialManager::TRACK_RS2_TutorialManager_Init(void*, unsigned long) {
    SCR_TrackCurChange_C(lbl_1_bss_14);
    return 2;
}

long RS2_TutorialManager::TRACK_RS2_TutorialManager_Loop(void* self, unsigned long) {
    return ((RS2_TutorialManager*)self)->_RS2_TutorialManager_Loop();
}

RS2_TutorialManager::RS2_TutorialManager(SCR* scr) : RS2_TutorialManager_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_TutorialManager::~RS2_TutorialManager() {}

RS2_TutorialManager* RS2_TutorialManager::Create(SCR* scr) {
    return new RS2_TutorialManager(scr);
}

// NONMATCHING: 75% libs call / address computation scheduling differs; global access order not reproduced
#pragma push
#pragma opt_propagation off
void RS2_TutorialManager::StaticInit() {
    RS2_TutorialTbl_* t = &lbl_1_bss_10;
    RS2_TutorialManager_libs::StaticInit();
    unsigned long hi = 0x7e30;
    t->c = LOA_pt_KeySearchRealAddress((hi << 16) + 0x5cce, 0);
    t->b = LOA_pt_KeySearchRealAddress((hi << 16) + 0x5cc2, 0);
    t->a = LOA_pt_KeySearchRealAddress(0x4d315097, 0);
}
#pragma pop

void RS2_TutorialManager::Init(SCR* scr) {}
