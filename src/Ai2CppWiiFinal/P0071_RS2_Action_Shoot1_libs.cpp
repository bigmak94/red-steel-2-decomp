#include "ai2cpp/interfaces.h"

class RS2_Action_Template_libs : public SCR2CPP_BaseModel {
public:
    char m_pad8[0x20];   // 0x8
    RS2_Action_Template_libs(SCR* scr);
    virtual ~RS2_Action_Template_libs();
    virtual void Action_Init();
    virtual void Action_NotifyNewAction(long);
    virtual void Action_NotifyNewIdle(long);
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual void Action_Reinit();
    virtual long Action_GetNextState();
    virtual long Action_GetInterruptingAction(long);
};

class RS2_Action_Template : public RS2_Action_Template_libs {
public:
    RS2_Action_Template(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Action_Template();
};

void* SCR_go_GetNativeObject(SCR* scr);

class RS2_PlayerController_libs {
public:
    void* PC_GetCamera();
    void PC_ResetComboCounter();
    long PC_IsIngredientRunnning();
};

class RS2_Weapon_libs : public virtual SCR2CPP_Root {
public:
    virtual void vslot_0();
    virtual void vslot_1();
    virtual void vslot_2();
    virtual void vslot_3();
    virtual void vslot_4();
    virtual void vslot_5();
    virtual void vslot_6();
    virtual void vslot_7();
    virtual void vslot_8();
    virtual void vslot_9();
    virtual void vslot_10();
    virtual void vslot_11();
    virtual void vslot_12();
    virtual void vslot_13();
    virtual void vslot_14();
    virtual void vslot_15();
    virtual void vslot_16();
    virtual void vslot_17();
    virtual void vslot_18();
    virtual void vslot_19();
    virtual void vslot_20();
    virtual void vslot_21();
    virtual void vslot_22();
    virtual void vslot_23();
    virtual void vslot_24();
    virtual void vslot_25();
    virtual void vslot_26();
    virtual void vslot_27();
    virtual void vslot_28();
    virtual void vslot_29();
    virtual void vslot_30();
    virtual void vslot_31();
    virtual void vslot_32();
    virtual void vslot_33();
    virtual void vslot_34();
    virtual void vslot_35();
    virtual void vslot_36();
    virtual void vslot_37();
    virtual void vslot_38();
    virtual void vslot_39();
    virtual void vslot_40();
    virtual void vslot_41();
    virtual void vslot_42();
    virtual void vslot_43();
    virtual void vslot_44();
    virtual void vslot_45();
    virtual void vslot_46();
    virtual void vslot_47();
    virtual void vslot_48();
    virtual void vslot_49();
    virtual void vslot_50(long);   // vptr+0xD0
    virtual void vslot_51();
    virtual void vslot_52();
    virtual void vslot_53();
    virtual void vslot_54();
    virtual void vslot_55();
    virtual void vslot_56();
    virtual long vslot_57();   // vptr+0xEC, no args
    virtual void vslot_58();
    virtual void vslot_59();
    virtual void vslot_60();
    virtual void vslot_61();
    virtual void vslot_62();
    virtual void vslot_63();
    virtual void vslot_64();
    virtual void vslot_65();
    virtual void vslot_66();
    virtual void vslot_67();
    virtual void vslot_68();
    virtual long vslot_69();   // vptr+0x11C, no args
    float Weapon_GetRateOfFire();
    long Weapon_IsAuto();
    long Weapon_GetNbBullet();
    long Weapon_GetCurrentBulletInMagazine();
};

class RS2_Pawn_Player_libs {
public:
    void* PawnPlr_GetGun();
    void PawnPlr_Play_WaitGun();
    long PawnPlr_IsShootFinished();
    void PawnPlr_Play_Rearm();
    void PawnPlr_ShootEnd();
    void PawnPlr_WMPMixOFF();
    void PawnPlr_DisplayGun(long);
    void PawnPlr_DisplaySword(long);
    long PawnPlr_IsGunActivated(long);
    void* PawnPlr_GetMagnumModifier();
    void* PawnPlr_GetShotgunModifier();
    void* PawnPlr_GetAssaultRifleModifier();
    void* PawnPlr_GetWinchesterModifier();
    long PawnPlr_GetMagnumInfiniteAmmoArea();
    void PawnPlr_GiveAmmo(long, long);
    long PawnPlr_GetGunType();
    void PawnPlr_ShootStart();
};

class RS2_Pawn_libs {
public:
    long Pawn_IsAnimFinished();
};

class RS2_Hud_libs {
public:
    void Hud_GunFire(long);
    void Hud_SetWeaponPanelIcon(long, long, long, long);
    void Hud_SetWeaponPanelText(long, long, long);
};

void* SCR_go_GetUniverseInit();

class RS2_Action_Shoot1_libs : public RS2_Action_Template {
public:
    void* m_vars;          // 0x28
    void* m_initVars;      // 0x2C
    void* m_staticVars;    // 0x30
    void* m_functions;     // 0x34
    RS2_Action_Shoot1_libs(SCR* scr);
    virtual ~RS2_Action_Shoot1_libs();
    virtual void Action_Init();
    virtual void Action_NotifyNewAction(long);
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual void Action_Reinit();
    virtual long Action_GetNextState();
    static void Shoot1_Functions_StaticInit();
    void* Shoot1_Functions_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

#define SH1_VAR(off) (*(long*)((char*)m_vars + (off)))
#define SH1_F(off) (*(float*)((char*)m_vars + (off)))
#define U_MGR(off) (*(void**)((char*)SCR_go_GetUniverseInit() + (off)))
#define U_PLAYER() ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)U_MGR(0x13e6c)))
#define U_HUD() ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)U_MGR(0x13e84)))
#define U_WEAPON(h) ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)(h)))
#define SH1_PLAYER() ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)SH1_VAR(0xe4)))
#define SH1_WEAPON(pl) ((RS2_Weapon_libs*)SCR_go_GetNativeObject((SCR*)(pl)->PawnPlr_GetGun()))

// Action_Init__22RS2_Action_Shoot1_libsFv
void RS2_Action_Shoot1_libs::Action_Init() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Init();
    SH1_VAR(0x1c) = 0;
    SH1_VAR(0x34) = 0x1c;
    SH1_VAR(0x28) = 2;
    SH1_VAR(0x20) = 0;
    SH1_VAR(0x40) = 0x1e;
    SH1_VAR(0x50) = 0x23;
    SH1_VAR(0x4c) = 0x1d;
    SH1_VAR(0x54) = 0x1d;
    SH1_VAR(0x60) = 2;
    SH1_VAR(0x64) = 0x29;
    SH1_VAR(0x84) = 0x13;
    SH1_VAR(0x70) = 0x2c;
    SH1_VAR(0x30) = 0x12;
    SH1_VAR(0x88) = 0x30;
    SH1_VAR(0x78) = 0x35;
    SH1_VAR(0xb0) = 3;
    SH1_VAR(0xb4) = 5;
    SH1_VAR(0x74) = 0x2d;
    SH1_VAR(0xec) = (long)((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)SH1_VAR(0xe8)))->PC_GetCamera();
}

// Action_bUpdate__22RS2_Action_Shoot1_libsFv
// NONMATCHING: 99.9% only r0/r4 swap of the two f4 flag loads (the L588 reload is forced volatile)
long RS2_Action_Shoot1_libs::Action_bUpdate() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_bUpdate();
    float rof = SH1_WEAPON(SH1_PLAYER())->Weapon_GetRateOfFire();
    long isAuto = SH1_WEAPON(SH1_PLAYER())->Weapon_IsAuto();
    long rv = SH1_WEAPON(SH1_PLAYER())->vslot_57();
    if (SH1_VAR(0xf4) == 0) {
        SH1_PLAYER()->PawnPlr_Play_WaitGun();
    }
    if (SH1_VAR(0xf4) != 0) {
        if (SH1_VAR(0x10) != 0x12 || rv == 0) goto L588;
    }
    if (SH1_VAR(0x10) == 3) goto L558;
    if (SH1_VAR(0x10) == 0x11) {
        if (isAuto != 0) goto L558;
    }
    if (SH1_VAR(0x10) != 0x12) goto L588;
    if (rv == 0) goto L588;
L558:
    if (SH1_F(0x18) >= rof) return 0;
    return 1;
L588:
    if (*(volatile long*)((char*)m_vars + 0xf4) == 0) {
        if (!(SH1_VAR(0x10) == -1 && SH1_VAR(0x14) != 9)) {
            if (SH1_F(0x18) > SH1_F(0x0)) return 0;
        }
    }
    if (SH1_VAR(0x10) == 0xc || SH1_VAR(0x10) == 0xe) return 0;
    if (SH1_VAR(0xf4) != 0) goto L678;
    if (SH1_VAR(0xfc) == 0) {
        SH1_VAR(0xfc) = SH1_PLAYER()->PawnPlr_IsShootFinished();
    }
    if (SH1_VAR(0xfc) == 0) goto L678;
    if (SH1_WEAPON(SH1_PLAYER())->vslot_69() == 0) goto L678;
    if (rv != 0) goto L678;
    if (SH1_VAR(0xf8) != 0) goto L678;
    SH1_VAR(0xf4) = 1;
    SH1_PLAYER()->PawnPlr_Play_Rearm();
L678:
    if (SH1_VAR(0xf4) == 0) goto L6BC;
    if (((RS2_Pawn_libs*)SCR_go_GetNativeObject((SCR*)SH1_VAR(0xe4)))->Pawn_IsAnimFinished() != 0) {
        SH1_VAR(0xf4) = 0;
        SH1_VAR(0xfc) = 1;
        SH1_VAR(0xf8) = 1;
    }
L6BC:
    if (SH1_VAR(0xfc) != 0) {
        if (SH1_VAR(0xf4) == 0) goto L6E4;
    }
    if (SH1_VAR(0xf0) == 0) goto L700;
L6E4:
    if (SH1_F(0x18) > rof) return 0;
L700:
    return 1;
}

// Action_OnEnter__22RS2_Action_Shoot1_libsFv
void RS2_Action_Shoot1_libs::Action_OnEnter() {
    SCR2CPP_Context ctx(m_scr);
    long r31;
    RS2_Action_Template_libs::Action_OnEnter();
    SH1_PLAYER()->PawnPlr_WMPMixOFF();
    SH1_PLAYER()->PawnPlr_Play_WaitGun();
    SH1_VAR(0xf4) = 0;
    r31 = 0;
    if (SH1_WEAPON(SH1_PLAYER())->Weapon_GetNbBullet() == 0) {
        if (SH1_WEAPON(SH1_PLAYER())->Weapon_GetCurrentBulletInMagazine() == 0) {
            r31 = 1;
        }
    }
    SH1_VAR(0xf0) = r31;
    if (SH1_VAR(0xf0) != 0) {
        r31 = 1;
        SH1_PLAYER()->PawnPlr_DisplayGun(1);
        SH1_PLAYER()->PawnPlr_DisplaySword(0);
        SH1_WEAPON(SH1_PLAYER())->vslot_50(0xb);
        U_HUD()->Hud_GunFire(1);
        if (U_PLAYER()->PawnPlr_IsGunActivated(0) != 0) {
            r31 = (U_WEAPON(U_PLAYER()->PawnPlr_GetMagnumModifier())->Weapon_GetNbBullet() == 0);
        }
        if (r31 != 0) {
            if (U_PLAYER()->PawnPlr_IsGunActivated(1) != 0) {
                r31 = (U_WEAPON(U_PLAYER()->PawnPlr_GetShotgunModifier())->Weapon_GetNbBullet() == 0);
            }
        }
        if (r31 != 0) {
            if (U_PLAYER()->PawnPlr_IsGunActivated(2) != 0) {
                r31 = (U_WEAPON(U_PLAYER()->PawnPlr_GetAssaultRifleModifier())->Weapon_GetNbBullet() == 0);
            }
        }
        if (r31 != 0) {
            if (U_PLAYER()->PawnPlr_IsGunActivated(3) != 0) {
                r31 = (U_WEAPON(U_PLAYER()->PawnPlr_GetWinchesterModifier())->Weapon_GetNbBullet() == 0);
            }
        }
        if (r31 != 0) {
            if (U_PLAYER()->PawnPlr_GetMagnumInfiniteAmmoArea() != 0) {
                U_PLAYER()->PawnPlr_GiveAmmo(0, 0x10);
                r31 = (U_PLAYER()->PawnPlr_GetGunType() == 0);
                U_HUD()->Hud_SetWeaponPanelIcon(0, 1, r31, 1);
                U_HUD()->Hud_SetWeaponPanelText(0, 1, 0x10);
            }
        }
    } else {
        SH1_PLAYER()->PawnPlr_ShootStart();
    }
}

// Action_GetNextState__22RS2_Action_Shoot1_libsFv
long RS2_Action_Shoot1_libs::Action_GetNextState() {
    SCR2CPP_Context ctx(m_scr);
    long old;
    long nxt;
    this->Action_Reinit();
    SH1_PLAYER()->PawnPlr_ShootEnd();
    if (SH1_VAR(0x10) != 6 && SH1_VAR(0x10) != 3 && SH1_VAR(0x14) != 0 && SH1_VAR(0x14) != 1) {
        ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)SH1_VAR(0xe8)))->PC_ResetComboCounter();
    }
    if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)SH1_VAR(0xe8)))->PC_IsIngredientRunnning() != 0) {
        return 0x30;
    }
    if (SH1_VAR(0x10) != 0x11) {
        SH1_WEAPON(SH1_PLAYER())->vslot_53();
    }
    if (SH1_VAR(0x10) != -1) {
        old = SH1_VAR(0x10);
        SH1_VAR(0x10) = -1;
        nxt = *(long*)((char*)m_vars + 0x1c + old * 4);
        return nxt;
    }
    if (SH1_WEAPON(SH1_PLAYER())->vslot_57() != 0) {
        if (SH1_WEAPON(SH1_PLAYER())->Weapon_GetNbBullet() != 0) {
            return SH1_VAR(0x64);
        }
        U_HUD()->Hud_GunFire(1);
    }
    return 0;
}

// Action_Reinit__22RS2_Action_Shoot1_libsFv
void RS2_Action_Shoot1_libs::Action_Reinit() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Reinit();
    SH1_VAR(0xfc) = 0;
    SH1_VAR(0xf8) = 0;
}

// Action_NotifyNewAction__22RS2_Action_Shoot1_libsFl
void RS2_Action_Shoot1_libs::Action_NotifyNewAction(long a) {
    SCR2CPP_Context ctx(m_scr);
    float rof = SH1_WEAPON(SH1_PLAYER())->Weapon_GetRateOfFire();
    if (a != -1) {
        if (((long*)((char*)m_vars + 0x1c))[a] != -1) {
            if (*(float*)((char*)m_vars + 0x18) >= rof - 0.2f) {
                long isAuto = SH1_WEAPON(SH1_PLAYER())->Weapon_IsAuto();
                if (a == 0x11 && isAuto) goto set;
                if (a == 0x11) goto end;
                set:
                SH1_VAR(0x10) = a;
                end:;
            }
        }
    }
}

// __ct__22RS2_Action_Shoot1_libsFP3SCR
RS2_Action_Shoot1_libs::RS2_Action_Shoot1_libs(SCR* scr) : RS2_Action_Template(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_functions = Shoot1_Functions_Init(scr);
}

// __dt__22RS2_Action_Shoot1_libsFv
RS2_Action_Shoot1_libs::~RS2_Action_Shoot1_libs() {
}

// StaticInit__22RS2_Action_Shoot1_libsFv
void RS2_Action_Shoot1_libs::StaticInit() {
    Shoot1_Functions_StaticInit();
}

// Init__22RS2_Action_Shoot1_libsFP3SCR
void RS2_Action_Shoot1_libs::Init(SCR* scr) {
    m_functions = Shoot1_Functions_Init(scr);
}

// Shoot1_Functions_StaticInit__22RS2_Action_Shoot1_libsFv
void RS2_Action_Shoot1_libs::Shoot1_Functions_StaticInit() {
}

// Shoot1_Functions_Init__22RS2_Action_Shoot1_libsFP3SCR
void* RS2_Action_Shoot1_libs::Shoot1_Functions_Init(SCR* scr) {
    return 0;
}
