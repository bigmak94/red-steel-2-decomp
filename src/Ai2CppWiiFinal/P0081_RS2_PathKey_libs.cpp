#include "ai2cpp/interfaces.h"

// ---- external declarations (locally declared, exact mangled signatures) ----
long SCR_ObjMe_C();
struct MDF;
struct ZDE;
object lbl_1_bss_330;  // constructed by this unit's static initializer (fn_1_7B690)
#define lbl_1_bss_330 (*(OBJ**)&lbl_1_bss_330)
void* LOA_pt_KeySearchRealAddress(unsigned long, unsigned long);
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
MDF* SCR_MdfMe_C();
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_BankingGet_C(OBJ* o, MTH_tt_Vector3* v);
float OBJ_Dist_C(OBJ* a, OBJ* b);
MDF* OBJ_MDFGet_C(OBJ* o, long a, long b);
long OBJ_ListGet_C(OBJ* o);
void OBJ_ListSet_C(OBJ* o, long v);
void MTH_VecNormalize_C(MTH_tt_Vector3* in, MTH_tt_Vector3* out);
float MTH_VecDotProduct_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
long ZDE_ZdePosOverlap_C(ZDE* z, MTH_tt_Vector3* p);
void MDF_ControlApplySet_C(MDF* m, long v);
long SCR_StringIDIsEqual_C(SCR_tt_StringID_& a, SCR_tt_StringID_& b);
void DBG_TraceString_C(SCR* scr, long lvl, char* s);

// inline wrapper: the object returned by SCR_ObjMe_C (see docs/DISCOVERIES.md)
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }

class RS2_MinimapManager_libs {
public:
    void MinimapManager_SetCurrentMapArea(long, long, object);
    long MinimapManager_GetCurrentMapArea();
    long MinimapManager_GetCurrentMapLevel();
    void MinimapManager_EntranceSet(MDF* m);
    void MinimapManager_LastTouchedSet(MDF* m);
    void MinimapManager_IconsNofityUpdateNeeded(long);
    void MinimapManager_PathKeyRegister(object);
    void MinimapManager_PathGoalAdd(object);
    void MinimapManager_PathGoalRemove(object);
    void MinimapManager_ObjectRemove(object);
    void MinimapManager_ObjectAdd(object, long);
};

// m_vars (this+0x10)
struct PathKey_vars_ {
    long active;      // 0x00
    long areaA;       // 0x04
    long levelA;      // 0x08
    long areaB;       // 0x0C
    long levelB;      // 0x10
    long kind;        // 0x14
    long closed;      // 0x18
    long type;        // 0x1C
};

// m_initVars (this+0x14)
struct PathKey_init_ {
    char pad0[0x24];
    struct { long value; SCR_tt_StringID_ id; } ent[3];   // 0x24 .. 0x47
    void* zde;        // 0x48 (ZDE* / MDF*)
    long flags;       // 0x4C
    long key1;        // 0x50
    long key2;        // 0x54
};

class RS2_PathKey_libs : public SCR2CPP_BaseModel, public virtual Message_LIB, public virtual CheckPoint_LIB {
public:
    void* m_vars;        // 0x10
    void* m_initVars;    // 0x14
    void* m_staticVars;  // 0x18
    RS2_PathKey_libs(SCR* scr);
    virtual ~RS2_PathKey_libs();
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    void PathKey_Activate();
    void PathKey_Deactivate();
    void PathKey_HiddenGoal(long);
    void PathKey_SetCurrentMapPart(long);
    void PathKey_MinimapPartUpdate();
    void PathKey_CheckPlayer();
    long PathKey_ForceZoneUpdate();
    long PathKey_GetLevels(long, long);
    long PathKey_LevelByIndexGet(long);
    long PathKey_LevelByAreaGet(long);
    long PathKey_AreaByIndexGet(long);
    long PathKey_AreaLinkedGetByPart(long);
    long PathKey_GetType();
    long PathKey_IsAnOpenAreaTrigger();
    long PathKey_IsAnActiveUpDown();
    long PathKey_IsValidForRegister();
    long PathKey_IsValidWay();
    long PathKey_IsValidGoalLink();
    long PathKey_IsValidArrowDisplayer();
    long PathKey_IsClosed();
    long PathKey_IsActive();
    long PathKey_IsHiddenGoal();
    long PathKey_IsConnectedToAreaCode(long);
    void PathKey_Register();
    void PathKey_Unregister();
    void PathKey_SetAsObjective();
    void PathKey_UnsetAsObjective();
    long PathKey_ArrowPointFront();
    void PathKey_ArrowPointInverseTo(long);
    long PathKey_LastInit(ViD_tt_Stock_& stk);
    long PathKey_GetSafePlaceType();
    static long TRIGGER_PathKey_LastInit(void* self, ViD_tt_Stock_& stk);
    static void PathKey_Functions_StaticInit();
    long PathKey_Functions_Init(SCR* scr);
    static void PathKey_Public_StaticInit();
    long PathKey_Public_Init(SCR* scr);
    void PathKey_MessageImplementation_StaticInit();
    long PathKey_MessageImplementation_Init(SCR* scr);
    void PathKey_FrontMapDisplay();
    void PathKey_BackMapDisplay();
    void PathKey_SetClosed(long);
    void PathKey_SetCanLinkGoal(long);
    void PathKey_SetEntrance(long);
    long PathKey_IsEntrance();
    void PathKey_SetLeadToObjective(long);
    long PathKey_CanLeadToObjective();
};

void RS2_PathKey_libs::PathKey_Activate() {
    SCR2CPP_Context ctx(m_scr);
    ((PathKey_vars_*)m_vars)->active = 1;
}

void RS2_PathKey_libs::PathKey_Deactivate() {
    SCR2CPP_Context ctx(m_scr);
    ((PathKey_vars_*)m_vars)->active = 0;
}

void RS2_PathKey_libs::PathKey_HiddenGoal(long b) {
    SCR2CPP_Context ctx(m_scr);
    if (b) {
        ((PathKey_init_*)m_initVars)->flags |= 2;
    } else {
        ((PathKey_init_*)m_initVars)->flags &= ~2;
    }
}

void RS2_PathKey_libs::PathKey_SetCurrentMapPart(long b) {
    SCR2CPP_Context ctx(m_scr);
    if (b) {
        object o = ObjMe();
        ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13ea8)))->MinimapManager_SetCurrentMapArea(((PathKey_vars_*)m_vars)->areaA, ((PathKey_vars_*)m_vars)->levelA, o);
    } else {
        object o = ObjMe();
        ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13ea8)))->MinimapManager_SetCurrentMapArea(((PathKey_vars_*)m_vars)->areaB, ((PathKey_vars_*)m_vars)->levelB, o);
    }
}

void RS2_PathKey_libs::PathKey_MinimapPartUpdate() {
    SCR2CPP_Context ctx(m_scr);
    vector normal;
    vector dir;
    vector diff;
    vector b;
    vector a;
    OBJ_PosGet_C(m_obj, &a);
    OBJ_PosGet_C(lbl_1_bss_330, &b);
    diff.z = b.z - a.z;
    diff.y = b.y - a.y;
    diff.x = b.x - a.x;
    MTH_VecNormalize_C(&diff, &normal);
    switch (((PathKey_vars_*)m_vars)->kind) {
    case 1: {
        vector t;
        OBJ_SightGet_C(m_obj, &t);
        dir = t;
        break;
    }
    case 2: {
        vector t;
        OBJ_BankingGet_C(m_obj, &t);
        dir = t;
        break;
    }
    }
    if (((PathKey_vars_*)m_vars)->type == 9) {
        MDF* m = SCR_MdfMe_C();
        ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13ea8)))->MinimapManager_EntranceSet(m);
    }
    float dist = OBJ_Dist_C(m_obj, lbl_1_bss_330);
    if (dist > 8.0f) {
        long cur = ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13ea8)))->MinimapManager_GetCurrentMapArea();
        if (((PathKey_vars_*)m_vars)->areaB == cur) {
            ((PathKey_init_*)m_initVars)->flags |= 8;
            PathKey_SetCurrentMapPart(1);
        } else {
            ((PathKey_init_*)m_initVars)->flags &= ~8;
            PathKey_SetCurrentMapPart(0);
        }
    } else {
        float dot = MTH_VecDotProduct_C(&normal, &dir);
        if (dot > 0.0f) {
            long cur = ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13ea8)))->MinimapManager_GetCurrentMapArea();
            if (((PathKey_vars_*)m_vars)->areaA == cur) {
                long lvl = ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13ea8)))->MinimapManager_GetCurrentMapLevel();
                if (((PathKey_vars_*)m_vars)->levelA == lvl) goto END;
            }
            ((PathKey_init_*)m_initVars)->flags |= 8;
            PathKey_SetCurrentMapPart(1);
        } else {
            long cur = ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13ea8)))->MinimapManager_GetCurrentMapArea();
            if (((PathKey_vars_*)m_vars)->areaB == cur) {
                long lvl = ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13ea8)))->MinimapManager_GetCurrentMapLevel();
                if (((PathKey_vars_*)m_vars)->levelB == lvl) goto END;
            }
            ((PathKey_init_*)m_initVars)->flags &= ~8;
            PathKey_SetCurrentMapPart(0);
        }
    }
END:
    ;
}

void RS2_PathKey_libs::PathKey_CheckPlayer() {
    SCR2CPP_Context ctx(m_scr);
    if (((PathKey_vars_*)m_vars)->active != 0) {
        vector p;
        OBJ_PosGet_C(lbl_1_bss_330, &p);
        if (ZDE_ZdePosOverlap_C((ZDE*)((PathKey_init_*)m_initVars)->zde, &p)) {
            ((PathKey_init_*)m_initVars)->flags |= 0x10;
            MDF* m = SCR_MdfMe_C();
            ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13ea8)))->MinimapManager_LastTouchedSet(m);
        } else {
            if (((PathKey_init_*)m_initVars)->flags & 0x10) {
                PathKey_MinimapPartUpdate();
                ((PathKey_init_*)m_initVars)->flags -= 0x10;
            }
        }
    }
}

long RS2_PathKey_libs::PathKey_ForceZoneUpdate() {
    SCR2CPP_Context ctx(m_scr);
    if (((PathKey_init_*)m_initVars)->flags & 0x10) {
        PathKey_MinimapPartUpdate();
        ((PathKey_init_*)m_initVars)->flags -= 0x10;
        return 1;
    }
    return 0;
}

long RS2_PathKey_libs::PathKey_GetLevels(long a, long b) {
    SCR2CPP_Context ctx(m_scr);
    if (a == -1) {
        return (1 << ((PathKey_vars_*)m_vars)->levelB) | (1 << ((PathKey_vars_*)m_vars)->levelA);
    }
    if (((PathKey_vars_*)m_vars)->areaA == ((PathKey_vars_*)m_vars)->areaB) {
        if (b == ((PathKey_vars_*)m_vars)->levelA) return ((PathKey_vars_*)m_vars)->levelB;
        return ((PathKey_vars_*)m_vars)->levelA;
    }
    if (a == ((PathKey_vars_*)m_vars)->areaA) return ((PathKey_vars_*)m_vars)->levelA;
    return ((PathKey_vars_*)m_vars)->levelB;
}

long RS2_PathKey_libs::PathKey_LevelByIndexGet(long idx) {
    SCR2CPP_Context ctx(m_scr);
    if (idx != -1) {
        if (idx != 0) return ((PathKey_vars_*)m_vars)->levelB;
        return ((PathKey_vars_*)m_vars)->levelA;
    } else {
        if (((PathKey_vars_*)m_vars)->type == 9 || ((PathKey_vars_*)m_vars)->type == 7) return (1 << ((PathKey_vars_*)m_vars)->levelA) | (1 << ((PathKey_vars_*)m_vars)->levelB);
        return 1 << ((PathKey_vars_*)m_vars)->levelA;
    }
}

long RS2_PathKey_libs::PathKey_LevelByAreaGet(long area) {
    SCR2CPP_Context ctx(m_scr);
    if (((PathKey_vars_*)m_vars)->type == 7) return (1 << ((PathKey_vars_*)m_vars)->levelA) | (1 << ((PathKey_vars_*)m_vars)->levelB);
    if (((PathKey_vars_*)m_vars)->areaA == area) return ((PathKey_vars_*)m_vars)->levelA;
    return ((PathKey_vars_*)m_vars)->levelB;
}

long RS2_PathKey_libs::PathKey_AreaByIndexGet(long idx) {
    SCR2CPP_Context ctx(m_scr);
    if (idx != -1) {
        if (idx != 0) return ((PathKey_vars_*)m_vars)->areaB;
        return ((PathKey_vars_*)m_vars)->areaA;
    } else {
        if (((PathKey_vars_*)m_vars)->type == 9) return (1 << ((PathKey_vars_*)m_vars)->areaA) | (1 << ((PathKey_vars_*)m_vars)->areaB);
        return 1 << ((PathKey_vars_*)m_vars)->areaA;
    }
}

long RS2_PathKey_libs::PathKey_AreaLinkedGetByPart(long part) {
    SCR2CPP_Context ctx(m_scr);
    if (((PathKey_vars_*)m_vars)->areaA == part) return ((PathKey_vars_*)m_vars)->areaB;
    return ((PathKey_vars_*)m_vars)->areaA;
}

long RS2_PathKey_libs::PathKey_GetType() {
    SCR2CPP_Context ctx(m_scr);
    long t = ((PathKey_vars_*)m_vars)->type;
    if (t != 0x3e7) {
        return t;
    }
    return 2;
}

long RS2_PathKey_libs::PathKey_IsAnOpenAreaTrigger() {
    SCR2CPP_Context ctx(m_scr);
    long r = 0;
    if (((PathKey_vars_*)m_vars)->type == 9 && ((PathKey_vars_*)m_vars)->closed == 0) r = 1;
    return r;
}

long RS2_PathKey_libs::PathKey_IsAnActiveUpDown() {
    SCR2CPP_Context ctx(m_scr);
    long r = 0;
    if (((PathKey_vars_*)m_vars)->type == 7 && ((PathKey_vars_*)m_vars)->active != 0) r = 1;
    return r;
}

long RS2_PathKey_libs::PathKey_IsValidForRegister() {
    SCR2CPP_Context ctx(m_scr);
    long r = 0;
    if (((PathKey_vars_*)m_vars)->type != -1 && ((PathKey_vars_*)m_vars)->active != 0) r = 1;
    return r;
}

long RS2_PathKey_libs::PathKey_IsValidWay() {
    SCR2CPP_Context ctx(m_scr);
    long r = 0;
    long c = 0;
    PathKey_vars_* v = (PathKey_vars_*)m_vars;
    long c1 = 1;
    long t = v->type;
    if (t == 9) goto A1;
    if (t == 7) goto A1;
    c1 = 0;
A1:
    if (c1 != 0) {
        if (v->closed == 0) c = 1;
    }
    if (c != 0) {
        if (v->active != 0) r = 1;
    }
    return r;
}

long RS2_PathKey_libs::PathKey_IsValidGoalLink() {
    SCR2CPP_Context ctx(m_scr);
    return (((PathKey_init_*)m_initVars)->flags & 0x80) == 0;
}

long RS2_PathKey_libs::PathKey_IsValidArrowDisplayer() {
    SCR2CPP_Context ctx(m_scr);
    long a = ((PathKey_vars_*)m_vars)->areaA;
    long b = ((PathKey_vars_*)m_vars)->areaB;
    return (b - a) != 0;
}

long RS2_PathKey_libs::PathKey_IsClosed() {
    SCR2CPP_Context ctx(m_scr);
    return ((PathKey_vars_*)m_vars)->closed;
}

long RS2_PathKey_libs::PathKey_IsActive() {
    SCR2CPP_Context ctx(m_scr);
    return ((PathKey_vars_*)m_vars)->active;
}

long RS2_PathKey_libs::PathKey_IsHiddenGoal() {
    SCR2CPP_Context ctx(m_scr);
    return ((PathKey_init_*)m_initVars)->flags & 2;
}

long RS2_PathKey_libs::PathKey_IsConnectedToAreaCode(long code) {
    SCR2CPP_Context ctx(m_scr);
    long r = 1;
    if (((PathKey_init_*)m_initVars)->key1 == code) goto END;
    if (((PathKey_init_*)m_initVars)->key2 == code) goto END;
    r = 0;
END:
    ;
    return r;
}

void RS2_PathKey_libs::PathKey_Register() {
    SCR2CPP_Context ctx(m_scr);
    if (!(((PathKey_init_*)m_initVars)->flags & 0x20)) {
        object o = ObjMe();
        ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13ea8)))->MinimapManager_ObjectAdd(o, ((PathKey_vars_*)m_vars)->type);
        ((PathKey_init_*)m_initVars)->flags |= 0x20;
    }
}

void RS2_PathKey_libs::PathKey_Unregister() {
    SCR2CPP_Context ctx(m_scr);
    if (((PathKey_init_*)m_initVars)->flags & 0x20) {
        object o = ObjMe();
        ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13ea8)))->MinimapManager_ObjectRemove(o);
        ((PathKey_init_*)m_initVars)->flags &= ~0x20;
    }
}

void RS2_PathKey_libs::PathKey_SetAsObjective() {
    SCR2CPP_Context ctx(m_scr);
    if (((PathKey_vars_*)m_vars)->type == 3) {
        ((PathKey_vars_*)m_vars)->type = 0x3e7;
    } else {
        ((PathKey_vars_*)m_vars)->type = 2;
    }
}

void RS2_PathKey_libs::PathKey_UnsetAsObjective() {
    SCR2CPP_Context ctx(m_scr);
    if (((PathKey_vars_*)m_vars)->type == 0x3e7) {
        ((PathKey_vars_*)m_vars)->type = 3;
    } else {
        ((PathKey_vars_*)m_vars)->type = -1;
    }
    ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13ea8)))->MinimapManager_IconsNofityUpdateNeeded(-1);
}

long RS2_PathKey_libs::PathKey_ArrowPointFront() {
    SCR2CPP_Context ctx(m_scr);
    return ((PathKey_init_*)m_initVars)->flags & 8;
}

void RS2_PathKey_libs::PathKey_ArrowPointInverseTo(long part) {
    SCR2CPP_Context ctx(m_scr);
    if (((PathKey_vars_*)m_vars)->areaB == part) {
        ((PathKey_init_*)m_initVars)->flags |= 8;
    } else {
        ((PathKey_init_*)m_initVars)->flags &= ~8;
    }
}

long RS2_PathKey_libs::PathKey_LastInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    ((PathKey_init_*)m_initVars)->zde = OBJ_MDFGet_C(m_obj, 0x13, 0);
    ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13ea8)))->MinimapManager_PathKeyRegister(ObjMe());
    ((PathKey_init_*)m_initVars)->key1 = (((PathKey_vars_*)m_vars)->levelA << 8) | ((PathKey_vars_*)m_vars)->areaA;
    ((PathKey_init_*)m_initVars)->key2 = (((PathKey_vars_*)m_vars)->levelB << 8) | ((PathKey_vars_*)m_vars)->areaB;
    ((CheckPoint_LIB*)this)->Actor_UpdateDataFromLastCheckpoint(ObjMe());
    MDF_ControlApplySet_C((MDF*)m_scr, 0);
    ((Message_LIB*)this)->MSGLIB_RegisterMe();
    return 1;
}

long RS2_PathKey_libs::PathKey_GetSafePlaceType() {
    SCR2CPP_Context ctx(m_scr);
    if (((PathKey_vars_*)m_vars)->areaA == 0x1f && ((PathKey_vars_*)m_vars)->areaB == -1) return ((PathKey_vars_*)m_vars)->levelA;
    if (((PathKey_vars_*)m_vars)->areaB == 0x1f && ((PathKey_vars_*)m_vars)->areaA == -1) return ((PathKey_vars_*)m_vars)->levelB;
    return -1;
}

long RS2_PathKey_libs::TRIGGER_PathKey_LastInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_PathKey_libs*)self)->PathKey_LastInit(stk);
}

void RS2_PathKey_libs::PathKey_Functions_StaticInit() {
    lbl_1_bss_330 = (OBJ*)LOA_pt_KeySearchRealAddress(0x0830030c, 0);
}

long RS2_PathKey_libs::PathKey_Functions_Init(SCR* scr) {
    return 0;
}

void RS2_PathKey_libs::PathKey_Public_StaticInit() {
}

long RS2_PathKey_libs::PathKey_Public_Init(SCR* scr) {
    return 0;
}

void RS2_PathKey_libs::MSGLIB_DoAction(long action) {
    SCR2CPP_Context ctx(m_scr);
    switch (action) {
    case 1: ((PathKey_vars_*)m_vars)->active = 1; break;
    case 2: ((PathKey_vars_*)m_vars)->active = 0; break;
    case 3: ((PathKey_vars_*)m_vars)->closed = 1; break;
    case 4: ((PathKey_vars_*)m_vars)->closed = 0; break;
    case 5: {
        object o = ObjMe();
        ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13ea8)))->MinimapManager_PathGoalAdd(o);
        break;
    }
    case 6: {
        object o = ObjMe();
        ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13ea8)))->MinimapManager_PathGoalRemove(o);
        break;
    }
    case 7: ((PathKey_init_*)m_initVars)->flags &= ~0x80; break;
    case 8: ((PathKey_init_*)m_initVars)->flags |= 0x80; break;
    case 9: ((PathKey_init_*)m_initVars)->flags &= ~2; break;
    case 10: ((PathKey_init_*)m_initVars)->flags |= 2; break;
    default:
        DBG_TraceString_C(m_scr, 4, "Message : The given action is unrecognized for this object");
        break;
    }
    ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13ea8)))->MinimapManager_IconsNofityUpdateNeeded(-1);
}

void RS2_PathKey_libs::MSGLIB_ParseMessage(SCR_tt_StringID_ id, long arg) {
    SCR2CPP_Context ctx(m_scr);
    long mask;
    long i;
    for (i = 0; i < 3; i++) {
        if (SCR_StringIDIsEqual_C(id, ((PathKey_init_*)m_initVars)->ent[i].id)) {
            mask = 1 << (0x1e - i);
            if ((((PathKey_init_*)m_initVars)->flags & mask) == 0 || arg != 0) {
                SCR_tt_StringID_ copy = id;
                ((Message_LIB*)this)->MSGLIB_DebugReception(ObjMe(), copy, ((PathKey_init_*)m_initVars)->ent[i].value, 1);
                this->MSGLIB_DoAction(((PathKey_init_*)m_initVars)->ent[i].value);
                ((PathKey_init_*)m_initVars)->flags |= mask;
            }
        }
    }
}

void RS2_PathKey_libs::MSGLIB_RegisterMe() {
    SCR2CPP_Context ctx(m_scr);
    SCR_tt_StringID_ buf[3];
    OBJ* o;
    long i;
    long count = 0;
    for (i = 0; i < 3; i++) {
        SCR_tt_StringID_ id = ((PathKey_init_*)m_initVars)->ent[i].id;
        if (((Message_LIB*)this)->MSGLIB_IsValidID(id)) {
            buf[count].id = ((PathKey_init_*)m_initVars)->ent[i].id.id;
            buf[count].id2 = ((PathKey_init_*)m_initVars)->ent[i].id.id2;
            count++;
        }
    }
    if (count != 0) {
        o = m_obj;
        OBJ_ListSet_C(o, OBJ_ListGet_C(o) | 0x4000);
        ((Message_LIB*)this)->MSGLIB_CheckMessages(ObjMe(), buf, count);
    }
}

void RS2_PathKey_libs::PathKey_MessageImplementation_StaticInit() {
}

long RS2_PathKey_libs::PathKey_MessageImplementation_Init(SCR* scr) {
    return 0;
}

void RS2_PathKey_libs::PathKey_FrontMapDisplay() {
    SCR2CPP_Context ctx(m_scr);
    object o = ObjMe();
    ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13ea8)))->MinimapManager_SetCurrentMapArea(((PathKey_vars_*)m_vars)->areaA, ((PathKey_vars_*)m_vars)->levelA, o);
}

void RS2_PathKey_libs::PathKey_BackMapDisplay() {
    SCR2CPP_Context ctx(m_scr);
    object o = ObjMe();
    ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13ea8)))->MinimapManager_SetCurrentMapArea(((PathKey_vars_*)m_vars)->areaB, ((PathKey_vars_*)m_vars)->levelB, o);
}

void RS2_PathKey_libs::PathKey_SetClosed(long c) {
    SCR2CPP_Context ctx(m_scr);
    ((PathKey_vars_*)m_vars)->closed = c;
    ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13ea8)))->MinimapManager_IconsNofityUpdateNeeded(-1);
}

void RS2_PathKey_libs::PathKey_SetCanLinkGoal(long b) {
    SCR2CPP_Context ctx(m_scr);
    if (b) {
        ((PathKey_init_*)m_initVars)->flags &= ~0x80;
    } else {
        ((PathKey_init_*)m_initVars)->flags |= 0x80;
    }
    ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13ea8)))->MinimapManager_IconsNofityUpdateNeeded(-1);
}

void RS2_PathKey_libs::PathKey_SetEntrance(long b) {
    SCR2CPP_Context ctx(m_scr);
    if (b) {
        ((PathKey_init_*)m_initVars)->flags |= 0x40;
    } else {
        ((PathKey_init_*)m_initVars)->flags &= ~0x40;
    }
}

long RS2_PathKey_libs::PathKey_IsEntrance() {
    SCR2CPP_Context ctx(m_scr);
    return ((PathKey_init_*)m_initVars)->flags & 0x40;
}

void RS2_PathKey_libs::PathKey_SetLeadToObjective(long b) {
    SCR2CPP_Context ctx(m_scr);
    if (b) {
        ((PathKey_init_*)m_initVars)->flags |= 4;
    } else {
        ((PathKey_init_*)m_initVars)->flags &= ~4;
    }
}

long RS2_PathKey_libs::PathKey_CanLeadToObjective() {
    SCR2CPP_Context ctx(m_scr);
    return ((PathKey_init_*)m_initVars)->flags & 4;
}
