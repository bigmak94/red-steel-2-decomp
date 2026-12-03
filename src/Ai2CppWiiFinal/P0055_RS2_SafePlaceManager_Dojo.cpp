#include "ai2cpp/interfaces.h"

#define IV(T, off) (*(T*)((char*)m_initVars + (off)))

// External helpers (declared only; defined in other translation units).
void* SCR_go_GetNativeObject(SCR* scr);
void* SCR_go_GetUniverseInit();
float TIME_GetDT_C();
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);
extern char lbl_1_bss_288[];
extern void* lbl_1_bss_290;

class RS2_ShopManager_libs {
public:
    long RS2_ShopManager_IsSnapEnable();
};

class RS2_TutorialManager_libs {
public:
    long RS2_TutorialManager_IsTeleportToTrainingYardInProgress();
};

// Class chain (classgen output). Shop_libs non-virtual part is padded to 0x60 so the
// model's own fields land at 0x60 (sizeof 0x84).
class RS2_SafePlace_Shop_libs : public SCR2CPP_BaseModel, public virtual Ingredient_LIB {
public:
    char pad0C[0x60 - 0xC];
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
    virtual void SafePlaceManager_Shop_GetTargetForIngredientTooltip();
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
    virtual void RS2_SafePlace_Shop_MagmaCallBack(ViD_tt_Stock_&);
    void SafePlaceManager_Shop_CheckPlayerPresence();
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
    RS2_SafePlaceManager_Dojo_libs(SCR* scr);
    virtual ~RS2_SafePlaceManager_Dojo_libs();
    virtual void RS2_SafePlace_Shop_CheckAbilitiesForce(long);
    virtual void SafePlaceManager_Shop_ChangeRenderList(long);
    virtual void SafePlaceManager_Shop_Update3DRepresentation();
    virtual long SafePlaceManager_Shop_IsTrainingSessionLaunched();
    virtual void SafePlaceManager_Shop_UpdateMove();
    virtual long RS2_SafePlace_Shop_GetType();
    virtual void SafePlaceManager_Shop_GetTargetForIngredientTooltip();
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
    virtual void RS2_SafePlace_Shop_MagmaCallBack(ViD_tt_Stock_&);
    virtual object LibIngredient_GetSnapObj();
    virtual long LibIngredient_IsValidForExit();
    static void StaticInit();
    void SafePlaceManager_Dojo_UpdateSnapPos();
    void SafePlaceManager_Dojo_HiddenMove_CheckAbilities();
    void SafePlaceManager_Dojo_SpecialPower_CheckAbilities();
};

class RS2_SafePlaceManager_Dojo : public RS2_SafePlaceManager_Dojo_libs {
public:
    void* m_vars;        // 0x60
    void* m_initVars;    // 0x64
    void* m_staticVars;  // 0x68
    RS2_SafePlaceManager_Dojo(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_SafePlaceManager_Dojo();
    static RS2_SafePlaceManager_Dojo* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    void _SafePlaceManager_Dojo_Init();
    long _SafePlaceManager_Dojo_Loop();
    static void TRACK_SafePlaceManager_Dojo_Init(void* self, unsigned long);
    static long TRACK_SafePlaceManager_Dojo_Loop(void* self, unsigned long);
};

long RS2_SafePlaceManager_Dojo::_SafePlaceManager_Dojo_Loop() {
    Ingredient_LIB* ing = this;
    long v;
    {
        SCR2CPP_Context ctx(ing->m_scr);
        v = *(long*)ing->m_ingrUnk8;
    }
    if (v == 0 && !this->SafePlaceManager_Shop_IsTrainingSessionLaunched()) {
        if (((RS2_ShopManager_libs*)SCR_go_GetNativeObject(
                (SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e98)))->RS2_ShopManager_IsSnapEnable()) {
            this->SafePlaceManager_Shop_CheckPlayerPresence();
        }
    } else if (this->SafePlaceManager_Shop_IsTrainingSessionLaunched()) {
        if (!((RS2_TutorialManager_libs*)SCR_go_GetNativeObject(
                (SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_290, 0, 0)))->RS2_TutorialManager_IsTeleportToTrainingYardInProgress()) {
            IV(long, 0x2c0) = 0;
        }
    } else {
        if (IV(long, 0x44) == 0) {
            this->SafePlaceManager_Shop_Menu_Open();
            this->SafePlaceManager_Dojo_UpdateSnapPos();
        } else if (IV(long, 0x44) == 1) {
            this->SafePlaceManager_Shop_UpdateMove();
        }
    }
    float dt = TIME_GetDT_C();
    IV(float, 0x168) -= dt;
    if (IV(float, 0x168) <= 0.0f) {
        IV(float, 0x168) = 5.0f;
        this->SafePlaceManager_Dojo_HiddenMove_CheckAbilities();
        this->SafePlaceManager_Dojo_SpecialPower_CheckAbilities();
    }
    return 2;
}

RS2_SafePlaceManager_Dojo::RS2_SafePlaceManager_Dojo(SCR* scr) : RS2_SafePlaceManager_Dojo_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_SafePlaceManager_Dojo::~RS2_SafePlaceManager_Dojo() {}

void RS2_SafePlaceManager_Dojo::TRACK_SafePlaceManager_Dojo_Init(void* self, unsigned long) {
    ((RS2_SafePlaceManager_Dojo*)self)->_SafePlaceManager_Dojo_Init();
}

long RS2_SafePlaceManager_Dojo::TRACK_SafePlaceManager_Dojo_Loop(void* self, unsigned long) {
    return ((RS2_SafePlaceManager_Dojo*)self)->_SafePlaceManager_Dojo_Loop();
}

RS2_SafePlaceManager_Dojo* RS2_SafePlaceManager_Dojo::Create(SCR* scr) {
    return new RS2_SafePlaceManager_Dojo(scr);
}

void RS2_SafePlaceManager_Dojo::StaticInit() {
    void** p = (void**)lbl_1_bss_288;
    RS2_SafePlaceManager_Dojo_libs::StaticInit();
    p[2] = LOA_pt_KeySearchRealAddress(0x7e305cce, 0);
    p[1] = LOA_pt_KeySearchRealAddress(0x0e306a24, 0);
    p[0] = LOA_pt_KeySearchRealAddress(0x40309078, 0);
}

void RS2_SafePlaceManager_Dojo::Init(SCR* scr) {}

Quest_LIB* RS2_SafePlaceManager_Dojo::Cast_Quest_LIB() {}
Ingredient_LIB* RS2_SafePlaceManager_Dojo::Cast_Ingredient_LIB() { return this; }
Message_LIB* RS2_SafePlaceManager_Dojo::Cast_Message_LIB() {}
CheckPoint_LIB* RS2_SafePlaceManager_Dojo::Cast_CheckPoint_LIB() {}
Damage_LIB* RS2_SafePlaceManager_Dojo::Cast_Damage_LIB() {}
