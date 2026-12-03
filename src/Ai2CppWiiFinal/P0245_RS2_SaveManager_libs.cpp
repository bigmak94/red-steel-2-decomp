#include "ai2cpp/interfaces.h"

struct ViD_tt_Stock_;

class RS2_SaveManager_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    long m_initPublic;   // 0x14
    long m_initFunctions;   // 0x18
    long m_initCallbacks;   // 0x1C
    RS2_SaveManager_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_SaveManager_libs();
    long SAV_Callback(ViD_tt_Stock_&);
    long SAV_FirstInit(ViD_tt_Stock_&);
    long SAV_MagmaCallback(ViD_tt_Stock_&);
    long SaveManager_Callbacks_Init(SCR*);
    static void SaveManager_Callbacks_StaticInit();
    long SaveManager_Functions_Init(SCR*);
    static void SaveManager_Functions_StaticInit();
    long SaveManager_GetSlotAvatar(long);
    long SaveManager_GetSlotSelected();
    long SaveManager_GetSlotString(long);
    long SaveManager_GetSlotsCount();
    long SaveManager_IsErrorFixed();
    long SaveManager_LoadFinished();
    void SaveManager_Load();
    long SaveManager_Public_Init(SCR*);
    static void SaveManager_Public_StaticInit();
    void SaveManager_ReadUserInputfterError(long);
    long SaveManager_SaveFinished();
    void SaveManager_Save(long);
    void SaveManager_SetSaveErrorAsFixed();
    void SaveManager_SetSaveErrorCode(long);
    void SaveManager_SetSlotSelectedAvatar(long);
    void SaveManager_SetSlotSelectedDifficulty(long);
    void SaveManager_SetSlotSelected(long);
    long SaveManager_SlotIsEmpty(long);
    void ShowSaveErrors();
    static long TRIGGER_SAV_Callback(void*, ViD_tt_Stock_&);
    static long TRIGGER_SAV_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_SAV_MagmaCallback(void*, ViD_tt_Stock_&);
};

// __dt__20RS2_SaveManager_libsFv
RS2_SaveManager_libs::~RS2_SaveManager_libs() {}

// StaticInit__20RS2_SaveManager_libsFv
void RS2_SaveManager_libs::StaticInit() {
    SaveManager_Public_StaticInit();
    SaveManager_Functions_StaticInit();
    SaveManager_Callbacks_StaticInit();
}

// Init__20RS2_SaveManager_libsFP3SCR
void RS2_SaveManager_libs::Init(SCR* scr) {
    m_initPublic = SaveManager_Public_Init(scr);
    m_initFunctions = SaveManager_Functions_Init(scr);
    m_initCallbacks = SaveManager_Callbacks_Init(scr);
}
