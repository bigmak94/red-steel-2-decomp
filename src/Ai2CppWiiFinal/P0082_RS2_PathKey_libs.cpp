#include "ai2cpp/interfaces.h"

struct ViD_tt_Stock_;
long SCR_ObjMe_C();
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);

class RS2_MinimapManager_libs {
public:
    void MinimapManager_PathGoalAdd(object o);
    void MinimapManager_GoalHideWay(object o);
    void MinimapManager_IconsNofityUpdateNeeded(long v);
};

class RS2_PathKey_libs : public SCR2CPP_BaseModel, public virtual Message_LIB, public virtual CheckPoint_LIB {
public:
    void* m_vars;        // 0x10
    void* m_initVars;    // 0x14
    void* m_staticVars;  // 0x18
    long m_pkFunctions;  // 0x1C
    long m_pkPublic;     // 0x20
    long m_pkMsgImpl;    // 0x24
    long m_pkAreaCB;     // 0x28
    long m_pkCheckPoint; // 0x2C
    RS2_PathKey_libs(SCR* scr);
    virtual ~RS2_PathKey_libs();
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    static void StaticInit();
    void Init(SCR* scr);
    static long TRIGGER_TExec_PathKey_SetWayToGoal(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_PathKey_SetClosed(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_PathKey_SetActive(void* self, ViD_tt_Stock_& stk);
    long TExec_PathKey_SetWayToGoal(ViD_tt_Stock_& stk);
    long TExec_PathKey_SetClosed(ViD_tt_Stock_& stk);
    long TExec_PathKey_SetActive(ViD_tt_Stock_& stk);
    void PathKey_SetCanLinkGoal(long v);
    void PathKey_SetClosed(long v);
    static void PathKey_AreaCB_StaticInit();
    long PathKey_AreaCB_Init(SCR* scr);
    static void PathKey_CheckPoint_StaticInit();
    long PathKey_CheckPoint_Init(SCR* scr);
    long PathKey_Functions_Init(SCR* scr);
    long PathKey_Public_Init(SCR* scr);
    long PathKey_MessageImplementation_Init(SCR* scr);
    static void PathKey_Functions_StaticInit();
    static void PathKey_Public_StaticInit();
    static void PathKey_MessageImplementation_StaticInit();
};

// Object handle built from a raw script handle (docs/DISCOVERIES.md, SOLVED ObjMe).
struct PK_ObjFromHandle : object { PK_ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object PK_ObjMe() { return PK_ObjFromHandle(SCR_ObjMe_C()); }
inline RS2_MinimapManager_libs* PK_Minimap() {
    return (RS2_MinimapManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13ea8));
}

long RS2_PathKey_libs::TExec_PathKey_SetWayToGoal(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    PathKey_SetCanLinkGoal(*(long*)&stk);
    PK_Minimap()->MinimapManager_IconsNofityUpdateNeeded(-1);
    return 0;
}

long RS2_PathKey_libs::TExec_PathKey_SetClosed(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    PathKey_SetClosed(*(long*)&stk);
    return 0;
}

long RS2_PathKey_libs::TExec_PathKey_SetActive(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)m_vars = *(long*)&stk;
    PK_Minimap()->MinimapManager_IconsNofityUpdateNeeded(-1);
    return 1;
}

long RS2_PathKey_libs::TRIGGER_TExec_PathKey_SetWayToGoal(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_PathKey_libs*)self)->TExec_PathKey_SetWayToGoal(stk);
}

long RS2_PathKey_libs::TRIGGER_TExec_PathKey_SetClosed(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_PathKey_libs*)self)->TExec_PathKey_SetClosed(stk);
}

long RS2_PathKey_libs::TRIGGER_TExec_PathKey_SetActive(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_PathKey_libs*)self)->TExec_PathKey_SetActive(stk);
}

void RS2_PathKey_libs::Actor_CheckpointExchange(long* data, long mode) {
    SCR2CPP_Context ctx(m_scr);
    if (mode != 0) {
        ((long*)m_vars)[0] = data[0] & 1;
        ((long*)m_vars)[6] = data[0] & 2;
        ((long*)m_initVars)[19] = data[1];
        if (data[0] & 4) {
            if (((long*)m_vars)[7] == 3) {
                ((long*)m_vars)[7] = 0x3e7;
            } else {
                ((long*)m_vars)[7] = 2;
            }
            PK_Minimap()->MinimapManager_PathGoalAdd(PK_ObjMe());
        }
        if (((long*)m_initVars)[19] & 2) {
            PK_Minimap()->MinimapManager_GoalHideWay(PK_ObjMe());
        }
    } else {
        if (((long*)m_vars)[0] != 0) {
            data[0] = 1;
        }
        if (((long*)m_vars)[6] != 0) {
            data[0] |= 2;
        }
        if (((long*)m_vars)[7] == 2 || ((long*)m_vars)[7] == 0x3e7) {
            data[0] |= 4;
        }
        data[1] = ((long*)m_initVars)[19];
    }
}

long RS2_PathKey_libs::Actor_CheckpointPersistancy() {
    SCR2CPP_Context ctx(m_scr);
    if (((long*)m_vars)[8] != 0) {
        return 4;
    }
    return 3;
}

RS2_PathKey_libs::RS2_PathKey_libs(SCR* scr) {
    Message_LIB::Init(scr);
    CheckPoint_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

RS2_PathKey_libs::~RS2_PathKey_libs() {}

void RS2_PathKey_libs::StaticInit() {
    PathKey_Functions_StaticInit();
    PathKey_Public_StaticInit();
    PathKey_MessageImplementation_StaticInit();
    PathKey_AreaCB_StaticInit();
    PathKey_CheckPoint_StaticInit();
}

void RS2_PathKey_libs::Init(SCR* scr) {
    m_pkFunctions = PathKey_Functions_Init(scr);
    m_pkPublic = PathKey_Public_Init(scr);
    m_pkMsgImpl = PathKey_MessageImplementation_Init(scr);
    m_pkAreaCB = PathKey_AreaCB_Init(scr);
    m_pkCheckPoint = PathKey_CheckPoint_Init(scr);
}

void RS2_PathKey_libs::PathKey_AreaCB_StaticInit() {}

long RS2_PathKey_libs::PathKey_AreaCB_Init(SCR* scr) {
    return 0;
}

void RS2_PathKey_libs::PathKey_CheckPoint_StaticInit() {}

long RS2_PathKey_libs::PathKey_CheckPoint_Init(SCR* scr) {
    return 0;
}
