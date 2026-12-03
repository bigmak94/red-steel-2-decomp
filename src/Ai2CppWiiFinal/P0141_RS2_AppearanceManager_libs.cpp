#include "ai2cpp/interfaces.h"

struct MDF;
struct SNK;
struct SCR_tt_StringID_;

extern char lbl_1_rodata_5F60[];

long SCR_ObjMe_C();
SCR* SCR_go_GetUniverseInit();
SCR* SCR_go_GetNativeObject(SCR* s);
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }

MDF* OBJ_MDFGet_C(OBJ* o, long a, long b);
void VIS_DrawMaskSet_C(VIS* v, long a, long b);
void MDF_IDSet_C(MDF* m, long v);
void MDF_ControlApplySet_C(MDF* m, long v);
long MDF_IsApply_C(MDF* m);
void OBJ_ControlApplySet_C(OBJ* o, long v);
void OBJ_ControlRenderSet_C(OBJ* o, long v);
long OBJ_IsApply_C(OBJ* o);
long OBJ_IsRender_C(OBJ* o);
long OBJ_ListGet_C(OBJ* o);
void OBJ_ListSet_C(OBJ* o, long v);
long MTH_IntRand_C(long a, long b);
long SCR_StringIDIsEqual_C(SCR_tt_StringID_& a, SCR_tt_StringID_& b);
void DBG_TraceString_C(SCR* scr, long a, char* s);
void SND_Play_C(SNK* s, long a, OBJ* o, long b);

class RS2_SfxManager_libs {
public:
    void SfxManager_Fx_Fire_AtFather(object a, long b, object c, object d);
};

class RS2_AppearanceManager_libs : public SCR2CPP_BaseModel, public virtual Message_LIB, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0x10
    void* m_initVars;   // 0x14
    void* m_staticVars;   // 0x18
    long m_sub1C;
    long m_sub20;
    long m_sub24;
    long m_sub28;
    long m_sub2C;
    long m_sub30;
    RS2_AppearanceManager_libs(SCR* scr);
    virtual ~RS2_AppearanceManager_libs();
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_);
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    void AppearanceManager_ChangeTo(long idx);
    void AppearanceM_GotoNext();
    static void AppearanceManager_Base_StaticInit();
    long AppearanceManager_Base_Init(SCR* scr);
    long TExec_AppearanceM_FirstInit(ViD_tt_Stock_& stk);
    long TExec_AppearanceM_Goto(ViD_tt_Stock_& stk);
    long TExec_AppearanceM_GotoNext(ViD_tt_Stock_& stk);
    long TExec_AppearanceM_GotoRandom(ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_AppearanceM_FirstInit(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_AppearanceM_Goto(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_AppearanceM_GotoNext(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_AppearanceM_GotoRandom(void* self, ViD_tt_Stock_& stk);
    static void AppearanceManager_Callbacks_StaticInit();
    long AppearanceManager_Callbacks_Init(SCR* scr);
    static void AppearanceManager_Public_StaticInit();
    long AppearanceManager_Public_Init(SCR* scr);
    long AppearanceManager_FirstInit(ViD_tt_Stock_& stk);
    static long TRIGGER_AppearanceManager_FirstInit(void* self, ViD_tt_Stock_& stk);
    static void AppearanceManager_MessageImplementation_StaticInit();
    long AppearanceManager_MessageImplementation_Init(SCR* scr);
    static void AppearanceManager_Checkpoints_StaticInit();
    long AppearanceManager_Checkpoints_Init(SCR* scr);
    static void AppearanceManager_InitCallbacks_StaticInit();
    long AppearanceManager_InitCallbacks_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

// ---------------------------------------------------------------------------
// Helper: the current-index slot of m_vars is word 0x12, table A1 at word 1,
// A2 at word 5, A3 at word 9, A4 at word 13 (each 4 entries).
// ---------------------------------------------------------------------------

// NONMATCHING: 99.9% register swap between the two MDF locals (a/b)
void RS2_AppearanceManager_libs::AppearanceManager_ChangeTo(long idx) {
    SCR2CPP_Context ctx(m_scr);
    long cur = ((long*)m_vars)[0x12];
    MDF* a = OBJ_MDFGet_C(m_obj, 3, ((long*)m_vars)[1 + cur]);
    VIS_DrawMaskSet_C((VIS*)a, 0, 1);
    MDF_IDSet_C(a, 0);
    MDF* b = OBJ_MDFGet_C(m_obj, 3, ((long*)m_vars)[1 + idx]);
    VIS_DrawMaskSet_C((VIS*)b, 1, 0);
    MDF_IDSet_C(b, 0x17);
    if (((long*)m_vars)[5 + idx] != 0) {
        ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90)))
            ->SfxManager_Fx_Fire_AtFather(ObjMe(), ((long*)m_vars)[5 + idx], object(), ObjMe());
    }
    if (((long*)m_vars)[9 + idx] != -1) {
        MDF* c = OBJ_MDFGet_C(m_obj, 0x16, ((long*)m_vars)[13 + idx]);
        if (c != 0) {
            SND_Play_C((SNK*)c, ((long*)m_vars)[13 + idx], (OBJ*)SCR_ObjMe_C(), 0);
        }
    }
    ((long*)m_vars)[0x12] = idx;
}

void RS2_AppearanceManager_libs::AppearanceM_GotoNext() {
    SCR2CPP_Context ctx(m_scr);
    long n = ((long*)m_vars)[0x12] + 1;
    if ((unsigned long)n <= 3) {
        if (((long*)m_vars)[1 + n] != -1) {
            AppearanceManager_ChangeTo(n);
            goto GN_END;
        }
        AppearanceManager_ChangeTo(0);
        goto GN_END;
    }
    AppearanceManager_ChangeTo(0);
GN_END:
    ;
}

long RS2_AppearanceManager_libs::TExec_AppearanceM_FirstInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    long i = 0;
    long go = 1;
    while (go != 0) {
        MDF* m = OBJ_MDFGet_C(m_obj, 3, i);
        if (m != 0) {
            if (i > 0) {
                VIS_DrawMaskSet_C((VIS*)m, 0, 1);
                MDF_IDSet_C(m, 0);
            } else {
                VIS_DrawMaskSet_C((VIS*)m, 1, 0);
                MDF_IDSet_C(m, 0x17);
            }
            i++;
        } else {
            go = 0;
        }
    }
    return 0;
}

long RS2_AppearanceManager_libs::TExec_AppearanceM_Goto(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    long idx = *(long*)&stk;
    if ((unsigned long)idx <= 3 && ((long*)m_vars)[1 + idx] != -1) {
        AppearanceManager_ChangeTo(idx);
    }
    return 0;
}

long RS2_AppearanceManager_libs::TExec_AppearanceM_GotoNext(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    AppearanceM_GotoNext();
    return 0;
}

long RS2_AppearanceManager_libs::TExec_AppearanceM_GotoRandom(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    long go = 1;
    while (go != 0) {
        long idx = MTH_IntRand_C(0, 4);
        if (((long*)m_vars)[1 + idx] != -1) {
            AppearanceManager_ChangeTo(idx);
            go = 0;
        }
    }
    return 0;
}

long RS2_AppearanceManager_libs::TRIGGER_TExec_AppearanceM_FirstInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_AppearanceManager_libs*)self)->TExec_AppearanceM_FirstInit(stk);
}
long RS2_AppearanceManager_libs::TRIGGER_TExec_AppearanceM_Goto(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_AppearanceManager_libs*)self)->TExec_AppearanceM_Goto(stk);
}
long RS2_AppearanceManager_libs::TRIGGER_TExec_AppearanceM_GotoNext(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_AppearanceManager_libs*)self)->TExec_AppearanceM_GotoNext(stk);
}
long RS2_AppearanceManager_libs::TRIGGER_TExec_AppearanceM_GotoRandom(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_AppearanceManager_libs*)self)->TExec_AppearanceM_GotoRandom(stk);
}

long RS2_AppearanceManager_libs::AppearanceManager_FirstInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    ((CheckPoint_LIB*)this)->Actor_UpdateDataFromLastCheckpoint(ObjMe());
    MSGLIB_RegisterMe();
    return 0;
}

long RS2_AppearanceManager_libs::TRIGGER_AppearanceManager_FirstInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_AppearanceManager_libs*)self)->AppearanceManager_FirstInit(stk);
}

void RS2_AppearanceManager_libs::MSGLIB_DoAction(long action) {
    SCR2CPP_Context ctx(m_scr);
    switch (action) {
    case 19:
    case 20:
    case 21:
    case 22:
        AppearanceManager_ChangeTo(action - 0x13);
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
    {
        MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 20, 0);
        if (m != 0) MDF_ControlApplySet_C(m, 1);
    }
        break;
    case 14:
    {
        MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 20, 1);
        if (m != 0) MDF_ControlApplySet_C(m, 1);
    }
        break;
    case 15:
    {
        MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 20, 2);
        if (m != 0) MDF_ControlApplySet_C(m, 1);
    }
        break;
    case 16:
    {
        MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 20, 0);
        if (m != 0) MDF_ControlApplySet_C(m, 0);
    }
        break;
    case 17:
    {
        MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 20, 1);
        if (m != 0) MDF_ControlApplySet_C(m, 0);
    }
        break;
    case 18:
    {
        MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 20, 2);
        if (m != 0) MDF_ControlApplySet_C(m, 0);
    }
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
    {
        MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0);
        if (m != 0) MDF_ControlApplySet_C(m, 1);
    }
        break;
    case 8:
    {
        MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0);
        if (m != 0) MDF_ControlApplySet_C(m, 0);
    }
        break;
    case 6:
    {
        MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1);
        if (m != 0) MDF_ControlApplySet_C(m, 1);
    }
        break;
    case 9:
    {
        MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1);
        if (m != 0) MDF_ControlApplySet_C(m, 0);
    }
        break;
    case 7:
    {
        MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2);
        if (m != 0) MDF_ControlApplySet_C(m, 1);
    }
        break;
    case 10:
    {
        MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2);
        if (m != 0) MDF_ControlApplySet_C(m, 0);
    }
        break;
    case 0:
    default:
        DBG_TraceString_C(m_scr, 4, lbl_1_rodata_5F60);
        break;
    }
}

void RS2_AppearanceManager_libs::MSGLIB_ParseMessage(SCR_tt_StringID_ id, long arg) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 5; i++) {
        if (SCR_StringIDIsEqual_C(id, *(SCR_tt_StringID_*)((char*)m_initVars + 0x54 + i * 12)) != 0) {
            long bit = (((long*)m_initVars)[0x8c / 4] >> i) & 1;
            if (bit == 0 || arg != 0) {
                ((Message_LIB*)this)->MSGLIB_DebugReception(ObjMe(), id, *(long*)((char*)m_initVars + 0x50 + i * 12), 1);
            } else {
                ((Message_LIB*)this)->MSGLIB_DebugReception(ObjMe(), id, *(long*)((char*)m_initVars + 0x50 + i * 12), 0);
            }
            bit = (((long*)m_initVars)[0x8c / 4] >> i) & 1;
            if (bit == 0 || arg != 0) {
                ((long*)m_initVars)[0x8c / 4] |= (1 << i);
                MSGLIB_DoAction(*(long*)((char*)m_initVars + 0x50 + i * 12));
            }
        }
    }
}

void RS2_AppearanceManager_libs::MSGLIB_RegisterMe() {
    SCR2CPP_Context ctx(m_scr);
    OBJ* o;
    long i;
    SCR_tt_StringID_ found[5];
    long count = 0;
    for (i = 0; i < 5; i++) {
        SCR_tt_StringID_ cur = *(SCR_tt_StringID_*)((char*)m_initVars + 0x54 + i * 12);
        if (((Message_LIB*)this)->MSGLIB_IsValidID(cur) != 0) {
            found[count].id = ((unsigned long*)((char*)m_initVars + 0x54 + i * 12))[0];
            found[count].id2 = ((unsigned long*)((char*)m_initVars + 0x54 + i * 12))[1];
            count++;
        }
    }
    if (count != 0) {
        o = m_obj;
        OBJ_ListSet_C(o, OBJ_ListGet_C(o) | 0x4000);
        ((Message_LIB*)this)->MSGLIB_CheckMessages(ObjMe(), found, count);
    }
}

void RS2_AppearanceManager_libs::MSGLIB_FlagMessageNotFound(SCR_tt_StringID_ id) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 5; i++) {
        if (SCR_StringIDIsEqual_C(id, *(SCR_tt_StringID_*)((char*)m_initVars + 0x54 + i * 12)) != 0) {
            ((long*)m_initVars)[0x8c / 4] &= ~(1 << i);
        }
    }
}

void RS2_AppearanceManager_libs::Actor_CheckpointExchange(long* data, long mode) {
    SCR2CPP_Context ctx(m_scr);
    if (mode != 0) {
        OBJ_ControlApplySet_C(m_obj, (*data & 0x80000000) != 0);
        OBJ_ControlRenderSet_C(m_obj, (*data & 0x40000000) != 0);
        MDF* m;
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 0);
        if (m != 0) MDF_ControlApplySet_C(m, (*data & 0x20000000) != 0);
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 1);
        if (m != 0) MDF_ControlApplySet_C(m, (*data & 0x10000000) != 0);
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 2);
        if (m != 0) MDF_ControlApplySet_C(m, (*data & 0x08000000) != 0);
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0);
        if (m != 0) MDF_ControlApplySet_C(m, (*data & 0x04000000) != 0);
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1);
        if (m != 0) MDF_ControlApplySet_C(m, (*data & 0x02000000) != 0);
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2);
        if (m != 0) MDF_ControlApplySet_C(m, (*data & 0x01000000) != 0);
        AppearanceManager_ChangeTo((unsigned long)data[1] >> 30);
        ((long*)m_initVars)[0x8c / 4] = data[1] & 0x1f;
    } else {
        if (OBJ_IsApply_C(m_obj) != 0) *data |= 0x80000000;
        if (OBJ_IsRender_C(m_obj) != 0) *data |= 0x40000000;
        MDF* m;
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 0);
        if (m != 0 && MDF_IsApply_C(m) != 0) *data |= 0x20000000;
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 1);
        if (m != 0 && MDF_IsApply_C(m) != 0) *data |= 0x10000000;
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 2);
        if (m != 0 && MDF_IsApply_C(m) != 0) *data |= 0x08000000;
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0);
        if (m != 0 && MDF_IsApply_C(m) != 0) *data |= 0x04000000;
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1);
        if (m != 0 && MDF_IsApply_C(m) != 0) *data |= 0x02000000;
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2);
        if (m != 0 && MDF_IsApply_C(m) != 0) *data |= 0x01000000;
        data[1] |= (((long*)m_vars)[0x12] & 3) << 30;
        data[1] |= ((long*)m_initVars)[0x8c / 4] & 0x1f;
    }
}

long RS2_AppearanceManager_libs::Actor_CheckpointPersistancy() {
    SCR2CPP_Context ctx(m_scr);
    return ((long*)m_initVars)[0x4c / 4];
}

RS2_AppearanceManager_libs::RS2_AppearanceManager_libs(SCR* scr) {
    Message_LIB::Init(scr);
    CheckPoint_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

RS2_AppearanceManager_libs::~RS2_AppearanceManager_libs() {}

void RS2_AppearanceManager_libs::StaticInit() {
    AppearanceManager_Base_StaticInit();
    AppearanceManager_Callbacks_StaticInit();
    AppearanceManager_Public_StaticInit();
    AppearanceManager_MessageImplementation_StaticInit();
    AppearanceManager_Checkpoints_StaticInit();
    AppearanceManager_InitCallbacks_StaticInit();
}

void RS2_AppearanceManager_libs::Init(SCR* scr) {
    m_sub1C = AppearanceManager_Base_Init(scr);
    m_sub20 = AppearanceManager_Callbacks_Init(scr);
    m_sub24 = AppearanceManager_Public_Init(scr);
    m_sub28 = AppearanceManager_MessageImplementation_Init(scr);
    m_sub2C = AppearanceManager_Checkpoints_Init(scr);
    m_sub30 = AppearanceManager_InitCallbacks_Init(scr);
}

// Empty helpers last, so the callers above keep their bl calls.
void RS2_AppearanceManager_libs::AppearanceManager_Base_StaticInit() {}
long RS2_AppearanceManager_libs::AppearanceManager_Base_Init(SCR* scr) { return 0; }
void RS2_AppearanceManager_libs::AppearanceManager_Callbacks_StaticInit() {}
long RS2_AppearanceManager_libs::AppearanceManager_Callbacks_Init(SCR* scr) { return 0; }
void RS2_AppearanceManager_libs::AppearanceManager_Public_StaticInit() {}
long RS2_AppearanceManager_libs::AppearanceManager_Public_Init(SCR* scr) { return 0; }
void RS2_AppearanceManager_libs::AppearanceManager_MessageImplementation_StaticInit() {}
long RS2_AppearanceManager_libs::AppearanceManager_MessageImplementation_Init(SCR* scr) { return 0; }
void RS2_AppearanceManager_libs::AppearanceManager_Checkpoints_StaticInit() {}
long RS2_AppearanceManager_libs::AppearanceManager_Checkpoints_Init(SCR* scr) { return 0; }
void RS2_AppearanceManager_libs::AppearanceManager_InitCallbacks_StaticInit() {}
long RS2_AppearanceManager_libs::AppearanceManager_InitCallbacks_Init(SCR* scr) { return 0; }
