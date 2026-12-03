#include "ai2cpp/interfaces.h"

struct SCR_tt_Function_;
extern void* lbl_1_bss_280;
extern void* lbl_1_bss_284;
void SCR_TrackCurChange_C(SCR_tt_Function_* f);
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
long SCR_ObjMe_C();
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
void* LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);
#define UNIV_FIELD(T, off) (*(T*)((char*)SCR_go_GetUniverseInit() + (off)))

class RS2_InputManager_libs {
public:
    void InputManager_PushContext(long l);
};
class RS2_ShopManager_libs {
public:
    long RS2_ShopManager_HiddenMoveMapping_ToPlayer(long l);
    long RS2_ShopManager_IsRewardOwned(long a, long b);
    long RS2_ShopManager_IsRewardUnlocked(long a, long b);
};
class RS2_TutorialManager_libs {
public:
    void RS2_TutorialManager_StartTeleportToTrainingYard(object o, long v);
};
class RS2_PlayerController_libs {
public:
    void PC_UnregisterNearIngredient(object o);
};

class RS2_SafePlace_Shop_libs : public SCR2CPP_BaseModel, public virtual Ingredient_LIB {
public:
    RS2_SafePlace_Shop_libs(SCR* scr);
    virtual ~RS2_SafePlace_Shop_libs();
    virtual void RS2_SafePlace_Shop_UpdateObject(long, long);
    virtual void RS2_SafePlace_Shop_CheckAbilitiesForce(long);
    virtual void SafePlaceManager_Shop_ChangeRenderList(long);
    virtual void SafePlaceManager_Shop_Menu_Open();
    virtual void SafePlaceManager_SetSnapToPage();
    virtual void SafePlaceManager_Shop_Update3DRepresentation();
    virtual long SafePlaceManager_Shop_IsTrainingSessionLaunched();
    virtual long SafePlaceManager_Shop_GetShopPhase();
    virtual void SafePlaceManager_Shop_UpdateMove();
    virtual long RS2_SafePlace_Shop_GetType();
    virtual object SafePlaceManager_Shop_GetTargetForIngredientTooltip();
    virtual float SafePlaceManager_Shop_GetOffsetForIngredientTooltip();
    virtual long SafePlaceManager_Shop_RewardBuy(long, long);
    virtual void SafePlaceManager_Shop_ManageHiddenMove();
    virtual void SafePlaceManager_Init3DParameters();
    virtual long SafePlaceManager_Shop_GetGroupKeyForHiddenMoveTuto();
    virtual long SafePlaceManager_Shop_GetRenderParamKeyForHiddenMoveTuto();
    virtual long SafePlaceManager_Shop_GetSndStrFadeForHiddenMoveTuto();
    virtual void SafePlaceManager_Shop_ReInit();
    virtual void LibIngredient_Hit();
    virtual float LibIngredient_GetSnapSpeed();
    virtual long LibIngredient_IsAutoSnapNeeded();
    virtual long LibIngredient_IsSnapNeeded();
    virtual long LibIngredient_IsPosLockNeeded();
    virtual long LibIngredient_IsCamSnapNeeded();
    virtual long LibIngredient_IsCamLockNeeded();
    virtual long LibIngredient_IsSlashNeeded();
    virtual long LibIngredient_IsShootNeeded();
    virtual long LibIngredient_IsSnapOnExitNeeded();
    virtual long LibIngredient_GetWMPAnimType();
    virtual long LibIngredient_IsNewSnapNeeded();
    virtual long LibIngredient_IsComplete();
    virtual void LibIngredient_DisplayHint(long, long);
    virtual void LibIngredient_MinigameStart();
    virtual void LibIngredient_MinigameStop();
    virtual void LibIngredient_MinigameEnter();
    virtual void LibIngredient_MinigameExit();
    virtual long SafePlaceManager_Shop_GetUpgradeFromSlot(long);
    virtual long SafePlaceManager_Shop_GetSlotFromUpgrade(long);
    virtual long SafePlaceManager_Shop_GetUpgradeIcones(long);
    virtual long SafePlaceManager_Shop_GetItemFromSlot(long);
    virtual long SafePlaceManager_SlotType(long);
    virtual long SafePlaceManager_Shop_GetSlotFromItem(long);
    virtual long SafePlaceManager_Shop_GetShopHolderFromSlot(long);
    virtual long RS2_SafePlace_Shop_MagmaCallBack(ViD_tt_Stock_&);
};

class RS2_SafePlace_Shop : public RS2_SafePlace_Shop_libs {
public:
    RS2_SafePlace_Shop(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_SafePlace_Shop();
};

class RS2_SafePlaceManager_Dojo_libs : public RS2_SafePlace_Shop {
public:
    char padBase[0x38 - 0xC];   // base (RS2_SafePlace_Shop) non-virtual part: 0x0..0x37
    void* m_vars;               // 0x38
    void* m_initVars;           // 0x3C
    void* m_staticVars;         // 0x40
    void* m_initPtr44;          // 0x44 (set by Init)
    void* m_initPtr48;          // 0x48
    void* m_initPtr4C;          // 0x4C
    void* m_initPtr50;          // 0x50
    void* m_initPtr54;          // 0x54
    void* m_initPtr58;          // 0x58
    void* m_initPtr5C;          // 0x5C
    RS2_SafePlaceManager_Dojo_libs(SCR* scr);
    virtual ~RS2_SafePlaceManager_Dojo_libs();
    virtual void RS2_SafePlace_Shop_CheckAbilitiesForce(long);
    virtual void SafePlaceManager_Shop_ChangeRenderList(long);
    virtual void SafePlaceManager_Shop_Update3DRepresentation();
    virtual long SafePlaceManager_Shop_IsTrainingSessionLaunched();
    virtual void SafePlaceManager_Shop_UpdateMove();
    virtual long RS2_SafePlace_Shop_GetType();
    virtual object SafePlaceManager_Shop_GetTargetForIngredientTooltip();
    virtual float SafePlaceManager_Shop_GetOffsetForIngredientTooltip();
    virtual long SafePlaceManager_Shop_RewardBuy(long, long);
    virtual void SafePlaceManager_Shop_ManageHiddenMove();
    virtual void SafePlaceManager_Init3DParameters();
    virtual long SafePlaceManager_Shop_GetGroupKeyForHiddenMoveTuto();
    virtual long SafePlaceManager_Shop_GetRenderParamKeyForHiddenMoveTuto();
    virtual long SafePlaceManager_Shop_GetSndStrFadeForHiddenMoveTuto();
    virtual void SafePlaceManager_Shop_ReInit();
    virtual long SafePlaceManager_Shop_GetUpgradeFromSlot(long);
    virtual long SafePlaceManager_Shop_GetSlotFromUpgrade(long);
    virtual long SafePlaceManager_Shop_GetUpgradeIcones(long);
    virtual long SafePlaceManager_Shop_GetItemFromSlot(long);
    virtual long SafePlaceManager_Shop_GetShopHolderFromSlot(long);
    virtual long RS2_SafePlace_Shop_MagmaCallBack(ViD_tt_Stock_&);
    virtual object LibIngredient_GetSnapObj();
    virtual long LibIngredient_IsValidForExit();
    void SafePlaceManager_Dojo_HiddenMove_CheckAbilities();
    long SafePlaceManager_Shop_GetPowerUpgrade(long slot);
    static void SafePlaceManager_Dojo_Ingredient_Interface_StaticInit();
    static void SafePlaceManager_Dojo_Power_Functions_StaticInit();
    static void SafePlaceManager_Dojo_Katana_Functions_StaticInit();
    static void SafePlaceManager_Dojo_HiddenMoves_Functions_StaticInit();
    static void SafePlaceManager_Dojo_Functions_StaticInit();
    static void RS2_SafePlaceManager_Dojo_Callbacks_StaticInit();
    static void SafePlaceManager_Dojo_Interface_Functions_StaticInit();
    void* SafePlaceManager_Dojo_Ingredient_Interface_Init(SCR* scr);
    void* SafePlaceManager_Dojo_Power_Functions_Init(SCR* scr);
    void* SafePlaceManager_Dojo_Katana_Functions_Init(SCR* scr);
    void* SafePlaceManager_Dojo_HiddenMoves_Functions_Init(SCR* scr);
    void* SafePlaceManager_Dojo_Functions_Init(SCR* scr);
    void* RS2_SafePlaceManager_Dojo_Callbacks_Init(SCR* scr);
    void* SafePlaceManager_Dojo_Interface_Functions_Init(SCR* scr);
    long SafePlaceManager_Dojo_OnDestroy(ViD_tt_Stock_& stk);
    static long TRIGGER_SafePlaceManager_Dojo_OnDestroy(void* self, ViD_tt_Stock_& stk);
    void SafePlaceManager_Dojo_SpecialPower_CheckAbilities();
    static void StaticInit();
    void Init(SCR* scr);
};

// ---- P0053 functions, in address order ----

// SafePlaceManager_Init3DParameters__30RS2_SafePlaceManager_Dojo_libsFv
void RS2_SafePlaceManager_Dojo_libs::SafePlaceManager_Init3DParameters() {
    SCR2CPP_Context ctx(m_scr);
    *(vector*)((char*)m_initVars + 0x178) = vector(0.0f, 0.0f, 0.0f);
    *(vector*)((char*)m_initVars + 0x184) = vector(0.8f, 0.5f, 1.0f);
    *(long*)((char*)m_initVars + 0x84) = 1;
}

// RS2_SafePlace_Shop_GetType__30RS2_SafePlaceManager_Dojo_libsFv
long RS2_SafePlaceManager_Dojo_libs::RS2_SafePlace_Shop_GetType() {
    SCR2CPP_Context ctx(m_scr);
    return 1;
}

// SafePlaceManager_Shop_IsTrainingSessionLaunched__30RS2_SafePlaceManager_Dojo_libsFv
long RS2_SafePlaceManager_Dojo_libs::SafePlaceManager_Shop_IsTrainingSessionLaunched() {
    SCR2CPP_Context ctx(m_scr);
    long r = (*(long*)((char*)m_initVars + 0x2c0) != 0);
    if (r) {
        char* view = (char*)this;
        if (view) view = *(char**)(view + 8);
        long v;
        {
            SCR2CPP_Context c2(*(SCR**)*(char**)view);
            v = *(long*)(*(char**)(view + 8) + 4);
        }
        r = (v != 0);
    }
    return r;
}

// SafePlaceManager_Shop_GetTargetForIngredientTooltip__30RS2_SafePlaceManager_Dojo_libsFv
object RS2_SafePlaceManager_Dojo_libs::SafePlaceManager_Shop_GetTargetForIngredientTooltip() {
    SCR2CPP_Context ctx(m_scr);
    return *(object*)((char*)m_vars + 0x58);
}

// SafePlaceManager_Shop_GetOffsetForIngredientTooltip__30RS2_SafePlaceManager_Dojo_libsFv
float RS2_SafePlaceManager_Dojo_libs::SafePlaceManager_Shop_GetOffsetForIngredientTooltip() {
    SCR2CPP_Context ctx(m_scr);
    return 0.4f;
}

long SCR_ObjMe_C();
struct ObjFromHandle_P53 : object { ObjFromHandle_P53(long h) { m_handle = (void*)h; } };
inline object ObjMe_P53() { return ObjFromHandle_P53(SCR_ObjMe_C()); }

// SafePlaceManager_Shop_RewardBuy__30RS2_SafePlaceManager_Dojo_libsFll
// NONMATCHING: 99.5% parameter registers r30/r31 swapped vs original
long RS2_SafePlaceManager_Dojo_libs::SafePlaceManager_Shop_RewardBuy(long a, long b) {
    SCR2CPP_Context ctx(m_scr);
    long r = RS2_SafePlace_Shop_libs::SafePlaceManager_Shop_RewardBuy(a, b);
    if ((unsigned long)(b - 0x16) <= 7 && r == 1) {
        RS2_InputManager_libs* im = (RS2_InputManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e78));
        im->InputManager_PushContext(5);
        RS2_ShopManager_libs* sm = (RS2_ShopManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e98));
        *(long*)((char*)m_initVars + 0x2bc) = sm->RS2_ShopManager_HiddenMoveMapping_ToPlayer(b - 0x16);
    }
    return r;
}

// SafePlaceManager_Shop_ManageHiddenMove__30RS2_SafePlaceManager_Dojo_libsFv
void RS2_SafePlaceManager_Dojo_libs::SafePlaceManager_Shop_ManageHiddenMove() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0x2bc) >= 0) {
        *(long*)((char*)m_initVars + 0x2c0) = 1;
        ((RS2_TutorialManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_284, 0, 0)))->RS2_TutorialManager_StartTeleportToTrainingYard(ObjMe_P53(), *(long*)((char*)m_initVars + 0x2bc));
        *(long*)((char*)m_initVars + 0x2bc) = -1;
    }
}

// SafePlaceManager_Shop_GetGroupKeyForHiddenMoveTuto__30RS2_SafePlaceManager_Dojo_libsFv
long RS2_SafePlaceManager_Dojo_libs::SafePlaceManager_Shop_GetGroupKeyForHiddenMoveTuto() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0x29c);
}

// SafePlaceManager_Shop_GetRenderParamKeyForHiddenMoveTuto__30RS2_SafePlaceManager_Dojo_libsFv
long RS2_SafePlaceManager_Dojo_libs::SafePlaceManager_Shop_GetRenderParamKeyForHiddenMoveTuto() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0x2a0);
}

// SafePlaceManager_Shop_GetSndStrFadeForHiddenMoveTuto__30RS2_SafePlaceManager_Dojo_libsFv
long RS2_SafePlaceManager_Dojo_libs::SafePlaceManager_Shop_GetSndStrFadeForHiddenMoveTuto() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0x2a4);
}

// RS2_SafePlace_Shop_CheckAbilitiesForce__30RS2_SafePlaceManager_Dojo_libsFl
void RS2_SafePlaceManager_Dojo_libs::RS2_SafePlace_Shop_CheckAbilitiesForce(long v) {
    SCR2CPP_Context ctx(m_scr);
    SafePlaceManager_Dojo_HiddenMove_CheckAbilities();
    SafePlaceManager_Dojo_SpecialPower_CheckAbilities();
    *(long*)((char*)m_initVars + 0x1a0) = v;
}

// SafePlaceManager_Shop_ReInit__30RS2_SafePlaceManager_Dojo_libsFv
void RS2_SafePlaceManager_Dojo_libs::SafePlaceManager_Shop_ReInit() {
    SCR2CPP_Context ctx(m_scr);
    RS2_SafePlace_Shop_libs::SafePlaceManager_Shop_ReInit();
    SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_280);
}

// RS2_SafePlace_Shop_MagmaCallBack__30RS2_SafePlaceManager_Dojo_libsFR13ViD_tt_Stock_
long RS2_SafePlaceManager_Dojo_libs::RS2_SafePlace_Shop_MagmaCallBack(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    RS2_SafePlace_Shop_libs::RS2_SafePlace_Shop_MagmaCallBack(stk);
    long* s = (long*)&stk;
    switch (s[1]) {
    case 7:
        if (s[2] == 0x09F6D93F && *(long*)((char*)m_initVars + 0x34) == 0) {
            if (s[3] == 1) {
                RS2_ShopManager_libs* sm = (RS2_ShopManager_libs*)SCR_go_GetNativeObject((SCR*)UNIV_FIELD(void*, 0x13e98));
                long rv = sm->RS2_ShopManager_IsRewardUnlocked(0xa, 0);
                if (rv > 0) s[0] = 1; else s[0] = -1;
            }
            if (s[3] == 2) {
                RS2_ShopManager_libs* sm = (RS2_ShopManager_libs*)SCR_go_GetNativeObject((SCR*)UNIV_FIELD(void*, 0x13e98));
                long rv = sm->RS2_ShopManager_IsRewardUnlocked(0x9, 1);
                if (rv > 0) s[0] = 1; else s[0] = -1;
            }
        }
        /* fall through */
    case 2:
        if (s[2] == 0x6137B729) {
            RS2_ShopManager_libs* sm = (RS2_ShopManager_libs*)SCR_go_GetNativeObject((SCR*)UNIV_FIELD(void*, 0x13e98));
            long rv = sm->RS2_ShopManager_IsRewardOwned(0x16, 0);
            if (rv <= 0) s[0] = 1; else s[0] = -1;
        }
        break;
    }
    return 1;
}

// SafePlaceManager_Dojo_OnDestroy__30RS2_SafePlaceManager_Dojo_libsFR13ViD_tt_Stock_
long RS2_SafePlaceManager_Dojo_libs::SafePlaceManager_Dojo_OnDestroy(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 0x2b8) = 1;
    *(long*)((char*)m_vars + 0x58) = 0;
    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)UNIV_FIELD(void*, 0x13e70)))->PC_UnregisterNearIngredient(ObjMe_P53());
    return 0;
}

// TRIGGER_SafePlaceManager_Dojo_OnDestroy__30RS2_SafePlaceManager_Dojo_libsFPvR13ViD_tt_Stock_
long RS2_SafePlaceManager_Dojo_libs::TRIGGER_SafePlaceManager_Dojo_OnDestroy(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_SafePlaceManager_Dojo_libs*)self)->SafePlaceManager_Dojo_OnDestroy(stk);
}

// SafePlaceManager_Shop_GetItemFromSlot__30RS2_SafePlaceManager_Dojo_libsFl
// NONMATCHING: 96.1% switch/jump-table layout for mode 3 differs (16 bytes long: case-0 pop block placement)
long RS2_SafePlaceManager_Dojo_libs::SafePlaceManager_Shop_GetItemFromSlot(long slot) {
    SCR2CPP_Context ctx(m_scr);
    switch (*(long*)((char*)m_initVars + 0x34)) {
    case 2:
        switch (slot) {
        case 1: { long rv = 0xa; return rv; }
        case 2: { long rv = 0xb; return rv; }
        case 3: { long rv = 0xc; return rv; }
        case 4: { long rv = 0xd; return rv; }
        case 5: { long rv = 0xe; return rv; }
        }
        { long rv = -1; return rv; }
    case 1:
        { long rv = 9; return rv; }
    case 3:
        switch (slot) {
        case 0: { long rv = -1; return rv; }
        case 1: { long rv = 0x16; return rv; }
        case 2: { long rv = 0x17; return rv; }
        case 3: { long rv = 0x18; return rv; }
        case 4: { long rv = 0x19; return rv; }
        case 5: { long rv = 0x1a; return rv; }
        case 6: { long rv = 0x1b; return rv; }
        case 7: { long rv = 0x1c; return rv; }
        case 8: { long rv = 0x1d; return rv; }
        }
        { long rv = -1; return rv; }
    }
    { long rv = -1; return rv; }
}

// SafePlaceManager_Shop_GetUpgradeIcones__30RS2_SafePlaceManager_Dojo_libsFl
long RS2_SafePlaceManager_Dojo_libs::SafePlaceManager_Shop_GetUpgradeIcones(long slot) {
    SCR2CPP_Context ctx(m_scr);
    switch (*(long*)((char*)m_initVars + 0x20)) {
    case 2:
    case 10:
        switch (slot) {
        case 0: return 1;
        case 3: return 2;
        }
        break;
    case 1:
    case 12:
        switch (slot) {
        case 0: return 11;
        case 1: return 9;
        case 2: return 10;
        case 3: return 12;
        }
        break;
    case 4:
    case 13:
        switch (slot) {
        case 0: return 7;
        case 1: return 6;
        case 2: return 8;
        }
        break;
    case 0:
    case 11:
        switch (slot) {
        case 0: return 4;
        case 1: return 3;
        case 3: return 5;
        }
        break;
    case 3:
    case 14:
        switch (slot) {
        case 0: return 13;
        case 1: return 14;
        }
        break;
    }
    return 0;
}

// SafePlaceManager_Shop_GetSlotFromUpgrade__30RS2_SafePlaceManager_Dojo_libsFl
long RS2_SafePlaceManager_Dojo_libs::SafePlaceManager_Shop_GetSlotFromUpgrade(long up) {
    SCR2CPP_Context ctx(m_scr);
    switch (up) {
    case 1: return 1;
    case 2: return 4;
    case 3: return 2;
    case 4: return 5;
    case 5: return 3;
    case 6: return 6;
    case 7: return 7;
    default: return -1;
    }
}

// SafePlaceManager_Shop_GetPowerUpgrade__30RS2_SafePlaceManager_Dojo_libsFl
long RS2_SafePlaceManager_Dojo_libs::SafePlaceManager_Shop_GetPowerUpgrade(long slot) {
    SCR2CPP_Context ctx(m_scr);
    switch (*(long*)((char*)m_initVars + 0x20)) {
    case 2:
    case 10:
        switch (slot) {
        case 2: return 1;
        case 5: return 2;
        case 7: return 7;
        }
        break;
    case 1:
    case 12:
        switch (slot) {
        case 1: return 1;
        case 4: return 2;
        case 2: return 3;
        case 5: return 4;
        case 3: return 5;
        case 6: return 6;
        case 7: return 7;
        }
        break;
    case 4:
    case 13:
        switch (slot) {
        case 1: return 1;
        case 4: return 2;
        case 2: return 3;
        case 5: return 4;
        case 3: return 5;
        case 6: return 6;
        case 7: return 7;
        }
        break;
    case 0:
    case 11:
        switch (slot) {
        case 1: return 1;
        case 4: return 2;
        case 3: return 3;
        case 6: return 4;
        case 7: return 7;
        }
        break;
    case 3:
    case 14:
        switch (slot) {
        case 1: return 1;
        case 4: return 2;
        case 3: return 3;
        case 6: return 4;
        case 7: return 7;
        }
        break;
    }
    return -1;
}

// SafePlaceManager_Shop_GetUpgradeFromSlot__30RS2_SafePlaceManager_Dojo_libsFl
long RS2_SafePlaceManager_Dojo_libs::SafePlaceManager_Shop_GetUpgradeFromSlot(long slot) {
    SCR2CPP_Context ctx(m_scr);
    long mode = *(long*)((char*)m_initVars + 0x34);
    if (mode == 2) return SafePlaceManager_Shop_GetPowerUpgrade(slot);
    if (mode == 3) return 0;
    if (mode == 1) return slot;
    return 0;
}

// SafePlaceManager_Dojo_Ctor/Dtor: __ct__30RS2_SafePlaceManager_Dojo_libsFP3SCR
RS2_SafePlaceManager_Dojo_libs::RS2_SafePlaceManager_Dojo_libs(SCR* scr) : RS2_SafePlace_Shop(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

// __dt__30RS2_SafePlaceManager_Dojo_libsFv
RS2_SafePlaceManager_Dojo_libs::~RS2_SafePlaceManager_Dojo_libs() {}

// StaticInit__30RS2_SafePlaceManager_Dojo_libsFv
void RS2_SafePlaceManager_Dojo_libs::StaticInit() {
    SafePlaceManager_Dojo_Ingredient_Interface_StaticInit();
    SafePlaceManager_Dojo_Power_Functions_StaticInit();
    SafePlaceManager_Dojo_Katana_Functions_StaticInit();
    SafePlaceManager_Dojo_HiddenMoves_Functions_StaticInit();
    SafePlaceManager_Dojo_Functions_StaticInit();
    RS2_SafePlaceManager_Dojo_Callbacks_StaticInit();
    SafePlaceManager_Dojo_Interface_Functions_StaticInit();
}

// Init__30RS2_SafePlaceManager_Dojo_libsFP3SCR
void RS2_SafePlaceManager_Dojo_libs::Init(SCR* scr) {
    m_initPtr44 = SafePlaceManager_Dojo_Ingredient_Interface_Init(scr);
    m_initPtr48 = SafePlaceManager_Dojo_Power_Functions_Init(scr);
    m_initPtr4C = SafePlaceManager_Dojo_Katana_Functions_Init(scr);
    m_initPtr50 = SafePlaceManager_Dojo_HiddenMoves_Functions_Init(scr);
    m_initPtr54 = SafePlaceManager_Dojo_Functions_Init(scr);
    m_initPtr58 = RS2_SafePlaceManager_Dojo_Callbacks_Init(scr);
    m_initPtr5C = SafePlaceManager_Dojo_Interface_Functions_Init(scr);
}

// Stubs below are defined after their callers (Init/StaticInit) so they are not inlined.
void RS2_SafePlaceManager_Dojo_libs::SafePlaceManager_Dojo_Functions_StaticInit() {
    lbl_1_bss_284 = LOA_pt_KeySearchRealAddress(0x7e305cce, 0);
    lbl_1_bss_280 = LOA_pt_KeySearchRealAddress(0x0e306a1e, 0);
}
void* RS2_SafePlaceManager_Dojo_libs::SafePlaceManager_Dojo_Functions_Init(SCR* scr) { return 0; }
void RS2_SafePlaceManager_Dojo_libs::RS2_SafePlaceManager_Dojo_Callbacks_StaticInit() {}
void* RS2_SafePlaceManager_Dojo_libs::RS2_SafePlaceManager_Dojo_Callbacks_Init(SCR* scr) { return 0; }
void RS2_SafePlaceManager_Dojo_libs::SafePlaceManager_Dojo_Interface_Functions_StaticInit() {}
void* RS2_SafePlaceManager_Dojo_libs::SafePlaceManager_Dojo_Interface_Functions_Init(SCR* scr) { return 0; }
