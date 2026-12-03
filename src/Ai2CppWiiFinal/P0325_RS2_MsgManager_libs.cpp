#include "ai2cpp/scr2cpp.h"

// ---- Local declarations (interface classes copied from include/ai2cpp/interfaces.h) ----
// SCR_tt_StringID_ is defined locally (needs a declared operator=, so it cannot come from interfaces.h).
struct SCR_tt_StringID_ {
    unsigned long id;
    unsigned long id2;
    SCR_tt_StringID_& operator=(const SCR_tt_StringID_& o);
};

class Message_LIB : public virtual SCR2CPP_Root {
public:
    Message_LIB();
    virtual ~Message_LIB();
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_ id, long arg);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_DoAction(long action);
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_ id);
    long MSGLIB_IsValidID(SCR_tt_StringID_ id);
    static void StaticInit();
    void Init(SCR* scr);
    long m_msgUnk8;   // +0x8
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
    long m_chkUnk8;   // +0x8
};

class RS2_MsgManager_libs : public SCR2CPP_BaseModel, public virtual Message_LIB, public virtual CheckPoint_LIB {
public:
    void* m_vars;        // 0x10
    void* m_initVars;    // 0x14
    void* m_staticVars;  // 0x18
    long m_baseInit;     // 0x1C
    long m_cmdInit;      // 0x20
    long m_chkInit;      // 0x24
    RS2_MsgManager_libs(SCR* scr);
    virtual ~RS2_MsgManager_libs();
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    static void StaticInit();
    void Init(SCR* scr);
    long MsgManager_AddMsg(object, SCR_tt_StringID_, long);
    long MsgManager_Base_Init(SCR*);
    static void MsgManager_Base_StaticInit();
    void MsgManager_CheckMessages(object, SCR_tt_StringID_*, long);
    long MsgManager_Commands_Init(SCR*);
    static void MsgManager_Commands_StaticInit();
    long MsgManager_GetMessage(SCR_tt_StringID_);
    long MsgManager_SendMessage_CB(ViD_tt_Stock_&);
    void MsgManager_UpdateMsg();
    long MsnManager_Checkpoints_Init(SCR*);
    static void MsnManager_Checkpoints_StaticInit();
    long MsnManager_FirstInit(ViD_tt_Stock_&);
    static long TRIGGER_MsgManager_SendMessage_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_MsnManager_FirstInit(void*, ViD_tt_Stock_&);
};

// ---- Externals ----
long SCR_StringIDIsEqual_C(SCR_tt_StringID_& a, SCR_tt_StringID_& b);
void SCR_vector2stringID_C(MTH_tt_Vector3* v, SCR_tt_StringID_& id);
long SCR_ObjMe_C();
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }
long LST_ObjectNbGet_C(long);
OBJ* LST_ObjectGet_C(long, long);
OBJ* OBJ_MDFGet_C(OBJ* o, long a, long b);
long SCR_HasLib_C(SCR* scr, unsigned long lib);
SCR* SCR_go_GetNativeObject(SCR* scr);
char* SCR_go_GetUniverseInit();
long LOA_pt_KeySearchRealAddress(unsigned long k, unsigned long a);
void DBG_TraceString_C(SCR* scr, long lvl, char* s);
void DBG_TraceStringID_C(SCR* scr, long lvl, SCR_tt_StringID_& id);
void DBG_TraceObj_C(SCR* scr, long lvl, OBJ* o);
void DBG_TraceEOL_C(SCR* scr, long lvl);
void DBG_TraceColorSet_C(long c);
void DBG_Assert_C(long c, char* s);

// Statics (separate labels in the original).
static unsigned long lbl_1_bss_BA4;
static OBJ* lbl_1_bss_BA0;

// m_initVars layout (offsets verified against the asm).
struct MsgIV {
    long serial;                  // 0x00
    SCR_tt_StringID_ q[10];       // 0x04: message queue
    char pad54[0xA4 - 0x54];      // 0x54: per-slot words (0x54, 0x78, 0x7C arrays)
    long qCount;                  // 0xA4
    SCR_tt_StringID_ a[0x80];     // 0xA8
    long aPrio[0x80];             // 0x4A8
    long aCount;                  // 0x6A8
    SCR_tt_StringID_ b[0x80];     // 0x6AC
    long bPrio[0x80];             // 0xAAC
    long bCount;                  // 0xCAC
};

#define IV ((MsgIV*)m_initVars)

// Debug string blob (lbl_1_rodata_AD30 bytes 0x00..0xD8, copied verbatim from the original).
static const char dbg_blob[] = {
    0x5b, 0x53, 0x65, 0x6e, 0x64, 0x69, 0x6e, 0x67, 0x5d, 0x20, 0x4d, 0x65,
    0x73, 0x73, 0x61, 0x67, 0x65, 0x20, 0x00, 0x00, 0x20, 0x5b, 0x00, 0x00,
    0x44, 0x69, 0x72, 0x65, 0x63, 0x74, 0x00, 0x00, 0x54, 0x68, 0x72, 0x6f,
    0x75, 0x67, 0x68, 0x00, 0x50, 0x65, 0x72, 0x73, 0x69, 0x73, 0x74, 0x61,
    0x6e, 0x74, 0x00, 0x00, 0x5d, 0x20, 0x73, 0x65, 0x6e, 0x74, 0x20, 0x62,
    0x79, 0x20, 0x6f, 0x62, 0x6a, 0x65, 0x63, 0x74, 0x20, 0x00, 0x00, 0x00,
    0x20, 0x54, 0x6f, 0x6f, 0x20, 0x6d, 0x75, 0x63, 0x68, 0x20, 0x4d, 0x65,
    0x73, 0x73, 0x61, 0x67, 0x65, 0x73, 0x20, 0x69, 0x6e, 0x20, 0x42, 0x55,
    0x46, 0x46, 0x45, 0x52, 0x20, 0x21, 0x20, 0x0a, 0x00, 0x00, 0x00, 0x00,
    0x54, 0x6f, 0x6f, 0x20, 0x6d, 0x61, 0x6e, 0x79, 0x20, 0x54, 0x68, 0x72,
    0x6f, 0x75, 0x67, 0x68, 0x20, 0x4d, 0x65, 0x73, 0x73, 0x61, 0x67, 0x65,
    0x73, 0x2e, 0x20, 0x32, 0x30, 0x30, 0x00, 0x00, 0x54, 0x6f, 0x6f, 0x20,
    0x6d, 0x61, 0x6e, 0x79, 0x20, 0x50, 0x65, 0x72, 0x73, 0x69, 0x73, 0x74,
    0x61, 0x6e, 0x74, 0x20, 0x4d, 0x65, 0x73, 0x73, 0x61, 0x67, 0x65, 0x73,
    0x2e, 0x20, 0x32, 0x30, 0x30, 0x00, 0x00, 0x00, 0x5b, 0x52, 0x65, 0x6d,
    0x6f, 0x76, 0x65, 0x5d, 0x20, 0x4d, 0x65, 0x73, 0x73, 0x61, 0x67, 0x65,
    0x20, 0x00, 0x00, 0x00, 0x20, 0x69, 0x73, 0x20, 0x62, 0x65, 0x69, 0x6e,
    0x67, 0x20, 0x72, 0x65, 0x6d, 0x6f, 0x76, 0x65, 0x64, 0x20, 0x62, 0x79,
    0x00,
};


long RS2_MsgManager_libs::MsnManager_FirstInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    OBJ* o = OBJ_MDFGet_C(lbl_1_bss_BA0, 0, 0);
    *(OBJ**)(SCR_go_GetUniverseInit() + 0x13e9c) = o;
    ((CheckPoint_LIB*)this)->Actor_UpdateDataFromLastCheckpoint(ObjMe());
    return 0;
}

long RS2_MsgManager_libs::MsgManager_GetMessage(SCR_tt_StringID_ id) {
    SCR2CPP_Context ctx(m_scr);
    long k;
    for (k = 0; k < IV->bCount; k++) {
        if (SCR_StringIDIsEqual_C(id, IV->b[k])) {
            long j;
            for (j = 0; j < IV->aCount; j++) {
                if (SCR_StringIDIsEqual_C(id, IV->a[j])) {
                    if ((IV->bPrio[k] >> 8) > (IV->aPrio[j] >> 8)) {
                        return IV->bPrio[k];
                    }
                    return IV->aPrio[j];
                }
            }
            return IV->bPrio[k];
        }
    }
    for (k = 0; k < IV->aCount; k++) {
        if (SCR_StringIDIsEqual_C(id, IV->a[k])) {
            return IV->aPrio[k];
        }
    }
    return 0;
}

// NONMATCHING: 89.6% copy of the notify argument is made after GetNativeObject (original copies first); stack temps differ
void RS2_MsgManager_libs::MsgManager_CheckMessages(object o, SCR_tt_StringID_* ids, long n) {
    long order[8];
    long res[8];
    SCR2CPP_Context ctx(m_scr);
    SCR_tt_StringID_ tmp;
    long count = 0;
    long i;
    for (i = 0; i < n; i++) {
        tmp = ids[i];
        if (((Message_LIB*)this)->MSGLIB_IsValidID(tmp)) {
            res[i] = MsgManager_GetMessage(tmp);
            if (res[i] != 0) {
                long m;
                for (m = 0; m < count; m++) {
                    if ((res[i] >> 8) < (res[m] >> 8)) {
                        long q;
                        for (q = count + 1; q > m; q--) {
                            order[q] = order[q - 1];
                        }
                        order[m] = i;
                        count++;
                        break;
                    }
                }
                if (m == count) {
                    order[m] = i;
                    count++;
                }
            } else {
                long mdf;
                for (mdf = 0; mdf < 2; mdf++) {
                    OBJ* ob = OBJ_MDFGet_C((OBJ*)o.m_handle, 0, mdf);
                    if (ob && SCR_HasLib_C((SCR*)ob, lbl_1_bss_BA4)) {
                        Message_LIB* ml = (Message_LIB*)SCR_go_GetNativeObject((SCR*)ob);
                        ml->MSGLIB_RegisterMe();
                        ml->MSGLIB_FlagMessageNotFound(tmp);
                    }
                }
            }
        }
    }
    for (i = 0; i < count; i++) {
        long mdf;
        for (mdf = 0; mdf < 2; mdf++) {
            OBJ* ob = OBJ_MDFGet_C((OBJ*)o.m_handle, 0, mdf);
            if (ob && SCR_HasLib_C((SCR*)ob, lbl_1_bss_BA4)) {
                SCR_tt_StringID_ c4 = ids[order[i]];
                Message_LIB* ml = (Message_LIB*)SCR_go_GetNativeObject((SCR*)ob);
                ml->MSGLIB_RegisterMe();
                ml->MSGLIB_ParseMessage(c4, 0);
            }
        }
    }
}

// __as__16SCR_tt_StringID_ lives in P0325_SCR_tt_StringID_.cpp

// NONMATCHING: 87.1% frame layout: original passes the queue copy as the only temp; ours adds a named copy
void RS2_MsgManager_libs::MsgManager_UpdateMsg() {
    SCR2CPP_Context ctx(m_scr);
    long n = LST_ObjectNbGet_C(0xe);
    if (n != 0) {
        long k;
        for (k = 0; k < IV->qCount; k++) {
            long j;
            for (j = 0; j < n; j++) {
                OBJ* obj = LST_ObjectGet_C(0xe, j);
                long mdf;
                for (mdf = 0; mdf < 2; mdf++) {
                    OBJ* ob = OBJ_MDFGet_C(obj, 0, mdf);
                    if (ob && SCR_HasLib_C((SCR*)ob, lbl_1_bss_BA4)) {
                        SCR_tt_StringID_ cp = IV->q[k];
                        Message_LIB* ml = (Message_LIB*)SCR_go_GetNativeObject((SCR*)ob);
                        ml->MSGLIB_RegisterMe();
                        ml->MSGLIB_ParseMessage(cp, *(long*)((char*)m_initVars + 0x7C + k * 4));
                    }
                }
            }
        }
        IV->qCount = 0;
    }
}

// NONMATCHING: 96.6% notify-loop argument copies are placed after GetNativeObject; frame is 0x10 larger
long RS2_MsgManager_libs::MsgManager_AddMsg(object from, SCR_tt_StringID_ id, long prio) {
    char* sb = (char*)dbg_blob;
    SCR2CPP_Context ctx(m_scr);
    long nb = LST_ObjectNbGet_C(0xe);
    if (prio != 3) {
        DBG_TraceColorSet_C(0xCCBBBB);
        DBG_TraceString_C(m_scr, 6, sb + 0x00);
        DBG_TraceStringID_C(m_scr, 6, id);
        DBG_TraceString_C(m_scr, 6, sb + 0x14);
        switch (prio) {
        case 0:
            DBG_TraceString_C(m_scr, 6, sb + 0x18);
            break;
        case 1:
            DBG_TraceString_C(m_scr, 6, sb + 0x20);
            break;
        case 2:
            DBG_TraceString_C(m_scr, 6, sb + 0x28);
            break;
        }
        DBG_TraceString_C(m_scr, 6, sb + 0x34);
        DBG_TraceObj_C(m_scr, 6, (OBJ*)from.m_handle);
        DBG_TraceEOL_C(m_scr, 6);
        DBG_TraceColorSet_C(0);
        if (IV->qCount < 10) {
            IV->q[IV->qCount] = id;
            *(long*)((char*)m_initVars + 0x54 + IV->qCount * 4) = (IV->serial << 8) | prio;
            *(long*)((char*)m_initVars + 0x7C + IV->qCount * 4) = 0;
            IV->serial++;
            IV->qCount++;
        } else {
            DBG_TraceString_C(m_scr, 4, sb + 0x48);
        }
        if (prio == 0) {
            *(long*)((char*)m_initVars + 0x78 + IV->qCount * 4) = 1;
        }
        if (prio == 1) {
            long i;
            for (i = 0; i < IV->aCount; i++) {
                if (SCR_StringIDIsEqual_C(id, IV->a[i])) {
                    IV->aPrio[i] = (IV->serial << 8) | prio;
                }
            }
            if (IV->aCount < 0x80) {
                IV->a[IV->aCount] = id;
                IV->aPrio[IV->aCount] = (IV->serial << 8) | prio;
                IV->aCount++;
            } else {
                DBG_Assert_C(0, sb + 0x6c);
            }
        }
        if (prio == 2) {
            long i;
            for (i = 0; i < IV->bCount; i++) {
                if (SCR_StringIDIsEqual_C(id, IV->b[i])) {
                    IV->bPrio[i] = (IV->serial << 8) | prio;
                }
            }
            if (IV->bCount < 0x80) {
                IV->b[IV->bCount] = id;
                IV->bPrio[IV->bCount] = (IV->serial << 8) | prio;
                IV->bCount++;
            } else {
                DBG_Assert_C(0, sb + 0x8c);
            }
        }
    } else {
        DBG_TraceColorSet_C(0xAAAAAA);
        DBG_TraceString_C(m_scr, 6, sb + 0xb0);
        DBG_TraceStringID_C(m_scr, 6, id);
        DBG_TraceString_C(m_scr, 6, sb + 0xc4);
        DBG_TraceObj_C(m_scr, 6, (OBJ*)from.m_handle);
        DBG_TraceEOL_C(m_scr, 6);
        DBG_TraceColorSet_C(0);
        long i;
        for (i = 0; i < IV->aCount; i++) {
            if (SCR_StringIDIsEqual_C(id, IV->a[i])) {
                IV->a[i] = IV->a[IV->aCount - 1];
                IV->aPrio[i] = IV->aPrio[IV->aCount - 1];
                IV->a[IV->aCount - 1].id2 = 0;
                IV->a[IV->aCount - 1].id = 0;
                IV->aPrio[IV->aCount - 1] = 0;
                IV->aCount--;
                long k;
                for (k = 0; k < nb; k++) {
                    OBJ* obj = LST_ObjectGet_C(0xe, k);
                    long mdf;
                    for (mdf = 0; mdf < 2; mdf++) {
                        OBJ* ob = OBJ_MDFGet_C(obj, 0, mdf);
                        if (ob && SCR_HasLib_C((SCR*)ob, lbl_1_bss_BA4)) {
                            SCR_tt_StringID_ cp = id;
                            Message_LIB* ml = (Message_LIB*)SCR_go_GetNativeObject((SCR*)ob);
                            ml->MSGLIB_RegisterMe();
                            ml->MSGLIB_FlagMessageNotFound(cp);
                        }
                    }
                }
            }
        }
        for (i = 0; i < IV->bCount; i++) {
            if (SCR_StringIDIsEqual_C(id, IV->b[i])) {
                IV->b[i] = IV->b[IV->bCount - 1];
                IV->bPrio[i] = IV->bPrio[IV->bCount - 1];
                IV->b[IV->bCount - 1].id2 = 0;
                IV->b[IV->bCount - 1].id = 0;
                IV->bPrio[IV->bCount - 1] = 0;
                IV->bCount--;
                long k;
                for (k = 0; k < nb; k++) {
                    OBJ* obj = LST_ObjectGet_C(0xe, k);
                    long mdf;
                    for (mdf = 0; mdf < 2; mdf++) {
                        OBJ* ob = OBJ_MDFGet_C(obj, 0, mdf);
                        if (ob && SCR_HasLib_C((SCR*)ob, lbl_1_bss_BA4)) {
                            SCR_tt_StringID_ cp = id;
                            Message_LIB* ml = (Message_LIB*)SCR_go_GetNativeObject((SCR*)ob);
                            ml->MSGLIB_RegisterMe();
                            ml->MSGLIB_FlagMessageNotFound(cp);
                        }
                    }
                }
            }
        }
    }
    if (IV->qCount != 0) {
        MsgManager_UpdateMsg();
        return 1;
    }
    return 0;
}

void RS2_MsgManager_libs::MSGLIB_ParseMessage(SCR_tt_StringID_ id, long arg) {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_MsgManager_libs::MSGLIB_RegisterMe() {
    SCR2CPP_Context ctx(m_scr);
}

long RS2_MsgManager_libs::TRIGGER_MsnManager_FirstInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_MsgManager_libs*)self)->MsnManager_FirstInit(stk);
}

#pragma dont_inline on
void RS2_MsgManager_libs::MsgManager_Base_StaticInit() {
    lbl_1_bss_BA4 = 0x4d320000 - 0x7958;
    lbl_1_bss_BA0 = (OBJ*)LOA_pt_KeySearchRealAddress(0x1c3007da, 0);
}

long RS2_MsgManager_libs::MsgManager_Base_Init(SCR* scr) {
    return 0;
}
#pragma dont_inline off

long RS2_MsgManager_libs::MsgManager_SendMessage_CB(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    SCR_tt_StringID_ id;
    SCR_vector2stringID_C((MTH_tt_Vector3*)((char*)&stk + 0x80), id);
    SCR_tt_StringID_ cp = id;
    object o;
    MsgManager_AddMsg(o, cp, *(long*)&stk);
    return 0;
}

long RS2_MsgManager_libs::TRIGGER_MsgManager_SendMessage_CB(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_MsgManager_libs*)self)->MsgManager_SendMessage_CB(stk);
}

#pragma dont_inline on
void RS2_MsgManager_libs::MsgManager_Commands_StaticInit() {
}

long RS2_MsgManager_libs::MsgManager_Commands_Init(SCR* scr) {
    return 0;
}
#pragma dont_inline off


// NONMATCHING: 94.4% universe prio-array index uses displacement form instead of lwzx/stwx with index register
void RS2_MsgManager_libs::Actor_CheckpointExchange(long* data, long mode) {
    SCR2CPP_Context ctx(m_scr);
    long k;
    if (mode != 0) {
        IV->bCount = *(long*)(SCR_go_GetUniverseInit() + 0xE2B0);
        for (k = 0; k < IV->bCount; k++) {
            IV->b[k] = *(SCR_tt_StringID_*)(SCR_go_GetUniverseInit() + 0xDCB0 + k * 8);
            IV->bPrio[k] = *(long*)(SCR_go_GetUniverseInit() + (k * 4 + 0x10000 - 0x1F50));
        }
        IV->aCount = *(long*)(SCR_go_GetUniverseInit() + 0xE8B4);
        for (k = 0; k < IV->aCount; k++) {
            IV->a[k] = *(SCR_tt_StringID_*)(SCR_go_GetUniverseInit() + 0xE2B4 + k * 8);
            IV->aPrio[k] = *(long*)(SCR_go_GetUniverseInit() + (k * 4 + 0x10000 - 0x194C));
        }
        IV->serial = *(long*)(SCR_go_GetUniverseInit() + 0xE8B8);
    } else {
        for (k = 0; k < IV->bCount; k++) {
            *(SCR_tt_StringID_*)(SCR_go_GetUniverseInit() + 0xDCB0 + k * 8) = IV->b[k];
            *(long*)(SCR_go_GetUniverseInit() + 0xE0B0 + k * 4) = IV->bPrio[k];
        }
        *(long*)(SCR_go_GetUniverseInit() + 0xE2B0) = IV->bCount;
        for (k = 0; k < IV->aCount; k++) {
            *(SCR_tt_StringID_*)(SCR_go_GetUniverseInit() + 0xE2B4 + k * 8) = IV->a[k];
            *(long*)(SCR_go_GetUniverseInit() + 0xE6B4 + k * 4) = IV->aPrio[k];
        }
        *(long*)(SCR_go_GetUniverseInit() + 0xE8B4) = IV->aCount;
        *(long*)(SCR_go_GetUniverseInit() + 0xE8B8) = IV->serial;
    }
}

long RS2_MsgManager_libs::Actor_CheckpointPersistancy() {
    SCR2CPP_Context ctx(m_scr);
    return 2;
}

#pragma dont_inline on
void RS2_MsgManager_libs::MsnManager_Checkpoints_StaticInit() {
}

long RS2_MsgManager_libs::MsnManager_Checkpoints_Init(SCR* scr) {
    return 0;
}
#pragma dont_inline off

RS2_MsgManager_libs::RS2_MsgManager_libs(SCR* scr) {
    Message_LIB::Init(scr);
    CheckPoint_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

RS2_MsgManager_libs::~RS2_MsgManager_libs() {}

void RS2_MsgManager_libs::StaticInit() {
    MsgManager_Base_StaticInit();
    MsgManager_Commands_StaticInit();
    MsnManager_Checkpoints_StaticInit();
}

void RS2_MsgManager_libs::Init(SCR* scr) {
    m_baseInit = MsgManager_Base_Init(scr);
    m_cmdInit = MsgManager_Commands_Init(scr);
    m_chkInit = MsnManager_Checkpoints_Init(scr);
}
