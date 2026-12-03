#include "ai2cpp/interfaces.h"

// ---- external engine / sibling-class declarations (only what this file calls) ----
long SCR_HasLib_C(SCR* scr, unsigned long id);
void Debug_TraceString(SCR* s, object o, char* str);
void* SCR_go_GetNativeObject(SCR* scr);
struct MDF;
OBJ* MDF_OwnerGet_C(MDF* m);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
float MTH_VecDistance_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
float MTH_FloatMax_C(float a, float b);

class RS2_Action_Template_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_Action_functions_Init_14;   // 0x14
    void* m_Action_Public_Init_18;   // 0x18
    RS2_Action_Template_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Action_Template_libs();
    virtual void Action_Init();
    virtual void Action_NotifyNewAction(long);
    virtual void Action_NotifyNewIdle(long);
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual void Action_Reinit();
    virtual long Action_GetNextState();
    virtual long Action_GetInterruptingAction(long);
    float Action_GetTimer();
    long Action_Public_Init(SCR*);
    static void Action_Public_StaticInit();
    void Action_ResetStackedAction();
    long Action_functions_Init(SCR*);
    static void Action_functions_StaticInit();
};

class RS2_Action_Template : public RS2_Action_Template_libs {
public:
    void* m_vars;   // 0x1C
    void* m_initVars;   // 0x20
    void* m_staticVars;   // 0x24
    RS2_Action_Template(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Action_Template();
    static RS2_Action_Template* Create(SCR*);
};

class RS2_Action_Ingredient_libs : public RS2_Action_Template {
public:
    void* m_vars;   // 0x28
    void* m_initVars;   // 0x2C
    void* m_staticVars;   // 0x30
    void* m_Ingredient_Functions_Init_34;   // 0x34
    RS2_Action_Ingredient_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Action_Ingredient_libs();
    virtual void Action_Init();
    virtual void Action_NotifyNewAction(long);
    virtual void Action_NotifyNewIdle(long);
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual void Action_Reinit();
    virtual long Action_GetNextState();
    void Action_Ingredient_EditSnap();
    void Action_Ingredient_StartSnap(long, long);
    void Action_Ingredient_StopControlled();
    void Action_Ingredient_UpdateWeapon();
    long Ingredient_Functions_Init(SCR*);
    static void Ingredient_Functions_StaticInit();
};

// ---- sibling classes called from here (non-virtual unless noted) ----
struct RS2_PlayerController_libs {
    long PC_GetInput();
    long PC_GetCamera();
    void PC_SetIngredientRunnning(long v);
    void PC_SetLockIngredient(long v);
    void PC_ExitIngredientRequested(long v);
    void PC_CancelSynchro();
    void PC_LockStick(long v);
    void PC_DisableSwordCursor();
    long PC_IsSynchroFinished();
    void PC_StartSynchro(float f, object o, vector v1, vector v2, long a, long b, long c, long d, long e);
    void PC_PickUpGun(long w);
    long PC_GetNearIngredient();
    long PC_GetLastAction();
};
struct RS2_Pawn_Player_libs {
    void PawnPlr_ResetKatanaPosing();
    void PawnPlr_DeactivatePosingBreath();
    void PawnPlr_WaitKatanaEnd();
    void PawnPlr_StopControlled();
    long PawnPlr_IsSwordDisplayed();
    long PawnPlr_IsSheathingKatana();
    void PawnPlr_Play_SheathOrDrawKatana(long v);
    void PawnPlr_DisplaySword(long v);
    void PawnPlr_ResetHorizontalParry();
    void PawnPlr_ParryStart();
    void PawnPlr_WMPKatanaStart(long v);
    void PawnPlr_DisplayGun(long v);
    void PawnPlr_Play_WaitGun();
    void PawnPlr_ActivatePosingBreath();
    long PawnPlr_GetGun();
    void PawnPlr_Play_WaitNeutral();
    void PawnPlr_WMPMixOFF();
    void PawnPlr_Play_WaitBashDoor(long v);
    void PawnPlr_SwitchToWeapon(long v);
    void PawnPlr_Play_Draw();
    void PawnPlr_ResetUpdatePanGun();
    long PawnPlr_IsInDangerMode();
    long Pawnplr_GetNewWeapon();
};
struct RS2_Hud_libs {
    void Hud_AmmoHide();
    void Hud_ShowLifeBars(long a, long b);
};
void* SCR_go_GetUniverseInit();
struct RS2_Cam_FPS_libs {
    void CamFPS_StopControlled();
};

// dummy: gv57 sits at vtable word 64 (0x100) of a SCR2CPP_BaseModel-derived object
struct GunVirt : public SCR2CPP_BaseModel {
    virtual void gv0() {}
    virtual void gv1() {}
    virtual void gv2() {}
    virtual void gv3() {}
    virtual void gv4() {}
    virtual void gv5() {}
    virtual void gv6() {}
    virtual void gv7() {}
    virtual void gv8() {}
    virtual void gv9() {}
    virtual void gv10() {}
    virtual void gv11() {}
    virtual void gv12() {}
    virtual void gv13() {}
    virtual void gv14() {}
    virtual void gv15() {}
    virtual void gv16() {}
    virtual void gv17() {}
    virtual void gv18() {}
    virtual void gv19() {}
    virtual void gv20() {}
    virtual void gv21() {}
    virtual void gv22() {}
    virtual void gv23() {}
    virtual void gv24() {}
    virtual void gv25() {}
    virtual void gv26() {}
    virtual void gv27() {}
    virtual void gv28() {}
    virtual void gv29() {}
    virtual void gv30() {}
    virtual void gv31() {}
    virtual void gv32() {}
    virtual void gv33() {}
    virtual void gv34() {}
    virtual void gv35() {}
    virtual void gv36() {}
    virtual void gv37() {}
    virtual void gv38() {}
    virtual void gv39() {}
    virtual void gv40() {}
    virtual void gv41() {}
    virtual void gv42() {}
    virtual void gv43() {}
    virtual void gv44() {}
    virtual void gv45() {}
    virtual void gv46() {}
    virtual void gv47() {}
    virtual void gv48() {}
    virtual void gv49() {}
    virtual void gv50() {}
    virtual void gv51() {}
    virtual void gv52() {}
    virtual void gv53() {}
    virtual void gv54() {}
    virtual void gv55() {}
    virtual void gv56() {}
    virtual void gv57() {}
};

static unsigned long lbl_1_bss_B90;

#define VW(off) (*(long*)((char*)m_vars + (off)))
#define VF(off) (*(float*)((char*)m_vars + (off)))
#define VEC(off) (*(vector*)((char*)m_vars + (off)))
#define VP(off) (*(long*)((char*)m_vars + (off)))
#define NATIVE(off) SCR_go_GetNativeObject((SCR*)VP(off))
#define INGR() (((SCR2CPP_BaseModel*)NATIVE(0xf8))->Cast_Ingredient_LIB())
#define PC() ((RS2_PlayerController_libs*)NATIVE(0xe8))
#define PAWN() ((RS2_Pawn_Player_libs*)NATIVE(0xe4))

void RS2_Action_Ingredient_libs::Action_Ingredient_EditSnap() {
    SCR2CPP_Context ctx(m_scr);
    if (VP(0xf8) != 0 && SCR_HasLib_C((SCR*)VP(0xf8), lbl_1_bss_B90)) {
        vector pos = INGR()->LibIngredient_GetSnapPos();
        VEC(0x110) = pos;
        vector sight = INGR()->LibIngredient_GetSnapSight();
        VEC(0x11c) = sight;
    } else {
        object t; t.m_handle = m_obj;
        Debug_TraceString(m_scr, t, "ERROR: RS2_Action_Ingredient::m_mCurIngredient has no Ingredient Lib");
    }
}

struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };

void RS2_Action_Ingredient_libs::Action_Ingredient_StartSnap(long a, long b) {
    SCR2CPP_Context ctx(m_scr);
    float dist;
    if (VW(0x10c) == 0) {
        Action_Ingredient_EditSnap();
        char* vars = (char*)m_vars;
        vector v78;
        OBJ_PosGet_C(MDF_OwnerGet_C((MDF*)*(long*)(vars + 0xe4)), &v78);
        dist = MTH_VecDistance_C(&v78, (MTH_tt_Vector3*)(vars + 0x110));
    } else {
        vector v6c, v60;
        OBJ_PosGet_C((OBJ*)VP(0x10c), &v60);
        OBJ_PosGet_C(MDF_OwnerGet_C((MDF*)VP(0xe4)), &v6c);
        dist = MTH_VecDistance_C(&v6c, &v60);
    }
    dist = MTH_FloatMax_C(dist / INGR()->LibIngredient_GetSnapSpeed(), 0.3f);
    if (VW(0x10c) == 0) {
        PC()->PC_StartSynchro(dist, object(), VEC(0x110), VEC(0x11c), a, b, 1, 0, 0);
    } else {
        PC()->PC_StartSynchro(dist, ObjFromHandle(VP(0x10c)), vector(0.0f, 0.0f, 0.0f), vector(0.0f, 0.0f, 0.0f), a, b, 1, 1, 0);
    }
    VW(0x128) = 1;
}

void RS2_Action_Ingredient_libs::Action_Ingredient_StopControlled() {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_Cam_FPS_libs*)SCR_go_GetNativeObject((SCR*)PC()->PC_GetCamera()))->CamFPS_StopControlled();
    PAWN()->PawnPlr_StopControlled();
}

void RS2_Action_Ingredient_libs::Action_Ingredient_UpdateWeapon() {
    SCR2CPP_Context ctx(m_scr);
    if (VP(0xf8) == 0 || !SCR_HasLib_C((SCR*)VP(0xf8), lbl_1_bss_B90)) {
        object t; t.m_handle = m_obj;
        Debug_TraceString(m_scr, t, "ERROR: RS2_Action_Ingredient::m_mCurIngredient has no Ingredient Lib");
        return;
    }
    if (INGR()->LibIngredient_IsSlashNeeded() != 0) {
        if (PAWN()->PawnPlr_IsSwordDisplayed() == 0 || PAWN()->PawnPlr_IsSheathingKatana() != 0) {
            PAWN()->PawnPlr_Play_SheathOrDrawKatana(0);
            PAWN()->PawnPlr_DisplaySword(1);
            PAWN()->PawnPlr_ResetHorizontalParry();
            PAWN()->PawnPlr_ParryStart();
            if (INGR()->LibIngredient_GetWMPAnimType() != -1) {
                PAWN()->PawnPlr_WMPKatanaStart(1);
            }
        }
    } else {
        if (PAWN()->PawnPlr_IsSheathingKatana() == 0 && PAWN()->PawnPlr_IsSwordDisplayed() != 0) {
            PAWN()->PawnPlr_DisplaySword(0);
        } else {
            if (PAWN()->PawnPlr_IsSwordDisplayed() != 0) {
                PAWN()->PawnPlr_Play_SheathOrDrawKatana(1);
            }
        }
    }
    if (INGR()->LibIngredient_IsShootNeeded() != 0) {
        PAWN()->PawnPlr_DisplayGun(1);
        PAWN()->PawnPlr_DisplaySword(0);
        PAWN()->PawnPlr_Play_WaitGun();
        PAWN()->PawnPlr_ActivatePosingBreath();
        void* gun = SCR_go_GetNativeObject((SCR*)PAWN()->PawnPlr_GetGun());
        ((GunVirt*)gun)->gv57();
    } else {
        PAWN()->PawnPlr_DisplayGun(0);
    }
    if (INGR()->LibIngredient_IsShootNeeded() == 0 && INGR()->LibIngredient_IsSlashNeeded() == 0) {
        PAWN()->PawnPlr_DisplayGun(0);
        PAWN()->PawnPlr_DisplaySword(0);
        if (INGR()->LibIngredient_IsAnimControllNeeded() == 0) {
            PAWN()->PawnPlr_Play_WaitNeutral();
        } else {
            PAWN()->PawnPlr_WMPMixOFF();
        }
    }
}

void RS2_Action_Ingredient_libs::Action_Init() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Init();
    VW(0x1c) = 0x1f;
    VW(0x34) = 0x31;
    VW(0x28) = 2;
    VW(0x64) = 0x29;
    VW(0x8c) = 0x1f;
    VW(0xa0) = 0x1f;
    VW(0xec) = PC()->PC_GetInput();
}

void RS2_Action_Ingredient_libs::Action_NotifyNewIdle(long idle) {
    SCR2CPP_Context ctx(m_scr);
    if (!(VP(0xf8) != 0 && SCR_HasLib_C((SCR*)VP(0xf8), lbl_1_bss_B90))) {
        object t; t.m_handle = m_obj;
        Debug_TraceString(m_scr, t, "ERROR: RS2_Action_Ingredient::m_mCurIngredient has no Ingredient Lib");
        return;
    }
    if (INGR()->LibIngredient_IsLiftNeeded() != 0 && idle == 5) {
        VW(0x14) = idle;
    }
}

void RS2_Action_Ingredient_libs::Action_NotifyNewAction(long idle) {
    SCR2CPP_Context ctx(m_scr);
    if (VW(0x104) != 0) {
        return;
    }
    if (!(VP(0xf8) != 0 && SCR_HasLib_C((SCR*)VP(0xf8), lbl_1_bss_B90))) {
        object t; t.m_handle = m_obj;
        Debug_TraceString(m_scr, t, "ERROR: RS2_Action_Ingredient::m_mCurIngredient has no Ingredient Lib");
        return;
    }
    if (idle == -1) {
        goto END;
    }
    {
        char* p = (char*)m_vars + idle * 4;
        if (*(long*)(p + 0x1c) == -1) {
            goto END;
        }
    }
    if (VF(0x18) >= VF(0x4)) {
        if (idle == 6) {
            if (INGR()->LibIngredient_IsSlashNeeded() == 0) {
                return;
            }
        }
        if (idle == 3 || idle == 0x12) {
            if (INGR()->LibIngredient_IsShootNeeded() == 0) {
                return;
            }
        }
        if (idle == 0x1c || idle == 0x21) {
            if (INGR()->LibIngredient_IsValidForExit() == 0) {
                return;
            }
        }
        VW(0x10) = idle;
    }
END:
    ;
}

void RS2_Action_Ingredient_libs::Action_OnEnter() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_OnEnter();
    PC()->PC_SetLockIngredient(1);
    PAWN()->PawnPlr_DisplayGun(0);
    VW(0xf8) = PC()->PC_GetNearIngredient();
    if (!(VP(0xf8) != 0 && SCR_HasLib_C((SCR*)VP(0xf8), lbl_1_bss_B90))) {
        object t; t.m_handle = m_obj;
        Debug_TraceString(m_scr, t, "ERROR: RS2_Action_Ingredient::m_mCurIngredient has no Ingredient Lib");
        return;
    }
    INGR()->LibIngredient_MinigameStart();
    INGR()->LibIngredient_MinigameEnter();
    VW(0x10c) = (long)INGR()->LibIngredient_GetSnapObj().m_handle;
    if (INGR()->LibIngredient_IsSlashNeeded() != 0) {
        PAWN()->PawnPlr_ResetHorizontalParry();
        if (PAWN()->PawnPlr_IsSwordDisplayed() == 0 || PAWN()->PawnPlr_IsSheathingKatana() != 0) {
            PAWN()->PawnPlr_Play_SheathOrDrawKatana(0);
            PAWN()->PawnPlr_DisplaySword(1);
        }
        PAWN()->PawnPlr_ParryStart();
        if (INGR()->LibIngredient_GetWMPAnimType() != -1) {
            PAWN()->PawnPlr_WMPKatanaStart(1);
        }
        if (INGR()->LibIngredient_GetSide() == 1) {
            PAWN()->PawnPlr_Play_WaitBashDoor(0);
        } else if (INGR()->LibIngredient_GetSide() == 2) {
            PAWN()->PawnPlr_Play_WaitBashDoor(1);
        }
    } else {
        if (PAWN()->PawnPlr_IsSwordDisplayed() != 0) {
            PAWN()->PawnPlr_Play_SheathOrDrawKatana(1);
        }
    }
    if (INGR()->LibIngredient_IsShootNeeded() != 0) {
        if (INGR()->LibIngredient_IsMagnumNeeded() != 0) {
            PAWN()->PawnPlr_WMPMixOFF();
            PAWN()->PawnPlr_SwitchToWeapon(0);
            PAWN()->PawnPlr_Play_Draw();
            PAWN()->PawnPlr_ResetUpdatePanGun();
            PAWN()->PawnPlr_DisplayGun(1);
            PAWN()->PawnPlr_DisplaySword(0);
        } else {
            PAWN()->PawnPlr_DisplayGun(1);
            PAWN()->PawnPlr_DisplaySword(0);
            PAWN()->PawnPlr_Play_WaitGun();
        }
        PAWN()->PawnPlr_ActivatePosingBreath();
        void* gun = SCR_go_GetNativeObject((SCR*)PAWN()->PawnPlr_GetGun());
        ((GunVirt*)gun)->gv57();
    }
    if (INGR()->LibIngredient_IsShootNeeded() == 0 && INGR()->LibIngredient_IsSlashNeeded() == 0) {
        PAWN()->PawnPlr_DisplayGun(0);
        PAWN()->PawnPlr_DisplaySword(0);
        if (INGR()->LibIngredient_IsAnimControllNeeded() == 0) {
            PAWN()->PawnPlr_Play_WaitNeutral();
        } else {
            PAWN()->PawnPlr_WMPMixOFF();
        }
    }
    RS2_Hud_libs* hud = (RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)(*(long*)((char*)SCR_go_GetUniverseInit() + 0x13e84)));
    hud->Hud_AmmoHide();
    if (PAWN()->PawnPlr_IsInDangerMode() == 0) {
        RS2_Hud_libs* hud2 = (RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)(*(long*)((char*)SCR_go_GetUniverseInit() + 0x13e84)));
        hud2->Hud_ShowLifeBars(0, -1);
    }
    if (INGR()->LibIngredient_IsSnapNeeded() != 0) {
        VW(0x12c) = 1;
    }
    if (INGR()->LibIngredient_IsCamSnapNeeded() != 0) {
        VW(0x130) = 1;
    }
    if (INGR()->LibIngredient_IsCamLockNeeded() != 0) {
        VW(0x138) = 1;
    }
    if (INGR()->LibIngredient_IsPosLockNeeded() != 0) {
        VW(0x134) = 1;
    }
    if (VW(0x12c) != 0 || VW(0x130) != 0 || VW(0x138) != 0 || VW(0x134) != 0) {
        VW(0x10c) = (long)INGR()->LibIngredient_GetSnapObj().m_handle;
    }
    INGR()->LibIngredient_PlaySnapSound();
    if ((VW(0x12c) != 0 || VW(0x130) != 0) && PC()->PC_IsSynchroFinished() != 0) {
        if (PC()->PC_GetLastAction() != 0x34 && PC()->PC_GetLastAction() != 0x31) {
            Action_Ingredient_StartSnap(VW(0x12c), VW(0x130));
            VW(0x128) = 1;
        }
        goto LOCK;
    }
    if (VW(0x12c) != 0 || VW(0x130) != 0) {
        Action_Ingredient_EditSnap();
        VW(0x128) = 1;
    }
LOCK:
    PC()->PC_LockStick(1);
}

long RS2_Action_Ingredient_libs::Action_bUpdate() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_bUpdate();
    if (!(VP(0xf8) != 0 && SCR_HasLib_C((SCR*)VP(0xf8), lbl_1_bss_B90))) {
        Debug_TraceString(m_scr, ObjFromHandle((long)m_obj), "ERROR: RS2_Action_Ingredient::m_mCurIngredient has no Ingredient Lib");
        return 0;
    }
    Action_Ingredient_UpdateWeapon();
    if (VW(0x104) != 0) {
        if (PC()->PC_IsSynchroFinished() == 0) {
            return 1;
        }
        long w = PAWN()->Pawnplr_GetNewWeapon();
        if (w != -1) {
            PC()->PC_PickUpGun(w);
        }
        return 0;
    }
    if (INGR()->LibIngredient_IsComplete() != 0 || VW(0x10) == 0x1c || VW(0x10) == 0x21) {
        if (INGR()->LibIngredient_IsSnapOnExitNeeded() != 0) {
            INGR()->LibIngredient_MinigameExit();
            VW(0x10c) = (long)INGR()->LibIngredient_GetSnapObj().m_handle;
            Action_Ingredient_StartSnap(VW(0x12c), VW(0x130));
            VW(0x104) = 1;
            return 1;
        }
        long w = PAWN()->Pawnplr_GetNewWeapon();
        if (w != -1) {
            PC()->PC_PickUpGun(w);
        }
    }
    if (VW(0x10) != -1 || VP(0xf8) == 0 || INGR()->LibIngredient_IsComplete() != 0) {
        return 0;
    }
    if (INGR()->LibIngredient_IsSlashNeeded() != 0) {
        INGR()->LibIngredient_GetWMPAnimType();
    }
    if (PC()->PC_IsSynchroFinished() != 0 && VW(0x128) != 0) {
        VW(0x128) = 0;
    }
    if (INGR()->LibIngredient_IsNewSnapNeeded() != 0) {
        VW(0x10c) = (long)INGR()->LibIngredient_GetSnapObj().m_handle;
        Action_Ingredient_StartSnap(VW(0x12c), VW(0x130));
        VW(0x128) = 1;
    }
    return 1;
}

void RS2_Action_Ingredient_libs::Action_Reinit() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Reinit();
    VW(0x104) = 0;
    VW(0x108) = 0;
    VW(0x128) = 0;
    VF(0x13c) = 0.0f;
    VW(0x12c) = 0;
    VW(0x130) = 0;
    VW(0x134) = 0;
    VW(0x138) = 0;
}

// NONMATCHING: 99.8% vars/idx register pair in the m_vars+0x10 index block (r3/r4 swapped)
long RS2_Action_Ingredient_libs::Action_GetNextState() {
    SCR2CPP_Context ctx(m_scr);
    Action_Reinit();
    if (VP(0xf8) == 0 || !SCR_HasLib_C((SCR*)VP(0xf8), lbl_1_bss_B90)) {
        object t; t.m_handle = m_obj;
        Debug_TraceString(m_scr, t, "ERROR: RS2_Action_Ingredient::m_mCurIngredient has no Ingredient Lib");
        return -1;
    }
    if (VW(0x14) == 5) {
        long rv = VW(0x30);
        return rv;
    }
    if (INGR()->LibIngredient_IsComplete() != 0) {
        PC()->PC_SetIngredientRunnning(0);
        INGR()->LibIngredient_MinigameStop();
        PC()->PC_SetLockIngredient(0);
        PC()->PC_ExitIngredientRequested(0);
        PC()->PC_CancelSynchro();
        Action_Ingredient_StopControlled();
    }
    if (VW(0x10) == 0x1c || VW(0x10) == 0x21) {
        PC()->PC_SetIngredientRunnning(0);
        INGR()->LibIngredient_MinigameExit();
        PC()->PC_ExitIngredientRequested(1);
        PC()->PC_SetLockIngredient(0);
        PC()->PC_LockStick(0);
        PC()->PC_CancelSynchro();
        Action_Ingredient_StopControlled();
    }
    PAWN()->PawnPlr_ResetKatanaPosing();
    PC()->PC_DisableSwordCursor();
    PAWN()->PawnPlr_DeactivatePosingBreath();
    PAWN()->PawnPlr_WaitKatanaEnd();
    long* pv = ((long*)m_vars) + 4;
    if (*pv != -1) {
        long idx = *pv;
        *pv = -1;
        long rv = *(long*)(((char*)m_vars + idx * 4) + 0x1c);
        return rv;
    }
    return 0;
}

// Ingredient_Functions_Init: a real call in the original, keep it out of line
#pragma dont_inline on
void RS2_Action_Ingredient_libs::Ingredient_Functions_StaticInit() {
    lbl_1_bss_B90 = 0x1a3039f8;
}

long RS2_Action_Ingredient_libs::Ingredient_Functions_Init(SCR* scr) {
    return 0;
}

#pragma dont_inline off

RS2_Action_Ingredient_libs::RS2_Action_Ingredient_libs(SCR* scr) : RS2_Action_Template(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_Ingredient_Functions_Init_34 = (void*)Ingredient_Functions_Init(scr);
}

RS2_Action_Ingredient_libs::~RS2_Action_Ingredient_libs() {}

void RS2_Action_Ingredient_libs::StaticInit() { Ingredient_Functions_StaticInit(); }

void RS2_Action_Ingredient_libs::Init(SCR* scr) {
    m_Ingredient_Functions_Init_34 = (void*)Ingredient_Functions_Init(scr);
}
