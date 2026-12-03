#include "ai2cpp/interfaces.h"
#include "ai2cpp/vector_ops.h"

extern unsigned long lbl_1_bss_AC0;
extern unsigned long lbl_1_bss_AC4;
extern unsigned long lbl_1_bss_AC8;
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);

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

void RS2_ShopManager_libs::RS2_ShopManager_Init() {
    SCR2CPP_Context ctx(m_scr);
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
    if (kind == 0) {
        *(long*)((char*)m_initVars + idx * 4 + 0xb40) = val;
    } else if (kind == 1) {
        *(long*)((char*)m_initVars + idx * 4 + 0xd74) = val;
    } else if (kind == 3) {
        *(long*)((char*)m_initVars + idx * 4 + 0x11dc) = val;
    } else if (kind == 2) {
        *(long*)((char*)m_initVars + idx * 4 + 0xfa8) = val;
    }
}

void RS2_ShopManager_libs::Reward_AmmoUnlock(long kind, long val) {
    SCR2CPP_Context ctx(m_scr);
    if (kind == 0) {
        *(long*)((char*)m_initVars + 0xce0) = val;
    } else if (kind == 1) {
        *(long*)((char*)m_initVars + 0xf14) = val;
    } else if (kind == 3) {
        *(long*)((char*)m_initVars + 0x137c) = val;
    } else if (kind == 2) {
        *(long*)((char*)m_initVars + 0x1148) = val;
    }
}

void RS2_ShopManager_libs::Reward_SpecialPowerUnlock(long kind, long idx, long val) {
    SCR2CPP_Context ctx(m_scr);
    if (kind == 0) {
        if (idx <= 7) *(long*)((char*)m_initVars + idx * 4 + 0x3f4) = val;
    } else if (kind == 1) {
        if (idx <= 7) *(long*)((char*)m_initVars + idx * 4 + 0x250) = val;
    } else if (kind == 2) {
        if (idx <= 7) *(long*)((char*)m_initVars + idx * 4 + 0x598) = val;
    } else if (kind == 3) {
        if (idx <= 6) *(long*)((char*)m_initVars + idx * 4 + 0x73c) = val;
    } else if (kind == 4) {
        if (idx <= 6) *(long*)((char*)m_initVars + idx * 4 + 0x890) = val;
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
    for (long i = 1; i <= 5; i++) {
        RS2_ShopManager_RewardObtain(0x11, i);
    }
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

