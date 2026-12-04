#include "ai2cpp/interfaces.h"

// External helpers (declared only).
struct MDF;
struct MTH_tt_Vector3;
struct ViD_tt_Stock_;
void* SCR_go_GetNativeObject(SCR* scr);
void* SCR_go_GetUniverseInit();
long SCR_ObjMe_C();
void* OBJ_GetModifier(SCR* scr, object a, object b, unsigned long c);
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
void OBJ_HieResetFather_C(OBJ* o);
void OBJ_SightSet_C(OBJ* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void OBJ_ControlSet_C(OBJ* o, long a, long b);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_PosSet_C(OBJ* o, MTH_tt_Vector3* v);

extern unsigned long lbl_1_bss_298;
extern unsigned long lbl_1_bss_29C;
extern void* lbl_1_bss_2A0;

class RS2_Minimap_libs {
public:
    long Minimap_IsActivated();
    void Minimap_SetActivate(long a);
    long Minimap_GetCurrentMapArea();
    long Minimap_GetCurrentMapLevel();
    void Minimap_SetCurrentMapArea(long a, long b, object o, long c);
    long Minimap_GetCurrentMapAreaCode();
    void Minimap_UpdateIconsStates();
    void Minimap_CornerMode();
    void Minimap_HideMode();
    void Minimap_GotoNextMovingStyle();
    void Minimap_ChangeCurrentLevel(long l);
    void Minimap_Init(object o);
    void Minimap_SetCurrentMapPart(long a, object o, long b);
    void Minimap_ObjectAdd(object o, long a);
    void Minimap_ObjectModifyState(object o, long a);
    void Minimap_ObjectRemove(object o);
};

class RS2_PathManager_libs {
public:
    void PathManager_UpdateIcons(long a);
    void PathManager_NotifyUpdateNeeded(long a);
    void PathManager_GoalAdd(object o);
    void PathManager_GoalRemove(object o);
    void PathManager_GoalAddSafePlace(long a);
    void PathManager_GoalRemoveSafePlace(long a);
    void PathManager_GoalHideWay(object o);
    void PathManager_KeyRegister(object o);
    void PathManager_EntranceSet(MDF* m);
    void PathManager_LastTouchedSet(MDF* m);
    void PathManager_ForcePathKeyUpdate();
};

// Layout of the state block (m_state, +0x8 of the model).
struct MinimapMgr_State_ {
    char pad0[0x2C];
    long f2C;
    long f30;
};

// Layout of the vars block (m_vars, +0xC of the model).
struct MinimapMgr_Vars_ {
    char pad0[0x34];
    void* f34;
    void* f38;   // native minimap handle
    long f3C;
    long f40;
    void* f44;   // path manager handle
    void* f48;
    void* f4C;
};

#define MM_VARS ((MinimapMgr_Vars_*)m_vars)
#define MM_STATE ((MinimapMgr_State_*)m_state)

class RS2_MinimapManager_libs : public SCR2CPP_BaseModel {
public:
    void* m_state;   // 0x8
    void* m_vars;    // 0xC
    RS2_MinimapManager_libs(SCR* scr);
    virtual ~RS2_MinimapManager_libs();
    long MinimapManager_IsActivated();
    void MinimapManager_SetActivate(long a);
    long MinimapManager_GetCurrentMapArea();
    long MinimapManager_GetCurrentMapLevel();
    void MinimapManager_SetCurrentMapArea(long a, long b, object o);
    void MinimapManager_UpdateIcons();
    void MinimapManager_IconsNofityUpdateNeeded(long a);
    void MinimapManager_IconsDisplay();
    object MinimapManager_GetMinimapScaleGao();
    object MinimapManager_GetMinimapIconScaleGao();
    void MinimapManager_PosInCorner();
    void MinimapManager_ChangeLevel(long l);
    void MinimapManager_ModeCorner();
    void MinimapManager_ModeHide();
    void MinimapManager_Init();
    void MinimapManager_Hide();
    void MinimapManager_Show();
    void MinimapManager_ShowForced();
    void MinimapManager_NextMode();
    long MinimapManager_GetMode();
    void MinimapManager_FightMode(long on);
    void MinimapManager_Register(object o);
    void MinimapManager_PathManagerRegister(object o);
    void MinimapManager_PathManagerUnregister(object o);
    long MinimapManager_IsPathManagerRegistered();
    void MinimapManager_Reset();
    void MinimapManager_ObjectAdd(object o, long a);
    void MinimapManager_ObjectModifyState(object o, long a);
    void MinimapManager_ObjectRemove(object o);
    void MinimapManager_PathGoalAdd(object o);
    void MinimapManager_PathGoalRemove(object o);
    void MinimapManager_PathGoalSafePlaceAdd(long a);
    void MinimapManager_PathGoalSafePlaceRemove(long a);
    void MinimapManager_GoalHideWay(object o);
    void MinimapManager_PathKeyRegister(object o);
    void MinimapManager_EntranceSet(MDF* m);
    void MinimapManager_LastTouchedSet(MDF* m);
    void MinimapManager_ForcePathKeyUpdate();
    void MinimapManager_Base_StaticInit();
    long MinimapManager_Base_Init(SCR* scr);
    long MinimapManager_FirstInit(ViD_tt_Stock_& stk);
    long MinimapManager_LastInit(ViD_tt_Stock_& stk);
    long TExec_MinimapManager_ChangeMapPart(ViD_tt_Stock_& stk);
    long TExec_MinimapManager_FightModeOn(ViD_tt_Stock_& stk);
    long TExec_MinimapManager_FightModeOff(ViD_tt_Stock_& stk);
    long TExec_MinimapManager_Hide(ViD_tt_Stock_& stk);
    long TExec_MinimapManager_Show(ViD_tt_Stock_& stk);
    long TExec_MinimapManager_ShowForced(ViD_tt_Stock_& stk);
    long TMinimapManager_PathGoalAdd(ViD_tt_Stock_& stk);
};

void RS2_MinimapManager_libs::MinimapManager_Base_StaticInit() {
    lbl_1_bss_29C = 0x1d30289c;
    lbl_1_bss_298 = 0x1d3007c4;
}

long RS2_MinimapManager_libs::MinimapManager_Base_Init(SCR* scr) {
    return 0;
}

long RS2_MinimapManager_libs::MinimapManager_IsActivated() {
    SCR2CPP_Context ctx(m_scr);
    if (MM_VARS->f38) {
        return ((RS2_Minimap_libs*)SCR_go_GetNativeObject((SCR*)MM_VARS->f38))->Minimap_IsActivated();
    }
    return 0;
}

void RS2_MinimapManager_libs::MinimapManager_SetActivate(long a) {
    SCR2CPP_Context ctx(m_scr);
    if (MM_VARS->f38) {
        ((RS2_Minimap_libs*)SCR_go_GetNativeObject((SCR*)MM_VARS->f38))->Minimap_SetActivate(a);
    }
}

long RS2_MinimapManager_libs::MinimapManager_GetCurrentMapArea() {
    SCR2CPP_Context ctx(m_scr);
    if (MM_VARS->f38) {
        return ((RS2_Minimap_libs*)SCR_go_GetNativeObject((SCR*)MM_VARS->f38))->Minimap_GetCurrentMapArea();
    }
    return -1;
}

long RS2_MinimapManager_libs::MinimapManager_GetCurrentMapLevel() {
    SCR2CPP_Context ctx(m_scr);
    if (MM_VARS->f38) {
        return ((RS2_Minimap_libs*)SCR_go_GetNativeObject((SCR*)MM_VARS->f38))->Minimap_GetCurrentMapLevel();
    }
    return -1;
}

void RS2_MinimapManager_libs::MinimapManager_SetCurrentMapArea(long a, long b, object o) {
    SCR2CPP_Context ctx(m_scr);
    if (MM_VARS->f38) {
        if (MM_VARS->f44) {
            ((RS2_PathManager_libs*)SCR_go_GetNativeObject((SCR*)MM_VARS->f44))->PathManager_UpdateIcons(a + (b << 8));
        }
        ((RS2_Minimap_libs*)SCR_go_GetNativeObject((SCR*)MM_VARS->f38))->Minimap_SetCurrentMapArea(a, b, o, 0);
    }
}

void RS2_MinimapManager_libs::MinimapManager_UpdateIcons() {
    SCR2CPP_Context ctx(m_scr);
    if (MM_VARS->f44) {
        long code = ((RS2_Minimap_libs*)SCR_go_GetNativeObject((SCR*)MM_VARS->f38))->Minimap_GetCurrentMapAreaCode();
        ((RS2_PathManager_libs*)SCR_go_GetNativeObject((SCR*)MM_VARS->f44))->PathManager_UpdateIcons(code);
    }
}

void RS2_MinimapManager_libs::MinimapManager_IconsNofityUpdateNeeded(long a) {
    SCR2CPP_Context ctx(m_scr);
    if (MM_VARS->f44) {
        ((RS2_PathManager_libs*)SCR_go_GetNativeObject((SCR*)MM_VARS->f44))->PathManager_NotifyUpdateNeeded(a);
    }
}

void RS2_MinimapManager_libs::MinimapManager_IconsDisplay() {
    SCR2CPP_Context ctx(m_scr);
    if (MM_VARS->f38) {
        ((RS2_Minimap_libs*)SCR_go_GetNativeObject((SCR*)MM_VARS->f38))->Minimap_UpdateIconsStates();
    }
}

object RS2_MinimapManager_libs::MinimapManager_GetMinimapScaleGao() {
    SCR2CPP_Context ctx(m_scr);
    return *(object*)&MM_VARS->f48;
}

object RS2_MinimapManager_libs::MinimapManager_GetMinimapIconScaleGao() {
    SCR2CPP_Context ctx(m_scr);
    return *(object*)&MM_VARS->f4C;
}

void RS2_MinimapManager_libs::MinimapManager_PosInCorner() {
    SCR2CPP_Context ctx(m_scr);
    vector pos;
    OBJ_PosGet_C((OBJ*)MM_VARS->f48, &pos);
    OBJ_PosSet_C(m_obj, &pos);
}

void RS2_MinimapManager_libs::MinimapManager_ChangeLevel(long l) {
    SCR2CPP_Context ctx(m_scr);
    if (MM_VARS->f38) {
        ((RS2_Minimap_libs*)SCR_go_GetNativeObject((SCR*)MM_VARS->f38))->Minimap_ChangeCurrentLevel(l);
    }
}

void RS2_MinimapManager_libs::MinimapManager_ModeCorner() {
    SCR2CPP_Context ctx(m_scr);
    if (MM_VARS->f38) {
        ((RS2_Minimap_libs*)SCR_go_GetNativeObject((SCR*)MM_VARS->f38))->Minimap_CornerMode();
    }
    MinimapManager_PosInCorner();
}

void RS2_MinimapManager_libs::MinimapManager_ModeHide() {
    SCR2CPP_Context ctx(m_scr);
    if (MM_VARS->f38) {
        ((RS2_Minimap_libs*)SCR_go_GetNativeObject((SCR*)MM_VARS->f38))->Minimap_HideMode();
    }
}

// extra unused last parameter: evaluated first (right to left), so the up-vector temp gets the lowest slot
inline void MM_SightSet(OBJ* o, const vector& a, const vector& b, const vector*) { OBJ_SightSet_C(o, (MTH_tt_Vector3*)&a, (MTH_tt_Vector3*)&b); }
void RS2_MinimapManager_libs::MinimapManager_Init() {
    SCR2CPP_Context ctx(m_scr);
    OBJ_HieResetFather_C(m_obj);
    vector* a;
    MM_SightSet(m_obj, vector(0.0f, 0.0f, 1.0f), vector(-a->x, -a->y, -a->z), a = &vector(0.0f, 1.0f, 0.0f));
    MinimapManager_ModeHide();
    OBJ_ControlSet_C(m_obj, 0x40000, 0);
}

void RS2_MinimapManager_libs::MinimapManager_Hide() {
    SCR2CPP_Context ctx(m_scr);
    MM_VARS->f3C = MM_VARS->f3C + 1;
    if (MM_VARS->f40) {
        MM_STATE->f30 = 2;
    } else {
        if (MM_STATE->f2C == 1) {
            MinimapManager_ModeHide();
        }
        MM_STATE->f2C = 2;
    }
}

void RS2_MinimapManager_libs::MinimapManager_Show() {
    SCR2CPP_Context ctx(m_scr);
    MM_VARS->f3C = MM_VARS->f3C - 1;
    if (MM_VARS->f40) {
        MM_STATE->f30 = 1;
    } else if (MM_VARS->f3C < 1) {
        MM_STATE->f2C = 1;
        MinimapManager_ModeCorner();
        MM_VARS->f3C = 0;
    }
}

void RS2_MinimapManager_libs::MinimapManager_ShowForced() {
    SCR2CPP_Context ctx(m_scr);
    MM_VARS->f3C = 1;
    MinimapManager_Show();
}

void RS2_MinimapManager_libs::MinimapManager_NextMode() {
    SCR2CPP_Context ctx(m_scr);
    if (MM_VARS->f38 && !MM_VARS->f40) {
        ((RS2_Minimap_libs*)SCR_go_GetNativeObject((SCR*)MM_VARS->f38))->Minimap_GotoNextMovingStyle();
    }
}

long RS2_MinimapManager_libs::MinimapManager_GetMode() {
    SCR2CPP_Context ctx(m_scr);
    return MM_STATE->f2C;
}

void RS2_MinimapManager_libs::MinimapManager_FightMode(long on) {
    SCR2CPP_Context ctx(m_scr);
    if (MM_VARS->f38) {
        if (on != 0 && MM_VARS->f40 == 0) {
            MM_VARS->f40 = on;
            MM_STATE->f30 = MM_STATE->f2C;
            MinimapManager_ModeHide();
            MM_STATE->f2C = 2;
        } else if (on == 0 && MM_VARS->f40 != 0) {
            MM_VARS->f40 = on;
            if (MM_STATE->f30 == 1) {
                MinimapManager_ModeCorner();
                MM_STATE->f2C = 1;
            }
        }
    }
}

void RS2_MinimapManager_libs::MinimapManager_Register(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (o.m_handle != 0) {
        MM_VARS->f34 = (void*)*(volatile long*)&o.m_handle;
        object a;
        a.m_handle = MM_VARS->f34;
        MM_VARS->f38 = OBJ_GetModifier(m_scr, *(object*)&m_obj, a, lbl_1_bss_298);
        object me;
        me.m_handle = (void*)SCR_ObjMe_C();
        ((RS2_Minimap_libs*)SCR_go_GetNativeObject((SCR*)MM_VARS->f38))->Minimap_Init(me);
        MM_STATE->f2C = 1;
        MinimapManager_ModeCorner();
    }
}

void RS2_MinimapManager_libs::MinimapManager_PathManagerRegister(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (o.m_handle) {
        object a = o;
        MM_VARS->f44 = OBJ_GetModifier(m_scr, *(object*)&m_obj, a, lbl_1_bss_29C);
    }
}

void RS2_MinimapManager_libs::MinimapManager_PathManagerUnregister(object o) {
    SCR2CPP_Context ctx(m_scr);
    object a = o;
    if (OBJ_GetModifier(m_scr, *(object*)&m_obj, a, lbl_1_bss_29C) == MM_VARS->f44) {
        MM_VARS->f44 = 0;
    }
}

long RS2_MinimapManager_libs::MinimapManager_IsPathManagerRegistered() {
    SCR2CPP_Context ctx(m_scr);
    return MM_VARS->f44 != 0;
}

void RS2_MinimapManager_libs::MinimapManager_Reset() {
    SCR2CPP_Context ctx(m_scr);
    MM_VARS->f34 = 0;
    MM_VARS->f38 = 0;
    MM_STATE->f2C = 1;
    MinimapManager_Init();
}

void RS2_MinimapManager_libs::MinimapManager_ObjectAdd(object o, long a) {
    SCR2CPP_Context ctx(m_scr);
    if (MM_VARS->f38) {
        ((RS2_Minimap_libs*)SCR_go_GetNativeObject((SCR*)MM_VARS->f38))->Minimap_ObjectAdd(o, a);
    }
}

void RS2_MinimapManager_libs::MinimapManager_ObjectModifyState(object o, long a) {
    SCR2CPP_Context ctx(m_scr);
    if (MM_VARS->f38) {
        ((RS2_Minimap_libs*)SCR_go_GetNativeObject((SCR*)MM_VARS->f38))->Minimap_ObjectModifyState(o, a);
    }
}

void RS2_MinimapManager_libs::MinimapManager_ObjectRemove(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (MM_VARS->f38) {
        ((RS2_Minimap_libs*)SCR_go_GetNativeObject((SCR*)MM_VARS->f38))->Minimap_ObjectRemove(o);
    }
}

void RS2_MinimapManager_libs::MinimapManager_PathGoalAdd(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (MM_VARS->f44) {
        ((RS2_PathManager_libs*)SCR_go_GetNativeObject((SCR*)MM_VARS->f44))->PathManager_GoalAdd(o);
    }
}

void RS2_MinimapManager_libs::MinimapManager_PathGoalRemove(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (MM_VARS->f44) {
        ((RS2_PathManager_libs*)SCR_go_GetNativeObject((SCR*)MM_VARS->f44))->PathManager_GoalRemove(o);
    }
}

void RS2_MinimapManager_libs::MinimapManager_PathGoalSafePlaceAdd(long a) {
    SCR2CPP_Context ctx(m_scr);
    if (MM_VARS->f44) {
        ((RS2_PathManager_libs*)SCR_go_GetNativeObject((SCR*)MM_VARS->f44))->PathManager_GoalAddSafePlace(a);
    }
}

void RS2_MinimapManager_libs::MinimapManager_PathGoalSafePlaceRemove(long a) {
    SCR2CPP_Context ctx(m_scr);
    if (MM_VARS->f44) {
        ((RS2_PathManager_libs*)SCR_go_GetNativeObject((SCR*)MM_VARS->f44))->PathManager_GoalRemoveSafePlace(a);
    }
}

void RS2_MinimapManager_libs::MinimapManager_GoalHideWay(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (MM_VARS->f44) {
        ((RS2_PathManager_libs*)SCR_go_GetNativeObject((SCR*)MM_VARS->f44))->PathManager_GoalHideWay(o);
    }
}

void RS2_MinimapManager_libs::MinimapManager_PathKeyRegister(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (MM_VARS->f44) {
        ((RS2_PathManager_libs*)SCR_go_GetNativeObject((SCR*)MM_VARS->f44))->PathManager_KeyRegister(o);
    }
}

void RS2_MinimapManager_libs::MinimapManager_EntranceSet(MDF* m) {
    SCR2CPP_Context ctx(m_scr);
    if (MM_VARS->f44) {
        ((RS2_PathManager_libs*)SCR_go_GetNativeObject((SCR*)MM_VARS->f44))->PathManager_EntranceSet(m);
    }
}

void RS2_MinimapManager_libs::MinimapManager_LastTouchedSet(MDF* m) {
    SCR2CPP_Context ctx(m_scr);
    if (MM_VARS->f44) {
        ((RS2_PathManager_libs*)SCR_go_GetNativeObject((SCR*)MM_VARS->f44))->PathManager_LastTouchedSet(m);
    }
}

void RS2_MinimapManager_libs::MinimapManager_ForcePathKeyUpdate() {
    SCR2CPP_Context ctx(m_scr);
    if (MM_VARS->f44) {
        ((RS2_PathManager_libs*)SCR_go_GetNativeObject((SCR*)MM_VARS->f44))->PathManager_ForcePathKeyUpdate();
    }
}

long RS2_MinimapManager_libs::MinimapManager_FirstInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    void* mdf = OBJ_MDFGet_C((OBJ*)lbl_1_bss_2A0, 0, 0);
    *(void**)((char*)SCR_go_GetUniverseInit() + 0x13ea8) = mdf;
    return 0;
}

long RS2_MinimapManager_libs::MinimapManager_LastInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    MinimapManager_Init();
    return 0;
}

long RS2_MinimapManager_libs::TExec_MinimapManager_ChangeMapPart(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (MM_VARS->f38) {
        object o;
        ((RS2_Minimap_libs*)SCR_go_GetNativeObject((SCR*)MM_VARS->f38))->Minimap_SetCurrentMapPart(*(long*)&stk, o, 1);
    }
    return 0;
}

long RS2_MinimapManager_libs::TExec_MinimapManager_FightModeOn(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    MinimapManager_FightMode(1);
    return 0;
}

long RS2_MinimapManager_libs::TExec_MinimapManager_FightModeOff(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    MinimapManager_FightMode(0);
    return 0;
}

long RS2_MinimapManager_libs::TExec_MinimapManager_Hide(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    MinimapManager_Hide();
    return 0;
}

long RS2_MinimapManager_libs::TExec_MinimapManager_Show(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    MinimapManager_Show();
    return 0;
}

long RS2_MinimapManager_libs::TExec_MinimapManager_ShowForced(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    MinimapManager_ShowForced();
    return 0;
}

long RS2_MinimapManager_libs::TMinimapManager_PathGoalAdd(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    object o;
    o.m_handle = *(void**)((char*)&stk + 0x28);
    MinimapManager_PathGoalAdd(o);
    return 0;
}
