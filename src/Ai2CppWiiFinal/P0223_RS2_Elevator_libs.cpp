#include "ai2cpp/interfaces.h"

// ---- external helpers (declared locally) ----
// size guessed from the frame layout of MSGLIB_DoAction (0x94 bytes)
struct ViD_tt_Stock_ { long w[0x25]; };
struct SCR_tt_Trigger_;
struct MDF;
struct S_Message { long a, b, c; };   // 12 bytes, passed by pointer

long SCR_ObjMe_C();
long OBJ_ListGet_C(OBJ* o);
void OBJ_ListSet_C(OBJ* o, long v);
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }
static unsigned long lbl_1_bss_7D0[3];
void* SCR_go_GetNativeObject(SCR* scr);
void* SCR_go_GetUniverseInit();
long SCR_IsValidTrigger_C(SCR_tt_Trigger_* t);
void SCR_CallTrigger_C(SCR_tt_Trigger_* t);
long SCR_StringIDIsValid_C(SCR_tt_StringID_& id);
long SCR_StringIDIsEqual_C(SCR_tt_StringID_& a, SCR_tt_StringID_& b);
void SCR_ResetStock_C(ViD_tt_Stock_* stk);
void OBJ_ControlApplySet_C(OBJ* o, long v);
void OBJ_ControlRenderSet_C(OBJ* o, long v);
long OBJ_IsApply_C(OBJ* o);
long OBJ_IsRender_C(OBJ* o);
OBJ* OBJ_MDFGet_C(OBJ* o, long a, long b);
void MDF_ControlApplySet_C(MDF* m, long v);
long MDF_IsApply_C(MDF* m);
void DBG_TraceString_C(SCR* scr, long a, char* s);
void* OBJ_GetModifier(SCR* scr, object a, object b, unsigned long c);
void Debug_Assert(SCR* scr, object o, long l, char* s);

class RS2_Mover_libs {
public:
    void Mover_GoTo(long k);
    void Mover_PlayNormal();
    void Mover_PlayReverse();
};
class RS2_DoorSimple_libs {
public:
    void DoorSimple_Open();
    void DoorSimple_Close();
};
class RS2_PlayerController_libs {
public:
    void PC_StartSynchro(float f, object o, vector a, vector b, long l1, long l2, long l3, long l4, long l5);
};
// native object with the vptr at +4 (virtual base Root at +0); slot 42 is called by FreeSwitch
class NativeObj_vt : public virtual SCR2CPP_Root {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void s04();
    virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08(); virtual void s09();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
    virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24();
    virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29();
    virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34();
    virtual void s35(); virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39();
    virtual void s40(long v);
};

// m_initVars accessors (per-elevator state block)
#define IVL(o) (*(long*)((char*)m_initVars + (o)))
#define IVF(o) (*(float*)((char*)m_initVars + (o)))

class RS2_Elevator_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB, public virtual Message_LIB {
public:
    void* m_vars;            // 0x10
    void* m_initVars;        // 0x14
    void* m_staticVars;      // 0x18
    long m_baseInit;         // 0x1C
    long m_callbacksInit;    // 0x20
    long m_checkpointsInit;  // 0x24
    long m_initCallbackInit; // 0x28
    long m_msgImplInit;      // 0x2C
    RS2_Elevator_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Elevator_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_);
    long Elevator_Base_Init(SCR*);
    static void Elevator_Base_StaticInit();
    long Elevator_Callbacks_Init(SCR*);
    static void Elevator_Callbacks_StaticInit();
    long Elevator_Checkpoints_Init(SCR*);
    static void Elevator_Checkpoints_StaticInit();
    void Elevator_CloseDoor();
    long Elevator_FirstInit(ViD_tt_Stock_&);
    void Elevator_FreeSwitch();
    void Elevator_GotoFloor(long);
    long Elevator_InitCallback_Init(SCR*);
    static void Elevator_InitCallback_StaticInit();
    long Elevator_LastInit(ViD_tt_Stock_&);
    long Elevator_MessageImplementation_Init(SCR*);
    static void Elevator_MessageImplementation_StaticInit();
    void Elevator_OpenDoor();
    void Elevator_StartSynchro();
    void Elevator_StopSynchro();
    long TExec_Elevator_GoDown(ViD_tt_Stock_&);
    long TExec_Elevator_GoNext(ViD_tt_Stock_&);
    long TExec_Elevator_GoUp(ViD_tt_Stock_&);
    long TExec_Elevator_GotoFloor(ViD_tt_Stock_&);
    long TExec_Elevator_NotifyFloor(ViD_tt_Stock_&);
    long TExec_Elevator_SyncPlayer(ViD_tt_Stock_&);
    static long TRIGGER_Elevator_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_Elevator_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Elevator_GoDown(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Elevator_GoNext(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Elevator_GoUp(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Elevator_GotoFloor(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Elevator_NotifyFloor(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Elevator_SyncPlayer(void*, ViD_tt_Stock_&);
};

// ---- Elevator_GotoFloor__17RS2_Elevator_libsFl ----
void RS2_Elevator_libs::Elevator_GotoFloor(long f) {
    SCR2CPP_Context ctx(m_scr);
    char* p = (char*)m_initVars + (f << 2);
    ((RS2_Mover_libs*)SCR_go_GetNativeObject((SCR*)IVL(0x17a8)))->Mover_GoTo(*(long*)(p + 0x8));
}

// ---- Elevator_FreeSwitch__17RS2_Elevator_libsFv ----
void RS2_Elevator_libs::Elevator_FreeSwitch() {
    SCR2CPP_Context ctx(m_scr);
    if (IVL(0x17dc) != 0) {
        ((NativeObj_vt*)SCR_go_GetNativeObject((SCR*)IVL(0x17dc)))->s40(0);
    }
}

// ---- Elevator_OpenDoor__17RS2_Elevator_libsFv ----
// NONMATCHING: 99.9% branch layout of the state test (mover block vs per-floor block) differs
void RS2_Elevator_libs::Elevator_OpenDoor() {
    SCR2CPP_Context ctx(m_scr);
    if (IVL(0x17a0) == 0) {
        if (IVL(0x17ac) != 0) {
            if (IVL(0x17b0) == 0) {
                ((RS2_Mover_libs*)SCR_go_GetNativeObject((SCR*)IVL(0x17ac)))->Mover_PlayNormal();
            } else {
                ((RS2_DoorSimple_libs*)SCR_go_GetNativeObject((SCR*)IVL(0x17ac)))->DoorSimple_Open();
            }
        }
    }
    char* p = (char*)m_initVars + (IVL(0x1790) << 2);
    if (*(long*)(p + 0x17b4) != 0) {
        if (*(long*)(p + 0x17c8) == 0) {
            ((RS2_Mover_libs*)SCR_go_GetNativeObject((SCR*)*(long*)(p + 0x17b4)))->Mover_PlayNormal();
        } else {
            ((RS2_DoorSimple_libs*)SCR_go_GetNativeObject((SCR*)*(long*)(p + 0x17b4)))->DoorSimple_Open();
        }
    }
}

// ---- Elevator_CloseDoor__17RS2_Elevator_libsFv ----
// NONMATCHING: 99.9% branch layout of the state test (mover block vs per-floor block) differs
void RS2_Elevator_libs::Elevator_CloseDoor() {
    SCR2CPP_Context ctx(m_scr);
    if (IVL(0x17a0) == 0) {
        if (IVL(0x17ac) != 0) {
            if (IVL(0x17b0) == 0) {
                ((RS2_Mover_libs*)SCR_go_GetNativeObject((SCR*)IVL(0x17ac)))->Mover_PlayReverse();
            } else {
                ((RS2_DoorSimple_libs*)SCR_go_GetNativeObject((SCR*)IVL(0x17ac)))->DoorSimple_Close();
            }
        }
    }
    char* p = (char*)m_initVars + (IVL(0x1790) << 2);
    if (*(long*)(p + 0x17b4) != 0) {
        if (*(long*)(p + 0x17c8) == 0) {
            ((RS2_Mover_libs*)SCR_go_GetNativeObject((SCR*)*(long*)(p + 0x17b4)))->Mover_PlayReverse();
        } else {
            ((RS2_DoorSimple_libs*)SCR_go_GetNativeObject((SCR*)*(long*)(p + 0x17b4)))->DoorSimple_Close();
        }
    }
}

// ---- Elevator_StartSynchro__17RS2_Elevator_libsFv ----
void RS2_Elevator_libs::Elevator_StartSynchro() {
    SCR2CPP_Context ctx(m_scr);
    IVL(0x17e0) = 1;
    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(
        *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e70)))
        ->PC_StartSynchro(0.5f, *(object*)((char*)m_initVars + 0x40), vector(0.0f, 0.0f, 0.0f),
                          vector(0.0f, 0.0f, 0.0f), 1, 1, 0, 0, 0);
}

// ---- Elevator_StopSynchro__17RS2_Elevator_libsFv ----
void RS2_Elevator_libs::Elevator_StopSynchro() {
    SCR2CPP_Context ctx(m_scr);
    if (IVL(0x40) != 0) {
        if (IVL(0x17e0) != 0) {
            IVL(0x17e0) = 0;
        }
    }
}

// ---- Elevator_Base_StaticInit__17RS2_Elevator_libsFv / Elevator_Base_Init (defined at end of file) ----

// ---- TExec_Elevator_SyncPlayer__17RS2_Elevator_libsFR13ViD_tt_Stock_ ----
long RS2_Elevator_libs::TExec_Elevator_SyncPlayer(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (IVL(0x40) != 0) {
        Elevator_StartSynchro();
    }
    return 1;
}

// ---- TExec_Elevator_GotoFloor__17RS2_Elevator_libsFR13ViD_tt_Stock_ ----
long RS2_Elevator_libs::TExec_Elevator_GotoFloor(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)&stk > -1) {
        if (*(long*)&stk < IVL(0x1798)) {
            if (*(long*)&stk != IVL(0x1790)) {
                IVL(0x1794) = *(long*)&stk;
                if (IVL(0x1794) > IVL(0x1790)) {
                    IVL(0x17a4) = 0;
                } else {
                    IVL(0x17a4) = 1;
                }
                if (IVL(0x17a0) == 0) {
                    Elevator_CloseDoor();
                    IVL(0x17a0) = 2;
                    IVF(0x179c) = IVF(0x38);
                } else {
                    Elevator_GotoFloor(IVL(0x1794));
                }
            } else {
                Elevator_OpenDoor();
            }
        }
    }
    return 0;
}

// ---- TExec_Elevator_NotifyFloor__17RS2_Elevator_libsFR13ViD_tt_Stock_ ----
// NONMATCHING: 91.6% loop address arithmetic order and stock pointer register allocation differ
long RS2_Elevator_libs::TExec_Elevator_NotifyFloor(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)&stk > -1) {
        if (*(long*)&stk < IVL(0x1798)) {
            IVL(0x1790) = *(long*)&stk;
            if (IVL(0x1790) == IVL(0x1794)) {
                IVL(0x17a0) = 1;
                IVF(0x179c) = IVF(0x3c);
            }
            for (long k = 0, off = 0; k < 5; k++, off += 0xe0) {
                if (SCR_IsValidTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + IVL(0x1790) * 0x460 + off + 0x1b0)) != 0) {
                    SCR_CallTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + IVL(0x1790) * 0x460 + off + 0x1b0));
                }
            }
            for (long k = 0, off = 0; k < 5; k++, off += 0xc) {
                if (SCR_StringIDIsValid_C(*(SCR_tt_StringID_*)((char*)m_initVars + IVL(0x1790) * 0x3c + off + 0x84)) != 0) {
                    S_Message msg = *(S_Message*)((char*)m_initVars + IVL(0x1790) * 0x3c + off + 0x84);
                    ((Message_LIB*)this)->MSGLIB_SendMessage(msg);
                }
            }
        }
    }
    return 0;
}

// ---- TExec_Elevator_GoNext__17RS2_Elevator_libsFR13ViD_tt_Stock_ ----
long RS2_Elevator_libs::TExec_Elevator_GoNext(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (IVL(0x17a0) == 0) {
        if (IVL(0x17a4) == 0) {
            if (IVL(0x1790) + 1 < IVL(0x1798)) {
                *(long*)&stk = IVL(0x1790) + 1;
            } else {
                *(long*)&stk = IVL(0x1790) - 1;
            }
        } else {
            if (IVL(0x1790) - 1 > -1) {
                *(long*)&stk = IVL(0x1790) - 1;
            } else {
                *(long*)&stk = IVL(0x1790) + 1;
            }
        }
        TExec_Elevator_GotoFloor(stk);
    }
    return 0;
}

// ---- TExec_Elevator_GoUp__17RS2_Elevator_libsFR13ViD_tt_Stock_ ----
long RS2_Elevator_libs::TExec_Elevator_GoUp(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (IVL(0x17a0) == 0) {
        long n = IVL(0x1790) + 1;
        if (n < IVL(0x1798)) {
            *(long*)&stk = n;
            TExec_Elevator_GotoFloor(stk);
        }
    }
    return 0;
}

// ---- TExec_Elevator_GoDown__17RS2_Elevator_libsFR13ViD_tt_Stock_ ----
long RS2_Elevator_libs::TExec_Elevator_GoDown(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (IVL(0x17a0) == 0) {
        long n = IVL(0x1790) - 1;
        if (n > -1) {
            *(long*)&stk = n;
            TExec_Elevator_GotoFloor(stk);
        }
    }
    return 0;
}

// ---- TRIGGER_* thunks (tail calls) ----
long RS2_Elevator_libs::TRIGGER_TExec_Elevator_SyncPlayer(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Elevator_libs*)self)->TExec_Elevator_SyncPlayer(stk);
}
long RS2_Elevator_libs::TRIGGER_TExec_Elevator_GotoFloor(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Elevator_libs*)self)->TExec_Elevator_GotoFloor(stk);
}
long RS2_Elevator_libs::TRIGGER_TExec_Elevator_NotifyFloor(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Elevator_libs*)self)->TExec_Elevator_NotifyFloor(stk);
}
long RS2_Elevator_libs::TRIGGER_TExec_Elevator_GoNext(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Elevator_libs*)self)->TExec_Elevator_GoNext(stk);
}
long RS2_Elevator_libs::TRIGGER_TExec_Elevator_GoUp(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Elevator_libs*)self)->TExec_Elevator_GoUp(stk);
}
long RS2_Elevator_libs::TRIGGER_TExec_Elevator_GoDown(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Elevator_libs*)self)->TExec_Elevator_GoDown(stk);
}

// ---- MSGLIB_ParseMessage__17RS2_Elevator_libsF16SCR_tt_StringID_l ----
// NONMATCHING: 98.3% register allocation of loop counters and this/arg differ
void RS2_Elevator_libs::MSGLIB_ParseMessage(SCR_tt_StringID_ id, long arg) {
    SCR2CPP_Context ctx(m_scr);
    for (long k = 0, off = 0; k < 5; k++, off += 0xc) {
        if (SCR_StringIDIsEqual_C(id, *(SCR_tt_StringID_*)((char*)m_initVars + off + 0x48)) != 0) {
            if (((IVL(0x80) >> k) & 1) != 0 && arg == 0) {
                ((Message_LIB*)this)->MSGLIB_DebugReception(ObjMe(), id, *(long*)((char*)m_initVars + off + 0x44), 0);
            } else {
                ((Message_LIB*)this)->MSGLIB_DebugReception(ObjMe(), id, *(long*)((char*)m_initVars + off + 0x44), 1);
            }
            if (((IVL(0x80) >> k) & 1) == 0 || arg != 0) {
                IVL(0x80) |= (1L << k);
                MSGLIB_DoAction(*(long*)((char*)m_initVars + off + 0x44));
            }
        }
    }
}

// ---- MSGLIB_RegisterMe__17RS2_Elevator_libsFv ----
// NONMATCHING: 98.9% loop counter register allocation differs
struct ElMsg_ { long arg; SCR_tt_StringID_ id; };
void RS2_Elevator_libs::MSGLIB_RegisterMe() {
    SCR_tt_StringID_ ids[5];
    OBJ* o;
    SCR2CPP_Context ctx(m_scr);
    long i;
    long count = 0;
    for (i = 0; i < 5; i++) {
        SCR_tt_StringID_ tmp = ((ElMsg_*)((char*)m_initVars + 0x44))[i].id;
        if (((Message_LIB*)this)->MSGLIB_IsValidID(tmp)) {
            ids[count].id = ((ElMsg_*)((char*)m_initVars + 0x44))[i].id.id;
            ids[count].id2 = ((ElMsg_*)((char*)m_initVars + 0x44))[i].id.id2;
            count++;
        }
    }
    if (count != 0) {
        o = m_obj;
        OBJ_ListSet_C(o, (long)OBJ_ListGet_C(o) | 0x4000);
        object from;
        *(long*)&from = SCR_ObjMe_C();
        ((Message_LIB*)this)->MSGLIB_CheckMessages(from, ids, count);
    }
}

// ---- MSGLIB_FlagMessageNotFound__17RS2_Elevator_libsF16SCR_tt_StringID_ ----
// NONMATCHING: 99.1% mask register allocation differs (nor/and order)
void RS2_Elevator_libs::MSGLIB_FlagMessageNotFound(SCR_tt_StringID_ id) {
    SCR2CPP_Context ctx(m_scr);
    for (long k = 0; k < 5; k++) {
        if (SCR_StringIDIsEqual_C(id, *(SCR_tt_StringID_*)((char*)m_initVars + 0x48 + 12 * k)) != 0) {
            long nm = (1L << k);
            nm = ~nm;
            IVL(0x80) = nm & IVL(0x80);
        }
    }
}

// ---- Actor_CheckpointPersistancy__17RS2_Elevator_libsFv ----
long RS2_Elevator_libs::Actor_CheckpointPersistancy() {
    SCR2CPP_Context ctx(m_scr);
    long rv = IVL(0);
    return rv;
}

// ---- Elevator_LastInit__17RS2_Elevator_libsFR13ViD_tt_Stock_ ----
long RS2_Elevator_libs::Elevator_LastInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    ((CheckPoint_LIB*)this)->Actor_UpdateDataFromLastCheckpoint(ObjMe());
    ((Message_LIB*)this)->MSGLIB_RegisterMe();
    return 0;
}

// ---- TRIGGER_Elevator_LastInit__17RS2_Elevator_libsFPvR13ViD_tt_Stock_ ----
long RS2_Elevator_libs::TRIGGER_Elevator_LastInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Elevator_libs*)self)->Elevator_LastInit(stk);
}

// ---- __ct__17RS2_Elevator_libsFP3SCR ----
RS2_Elevator_libs::RS2_Elevator_libs(SCR* scr) {
    CheckPoint_LIB::Init(scr);
    Message_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

// ---- __dt__17RS2_Elevator_libsFv ----
RS2_Elevator_libs::~RS2_Elevator_libs() {}

// ---- StaticInit__17RS2_Elevator_libsFv ----
void RS2_Elevator_libs::StaticInit() {
    Elevator_Base_StaticInit();
    Elevator_Callbacks_StaticInit();
    Elevator_Checkpoints_StaticInit();
    Elevator_InitCallback_StaticInit();
    Elevator_MessageImplementation_StaticInit();
}

// ---- Init__17RS2_Elevator_libsFP3SCR ----
void RS2_Elevator_libs::Init(SCR* scr) {
    m_baseInit = Elevator_Base_Init(scr);
    m_callbacksInit = Elevator_Callbacks_Init(scr);
    m_checkpointsInit = Elevator_Checkpoints_Init(scr);
    m_initCallbackInit = Elevator_InitCallback_Init(scr);
    m_msgImplInit = Elevator_MessageImplementation_Init(scr);
}

// ---- Elevator_InitCallback_StaticInit__17RS2_Elevator_libsFv ----
void RS2_Elevator_libs::Elevator_InitCallback_StaticInit() {
    unsigned long* p = (unsigned long*)&lbl_1_bss_7D0;
    p[2] = 0x1d3001c5;
    p[1] = 0x1d30062b;
    p[0] = 0x0e303229;
}

// ---- Elevator_FirstInit__17RS2_Elevator_libsFR13ViD_tt_Stock_ ----
static char str_7488[] =
    "Elevator : elevator object is not a mover !\0"
    "Elevator : elevator's door object is not a mover neither a simple door !\0\0\0\0"
    "Elevator : floor's door object is not a mover neither a simple door !\0\0\0"
    "Elevator : switch object is not an actionnable !";

// NONMATCHING: 95.5% loop strength reduction (k<<2 kept as induction var) and extra saved register
long RS2_Elevator_libs::Elevator_FirstInit(ViD_tt_Stock_& stk) {
    char* str;
    unsigned long* keys = lbl_1_bss_7D0;
    str = str_7488;
    SCR2CPP_Context ctx(m_scr);
    IVL(0x17a8) = (long)OBJ_GetModifier(m_scr, *(object*)&m_obj, *(object*)((char*)m_initVars + 4), keys[2]);
    Debug_Assert(m_scr, *(object*)&m_obj, IVL(0x17a8), str + 0);
    if (IVL(0x1c) != 0) {
        IVL(0x17ac) = (long)OBJ_GetModifier(m_scr, *(object*)&m_obj, *(object*)((char*)m_initVars + 0x1c), keys[2]);
        if (IVL(0x17ac) != 0) {
            IVL(0x17b0) = 0;
        } else {
            IVL(0x17ac) = (long)OBJ_GetModifier(m_scr, *(object*)&m_obj, *(object*)((char*)m_initVars + 0x1c), keys[1]);
            if (IVL(0x17ac) != 0) {
                IVL(0x17b0) = 1;
            } else {
                Debug_Assert(m_scr, *(object*)&m_obj, IVL(0x17a8), str + 0x2c);
            }
        }
    }
    for (long k = 0; k < 5; k++) {
        if (*(long*)((char*)m_initVars + (k << 2) + 0x8) == -1) {
            break;
        }
        IVL(0x1798) = IVL(0x1798) + 1;
        if (*(long*)((char*)m_initVars + (k << 2) + 0x20) != 0) {
            *(long*)((char*)m_initVars + (k << 2) + 0x17b4) = (long)OBJ_GetModifier(m_scr, *(object*)&m_obj, *(object*)((char*)m_initVars + (k << 2) + 0x20), keys[2]);
            if (*(long*)((char*)m_initVars + (k << 2) + 0x17b4) != 0) {
                *(long*)((char*)m_initVars + (k << 2) + 0x17c8) = 0;
            } else {
                *(long*)((char*)m_initVars + (k << 2) + 0x17b4) = (long)OBJ_GetModifier(m_scr, *(object*)&m_obj, *(object*)((char*)m_initVars + (k << 2) + 0x20), keys[1]);
                if (*(long*)((char*)m_initVars + (k << 2) + 0x17b4) != 0) {
                    *(long*)((char*)m_initVars + (k << 2) + 0x17c8) = 1;
                } else {
                    Debug_Assert(m_scr, *(object*)&m_obj, IVL(0x17a8), str + 0x78);
                }
            }
        }
    }
    if (IVL(0x34) != 0) {
        IVL(0x17dc) = (long)OBJ_GetModifier(m_scr, *(object*)&m_obj, *(object*)((char*)m_initVars + 0x34), keys[0]);
        Debug_Assert(m_scr, *(object*)&m_obj, IVL(0x17dc), str + 0xc0);
    }
    return 0;
}

long RS2_Elevator_libs::TRIGGER_Elevator_FirstInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Elevator_libs*)self)->Elevator_FirstInit(stk);
}

// ---- MSGLIB_DoAction__17RS2_Elevator_libsFl ----
void RS2_Elevator_libs::MSGLIB_DoAction(long action) {
    SCR2CPP_Context ctx(m_scr);
    ViD_tt_Stock_ stk;
    SCR_ResetStock_C(&stk);
    switch ((unsigned long)action) {
    case 21:
        TExec_Elevator_GoNext(stk);
        break;
    case 19:
        TExec_Elevator_GoUp(stk);
        break;
    case 20:
        TExec_Elevator_GoDown(stk);
        break;
    case 22:
        Elevator_GotoFloor(0);
        break;
    case 23:
        Elevator_GotoFloor(1);
        break;
    case 24:
        Elevator_GotoFloor(2);
        break;
    case 25:
        Elevator_GotoFloor(3);
        break;
    case 26:
        Elevator_GotoFloor(4);
        break;
    case 11:
        OBJ_ControlApplySet_C(m_obj, 1);
        OBJ_ControlRenderSet_C(m_obj, 1);
        break;
    case 12:
        OBJ_ControlApplySet_C(m_obj, 0);
        OBJ_ControlRenderSet_C(m_obj, 0);
        break;
    case 13:
        { MDF* m = (MDF*)OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 0); if (m != 0) MDF_ControlApplySet_C(m, 1); }
        break;
    case 14:
        { MDF* m = (MDF*)OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 1); if (m != 0) MDF_ControlApplySet_C(m, 1); }
        break;
    case 15:
        { MDF* m = (MDF*)OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 2); if (m != 0) MDF_ControlApplySet_C(m, 1); }
        break;
    case 16:
        { MDF* m = (MDF*)OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 0); if (m != 0) MDF_ControlApplySet_C(m, 0); }
        break;
    case 17:
        { MDF* m = (MDF*)OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 1); if (m != 0) MDF_ControlApplySet_C(m, 0); }
        break;
    case 18:
        { MDF* m = (MDF*)OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 2); if (m != 0) MDF_ControlApplySet_C(m, 0); }
        break;
    case 3:
        OBJ_ControlRenderSet_C(m_obj, 1);
        break;
    case 4:
        OBJ_ControlRenderSet_C(m_obj, 0);
        break;
    case 1:
        OBJ_ControlApplySet_C(m_obj, 1);
        break;
    case 2:
        OBJ_ControlApplySet_C(m_obj, 0);
        break;
    case 5:
        { MDF* m = (MDF*)OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0); if (m != 0) MDF_ControlApplySet_C(m, 1); }
        break;
    case 8:
        { MDF* m = (MDF*)OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0); if (m != 0) MDF_ControlApplySet_C(m, 0); }
        break;
    case 6:
        { MDF* m = (MDF*)OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1); if (m != 0) MDF_ControlApplySet_C(m, 1); }
        break;
    case 9:
        { MDF* m = (MDF*)OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1); if (m != 0) MDF_ControlApplySet_C(m, 0); }
        break;
    case 7:
        { MDF* m = (MDF*)OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2); if (m != 0) MDF_ControlApplySet_C(m, 1); }
        break;
    case 10:
        { MDF* m = (MDF*)OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2); if (m != 0) MDF_ControlApplySet_C(m, 0); }
        break;
    case 0:
    default:
        DBG_TraceString_C(m_scr, 4, (char*)"Message : The given action is unrecognized for this object");
        break;
    }
}

// ---- Actor_CheckpointExchange__17RS2_Elevator_libsFPll ----
void RS2_Elevator_libs::Actor_CheckpointExchange(long* data, long mode) {
    SCR2CPP_Context ctx(m_scr);
    if (mode != 0) {
        OBJ_ControlApplySet_C(m_obj, (data[0] & 0x80000000) != 0);
        OBJ_ControlRenderSet_C(m_obj, (data[0] & 0x40000000) != 0);
        {
            MDF* m = (MDF*)OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 0);
            if (m != 0) MDF_ControlApplySet_C(m, (data[0] & 0x20000000) != 0);
        }
        {
            MDF* m = (MDF*)OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 1);
            if (m != 0) MDF_ControlApplySet_C(m, (data[0] & 0x10000000) != 0);
        }
        {
            MDF* m = (MDF*)OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 2);
            if (m != 0) MDF_ControlApplySet_C(m, (data[0] & 0x08000000) != 0);
        }
        {
            MDF* m = (MDF*)OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0);
            if (m != 0) MDF_ControlApplySet_C(m, (data[0] & 0x04000000) != 0);
        }
        {
            MDF* m = (MDF*)OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1);
            if (m != 0) MDF_ControlApplySet_C(m, (data[0] & 0x02000000) != 0);
        }
        {
            MDF* m = (MDF*)OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2);
            if (m != 0) MDF_ControlApplySet_C(m, (data[0] & 0x01000000) != 0);
        }
        IVL(0x1790) = (unsigned long)data[1] >> 29;
        IVL(0x1794) = ((unsigned long)data[1] >> 26) & 7;
        IVL(0x17a0) = ((unsigned long)data[1] >> 24) & 3;
        IVL(0x17a4) = ((unsigned long)data[1] >> 23) & 1;
        IVF(0x179c) = (float)(long)(((unsigned long)data[1] >> 7) & 0xffff);
        IVL(0x80) = data[1] & 0x1f;
    } else {
        if (OBJ_IsApply_C(m_obj) != 0) {
            data[0] |= 0x80000000;
        }
        if (OBJ_IsRender_C(m_obj) != 0) {
            data[0] |= 0x40000000;
        }
        {
            MDF* m = (MDF*)OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 0);
            if (m != 0 && MDF_IsApply_C(m) != 0) data[0] |= 0x20000000;
        }
        {
            MDF* m = (MDF*)OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 1);
            if (m != 0 && MDF_IsApply_C(m) != 0) data[0] |= 0x10000000;
        }
        {
            MDF* m = (MDF*)OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 2);
            if (m != 0 && MDF_IsApply_C(m) != 0) data[0] |= 0x08000000;
        }
        {
            MDF* m = (MDF*)OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0);
            if (m != 0 && MDF_IsApply_C(m) != 0) data[0] |= 0x04000000;
        }
        {
            MDF* m = (MDF*)OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1);
            if (m != 0 && MDF_IsApply_C(m) != 0) data[0] |= 0x02000000;
        }
        {
            MDF* m = (MDF*)OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2);
            if (m != 0 && MDF_IsApply_C(m) != 0) data[0] |= 0x01000000;
        }
        data[1] |= (IVL(0x1790) & 7) << 29;
        data[1] |= (IVL(0x1794) & 7) << 26;
        data[1] |= (IVL(0x17a0) & 3) << 24;
        data[1] |= (IVL(0x17a4) & 1) << 23;
        data[1] |= ((long)IVF(0x179c) & 0xffff) << 7;
        data[1] |= IVL(0x80) & 0x1f;
    }
}

// ---- Empty / constant helpers: defined last so they are not inlined into their callers ----
void RS2_Elevator_libs::Elevator_Base_StaticInit() {}
long RS2_Elevator_libs::Elevator_Base_Init(SCR*) { return 0; }
void RS2_Elevator_libs::Elevator_Callbacks_StaticInit() {}
long RS2_Elevator_libs::Elevator_Callbacks_Init(SCR*) { return 0; }
void RS2_Elevator_libs::Elevator_Checkpoints_StaticInit() {}
long RS2_Elevator_libs::Elevator_Checkpoints_Init(SCR*) { return 0; }
long RS2_Elevator_libs::Elevator_InitCallback_Init(SCR*) { return 0; }
void RS2_Elevator_libs::Elevator_MessageImplementation_StaticInit() {}
long RS2_Elevator_libs::Elevator_MessageImplementation_Init(SCR*) { return 0; }
