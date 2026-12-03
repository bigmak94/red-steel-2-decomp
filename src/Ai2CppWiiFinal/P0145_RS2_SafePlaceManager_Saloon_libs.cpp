#include "ai2cpp/interfaces.h"

void* SCR_go_GetNativeObject(SCR* scr);
void* SCR_go_GetUniverseInit();
long SCR_ObjMe_C();
void OBJ_ControlRenderSet_C(OBJ* o, long v);
long COLOR_SetRGBA_C(long r, long g, long b, long a);
void MATANIM_SUBTEX_SetInt_C(long a, long b, long c, long d, long e);
float MTH_FloatBlend_C(float a, float b, float c);
float TIME_GetDT_C();
long MTH_IntMax_C(long a, long b);
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
struct MDF;
void MDF_ControlApplySet_C(MDF* mdf, long v);

class RS2_ShopManager_libs {
public:
    long RS2_ShopManager_IsRewardOwned(long a, long b);
    long RS2_ShopManager_IsRewardUnlocked(long a, long b);
};

class RS2_PlayerController_libs {
public:
    long PC_IsSynchroFinished();
};

class RS2_SafePlace_Shop_libs : public SCR2CPP_BaseModel, public virtual Ingredient_LIB {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    char m_pad18[0x14];
    RS2_SafePlace_Shop_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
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
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    RS2_SafePlace_Shop(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB() {}
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() {}
    virtual Message_LIB* Cast_Message_LIB() {}
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Quest_LIB* Cast_Quest_LIB() {}
    virtual ~RS2_SafePlace_Shop();
};

class RS2_SafePlaceManager_Saloon_libs : public RS2_SafePlace_Shop {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    char m_pad44[0x18];
    RS2_SafePlaceManager_Saloon_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_SafePlaceManager_Saloon_libs();
    virtual void RS2_SafePlace_Shop_CheckAbilitiesForce(long);
    virtual void SafePlaceManager_Shop_ChangeRenderList(long);
    virtual void SafePlaceManager_Shop_Menu_Open();
    virtual long SafePlaceManager_Shop_GetShopPhase();
    virtual object SafePlaceManager_Shop_GetTargetForIngredientTooltip();
    virtual float SafePlaceManager_Shop_GetOffsetForIngredientTooltip();
    virtual void SafePlaceManager_Init3DParameters();
    virtual long SafePlaceManager_Shop_GetUpgradeFromSlot(long);
    virtual long SafePlaceManager_Shop_GetItemFromSlot(long);
    virtual long SafePlaceManager_SlotType(long);
    virtual long SafePlaceManager_Shop_GetShopHolderFromSlot(long);
    virtual long RS2_SafePlace_Shop_MagmaCallBack(ViD_tt_Stock_&);
    virtual object LibIngredient_GetSnapObj();
    virtual long LibIngredient_IsValidForExit();
    // functions of this file
    void SafePlaceManager_Saloon_Ingredient_Interface_StaticInit();
    long SafePlaceManager_Saloon_Ingredient_Interface_Init(SCR* scr);
    void SafePlaceManager_Saloon_FK_CheckAbilities();
    long SafePlaceManager_Saloon_GetFKIdByItem(long item);
    long SafePlaceManager_Saloon_GetPointedFK();
    void SafePlaceManager_Saloon_ActivateFK(long);
    void SafePlaceManager_Saloon_UpdateFK();
    void SafePlaceManager_Saloon_ShowFKDisplay(long);
    void SafePlaceManager_Saloon_FK_Functions_StaticInit();
    long SafePlaceManager_Saloon_FK_Functions_Init(SCR* scr);
    void SafePlaceManager_Saloon_Card_CheckAbilities();
    void SafePlaceManager_Saloon_Card_Activate(long);
    long SafePlaceManager_Saloon_GetCardIdByItem(long);
    long SafePlaceManager_Saloon_GetCardPointed();
    void SafePlaceManager_Saloon_ShowCardDisplay(long);
    void SafePlaceManager_Saloon_UpdateCard();
    void SafePlaceManager_Saloon_Hat_Functions_StaticInit();
    long SafePlaceManager_Saloon_Hat_Functions_Init(SCR* scr);
    void SafePlaceManager_Saloon_Armor_CheckAbilities();
    long SafePlaceManager_Saloon_GetArmorIdByItem(long);
    long SafePlaceManager_Saloon_GetAmorPointed();
    void SafePlaceManager_Saloon_UpdateArmor();
    void SafePlaceManager_Saloon_Coat_Functions_StaticInit();
    long SafePlaceManager_Saloon_Coat_Functions_Init(SCR* scr);
    void SafePlaceManager_Saloon_Health_CheckAbilities();
    long SafePlaceManager_Saloon_GetHealthIdByItem(long);
    long SafePlaceManager_Saloon_GetHealthPointed();
    void SafePlaceManager_Saloon_ShowHealthDisplay(long);
    void SafePlaceManager_Saloon_UpdateHealth();
    void SafePlaceManager_Saloon_Health_Functions_StaticInit();
    long SafePlaceManager_Saloon_Health_Functions_Init(SCR* scr);
};

// Ingredient_LIB::LibIngredient_GetSnapObj / IsValidForExit are overridden here
object RS2_SafePlaceManager_Saloon_libs::LibIngredient_GetSnapObj() {
    SCR2CPP_Context ctx(m_scr);
    switch (*(long*)((char*)m_initVars + 0x34)) {
    case 0: return *(object*)((char*)m_vars + 0x8);
    case 2: return *(object*)((char*)m_vars + 0xC);
    case 1: return *(object*)((char*)m_vars + 0x10);
    case 3: return *(object*)((char*)m_vars + 0x14);
    case 4: return *(object*)((char*)m_vars + 0x18);
    default: return *(object*)((char*)m_vars + 0x8);
    }
}

long RS2_SafePlaceManager_Saloon_libs::LibIngredient_IsValidForExit() {
    SCR2CPP_Context ctx(m_scr);
    long r = 0;
    long c = 0;
    if (*(long*)((char*)m_initVars + 0x34) == 0) {
        if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x18)))->PC_IsSynchroFinished()) c = 1;
    }
    if (c != 0) {
        if (*(long*)m_vars == 0) r = 1;
    }
    return r;
}

long RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Shop_GetShopHolderFromSlot(long slot) {
    SCR2CPP_Context ctx(m_scr);
    switch (slot) {
    case 1: return 1;
    case 2:
        *(long*)((char*)m_initVars + 0x20) = 0x10;
        *(long*)((char*)m_initVars + 0x24) = *(long*)((char*)m_initVars + 0x20);
        return 2;
    case 3:
        *(long*)((char*)m_initVars + 0x20) = 0x11;
        *(long*)((char*)m_initVars + 0x24) = *(long*)((char*)m_initVars + 0x20);
        return 3;
    case 4:
        *(long*)((char*)m_initVars + 0x20) = 0xf;
        *(long*)((char*)m_initVars + 0x24) = *(long*)((char*)m_initVars + 0x20);
        return 4;
    default: return -1;
    }
}

long RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Shop_GetItemFromSlot(long slot) {
    SCR2CPP_Context ctx(m_scr);
    switch (*(long*)((char*)m_initVars + 0x34)) {
    case 2: return 0x10;
    case 1:
        switch (slot) {
        case 1: return 0x12;
        case 2: return 0x13;
        case 3: return 0x14;
        case 4: return 0x15;
        default: return -1;
        }
    case 3: return 0x11;
    case 4: return 0xf;
    default: return -1;
    }
}

long RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Shop_GetUpgradeFromSlot(long slot) {
    SCR2CPP_Context ctx(m_scr);
    return SafePlaceManager_SlotType(slot);
}

long RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_SlotType(long slot) {
    SCR2CPP_Context ctx(m_scr);
    switch (*(long*)((char*)m_initVars + 0x34)) {
    case 3:
        switch (slot) {
        case 1: return 0;
        case 2: return 1;
        case 3: return 2;
        case 4: return 3;
        case 5: return 4;
        case 6: return 5;
        default: return 0;
        }
    case 2:
        switch (slot) {
        case 1: return 1;
        case 2: return 3;
        case 3: return 2;
        case 4: return 0;
        default: return 0;
        }
    case 4:
        switch (slot) {
        case 1: return 0;
        case 2: return 1;
        case 3: return 2;
        case 4: return 3;
        default: return 1;
        }
    case 1:
        switch (slot) {
        case 1: return 1;
        case 2: return 2;
        case 3: return 3;
        case 4: return 4;
        default: return 1;
        }
    default: return slot;
    }
}

void RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Saloon_Ingredient_Interface_StaticInit() {}

long RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Saloon_Ingredient_Interface_Init(SCR* scr) { return 0; }

void RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Saloon_FK_CheckAbilities() {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 6; i++) {
        if (((RS2_ShopManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e98)))->RS2_ShopManager_IsRewardOwned(0x11, i)) {
            OBJ_ControlRenderSet_C(*(OBJ**)((char*)m_vars + 4 * i + 0x4c), 1);
            long c = COLOR_SetRGBA_C(*(long*)((char*)m_initVars + 0x5a4), *(long*)((char*)m_initVars + 0x5a8), *(long*)((char*)m_initVars + 0x5ac), 0xff);
            MATANIM_SUBTEX_SetInt_C(*(long*)((char*)m_initVars + 4 * i + 0x57c), 0, 1, 1, c);
        } else if (((RS2_ShopManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e98)))->RS2_ShopManager_IsRewardUnlocked(0x11, i)) {
            OBJ_ControlRenderSet_C(*(OBJ**)((char*)m_vars + 4 * i + 0x4c), 1);
            if (*(long*)((char*)m_initVars + 0x1a0) != 0 && *(long*)((char*)m_initVars + 0x28) == i) {
                long c = COLOR_SetRGBA_C(*(long*)((char*)m_initVars + 0x5a4), *(long*)((char*)m_initVars + 0x5a8), *(long*)((char*)m_initVars + 0x5ac), 0xff);
                MATANIM_SUBTEX_SetInt_C(*(long*)((char*)m_initVars + 4 * i + 0x57c), 0, 1, 1, c);
            } else {
                long c = COLOR_SetRGBA_C(*(long*)((char*)m_initVars + 0x5d4), *(long*)((char*)m_initVars + 0x5d8), *(long*)((char*)m_initVars + 0x5dc), 0xff);
                MATANIM_SUBTEX_SetInt_C(*(long*)((char*)m_initVars + 4 * i + 0x57c), 0, 1, 1, c);
            }
        } else {
            OBJ_ControlRenderSet_C(*(OBJ**)((char*)m_vars + 4 * i + 0x4c), 0);
        }
    }
}

long RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Saloon_GetFKIdByItem(long item) {
    SCR2CPP_Context ctx(m_scr);
    return item;
}

#define SL_INIT(o) (*(long*)((char*)m_initVars + (o)))
#define SL_VARS(o) (*(long*)((char*)m_vars + (o)))
#define SL_OWNED(i) (((RS2_ShopManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e98)))->RS2_ShopManager_IsRewardOwned(0x11, (i)))
#define SL_UNLOCKED(i) (((RS2_ShopManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e98)))->RS2_ShopManager_IsRewardUnlocked(0x11, (i)))
#define SL_OWNEDX(k, i) (((RS2_ShopManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e98)))->RS2_ShopManager_IsRewardOwned((k), (i)))
#define SL_UNLOCKEDX(k, i) (((RS2_ShopManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e98)))->RS2_ShopManager_IsRewardUnlocked((k), (i)))
#define CARD_OWN(a) (((RS2_ShopManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e98)))->RS2_ShopManager_IsRewardOwned((a), 0))
#define CARD_UNL(a) (((RS2_ShopManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e98)))->RS2_ShopManager_IsRewardUnlocked((a), 0))
#define SL_OWNEDX2(a, b) (((RS2_ShopManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e98)))->RS2_ShopManager_IsRewardOwned((a), (b)))
#define SL_BLEND(a, b) ((long)MTH_FloatBlend_C((float)SL_INIT(a), (float)SL_INIT(b), t))

long RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Saloon_GetPointedFK() {
    SCR2CPP_Context ctx(m_scr);
    long fk = SafePlaceManager_Saloon_GetFKIdByItem(SL_INIT(0x2c));
    SL_VARS(0x74) = fk;
    long r30 = 0;
    long r29 = 0;
    long r28 = 0;
    if (SL_VARS(0x78) != SL_VARS(0x74)) {
        *(float*)((char*)m_initVars + 0x158) = 1.0f;
        long cur = SL_VARS(0x78);
        if (cur != -1) {
            if (SL_OWNED(cur)) {
                r30 = SL_INIT(0x5a4);
                r29 = SL_INIT(0x5a8);
                r28 = SL_INIT(0x5ac);
            } else if (SL_UNLOCKED(SL_VARS(0x78))) {
                r30 = SL_INIT(0x5d4);
                r29 = SL_INIT(0x5d8);
                r28 = SL_INIT(0x5dc);
            }
            if (SL_INIT(0x1a0) == 0) {
                long color = COLOR_SetRGBA_C(r30, r29, r28, 0xff);
                MATANIM_SUBTEX_SetInt_C(*(long*)((char*)m_initVars + 4 * SL_VARS(0x78) + 0x57c), 0, 1, 1, color);
            }
        }
        SL_VARS(0x78) = SL_VARS(0x74);
        SL_INIT(0x604) = 1;
    } else {
        if (SL_VARS(0x78) != -1 && fk != -1) {
            float dt = TIME_GetDT_C();
            *(float*)((char*)m_initVars + 0x608) = *(float*)((char*)m_initVars + 0x608) + dt;
            if (*(float*)((char*)m_initVars + 0x608) > 0.5f) {
                SL_INIT(0x604) = (SL_INIT(0x604) == 0);
                *(float*)((char*)m_initVars + 0x608) = 0.0f;
            }
            float t = *(float*)((char*)m_initVars + 0x608) / 0.5f;
            if (SL_INIT(0x604) != 0) {
                if (SL_OWNED(SL_VARS(0x78))) {
                    r30 = SL_BLEND(0x5a4, 0x5bc);
                    r29 = SL_BLEND(0x5a8, 0x5c0);
                    r28 = SL_BLEND(0x5ac, 0x5c4);
                } else if (SL_UNLOCKED(SL_VARS(0x78))) {
                    r30 = SL_BLEND(0x5d4, 0x5ec);
                    r29 = SL_BLEND(0x5d8, 0x5f0);
                    r28 = SL_BLEND(0x5dc, 0x5f4);
                }
            } else {
                if (SL_OWNED(SL_VARS(0x78))) {
                    r30 = SL_BLEND(0x5bc, 0x5a4);
                    r29 = SL_BLEND(0x5c0, 0x5a8);
                    r28 = SL_BLEND(0x5c4, 0x5ac);
                } else if (SL_UNLOCKED(SL_VARS(0x78))) {
                    r30 = SL_BLEND(0x5ec, 0x5d4);
                    r29 = SL_BLEND(0x5f0, 0x5d8);
                    r28 = SL_BLEND(0x5f4, 0x5dc);
                }
            }
            if (SL_INIT(0x1a0) == 0) {
                long color = COLOR_SetRGBA_C(r30, r29, r28, 0xff);
                MATANIM_SUBTEX_SetInt_C(*(long*)((char*)m_initVars + 4 * SL_VARS(0x78) + 0x57c), 0, 1, 1, color);
            }
        }
    }
    if (SL_VARS(0x78) != -1) {
        SL_INIT(0x160) = *(long*)((char*)m_vars + 4 * SL_VARS(0x78) + 0x4c);
    }
    return fk;
}

void RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Saloon_ActivateFK(long a) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 6; i++) {
        if (*(void**)((char*)m_vars + 4 * i + 0x4c)) {
            MDF_ControlApplySet_C((MDF*)OBJ_MDFGet_C(*(OBJ**)((char*)m_vars + 4 * i + 0x4c), 0x14, 0), a);
        }
    }
}

void RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Saloon_UpdateFK() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Saloon_ShowFKDisplay(long a) {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Saloon_FK_Functions_StaticInit() {}

long RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Saloon_FK_Functions_Init(SCR* scr) { return 0; }

void RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Saloon_Card_CheckAbilities() {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 4; i++) {
        if (((RS2_ShopManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e98)))->RS2_ShopManager_IsRewardOwned(i + 0x12, 0)) {
            OBJ_ControlRenderSet_C(*(OBJ**)((char*)m_vars + 4 * i + 0x3c), 1);
            switch (i) {
            case 0: {
                long c = COLOR_SetRGBA_C(*(long*)((char*)m_initVars + 0x5b0), *(long*)((char*)m_initVars + 0x5b4), *(long*)((char*)m_initVars + 0x5b8), 0xff);
                MATANIM_SUBTEX_SetInt_C(*(long*)((char*)m_initVars + 0x574), 0, 1, 1, c);
                break;
            }
            case 1: {
                long c = COLOR_SetRGBA_C(*(long*)((char*)m_initVars + 0x5b0), *(long*)((char*)m_initVars + 0x5b4), *(long*)((char*)m_initVars + 0x5b8), 0xff);
                MATANIM_SUBTEX_SetInt_C(*(long*)((char*)m_initVars + 0x578), 0, 1, 1, c);
                break;
            }
            case 2: {
                long c = COLOR_SetRGBA_C(*(long*)((char*)m_initVars + 0x5b0), *(long*)((char*)m_initVars + 0x5b4), *(long*)((char*)m_initVars + 0x5b8), 0xff);
                MATANIM_SUBTEX_SetInt_C(*(long*)((char*)m_initVars + 0x570), 0, 1, 1, c);
                break;
            }
            case 3: {
                long c = COLOR_SetRGBA_C(*(long*)((char*)m_initVars + 0x5b0), *(long*)((char*)m_initVars + 0x5b4), *(long*)((char*)m_initVars + 0x5b8), 0xff);
                MATANIM_SUBTEX_SetInt_C(*(long*)((char*)m_initVars + 0x56c), 0, 1, 1, c);
                break;
            }
            }
        } else if (((RS2_ShopManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e98)))->RS2_ShopManager_IsRewardUnlocked(i + 0x12, 0)) {
            OBJ_ControlRenderSet_C(*(OBJ**)((char*)m_vars + 4 * i + 0x3c), 1);
            long r3 = *(long*)((char*)m_initVars + 0x5e0);
            long r4 = *(long*)((char*)m_initVars + 0x5e4);
            long r5 = *(long*)((char*)m_initVars + 0x5e8);
            if (*(long*)((char*)m_initVars + 0x1a0) != 0 && *(long*)((char*)m_initVars + 0x20) == i + 0x12) {
                r3 = *(long*)((char*)m_initVars + 0x5b0);
                r4 = *(long*)((char*)m_initVars + 0x5b4);
                r5 = *(long*)((char*)m_initVars + 0x5b8);
            }
            switch (i) {
            case 0: {
                long c = COLOR_SetRGBA_C(r3, r4, r5, 0xff);
                MATANIM_SUBTEX_SetInt_C(*(long*)((char*)m_initVars + 0x574), 0, 1, 1, c);
                break;
            }
            case 1: {
                long c = COLOR_SetRGBA_C(r3, r4, r5, 0xff);
                MATANIM_SUBTEX_SetInt_C(*(long*)((char*)m_initVars + 0x578), 0, 1, 1, c);
                break;
            }
            case 2: {
                long c = COLOR_SetRGBA_C(r3, r4, r5, 0xff);
                MATANIM_SUBTEX_SetInt_C(*(long*)((char*)m_initVars + 0x570), 0, 1, 1, c);
                break;
            }
            case 3: {
                long c = COLOR_SetRGBA_C(r3, r4, r5, 0xff);
                MATANIM_SUBTEX_SetInt_C(*(long*)((char*)m_initVars + 0x56c), 0, 1, 1, c);
                break;
            }
            }
        } else {
            OBJ_ControlRenderSet_C(*(OBJ**)((char*)m_vars + 4 * i + 0x3c), 0);
        }
    }
}

void RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Saloon_Card_Activate(long a) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 4; i++) {
        if (*(void**)((char*)m_vars + 4 * i + 0x3c)) {
            MDF_ControlApplySet_C((MDF*)OBJ_MDFGet_C(*(OBJ**)((char*)m_vars + 4 * i + 0x3c), 0x14, 0), a);
        }
    }
}

long RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Saloon_GetCardIdByItem(long item) {
    SCR2CPP_Context ctx(m_scr);
    return item - 0x12;
}

void RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Saloon_ShowCardDisplay(long a) {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Saloon_UpdateCard() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Saloon_Hat_Functions_StaticInit() {}

long RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Saloon_Hat_Functions_Init(SCR* scr) { return 0; }

long RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Saloon_GetHealthPointed() {
    SCR2CPP_Context ctx(m_scr);
    long fk = SafePlaceManager_Saloon_GetHealthIdByItem(SL_INIT(0x2c));
    SL_VARS(0x90) = fk;
    long r30 = 0;
    long r29 = 0;
    long r28 = 0;
    if (SL_VARS(0x94) != SL_VARS(0x90)) {
        *(float*)((char*)m_initVars + 0x158) = 1.0f;
        long cur = SL_VARS(0x94);
        if (cur != -1) {
            if (SL_OWNEDX(0xf, cur)) {
                r30 = SL_INIT(0x5a4);
                r29 = SL_INIT(0x5a8);
                r28 = SL_INIT(0x5ac);
            } else if (SL_UNLOCKEDX(0xf, SL_VARS(0x94))) {
                r30 = SL_INIT(0x5d4);
                r29 = SL_INIT(0x5d8);
                r28 = SL_INIT(0x5dc);
            }
            if (SL_INIT(0x1a0) == 0) {
                long color = COLOR_SetRGBA_C(r30, r29, r28, 0xff);
                MATANIM_SUBTEX_SetInt_C(*(long*)((char*)m_initVars + 4 * SL_VARS(0x94) + 0x594), 0, 1, 1, color);
            }
        }
        SL_VARS(0x94) = SL_VARS(0x90);
        SL_INIT(0x604) = 1;
    } else {
        if (SL_VARS(0x94) != -1 && fk != -1) {
            float dt = TIME_GetDT_C();
            *(float*)((char*)m_initVars + 0x608) = *(float*)((char*)m_initVars + 0x608) + dt;
            if (*(float*)((char*)m_initVars + 0x608) > 0.5f) {
                SL_INIT(0x604) = (SL_INIT(0x604) == 0);
                *(float*)((char*)m_initVars + 0x608) = 0.0f;
            }
            float t = *(float*)((char*)m_initVars + 0x608) / 0.5f;
            if (SL_INIT(0x604) != 0) {
                if (SL_OWNEDX(0xf, SL_VARS(0x94))) {
                    r30 = SL_BLEND(0x5a4, 0x5bc);
                    r29 = SL_BLEND(0x5a8, 0x5c0);
                    r28 = SL_BLEND(0x5ac, 0x5c4);
                } else if (SL_UNLOCKEDX(0xf, SL_VARS(0x94))) {
                    r30 = SL_BLEND(0x5d4, 0x5ec);
                    r29 = SL_BLEND(0x5d8, 0x5f0);
                    r28 = SL_BLEND(0x5dc, 0x5f4);
                }
            } else {
                if (SL_OWNEDX(0xf, SL_VARS(0x94))) {
                    r30 = SL_BLEND(0x5bc, 0x5a4);
                    r29 = SL_BLEND(0x5c0, 0x5a8);
                    r28 = SL_BLEND(0x5c4, 0x5ac);
                } else if (SL_UNLOCKEDX(0xf, SL_VARS(0x94))) {
                    r30 = SL_BLEND(0x5ec, 0x5d4);
                    r29 = SL_BLEND(0x5f0, 0x5d8);
                    r28 = SL_BLEND(0x5f4, 0x5dc);
                }
            }
            if (SL_INIT(0x1a0) == 0) {
                long color = COLOR_SetRGBA_C(r30, r29, r28, 0xff);
                MATANIM_SUBTEX_SetInt_C(*(long*)((char*)m_initVars + 4 * SL_VARS(0x94) + 0x594), 0, 1, 1, color);
            }
        }
    }
    if (SL_VARS(0x94) != -1) {
        SL_INIT(0x160) = *(long*)((char*)m_vars + 4 * SL_VARS(0x94) + 0x64);
    }
    return fk;
}

long RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Saloon_GetAmorPointed() {
    SCR2CPP_Context ctx(m_scr);
    long fk = SafePlaceManager_Saloon_GetArmorIdByItem(SL_INIT(0x2c));
    SL_VARS(0x7c) = fk;
    long r30 = 0;
    long r29 = 0;
    long r28 = 0;
    if (SL_VARS(0x80) != SL_VARS(0x7c)) {
        *(float*)((char*)m_initVars + 0x158) = 1.0f;
        long cur = SL_VARS(0x80);
        if (cur != -1) {
            if (SL_OWNEDX(0x10, cur)) {
                r30 = SL_INIT(0x5a4);
                r29 = SL_INIT(0x5a8);
                r28 = SL_INIT(0x5ac);
            } else if (SL_UNLOCKEDX(0x10, SL_VARS(0x80))) {
                r30 = SL_INIT(0x5d4);
                r29 = SL_INIT(0x5d8);
                r28 = SL_INIT(0x5dc);
            }
            if (SL_INIT(0x1a0) == 0) {
                long color = COLOR_SetRGBA_C(r30, r29, r28, 0xff);
                MATANIM_SUBTEX_SetInt_C(*(long*)((char*)m_initVars + 4 * SL_VARS(0x80) + 0x55c), 0, 2, 1, color);
            }
        }
        SL_VARS(0x80) = SL_VARS(0x7c);
        SL_INIT(0x604) = 1;
    } else {
        if (SL_VARS(0x80) != -1 && fk != -1) {
            float dt = TIME_GetDT_C();
            *(float*)((char*)m_initVars + 0x608) = *(float*)((char*)m_initVars + 0x608) + dt;
            if (*(float*)((char*)m_initVars + 0x608) > 0.5f) {
                SL_INIT(0x604) = (SL_INIT(0x604) == 0);
                *(float*)((char*)m_initVars + 0x608) = 0.0f;
            }
            float t = *(float*)((char*)m_initVars + 0x608) / 0.5f;
            if (SL_INIT(0x604) != 0) {
                if (SL_OWNEDX(0x10, SL_VARS(0x80))) {
                    r30 = SL_BLEND(0x5a4, 0x5bc);
                    r29 = SL_BLEND(0x5a8, 0x5c0);
                    r28 = SL_BLEND(0x5ac, 0x5c4);
                } else if (SL_UNLOCKEDX(0x10, SL_VARS(0x80))) {
                    r30 = SL_BLEND(0x5d4, 0x5ec);
                    r29 = SL_BLEND(0x5d8, 0x5f0);
                    r28 = SL_BLEND(0x5dc, 0x5f4);
                }
            } else {
                if (SL_OWNEDX(0x10, SL_VARS(0x80))) {
                    r30 = SL_BLEND(0x5bc, 0x5a4);
                    r29 = SL_BLEND(0x5c0, 0x5a8);
                    r28 = SL_BLEND(0x5c4, 0x5ac);
                } else if (SL_UNLOCKEDX(0x10, SL_VARS(0x80))) {
                    r30 = SL_BLEND(0x5ec, 0x5d4);
                    r29 = SL_BLEND(0x5f0, 0x5d8);
                    r28 = SL_BLEND(0x5f4, 0x5dc);
                }
            }
            if (SL_INIT(0x1a0) == 0) {
                long color = COLOR_SetRGBA_C(r30, r29, r28, 0xff);
                MATANIM_SUBTEX_SetInt_C(*(long*)((char*)m_initVars + 4 * SL_VARS(0x80) + 0x55c), 0, 2, 1, color);
            }
        }
    }
    if (SL_VARS(0x80) != -1) {
        SL_INIT(0x160) = *(long*)((char*)m_vars + 0x18);
    }
    return fk;
}

long RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Saloon_GetCardPointed() {
    SCR2CPP_Context ctx(m_scr);
    long fk = SafePlaceManager_Saloon_GetCardIdByItem(SL_INIT(0x24));
    SL_VARS(0x84) = fk;
    long r30 = 0;
    long r29 = 0;
    long r28 = 0;
    if (SL_VARS(0x88) != SL_VARS(0x84)) {
        *(float*)((char*)m_initVars + 0x158) = 1.0f;
        long cur = SL_VARS(0x88);
        if (cur != -1) {
            if (CARD_OWN(cur + 0x12)) {
                r30 = SL_INIT(0x5b0);
                r29 = SL_INIT(0x5b4);
                r28 = SL_INIT(0x5b8);
            } else if (CARD_UNL(SL_VARS(0x88) + 0x12)) {
                r30 = SL_INIT(0x5e0);
                r29 = SL_INIT(0x5e4);
                r28 = SL_INIT(0x5e8);
            }
            if (SL_INIT(0x1a0) == 0) {
                switch (SL_VARS(0x88)) {
                case 0: {
                    long c = COLOR_SetRGBA_C(r30, r29, r28, 0xff);
                    MATANIM_SUBTEX_SetInt_C(SL_INIT(0x574), 0, 1, 1, c);
                    break;
                }
                case 1: {
                    long c = COLOR_SetRGBA_C(r30, r29, r28, 0xff);
                    MATANIM_SUBTEX_SetInt_C(SL_INIT(0x578), 0, 1, 1, c);
                    break;
                }
                case 2: {
                    long c = COLOR_SetRGBA_C(r30, r29, r28, 0xff);
                    MATANIM_SUBTEX_SetInt_C(SL_INIT(0x570), 0, 1, 1, c);
                    break;
                }
                case 3: {
                    long c = COLOR_SetRGBA_C(r30, r29, r28, 0xff);
                    MATANIM_SUBTEX_SetInt_C(SL_INIT(0x56c), 0, 1, 1, c);
                    break;
                }
                }
            }
        }
        SL_VARS(0x88) = SL_VARS(0x84);
        SL_INIT(0x604) = 1;
    } else {
        if (SL_VARS(0x88) != -1 && fk != -1) {
            float dt = TIME_GetDT_C();
            *(float*)((char*)m_initVars + 0x608) = *(float*)((char*)m_initVars + 0x608) + dt;
            if (*(float*)((char*)m_initVars + 0x608) > 0.5f) {
                SL_INIT(0x604) = (SL_INIT(0x604) == 0);
                *(float*)((char*)m_initVars + 0x608) = 0.0f;
            }
            float t = *(float*)((char*)m_initVars + 0x608) / 0.5f;
            if (SL_INIT(0x604) != 0) {
                if (CARD_OWN(SL_VARS(0x88) + 0x12)) {
                    r30 = SL_BLEND(0x5b0, 0x5c8);
                    r29 = SL_BLEND(0x5b4, 0x5cc);
                    r28 = SL_BLEND(0x5b8, 0x5d0);
                } else if (CARD_UNL(SL_VARS(0x88) + 0x12)) {
                    r30 = SL_BLEND(0x5e0, 0x5f8);
                    r29 = SL_BLEND(0x5e4, 0x5fc);
                    r28 = SL_BLEND(0x5e8, 0x600);
                }
            } else {
                if (CARD_OWN(SL_VARS(0x88) + 0x12)) {
                    r30 = SL_BLEND(0x5c8, 0x5b0);
                    r29 = SL_BLEND(0x5cc, 0x5b4);
                    r28 = SL_BLEND(0x5d0, 0x5b8);
                } else if (CARD_UNL(SL_VARS(0x88) + 0x12)) {
                    r30 = SL_BLEND(0x5f8, 0x5e0);
                    r29 = SL_BLEND(0x5fc, 0x5e4);
                    r28 = SL_BLEND(0x600, 0x5e8);
                }
            }
            if (SL_INIT(0x1a0) == 0) {
                switch (SL_VARS(0x88)) {
                case 0: {
                    long c = COLOR_SetRGBA_C(r30, r29, r28, 0xff);
                    MATANIM_SUBTEX_SetInt_C(SL_INIT(0x574), 0, 1, 1, c);
                    break;
                }
                case 1: {
                    long c = COLOR_SetRGBA_C(r30, r29, r28, 0xff);
                    MATANIM_SUBTEX_SetInt_C(SL_INIT(0x578), 0, 1, 1, c);
                    break;
                }
                case 2: {
                    long c = COLOR_SetRGBA_C(r30, r29, r28, 0xff);
                    MATANIM_SUBTEX_SetInt_C(SL_INIT(0x570), 0, 1, 1, c);
                    break;
                }
                case 3: {
                    long c = COLOR_SetRGBA_C(r30, r29, r28, 0xff);
                    MATANIM_SUBTEX_SetInt_C(SL_INIT(0x56c), 0, 1, 1, c);
                    break;
                }
                }
            }
        }
    }
    if (SL_VARS(0x88) > -1) {
        SL_INIT(0x160) = *(long*)((char*)m_vars + 4 * SL_VARS(0x88) + 0x3c);
    }
    return fk;
}

void RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Saloon_Armor_CheckAbilities() {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 4; i++) {
        if (SL_OWNEDX(0x10, i)) {
            long c = COLOR_SetRGBA_C(*(long*)((char*)m_initVars + 0x5a4), *(long*)((char*)m_initVars + 0x5a8), *(long*)((char*)m_initVars + 0x5ac), 0xff);
            MATANIM_SUBTEX_SetInt_C(*(long*)((char*)m_initVars + 4 * i + 0x55c), 0, 2, 1, c);
        } else if (SL_UNLOCKEDX(0x10, i)) {
            long c = COLOR_SetRGBA_C(*(long*)((char*)m_initVars + 0x5d4), *(long*)((char*)m_initVars + 0x5d8), *(long*)((char*)m_initVars + 0x5dc), 0xff);
            MATANIM_SUBTEX_SetInt_C(*(long*)((char*)m_initVars + 4 * i + 0x55c), 0, 2, 1, c);
        } else {
            long c = COLOR_SetRGBA_C(*(long*)((char*)m_initVars + 0x5d4), *(long*)((char*)m_initVars + 0x5d8), *(long*)((char*)m_initVars + 0x5dc), 0);
            MATANIM_SUBTEX_SetInt_C(*(long*)((char*)m_initVars + 4 * i + 0x55c), 0, 2, 1, c);
        }
    }
}

long RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Saloon_GetArmorIdByItem(long item) {
    SCR2CPP_Context ctx(m_scr);
    return item;
}

void RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Saloon_UpdateArmor() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Saloon_Coat_Functions_StaticInit() {}

long RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Saloon_Coat_Functions_Init(SCR* scr) { return 0; }

void RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Saloon_Health_CheckAbilities() {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 4; i++) {
        if (SL_OWNEDX(0xf, i)) {
            OBJ_ControlRenderSet_C(*(OBJ**)((char*)m_vars + 4 * i + 0x64), 1);
            long c = COLOR_SetRGBA_C(*(long*)((char*)m_initVars + 0x5a4), *(long*)((char*)m_initVars + 0x5a8), *(long*)((char*)m_initVars + 0x5ac), 0xff);
            MATANIM_SUBTEX_SetInt_C(*(long*)((char*)m_initVars + 4 * i + 0x594), 0, 1, 1, c);
        } else if (SL_UNLOCKEDX(0xf, i) > 0) {
            OBJ_ControlRenderSet_C(*(OBJ**)((char*)m_vars + 4 * i + 0x64), 1);
            if (*(long*)((char*)m_initVars + 0x1a0) != 0 && *(long*)((char*)m_initVars + 0x28) == i) {
                long c = COLOR_SetRGBA_C(*(long*)((char*)m_initVars + 0x5a4), *(long*)((char*)m_initVars + 0x5a8), *(long*)((char*)m_initVars + 0x5ac), 0xff);
                MATANIM_SUBTEX_SetInt_C(*(long*)((char*)m_initVars + 4 * i + 0x57c), 0, 1, 1, c);
            } else {
                long c = COLOR_SetRGBA_C(*(long*)((char*)m_initVars + 0x5d4), *(long*)((char*)m_initVars + 0x5d8), *(long*)((char*)m_initVars + 0x5dc), 0xff);
                MATANIM_SUBTEX_SetInt_C(*(long*)((char*)m_initVars + 4 * i + 0x594), 0, 1, 1, c);
            }
        } else {
            OBJ_ControlRenderSet_C(*(OBJ**)((char*)m_vars + 4 * i + 0x64), 0);
        }
    }
}

long RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Saloon_GetHealthIdByItem(long item) {
    SCR2CPP_Context ctx(m_scr);
    return item;
}

void RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Saloon_ShowHealthDisplay(long a) {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Saloon_UpdateHealth() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Saloon_Health_Functions_StaticInit() {}

long RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Saloon_Health_Functions_Init(SCR* scr) { return 0; }

long RS2_SafePlaceManager_Saloon_libs::RS2_SafePlace_Shop_MagmaCallBack(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    RS2_SafePlace_Shop_libs::RS2_SafePlace_Shop_MagmaCallBack(stk);
    if (*(long*)((char*)&stk + 4) == 2) {
        if ((unsigned long)(*(unsigned long*)((char*)&stk + 8) + 0x47ac0000UL) == 0xfde6UL) {
            if (*(long*)((char*)m_initVars + 0x38) >= 1) {
                long v = MTH_IntMax_C(*(long*)((char*)m_initVars + 0x2c), 0);
                if (SL_OWNEDX2(*(long*)((char*)m_initVars + 0x24), v)) {
                    *(long*)&stk = 1;
                } else {
                    *(long*)&stk = -1;
                }
            } else {
                long v = MTH_IntMax_C(*(long*)((char*)m_initVars + 0x28), 0);
                if (SL_OWNEDX2(*(long*)((char*)m_initVars + 0x20), v)) {
                    *(long*)&stk = 1;
                } else {
                    *(long*)&stk = -1;
                }
            }
        }
    }
    return 1;
}
