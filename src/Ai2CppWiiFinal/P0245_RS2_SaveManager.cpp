#include "ai2cpp/interfaces.h"

struct ViD_tt_Stock_;
struct SCR_tt_Function_;

// Universe-manager accessor: universe base + offset (offset includes the 0x10000 addis part).
#define UNI(o) ((char*)SCR_go_GetUniverseInit() + (o))

void* SCR_go_GetUniverseInit();
long SAV_Step_C();
long SAV_UpdateValid_C();
long SAV_GetSlotData_C(long, long);
void SCR_TrackCurChange_C(SCR_tt_Function_*);
void DBG_TraceString_C(SCR*, long, char*);
long LOA_pt_KeySearchRealAddress(unsigned long, unsigned long);
long SCR_i_GetMetaLabel();
void SCR_SetMetaLabel(long);
void* SCR_go_GetNativeObject(SCR*);
long Global_IsSaveEnabled(SCR*, object);
void SAV_SetStructureMaxSize_C(long, long);
void SAV_InitSystem_C(long);
void SAV_ReadSlot_C(long);
void SAV_Unvalidate_C();
void SAV_Validate_C();
long TIME_DayGet_C();
long TIME_MonthGet_C();
long TIME_YearGet_C();
long TIME_HourGet_C();
long TIME_MinuteGet_C();
long TIME_SecondGet_C();
void SAV_SetSlotUserData_C(long, long, long);
void SAV_SaveSlot_C(long);
void SAV_DeleteSlot_C(long);
void Univers_FullReinitCheckPointInfos(SCR*, object);
void DBG_TraceColorSet_C(long);
void DBG_TraceInt_C(SCR*, long, long);
void DBG_TraceEOL_C(SCR*, long);
void Universe_Copy_Raw2Save(SCR*, object, long);
void Universe_Copy_Raw2Chkp(SCR*, object, long);

// Statics of this translation unit (labels from the original bss).
static long lbl_1_bss_898[8];
static SCR_tt_Function_* lbl_1_bss_89C;
static SCR_tt_Function_* lbl_1_bss_8A8;
static SCR_tt_Function_* lbl_1_bss_8AC;
static long lbl_1_bss_8B4;
static long lbl_1_bss_8A4;
static SCR_tt_Function_* lbl_1_bss_8A0;

class RS2_LoadingManager_libs {
public:
    long RS2_LoadingManager_IsLoadingfinished();
};


// Debug string block of the original (lbl_1_rodata_7C00); strings at offsets 0x284, 0x29c, 0x2c0, 0x2e0.
static const char sb7C00[0x300] = {
    0x4e, 0x61, 0x6e, 0x64, 0x49, 0x73, 0x52, 0x65, 0x61, 0x64, 0x79, 0x00, 0x3f, 0x00, 0x00, 0x00,
    0x3e, 0x4c, 0xcc, 0xcd, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2f, 0x00, 0x53, 0x00, 0x31, 0x00, 0x2e,
    0x00, 0x36, 0x00, 0x2f, 0x00, 0x2f, 0x00, 0x43, 0x00, 0x46, 0x00, 0x46, 0x00, 0x46, 0x00, 0x46,
    0x00, 0x46, 0x00, 0x46, 0x00, 0x2f, 0x00, 0x2f, 0x00, 0x6a, 0x00, 0x78, 0x00, 0x63, 0x00, 0x79,
    0x00, 0x63, 0x00, 0x2f, 0x00, 0x4c, 0x00, 0x6f, 0x00, 0x61, 0x00, 0x64, 0x00, 0x5f, 0x00, 0x53,
    0x00, 0x61, 0x00, 0x76, 0x00, 0x65, 0x00, 0x64, 0x00, 0x5f, 0x00, 0x44, 0x00, 0x61, 0x00, 0x74,
    0x00, 0x61, 0x00, 0x00, 0x3e, 0xcc, 0xcc, 0xcd, 0x00, 0x2f, 0x00, 0x53, 0x00, 0x31, 0x00, 0x2e,
    0x00, 0x34, 0x00, 0x2f, 0x00, 0x2f, 0x00, 0x43, 0x00, 0x30, 0x00, 0x30, 0x00, 0x38, 0x00, 0x38,
    0x00, 0x30, 0x00, 0x30, 0x00, 0x2f, 0x00, 0x2f, 0x00, 0x6a, 0x00, 0x78, 0x00, 0x63, 0x00, 0x79,
    0x00, 0x63, 0x00, 0x2f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2d, 0x00, 0x3e, 0x00, 0x5f, 0x00, 0x00,
    0x00, 0x53, 0x00, 0x6c, 0x00, 0x6f, 0x00, 0x74, 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x5f, 0x00, 0x3c, 0x00, 0x2d, 0x00, 0x00, 0x00, 0x2f, 0x00, 0x53, 0x00, 0x31, 0x00, 0x2e,
    0x00, 0x31, 0x00, 0x2f, 0x00, 0x2f, 0x00, 0x43, 0x00, 0x46, 0x00, 0x46, 0x00, 0x46, 0x00, 0x46,
    0x00, 0x46, 0x00, 0x46, 0x00, 0x2f, 0x00, 0x2f, 0x00, 0x6a, 0x00, 0x78, 0x00, 0x63, 0x00, 0x79,
    0x00, 0x63, 0x00, 0x2f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00, 0x00, 0x29, 0x00, 0x00,
    0x3f, 0x0c, 0xcc, 0xcd, 0x3f, 0x33, 0x33, 0x33, 0x3d, 0xcc, 0xcc, 0xcd, 0x3f, 0x73, 0x33, 0x33,
    0x00, 0x2f, 0x00, 0x53, 0x00, 0x31, 0x00, 0x2e, 0x00, 0x31, 0x00, 0x2f, 0x00, 0x2f, 0x00, 0x43,
    0x00, 0x46, 0x00, 0x46, 0x00, 0x46, 0x00, 0x46, 0x00, 0x46, 0x00, 0x46, 0x00, 0x2f, 0x00, 0x2f,
    0x00, 0x6a, 0x00, 0x78, 0x00, 0x63, 0x00, 0x79, 0x00, 0x63, 0x00, 0x2f, 0x00, 0x28, 0x00, 0x41,
    0x00, 0x29, 0x00, 0x5f, 0x00, 0x52, 0x00, 0x65, 0x00, 0x61, 0x00, 0x64, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x2f, 0x00, 0x53, 0x00, 0x31, 0x00, 0x2e, 0x00, 0x31, 0x00, 0x2f, 0x00, 0x2f, 0x00, 0x43,
    0x00, 0x37, 0x00, 0x42, 0x00, 0x37, 0x00, 0x42, 0x00, 0x37, 0x00, 0x42, 0x00, 0x2f, 0x00, 0x2f,
    0x00, 0x6a, 0x00, 0x78, 0x00, 0x63, 0x00, 0x79, 0x00, 0x63, 0x00, 0x2f, 0x00, 0x28, 0x00, 0x41,
    0x00, 0x29, 0x00, 0x5f, 0x00, 0x52, 0x00, 0x65, 0x00, 0x61, 0x00, 0x64, 0x00, 0x00, 0x00, 0x00,
    0x3e, 0xb3, 0x33, 0x33, 0x00, 0x2f, 0x00, 0x53, 0x00, 0x31, 0x00, 0x2e, 0x00, 0x31, 0x00, 0x2f,
    0x00, 0x2f, 0x00, 0x43, 0x00, 0x46, 0x00, 0x46, 0x00, 0x46, 0x00, 0x46, 0x00, 0x46, 0x00, 0x46,
    0x00, 0x2f, 0x00, 0x2f, 0x00, 0x6a, 0x00, 0x78, 0x00, 0x63, 0x00, 0x79, 0x00, 0x63, 0x00, 0x2f,
    0x00, 0x28, 0x00, 0x58, 0x00, 0x5f, 0x00, 0x6f, 0x00, 0x72, 0x00, 0x5f, 0x00, 0x43, 0x00, 0x29,
    0x00, 0x5f, 0x00, 0x64, 0x00, 0x65, 0x00, 0x6c, 0x00, 0x65, 0x00, 0x74, 0x00, 0x65, 0x00, 0x00,
    0x3f, 0x19, 0x99, 0x9a, 0x00, 0x2f, 0x00, 0x53, 0x00, 0x31, 0x00, 0x2e, 0x00, 0x31, 0x00, 0x2f,
    0x00, 0x2f, 0x00, 0x43, 0x00, 0x46, 0x00, 0x46, 0x00, 0x46, 0x00, 0x46, 0x00, 0x46, 0x00, 0x46,
    0x00, 0x2f, 0x00, 0x2f, 0x00, 0x6a, 0x00, 0x78, 0x00, 0x63, 0x00, 0x79, 0x00, 0x63, 0x00, 0x2f,
    0x00, 0x28, 0x00, 0x42, 0x00, 0x29, 0x00, 0x5f, 0x00, 0x42, 0x00, 0x61, 0x00, 0x63, 0x00, 0x6b,
    0x00, 0x00, 0x00, 0x00, 0x3f, 0x59, 0x99, 0x9a, 0x00, 0x2f, 0x00, 0x53, 0x00, 0x31, 0x00, 0x2e,
    0x00, 0x31, 0x00, 0x2f, 0x00, 0x2f, 0x00, 0x43, 0x00, 0x46, 0x00, 0x46, 0x00, 0x46, 0x00, 0x46,
    0x00, 0x46, 0x00, 0x46, 0x00, 0x2f, 0x00, 0x2f, 0x00, 0x6a, 0x00, 0x78, 0x00, 0x63, 0x00, 0x79,
    0x00, 0x63, 0x00, 0x2f, 0x00, 0x28, 0x00, 0x59, 0x00, 0x5f, 0x00, 0x6f, 0x00, 0x72, 0x00, 0x5f,
    0x00, 0x5a, 0x00, 0x29, 0x00, 0x5f, 0x00, 0x4e, 0x00, 0x65, 0x00, 0x77, 0x00, 0x00, 0x00, 0x00,
    0x5b, 0x4e, 0x61, 0x6e, 0x64, 0x5d, 0x20, 0x4c, 0x6f, 0x61, 0x64, 0x20, 0x46, 0x69, 0x6e, 0x69,
    0x73, 0x68, 0x65, 0x64, 0x2e, 0x20, 0x50, 0x72, 0x6f, 0x66, 0x69, 0x6c, 0x65, 0x20, 0x00, 0x00,
    0x2e, 0x00, 0x00, 0x00, 0x5b, 0x53, 0x41, 0x56, 0x45, 0x5d, 0x20, 0x53, 0x74, 0x61, 0x72, 0x74,
    0x20, 0x45, 0x72, 0x72, 0x6f, 0x72, 0x20, 0x0a, 0x00, 0x00, 0x00, 0x00, 0x50, 0x5f, 0x31, 0x30,
    0x30, 0x5f, 0x6c, 0x6f, 0x74, 0x63, 0x68, 0x65, 0x63, 0x6b, 0x5f, 0x6d, 0x65, 0x73, 0x73, 0x61,
    0x67, 0x65, 0x5f, 0x63, 0x68, 0x6f, 0x69, 0x63, 0x65, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x50, 0x5f, 0x31, 0x30, 0x30, 0x5f, 0x6c, 0x6f, 0x74, 0x63, 0x68, 0x65, 0x63, 0x6b, 0x5f, 0x6d,
    0x65, 0x73, 0x73, 0x61, 0x67, 0x65, 0x5f, 0x6e, 0x6f, 0x62, 0x75, 0x74, 0x74, 0x6f, 0x6e, 0x00,
    0x5b, 0x53, 0x41, 0x56, 0x45, 0x5d, 0x20, 0x44, 0x65, 0x6c, 0x65, 0x74, 0x65, 0x20, 0x43, 0x6f,
    0x72, 0x72, 0x75, 0x70, 0x74, 0x65, 0x64, 0x20, 0x44, 0x61, 0x74, 0x61, 0x0a, 0x00, 0x00, 0x00,
};

#define WS(off) ((unsigned short*)((char*)sb7C00 + (off)))
long STR_Display_W_C(unsigned short*, struct MTH_tt_Vector3*, float);
void STR_InsText_W_C(long, long, unsigned short*);
void STR_InsInt_C(long, long, long);
long IO_JoystickButtonJustReleased_C(long, long);
void Global_UnPause(SCR*, object, long, long);
struct TXT_tt_TextEval_ { unsigned long a; unsigned long b; };
long MGM_PushPageFromName_C(char*, long, long);
void TXT_GetByRank_C(long, long, TXT_tt_TextEval_*);
unsigned short* TXT_cwstr_C(TXT_tt_TextEval_*);
long SCR_wstring2int_C(unsigned short*);
void SAV_ReturnCommand_C(long);

struct SaveInitVars {
    char pad[0x10];
    long f10;
    long f14;
    long f18;
};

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
    long SaveManager_Public_Init(SCR*);
    long SaveManager_Functions_Init(SCR*);
    long SaveManager_Callbacks_Init(SCR*);
    static void SaveManager_Public_StaticInit();
    static void SaveManager_Functions_StaticInit();
    static void SaveManager_Callbacks_StaticInit();
    void SaveManager_SetSaveErrorAsFixed();
};

class RS2_SaveManager : public RS2_SaveManager_libs {
public:
    void* m_vars;   // 0x20
    void* m_initVars;   // 0x24
    void* m_staticVars;   // 0x28
    RS2_SaveManager(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_SaveManager();
    static RS2_SaveManager* Create(SCR*);
    static long TRACK_SaveManager_Check(void*, unsigned long);
    static long TRACK_SaveManager_Wait(void*, unsigned long);
    static long TRACK_SaveManager_Idle(void*, unsigned long);
    long _SaveManager_Load();
    long _SaveManager_EndSave();
    long _SaveManager_EndLoad();
    long _SaveManager_Delete();
    long _SaveManager_Save();
    long _SaveManager_Error();
    long _SaveManager_DBG_Profile();
    static long TRACK_SaveManager_Init(void*, unsigned long);
    long _SaveManager_Init();
    long _SaveManager_Check();
    long _SaveManager_Wait();
    long _SaveManager_Idle();
    static long TRACK_SaveManager_DBG_Profile(void*, unsigned long);
    static long TRACK_SaveManager_Delete(void*, unsigned long);
    static long TRACK_SaveManager_EndLoad(void*, unsigned long);
    static long TRACK_SaveManager_Error(void*, unsigned long);
    static long TRACK_SaveManager_Load(void*, unsigned long);
    static long TRACK_SaveManager_Save(void*, unsigned long);
    static long TRACK_SaveManager_EndSave(void*, unsigned long);
};

// _SaveManager_Init__15RS2_SaveManagerFv
long RS2_SaveManager::_SaveManager_Init() {
    long* K = lbl_1_bss_898;
    long st = SCR_i_GetMetaLabel();
    if (st == 1) goto L1;
    if (st == 2) goto L2;
    if (st == 3) goto L3;
    SCR_SetMetaLabel(1);
L1:
    if (((RS2_LoadingManager_libs*)SCR_go_GetNativeObject(*(SCR**)UNI(0x13e88)))->RS2_LoadingManager_IsLoadingfinished() == 0) return 1;
    SCR_SetMetaLabel(0);
    SCR_SetMetaLabel(2);
L2:
    if (Global_IsSaveEnabled(m_scr, *(object*)&m_obj) == 0) return 1;
    SCR_SetMetaLabel(0);
    SCR_SetMetaLabel(3);
L3:
    if (*(long*)UNI(0x13904) == 0) return 1;
    SCR_SetMetaLabel(0);
    if (*(long*)UNI(0x13904) == 1) {
        SAV_SetStructureMaxSize_C(0, 3);
        SAV_InitSystem_C(0);
        ((long*)m_vars)[2] = K[0];
    } else {
        ((long*)m_vars)[2] = K[1];
    }
    SCR_TrackCurChange_C((SCR_tt_Function_*)K[2]);
    return 2;
}

// _SaveManager_Check__15RS2_SaveManagerFv
// NONMATCHING: 68% register allocation and folded offsets of the universe array stores (stwx in original)
long RS2_SaveManager::_SaveManager_Check() {
    SAV_UpdateValid_C();
    long z25 = 0, z26 = 0, z27 = 0, z28 = 0, z29 = 0, z30 = 0, z31 = 0, z20 = 0, z21 = 0;
    long off = 0;
    for (long i = 0; i < 3; i++) {
        long v = SAV_GetSlotData_C(i, 0);
        *(long*)UNI(off + 0x13874) = v;
        if (*(long*)UNI(off + 0x13874) != 0) {
            v = SAV_GetSlotData_C(i, 0x64);
            *(long*)UNI(off + 0x1387c) = v;
            v = SAV_GetSlotData_C(i, 0x65);
            *(long*)UNI(off + 0x13880) = v;
            v = SAV_GetSlotData_C(i, 0x66);
            *(long*)UNI(off + 0x13884) = v;
            v = SAV_GetSlotData_C(i, 0x4);
            *(long*)UNI(off + 0x13888) = v;
            v = SAV_GetSlotData_C(i, 0x5) + 1;
            *(long*)UNI(off + 0x1388c) = v;
            v = SAV_GetSlotData_C(i, 0x6);
            *(long*)UNI(off + 0x13890) = v;
            v = SAV_GetSlotData_C(i, 0x3);
            *(long*)UNI(off + 0x13894) = v;
            v = SAV_GetSlotData_C(i, 0x2);
            *(long*)UNI(off + 0x13898) = v;
            v = SAV_GetSlotData_C(i, 0x1);
            *(long*)UNI(off + 0x1389c) = v;
        } else {
            *(long*)UNI(off + 0x1387c) = z25;
            *(long*)UNI(off + 0x13880) = z26;
            *(long*)UNI(off + 0x13884) = z27;
            *(long*)UNI(off + 0x13888) = z28;
            *(long*)UNI(off + 0x1388c) = z29;
            *(long*)UNI(off + 0x13890) = z30;
            *(long*)UNI(off + 0x13894) = z31;
            *(long*)UNI(off + 0x13898) = z20;
            *(long*)UNI(off + 0x1389c) = z21;
        }
        off += 0x2c;
    }
    *(long*)UNI(0x13904) = 2;
    DBG_TraceString_C(m_scr, 0, "NandIsReady");
    SCR_TrackCurChange_C(lbl_1_bss_89C);
    return 2;
}

// _SaveManager_Wait__15RS2_SaveManagerFv
long RS2_SaveManager::_SaveManager_Wait() {
    if (SAV_Step_C() == 1) {
        ((SaveInitVars*)m_initVars)->f18 = 1;
        SCR_TrackCurChange_C(*(SCR_tt_Function_**)((char*)m_vars + 0x8));
    }
    return 2;
}

// _SaveManager_Idle__15RS2_SaveManagerFv
long RS2_SaveManager::_SaveManager_Idle() {
    SaveInitVars* iv = (SaveInitVars*)m_initVars;
    if (iv->f10 > 0) {
        iv->f18 = 0;
        SCR_TrackCurChange_C(lbl_1_bss_8A8);
        return 4;
    }
    if (iv->f14 > 0) {
        iv->f18 = 0;
        SCR_TrackCurChange_C(lbl_1_bss_8AC);
        return 4;
    }
    return 2;
}

// _SaveManager_DBG_Profile__15RS2_SaveManagerFv
// NONMATCHING: 99% register numbering of the string and static base pointers
long RS2_SaveManager::_SaveManager_DBG_Profile() {
    long* K = lbl_1_bss_898;
    char* S = (char*)sb7C00;
    long r27;
    {
        vector t9c(0.5f, 0.2f, 0.0f);
        STR_Display_W_C((unsigned short*)(S + 0x18), &t9c, 0.0f);
    }
    if (((long*)m_vars)[1] == 0) {
        {
            vector t90(0.5f, 0.4f, 0.0f);
            r27 = STR_Display_W_C((unsigned short*)(S + 0x68), &t90, 0.0f);
        }
        STR_InsText_W_C(r27, -1, (unsigned short*)(S + 0x98));
        STR_InsText_W_C(r27, -1, (unsigned short*)(S + 0xa0));
        STR_InsInt_C(r27, -1, ((long*)m_vars)[1]);
        STR_InsText_W_C(r27, -1, (unsigned short*)(S + 0xb0));
    } else {
        {
            vector t84(0.5f, 0.4f, 0.0f);
            r27 = STR_Display_W_C((unsigned short*)(S + 0xb8), &t84, 0.0f);
        }
        STR_InsText_W_C(r27, -1, (unsigned short*)(S + 0xa0));
        STR_InsInt_C(r27, -1, ((long*)m_vars)[1]);
    }
    STR_InsText_W_C(r27, -1, (unsigned short*)(S + 0xe8));
    STR_InsInt_C(r27, -1, ((long*)SCR_go_GetUniverseInit())[1]);
    STR_InsText_W_C(r27, -1, (unsigned short*)(S + 0xec));
    if (((long*)m_vars)[1] == 1) {
        {
            vector t78(0.5f, 0.55f, 0.0f);
            r27 = STR_Display_W_C((unsigned short*)(S + 0x68), &t78, 0.0f);
        }
        STR_InsText_W_C(r27, -1, (unsigned short*)(S + 0x98));
        STR_InsText_W_C(r27, -1, (unsigned short*)(S + 0xa0));
        STR_InsInt_C(r27, -1, ((long*)m_vars)[1]);
        STR_InsText_W_C(r27, -1, (unsigned short*)(S + 0xb0));
    } else {
        {
            vector t6c(0.5f, 0.55f, 0.0f);
            r27 = STR_Display_W_C((unsigned short*)(S + 0xb8), &t6c, 0.0f);
        }
        STR_InsText_W_C(r27, -1, (unsigned short*)(S + 0xa0));
        STR_InsInt_C(r27, -1, ((long*)m_vars)[1]);
    }
    STR_InsText_W_C(r27, -1, (unsigned short*)(S + 0xe8));
    STR_InsInt_C(r27, -1, ((long*)SCR_go_GetUniverseInit())[2]);
    STR_InsText_W_C(r27, -1, (unsigned short*)(S + 0xec));
    if (((long*)m_vars)[1] == 2) {
        {
            vector t60(0.5f, 0.7f, 0.0f);
            r27 = STR_Display_W_C((unsigned short*)(S + 0x68), &t60, 0.0f);
        }
        STR_InsText_W_C(r27, -1, (unsigned short*)(S + 0x98));
        STR_InsText_W_C(r27, -1, (unsigned short*)(S + 0xa0));
        STR_InsInt_C(r27, -1, ((long*)m_vars)[1]);
        STR_InsText_W_C(r27, -1, (unsigned short*)(S + 0xb0));
    } else {
        {
            vector t54(0.5f, 0.7f, 0.0f);
            r27 = STR_Display_W_C((unsigned short*)(S + 0xb8), &t54, 0.0f);
        }
        STR_InsText_W_C(r27, -1, (unsigned short*)(S + 0xa0));
        STR_InsInt_C(r27, -1, ((long*)m_vars)[1]);
    }
    STR_InsText_W_C(r27, -1, (unsigned short*)(S + 0xe8));
    STR_InsInt_C(r27, -1, ((long*)SCR_go_GetUniverseInit())[3]);
    STR_InsText_W_C(r27, -1, (unsigned short*)(S + 0xec));
    if (*(long*)((char*)SCR_go_GetUniverseInit() + ((long*)m_vars)[1] * 0x2c + 0x13874) != 0) {
        vector t48(0.1f, 0.95f, 0.0f);
        STR_Display_W_C((unsigned short*)(S + 0x100), &t48, 0.0f);
    } else {
        vector t3c(0.1f, 0.95f, 0.0f);
        STR_Display_W_C((unsigned short*)(S + 0x140), &t3c, 0.0f);
    }
    {
        vector t30(0.35f, 0.95f, 0.0f);
        STR_Display_W_C((unsigned short*)(S + 0x184), &t30, 0.0f);
    }
    {
        vector t24(0.6f, 0.95f, 0.0f);
        STR_Display_W_C((unsigned short*)(S + 0x1d4), &t24, 0.0f);
    }
    {
        vector t18(0.85f, 0.95f, 0.0f);
        STR_Display_W_C((unsigned short*)(S + 0x218), &t18, 0.0f);
    }
    if (IO_JoystickButtonJustReleased_C(0, 0x40) || IO_JoystickButtonJustReleased_C(0, 8)) {
        *(long*)((char*)SCR_go_GetUniverseInit() + 0x138fc) = ((long*)m_vars)[1];
        SCR_TrackCurChange_C((SCR_tt_Function_*)K[4]);
        Global_UnPause(m_scr, *(object*)&m_obj, 0, 1);
    }
    if (IO_JoystickButtonJustReleased_C(0, 1)) {
        r27 = ((long*)m_vars)[1];
        if (*(long*)((char*)SCR_go_GetUniverseInit() + r27 * 0x2c + 0x13874) != 0) {
            *(long*)((char*)SCR_go_GetUniverseInit() + 0x138fc) = r27;
            SCR_TrackCurChange_C((SCR_tt_Function_*)K[5]);
            Global_UnPause(m_scr, *(object*)&m_obj, 0, 1);
        }
    }
    if (IO_JoystickButtonJustReleased_C(0, 0x80) || IO_JoystickButtonJustReleased_C(0, 4)) {
        *(long*)((char*)SCR_go_GetUniverseInit() + 0x138fc) = ((long*)m_vars)[1];
        SCR_TrackCurChange_C((SCR_tt_Function_*)K[6]);
        Global_UnPause(m_scr, *(object*)&m_obj, 0, 1);
    }
    if (IO_JoystickButtonJustReleased_C(0, 0x1000)) {
        if (((long*)m_vars)[1] > 0) {
            ((long*)m_vars)[1] = ((long*)m_vars)[1] - 1;
        } else {
            ((long*)m_vars)[1] = 2;
        }
    }
    if (IO_JoystickButtonJustReleased_C(0, 0x4000)) {
        if (((long*)m_vars)[1] < 2) {
            ((long*)m_vars)[1] = ((long*)m_vars)[1] + 1;
        } else {
            ((long*)m_vars)[1] = 0;
        }
    }
    if (IO_JoystickButtonJustReleased_C(0, 2)) {
        Global_UnPause(m_scr, *(object*)&m_obj, 0, 1);
        SCR_TrackCurChange_C((SCR_tt_Function_*)K[1]);
    }
    return 2;
}

// _SaveManager_Delete__15RS2_SaveManagerFv
long RS2_SaveManager::_SaveManager_Delete() {
    SAV_DeleteSlot_C(*(long*)UNI(0x138fc));
    ((SaveInitVars*)m_initVars)->f18 = 0;
    {
        long idx = *(long*)UNI(0x138fc) * 0x2c;
        *(long*)((char*)SCR_go_GetUniverseInit() + idx + 0x1387c) = 0;
    }
    {
        long idx = *(long*)UNI(0x138fc) * 0x2c;
        *(long*)((char*)SCR_go_GetUniverseInit() + idx + 0x13880) = 0;
    }
    {
        long idx = *(long*)UNI(0x138fc) * 0x2c;
        *(long*)((char*)SCR_go_GetUniverseInit() + idx + 0x13884) = 0;
    }
    {
        long idx = *(long*)UNI(0x138fc) * 0x2c;
        *(long*)((char*)SCR_go_GetUniverseInit() + idx + 0x13874) = 0;
    }
    {
        long idx = *(long*)UNI(0x138fc) << 2;
        *(long*)((char*)SCR_go_GetUniverseInit() + idx + 4) = 0;
    }
    {
        long idx = *(long*)UNI(0x138fc) * 0x2c;
        *(long*)((char*)SCR_go_GetUniverseInit() + idx + 0x13888) = 0;
    }
    {
        long idx = *(long*)UNI(0x138fc) * 0x2c;
        *(long*)((char*)SCR_go_GetUniverseInit() + idx + 0x1388c) = 0;
    }
    {
        long idx = *(long*)UNI(0x138fc) * 0x2c;
        *(long*)((char*)SCR_go_GetUniverseInit() + idx + 0x13890) = 0;
    }
    {
        long idx = *(long*)UNI(0x138fc) * 0x2c;
        *(long*)((char*)SCR_go_GetUniverseInit() + idx + 0x13894) = 0;
    }
    {
        long idx = *(long*)UNI(0x138fc) * 0x2c;
        *(long*)((char*)SCR_go_GetUniverseInit() + idx + 0x13898) = 0;
    }
    {
        long idx = *(long*)UNI(0x138fc) * 0x2c;
        *(long*)((char*)SCR_go_GetUniverseInit() + idx + 0x1389c) = 0;
    }
    ((SaveInitVars*)m_initVars)->f14 = 0;
    ((SaveInitVars*)m_initVars)->f10 = 0;
    Univers_FullReinitCheckPointInfos(m_scr, *(object*)&m_obj);
    ((long*)m_vars)[2] = (long)lbl_1_bss_89C;
    SCR_TrackCurChange_C(lbl_1_bss_8A0);
    return 2;
}

// _SaveManager_EndLoad__15RS2_SaveManagerFv
// NONMATCHING: 99% register numbering of this and the constant 1
long RS2_SaveManager::_SaveManager_EndLoad() {
    SAV_Unvalidate_C();
    DBG_TraceColorSet_C(0x8888aa);
    DBG_TraceString_C(m_scr, 5, "[Nand] Load Finished. Profile ");
    DBG_TraceInt_C(m_scr, 5, *(long*)UNI(0x138fc));
    DBG_TraceString_C(m_scr, 5, ".");
    DBG_TraceColorSet_C(0);
    DBG_TraceEOL_C(m_scr, 5);
    ((SaveInitVars*)m_initVars)->f14 -= 1;
    *(long*)UNI(0x13c90) = 1;
    Universe_Copy_Raw2Save(m_scr, *(object*)&m_obj, 1);
    Universe_Copy_Raw2Chkp(m_scr, *(object*)&m_obj, 0);
    long slot4 = *(long*)UNI(0x138fc) << 2;
    if (*(long*)((char*)SCR_go_GetUniverseInit() + slot4 + 4) > 0) {
        *(long*)UNI(0x138f8) = 1;
        *(long*)UNI(0x13c84) = 1;
    } else {
        *(long*)UNI(0x138f8) = 0;
        *(long*)UNI(0x13c84) = 0;
    }
    SCR_TrackCurChange_C(lbl_1_bss_89C);
    return 2;
}

// _SaveManager_Error__15RS2_SaveManagerFv
// NONMATCHING: 98% register numbering of the string base and TXT temporaries
long RS2_SaveManager::_SaveManager_Error() {
    char* S = (char*)sb7C00;
    TXT_tt_TextEval_ t0c0, t0b8, t0b0, t0a8, t0a0, t098, t090, t088, t080, t078, t070, t068;
    TXT_tt_TextEval_ e60, e58, e50, e48, e40, e38, e30, e28, e20, e18, e10, e08;
    DBG_TraceString_C(m_scr, 0, S + 0x284);
    switch (((long*)m_initVars)[7]) {
    case 6: case 7: {
        MGM_PushPageFromName_C(S + 0x29c, 0, 100);
        TXT_GetByRank_C(0x113087b2, 6, &e60);
        t0c0 = e60;
        ((long*)m_initVars)[8] = SCR_wstring2int_C(TXT_cwstr_C(&t0c0));
        TXT_GetByRank_C(0x113087b2, 8, &e58);
        t0b8 = e58;
        ((long*)m_initVars)[9] = SCR_wstring2int_C(TXT_cwstr_C(&t0b8));
        TXT_GetByRank_C(0x113087b2, 9, &e50);
        t0b0 = e50;
        ((long*)m_initVars)[10] = SCR_wstring2int_C(TXT_cwstr_C(&t0b0));
        break;
    }
    case 1: case 2: {
        MGM_PushPageFromName_C(S + 0x29c, 0, 100);
        TXT_GetByRank_C(0x113087b2, 5, &e48);
        t0a8 = e48;
        ((long*)m_initVars)[8] = SCR_wstring2int_C(TXT_cwstr_C(&t0a8));
        TXT_GetByRank_C(0x113087b2, 8, &e40);
        t0a0 = e40;
        ((long*)m_initVars)[9] = SCR_wstring2int_C(TXT_cwstr_C(&t0a0));
        TXT_GetByRank_C(0x113087b2, 9, &e38);
        t098 = e38;
        ((long*)m_initVars)[10] = SCR_wstring2int_C(TXT_cwstr_C(&t098));
        break;
    }
    case 3: {
        MGM_PushPageFromName_C(S + 0x29c, 0, 100);
        TXT_GetByRank_C(0x113087b2, 7, &e30);
        t090 = e30;
        ((long*)m_initVars)[8] = SCR_wstring2int_C(TXT_cwstr_C(&t090));
        TXT_GetByRank_C(0x113087b2, 10, &e28);
        t088 = e28;
        ((long*)m_initVars)[9] = SCR_wstring2int_C(TXT_cwstr_C(&t088));
        TXT_GetByRank_C(0x113087b2, 11, &e20);
        t080 = e20;
        ((long*)m_initVars)[10] = SCR_wstring2int_C(TXT_cwstr_C(&t080));
        break;
    }
    case 5: {
        MGM_PushPageFromName_C(S + 0x2c0, 0, 100);
        TXT_GetByRank_C(0x113087b2, 3, &e18);
        t078 = e18;
        ((long*)m_initVars)[8] = SCR_wstring2int_C(TXT_cwstr_C(&t078));
        break;
    }
    case 12: {
        MGM_PushPageFromName_C(S + 0x2c0, 0, 100);
        TXT_GetByRank_C(0x113087b2, 2, &e10);
        t070 = e10;
        ((long*)m_initVars)[8] = SCR_wstring2int_C(TXT_cwstr_C(&t070));
        break;
    }
    case 4: {
        MGM_PushPageFromName_C(S + 0x2c0, 0, 100);
        TXT_GetByRank_C(0x113087b2, 1, &e08);
        t068 = e08;
        ((long*)m_initVars)[8] = SCR_wstring2int_C(TXT_cwstr_C(&t068));
        break;
    }
    case 8: {
        DBG_TraceString_C(m_scr, 0, S + 0x2e0);
        SAV_ReturnCommand_C(5);
        {
            long idx = *(long*)UNI(0x138fc) * 0x2c;
            *(long*)((char*)SCR_go_GetUniverseInit() + idx + 0x1387c) = 0;
        }
        {
            long idx = *(long*)UNI(0x138fc) * 0x2c;
            *(long*)((char*)SCR_go_GetUniverseInit() + idx + 0x13874) = 0;
        }
        SaveManager_SetSaveErrorAsFixed();
        SCR_TrackCurChange_C(lbl_1_bss_8A0);
        return 2;
    }
    default:
        break;
    }
    SCR_TrackCurChange_C(lbl_1_bss_8A0);
    return 2;
}

// _SaveManager_Load__15RS2_SaveManagerFv
long RS2_SaveManager::_SaveManager_Load() {
    ((SaveInitVars*)m_initVars)->f18 = 0;
    SAV_ReadSlot_C(*(long*)UNI(0x138fc));
    DBG_TraceColorSet_C(0x8888aa);
    DBG_TraceString_C(m_scr, 5, "[Nand] Loading Profile ");
    DBG_TraceInt_C(m_scr, 5, *(long*)UNI(0x138fc));
    DBG_TraceString_C(m_scr, 5, ".");
    DBG_TraceColorSet_C(0);
    DBG_TraceEOL_C(m_scr, 5);
    ((long*)m_vars)[2] = lbl_1_bss_8B4;
    SCR_TrackCurChange_C(lbl_1_bss_8A0);
    return 2;
}

// _SaveManager_Save__15RS2_SaveManagerFv
// NONMATCHING: 92% register numbering of idx and slot values
long RS2_SaveManager::_SaveManager_Save() {
    if (((long*)m_initVars)[3] != 0) {
        long idx4 = *(long*)UNI(0x138fc) << 2;
        long* q = (long*)((char*)SCR_go_GetUniverseInit() + idx4);
        q[1] += 1;
    }
    ((long*)m_initVars)[3] = 1;
    SAV_Validate_C();
    long v = TIME_DayGet_C();
    {
        long idx = *(long*)UNI(0x138fc) * 0x2c;
        *(long*)((char*)SCR_go_GetUniverseInit() + idx + 0x13888) = v;
    }
    v = TIME_MonthGet_C() + 1;
    {
        long idx = *(long*)UNI(0x138fc) * 0x2c;
        *(long*)((char*)SCR_go_GetUniverseInit() + idx + 0x1388c) = v;
    }
    v = TIME_YearGet_C();
    {
        long idx = *(long*)UNI(0x138fc) * 0x2c;
        *(long*)((char*)SCR_go_GetUniverseInit() + idx + 0x13890) = v;
    }
    v = TIME_HourGet_C();
    {
        long idx = *(long*)UNI(0x138fc) * 0x2c;
        *(long*)((char*)SCR_go_GetUniverseInit() + idx + 0x13894) = v;
    }
    v = TIME_MinuteGet_C();
    {
        long idx = *(long*)UNI(0x138fc) * 0x2c;
        *(long*)((char*)SCR_go_GetUniverseInit() + idx + 0x13898) = v;
    }
    v = TIME_SecondGet_C();
    {
        long idx = *(long*)UNI(0x138fc) * 0x2c;
        *(long*)((char*)SCR_go_GetUniverseInit() + idx + 0x1389c) = v;
    }
    {
        long idx = *(long*)UNI(0x138fc) * 0x2c;
        long val = *(long*)((char*)SCR_go_GetUniverseInit() + idx + 0x13888);
        SAV_SetSlotUserData_C(*(long*)UNI(0x138fc), 4, val);
    }
    {
        long idx = *(long*)UNI(0x138fc) * 0x2c;
        long val = *(long*)((char*)SCR_go_GetUniverseInit() + idx + 0x1388c);
        SAV_SetSlotUserData_C(*(long*)UNI(0x138fc), 5, val);
    }
    {
        long idx = *(long*)UNI(0x138fc) * 0x2c;
        long val = *(long*)((char*)SCR_go_GetUniverseInit() + idx + 0x13890);
        SAV_SetSlotUserData_C(*(long*)UNI(0x138fc), 6, val);
    }
    {
        long idx = *(long*)UNI(0x138fc) * 0x2c;
        long val = *(long*)((char*)SCR_go_GetUniverseInit() + idx + 0x13894);
        SAV_SetSlotUserData_C(*(long*)UNI(0x138fc), 3, val);
    }
    {
        long idx = *(long*)UNI(0x138fc) * 0x2c;
        long val = *(long*)((char*)SCR_go_GetUniverseInit() + idx + 0x13898);
        SAV_SetSlotUserData_C(*(long*)UNI(0x138fc), 2, val);
    }
    {
        long idx = *(long*)UNI(0x138fc) * 0x2c;
        long val = *(long*)((char*)SCR_go_GetUniverseInit() + idx + 0x1389c);
        SAV_SetSlotUserData_C(*(long*)UNI(0x138fc), 1, val);
    }
    {
        long idx = *(long*)UNI(0x138fc) * 0x2c;
        long val = *(long*)((char*)SCR_go_GetUniverseInit() + idx + 0x13884);
        SAV_SetSlotUserData_C(*(long*)UNI(0x138fc), 0x66, val);
    }
    SAV_SaveSlot_C(*(long*)UNI(0x138fc));
    ((SaveInitVars*)m_initVars)->f18 = 0;
    DBG_TraceColorSet_C(0x8888aa);
    DBG_TraceString_C(m_scr, 5, "[Nand] Saving Profile ");
    DBG_TraceInt_C(m_scr, 5, *(long*)UNI(0x138fc));
    DBG_TraceString_C(m_scr, 5, ".");
    DBG_TraceColorSet_C(0);
    DBG_TraceEOL_C(m_scr, 5);
    ((long*)m_vars)[2] = lbl_1_bss_8A4;
    SCR_TrackCurChange_C(lbl_1_bss_8A0);
    return 2;
}

// _SaveManager_EndSave__15RS2_SaveManagerFv
long RS2_SaveManager::_SaveManager_EndSave() {
    *(long*)UNI(0x13c90) = 1;
    DBG_TraceColorSet_C(0x8888aa);
    DBG_TraceString_C(m_scr, 5, "[Nand] Save Finished. Profile ");
    DBG_TraceInt_C(m_scr, 5, *(long*)UNI(0x138fc));
    DBG_TraceString_C(m_scr, 5, ".");
    DBG_TraceColorSet_C(0);
    DBG_TraceEOL_C(m_scr, 5);
    ((SaveInitVars*)m_initVars)->f10 -= 1;
    SCR_TrackCurChange_C(lbl_1_bss_89C);
    return 2;
}

// TRACK_SaveManager_Init__15RS2_SaveManagerFPvUl
long RS2_SaveManager::TRACK_SaveManager_Init(void* self, unsigned long) {
    return ((RS2_SaveManager*)self)->_SaveManager_Init();
}

// TRACK_SaveManager_Check__15RS2_SaveManagerFPvUl
long RS2_SaveManager::TRACK_SaveManager_Check(void* self, unsigned long) {
    return ((RS2_SaveManager*)self)->_SaveManager_Check();
}

// TRACK_SaveManager_Wait__15RS2_SaveManagerFPvUl
long RS2_SaveManager::TRACK_SaveManager_Wait(void* self, unsigned long) {
    return ((RS2_SaveManager*)self)->_SaveManager_Wait();
}

// TRACK_SaveManager_Idle__15RS2_SaveManagerFPvUl
long RS2_SaveManager::TRACK_SaveManager_Idle(void* self, unsigned long) {
    return ((RS2_SaveManager*)self)->_SaveManager_Idle();
}

// TRACK_SaveManager_DBG_Profile__15RS2_SaveManagerFPvUl
long RS2_SaveManager::TRACK_SaveManager_DBG_Profile(void* self, unsigned long) {
    return ((RS2_SaveManager*)self)->_SaveManager_DBG_Profile();
}

// TRACK_SaveManager_Delete__15RS2_SaveManagerFPvUl
long RS2_SaveManager::TRACK_SaveManager_Delete(void* self, unsigned long) {
    return ((RS2_SaveManager*)self)->_SaveManager_Delete();
}

// TRACK_SaveManager_EndLoad__15RS2_SaveManagerFPvUl
long RS2_SaveManager::TRACK_SaveManager_EndLoad(void* self, unsigned long) {
    return ((RS2_SaveManager*)self)->_SaveManager_EndLoad();
}

// TRACK_SaveManager_Error__15RS2_SaveManagerFPvUl
long RS2_SaveManager::TRACK_SaveManager_Error(void* self, unsigned long) {
    return ((RS2_SaveManager*)self)->_SaveManager_Error();
}

// TRACK_SaveManager_Load__15RS2_SaveManagerFPvUl
long RS2_SaveManager::TRACK_SaveManager_Load(void* self, unsigned long) {
    return ((RS2_SaveManager*)self)->_SaveManager_Load();
}

// TRACK_SaveManager_Save__15RS2_SaveManagerFPvUl
long RS2_SaveManager::TRACK_SaveManager_Save(void* self, unsigned long) {
    return ((RS2_SaveManager*)self)->_SaveManager_Save();
}

// TRACK_SaveManager_EndSave__15RS2_SaveManagerFPvUl
long RS2_SaveManager::TRACK_SaveManager_EndSave(void* self, unsigned long) {
    return ((RS2_SaveManager*)self)->_SaveManager_EndSave();
}

// __ct__15RS2_SaveManagerFP3SCR
RS2_SaveManager::RS2_SaveManager(SCR* scr) : RS2_SaveManager_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}
// __dt__15RS2_SaveManagerFv
RS2_SaveManager::~RS2_SaveManager() {}

// Create__15RS2_SaveManagerFP3SCR
RS2_SaveManager* RS2_SaveManager::Create(SCR* scr) { return new RS2_SaveManager(scr); }
// StaticInit__15RS2_SaveManagerFv
// NONMATCHING: 85% base pointer of the static block is materialised after the libs call in ours
void RS2_SaveManager::StaticInit() {
    long* K = lbl_1_bss_898;
    RS2_SaveManager_libs::StaticInit();
    K[7] = LOA_pt_KeySearchRealAddress(0x4d31788d, 0);
    K[6] = LOA_pt_KeySearchRealAddress(0x4d31788b, 0);
    K[5] = LOA_pt_KeySearchRealAddress(0x4d317885, 0);
    K[4] = LOA_pt_KeySearchRealAddress(0x4d317889, 0);
    K[3] = LOA_pt_KeySearchRealAddress(0x0e30bed7, 0);
    K[2] = LOA_pt_KeySearchRealAddress(0x4d31787c, 0);
    K[1] = LOA_pt_KeySearchRealAddress(0x4d31787e, 0);
    K[0] = LOA_pt_KeySearchRealAddress(0x4d317879, 0);
}

// Init__15RS2_SaveManagerFP3SCR
void RS2_SaveManager::Init(SCR* scr) {}

// Cast_*_LIB overrides (bare blr in the original)
#pragma push
#pragma warning off (10184)
Damage_LIB* RS2_SaveManager::Cast_Damage_LIB() {}
CheckPoint_LIB* RS2_SaveManager::Cast_CheckPoint_LIB() {}
Message_LIB* RS2_SaveManager::Cast_Message_LIB() {}
Ingredient_LIB* RS2_SaveManager::Cast_Ingredient_LIB() {}
Quest_LIB* RS2_SaveManager::Cast_Quest_LIB() {}
#pragma pop
