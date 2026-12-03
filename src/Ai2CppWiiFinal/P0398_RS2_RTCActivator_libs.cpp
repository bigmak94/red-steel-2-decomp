#include "ai2cpp/scr2cpp.h"

// SCR_tt_StringID_ (8 bytes). Declared locally (not from interfaces.h) so it can carry a declared,
// out-of-line operator=: the original emits `bl __as__16SCR_tt_StringID_` for struct assignments.
struct SCR_tt_StringID_ {
    unsigned long id;
    unsigned long id2;
    SCR_tt_StringID_& operator=(const SCR_tt_StringID_& o);
};
struct SCR_tt_Trigger_;

// Interface classes copied from include/ai2cpp/interfaces.h (Message_LIB, CheckPoint_LIB) with SCR_tt_StringID_ above.
class Message_LIB : public virtual SCR2CPP_Root {
public:
    Message_LIB();
    virtual ~Message_LIB();
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_ id, long arg);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_DoAction(long action);
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_ id);
    void MSGLIB_DebugReception(object from, SCR_tt_StringID_ id, long a, long b);
    long MSGLIB_IsValidID(SCR_tt_StringID_ id);
    void MSGLIB_CheckMessages(object o, SCR_tt_StringID_* ids, long n);
    static void StaticInit();
    void Init(SCR* scr);
    long m_msgUnk8;
};

class CheckPoint_LIB : public virtual SCR2CPP_Root {
public:
    CheckPoint_LIB();
    virtual ~CheckPoint_LIB();
    virtual long Actor_GetValidKey(object o);
    virtual void Actor_CheckpointExchange(long* data, long mode);
    virtual long Actor_CheckpointPersistancy();
    virtual void Actor_UpdateDataFromLastCheckpoint(object o);
    static void StaticInit();
    void Init(SCR* scr);
    long m_chkUnk8;
};

// ---- Engine / script helpers used by this file (mangled names from the original symbols) ----
struct MDF;
struct EVE;
struct MTH_tt_Matrix44 { float m[16]; MTH_tt_Matrix44() {} MTH_tt_Matrix44& operator=(const MTH_tt_Matrix44&); };
struct SCR_tt_Signal_ { long a, b, c; char pad[0x54 - 12]; };
struct RS2_MinimapManager_libs { void MinimapManager_Show(); void MinimapManager_Hide(); };
struct RS2_Menu_libs { void Menu_SetMagmaDisplayState(long); };
struct RS2_PlayerController_libs { void PC_HideCrosshair(long); };
struct RS2_InputManager_libs { void InputManager_PushContext(long); void InputManager_PopContext(long); };
struct RS2_Pawn_Player_libs { void PawnPlr_ShowArmsAndWeapons(); void PawnPlr_HideArmsAndWeapons(); };
struct RS2_RTCManager_libs { void RS2_RTCManager_ActiveSet(MDF*, long); };

char* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
MDF* SCR_MdfMe_C();
long SCR_ObjMe_C();
long SCR_IsValidTrigger_C(SCR_tt_Trigger_* t);
void SCR_CallTrigger_C(SCR_tt_Trigger_* t);
long SCR_CBAdd_C(SCR* scr, long a, SCR_tt_Signal_* sig);
long SCR_StringIDIsEqual_C(SCR_tt_StringID_& a, SCR_tt_StringID_& b);
long OBJ_ListGet_C(OBJ* o);
void OBJ_ListSet_C(OBJ* o, long v);
void SCR_CBDel_C(SCR* scr, long h);
void OBJ_ControlApplySet_C(OBJ* o, long v);
long OBJ_CustomBitsGet_C(OBJ* o);
void OBJ_CustomBitsSet_C(OBJ* o, long a, long b);
void OBJ_MatrixGetM44_C(OBJ* o, MTH_tt_Matrix44* m);
void OBJ_MatrixSetM44_C(OBJ* o, MTH_tt_Matrix44* m);
void EVE_StopAll_C(EVE* e);
void MTH_M44Blend_C(MTH_tt_Matrix44* a, MTH_tt_Matrix44* b, float t, MTH_tt_Matrix44* out);
void CAM_ViewMatrixSet_C(long a, OBJ* o);
void SND_MicroMatrixSet_C(long a, OBJ* o);
float TIME_GetDT_C();
float MTH_FloatMin_C(float a, float b);
void EVE_PlayAll_C(EVE* e);
long EVE_IsTrackRunning_C(EVE* e, long a);
long ViD_IsRetailVersion_C();
long STR_Display_W_C(unsigned short* s, MTH_tt_Vector3* v, float f);
void STR_InsInt_C(long h, long idx, long v);
void STR_InsFloat_C(long h, long idx, float f, long n);
void STR_InsText_W_C(long h, long idx, unsigned short* s);
void SCR_CreateSignal(SCR* scr, char* name, long (*cb)(void*, ViD_tt_Stock_&));

// Wrapper around ObjMe(): the SCR_ObjMe_C() handle as an `object` argument.
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }

#define IV(off) (*(long*)((char*)m_initVars + (off)))
#define UNIV_L(off) (*(long*)((char*)SCR_go_GetUniverseInit() + (off)))

class RS2_RTCActivator_libs : public SCR2CPP_BaseModel, public virtual Message_LIB, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0x10
    void* m_initVars;   // 0x14
    void* m_staticVars;   // 0x18
    long m_procInit;   // 0x1C
    long m_msgInit;   // 0x20
    long m_chkInit;   // 0x24
    long m_cbInit;   // 0x28
    long m_cmdInit;   // 0x2C
    RS2_RTCActivator_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_RTCActivator_libs();
    virtual void AEVT_FinalPosCheck();
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    long AEVT_CB_AfterApply(ViD_tt_Stock_&);
    void AEVT_CameraUpdate();
    long AEVT_FreezeGet();
    void AEVT_HudDisplay(long);
    void AEVT_OnEnd();
    void AEVT_OnStart();
    long AEVT_PriorityGet();
    void AEVT_Stop();
    void AEVT_TriggersExecute(const SCR_tt_Trigger_*);
    long RS2_RTCActivator_Checkpoint_Init(SCR*);
    static void RS2_RTCActivator_Checkpoint_StaticInit();
    long RS2_RTCActivator_Commands_Init(SCR*);
    static void RS2_RTCActivator_Commands_StaticInit();
    long RS2_RTCActivator_InitCB_Init(SCR*);
    static void RS2_RTCActivator_InitCB_StaticInit();
    long RS2_RTCActivator_Message_Init(SCR*);
    static void RS2_RTCActivator_Message_StaticInit();
    long RS2_RTCActivator_Proc_Init(SCR*);
    static void RS2_RTCActivator_Proc_StaticInit();
    long RTCActivator_FirstInit(ViD_tt_Stock_&);
    long RTCActivator_TExec_CamBlendRequest(ViD_tt_Stock_&);
    static long TRIGGER_AEVT_CB_AfterApply(void*, ViD_tt_Stock_&);
    static long TRIGGER_RTCActivator_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_RTCActivator_TExec_CamBlendRequest(void*, ViD_tt_Stock_&);
};

void RS2_RTCActivator_libs::AEVT_TriggersExecute(const SCR_tt_Trigger_* trig) {
    SCR2CPP_Context ctx(m_scr);
    SCR_tt_Trigger_* base = (SCR_tt_Trigger_*)trig;
    long off;
    SCR_tt_Trigger_* t;
    long cnt;
    cnt = 0;
    off = 0;
    do {
        t = (SCR_tt_Trigger_*)((char*)base + off);
        if (!SCR_IsValidTrigger_C(t)) break;
        SCR_CallTrigger_C(t);
        cnt++;
        off += 0xe0;
    } while (cnt < 3);
}

void RS2_RTCActivator_libs::AEVT_HudDisplay(long v) {
    SCR2CPP_Context ctx(m_scr);
    if (v != 0) {
        ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject((SCR*)UNIV_L(0x13ea8)))->MinimapManager_Show();
    } else {
        ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject((SCR*)UNIV_L(0x13ea8)))->MinimapManager_Hide();
    }
    ((RS2_Menu_libs*)SCR_go_GetNativeObject((SCR*)UNIV_L(0x13e80)))->Menu_SetMagmaDisplayState(v);
    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)UNIV_L(0x13e70)))->PC_HideCrosshair(v == 0);
}

void RS2_RTCActivator_libs::AEVT_OnEnd() {
    SCR2CPP_Context ctx(m_scr);
    if (!(OBJ_CustomBitsGet_C(m_obj) & 1)) return;
    SCR_CBDel_C(m_scr, IV(0x1c));
    OBJ_CustomBitsSet_C(m_obj, 2, 1);
    AEVT_TriggersExecute((const SCR_tt_Trigger_*)((char*)m_initVars + 0x2e0));
    if (IV(0x4) == 0) {
        if (IV(0x59c) != 0)
            ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)UNIV_L(0x13e6c)))->PawnPlr_ShowArmsAndWeapons();
        if (IV(0x5a0) != 0)
            ((RS2_InputManager_libs*)SCR_go_GetNativeObject((SCR*)UNIV_L(0x13e78)))->InputManager_PopContext(5);
        if (IV(0x5a4) != 0)
            AEVT_HudDisplay(1);
        if (IV(0x588) != 0)
            OBJ_ControlApplySet_C((OBJ*)IV(0x598), 1);
        MDF* mdf = SCR_MdfMe_C();
        ((RS2_RTCManager_libs*)SCR_go_GetNativeObject((SCR*)IV(0x20)))->RS2_RTCManager_ActiveSet(mdf, 0);
    }
    EVE_StopAll_C((EVE*)IV(0x18));
}

void RS2_RTCActivator_libs::AEVT_Stop() {
    SCR2CPP_Context ctx(m_scr);
    AEVT_OnEnd();
}

void RS2_RTCActivator_libs::AEVT_CameraUpdate() {
    SCR2CPP_Context ctx(m_scr);
    MTH_tt_Matrix44 G, F, E, D, B, Y, X;
    float f31;
    char* I = (char*)m_initVars;
    if (*(long*)(I + 0x588) != 0) {
        if (*(float*)(I + 0x590) != -1.0f) {
            if (*(float*)(I + 0x590) == 0.0f) {
                f31 = 1.0f;
            } else {
                float dt = TIME_GetDT_C();
                float d = *(float*)(I + 0x590) - *(float*)(I + 0x594);
                float mn = MTH_FloatMin_C(dt, d);
                *(float*)((char*)m_initVars + 0x594) = *(float*)((char*)m_initVars + 0x594) + mn;
                f31 = *(float*)((char*)m_initVars + 0x594) / *(float*)((char*)m_initVars + 0x590);
            }
            OBJ_MatrixGetM44_C((OBJ*)IV(0x588), &E);
            F = E;
            if (IV(0x58c) == 1) {
                OBJ_MatrixGetM44_C((OBJ*)IV(0x598), &B);
                MTH_M44Blend_C(&B, &F, f31, &D);
                G = D;
            } else {
                OBJ_MatrixGetM44_C((OBJ*)IV(0x598), &X);
                MTH_M44Blend_C(&F, &X, f31, &Y);
                G = Y;
            }
            OBJ_MatrixSetM44_C((OBJ*)IV(0x588), &G);
            CAM_ViewMatrixSet_C(0, (OBJ*)IV(0x588));
            SND_MicroMatrixSet_C(0, (OBJ*)IV(0x588));
            OBJ_MatrixSetM44_C((OBJ*)IV(0x588), &F);
            if (*(float*)((char*)m_initVars + 0x590) == *(float*)((char*)m_initVars + 0x594)) {
                *(float*)((char*)m_initVars + 0x590) = -1.0f;
                if (IV(0x58c) == 1) OBJ_ControlApplySet_C((OBJ*)IV(0x598), 0);
            }
        } else {
            if (IV(0x58c) == 1) {
                CAM_ViewMatrixSet_C(0, (OBJ*)IV(0x588));
                SND_MicroMatrixSet_C(0, (OBJ*)IV(0x588));
            }
        }
    }
}

long RS2_RTCActivator_libs::AEVT_CB_AfterApply(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    AEVT_CameraUpdate();
    if (IV(0x5a8) != 0 && !ViD_IsRetailVersion_C()) {
        vector v;
        v.x = 0.1f;
        v.y = 0.1f;
        v.z = 0.0f;
        long d = STR_Display_W_C((unsigned short*)L"/C0000FF/EVT_:_", (MTH_tt_Vector3*)&v, 0.0f);
        STR_InsInt_C(d, -1, IV(0x5ac));
        STR_InsText_W_C(d, -1, (unsigned short*)L"_(");
        STR_InsFloat_C(d, -1, (float)IV(0x5ac) / 30.0f, 2);
        STR_InsText_W_C(d, -1, (unsigned short*)L"_s)");
        IV(0x5ac) = IV(0x5ac) + 1;
    }
    if (!EVE_IsTrackRunning_C((EVE*)IV(0x18), 0)) AEVT_OnEnd();
    return 0;
}

void RS2_RTCActivator_libs::AEVT_OnStart() {
    SCR2CPP_Context ctx(m_scr);
    SCR_tt_Signal_ sig;
    ((long (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(&sig, m_scr, (char*)"AEVT_CB_AfterApply", &RS2_RTCActivator_libs::TRIGGER_AEVT_CB_AfterApply);
    IV(0x1c) = SCR_CBAdd_C((SCR*)IV(0x18), 0x2ffff, &sig);
    OBJ_CustomBitsSet_C(m_obj, 1, 0);
    AEVT_TriggersExecute((const SCR_tt_Trigger_*)((char*)m_initVars + 0x3c));
    if (IV(0x4) == 0) {
        if (IV(0x59c) != 0)
            ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)UNIV_L(0x13e6c)))->PawnPlr_HideArmsAndWeapons();
        if (IV(0x5a0) != 0)
            ((RS2_InputManager_libs*)SCR_go_GetNativeObject((SCR*)UNIV_L(0x13e78)))->InputManager_PushContext(5);
        if (IV(0x5a4) != 0)
            AEVT_HudDisplay(0);
        if (IV(0x588) != 0)
            OBJ_ControlApplySet_C((OBJ*)IV(0x598), 0);
    }
    IV(0x5ac) = 0;
    EVE_PlayAll_C((EVE*)IV(0x18));
}

long RS2_RTCActivator_libs::AEVT_PriorityGet() {
    SCR2CPP_Context ctx(m_scr);
    long rv = IV(0x14);
    return rv;
}

long RS2_RTCActivator_libs::AEVT_FreezeGet() {
    SCR2CPP_Context ctx(m_scr);
    long rv = IV(0x5a0);
    return rv;
}

void RS2_RTCActivator_libs::AEVT_FinalPosCheck() {
    SCR2CPP_Context ctx(m_scr);
    MTH_tt_Matrix44 mtx;
    long off;
    long i;
    i = 0;
    off = 0;
    for (; i < 5; i++, off += 4) {
        if (*(long*)((char*)m_initVars + off + 0x5b0) == 0) break;
        if (*(long*)((char*)m_initVars + off + 0x5c4) == 0) break;
        OBJ_MatrixGetM44_C((OBJ*)*(long*)((char*)m_initVars + off + 0x5c4), &mtx);
        OBJ_MatrixSetM44_C((OBJ*)*(long*)((char*)m_initVars + off + 0x5b0), &mtx);
    }
}

long RS2_RTCActivator_libs::TRIGGER_AEVT_CB_AfterApply(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_RTCActivator_libs*)self)->AEVT_CB_AfterApply(stk);
}

#pragma dont_inline on
void RS2_RTCActivator_libs::RS2_RTCActivator_Proc_StaticInit() {}
long RS2_RTCActivator_libs::RS2_RTCActivator_Proc_Init(SCR* scr) { return 0; }
#pragma dont_inline off

void RS2_RTCActivator_libs::MSGLIB_ParseMessage(SCR_tt_StringID_ id, long arg) {
    SCR2CPP_Context ctx(m_scr);
    if (IV(0xc) != 0 && SCR_StringIDIsEqual_C(id, *(SCR_tt_StringID_*)((char*)m_initVars + 0x28))) {
        SCR_tt_StringID_ a = id;
        ((Message_LIB*)this)->MSGLIB_DebugReception(ObjMe(), a, 1, 0);
    }
    if (IV(0xc) == 0 && SCR_StringIDIsEqual_C(id, *(SCR_tt_StringID_*)((char*)m_initVars + 0x28))) {
        SCR_tt_StringID_ b = id;
        ((Message_LIB*)this)->MSGLIB_DebugReception(ObjMe(), b, 1, 1);
        OBJ_ControlApplySet_C(m_obj, 1);
        if (IV(0x584) == 0) IV(0xc) = 1;
    }
    if (IV(0x10) != 0 && SCR_StringIDIsEqual_C(id, *(SCR_tt_StringID_*)((char*)m_initVars + 0x28))) {
        SCR_tt_StringID_ c = id;
        ((Message_LIB*)this)->MSGLIB_DebugReception(ObjMe(), c, 1, 0);
    }
    if (IV(0x10) == 0 && SCR_StringIDIsEqual_C(id, *(SCR_tt_StringID_*)((char*)m_initVars + 0x34))) {
        SCR_tt_StringID_ d = id;
        ((Message_LIB*)this)->MSGLIB_DebugReception(ObjMe(), d, 2, 1);
        IV(0x10) = 1;
    }
}

void RS2_RTCActivator_libs::MSGLIB_RegisterMe() {
    OBJ* o;
    SCR2CPP_Context ctx(m_scr);
    SCR_tt_StringID_ ids[2];
    SCR_tt_StringID_ tmp = *(SCR_tt_StringID_*)((char*)m_initVars + 0x28);
    if (((Message_LIB*)this)->MSGLIB_IsValidID(tmp)) {
        ids[0] = *(SCR_tt_StringID_*)((char*)m_initVars + 0x28);
        ids[1] = *(SCR_tt_StringID_*)((char*)m_initVars + 0x34);
        o = m_obj;
        OBJ_ListSet_C(o, OBJ_ListGet_C(o) | 0x4000);
        ((Message_LIB*)this)->MSGLIB_CheckMessages(ObjMe(), ids, 2);
    }
}

#pragma dont_inline on
void RS2_RTCActivator_libs::RS2_RTCActivator_Message_StaticInit() {}
long RS2_RTCActivator_libs::RS2_RTCActivator_Message_Init(SCR* scr) { return 0; }
#pragma dont_inline off

void RS2_RTCActivator_libs::Actor_CheckpointExchange(long* data, long mode) {
    SCR2CPP_Context ctx(m_scr);
    if (mode != 0) {
        IV(0xc) = (data[0] & 1) != 0;
        IV(0x10) = (data[1] & 2) != 0;
    } else {
        data[0] = IV(0xc);
        data[1] = IV(0x10) << 1;
    }
}

long RS2_RTCActivator_libs::Actor_CheckpointPersistancy() {
    SCR2CPP_Context ctx(m_scr);
    long rv = IV(0x8);
    return rv;
}

#pragma dont_inline on
void RS2_RTCActivator_libs::RS2_RTCActivator_Checkpoint_StaticInit() {}
long RS2_RTCActivator_libs::RS2_RTCActivator_Checkpoint_Init(SCR* scr) { return 0; }
#pragma dont_inline off

long RS2_RTCActivator_libs::RTCActivator_FirstInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (IV(0x0) == 0) {
        OBJ_ControlApplySet_C(m_obj, 0);
        ((CheckPoint_LIB*)this)->Actor_UpdateDataFromLastCheckpoint(ObjMe());
        if (IV(0x10) == 0) {
            MSGLIB_RegisterMe();
            if (IV(0xc) != 0) AEVT_FinalPosCheck();
        }
    }
    return 0;
}

long RS2_RTCActivator_libs::TRIGGER_RTCActivator_FirstInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_RTCActivator_libs*)self)->RTCActivator_FirstInit(stk);
}

#pragma dont_inline on
void RS2_RTCActivator_libs::RS2_RTCActivator_InitCB_StaticInit() {}
long RS2_RTCActivator_libs::RS2_RTCActivator_InitCB_Init(SCR* scr) { return 0; }
#pragma dont_inline off

long RS2_RTCActivator_libs::RTCActivator_TExec_CamBlendRequest(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    IV(0x58c) = *(long*)&stk;
    *(float*)((char*)m_initVars + 0x590) = *(float*)((char*)&stk + 0x14);
    *(float*)((char*)m_initVars + 0x594) = 0.0f;
    OBJ_ControlApplySet_C((OBJ*)IV(0x598), 1);
    return 0;
}

long RS2_RTCActivator_libs::TRIGGER_RTCActivator_TExec_CamBlendRequest(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_RTCActivator_libs*)self)->RTCActivator_TExec_CamBlendRequest(stk);
}

#pragma dont_inline on
void RS2_RTCActivator_libs::RS2_RTCActivator_Commands_StaticInit() {}
long RS2_RTCActivator_libs::RS2_RTCActivator_Commands_Init(SCR* scr) { return 0; }
#pragma dont_inline off

RS2_RTCActivator_libs::RS2_RTCActivator_libs(SCR* scr) {
    Message_LIB::Init(scr);
    CheckPoint_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

RS2_RTCActivator_libs::~RS2_RTCActivator_libs() {}

void RS2_RTCActivator_libs::StaticInit() {
    RS2_RTCActivator_Proc_StaticInit();
    RS2_RTCActivator_Message_StaticInit();
    RS2_RTCActivator_Checkpoint_StaticInit();
    RS2_RTCActivator_InitCB_StaticInit();
    RS2_RTCActivator_Commands_StaticInit();
}

void RS2_RTCActivator_libs::Init(SCR* scr) {
    m_procInit = RS2_RTCActivator_Proc_Init(scr);
    m_msgInit = RS2_RTCActivator_Message_Init(scr);
    m_chkInit = RS2_RTCActivator_Checkpoint_Init(scr);
    m_cbInit = RS2_RTCActivator_InitCB_Init(scr);
    m_cmdInit = RS2_RTCActivator_Commands_Init(scr);
}
