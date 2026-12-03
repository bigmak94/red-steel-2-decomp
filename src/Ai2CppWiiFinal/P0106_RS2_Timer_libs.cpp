#include "ai2cpp/interfaces.h"

// Class RS2_Timer_libs (vtable order from `fmatch.py vtable RS2_Timer_libs`).
// Member offsets: m_vars 0x10, m_initVars 0x14 (timer state at +0x5a4.., triggers at +0x20/+0x480,
// message records at +0x560 (S_Message) and +0x5b0 (TimerMsgRec)), m_staticVars 0x18.

struct MDF;
struct SCR_tt_Trigger_;
struct ViD_tt_Stock_ { char pad[0x14]; float f14; };
struct S_Message { SCR_tt_StringID_ id; long arg; };
struct TimerMsgRec { long action; SCR_tt_StringID_ id; };

class RS2_Timer_libs : public SCR2CPP_BaseModel, public virtual Message_LIB, public virtual CheckPoint_LIB {
public:
    void* m_vars;        // 0x10
    void* m_initVars;    // 0x14
    void* m_staticVars;  // 0x18
    char m_pad1C[0x34 - 0x1C];
    RS2_Timer_libs(SCR* scr);
    virtual ~RS2_Timer_libs();
    virtual void Timer_Loop();
    virtual void Timer_Reset();
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_);
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    void Timer_Undisplay();
    void Timer_Display();
    void Timer_Activate();
    void Timer_Deactivate();
    void Timer_Start();
    void Timer_Pause();
    static void Timer_Base_StaticInit();
    long Timer_Base_Init(SCR* scr);
    float Timer_GetTime();
    long TExec_Timer_Reset(ViD_tt_Stock_& stk);
    long TExec_Timer_Activate(ViD_tt_Stock_& stk);
    long TExec_Timer_Deactivate(ViD_tt_Stock_& stk);
    long TExec_Timer_Start(ViD_tt_Stock_& stk);
    long TExec_Timer_Pause(ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_Timer_Reset(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_Timer_Activate(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_Timer_Deactivate(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_Timer_Start(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_Timer_Pause(void* self, ViD_tt_Stock_& stk);
    static void Timer_Callbacks_StaticInit();
    long Timer_Callbacks_Init(SCR* scr);
    static void Timer_Public_StaticInit();
    long Timer_Public_Init(SCR* scr);
    static void Timer_MessageImplementation_StaticInit();
    long Timer_MessageImplementation_Init(SCR* scr);
    static void Timer_Checkpoints_StaticInit();
    long Timer_Checkpoints_Init(SCR* scr);
    long Timer_FirstInit(ViD_tt_Stock_& stk);
    static long TRIGGER_Timer_FirstInit(void* self, ViD_tt_Stock_& stk);
    static void Timer_InitCallback_StaticInit();
    long Timer_InitCallback_Init(SCR* scr);
};

// ---- externs used by this file (defined elsewhere) ----
long SCR_ObjMe_C();
float TIME_GetDT_C();
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
long SCR_IsValidTrigger_C(SCR_tt_Trigger_* t);
void SCR_CallTrigger_C(SCR_tt_Trigger_* t);
long SCR_StringIDIsValid_C(SCR_tt_StringID_& id);
long SCR_StringIDIsEqual_C(SCR_tt_StringID_& a, SCR_tt_StringID_& b);
void OBJ_ControlApplySet_C(OBJ* o, long v);
void OBJ_ControlRenderSet_C(OBJ* o, long v);
MDF* OBJ_MDFGet_C(OBJ* o, long a, long b);
void MDF_ControlApplySet_C(MDF* m, long v);
long MDF_IsApply_C(MDF* m);
long OBJ_IsApply_C(OBJ* o);
long OBJ_IsRender_C(OBJ* o);
long OBJ_ListGet_C(OBJ* o);
void OBJ_ListSet_C(OBJ* o, long v);
void SCR_string2unichar_C(long* buf, char* s, long n);
void SCR_strappend_s_C(long* buf, long pos, char* s);
void SCR_strappend_i_C(long* buf, long pos, long v);
char* SCR_unichar2string_C(long* buf);
void DBG_TraceString_C(SCR* scr, long level, char* msg);

class RS2_Hud_libs {
public:
    void Hud_Timer_NormalSet();
    void Hud_Timer_FadeOut();
    void Hud_Timer_FadeIn();
    void Hud_Timer_WarningSet();
    void Hud_Timer_GameOverSet();
    void Hud_Timer_SetText(char* a, char* b);
    long Hud_IsInitMagmaDone();
};
class RS2_LoadingManager_libs {
public:
    long RS2_LoadingManager_IsLoadingfinished();
};

struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
static inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }

// universe lookups: SCR* at +0x13e84 (hud), +0x13e88 (loading manager)
static inline void* UniHud() { return SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e84)); }
static inline void* UniLoad() { return SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e88)); }

#define IV_L(o) (*(long*)((char*)m_initVars + (o)))
#define IV_F(o) (*(float*)((char*)m_initVars + (o)))
#define IV_P(o) ((char*)m_initVars + (o))
#define MV_L(o) (*(long*)((char*)m_vars + (o)))
#define MV_F(o) (*(float*)((char*)m_vars + (o)))

// ---- Timer_Loop ----
// NONMATCHING: 77% message-loop register order and cror/bne layout of the time compare
void RS2_Timer_libs::Timer_Loop() {
    SCR2CPP_Context ctx(m_scr);
    if (IV_L(0x5a8)) {
        IV_F(0x5a4) += TIME_GetDT_C();
        if (IV_L(0xc)) {
            if (IV_F(0x5a4) >= MV_F(4)) goto END;
            long o = 0;
            IV_L(0x5a8) = o;
            S_Message msg;
            long i = 0;
            IV_L(0x5ac) = 1;
            for (; i < 5; i++, o += 0xe0) {
                if (SCR_IsValidTrigger_C((SCR_tt_Trigger_*)IV_P(0x20 + o))) SCR_CallTrigger_C((SCR_tt_Trigger_*)IV_P(0x20 + o));
            }
            i = 0;
            o = 0;
            for (; i < 5; i++, o += 0xc) {
                if (SCR_StringIDIsValid_C(*(SCR_tt_StringID_*)IV_P(0x560 + o))) {
                    msg.id.id = *(unsigned long*)IV_P(0x560 + o);
                    msg.id.id2 = *(unsigned long*)IV_P(0x564 + o);
                    msg.arg = *(long*)IV_P(0x568 + o);
                    MSGLIB_SendMessage(msg);
                }
            }
        }
    } else {
        if (IV_L(0x5ac)) {
            if (IV_F(0x5a0) >= IV_F(0x59c)) {
                IV_F(0x5a0) += TIME_GetDT_C();
            } else {
                if (SCR_IsValidTrigger_C((SCR_tt_Trigger_*)IV_P(0x480))) SCR_CallTrigger_C((SCR_tt_Trigger_*)IV_P(0x480));
            }
        }
    }
END:
    ;
}

// ---- Timer_Reset ----
void RS2_Timer_libs::Timer_Reset() {
    SCR2CPP_Context ctx(m_scr);
    IV_F(0x5a4) = 0.0f;
    IV_F(0x5a0) = 0.0f;
    IV_L(0x5a8) = 0;
    if (IV_L(0x18)) {
        IV_L(0x18) = 0;
        ((RS2_Hud_libs*)UniHud())->Hud_Timer_NormalSet();
    }
}

// ---- Timer_Undisplay ----
void RS2_Timer_libs::Timer_Undisplay() {
    SCR2CPP_Context ctx(m_scr);
    IV_L(0x1c) = 0;
    ((RS2_Hud_libs*)UniHud())->Hud_Timer_FadeOut();
}

// ---- Timer_Display ----
// NONMATCHING: 99% register choice for the m_initVars/m_vars loads and float temporaries
void RS2_Timer_libs::Timer_Display() {
    SCR2CPP_Context ctx(m_scr);
    if (IV_L(0x10)) {
        long mins, secs;
        if (IV_L(0xc)) {
            if (IV_F(0x5a4) < MV_F(4)) {
                float rem = MV_F(4) - IV_F(0x5a4);
                long t = (long)rem;
                mins = (long)(rem / 60.0f);
                secs = t % 60;
            } else {
                mins = 0;
                secs = 0;
            }
        } else {
            float el = IV_F(0x5a4);
            long t = (long)el;
            mins = (long)(el / 60.0f);
            secs = t % 60;
        }
        long mBuf[3];
        SCR_string2unichar_C(mBuf, "", 1);
        if (mins < 10) SCR_strappend_s_C(mBuf, 3, "0");
        SCR_strappend_i_C(mBuf, 3, mins);
        char* mStr = SCR_unichar2string_C(mBuf);
        long sBuf[3];
        SCR_string2unichar_C(sBuf, "", 1);
        if (secs < 10) SCR_strappend_s_C(sBuf, 3, "0");
        SCR_strappend_i_C(sBuf, 3, secs);
        char* sStr = SCR_unichar2string_C(sBuf);
        ((RS2_Hud_libs*)UniHud())->Hud_Timer_SetText(mStr, sStr);
        if (IV_L(0x1c) == 0) {
            if (((RS2_LoadingManager_libs*)UniLoad())->RS2_LoadingManager_IsLoadingfinished()) {
                if (((RS2_Hud_libs*)UniHud())->Hud_IsInitMagmaDone()) {
                    IV_L(0x1c) = 1;
                    ((RS2_Hud_libs*)UniHud())->Hud_Timer_FadeIn();
                }
            }
        }
        if (IV_L(0x18) == 0) {
            if (MV_F(4) - IV_F(0x5a4) < IV_F(0x14)) {
                IV_L(0x18) = 1;
                ((RS2_Hud_libs*)UniHud())->Hud_Timer_WarningSet();
            }
        }
        if (MV_F(4) < IV_F(0x5a4)) {
            ((RS2_Hud_libs*)UniHud())->Hud_Timer_GameOverSet();
        }
    }
}

// ---- Timer_Activate / Deactivate / Start / Pause ----
void RS2_Timer_libs::Timer_Activate() {
    SCR2CPP_Context ctx(m_scr);
    MV_L(0) = 1;
}
void RS2_Timer_libs::Timer_Deactivate() {
    SCR2CPP_Context ctx(m_scr);
    MV_L(0) = 0;
    if (IV_L(0x1c)) {
        IV_L(0x1c) = 0;
        ((RS2_Hud_libs*)UniHud())->Hud_Timer_FadeOut();
    }
}
void RS2_Timer_libs::Timer_Start() {
    SCR2CPP_Context ctx(m_scr);
    IV_L(0x5a8) = 1;
}
void RS2_Timer_libs::Timer_Pause() {
    SCR2CPP_Context ctx(m_scr);
    IV_L(0x5a8) = 0;
}

// ---- Timer_Base_* ----
void RS2_Timer_libs::Timer_Base_StaticInit() {}
long RS2_Timer_libs::Timer_Base_Init(SCR* scr) { return 0; }

// ---- Timer_GetTime ----
float RS2_Timer_libs::Timer_GetTime() {
    SCR2CPP_Context ctx(m_scr);
    return IV_F(0x5a4);
}

// ---- TExec_* (trigger executors) ----
long RS2_Timer_libs::TExec_Timer_Reset(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    Timer_Reset();
    return 0;
}
long RS2_Timer_libs::TExec_Timer_Activate(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    MV_L(0) = 1;
    return 0;
}
long RS2_Timer_libs::TExec_Timer_Deactivate(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    MV_L(0) = 0;
    IV_F(0x5f0) = stk.f14;
    IV_L(0x5f4) = 1;
    return 0;
}
long RS2_Timer_libs::TExec_Timer_Start(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    IV_L(0x5a8) = 1;
    return 0;
}
long RS2_Timer_libs::TExec_Timer_Pause(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    IV_L(0x5a8) = 0;
    return 0;
}
long RS2_Timer_libs::TRIGGER_TExec_Timer_Reset(void* self, ViD_tt_Stock_& stk) { return ((RS2_Timer_libs*)self)->TExec_Timer_Reset(stk); }
long RS2_Timer_libs::TRIGGER_TExec_Timer_Activate(void* self, ViD_tt_Stock_& stk) { return ((RS2_Timer_libs*)self)->TExec_Timer_Activate(stk); }
long RS2_Timer_libs::TRIGGER_TExec_Timer_Deactivate(void* self, ViD_tt_Stock_& stk) { return ((RS2_Timer_libs*)self)->TExec_Timer_Deactivate(stk); }
long RS2_Timer_libs::TRIGGER_TExec_Timer_Start(void* self, ViD_tt_Stock_& stk) { return ((RS2_Timer_libs*)self)->TExec_Timer_Start(stk); }
long RS2_Timer_libs::TRIGGER_TExec_Timer_Pause(void* self, ViD_tt_Stock_& stk) { return ((RS2_Timer_libs*)self)->TExec_Timer_Pause(stk); }

// ---- empty init helpers ----
void RS2_Timer_libs::Timer_Callbacks_StaticInit() {}
long RS2_Timer_libs::Timer_Callbacks_Init(SCR* scr) { return 0; }
void RS2_Timer_libs::Timer_Public_StaticInit() {}
long RS2_Timer_libs::Timer_Public_Init(SCR* scr) { return 0; }

// ---- MSGLIB_DoAction ----
void RS2_Timer_libs::MSGLIB_DoAction(long action) {
    SCR2CPP_Context ctx(m_scr);
    switch (action) {
    case 19: Timer_Start(); break;
    case 20: Timer_Pause(); break;
    case 23: Timer_Reset(); break;
    case 21: Timer_Activate(); break;
    case 22: Timer_Deactivate(); break;
    case 11: OBJ_ControlApplySet_C(m_obj, 1); OBJ_ControlRenderSet_C(m_obj, 1); break;
    case 12: OBJ_ControlApplySet_C(m_obj, 0); OBJ_ControlRenderSet_C(m_obj, 0); break;
    case 13: { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 0); if (m) MDF_ControlApplySet_C(m, 1); } break;
    case 14: { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 1); if (m) MDF_ControlApplySet_C(m, 1); } break;
    case 15: { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 2); if (m) MDF_ControlApplySet_C(m, 1); } break;
    case 16: { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 0); if (m) MDF_ControlApplySet_C(m, 0); } break;
    case 17: { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 1); if (m) MDF_ControlApplySet_C(m, 0); } break;
    case 18: { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 2); if (m) MDF_ControlApplySet_C(m, 0); } break;
    case 3: OBJ_ControlRenderSet_C(m_obj, 1); break;
    case 4: OBJ_ControlRenderSet_C(m_obj, 0); break;
    case 1: OBJ_ControlApplySet_C(m_obj, 1); break;
    case 2: OBJ_ControlApplySet_C(m_obj, 0); break;
    case 5: { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0); if (m) MDF_ControlApplySet_C(m, 1); } break;
    case 8: { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0); if (m) MDF_ControlApplySet_C(m, 0); } break;
    case 6: { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1); if (m) MDF_ControlApplySet_C(m, 1); } break;
    case 9: { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1); if (m) MDF_ControlApplySet_C(m, 0); } break;
    case 7: { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2); if (m) MDF_ControlApplySet_C(m, 1); } break;
    case 10: { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2); if (m) MDF_ControlApplySet_C(m, 0); } break;
    case 0:
    default:
        DBG_TraceString_C(m_scr, 4, "Message : The given action is unrecognized for this object");
        break;
    }
}

// ---- MSGLIB_ParseMessage ----
// NONMATCHING: 79% branch layout of the set/arg==0 paths (target is 16 bytes shorter)
void RS2_Timer_libs::MSGLIB_ParseMessage(SCR_tt_StringID_ id, long arg) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 5; i++) {
        TimerMsgRec* rec = (TimerMsgRec*)IV_P(0x5b0 + i * 12);
        if (SCR_StringIDIsEqual_C(id, rec->id)) {
            if (((IV_L(0x5ec) >> i) & 1) && arg == 0) {
                SCR_tt_StringID_ idB = id;
                object oB = ObjMe();
                ((Message_LIB*)this)->MSGLIB_DebugReception(oB, idB, rec->action, 0);
            } else {
                SCR_tt_StringID_ idA = id;
                object oA = ObjMe();
                ((Message_LIB*)this)->MSGLIB_DebugReception(oA, idA, rec->action, 1);
            }
            if (!(((IV_L(0x5ec) >> i) & 1) && arg == 0)) {
                IV_L(0x5ec) |= (1 << (i + 5));
                MSGLIB_DoAction(rec->action);
            }
        }
    }
}

// ---- MSGLIB_RegisterMe ----
// NONMATCHING: 73% id list build loop: register allocation and missing pointer-to-array arithmetic
void RS2_Timer_libs::MSGLIB_RegisterMe() {
    SCR2CPP_Context ctx(m_scr);
    SCR_tt_StringID_ ids[5];
    long n = 0;
    for (long i = 0; i < 5; i++) {
        TimerMsgRec* rec = (TimerMsgRec*)IV_P(0x5b0 + i * 12);
        SCR_tt_StringID_ tmp = rec->id;
        if (MSGLIB_IsValidID(tmp)) {
            ids[n].id = rec->id.id;
            ids[n].id2 = rec->id.id2;
            n++;
        }
    }
    if (n) {
        OBJ* o = m_obj;
        OBJ_ListSet_C(o, OBJ_ListGet_C(o) | 0x4000);
        object me = ObjMe();
        MSGLIB_CheckMessages(me, ids, n);
    }
}

// ---- MSGLIB_FlagMessageNotFound ----
void RS2_Timer_libs::MSGLIB_FlagMessageNotFound(SCR_tt_StringID_ id) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 5; i++) {
        TimerMsgRec* rec = (TimerMsgRec*)((char*)m_initVars + 0x5b0 + i * 12);
        if (SCR_StringIDIsEqual_C(id, rec->id)) {
            IV_L(0x5ec) &= ~(1 << (i + 5));
        }
    }
}

// ---- empty init helpers ----
void RS2_Timer_libs::Timer_MessageImplementation_StaticInit() {}
long RS2_Timer_libs::Timer_MessageImplementation_Init(SCR* scr) { return 0; }

// ---- Actor_CheckpointExchange ----
void RS2_Timer_libs::Actor_CheckpointExchange(long* data, long mode) {
    SCR2CPP_Context ctx(m_scr);
    if (mode) {
        OBJ_ControlApplySet_C(m_obj, (data[0] & 0x80000000) != 0);
        OBJ_ControlRenderSet_C(m_obj, (data[0] & 0x40000000) != 0);
        { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 0); if (m) MDF_ControlApplySet_C(m, (data[0] & 0x20000000) != 0); }
        { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 1); if (m) MDF_ControlApplySet_C(m, (data[0] & 0x10000000) != 0); }
        { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 2); if (m) MDF_ControlApplySet_C(m, (data[0] & 0x08000000) != 0); }
        { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0); if (m) MDF_ControlApplySet_C(m, (data[0] & 0x04000000) != 0); }
        { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1); if (m) MDF_ControlApplySet_C(m, (data[0] & 0x02000000) != 0); }
        { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2); if (m) MDF_ControlApplySet_C(m, (data[0] & 0x01000000) != 0); }
        MV_L(0) = ((unsigned long)data[0] >> 23) & 1;
        IV_L(0x5a8) = ((unsigned long)data[0] >> 22) & 1;
        IV_L(0x5ec) = data[0] & 0x1f;
        IV_F(0x5a4) = (float)(long)((unsigned long)data[1] >> 16);
        MV_F(4) = (float)(long)((unsigned long)data[1] & 0xffff);
    } else {
        if (OBJ_IsApply_C(m_obj)) data[0] |= 0x80000000;
        if (OBJ_IsRender_C(m_obj)) data[0] |= 0x40000000;
        { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 0); if (m && MDF_IsApply_C(m)) data[0] |= 0x20000000; }
        { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 1); if (m && MDF_IsApply_C(m)) data[0] |= 0x10000000; }
        { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 2); if (m && MDF_IsApply_C(m)) data[0] |= 0x08000000; }
        { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0); if (m && MDF_IsApply_C(m)) data[0] |= 0x04000000; }
        { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1); if (m && MDF_IsApply_C(m)) data[0] |= 0x02000000; }
        { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2); if (m && MDF_IsApply_C(m)) data[0] |= 0x01000000; }
        data[0] |= ((unsigned long)MV_L(0) & 1) << 23;
        data[0] |= (IV_L(0x5a8) & 1) << 22;
        IV_L(0x5ec) |= IV_L(0x5ec) >> 5;
        data[0] |= IV_L(0x5ec) & 0x1f;
        data[1] |= ((long)IV_F(0x5a4) & 0xffff) << 16;
        data[1] |= ((long)MV_F(4)) & 0xffff;
    }
}

// ---- Actor_CheckpointPersistancy ----
long RS2_Timer_libs::Actor_CheckpointPersistancy() {
    SCR2CPP_Context ctx(m_scr);
    return IV_L(0x8);
}

// ---- empty init helpers ----
void RS2_Timer_libs::Timer_Checkpoints_StaticInit() {}
long RS2_Timer_libs::Timer_Checkpoints_Init(SCR* scr) { return 0; }

// ---- Timer_FirstInit ----
long RS2_Timer_libs::Timer_FirstInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    ((CheckPoint_LIB*)this)->Actor_UpdateDataFromLastCheckpoint(ObjMe());
    MSGLIB_RegisterMe();
    return 0;
}
long RS2_Timer_libs::TRIGGER_Timer_FirstInit(void* self, ViD_tt_Stock_& stk) { return ((RS2_Timer_libs*)self)->Timer_FirstInit(stk); }

// ---- empty init helpers ----
void RS2_Timer_libs::Timer_InitCallback_StaticInit() {}
long RS2_Timer_libs::Timer_InitCallback_Init(SCR* scr) { return 0; }
