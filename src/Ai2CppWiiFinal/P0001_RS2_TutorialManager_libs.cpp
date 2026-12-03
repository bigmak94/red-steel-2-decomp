#include "ai2cpp/scr2cpp.h"
object lbl_1_bss_8;  // constructed by this unit's static initializer (fn_1_263C)

void Global_UnPause(SCR* scr, object o, long a, long b);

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
    void RS2_TutorialManager_SetDummyToParry(object o);
    void RS2_TutorialManager_ResetDummyToParry(object o);
    void RS2_TutorialManager_UpdateDummyToParry();
    long RS2_TutorialManager_FirstInit(ViD_tt_Stock_& stk);
    static long TRIGGER_RS2_TutorialManager_FirstInit(void* self, ViD_tt_Stock_& stk);
    static void RS2_TutorialManager_Functions_StaticInit();
    long RS2_TutorialManager_TutorialRegister(unsigned long id);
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

void RS2_TutorialManager_libs::RS2_TutorialManager_Tests_StaticInit() {}

long RS2_TutorialManager_libs::RS2_TutorialManager_Tests_Init(SCR* scr) {
    return 0;
}

// NONMATCHING: 99.7% stack frame size differs (target 0x20, ours 0x30)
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

long RS2_TutorialManager_libs::RS2_TutorialManager_IsDummyTutorialStarted() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0xa8);
}

// NONMATCHING: 68% return convention (target returns object via hidden pointer)
object RS2_TutorialManager_libs::RS2_TutorialManager_GetDummyToParry() {
    SCR2CPP_Context ctx(m_scr);
    object o;
    o.m_handle = *(void**)((char*)m_initVars + 0xbc);
    return o;
}

long RS2_TutorialManager_libs::RS2_TutorialManager_Functions_Init(SCR* scr) {
    return 0;
}

// NONMATCHING: 0% not yet attempted
void RS2_TutorialManager_libs::RS2_TutorialManager_Init() {}
// NONMATCHING: 0% not attempted (stub)
void RS2_TutorialManager_libs::RS2_TutorialManager_SetTimedPause(float a, float b) {}
// NONMATCHING: 0% not attempted (stub)
void RS2_TutorialManager_libs::RS2_TutorialManager_StartTeleportToTrainingYard(object o, long l) {}
// NONMATCHING: 0% not attempted (stub)
void RS2_TutorialManager_libs::RS2_TutorialManager_RemoveHiddenMoveFromTutorialsParents() {}
// NONMATCHING: 0% not attempted (stub)
long RS2_TutorialManager_libs::RS2_TutorialManager_IsTeleportToTrainingYardInProgress() { return 0; }
// NONMATCHING: 0% not attempted (stub)
long RS2_TutorialManager_libs::RS2_TutorialManager_IsDummyToParry(object o) { return 0; }
// NONMATCHING: 0% not attempted (stub)
void RS2_TutorialManager_libs::RS2_TutorialManager_SetDummyToParry(object o) {}
// NONMATCHING: 0% not attempted (stub)
void RS2_TutorialManager_libs::RS2_TutorialManager_ResetDummyToParry(object o) {}
// NONMATCHING: 0% not attempted (stub)
void RS2_TutorialManager_libs::RS2_TutorialManager_UpdateDummyToParry() {}
// NONMATCHING: 5% not yet attempted
long RS2_TutorialManager_libs::RS2_TutorialManager_FirstInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    RS2_TutorialManager_Init();
    return 0;
}
long RS2_TutorialManager_libs::TRIGGER_RS2_TutorialManager_FirstInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_TutorialManager_libs*)self)->RS2_TutorialManager_FirstInit(stk);
}
// NONMATCHING: 0% not attempted (stub)
void RS2_TutorialManager_libs::RS2_TutorialManager_Functions_StaticInit() {}
// NONMATCHING: 0% not attempted (stub)
long RS2_TutorialManager_libs::RS2_TutorialManager_TutorialRegister(unsigned long id) { return 0; }
// NONMATCHING: 0% not attempted (stub)
void RS2_TutorialManager_libs::RS2_TutorialManager_TutorialUnRegister(unsigned long id) {}
// NONMATCHING: 0% not attempted (stub)
object RS2_TutorialManager_libs::RS2_TutorialManager_GetTutorialByID(long id) { return object(); }
// NONMATCHING: 0% not attempted (stub)
object RS2_TutorialManager_libs::RS2_TutorialManager_GetCurrentTutorial() { return object(); }
// NONMATCHING: 0% not attempted (stub)
long RS2_TutorialManager_libs::RS2_TutorialManager_IsAllFatherCompleted(object o) { return 0; }
// NONMATCHING: 0% not attempted (stub)
void RS2_TutorialManager_libs::RS2_TutorialManager_Tutorial_SetUnlock(long id) {}
// NONMATCHING: 0% not attempted (stub)
void RS2_TutorialManager_libs::RS2_TutorialManager_Tutorial_Reset(long id) {}
// NONMATCHING: 0% not attempted (stub)
void RS2_TutorialManager_libs::RS2_TutorialManager_NotifyPlayerAction(long id) {}
// NONMATCHING: 0% not attempted (stub)
void RS2_TutorialManager_libs::RS2_TutorialManager_NotifyGoodHit() {}
// NONMATCHING: 0% not attempted (stub)
void RS2_TutorialManager_libs::RS2_TutorialManager_NotifyWrongHit() {}
