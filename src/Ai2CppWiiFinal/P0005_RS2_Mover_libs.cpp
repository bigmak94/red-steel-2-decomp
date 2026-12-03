#include "ai2cpp/scr2cpp.h"

struct ViD_tt_Stock_;
struct MDF;
struct ACT;
struct SCR_tt_StringID_ {
    long v;
};

long MDF_ControlApplySet_C(MDF* mdf, long v);
long ACT_CurSet_C(ACT* act, long a, long b);
float ACT_CurPlaySpeedGet_C(ACT* act);
long ACT_CurPlaySpeedSet_C(ACT* act, float f);

// Script variable block pointed to by this->m_vars (0x10 in the libs object).
struct RS2_Mover_vars {
    char pad0[0xe4];
    long e4;                  // 0xe4
    char pad1[0x21c - 0xe8];
    long keys[16];            // 0x21c
    char pad2[0x368 - 0x25c];
    void* act;                // 0x368
    char pad3[0x3a0 - 0x36c];
    long a0;                  // 0x3a0
    long a4;                  // 0x3a4
    long a8;                  // 0x3a8
    char pad4[0x3b0 - 0x3ac];
    long b0;                  // 0x3b0
    char pad5[0x3bc - 0x3b4];
    long bc;                  // 0x3bc
    long c0;                  // 0x3c0
    char pad6[0x3c8 - 0x3c4];
    float speed;              // 0x3c8
};

class RS2_Mover_libs : public SCR2CPP_BaseModel {
public:
    void* m_pad8;
    void* m_pad12;
    void* m_vars;        // 0x10
    void* m_initVars;    // 0x14
    void* m_staticVars;  // 0x18

    RS2_Mover_libs(SCR* scr);
    ~RS2_Mover_libs();
    static void StaticInit();
    void Init(SCR* scr);

    long TExec_Mover_PlayNormal(ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_Mover_PlayNormal(void* self, ViD_tt_Stock_& stk);
    long TExec_Mover_TeleportTo(ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_Mover_TeleportTo(void* self, ViD_tt_Stock_& stk);
    long TExec_Mover_SwitchDirection(ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_Mover_SwitchDirection(void* self, ViD_tt_Stock_& stk);
    long TExec_Mover_GoToThroughtBlock(ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_Mover_GoToThroughtBlock(void* self, ViD_tt_Stock_& stk);
    long TExec_Mover_GoNextBlockNormal(ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_Mover_GoNextBlockNormal(void* self, ViD_tt_Stock_& stk);
    void Mover_GoToNextBlockNormal();
    void Mover_GoToNextBlockReverse();
    long TExec_Mover_PlayFromStart(ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_Mover_PlayFromStart(void* self, ViD_tt_Stock_& stk);
    long TExec_Mover_GoNextBlockReverse(ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_Mover_GoNextBlockReverse(void* self, ViD_tt_Stock_& stk);
    long TExec_Mover_UnlockKey(ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_Mover_UnlockKey(void* self, ViD_tt_Stock_& stk);
    long TExec_Mover_LockKey(ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_Mover_LockKey(void* self, ViD_tt_Stock_& stk);
    long TExec_Mover_PlayAnim(ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_Mover_PlayAnim(void* self, ViD_tt_Stock_& stk);
    long TExec_Mover_PauseAnim(ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_Mover_PauseAnim(void* self, ViD_tt_Stock_& stk);
    long TExec_Mover_StopAnim(ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_Mover_StopAnim(void* self, ViD_tt_Stock_& stk);
    long TExec_Mover_Activate(ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_Mover_Activate(void* self, ViD_tt_Stock_& stk);
    long TExec_Mover_DeactivateOnPlace(ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_Mover_DeactivateOnPlace(void* self, ViD_tt_Stock_& stk);
    long TExec_Mover_PlayReverse(ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_Mover_PlayReverse(void* self, ViD_tt_Stock_& stk);
    long CB_Mover_Sfx(ViD_tt_Stock_& stk);
    static long TRIGGER_CB_Mover_Sfx(void* self, ViD_tt_Stock_& stk);
    long Mover_FirstInit(ViD_tt_Stock_& stk);
    static long TRIGGER_Mover_FirstInit(void* self, ViD_tt_Stock_& stk);

    long MSGLIB_DoAction(long a);
    long MSGLIB_ParseMessage(SCR_tt_StringID_ id, long a);
    void MSGLIB_RegisterMe();
    void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_ id);
    long Actor_CheckpointExchange(long* p, long v);
    long Actor_CheckpointPersistancy();

    static void Mover_Callbacks_StaticInit();
    long Mover_Callbacks_Init(SCR* scr);
    static void Mover_MessageImplementation_StaticInit();
    long Mover_MessageImplementation_Init(SCR* scr);
    static void Mover_Checkpoints_StaticInit();
    long Mover_Checkpoints_Init(SCR* scr);
    static void Mover_InitCallback_StaticInit();
    long Mover_InitCallback_Init(SCR* scr);

    void Mover_PlayNormal();
    void Mover_PlayReverse();
    void Mover_TeleportTo(long a, long b);
    void Mover_GoTo(long a);
    void Mover_CountKey();
    void Mover_Reset();
    static void Mover_Public_StaticInit();
    static void Mover_Base_StaticInit();
};

long RS2_Mover_libs::TExec_Mover_PlayNormal(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    Mover_PlayNormal();
    return 0;
}

long RS2_Mover_libs::TRIGGER_TExec_Mover_PlayNormal(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_libs*)self)->TExec_Mover_PlayNormal(stk);
}

long RS2_Mover_libs::TExec_Mover_TeleportTo(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    Mover_TeleportTo(*(long*)&stk, *((long*)&stk + 1));
    return 0;
}

long RS2_Mover_libs::TRIGGER_TExec_Mover_TeleportTo(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_libs*)self)->TExec_Mover_TeleportTo(stk);
}

// NONMATCHING: 10% not attempted (placeholder body)
long RS2_Mover_libs::CB_Mover_Sfx(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

long RS2_Mover_libs::TRIGGER_CB_Mover_Sfx(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_libs*)self)->CB_Mover_Sfx(stk);
}

long RS2_Mover_libs::TExec_Mover_SwitchDirection(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (((RS2_Mover_vars*)m_vars)->a8 == 2) {
        if (((RS2_Mover_vars*)m_vars)->b0 == 0) {
            Mover_PlayReverse();
        } else {
            Mover_PlayNormal();
        }
    } else {
        if (((RS2_Mover_vars*)m_vars)->b0 == 0) {
            ((RS2_Mover_vars*)m_vars)->b0 = 1;
        } else {
            ((RS2_Mover_vars*)m_vars)->b0 = 0;
        }
    }
    ((RS2_Mover_vars*)m_vars)->c0 = 0;
    ((RS2_Mover_vars*)m_vars)->bc = -1;
    return 0;
}

long RS2_Mover_libs::TRIGGER_TExec_Mover_SwitchDirection(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_libs*)self)->TExec_Mover_SwitchDirection(stk);
}

long RS2_Mover_libs::TExec_Mover_GoToThroughtBlock(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    Mover_GoTo(*(long*)&stk);
    return 0;
}

long RS2_Mover_libs::TRIGGER_TExec_Mover_GoToThroughtBlock(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_libs*)self)->TExec_Mover_GoToThroughtBlock(stk);
}

long RS2_Mover_libs::TExec_Mover_GoNextBlockNormal(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    Mover_CountKey();
    if (((RS2_Mover_vars*)m_vars)->a0 + 1 == ((RS2_Mover_vars*)m_vars)->a4 &&
        ((RS2_Mover_vars*)m_vars)->e4 == 1) {
        ((RS2_Mover_vars*)m_vars)->a0 = 0;
    }
    for (long i = ((RS2_Mover_vars*)m_vars)->a0 + 1; i < ((RS2_Mover_vars*)m_vars)->a4; i++) {
        if (((RS2_Mover_vars*)m_vars)->keys[i] == 1) {
            ((RS2_Mover_vars*)m_vars)->bc = i;
            RS2_Mover_vars* v = (RS2_Mover_vars*)m_vars;
            i = v->a4;
            v->c0 = 0;
        }
    }
    return 0;
}

long RS2_Mover_libs::TRIGGER_TExec_Mover_GoNextBlockNormal(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_libs*)self)->TExec_Mover_GoNextBlockNormal(stk);
}

void RS2_Mover_libs::Mover_GoToNextBlockNormal() {
    SCR2CPP_Context ctx(m_scr);
    Mover_CountKey();
    if (((RS2_Mover_vars*)m_vars)->a0 + 1 == ((RS2_Mover_vars*)m_vars)->a4 &&
        ((RS2_Mover_vars*)m_vars)->e4 == 1) {
        ((RS2_Mover_vars*)m_vars)->a0 = 0;
    }
    for (long i = ((RS2_Mover_vars*)m_vars)->a0 + 1; i < ((RS2_Mover_vars*)m_vars)->a4; i++) {
        if (((RS2_Mover_vars*)m_vars)->keys[i] == 1) {
            ((RS2_Mover_vars*)m_vars)->bc = i;
            RS2_Mover_vars* v = (RS2_Mover_vars*)m_vars;
            i = v->a4;
            v->c0 = 0;
        }
    }
}

void RS2_Mover_libs::Mover_GoToNextBlockReverse() {
    SCR2CPP_Context ctx(m_scr);
    for (long i = ((RS2_Mover_vars*)m_vars)->a0 - 1; i >= 0; i--) {
        if (((RS2_Mover_vars*)m_vars)->keys[i] == 1) {
            ((RS2_Mover_vars*)m_vars)->bc = i;
            ((RS2_Mover_vars*)m_vars)->c0 = 0;
            i = -1;
        }
    }
}

long RS2_Mover_libs::TExec_Mover_PlayFromStart(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    Mover_Reset();
    Mover_PlayNormal();
    return 0;
}

long RS2_Mover_libs::TRIGGER_TExec_Mover_PlayFromStart(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_libs*)self)->TExec_Mover_PlayFromStart(stk);
}

long RS2_Mover_libs::TExec_Mover_GoNextBlockReverse(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = ((RS2_Mover_vars*)m_vars)->a0 - 1; i >= 0; i--) {
        if (((RS2_Mover_vars*)m_vars)->keys[i] == 1) {
            ((RS2_Mover_vars*)m_vars)->bc = i;
            ((RS2_Mover_vars*)m_vars)->c0 = 0;
            i = -1;
        }
    }
    return 0;
}

long RS2_Mover_libs::TRIGGER_TExec_Mover_GoNextBlockReverse(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_libs*)self)->TExec_Mover_GoNextBlockReverse(stk);
}

long RS2_Mover_libs::TExec_Mover_UnlockKey(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    unsigned long k = *(unsigned long*)&stk;
    if (k <= 0xf) {
        ((RS2_Mover_vars*)m_vars)->keys[k] = 0;
    }
    return 0;
}

long RS2_Mover_libs::TRIGGER_TExec_Mover_UnlockKey(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_libs*)self)->TExec_Mover_UnlockKey(stk);
}

long RS2_Mover_libs::TExec_Mover_LockKey(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    unsigned long k = *(unsigned long*)&stk;
    if (k <= 0xf) {
        ((RS2_Mover_vars*)m_vars)->keys[k] = 1;
    }
    return 0;
}

long RS2_Mover_libs::TRIGGER_TExec_Mover_LockKey(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_libs*)self)->TExec_Mover_LockKey(stk);
}

long RS2_Mover_libs::TExec_Mover_PlayAnim(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (((RS2_Mover_vars*)m_vars)->act != 0) {
        MDF_ControlApplySet_C((MDF*)((RS2_Mover_vars*)m_vars)->act, 1);
        ACT_CurSet_C((ACT*)((RS2_Mover_vars*)m_vars)->act, *(long*)&stk, 1);
    }
    return 0;
}

long RS2_Mover_libs::TRIGGER_TExec_Mover_PlayAnim(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_libs*)self)->TExec_Mover_PlayAnim(stk);
}

// NONMATCHING: 99.8% only the 0.0f literal pool symbol differs
long RS2_Mover_libs::TExec_Mover_PauseAnim(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (((RS2_Mover_vars*)m_vars)->act != 0) {
        MDF_ControlApplySet_C((MDF*)((RS2_Mover_vars*)m_vars)->act, 1);
        if (*(long*)&stk == 1) {
            ((RS2_Mover_vars*)m_vars)->speed = ACT_CurPlaySpeedGet_C((ACT*)((RS2_Mover_vars*)m_vars)->act);
            ACT_CurPlaySpeedSet_C((ACT*)((RS2_Mover_vars*)m_vars)->act, 0.0f);
        } else {
            ACT_CurPlaySpeedSet_C((ACT*)((RS2_Mover_vars*)m_vars)->act, ((RS2_Mover_vars*)m_vars)->speed);
        }
    }
    return 0;
}

long RS2_Mover_libs::TRIGGER_TExec_Mover_PauseAnim(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_libs*)self)->TExec_Mover_PauseAnim(stk);
}

long RS2_Mover_libs::TExec_Mover_StopAnim(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (((RS2_Mover_vars*)m_vars)->act != 0) {
        MDF_ControlApplySet_C((MDF*)((RS2_Mover_vars*)m_vars)->act, 0);
    }
    return 0;
}

long RS2_Mover_libs::TRIGGER_TExec_Mover_StopAnim(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_libs*)self)->TExec_Mover_StopAnim(stk);
}

long RS2_Mover_libs::TRIGGER_TExec_Mover_Activate(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_libs*)self)->TExec_Mover_Activate(stk);
}

long RS2_Mover_libs::TRIGGER_TExec_Mover_DeactivateOnPlace(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_libs*)self)->TExec_Mover_DeactivateOnPlace(stk);
}

long RS2_Mover_libs::TRIGGER_TExec_Mover_PlayReverse(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_libs*)self)->TExec_Mover_PlayReverse(stk);
}

// NONMATCHING: 19% partial (placeholder body)
long RS2_Mover_libs::Mover_FirstInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

long RS2_Mover_libs::TRIGGER_Mover_FirstInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_libs*)self)->Mover_FirstInit(stk);
}

// NONMATCHING: 1% not attempted (placeholder body)
long RS2_Mover_libs::MSGLIB_DoAction(long a) {
    return 0;
}

// NONMATCHING: 1% not attempted (placeholder body)
long RS2_Mover_libs::MSGLIB_ParseMessage(SCR_tt_StringID_ id, long a) {
    return 0;
}

// NONMATCHING: 2% not attempted (placeholder body)
void RS2_Mover_libs::MSGLIB_RegisterMe() {
}

// NONMATCHING: 3% not attempted (placeholder body)
void RS2_Mover_libs::MSGLIB_FlagMessageNotFound(SCR_tt_StringID_ id) {
}

// NONMATCHING: 0% not attempted (placeholder body)
long RS2_Mover_libs::Actor_CheckpointExchange(long* p, long v) {
    return 0;
}

long RS2_Mover_libs::Actor_CheckpointPersistancy() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0x448);
}

void RS2_Mover_libs::Mover_Callbacks_StaticInit() {
}

long RS2_Mover_libs::Mover_Callbacks_Init(SCR* scr) {
    return 0;
}

void RS2_Mover_libs::Mover_MessageImplementation_StaticInit() {
}

long RS2_Mover_libs::Mover_MessageImplementation_Init(SCR* scr) {
    return 0;
}

void RS2_Mover_libs::Mover_Checkpoints_StaticInit() {
}

long RS2_Mover_libs::Mover_Checkpoints_Init(SCR* scr) {
    return 0;
}

void RS2_Mover_libs::Mover_InitCallback_StaticInit() {
}

long RS2_Mover_libs::Mover_InitCallback_Init(SCR* scr) {
    return 0;
}

// NONMATCHING: 55% base-class (Message_LIB/CheckPoint_LIB) virtual layout not reproduced
RS2_Mover_libs::RS2_Mover_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

// NONMATCHING: 39% base-class destructor layout not reproduced
RS2_Mover_libs::~RS2_Mover_libs() {
}

// NONMATCHING: 69% call sequence / frame differs
void RS2_Mover_libs::StaticInit() {
    Mover_Public_StaticInit();
    Mover_Base_StaticInit();
    Mover_Callbacks_StaticInit();
    Mover_MessageImplementation_StaticInit();
    Mover_Checkpoints_StaticInit();
    Mover_InitCallback_StaticInit();
}
