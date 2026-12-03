#include "ai2cpp/interfaces.h"

// Free engine helpers used by this file (mangled names from the original symbols).
struct MDF;
struct RS2_LoadingManager_libs { long RS2_LoadingManager_IsLoadingfinished(); };
struct RS2_Pawn_Player_libs { long PawnPlr_IsInExplorationMode(); };
struct RS2_SaveManager_libs { void SaveManager_Save(long); };
char* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
OBJ* MDF_OwnerGet_C(MDF* m);
long Global_IsTransitingMaps(SCR* scr, object o);
long Global_IsInChallenge(SCR* scr, object o);
void Universe_Copy_Raw2Map(SCR* scr, object o, long a);
long TIME_RealElapsed_C(float a, float b);

object lbl_1_bss_FC0;  // constructed by this unit's static initializer (fn_1_263FBC)
#define lbl_1_bss_FC0 (*(void**)&lbl_1_bss_FC0)

class RS2_CheckPointMgr_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0xC
    void* m_initVars;   // 0x10
    void* m_staticVars;   // 0x14
    void* m_CheckPointMgr_Functions_Init_18;   // 0x18
    void* m_CheckPointMgr_Public_Init_1c;   // 0x1C
    RS2_CheckPointMgr_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_CheckPointMgr_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    long CheckPointMgr_ActualCBCheckpoint(ViD_tt_Stock_&);
    long CheckPointMgr_ActualDoCheckpoint();
    long CheckPointMgr_FirstInit(ViD_tt_Stock_&);
    long CheckPointMgr_Functions_Init(SCR*);
    static void CheckPointMgr_Functions_StaticInit();
    long CheckPointMgr_Public_Init(SCR*);
    static void CheckPointMgr_Public_StaticInit();
    long CheckPointMgr_SaveCheckPointByKey(unsigned long, long, long);
    long CheckPointMgr_SaveCheckPoint(object, long, long);
    void CheckPointMgr_VerbosePostpone(long, long, long);
    void CheckPointMgr_VerboseRequest();
    void CheckPointMgr_Verbose(long, long);
    long TExec_SaveCheckPoint(ViD_tt_Stock_&);
    static long TRIGGER_CheckPointMgr_ActualCBCheckpoint(void*, ViD_tt_Stock_&);
    static long TRIGGER_CheckPointMgr_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_SaveCheckPoint(void*, ViD_tt_Stock_&);
};

class RS2_CheckPointMgr : public RS2_CheckPointMgr_libs {
public:
    void* m_vars;   // 0x20
    void* m_initVars;   // 0x24
    void* m_staticVars;   // 0x28
    RS2_CheckPointMgr(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_CheckPointMgr();
    static RS2_CheckPointMgr* Create(SCR*);
    static long TRACK_CheckPointMgr_Idle(void*, unsigned long);
    long _CheckPointMgr_Idle();
};

// Universe word at byte offset OFF (lwz off(addis univ,1)).
#define UNIV_L(off) (*(long*)((char*)SCR_go_GetUniverseInit() + (off)))

long RS2_CheckPointMgr::_CheckPointMgr_Idle() {
    if (*(long*)((char*)m_initVars + 0x8) == 0) goto L_BDC;
    if (!((RS2_LoadingManager_libs*)SCR_go_GetNativeObject((SCR*)UNIV_L(0x13e88)))->RS2_LoadingManager_IsLoadingfinished()) goto L_BDC;
    if (((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)UNIV_L(0x13e6c)))->PawnPlr_IsInExplorationMode()) goto L_BC4;
    if ((unsigned long)UNIV_L(0x13c58) + 0x10000 == 0xffff) goto L_BDC;
L_BC4:
    CheckPointMgr_SaveCheckPointByKey(*(unsigned long*)((char*)m_initVars + 0x14), *(long*)((char*)m_initVars + 0xC), *(long*)((char*)m_initVars + 0x10));
L_BDC:
    if (UNIV_L(0x13c94) == 0) goto L_C90;
    if (*(long*)((char*)m_initVars + 0x8) != 0) goto L_C90;
    if (UNIV_L(0x13e68) != 0) goto L_C28;
    UNIV_L(0x13c94) = 0;
    goto L_C90;
L_C28:
    {
        OBJ* owner = MDF_OwnerGet_C((MDF*)UNIV_L(0x13e68));
        if (Global_IsTransitingMaps(m_scr, *(object*)&m_obj)) {
            object a = *(object*)&owner;
            CheckPointMgr_SaveCheckPoint(a, 0, 6);
            goto L_C90;
        }
        object b = *(object*)&owner;
        CheckPointMgr_SaveCheckPoint(b, 1, 6);
    }
L_C90:
    if (UNIV_L(0x13cb4) == 0) goto L_D34;
    if (Global_IsInChallenge(m_scr, *(object*)&m_obj)) goto L_D34;
    if (UNIV_L(0x13cb8) == 0) goto L_D04;
    Universe_Copy_Raw2Map(m_scr, *(object*)&m_obj, 0);
    UNIV_L(0x13cb8) = 0;
L_D04:
    ((RS2_SaveManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_FC0, 0, 0)))->SaveManager_Save(1);
    UNIV_L(0x13cb4) = 0;
L_D34:
    if (UNIV_L(0x13918) == 2) UNIV_L(0x13918) = 0;
    if (UNIV_L(0x13918) != 0) UNIV_L(0x13918) = 2;
    if (!TIME_RealElapsed_C(*(float*)((char*)m_initVars + 0x4), 60.0f)) goto L_DA4;
    *(long*)m_initVars = 1;
L_DA4:
    return 2;
}

long RS2_CheckPointMgr::TRACK_CheckPointMgr_Idle(void* self, unsigned long) {
    return ((RS2_CheckPointMgr*)self)->_CheckPointMgr_Idle();
}

RS2_CheckPointMgr::RS2_CheckPointMgr(SCR* scr) : RS2_CheckPointMgr_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_CheckPointMgr::~RS2_CheckPointMgr() {}

RS2_CheckPointMgr* RS2_CheckPointMgr::Create(SCR* scr) { return new RS2_CheckPointMgr(scr); }

void RS2_CheckPointMgr::StaticInit() {
    RS2_CheckPointMgr_libs::StaticInit();
    lbl_1_bss_FC0 = LOA_pt_KeySearchRealAddress(0x4d317880, 0);
}

void RS2_CheckPointMgr::Init(SCR* scr) {}

#pragma warning off (10184)
Quest_LIB* RS2_CheckPointMgr::Cast_Quest_LIB() {}
Ingredient_LIB* RS2_CheckPointMgr::Cast_Ingredient_LIB() {}
Message_LIB* RS2_CheckPointMgr::Cast_Message_LIB() {}
#pragma warning reset (10184)
CheckPoint_LIB* RS2_CheckPointMgr::Cast_CheckPoint_LIB() { return this; }
#pragma warning off (10184)
Damage_LIB* RS2_CheckPointMgr::Cast_Damage_LIB() {}
#pragma warning reset (10184)
