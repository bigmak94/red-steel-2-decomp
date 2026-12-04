#include "ai2cpp/scr2cpp.h"

struct SCR_tt_Function_;
void SCR_TrackCurChange_C(SCR_tt_Function_* fn);
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);
struct RS2_TutorialTbl_ { void* a; void* b; void* c; };
// unit statics: the static initializer (fn_1_3FDC) constructs the objects at 0x10 and 0x18
object lbl_1_bss_10;
SCR_tt_Function_* lbl_1_bss_14;
object lbl_1_bss_18;
#define lbl_1_bss_18 (*(OBJ**)&lbl_1_bss_18)
long SCR_i_GetMetaLabel();
void SCR_SetMetaLabel(long v);
long SCR_b_CheckMetaWait();
void SCR_InitMetaWait(float t);
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
SCR* OBJ_MDFGet_C(OBJ* o, long a, long b);
void OBJ_ControlSet_C(OBJ* o, long a, long b);
void OBJ_RejoinAndOrient_C(OBJ* a, OBJ* b);
void MGM_PushPageFromName_C(char* name, long a, long b);
void Global_Pause(SCR* scr, object o, long a, long b);
float TIME_GetDT_C();

class RS2_Hud_libs {
public:
    long Hud_TutorialText_SplashScreen_IsOpen();
    void Hud_TutorialTooltips_Disable();
    void RS2_Hud_IngredientTooltips_Off();
    void Hud_RequestFadeOut();
    long Hud_IsFadeOutFinished();
    void Hud_RequestFadeIn();
    long Hud_IsFadeInFinished();
};
class RS2_Menu_libs {
public:
    void Menu_Shop_Close(long a);
};
class RS2_InputManager_libs {
public:
    void InputManager_PushContext(long c);
    void InputManager_PopContext(long c);
};
class RS2_ShopManager_libs {
public:
    void RS2_ShopManager_SetExitNeeded(long a);
};
class RS2_PlayerController_libs {
public:
    void PC_SetShootAbilityInTuTorial(long a);
    void PC_SetSlashAbility(long a);
    void PC_SetLockIngredient(long a);
    void PC_UnregisterNearIngredient(object o);
};
class RS2_Pawn_Player_libs {
public:
    void PawnPlr_StartControlled(long a);
    void PawnPlr_Reset();
};
class RS2_WiideoMgr_libs {
public:
    void WiideoMgr_StartSpecificWiideo(long a, long b, long c, long d, long e);
    void WiideoMgr_EndSpecificWiideo(long a);
};
class RS2_LoadingManager_libs {
public:
    void RS2_LoadingManager_LoadGroupNoCB(unsigned long a, unsigned long b, long c);
    long RS2_LoadingManager_IsLoadingfinished();
};
class RS2_Tutorial_Dummy_libs {
public:
    object RS2_Tutorial_Dummy_GetSpawnObject();
    void DummyTuto_SetHiddenMoveId(long id);
    void RS2_Tutorial_Dummy_Tutorials_Activate(long id, object o);
    void DummyTuto_Reset();
};
// Virtual-call views (vptr at +4) of the tutorial / dojo shop native objects: only the slot offsets matter.
class TM_TutorialView : public SCR2CPP_BaseModel {
public:
    virtual ~TM_TutorialView();                                   // 0x1c
    virtual void RS2_Tutorial_Functions_Init();                   // 0x20
    virtual void RS2_Tutorial_CompleteAfterPotentialSplashScreen(); // 0x24
    virtual void RS2_Tutorial_ResetTutorial();                    // 0x28
    virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38();
    virtual void v3C(); virtual void v40(); virtual void v44(); virtual void v48();
    virtual void v4C(); virtual void v50(); virtual void v54(); virtual void v58();
    virtual void v5C(); virtual void v60(); virtual void v64(); virtual void v68();
    virtual void v6C(); virtual void v70();
    virtual void RS2_Tutorial_SetHiddenMove(long id);             // 0x74
};
class TM_ShopView : public SCR2CPP_BaseModel {
public:
    virtual ~TM_ShopView();                                       // 0x1c
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C();
    virtual void v50(); virtual void v54(); virtual void v58();
    virtual unsigned long SafePlaceManager_Shop_GetGroupKeyForHiddenMoveTuto();       // 0x5c
    virtual unsigned long SafePlaceManager_Shop_GetRenderParamKeyForHiddenMoveTuto(); // 0x60
    virtual long SafePlaceManager_Shop_GetSndStrFadeForHiddenMoveTuto();              // 0x64
    virtual void SafePlaceManager_Shop_ReInit();                                      // 0x68
};

#define TM_IV(T, off) (*(T*)((char*)m_initVars + (off)))
#define TM_NATIVE(T, off) ((T*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + (off))))
#define TM_OBJNATIVE(T, o) ((T*)SCR_go_GetNativeObject(OBJ_MDFGet_C((OBJ*)(o), 0, 0)))

class RS2_TutorialManager_libs : public SCR2CPP_BaseModel {
public:
    char m_libsPad[0x24];
    RS2_TutorialManager_libs(SCR* scr);
    ~RS2_TutorialManager_libs();
    static void StaticInit();
    void Init(SCR* scr);
    object RS2_TutorialManager_GetTutorialByID(long id);
    void RS2_TutorialManager_Tutorial_SetUnlock(long id);
    object RS2_TutorialManager_GetTrainingDummy();
    void RS2_TutorialManager_SetUnPause();
    void RS2_TutorialManager_TutorialApply();
    void RS2_TutorialManager_UpdateDummyToParry();
};

class RS2_TutorialManager : public RS2_TutorialManager_libs {
public:
    void* m_vars;        // 0x2c
    void* m_initVars;    // 0x30
    void* m_staticVars;  // 0x34

    RS2_TutorialManager(SCR* scr);
    ~RS2_TutorialManager();
    static RS2_TutorialManager* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    long _RS2_TutorialManager_Init();
    long _RS2_TutorialManager_Loop();
    static long TRACK_RS2_TutorialManager_Init(void* self, unsigned long);
    static long TRACK_RS2_TutorialManager_Loop(void* self, unsigned long);
    virtual Quest_LIB* Cast_Quest_LIB() {}
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Message_LIB* Cast_Message_LIB() {}
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() {}
    virtual Damage_LIB* Cast_Damage_LIB() {}
};

long RS2_TutorialManager::_RS2_TutorialManager_Init() {
    SCR_TrackCurChange_C(lbl_1_bss_14);
    return 2;
}

long RS2_TutorialManager::_RS2_TutorialManager_Loop() {
    long ml = SCR_i_GetMetaLabel();
    if (ml == 1) goto L_WAIT1;
    if (ml == 2) goto L_WAIT2;
    switch (TM_IV(long, 0xac)) {
    case 0:
        goto L_STATE0;
    case 1:
        if (TM_NATIVE(RS2_Hud_libs, 0x13e84)->Hud_TutorialText_SplashScreen_IsOpen() == 0) {
            object tut = RS2_TutorialManager_GetTutorialByID(0xc);
            if (tut.m_handle != 0) {
                TM_OBJNATIVE(RS2_TutorialManager_libs, lbl_1_bss_18)->RS2_TutorialManager_Tutorial_SetUnlock(0xc);
                TM_OBJNATIVE(TM_TutorialView, tut.m_handle)->RS2_Tutorial_ResetTutorial();
                TM_NATIVE(RS2_Menu_libs, 0x13e80)->Menu_Shop_Close(1);
                TM_IV(long, 0xac) = 6;
            } else {
                TM_IV(long, 0xb4) = -1;
                TM_IV(long, 0xac) = 0;
            }
        }
        break;
    case 6:
        SCR_SetMetaLabel(1);
        SCR_InitMetaWait(1.0f);
        return 1;
    L_WAIT1:
        if (SCR_b_CheckMetaWait() == 0) {
            return 1;
        }
        SCR_SetMetaLabel(0);
        TM_NATIVE(RS2_InputManager_libs, 0x13e78)->InputManager_PopContext(5);
        TM_IV(long, 0xac) = 5;
        break;
    case 5:
        TM_NATIVE(RS2_ShopManager_libs, 0x13e98)->RS2_ShopManager_SetExitNeeded(1);
        TM_OBJNATIVE(TM_ShopView, TM_IV(OBJ*, 0xb0))->SafePlaceManager_Shop_ReInit();
        TM_NATIVE(RS2_Hud_libs, 0x13e84)->Hud_TutorialTooltips_Disable();
        TM_NATIVE(RS2_Hud_libs, 0x13e84)->RS2_Hud_IngredientTooltips_Off();
        TM_NATIVE(RS2_PlayerController_libs, 0x13e70)->PC_SetShootAbilityInTuTorial(1);
        TM_NATIVE(RS2_PlayerController_libs, 0x13e70)->PC_SetSlashAbility(1);
        TM_NATIVE(RS2_PlayerController_libs, 0x13e70)->PC_SetLockIngredient(0);
        TM_NATIVE(RS2_Hud_libs, 0x13e84)->Hud_RequestFadeOut();
        TM_IV(long, 0xac) = 2;
        break;
    case 2:
        TM_NATIVE(RS2_Pawn_Player_libs, 0x13e6c)->PawnPlr_StartControlled(0);
        if (TM_NATIVE(RS2_Hud_libs, 0x13e84)->Hud_IsFadeOutFinished() != 0) {
            TM_NATIVE(RS2_Pawn_Player_libs, 0x13e6c)->PawnPlr_Reset();
            if (TM_OBJNATIVE(TM_ShopView, TM_IV(OBJ*, 0xb0))->SafePlaceManager_Shop_GetGroupKeyForHiddenMoveTuto() != 0) {
                TM_IV(long, 0xb8) = 1;
                OBJ_ControlSet_C(m_obj, 0x8000, 0);
                TM_NATIVE(RS2_InputManager_libs, 0x13e78)->InputManager_PushContext(5);
                TM_OBJNATIVE(RS2_WiideoMgr_libs, (*(void**)&lbl_1_bss_10))->WiideoMgr_StartSpecificWiideo(1, 0, 1, 0, 0);
                OBJ* shop = TM_IV(OBJ*, 0xb0);
                TM_NATIVE(RS2_LoadingManager_libs, 0x13e88)->RS2_LoadingManager_LoadGroupNoCB(
                    TM_OBJNATIVE(TM_ShopView, shop)->SafePlaceManager_Shop_GetGroupKeyForHiddenMoveTuto(),
                    TM_OBJNATIVE(TM_ShopView, shop)->SafePlaceManager_Shop_GetRenderParamKeyForHiddenMoveTuto(),
                    TM_OBJNATIVE(TM_ShopView, shop)->SafePlaceManager_Shop_GetSndStrFadeForHiddenMoveTuto());
            } else {
                TM_IV(long, 0xb8) = 0;
            }
            TM_IV(long, 0xac) = 3;
        }
        break;
    case 3: {
        object dummy = RS2_TutorialManager_GetTrainingDummy();
        if (TM_IV(long, 0xb8) != 0) {
            if (TM_NATIVE(RS2_LoadingManager_libs, 0x13e88)->RS2_LoadingManager_IsLoadingfinished() == 0) {
                break;
            }
            if (dummy.m_handle == 0) {
                break;
            }
            if (TM_OBJNATIVE(RS2_Tutorial_Dummy_libs, dummy.m_handle)->RS2_Tutorial_Dummy_GetSpawnObject().m_handle == 0) {
                break;
            }
        }
        SCR_SetMetaLabel(2);
        SCR_InitMetaWait(1.0f);
        return 1;
    }
    L_WAIT2:
        if (SCR_b_CheckMetaWait() == 0) {
            return 1;
        }
        SCR_SetMetaLabel(0);
        {
            object dummy = RS2_TutorialManager_GetTrainingDummy();
            object tut = RS2_TutorialManager_GetTutorialByID(0xc);
            object spawn = TM_OBJNATIVE(RS2_Tutorial_Dummy_libs, dummy.m_handle)->RS2_Tutorial_Dummy_GetSpawnObject();
            OBJ_RejoinAndOrient_C((OBJ*)tut.m_handle, (OBJ*)spawn.m_handle);
            TM_OBJNATIVE(TM_TutorialView, tut.m_handle)->RS2_Tutorial_SetHiddenMove(TM_IV(long, 0xb4));
            TM_OBJNATIVE(RS2_Tutorial_Dummy_libs, dummy.m_handle)->DummyTuto_SetHiddenMoveId(TM_IV(long, 0xb4));
            TM_OBJNATIVE(RS2_Tutorial_Dummy_libs, RS2_TutorialManager_GetTrainingDummy().m_handle)->RS2_Tutorial_Dummy_Tutorials_Activate(0xc, object());
            TM_IV(long, 0x90) = 0xc;
            TM_IV(long, 0x94) = 0;
            TM_IV(long, 0xb4) = -1;
            TM_OBJNATIVE(RS2_Tutorial_Dummy_libs, dummy.m_handle)->DummyTuto_Reset();
            if (TM_IV(long, 0xb8) != 0) {
                TM_OBJNATIVE(RS2_WiideoMgr_libs, (*(void**)&lbl_1_bss_10))->WiideoMgr_EndSpecificWiideo(1);
                OBJ_ControlSet_C(m_obj, 0, 0x8000);
            }
            MGM_PushPageFromName_C("P_10_HIDDING_SCREEN", 0, 10);
            TM_NATIVE(RS2_Hud_libs, 0x13e84)->Hud_RequestFadeIn();
            TM_IV(long, 0xac) = 4;
        }
        break;
    case 4:
        if (TM_NATIVE(RS2_Hud_libs, 0x13e84)->Hud_IsFadeInFinished() != 0) {
            TM_NATIVE(RS2_PlayerController_libs, 0x13e70)->PC_UnregisterNearIngredient(*(object*)((char*)m_initVars + 0xb0));
            TM_NATIVE(RS2_InputManager_libs, 0x13e78)->InputManager_PopContext(5);
            TM_IV(long, 0xac) = 0;
        }
        break;
    }
    goto L_END;
L_STATE0:
        if (TM_IV(long, 0) != 0) {
            if (TM_IV(float, 0xc) <= 0.0f) {
                TM_IV(long, 0) = 0;
                TM_IV(long, 4) = 1;
                Global_Pause(m_scr, *(object*)&m_obj, 0, 1);
            } else {
                TM_IV(float, 0xc) -= TIME_GetDT_C();
            }
        } else if (TM_IV(long, 4) != 0) {
            if (TM_IV(float, 8) <= 0.0f) {
                TM_IV(long, 4) = 0;
                RS2_TutorialManager_SetUnPause();
            } else {
                TM_IV(float, 8) -= TIME_GetDT_C();
            }
        } else {
            TM_IV(float, 0x9c) = 0.0f;
            RS2_TutorialManager_TutorialApply();
            RS2_TutorialManager_UpdateDummyToParry();
        }
L_END:
    return 2;
}

long RS2_TutorialManager::TRACK_RS2_TutorialManager_Init(void*, unsigned long) {
    SCR_TrackCurChange_C(lbl_1_bss_14);
    return 2;
}

long RS2_TutorialManager::TRACK_RS2_TutorialManager_Loop(void* self, unsigned long) {
    return ((RS2_TutorialManager*)self)->_RS2_TutorialManager_Loop();
}

RS2_TutorialManager::RS2_TutorialManager(SCR* scr) : RS2_TutorialManager_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_TutorialManager::~RS2_TutorialManager() {}

RS2_TutorialManager* RS2_TutorialManager::Create(SCR* scr) {
    return new RS2_TutorialManager(scr);
}

// NONMATCHING: 75% libs call / address computation scheduling differs; global access order not reproduced
#pragma push
#pragma opt_propagation off
void RS2_TutorialManager::StaticInit() {
    RS2_TutorialTbl_* t = (RS2_TutorialTbl_*)&lbl_1_bss_10;
    RS2_TutorialManager_libs::StaticInit();
    unsigned long hi = 0x7e30;
    t->c = LOA_pt_KeySearchRealAddress((hi << 16) + 0x5cce, 0);
    t->b = LOA_pt_KeySearchRealAddress((hi << 16) + 0x5cc2, 0);
    t->a = LOA_pt_KeySearchRealAddress(0x4d315097, 0);
}
#pragma pop

void RS2_TutorialManager::Init(SCR* scr) {}
