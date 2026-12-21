#include "ai2cpp/interfaces.h"

#define IV ((HudTT_IV*)m_initVars)
#define IVV ((HudTT_IV*)(*(void* volatile*)&m_initVars))
#define OBJV(fld) (((HudTT_IV*)m_initVars)->objs[((HudTT_IV*)m_initVars)->n704].fld)
#define RECV(fld) (((HudTT_IV*)m_initVars)->recs[((HudTT_IV*)m_initVars)->n594].fld)

struct MDF;
struct SCR_tt_Trigger_;

struct ViD_tt_Stock_ {
    long w0; long w4; long w8; long wC;
    long pad10; float f14;
    char pad18[0x10];
    long w28;
};
struct TXT_tt_TextEval_ { long a; long b; };

class RS2_Menu_libs { public:
    long Menu_CurrentMagmaContext();
    void Menu_PushMagmaContext(long);
    void Menu_PopMagmaContext(long);
    void Menu_Enable(long);
};
class RS2_ShopManager_libs { public:
    unsigned short* RS2_ShopManager_GetRewardNameToWString(long, long);
};
class RS2_InputManager_libs { public:
    long InputManager_GetContext();
    void InputManager_PopContext(long);
    void InputManager_PushContext(long);
    long InputManager_ValidateInIngredientDetected();
};

void* SCR_go_GetNativeObject(SCR* scr);
void* SCR_go_GetUniverseInit();
long SCR_ObjMe_C();
void Debug_SetOutputNum(SCR* s, object o, long v);
void Debug_TraceString(SCR* s, object o, char* str);
void Debug_TraceEOL(SCR* s, object o);
void MGM_SetIntProperty_C(long, long, long, long, long);
void MGM_PushPageFromID_C(long, long, long);
void* LOA_pt_KeySearchRealAddress(unsigned long, unsigned long);
void MGM_SetFloatProperty_C(long, long, long, float, long);
long MGM_GetViewportWidth_C();
long MGM_GetViewportHeight_C();
float TIME_GetDT_C();
float MTH_FloatLimit_C(float, float, float);
float MTH_FloatAbs_C(float);
float MTH_FloatBlend_C(float, float, float);
float MTH_FloatATan2_C(float, float);
float MTH_FloatSin_C(float);
float MTH_FloatCos_C(float);
float MTH_VecAngle_C(MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_Vector3*);
void OBJ_PosGet_C(OBJ*, MTH_tt_Vector3*);
void OBJ_SightGet_C(OBJ*, MTH_tt_Vector3*);
void CAM_View3Dto2D_C(long, MTH_tt_Vector3*, MTH_tt_Vector3*);
object lbl_1_bss_400;  // constructed by this unit's static initializer (fn_1_A3064)
#define lbl_1_bss_400 (*(void**)&lbl_1_bss_400)
OBJ* MDF_OwnerGet_C(MDF*);
void OBJ_ControlSet_C(OBJ*, long, long);
void Global_Pause(SCR*, object, long, long);
void Global_UnPause(SCR*, object, long, long);
long SCR_IsValidTrigger_C(SCR_tt_Trigger_*);
void SCR_CallTrigger_C(SCR_tt_Trigger_*);
void SCR_string2unichar_C(long*, char*, long);
void SCR_strformat_i_C(long*, long*, long, long);
char* SCR_unichar2string_C(long*);
unsigned short* SCR_string2wstring_C(char*);
long SCR_wstrlen_C(unsigned short*);
void MGM_SetWStringProperty_C(long, long, long, unsigned short*, long);
static unsigned long lbl_1_bss_404;
SCR* OBJ_GetModifier(SCR*, object, object, unsigned long);
class RS2_Tuto_ObjectWithTooltip_libs { public:
    long Tuto_ObjectWithTooltip_GetTextID();
    unsigned long Tuto_ObjectWithTooltip_GetTXGKey();
    void Tuto_ObjectWithTooltip_SetTXGKey(unsigned long);
    void Tuto_ObjectWithTooltip_SetTextID(long);
};
void TXT_GetByRank_C(long, long, TXT_tt_TextEval_*);
unsigned short* TXT_cwstr_C(TXT_tt_TextEval_*);
void Debug_TraceString(SCR* s, object o, char* str);

struct SCR_tt_Trigger_ { char pad[0xe0]; };
struct MDF;
struct HudCompleteRec {
    float f0;
    float f4;
    long p8;
    unsigned short* pc;
    long p10;
    long p14;
    SCR_tt_Trigger_ trig;
};
struct HudObjRec {
    long p0;
    float f4;
    long p8;
    unsigned short* pc;
    long p10;
    long p14;
};
struct HudTT_IV {
    char pad0[0xb0];
    long s0b0;
    char pad0b4[0xb8 - 0xb4];
    HudCompleteRec recs[5];     // 0xB8 .. 0x590
    long n590;
    long n594;
    float f598;
    float f59c;
    SCR_tt_Trigger_ trig5a0;    // 0x5A0 .. 0x680
    HudObjRec objs[5];          // 0x680 .. 0x6F8
    long n6f8;
    long n6fc;
    long n700;
    long n704;
    float f708;
    float f70c;
    float f710;
    char pad714[0x7a0 - 0x714];
    long f7a0;
    long a7a4;
    long a7a8[5];
    long count;      // 0x7bc
    float f7c0;
    long id7c4[5];
    float t7d8[5];
    unsigned short* p7ec[5];
    long b800[5];
    long f814;
    long n818;
    long n81c;
    float f820;
    unsigned short* p824[5];
    float f838[5];
    char pad84c[0xa94 - 0x84c];
    long a94;
};
struct RS2_Menu_libs_h;
static inline long IM_GetContext(void* p) { return ((RS2_InputManager_libs*)p)->InputManager_GetContext(); }
static inline void IM_PopContext(void* p, long v) { ((RS2_InputManager_libs*)p)->InputManager_PopContext(v); }
static inline void IM_PushContext(void* p, long v) { ((RS2_InputManager_libs*)p)->InputManager_PushContext(v); }
static inline long IM_Validate(void* p) { return ((RS2_InputManager_libs*)p)->InputManager_ValidateInIngredientDetected(); }
static inline void Menu_EnableP(void* p, long v) { ((RS2_Menu_libs*)p)->Menu_Enable(v); }
static inline unsigned short* Shop_RewardName(void* p, long a, long b) { return ((RS2_ShopManager_libs*)p)->RS2_ShopManager_GetRewardNameToWString(a, b); }

static inline void* UnivNative(long off) {
    return SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + off));
}

static inline object HudObjFromPtr(void* p) { object o; o.m_handle = p; return o; }
class RS2_Hud_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0xC
    void* m_initVars;   // 0x10
    void* m_staticVars;   // 0x14
    char m_pad18[0x38];   // unknown members up to 0x50
    RS2_Hud_libs(SCR* scr);
    virtual ~RS2_Hud_libs();
    virtual long Hud_Tutorial_Spoiler_EQ();
    virtual long Hud_Tutorial_Spoiler_SW();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    void Hud_TutorialTooltips_Katana();
    void Hud_TutorialTooltips_Update();
    void Hud_TutorialTooltips_EnableTooltipFromStack();
    void Hud_TutorialTooltips_AddToStack(long, long, unsigned short*, float);
    void Hud_TutorialTooltips_ShiftStack();
    void Hud_TutorialTooltips_EmptyStack();
    void Hud_TutorialTooltips_Multi_Enable(long);
    void Hud_TutorialTooltips_Multi_Disable();
    void Hud_TutorialTooltips_Multi_Hide();
    void Hud_TutorialTooltips_Multi_SetLine(long, long, unsigned short*);
    void Hud_TutorialTooltips_Multi_DisableLine(long);
    void Hud_TutorialTooltips_Multi_Success(long);
    void Hud_TutorialTooltips_Multi_Failed(long);
    void Hud_TutorialTooltips_Multi_Reset(long);
    void Hud_Tooltip_SetTXGKey(long, unsigned long);
    void Hud_Tooltip_SetTextID(long, long);
    void Hud_RegisterForTooltip(object, long);
    void Hud_TutorialTooltips_Enable(long);
    void Hud_TutorialTooltips_Disable();
    void Hud_TutorialTooltips_Success(long);
    void Hud_TutorialTooltips_Failed(long);
    void Hud_TutorialTooltips_Warning(long);
    long TExec_TutorialTooltip_RegisterAndAddToStack(ViD_tt_Stock_&);
    long TExec_EnableTutorialTooltip(ViD_tt_Stock_&);
    long TExec_DisableTutorialTooltip(ViD_tt_Stock_&);
    long TExec_TutorialTooltipFeedback(ViD_tt_Stock_&);
    static long TRIGGER_TExec_TutorialTooltip_RegisterAndAddToStack(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_EnableTutorialTooltip(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_DisableTutorialTooltip(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_TutorialTooltipFeedback(void*, ViD_tt_Stock_&);
    static void RS2_Hud_TutorialTooltips_StaticInit();
    long RS2_Hud_TutorialTooltips_Init(SCR* scr);
    void RS2_Hud_Quests_Pause();
    void Hud_QuestInit();
    long Hud_SafeDoor_CanOpen();
    static void RS2_Hud_Quests_StaticInit();
    long RS2_Hud_Quests_Init(SCR* scr);
    unsigned short* RS2_Hud_Quests_GetIntToWstring(long v);
    void RS2_Hud_Quests_AddToDisplayCompleteStack(long, float, unsigned short*, long, long, SCR_tt_Trigger_);
    void RS2_Hud_Quests_ShiftToDisplayCompleteStack();
    void RS2_Hud_Quests_DisplayCompleteON();
    void RS2_Hud_Quests_DisplayCompleteOFF();
    void RS2_Hud_Quests_Count(long, long);
    long RS2_Hud_Quests_DisplayTypeMapping(long t);
    long Hud_UpdateCompleteQuests();
    long Hud_IsLoadingFinished();
    void RS2_Hud_Quests_AddToDisplayObjectiveStack(long, unsigned short*, long, long, long);
    void RS2_Hud_Quests_ShiftToDisplayObjectiveStack();
    void RS2_Hud_Quests_DisplayNewObjective(long, unsigned short*, long, long);
    void RS2_Hud_Quests_DisplayTracker(long, unsigned short*, long, long);
    void RS2_Hud_Quests_DisplayNewMission(long, unsigned short*, long, long);
    void RS2_Hud_ObjectiveDisplayON();
    long Hud_UpdateObjectivesTraker();
    long Hud_UpdateObjectives();
    void Hud_TutorialText_Update();
    void Hud_TutorialText_EnableFromStack();
    void Hud_TutorialText_AddToStack(unsigned short*, float);
    void Hud_TutorialText_ShiftStack();
    void Hud_TutorialText_EmptyStack();
    void Hud_TutorialText_Disable();
};



















































void RS2_Hud_libs::Hud_TutorialTooltips_Katana() {
    SCR2CPP_Context ctx(m_scr);
    MGM_SetIntProperty_C(0x642616cf, 0x4d, 0, 0x168, 0);
}

inline vector TT_PosOf(OBJ* o) { vector r; OBJ_PosGet_C(o, (MTH_tt_Vector3*)&r); return r; }
inline vector TT_SightOf(OBJ* o) { vector r; OBJ_SightGet_C(o, (MTH_tt_Vector3*)&r); return r; }
inline __attribute__((always_inline)) vector TT_VSub(const vector& a, const vector& b) { return vector(a.x - b.x, a.y - b.y, a.z - b.z); }
inline float TT_AngleOf(const vector& a, const vector& b, const vector& c) { return MTH_VecAngle_C((MTH_tt_Vector3*)&a, (MTH_tt_Vector3*)&b, (MTH_tt_Vector3*)&c); }
inline vector TT_To2D(MTH_tt_Vector3& p) { vector r; CAM_View3Dto2D_C(0, &p, (MTH_tt_Vector3*)&r); return r; }

// NONMATCHING: 99.1% only the float registers of the 2D-projection copy (x/y/z vs the 0.0f constant) are numbered differently; logic verified
void RS2_Hud_libs::Hud_TutorialTooltips_Update() {
    SCR2CPP_Context ctx(m_scr);
    if (IV->s0b0 == 1 && IV->f7a0 != 0 && IV->a7a4 == 0) {
        MGM_SetIntProperty_C(0x5f1a17f6, 0x4d, 0, 0x1e, 0);
        IV->a7a4 = 1;
    }
    if (IV->s0b0 != 1 && IV->f7a0 != 0 && IV->a7a4 != 0) {
        MGM_SetIntProperty_C(0x5f1a17f6, 0x4d, 0, 1, 0);
        IV->a7a4 = 0;
    }
    if (IV->a7a4 == 0) {
        if (IV->count > 0 && !(IV->t7d8[0] < 0.0f)) {
            if (IV->f7c0 < IV->t7d8[0]) {
                IV->f7c0 += TIME_GetDT_C();
            } else {
                Hud_TutorialTooltips_ShiftStack();
                if (IV->count > 0) {
                    Hud_TutorialTooltips_EnableTooltipFromStack();
                } else {
                    Hud_TutorialTooltips_Disable();
                }
            }
        }
        if (((long*)m_vars)[0] >= 0 && IV->a7a8[((long*)m_vars)[0]] != 0) {
            MTH_tt_Vector3 p74;
            float f29;
            float f30;
            float f31;
            OBJ_PosGet_C((OBJ*)IV->a7a8[((long*)m_vars)[0]], &p74);
            MTH_tt_Vector3* q = &TT_To2D(p74);
            p74.x = q->x;
            p74.y = q->y;
            p74.z = q->z;
            f31 = 1.414199948310852f;
            if (q->x > 0.0f && p74.x < 1.0f - 94.0f / (float)MGM_GetViewportWidth_C() && p74.y > 94.0f / (float)MGM_GetViewportHeight_C() && p74.y < 1.0f) {
                if (p74.x < 0.4f) {
                    f31 *= -1.0f;
                    f31 -= 1.0f;
                    f30 = 180.0f;
                    f29 = -2.356194496154785f;
                    IV->a94 = 1;
                } else if (p74.x > 0.6f) {
                    f31 += 1.0f;
                    f30 = 270.0f;
                    f29 = -0.7853981852531433f;
                    IV->a94 = 0;
                } else {
                    if (IV->a94 != 0) {
                        f31 *= -1.0f;
                    f31 -= 1.0f;
                        f30 = 180.0f;
                        f29 = -2.356194496154785f;
                    } else {
                        f31 += 1.0f;
                        f30 = 270.0f;
                        f29 = -0.7853981852531433f;
                    }
                }
            } else {
                p74.y = MTH_FloatLimit_C(p74.y, 0.0f, 1.0f);
                if (MTH_FloatAbs_C(p74.x) < 1.3f) {
                    p74.y = MTH_FloatBlend_C(p74.y, 0.5f, MTH_FloatAbs_C(p74.x) / 1.3f);
                    p74.x = MTH_FloatLimit_C(p74.x, 0.0f, 1.0f);
                } else {
                    p74.y = 0.5f;
                    if (TT_AngleOf(TT_SightOf((OBJ*)lbl_1_bss_400), TT_VSub(TT_PosOf((OBJ*)IV->a7a8[((long*)m_vars)[0]]), TT_PosOf((OBJ*)lbl_1_bss_400)), vector(0.0f, 0.0f, 1.0f)) > 0.0f) {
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
            if (IV->f814 == 0) {
                MGM_SetFloatProperty_C(0xec150000 - 0x500e, 0x23, 0, f30, 1);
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
                MGM_SetIntProperty_C(0x5f1a17f6, 0x20, 0xb, (long)(p74.x * (float)MGM_GetViewportWidth_C()), 1);
                MGM_SetIntProperty_C(0x5f1a17f6, 0x20, 0xc, (long)(p74.y * (float)MGM_GetViewportHeight_C()), 1);
                unsigned short* r28 = (unsigned short*)L"";
                if (IV->count > 0) {
                    r28 = IV->p7ec[0];
                } else {
                    SCR* sc = OBJ_GetModifier(m_scr, HudObjFromPtr(m_obj), HudObjFromPtr((void*)IV->a7a8[((long*)m_vars)[0]]), lbl_1_bss_404);
                    if (sc != 0) {
                        long textId = ((RS2_Tuto_ObjectWithTooltip_libs*)SCR_go_GetNativeObject(sc))->Tuto_ObjectWithTooltip_GetTextID();
                        unsigned long key = ((RS2_Tuto_ObjectWithTooltip_libs*)SCR_go_GetNativeObject(sc))->Tuto_ObjectWithTooltip_GetTXGKey();
                        if (textId != -1 && key != 0xffffffff) {
                            TXT_tt_TextEval_ u;
                            TXT_tt_TextEval_ t;
                            TXT_GetByRank_C(key, textId, &t);
                            u = t;
                            r28 = TXT_cwstr_C(&u);
                        }
                    }
                }
                if (SCR_wstrlen_C(r28) == 0) {
                    MGM_SetIntProperty_C(0x58936e70, 0x4d, 0, 0, 0);
                    MGM_SetIntProperty_C(0x9cea3903, 0x4d, 0, 0, 0);
                } else {
                    float sum = p74.x + v68.x;
                    if (sum < 0.4f) {
                        MGM_SetIntProperty_C(0x58936e70, 0x4d, 0, 0, 0);
                        MGM_SetIntProperty_C(0x9cea3903, 0x4d, 0, 1, 0);
                    } else if (sum > 0.6f) {
                        MGM_SetIntProperty_C(0x58936e70, 0x4d, 0, 1, 0);
                        MGM_SetIntProperty_C(0x9cea3903, 0x4d, 0, 0, 0);
                    }
                }
            } else {
                MGM_SetIntProperty_C(0x59e30509, 0x20, 0xb, (long)(p74.x * (float)MGM_GetViewportWidth_C()), 1);
                MGM_SetIntProperty_C(0x59e30509, 0x20, 0xc, (long)(p74.y * (float)MGM_GetViewportHeight_C()), 1);
            }
        }
    }
}

void RS2_Hud_libs::Hud_TutorialTooltips_EnableTooltipFromStack() {
    SCR2CPP_Context ctx(m_scr);
    if (IV->count > 0) {
        long i = IV->id7c4[0];
        if (IV->a7a8[i] != 0) {
            ((long*)m_vars)[0] = i;
            IV->f7c0 = 0.0f;
            if (IV->f7a0 == 0) {
                long pushed = 0;
                if (((RS2_Menu_libs*)UnivNative(0x13e80))->Menu_CurrentMagmaContext() != 0) {
                    if (((RS2_InputManager_libs*)UnivNative(0x13e78))->InputManager_GetContext() == 7) {
                        pushed = 1;
                        ((RS2_Menu_libs*)UnivNative(0x13e80))->Menu_PushMagmaContext(0);
                    }
                }
                MGM_PushPageFromID_C(0x1bcdca66, 0, 2);
                IV->f7a0 = 1;
                if (pushed != 0) {
                    ((RS2_Menu_libs*)UnivNative(0x13e80))->Menu_PopMagmaContext(0);
                }
            }
            MGM_SetIntProperty_C(0x5f1a17f6, 0x4d, 0, 1, 0);
            if (IV->f814 != 0) {
                MGM_SetIntProperty_C(0x59e30509, 0x4d, 0, 0x14, 0);
                IV->f814 = 0;
            }
            if (SCR_wstrlen_C(IV->p7ec[0]) != 0) {
                MGM_SetWStringProperty_C(0x18530000 - 0x20e3, 0x15, 0, IV->p7ec[0], 0);
                MGM_SetWStringProperty_C(0xafaa0000 - 0x1aa9, 0x15, 0, IV->p7ec[0], 0);
                MGM_SetIntProperty_C(0x58936e70, 0x4d, 0, 0, 0);
                MGM_SetIntProperty_C(0x9cea3903, 0x4d, 0, 1, 0);
            } else {
                MGM_SetIntProperty_C(0x58936e70, 0x4d, 0, 0, 0);
                MGM_SetIntProperty_C(0x9cea3903, 0x4d, 0, 0, 0);
            }
            MGM_SetIntProperty_C(0x642616cf, 0x4d, 0, IV->b800[0], 0);
        }
    }
}

void RS2_Hud_libs::Hud_TutorialTooltips_AddToStack(long a, long b, unsigned short* c, float f) {
    SCR2CPP_Context ctx(m_scr);
    if (IV->count > 0 && IV->t7d8[IV->count - 1] < 0.0f) {
        Hud_TutorialTooltips_EmptyStack();
    }
    if (IV->count + 1 < 5) {
        IV->id7c4[IV->count] = a;
        IV->t7d8[IV->count] = f;
        IV->p7ec[IV->count] = c;
        IV->b800[IV->count] = b;
        IV->count = IV->count + 1;
        if (IV->count == 1) {
            Hud_TutorialTooltips_EnableTooltipFromStack();
        }
    } else {
        object o;
        o.m_handle = m_obj;
        Debug_SetOutputNum(m_scr, o, 0);
        object t;
        t.m_handle = m_obj;
        Debug_TraceString(m_scr, t, "ERROR: Tutorial tooltip stack is full.");
        object u;
        u.m_handle = m_obj;
        Debug_TraceEOL(m_scr, u);
    }
}

void RS2_Hud_libs::Hud_TutorialTooltips_ShiftStack() {
    SCR2CPP_Context ctx(m_scr);
    IV->count = IV->count - 1;
    for (long i = 0; i < IV->count; i++) {
        IV->id7c4[i] = IV->id7c4[i + 1];
        IV->t7d8[i] = IV->t7d8[i + 1];
        IV->p7ec[i] = IV->p7ec[i + 1];
        IV->b800[i] = IV->b800[i + 1];
    }
}

void RS2_Hud_libs::Hud_TutorialTooltips_EmptyStack() {
    SCR2CPP_Context ctx(m_scr);
    IV->count = 0;
}

void RS2_Hud_libs::Hud_TutorialTooltips_Multi_Enable(long idx) {
    SCR2CPP_Context ctx(m_scr);
    if (idx < 5 && IV->a7a8[idx] != 0) {
        Hud_TutorialTooltips_EmptyStack();
        long set = 0;
        if (IV->f814 == 0 || ((long*)m_vars)[0] == -1 || ((long*)m_vars)[0] != idx) {
            set = 1;
        }
        ((long*)m_vars)[0] = idx;
        if (IV->f7a0 == 0) {
            long pushed = 0;
            if (((RS2_Menu_libs*)UnivNative(0x13e80))->Menu_CurrentMagmaContext() != 0) {
                if (((RS2_InputManager_libs*)UnivNative(0x13e78))->InputManager_GetContext() == 7) {
                    pushed = 1;
                    ((RS2_Menu_libs*)UnivNative(0x13e80))->Menu_PushMagmaContext(0);
                }
            }
            MGM_PushPageFromID_C(0x1bcdca66, 0, 2);
            IV->f7a0 = 1;
            if (pushed != 0) {
                ((RS2_Menu_libs*)UnivNative(0x13e80))->Menu_PopMagmaContext(0);
            }
        }
        if (set != 0) {
            MGM_SetIntProperty_C(0x59e30509, 0x4d, 0, 1, 0);
        }
        if (IV->f814 == 0) {
            MGM_SetIntProperty_C(0x5f1a17f6, 0x4d, 0, 0x1e, 0);
            IV->f814 = 1;
        }
    }
}

void RS2_Hud_libs::Hud_TutorialTooltips_Multi_Disable() {
    SCR2CPP_Context ctx(m_scr);
    if (IV->f814 != 0) {
        MGM_SetIntProperty_C(0x59e30509, 0x4d, 0, 0xa, 0);
        IV->f814 = 0;
    }
}

void RS2_Hud_libs::Hud_TutorialTooltips_Multi_Hide() {
    SCR2CPP_Context ctx(m_scr);
    if (IV->f814 != 0) {
        MGM_SetIntProperty_C(0x59e30509, 0x4d, 0, 0x14, 0);
        IV->f814 = 0;
    }
}

void RS2_Hud_libs::Hud_TutorialTooltips_Multi_SetLine(long idx, long a, unsigned short* str) {
    SCR2CPP_Context ctx(m_scr);
    switch (idx) {
    case 0:
        MGM_SetIntProperty_C(0x89180000 - 0x2105, 0x4d, 0, 1, 0);
        MGM_SetIntProperty_C(0x5a3d4a36, 0x4d, 0, a, 0);
        MGM_SetIntProperty_C(0xb64b0000 - 0x18ad, 0x4d, 0, 1, 0);
        MGM_SetWStringProperty_C(0xa90c3f22, 0x15, 0, str, 0);
        break;
    case 1:
        MGM_SetIntProperty_C(0x101f0000 - 0x70bf, 0x4d, 0, 1, 0);
        MGM_SetIntProperty_C(0xc3341b8c, 0x4d, 0, a, 0);
        MGM_SetIntProperty_C(0x2f440000 - 0x4917, 0x4d, 0, 1, 0);
        MGM_SetWStringProperty_C(0x30056e98, 0x15, 0, str, 0);
        break;
    case 2:
        MGM_SetIntProperty_C(0x671a0000 - 0x4029, 0x4d, 0, 1, 0);
        MGM_SetIntProperty_C(0xb4332b1a, 0x4d, 0, a, 0);
        MGM_SetIntProperty_C(0x58450000 - 0x7981, 0x4d, 0, 1, 0);
        MGM_SetWStringProperty_C(0x47025e0e, 0x15, 0, str, 0);
        break;
    }
}

void RS2_Hud_libs::Hud_TutorialTooltips_Multi_DisableLine(long idx) {
    SCR2CPP_Context ctx(m_scr);
    switch (idx) {
    case 0:
        MGM_SetIntProperty_C((0x89180000 - 0x2105), 0x4d, 0, 0, 0);
        break;
    case 1:
        MGM_SetIntProperty_C((0x101f0000 - 0x70bf), 0x4d, 0, 0, 0);
        break;
    case 2:
        MGM_SetIntProperty_C((0x671a0000 - 0x4029), 0x4d, 0, 0, 0);
        break;
    }
}

void RS2_Hud_libs::Hud_TutorialTooltips_Multi_Success(long idx) {
    SCR2CPP_Context ctx(m_scr);
    switch (idx) {
    case 0:
        MGM_SetIntProperty_C((0x89180000 - 0x2105), 0x4d, 0, 0x14, 0);
        break;
    case 1:
        MGM_SetIntProperty_C((0x101f0000 - 0x70bf), 0x4d, 0, 0x14, 0);
        break;
    case 2:
        MGM_SetIntProperty_C((0x671a0000 - 0x4029), 0x4d, 0, 0x14, 0);
        break;
    }
}

void RS2_Hud_libs::Hud_TutorialTooltips_Multi_Failed(long idx) {
    SCR2CPP_Context ctx(m_scr);
    switch (idx) {
    case 0:
        MGM_SetIntProperty_C((0x89180000 - 0x2105), 0x4d, 0, 0x1e, 0);
        break;
    case 1:
        MGM_SetIntProperty_C((0x101f0000 - 0x70bf), 0x4d, 0, 0x1e, 0);
        break;
    case 2:
        MGM_SetIntProperty_C((0x671a0000 - 0x4029), 0x4d, 0, 0x1e, 0);
        break;
    }
}

void RS2_Hud_libs::Hud_TutorialTooltips_Multi_Reset(long idx) {
    SCR2CPP_Context ctx(m_scr);
    switch (idx) {
    case 0:
        MGM_SetIntProperty_C((0x89180000 - 0x2105), 0x4d, 0, 0xa, 0);
        break;
    case 1:
        MGM_SetIntProperty_C((0x101f0000 - 0x70bf), 0x4d, 0, 0xa, 0);
        break;
    case 2:
        MGM_SetIntProperty_C((0x671a0000 - 0x4029), 0x4d, 0, 0xa, 0);
        break;
    }
}

void RS2_Hud_libs::Hud_Tooltip_SetTXGKey(long idx, unsigned long key) {
    SCR2CPP_Context ctx(m_scr);
    if ((unsigned long)idx <= 4) {
        if (IV->a7a8[idx] != 0) {
            SCR* sc = OBJ_GetModifier(m_scr, HudObjFromPtr(m_obj), HudObjFromPtr((void*)IV->a7a8[idx]), lbl_1_bss_404);
            if (sc != 0) {
                ((RS2_Tuto_ObjectWithTooltip_libs*)SCR_go_GetNativeObject(sc))->Tuto_ObjectWithTooltip_SetTXGKey(key);
            }
        }
    }
}

void RS2_Hud_libs::Hud_Tooltip_SetTextID(long idx, long id) {
    SCR2CPP_Context ctx(m_scr);
    if ((unsigned long)idx <= 4) {
        if (IV->a7a8[idx] != 0) {
            SCR* sc = OBJ_GetModifier(m_scr, HudObjFromPtr(m_obj), HudObjFromPtr((void*)IV->a7a8[idx]), lbl_1_bss_404);
            if (sc != 0) {
                ((RS2_Tuto_ObjectWithTooltip_libs*)SCR_go_GetNativeObject(sc))->Tuto_ObjectWithTooltip_SetTextID(id);
            }
        }
    }
}

long RS2_Hud_libs::TExec_TutorialTooltip_RegisterAndAddToStack(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (stk.w28 != 0) {
        object o;
        o.m_handle = (void*)stk.w28;
        Hud_RegisterForTooltip(o, stk.w0);
        if (stk.w8 != -1) {
            TXT_tt_TextEval_ u;
            TXT_tt_TextEval_ t;
            TXT_GetByRank_C(stk.w4, stk.w8, &t);
            u = t;
            unsigned short* s = TXT_cwstr_C(&u);
            Hud_TutorialTooltips_AddToStack(stk.w0, stk.wC, s, stk.f14);
        } else {
            Hud_TutorialTooltips_AddToStack(stk.w0, stk.wC, (unsigned short*)L"", stk.f14);
        }
    }
    return 0;
}

long RS2_Hud_libs::TExec_EnableTutorialTooltip(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    Hud_TutorialTooltips_Enable(stk.w0);
    return 0;
}

long RS2_Hud_libs::TExec_DisableTutorialTooltip(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    Hud_TutorialTooltips_Disable();
    return 0;
}

long RS2_Hud_libs::TExec_TutorialTooltipFeedback(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    switch (stk.w0) {
    case 0:
        Hud_TutorialTooltips_Success(stk.w4);
        break;
    case 1:
        Hud_TutorialTooltips_Failed(stk.w4);
        break;
    case 2:
        Hud_TutorialTooltips_Warning(stk.w4);
        break;
    }
    return 0;
}

long RS2_Hud_libs::TRIGGER_TExec_TutorialTooltip_RegisterAndAddToStack(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Hud_libs*)self)->TExec_TutorialTooltip_RegisterAndAddToStack(stk);
}

long RS2_Hud_libs::TRIGGER_TExec_EnableTutorialTooltip(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Hud_libs*)self)->TExec_EnableTutorialTooltip(stk);
}

long RS2_Hud_libs::TRIGGER_TExec_DisableTutorialTooltip(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Hud_libs*)self)->TExec_DisableTutorialTooltip(stk);
}

long RS2_Hud_libs::TRIGGER_TExec_TutorialTooltipFeedback(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Hud_libs*)self)->TExec_TutorialTooltipFeedback(stk);
}

void RS2_Hud_libs::RS2_Hud_TutorialTooltips_StaticInit() {
    lbl_1_bss_404 = 0x05e000b4;
    lbl_1_bss_400 = LOA_pt_KeySearchRealAddress(0x0830030c, 0);
}

long RS2_Hud_libs::RS2_Hud_TutorialTooltips_Init(SCR* scr) {
    return 0;
}

unsigned short* RS2_Hud_libs::RS2_Hud_Quests_GetIntToWstring(long v) {
    SCR2CPP_Context ctx(m_scr);
    long a40[10];
    long a18[10];
    SCR_string2unichar_C(a18, "%d", 2);
    SCR_strformat_i_C(a40, a18, 2, v);
    unsigned short* r = SCR_string2wstring_C(SCR_unichar2string_C(a40));
    return r;
}

void RS2_Hud_libs::RS2_Hud_Quests_Pause() {
    SCR2CPP_Context ctx(m_scr);
    if (IM_GetContext(UnivNative(0x13e78)) != 7) {
        Menu_EnableP(UnivNative(0x13e80), 0);
        OBJ_ControlSet_C(MDF_OwnerGet_C((MDF*)m_scr), 0x8000, 0);
        object o;
        o.m_handle = m_obj;
        Global_Pause(m_scr, o, 1, 0);
    }
}

void RS2_Hud_libs::RS2_Hud_Quests_AddToDisplayCompleteStack(long a, float f, unsigned short* s, long b, long c, SCR_tt_Trigger_ trig) {
    SCR2CPP_Context ctx(m_scr);
    if (IV->n594 < 4) {
        RECV(f0) = f;
        RECV(f4) = 5.0f;
        RECV(p8) = a;
        RECV(pc) = s;
        RECV(p10) = b;
        RECV(p14) = c;
        RECV(trig) = trig;
        IV->n594 = IV->n594 + 1;
    }
}

void RS2_Hud_libs::RS2_Hud_Quests_ShiftToDisplayCompleteStack() {
    SCR2CPP_Context ctx(m_scr);
    IV->n590 = 1;
    if (IM_GetContext(UnivNative(0x13e78)) == 7) {
        IM_PopContext(UnivNative(0x13e78), 7);
        IM_PopContext(UnivNative(0x13e78), 2);
        IM_PushContext(UnivNative(0x13e78), 4);
        IM_PushContext(UnivNative(0x13e78), 2);
        IM_PushContext(UnivNative(0x13e78), 7);
    } else {
        IM_PushContext(UnivNative(0x13e78), 4);
    }
    IV->f59c = IV->recs[0].f0;
    IV->f598 = IV->recs[0].f4;
    IV->trig5a0 = IV->recs[0].trig;
    if (IV->n594 < 5) {
        for (long i = 1; i < 5; i++) {
            IV->recs[i - 1].f0 = IV->recs[i].f0;
            IV->recs[i - 1].f4 = IV->recs[i].f4;
            IV->recs[i - 1].p8 = IV->recs[i].p8;
            IV->recs[i - 1].pc = IV->recs[i].pc;
            IV->recs[i - 1].p10 = IV->recs[i].p10;
            IV->recs[i - 1].p14 = IV->recs[i].p14;
            IV->recs[i - 1].trig = IV->recs[i].trig;
        }
        IV->n594 = IV->n594 - 1;
    }
}

void RS2_Hud_libs::RS2_Hud_Quests_DisplayCompleteON() {
    SCR2CPP_Context ctx(m_scr);
    HudTT_IV* iv = IV;
    unsigned short* nm = ((RS2_ShopManager_libs*)UnivNative(0x13e98))->RS2_ShopManager_GetRewardNameToWString(iv->recs[0].p10, iv->recs[0].p14);
    MGM_SetIntProperty_C(0xa98b0000 - 0x676c, 0x4d, 0, 1, 0);
    MGM_SetWStringProperty_C(0xdd9b35b6, 0x15, 0, IV->recs[0].pc, 0);
    MGM_SetWStringProperty_C(0xd7e50000 - 0xf1c, 0x15, 0, nm, 0);
    MGM_SetWStringProperty_C(0x47150000 - 0xe7f, 0x15, 0, nm, 0);
    RS2_Hud_Quests_ShiftToDisplayCompleteStack();
    RS2_Hud_Quests_Pause();
}

void RS2_Hud_libs::RS2_Hud_Quests_DisplayCompleteOFF() {
    SCR2CPP_Context ctx(m_scr);
    IM_PopContext(UnivNative(0x13e78), 4);
    MGM_SetIntProperty_C(0xa98b0000 - 0x676c, 0x4d, 0, 0x32, 0);
    IV->n590 = 0;
    if (SCR_IsValidTrigger_C(&IV->trig5a0)) {
        SCR_CallTrigger_C(&IV->trig5a0);
    }
    object o;
    o.m_handle = m_obj;
    Global_UnPause(m_scr, o, 1, 1);
    Menu_EnableP(UnivNative(0x13e80), 1);
    OBJ_ControlSet_C(MDF_OwnerGet_C((MDF*)m_scr), 0, 0x8000);
}

void RS2_Hud_libs::RS2_Hud_Quests_Count(long x, long n) {
    SCR2CPP_Context ctx(m_scr);
    if (n > 0) {
        unsigned short* s1 = RS2_Hud_Quests_GetIntToWstring(x);
        MGM_SetWStringProperty_C(0x6ed70000 - 0x967, 0x15, 0, s1, 0);
        MGM_SetWStringProperty_C(0xc5b30000 - 0x5b10, 0x15, 0, (unsigned short*)L"/", 0);
        unsigned short* s2 = RS2_Hud_Quests_GetIntToWstring(n);
        MGM_SetWStringProperty_C(0x0ac40000 + 0x4341, 0x15, 0, s2, 0);
    } else {
        MGM_SetWStringProperty_C(0x6ed70000 - 0x967, 0x15, 0, (unsigned short*)L"", 0);
        MGM_SetWStringProperty_C(0xc5b30000 - 0x5b10, 0x15, 0, (unsigned short*)L"", 0);
        MGM_SetWStringProperty_C(0x0ac40000 + 0x4341, 0x15, 0, (unsigned short*)L"", 0);
    }
}

long RS2_Hud_libs::Hud_UpdateCompleteQuests() {
    SCR2CPP_Context ctx(m_scr);
    if (IV->n590 != 0) {
        if (IV->f598 > 0.0f) {
            float dt = TIME_GetDT_C();
            HudTT_IV* p = IVV;
            p->f598 = p->f598 - dt;
        }
        if (IM_Validate(UnivNative(0x13e78)) != 0 || IV->f598 < 0.0f) {
            if (IV->f598 < 4.5f) {
                RS2_Hud_Quests_DisplayCompleteOFF();
            }
        }
    } else {
        if (IV->n594 > 0) {
            if (Hud_IsLoadingFinished()) {
                if (IV->recs[0].f0 > 0.0f) {
                    float dt = TIME_GetDT_C();
                    HudTT_IV* p = IVV;
                    p->recs[0].f0 = p->recs[0].f0 - dt;
                } else {
                    RS2_Hud_Quests_DisplayCompleteON();
                }
            }
        }
    }
    {
        HudTT_IV* p = IVV;
        if ((p->n594 > 0 || p->n590 != 0) && p->s0b0 == 0) {
            p->s0b0 = 1;
        }
    }
    {
        HudTT_IV* p = IVV;
        if (!(p->n594 > 0) && p->n590 == 0 && p->s0b0 == 1) {
            p->s0b0 = 0;
        }
    }
    return IVV->n590;
}

long RS2_Hud_libs::RS2_Hud_Quests_DisplayTypeMapping(long t) {
    SCR2CPP_Context ctx(m_scr);
    switch (t) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 3;
    case 3:
        return 2;
    }
    return 4;
}

void RS2_Hud_libs::RS2_Hud_Quests_AddToDisplayObjectiveStack(long a, unsigned short* s, long b, long c, long d) {
    SCR2CPP_Context ctx(m_scr);
    if (IV->n704 < 4) {
        OBJV(p0) = d;
        OBJV(f4) = 3.0f;
        OBJV(p8) = a;
        OBJV(pc) = s;
        OBJV(p10) = b;
        OBJV(p14) = c;
        IV->n704 = IV->n704 + 1;
    }
}

void RS2_Hud_libs::RS2_Hud_Quests_ShiftToDisplayObjectiveStack() {
    SCR2CPP_Context ctx(m_scr);
    if (IV->n704 < 5) {
        for (long i = 1; i < 5; i++) {
            IV->objs[i - 1].p0 = IV->objs[i].p0;
            IV->objs[i - 1].f4 = IV->objs[i].f4;
            IV->objs[i - 1].p8 = IV->objs[i].p8;
            IV->objs[i - 1].pc = IV->objs[i].pc;
            IV->objs[i - 1].p10 = IV->objs[i].p10;
            IV->objs[i - 1].p14 = IV->objs[i].p14;
        }
        IV->n704 = IV->n704 - 1;
    }
}

void RS2_Hud_libs::RS2_Hud_ObjectiveDisplayON() {
    SCR2CPP_Context ctx(m_scr);
    if (IV->objs[0].p0 == 0) {
        RS2_Hud_Quests_Count(IV->objs[0].p10, IV->objs[0].p14);
        MGM_SetWStringProperty_C(0xff990000 - 0x1e90, 0x15, 0, IV->objs[0].pc, 0);
        MGM_SetIntProperty_C(0x98530000 - 0x1ec9, 0x4d, 0, IV->objs[0].p8, 0);
        if (IV->n6fc != 0) {
            MGM_SetIntProperty_C(0xdc973607, 0x4d, 0, 0x5b, 0);
        } else {
            IV->n6fc = 1;
            MGM_SetIntProperty_C(0xdc973607, 0x4d, 0, 0x3d, 0);
        }
        IV->f710 = IV->objs[0].f4;
        RS2_Hud_Quests_ShiftToDisplayObjectiveStack();
    } else if (IV->objs[0].p0 == 1) {
        IV->n6f8 = 1;
        RS2_Hud_Quests_Count(IV->objs[0].p10, IV->objs[0].p14);
        MGM_SetIntProperty_C(0xdc973607, 0x4d, 0, 0x1f, 0);
        MGM_SetIntProperty_C(0x98530000 - 0x1ec9, 0x4d, 0, IV->objs[0].p8, 0);
        MGM_SetWStringProperty_C(0xff990000 - 0x1e90, 0x15, 0, IV->objs[0].pc, 0);
        IV->f70c = IV->objs[0].f4;
        RS2_Hud_Quests_ShiftToDisplayObjectiveStack();
    } else if (IV->objs[0].p0 == 2) {
        IV->n700 = 1;
        RS2_Hud_Quests_Count(IV->objs[0].p10, IV->objs[0].p14);
        MGM_SetIntProperty_C(0xdc973607, 0x4d, 0, 0x1, 0);
        MGM_SetIntProperty_C(0x98530000 - 0x1ec9, 0x4d, 0, IV->objs[0].p8, 0);
        MGM_SetWStringProperty_C(0xff990000 - 0x1e90, 0x15, 0, IV->objs[0].pc, 0);
        IV->f708 = IV->objs[0].f4;
        RS2_Hud_Quests_ShiftToDisplayObjectiveStack();
    }
}

void RS2_Hud_libs::RS2_Hud_Quests_DisplayTracker(long a, unsigned short* s, long b, long c) {
    SCR2CPP_Context ctx(m_scr);
    RS2_Hud_Quests_AddToDisplayObjectiveStack(a, s, b, c, 0);
}

void RS2_Hud_libs::RS2_Hud_Quests_DisplayNewObjective(long a, unsigned short* s, long b, long c) {
    SCR2CPP_Context ctx(m_scr);
    RS2_Hud_Quests_AddToDisplayObjectiveStack(a, s, b, c, 1);
}

void RS2_Hud_libs::RS2_Hud_Quests_DisplayNewMission(long a, unsigned short* s, long b, long c) {
    SCR2CPP_Context ctx(m_scr);
    RS2_Hud_Quests_AddToDisplayObjectiveStack(a, s, b, c, 2);
}

long RS2_Hud_libs::Hud_UpdateObjectivesTraker() {
    SCR2CPP_Context ctx(m_scr);
    if (IV->n6fc != 0) {
        if (!(IV->f710 <= 0.0f)) {
            goto DTL;
        }
        if (IV->n6fc == 0) {
            goto DTL;
        }
        IV->n6fc = 0;
        MGM_SetIntProperty_C(0xdc973607, 0x4d, 0, 0x4c, 0);
        goto ENDL;
DTL:
        if (IV->n6fc != 0) {
            float dt = TIME_GetDT_C();
            HudTT_IV* p = IVV;
            p->f710 = p->f710 - dt;
        }
    }
ENDL:
    ;
    if (IV->n704 > 0 || IV->n6fc != 0) {
        if (IV->s0b0 == 0) {
            IV->s0b0 = 2;
        }
    }
    return IV->n6fc;
}

long RS2_Hud_libs::Hud_UpdateObjectives() {
    SCR2CPP_Context ctx(m_scr);
    if (IV->n6f8 != 0 || IV->n700 != 0 || IV->n6fc != 0) {
        if (!(IV->f70c <= 0.0f)) {
            goto DT1;
        }
        if (IV->n6f8 == 0) {
            goto DT1;
        }
        IV->n6f8 = 0;
        MGM_SetIntProperty_C(0xdc973607, 0x4d, 0, 0x2e, 0);
        goto P2;
DT1:
        if (IV->n6f8 != 0) {
            float dt = TIME_GetDT_C();
            HudTT_IV* p = IVV;
            p->f70c = p->f70c - dt;
        }
P2:
        if (!(IV->f708 <= 0.0f)) {
            goto DT2;
        }
        if (IV->n700 == 0) {
            goto DT2;
        }
        IV->n700 = 0;
        MGM_SetIntProperty_C(0xdc973607, 0x4d, 0, 0x10, 0);
        goto P3;
DT2:
        if (IV->n700 != 0) {
            float dt = TIME_GetDT_C();
            HudTT_IV* p = IVV;
            p->f708 = p->f708 - dt;
        }
    } else {
        if (IV->n704 > 0) {
            if (Hud_IsLoadingFinished()) {
                RS2_Hud_ObjectiveDisplayON();
            }
        }
    }
P3:
    if (IV->n704 > 0 || IV->n6f8 != 0 || IV->n700 != 0 || IV->n6fc != 0) {
        if (IV->s0b0 == 0) {
            IV->s0b0 = 2;
        }
    }
    {
        HudTT_IV* p = IVV;
        if (p->n704 <= 0 && p->n6f8 == 0 && p->n700 == 0 && p->n6fc == 0 && p->s0b0 == 2) {
            p->s0b0 = 0;
        }
    }
    long r = 1;
    if (IV->n6f8 == 0 && IV->n700 == 0) {
        r = 0;
    }
    return r;
}

void RS2_Hud_libs::Hud_QuestInit() {
    SCR2CPP_Context ctx(m_scr);
    MGM_SetIntProperty_C(0xdc973607, 0x4d, 0, 0x2e, 0);
}

long RS2_Hud_libs::Hud_SafeDoor_CanOpen() {
    SCR2CPP_Context ctx(m_scr);
    long r = (IV->s0b0 == 0);
    return r;
}

void RS2_Hud_libs::RS2_Hud_Quests_StaticInit() {
}

long RS2_Hud_libs::RS2_Hud_Quests_Init(SCR* scr) {
    return 0;
}

void RS2_Hud_libs::Hud_TutorialText_Update() {
    SCR2CPP_Context ctx(m_scr);
    if (IV->n81c > 0 && !(IV->f838[0] <= 0.0f)) {
        if (IV->f820 < IV->f838[0]) {
            float dt = TIME_GetDT_C();
            HudTT_IV* p = IVV;
            p->f820 = p->f820 + dt;
        } else {
            Hud_TutorialText_ShiftStack();
            if (IV->n81c > 0) {
                Hud_TutorialText_EnableFromStack();
            } else {
                Hud_TutorialText_Disable();
            }
        }
    }
}

void RS2_Hud_libs::Hud_TutorialText_EnableFromStack() {
    SCR2CPP_Context ctx(m_scr);
    if (IV->n81c > 0) {
        IV->f820 = 0.0f;
        if (IV->n818 == 0) {
            long pushed = 0;
            if (((RS2_Menu_libs*)UnivNative(0x13e80))->Menu_CurrentMagmaContext() != 0) {
                if (IM_GetContext(UnivNative(0x13e78)) == 7) {
                    pushed = 1;
                    ((RS2_Menu_libs*)UnivNative(0x13e80))->Menu_PushMagmaContext(0);
                }
            }
            MGM_PushPageFromID_C(0x9c180000 - 0x3068, 0, 1);
            MGM_SetIntProperty_C(0x9c180000 - 0x3068, 0x4d, 0, 1, 0);
            IV->n818 = 1;
            if (pushed != 0) {
                ((RS2_Menu_libs*)UnivNative(0x13e80))->Menu_PopMagmaContext(0);
            }
        }
        MGM_SetWStringProperty_C(0x25d10000 - 0x41b0, 0x15, 0, IV->p824[0], 0);
    }
}

void RS2_Hud_libs::Hud_TutorialText_AddToStack(unsigned short* s, float f) {
    SCR2CPP_Context ctx(m_scr);
    if (IV->n81c > 0) {
        if (IV->f838[IV->n81c - 1] <= 0.0f) {
            Hud_TutorialText_EmptyStack();
        }
    }
    HudTT_IV* iv = IVV;
    if (iv->n81c + 1 < 5) {
        iv->p824[iv->n81c] = s;
        HudTT_IV* j = IVV;
        j->f838[j->n81c] = f;
        HudTT_IV* q = IVV;
        q->n81c = q->n81c + 1;
        if (IVV->n81c == 1) {
            Hud_TutorialText_EnableFromStack();
        }
    } else {
        object o;
        o.m_handle = m_obj;
        Debug_SetOutputNum(m_scr, o, 0);
        object t;
        t.m_handle = m_obj;
        Debug_TraceString(m_scr, t, "ERROR: Tutorial message stack is full.");
        object u;
        u.m_handle = m_obj;
        Debug_TraceEOL(m_scr, u);
    }
}
