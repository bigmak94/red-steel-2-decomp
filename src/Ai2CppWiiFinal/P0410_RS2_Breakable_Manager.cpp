#include "ai2cpp/interfaces.h"

struct BM_Vars {
    unsigned long entries[100];   // 0x000
    long cursor;                  // 0x190
    long count;                   // 0x194
};

class RS2_Breakable_Manager_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_Breakable_Manager_Functions_Init_14;   // 0x14
    void* m_Breakable_Manager_Public_Init_18;   // 0x18
    RS2_Breakable_Manager_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Breakable_Manager_libs();
    void BreakableManager_RegisterBreakable(object);
    void BreakableManager_UnregisterBreakableByIndex(long);
    void BreakableManager_UnregisterBreakableByObj(object);
    void BreakableManager_Update();
    long Breakable_Manager_Functions_Init(SCR*);
    static void Breakable_Manager_Functions_StaticInit();
    long Breakable_Manager_Public_Init(SCR*);
    static void Breakable_Manager_Public_StaticInit();
};

class RS2_Breakable_Manager : public RS2_Breakable_Manager_libs {
public:
    void* m_vars;   // 0x1C
    void* m_initVars;   // 0x20
    void* m_staticVars;   // 0x24
    RS2_Breakable_Manager(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Breakable_Manager();
    static RS2_Breakable_Manager* Create(SCR*);
    static long TRACK_Breakable_Manager_Init(void*, unsigned long);
    static long TRACK_Breakable_Manager_Loop(void*, unsigned long);
    long _Breakable_Manager_Init();
    long _Breakable_Manager_Loop();
};

struct SCR_tt_Function_;
void SCR_TrackCurChange_C(SCR_tt_Function_* f);
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);

static SCR_tt_Function_* lbl_1_bss_1050;

// _Breakable_Manager_Loop__21RS2_Breakable_ManagerFv
long RS2_Breakable_Manager::_Breakable_Manager_Loop() {
    BreakableManager_Update();
    return 2;
}

// _Breakable_Manager_Init__21RS2_Breakable_ManagerFv
long RS2_Breakable_Manager::_Breakable_Manager_Init() {
    ((BM_Vars*)m_vars)->cursor = 0x1d;
    SCR_TrackCurChange_C(lbl_1_bss_1050);
    return 2;
}

// TRACK_Breakable_Manager_Loop__21RS2_Breakable_ManagerFPvUl
long RS2_Breakable_Manager::TRACK_Breakable_Manager_Loop(void* self, unsigned long) {
    return ((RS2_Breakable_Manager*)self)->_Breakable_Manager_Loop();
}

// TRACK_Breakable_Manager_Init__21RS2_Breakable_ManagerFPvUl
long RS2_Breakable_Manager::TRACK_Breakable_Manager_Init(void* self, unsigned long) {
    return ((RS2_Breakable_Manager*)self)->_Breakable_Manager_Init();
}

// __ct__21RS2_Breakable_ManagerFP3SCR
RS2_Breakable_Manager::RS2_Breakable_Manager(SCR* scr) : RS2_Breakable_Manager_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__21RS2_Breakable_ManagerFv
RS2_Breakable_Manager::~RS2_Breakable_Manager() {}

// Create__21RS2_Breakable_ManagerFP3SCR
RS2_Breakable_Manager* RS2_Breakable_Manager::Create(SCR* scr) {
    return new RS2_Breakable_Manager(scr);
}

// StaticInit__21RS2_Breakable_ManagerFv
void RS2_Breakable_Manager::StaticInit() {
    RS2_Breakable_Manager_libs::StaticInit();
    lbl_1_bss_1050 = (SCR_tt_Function_*)LOA_pt_KeySearchRealAddress(0x0e305acd, 0);
}

// Init__21RS2_Breakable_ManagerFP3SCR
void RS2_Breakable_Manager::Init(SCR* scr) {}

// Cast_Quest_LIB__21RS2_Breakable_ManagerFv
#pragma push
#pragma warning off (10184)
Quest_LIB* RS2_Breakable_Manager::Cast_Quest_LIB() {}

// Cast_Ingredient_LIB__21RS2_Breakable_ManagerFv
Ingredient_LIB* RS2_Breakable_Manager::Cast_Ingredient_LIB() {}

// Cast_Message_LIB__21RS2_Breakable_ManagerFv
Message_LIB* RS2_Breakable_Manager::Cast_Message_LIB() {}

// Cast_CheckPoint_LIB__21RS2_Breakable_ManagerFv
CheckPoint_LIB* RS2_Breakable_Manager::Cast_CheckPoint_LIB() {}

// Cast_Damage_LIB__21RS2_Breakable_ManagerFv
Damage_LIB* RS2_Breakable_Manager::Cast_Damage_LIB() {}
#pragma pop
