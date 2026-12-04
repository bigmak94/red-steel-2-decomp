#include "ai2cpp/interfaces.h"

long SCR_ObjMe_C();
void* SCR_go_GetNativeObject(SCR* scr);
void DBG_TraceString_C(SCR* scr, long a, char* s);
void* OBJ_ListGet_C(OBJ* o);
void OBJ_ListSet_C(OBJ* o, long v);
long SCR_StringIDIsEqual_C(SCR_tt_StringID_& a, SCR_tt_StringID_& b);
long OBJ_IsApply_C(OBJ* o);
long OBJ_IsRender_C(OBJ* o);
long OBJ_IsDuplicated_C(OBJ* o);
void OBJ_ControlApplySet_C(OBJ* o, long v);
void OBJ_ControlRenderSet_C(OBJ* o, long v);
struct MDF;
MDF* OBJ_MDFGet_C(OBJ* o, long a, long b);
void MDF_ControlApplySet_C(MDF* m, long v);
long MDF_IsApply_C(MDF* m);
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long b);
long LST_ObjectNbGet_C(long l);
OBJ* LST_ObjectGet_C(long l, long i);
struct SCR_tt_Signal_ { long a, b, c; char pad[0x54 - 12]; };
long SCR_CreateSignal(SCR* scr, char* name, long (*fn)(void*, ViD_tt_Stock_&));
void SCR_CBAdd_C(SCR* scr, long idx, SCR_tt_Signal_* sig);

// Other classes' methods that this file calls (declared only).
class RS2_PickUpManager_libs {
public:
    void PickUpManager_RemoveInstance(object);
};
class RS2_PickUpSpawner_libs {
public:
    void PickUpSpawner_Token_UnregisterToken(object);
};

struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }

// Layouts (verified from the asm).
struct PUMsg_ { long value; SCR_tt_StringID_ id; };   // 12 bytes, table at m_initVars+0x2C
struct PUInit_ {
    char pad0[0xC];
    long persist;          // +0x0C  (Actor_CheckpointPersistancy)
    char pad1[0x2C - 0x10];
    PUMsg_ msgs[5];        // +0x2C .. +0x68
    long flags;            // +0x68
    char pad2[0xB8 - 0x6C];
    long ctl_b8;           // +0xB8
    long ctl_bc;           // +0xBC
    long ctl_c0;           // +0xC0
};

#define PU_MDF_APPLY(a, b, v) { MDF* m_ = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), a, b); if (m_) MDF_ControlApplySet_C(m_, v); }

class RS2_PickUp_libs : public SCR2CPP_BaseModel, public virtual Message_LIB, public virtual CheckPoint_LIB {
public:
    void* m_vars;          // 0x10
    void* m_initVars;      // 0x14
    void* m_staticVars;    // 0x18
    long m_funcInit;       // 0x1C  (PickUp_Functions_Init result)
    long m_publicInit;     // 0x20
    long m_msgInit;        // 0x24
    long m_chkInit;        // 0x28
    long m_cbInit;         // 0x2C
    RS2_PickUp_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_PickUp_libs();
    virtual void PickUp_GiveToPlayer();
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_);
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    // non-virtual members of this class (implemented in other packets or here)
    long PickUp_Activate();
    void PickUp_Blink();
    long PickUp_CallbackUnApply(ViD_tt_Stock_&);
    void PickUp_CheckDist();
    long PickUp_Checkpoints_Init(SCR*);
    static void PickUp_Checkpoints_StaticInit();
    long PickUp_DeActivate();
    void PickUp_DropManager();
    void PickUp_Drop(long);
    long PickUp_FirstInit(ViD_tt_Stock_&);
    long PickUp_ForceDeActivate();
    long PickUp_Functions_Init(SCR*);
    static void PickUp_Functions_StaticInit();
    long PickUp_GetPickUpSpecIndex();
    float PickUp_GetZFloor();
    long PickUp_InitCallback_Init(SCR*);
    static void PickUp_InitCallback_StaticInit();
    long PickUp_IsActive();
    long PickUp_MessageImplementation_Init(SCR*);
    static void PickUp_MessageImplementation_StaticInit();
    void PickUp_MoveToPlayer();
    long PickUp_OnEngineDestroy(ViD_tt_Stock_&);
    long PickUp_Public_Init(SCR*);
    static void PickUp_Public_StaticInit();
    void PickUp_SetDropEffet(object, long, float, float, float);
    void PickUp_SetFinalPos();
    void PickUp_SetHudDest();
    void PickUp_SetPickUpDelayed(float);
    void PickUp_SetQuantity(long);
    void PickUp_SetSfxIndex(long);
    void PickUp_Slide();
    void PickUp_SpawnStatic(vector, vector, vector, float);
    void PickUp_Turn();
    void PickUp_UpdateBling();
    void PickUp_Update();
    long PickUp_isCoin();
    void RS2_PickUp_ExternalVelocity(vector);
    void RS2_PickUp_UpdateZMin(float);
    void RandomRotation();
    void SwitchZDE(long);
    static long TRIGGER_PickUp_CallbackUnApply(void*, ViD_tt_Stock_&);
    static long TRIGGER_PickUp_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_PickUp_OnEngineDestroy(void*, ViD_tt_Stock_&);
};

// Static block of the StaticInit at lbl_1_bss_9B0 (one label + offsets: one aggregate).
static unsigned long lbl_1_bss_9B0[10];
// Pointer stored by PickUp_InitCallback_StaticInit and read by PickUp_OnEngineDestroy.
static object lbl_1_bss_9D8;   // constructed by the static initializer fn_1_1A4610
#define lbl_1_bss_9D8 (*(OBJ**)&lbl_1_bss_9D8)

// StaticInit__15RS2_PickUp_libsFv
void RS2_PickUp_libs::StaticInit() {
    PickUp_Functions_StaticInit();
    PickUp_Public_StaticInit();
    PickUp_MessageImplementation_StaticInit();
    PickUp_Checkpoints_StaticInit();
    PickUp_InitCallback_StaticInit();
}

// Init__15RS2_PickUp_libsFP3SCR
void RS2_PickUp_libs::Init(SCR* scr) {
    m_funcInit = PickUp_Functions_Init(scr);
    m_publicInit = PickUp_Public_Init(scr);
    m_msgInit = PickUp_MessageImplementation_Init(scr);
    m_chkInit = PickUp_Checkpoints_Init(scr);
    m_cbInit = PickUp_InitCallback_Init(scr);
}

// PickUp_Functions_StaticInit__15RS2_PickUp_libsFv
#pragma push
#pragma opt_propagation off
void RS2_PickUp_libs::PickUp_Functions_StaticInit() {
    unsigned long* p = lbl_1_bss_9B0;
    p[9] = 0x0e3021dd;
    p[8] = 0x7b3006bb;
    p[7] = (unsigned long)LOA_pt_KeySearchRealAddress(0x083016e5, 0);
    p[6] = 0xa930001a;
    p[5] = (unsigned long)LOA_pt_KeySearchRealAddress(0x083016f3, 0);
    p[4] = (unsigned long)LOA_pt_KeySearchRealAddress(0xaa302788, 0);
    p[3] = 0x1d302300;
    p[2] = 0x100004cd;
    p[1] = (unsigned long)LOA_pt_KeySearchRealAddress(0x06001962, 0);
    p[0] = 0x0830136f;
}
#pragma pop

// TRIGGER_PickUp_CallbackUnApply__15RS2_PickUp_libsFPvR13ViD_tt_Stock_
long RS2_PickUp_libs::TRIGGER_PickUp_CallbackUnApply(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_PickUp_libs*)self)->PickUp_CallbackUnApply(stk);
}

// MSGLIB_DoAction__15RS2_PickUp_libsFl
void RS2_PickUp_libs::MSGLIB_DoAction(long action) {
    SCR2CPP_Context ctx(m_scr);
    // Case bodies are written in the order the original emits them (address order).
    switch (action) {
    case 19: PickUp_Activate(); break;
    case 20: PickUp_ForceDeActivate(); break;
    case 11: OBJ_ControlApplySet_C(m_obj, 1); OBJ_ControlRenderSet_C(m_obj, 1); break;
    case 12: OBJ_ControlApplySet_C(m_obj, 0); OBJ_ControlRenderSet_C(m_obj, 0); break;
    case 13: PU_MDF_APPLY(0x14, 0, 1); break;
    case 14: PU_MDF_APPLY(0x14, 1, 1); break;
    case 15: PU_MDF_APPLY(0x14, 2, 1); break;
    case 16: PU_MDF_APPLY(0x14, 0, 0); break;
    case 17: PU_MDF_APPLY(0x14, 1, 0); break;
    case 18: PU_MDF_APPLY(0x14, 2, 0); break;
    case 3: OBJ_ControlRenderSet_C(m_obj, 1); break;
    case 4: OBJ_ControlRenderSet_C(m_obj, 0); break;
    case 1: OBJ_ControlApplySet_C(m_obj, 1); break;
    case 2: OBJ_ControlApplySet_C(m_obj, 0); break;
    case 5: PU_MDF_APPLY(0, 0, 1); break;
    case 8: PU_MDF_APPLY(0, 0, 0); break;
    case 6: PU_MDF_APPLY(0, 1, 1); break;
    case 9: PU_MDF_APPLY(0, 1, 0); break;
    case 7: PU_MDF_APPLY(0, 2, 1); break;
    case 10: PU_MDF_APPLY(0, 2, 0); break;
    case 0:
    default:
        DBG_TraceString_C(m_scr, 4, "Message : The given action is unrecognized for this object");
        break;
    }
}

// MSGLIB_ParseMessage__15RS2_PickUp_libsF16SCR_tt_StringID_l
void RS2_PickUp_libs::MSGLIB_ParseMessage(SCR_tt_StringID_ id, long arg) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 5; i++) {
        if (SCR_StringIDIsEqual_C(id, ((PUInit_*)m_initVars)->msgs[i].id)) {
            long bit = (((PUInit_*)m_initVars)->flags >> i) & 1;
            if (bit == 0 || arg != 0) {
                ((Message_LIB*)this)->MSGLIB_DebugReception(ObjMe(), id, ((PUInit_*)m_initVars)->msgs[i].value, 1);
            } else {
                ((Message_LIB*)this)->MSGLIB_DebugReception(ObjMe(), id, ((PUInit_*)m_initVars)->msgs[i].value, 0);
            }
            bit = (((PUInit_*)m_initVars)->flags >> i) & 1;
            if (bit == 0 || arg != 0) {
                ((PUInit_*)m_initVars)->flags |= (1L << (i + 5));
                MSGLIB_DoAction(((PUInit_*)m_initVars)->msgs[i].value);
            }
        }
    }
}

// MSGLIB_RegisterMe__15RS2_PickUp_libsFv
void RS2_PickUp_libs::MSGLIB_RegisterMe() {
    SCR_tt_StringID_ ids[5];
    OBJ* o;
    SCR2CPP_Context ctx(m_scr);
    long i;
    long count = 0;
    for (i = 0; i < 5; i++) {
        SCR_tt_StringID_ tmp = ((PUInit_*)m_initVars)->msgs[i].id;
        if (((Message_LIB*)this)->MSGLIB_IsValidID(tmp)) {
            ids[count].id = ((PUInit_*)m_initVars)->msgs[i].id.id;
            ids[count].id2 = ((PUInit_*)m_initVars)->msgs[i].id.id2;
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

// MSGLIB_FlagMessageNotFound__15RS2_PickUp_libsF16SCR_tt_StringID_
void RS2_PickUp_libs::MSGLIB_FlagMessageNotFound(SCR_tt_StringID_ id) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 5; i++) {
        if (SCR_StringIDIsEqual_C(id, ((PUInit_*)m_initVars)->msgs[i].id)) {
            ((PUInit_*)m_initVars)->flags &= (unsigned long)~(1l << (i + 5));
        }
    }
}

// Actor_CheckpointExchange__15RS2_PickUp_libsFPll
void RS2_PickUp_libs::Actor_CheckpointExchange(long* data, long mode) {
    SCR2CPP_Context ctx(m_scr);
    if (mode != 0) {
        OBJ_ControlApplySet_C(m_obj, (data[0] & 0x80000000) != 0);
        OBJ_ControlRenderSet_C(m_obj, (data[0] & 0x40000000) != 0);
        PU_MDF_APPLY(0x14, 0, (data[0] & 0x20000000) != 0);
        PU_MDF_APPLY(0x14, 1, (data[0] & 0x10000000) != 0);
        PU_MDF_APPLY(0x14, 2, (data[0] & 0x08000000) != 0);
        PU_MDF_APPLY(0, 0, (data[0] & 0x04000000) != 0);
        PU_MDF_APPLY(0, 1, (data[0] & 0x02000000) != 0);
        PU_MDF_APPLY(0, 2, (data[0] & 0x01000000) != 0);
        ((PUInit_*)m_initVars)->ctl_bc = (long)((unsigned long)data[1] >> 31);
        ((PUInit_*)m_initVars)->ctl_c0 = (long)(((unsigned long)data[1] >> 29) & 1);
        ((PUInit_*)m_initVars)->flags = (long)(data[1] & 0x1F);
        ((PUInit_*)m_initVars)->ctl_b8 = 4;
    } else {
        if (OBJ_IsApply_C(m_obj)) data[0] |= 0x80000000;
        if (OBJ_IsRender_C(m_obj)) data[0] |= 0x40000000;
        {
            MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 0);
            if (m && MDF_IsApply_C(m)) data[0] |= 0x20000000;
        }
        {
            MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 1);
            if (m && MDF_IsApply_C(m)) data[0] |= 0x10000000;
        }
        {
            MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 2);
            if (m && MDF_IsApply_C(m)) data[0] |= 0x08000000;
        }
        {
            MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0);
            if (m && MDF_IsApply_C(m)) data[0] |= 0x04000000;
        }
        {
            MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1);
            if (m && MDF_IsApply_C(m)) data[0] |= 0x02000000;
        }
        {
            MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2);
            if (m && MDF_IsApply_C(m)) data[0] |= 0x01000000;
        }
        data[1] |= (((PUInit_*)m_initVars)->ctl_bc & 1) << 31;
        data[1] |= (((PUInit_*)m_initVars)->ctl_c0 & 1) << 29;
        ((PUInit_*)m_initVars)->flags |= ((PUInit_*)m_initVars)->flags >> 5;
        data[1] |= (((PUInit_*)m_initVars)->flags & 0x1F);
    }
}

// Actor_CheckpointPersistancy__15RS2_PickUp_libsFv
long RS2_PickUp_libs::Actor_CheckpointPersistancy() {
    SCR2CPP_Context ctx(m_scr);
    long v = ((PUInit_*)m_initVars)->persist;
    return v;
}

// PickUp_OnEngineDestroy__15RS2_PickUp_libsFR13ViD_tt_Stock_
long RS2_PickUp_libs::PickUp_OnEngineDestroy(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_PickUpManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(lbl_1_bss_9D8, 0, 0)))->PickUpManager_RemoveInstance(ObjMe());
    long n = LST_ObjectNbGet_C(12);
    for (long i = 0; i < n; i++) {
        OBJ* o = LST_ObjectGet_C(12, i);
        MDF* m = OBJ_MDFGet_C(o, 0, 0);
        ((RS2_PickUpSpawner_libs*)SCR_go_GetNativeObject((SCR*)m))->PickUpSpawner_Token_UnregisterToken(ObjMe());
    }
    return 0;
}

// PickUp_FirstInit__15RS2_PickUp_libsFR13ViD_tt_Stock_
long RS2_PickUp_libs::PickUp_FirstInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (OBJ_IsDuplicated_C(m_obj)) {
        SCR_tt_Signal_ sig;
        ((long (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(&sig, m_scr, (char*)"PickUp_OnEngineDestroy", &RS2_PickUp_libs::TRIGGER_PickUp_OnEngineDestroy);
        SCR_CBAdd_C(m_scr, 0xE0000 - 1, &sig);
    } else {
        ((CheckPoint_LIB*)this)->Actor_UpdateDataFromLastCheckpoint(ObjMe());
        MSGLIB_RegisterMe();
    }
    return 0;
}

// TRIGGER_PickUp_OnEngineDestroy__15RS2_PickUp_libsFPvR13ViD_tt_Stock_
long RS2_PickUp_libs::TRIGGER_PickUp_OnEngineDestroy(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_PickUp_libs*)self)->PickUp_OnEngineDestroy(stk);
}

// TRIGGER_PickUp_FirstInit__15RS2_PickUp_libsFPvR13ViD_tt_Stock_
long RS2_PickUp_libs::TRIGGER_PickUp_FirstInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_PickUp_libs*)self)->PickUp_FirstInit(stk);
}

// PickUp_InitCallback_StaticInit__15RS2_PickUp_libsFv
void RS2_PickUp_libs::PickUp_InitCallback_StaticInit() {
    lbl_1_bss_9D8 = (OBJ*)LOA_pt_KeySearchRealAddress(0x083016f3, 0);
}

// __ct__15RS2_PickUp_libsFP3SCR
RS2_PickUp_libs::RS2_PickUp_libs(SCR* scr) {
    Message_LIB::Init(scr);
    CheckPoint_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

// __dt__15RS2_PickUp_libsFv
RS2_PickUp_libs::~RS2_PickUp_libs() {}

// ---- functions below are empty/trivial helpers: defined after their callers ----

// PickUp_Functions_Init__15RS2_PickUp_libsFP3SCR
long RS2_PickUp_libs::PickUp_Functions_Init(SCR* scr) { return 0; }

// PickUp_Public_StaticInit__15RS2_PickUp_libsFv
void RS2_PickUp_libs::PickUp_Public_StaticInit() {}

// PickUp_Public_Init__15RS2_PickUp_libsFP3SCR
long RS2_PickUp_libs::PickUp_Public_Init(SCR* scr) { return 0; }

// PickUp_MessageImplementation_StaticInit__15RS2_PickUp_libsFv
void RS2_PickUp_libs::PickUp_MessageImplementation_StaticInit() {}

// PickUp_MessageImplementation_Init__15RS2_PickUp_libsFP3SCR
long RS2_PickUp_libs::PickUp_MessageImplementation_Init(SCR* scr) { return 0; }

// PickUp_Checkpoints_StaticInit__15RS2_PickUp_libsFv
void RS2_PickUp_libs::PickUp_Checkpoints_StaticInit() {}

// PickUp_Checkpoints_Init__15RS2_PickUp_libsFP3SCR
long RS2_PickUp_libs::PickUp_Checkpoints_Init(SCR* scr) { return 0; }

// PickUp_InitCallback_Init__15RS2_PickUp_libsFP3SCR
long RS2_PickUp_libs::PickUp_InitCallback_Init(SCR* scr) { return 0; }
