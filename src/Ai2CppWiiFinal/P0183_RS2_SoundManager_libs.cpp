#include "ai2cpp/interfaces.h"

struct S_SoundRequest { long a; long b; float c; long d; unsigned long e; };   // 0x14 bytes

struct RS2_SoundManager_Vars {
    S_SoundRequest arr[10];    // 0x00
    S_SoundRequest cur;        // 0xC8
    char p1[4];                // 0xDC
    long f_e0;                 // 0xE0 stack index of current request
    long f_e4;                 // 0xE4 playing flag
    char p2[8];                // 0xE8
    long f_f0;                 // 0xF0
    long f_f4;                 // 0xF4 debug state
    long f_f8;                 // 0xF8
};

struct ViD_tt_Stock_ { long w[16]; };
struct TXT_tt_TextEval_ { long a; long b; };
struct SNK;
struct ObjFromPtr : object { ObjFromPtr(void* h) { m_handle = h; } };

void Debug_Assert(SCR* scr, object o, long cond, char* msg);
void DBG_TraceString_C(SCR* scr, long lvl, char* s);
void DBG_TraceInt_C(SCR* scr, long lvl, long v);
void DBG_TraceEOL_C(SCR* scr, long lvl);
void DBG_TraceObj_C(SCR* scr, long lvl, OBJ* o);
void DBG_TraceError_C(SCR* scr, long lvl, char* s);
void DBG_TraceKey_C(SCR* scr, long lvl, long k);
OBJ* OBJ_MDFGet_C(OBJ* o, long a, long b);
long SND_FileRqPlay_C(long s);
void SND_InstanceOwnerSet_C(long id, OBJ* o, long a, long b);
void SND_Play_C(SNK* s, long id, OBJ* o, long v);
void SND_Stop_C(SNK* s, long id, OBJ* o, long v);
void TXT_Construct_C(long a, long b, TXT_tt_TextEval_* e);
long TXT_SoundGet_C(TXT_tt_TextEval_* e);
long SCR_ObjMe_C();
float TIME_GetDT_C();
float MTH_FloatMin_C(float, float);

#define SMV ((RS2_SoundManager_Vars*)m_vars)

class RS2_SoundManager_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    char m_pad14[0xC];   // unknown members up to 0x20
    RS2_SoundManager_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_SoundManager_libs();
    long SoundManager_Debug_GetState();
    void SoundManager_Debug_SetState(long v);
    long SoundManager_Music_IsThereACurrentRequestPlaying();
    void SoundManager_Music_GetCurrentRequestPlaying(S_SoundRequest& r);
    void SoundManager_Music_SetNullStruct(S_SoundRequest& r);
    long SoundManager_Music_IsNullStruct(S_SoundRequest& r);
    void SoundManager_Music_RemoveRequestFromArray(long i);
    long SoundManager_Music_CheckStopConditions();
    void SoundManager_Music_StopCurrentRequest();
    void SoundManager_Music_InitRequestArray();
    long SoundManager_Music_IsInTheStack(S_SoundRequest& r);
    long SoundManager_Music_AddRequest(S_SoundRequest& r);
    long SoundManager_Music_GetMostPrioRequestFromStack();
    long SoundManager_Music_GetNbRequestInStack();
    void SoundManager_Music_RefreshAndClearTimeout();
    void SoundManager_Music_DBG_ShowRequestStack();
    void SoundManager_Music_DBG_ShowCurrentPlay();
    static void SoundManager_Music_StaticInit();
    long SoundManager_Music_Init(SCR* scr);
    long TExec_Sound_Play(ViD_tt_Stock_& stk);
    long TExec_Sound_Stop(ViD_tt_Stock_& stk);
    long TExec_Music_AddRequest(ViD_tt_Stock_& stk);
    long TExec_Music_RemoveCurrentRequest(ViD_tt_Stock_& stk);
    long TExec_Sound_PlayTxg(ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_Sound_Play(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_Sound_Stop(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_Music_AddRequest(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_Music_RemoveCurrentRequest(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_Sound_PlayTxg(void* self, ViD_tt_Stock_& stk);
    static void SoundManager_Callbacks_StaticInit();
    long SoundManager_Callbacks_Init(SCR* scr);
    static void SoundManager_Public_StaticInit();
    long SoundManager_Public_Init(SCR* scr);
};

// ---- Debug_GetState / SetState ----
long RS2_SoundManager_libs::SoundManager_Debug_GetState() {
    SCR2CPP_Context ctx(m_scr);
    return SMV->f_f4;
}

void RS2_SoundManager_libs::SoundManager_Debug_SetState(long v) {
    SCR2CPP_Context ctx(m_scr);
    SMV->f_f4 = v;
}

long RS2_SoundManager_libs::SoundManager_Music_IsThereACurrentRequestPlaying() {
    SCR2CPP_Context ctx(m_scr);
    return SMV->f_e4;
}

void RS2_SoundManager_libs::SoundManager_Music_GetCurrentRequestPlaying(S_SoundRequest& r) {
    SCR2CPP_Context ctx(m_scr);
    r.a = SMV->cur.a;
    r.b = SMV->cur.b;
    r.c = SMV->cur.c;
    r.d = SMV->cur.d;
    r.e = SMV->cur.e;
}

void RS2_SoundManager_libs::SoundManager_Music_SetNullStruct(S_SoundRequest& r) {
    SCR2CPP_Context ctx(m_scr);
    r.a = -1;
    r.b = -1;
    r.c = 0.0f;
    r.d = 0;
    r.e = 0;
}

long RS2_SoundManager_libs::SoundManager_Music_IsNullStruct(S_SoundRequest& r) {
    SCR2CPP_Context ctx(m_scr);
    if (r.b == -1) return 1;
    return 0;
}

void RS2_SoundManager_libs::SoundManager_Music_RemoveRequestFromArray(long i) {
    SCR2CPP_Context ctx(m_scr);
    SoundManager_Music_SetNullStruct(SMV->arr[i]);
}

// NONMATCHING: 96.6% the (e == 0) argument is cntlzw in ours, subic/subfe in the original
long RS2_SoundManager_libs::SoundManager_Music_CheckStopConditions() {
    SCR2CPP_Context ctx(m_scr);
    if (SMV->cur.d != 0) {
        long e = SMV->cur.e;
        Debug_Assert(m_scr, ObjFromPtr(m_obj), e == 0, "# SoundManager_Music_CheckStopConditions # - This request is not well formed, can't be permanent without a Gao ref");
        if (e != 0) {
            OBJ_MDFGet_C((OBJ*)e, 0, 0);
        }
    }
    return 1;
}

void RS2_SoundManager_libs::SoundManager_Music_StopCurrentRequest() {
    SCR2CPP_Context ctx(m_scr);
    SoundManager_Music_SetNullStruct(SMV->cur);
    SoundManager_Music_RemoveRequestFromArray(SMV->f_e0);
}

void RS2_SoundManager_libs::SoundManager_Music_InitRequestArray() {
    SCR2CPP_Context ctx(m_scr);
    S_SoundRequest tmp;
    tmp.e = 0;
    SoundManager_Music_SetNullStruct(tmp);
    for (long i = 0; i < 10; i++) {
        SMV->arr[i].a = tmp.a;
        SMV->arr[i].b = tmp.b;
        SMV->arr[i].c = tmp.c;
        SMV->arr[i].d = tmp.d;
        SMV->arr[i].e = tmp.e;
    }
}

// NONMATCHING: 99.8% compare operands of the e field are swapped in the register allocation
long RS2_SoundManager_libs::SoundManager_Music_IsInTheStack(S_SoundRequest& r) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 10; i++) {
        if (SoundManager_Music_IsNullStruct(SMV->arr[i])) continue;
        if (r.a != SMV->arr[i].a) continue;
        if (r.b != SMV->arr[i].b) continue;
        if (r.d != SMV->arr[i].d) continue;
        if (r.e != SMV->arr[i].e) continue;
        return 1;
    }
    return 0;
}

long RS2_SoundManager_libs::SoundManager_Music_AddRequest(S_SoundRequest& r) {
    SCR2CPP_Context ctx(m_scr);
    Debug_Assert(m_scr, ObjFromPtr(m_obj), SMV->f_f8 == 0, "# SND_MUSIC_MANAGER_AddRequest # A problem occurs during init (no Map Manager object or No SNL found), you can't request Music without checking this conditions");
    if (r.d != 0) {
        if (SoundManager_Music_IsInTheStack(r)) {
            return 0;
        }
    }
    for (long i = 0; i < 10; i++) {
        if (SoundManager_Music_IsNullStruct(SMV->arr[i]) || (!SoundManager_Music_IsNullStruct(SMV->arr[i]) && r.a > SMV->arr[i].a && SMV->arr[i].d == 0)) {
            SMV->arr[i].a = r.a;
            SMV->arr[i].b = r.b;
            SMV->arr[i].c = r.c;
            SMV->arr[i].d = r.d;
            SMV->arr[i].e = r.e;
            SMV->f_f0 = 1;
            return 1;
        }
    }
    DBG_TraceString_C(m_scr, 0, "# SND_MUSIC_MANAGER_AddRequest # Warning this sound request will be ignored because the stack is full of requests with bigger priority\n");
    return 0;
}

// NONMATCHING: 98.8% loop counter / best-value registers swapped (r28/r30)
long RS2_SoundManager_libs::SoundManager_Music_GetMostPrioRequestFromStack() {
    SCR2CPP_Context ctx(m_scr);
    long best = 0;
    long idx = 0;
    long i = 0;
    for (; i < 10; i++) {
        if (!SoundManager_Music_IsNullStruct(SMV->arr[i])) {
            if (best < SMV->arr[i].a) {
                best = SMV->arr[i].a;
                idx = i;
            }
        }
    }
    return idx;
}

// NONMATCHING: 99.5% loop counter / count registers swapped
long RS2_SoundManager_libs::SoundManager_Music_GetNbRequestInStack() {
    SCR2CPP_Context ctx(m_scr);
    long i = 0;
    long n = 0;
    for (; i < 10; i++) {
        if (!SoundManager_Music_IsNullStruct(SMV->arr[i])) n++;
    }
    return n;
}

void RS2_SoundManager_libs::SoundManager_Music_RefreshAndClearTimeout() {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 10; i++) {
        if (!SoundManager_Music_IsNullStruct(SMV->arr[i])) {
            if (SMV->arr[i].d == 0) {
                float m = MTH_FloatMin_C(TIME_GetDT_C(), SMV->arr[i].c);
                SMV->arr[i].c = SMV->arr[i].c - m;
                if (SMV->arr[i].c == 0.0f) {
                    SoundManager_Music_RemoveRequestFromArray(i);
                }
            }
        }
    }
}

void RS2_SoundManager_libs::SoundManager_Music_DBG_ShowRequestStack() {
    SCR2CPP_Context ctx(m_scr);
    DBG_TraceEOL_C(m_scr, 0);
    DBG_TraceEOL_C(m_scr, 0);
    DBG_TraceString_C(m_scr, 0, "=== SND_MUSIC_MANAGER ===");
    DBG_TraceEOL_C(m_scr, 0);
    DBG_TraceString_C(m_scr, 0, "== RequestStack Status ==");
    DBG_TraceEOL_C(m_scr, 0);
    DBG_TraceString_C(m_scr, 0, "----------------------");
    DBG_TraceEOL_C(m_scr, 0);
    for (long i = 0; i < 10; i++) {
        DBG_TraceString_C(m_scr, 0, "| SLOT           | ");
        DBG_TraceInt_C(m_scr, 0, i);
        DBG_TraceEOL_C(m_scr, 0);
        if (SMV->arr[i].b != -1) {
            DBG_TraceString_C(m_scr, 0, "| Music ID       | ");
            DBG_TraceInt_C(m_scr, 0, SMV->arr[i].b);
            DBG_TraceEOL_C(m_scr, 0);
            DBG_TraceString_C(m_scr, 0, "| Prio Request   | ");
            DBG_TraceInt_C(m_scr, 0, SMV->arr[i].a);
            DBG_TraceEOL_C(m_scr, 0);
            DBG_TraceString_C(m_scr, 0, "| Is Persistent  | ");
            DBG_TraceInt_C(m_scr, 0, SMV->arr[i].d);
            DBG_TraceEOL_C(m_scr, 0);
            if (SMV->arr[i].d != 0) {
                DBG_TraceString_C(m_scr, 0, "| Persistent GAO | ");
                DBG_TraceObj_C(m_scr, 0, (OBJ*)SMV->arr[i].e);
                DBG_TraceEOL_C(m_scr, 0);
            }
        }
        DBG_TraceString_C(m_scr, 0, "----------------------");
        DBG_TraceEOL_C(m_scr, 0);
    }
    DBG_TraceString_C(m_scr, 0, "----------------------");
    DBG_TraceEOL_C(m_scr, 0);
}

void RS2_SoundManager_libs::SoundManager_Music_DBG_ShowCurrentPlay() {
    SCR2CPP_Context ctx(m_scr);
    DBG_TraceString_C(m_scr, 0, "=== SND_MUSIC_MANAGER ===");
    DBG_TraceEOL_C(m_scr, 0);
    DBG_TraceString_C(m_scr, 0, "== Current Playing Slot ==");
    DBG_TraceEOL_C(m_scr, 0);
    DBG_TraceString_C(m_scr, 0, "----------------------");
    DBG_TraceEOL_C(m_scr, 0);
    if (SMV->cur.b != -1) {
        DBG_TraceString_C(m_scr, 0, "| Music ID       | ");
        DBG_TraceInt_C(m_scr, 0, SMV->cur.b);
        DBG_TraceEOL_C(m_scr, 0);
        DBG_TraceString_C(m_scr, 0, "| Prio Request   | ");
        DBG_TraceInt_C(m_scr, 0, SMV->cur.a);
        DBG_TraceEOL_C(m_scr, 0);
        DBG_TraceString_C(m_scr, 0, "| Is Persistent  | ");
        DBG_TraceInt_C(m_scr, 0, SMV->cur.d);
        DBG_TraceEOL_C(m_scr, 0);
        if (SMV->cur.d != 0) {
            DBG_TraceString_C(m_scr, 0, "| Persistent GAO | ");
            DBG_TraceObj_C(m_scr, 0, (OBJ*)SMV->cur.e);
            DBG_TraceEOL_C(m_scr, 0);
        }
    }
    DBG_TraceString_C(m_scr, 0, "----------------------");
    DBG_TraceEOL_C(m_scr, 0);
}

long RS2_SoundManager_libs::SoundManager_Music_Init(SCR* scr) { return 0; }

long RS2_SoundManager_libs::TExec_Sound_Play(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    SNK* s = (SNK*)OBJ_MDFGet_C((OBJ*)stk.w[10], 0x16, 0);
    if (s != 0) {
        OBJ* o = (OBJ*)stk.w[11];
        if (o == 0) o = (OBJ*)stk.w[10];
        SND_Play_C(s, stk.w[0], o, 0);
        return 1;
    }
    return 0;
}

long RS2_SoundManager_libs::TExec_Sound_Stop(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    SNK* s = (SNK*)OBJ_MDFGet_C((OBJ*)stk.w[10], 0x16, 0);
    if (s != 0) {
        OBJ* o = (OBJ*)stk.w[11];
        if (o == 0) o = (OBJ*)stk.w[10];
        if (o != 0) {
            SND_Stop_C(s, stk.w[0], o, 0);
        }
        return 1;
    }
    return 0;
}

long RS2_SoundManager_libs::TExec_Music_AddRequest(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (stk.w[0] >= 0) {
        S_SoundRequest r;
        r.e = 0;
        r.a = stk.w[1];
        r.b = stk.w[0];
        r.d = stk.w[2];
        r.c = *(float*)&stk.w[5];
        r.e = SCR_ObjMe_C();
        SoundManager_Music_AddRequest(r);
        return 1;
    }
    return 0;
}

long RS2_SoundManager_libs::TExec_Music_RemoveCurrentRequest(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    SoundManager_Music_StopCurrentRequest();
    return 1;
}

// NONMATCHING: 99.7% register allocation of the TXT locals
long RS2_SoundManager_libs::TExec_Sound_PlayTxg(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    TXT_tt_TextEval_ ev;
    TXT_Construct_C(stk.w[1], stk.w[0], &ev);
    TXT_tt_TextEval_ ev2 = ev;
    long snd = TXT_SoundGet_C(&ev2);
    if (snd != 0) {
        long id = SND_FileRqPlay_C(snd);
        if (id == 0) {
            DBG_TraceError_C(m_scr, 1, "Couldn't play sound with key ");
            DBG_TraceKey_C(m_scr, 1, snd);
            DBG_TraceEOL_C(m_scr, 1);
            return 0;
        }
        if (stk.w[10] != 0) {
            SND_InstanceOwnerSet_C(id, (OBJ*)stk.w[10], 1, 1);
        }
    }
    return 1;
}

long RS2_SoundManager_libs::TRIGGER_TExec_Sound_Play(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_SoundManager_libs*)self)->TExec_Sound_Play(stk);
}
long RS2_SoundManager_libs::TRIGGER_TExec_Sound_Stop(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_SoundManager_libs*)self)->TExec_Sound_Stop(stk);
}
long RS2_SoundManager_libs::TRIGGER_TExec_Music_AddRequest(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_SoundManager_libs*)self)->TExec_Music_AddRequest(stk);
}
long RS2_SoundManager_libs::TRIGGER_TExec_Music_RemoveCurrentRequest(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_SoundManager_libs*)self)->TExec_Music_RemoveCurrentRequest(stk);
}
long RS2_SoundManager_libs::TRIGGER_TExec_Sound_PlayTxg(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_SoundManager_libs*)self)->TExec_Sound_PlayTxg(stk);
}

long RS2_SoundManager_libs::SoundManager_Callbacks_Init(SCR* scr) { return 0; }
long RS2_SoundManager_libs::SoundManager_Public_Init(SCR* scr) { return 0; }

RS2_SoundManager_libs::RS2_SoundManager_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

RS2_SoundManager_libs::~RS2_SoundManager_libs() {}


void RS2_SoundManager_libs::StaticInit() {
    SoundManager_Music_StaticInit();
    SoundManager_Callbacks_StaticInit();
    SoundManager_Public_StaticInit();
}

void RS2_SoundManager_libs::SoundManager_Music_StaticInit() {}
void RS2_SoundManager_libs::SoundManager_Callbacks_StaticInit() {}
void RS2_SoundManager_libs::SoundManager_Public_StaticInit() {}
