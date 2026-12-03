#include "ai2cpp/interfaces.h"

struct TXT_tt_TextEval_ { long a; long b; };
struct SCR_tt_Signal_ { long a, b, c; char pad[0x54 - 12]; };
struct SCR_tt_Function_;
struct ZDE;
struct VIS;

extern void* lbl_1_bss_2E8[];
extern unsigned long lbl_1_bss_2EC;
extern void* lbl_1_bss_2F0;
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

class RS2_Hud_libs {
public:
    void RS2_Hud_IngredientTooltips_Off();
    void Hud_TutorialTooltips_Disable();
    void RS2_Hud_IngredientTooltips_On(object o, float f, unsigned short* s, long l);
    void Hud_RegisterForTooltip(object o, long l);
    void Hud_TutorialTooltips_AddToStack(long a, long b, unsigned short* s, float f);
};

class RS2_Dialog_libs {
public:
    long Dialog_IsPlaying();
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

void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* p);
VIS* MATANIM_CreateInstanceAnim_C(VIS* v, long l);
void MATANIM_SetInt_C(long a, long b, long c, long d);
long SCR_IsModel_C(SCR* s, unsigned long id);
void TXT_GetByRank_C(long a, long b, TXT_tt_TextEval_* ev);
unsigned short* TXT_cwstr_C(TXT_tt_TextEval_* ev);
long IO_JoystickButtonPressed_C(long a, long b);
float TIME_GetDT_C();
long MTH_IntMax_C(long a, long b);
void MTH_VecGlobalToLocal_C(OBJ* o, MTH_tt_Vector3* in, MTH_tt_Vector3* out);
float MTH_FloatAbs_C(float f);
long ZDE_ZdeMdfGetAllOverlaps_C(ZDE* z, OBJ** arr, long a, long b);
long ZDE_ZdePosOverlap_C(ZDE* z, MTH_tt_Vector3* p);
void SCR_CBAdd_C(SCR* scr, long n, SCR_tt_Signal_* sig);
void SCR_TrackCurChange_C(SCR_tt_Function_* f);
void* LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);
void SCR_CreateSignal(SCR* scr, char* name, long (*cb)(void*, ViD_tt_Stock_&));

#define UNI_NATIVE(off) (SCR_go_GetNativeObject((SCR*)(*(void**)((char*)SCR_go_GetUniverseInit() + (off)))))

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

long RS2_MissionBoard_libs::RS2_MissionBoard_OnDestroy(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_Hud_libs*)UNI_NATIVE(0x13e84))->RS2_Hud_IngredientTooltips_Off();
    ((RS2_Hud_libs*)UNI_NATIVE(0x13e84))->Hud_TutorialTooltips_Disable();
    ((RS2_MissionBoard_IV*)m_initVars)->m_state = 0;
    return 0;
}

// NONMATCHING: 99.5% original stack frame is 0x70 (ours 0x30); extra unexplained locals
long RS2_MissionBoard_libs::RS2_MissionBoard_FirstInit(ViD_tt_Stock_& stk) {
    SCR_tt_Signal_ sig;
    SCR2CPP_Context ctx(m_scr);
    ((long (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(&sig, m_scr, "RS2_MissionBoard_OnDestroy", &RS2_MissionBoard_libs::TRIGGER_RS2_MissionBoard_OnDestroy);
    SCR_CBAdd_C(m_scr, 0xDFFFF, &sig);
    return 0;
}

void RS2_MissionBoard_libs::RS2_MissionBoard_CheckTier() {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_MissionBoard_IV*)m_initVars)->m_unlock = ((RS2_QuestManager_libs*)UNI_NATIVE(0x13e94))->QuestManager_IsUnlockTier();
    if (((RS2_MissionBoard_IV*)m_initVars)->m_unlock != 0) {
        ((RS2_MissionBoard_IV*)m_initVars)->m_tier = ((RS2_QuestManager_libs*)UNI_NATIVE(0x13e94))->QuestManager_GetCurrentTier() + 1;
    } else {
        ((RS2_MissionBoard_IV*)m_initVars)->m_tier = ((RS2_QuestManager_libs*)UNI_NATIVE(0x13e94))->QuestManager_GetCurrentTier();
    }
}

// NONMATCHING: 99.9% last two adds of the slot index are in a different register order
void RS2_MissionBoard_libs::RS2_MissionBoard_InitPosterMat() {
    SCR2CPP_Context ctx(m_scr);
    long K = 0x10000000;
    long arr[5];
    for (long row = 0; row < 6; row++) {
        for (long col = 0; col < 3; col++) {
            OBJ* entry = *(OBJ**)(row * 12 + (char*)m_initVars + col * 4);
            if (entry) {
                VIS* o = (VIS*)OBJ_MDFGet_C(entry, 3, 0);
                if (o) {
                    VIS* anim = MATANIM_CreateInstanceAnim_C(o, 0);
                    MATANIM_SetInt_C((long)anim, 2, K + 1, 0);
                    MATANIM_SetInt_C((long)anim, 4, K + 1, 0);
                    if (row < ((RS2_MissionBoard_IV*)m_initVars)->m_tier) {
                        MATANIM_SetInt_C((long)anim, 0, K + 1, 0);
                        if (col == 0) {
                            MATANIM_SetInt_C((long)anim, 3, K + 1, 0);
                            MATANIM_SetInt_C((long)anim, 1, K + 1, 1);
                        } else {
                            MATANIM_SetInt_C((long)anim, 1, K + 1, 0);
                            MATANIM_SetInt_C((long)anim, 3, K + 1, 1);
                        }
                    } else {
                        MATANIM_SetInt_C((long)anim, 3, K + 1, 0);
                        MATANIM_SetInt_C((long)anim, 1, K + 1, 0);
                        MATANIM_SetInt_C((long)anim, 0, K + 1, 1);
                    }
                    long mx = MTH_IntMax_C(4 - ((RS2_MissionBoard_IV*)m_initVars)->m_maxTier, 0);
                    long slot = (row + col * 6) + mx + 1;
                    slot = ((RS2_QuestManager_libs*)UNI_NATIVE(0x13e94))->QuestManager_GetQuestMenuPlayerFromSlot(slot);
                    slot = ((RS2_QuestManager_libs*)UNI_NATIVE(0x13e94))->QuestManager_GetQuestRelatedSafeplace(slot);
                    o = MATANIM_CreateInstanceAnim_C(o, 1);
                    arr[0] = 0; arr[1] = 0; arr[2] = 0; arr[3] = 0; arr[4] = 0;
                    if (slot != -1) {
                        arr[slot] = 1;
                    } else {
                        arr[4] = 1;
                    }
                    MATANIM_SetInt_C((long)o, 0, K + 1, arr[0]);
                    MATANIM_SetInt_C((long)o, 1, K + 1, arr[1]);
                    MATANIM_SetInt_C((long)o, 2, K + 1, arr[3]);
                    MATANIM_SetInt_C((long)o, 3, K + 1, arr[2]);
                    MATANIM_SetInt_C((long)o, 4, K + 1, arr[4]);
                }
            }
        }
    }
}

void RS2_MissionBoard_libs::RS2_MissionBoard_PosterBlink(long a, long b) {
    SCR2CPP_Context ctx(m_scr);
    long K = 0x10000000;
    if (b != 0) {
        MATANIM_SetInt_C(a, 2, K + 1, ((RS2_MissionBoard_IV*)m_initVars)->m_flag54);
        MATANIM_SetInt_C(a, 1, K + 1, ((RS2_MissionBoard_IV*)m_initVars)->m_flag54 == 0);
    } else {
        MATANIM_SetInt_C(a, 4, K + 1, ((RS2_MissionBoard_IV*)m_initVars)->m_flag54);
        MATANIM_SetInt_C(a, 3, K + 1, ((RS2_MissionBoard_IV*)m_initVars)->m_flag54 == 0);
    }
}

void RS2_MissionBoard_libs::RS2_MissionBoard_NewTierBlink() {
    SCR2CPP_Context ctx(m_scr);
    if (((RS2_MissionBoard_IV*)m_initVars)->m_unlock != 0) {
        ((RS2_MissionBoard_IV*)m_initVars)->m_flag54 = ((RS2_MissionBoard_IV*)m_initVars)->m_flag54 == 0;
        for (long i = 0; i < 3; i++) {
            OBJ* e = *(OBJ**)((char*)m_initVars + ((RS2_MissionBoard_IV*)m_initVars)->m_tier * 12 + i * 4 - 12);
            if (e) {
                VIS* o = (VIS*)OBJ_MDFGet_C(e, 3, 0);
                if (o) {
                    if (i == 0) {
                        VIS* anim = MATANIM_CreateInstanceAnim_C(o, 0);
                        RS2_MissionBoard_PosterBlink((long)anim, 1);
                    } else {
                        VIS* anim = MATANIM_CreateInstanceAnim_C(o, 0);
                        RS2_MissionBoard_PosterBlink((long)anim, 0);
                    }
                }
            }
        }
    } else {
        RS2_MissionBoard_InitPosterMat();
    }
}

// NONMATCHING: 98.8% loop induction and constant zero registers differ (_savegpr_23 vs _savegpr_22)
void RS2_MissionBoard_libs::RS2_MissionBoard_TakeMission() {
    SCR2CPP_Context ctx(m_scr);
    if (((RS2_Dialog_libs*)UNI_NATIVE(0x13eb0))->Dialog_IsPlaying()) {
        return;
    }
    OBJ* arr[5];
    arr[0] = 0; arr[1] = 0; arr[2] = 0; arr[3] = 0; arr[4] = 0;
    long n = ZDE_ZdeMdfGetAllOverlaps_C((ZDE*)((RS2_MissionBoard_IV*)m_initVars)->m_zde, arr, 5, 4);
    long found = 0;
    if (n > 0) {
        long off = 0;
        for (long i = 0; i < n; i++, off += 4) {
            OBJ* o = (OBJ*)OBJ_MDFGet_C(*(OBJ**)((char*)arr + off), 0, 0);
            if (o) {
                if (SCR_IsModel_C((SCR*)o, lbl_1_bss_2EC)) {
                    found = 1;
                    long st = ((RS2_MissionBoard_IV*)m_initVars)->m_state;
                    if (st != 1) {
                        if (st == 2) {
                            ((RS2_Hud_libs*)UNI_NATIVE(0x13e84))->Hud_TutorialTooltips_Disable();
                        }
                        ObjFromHandle ob(SCR_ObjMe_C());
                        ((RS2_Hud_libs*)UNI_NATIVE(0x13e84))->RS2_Hud_IngredientTooltips_On(ob, 1.0f, (unsigned short*)L"", 2);
                        ((RS2_MissionBoard_IV*)m_initVars)->m_state = 1;
                    }
                    if (IO_JoystickButtonPressed_C(0, 1)) {
                        ((RS2_QuestManager_libs*)UNI_NATIVE(0x13e94))->QuestManager_TierUpdate();
                        ((RS2_QuestManager_libs*)UNI_NATIVE(0x13e94))->QuestManager_UseMissionBoard(1);
                        RS2_MissionBoard_InitPosterMat();
                    }
                }
            }
        }
    }
    if (found == 0) {
        MTH_tt_Vector3 p;
        OBJ_PosGet_C((OBJ*)lbl_1_bss_2F0, &p);
        if (ZDE_ZdePosOverlap_C((ZDE*)((RS2_MissionBoard_IV*)m_initVars)->m_zde, &p)) {
            found = 1;
            long st = ((RS2_MissionBoard_IV*)m_initVars)->m_state;
            if (st != 1) {
                if (st == 2) {
                    ((RS2_Hud_libs*)UNI_NATIVE(0x13e84))->Hud_TutorialTooltips_Disable();
                }
                ObjFromHandle ob(SCR_ObjMe_C());
                ((RS2_Hud_libs*)UNI_NATIVE(0x13e84))->RS2_Hud_IngredientTooltips_On(ob, 1.0f, (unsigned short*)L"", 2);
                ((RS2_MissionBoard_IV*)m_initVars)->m_state = 1;
            }
            if (IO_JoystickButtonPressed_C(0, 1)) {
                ((RS2_QuestManager_libs*)UNI_NATIVE(0x13e94))->QuestManager_TierUpdate();
                ((RS2_QuestManager_libs*)UNI_NATIVE(0x13e94))->QuestManager_UseMissionBoard(1);
                RS2_MissionBoard_InitPosterMat();
            }
        }
    }
    if (found == 0) {
        if (((RS2_MissionBoard_IV*)m_initVars)->m_state == 1) {
            ((RS2_Hud_libs*)UNI_NATIVE(0x13e84))->RS2_Hud_IngredientTooltips_Off();
            ((RS2_MissionBoard_IV*)m_initVars)->m_state = 0;
        }
    }
}

long RS2_MissionBoard_libs::MissionBoard_CanDisplayTTHere() {
    SCR2CPP_Context ctx(m_scr);
    vector d, b, a, loc;
    OBJ_PosGet_C(m_obj, &a);
    OBJ_PosGet_C((OBJ*)lbl_1_bss_2E8[0], &b);
    d.z = b.z - a.z;
    d.y = b.y - a.y;
    d.x = b.x - a.x;
    MTH_VecGlobalToLocal_C(m_obj, &d, &loc);
    d.x = loc.x;
    d.y = loc.y;
    d.z = loc.z;
    if (MTH_FloatAbs_C(d.x) < 5.5f) {
        if (MTH_FloatAbs_C(10.0f + d.y) < 10.0f) {
            return 1;
        }
    }
    return 0;
}

long RS2_MissionBoard_libs::TRIGGER_RS2_MissionBoard_OnDestroy(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_MissionBoard_libs*)self)->RS2_MissionBoard_OnDestroy(stk);
}

long RS2_MissionBoard_libs::TRIGGER_RS2_MissionBoard_FirstInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_MissionBoard_libs*)self)->RS2_MissionBoard_FirstInit(stk);
}

// NONMATCHING: 53.2% pointer to lbl_1_bss_2E8 is computed late; the original computes it before the first call
void RS2_MissionBoard_libs::RS2_MissionBoard_Functions_StaticInit() {
    void** p = &lbl_1_bss_2E8[0];
    long K = 0x10000000;
    p[2] = LOA_pt_KeySearchRealAddress(K + 0x14e, 0);
    p[1] = (void*)(K + 0x66);
    p[0] = LOA_pt_KeySearchRealAddress(0x0830030c, 0);
}

RS2_MissionBoard_libs::RS2_MissionBoard_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_fnInitRes = RS2_MissionBoard_Functions_Init(scr);
}

RS2_MissionBoard_libs::~RS2_MissionBoard_libs() {}

void RS2_MissionBoard_libs::StaticInit() {
    RS2_MissionBoard_Functions_StaticInit();
}

void RS2_MissionBoard_libs::Init(SCR* scr) {
    m_fnInitRes = RS2_MissionBoard_Functions_Init(scr);
}

long RS2_MissionBoard_libs::RS2_MissionBoard_Functions_Init(SCR* scr) {
    return 0;
}
