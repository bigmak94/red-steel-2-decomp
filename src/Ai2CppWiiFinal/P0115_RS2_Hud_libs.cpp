#include "ai2cpp/interfaces.h"

long SCR_ObjMe_C();
void MGM_SetIntProperty_C(long, long, long, long, long);
void MGM_PushPageFromName_C(char*, long, long);
void Global_Pause(SCR*, object, long, long);
void MGM_SetStringProperty_C(long, long, long, char*, long);
void MGM_SetWStringProperty_C(long, long, long, unsigned short*, long);
void SCR_string2unichar_C(long*, char*, long);
void DBG_TraceError_C(SCR*, long, char*);
float SlowMotion_GetRealDT(SCR*, object);
void OBJ_PosGet_C(OBJ*, MTH_tt_Vector3*);
void OBJ_SightGet_C(OBJ*, MTH_tt_Vector3*);
float MTH_VecAngle_C(MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_Vector3*);
float MTH_FloatAbs_C(float);
float MTH_FloatBlend_C(float, float, float);
float MTH_FloatATan2_C(float, float);
float MTH_FloatSin_C(float);
float MTH_FloatCos_C(float);
void MGM_SetFloatProperty_C(long, long, long, float, long);
struct MTH_tt_Curve;
float MTH_FloatCurve_C(MTH_tt_Curve*, float);
float MTH_FloatLimit_C(float, float, float);
void CAM_View3Dto2D_C(long, MTH_tt_Vector3*, MTH_tt_Vector3*);
long MGM_GetViewportWidth_C();
long MGM_GetViewportHeight_C();
SCR* OBJ_MDFGet_C(OBJ*, long, long);
long OBJ_GetModifier(SCR*, object, object, unsigned long);
struct TXT_tt_TextEval_ { long a; long b; };
void TXT_GetByRank_C(long, long, TXT_tt_TextEval_*);
unsigned short* TXT_cwstr_C(TXT_tt_TextEval_*);
class FK_NativeStub : public SCR2CPP_BaseModel {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual vector s16();
};

struct ObjFromPtr : object { ObjFromPtr(void* p) { m_handle = p; } };
void SCR_strformat_i_C(long*, long*, long, long);
void* SCR_unichar2string_C(long*);
unsigned short* SCR_string2wstring_C(char*);
void OBJ_ControlSet_C(OBJ*, long, long);
void Global_UnPause(SCR*, object, long, long);
class RS2_Spawner_Player_libs {
public:
    long Spawner_Get_NbSheriffStar();
    long Spawner_Get_NbHiddenToken();
};

class RS2_InputManager_libs {
public:
    void InputManager_PopContext(long);
    void InputManager_PushContext(long);
    long InputManager_GetContext();
};
void* LOA_pt_KeySearchRealAddress(unsigned long, unsigned long);
float TIME_Get_C();
float TIME_GetDT_C();
void* SCR_go_GetNativeObject(SCR*);
void* SCR_go_GetUniverseInit();

class RS2_Menu_libs {
public:
    void Menu_Enable(long);
    long Menu_CurrentMagmaContext();
    void Menu_PushMagmaContext(long);
    void Menu_PopMagmaContext(long);
};

class RS2_Hud_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_vars;        // 0xC
    void* m_initVars;    // 0x10
    void* m_staticVars;  // 0x14
    char m_pad18[0x38];
    RS2_Hud_libs(SCR* scr);
    virtual ~RS2_Hud_libs();
    virtual long Hud_Tutorial_Spoiler_EQ();
    virtual long Hud_Tutorial_Spoiler_SW();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    void Hud_TutorialText_ShiftStack();
    void Hud_TutorialText_EmptyStack();
    void Hud_TutorialText_Disable();
    void Hud_TutorialText_SplashScreen_Open(long, unsigned short*, unsigned short*);
    void Hud_TutorialText_SplashScreen_Closed();
    long Hud_TutorialText_SplashScreen_IsOpen();
    void Hud_Timer_FadeIn();
    void Hud_Timer_FadeOut();
    void Hud_Timer_SetText(char*, char*);
    void Hud_Timer_GameOverSet();
    void Hud_Timer_WarningSet();
    void Hud_Timer_NormalSet();
    static void Hud_Tutorial_Text_Functions_StaticInit();
    unsigned short* RS2_Hud_Stuff_GetCount(long);
    unsigned short* RS2_Hud_Stuff_GetMoney(long);
    void RS2_Hud_Stuff_Display();
    unsigned short* Hud_IntToWString(long, char*);
    void Hud_DisplayMoney(long, long, long, long, long, long, long);
    void RS2_Hud_Stuff_Hide();
    void RS2_Hud_Stuff_Push(long, unsigned short*, long);
    void RS2_Hud_Stuff_Pop();
    void RS2_Hud_Stuff_Update();
    static void RS2_Hud_Stuff_StaticInit();
    void Hud_UpdateFightScore(long);
    void Hud_SetDisplayFightScore(long);
    void Hud_FightScoreCurInputScoreMoveUp();
    void Hud_FightScoreCurInputTextFadeIn();
    void Hud_FightScoreCurInputTextFadeOut();
    void Hud_FightScoreAddInputScore(long, unsigned short*, long, long);
    void Hud_FightScoreCurInputScoreRemoveFromQueue();
    void Hud_UpdateRollingMoney();
    void Hud_FightScoreLoop();
    void RS2_Hud_FinishKillTooltips_On(object, long, float);
    void RS2_Hud_FinishKillTooltips_Off();
    void RS2_Hud_IngredientTooltips_On(object, float, unsigned short*, long);
    void RS2_Hud_IngredientTooltips_Off();
    void RS2_Hud_IngredientTooltips_Update();
    void RS2_Hud_IngredientTooltips_Success(long);
    void RS2_Hud_IngredientTooltips_Failed(long);
    void RS2_Hud_IngredientTooltips_Warning(long);
    void Hud_IngredientTooltipInit();
    static void RS2_Hud_IngredientTooltips_StaticInit();
    void RS2_Hud_FinishKillTooltips_NotifyFinishKill(long, long);
    static void RS2_Hud_FinishKillTooltips_StaticInit();
    long RS2_Hud_FinishKillTooltips_Init(SCR* scr);
    long RS2_Hud_Stuff_Init(SCR* scr);
    static void RS2_Hud_FigthScores_StaticInit();
    long RS2_Hud_FigthScores_Init(SCR* scr);
    long Hud_Tutorial_Text_Functions_Init(SCR* scr);
    void Hud_FightScoreInit();
    long Hud_GetCurrentFightScore();
    long Hud_FightScorePoppingEnded();
};

object lbl_1_bss_408;  // constructed by this unit's static initializer (fn_1_A50FC)
#define lbl_1_bss_408 (*(void**)&lbl_1_bss_408)
static unsigned long lbl_1_bss_410;
static void* lbl_1_bss_418;
object lbl_1_bss_40C;  // constructed by this unit's static initializer (fn_1_A50FC)
#define lbl_1_bss_40C (*(void**)&lbl_1_bss_40C)

#define IVL(o) (*(long*)((char*)m_initVars + (o)))
#define IVF(o) (*(float*)((char*)m_initVars + (o)))
#define IVP(o) (*(void**)((char*)m_initVars + (o)))

static const unsigned long s_emptyWide2018[2] = {0, 0};
static unsigned short s_wideSpace[2] = {0x20, 0};

#define UNIV_SCR(off) (*(SCR**)((char*)SCR_go_GetUniverseInit() + (off)))

void RS2_Hud_libs::Hud_TutorialText_ShiftStack() {
    SCR2CPP_Context ctx(m_scr);
    IVL(0x81c) -= 1;
    long i;
    for (i = 0; i < IVL(0x81c); i++) {
        ((float*)((char*)m_initVars + 0x838))[i] = ((float*)((char*)m_initVars + 0x838))[i + 1];
        ((long*)((char*)m_initVars + 0x824))[i] = ((long*)((char*)m_initVars + 0x824))[i + 1];
    }
}

void RS2_Hud_libs::Hud_TutorialText_EmptyStack() {
    SCR2CPP_Context ctx(m_scr);
    IVL(0x81c) = 0;
}

void RS2_Hud_libs::Hud_TutorialText_Disable() {
    SCR2CPP_Context ctx(m_scr);
    if (IVL(0x818) != 0) {
        MGM_SetIntProperty_C(0x9c17cf98, 0x4d, 0, 0x1e, 0);
        Hud_TutorialText_EmptyStack();
        IVL(0x818) = 0;
    }
}

// original references these data blobs one by one (they belong to other units): no pooling here
#pragma push
#pragma pool_data off
void RS2_Hud_libs::Hud_TutorialText_SplashScreen_Open(long a, unsigned short* p1, unsigned short* p2) {
    SCR2CPP_Context ctx(m_scr);
    if (IVL(0x84c) == 0) {
        IVL(0x84c) = 1;
        IVF(0x708) = 0.0f;
        IVF(0x70c) = 0.0f;
        IVF(0x710) = 0.0f;
        RS2_Hud_IngredientTooltips_Off();
        long r31 = 0;
        if (((RS2_Menu_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e80)))->Menu_CurrentMagmaContext() != 0) {
            if (((RS2_InputManager_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e78)))->InputManager_GetContext() == 7) {
                r31 = 1;
                ((RS2_Menu_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e80)))->Menu_PushMagmaContext(0);
            }
        }
        switch (a) {
        case 0:
            MGM_PushPageFromName_C("P_1_TUTO_SPLASH_START", 0, 1);
            MGM_SetWStringProperty_C(0x5d7d0ea2, 0x15, 0, p1, 0);
            MGM_SetWStringProperty_C(0xf371fa86, 0x15, 0, p2, 0);
            IVL(0x850) = 1;
            break;
        case 1:
            MGM_PushPageFromName_C("P_1_TUTO_SPLASH_END", 0, 1);
            MGM_SetWStringProperty_C(0x14dc62eb, 0x15, 0, p1, 0);
            MGM_SetWStringProperty_C(0x96ce6a18, 0x15, 0, p2, 0);
            IVL(0x850) = 1;
            break;
        case 2:
            MGM_PushPageFromName_C("P_1_TUTO_UPDATE_VIDEO", 0, 1);
            MGM_SetWStringProperty_C(0xcf93ae60, 0x15, 0, p1, 0);
            MGM_SetWStringProperty_C(0xb59dfe42, 0x15, 0, p2, 0);
            IVL(0x850) = 0;
            break;
        case 3:
            MGM_PushPageFromName_C("P_1_TUTO_UPDATE_NO_VIDEO", 0, 1);
            MGM_SetWStringProperty_C(0xd1376724, 0x15, 0, p1, 0);
            MGM_SetWStringProperty_C(0x9b340ec2, 0x15, 0, p2, 0);
            IVL(0x850) = 0;
            break;
        case 4:
            MGM_PushPageFromName_C("P_1_TUTO_UPDATE_CONGRAT", 0, 1);
            MGM_SetWStringProperty_C(0x95295c8e, 0x15, 0, p1, 0);
            IVL(0x850) = 0;
            break;
        case 6:
            MGM_PushPageFromName_C("P_1_TUTO_UPDATE_VIDEO", 0, 1);
            MGM_SetWStringProperty_C(0xcf93ae60, 0x15, 0, p1, 0);
            MGM_SetWStringProperty_C(0xb59dfe42, 0x15, 0, p2, 0);
            IVL(0x850) = 1;
            break;
        case 7:
            MGM_PushPageFromName_C("P_1_TUTO_UPDATE_CONGRAT", 0, 1);
            MGM_SetWStringProperty_C(0x95295c8e, 0x15, 0, p1, 0);
            IVL(0x850) = 1;
            break;
        case 8:
            MGM_PushPageFromName_C("P_1_TUTO_UPDATE_NO_VIDEO", 0, 1);
            MGM_SetWStringProperty_C(0xd1376724, 0x15, 0, p1, 0);
            MGM_SetWStringProperty_C(0x9b340ec2, 0x15, 0, p2, 0);
            IVL(0x850) = 1;
            break;
        case 9:
            MGM_PushPageFromName_C("P_1_TUTO_UPDATE_VIDEO", 0, 1);
            MGM_SetWStringProperty_C(0xcf93ae60, 0x15, 0, p1, 0);
            MGM_SetWStringProperty_C(0xb59dfe42, 0x15, 0, p2, 0);
            IVL(0x850) = 1;
            break;
        }
        if (r31 != 0) {
            ((RS2_Menu_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e80)))->Menu_PopMagmaContext(0);
        }
        if (IVL(0x850) != 0) {
            if (((RS2_InputManager_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e78)))->InputManager_GetContext() != 7) {
                ((RS2_Menu_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e80)))->Menu_Enable(0);
                OBJ_ControlSet_C((OBJ*)lbl_1_bss_408, 0, 0x8000);
                OBJ_ControlSet_C((OBJ*)lbl_1_bss_40C, 0x8000, 0);
                OBJ_ControlSet_C(m_obj, 0x8000, 0);
                object o;
                o.m_handle = m_obj;
                Global_Pause(m_scr, o, 1, 0);
            }
        }
        if (((RS2_InputManager_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e78)))->InputManager_GetContext() == 7) {
            ((RS2_InputManager_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e78)))->InputManager_PopContext(7);
            ((RS2_InputManager_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e78)))->InputManager_PopContext(2);
            ((RS2_InputManager_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e78)))->InputManager_PushContext(9);
            ((RS2_InputManager_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e78)))->InputManager_PushContext(2);
            ((RS2_InputManager_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e78)))->InputManager_PushContext(7);
        } else {
            ((RS2_InputManager_libs*)SCR_go_GetNativeObject(UNIV_SCR(0x13e78)))->InputManager_PushContext(9);
        }
    }
}
#pragma pop

void RS2_Hud_libs::Hud_TutorialText_SplashScreen_Closed() {
    SCR2CPP_Context ctx(m_scr);
    if (IVL(0x84c) != 0) {
        IVL(0x84c) = 0;
        if (IVL(0x850) != 0) {
            IVL(0x850) = 0;
            ((RS2_Menu_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e80)))->Menu_Enable(1);
            OBJ_ControlSet_C((OBJ*)lbl_1_bss_408, 0x8000, 0);
            OBJ_ControlSet_C((OBJ*)lbl_1_bss_40C, 0, 0x8000);
            OBJ_ControlSet_C(m_obj, 0, 0x8000);
            object o;
            o.m_handle = m_obj;
            Global_UnPause(m_scr, o, 1, 1);
        }
        ((RS2_InputManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e78)))->InputManager_PopContext(9);
    }
}

long RS2_Hud_libs::Hud_TutorialText_SplashScreen_IsOpen() {
    SCR2CPP_Context ctx(m_scr);
    return IVL(0x84c);
}

void RS2_Hud_libs::Hud_Timer_FadeIn() {
    SCR2CPP_Context ctx(m_scr);
    MGM_SetIntProperty_C(0x526a4450, 0x4d, 0, 1, 0);
}

void RS2_Hud_libs::Hud_Timer_FadeOut() {
    SCR2CPP_Context ctx(m_scr);
    MGM_SetIntProperty_C(0x526a4450, 0x4d, 0, 0x46, 0);
}

void RS2_Hud_libs::Hud_Timer_SetText(char* a, char* b) {
    SCR2CPP_Context ctx(m_scr);
    MGM_SetStringProperty_C(0xe9e8cde3, 0x15, 0, a, 0);
    MGM_SetStringProperty_C(0x1b9df609, 0x15, 0, b, 0);
}

void RS2_Hud_libs::Hud_Timer_GameOverSet() {
    SCR2CPP_Context ctx(m_scr);
    MGM_SetIntProperty_C(0x526a4450, 0x4d, 0, 0x5a, 0);
}

void RS2_Hud_libs::Hud_Timer_WarningSet() {
    SCR2CPP_Context ctx(m_scr);
    MGM_SetIntProperty_C(0x526a4450, 0x4d, 0, 0x28, 0);
}

void RS2_Hud_libs::Hud_Timer_NormalSet() {
    SCR2CPP_Context ctx(m_scr);
    MGM_SetIntProperty_C(0x526a4450, 0x4d, 0, 0xa, 0);
}

void RS2_Hud_libs::Hud_Tutorial_Text_Functions_StaticInit() {
    lbl_1_bss_40C = LOA_pt_KeySearchRealAddress(0x36310f4e, 0);
    lbl_1_bss_408 = LOA_pt_KeySearchRealAddress(0x0b301ef0, 0);
}

long RS2_Hud_libs::Hud_Tutorial_Text_Functions_Init(SCR* scr) {
    return 0;
}

void RS2_Hud_libs::Hud_FightScoreInit() {
    SCR2CPP_Context ctx(m_scr);
    MGM_SetIntProperty_C(0x9a0426c9, 0x4d, 0, 0, 0);
    MGM_SetIntProperty_C(0x9a0426c9, 0x4e, 0, 0, 0);
    MGM_SetIntProperty_C(0xd1ab80a8, 0x4d, 0, 0, 0);
    MGM_SetIntProperty_C(0xd1ab80a8, 0x4e, 0, 0, 0);
    MGM_SetIntProperty_C(0x39ecdf6f, 0x4d, 0, 0x080113cd, 0);
    MGM_SetIntProperty_C(0x39ecdf6f, 0x4e, 0, 0, 0);
}

long RS2_Hud_libs::Hud_GetCurrentFightScore() {
    SCR2CPP_Context ctx(m_scr);
    return IVL(0xa7c);
}

long RS2_Hud_libs::Hud_FightScorePoppingEnded() {
    SCR2CPP_Context ctx(m_scr);
    long r = 0;
    long r0 = 0;
    long r3 = 0;
    if (IVF(0xa88) == -1.0f) {
        if (IVF(0xa84) == -1.0f) r3 = 1;
    }
    if (r3 != 0) {
        if (IVF(0xa8c) != -1.0f) r0 = 1;
    }
    if (r0 != 0) {
        if (TIME_Get_C() - IVF(0xa8c) > 1.5f) r = 1;
    }
    return r;
}

void RS2_Hud_libs::Hud_UpdateFightScore(long v) {
    SCR2CPP_Context ctx(m_scr);
    unsigned short* w = Hud_IntToWString(v, "$");
    MGM_SetWStringProperty_C(0xe0710b66, 0x15, 0, w, 0);
}

void RS2_Hud_libs::Hud_SetDisplayFightScore(long a) {
    SCR2CPP_Context ctx(m_scr);
    long r30;
    if (a != 0) {
        IVL(0xa7c) = 0;
        IVF(0xa8c) = 0.0f;
        Hud_UpdateFightScore(IVL(0xa7c));
        r30 = 1;
    } else {
        r30 = 0x1e;
        IVL(0xa90) = 1;
        Hud_DisplayMoney(1, 0, 1, 0, 0, 0, 0);
    }
    MGM_SetIntProperty_C(0x430dc55d, 0x4d, 0, 0, 0);
    MGM_SetIntProperty_C(0x9a0426c9, 0x4d, 0, r30, 0);
    MGM_SetIntProperty_C(0x9a0426c9, 0x4e, 0, 1, 0);
}

void RS2_Hud_libs::Hud_FightScoreCurInputScoreMoveUp() {
    SCR2CPP_Context ctx(m_scr);
    long r29;
    long r28;
    long r27 = 0;
    long r31 = 0;
    char* e = (char*)m_initVars + (IVL(0xa74) << 4);
    struct EntCopy { long a; long b; long c; long d; };
    EntCopy ec = *(EntCopy*)(e + 0xa24);
    IVF(0xa84) = 0.6f;
    switch (ec.a) {
    case 0:
        r31 = 1;
        r27 = 0x4e0dbfa9;
        break;
    case 1:
        r31 = 0x14;
        r27 = 0xd704ee13;
        break;
    case 2:
        r31 = 0x27;
        r27 = 0xa003de85;
        break;
    }
    r28 = ec.b;
    MGM_SetWStringProperty_C(0x6ee2a00e, 0x15, 0, Hud_IntToWString(r28, "+$"), 0);
    r29 = ec.c;
    if (r29 > 0) {
        r28 = r28 * r29;
    }
    IVL(0xa80) = r28;
    MGM_SetWStringProperty_C(r27, 0x15, 0, (unsigned short*)ec.d, 0);
    unsigned short* p = s_wideSpace;
    if (r29 > 0) {
        p = Hud_IntToWString(r29, "X");
    }
    MGM_SetWStringProperty_C(0x878b106f, 0x15, 0, p, 0);
    MGM_SetIntProperty_C(0xd1ab80a8, 0x4d, 0, r31, 0);
    MGM_SetIntProperty_C(0xd1ab80a8, 0x4e, 0, 1, 0);
}

void RS2_Hud_libs::Hud_FightScoreCurInputTextFadeIn() {
    SCR2CPP_Context ctx(m_scr);
    long r31 = 0;
    long r29 = 0;
    char* e = (char*)m_initVars + (IVL(0xa74) << 4);
    struct EntCopy { long a; long b; long c; long d; };
    EntCopy ec = *(EntCopy*)(e + 0xa24);
    IVF(0xa88) = 2.0f;
    switch (ec.a) {
    case 0:
        r31 = 0xa;
        r29 = 0x4e0dbfa9;
        break;
    case 1:
        r31 = 0x3c;
        r29 = 0xd704ee13;
        break;
    case 2:
        r31 = 0x6e;
        r29 = 0xa003de85;
        break;
    }
    MGM_SetWStringProperty_C(0x2c74b6b9, 0x15, 0, Hud_IntToWString(ec.b, "+$"), 0);
    MGM_SetWStringProperty_C(r29, 0x15, 0, (unsigned short*)ec.d, 0);
    unsigned short* p = s_wideSpace;
    if (ec.c > 0) {
        p = Hud_IntToWString(ec.c, "X");
    }
    MGM_SetWStringProperty_C(0x68f61aa4, 0x15, 0, p, 0);
    MGM_SetIntProperty_C(0x39ecdf6f, 0x4d, 0, r31, 0);
    MGM_SetIntProperty_C(0x39ecdf6f, 0x4e, 0, 1, 0);
}

void RS2_Hud_libs::Hud_FightScoreCurInputTextFadeOut() {
    SCR2CPP_Context ctx(m_scr);
    long r6 = 0;
    char* e = (char*)m_initVars + (IVL(0xa74) << 4);
    struct EntCopy { long a; long b; long c; long d; };
    EntCopy ec = *(EntCopy*)(e + 0xa24);
    long t = ec.a;
    IVF(0xa88) = -1.0f;
    switch (t) {
    case 0:
        r6 = 0x1e;
        break;
    case 1:
        r6 = 0x50;
        break;
    case 2:
        r6 = 0x82;
        break;
    }
    MGM_SetIntProperty_C(0x39ecdf6f, 0x4d, 0, r6, 0);
    MGM_SetIntProperty_C(0x39ecdf6f, 0x4e, 0, 1, 0);
}

void RS2_Hud_libs::Hud_FightScoreAddInputScore(long a, unsigned short* p, long b, long c) {
    SCR2CPP_Context ctx(m_scr);
    if (IVL(0xa78) == 5) {
        DBG_TraceError_C(m_scr, 0, "Error: Two many Fight Scores queued !!");
        return;
    }
    long off = ((IVL(0xa74) + IVL(0xa78)) % 5) << 4;
    *(long*)((char*)m_initVars + off + 0xa24) = a;
    *(long*)((char*)m_initVars + off + 0xa28) = b;
    *(long*)((char*)m_initVars + off + 0xa2c) = c;
    *(unsigned short**)((char*)m_initVars + off + 0xa30) = p;
    IVL(0xa78) = IVL(0xa78) + 1;
    if (IVF(0xa88) == -1.0f) {
        Hud_FightScoreCurInputTextFadeIn();
    }
    IVF(0xa8c) = -1.0f;
}

void RS2_Hud_libs::Hud_FightScoreCurInputScoreRemoveFromQueue() {
    SCR2CPP_Context ctx(m_scr);
    if (IVL(0xa78) == 0) {
        DBG_TraceError_C(m_scr, 0, "Error: the fighting scores queue is free, you cannot remove element !!");
        return;
    }
    IVL(0xa74) = (IVL(0xa74) + 1) % 5;
    IVL(0xa78) = IVL(0xa78) - 1;
}

void RS2_Hud_libs::Hud_UpdateRollingMoney() {
    SCR2CPP_Context ctx(m_scr);
    float dt = TIME_GetDT_C();
    IVF(0xaa0) = IVF(0xaa0) + dt;
    if (IVF(0xaa0) >= 0.02f) {
        long diff = IVL(0xa98) - IVL(0xa9c);
        if (diff > 0) {
            IVL(0xa7c) = IVL(0xa7c) + IVL(0xa9c);
            Hud_UpdateFightScore(IVL(0xa7c));
            IVL(0xa98) = IVL(0xa98) - IVL(0xa9c);
        } else {
            IVL(0xa7c) = IVL(0xa7c) + IVL(0xa98);
            Hud_UpdateFightScore(IVL(0xa7c));
            IVL(0xa98) = 0;
        }
        IVF(0xaa0) = 0.0f;
    }
}

void RS2_Hud_libs::Hud_FightScoreLoop() {
    SCR2CPP_Context ctx(m_scr);
    if (IVL(0xa98) > 0) {
        Hud_UpdateRollingMoney();
    }
    if (IVF(0xa84) != -1.0f) {
        float dt = SlowMotion_GetRealDT(m_scr, ObjFromPtr(m_obj));
        IVF(0xa84) = IVF(0xa84) - dt;
        if (IVF(0xa84) <= 0.0f) {
            IVL(0xa98) = IVL(0xa98) + IVL(0xa80);
            IVL(0xa80) = 0;
            IVF(0xa84) = -1.0f;
            if (IVL(0xa78) == 0) {
                IVF(0xa8c) = TIME_Get_C();
            }
        }
    }
    if (IVF(0xa88) != -1.0f) {
        float dt = SlowMotion_GetRealDT(m_scr, ObjFromPtr(m_obj));
        IVF(0xa88) = IVF(0xa88) - dt;
        if (IVF(0xa84) == -1.0f) {
            long r30 = (IVL(0xa78) > 1);
            if (IVF(0xa88) <= 0.0f || r30 != 0) {
                Hud_FightScoreCurInputScoreMoveUp();
                if (r30 != 0) {
                    Hud_FightScoreCurInputScoreRemoveFromQueue();
                    Hud_FightScoreCurInputTextFadeIn();
                } else {
                    Hud_FightScoreCurInputTextFadeOut();
                    Hud_FightScoreCurInputScoreRemoveFromQueue();
                    IVF(0xa88) = -1.0f;
                }
            }
        }
    }
}

void RS2_Hud_libs::RS2_Hud_FigthScores_StaticInit() {
}

long RS2_Hud_libs::RS2_Hud_FigthScores_Init(SCR* scr) {
    return 0;
}

unsigned short* RS2_Hud_libs::RS2_Hud_Stuff_GetCount(long n) {
    SCR2CPP_Context ctx(m_scr);
    long cnt;
    switch (IVL(0x714)) {
    case 0:
        ((RS2_Spawner_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e68)))->Spawner_Get_NbSheriffStar();
    case 1:
        cnt = ((RS2_Spawner_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e68)))->Spawner_Get_NbHiddenToken();
        break;
    }
    if (cnt >= 0) {
        long b40[10];
        long b18[10];
        SCR_string2unichar_C(b18, "%d/%%d", 10);
        SCR_strformat_i_C(b18, b18, 10, n);
        SCR_strformat_i_C(b40, b18, 10, cnt);
        return SCR_string2wstring_C((char*)SCR_unichar2string_C(b40));
    }
    return SCR_string2wstring_C("   ");
}

unsigned short* RS2_Hud_libs::RS2_Hud_Stuff_GetMoney(long m) {
    SCR2CPP_Context ctx(m_scr);
    long b40[10];
    long b18[10];
    SCR_string2unichar_C(b18, "%d", 10);
    SCR_strformat_i_C(b40, b18, 10, m);
    return SCR_string2wstring_C((char*)SCR_unichar2string_C(b40));
}

void RS2_Hud_libs::RS2_Hud_Stuff_Display() {
    SCR2CPP_Context ctx(m_scr);
    IVL(0x794) = 1;
    IVF(0x790) = IVF(0x718);
    MGM_SetIntProperty_C(0x265bf404, 0x4d, 0, 1, 0);
    MGM_SetIntProperty_C(0x85b0b549, 0x4d, 0, IVL(0x714), 0);
    MGM_SetWStringProperty_C(0xb73460fd, 0x15, 0, (unsigned short*)IVP(0x71c), 0);
    MGM_SetWStringProperty_C(0x8fc49e87, 0x15, 0, (unsigned short*)s_emptyWide2018, 0);
    MGM_SetWStringProperty_C(0xbdc2c901, 0x15, 0, RS2_Hud_Stuff_GetMoney(IVL(0x720)), 0);
}

void RS2_Hud_libs::RS2_Hud_Stuff_Hide() {
    SCR2CPP_Context ctx(m_scr);
    IVL(0x794) = 0;
    MGM_SetIntProperty_C(0x265bf404, 0x4d, 0, 0x32, 0);
}

void RS2_Hud_libs::RS2_Hud_Stuff_Push(long a, unsigned short* b, long c) {
    SCR2CPP_Context ctx(m_scr);
    if (IVL(0x78c) < 0) {
        IVL(0x78c) = 0;
    }
    if (IVL(0x78c) < 5) {
        *(long*)((char*)m_initVars + IVL(0x78c) * 0x18 + 0x714) = a;
        *(float*)((char*)m_initVars + IVL(0x78c) * 0x18 + 0x718) = 4.0f;
        *(unsigned short**)((char*)m_initVars + IVL(0x78c) * 0x18 + 0x71c) = b;
        switch (a) {
        case 1:
            *(long*)((char*)m_initVars + IVL(0x78c) * 0x18 + 0x720) = 0xbb8;
            break;
        case 2:
            *(long*)((char*)m_initVars + IVL(0x78c) * 0x18 + 0x720) = 0x1388;
            break;
        }
        IVL(0x78c) = IVL(0x78c) + 1;
    }
}

void RS2_Hud_libs::RS2_Hud_Stuff_Pop() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Hud_Stuff_Hide();
    struct StuffRec { long a; float b; long c; long d; long e; long f; };
    long i;
    for (i = 1; i < 5; i++) {
        ((StuffRec*)((char*)m_initVars + 0x6fc))[i].a = ((StuffRec*)((char*)m_initVars + 0x6fc))[i + 1].a;
        ((StuffRec*)((char*)m_initVars + 0x6fc))[i].b = ((StuffRec*)((char*)m_initVars + 0x6fc))[i + 1].b;
        ((StuffRec*)((char*)m_initVars + 0x6fc))[i].c = ((StuffRec*)((char*)m_initVars + 0x6fc))[i + 1].c;
        ((StuffRec*)((char*)m_initVars + 0x6fc))[i].e = ((StuffRec*)((char*)m_initVars + 0x6fc))[i + 1].e;
        ((StuffRec*)((char*)m_initVars + 0x6fc))[i].f = ((StuffRec*)((char*)m_initVars + 0x6fc))[i + 1].f;
    }
    IVL(0x78c) = IVL(0x78c) - 1;
}

void RS2_Hud_libs::RS2_Hud_Stuff_Update() {
    SCR2CPP_Context ctx(m_scr);
    if (IVL(0x78c) > 0) {
        if (IVL(0x794) == 0) {
            RS2_Hud_Stuff_Display();
        } else {
            if (IVF(0x790) > 0.0f) {
                IVF(0x790) -= TIME_GetDT_C();
            } else {
                RS2_Hud_Stuff_Pop();
            }
        }
    }
    if (IVL(0x794) != 0 && IVL(0xb0) == 0) {
        IVL(0xb0) = 4;
    }
    if (IVL(0x794) == 0 && IVL(0xb0) == 4) {
        IVL(0xb0) = 0;
    }
}

void RS2_Hud_libs::RS2_Hud_Stuff_StaticInit() {
}

long RS2_Hud_libs::RS2_Hud_Stuff_Init(SCR* scr) {
    return 0;
}

inline __attribute__((always_inline)) vector FK_VAdd(const vector& a, const vector& b) { return vector(a.x + b.x, a.y + b.y, a.z + b.z); }
inline vector FK_To2D(MTH_tt_Vector3& p) { vector r; CAM_View3Dto2D_C(0, &p, (MTH_tt_Vector3*)&r); return r; }
inline TXT_tt_TextEval_ FK_TxtGet(unsigned long key, long rank) { TXT_tt_TextEval_ t; TXT_GetByRank_C(key, rank, &t); return t; }


void RS2_Hud_libs::RS2_Hud_FinishKillTooltips_On(object o, long k, float f) {
    SCR2CPP_Context ctx(m_scr);
    if (k == 4) {
        return;
    }
    if (IVL(0x894) == 0) {
        MGM_SetIntProperty_C(0x5c51dadb, 0x4d, 0, 1, 0);
        IVL(0x894) = 1;
    }
    if (IVL(0x898) != k) {
        IVL(0x898) = k;
        switch (k) {
        case 0:
            MGM_SetIntProperty_C(0x28c75984, 0x4d, 0, 1, 0);
            break;
        case 3:
            MGM_SetIntProperty_C(0x28c75984, 0x4d, 0, 0x1f, 0);
            break;
        case 1:
            MGM_SetIntProperty_C(0x28c75984, 0x4d, 0, 0x3d, 0);
            break;
        }
    }
    if (OBJ_GetModifier(m_scr, ObjFromPtr(m_obj), o, lbl_1_bss_410) == 0) {
        switch (k) {
        case 0:
            if ((*(long*)((char*)SCR_go_GetUniverseInit() + 0xea68) & 0x500) != 0x500) {
                MGM_SetIntProperty_C(0x8eebe4fb, 0x4d, 0, 1, 0);
                TXT_tt_TextEval_ t38 = FK_TxtGet(0x95302f9a, 1);
                MGM_SetWStringProperty_C(0xf9ec8d2a, 0x15, 0, TXT_cwstr_C(&t38), 0);
            } else {
                MGM_SetIntProperty_C(0x8eebe4fb, 0x4d, 0, 0, 0);
            }
            break;
        case 3:
            if ((*(long*)((char*)SCR_go_GetUniverseInit() + 0xea68) & 0x5000) != 0x5000) {
                MGM_SetIntProperty_C(0x8eebe4fb, 0x4d, 0, 1, 0);
                TXT_tt_TextEval_ t30 = FK_TxtGet(0x95302f9a, 2);
                MGM_SetWStringProperty_C(0xf9ec8d2a, 0x15, 0, TXT_cwstr_C(&t30), 0);
            } else {
                MGM_SetIntProperty_C(0x8eebe4fb, 0x4d, 0, 0, 0);
            }
            break;
        case 1:
            if ((*(long*)((char*)SCR_go_GetUniverseInit() + 0xea68) & 0x50000) != 0x50000) {
                MGM_SetIntProperty_C(0x8eebe4fb, 0x4d, 0, 1, 0);
                TXT_tt_TextEval_ t28 = FK_TxtGet(0x95302f9a, 7);
                MGM_SetWStringProperty_C(0xf9ec8d2a, 0x15, 0, TXT_cwstr_C(&t28), 0);
            } else {
                MGM_SetIntProperty_C(0x8eebe4fb, 0x4d, 0, 0, 0);
            }
            break;
        }
    } else {
        MGM_SetIntProperty_C(0x8eebe4fb, 0x4d, 0, 0, 0);
    }
    float curve = MTH_FloatCurve_C((MTH_tt_Curve*)IVP(0x89c), f);
    float f31 = curve;
    MGM_SetIntProperty_C(0x5c51dadb, 0x21, 0xb, (long)(94.0f * curve), 1);
    MGM_SetIntProperty_C(0x5c51dadb, 0x21, 0xc, (long)(94.0f * f31), 1);
    OBJ_MDFGet_C((OBJ*)o.m_handle, 6, 0);
    vector v2 = FK_VAdd(((FK_NativeStub*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0)))->s16(), vector(0.0f, 0.0f, -0.1f));
    MTH_tt_Vector3* p2d = &FK_To2D(v2);
    v2.x = p2d->x;
    v2.y = p2d->y;
    v2.z = p2d->z;
    v2.x = MTH_FloatLimit_C(v2.x, 0.0f, 1.0f);
    v2.y = MTH_FloatLimit_C(v2.y, 0.0f, 1.0f);
    long xi = (long)(v2.x * (float)MGM_GetViewportWidth_C());
    MGM_SetIntProperty_C(0x5c51dadb, 0x20, 0xb, (long)((float)xi - 47.0f * f31), 1);
    long yi = (long)(v2.y * (float)MGM_GetViewportHeight_C());
    MGM_SetIntProperty_C(0x5c51dadb, 0x20, 0xc, (long)((float)yi - 63.0f * f31), 1);
}

void RS2_Hud_libs::RS2_Hud_FinishKillTooltips_Off() {
    SCR2CPP_Context ctx(m_scr);
    if (IVL(0x894) != 0) {
        MGM_SetIntProperty_C(0x5c51dadb, 0x4d, 0, 0x14, 0);
        IVL(0x894) = 0;
    }
}

void RS2_Hud_libs::RS2_Hud_FinishKillTooltips_NotifyFinishKill(long a, long b) {
    SCR2CPP_Context ctx(m_scr);
    if (b == -1) {
        switch (a) {
        case 0:
            if ((*(long*)((char*)SCR_go_GetUniverseInit() + 0xea68) & 0x500) != 0x500) {
                char* u = (char*)SCR_go_GetUniverseInit() + 0x10000;
                *(long*)(u - 0x1598) = *(long*)(u - 0x1598) + 0x100;
            }
            break;
        case 3:
            if ((*(long*)((char*)SCR_go_GetUniverseInit() + 0xea68) & 0x5000) != 0x5000) {
                char* u = (char*)SCR_go_GetUniverseInit() + 0x10000;
                *(long*)(u - 0x1598) = *(long*)(u - 0x1598) + 0x1000;
            }
            break;
        case 1:
            if ((*(long*)((char*)SCR_go_GetUniverseInit() + 0xea68) & 0x50000) != 0x50000) {
                char* u = (char*)SCR_go_GetUniverseInit() + 0x10000;
                *(long*)(u - 0x1598) = *(long*)(u - 0x1598) + 0x10000;
            }
            break;
        }
    }
}

void RS2_Hud_libs::RS2_Hud_FinishKillTooltips_StaticInit() {
    lbl_1_bss_410 = 0x7e305fea;
}

long RS2_Hud_libs::RS2_Hud_FinishKillTooltips_Init(SCR* scr) {
    return 0;
}

void RS2_Hud_libs::RS2_Hud_IngredientTooltips_On(object o, float f, unsigned short* p, long k) {
    SCR2CPP_Context ctx(m_scr);
    if (IVL(0x8a0) == 0 || (unsigned long)o.m_handle != (unsigned long)IVL(0x8a4) || IVL(0x8a8) != k) {
        MGM_SetIntProperty_C(0xeef8ec16, 0x4d, 0, 1, 0);
        MGM_SetIntProperty_C(0x3c25584e, 0x4d, 0, 0, 0);
        MGM_SetIntProperty_C(0x5def929e, 0x4d, 0, 0, 0);
        IVL(0x8a0) = 1;
    }
    IVL(0x8a4) = (long)o.m_handle;
    IVF(0x8ac) = f;
    if (IVL(0x8a8) != k) {
        IVL(0x8a8) = k;
        MGM_SetIntProperty_C(0x892bc16b, 0x4d, 0, k, 0);
    }
}

void RS2_Hud_libs::RS2_Hud_IngredientTooltips_Off() {
    SCR2CPP_Context ctx(m_scr);
    if (IVL(0x8a0) != 0) {
        MGM_SetIntProperty_C(0xeef8ec16, 0x4d, 0, 0x14, 0);
        IVL(0x8a0) = 0;
    }
    IVL(0x8a4) = 0;
}

// NONMATCHING: 98.9% only the float registers of the 2D-projection copy (x/y/z vs the 0.0f constant) differ (same as P0114 TutorialTooltips_Update); logic verified
struct IT_V3 { float x, y, z; IT_V3(float a, float b, float c) : x(a), y(b), z(c) {} };
inline vector IT_PosOf(OBJ* o) { vector r; OBJ_PosGet_C(o, (MTH_tt_Vector3*)&r); return r; }
inline vector IT_SightOf(OBJ* o) { vector r; OBJ_SightGet_C(o, (MTH_tt_Vector3*)&r); return r; }
inline __attribute__((always_inline)) vector IT_VSub(const vector& a, const vector& b) { return vector(a.x - b.x, a.y - b.y, a.z - b.z); }
inline float IT_AngleOf(const vector& a, const vector& b, const vector& c) { return MTH_VecAngle_C((MTH_tt_Vector3*)&a, (MTH_tt_Vector3*)&b, (MTH_tt_Vector3*)&c); }

void RS2_Hud_libs::RS2_Hud_IngredientTooltips_Update() {
    SCR2CPP_Context ctx(m_scr);
    if (IVL(0x8a0) != 0 && IVL(0x8a4) != 0) {
        vector p74 = FK_VAdd(IT_PosOf((OBJ*)IVL(0x8a4)), *(const vector*)&IT_V3(0.0f, 0.0f, IVF(0x8ac)));
        float f29;
        float f30;
        float f31;
        MTH_tt_Vector3* q = &FK_To2D(p74);
        p74.x = q->x;
        p74.y = q->y;
        p74.z = q->z;
        f31 = 1.414199948310852f;
        if (p74.x > 0.0f && p74.x < 1.0f - 94.0f / (float)MGM_GetViewportWidth_C() && p74.y > 94.0f / (float)MGM_GetViewportHeight_C() && p74.y < 1.0f) {
            f30 = 270.0f;
            f29 = -0.7853981852531433f;
        } else {
            p74.y = MTH_FloatLimit_C(p74.y, 0.0f, 1.0f);
            if (MTH_FloatAbs_C(p74.x) < 1.3f) {
                p74.y = MTH_FloatBlend_C(p74.y, 0.5f, MTH_FloatAbs_C(p74.x) / 1.3f);
                p74.x = MTH_FloatLimit_C(p74.x, 0.0f, 1.0f);
            } else {
                p74.y = 0.5f;
                if (IT_AngleOf(IT_SightOf((OBJ*)lbl_1_bss_418), IT_VSub(IT_PosOf((OBJ*)IVL(0x8a4)), IT_PosOf((OBJ*)lbl_1_bss_418)), vector(0.0f, 0.0f, 1.0f)) > 0.0f) {
                    p74.x = 0.0f;
                } else {
                    p74.x = 1.0f;
                }
            }
            f30 = -135.0f;
            float ang2 = MTH_FloatATan2_C(p74.x - 0.5f, p74.y - 0.5f);
            f29 = ang2;
            f30 -= (360.0f * ang2) / 6.2831854820251465f;
        }
        MGM_SetFloatProperty_C(0x7d5ec8a8, 0x23, 0, f30, 1);
        vector v68(0.0f, 0.0f, 0.0f);
        f30 = f31 * MTH_FloatSin_C(f29) + 1.0f;
        float k1 = 47.0f / (float)MGM_GetViewportWidth_C();
        v68.x = k1 * f30;
        f31 = f31 * MTH_FloatCos_C(f29) + 1.0f;
        float k2 = 47.0f / (float)MGM_GetViewportHeight_C();
        v68.y = k2 * f31;
        p74.x = p74.x - v68.x;
        p74.y = p74.y - v68.y;
        p74.z = p74.z - v68.z;
        MGM_SetIntProperty_C(0xeef8ec16, 0x20, 0xb, (long)(p74.x * (float)MGM_GetViewportWidth_C()), 1);
        MGM_SetIntProperty_C(0xeef8ec16, 0x20, 0xc, (long)(p74.y * (float)MGM_GetViewportHeight_C()), 1);
    }
}

void RS2_Hud_libs::RS2_Hud_IngredientTooltips_Success(long a) {
    SCR2CPP_Context ctx(m_scr);
    long r6 = 0x46;
    if (a != 0) {
        IVL(0x8a0) = 0;
        r6 = 0x28;
    }
    MGM_SetIntProperty_C(0xeef8ec16, 0x4d, 0, r6, 0);
}

void RS2_Hud_libs::RS2_Hud_IngredientTooltips_Failed(long a) {
    SCR2CPP_Context ctx(m_scr);
    long r6 = 0x82;
    if (a != 0) {
        IVL(0x8a0) = 0;
        r6 = 0x64;
    }
    MGM_SetIntProperty_C(0xeef8ec16, 0x4d, 0, r6, 0);
}

void RS2_Hud_libs::RS2_Hud_IngredientTooltips_Warning(long a) {
    SCR2CPP_Context ctx(m_scr);
    long r6 = 0xbe;
    if (a != 0) {
        IVL(0x8a0) = 0;
        r6 = 0xa0;
    }
    MGM_SetIntProperty_C(0xeef8ec16, 0x4d, 0, r6, 0);
}

void RS2_Hud_libs::Hud_IngredientTooltipInit() {
    SCR2CPP_Context ctx(m_scr);
    MGM_SetIntProperty_C(0xeef8ec16, 0x4d, 0, 0, 0);
    MGM_SetIntProperty_C(0x59e30509, 0x4d, 0, 0, 0);
    MGM_SetIntProperty_C(0x5f1a17f6, 0x4d, 0, 0, 0);
    MGM_SetIntProperty_C(0x265bf404, 0x4d, 0, 0x32, 0);
}

void RS2_Hud_libs::RS2_Hud_IngredientTooltips_StaticInit() {
    lbl_1_bss_418 = LOA_pt_KeySearchRealAddress(0x0830030c, 0);
}

// keeps the vector operator instances emitted in this unit (no caller left after the tooltip rewrite)
static void Hud115_EmitVecOps(vector& a, const vector& b, vector& c) { c = a + b; a -= b; }
