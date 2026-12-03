#include "ai2cpp/interfaces.h"

struct MDF;
struct SCR_tt_Function_;
long SCR_ObjMe_C();
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }
long SCR_i_GetMetaLabel();
void SCR_SetMetaLabel(long v);
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);
void SCR_TrackChange_C(long a, SCR_tt_Function_* f);

class RS2_LoadingManager_libs {
public:
    long RS2_LoadingManager_IsLoadingfinished();
};

class RS2_QuestManager_libs {
public:
    long QuestManager_SafePlaceManagerInit(MDF* m);
};

static SCR_tt_Function_* lbl_1_bss_8E0;

class RS2_SafePlaceManager_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0xC
    void* m_initVars;   // 0x10
    void* m_staticVars;   // 0x14
    char m_pad18[0x10];   // unknown members up to 0x28
    // own part ends at 0x28 (virtual Root starts there in a standalone object)
    RS2_SafePlaceManager_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_SafePlaceManager_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    void RS2_SafePlaceManager_CheckVideo();
    long RS2_SafePlaceManager_Checkpoint_Init(SCR*);
    static void RS2_SafePlaceManager_Checkpoint_StaticInit();
    long RS2_SafePlaceManager_IsPlayerInSafePlace();
    void RS2_SafePlaceManager_VideoLoop();
    long RS2_SafePlaceManager_Video_Init(SCR*);
    void RS2_SafePlaceManager_Video_Play();
    static void RS2_SafePlaceManager_Video_StaticInit();
    void SafePlaceManager_CheckPlayerPresence();
    long SafePlaceManager_FirstInit(ViD_tt_Stock_&);
    long SafePlaceManager_Functions_Init(SCR*);
    static void SafePlaceManager_Functions_StaticInit();
    object SafePlaceManager_GetDoorTeleporter();
    long SafePlaceManager_GetTargetSafePlaceDoor();
    long SafePlaceManager_GetTargetSafePlace();
    long SafePlaceManager_GetType();
    long SafePlaceManager_IsPlayingVideo();
    long SafePlaceManager_LoadingState();
    long SafePlaceManager_OnDestroy(ViD_tt_Stock_&);
    long SafePlaceManager_OnUnapply(ViD_tt_Stock_&);
    void SafePlaceManager_PlayerTeleport();
    long SafePlaceManager_Public_Init(SCR*);
    static void SafePlaceManager_Public_StaticInit();
    void SafePlaceManager_SetLoadingState(long);
    void SafePlaceManager_SetPause();
    void SafePlaceManager_SetTargetSafePlaceDoor(unsigned long);
    void SafePlaceManager_SetTargetSafePlace(unsigned long);
    void SafePlaceManager_SetUnPause();
    void SafePlaceManager_SetVideoLevel(long);
    void SafePlaceManager_VideoTriggerEnd();
    static long TRIGGER_SafePlaceManager_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_SafePlaceManager_OnDestroy(void*, ViD_tt_Stock_&);
    static long TRIGGER_SafePlaceManager_OnUnapply(void*, ViD_tt_Stock_&);
};

class RS2_SafePlaceManager : public RS2_SafePlaceManager_libs {
public:
    void* m_vars;   // 0x28
    void* m_initVars;   // 0x2C
    void* m_staticVars;   // 0x30
    // own part ends at 0x34 (virtual Root starts there in a standalone object)
    RS2_SafePlaceManager(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_SafePlaceManager();
    static RS2_SafePlaceManager* Create(SCR*);
    static long TRACK_RS2_SafePlaceManager_Loop(void*, unsigned long);
    static long TRACK_SafePlaceManager_Init(void*, unsigned long);
    long _RS2_SafePlaceManager_Loop();
    long _SafePlaceManager_Init();
};

long RS2_SafePlaceManager::_SafePlaceManager_Init() {
    if (SCR_i_GetMetaLabel() != 1) {
        ((CheckPoint_LIB*)this)->Actor_UpdateDataFromLastCheckpoint(ObjMe());
        MDF* mdf = (MDF*)OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0);
        RS2_QuestManager_libs* qm = (RS2_QuestManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e94));
        *(long*)((char*)m_initVars + 0x4c) = qm->QuestManager_SafePlaceManagerInit(mdf);
        *(void**)((char*)m_vars + 0xc) = OBJ_MDFGet_C(m_obj, 0x13, 0);
        SCR_SetMetaLabel(1);
    }
    RS2_LoadingManager_libs* lm = (RS2_LoadingManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e88));
    if (lm->RS2_LoadingManager_IsLoadingfinished() == 0) {
        return 1;
    }
    SCR_SetMetaLabel(0);
    SCR_TrackChange_C(0, lbl_1_bss_8E0);
    return 2;
}

long RS2_SafePlaceManager::_RS2_SafePlaceManager_Loop() {
    if (SCR_i_GetMetaLabel() != 2) {
        SCR_SetMetaLabel(2);
    }
    if (*(long*)((char*)SCR_go_GetUniverseInit() + 0x13d54) != 0) {
        return 1;
    }
    SCR_SetMetaLabel(0);
    RS2_SafePlaceManager_VideoLoop();
    SafePlaceManager_CheckPlayerPresence();
    return 2;
}

long RS2_SafePlaceManager::TRACK_SafePlaceManager_Init(void* self, unsigned long) {
    return ((RS2_SafePlaceManager*)self)->_SafePlaceManager_Init();
}

long RS2_SafePlaceManager::TRACK_RS2_SafePlaceManager_Loop(void* self, unsigned long) {
    return ((RS2_SafePlaceManager*)self)->_RS2_SafePlaceManager_Loop();
}

RS2_SafePlaceManager::RS2_SafePlaceManager(SCR* scr) : RS2_SafePlaceManager_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_SafePlaceManager::~RS2_SafePlaceManager() {}

RS2_SafePlaceManager* RS2_SafePlaceManager::Create(SCR* scr) {
    return new RS2_SafePlaceManager(scr);
}

void RS2_SafePlaceManager::StaticInit() {
    RS2_SafePlaceManager_libs::StaticInit();
    lbl_1_bss_8E0 = (SCR_tt_Function_*)LOA_pt_KeySearchRealAddress(0x7e30629d, 0);
}

void RS2_SafePlaceManager::Init(SCR* scr) {}

#pragma push
#pragma warning off (10184)
Quest_LIB* RS2_SafePlaceManager::Cast_Quest_LIB() {}
Ingredient_LIB* RS2_SafePlaceManager::Cast_Ingredient_LIB() {}
Message_LIB* RS2_SafePlaceManager::Cast_Message_LIB() {}
CheckPoint_LIB* RS2_SafePlaceManager::Cast_CheckPoint_LIB() { return this; }
Damage_LIB* RS2_SafePlaceManager::Cast_Damage_LIB() {}
#pragma pop
