#include "ai2cpp/interfaces.h"

struct ViD_tt_Stock_;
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

void OBJ_HieSetFather_C(OBJ* a, OBJ* b);
void* LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);
SCR_tt_Signal_ SCR_CreateSignal(SCR* s, char* n, long (*f)(void*, ViD_tt_Stock_&));
long SCR_CBAdd_C(SCR* scr, long n, SCR_tt_Signal_* sig);
void SCR_TrackCurChange_C(SCR_tt_Function_* f);
void SCR_TrackCurStop_C();

static void* lbl_1_bss_258;  // owned by this unit (was an extern label into the original .bss)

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

class RS2_PatternGenerator : public RS2_PatternGenerator_libs {
public:
    void* m_vars;            // 0x18
    void* m_initVars;        // 0x1C
    void* m_staticVars;      // 0x20
    RS2_PatternGenerator(SCR* scr);
    virtual ~RS2_PatternGenerator();
    static RS2_PatternGenerator* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    long _RS2_PatternGenerator_Init();
    long _RS2_PatternGenerator_Run();
    static long TRACK_RS2_PatternGenerator_Init(void* self, unsigned long);
    static long TRACK_RS2_PatternGenerator_Run(void* self, unsigned long);
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Damage_LIB* Cast_Damage_LIB();
};

// NONMATCHING: 99.6% original frame is 0x70 bytes (unknown extra locals), ours 0x20
long RS2_PatternGenerator::_RS2_PatternGenerator_Init() {
    VIF_List_Init();
    if (((RS2_PatternGenerator_vars*)m_vars)->father != 0) {
        OBJ_HieSetFather_C(m_obj, (OBJ*)((RS2_PatternGenerator_vars*)m_vars)->father);
    }
    SCR_tt_Signal_ sig;
    ((long (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(&sig, m_scr, "CB_Destroy", &RS2_PatternGenerator_libs::TRIGGER_CB_Destroy);
    SCR_CBAdd_C(m_scr, (0xe << 16) - 1, &sig);
    SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_258);
    return 2;
}

long RS2_PatternGenerator::_RS2_PatternGenerator_Run() {
    SCR_TrackCurStop_C();
    return 2;
}

long RS2_PatternGenerator::TRACK_RS2_PatternGenerator_Init(void* self, unsigned long) {
    return ((RS2_PatternGenerator*)self)->_RS2_PatternGenerator_Init();
}

long RS2_PatternGenerator::TRACK_RS2_PatternGenerator_Run(void* self, unsigned long) {
    SCR_TrackCurStop_C();
    return 2;
}

RS2_PatternGenerator::RS2_PatternGenerator(SCR* scr) : RS2_PatternGenerator_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_PatternGenerator::~RS2_PatternGenerator() {}

RS2_PatternGenerator* RS2_PatternGenerator::Create(SCR* scr) {
    return new RS2_PatternGenerator(scr);
}

void RS2_PatternGenerator::StaticInit() {
    RS2_PatternGenerator_libs::StaticInit();
    lbl_1_bss_258 = LOA_pt_KeySearchRealAddress(0x0E0099EB, 0);
}

void RS2_PatternGenerator::Init(SCR* scr) {}

Quest_LIB* RS2_PatternGenerator::Cast_Quest_LIB() {}
Ingredient_LIB* RS2_PatternGenerator::Cast_Ingredient_LIB() {}
Message_LIB* RS2_PatternGenerator::Cast_Message_LIB() {}
CheckPoint_LIB* RS2_PatternGenerator::Cast_CheckPoint_LIB() {}
Damage_LIB* RS2_PatternGenerator::Cast_Damage_LIB() {}
