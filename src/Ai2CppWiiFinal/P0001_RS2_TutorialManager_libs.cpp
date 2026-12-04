#include "ai2cpp/scr2cpp.h"
object lbl_1_bss_8;  // constructed by this unit's static initializer (fn_1_263C)
unsigned long lbl_1_bss_C;

void Global_UnPause(SCR* scr, object o, long a, long b);
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
SCR* OBJ_MDFGet_C(OBJ* o, long a, long b);
OBJ* SCR_ObjByKeyGet_C(unsigned long key);
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
void MTH_VecNormalize_C(MTH_tt_Vector3* a, MTH_tt_Vector3* r);
float MTH_VecAngle_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c);
SCR* OBJ_GetModifier(SCR* scr, object a, object b, unsigned long c);
void DBG_TraceString_C(SCR* scr, long a, char* s);
void DBG_TraceEOL_C(SCR* scr, long a);
struct TXT_tt_TextEval_ { long a; long b; };
void TXT_GetByRank_C(long a, long b, TXT_tt_TextEval_* t);
unsigned short* TXT_cwstr_C(TXT_tt_TextEval_* t);

class RS2_Hud_libs {
public:
    void Hud_TutorialText_SplashScreen_Open(long, unsigned short*, unsigned short*);
    void Hud_SetWarningBack(long, long);
};
class RS2_Tutorial_Dummy_libs {
public:
    long DummyTuto_GetCurrentStanceType();
};
// vptr at +4 (only the slot offsets matter)
class RS2_Tutorial_libs : public SCR2CPP_BaseModel {
public:
    virtual ~RS2_Tutorial_libs();                                 // 0x1c
    virtual void RS2_Tutorial_Functions_Init();                   // 0x20
    virtual void RS2_Tutorial_CompleteAfterPotentialSplashScreen(); // 0x24
    virtual void RS2_Tutorial_ResetTutorial();                    // 0x28
    virtual void RS2_Tutorial_DestroyTrainingDummy();
    virtual long RS2_Tutorial_GetSlash();
    virtual void RS2_Tutorial_SetSlash(long);
    virtual void RS2_Tutorial_BanSlashTimer();
    virtual void RS2_Tutorial_SetBanSlashTimer(long);
    virtual long RS2_Tutorial_IsPlayerInZDE();
    virtual long RS2_Tutorial_IsModelInCamZDE();
    virtual void RS2_Tutorial_HudDisplayOff();
    virtual void RS2_Tutorial_CleanTextOnHUD();
    virtual void RS2_Tutorial_HudDisplay(unsigned long, long, float, float);
    virtual void RS2_Tutorial_GiveReward(long, long);
    virtual long RS2_Tutorial_InitDummy();
    virtual void RS2_Tutorial_Start();
    virtual void RS2_Tutorial_Play();
    virtual void RS2_Tutorial_Stop();
    virtual void RS2_Tutorial_NotifyGoodHit();                    // 0x68
    virtual void RS2_Tutorial_NotifyWrongHit();                   // 0x6c
    long RS2_Tutorial_GetState();
    long RS2_Tutorial_GetID();
    long RS2_Tutorial_NeedsDummy();
    void RS2_Tutorial_SetState(long s);
    long RS2_Tutorial_GetFather(long i);
    void RS2_Tutorial_SetFather(long i, long id);
    void RS2_Tutorial_NotifyPlayerAction(long a);
};

struct ObjFromHandle : object { ObjFromHandle(void* h) { m_handle = h; } };

class RS2_TutorialManager_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;        // 0x8
    void* m_initVars;    // 0xC
    void* m_staticVars;  // 0x10
    char pad_14[0x18];   // 0x14..0x2C

    RS2_TutorialManager_libs(SCR* scr);
    ~RS2_TutorialManager_libs();
    static void RS2_TutorialManager_Tests_StaticInit();
    long RS2_TutorialManager_Tests_Init(SCR* scr);
    void RS2_TutorialManager_SetUnPause();
    long RS2_TutorialManager_IsPaused();
    long RS2_TutorialManager_IsDummyTutorialStarted();
    object RS2_TutorialManager_GetDummyToParry();
    long RS2_TutorialManager_Functions_Init(SCR* scr);
    void Init(SCR* scr);  // defined in another packet
    void RS2_TutorialManager_Init();
    void RS2_TutorialManager_SetTimedPause(float a, float b);
    void RS2_TutorialManager_StartTeleportToTrainingYard(object o, long l);
    void RS2_TutorialManager_RemoveHiddenMoveFromTutorialsParents();
    long RS2_TutorialManager_IsTeleportToTrainingYardInProgress();
    long RS2_TutorialManager_IsDummyToParry(object o);
    long RS2_TutorialManager_SetDummyToParry(object o);
    void RS2_TutorialManager_ResetDummyToParry(object o);
    void RS2_TutorialManager_UpdateDummyToParry();
    long RS2_TutorialManager_FirstInit(ViD_tt_Stock_& stk);
    static long TRIGGER_RS2_TutorialManager_FirstInit(void* self, ViD_tt_Stock_& stk);
    static void RS2_TutorialManager_Functions_StaticInit();
    void RS2_TutorialManager_TutorialRegister(unsigned long id);
    void RS2_TutorialManager_TutorialUnRegister(unsigned long id);
    object RS2_TutorialManager_GetTutorialByID(long id);
    object RS2_TutorialManager_GetCurrentTutorial();
    long RS2_TutorialManager_IsAllFatherCompleted(object o);
    void RS2_TutorialManager_Tutorial_SetUnlock(long id);
    void RS2_TutorialManager_Tutorial_Reset(long id);
    void RS2_TutorialManager_NotifyPlayerAction(long id);
    void RS2_TutorialManager_NotifyGoodHit();
    void RS2_TutorialManager_NotifyWrongHit();
};

#define TM_IV(T, off) (*(T*)((char*)m_initVars + (off)))
#define TM_KEY(off) (*(unsigned long*)((char*)m_initVars + (off) + 0x10))
#define TM_TUT(o) ((RS2_Tutorial_libs*)SCR_go_GetNativeObject(OBJ_MDFGet_C((OBJ*)(o), 0, 0)))
#define TM_HUD() ((RS2_Hud_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))

inline TXT_tt_TextEval_ TxtByRank(long a, long b) { TXT_tt_TextEval_ r; TXT_GetByRank_C(a, b, &r); return r; }
inline unsigned short* TxtGet(long a, long b) { TXT_tt_TextEval_ t = TxtByRank(a, b); return TXT_cwstr_C(&t); }
inline vector PosOf(OBJ* o) { vector r; OBJ_PosGet_C(o, &r); return r; }
inline vector SightOf(OBJ* o) { vector r; OBJ_SightGet_C(o, &r); return r; }
inline vector Normed(const vector& a) { vector r; MTH_VecNormalize_C((MTH_tt_Vector3*)&a, &r); return r; }
inline __attribute__((always_inline)) vector VSub(const vector& a, const vector& b) { return vector(a.x - b.x, a.y - b.y, a.z - b.z); }
inline float AngleOf(vector& a, const vector& b, const vector& c) { return MTH_VecAngle_C(&a, (MTH_tt_Vector3*)&b, (MTH_tt_Vector3*)&c); }

void RS2_TutorialManager_libs::RS2_TutorialManager_Tests_StaticInit() {}

long RS2_TutorialManager_libs::RS2_TutorialManager_Tests_Init(SCR* scr) {
    return 0;
}

void RS2_TutorialManager_libs::RS2_TutorialManager_Init() {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 30; i++) {
        TM_KEY(i * 4) = 0;
    }
    TM_IV(float, 0x9c) = TM_IV(float, 0xa0);
}

void RS2_TutorialManager_libs::RS2_TutorialManager_SetTimedPause(float a, float b) {
    SCR2CPP_Context ctx(m_scr);
    TM_IV(long, 0x0) = 1;
    TM_IV(float, 0x8) = b;
    TM_IV(float, 0xc) = a;
}

void RS2_TutorialManager_libs::RS2_TutorialManager_SetUnPause() {
    SCR2CPP_Context ctx(m_scr);
    Global_UnPause(m_scr, *(object*)&m_obj, 0, 1);
}

long RS2_TutorialManager_libs::RS2_TutorialManager_IsPaused() {
    SCR2CPP_Context ctx(m_scr);
    long r = 1;
    long* t = (long*)m_initVars;
    if (t[0] == 0 && t[1] == 0) {
        r = 0;
    }
    return r;
}

void RS2_TutorialManager_libs::RS2_TutorialManager_StartTeleportToTrainingYard(object o, long l) {
    SCR2CPP_Context ctx(m_scr);
    TM_IV(void*, 0xb0) = o.m_handle;
    TM_IV(long, 0xb4) = l;
    TM_HUD()->Hud_TutorialText_SplashScreen_Open(0, TxtGet(0x95303202, 0), TxtGet(0x95303202, 1));
    OBJ* t;
    for (long i = 0; i < 30; i++) {
        t = SCR_ObjByKeyGet_C(TM_KEY(i * 4));
        if (t && TM_KEY(i * 4)) {
            if (TM_TUT(t)->RS2_Tutorial_NeedsDummy() && TM_TUT(t)->RS2_Tutorial_GetID() != 12) {
                if (TM_TUT(t)->RS2_Tutorial_GetState() == 2) {
                    TM_TUT(t)->RS2_Tutorial_SetState(1);
                }
                for (long j = 0; j < 5; j++) {
                    if (TM_TUT(t)->RS2_Tutorial_GetFather(j) == 0) {
                        TM_TUT(t)->RS2_Tutorial_SetFather(j, 12);
                        break;
                    }
                }
            }
        }
    }
    TM_IV(long, 0xac) = 1;
}

void RS2_TutorialManager_libs::RS2_TutorialManager_RemoveHiddenMoveFromTutorialsParents() {
    SCR2CPP_Context ctx(m_scr);
    OBJ* t;
    for (long i = 0; i < 30; i++) {
        t = SCR_ObjByKeyGet_C(TM_KEY(i * 4));
        if (t && TM_KEY(i * 4)) {
            if (TM_TUT(t)->RS2_Tutorial_NeedsDummy() && TM_TUT(t)->RS2_Tutorial_GetID() != 12) {
                for (long j = 0; j < 5; j++) {
                    if (TM_TUT(t)->RS2_Tutorial_GetFather(j) == 12) {
                        TM_TUT(t)->RS2_Tutorial_SetFather(j, 0);
                        break;
                    }
                }
            }
        }
    }
}

long RS2_TutorialManager_libs::RS2_TutorialManager_IsTeleportToTrainingYardInProgress() {
    SCR2CPP_Context ctx(m_scr);
    return TM_IV(long, 0xac) != 0;
}

long RS2_TutorialManager_libs::RS2_TutorialManager_IsDummyTutorialStarted() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0xa8);
}

object RS2_TutorialManager_libs::RS2_TutorialManager_GetDummyToParry() {
    SCR2CPP_Context ctx(m_scr);
    return *(object*)((char*)m_initVars + 0xbc);
}

long RS2_TutorialManager_libs::RS2_TutorialManager_IsDummyToParry(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (TM_IV(void*, 0xbc) == o.m_handle) {
        return 1;
    }
    return 0;
}

long RS2_TutorialManager_libs::RS2_TutorialManager_SetDummyToParry(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (TM_IV(void*, 0xbc) == 0) {
        TM_IV(void*, 0xbc) = o.m_handle;
    }
    if (RS2_TutorialManager_IsDummyToParry(o)) {
        return 1;
    }
    return 0;
}

void RS2_TutorialManager_libs::RS2_TutorialManager_ResetDummyToParry(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (TM_IV(void*, 0xbc) == o.m_handle) {
        TM_IV(long, 0xbc) = 0;
        TM_IV(long, 0xc0) = 0;
        TM_HUD()->Hud_SetWarningBack(TM_IV(long, 0xc0), 0x79);
    }
}

void RS2_TutorialManager_libs::RS2_TutorialManager_UpdateDummyToParry() {
    SCR2CPP_Context ctx(m_scr);
    if (TM_IV(OBJ*, 0xbc) != 0) {
        vector dir = Normed(VSub(PosOf((OBJ*)lbl_1_bss_8.m_handle), PosOf(TM_IV(OBJ*, 0xbc))));
        if (AngleOf(dir, SightOf((OBJ*)lbl_1_bss_8.m_handle), vector(0.0f, 0.0f, 1.0f)) > 0.0f) {
            TM_IV(long, 0xc0) = 2;
        } else {
            TM_IV(long, 0xc0) = 1;
        }
        SCR* mod = OBJ_GetModifier(m_scr, *(object*)&m_obj, *(object*)((char*)m_initVars + 0xbc), lbl_1_bss_C);
        if (mod && ((RS2_Tutorial_Dummy_libs*)SCR_go_GetNativeObject(mod))->DummyTuto_GetCurrentStanceType() == 4) {
            if (TM_IV(long, 0xc0) == 1) {
                TM_IV(long, 0xc0) = 3;
            } else {
                TM_IV(long, 0xc0) = 4;
            }
        }
        TM_HUD()->Hud_SetWarningBack(TM_IV(long, 0xc0), 0x79);
    }
}

long RS2_TutorialManager_libs::RS2_TutorialManager_FirstInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    RS2_TutorialManager_Init();
    return 0;
}
long RS2_TutorialManager_libs::TRIGGER_RS2_TutorialManager_FirstInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_TutorialManager_libs*)self)->RS2_TutorialManager_FirstInit(stk);
}

void RS2_TutorialManager_libs::RS2_TutorialManager_Functions_StaticInit() {
    lbl_1_bss_C = 0x7e305fea;
    lbl_1_bss_8.m_handle = LOA_pt_KeySearchRealAddress(0x0830030c, 0);
}

long RS2_TutorialManager_libs::RS2_TutorialManager_Functions_Init(SCR* scr) {
    return 0;
}

void RS2_TutorialManager_libs::RS2_TutorialManager_TutorialRegister(unsigned long id) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 30; i++) {
        if (TM_KEY(i * 4) == 0) {
            TM_KEY(i * 4) = id;
            return;
        }
    }
}

void RS2_TutorialManager_libs::RS2_TutorialManager_TutorialUnRegister(unsigned long id) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 30; i++) {
        if (id == TM_KEY(i * 4)) {
            TM_KEY(i * 4) = 0;
        }
    }
}

object RS2_TutorialManager_libs::RS2_TutorialManager_GetTutorialByID(long id) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 30; i++) {
        OBJ* t = SCR_ObjByKeyGet_C(TM_KEY(i * 4));
        if (t && TM_KEY(i * 4)) {
            if (id == TM_TUT(t)->RS2_Tutorial_GetID()) {
                return ObjFromHandle(t);
            }
        }
    }
    return ObjFromHandle(0);
}

object RS2_TutorialManager_libs::RS2_TutorialManager_GetCurrentTutorial() {
    SCR2CPP_Context ctx(m_scr);
    return RS2_TutorialManager_GetTutorialByID(TM_IV(long, 0x98));
}

long RS2_TutorialManager_libs::RS2_TutorialManager_IsAllFatherCompleted(object o) {
    SCR2CPP_Context ctx(m_scr);
    long i;
    long done = 0;
    long total = 5;
    if (o.m_handle) {
        for (i = 0; i < 5; i++) {
            object f = RS2_TutorialManager_GetTutorialByID(TM_TUT(o.m_handle)->RS2_Tutorial_GetFather(i));
            void* h = f.m_handle;
            if (*(void* volatile*)&f.m_handle) {
                if (TM_TUT(h)->RS2_Tutorial_GetState() == 5) {
                    done++;
                }
            } else {
                total--;
            }
        }
    }
    if (done >= total) {
        return 1;
    }
    return 0;
}

void RS2_TutorialManager_libs::RS2_TutorialManager_Tutorial_SetUnlock(long id) {
    SCR2CPP_Context ctx(m_scr);
    object t = RS2_TutorialManager_GetTutorialByID(id);
    if (t.m_handle) {
        if (TM_TUT(t.m_handle)->RS2_Tutorial_GetState() <= 1) {
            TM_TUT(t.m_handle)->RS2_Tutorial_SetState(2);
        }
    } else {
        DBG_TraceString_C(m_scr, 0, "TuTo Error : Trying to unlock a tutorial by an invalid ID");
        DBG_TraceEOL_C(m_scr, 0);
    }
}

void RS2_TutorialManager_libs::RS2_TutorialManager_Tutorial_Reset(long id) {
    SCR2CPP_Context ctx(m_scr);
    object t = RS2_TutorialManager_GetTutorialByID(id);
    TM_TUT(t.m_handle)->RS2_Tutorial_ResetTutorial();
}

void RS2_TutorialManager_libs::RS2_TutorialManager_NotifyPlayerAction(long id) {
    SCR2CPP_Context ctx(m_scr);
    object t = RS2_TutorialManager_GetCurrentTutorial();
    if (t.m_handle) {
        TM_TUT(t.m_handle)->RS2_Tutorial_NotifyPlayerAction(id);
    }
}

void RS2_TutorialManager_libs::RS2_TutorialManager_NotifyGoodHit() {
    SCR2CPP_Context ctx(m_scr);
    object t = RS2_TutorialManager_GetCurrentTutorial();
    if (t.m_handle) {
        TM_TUT(t.m_handle)->RS2_Tutorial_NotifyGoodHit();
    }
}

void RS2_TutorialManager_libs::RS2_TutorialManager_NotifyWrongHit() {
    SCR2CPP_Context ctx(m_scr);
    object t = RS2_TutorialManager_GetCurrentTutorial();
    if (t.m_handle) {
        TM_TUT(t.m_handle)->RS2_Tutorial_NotifyWrongHit();
    }
}

// keeps the out-of-line vector::operator- emitted like the original unit
vector TM_KeepVectorMinus(const vector& a, const vector& b) { return a - b; }
