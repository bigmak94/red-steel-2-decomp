#include "ai2cpp/interfaces.h"

struct MDF;
struct SNK;
struct SCR_tt_Function_;
struct SCR_tt_Signal_ { long a, b, c; char pad[0x54 - 12]; };
long SCR_ObjMe_C();
void SCR_TrackCurStop_C();
MDF* SCR_MdfMe_C();
long MDF_Geti_C(MDF* m, long a, long b);
long SND_IsValidIndex_C(SNK* s, long i);
long DBG_TraceString_C(SCR* scr, long a, char* s);
long MTH_IntMin_C(long a, long b);
OBJ* OBJ_MDFGet_C(OBJ* o, long a, long b);
void* SCR_go_GetNativeObject(SCR* s);
void* LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);
long SCR_CBAdd_C(SCR* s, long id, SCR_tt_Signal_* sig);
long SCR_CreateSignal(SCR* scr, char* name, long (*cb)(void*, ViD_tt_Stock_&));

class RS2_BarksManager_libs {
public:
    void BarksManager_RegisterBank(long, MDF*);
};

extern void* lbl_1_bss_480;

class RS2_BarksBank_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_BarksBank_Functions_Init_14;   // 0x14
    RS2_BarksBank_libs(SCR* scr);
    virtual ~RS2_BarksBank_libs();
    static long TRIGGER_BarksBank_OnDestroy(void* self, ViD_tt_Stock_& stk);
    static void StaticInit();
    void Init(SCR* scr);
};

class RS2_BarksBank : public RS2_BarksBank_libs {
public:
    void* m_vars;   // 0x18
    void* m_initVars;   // 0x1C
    void* m_staticVars;   // 0x20
    RS2_BarksBank(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_BarksBank();
    static RS2_BarksBank* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    long _BarksBank_Track_Init();
    static long TRACK_BarksBank_Track_Init(void* self, unsigned long);
};

// NONMATCHING: 98% original frame is 0x80 (ours 0x30), mdf/loop regs differ
// Track_Init: stores the 3.0f defaults, creates the OnDestroy signal, registers the bank
long RS2_BarksBank::_BarksBank_Track_Init() {
    *(float*)((char*)m_vars + 0x1bc) = 3.0f;
    *(float*)((char*)m_vars + 0x1c0) = 3.0f;
    *(float*)((char*)m_vars + 0x1c4) = 3.0f;
    *(float*)((char*)m_vars + 0x1c8) = 3.0f;
    *(float*)((char*)m_vars + 0x1cc) = 3.0f;
    *(float*)((char*)m_vars + 0x1d0) = 3.0f;
    *(float*)((char*)m_vars + 0x1d4) = 3.0f;
    *(float*)((char*)m_vars + 0x1d8) = 3.0f;
    *(float*)((char*)m_vars + 0x1dc) = 3.0f;
    *(float*)((char*)m_vars + 0x1e0) = 3.0f;
    *(float*)((char*)m_vars + 0x1e4) = 3.0f;
    *(float*)((char*)m_vars + 0x1e8) = 3.0f;
    *(float*)((char*)m_vars + 0x1ec) = 3.0f;
    *(float*)((char*)m_vars + 0x1f4) = 3.0f;
    *(float*)((char*)m_vars + 0x1f8) = 3.0f;
    *(float*)((char*)m_vars + 0x1fc) = 3.0f;
    *(float*)((char*)m_vars + 0x200) = 3.0f;
    *(float*)((char*)m_vars + 0x204) = 3.0f;
    *(float*)((char*)m_vars + 0x208) = 3.0f;
    *(float*)((char*)m_vars + 0x20c) = 3.0f;
    *(float*)((char*)m_vars + 0x210) = 3.0f;
    *(float*)((char*)m_vars + 0x214) = 3.0f;
    *(float*)((char*)m_vars + 0x218) = 3.0f;
    *(float*)((char*)m_vars + 0x21c) = 3.0f;
    *(float*)((char*)m_vars + 0x220) = 3.0f;
    *(float*)((char*)m_vars + 0x224) = 3.0f;
    *(float*)((char*)m_vars + 0x228) = 3.0f;
    *(float*)((char*)m_vars + 0x22c) = 3.0f;
    *(float*)((char*)m_vars + 0x234) = 3.0f;
    *(float*)((char*)m_vars + 0x238) = 3.0f;
    *(float*)((char*)m_vars + 0x23c) = 3.0f;
    *(float*)((char*)m_vars + 0x240) = 3.0f;
    *(float*)((char*)m_vars + 0x244) = 3.0f;
    *(float*)((char*)m_vars + 0x248) = 3.0f;
    *(float*)((char*)m_vars + 0x24c) = 3.0f;
    *(float*)((char*)m_vars + 0x250) = 3.0f;

    SCR_tt_Signal_ sig;
    ((long (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(
        &sig, m_scr, "BarksBank_OnDestroy", &RS2_BarksBank_libs::TRIGGER_BarksBank_OnDestroy);
    SCR_CBAdd_C(m_scr, 0xDFFFF, &sig);
    if (OBJ_MDFGet_C((OBJ*)lbl_1_bss_480, 0, 0) == 0) {
        SCR_TrackCurStop_C();
    }
    *(void**)m_vars = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x16, 0);
    if (*(long*)m_vars == 0) {
        SCR_TrackCurStop_C();
    }
    MDF* mdf = SCR_MdfMe_C();
    if (mdf == 0) {
        SCR_TrackCurStop_C();
    }
    ((RS2_BarksManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_480, 0, 0)))
        ->BarksManager_RegisterBank(*(long*)((char*)m_initVars + 0x2c8), mdf);
    if (*(void**)m_vars != 0) {
        *(long*)((char*)m_vars + 0x2b4) = MDF_Geti_C(*(MDF**)m_vars, 0xd3, 0);
    }
    if (*(long*)((char*)m_vars + 0x2b4) > 0x32) {
        DBG_TraceString_C(m_scr, 0, "Barks bank too large. Barks bank cannot contain more than 118 barks");
    }
    *(long*)((char*)m_vars + 0x2b4) = MTH_IntMin_C(*(long*)((char*)m_vars + 0x2b4), 0x32);
    long zero = 0;
    long one = 1;
    for (long off = 0, i = 0; i < *(long*)((char*)m_vars + 0x2b4); i++, off += 4) {
        if (SND_IsValidIndex_C(*(SNK**)m_vars, i)) {
            *(long*)((char*)m_vars + off + 4) = one;
            *(long*)((char*)m_vars + 0x2b0) = *(long*)((char*)m_vars + 0x2b0) + 1;
        } else {
            *(long*)((char*)m_vars + off + 4) = zero;
        }
    }
    SCR_TrackCurStop_C();
    return 2;
}

// TRACK_: static trampoline, tail-calls the real function
long RS2_BarksBank::TRACK_BarksBank_Track_Init(void* self, unsigned long) {
    return ((RS2_BarksBank*)self)->_BarksBank_Track_Init();
}

RS2_BarksBank::RS2_BarksBank(SCR* scr) : RS2_BarksBank_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_BarksBank::~RS2_BarksBank() {}

RS2_BarksBank* RS2_BarksBank::Create(SCR* scr) { return new RS2_BarksBank(scr); }

void RS2_BarksBank::StaticInit() {
    RS2_BarksBank_libs::StaticInit();
    lbl_1_bss_480 = LOA_pt_KeySearchRealAddress(0x4e300c57, 0);
}

void RS2_BarksBank::Init(SCR* scr) {}

Quest_LIB* RS2_BarksBank::Cast_Quest_LIB() {}
Ingredient_LIB* RS2_BarksBank::Cast_Ingredient_LIB() {}
Message_LIB* RS2_BarksBank::Cast_Message_LIB() {}
CheckPoint_LIB* RS2_BarksBank::Cast_CheckPoint_LIB() {}
Damage_LIB* RS2_BarksBank::Cast_Damage_LIB() {}
