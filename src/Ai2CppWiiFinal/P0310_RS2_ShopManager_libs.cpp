#include "ai2cpp/interfaces.h"
#include "ai2cpp/vector_ops.h"

// Statics of the three original units this file spans: AC0/AC4 (RS2_ShopManager_Functions), AC8 (Setup). AC4 is an
// `object` constructed by the first unit's static initializer (fn_1_1D0330). AC8 is constructed by the Setup unit's
// own initializer (fn_1_1D1EA8), which needs this file split at RS2_ShopManager_Public_StaticInit to be emitted.
static unsigned long lbl_1_bss_AC0;
object lbl_1_bss_AC4;
#define lbl_1_bss_AC4 (*(unsigned long*)&lbl_1_bss_AC4)
static unsigned long lbl_1_bss_AC8;
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);
void* SCR_go_GetUniverseInit();
class RS2_Pawn_Player_libs {
public:
    long PawnPlr_GetMoney();
    void PawnPlr_SetMoney(long);
    void PawnPlr_HiddenMoveUnlock(long, long);
    void PawnPlr_AddGunUpgrade(long, long);
    void PawnPlr_GunsActivate(long, long, long, long);
    void PawnPlr_GiveAmmo(long, long);
    SCR* PawnPlr_GetMagnumModifier();
    SCR* PawnPlr_GetShotgunModifier();
    SCR* PawnPlr_GetAssaultRifleModifier();
    SCR* PawnPlr_GetWinchesterModifier();
    long PawnPlr_GetAmmoUpgradeLevel(long);
    void PawnPlr_AddAmmoUpgrade(long);
    void PawnPlr_AddKatanaUpgrade();
    void PawnPlr_AddSpecialPowerUpgrade(long, long);
    void PawnPlr_SpecialPowerActivate(long, long);
    void PawnPlr_SetUpLife(long, long);
    void PawnPlr_AddArmorUpgradeType(long, long);
    void PawnPlr_AddUpgradeFK(long);
    void PawnPlr_AddExtraLifeCard(long);
    void PawnPlr_HiddenMoveActivate(long, long);
    void PawnPlr_AddPickUp(long, long);
    long PawnPlr_IsHiddenMoveUnlocked(long);
};
class RS2_PlayerController_libs {
public:
    long PC_GetAction();
    SCR* PC_GetNearIngredient();
};
class RS2_Weapon_libs {
public:
    long Weapon_GetNbBullet();
    long Weapon_GetCurrentBulletInMagazine();
};
class RS2_Hud_libs {
public:
    void Hud_SetWeaponPanelText(long, long, long);
};
class RS2_AutoTracking_libs {
public:
    void RS2_AutoTracking_NotifyQuestMoneyReward(long);
};
long SCR_IsModel_C(SCR* s, unsigned long k);
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
OBJ* SCR_MainActorGet_C(long);
void* SCR_go_GetNativeObject(SCR* scr);
class RS2_Spawner_Player_libs {
public:
    void Shop_Setup();
};

class RS2_ShopManager_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0xC
    void* m_initVars;   // 0x10
    void* m_staticVars;   // 0x14
    char m_pad18[0x24];   // unknown members up to 0x3C
    RS2_ShopManager_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_ShopManager_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    long RS2_ShopManager_Cheat_Init(SCR*);
    static void RS2_ShopManager_Cheat_StaticInit();
    long RS2_ShopManager_CheckMoneyForBuyingItem(long, long);
    long RS2_ShopManager_Checkpoints_Init(SCR*);
    static void RS2_ShopManager_Checkpoints_StaticInit();
    long RS2_ShopManager_Commands_Init(SCR*);
    static void RS2_ShopManager_Commands_StaticInit();
    long RS2_ShopManager_EnableDojoSnap(ViD_tt_Stock_&);
    long RS2_ShopManager_FKFamilly(long);
    long RS2_ShopManager_FKLevelFromSlot(long);
    long RS2_ShopManager_Functions_Init(SCR*);
    static void RS2_ShopManager_Functions_StaticInit();
    long RS2_ShopManager_GetAddAmmoNumberNameToint(long);
    long RS2_ShopManager_GetAddAmmoNumberName(long);
    long RS2_ShopManager_GetAddAmmoNumber(long);
    long RS2_ShopManager_GetAmmoNumber(long);
    long RS2_ShopManager_GetIntToWstring(long);
    long RS2_ShopManager_GetItemPriceNameToInt(long, long);
    long RS2_ShopManager_GetItemPrice(long, long);
    long RS2_ShopManager_GetItemTokenPriceNameToInt(long, long);
    long RS2_ShopManager_GetMoneyName(long);
    long RS2_ShopManager_GetNewGunID();
    long RS2_ShopManager_GetPlayerAmmoNumberNameToint(long);
    long RS2_ShopManager_GetPlayerAmmoNumberName(long);
    long RS2_ShopManager_GetPlayerMoney();
    long RS2_ShopManager_GetRewardDescToInt(long, long);
    long RS2_ShopManager_GetRewardDesc(long, long);
    long RS2_ShopManager_GetRewardNameToInt(long, long);
    long RS2_ShopManager_GetRewardNameToString(long, long);
    long RS2_ShopManager_GetRewardNameToWString(long, long);
    long RS2_ShopManager_GetRewardName(long, long);
    long RS2_ShopManager_GetTokenName(long);
    long RS2_ShopManager_GetUpgradeLevel(long);
    long RS2_ShopManager_GetUpgradeType(long);
    long RS2_ShopManager_Getters_Init(SCR*);
    static void RS2_ShopManager_Getters_StaticInit();
    long RS2_ShopManager_HiddenMoveMapping_ToPlayer(long);
    long RS2_ShopManager_HiddenMoveMapping_ToShop(long);
    void RS2_ShopManager_Init();
    long RS2_ShopManager_IsAmmoMax(long);
    long RS2_ShopManager_IsExitNeeded();
    long RS2_ShopManager_IsRewardAccessible(long, long);
    long RS2_ShopManager_IsRewardOwned(long, long);
    long RS2_ShopManager_IsRewardUnlocked(long, long);
    long RS2_ShopManager_IsSnapEnable();
    long RS2_ShopManager_Public_Init(SCR*);
    static void RS2_ShopManager_Public_StaticInit();
    long RS2_ShopManager_RewardBuy(long, long);
    long RS2_ShopManager_RewardObtain(long, long);
    long RS2_ShopManager_RewardUnLock(long, long);
    void RS2_ShopManager_SetExitNeeded(long);
    void RS2_ShopManager_SetNewGunID(long);
    long RS2_ShopManager_SettersGettersFunctions_Init(SCR*);
    static void RS2_ShopManager_SettersGettersFunctions_StaticInit();
    long RS2_ShopManager_Setup_Init(SCR*);
    static void RS2_ShopManager_Setup_StaticInit();
    long RS2_ShopManager_Txt_Init(SCR*);
    static void RS2_ShopManager_Txt_StaticInit();
    void Reward_AmmoUnlock(long, long);
    void Reward_ArmorUpgradeUnlock(long, long);
    void Reward_BuyALL();
    void Reward_BuyAllAndUpgrade();
    void Reward_BuyExtraLife();
    void Reward_BuyFK();
    void Reward_BuyHiddenMove();
    void Reward_BuyPowers();
    void Reward_BuyWeapons();
    void Reward_ExtraLifeUnlock(long, long);
    void Reward_FinishKillUnlock(long, long);
    void Reward_GunsUnlock(long, long, long);
    void Reward_HiddenMoveUnlock(long, long);
    void Reward_LifeUpgradeUnlock(long, long);
    void Reward_SpecialPowerUnlock(long, long, long);
    void Reward_UnlockAll();
    void Reward_UpgradeAllOwned();
    void Reward_UpgradesKatanaUnlock(long);
    long ShopManager_FirstInit(ViD_tt_Stock_&);
    long ShopManager_LastInit(ViD_tt_Stock_&);
    static long TRIGGER_RS2_ShopManager_EnableDojoSnap(void*, ViD_tt_Stock_&);
    static long TRIGGER_ShopManager_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_ShopManager_LastInit(void*, ViD_tt_Stock_&);
};

#define RO_PLR() ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))
#define RO_PC() ((RS2_PlayerController_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e70)))
#define RO_HUD() ((RS2_Hud_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))
#define RO_WPN(m) ((RS2_Weapon_libs*)SCR_go_GetNativeObject(m))
#define RO_IVL(off) (*(long*)((char*)m_initVars + (off)))
// RS2_ShopManager_RewardObtain__20RS2_ShopManager_libsFll
long RS2_ShopManager_libs::RS2_ShopManager_RewardObtain(long kind, long idx) {
    SCR2CPP_Context ctx(m_scr);
    long type = RS2_ShopManager_GetUpgradeType(idx);
    switch (kind) {
    case 1:
        if (idx < 8) {
            if (idx > 0) RO_PLR()->PawnPlr_AddGunUpgrade(0, type);
            else RO_PLR()->PawnPlr_GunsActivate(0, 1, 1, 0);
        }
        break;
    case 2:
        if (idx < 8) {
            if (idx > 0) {
                RO_PLR()->PawnPlr_AddGunUpgrade(1, type);
            } else {
                RO_PLR()->PawnPlr_GunsActivate(1, 1, 1, 0);
                if (RO_PC()->PC_GetAction() == 0x30 && RO_PC()->PC_GetNearIngredient() && SCR_IsModel_C(RO_PC()->PC_GetNearIngredient(), lbl_1_bss_AC0)) {
                    RO_IVL(0x140c) = 1;
                    RO_IVL(0x1410) = 1;
                }
            }
        }
        break;
    case 3:
        if (idx < 8) {
            if (idx > 0) {
                RO_PLR()->PawnPlr_AddGunUpgrade(2, type);
            } else {
                RO_PLR()->PawnPlr_GunsActivate(2, 1, 1, 0);
                if (RO_PC()->PC_GetAction() == 0x30 && RO_PC()->PC_GetNearIngredient() && SCR_IsModel_C(RO_PC()->PC_GetNearIngredient(), lbl_1_bss_AC0)) {
                    RO_IVL(0x140c) = 1;
                    RO_IVL(0x1410) = 2;
                }
            }
        }
        break;
    case 4:
        if (idx < 8) {
            if (idx > 0) {
                RO_PLR()->PawnPlr_AddGunUpgrade(3, type);
            } else {
                RO_PLR()->PawnPlr_GunsActivate(3, 1, 1, 0);
                if (RO_PC()->PC_GetAction() == 0x30 && RO_PC()->PC_GetNearIngredient() && SCR_IsModel_C(RO_PC()->PC_GetNearIngredient(), lbl_1_bss_AC0)) {
                    RO_IVL(0x140c) = 1;
                    RO_IVL(0x1410) = 3;
                }
            }
        }
        break;
    case 5:
        if (idx == 0) {
            RO_PLR()->PawnPlr_GiveAmmo(0, 0x10);
            SCR* w = RO_PLR()->PawnPlr_GetMagnumModifier();
            long n = RO_WPN(w)->Weapon_GetCurrentBulletInMagazine() + RO_WPN(w)->Weapon_GetNbBullet();
            RO_HUD()->Hud_SetWeaponPanelText(0, 1, n);
        } else if (RO_PLR()->PawnPlr_GetAmmoUpgradeLevel(0) < 7) {
            RO_PLR()->PawnPlr_AddAmmoUpgrade(0);
        }
        break;
    case 6:
        if (idx == 0) {
            RO_PLR()->PawnPlr_GiveAmmo(1, 4);
            SCR* w = RO_PLR()->PawnPlr_GetShotgunModifier();
            long n = RO_WPN(w)->Weapon_GetCurrentBulletInMagazine() + RO_WPN(w)->Weapon_GetNbBullet();
            RO_HUD()->Hud_SetWeaponPanelText(1, 1, n);
        } else if (RO_PLR()->PawnPlr_GetAmmoUpgradeLevel(1) < 7) {
            RO_PLR()->PawnPlr_AddAmmoUpgrade(1);
        }
        break;
    case 7:
        if (idx == 0) {
            RO_PLR()->PawnPlr_GiveAmmo(2, 0x20);
            SCR* w = RO_PLR()->PawnPlr_GetAssaultRifleModifier();
            long n = RO_WPN(w)->Weapon_GetCurrentBulletInMagazine() + RO_WPN(w)->Weapon_GetNbBullet();
            RO_HUD()->Hud_SetWeaponPanelText(2, 1, n);
        } else if (RO_PLR()->PawnPlr_GetAmmoUpgradeLevel(2) < 7) {
            RO_PLR()->PawnPlr_AddAmmoUpgrade(2);
        }
        break;
    case 8:
        if (idx == 0) {
            RO_PLR()->PawnPlr_GiveAmmo(3, 8);
            SCR* w = RO_PLR()->PawnPlr_GetWinchesterModifier();
            long n = RO_WPN(w)->Weapon_GetCurrentBulletInMagazine() + RO_WPN(w)->Weapon_GetNbBullet();
            RO_HUD()->Hud_SetWeaponPanelText(3, 1, n);
        } else if (RO_PLR()->PawnPlr_GetAmmoUpgradeLevel(3) < 7) {
            RO_PLR()->PawnPlr_AddAmmoUpgrade(3);
        }
        break;
    case 9:
        RO_PLR()->PawnPlr_AddKatanaUpgrade();
        break;
    case 10:
        if (idx >= 1 && idx <= 7) RO_PLR()->PawnPlr_AddSpecialPowerUpgrade(1, type);
        else RO_PLR()->PawnPlr_SpecialPowerActivate(1, 1);
        break;
    case 11:
        if (idx >= 1 && idx <= 7) RO_PLR()->PawnPlr_AddSpecialPowerUpgrade(0, type);
        else RO_PLR()->PawnPlr_SpecialPowerActivate(0, 1);
        break;
    case 12:
        if (idx >= 1 && idx <= 7) RO_PLR()->PawnPlr_AddSpecialPowerUpgrade(2, type);
        else RO_PLR()->PawnPlr_SpecialPowerActivate(2, 1);
        break;
    case 13:
        if (idx >= 1 && idx <= 6) RO_PLR()->PawnPlr_AddSpecialPowerUpgrade(4, type);
        else RO_PLR()->PawnPlr_SpecialPowerActivate(4, 1);
        break;
    case 14:
        if (idx >= 1 && idx <= 6) RO_PLR()->PawnPlr_AddSpecialPowerUpgrade(3, type);
        else RO_PLR()->PawnPlr_SpecialPowerActivate(3, 1);
        break;
    case 15:
        if (idx >= 0) RO_PLR()->PawnPlr_SetUpLife(idx, 1);
        break;
    case 16:
        if (idx >= 0) RO_PLR()->PawnPlr_AddArmorUpgradeType(idx, 1);
        break;
    case 17:
        RO_PLR()->PawnPlr_AddUpgradeFK(RS2_ShopManager_FKFamilly(idx));
        break;
    case 18:
    case 19:
    case 20:
    case 21:
        if (idx >= 0) RO_PLR()->PawnPlr_AddExtraLifeCard(kind - 0x11);
        break;
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
        *(long*)((char*)m_initVars + kind * 4 + 0x98c) = 1;
        RO_PLR()->PawnPlr_HiddenMoveActivate(RS2_ShopManager_HiddenMoveMapping_ToPlayer(kind - 0x16), 1);
        break;
    case 30:
        ((RS2_AutoTracking_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_AC4, 0, 0)))->RS2_AutoTracking_NotifyQuestMoneyReward(idx);
        ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(SCR_MainActorGet_C(0), 0, 0)))->PawnPlr_AddPickUp(1, idx);
        break;
    default:
        return -1;
    }
    return 1;
}

// RS2_ShopManager_RewardUnLock__20RS2_ShopManager_libsFll
long RS2_ShopManager_libs::RS2_ShopManager_RewardUnLock(long kind, long idx) {
    SCR2CPP_Context ctx(m_scr);
    switch (kind) {
    case 1:
        if (idx == 0) {
            *(long*)((char*)m_initVars + 0xb40) = 1;
        } else if (idx < 8) {
            for (long i = 1; i < 8; i++) {
                if (idx > RS2_ShopManager_GetUpgradeLevel(i)) *(long*)((char*)m_initVars + i * 4 + 0xb40) = 1;
            }
            if (idx < 3) *(long*)((char*)m_initVars + 0xb5c) = 0;
        }
        break;
    case 2:
        if (idx == 0) {
            *(long*)((char*)m_initVars + 0xd74) = 1;
        } else if (idx < 8) {
            for (long i = 1; i < 8; i++) {
                if (idx > RS2_ShopManager_GetUpgradeLevel(i)) *(long*)((char*)m_initVars + i * 4 + 0xd74) = 1;
            }
            if (idx < 3) *(long*)((char*)m_initVars + 0xd90) = 0;
        }
        break;
    case 3:
        if (idx == 0) {
            *(long*)((char*)m_initVars + 0xfa8) = 1;
        } else if (idx < 8) {
            for (long i = 1; i < 8; i++) {
                if (idx > RS2_ShopManager_GetUpgradeLevel(i)) *(long*)((char*)m_initVars + i * 4 + 0xfa8) = 1;
            }
            if (idx < 3) *(long*)((char*)m_initVars + 0xfc4) = 0;
        }
        break;
    case 4:
        if (idx == 0) {
            *(long*)((char*)m_initVars + 0x11dc) = 1;
        } else if (idx < 8) {
            for (long i = 1; i < 8; i++) {
                if (idx > RS2_ShopManager_GetUpgradeLevel(i)) *(long*)((char*)m_initVars + i * 4 + 0x11dc) = 1;
            }
            if (idx < 3) *(long*)((char*)m_initVars + 0x11f8) = 0;
        }
        break;
    case 5:
        if (idx < 7) *(long*)((char*)m_initVars + 0xce0) += 1;
        break;
    case 6:
        if (idx < 7) *(long*)((char*)m_initVars + 0xf14) += 1;
        break;
    case 7:
        if (idx < 7) *(long*)((char*)m_initVars + 0x1148) += 1;
        break;
    case 8:
        if (idx < 7) *(long*)((char*)m_initVars + 0x137c) += 1;
        break;
    case 9:
        if (idx >= 1 && idx <= 6) *(long*)((char*)m_initVars + 0xaa8) += 1;
        break;
    case 10:
        if (idx == 0) {
            *(long*)((char*)m_initVars + 0x250) = 1;
        } else if (idx < 8) {
            for (long i = 1; i < 7; i++) {
                if (idx > RS2_ShopManager_GetUpgradeLevel(i)) *(long*)((char*)m_initVars + i * 4 + 0x250) = 1;
            }
            if (RS2_ShopManager_GetUpgradeType(idx) == 3) *(long*)((char*)m_initVars + 0x26c) = 1;
        }
        break;
    case 11:
        if (idx == 0) {
            *(long*)((char*)m_initVars + 0x3f4) = 1;
        } else if (idx < 8) {
            for (long i = 0; i < 7; i++) {
                if (idx > RS2_ShopManager_GetUpgradeLevel(i)) *(long*)((char*)m_initVars + i * 4 + 0x3f4) = 1;
            }
            if (RS2_ShopManager_GetUpgradeType(idx) == 3) *(long*)((char*)m_initVars + 0x410) = 1;
        }
        break;
    case 12:
        if (idx == 0) {
            *(long*)((char*)m_initVars + 0x598) = 1;
        } else if (idx < 8) {
            for (long i = 0; i < 7; i++) {
                if (idx > RS2_ShopManager_GetUpgradeLevel(i)) *(long*)((char*)m_initVars + i * 4 + 0x598) = 1;
            }
            if (RS2_ShopManager_GetUpgradeType(idx) == 3) *(long*)((char*)m_initVars + 0x5b4) = 1;
        }
        break;
    case 13:
        if (idx == 0) {
            *(long*)((char*)m_initVars + 0x73c) = 1;
        } else if (idx < 7) {
            for (long i = 0; i < 7; i++) {
                if (idx > RS2_ShopManager_GetUpgradeLevel(i)) *(long*)((char*)m_initVars + i * 4 + 0x73c) = 1;
            }
        }
        break;
    case 14:
        if (idx == 0) {
            *(long*)((char*)m_initVars + 0x890) = 1;
        } else if (idx < 7) {
            for (long i = 0; i < 6; i++) {
                if (idx > RS2_ShopManager_GetUpgradeLevel(i)) *(long*)((char*)m_initVars + i * 4 + 0x890) = 1;
            }
            if (RS2_ShopManager_GetUpgradeType(idx) == 3) *(long*)((char*)m_initVars + 0x8a8) = 1;
        }
        break;
    case 15:
        if (idx < 4) *(long*)((char*)m_initVars + 0x147c) += 1;
        break;
    case 16:
        if (idx < 4) *(long*)((char*)m_initVars + idx * 4 + 0x14a4) = 1;
        break;
    case 17:
        if (idx < 6) *(long*)((char*)m_initVars + idx * 4 + 0x14d8) = 1;
        break;
    case 18:
    case 19:
    case 20:
    case 21:
        if (idx < 4) *(long*)((char*)m_initVars + kind * 4 + 0x13d0) = 1;
        break;
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
        *(long*)((char*)m_initVars + kind * 4 + 0x98c) = 1;
        ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_HiddenMoveUnlock(kind - 0x16, 1);
        break;
    case 30:
        RS2_ShopManager_RewardObtain(kind, idx);
        break;
    case 0:
    default:
        return -1;
    }
    return 1;
}

long RS2_ShopManager_libs::RS2_ShopManager_RewardBuy(long kind, long idx) {
    SCR2CPP_Context ctx(m_scr);
    if (RS2_ShopManager_CheckMoneyForBuyingItem(kind, idx) == 0) {
        return 0;
    }
    long money = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetMoney();
    money = money - RS2_ShopManager_GetItemPrice(kind, idx);
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_SetMoney(money);
    *(long*)((char*)SCR_go_GetUniverseInit() + 0x13908) = 1;
    long r = RS2_ShopManager_RewardObtain(kind, idx);
    return r;
}


void RS2_ShopManager_libs::RS2_ShopManager_Functions_StaticInit() {
    lbl_1_bss_AC4 = (unsigned long)LOA_pt_KeySearchRealAddress(0x06001962, 0);
    lbl_1_bss_AC0 = 0x0e306fc1;
}

long RS2_ShopManager_libs::RS2_ShopManager_Functions_Init(SCR*) {
    return 0;
}

void RS2_ShopManager_libs::RS2_ShopManager_Public_StaticInit() {
}

long RS2_ShopManager_libs::RS2_ShopManager_Public_Init(SCR*) {
    return 0;
}

void RS2_ShopManager_libs::Reward_GunsUnlock(long kind, long idx, long val) {
    SCR2CPP_Context ctx(m_scr);
        switch (kind) {
    case 0:
        *(long*)((char*)m_initVars + idx * 4 + 0xb40) = val;
        break;
    case 1:
        *(long*)((char*)m_initVars + idx * 4 + 0xd74) = val;
        break;
    case 3:
        *(long*)((char*)m_initVars + idx * 4 + 0x11dc) = val;
        break;
    case 2:
        *(long*)((char*)m_initVars + idx * 4 + 0xfa8) = val;
        break;
    }
}

void RS2_ShopManager_libs::Reward_AmmoUnlock(long kind, long val) {
    SCR2CPP_Context ctx(m_scr);
        switch (kind) {
    case 0:
        *(long*)((char*)m_initVars + 0xce0) = val;
        break;
    case 1:
        *(long*)((char*)m_initVars + 0xf14) = val;
        break;
    case 3:
        *(long*)((char*)m_initVars + 0x137c) = val;
        break;
    case 2:
        *(long*)((char*)m_initVars + 0x1148) = val;
        break;
    }
}

void RS2_ShopManager_libs::Reward_SpecialPowerUnlock(long kind, long idx, long val) {
    SCR2CPP_Context ctx(m_scr);
    switch (kind) {
    case 0:
        if (idx <= 7) *(long*)((char*)m_initVars + idx * 4 + 0x3f4) = val;
        break;
    case 1:
        if (idx <= 7) *(long*)((char*)m_initVars + idx * 4 + 0x250) = val;
        break;
    case 2:
        if (idx <= 7) *(long*)((char*)m_initVars + idx * 4 + 0x598) = val;
        break;
    case 3:
        if (idx <= 6) *(long*)((char*)m_initVars + idx * 4 + 0x73c) = val;
        break;
    case 4:
        if (idx <= 6) *(long*)((char*)m_initVars + idx * 4 + 0x890) = val;
        break;
    }
}

void RS2_ShopManager_libs::Reward_HiddenMoveUnlock(long idx, long val) {
    SCR2CPP_Context ctx(m_scr);
    if (idx < 8) *(long*)((char*)m_initVars + idx * 4 + 0x9e4) = val;
}

void RS2_ShopManager_libs::Reward_UpgradesKatanaUnlock(long val) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 0xaa8) = val;
}

void RS2_ShopManager_libs::Reward_LifeUpgradeUnlock(long, long val) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 0x147c) = val;
}

void RS2_ShopManager_libs::Reward_ExtraLifeUnlock(long idx, long val) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + idx * 4 + 0x1418) = val;
}

void RS2_ShopManager_libs::Reward_ArmorUpgradeUnlock(long idx, long val) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + idx * 4 + 0x14a4) = val;
}

void RS2_ShopManager_libs::Reward_FinishKillUnlock(long idx, long val) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + idx * 4 + 0x14d8) = val;
}

void RS2_ShopManager_libs::RS2_ShopManager_SettersGettersFunctions_StaticInit() {
}

long RS2_ShopManager_libs::RS2_ShopManager_SettersGettersFunctions_Init(SCR*) {
    return 0;
}

static char lbl_1_rodata_9C48[0xB48] = "\123\150\157\160\115\141\156\141\147\145\162\137\120\167\162\114\151\146\164\000\151\120\167\162\114\151\146\164\125\156\114\157\143\153\000\000\151\120\167\162\114\151\146\164\120\162\151\143\145\000\000\000\151\120\167\162\114\151\146\164\125\160\147\162\141\144\145\125\156\114\157\143\153\000\000\000\151\120\167\162\114\151\146\164\125\160\147\162\141\144\145\137\120\162\151\143\145\000\000\000\151\120\167\162\114\151\146\164\125\160\147\162\141\144\145\101\061\137\106\141\164\150\145\162\000\000\000\000\151\120\167\162\114\151\146\164\125\160\147\162\141\144\145\101\062\137\106\141\164\150\145\162\000\000\000\000\000\000\000\000\151\120\167\162\114\151\146\164\125\160\147\162\141\144\145\104\137\106\141\164\150\145\162\000\123\150\157\160\115\141\156\141\147\145\162\137\120\167\162\123\150\157\143\153\167\141\166\145\000\000\000\000\151\120\167\162\123\150\157\143\153\167\141\166\145\125\156\114\157\143\153\000\151\120\167\162\123\150\157\143\153\167\141\166\145\120\162\151\143\145\000\000\151\120\167\162\123\150\157\143\153\167\141\166\145\125\160\147\162\141\144\145\125\156\114\157\143\153\000\000\151\120\167\162\123\150\157\143\153\167\141\166\145\125\160\147\162\141\144\145\137\120\162\151\143\145\000\000\151\120\167\162\123\150\157\143\153\167\141\166\145\125\160\147\162\141\144\145\101\061\137\106\141\164\150\145\162\000\000\000\151\120\167\162\123\150\157\143\153\167\141\166\145\125\160\147\162\141\144\145\101\062\137\106\141\164\150\145\162\000\000\000\151\120\167\162\123\150\157\143\153\167\141\166\145\125\160\147\162\141\144\145\102\061\137\106\141\164\150\145\162\000\000\000\151\120\167\162\123\150\157\143\153\167\141\166\145\125\160\147\162\141\144\145\102\062\137\106\141\164\150\145\162\000\000\000\151\120\167\162\123\150\157\143\153\167\141\166\145\125\160\147\162\141\144\145\104\137\106\141\164\150\145\162\000\000\000\000\123\150\157\160\115\141\156\141\147\145\162\137\120\167\162\105\141\162\164\150\121\165\141\153\145\000\000\000\151\120\167\162\105\141\162\164\150\121\165\141\153\145\125\156\114\157\143\153\000\000\000\000\151\120\167\162\105\141\162\164\150\121\165\141\153\145\120\162\151\143\145\000\151\120\167\162\105\141\162\164\150\121\165\141\153\145\125\160\147\162\141\144\145\125\156\114\157\143\153\000\151\120\167\162\105\141\162\164\150\121\165\141\153\145\125\160\147\162\141\144\145\137\120\162\151\143\145\000\151\120\167\162\105\141\162\164\150\121\165\141\153\145\125\160\147\162\141\144\145\101\061\137\106\141\164\150\145\162\000\000\151\120\167\162\105\141\162\164\150\121\165\141\153\145\125\160\147\162\141\144\145\101\062\137\106\141\164\150\145\162\000\000\151\120\167\162\105\141\162\164\150\121\165\141\153\145\125\160\147\162\141\144\145\102\061\137\106\141\164\150\145\162\000\000\151\120\167\162\105\141\162\164\150\121\165\141\153\145\125\160\147\162\141\144\145\102\062\137\106\141\164\150\145\162\000\000\151\120\167\162\105\141\162\164\150\121\165\141\153\145\125\160\147\162\141\144\145\103\061\137\106\141\164\150\145\162\000\000\151\120\167\162\105\141\162\164\150\121\165\141\153\145\125\160\147\162\141\144\145\103\062\137\106\141\164\150\145\162\000\000\151\120\167\162\105\141\162\164\150\121\165\141\153\145\125\160\147\162\141\144\145\104\137\106\141\164\150\145\162\000\000\000\123\150\157\160\115\141\156\141\147\145\162\137\120\167\162\106\101\156\144\106\000\000\000\000\000\000\000\000\151\120\167\162\106\101\156\144\106\125\156\114\157\143\153\000\151\120\167\162\106\101\156\144\106\120\162\151\143\145\000\000\151\120\167\162\106\101\156\144\106\125\160\147\162\141\144\145\125\156\114\157\143\153\000\000\151\120\167\162\106\101\156\144\106\125\160\147\162\141\144\145\137\120\162\151\143\145\000\000\151\120\167\162\106\101\156\144\106\125\160\147\162\141\144\145\101\061\137\106\141\164\150\145\162\000\000\000\151\120\167\162\106\101\156\144\106\125\160\147\162\141\144\145\101\062\137\106\141\164\150\145\162\000\000\000\151\120\167\162\106\101\156\144\106\125\160\147\162\141\144\145\102\061\137\106\141\164\150\145\162\000\000\000\151\120\167\162\106\101\156\144\106\125\160\147\162\141\144\145\102\062\137\106\141\164\150\145\162\000\000\000\151\120\167\162\106\101\156\144\106\125\160\147\162\141\144\145\103\061\137\106\141\164\150\145\162\000\000\000\151\120\167\162\106\101\156\144\106\125\160\147\162\141\144\145\103\062\137\106\141\164\150\145\162\000\000\000\123\150\157\160\115\141\156\141\147\145\162\137\120\167\162\102\154\157\143\000\151\120\167\162\102\154\157\143\125\156\114\157\143\153\000\000\151\120\167\162\102\154\157\143\120\162\151\143\145\000\000\000\151\120\167\162\102\154\157\143\125\160\147\162\141\144\145\125\156\114\157\143\153\000\000\000\151\120\167\162\102\154\157\143\125\160\147\162\141\144\145\137\120\162\151\143\145\000\000\000\151\120\167\162\102\154\157\143\125\160\147\162\141\144\145\101\061\137\106\141\164\150\145\162\000\000\000\000\151\120\167\162\102\154\157\143\125\160\147\162\141\144\145\101\062\137\106\141\164\150\145\162\000\000\000\000\151\120\167\162\102\154\157\143\125\160\147\162\141\144\145\102\061\137\106\141\164\150\145\162\000\000\000\000\151\120\167\162\102\154\157\143\125\160\147\162\141\144\145\102\062\137\106\141\164\150\145\162\000\000\000\000\123\150\157\160\115\141\156\141\147\145\162\137\110\151\144\144\145\156\115\157\166\145\000\000\151\110\151\144\144\145\156\115\157\166\145\125\156\114\157\143\153\000\000\000\151\110\151\144\144\145\156\115\157\166\145\120\162\151\143\145\000\000\000\000\123\150\157\160\115\141\156\141\147\145\162\137\113\141\164\141\156\141\000\000\151\113\141\164\141\156\141\125\160\147\162\141\144\145\120\162\151\143\145\000\123\150\157\160\115\141\156\141\147\145\162\137\115\141\147\156\165\155\000\000\151\115\141\147\156\165\155\125\156\114\157\143\153\000\000\000\151\115\141\147\156\165\155\120\162\151\143\145\000\000\000\000\151\101\155\155\157\115\141\147\156\165\155\000\151\115\141\147\156\165\155\125\160\147\162\141\144\145\125\156\114\157\143\153\000\000\000\000\151\115\141\147\156\165\155\125\160\147\162\141\144\145\137\120\162\151\143\145\000\000\000\000\151\101\155\155\157\115\141\147\156\165\155\120\162\151\143\145\000\000\000\000\151\115\141\147\156\165\155\125\160\147\162\141\144\145\101\061\137\106\141\164\150\145\162\000\151\115\141\147\156\165\155\125\160\147\162\141\144\145\101\062\137\106\141\164\150\145\162\000\151\115\141\147\156\165\155\125\160\147\162\141\144\145\102\061\137\106\141\164\150\145\162\000\151\115\141\147\156\165\155\125\160\147\162\141\144\145\102\062\137\106\141\164\150\145\162\000\151\115\141\147\156\165\155\125\160\147\162\141\144\145\103\061\137\106\141\164\150\145\162\000\151\115\141\147\156\165\155\125\160\147\162\141\144\145\103\062\137\106\141\164\150\145\162\000\151\115\141\147\156\165\155\125\160\147\162\141\144\145\104\137\106\141\164\150\145\162\000\000\123\150\157\160\115\141\156\141\147\145\162\137\123\150\157\164\147\165\156\000\151\123\150\157\164\147\165\156\125\156\114\157\143\153\000\000\151\123\150\157\164\147\165\156\120\162\151\143\145\000\000\000\151\101\155\155\157\123\150\157\164\147\165\156\000\000\000\000\151\123\150\157\164\147\165\156\125\160\147\162\141\144\145\125\156\114\157\143\153\000\000\000\151\123\150\157\164\147\165\156\125\160\147\162\141\144\145\137\120\162\151\143\145\000\000\000\151\101\155\155\157\123\150\157\164\147\165\156\120\162\151\143\145\000\000\000\151\123\150\157\164\147\165\156\125\160\147\162\141\144\145\101\061\137\106\141\164\150\145\162\000\000\000\000\151\123\150\157\164\147\165\156\125\160\147\162\141\144\145\101\062\137\106\141\164\150\145\162\000\000\000\000\151\123\150\157\164\147\165\156\125\160\147\162\141\144\145\102\061\137\106\141\164\150\145\162\000\000\000\000\151\123\150\157\164\147\165\156\125\160\147\162\141\144\145\102\062\137\106\141\164\150\145\162\000\000\000\000\151\123\150\157\164\147\165\156\125\160\147\162\141\144\145\103\061\137\106\141\164\150\145\162\000\000\000\000\151\123\150\157\164\147\165\156\125\160\147\162\141\144\145\103\062\137\106\141\164\150\145\162\000\000\000\000\151\123\150\157\164\147\165\156\125\160\147\162\141\144\145\104\137\106\141\164\150\145\162\000\123\150\157\160\115\141\156\141\147\145\162\137\124\150\157\155\163\157\156\000\151\124\150\157\155\163\157\156\125\156\114\157\143\153\000\000\151\124\150\157\155\163\157\156\120\162\151\143\145\000\000\000\151\101\155\155\157\124\150\157\155\163\157\156\000\000\000\000\151\124\150\157\155\163\157\156\125\160\147\162\141\144\145\125\156\114\157\143\153\000\000\000\151\124\150\157\155\163\157\156\125\160\147\162\141\144\145\137\120\162\151\143\145\000\000\000\151\101\155\155\157\124\150\157\155\163\157\156\120\162\151\143\145\000\000\000\151\124\150\157\155\163\157\156\125\160\147\162\141\144\145\101\061\137\106\141\164\150\145\162\000\000\000\000\151\124\150\157\155\163\157\156\125\160\147\162\141\144\145\101\062\137\106\141\164\150\145\162\000\000\000\000\151\124\150\157\155\163\157\156\125\160\147\162\141\144\145\102\061\137\106\141\164\150\145\162\000\000\000\000\151\124\150\157\155\163\157\156\125\160\147\162\141\144\145\102\062\137\106\141\164\150\145\162\000\000\000\000\151\124\150\157\155\163\157\156\125\160\147\162\141\144\145\103\061\137\106\141\164\150\145\162\000\000\000\000\151\124\150\157\155\163\157\156\125\160\147\162\141\144\145\103\062\137\106\141\164\150\145\162\000\000\000\000\151\124\150\157\155\163\157\156\125\160\147\162\141\144\145\104\137\106\141\164\150\145\162\000\123\150\157\160\115\141\156\141\147\145\162\137\127\151\156\143\150\145\163\164\145\162\000\000\151\127\151\156\143\150\145\163\164\145\162\125\156\114\157\143\153\000\000\000\151\127\151\156\143\150\145\163\164\145\162\120\162\151\143\145\000\000\000\000\151\101\155\155\157\127\151\156\143\150\145\163\164\145\162\000\151\127\151\156\143\150\145\163\164\145\162\125\160\147\162\141\144\145\125\156\114\157\143\153\000\000\000\000\151\127\151\156\143\150\145\163\164\145\162\125\160\147\162\141\144\145\137\120\162\151\143\145\000\000\000\000\151\101\155\155\157\127\151\156\143\150\145\163\164\145\162\120\162\151\143\145\000\000\000\000\151\127\151\156\143\150\145\163\164\145\162\125\160\147\162\141\144\145\101\061\137\106\141\164\150\145\162\000\151\127\151\156\143\150\145\163\164\145\162\125\160\147\162\141\144\145\101\062\137\106\141\164\150\145\162\000\151\127\151\156\143\150\145\163\164\145\162\125\160\147\162\141\144\145\102\061\137\106\141\164\150\145\162\000\151\127\151\156\143\150\145\163\164\145\162\125\160\147\162\141\144\145\102\062\137\106\141\164\150\145\162\000\151\127\151\156\143\150\145\163\164\145\162\125\160\147\162\141\144\145\103\061\137\106\141\164\150\145\162\000\151\127\151\156\143\150\145\163\164\145\162\125\160\147\162\141\144\145\103\062\137\106\141\164\150\145\162\000\151\127\151\156\143\150\145\163\164\145\162\125\160\147\162\141\144\145\104\137\106\141\164\150\145\162\000\000\123\150\157\160\115\141\156\141\147\145\162\137\105\170\164\162\141\114\151\146\145\000\000\000\000\000\000\000\151\105\170\164\162\141\114\151\146\145\120\162\151\143\145\000\123\150\157\160\115\141\156\141\147\145\162\137\114\151\146\145\125\160\000\000\151\114\151\146\145\125\160\120\162\151\143\145\000\000\000\000\123\150\157\160\115\141\156\141\147\145\162\137\101\162\155\157\162\125\160\000\151\101\162\155\157\162\120\162\151\143\145\000\123\150\157\160\115\141\156\141\147\145\162\137\106\151\156\151\163\150\113\151\154\154\125\160\000\000\000\000\151\106\151\156\151\163\150\113\151\154\154\120\162\151\143\145\000\000\000\000\000\000\000";
long SCR_DataSetIdGet_C(SCR* scr, char* name);
long SCR_DataSetIntGet_C(SCR* scr, long id, char* name, long idx, long& err);
long SCR_ObjMe_C();
struct FI_ObjFromHandle : object { FI_ObjFromHandle(long h) { m_handle = (void*)h; } };
#define FI_PLR() ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))
// ShopManager_FirstInit__20RS2_ShopManager_libsFR13ViD_tt_Stock_
// NONMATCHING: 99.9% only the known debug-blob issue: first string as addi rX, rBase, 0 (ours: mr)
long RS2_ShopManager_libs::ShopManager_FirstInit(ViD_tt_Stock_&) {
    char* S = lbl_1_rodata_9C48;
    SCR2CPP_Context ctx(m_scr);
    long tmp;
    *(long*)((char*)SCR_go_GetUniverseInit() + 0x13e98) = (long)OBJ_MDFGet_C((OBJ*)lbl_1_bss_AC8, 0, 0);
    *(long*)((char*)m_initVars + 0x24c) = SCR_DataSetIdGet_C(m_scr, S + 0x0);
    *(long*)((char*)m_initVars + 0x250) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x24c), S + 0x14, 0, tmp);
    *(long*)((char*)m_initVars + 0x28c) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x24c), S + 0x24, 0, tmp);
    for (long i = 1; i < 8; i++) {
        *(long*)((char*)m_initVars + i * 4 + 0x250) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x24c), S + 0x34, i - 1, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x28c) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x24c), S + 0x4c, i - 1, tmp);
    }
    for (long i = 0; i < 7; i++) {
        *(long*)((char*)m_initVars + i * 4 + 0x2ac) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x24c), S + 0x64, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x2c8) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x24c), S + 0x80, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x354) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x24c), S + 0xa0, i, tmp);
    }
    *(long*)((char*)m_initVars + 0x3f0) = SCR_DataSetIdGet_C(m_scr, S + 0xb8);
    *(long*)((char*)m_initVars + 0x3f4) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x3f0), S + 0xd4, 0, tmp);
    *(long*)((char*)m_initVars + 0x430) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x3f0), S + 0xe8, 0, tmp);
    for (long i = 1; i < 8; i++) {
        *(long*)((char*)m_initVars + i * 4 + 0x3f4) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x3f0), S + 0xfc, i - 1, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x430) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x3f0), S + 0x118, i - 1, tmp);
    }
    for (long i = 0; i < 7; i++) {
        *(long*)((char*)m_initVars + i * 4 + 0x450) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x3f0), S + 0x134, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x46c) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x3f0), S + 0x154, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x488) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x3f0), S + 0x174, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x4a4) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x3f0), S + 0x194, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x4f8) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x3f0), S + 0x1b4, i, tmp);
    }
    *(long*)((char*)m_initVars + 0x594) = SCR_DataSetIdGet_C(m_scr, S + 0x1d4);
    *(long*)((char*)m_initVars + 0x598) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x594), S + 0x1f0, 0, tmp);
    *(long*)((char*)m_initVars + 0x5d4) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x594), S + 0x208, 0, tmp);
    for (long i = 1; i < 8; i++) {
        *(long*)((char*)m_initVars + i * 4 + 0x598) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x594), S + 0x21c, i - 1, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x5d4) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x594), S + 0x238, i - 1, tmp);
    }
    for (long i = 0; i < 7; i++) {
        *(long*)((char*)m_initVars + i * 4 + 0x5f4) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x594), S + 0x254, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x610) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x594), S + 0x274, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x62c) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x594), S + 0x294, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x648) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x594), S + 0x2b4, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x664) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x594), S + 0x2d4, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x680) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x594), S + 0x2f4, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x69c) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x594), S + 0x314, i, tmp);
    }
    *(long*)((char*)m_initVars + 0x738) = SCR_DataSetIdGet_C(m_scr, S + 0x334);
    *(long*)((char*)m_initVars + 0x73c) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x738), S + 0x350, 0, tmp);
    *(long*)((char*)m_initVars + 0x770) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x738), S + 0x360, 0, tmp);
    for (long i = 1; i < 7; i++) {
        *(long*)((char*)m_initVars + i * 4 + 0x73c) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x738), S + 0x370, i - 1, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x770) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x738), S + 0x388, i - 1, tmp);
    }
    for (long i = 0; i < 6; i++) {
        *(long*)((char*)m_initVars + i * 4 + 0x78c) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x738), S + 0x3a0, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x7a4) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x738), S + 0x3bc, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x7bc) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x738), S + 0x3d8, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x7d4) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x738), S + 0x3f4, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x7ec) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x738), S + 0x410, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x804) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x738), S + 0x42c, i, tmp);
    }
    *(long*)((char*)m_initVars + 0x88c) = SCR_DataSetIdGet_C(m_scr, S + 0x448);
    *(long*)((char*)m_initVars + 0x890) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x88c), S + 0x45c, 0, tmp);
    *(long*)((char*)m_initVars + 0x8c4) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x88c), S + 0x46c, 0, tmp);
    for (long i = 1; i < 7; i++) {
        *(long*)((char*)m_initVars + i * 4 + 0x890) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x88c), S + 0x47c, i - 1, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x8c4) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x88c), S + 0x494, i - 1, tmp);
    }
    for (long i = 0; i < 6; i++) {
        *(long*)((char*)m_initVars + i * 4 + 0x8e0) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x88c), S + 0x4ac, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x8f8) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x88c), S + 0x4c8, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x910) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x88c), S + 0x4e4, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x928) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x88c), S + 0x500, i, tmp);
    }
    *(long*)((char*)m_initVars + 0x9e0) = SCR_DataSetIdGet_C(m_scr, S + 0x51c);
    for (long i = 0; i < 8; i++) {
        *(long*)((char*)m_initVars + i * 4 + 0x9e4) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x9e0), S + 0x534, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x9e4) = FI_PLR()->PawnPlr_IsHiddenMoveUnlocked(i);
        *(long*)((char*)m_initVars + i * 4 + 0xa04) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x9e0), S + 0x548, i, tmp);
    }
    *(long*)((char*)m_initVars + 0xaa4) = SCR_DataSetIdGet_C(m_scr, S + 0x55c);
    for (long i = 0; i < 7; i++) {
        *(long*)((char*)m_initVars + i * 4 + 0xaac) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xaa4), S + 0x570, i, tmp);
    }
    *(long*)((char*)m_initVars + 0xb3c) = SCR_DataSetIdGet_C(m_scr, S + 0x584);
    *(long*)((char*)m_initVars + 0xb40) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xb3c), S + 0x598, 0, tmp);
    *(long*)((char*)m_initVars + 0xb7c) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xb3c), S + 0x5a8, 0, tmp);
    *(long*)((char*)m_initVars + 0xce0) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xb3c), S + 0x5b8, 0, tmp);
    for (long i = 1; i < 8; i++) {
        *(long*)((char*)m_initVars + i * 4 + 0xb40) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xb3c), S + 0x5c4, i - 1, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0xb7c) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xb3c), S + 0x5dc, i - 1, tmp);
    }
    for (long i = 0; i < 7; i++) {
        *(long*)((char*)m_initVars + i * 4 + 0xce4) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xb3c), S + 0x5f4, i, tmp);
    }
    for (long i = 0; i < 7; i++) {
        *(long*)((char*)m_initVars + i * 4 + 0xb9c) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xb3c), S + 0x608, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0xbb8) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xb3c), S + 0x620, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0xbd4) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xb3c), S + 0x638, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0xbf0) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xb3c), S + 0x650, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0xc0c) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xb3c), S + 0x668, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0xc28) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xb3c), S + 0x680, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0xc44) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xb3c), S + 0x698, i, tmp);
    }
    *(long*)((char*)m_initVars + 0xd70) = SCR_DataSetIdGet_C(m_scr, S + 0x6b0);
    *(long*)((char*)m_initVars + 0xd74) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xd70), S + 0x6c4, 0, tmp);
    *(long*)((char*)m_initVars + 0xdb0) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xd70), S + 0x6d4, 0, tmp);
    *(long*)((char*)m_initVars + 0xf14) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xd70), S + 0x6e4, 0, tmp);
    for (long i = 1; i < 8; i++) {
        *(long*)((char*)m_initVars + i * 4 + 0xd74) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xd70), S + 0x6f4, i - 1, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0xdb0) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xd70), S + 0x70c, i - 1, tmp);
    }
    for (long i = 0; i < 7; i++) {
        *(long*)((char*)m_initVars + i * 4 + 0xf18) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xd70), S + 0x724, i, tmp);
    }
    for (long i = 0; i < 7; i++) {
        *(long*)((char*)m_initVars + i * 4 + 0xdd0) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xd70), S + 0x738, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0xdec) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xd70), S + 0x754, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0xe08) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xd70), S + 0x770, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0xe24) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xd70), S + 0x78c, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0xe40) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xd70), S + 0x7a8, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0xe5c) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xd70), S + 0x7c4, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0xe78) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xd70), S + 0x7e0, i, tmp);
    }
    *(long*)((char*)m_initVars + 0xfa4) = SCR_DataSetIdGet_C(m_scr, S + 0x7f8);
    *(long*)((char*)m_initVars + 0xfa8) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xfa4), S + 0x80c, 0, tmp);
    *(long*)((char*)m_initVars + 0xfe4) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xfa4), S + 0x81c, 0, tmp);
    *(long*)((char*)m_initVars + 0x1148) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xfa4), S + 0x82c, 0, tmp);
    for (long i = 1; i < 8; i++) {
        *(long*)((char*)m_initVars + i * 4 + 0xfa8) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xfa4), S + 0x83c, i - 1, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0xfe4) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xfa4), S + 0x854, i - 1, tmp);
    }
    for (long i = 0; i < 7; i++) {
        *(long*)((char*)m_initVars + i * 4 + 0x114c) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xfa4), S + 0x86c, i, tmp);
    }
    for (long i = 0; i < 7; i++) {
        *(long*)((char*)m_initVars + i * 4 + 0x1004) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xfa4), S + 0x880, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x1020) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xfa4), S + 0x89c, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x103c) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xfa4), S + 0x8b8, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x1058) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xfa4), S + 0x8d4, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x1074) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xfa4), S + 0x8f0, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x1090) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xfa4), S + 0x90c, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x10ac) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0xfa4), S + 0x928, i, tmp);
    }
    *(long*)((char*)m_initVars + 0x11d8) = SCR_DataSetIdGet_C(m_scr, S + 0x940);
    *(long*)((char*)m_initVars + 0x11dc) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x11d8), S + 0x958, 0, tmp);
    *(long*)((char*)m_initVars + 0x1218) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x11d8), S + 0x96c, 0, tmp);
    *(long*)((char*)m_initVars + 0x137c) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x11d8), S + 0x980, 0, tmp);
    for (long i = 1; i < 8; i++) {
        *(long*)((char*)m_initVars + i * 4 + 0x11dc) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x11d8), S + 0x990, i - 1, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x1218) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x11d8), S + 0x9ac, i - 1, tmp);
    }
    for (long i = 0; i < 7; i++) {
        *(long*)((char*)m_initVars + i * 4 + 0x1380) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x11d8), S + 0x9c8, i, tmp);
    }
    for (long i = 0; i < 7; i++) {
        *(long*)((char*)m_initVars + i * 4 + 0x1238) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x11d8), S + 0x9e0, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x1254) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x11d8), S + 0x9fc, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x1270) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x11d8), S + 0xa18, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x128c) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x11d8), S + 0xa34, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x12a8) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x11d8), S + 0xa50, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x12c4) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x11d8), S + 0xa6c, i, tmp);
        *(long*)((char*)m_initVars + i * 4 + 0x12e0) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x11d8), S + 0xa88, i, tmp);
    }
    *(long*)((char*)m_initVars + 0x1414) = SCR_DataSetIdGet_C(m_scr, S + 0xaa4);
    for (long i = 0; i < 4; i++) {
        *(long*)((char*)m_initVars + i * 4 + 0x1428) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x1414), S + 0xac0, i, tmp);
    }
    *(long*)((char*)m_initVars + 0x1478) = SCR_DataSetIdGet_C(m_scr, S + 0xad0);
    for (long i = 0; i < 4; i++) {
        *(long*)((char*)m_initVars + i * 4 + 0x1480) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x1478), S + 0xae4, i, tmp);
    }
    *(long*)((char*)m_initVars + 0x14a0) = SCR_DataSetIdGet_C(m_scr, S + 0xaf4);
    for (long i = 0; i < 4; i++) {
        *(long*)((char*)m_initVars + i * 4 + 0x14b4) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x14a0), S + 0xb08, i, tmp);
    }
    *(long*)((char*)m_initVars + 0x14d4) = SCR_DataSetIdGet_C(m_scr, S + 0xb14);
    for (long i = 0; i < 6; i++) {
        *(long*)((char*)m_initVars + i * 4 + 0x14f0) = SCR_DataSetIntGet_C(m_scr, *(long*)((char*)m_initVars + 0x14d4), S + 0xb30, i, tmp);
    }

    RS2_ShopManager_Init();
    ((CheckPoint_LIB*)this)->Actor_UpdateDataFromLastCheckpoint(FI_ObjFromHandle(SCR_ObjMe_C()));
    return 0;
}

// RS2_ShopManager_Init__20RS2_ShopManager_libsFv (defined after its only caller ShopManager_FirstInit so it stays a call)
void RS2_ShopManager_libs::RS2_ShopManager_Init() {
    SCR2CPP_Context ctx(m_scr);
}

long RS2_ShopManager_libs::ShopManager_LastInit(ViD_tt_Stock_&) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)SCR_go_GetUniverseInit() + 0x13e68) != 0) {
        ((RS2_Spawner_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e68)))->Shop_Setup();
    }
    return 0;
}

long RS2_ShopManager_libs::TRIGGER_ShopManager_FirstInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_ShopManager_libs*)self)->ShopManager_FirstInit(stk);
}

long RS2_ShopManager_libs::TRIGGER_ShopManager_LastInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_ShopManager_libs*)self)->ShopManager_LastInit(stk);
}

void RS2_ShopManager_libs::RS2_ShopManager_Setup_StaticInit() {
    lbl_1_bss_AC8 = (unsigned long)LOA_pt_KeySearchRealAddress(0x7e304e9d, 0);
}

long RS2_ShopManager_libs::RS2_ShopManager_Setup_Init(SCR*) {
    return 0;
}

void RS2_ShopManager_libs::Reward_UnlockAll() {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 1; i <= 31; i++) {
        for (long j = 0; j <= 10; j++) {
            RS2_ShopManager_RewardUnLock(i, j);
        }
    }
}

void RS2_ShopManager_libs::Reward_UpgradeAllOwned() {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 1; i <= 31; i++) {
        for (long j = 0; j < 8; j++) {
            if (RS2_ShopManager_IsRewardOwned(i, 0)) {
                RS2_ShopManager_RewardObtain(i, j);
            }
        }
    }
}

void RS2_ShopManager_libs::Reward_BuyFK() {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 1; i <= 6; i++) {
        RS2_ShopManager_RewardObtain(0x11, i);
    }
}

void RS2_ShopManager_libs::Reward_BuyWeapons() {
    SCR2CPP_Context ctx(m_scr);
    RS2_ShopManager_RewardObtain(1, 0);
    RS2_ShopManager_RewardObtain(2, 0);
    RS2_ShopManager_RewardObtain(3, 0);
    RS2_ShopManager_RewardObtain(4, 0);
    RS2_ShopManager_RewardObtain(5, 0x3e7);
    RS2_ShopManager_RewardObtain(6, 0x3e7);
    RS2_ShopManager_RewardObtain(7, 0x3e7);
    RS2_ShopManager_RewardObtain(8, 0x3e7);
}

void RS2_ShopManager_libs::Reward_BuyPowers() {
    SCR2CPP_Context ctx(m_scr);
    RS2_ShopManager_RewardObtain(0xa, 0);
    RS2_ShopManager_RewardObtain(0xb, 0);
    RS2_ShopManager_RewardObtain(0xc, 0);
    RS2_ShopManager_RewardObtain(0xd, 0);
    RS2_ShopManager_RewardObtain(0xe, 0);
}

void RS2_ShopManager_libs::Reward_BuyHiddenMove() {
    SCR2CPP_Context ctx(m_scr);
    RS2_ShopManager_RewardObtain(0x16, 0);
    RS2_ShopManager_RewardObtain(0x17, 0);
    RS2_ShopManager_RewardObtain(0x18, 0);
    RS2_ShopManager_RewardObtain(0x19, 0);
    RS2_ShopManager_RewardObtain(0x1a, 0);
    RS2_ShopManager_RewardObtain(0x1b, 0);
    RS2_ShopManager_RewardObtain(0x1c, 0);
    RS2_ShopManager_RewardObtain(0x1d, 0);
}

