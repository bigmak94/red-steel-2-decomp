#include "ai2cpp/interfaces.h"

long SCR_ObjMe_C();
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
void DBG_TraceString_C(SCR* scr, long a, char* s);
void* OBJ_ListGet_C(OBJ* o);
void OBJ_ListSet_C(OBJ* o, long v);
long SCR_StringIDIsEqual_C(SCR_tt_StringID_& a, SCR_tt_StringID_& b);
long OBJ_IsApply_C(OBJ* o);
long OBJ_IsRender_C(OBJ* o);
void OBJ_ControlApplySet_C(OBJ* o, long v);
void OBJ_ControlRenderSet_C(OBJ* o, long v);
struct MDF;
MDF* OBJ_MDFGet_C(OBJ* o, long a, long b);
void MDF_ControlApplySet_C(MDF* m, long v);
long MDF_IsApply_C(MDF* m);

// Minimal view of the manager library (only the methods called from this file).
class RS2_MinimapManager_libs {
public:
    void MinimapManager_ObjectAdd(object, long);
    void MinimapManager_ObjectModifyState(object, long);
    void MinimapManager_ObjectRemove(object);
};

struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }

// Layouts (verified from the asm).
struct MBVars_ { long init; long type; long active; };   // m_vars: +0 init flag, +4 type, +8 active
struct MBMsg_ { long value; SCR_tt_StringID_ id; };          // 12 bytes, array at m_initVars+0x10
struct MBInitVars_ { char pad0[0x10]; MBMsg_ msgs[5]; unsigned long flags; };   // flags at +0x4C

class RS2_MinimapBeacon_libs : public SCR2CPP_BaseModel, public virtual Message_LIB, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0x10
    void* m_initVars;   // 0x14
    void* m_staticVars;   // 0x18
    char m_pad1C[0x14];   // unknown members up to 0x30
    RS2_MinimapBeacon_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_MinimapBeacon_libs();
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_);
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    long MinimapBeacon_Base_Init(SCR*);
    static void MinimapBeacon_Base_StaticInit();
    long MinimapBeacon_CB_Init(SCR*);
    static void MinimapBeacon_CB_StaticInit();
    void MinimapBeacon_ChangeType(long);
    long MinimapBeacon_Checkpoints_Init(SCR*);
    static void MinimapBeacon_Checkpoints_StaticInit();
    long MinimapBeacon_InitCallback_Init(SCR*);
    static void MinimapBeacon_InitCallback_StaticInit();
    long MinimapBeacon_LastInit(ViD_tt_Stock_&);
    long MinimapBeacon_MessageImplementation_Init(SCR*);
    static void MinimapBeacon_MessageImplementation_StaticInit();
    void MinimapBeacon_Register();
    void MinimapBeacon_Unregister();
    long TExec_MinimapBeacon_Display(ViD_tt_Stock_&);
    long TExec_MinimapBeacon_ModifyIcon(ViD_tt_Stock_&);
    long TExec_MinimapBeacon_Undisplay(ViD_tt_Stock_&);
    static long TRIGGER_MinimapBeacon_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_MinimapBeacon_Display(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_MinimapBeacon_ModifyIcon(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_MinimapBeacon_Undisplay(void*, ViD_tt_Stock_&);
};

// MinimapBeacon_Register__22RS2_MinimapBeacon_libsFv
void RS2_MinimapBeacon_libs::MinimapBeacon_Register() {
    SCR2CPP_Context ctx(m_scr);
    if (((MBVars_*)m_vars)->active == 0) {
        object o;
        *(long*)&o = SCR_ObjMe_C();
        ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13ea8)))->MinimapManager_ObjectAdd(o, ((MBVars_*)m_vars)->type);
        ((MBVars_*)m_vars)->active = 1;
    }
}

// MinimapBeacon_ChangeType__22RS2_MinimapBeacon_libsFl
void RS2_MinimapBeacon_libs::MinimapBeacon_ChangeType(long t) {
    SCR2CPP_Context ctx(m_scr);
    ((MBVars_*)m_vars)->type = t;
    if (((MBVars_*)m_vars)->active != 0) {
        object o;
        *(long*)&o = SCR_ObjMe_C();
        ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13ea8)))->MinimapManager_ObjectModifyState(o, ((MBVars_*)m_vars)->type);
    }
}

// MinimapBeacon_Unregister__22RS2_MinimapBeacon_libsFv
void RS2_MinimapBeacon_libs::MinimapBeacon_Unregister() {
    SCR2CPP_Context ctx(m_scr);
    if (((MBVars_*)m_vars)->active != 0) {
        object o;
        *(long*)&o = SCR_ObjMe_C();
        ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13ea8)))->MinimapManager_ObjectRemove(o);
        ((MBVars_*)m_vars)->active = 0;
    }
}

// MinimapBeacon_Base_StaticInit__22RS2_MinimapBeacon_libsFv
void RS2_MinimapBeacon_libs::MinimapBeacon_Base_StaticInit() {}

// MinimapBeacon_Base_Init__22RS2_MinimapBeacon_libsFP3SCR
long RS2_MinimapBeacon_libs::MinimapBeacon_Base_Init(SCR* scr) { return 0; }

// TExec_MinimapBeacon_Display__22RS2_MinimapBeacon_libsFR13ViD_tt_Stock_
long RS2_MinimapBeacon_libs::TExec_MinimapBeacon_Display(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    MinimapBeacon_Register();
    return 0;
}

// TExec_MinimapBeacon_ModifyIcon__22RS2_MinimapBeacon_libsFR13ViD_tt_Stock_
long RS2_MinimapBeacon_libs::TExec_MinimapBeacon_ModifyIcon(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    MinimapBeacon_ChangeType(*(long*)&stk);
    return 0;
}

// TExec_MinimapBeacon_Undisplay__22RS2_MinimapBeacon_libsFR13ViD_tt_Stock_
long RS2_MinimapBeacon_libs::TExec_MinimapBeacon_Undisplay(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    MinimapBeacon_Unregister();
    return 0;
}

// TRIGGER_TExec_MinimapBeacon_Display__22RS2_MinimapBeacon_libsFPvR13ViD_tt_Stock_
long RS2_MinimapBeacon_libs::TRIGGER_TExec_MinimapBeacon_Display(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_MinimapBeacon_libs*)self)->TExec_MinimapBeacon_Display(stk);
}

// TRIGGER_TExec_MinimapBeacon_ModifyIcon__22RS2_MinimapBeacon_libsFPvR13ViD_tt_Stock_
long RS2_MinimapBeacon_libs::TRIGGER_TExec_MinimapBeacon_ModifyIcon(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_MinimapBeacon_libs*)self)->TExec_MinimapBeacon_ModifyIcon(stk);
}

// TRIGGER_TExec_MinimapBeacon_Undisplay__22RS2_MinimapBeacon_libsFPvR13ViD_tt_Stock_
long RS2_MinimapBeacon_libs::TRIGGER_TExec_MinimapBeacon_Undisplay(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_MinimapBeacon_libs*)self)->TExec_MinimapBeacon_Undisplay(stk);
}

// MinimapBeacon_CB_StaticInit__22RS2_MinimapBeacon_libsFv
void RS2_MinimapBeacon_libs::MinimapBeacon_CB_StaticInit() {}

// MinimapBeacon_CB_Init__22RS2_MinimapBeacon_libsFP3SCR
long RS2_MinimapBeacon_libs::MinimapBeacon_CB_Init(SCR* scr) { return 0; }

#define MB_MDF_APPLY(a, b, v) { MDF* m_ = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), a, b); if (m_) MDF_ControlApplySet_C(m_, v); }

// MSGLIB_DoAction__22RS2_MinimapBeacon_libsFl
void RS2_MinimapBeacon_libs::MSGLIB_DoAction(long action) {
    SCR2CPP_Context ctx(m_scr);
    switch (action) {
    case 19: case 20: case 21: case 22: case 23: case 24: case 25: case 26: case 27:
        MinimapBeacon_ChangeType(action - 0x13);
        break;
    case 28: MinimapBeacon_Register(); break;
    case 29: MinimapBeacon_Unregister(); break;
    case 11: OBJ_ControlApplySet_C(m_obj, 1); OBJ_ControlRenderSet_C(m_obj, 1); break;
    case 12: OBJ_ControlApplySet_C(m_obj, 0); OBJ_ControlRenderSet_C(m_obj, 0); break;
    case 13: MB_MDF_APPLY(0x14, 0, 1); break;
    case 14: MB_MDF_APPLY(0x14, 1, 1); break;
    case 15: MB_MDF_APPLY(0x14, 2, 1); break;
    case 16: MB_MDF_APPLY(0x14, 0, 0); break;
    case 17: MB_MDF_APPLY(0x14, 1, 0); break;
    case 18: MB_MDF_APPLY(0x14, 2, 0); break;
    case 3: OBJ_ControlRenderSet_C(m_obj, 1); break;
    case 4: OBJ_ControlRenderSet_C(m_obj, 0); break;
    case 1: OBJ_ControlApplySet_C(m_obj, 1); break;
    case 2: OBJ_ControlApplySet_C(m_obj, 0); break;
    case 5: MB_MDF_APPLY(0, 0, 1); break;
    case 8: MB_MDF_APPLY(0, 0, 0); break;
    case 6: MB_MDF_APPLY(0, 1, 1); break;
    case 9: MB_MDF_APPLY(0, 1, 0); break;
    case 7: MB_MDF_APPLY(0, 2, 1); break;
    case 10: MB_MDF_APPLY(0, 2, 0); break;
    case 0:
    default:
        DBG_TraceString_C(m_scr, 4, "Message : The given action is unrecognized for this object");
        break;
    }
}

// MSGLIB_ParseMessage__22RS2_MinimapBeacon_libsF16SCR_tt_StringID_l
void RS2_MinimapBeacon_libs::MSGLIB_ParseMessage(SCR_tt_StringID_ id, long arg) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 5; i++) {
        if (SCR_StringIDIsEqual_C(id, ((MBInitVars_*)m_initVars)->msgs[i].id)) {
            long bit = (((long)((MBInitVars_*)m_initVars)->flags) >> i) & 1;
            if (bit == 0 || arg != 0) {
                ((Message_LIB*)this)->MSGLIB_DebugReception(ObjMe(), id, ((MBInitVars_*)m_initVars)->msgs[i].value, 1);
            } else {
                ((Message_LIB*)this)->MSGLIB_DebugReception(ObjMe(), id, ((MBInitVars_*)m_initVars)->msgs[i].value, 0);
            }
            bit = (((long)((MBInitVars_*)m_initVars)->flags) >> i) & 1;
            if (bit == 0 || arg != 0) {
                ((MBInitVars_*)m_initVars)->flags |= (1ul << i);
                MSGLIB_DoAction(((MBInitVars_*)m_initVars)->msgs[i].value);
            }
        }
    }
}

// MSGLIB_RegisterMe__22RS2_MinimapBeacon_libsFv
void RS2_MinimapBeacon_libs::MSGLIB_RegisterMe() {
    SCR_tt_StringID_ ids[5];
    OBJ* o;
    SCR2CPP_Context ctx(m_scr);
    long i;
    long count = 0;
    for (i = 0; i < 5; i++) {
        SCR_tt_StringID_ tmp = ((MBInitVars_*)m_initVars)->msgs[i].id;
        if (((Message_LIB*)this)->MSGLIB_IsValidID(tmp)) {
            ids[count].id = ((MBInitVars_*)m_initVars)->msgs[i].id.id;
            ids[count].id2 = ((MBInitVars_*)m_initVars)->msgs[i].id.id2;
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

// MSGLIB_FlagMessageNotFound__22RS2_MinimapBeacon_libsF16SCR_tt_StringID_
void RS2_MinimapBeacon_libs::MSGLIB_FlagMessageNotFound(SCR_tt_StringID_ id) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 5; i++) {
        if (SCR_StringIDIsEqual_C(id, ((MBInitVars_*)m_initVars)->msgs[i].id)) {
            ((MBInitVars_*)m_initVars)->flags &= (unsigned long)~(1l << i);
        }
    }
}

// MinimapBeacon_MessageImplementation_StaticInit__22RS2_MinimapBeacon_libsFv
void RS2_MinimapBeacon_libs::MinimapBeacon_MessageImplementation_StaticInit() {}

// MinimapBeacon_MessageImplementation_Init__22RS2_MinimapBeacon_libsFP3SCR
long RS2_MinimapBeacon_libs::MinimapBeacon_MessageImplementation_Init(SCR* scr) { return 0; }

// Actor_CheckpointExchange__22RS2_MinimapBeacon_libsFPll
void RS2_MinimapBeacon_libs::Actor_CheckpointExchange(long* data, long mode) {
    SCR2CPP_Context ctx(m_scr);
    if (mode != 0) {
        OBJ_ControlApplySet_C(m_obj, (data[0] & 0x80000000) != 0);
        OBJ_ControlRenderSet_C(m_obj, (data[0] & 0x40000000) != 0);
        MB_MDF_APPLY(0x14, 0, (data[0] & 0x20000000) != 0);
        MB_MDF_APPLY(0x14, 1, (data[0] & 0x10000000) != 0);
        MB_MDF_APPLY(0x14, 2, (data[0] & 0x08000000) != 0);
        MB_MDF_APPLY(0, 0, (data[0] & 0x04000000) != 0);
        MB_MDF_APPLY(0, 1, (data[0] & 0x02000000) != 0);
        MB_MDF_APPLY(0, 2, (data[0] & 0x01000000) != 0);
        ((MBVars_*)m_vars)->type = (long)((unsigned long)data[1] >> 28);
        ((MBVars_*)m_vars)->active = (long)(((unsigned long)data[1] >> 27) & 1);
        ((MBInitVars_*)m_initVars)->flags = (unsigned long)data[1] & 0x1F;
        object o;
        *(long*)&o = SCR_ObjMe_C();
        ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13ea8)))->MinimapManager_ObjectModifyState(o, ((MBVars_*)m_vars)->type);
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
        data[1] |= (((MBVars_*)m_vars)->type & 0xF) << 28;
        data[1] |= (((MBVars_*)m_vars)->active & 1) << 27;
        data[1] |= (((MBInitVars_*)m_initVars)->flags & 0x1F);
    }
}

// Actor_CheckpointPersistancy__22RS2_MinimapBeacon_libsFv
long RS2_MinimapBeacon_libs::Actor_CheckpointPersistancy() {
    SCR2CPP_Context ctx(m_scr);
    long v = *(long*)((char*)m_initVars + 0xC);
    return v;
}

// MinimapBeacon_Checkpoints_StaticInit__22RS2_MinimapBeacon_libsFv
void RS2_MinimapBeacon_libs::MinimapBeacon_Checkpoints_StaticInit() {}

// MinimapBeacon_Checkpoints_Init__22RS2_MinimapBeacon_libsFP3SCR
long RS2_MinimapBeacon_libs::MinimapBeacon_Checkpoints_Init(SCR* scr) { return 0; }

// MinimapBeacon_LastInit__22RS2_MinimapBeacon_libsFR13ViD_tt_Stock_
long RS2_MinimapBeacon_libs::MinimapBeacon_LastInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (((MBVars_*)m_vars)->init != 0) {
        MinimapBeacon_Register();
    }
    object o;
    *(long*)&o = SCR_ObjMe_C();
    ((CheckPoint_LIB*)this)->Actor_UpdateDataFromLastCheckpoint(o);
    MSGLIB_RegisterMe();
    return 0;
}

// TRIGGER_MinimapBeacon_LastInit__22RS2_MinimapBeacon_libsFPvR13ViD_tt_Stock_
long RS2_MinimapBeacon_libs::TRIGGER_MinimapBeacon_LastInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_MinimapBeacon_libs*)self)->MinimapBeacon_LastInit(stk);
}

// MinimapBeacon_InitCallback_StaticInit__22RS2_MinimapBeacon_libsFv
void RS2_MinimapBeacon_libs::MinimapBeacon_InitCallback_StaticInit() {}
