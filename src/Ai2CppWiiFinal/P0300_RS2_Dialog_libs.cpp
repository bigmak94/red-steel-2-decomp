#include "ai2cpp/interfaces.h"
#pragma warning off (10184)

struct SCR_tt_Signal_ { long a, b, c; char pad[0x54 - 12]; };
struct SCR_tt_Function_;
struct TXT_tt_TextEval_ { long w0; long w1; };

char* SCR_go_GetUniverseInit();
long SCR_CreateSignal(SCR* scr, char* name, long (*fn)(void*, ViD_tt_Stock_&));
void* SCR_go_GetNativeObject(SCR* scr);
long SCR_ObjMe_C();
OBJ* OBJ_MDFGet_C(OBJ* o, long a, long b);
long LOA_pt_KeySearchRealAddress(unsigned long, unsigned long);
long SCR_CBGlobalAdd_C(SCR* scr, long a, long b, SCR_tt_Signal_* sig);
long SCR_wstrlen_C(unsigned short* s);
unsigned short* SCR_int2wstring_C(long v);
void SCR_TrackCurChange_C(SCR_tt_Function_* f);
void MGM_SetWStringProperty_C(long, long, long, unsigned short*, long);
void MGM_SetIntProperty_C(long, long, long, long, long);
void MGM_PushPageFromName_C(char*, long, long);
void SND_InstanceOwnerSet_C(long, OBJ*, long, long);
long SND_FileRqPlay_C(long);
void SND_InstanceStop_C(long);
float SND_FileDurationGet_C(long);
void OBJ_ControlSet_C(OBJ* o, long a, long b);
void OBJ_ControlApplySet_C(OBJ* o, long a);
void DBG_TraceError_C(SCR* scr, long, char*);
void DBG_TraceKey_C(SCR* scr, long, long);
void DBG_TraceEOL_C(SCR* scr, long);
void DBG_TraceString_C(SCR* scr, long, char*);
long TXG_GetIDByIndex_C(long, long);
long TXG_LinesGetCount_C(long);
void TXT_Construct_C(long, long, TXT_tt_TextEval_*);
long TXT_SoundGet_C(TXT_tt_TextEval_*);
void SUB_SetTextTXT_C(TXT_tt_TextEval_*);
void SUB_SetBlockDefaultDuration_C(float);
long SUB_GetLineCount_C();
float SUB_GetLineDuration_C(long);
unsigned short* SUB_GetLineText_C(long);

class RS2_Menu_libs {
public:
    long Menu_CurrentMagmaContext();
    void Menu_PushMagmaContext(long);
    void Menu_PopMagmaContext(long);
};
class RS2_InputManager_libs {
public:
    long InputManager_GetContext();
};

// lbl_1_bss_A7C / lbl_1_bss_A78: two distinct statics written by Dialog_Functions_StaticInit
static void* lbl_1_bss_A7C;
static void* lbl_1_bss_A78;

class RS2_Dialog_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;        // 0x8
    void* m_initVars;    // 0xC
    void* m_staticVars;  // 0x10
    long m_r14;          // 0x14  (Dialog_Functions_Init result)
    long m_r18;          // 0x18  (Dialog_Public_Init result)
    long m_r1C;          // 0x1C  (Dialog_Init_Init result)
    // virtual Root at 0x20
    RS2_Dialog_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Dialog_libs();
    void Dialog_EnableSubtitles(long);
    long Dialog_FirstInit(ViD_tt_Stock_&);
    long Dialog_Functions_Init(SCR*);
    long Dialog_Functions_SetupNextBlock();
    void Dialog_Functions_Start(unsigned long, float, object, object, long);
    static void Dialog_Functions_StaticInit();
    void Dialog_Functions_Stop();
    void Dialog_HideCinematicDisplay();
    void Dialog_HideCinematicMessage();
    void Dialog_HideText();
    long Dialog_Init_Init(SCR*);
    static void Dialog_Init_StaticInit();
    long Dialog_IsDisplayingInGameSubtitles();
    long Dialog_IsPlaying();
    long Dialog_IsSubtitlesEnabled();
    void Dialog_PlaySound(unsigned long);
    long Dialog_Public_Init(SCR*);
    static void Dialog_Public_StaticInit();
    void Dialog_ShowCinematicMessage(unsigned short*);
    void Dialog_ShowText(unsigned short*);
    long Subtitles_Callback(ViD_tt_Stock_&);
    static long TRIGGER_Dialog_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_Subtitles_Callback(void*, ViD_tt_Stock_&);
};

#define IVL(o) (*(long*)((char*)m_initVars + (o)))
#define IVF(o) (*(float*)((char*)m_initVars + (o)))
#define IVP(o) (*(void**)((char*)m_initVars + (o)))
#define MVL(o) (*(long*)((char*)m_vars + (o)))

#pragma dont_inline on

long RS2_Dialog_libs::Dialog_IsSubtitlesEnabled() {
    SCR_tt_MemoContext_ ctx; SCR2CPP_PushContext(ctx, m_scr);
    long rv = *(long*)(SCR_go_GetUniverseInit() + 0x40);
    SCR2CPP_PopContext(ctx);
    return rv;
}

long RS2_Dialog_libs::Dialog_IsPlaying() {
    SCR_tt_MemoContext_ ctx; SCR2CPP_PushContext(ctx, m_scr);
    long rv = IVL(0x50);
    SCR2CPP_PopContext(ctx);
    return rv;
}

long RS2_Dialog_libs::Dialog_IsDisplayingInGameSubtitles() {
    SCR_tt_MemoContext_ ctx; SCR2CPP_PushContext(ctx, m_scr);
    long rv = IVL(0x50);
    SCR2CPP_PopContext(ctx);
    return rv;
}

// NONMATCHING: 93.3% argument evaluation order (original loads the literal base into r4 first)
static unsigned short lbl_1_rodata_9B40[] = { 0x20, 0 };

// NONMATCHING: 93.3%
void RS2_Dialog_libs::Dialog_HideCinematicMessage() {
    SCR_tt_MemoContext_ ctx; SCR2CPP_PushContext(ctx, m_scr);
    unsigned short* w = lbl_1_rodata_9B40;
    MGM_SetWStringProperty_C(0xa96c10a0, 0x15, 0, w, 0);
    SCR2CPP_PopContext(ctx);
}

// NONMATCHING: 94.6% same argument evaluation order as Dialog_HideCinematicMessage
void RS2_Dialog_libs::Dialog_HideCinematicDisplay() {
    SCR_tt_MemoContext_ ctx; SCR2CPP_PushContext(ctx, m_scr);
    MGM_SetWStringProperty_C(0xa96c10a0, 0x15, 0, lbl_1_rodata_9B40, 0);
    IVL(0x6c) = 0;
    SCR2CPP_PopContext(ctx);
}

void RS2_Dialog_libs::Dialog_ShowCinematicMessage(unsigned short* msg) {
    SCR_tt_MemoContext_ ctx; SCR2CPP_PushContext(ctx, m_scr);
    if (!Dialog_IsSubtitlesEnabled()) {
        SCR2CPP_PopContext(ctx);
        return;
    }
    if (IVL(0x6c) == 0) {
        long pushed = 0;
        if (((RS2_Menu_libs*)SCR_go_GetNativeObject((SCR*)*(long*)(SCR_go_GetUniverseInit() + 0x13E80)))->Menu_CurrentMagmaContext() != 0) {
            if (((RS2_InputManager_libs*)SCR_go_GetNativeObject((SCR*)*(long*)(SCR_go_GetUniverseInit() + 0x13E78)))->InputManager_GetContext() == 7) {
                pushed = 1;
                ((RS2_Menu_libs*)SCR_go_GetNativeObject((SCR*)*(long*)(SCR_go_GetUniverseInit() + 0x13E80)))->Menu_PushMagmaContext(0);
            }
        }
        MGM_PushPageFromName_C((char*)"P_VIDEO_SUBTITLES", 0, 0x2d);
        if (pushed != 0) {
            ((RS2_Menu_libs*)SCR_go_GetNativeObject((SCR*)*(long*)(SCR_go_GetUniverseInit() + 0x13E80)))->Menu_PopMagmaContext(0);
        }
    }
    MGM_SetWStringProperty_C(0xa96c10a0, 0x15, 0, msg, 0);
    IVL(0x6c) = 1;
    SCR2CPP_PopContext(ctx);
}

long RS2_Dialog_libs::Subtitles_Callback(ViD_tt_Stock_& stk) {
    SCR_tt_MemoContext_ ctx; SCR2CPP_PushContext(ctx, m_scr);
    switch (*(long*)&stk) {
    case 0:
        Dialog_ShowCinematicMessage(SCR_int2wstring_C(((long*)&stk)[1]));
        break;
    case 2:
        Dialog_HideCinematicDisplay();
        break;
    case 1:
        Dialog_HideCinematicMessage();
        break;
    }
    SCR2CPP_PopContext(ctx);
    return 0;
}

void RS2_Dialog_libs::Dialog_ShowText(unsigned short* s) {
    SCR_tt_MemoContext_ ctx; SCR2CPP_PushContext(ctx, m_scr);
    if (IVL(0x54) != 0) {
        MGM_SetWStringProperty_C(0xD20ADF14, 0x15, 0, s, 0);
    } else {
        if (!Dialog_IsSubtitlesEnabled()) {
            SCR2CPP_PopContext(ctx);
            return;
        }
        MGM_SetWStringProperty_C(0x1872A90A, 0x15, 0, s, 0);
        if (IVL(0x58) == 0) {
            MGM_SetIntProperty_C(0x1872A90A, 0x4d, 0, 1, 0);
            IVL(0x58) = 1;
        }
    }
    SCR2CPP_PopContext(ctx);
}

void RS2_Dialog_libs::Dialog_HideText() {
    SCR_tt_MemoContext_ ctx; SCR2CPP_PushContext(ctx, m_scr);
    Dialog_ShowText((unsigned short*)L" ");
    MGM_SetIntProperty_C(0x1872A90A, 0x4d, 0, 0xa, 0);
    IVL(0x58) = 0;
    SCR2CPP_PopContext(ctx);
}

void RS2_Dialog_libs::Dialog_EnableSubtitles(long flag) {
    SCR_tt_MemoContext_ ctx; SCR2CPP_PushContext(ctx, m_scr);
    *(long*)(SCR_go_GetUniverseInit() + 0x40) = flag;
    if (flag == 0) {
        Dialog_HideText();
    } else {
        if (IVL(0x50) != 0) {
            if (SCR_wstrlen_C((unsigned short*)IVP(0x3c)) != 0) {
                Dialog_ShowText((unsigned short*)IVP(0x3c));
            }
        }
    }
    SCR2CPP_PopContext(ctx);
}

void RS2_Dialog_libs::Dialog_PlaySound(unsigned long key) {
    SCR_tt_MemoContext_ ctx; SCR2CPP_PushContext(ctx, m_scr);
    if (key != 0) {
        IVL(0x64) = SND_FileRqPlay_C(key);
        if (IVL(0x64) == 0) {
            DBG_TraceError_C(m_scr, 1, (char*)"Couldn't play sound with key ");
            DBG_TraceKey_C(m_scr, 1, key);
            DBG_TraceEOL_C(m_scr, 1);
        } else {
            if (MVL(0x4) != 0) {
                SND_InstanceOwnerSet_C(IVL(0x64), (OBJ*)MVL(0x4), 1, 1);
            } else if (MVL(0x8) != 0) {
                SND_InstanceOwnerSet_C(IVL(0x64), (OBJ*)MVL(0x8), 1, 1);
            }
        }
    }
    SCR2CPP_PopContext(ctx);
}

long RS2_Dialog_libs::Dialog_FirstInit(ViD_tt_Stock_& stk) {
    SCR_tt_MemoContext_ ctx; SCR2CPP_PushContext(ctx, m_scr);
    OBJ* mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0);
    *(OBJ**)(SCR_go_GetUniverseInit() + 0x13EB0) = mdf;
    if (IVL(0x68) == 0) {
        SCR_tt_Signal_ sig;
        ((long (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(&sig, m_scr, (char*)"Subtitles_Callback", &RS2_Dialog_libs::TRIGGER_Subtitles_Callback);
        IVL(0x68) = SCR_CBGlobalAdd_C(m_scr, 0, 0x1EFFFF, &sig);
    }
    IVP(0x3c) = (void*)L" ";
    Dialog_EnableSubtitles(*(long*)(SCR_go_GetUniverseInit() + 0x40));
    SCR2CPP_PopContext(ctx);
    return 0;
}

long RS2_Dialog_libs::TRIGGER_Dialog_FirstInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Dialog_libs*)self)->Dialog_FirstInit(stk);
}

long RS2_Dialog_libs::TRIGGER_Subtitles_Callback(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Dialog_libs*)self)->Subtitles_Callback(stk);
}

void RS2_Dialog_libs::Dialog_Functions_StaticInit() {
    lbl_1_bss_A7C = (void*)LOA_pt_KeySearchRealAddress(0x113085D9, 0);
    lbl_1_bss_A78 = (void*)LOA_pt_KeySearchRealAddress(0x113085D5, 0);
}

void RS2_Dialog_libs::Dialog_Functions_Stop() {
    SCR_tt_MemoContext_ ctx; SCR2CPP_PushContext(ctx, m_scr);
    IVL(0x50) = 0;
    if (IVL(0x18) != 0) {
        OBJ_ControlSet_C((OBJ*)IVL(0x18), 0, 0x8000);
        OBJ_ControlApplySet_C((OBJ*)IVL(0x18), 1);
        IVL(0x18) = 0;
    }
    if (IVL(0x64) != 0) {
        SND_InstanceStop_C(IVL(0x64));
    }
    if (IVL(0x54) != 0) {
        MGM_SetWStringProperty_C(0xD20ADF14, 0x15, 0, (unsigned short*)L"", 0);
    }
    IVL(0x54) = 0;
    Dialog_HideText();
    SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_A78);
    SCR2CPP_PopContext(ctx);
}

// NONMATCHING: 97.7% TXT temp/copy stack slots swapped vs target (tried wrapper and decl order: worse)
long RS2_Dialog_libs::Dialog_Functions_SetupNextBlock() {
    SCR_tt_MemoContext_ ctx; SCR2CPP_PushContext(ctx, m_scr);
    IVF(0x4c) = 0.0f;
    IVL(0x40) = IVL(0x40) + 1;
    if (IVL(0x40) >= IVL(0x24)) {
        IVL(0x28) = IVL(0x28) + 1;
        IVL(0x40) = 0;
        if (IVL(0x28) >= IVL(0x2c)) {
            IVL(0x60) = 0;
            IVL(0x5c) = 0;
            SCR2CPP_PopContext(ctx);
            return 0;
        }
        IVL(0x60) = 1;
        IVF(0x48) = 0.0f;
        long id = TXG_GetIDByIndex_C(IVL(0x10), IVL(0x28));
        TXT_tt_TextEval_ tmp;
        TXT_Construct_C(IVL(0x10), id, &tmp);
        TXT_tt_TextEval_ t2 = tmp;
        IVL(0x1c) = t2.w0;
        IVL(0x20) = t2.w1;
        SUB_SetTextTXT_C((TXT_tt_TextEval_*)((char*)m_initVars + 0x1c));
        IVL(0x34) = TXT_SoundGet_C((TXT_tt_TextEval_*)((char*)m_initVars + 0x1c));
        IVL(0x24) = SUB_GetLineCount_C();
        if (IVL(0x34) != 0) {
            IVF(0x30) = SND_FileDurationGet_C(IVL(0x34));
        } else {
            DBG_TraceString_C(m_scr, 1, (char*)"[Dialog] Invalid sound specified");
            DBG_TraceEOL_C(m_scr, 1);
            IVF(0x30) = 0.0f;
        }
    }
    IVF(0x38) = SUB_GetLineDuration_C(IVL(0x40)) / 1000.0f;
    if (IVF(0x38) < 0.0f) {
        if (0.0f != IVF(0x30) && IVL(0x24) <= 1) {
            IVF(0x38) = IVF(0x30);
        } else {
            IVF(0x38) = *(float*)m_vars;
        }
    } else {
        if (IVL(0x40) + 1 == IVL(0x24)) {
            if ((IVF(0x30) > 0.0f && IVF(0x38) < 0.0f) || IVF(0x30) > IVF(0x48) + IVF(0x38)) {
                IVF(0x38) = IVF(0x30) - IVF(0x48);
            }
        }
    }
    if (IVL(0x24) == 0) {
        IVP(0x3c) = (void*)L" ";
    } else {
        IVP(0x3c) = SUB_GetLineText_C(IVL(0x40));
    }
    IVL(0x5c) = 1;
    SCR2CPP_PopContext(ctx);
    return 1;
}

// NONMATCHING: 99.0% this/o2 land in r29/r30 swapped vs target; constant registers differ
void RS2_Dialog_libs::Dialog_Functions_Start(unsigned long a, float f, const object o1, const object o2, long l) {
    SCR_tt_MemoContext_ ctx; SCR2CPP_PushContext(ctx, m_scr);
    Dialog_Functions_Stop();
    if (a == 0) {
        DBG_TraceError_C(m_scr, 1, (char*)"[Dialog] Invalid txg Specified");
        DBG_TraceEOL_C(m_scr, 1);
        SCR2CPP_PopContext(ctx);
        return;
    }
    IVL(0x10) = a;
    IVL(0x18) = (long)o1.m_handle;
    IVF(0x44) = 0.0f;
    SUB_SetBlockDefaultDuration_C(*(float*)m_vars);
    IVL(0x2c) = TXG_LinesGetCount_C(IVL(0x10));
    long h2 = (long)o2.m_handle;
    IVL(0x28) = -1;
    IVF(0xc) = f;
    IVL(0x14) = 1;
    IVL(0x40) = 0;
    IVL(0x24) = 0;
    MVL(0x4) = h2;
    IVL(0x54) = l;
    IVL(0x50) = Dialog_Functions_SetupNextBlock();
    SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_A7C);
    SCR2CPP_PopContext(ctx);
}

void RS2_Dialog_libs::Dialog_Public_StaticInit() {}
long RS2_Dialog_libs::Dialog_Public_Init(SCR* scr) { return 0; }
void RS2_Dialog_libs::Dialog_Init_StaticInit() {}
long RS2_Dialog_libs::Dialog_Init_Init(SCR* scr) { return 0; }
long RS2_Dialog_libs::Dialog_Functions_Init(SCR* scr) { return 0; }

#pragma dont_inline off

void RS2_Dialog_libs::StaticInit() {
    Dialog_Functions_StaticInit();
    Dialog_Public_StaticInit();
    Dialog_Init_StaticInit();
}

void RS2_Dialog_libs::Init(SCR* scr) {
    m_r14 = Dialog_Functions_Init(scr);
    m_r18 = Dialog_Public_Init(scr);
    m_r1C = Dialog_Init_Init(scr);
}

RS2_Dialog_libs::RS2_Dialog_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

RS2_Dialog_libs::~RS2_Dialog_libs() {}
