#include "ai2cpp/interfaces.h"
#pragma warning off (10184)

// Engine helpers (declared locally; only the mangled signatures matter)
struct MDF;
struct GRP;
long SCR_IsValidTrigger_C(SCR_tt_Trigger_*);
void SCR_CallTrigger_C(SCR_tt_Trigger_*);
long SCR_StringIDIsValid_C(SCR_tt_StringID_&);
long SCR_StringIDIsEqual_C(SCR_tt_StringID_&, SCR_tt_StringID_&);
long SCR_ObjMe_C();
MDF* OBJ_MDFGet_C(OBJ*, long, long);
void OBJ_ControlApplySet_C(OBJ*, long);
void OBJ_ControlRenderSet_C(OBJ*, long);
long OBJ_IsApply_C(OBJ*);
long OBJ_IsRender_C(OBJ*);
long OBJ_ListGet_C(OBJ*);
void OBJ_ListSet_C(OBJ*, long);
long GRP_ObjGetCount_C(GRP*);
OBJ* GRP_ObjGetByRank_C(GRP*, long);
long SCR_IsModel_C(SCR*, unsigned long);
void* SCR_go_GetNativeObject(SCR*);
void MDF_ControlApplySet_C(MDF*, long);
long MDF_IsApply_C(MDF*);
void DBG_TraceString_C(SCR*, long, char*);

// Object handle built from SCR_ObjMe_C() inside the call argument (see docs/DISCOVERIES.md)
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }

class RS2_Breakable_libs {
public:
    void Breakable_GotoFinalChange();
};

struct S_Message { long a, b, c; };   // 12 bytes, passed by pointer (same layout as id + arg)

struct BD_ActionEntry {
    long action;
    SCR_tt_StringID_ id;
};

static unsigned long lbl_1_bss_7E0;

class RS2_BigDestroyablePrefab_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB, public virtual Message_LIB {
public:
    void* m_vars;   // 0x10
    void* m_initVars;   // 0x14
    void* m_staticVars;   // 0x18
    long m_init1C;   // 0x1C
    long m_init20;   // 0x20
    long m_init24;   // 0x24
    long m_init28;   // 0x28
    long m_init2C;   // 0x2C
    long m_init30;   // 0x30
    RS2_BigDestroyablePrefab_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_BigDestroyablePrefab_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_);
    long BigDestroyablePrefab_Callbacks_Init(SCR*);
    static void BigDestroyablePrefab_Callbacks_StaticInit();
    long BigDestroyablePrefab_Checkpoints_Init(SCR*);
    static void BigDestroyablePrefab_Checkpoints_StaticInit();
    long BigDestroyablePrefab_Functions_Init(SCR*);
    static void BigDestroyablePrefab_Functions_StaticInit();
    long BigDestroyablePrefab_InitCallback_Init(SCR*);
    static void BigDestroyablePrefab_InitCallback_StaticInit();
    long BigDestroyablePrefab_MessageImplementation_Init(SCR*);
    static void BigDestroyablePrefab_MessageImplementation_StaticInit();
    long BigDestroyablePrefab_Public_Init(SCR*);
    static void BigDestroyablePrefab_Public_StaticInit();
    long BigDestroyable_Destroy_CB(ViD_tt_Stock_&);
    void BigDestroyable_Destroy();
    void BigDestroyable_Destroyed();
    long BigDestroyable_FirstInit(ViD_tt_Stock_&);
    static long TRIGGER_BigDestroyable_Destroy_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_BigDestroyable_FirstInit(void*, ViD_tt_Stock_&);
};

// NONMATCHING: 88.7% stack frame and register allocation of the two loops differ (extra 0x10 frame in original)
void RS2_BigDestroyablePrefab_libs::BigDestroyable_Destroy() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0x3f4) == 0) {
        *(long*)((char*)m_initVars + 0x3f4) = 1;
        long off = 0;
        long i = 0;
        for (; i < 4; i++) {
            if (SCR_IsValidTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + 4 + off))) {
                SCR_CallTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + 4 + off));
            }
            off += 0xe0;
        }
        S_Message m;
        i = 0;
        off = 0;
        for (; i < 4; i++) {
            SCR_tt_StringID_* sid = (SCR_tt_StringID_*)((char*)m_initVars + 0x384 + off);
            if (SCR_StringIDIsValid_C(*sid)) {
                unsigned long a = sid->id;
                m.b = sid->id2;
                m.a = a;
                m.c = *(long*)((char*)m_initVars + 0x38c + off);
                ((Message_LIB*)this)->MSGLIB_SendMessage(m);
            }
            off += 0xc;
        }
    }
}

void RS2_BigDestroyablePrefab_libs::BigDestroyable_Destroyed() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0x3f4) != 0) {
        GRP* grp = (GRP*)OBJ_MDFGet_C(m_obj, 4, 0);
        if (grp != 0) {
            long n = GRP_ObjGetCount_C(grp);
            for (long i = 0; i < n; i++) {
                OBJ* o = GRP_ObjGetByRank_C(grp, i);
                if (o != 0) {
                    SCR* scr = (SCR*)OBJ_MDFGet_C(o, 0, 0);
                    if (scr != 0) {
                        if (SCR_IsModel_C(scr, lbl_1_bss_7E0)) {
                            ((RS2_Breakable_libs*)SCR_go_GetNativeObject(scr))->Breakable_GotoFinalChange();
                        }
                    }
                }
            }
        }
    }
}

long RS2_BigDestroyablePrefab_libs::BigDestroyable_Destroy_CB(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    BigDestroyable_Destroy();
    return 0;
}

long RS2_BigDestroyablePrefab_libs::TRIGGER_BigDestroyable_Destroy_CB(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_BigDestroyablePrefab_libs*)self)->BigDestroyable_Destroy_CB(stk);
}

void RS2_BigDestroyablePrefab_libs::Actor_CheckpointExchange(long* data, long mode) {
    SCR2CPP_Context ctx(m_scr);
    if (mode != 0) {
        OBJ_ControlApplySet_C(m_obj, (data[0] & 0x80000000UL) != 0);
        OBJ_ControlRenderSet_C(m_obj, (data[0] & 0x40000000UL) != 0);
        MDF* mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 0);
        if (mdf != 0) {
            MDF_ControlApplySet_C(mdf, (data[0] & 0x20000000UL) != 0);
        }
        mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0);
        if (mdf != 0) {
            MDF_ControlApplySet_C(mdf, (data[0] & 0x10000000UL) != 0);
        }
        *(long*)((char*)m_initVars + 0x3f4) = (unsigned long)data[1] >> 31;
        *(long*)((char*)m_initVars + 0x3f0) = data[1] & 0x1f;
        goto END;
    }
    if (OBJ_IsApply_C(m_obj)) {
        data[0] |= 0x80000000UL;
    }
    if (OBJ_IsRender_C(m_obj)) {
        data[0] |= 0x40000000UL;
    }
    MDF* mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 0);
    if (mdf != 0) {
        if (MDF_IsApply_C(mdf)) {
            data[0] |= 0x20000000UL;
        }
    }
    mdf = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0);
    if (mdf != 0) {
        if (MDF_IsApply_C(mdf)) {
            data[0] |= 0x10000000UL;
        }
    }
    data[1] |= (*(long*)((char*)m_initVars + 0x3f4) & 1) << 31;
    *(long*)((char*)m_initVars + 0x3f0) |= *(long*)((char*)m_initVars + 0x3f0) >> 5;
    data[1] |= *(long*)((char*)m_initVars + 0x3f0) & 0x1f;
END:
    ;
}

long RS2_BigDestroyablePrefab_libs::Actor_CheckpointPersistancy() {
    SCR2CPP_Context ctx(m_scr);
    long rv = *(long*)m_initVars;
    return rv;
}

void RS2_BigDestroyablePrefab_libs::MSGLIB_DoAction(long action) {
    SCR2CPP_Context ctx(m_scr);
    switch (action) {
    case 7:
        OBJ_ControlApplySet_C(m_obj, 1);
        OBJ_ControlRenderSet_C(m_obj, 1);
        break;
    case 8:
        OBJ_ControlApplySet_C(m_obj, 0);
        OBJ_ControlRenderSet_C(m_obj, 0);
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
    case 11:
        BigDestroyable_Destroy();
        break;
    default:
        DBG_TraceString_C(m_scr, 4, "Message : The given action is unrecognized for this object");
        break;
    }
}

// NONMATCHING: 73% original keeps address-taken temporaries and the constant 1 in registers across the loop
void RS2_BigDestroyablePrefab_libs::MSGLIB_ParseMessage(SCR_tt_StringID_ id, long arg) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 5; i++) {
        BD_ActionEntry* e = (BD_ActionEntry*)((char*)m_initVars + 0x3b4 + i * 0xc);
        if (SCR_StringIDIsEqual_C(id, e->id)) {
            long bit = (*(long*)((char*)m_initVars + 0x3f0) >> i) & 1;
            if (bit == 0) {
                goto A;
            }
            if (arg == 0) {
                goto B;
            }
        A:
            {
                SCR_tt_StringID_ c1 = id;
                MSGLIB_DebugReception(ObjMe(), c1, e->action, 1);
            }
            goto C;
        B:
            {
                SCR_tt_StringID_ c2 = id;
                MSGLIB_DebugReception(ObjMe(), c2, e->action, 0);
            }
        C:
            bit = (*(long*)((char*)m_initVars + 0x3f0) >> i) & 1;
            if (bit == 0) {
                goto D;
            }
            if (arg == 0) {
                continue;
            }
        D:
            *(long*)((char*)m_initVars + 0x3f0) |= 1 << (i + 5);
            MSGLIB_DoAction(e->action);
        }
    }
}

// NONMATCHING: 83% register allocation and local layout of the id array differ
void RS2_BigDestroyablePrefab_libs::MSGLIB_RegisterMe() {
    SCR2CPP_Context ctx(m_scr);
    SCR_tt_StringID_ ids[5];
    long n = 0;
    for (long i = 0; i < 5; i++) {
        BD_ActionEntry* e = (BD_ActionEntry*)((char*)m_initVars + 0x3b4 + i * 0xc);
        SCR_tt_StringID_ tmp = e->id;
        if (MSGLIB_IsValidID(tmp)) {
            ids[n].id = e->id.id;
            ids[n].id2 = e->id.id2;
            n++;
        }
    }
    if (n != 0) {
        OBJ* o = m_obj;
        OBJ_ListSet_C(o, OBJ_ListGet_C(o) | 0x4000);
        object me = ObjFromHandle(SCR_ObjMe_C());
        ((Message_LIB*)this)->MSGLIB_CheckMessages(me, ids, n);
    }
}

void RS2_BigDestroyablePrefab_libs::MSGLIB_FlagMessageNotFound(SCR_tt_StringID_ id) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 5; i++) {
        BD_ActionEntry* e = (BD_ActionEntry*)((char*)m_initVars + 0x3b4 + i * 0xc);
        if (SCR_StringIDIsEqual_C(id, e->id)) {
            *(long*)((char*)m_initVars + 0x3f0) &= ~(1 << (i + 5));
        }
    }
}

long RS2_BigDestroyablePrefab_libs::BigDestroyable_FirstInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    object me = ObjFromHandle(SCR_ObjMe_C());
    ((CheckPoint_LIB*)this)->Actor_UpdateDataFromLastCheckpoint(me);
    if (*(long*)((char*)m_initVars + 0x3f4) != 0) {
        BigDestroyable_Destroyed();
    }
    MSGLIB_RegisterMe();
    return 0;
}

long RS2_BigDestroyablePrefab_libs::TRIGGER_BigDestroyable_FirstInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_BigDestroyablePrefab_libs*)self)->BigDestroyable_FirstInit(stk);
}

RS2_BigDestroyablePrefab_libs::RS2_BigDestroyablePrefab_libs(SCR* scr) {
    CheckPoint_LIB::Init(scr);
    Message_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

RS2_BigDestroyablePrefab_libs::~RS2_BigDestroyablePrefab_libs() {}

void RS2_BigDestroyablePrefab_libs::StaticInit() {
    BigDestroyablePrefab_Functions_StaticInit();
    BigDestroyablePrefab_Callbacks_StaticInit();
    BigDestroyablePrefab_Checkpoints_StaticInit();
    BigDestroyablePrefab_MessageImplementation_StaticInit();
    BigDestroyablePrefab_InitCallback_StaticInit();
    BigDestroyablePrefab_Public_StaticInit();
}

void RS2_BigDestroyablePrefab_libs::Init(SCR* scr) {
    m_init1C = BigDestroyablePrefab_Functions_Init(scr);
    m_init20 = BigDestroyablePrefab_Callbacks_Init(scr);
    m_init24 = BigDestroyablePrefab_Checkpoints_Init(scr);
    m_init28 = BigDestroyablePrefab_MessageImplementation_Init(scr);
    m_init2C = BigDestroyablePrefab_InitCallback_Init(scr);
    m_init30 = BigDestroyablePrefab_Public_Init(scr);
}

void RS2_BigDestroyablePrefab_libs::BigDestroyablePrefab_Functions_StaticInit() {
    lbl_1_bss_7E0 = 0x0830136f;
}

long RS2_BigDestroyablePrefab_libs::BigDestroyablePrefab_Functions_Init(SCR* scr) {
    return 0;
}

void RS2_BigDestroyablePrefab_libs::BigDestroyablePrefab_Callbacks_StaticInit() {}

long RS2_BigDestroyablePrefab_libs::BigDestroyablePrefab_Callbacks_Init(SCR* scr) {
    return 0;
}

void RS2_BigDestroyablePrefab_libs::BigDestroyablePrefab_Checkpoints_StaticInit() {}

long RS2_BigDestroyablePrefab_libs::BigDestroyablePrefab_Checkpoints_Init(SCR* scr) {
    return 0;
}

void RS2_BigDestroyablePrefab_libs::BigDestroyablePrefab_MessageImplementation_StaticInit() {}

long RS2_BigDestroyablePrefab_libs::BigDestroyablePrefab_MessageImplementation_Init(SCR* scr) {
    return 0;
}

void RS2_BigDestroyablePrefab_libs::BigDestroyablePrefab_InitCallback_StaticInit() {}

long RS2_BigDestroyablePrefab_libs::BigDestroyablePrefab_InitCallback_Init(SCR* scr) {
    return 0;
}

void RS2_BigDestroyablePrefab_libs::BigDestroyablePrefab_Public_StaticInit() {}

long RS2_BigDestroyablePrefab_libs::BigDestroyablePrefab_Public_Init(SCR* scr) {
    return 0;
}
