#include "ai2cpp/interfaces.h"

float TIME_GetDT_C();
struct SCR_tt_Function_;
void SCR_TrackCurChangeNow_C(SCR_tt_Function_* f);
long LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);

// raw field access (offsets verified from asm)
#define BGL(p, off) (*(long*)((char*)(p) + (off)))
#define BGF(p, off) (*(float*)((char*)(p) + (off)))
#define BGP(p, off) (*(void**)((char*)(p) + (off)))

class RS2_BackgroundGenerator_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_RS2_BackgroundGenerator_Proc_Init_14;   // 0x14
    void* m_RS2_BackgroundGenerator_Commands_Init_18;   // 0x18
    RS2_BackgroundGenerator_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_BackgroundGenerator_libs();
    long BackGen_ActiveIdGet(long);
    void BackGen_NewSpawnCheck(long, long);
    object BackGen_NewSpawnGaoGet(long);
    vector BackGen_NewSpawnPosGet(long);
    void BackGen_SpawnCreate(long, float);
    void BackGen_SpawnListInit(long);
    void BackGen_SpawnListUpdate(long, float);
    void BackGen_SpawnUpdate(long, long, float);
    void BackGen_Update(float);
    long RS2_BackgroundGenerator_Commands_Init(SCR*);
    static void RS2_BackgroundGenerator_Commands_StaticInit();
    long RS2_BackgroundGenerator_Proc_Init(SCR*);
    static void RS2_BackgroundGenerator_Proc_StaticInit();
    long TExec_BackGen_PoolActiveSet(ViD_tt_Stock_&);
    static long TRIGGER_TExec_BackGen_PoolActiveSet(void*, ViD_tt_Stock_&);
};

// Model class: 0x30 bytes (own fields at 0x1C..0x28, Root at 0x28).
#pragma push
#pragma warning off (10184)   // "return value expected": Cast_* overrides are bare blr
class RS2_BackgroundGenerator : public RS2_BackgroundGenerator_libs {
public:
    void* m_vars;   // 0x1C
    void* m_initVars;   // 0x20
    void* m_staticVars;   // 0x24
    RS2_BackgroundGenerator(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB() {}
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() {}
    virtual Message_LIB* Cast_Message_LIB() {}
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Quest_LIB* Cast_Quest_LIB() {}
    virtual ~RS2_BackgroundGenerator();
    static RS2_BackgroundGenerator* Create(SCR* scr);
    static long TRACK_RS2_BackgroundGenerator_Init(void* self, unsigned long);
    static long TRACK_RS2_BackgroundGenerator_Loop(void* self, unsigned long);
    long _RS2_BackgroundGenerator_Init();
    long _RS2_BackgroundGenerator_Loop();
};
#pragma pop

static long lbl_1_bss_AB8;

RS2_BackgroundGenerator::RS2_BackgroundGenerator(SCR* scr) : RS2_BackgroundGenerator_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_BackgroundGenerator::~RS2_BackgroundGenerator() {}

RS2_BackgroundGenerator* RS2_BackgroundGenerator::Create(SCR* scr) {
    return new RS2_BackgroundGenerator(scr);
}

void RS2_BackgroundGenerator::StaticInit() {
    RS2_BackgroundGenerator_libs::StaticInit();
    lbl_1_bss_AB8 = LOA_pt_KeySearchRealAddress(0xbb300b72, 0);
}

void RS2_BackgroundGenerator::Init(SCR* scr) {}

// NONMATCHING: 94.7% loop compare/counter placement
long RS2_BackgroundGenerator::_RS2_BackgroundGenerator_Init() {
    long i = 0;
    do {
        if (BGP((char*)m_vars + i * 0x44, 0x30) == 0) break;
        BackGen_SpawnListInit(i);
        BGL(m_initVars, 0xdf0) = BGL(m_initVars, 0xdf0) + 1;
        i++;
    } while (i < 10);
    BackGen_Update(BGF(m_initVars, 0x2ac));
    SCR_TrackCurChangeNow_C((SCR_tt_Function_*)lbl_1_bss_AB8);
    return 5;
}

long RS2_BackgroundGenerator::TRACK_RS2_BackgroundGenerator_Init(void* self, unsigned long) {
    return ((RS2_BackgroundGenerator*)self)->_RS2_BackgroundGenerator_Init();
}

long RS2_BackgroundGenerator::TRACK_RS2_BackgroundGenerator_Loop(void* self, unsigned long) {
    return ((RS2_BackgroundGenerator*)self)->_RS2_BackgroundGenerator_Loop();
}

long RS2_BackgroundGenerator::_RS2_BackgroundGenerator_Loop() {
    BackGen_Update(BGF(m_vars, 0) * TIME_GetDT_C());
    return 2;
}

