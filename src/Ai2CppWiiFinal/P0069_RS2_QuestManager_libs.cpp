#include "ai2cpp/interfaces.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

struct ViD_tt_Stock_;

long SCR_ObjMe_C();
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);
extern void* lbl_1_bss_2D8;

struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }

class RS2_Spawner_Player_libs {
public:
    long Spawner_Get_FirstQuestTierUnlocked();
};

class RS2_QuestManager_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_vars;          // 0xC
    void* m_initVars;      // 0x10
    void* m_staticVars;    // 0x14
    long m_subInit[7];     // 0x18..0x33: results of the sub Init calls
    RS2_QuestManager_libs(SCR* scr);
    virtual ~RS2_QuestManager_libs();
    virtual void Actor_CheckpointExchange(long* data, long mode);
    virtual long Actor_CheckpointPersistancy();

    long TExec_QuestManager_QuestUpdate(ViD_tt_Stock_& stk);
    long TExec_QuestManager_CompleteQuest(ViD_tt_Stock_& stk);
    long TExec_QuestManager_ObjectiveStart(ViD_tt_Stock_& stk);
    long TExec_QuestManager_ObjectiveUpdate(ViD_tt_Stock_& stk);
    long TExec_QuestManager_ObjectiveVerbose(ViD_tt_Stock_& stk);
    long TExec_QuestManager_UnlockSafePlaceVideo(ViD_tt_Stock_& stk);
    long TExec_QuestManager_AdvanceToQuest(ViD_tt_Stock_& stk);
    long TExec_QuestManager_SetDefaultSafePlace(ViD_tt_Stock_& stk);
    long TExec_QuestManager_SetDefaultObjectiveVerbose(ViD_tt_Stock_& stk);

    static void QuestManager_QuestQueries_StaticInit();
    static void QuestManager_Base_StaticInit();
    static void QuestManager_Public_StaticInit();
    static void RS2_QuestManager_Objectives_StaticInit();
    long QuestManager_QuestQueries_Init(SCR* scr);
    long QuestManager_Base_Init(SCR* scr);
    long QuestManager_Public_Init(SCR* scr);
    long RS2_QuestManager_Objectives_Init(SCR* scr);

    static void QuestManager_Callbacks_StaticInit();
    long QuestManager_Callbacks_Init(SCR* scr);
    static void QuestManager_Checkpoints_StaticInit();
    long QuestManager_Checkpoints_Init(SCR* scr);
    long QuestManager_FirstInit(ViD_tt_Stock_& stk);
    long QuestManager_LastInit(ViD_tt_Stock_& stk);
    long QuestManager_GetMaxTier();
    static long TRIGGER_TExec_QuestManager_QuestUpdate(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_QuestManager_CompleteQuest(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_QuestManager_ObjectiveStart(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_QuestManager_ObjectiveUpdate(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_QuestManager_ObjectiveVerbose(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_QuestManager_UnlockSafePlaceVideo(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_QuestManager_AdvanceToQuest(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_QuestManager_SetDefaultSafePlace(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_QuestManager_SetDefaultObjectiveVerbose(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_QuestManager_FirstInit(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_QuestManager_LastInit(void* self, ViD_tt_Stock_& stk);
    static void QuestManager_InitCallback_StaticInit();
    long QuestManager_InitCallback_Init(SCR* scr);

    static void StaticInit();
    void Init(SCR* scr);
};

// TExec_* trigger wrappers (tail calls into the non-trigger methods).

long RS2_QuestManager_libs::TRIGGER_TExec_QuestManager_QuestUpdate(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_QuestManager_libs*)self)->TExec_QuestManager_QuestUpdate(stk);
}

long RS2_QuestManager_libs::TRIGGER_TExec_QuestManager_CompleteQuest(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_QuestManager_libs*)self)->TExec_QuestManager_CompleteQuest(stk);
}

long RS2_QuestManager_libs::TRIGGER_TExec_QuestManager_ObjectiveStart(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_QuestManager_libs*)self)->TExec_QuestManager_ObjectiveStart(stk);
}

long RS2_QuestManager_libs::TRIGGER_TExec_QuestManager_ObjectiveUpdate(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_QuestManager_libs*)self)->TExec_QuestManager_ObjectiveUpdate(stk);
}

long RS2_QuestManager_libs::TRIGGER_TExec_QuestManager_ObjectiveVerbose(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_QuestManager_libs*)self)->TExec_QuestManager_ObjectiveVerbose(stk);
}

long RS2_QuestManager_libs::TRIGGER_TExec_QuestManager_UnlockSafePlaceVideo(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_QuestManager_libs*)self)->TExec_QuestManager_UnlockSafePlaceVideo(stk);
}

long RS2_QuestManager_libs::TRIGGER_TExec_QuestManager_AdvanceToQuest(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_QuestManager_libs*)self)->TExec_QuestManager_AdvanceToQuest(stk);
}

long RS2_QuestManager_libs::TRIGGER_TExec_QuestManager_SetDefaultSafePlace(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_QuestManager_libs*)self)->TExec_QuestManager_SetDefaultSafePlace(stk);
}

long RS2_QuestManager_libs::TRIGGER_TExec_QuestManager_SetDefaultObjectiveVerbose(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_QuestManager_libs*)self)->TExec_QuestManager_SetDefaultObjectiveVerbose(stk);
}

// NONMATCHING: 98.1% loop register allocation (offset/data/shift temps swapped); loop shapes tried, none fixed it
void RS2_QuestManager_libs::Actor_CheckpointExchange(long* data, long mode) {
    SCR2CPP_Context ctx(m_scr);
    if (mode != 0) {
        long off = 0;
        for (long i = 0; i < 5; i++) {
            *(long*)((char*)m_initVars + 0x290 + off) = (((long)data[0] >> (0x1c - off)) & 0xF) - 1;
            off += 4;
        }
        FLD(long, m_initVars, 0x3c) = (unsigned long)data[1] >> 29;
        FLD(long, m_initVars, 0x5c) = ((unsigned long)data[1] >> 28) & 1;
        FLD(long, m_initVars, 0x0) = ((unsigned long)data[1] >> 25) & 7;
    } else {
        long off = 0;
        for (long i = 0; i < 5; i++) {
            data[0] |= ((FLD(long, m_initVars, 0x290 + off) + 1) & 0xF) << (0x1c - off);
            off += 4;
        }
        data[1] |= (FLD(long, m_initVars, 0x3c) & 7) << 29;
        data[1] |= (FLD(long, m_initVars, 0x5c) & 1) << 28;
        data[1] |= (FLD(long, m_initVars, 0x0) & 7) << 25;
    }
    // PopContext emitted by the guard
}

long RS2_QuestManager_libs::Actor_CheckpointPersistancy() {
    SCR2CPP_Context ctx(m_scr);
    return 3;
}

long RS2_QuestManager_libs::QuestManager_FirstInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    void* mdf = OBJ_MDFGet_C((OBJ*)lbl_1_bss_2D8, 0, 0);
    FLD(void*, SCR_go_GetUniverseInit(), 0x13e94) = mdf;
    FLD(float, m_initVars, 0x3e8) = -1.0f;
    return 0;
}

long RS2_QuestManager_libs::QuestManager_LastInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, m_initVars, 0x5c) = ((RS2_Spawner_Player_libs*)SCR_go_GetNativeObject(
        (SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e68)))->Spawner_Get_FirstQuestTierUnlocked();
    FLD(long, m_initVars, 0x3c) = 0;
    QuestManager_GetMaxTier();
    ((CheckPoint_LIB*)this)->Actor_UpdateDataFromLastCheckpoint(ObjMe());
    return 0;
}

long RS2_QuestManager_libs::TRIGGER_QuestManager_FirstInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_QuestManager_libs*)self)->QuestManager_FirstInit(stk);
}

long RS2_QuestManager_libs::TRIGGER_QuestManager_LastInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_QuestManager_libs*)self)->QuestManager_LastInit(stk);
}

RS2_QuestManager_libs::RS2_QuestManager_libs(SCR* scr) {
    CheckPoint_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

RS2_QuestManager_libs::~RS2_QuestManager_libs() {}

void RS2_QuestManager_libs::StaticInit() {
    QuestManager_QuestQueries_StaticInit();
    QuestManager_Base_StaticInit();
    QuestManager_Public_StaticInit();
    RS2_QuestManager_Objectives_StaticInit();
    QuestManager_Callbacks_StaticInit();
    QuestManager_Checkpoints_StaticInit();
    QuestManager_InitCallback_StaticInit();
}

void RS2_QuestManager_libs::Init(SCR* scr) {
    m_subInit[0] = QuestManager_QuestQueries_Init(scr);
    m_subInit[1] = QuestManager_Base_Init(scr);
    m_subInit[2] = QuestManager_Public_Init(scr);
    m_subInit[3] = RS2_QuestManager_Objectives_Init(scr);
    m_subInit[4] = QuestManager_Callbacks_Init(scr);
    m_subInit[5] = QuestManager_Checkpoints_Init(scr);
    m_subInit[6] = QuestManager_InitCallback_Init(scr);
}

void RS2_QuestManager_libs::QuestManager_Callbacks_StaticInit() {}

long RS2_QuestManager_libs::QuestManager_Callbacks_Init(SCR* scr) {
    return 0;
}

void RS2_QuestManager_libs::QuestManager_Checkpoints_StaticInit() {}

long RS2_QuestManager_libs::QuestManager_Checkpoints_Init(SCR* scr) {
    return 0;
}

void RS2_QuestManager_libs::QuestManager_InitCallback_StaticInit() {
    lbl_1_bss_2D8 = LOA_pt_KeySearchRealAddress(0x1d300193, 0);
}

long RS2_QuestManager_libs::QuestManager_InitCallback_Init(SCR* scr) {
    return 0;
}

