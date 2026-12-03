#include "ai2cpp/scr2cpp.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

class Quest_LIB;
class Ingredient_LIB;
class Damage_LIB;
struct ACT;
struct SCR_tt_Signal_ { long a, b, c; char pad[0x54 - 12]; };
struct SCR_tt_Function_;
struct SCR_tt_Trigger_;
struct SCR_tt_StringID_;
struct S_Message { long a, b, c; };
class RS2_LoadingManager_libs;

void* LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);
extern void* lbl_1_bss_30;
extern char lbl_1_rodata_120[];
long SCR_i_GetMetaLabel();
void SCR_SetMetaLabel(long v);
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
long SCR_IsValidTrigger_C(SCR_tt_Trigger_* t);
void SCR_CallTrigger_C(SCR_tt_Trigger_* t);
long SCR_CBAdd_C(SCR* scr, long n, SCR_tt_Signal_* sig);
void SCR_TrackCurChange_C(SCR_tt_Function_* f);
long SCR_CreateSignal(SCR* scr, char* name, void (*cb)(void*, ViD_tt_Stock_&));
float TIME_GetDT_C();
long ACT_CurFinished_C(ACT* a);
long SCR_StringIDIsValid_C(SCR_tt_StringID_* id);

class Message_LIB : public virtual SCR2CPP_Root {
public:
    Message_LIB();
    ~Message_LIB();
    void MSGLIB_SendMessage(S_Message m);
};

class CheckPoint_LIB : public virtual SCR2CPP_Root {
public:
    CheckPoint_LIB();
    ~CheckPoint_LIB();
};

class RS2_LoadingManager_libs {
public:
    long RS2_LoadingManager_IsLoadingfinished();
};

class RS2_Mover_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;        // 0x8
    void* m_initVars;    // 0xC
    void* m_staticVars;  // 0x10
    char m_pad14[0x8];   // 0x14
    void* m_public;      // 0x1C
    void* m_base;        // 0x20
    void* m_callbacks;   // 0x24
    void* m_msgImpl;     // 0x28
    void* m_checkpoints; // 0x2C
    void* m_initCallback;// 0x30
    RS2_Mover_libs(SCR* scr);
    static void StaticInit();
    static void TRIGGER_CB_Mover_Sfx(void*, ViD_tt_Stock_&);
    void Mover_LeaveCurrentKey();
    void Mover_ComputePositionAndRotation(long a);
    void Mover_OnLeaveStopSound();
    void Mover_OnArriveKeyPlaySound();
};

class RS2_Mover : public RS2_Mover_libs, public virtual Message_LIB, public virtual CheckPoint_LIB {
public:
    void* m_vars;        // 0x34
    void* m_initVars;    // 0x38
    void* m_staticVars;  // 0x3C
    RS2_Mover(SCR* scr);
    ~RS2_Mover();
    static RS2_Mover* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    long _Mover_Init();
    long _Mover_Loop();
    static long TRACK_Mover_Init(void* self, unsigned long);
    static long TRACK_Mover_Loop(void* self, unsigned long);
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    // NONMATCHING: 99.8% vbase pointer slot is at +0x34 here instead of +0x8
    virtual Message_LIB* Cast_Message_LIB() { return this; }
    // NONMATCHING: 99.8% vbase pointer slot is at +0x34 here instead of +0xC
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() { return this; }
    virtual Damage_LIB* Cast_Damage_LIB();
};

long RS2_Mover::TRACK_Mover_Init(void* self, unsigned long) {
    return ((RS2_Mover*)self)->_Mover_Init();
}

long RS2_Mover::TRACK_Mover_Loop(void* self, unsigned long) {
    return ((RS2_Mover*)self)->_Mover_Loop();
}

// NONMATCHING: 99.9% object size is 0x58 here, target allocates 0x68
RS2_Mover* RS2_Mover::Create(SCR* scr) {
    return new RS2_Mover(scr);
}

void RS2_Mover::StaticInit() {
    RS2_Mover_libs::StaticInit();
    lbl_1_bss_30 = LOA_pt_KeySearchRealAddress(0x1d3001ca, 0);
}

void RS2_Mover::Init(SCR* scr) {}

Quest_LIB* RS2_Mover::Cast_Quest_LIB() {}
Ingredient_LIB* RS2_Mover::Cast_Ingredient_LIB() {}
Damage_LIB* RS2_Mover::Cast_Damage_LIB() {}

// NONMATCHING: 99.8% target frame is 0x70 (ours 0x20); SCR_CreateSignal is called through a 4-argument function-pointer cast to match the hidden-return call
long RS2_Mover::_Mover_Init() {
    if (SCR_i_GetMetaLabel() != 1) {
        SCR_SetMetaLabel(1);
    }
    RS2_LoadingManager_libs* lm = (RS2_LoadingManager_libs*)SCR_go_GetNativeObject(
        (SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e88));
    if (!lm->RS2_LoadingManager_IsLoadingfinished()) {
        return 1;
    }
    SCR_SetMetaLabel(0);
    if (FLD(long, FLD(void*, this, 0x34), 0x3cc) == 0) {
        SCR_tt_Signal_ sig;
        ((long (*)(SCR_tt_Signal_*, SCR*, char*, void (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(&sig, m_scr, lbl_1_rodata_120, RS2_Mover_libs::TRIGGER_CB_Mover_Sfx);
        FLD(long, FLD(void*, this, 0x34), 0x3cc) = SCR_CBAdd_C(m_scr, 100, &sig);
    }
    void* b = FLD(void*, this, 0x38);
    if (FLD(long, b, 0x450) == 0 || FLD(long, b, 0x44c) == 0) {
        if (SCR_IsValidTrigger_C((SCR_tt_Trigger_*)FLD(void*, this, 0x34))) {
            SCR_CallTrigger_C((SCR_tt_Trigger_*)FLD(void*, this, 0x34));
        }
        FLD(long, FLD(void*, this, 0x38), 0x450) = 1;
    }
    SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_30);
    return 2;
}

// NONMATCHING: 69.9% branch layout and register allocation differ (this/A cached in other registers, extra temporaries)
long RS2_Mover::_Mover_Loop() {
    char* A = (char*)FLD(void*, this, 0x34);
    if (FLD(long, A, 0xe0) != 0 && FLD(long, A, 0x364) == 0) {
        if (FLD(long, A, 0x3a8) == 0) {
            float dt = TIME_GetDT_C();
            FLD(float, A, 0x3b4) = FLD(float, A, 0x3b4) - dt;
            if (FLD(float, A, 0x3b4) > 0.0f) {
                return 2;
            }
            long idx = FLD(long, A, 0x3a0);
            if (!(FLD(long, A + (idx << 2), 0x21c) != 0 && FLD(long, A, 0x3bc) == -1)) {
                if (FLD(long, A, 0x3c0) == 0) {
                    Mover_LeaveCurrentKey();
                    return 2;
                }
            }
            FLD(long, A, 0x3a8) = 1;
            return 2;
        } else if (FLD(long, A, 0x3a8) == 1) {
            long idx = FLD(long, A, 0x3a0);
            if (FLD(long, A + (idx << 2), 0x21c) != 0 && FLD(long, A, 0x3bc) == -1) {
                return 2;
            }
            if (FLD(long, A, 0x3c0) != 0) {
                return 2;
            }
            Mover_LeaveCurrentKey();
            return 2;
        } else {
            long dir;
            float dt;
            if (FLD(long, A, 0x3b0) == 0) {
                dir = 1;
                dt = TIME_GetDT_C();
                long idx = FLD(long, A, 0x3a0) + 1;
                FLD(float, A, 0x3b4) = FLD(float, A, 0x3b4) - dt / FLD(float, A + (idx << 2), 0x1dc);
            } else {
                dir = -1;
                dt = TIME_GetDT_C();
                long idx = FLD(long, A, 0x3a0);
                FLD(float, A, 0x3b4) = FLD(float, A, 0x3b4) - dt / FLD(float, A + (idx << 2), 0x1dc);
            }
            if (FLD(float, A, 0x3b4) > 0.0f) {
                Mover_ComputePositionAndRotation(FLD(long, A, 0x3a0) + dir);
                return 2;
            }
            FLD(float, A, 0x3b4) = 0.0f;
            Mover_ComputePositionAndRotation(FLD(long, A, 0x3a0) + dir);
            Mover_OnLeaveStopSound();
            FLD(long, A, 0x3a0) = FLD(long, A, 0x3a0) + dir;
            Mover_OnArriveKeyPlaySound();
            char* B = (char*)FLD(void*, this, 0x38);
            long idx = FLD(long, A, 0x3a0);
            if (SCR_IsValidTrigger_C((SCR_tt_Trigger_*)(B + idx * 0xe0 + 0x4d4))) {
                SCR_CallTrigger_C((SCR_tt_Trigger_*)(B + idx * 0xe0 + 0x4d4));
            }
            idx = FLD(long, A, 0x3a0);
            B = (char*)FLD(void*, this, 0x38);
            if (SCR_StringIDIsValid_C((SCR_tt_StringID_*)(B + idx * 0xc + 0x2114))) {
                S_Message msg = *(S_Message*)(B + idx * 0xc + 0x2114);
                Message_LIB* ml = (Message_LIB*)(this ? FLD(void*, this, 0x8) : 0);
                ml->MSGLIB_SendMessage(msg);
            }
            if (FLD(long, A, 0x3bc) == FLD(long, A, 0x3a0)) {
                FLD(long, A, 0x3bc) = -1;
                FLD(long, A, 0x3c0) = 1;
            }
            B = (char*)FLD(void*, this, 0x38);
            idx = FLD(long, A, 0x3a0);
            float f = FLD(float, B + (idx << 2), 0x494);
            if (f > 0.0f) {
                FLD(float, A, 0x3b4) = f;
                FLD(long, A, 0x3a8) = 0;
                return 2;
            }
            if (!(FLD(long, A + (idx << 2), 0x21c) != 0 && FLD(long, A, 0x3bc) == -1)) {
                if (FLD(long, A, 0x3c0) == 0) {
                    Mover_LeaveCurrentKey();
                    return 2;
                }
            }
            FLD(long, A, 0x3a8) = 1;
            return 2;
        }
    }
    if (FLD(long, A, 0xe0) != 0) {
        void* act = FLD(void*, A, 0x368);
        if (act != 0 && ACT_CurFinished_C((ACT*)act)) {
            FLD(long, A, 0x3a8) = 0;
        }
    }
    return 2;
}

// NONMATCHING: 78.9% virtual base init block / Message and CheckPoint slots (+0x8, +0xC) not reproduced
RS2_Mover::RS2_Mover(SCR* scr) : RS2_Mover_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// NONMATCHING: 73.4% virtual base teardown and __dl flag handling not reproduced
RS2_Mover::~RS2_Mover() {}
