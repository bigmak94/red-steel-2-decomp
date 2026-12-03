#include "ai2cpp/interfaces.h"

struct MDF;
struct S_Message { long w[3]; };
struct ZDE;
long SCR_ObjMe_C();
OBJ* SCR_MainActorGet_C(long);
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
long SCR_IsValidTrigger_C(SCR_tt_Trigger_* t);
void SCR_CallTrigger_C(SCR_tt_Trigger_* t);
long SCR_StringIDIsValid_C(SCR_tt_StringID_& id);
long SCR_StringIDIsEqual_C(SCR_tt_StringID_& a, SCR_tt_StringID_& b);
void SCR_TrackStop_C(long t);
void OBJ_ControlApplySet_C(OBJ* o, long v);
void OBJ_ControlRenderSet_C(OBJ* o, long v);
long OBJ_IsApply_C(OBJ* o);
long OBJ_IsRender_C(OBJ* o);
MDF* OBJ_MDFGet_C(OBJ* o, long a, long b);
void MDF_ControlApplySet_C(MDF* m, long v);
long MDF_IsApply_C(MDF* m);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* p);
long ZDE_ZdePosOverlap_C(ZDE* z, MTH_tt_Vector3* p);
float MTH_VecSqrDistance_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
long OBJ_ListGet_C(OBJ* o);
void OBJ_ListSet_C(OBJ* o, long v);
void DBG_TraceString_C(SCR* scr, long a, char* s);

class RS2_SfxManager_libs {
public:
    void SfxManager_Fx_Launch(object, long, object, long, object, vector, vector, vector, vector, long, float, float, long);
};

struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }

// m_initVars layout (from asm): 12-byte entries at +0x474 (id, id2, arg),
// 12-byte entries at +0x4B0 (value, id, id2), flags word at +0x4EC, +0x8 flag, +0x10 persistency.
struct PUMsgA_ { SCR_tt_StringID_ id; long arg; };
struct PUMsgB_ { long value; SCR_tt_StringID_ id; };

#define PU_MDF_APPLY(a, b, v) do { MDF* mdf_ = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), a, b); if (mdf_ != 0) MDF_ControlApplySet_C(mdf_, v); } while (0)

class RS2_PickUp_Quest_libs : public SCR2CPP_BaseModel, public virtual Message_LIB, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0x10
    void* m_initVars;   // 0x14
    void* m_staticVars;   // 0x18
    long m_fnInit;   // 0x1C
    long m_cpInit;   // 0x20
    long m_msgInit;   // 0x24
    RS2_PickUp_Quest_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_PickUp_Quest_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_);
    void PickUpQuest_DeActivate();
    long PickUpQuest_FirstInit(ViD_tt_Stock_&);
    void PickUpQuest_Loop();
    void PickUpQuest_OnTaken();
    void PickUpQuest_TriggerAndMessageSending();
    bool PickUp_IsPlayerNear();
    long PickUp_Quest_Checkpoints_Init(SCR*);
    static void PickUp_Quest_Checkpoints_StaticInit();
    long PickUp_Quest_Functions_Init(SCR*);
    static void PickUp_Quest_Functions_StaticInit();
    long PickUp_Quest_MessageImplementation_Init(SCR*);
    static void PickUp_Quest_MessageImplementation_StaticInit();
    static long TRIGGER_PickUpQuest_FirstInit(void*, ViD_tt_Stock_&);
};

// PickUp_IsPlayerNear__21RS2_PickUp_Quest_libsFv
// NONMATCHING: 93.5% neg/andc bool conversion of the ZDE result must happen after the context pop
bool RS2_PickUp_Quest_libs::PickUp_IsPlayerNear() {
    SCR2CPP_Context ctx(m_scr);
    OBJ* actor = SCR_MainActorGet_C(0);
    if (actor != 0) {
        MDF* mdf = OBJ_MDFGet_C(m_obj, 0x13, 0);
        if (mdf != 0) {
            MTH_tt_Vector3 p;
            OBJ_PosGet_C(actor, &p);
            return ZDE_ZdePosOverlap_C((ZDE*)mdf, &p);
        }
        MTH_tt_Vector3 a;
        MTH_tt_Vector3 b;
        OBJ_PosGet_C(m_obj, &b);
        OBJ_PosGet_C(actor, &a);
        float d = MTH_VecSqrDistance_C(&a, &b);
        float r = *(float*)((char*)m_initVars + 4);
        return d < r * r;
    }
    return 0;
}

// PickUpQuest_TriggerAndMessageSending__21RS2_PickUp_Quest_libsFv
// NONMATCHING: 98.0% register assignment of this/loop counters differs
void RS2_PickUp_Quest_libs::PickUpQuest_TriggerAndMessageSending() {
    SCR2CPP_Context ctx(m_scr);
    long n = 0;
    long off = 0;
    for (n = 0, off = 0; n < 5; n++, off += 0xe0) {
        if (SCR_IsValidTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + off + 0x14))) {
            SCR_CallTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + off + 0x14));
        }
    }
    for (n = 0, off = 0; n < 5; n++, off += 0xc) {
        if (SCR_StringIDIsValid_C(*(SCR_tt_StringID_*)((char*)m_initVars + off + 0x474))) {
            S_Message msg = *(S_Message*)((char*)m_initVars + off + 0x474);
            ((Message_LIB*)this)->MSGLIB_SendMessage(msg);
        }
    }
}

// PickUpQuest_DeActivate__21RS2_PickUp_Quest_libsFv
void RS2_PickUp_Quest_libs::PickUpQuest_DeActivate() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)m_vars = 0;
    SCR_TrackStop_C(0);
    OBJ_ControlRenderSet_C(m_obj, 0);
    OBJ_ControlApplySet_C(m_obj, 0);
    OBJ* p = (OBJ*)*(long*)((char*)m_initVars + 8);
    if (p != 0) {
        OBJ_ControlRenderSet_C(p, 0);
    }
}

inline vector ZeroVec() { return vector(0.0f, 0.0f, 0.0f); }

// PickUpQuest_OnTaken__21RS2_PickUp_Quest_libsFv
// NONMATCHING: 60.9% vector temporaries are built and copied in a different order (copy-init elision)
void RS2_PickUp_Quest_libs::PickUpQuest_OnTaken() {
    SCR2CPP_Context ctx(m_scr);
    PickUpQuest_TriggerAndMessageSending();
    vector va = ZeroVec();
    vector vb = ZeroVec();
    vector vc = ZeroVec();
    vector vd = ZeroVec();
    ((RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e90)))->SfxManager_Fx_Launch(ObjMe(), 0x6000c, object(), -1, ObjMe(), vd, vc, vb, va, 1, 1.0f, *(float*)((char*)m_initVars + 0xc), 0);
    PickUpQuest_DeActivate();
}

// PickUpQuest_Loop__21RS2_PickUp_Quest_libsFv
void RS2_PickUp_Quest_libs::PickUpQuest_Loop() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)m_vars != 0) {
        if (PickUp_IsPlayerNear()) {
            PickUpQuest_OnTaken();
        }
    } else {
        PickUpQuest_DeActivate();
    }
}

// PickUpQuest_FirstInit__21RS2_PickUp_Quest_libsFR13ViD_tt_Stock_
long RS2_PickUp_Quest_libs::PickUpQuest_FirstInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    ((CheckPoint_LIB*)this)->Actor_UpdateDataFromLastCheckpoint(ObjMe());
    ((Message_LIB*)this)->MSGLIB_RegisterMe();
    return 0;
}

// TRIGGER_PickUpQuest_FirstInit__21RS2_PickUp_Quest_libsFPvR13ViD_tt_Stock_
long RS2_PickUp_Quest_libs::TRIGGER_PickUpQuest_FirstInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_PickUp_Quest_libs*)self)->PickUpQuest_FirstInit(stk);
}

#pragma dont_inline on
// PickUp_Quest_Functions_StaticInit__21RS2_PickUp_Quest_libsFv
void RS2_PickUp_Quest_libs::PickUp_Quest_Functions_StaticInit() {}

// PickUp_Quest_Functions_Init__21RS2_PickUp_Quest_libsFP3SCR
long RS2_PickUp_Quest_libs::PickUp_Quest_Functions_Init(SCR* scr) { return 0; }
#pragma dont_inline off


// Actor_CheckpointExchange__21RS2_PickUp_Quest_libsFPll
void RS2_PickUp_Quest_libs::Actor_CheckpointExchange(long* data, long mode) {
    SCR2CPP_Context ctx(m_scr);
    if (mode != 0) {
        OBJ_ControlApplySet_C(m_obj, (data[0] & 0x80000000) != 0);
        OBJ_ControlRenderSet_C(m_obj, (data[0] & 0x40000000) != 0);
        PU_MDF_APPLY(0x14, 0, (data[0] & 0x20000000) != 0);
        PU_MDF_APPLY(0x14, 1, (data[0] & 0x10000000) != 0);
        PU_MDF_APPLY(0x14, 2, (data[0] & 0x08000000) != 0);
        PU_MDF_APPLY(0, 0, (data[0] & 0x04000000) != 0);
        *(long*)m_vars = ((unsigned long)data[1]) >> 31;
        *(long*)((char*)m_initVars + 0x4ec) = data[1] & 0x1f;
    } else {
        if (OBJ_IsApply_C(m_obj) != 0) {
            data[0] |= 0x80000000;
        }
        if (OBJ_IsRender_C(m_obj) != 0) {
            data[0] |= 0x40000000;
        }
        {
            MDF* mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 0);
            if (mdf != 0 && MDF_IsApply_C(mdf) != 0) {
                data[0] |= 0x20000000;
            }
        }
        {
            MDF* mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 1);
            if (mdf != 0 && MDF_IsApply_C(mdf) != 0) {
                data[0] |= 0x10000000;
            }
        }
        {
            MDF* mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 2);
            if (mdf != 0 && MDF_IsApply_C(mdf) != 0) {
                data[0] |= 0x08000000;
            }
        }
        {
            MDF* mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0);
            if (mdf != 0 && MDF_IsApply_C(mdf) != 0) {
                data[0] |= 0x04000000;
            }
        }
        data[1] |= (*(long*)m_vars & 1) << 31;
        *(long*)((char*)m_initVars + 0x4ec) = *(long*)((char*)m_initVars + 0x4ec) | (*(long*)((char*)m_initVars + 0x4ec) >> 5);
        data[1] |= *(long*)((char*)m_initVars + 0x4ec) & 0x1f;
    }
}

// Actor_CheckpointPersistancy__21RS2_PickUp_Quest_libsFv
long RS2_PickUp_Quest_libs::Actor_CheckpointPersistancy() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0x10);
}


#pragma dont_inline on
// PickUp_Quest_Checkpoints_StaticInit__21RS2_PickUp_Quest_libsFv
void RS2_PickUp_Quest_libs::PickUp_Quest_Checkpoints_StaticInit() {}

// PickUp_Quest_Checkpoints_Init__21RS2_PickUp_Quest_libsFP3SCR
long RS2_PickUp_Quest_libs::PickUp_Quest_Checkpoints_Init(SCR* scr) { return 0; }
#pragma dont_inline off

// MSGLIB_DoAction__21RS2_PickUp_Quest_libsFl
void RS2_PickUp_Quest_libs::MSGLIB_DoAction(long action) {
    SCR2CPP_Context ctx(m_scr);
    switch (action) {
    case 19:
        OBJ_ControlApplySet_C(m_obj, 1);
        OBJ_ControlRenderSet_C(m_obj, 1);
        *(long*)m_vars = 1;
        break;
    case 20:
        PickUpQuest_DeActivate();
        break;
    case 11:
        OBJ_ControlApplySet_C(m_obj, 1);
        OBJ_ControlRenderSet_C(m_obj, 1);
        *(long*)m_vars = 1;
        break;
    case 12:
        PickUpQuest_DeActivate();
        break;
    case 13:
        PU_MDF_APPLY(0x14, 0, 1);
        break;
    case 14:
        PU_MDF_APPLY(0x14, 1, 1);
        break;
    case 15:
        PU_MDF_APPLY(0x14, 2, 1);
        break;
    case 16:
        PU_MDF_APPLY(0x14, 0, 0);
        break;
    case 17:
        PU_MDF_APPLY(0x14, 1, 0);
        break;
    case 18:
        PU_MDF_APPLY(0x14, 2, 0);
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
        PU_MDF_APPLY(0, 0, 1);
        break;
    case 8:
        PU_MDF_APPLY(0, 0, 0);
        break;
    case 6:
        PU_MDF_APPLY(0, 1, 1);
        break;
    case 9:
        PU_MDF_APPLY(0, 1, 0);
        break;
    case 7:
        PU_MDF_APPLY(0, 2, 1);
        break;
    case 10:
        PU_MDF_APPLY(0, 2, 0);
        break;
    default:
        DBG_TraceString_C(m_scr, 4, "Message : The given action is unrecognized for this object");
        break;
    }
}

// MSGLIB_ParseMessage__21RS2_PickUp_Quest_libsF16SCR_tt_StringID_l
// NONMATCHING: 82.4% id copy / object temporaries and register numbering differ
void RS2_PickUp_Quest_libs::MSGLIB_ParseMessage(SCR_tt_StringID_ id, long arg) {
    SCR2CPP_Context ctx(m_scr);
    long i = 0;
    long off = 0;
    for (; i < 5; i++, off += 0xc) {
        if (SCR_StringIDIsEqual_C(id, *(SCR_tt_StringID_*)((char*)m_initVars + 0x4b4 + off))) {
            if (((*(long*)((char*)m_initVars + 0x4ec)) >> i & 1) == 0 || arg != 0) {
                SCR_tt_StringID_ copy = id;
                object from = ObjMe();
                ((Message_LIB*)this)->MSGLIB_DebugReception(from, copy, *(long*)((char*)m_initVars + 0x4b0 + off), 1);
            } else {
                SCR_tt_StringID_ copy = id;
                object from = ObjMe();
                ((Message_LIB*)this)->MSGLIB_DebugReception(from, copy, *(long*)((char*)m_initVars + 0x4b0 + off), 0);
            }
            if (((*(long*)((char*)m_initVars + 0x4ec)) >> i & 1) == 0 || arg != 0) {
                *(long*)((char*)m_initVars + 0x4ec) |= (1L << (i + 5));
                this->MSGLIB_DoAction(*(long*)((char*)m_initVars + 0x4b0 + off));
            }
        }
    }
}

// MSGLIB_RegisterMe__21RS2_PickUp_Quest_libsFv
void RS2_PickUp_Quest_libs::MSGLIB_RegisterMe() {
    SCR_tt_StringID_ ids[5];
    OBJ* o;
    SCR2CPP_Context ctx(m_scr);
    long i;
    long count = 0;
    for (i = 0; i < 5; i++) {
        SCR_tt_StringID_ tmp = ((PUMsgB_*)((char*)m_initVars + 0x4b0))[i].id;
        if (((Message_LIB*)this)->MSGLIB_IsValidID(tmp)) {
            ids[count].id = ((PUMsgB_*)((char*)m_initVars + 0x4b0))[i].id.id;
            ids[count].id2 = ((PUMsgB_*)((char*)m_initVars + 0x4b0))[i].id.id2;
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

// MSGLIB_FlagMessageNotFound__21RS2_PickUp_Quest_libsF16SCR_tt_StringID_
// NONMATCHING: 95.8% flag clear emitted as andc instead of nor+and
void RS2_PickUp_Quest_libs::MSGLIB_FlagMessageNotFound(SCR_tt_StringID_ id) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 5; i++) {
        PUMsgB_* e = (PUMsgB_*)((char*)m_initVars + 0x4b0 + i * 0xc);
        if (SCR_StringIDIsEqual_C(id, e->id)) {
            long keep = ~(1L << (i + 5));
            *(long*)((char*)m_initVars + 0x4ec) = *(long*)((char*)m_initVars + 0x4ec) & keep;
        }
    }
}

#pragma dont_inline on
// PickUp_Quest_MessageImplementation_StaticInit__21RS2_PickUp_Quest_libsFv
void RS2_PickUp_Quest_libs::PickUp_Quest_MessageImplementation_StaticInit() {}

// PickUp_Quest_MessageImplementation_Init__21RS2_PickUp_Quest_libsFP3SCR
long RS2_PickUp_Quest_libs::PickUp_Quest_MessageImplementation_Init(SCR* scr) { return 0; }
#pragma dont_inline off

// __ct__21RS2_PickUp_Quest_libsFP3SCR
RS2_PickUp_Quest_libs::RS2_PickUp_Quest_libs(SCR* scr) {
    Message_LIB::Init(scr);
    CheckPoint_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

// __dt__21RS2_PickUp_Quest_libsFv
RS2_PickUp_Quest_libs::~RS2_PickUp_Quest_libs() {}

// StaticInit__21RS2_PickUp_Quest_libsFv
void RS2_PickUp_Quest_libs::StaticInit() {
    PickUp_Quest_Functions_StaticInit();
    PickUp_Quest_Checkpoints_StaticInit();
    PickUp_Quest_MessageImplementation_StaticInit();
}

// Init__21RS2_PickUp_Quest_libsFP3SCR
void RS2_PickUp_Quest_libs::Init(SCR* scr) {
    m_fnInit = PickUp_Quest_Functions_Init(scr);
    m_cpInit = PickUp_Quest_Checkpoints_Init(scr);
    m_msgInit = PickUp_Quest_MessageImplementation_Init(scr);
}
