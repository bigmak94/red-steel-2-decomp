#include "ai2cpp/interfaces.h"

struct ViD_tt_Stock_ {
    long w0; long w4; long w8; long wC;
    long pad10; float f14;
    char pad18[0x10];
    long w28;
};
struct TXT_tt_TextEval_ { long a; long b; };
struct HudTT_IV {
    char pad0[0x7a0];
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
};
class RS2_Menu_libs { public:
    long Menu_CurrentMagmaContext();
    void Menu_PushMagmaContext(long);
    void Menu_PopMagmaContext(long);
};
class RS2_InputManager_libs { public:
    long InputManager_GetContext();
};

struct SCR_dummy_;
void* SCR_go_GetNativeObject(SCR* scr);
void* SCR_go_GetUniverseInit();
long SCR_ObjMe_C();
void Debug_SetOutputNum(SCR* s, object o, long v);
void Debug_TraceString(SCR* s, object o, char* str);
void Debug_TraceEOL(SCR* s, object o);
void MGM_SetIntProperty_C(long, long, long, long, long);
void MGM_PushPageFromID_C(long, long, long);
long SCR_wstrlen_C(unsigned short*);
void MGM_SetWStringProperty_C(long, long, long, unsigned short*, long);
extern unsigned long lbl_1_bss_404;
SCR* OBJ_GetModifier(SCR*, object, object, unsigned long);
class RS2_Tuto_ObjectWithTooltip_libs { public:
    void Tuto_ObjectWithTooltip_SetTXGKey(unsigned long);
    void Tuto_ObjectWithTooltip_SetTextID(long);
};
void TXT_GetByRank_C(long, long, TXT_tt_TextEval_*);
unsigned short* TXT_cwstr_C(TXT_tt_TextEval_*);
void Debug_TraceString(SCR* s, object o, char* str);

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
    void RS2_Hud_TutorialTooltips_Init(SCR* scr);
};

void RS2_Hud_libs::Hud_TutorialTooltips_Katana() {
    SCR2CPP_Context ctx(m_scr);
    MGM_SetIntProperty_C(0x642616cf, 0x4d, 0, 0x168, 0);
}

#define IV ((HudTT_IV*)m_initVars)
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
