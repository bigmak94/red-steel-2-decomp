#include "ai2cpp/interfaces.h"

struct ViD_tt_Stock_;
struct SCR_tt_Signal_;

class RS2_SafePlace_Shop_libs : public SCR2CPP_BaseModel, public virtual Ingredient_LIB {
public:
    void* m_vars;            // 0xC
    void* m_initVars;        // 0x10
    void* m_staticVars;      // 0x14
    void* m_initFuncs;       // 0x18  (RS2_SafePlace_Shop_Functions_Init result)
    void* m_initIngrIface;   // 0x1C  (Ingredient_Interface_Init result)
    void* m_initPublic;      // 0x20  (Public_Init result)
    void* m_initIface;       // 0x24  (Interface_Functions_Init result)
    void* m_initCallbacks;   // 0x28  (Callbacks_Init result)
    // own part ends at 0x2C (virtual Root starts there in a standalone object)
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
    // non-virtual members
    long RS2_SafePlace_Shop_Callbacks_Init(SCR*);
    static void RS2_SafePlace_Shop_Callbacks_StaticInit();
    long RS2_SafePlace_Shop_Public_Init(SCR*);
    static void RS2_SafePlace_Shop_Public_StaticInit();
    long SafePlaceManager_Shop_Activate(ViD_tt_Stock_&);
    void SafePlaceManager_Shop_CheckPlayerPresence();
    long SafePlaceManager_Shop_GetSoundBank();
    long SafePlaceManager_Shop_GetUpgradeType(long);
    long SafePlaceManager_Shop_IsPlayerLookingAtMe();
    long SafePlace_Shop_Functions_Init(SCR*);
    static void SafePlace_Shop_Functions_StaticInit();
    long SafePlace_Shop_Ingredient_Interface_Init(SCR*);
    static void SafePlace_Shop_Ingredient_Interface_StaticInit();
    long SafePlace_Shop_Interface_Functions_Init(SCR*);
    static void SafePlace_Shop_Interface_Functions_StaticInit();
    long Shop_MoneyFormat(long);
    static long TRIGGER_SafePlaceManager_Shop_Activate(void*, ViD_tt_Stock_&);
};

// ---- RS2_SafePlace_Shop_Public_Init (li r3,0 ; blr) ----
#pragma dont_inline on
long RS2_SafePlace_Shop_libs::RS2_SafePlace_Shop_Public_Init(SCR*) { return 0; }
#pragma dont_inline off

// ---- SafePlaceManager_Shop_GetUpgradeType (switch, every path pops before its li) ----
long RS2_SafePlace_Shop_libs::SafePlaceManager_Shop_GetUpgradeType(long t) {
    SCR2CPP_Context ctx(m_scr);
    switch (t) {
    case 1: { long r = 0; return r; }
    case 2: { long r = 0; return r; }
    case 3: { long r = 1; return r; }
    case 4: { long r = 1; return r; }
    case 5: { long r = 2; return r; }
    case 6: { long r = 2; return r; }
    case 7: { long r = 3; return r; }
    default: { long r = -1; return r; }
    }
}

// ---- SafePlaceManager_Shop_GetUpgradeFromSlot ----
long RS2_SafePlace_Shop_libs::SafePlaceManager_Shop_GetUpgradeFromSlot(long s) {
    SCR2CPP_Context ctx(m_scr);
    switch (s) {
    case 1: { long r = 1; return r; }
    case 4: { long r = 2; return r; }
    case 2: { long r = 3; return r; }
    case 5: { long r = 4; return r; }
    case 3: { long r = 5; return r; }
    case 6: { long r = 6; return r; }
    case 7: { long r = 7; return r; }
    default: {
        if (s > 7) { long r = s; return r; }
        { long r = 0; return r; }
    }
    }
}

// ---- SafePlaceManager_Shop_GetSlotFromUpgrade ----
long RS2_SafePlace_Shop_libs::SafePlaceManager_Shop_GetSlotFromUpgrade(long u) {
    SCR2CPP_Context ctx(m_scr);
    switch (u) {
    case 1: { long r = 1; return r; }
    case 2: { long r = 4; return r; }
    case 3: { long r = 2; return r; }
    case 4: { long r = 5; return r; }
    case 5: { long r = 3; return r; }
    case 6: { long r = 6; return r; }
    case 7: { long r = 7; return r; }
    default: { long r = -1; return r; }
    }
}

// ---- SafePlaceManager_Shop_GetUpgradeIcones ----
long RS2_SafePlace_Shop_libs::SafePlaceManager_Shop_GetUpgradeIcones(long a) {
    SCR2CPP_Context ctx(m_scr);
    return a;
}

// ---- SafePlaceManager_Shop_GetItemFromSlot ----
long RS2_SafePlace_Shop_libs::SafePlaceManager_Shop_GetItemFromSlot(long a) {
    SCR2CPP_Context ctx(m_scr);
    return a;
}

// ---- SafePlaceManager_SlotType ----
long RS2_SafePlace_Shop_libs::SafePlaceManager_SlotType(long) {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

// ---- SafePlaceManager_Shop_GetSlotFromItem ----
long RS2_SafePlace_Shop_libs::SafePlaceManager_Shop_GetSlotFromItem(long a) {
    SCR2CPP_Context ctx(m_scr);
    return a;
}

// ---- SafePlaceManager_Shop_GetShopHolderFromSlot ----
long RS2_SafePlace_Shop_libs::SafePlaceManager_Shop_GetShopHolderFromSlot(long a) {
    SCR2CPP_Context ctx(m_scr);
    return a;
}

// ---- tiny statics/inits: wrapped so they stay out-of-line (called from later functions) ----
#pragma dont_inline on
void RS2_SafePlace_Shop_libs::SafePlace_Shop_Interface_Functions_StaticInit() {}
long RS2_SafePlace_Shop_libs::SafePlace_Shop_Interface_Functions_Init(SCR*) { return 0; }
#pragma dont_inline off

// ---- externs used by MagmaCallBack (declared locally; defined in other units) ----
class RS2_ShopManager_libs {
public:
    long RS2_ShopManager_IsRewardOwned(long, long);
    long RS2_ShopManager_IsRewardAccessible(long, long);
    long RS2_ShopManager_CheckMoneyForBuyingItem(long, long);
    long RS2_ShopManager_IsRewardUnlocked(long, long);
    void RS2_ShopManager_SetExitNeeded(long);
    long RS2_ShopManager_GetItemPriceNameToInt(long, long);
    long RS2_ShopManager_GetRewardNameToInt(long, long);
    long RS2_ShopManager_GetRewardDescToInt(long, long);
};
class RS2_Pawn_Player_libs {
public:
    long PawnPlr_GetMoney();
};
char* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
long MTH_IntMax_C(long, long);
unsigned short* SCR_string2wstring_C(char*);
long SCR_wstring2int_C(unsigned short*);
long SCR_ObjMe_C();
OBJ* OBJ_MDFGet_C(OBJ*, long, long);
struct SNK;
void SND_Play_C(SNK*, long, OBJ*, long);

// ---- RS2_SafePlace_Shop_MagmaCallBack ----
#define SW(o) (*(long*)((char*)&stk + (o)))
#define SF(o) (*(float*)((char*)&stk + (o)))
#define IVW(o) (*(long*)((char*)m_initVars + (o)))
#define IVL(o) (*(long*)(iv + (o)))
#define SHOPMGR() ((RS2_ShopManager_libs*)SCR_go_GetNativeObject(*(SCR**)(SCR_go_GetUniverseInit() + 0x13e98)))
#define PAWNMGR() ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)(SCR_go_GetUniverseInit() + 0x13e6c)))
#define STR_ONE() SCR_wstring2int_C(SCR_string2wstring_C(" "))
// NONMATCHING: 99.6% register allocation of the iv/r28 locals in the case-5 string-table branches (r28/r29 swapped, savegpr_28 vs _29)
long RS2_SafePlace_Shop_libs::RS2_SafePlace_Shop_MagmaCallBack(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    switch (SW(0x4)) {
    case 2:
        if (IVW(0x20) == 0) IVW(0x20) = IVW(0x24);
        if (SW(0x8) == 0xb854fde6) {
            if (IVW(0x38) == 1) {
                long a = MTH_IntMax_C(IVW(0x28), 0);
                long owned = SHOPMGR()->RS2_ShopManager_IsRewardOwned(IVW(0x24), a);
                if (owned != 0) { SW(0) = 1; goto END; }
                SW(0) = -1;
                goto END;
            } else {
                long a = MTH_IntMax_C(IVW(0x28), 0);
                long owned = SHOPMGR()->RS2_ShopManager_IsRewardOwned(IVW(0x20), a);
                if (owned != 0) { SW(0) = 1; goto END; }
                SW(0) = -1;
                goto END;
            }
        }
        if (SW(0x8) == 0xdd8913cf) {
            if (IVW(0x38) > 1) {
                long a = MTH_IntMax_C(IVW(0x28), 0);
                long acc = SHOPMGR()->RS2_ShopManager_IsRewardAccessible(IVW(0x20), a);
                if (acc == 0) { SW(0) = 1; goto END; }
                SW(0) = -1;
            } else {
                SW(0) = -1;
            }
            goto END;
        }
        if (SW(0x8) == 0x80b33e6a) { SW(0) = -1; goto END; }
        if (SW(0x8) == 0x7cdbdc86) {
            long a = MTH_IntMax_C(IVW(0x28), 0);
            long m = SHOPMGR()->RS2_ShopManager_CheckMoneyForBuyingItem(IVW(0x20), a);
            if (m == 0) { SW(0) = 1; goto END; }
            SW(0) = -1;
            goto END;
        }
        if (SW(0x8) == 0xb567f0c4) { SW(0) = -1; goto END; }
        break;
    case 6:
        if (SW(0x8) == 0xbf47bba7) {
            if (SW(0xc) == 0) {
                long a;
                long b;
                if (IVW(0x38) < 2) { a = IVW(0x24); b = 0; }
                else { a = IVW(0x20); b = IVW(0x2c); }
                long u = SHOPMGR()->RS2_ShopManager_IsRewardUnlocked(a, b);
                if (u == 0) { SW(0) = 0; goto END; }
                long o = SHOPMGR()->RS2_ShopManager_IsRewardOwned(a, b);
                if (o != 0) { SW(0) = 5; goto END; }
                long c = SHOPMGR()->RS2_ShopManager_IsRewardAccessible(a, b);
                if (c == 0) { SW(0) = 1; goto END; }
                long m = SHOPMGR()->RS2_ShopManager_CheckMoneyForBuyingItem(a, b);
                if (m != 0) SW(0) = 3; else SW(0) = 4;
                goto END;
            } else {
                long a = SafePlaceManager_Shop_GetUpgradeFromSlot(SW(0xc));
                long u = SHOPMGR()->RS2_ShopManager_IsRewardUnlocked(IVW(0x20), a);
                if (u == 0) { SW(0) = 0; goto END; }
                a = SafePlaceManager_Shop_GetUpgradeFromSlot(SW(0xc));
                long o = SHOPMGR()->RS2_ShopManager_IsRewardOwned(IVW(0x20), a);
                if (o != 0) { SW(0) = 5; goto END; }
                a = SafePlaceManager_Shop_GetUpgradeFromSlot(SW(0xc));
                long c = SHOPMGR()->RS2_ShopManager_IsRewardAccessible(IVW(0x20), a);
                if (c == 0) { SW(0) = 1; goto END; }
                a = SafePlaceManager_Shop_GetUpgradeFromSlot(SW(0xc));
                long m = SHOPMGR()->RS2_ShopManager_CheckMoneyForBuyingItem(IVW(0x20), a);
                if (m > 0) SW(0) = 3; else SW(0) = 4;
                goto END;
            }
        }
        if (SW(0x8) == 0xc1ed2239) {
            if (IVW(0x38) > 1) {
                SW(0) = SafePlaceManager_Shop_GetUpgradeIcones(RS2_SafePlace_Shop_libs::SafePlaceManager_Shop_GetUpgradeType(SafePlaceManager_Shop_GetUpgradeFromSlot(SW(0xc))));
            }
            if (IVW(0x38) > 2) {
                SW(0) = SafePlaceManager_Shop_GetUpgradeIcones(RS2_SafePlace_Shop_libs::SafePlaceManager_Shop_GetUpgradeType(MTH_IntMax_C(IVW(0x28), 0)));
            }
            goto END;
        }
        break;
    case 4:
        if (SW(0x8) == 0x5019f70b) {
            if (IVW(0x38) == 0) {
                IVW(0x1c) = SafePlaceManager_Shop_GetShopHolderFromSlot(SW(0xc));
                IVW(0x34) = IVW(0x1c);
            } else if (IVW(0x38) == 1) {
                IVW(0x20) = SafePlaceManager_Shop_GetItemFromSlot(SW(0xc));
                IVW(0x24) = IVW(0x20);
                IVW(0x30) = SW(0xc) - 1;
            } else if (IVW(0x38) > 1) {
                IVW(0x28) = SafePlaceManager_Shop_GetUpgradeFromSlot(SW(0xc));
            }
            RS2_SafePlace_Shop_CheckAbilitiesForce(1);
            SafePlaceManager_Shop_ChangeRenderList(1);
            goto END;
        }
        if (SW(0x8) == 0x8855142d) {
            if (IVW(0x38) == 0) {
                IVW(0x24) = SafePlaceManager_Shop_GetItemFromSlot(SW(0xc));
                IVW(0x30) = SW(0xc) - 1;
            }
            if (IVW(0x38) == 1) {
                IVW(0x24) = SafePlaceManager_Shop_GetItemFromSlot(SW(0xc));
                IVW(0x30) = SW(0xc) - 1;
                goto END;
            }
            if (IVW(0x38) > 1) {
                IVW(0x2c) = SafePlaceManager_Shop_GetUpgradeFromSlot(SW(0xc));
            }
            goto END;
        }
        if (SW(0x8) == 0x4e97ca37) {
            IVW(0x3c) = 0;
            IVW(0x3c) = SafePlaceManager_Shop_RewardBuy(IVW(0x20), MTH_IntMax_C(IVW(0x28), 0));
            if (IVW(0x28) > 0) RS2_SafePlace_Shop_UpdateObject(IVW(0x28), IVW(0x20));
            RS2_SafePlace_Shop_CheckAbilitiesForce(0);
            SW(0) = -1;
            goto END;
        }
        if (SW(0x8) == 0xa2c8afc7) {
            if (IVW(0x50) == 0) {
                if (SF(0x18) < 1.0f) IVW(0x48) = 0; else IVW(0x48) = 1;
                if (0.0f == SF(0x18) && SW(0xc) == 0) {
                    if (IVW(0x38) == 0) SHOPMGR()->RS2_ShopManager_SetExitNeeded(1);
                    goto END;
                } else if (1.0f == SF(0x18) && SW(0xc) == 0) {
                    IVW(0x38) = 0;
                    IVW(0x34) = 0;
                    IVW(0x20) = 0;
                    IVW(0x24) = -1;
                    IVW(0x28) = -1;
                    IVW(0x2c) = -1;
                    SafePlaceManager_SetSnapToPage();
                    SafePlaceManager_Shop_ChangeRenderList(0);
                    goto END;
                } else if (1.0f == SF(0x18) && SW(0xc) == 1) {
                    IVW(0x38) = 1;
                    IVW(0x34) = IVW(0x1c);
                    IVW(0x28) = -1;
                    IVW(0x2c) = -1;
                    SafePlaceManager_SetSnapToPage();
                    SafePlaceManager_Shop_ManageHiddenMove();
                    IVW(0x1a0) = 0;
                    SafePlaceManager_Shop_ChangeRenderList(0);
                    goto END;
                } else if (1.0f == SF(0x18) && SW(0xc) == 2) {
                    if (IVW(0x38) == 1) SafePlaceManager_Init3DParameters();
                    if (IVW(0x38) == 0) {
                        IVW(0x34) = IVW(0x1c);
                        SafePlaceManager_SetSnapToPage();
                    }
                    IVW(0x38) = 2;
                    if (SafePlaceManager_Shop_GetShopPhase() == 1) {
                        IVW(0x44) = 1;
                        IVW(0x88) = 0;
                    }
                    goto END;
                } else if (1.0f == SF(0x18) && SW(0xc) == 3) {
                    IVW(0x38) = 3;
                    if (SafePlaceManager_Shop_GetShopPhase() == 1) {
                        if (IVW(0x44) == 0) SafePlaceManager_Init3DParameters();
                        IVW(0x44) = 1;
                        IVW(0x88) = 0;
                    }
                    goto END;
                }
            }
            goto END;
        }
        if (SW(0x8) == 0xb3cede9e) {
            IVW(0x50) = (IVW(0x50) == 0);
            goto END;
        }
        if (SW(0x8) == 0x13b9c89d) {
            if (IVW(0x38) < 2) IVW(0x24) = -1;
            else IVW(0x2c) = -1;
            IVW(0x30) = -1;
            goto END;
        }
        break;
    case 5:
        if (SW(0x8) == 0x9a332484) {
            SW(0) = RS2_SafePlace_Shop_libs::Shop_MoneyFormat(PAWNMGR()->PawnPlr_GetMoney());
            return 0;
        }
        if (SW(0x8) == 0xec5c2100) {
            if (SW(0xc) == 0) {
                char* iv = (char*)m_initVars;
                if (IVL(0x38) == 3) {
                    long r28 = IVL(0x28);
                    if (r28 == -1) r28 = 0;
                    if (SHOPMGR()->RS2_ShopManager_IsRewardOwned(IVL(0x20), r28)) SW(0) = STR_ONE();
                    else SW(0) = SHOPMGR()->RS2_ShopManager_GetItemPriceNameToInt(IVW(0x20), r28);
                } else if (IVL(0x38) == 2) {
                    if (SHOPMGR()->RS2_ShopManager_IsRewardOwned(IVL(0x20), IVL(0x2c))) SW(0) = STR_ONE();
                    else SW(0) = SHOPMGR()->RS2_ShopManager_GetItemPriceNameToInt(IVL(0x20), IVL(0x2c));
                } else if (IVL(0x38) == 1) {
                    if (SHOPMGR()->RS2_ShopManager_IsRewardOwned(IVL(0x24), 0)) SW(0) = STR_ONE();
                    else SW(0) = SHOPMGR()->RS2_ShopManager_GetItemPriceNameToInt(IVW(0x24), 0);
                } else {
                    if (SHOPMGR()->RS2_ShopManager_IsRewardOwned(IVL(0x24), IVL(0x2c))) SW(0) = STR_ONE();
                    else {
                        long a = MTH_IntMax_C(IVW(0x2c), 0);
                        SW(0) = SHOPMGR()->RS2_ShopManager_GetItemPriceNameToInt(IVW(0x24), a);
                    }
                }
            } else {
                long a = SafePlaceManager_Shop_GetUpgradeFromSlot(SW(0xc));
                if (SHOPMGR()->RS2_ShopManager_IsRewardOwned(IVW(0x24), a)) SW(0) = STR_ONE();
                else {
                    a = SafePlaceManager_Shop_GetUpgradeFromSlot(SW(0xc));
                    SW(0) = SHOPMGR()->RS2_ShopManager_GetItemPriceNameToInt(IVW(0x20), a);
                }
            }
            goto END;
        }
        if (SW(0x8) == 0x13100b16) {
            if (SW(0xc) == 0) {
                char* iv = (char*)m_initVars;
                if (IVL(0x38) == 3) {
                    long r28 = IVL(0x28);
                    if (r28 == -1) r28 = 0;
                    SW(0) = SHOPMGR()->RS2_ShopManager_GetRewardNameToInt(IVL(0x20), r28);
                } else if (IVL(0x38) == 2) {
                    SW(0) = SHOPMGR()->RS2_ShopManager_GetRewardNameToInt(IVL(0x20), IVL(0x2c));
                } else if (IVL(0x38) == 1) {
                    SW(0) = SHOPMGR()->RS2_ShopManager_GetRewardNameToInt(IVL(0x24), 0);
                } else {
                    long a = MTH_IntMax_C(IVL(0x28), 0);
                    SW(0) = SHOPMGR()->RS2_ShopManager_GetRewardNameToInt(IVW(0x24), a);
                }
            } else {
                long a = SafePlaceManager_Shop_GetUpgradeFromSlot(SW(0xc));
                SW(0) = SHOPMGR()->RS2_ShopManager_GetRewardNameToInt(IVW(0x20), a);
            }
            goto END;
        }
        if (SW(0x8) == 0xe16ffc36) {
            if (SW(0xc) == 0) {
                char* iv = (char*)m_initVars;
                if (IVL(0x38) == 3) {
                    long r28 = IVL(0x28);
                    if (r28 == -1) r28 = 0;
                    SW(0) = SHOPMGR()->RS2_ShopManager_GetRewardDescToInt(IVL(0x20), r28);
                } else if (IVL(0x38) == 2) {
                    SW(0) = SHOPMGR()->RS2_ShopManager_GetRewardNameToInt(IVL(0x20), IVL(0x2c));
                } else if (IVL(0x38) == 1) {
                    SW(0) = SHOPMGR()->RS2_ShopManager_GetRewardDescToInt(IVL(0x24), 0);
                } else {
                    SW(0) = SHOPMGR()->RS2_ShopManager_GetRewardDescToInt(IVL(0x24), IVL(0x2c));
                }
            } else {
                long a = SafePlaceManager_Shop_GetUpgradeFromSlot(SW(0xc));
                SW(0) = SHOPMGR()->RS2_ShopManager_GetRewardDescToInt(IVW(0x20), a);
            }
            goto END;
        }
        break;
    case 7:
        if (SW(0x8) == 0x09f6d93f) {
            if (IVW(0x38) == 1) {
                SafePlaceManager_SlotType(SW(0xc));
                long item = SafePlaceManager_Shop_GetItemFromSlot(SW(0xc));
                long u = SHOPMGR()->RS2_ShopManager_IsRewardUnlocked(item, 0);
                if (u > 0) { SW(0) = 1; goto END; }
                SW(0) = -1;
            } else if (IVW(0x38) > 1) {
                long a = SafePlaceManager_Shop_GetUpgradeFromSlot(SW(0xc));
                long u = SHOPMGR()->RS2_ShopManager_IsRewardUnlocked(IVW(0x20), a);
                if (u > 0) { SW(0) = 1; goto END; }
                SW(0) = -1;
            }
            goto END;
        }
        break;
    case 8:
        if (SW(0x8) == 0xc0689e34 || SW(0x8) == 0x5961cf8e || SW(0x8) == 0xb0026abb) {
            IVW(0x5c) = (long)OBJ_MDFGet_C(m_obj, 0x16, 0);
            SND_Play_C((SNK*)IVW(0x5c), SW(0xc), (OBJ*)SCR_ObjMe_C(), 0);
            SW(0) = 1;
        }
        break;
    default:
        break;
    }
END:
    return 1;
}

// ---- SafePlaceManager_Shop_Activate / TRIGGER ----
long RS2_SafePlace_Shop_libs::SafePlaceManager_Shop_Activate(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 0x68) = *(long*)&stk;
    return 0;
}

long RS2_SafePlace_Shop_libs::TRIGGER_SafePlaceManager_Shop_Activate(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_SafePlace_Shop_libs*)self)->SafePlaceManager_Shop_Activate(stk);
}

#pragma dont_inline on
void RS2_SafePlace_Shop_libs::RS2_SafePlace_Shop_Callbacks_StaticInit() {}
long RS2_SafePlace_Shop_libs::RS2_SafePlace_Shop_Callbacks_Init(SCR*) { return 0; }
#pragma dont_inline off

// ---- constructor / destructor / statics / Init ----
RS2_SafePlace_Shop_libs::RS2_SafePlace_Shop_libs(SCR* scr) {
    Ingredient_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

RS2_SafePlace_Shop_libs::~RS2_SafePlace_Shop_libs() {}

void RS2_SafePlace_Shop_libs::StaticInit() {
    SafePlace_Shop_Functions_StaticInit();
    SafePlace_Shop_Ingredient_Interface_StaticInit();
    RS2_SafePlace_Shop_Public_StaticInit();
    SafePlace_Shop_Interface_Functions_StaticInit();
    RS2_SafePlace_Shop_Callbacks_StaticInit();
}

void RS2_SafePlace_Shop_libs::Init(SCR* scr) {
    m_initFuncs = (void*)SafePlace_Shop_Functions_Init(scr);
    m_initIngrIface = (void*)SafePlace_Shop_Ingredient_Interface_Init(scr);
    m_initPublic = (void*)RS2_SafePlace_Shop_Public_Init(scr);
    m_initIface = (void*)SafePlace_Shop_Interface_Functions_Init(scr);
    m_initCallbacks = (void*)RS2_SafePlace_Shop_Callbacks_Init(scr);
}
