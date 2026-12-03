#include "ai2cpp/interfaces.h"

struct TXT_tt_TextEval_ { long a; long b; };
struct SCR_tt_Function_;

extern SCR_tt_Function_* lbl_1_bss_2F8;

// m_initVars layout (RS2_MissionBoard_libs / RS2_MissionBoard)
struct RS2_MissionBoard_IV {
    void* m_poster[6][3];   // 0x00
    long m_tier;            // 0x48
    long m_unlock;          // 0x4C
    long m_maxTier;         // 0x50
    long m_flag54;          // 0x54
    long m_state;           // 0x58
    float m_timer;          // 0x5C
    float m_threshold;      // 0x60
    void* m_zde;            // 0x64
};

struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };

long SCR_ObjMe_C();
float TIME_GetDT_C();
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
void TXT_GetByRank_C(long a, long b, TXT_tt_TextEval_* ev);
unsigned short* TXT_cwstr_C(TXT_tt_TextEval_* ev);
void SCR_TrackCurChange_C(SCR_tt_Function_* f);
void* LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);

#define UNI_NATIVE(off) (SCR_go_GetNativeObject((SCR*)(*(void**)((char*)SCR_go_GetUniverseInit() + (off)))))

class RS2_Hud_libs {
public:
    void RS2_Hud_IngredientTooltips_Off();
    void Hud_TutorialTooltips_Disable();
    void RS2_Hud_IngredientTooltips_On(object o, float f, unsigned short* s, long l);
    void Hud_RegisterForTooltip(object o, long l);
    void Hud_TutorialTooltips_AddToStack(long a, long b, unsigned short* s, float f);
};

class RS2_QuestManager_libs {
public:
    long QuestManager_IsUnlockTier();
    long QuestManager_GetCurrentTier();
    long QuestManager_GetMaxTier();
    long QuestManager_GetQuestMenuPlayerFromSlot(long s);
    long QuestManager_GetQuestRelatedSafeplace(long s);
    void QuestManager_TierUpdate();
    void QuestManager_UseMissionBoard(long b);
};

class RS2_MissionBoard_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;        // 0x8
    void* m_initVars;    // 0xC
    void* m_staticVars;  // 0x10
    long m_fnInitRes;    // 0x14
    RS2_MissionBoard_libs(SCR* scr);
    virtual ~RS2_MissionBoard_libs();
    long RS2_MissionBoard_OnDestroy(ViD_tt_Stock_& stk);
    long RS2_MissionBoard_FirstInit(ViD_tt_Stock_& stk);
    void RS2_MissionBoard_CheckTier();
    void RS2_MissionBoard_InitPosterMat();
    void RS2_MissionBoard_PosterBlink(long a, long b);
    void RS2_MissionBoard_NewTierBlink();
    void RS2_MissionBoard_TakeMission();
    long MissionBoard_CanDisplayTTHere();
    static long TRIGGER_RS2_MissionBoard_OnDestroy(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_RS2_MissionBoard_FirstInit(void* self, ViD_tt_Stock_& stk);
    static void RS2_MissionBoard_Functions_StaticInit();
    long RS2_MissionBoard_Functions_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

class RS2_MissionBoard : public RS2_MissionBoard_libs {
public:
    void* m_vars;        // 0x18
    void* m_initVars;    // 0x1C
    void* m_staticVars;  // 0x20
    RS2_MissionBoard(SCR* scr);
    virtual ~RS2_MissionBoard();
    static RS2_MissionBoard* Create(SCR* scr);
    long _RS2_MissionBoard_Init();
    long _RS2_MissionBoard_Loop();
    static long TRACK_RS2_MissionBoard_Init(void* self, unsigned long);
    static long TRACK_RS2_MissionBoard_Loop(void* self, unsigned long);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB() {}
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() {}
    virtual Message_LIB* Cast_Message_LIB() {}
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Quest_LIB* Cast_Quest_LIB() {}
};

long RS2_MissionBoard::_RS2_MissionBoard_Init() {
    ((RS2_MissionBoard_IV*)m_initVars)->m_zde = OBJ_MDFGet_C(m_obj, 0x13, 0);
    ((RS2_MissionBoard_IV*)m_initVars)->m_tier = ((RS2_QuestManager_libs*)UNI_NATIVE(0x13e94))->QuestManager_GetCurrentTier();
    ((RS2_MissionBoard_IV*)m_initVars)->m_maxTier = ((RS2_QuestManager_libs*)UNI_NATIVE(0x13e94))->QuestManager_GetMaxTier();
    RS2_MissionBoard_InitPosterMat();
    SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_2F8);
    return 2;
}

long RS2_MissionBoard::_RS2_MissionBoard_Loop() {
    float dt = TIME_GetDT_C();
    ((RS2_MissionBoard_IV*)m_initVars)->m_timer = ((RS2_MissionBoard_IV*)m_initVars)->m_timer + dt;
    if (((RS2_MissionBoard_IV*)m_initVars)->m_timer > ((RS2_MissionBoard_IV*)m_initVars)->m_threshold) {
        RS2_MissionBoard_NewTierBlink();
        ((RS2_MissionBoard_IV*)m_initVars)->m_timer = 0.0f;
        if (((RS2_MissionBoard_IV*)m_initVars)->m_unlock != 0) {
            if (((RS2_MissionBoard_IV*)m_initVars)->m_state == 0) {
                if (MissionBoard_CanDisplayTTHere()) {
                    ObjFromHandle ob(SCR_ObjMe_C());
                    ((RS2_Hud_libs*)UNI_NATIVE(0x13e84))->Hud_RegisterForTooltip(ob, 0);
                    TXT_tt_TextEval_ cp;
                    TXT_tt_TextEval_ ev;
                    TXT_GetByRank_C(0x95303257, 3, &ev);
                    cp = ev;
                    unsigned short* s = TXT_cwstr_C(&cp);
                    ((RS2_Hud_libs*)UNI_NATIVE(0x13e84))->Hud_TutorialTooltips_AddToStack(0, 0x3e8, s, -1.0f);
                    ((RS2_MissionBoard_IV*)m_initVars)->m_state = 2;
                }
            } else if (((RS2_MissionBoard_IV*)m_initVars)->m_state == 2) {
                if (!MissionBoard_CanDisplayTTHere()) {
                    ((RS2_Hud_libs*)UNI_NATIVE(0x13e84))->Hud_TutorialTooltips_Disable();
                    ((RS2_MissionBoard_IV*)m_initVars)->m_state = 0;
                }
            }
        } else {
            if (((RS2_MissionBoard_IV*)m_initVars)->m_state == 2) {
                ((RS2_Hud_libs*)UNI_NATIVE(0x13e84))->Hud_TutorialTooltips_Disable();
                ((RS2_MissionBoard_IV*)m_initVars)->m_state = 0;
            }
        }
    }
    RS2_MissionBoard_CheckTier();
    RS2_MissionBoard_TakeMission();
    return 2;
}

long RS2_MissionBoard::TRACK_RS2_MissionBoard_Init(void* self, unsigned long) {
    return ((RS2_MissionBoard*)self)->_RS2_MissionBoard_Init();
}

long RS2_MissionBoard::TRACK_RS2_MissionBoard_Loop(void* self, unsigned long) {
    return ((RS2_MissionBoard*)self)->_RS2_MissionBoard_Loop();
}

RS2_MissionBoard::RS2_MissionBoard(SCR* scr) : RS2_MissionBoard_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_MissionBoard::~RS2_MissionBoard() {}

RS2_MissionBoard* RS2_MissionBoard::Create(SCR* scr) {
    return new RS2_MissionBoard(scr);
}

void RS2_MissionBoard::StaticInit() {
    RS2_MissionBoard_libs::StaticInit();
    lbl_1_bss_2F8 = (SCR_tt_Function_*)LOA_pt_KeySearchRealAddress(0x7e306813, 0);
}

void RS2_MissionBoard::Init(SCR* scr) {}
