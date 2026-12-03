#include "ai2cpp/interfaces.h"

struct SCR_tt_Function_;
struct ACT;
long SCR_TrackCurStop_C();
void OBJ_ControlApplySet_C(OBJ* o, long v);
OBJ* OBJ_MDFGet_C(OBJ* o, long a, long b);
long ACT_CurFinished_C(ACT* a);
long MTH_IntRand_C(long a, long b);
void ACT_CurSet_C(ACT* a, long b, long c);
void SCR_TrackChange_C(long a, SCR_tt_Function_* f);
void* LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);

static void* lbl_1_bss_638;

class RS2_SafePlace_Character_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_RS2_SafePlace_Character_Functions_Init_14;   // 0x14
    RS2_SafePlace_Character_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_SafePlace_Character_libs();
};

class RS2_SafePlace_Character : public RS2_SafePlace_Character_libs {
public:
    void* m_vars;   // 0x18
    void* m_initVars;   // 0x1C
    void* m_staticVars;   // 0x20
    RS2_SafePlace_Character(SCR* scr);
    static RS2_SafePlace_Character* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    long _RS2_SafePlace_Character_Loop();
    long _RS2_SafePlace_Character_Init();
    static long TRACK_RS2_SafePlace_Character_Loop(void* self, unsigned long);
    static long TRACK_RS2_SafePlace_Character_Init(void* self, unsigned long);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_SafePlace_Character();
};

struct SafePlaceInitVars {
    long f0;
    long f4;
    void* f8;
};

// NONMATCHING: 97.7% scheduling of the ACT_CurSet_C arguments (m_initVars reload placed early)
// _RS2_SafePlace_Character_Loop__23RS2_SafePlace_CharacterFv
long RS2_SafePlace_Character::_RS2_SafePlace_Character_Loop() {
    if (((SafePlaceInitVars*)m_initVars)->f0 <= 0) {
        SCR_TrackCurStop_C();
        OBJ_ControlApplySet_C(m_obj, 0);
    }
    if (((SafePlaceInitVars*)m_initVars)->f8 == 0) {
        ((SafePlaceInitVars*)m_initVars)->f8 = OBJ_MDFGet_C(m_obj, 0xf, ((SafePlaceInitVars*)m_initVars)->f4);
        if (((SafePlaceInitVars*)m_initVars)->f8 == 0) {
            SCR_TrackCurStop_C();
            OBJ_ControlApplySet_C(m_obj, 0);
        }
    } else {
        if (ACT_CurFinished_C((ACT*)((SafePlaceInitVars*)m_initVars)->f8)) {
            ACT_CurSet_C((ACT*)((SafePlaceInitVars*)m_initVars)->f8,
                         MTH_IntRand_C(0, ((SafePlaceInitVars*)m_initVars)->f0 * 10) / 10, 1);
        }
    }
    return 2;
}

// _RS2_SafePlace_Character_Init__23RS2_SafePlace_CharacterFv
long RS2_SafePlace_Character::_RS2_SafePlace_Character_Init() {
    SCR_TrackChange_C(0, (SCR_tt_Function_*)lbl_1_bss_638);
    return 2;
}

// TRACK_RS2_SafePlace_Character_Loop__23RS2_SafePlace_CharacterFPvUl
long RS2_SafePlace_Character::TRACK_RS2_SafePlace_Character_Loop(void* self, unsigned long) {
    return ((RS2_SafePlace_Character*)self)->_RS2_SafePlace_Character_Loop();
}

// TRACK_RS2_SafePlace_Character_Init__23RS2_SafePlace_CharacterFPvUl
long RS2_SafePlace_Character::TRACK_RS2_SafePlace_Character_Init(void* self, unsigned long) {
    SCR_TrackChange_C(0, (SCR_tt_Function_*)lbl_1_bss_638);
    return 2;
}

// __ct__23RS2_SafePlace_CharacterFP3SCR
RS2_SafePlace_Character::RS2_SafePlace_Character(SCR* scr) : RS2_SafePlace_Character_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__23RS2_SafePlace_CharacterFv
RS2_SafePlace_Character::~RS2_SafePlace_Character() {}

// Create__23RS2_SafePlace_CharacterFP3SCR
RS2_SafePlace_Character* RS2_SafePlace_Character::Create(SCR* scr) {
    return new RS2_SafePlace_Character(scr);
}

// StaticInit__23RS2_SafePlace_CharacterFv
void RS2_SafePlace_Character::StaticInit() {
    RS2_SafePlace_Character_libs::StaticInit();
    lbl_1_bss_638 = LOA_pt_KeySearchRealAddress(0x083104B0, 0);
}

// Init__23RS2_SafePlace_CharacterFP3SCR
void RS2_SafePlace_Character::Init(SCR* scr) {}

// Cast_Damage_LIB__23RS2_SafePlace_CharacterFv
Damage_LIB* RS2_SafePlace_Character::Cast_Damage_LIB() {}
// Cast_CheckPoint_LIB__23RS2_SafePlace_CharacterFv
CheckPoint_LIB* RS2_SafePlace_Character::Cast_CheckPoint_LIB() {}
// Cast_Message_LIB__23RS2_SafePlace_CharacterFv
Message_LIB* RS2_SafePlace_Character::Cast_Message_LIB() {}
// Cast_Ingredient_LIB__23RS2_SafePlace_CharacterFv
Ingredient_LIB* RS2_SafePlace_Character::Cast_Ingredient_LIB() {}
// Cast_Quest_LIB__23RS2_SafePlace_CharacterFv
Quest_LIB* RS2_SafePlace_Character::Cast_Quest_LIB() {}
