#include "ai2cpp/interfaces.h"

struct SCR_tt_Signal_ { long a, b, c; char pad[0x54 - 12]; };

class RS2_LoadingManager_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_vars;        // 0xC
    void* m_initVars;    // 0x10
    void* m_staticVars;  // 0x14
    long m_chkInit;      // 0x18 (result of LoadingManager_Checkpoints_Init)
    long m_fnInit;       // 0x1C (result of RS2_LoadingManager_Functions_Init)
    long m_pubInit;      // 0x20 (result of RS2_LoadingManager_Public_Init)
    // own part ends at 0x24 (virtual Root starts there in a standalone object)
    RS2_LoadingManager_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_LoadingManager_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    // non-virtual members
    long LoadingManager_Checkpoints_Init(SCR*);
    static void LoadingManager_Checkpoints_StaticInit();
    long LoadingManager_CurrentLevelGet();
    long LoadingManager_FirstInit(ViD_tt_Stock_&);
    long LoadingManager_LastInit(ViD_tt_Stock_&);
    void LoadingMgr_SetBarksMode(long);
    void RS2_LoadingManager_AnticipateLastLoaded(unsigned long, long);
    void RS2_LoadingManager_CancelCurrentLoad(long, long);
    void RS2_LoadingManager_EnableAIStreaming(long);
    void RS2_LoadingManager_Flush(object);
    long RS2_LoadingManager_Functions_Init(SCR*);
    static void RS2_LoadingManager_Functions_StaticInit();
    long RS2_LoadingManager_GetLastLoaded();
    long RS2_LoadingManager_GetLoadedAIType(long);
    long RS2_LoadingManager_IsBarksMode();
    void RS2_LoadingManager_IsLoadingAboutToFinish();
    long RS2_LoadingManager_IsLoadingfinished();
    long RS2_LoadingManager_IsRunning();
    void RS2_LoadingManager_LoadGroupNoCB(unsigned long, unsigned long, long);
    void RS2_LoadingManager_LoadGroup(object, SCR_tt_Signal_, unsigned long, long, unsigned long, long);
    long RS2_LoadingManager_ManagerCallback(ViD_tt_Stock_&);
    long RS2_LoadingManager_Public_Init(SCR*);
    static void RS2_LoadingManager_Public_StaticInit();
    void RS2_LoadingManager_RegisterMasksSetup(SCR_tt_Signal_, long);
    void RS2_LoadingManager_RegisterWeaponMasks(long);
    void RS2_LoadingManager_RequestSaveAfterfirstLoading(long);
    void RS2_LoadingManager_SecureCheckPoint();
    long RS2_LoadingManager_SetInitialGroup(unsigned long, unsigned long, long);
    void RS2_LoadingManager_SetupMasks(unsigned long, long);
    void RS2_LoadingManager_StartAsyncLoading(long*);
    void RS2_LoadingManager_WarnInstigator(SCR_tt_Signal_, long);
    long TExec_LoadGroup(ViD_tt_Stock_&);
    static long TRIGGER_LoadingManager_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_LoadingManager_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_RS2_LoadingManager_ManagerCallback(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_LoadGroup(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_IsLoadingFinished(void*, ViD_tt_Stock_&);
    long TTest_IsLoadingFinished(ViD_tt_Stock_&);
};

// Constructor: __ct__23RS2_LoadingManager_libsFP3SCR
RS2_LoadingManager_libs::RS2_LoadingManager_libs(SCR* scr) {
    CheckPoint_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

// Destructor: __dt__23RS2_LoadingManager_libsFv
RS2_LoadingManager_libs::~RS2_LoadingManager_libs() {}

// StaticInit__23RS2_LoadingManager_libsFv
void RS2_LoadingManager_libs::StaticInit() {
    LoadingManager_Checkpoints_StaticInit();
    RS2_LoadingManager_Functions_StaticInit();
    RS2_LoadingManager_Public_StaticInit();
}

// Init__23RS2_LoadingManager_libsFP3SCR
void RS2_LoadingManager_libs::Init(SCR* scr) {
    m_chkInit = LoadingManager_Checkpoints_Init(scr);
    m_fnInit = RS2_LoadingManager_Functions_Init(scr);
    m_pubInit = RS2_LoadingManager_Public_Init(scr);
}
