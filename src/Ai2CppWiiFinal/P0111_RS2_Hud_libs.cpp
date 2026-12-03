#include "ai2cpp/interfaces.h"

void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
void MGM_SetIntProperty_C(long, long, long, long, long);
void MGM_SetStringProperty_C(long, long, long, char*, long);
void SCR_string2unichar_C(long* dst, char* src, long n);
void SCR_strformat_i_C(long* dst, long* src, long n, long v);
char* SCR_unichar2string_C(long* src);
void Debug_SetOutputNum(SCR* scr, object o, long v);
void Debug_TraceString(SCR* scr, object o, char* s);
void Debug_TraceEOL(SCR* scr, object o);
float TIME_GetDT_C();

struct ObjFromHandle : object {
    ObjFromHandle(void* h) { m_handle = h; }
};

class RS2_PlayerController_libs {
public:
    long PC_IsAnyGunAvalaible();
};

class RS2_Pawn_Player_libs {
public:
    SCR* PawnPlr_GetGun();
    long PawnPlr_GetGunType();
    long PawnPlr_IsCombatModeActive();
    long PawnPlr_IsGunActivated(long a);
    SCR* PawnPlr_GetMagnumModifier();
    SCR* PawnPlr_GetShotgunModifier();
    SCR* PawnPlr_GetWinchesterModifier();
    SCR* PawnPlr_GetAssaultRifleModifier();
};

class RS2_Weapon_libs {
public:
    long Weapon_GetBulletPerMagazine();
    long Weapon_GetCurrentBulletInMagazine();
    long Weapon_GetNbBullet();
};

class RS2_Hud_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0xC
    void* m_initVars;   // 0x10
    void* m_staticVars;   // 0x14
    char m_pad18[0x38];   // unknown members up to 0x50
    RS2_Hud_libs(SCR* scr);
    virtual ~RS2_Hud_libs();
    virtual long Hud_Tutorial_Spoiler_EQ();
    virtual long Hud_Tutorial_Spoiler_SW();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    static void Hud_Tutorials_StaticInit();
    long Hud_Tutorials_Init(SCR* scr);
    long Hud_GetHead(long a);
    void Hud_Enable(long v);
    void Hud_Pause(long v);
    void Hud_AmmoHide();
    void Hud_SetWeaponTimer(float t);
    void Hud_AmmoFadeIn();
    void Hud_AmmoFadeOut();
    void Hud_SetWeaponIcon(long a);
    void Hud_SetWeaponGauge(long a, long b);
    void Hud_SetWeaponPanelIcon(long a, long b, long c, long d);
    void Hud_SetWeaponPanelText(long a, long b, long c);
    void Hud_InitWeapon(long a);
    void Hud_InitWeapons();
    void Hud_SetWeapon(long a, long b);
    void Hud_OpenWeaponPanel();
    void Hud_SetAmmo(long a, long b, long c, long d);
    void Hud_ExtraAmmo(long a);
    void Hud_UpdateWeaponPanel();
    void Hud_UpdateWeaponHUD();
    void Hud_UpdateEnemyCounter(long n);
    void Hud_HitGiven();
    void Hud_DotGiven();
    void Hud_ShowLifeBars(long p, long q);
    void Hud_ExtraLife_Set(long v);
    void Hud_EmptyEnemyLifeBar();
    void Hud_AlertLife(long a);
    void Hud_LifeInit();
    void Hud_EnemyAlertLife(long a);
    void Hud_UpdateEnemyLifeDisplay(float f, long l);
    void Hud_EnemyHitGiven();
    void Hud_EnemyLifeInit();
    void Hud_UpdateEnemyArmorDisplay(long a, long b);
    void Hud_EnemyChange(float f, long l, long m);
    void Hud_DodgeStart(long a);
    void Hud_GunStandBy();
    void Hud_GunFire(long a);
    void Hud_GunIsEmpty();
    void Hud_GunReload();
    void Hud_EnemyArmorChange(long a, long b);
};

static unsigned long s_hudTut[7];

// NONMATCHING: 70% static block base register/scheduling differs from the bss label
void RS2_Hud_libs::Hud_Tutorials_StaticInit() {
    unsigned long* p = s_hudTut;
    p[0] = 0x07300e08;
    p[1] = 0x1b3185e3;
    p[2] = 0x100004cd;
    p[3] = 0x0b305e62;
    p[4] = 0x0b31d982;
    p[5] = 0x1b318688;
    p[6] = 0x0b305afe;
}

long RS2_Hud_libs::Hud_Tutorials_Init(SCR* scr) {
    return 0;
}

long RS2_Hud_libs::Hud_GetHead(long a) {
    SCR2CPP_Context ctx(m_scr);
    long r = a;
    switch (a) {
    case 4:
    case 24:
    case 25:
    case 26:
        r = 0x1;
        break;
    case 5:
    case 27:
    case 28:
    case 29:
        r = 0x2;
        break;
    case 6:
    case 36:
    case 37:
    case 38:
        r = 0x4;
        break;
    case 7:
    case 30:
    case 31:
    case 32:
        r = 0x5;
        break;
    case 8:
    case 33:
    case 34:
    case 35:
        r = 0x3;
        break;
    case 9:
        r = 0x6;
        break;
    case 10:
    case 39:
    case 40:
    case 41:
        r = 0xd;
        break;
    case 11:
    case 42:
    case 43:
    case 44:
        r = 0xe;
        break;
    case 12:
    case 51:
    case 52:
    case 53:
        r = 0x10;
        break;
    case 13:
    case 48:
    case 49:
    case 50:
        r = 0xf;
        break;
    case 14:
    case 45:
    case 46:
    case 47:
        r = 0x11;
        break;
    case 15:
        r = 0x12;
        break;
    case 16:
    case 54:
    case 55:
    case 56:
        r = 0x7;
        break;
    case 17:
    case 57:
    case 58:
    case 59:
        r = 0x8;
        break;
    case 18:
    case 66:
    case 67:
    case 68:
        r = 0xa;
        break;
    case 19:
    case 63:
    case 64:
    case 65:
        r = 0x9;
        break;
    case 20:
    case 60:
    case 61:
    case 62:
        r = 0xb;
        break;
    case 21:
    case 22:
        r = 0xc;
        break;
    case 127:
        r = 0x13;
        break;
    case 121:
        r = 0x14;
        break;
    }
    return r;
}

void RS2_Hud_libs::Hud_Enable(long v) {
    SCR2CPP_Context ctx(m_scr);
    if (v != *(long*)((char*)m_initVars + 0x14)) {
        *(long*)((char*)m_initVars + 0x14) = v;
    }
}

void RS2_Hud_libs::Hud_Pause(long v) {
    SCR2CPP_Context ctx(m_scr);
    if (v != 0) {
        *(long*)((char*)m_initVars + 0x10) = 0;
    } else {
        *(long*)((char*)m_initVars + 0x10) = 1;
    }
}

void RS2_Hud_libs::Hud_AmmoHide() {
    SCR2CPP_Context ctx(m_scr);
    MGM_SetIntProperty_C(0x80ae262d, 0x4d, 0, 0, 0);
    MGM_SetIntProperty_C(0x80ae262d, 0x4e, 0, 0, 0);
    *(long*)((char*)m_initVars + 0x68) = 0;
}

void RS2_Hud_libs::Hud_SetWeaponTimer(float t) {
    SCR2CPP_Context ctx(m_scr);
    *(float*)((char*)m_initVars + 0x4) = t;
}

void RS2_Hud_libs::Hud_AmmoFadeIn() {
    SCR2CPP_Context ctx(m_scr);
    if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject(
            *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e70)))->PC_IsAnyGunAvalaible() == 0) {
        return;
    }
    if (*(float*)((char*)m_initVars + 0x4) <= 0.0f) {
        if (*(long*)((char*)m_initVars + 0x68) == 0) {
            MGM_SetIntProperty_C(0x80ae262d, 0x4d, 0, 1, 0);
            MGM_SetIntProperty_C(0x80ae262d, 0x4e, 0, 1, 0);
            *(long*)((char*)m_initVars + 0x68) = 1;
        }
    }
    *(float*)((char*)m_initVars + 0x4) = 5.0f;
}

void RS2_Hud_libs::Hud_AmmoFadeOut() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0x68) != 0) {
        MGM_SetIntProperty_C(0x80ae262d, 0x4d, 0, 0xa, 0);
        MGM_SetIntProperty_C(0x80ae262d, 0x4e, 0, 1, 0);
        *(long*)((char*)m_initVars + 0x68) = 0;
    }
    *(float*)((char*)m_initVars + 0x4) = -1.0f;
}

void RS2_Hud_libs::Hud_SetWeaponIcon(long a) {
    SCR2CPP_Context ctx(m_scr);
    long v;
    switch (a) {
    case 0: v = 1; break;
    case 1: v = 2; break;
    case 3: v = 3; break;
    case 2: v = 4; break;
    default:
        Debug_SetOutputNum(m_scr, ObjFromHandle(m_obj), 0);
        Debug_TraceString(m_scr, ObjFromHandle(m_obj), "ERROR in Hud_SetWeaponIcon()");
        Debug_TraceEOL(m_scr, ObjFromHandle(m_obj));
        return;
    }
    MGM_SetIntProperty_C(0x46259ca4, 0x4d, 0, v, 0);
}

void RS2_Hud_libs::Hud_SetWeaponGauge(long a, long b) {
    SCR2CPP_Context ctx(m_scr);
    long id;
    long val;
    switch (a) {
    case 0:
    case 3:
        id = 0x7dfc9870;
        switch (b) {
        case 0: val = 100; break;
        case 1: val = 89; break;
        case 2: val = 76; break;
        case 3: val = 64; break;
        case 4: val = 51; break;
        case 5: val = 38; break;
        case 6: val = 25; break;
        case 7: val = 12; break;
        default: val = 0; break;
        }
        break;
    case 1:
        id = 0x41156174;
        switch (b) {
        case 0: val = 100; break;
        case 1: val = 51; break;
        default: val = 0; break;
        }
        break;
    default:
        id = 0xfd47dc19;
        long per = ((RS2_Weapon_libs*)SCR_go_GetNativeObject(
            ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(
                *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetGun()))->Weapon_GetBulletPerMagazine();
        val = 100 - (b * 100) / per;
        break;
    }
    MGM_SetIntProperty_C(0x7dfc9870, 0x4d, 0, 0x64, 0);
    MGM_SetIntProperty_C(0x41156174, 0x4d, 0, 0x64, 0);
    MGM_SetIntProperty_C(0xfd47dc19, 0x4d, 0, 0x64, 0);
    MGM_SetIntProperty_C(id, 0x4d, 0, val, 0);
}

void RS2_Hud_libs::Hud_SetWeaponPanelIcon(long a, long b, long c, long d) {
    SCR2CPP_Context ctx(m_scr);
    long id;
    switch (a) {
    case 0: id = 0x631200d6; break;
    case 1: id = 0xfa1b516c; break;
    case 3: id = 0x8d1c61fa; break;
    case 2: id = 0x1378f459; break;
    default:
        Debug_SetOutputNum(m_scr, ObjFromHandle(m_obj), 0);
        Debug_TraceString(m_scr, ObjFromHandle(m_obj), "ERROR in Hud_SetWeaponPanelIcon()");
        Debug_TraceEOL(m_scr, ObjFromHandle(m_obj));
        return;
    }
    if (b == 0) {
        MGM_SetIntProperty_C(id, 0x4d, 0, 0, 0);
    } else if (d != 0) {
        if (c != 0) {
            MGM_SetIntProperty_C(id, 0x4d, 0, 0x33, 0);
        } else {
            MGM_SetIntProperty_C(id, 0x4d, 0, 0xd, 0);
        }
    } else {
        if (c != 0) {
            MGM_SetIntProperty_C(id, 0x4d, 0, 0x1e, 0);
        } else {
            MGM_SetIntProperty_C(id, 0x4d, 0, 1, 0);
        }
    }
}

void RS2_Hud_libs::Hud_SetWeaponPanelText(long a, long b, long c) {
    SCR2CPP_Context ctx(m_scr);
    long buf18[3];
    long buf14[1];
    long id;
    long val;
    switch (a) {
    case 0:
        id = 0x586d8b41;
        val = 0x5a634779;
        break;
    case 1:
        id = 0xc164dafb;
        val = 0xc36a16c3;
        break;
    case 3:
        id = 0xb663ea6d;
        val = 0xb46d2655;
        break;
    case 2:
        id = 0x28077fce;
        val = 0x2a09b3f6;
        break;
    default:
        Debug_SetOutputNum(m_scr, ObjFromHandle(m_obj), 0);
        Debug_TraceString(m_scr, ObjFromHandle(m_obj), "ERROR in Hud_SetWeaponPanelText()");
        Debug_TraceEOL(m_scr, ObjFromHandle(m_obj));
        return;
    }
    SCR_string2unichar_C(buf18, "            ", 3);
    SCR_string2unichar_C(buf14, "%d", 1);
    if (b == 0) {
        if (c == 0) {
            MGM_SetIntProperty_C(id, 0x4d, 0, 0, 0);
        } else {
            MGM_SetIntProperty_C(id, 0x4d, 0, 0, 0);
            SCR_strformat_i_C(buf18, buf14, 3, c);
        }
    } else {
        MGM_SetIntProperty_C(id, 0x4d, 0, (c == 0) ? 1 : 0x14, 0);
        SCR_strformat_i_C(buf18, buf14, 3, c);
    }
    MGM_SetStringProperty_C(val, 0x15, 0, SCR_unichar2string_C(buf18), 0);
}

// NONMATCHING: 96% extra epilogue branch layout around the early exit
void RS2_Hud_libs::Hud_InitWeapon(long a) {
    SCR2CPP_Context ctx(m_scr);
    long isCur = (((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(
        *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetGunType() == a);
    SCR* mod;
    switch (a) {
    case 0:
        mod = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(
            *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetMagnumModifier();
        break;
    case 1:
        mod = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(
            *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetShotgunModifier();
        break;
    case 3:
        mod = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(
            *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetWinchesterModifier();
        break;
    case 2:
        mod = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(
            *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetAssaultRifleModifier();
        break;
    }
    if (mod != 0) {
        long cur = ((RS2_Weapon_libs*)SCR_go_GetNativeObject(mod))->Weapon_GetCurrentBulletInMagazine();
        long total = cur + ((RS2_Weapon_libs*)SCR_go_GetNativeObject(mod))->Weapon_GetNbBullet();
        long hasAny = (total != 0);
        if (isCur) {
            Hud_SetWeaponIcon(a);
            Hud_SetWeaponGauge(a, cur);
            *(long*)((char*)m_initVars + 0x8c0) = a;
        }
        long act = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(
            *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_IsGunActivated(a);
        Hud_SetWeaponPanelIcon(a, act, isCur, hasAny);
        act = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(
            *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_IsGunActivated(a);
        Hud_SetWeaponPanelText(a, act, total);

    }
}

void RS2_Hud_libs::Hud_InitWeapons() {
    SCR2CPP_Context ctx(m_scr);
    Hud_InitWeapon(0);
    Hud_InitWeapon(1);
    Hud_InitWeapon(3);
    Hud_InitWeapon(2);
}

void RS2_Hud_libs::Hud_SetWeapon(long a, long b) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0x14) != 0 && *(long*)((char*)m_initVars + 0x6c) != 0) {
        SCR* mod;
        if (*(long*)((char*)m_initVars + 0x8c0) != -1) {
            switch (*(long*)((char*)m_initVars + 0x8c0)) {
            case 0:
                mod = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(
                    *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetMagnumModifier();
                break;
            case 1:
                mod = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(
                    *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetShotgunModifier();
                break;
            case 3:
                mod = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(
                    *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetWinchesterModifier();
                break;
            case 2:
                mod = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(
                    *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetAssaultRifleModifier();
                break;
            }
            long nb = ((RS2_Weapon_libs*)SCR_go_GetNativeObject(mod))->Weapon_GetNbBullet();
            long c2 = ((RS2_Weapon_libs*)SCR_go_GetNativeObject(mod))->Weapon_GetCurrentBulletInMagazine();
            long total = c2 + nb;
            Hud_SetWeaponPanelIcon(*(long*)((char*)m_initVars + 0x8c0), 1, 0, (total != 0));
        }
        switch (a) {
        case 0:
            mod = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(
                *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetMagnumModifier();
            break;
        case 1:
            mod = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(
                *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetShotgunModifier();
            break;
        case 3:
            mod = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(
                *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetWinchesterModifier();
            break;
        case 2:
            mod = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(
                *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetAssaultRifleModifier();
            break;
        }
        Hud_SetWeaponIcon(a);
        long cur2 = ((RS2_Weapon_libs*)SCR_go_GetNativeObject(mod))->Weapon_GetCurrentBulletInMagazine();
        Hud_SetWeaponGauge(a, cur2);
        Hud_SetWeaponPanelIcon(a, 1, 1, b);
        *(long*)((char*)m_initVars + 0x8c0) = a;
        if (*(float*)((char*)m_initVars + 0x8c4) <= 0.0f) {
            MGM_SetIntProperty_C(0x4727e7fa, 0x4d, 0, 0xa, 0);
        }
        *(float*)((char*)m_initVars + 0x8c4) = 3.0f;
    }
}

void RS2_Hud_libs::Hud_OpenWeaponPanel() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0x68) == 0) {
        MGM_SetIntProperty_C(0x80ae262d, 0x4d, 0, 1, 0);
        MGM_SetIntProperty_C(0x80ae262d, 0x4e, 0, 1, 0);
        *(long*)((char*)m_initVars + 0x68) = 1;
    }
    if (*(float*)((char*)m_initVars + 0x8c4) <= 0.0f) {
        MGM_SetIntProperty_C(0x4727e7fa, 0x4d, 0, 0xa, 0);
    }
    *(float*)((char*)m_initVars + 0x8c4) = 3.0f;
}

// NONMATCHING: 98% cur-weapon compare scheduling
void RS2_Hud_libs::Hud_SetAmmo(long a, long b, long c, long d) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0x14) != 0 && *(long*)((char*)m_initVars + 0x6c) != 0) {
        long gt = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(
            *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetGunType();
        if (d == 0) {
            Hud_AmmoFadeIn();
        }
        long r26 = ((gt - *(long*)((char*)m_initVars + 0x8c0)) == 0);
        if ((gt - *(long*)((char*)m_initVars + 0x8c0)) != 0) {
            r26 = ((c - *(long*)((char*)m_initVars + 0x8c0)) == 0);
        }
        long total = a + b;
        long r25 = (total != 0);
        if (r26 == 0 || r25 == 0) {
            if (c == -1) {
                Hud_SetWeaponPanelIcon(gt, 1, r26, r25);
            } else {
                long act = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(
                    *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_IsGunActivated(c);
                Hud_SetWeaponPanelIcon(c, act, r26, r25);
            }
        }
        if (c == -1) {
            if (r26 != 0) {
                Hud_SetWeaponGauge(gt, a);
            }
            Hud_SetWeaponPanelText(gt, 1, total);
        } else {
            if (r26 != 0) {
                Hud_SetWeaponGauge(gt, a);
            }
            long act = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(
                *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_IsGunActivated(c);
            Hud_SetWeaponPanelText(c, act, total);
        }
    }
}

void RS2_Hud_libs::Hud_ExtraAmmo(long a) {
    SCR2CPP_Context ctx(m_scr);
    long gt = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(
        *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_GetGunType();
    long eq = ((gt - a) == 0);
    if (*(long*)((char*)m_initVars + 0x14) != 0 && eq != 0) {
        MGM_SetIntProperty_C(0x1bebcc38, 0x4d, 0, 0x3c, 0);
        MGM_SetIntProperty_C(0x1bebcc38, 0x4e, 0, 1, 0);
    }
    long act = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(
        *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_IsGunActivated(a);
    long id;
    switch (a) {
    case 0: id = 0x631200d6; break;
    case 1: id = 0xfa1b516c; break;
    case 3: id = 0x8d1c61fa; break;
    case 2: id = 0x1378f459; break;
    default:
        Debug_SetOutputNum(m_scr, ObjFromHandle(m_obj), 0);
        Debug_TraceString(m_scr, ObjFromHandle(m_obj), "ERROR in Hud_SetWeaponPanelIcon()");
        Debug_TraceEOL(m_scr, ObjFromHandle(m_obj));
        return;
    }
    if (eq != 0) {
        MGM_SetIntProperty_C(id, 0x4d, 0, 0x1f, 0);
    } else if (act != 0) {
        MGM_SetIntProperty_C(id, 0x4d, 0, 2, 0);
    }
}

void RS2_Hud_libs::Hud_UpdateWeaponPanel() {
    SCR2CPP_Context ctx(m_scr);
    if (*(float*)((char*)m_initVars + 0x8c4) > 0.0f) {
        float dt = TIME_GetDT_C();
        *(float*)((char*)m_initVars + 0x8c4) = *(float*)((char*)m_initVars + 0x8c4) - dt;
        if (*(float*)((char*)m_initVars + 0x8c4) <= 0.0f) {
            MGM_SetIntProperty_C(0x4727e7fa, 0x4d, 0, 0x1e, 0);
            MGM_SetIntProperty_C(0x4727e7fa, 0x4e, 0, 1, 0);
        }
    }
}

void RS2_Hud_libs::Hud_UpdateWeaponHUD() {
    SCR2CPP_Context ctx(m_scr);
    if (*(float*)((char*)m_initVars + 0x4) > 0.0f) {
        if (((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(
                *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_IsCombatModeActive() == 0) {
            float dt = TIME_GetDT_C();
            *(float*)((char*)m_initVars + 0x4) = *(float*)((char*)m_initVars + 0x4) - dt;
            if (*(float*)((char*)m_initVars + 0x4) <= 0.0f) {
                Hud_AmmoFadeOut();
            }
        }
    }
}

void RS2_Hud_libs::Hud_UpdateEnemyCounter(long n) {
    SCR2CPP_Context ctx(m_scr);
    MGM_SetIntProperty_C(0xae527291, 0x4d, 0, 1, 0);
    if (n >= 0) {
        long buf12[3];
        long buf8[1];
        SCR_string2unichar_C(buf12, "            ", 3);
        SCR_string2unichar_C(buf8, "%d", 1);
        SCR_strformat_i_C(buf12, buf8, 3, n);
        MGM_SetStringProperty_C(0x27ba2cd4, 0x15, 0, SCR_unichar2string_C(buf12), 0);
    } else {
        MGM_SetStringProperty_C(0x27ba2cd4, 0x15, 0, "?", 0);
    }
}

void RS2_Hud_libs::Hud_HitGiven() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0x14) != 0) {
        MGM_SetIntProperty_C(0x54e6f830, 0x4d, 0, 1, 0);
        MGM_SetIntProperty_C(0x54e6f830, 0x4e, 0, 1, 0);
    }
}

void RS2_Hud_libs::Hud_DotGiven() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0x14) != 0) {
        if (*(long*)((char*)m_initVars + 0x50) == 0) {
            MGM_SetIntProperty_C(0x0ba6a6d2, 0x4d, 0, 2, 0);
            *(long*)((char*)m_initVars + 0x50) = 1;
        } else {
            MGM_SetIntProperty_C(0x0ba6a6d2, 0x4d, 0, 1, 0);
            *(long*)((char*)m_initVars + 0x50) = 0;
        }
    }
}

void RS2_Hud_libs::Hud_ShowLifeBars(long p, long q) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0x14) != 0) {
        if (p != 0 && *(long*)((char*)m_initVars + 0x38) == 0) {
            MGM_SetIntProperty_C(0x5637b81c, 0x4d, 0, 1, 0);
            MGM_SetIntProperty_C(0x5637b81c, 0x4e, 0, 1, 0);
            *(long*)((char*)m_initVars + 0x38) = 1;
        } else if (p == 0 && *(long*)((char*)m_initVars + 0x38) != 0) {
            MGM_SetIntProperty_C(0x5637b81c, 0x4d, 0, 0x14, 0);
            MGM_SetIntProperty_C(0x5637b81c, 0x4e, 0, 1, 0);
            *(long*)((char*)m_initVars + 0x38) = 0;
        }
        if (p != 0 && *(long*)((char*)m_initVars + 0x3c) == 0) {
            MGM_SetIntProperty_C(0x5ecd3e26, 0x4d, 0, 1, 0);
            MGM_SetIntProperty_C(0x5ecd3e26, 0x4e, 0, 1, 0);
            *(long*)((char*)m_initVars + 0x3c) = 1;
            *(float*)((char*)m_initVars + 0x40) = 1.0f;
            if (q == -1) {
                MGM_SetIntProperty_C(0x48b8a85d, 0x4d, 0, 0x64, 0);
                MGM_SetIntProperty_C(0xf1cbf804, 0x4d, 0, 0x64, 0);
                MGM_SetIntProperty_C(0xc974b8cd, 0x4d, 0, 0, 0);
                MGM_SetIntProperty_C(0x406638e8, 0x4d, 0, 0, 0);
                *(float*)((char*)m_initVars + 0x54) = 0.0f;
                *(float*)((char*)m_initVars + 0x4c) = 0.0f;
            } else {
                MGM_SetIntProperty_C(0x48b8a85d, 0x4d, 0, 0, 0);
                MGM_SetIntProperty_C(0x406638e8, 0x4d, 0, 0, 0);
                MGM_SetIntProperty_C(0x406638e8, 0x4e, 0, 0, 0);
                MGM_SetIntProperty_C(0xf1cbf804, 0x4d, 0, 0, 0);
                long head = Hud_GetHead(q);
                MGM_SetIntProperty_C(0xc974b8cd, 0x4d, 0, head, 0);
                *(float*)((char*)m_initVars + 0x54) = 1.0f;
                *(float*)((char*)m_initVars + 0x4c) = 1.0f;
            }
        } else if (p == 0 && *(long*)((char*)m_initVars + 0x3c) != 0) {
            MGM_SetIntProperty_C(0x5ecd3e26, 0x4d, 0, 0x14, 0);
            MGM_SetIntProperty_C(0x5ecd3e26, 0x4e, 0, 1, 0);
            *(long*)((char*)m_initVars + 0x3c) = 0;
        }
    }
    if (*(long*)((char*)m_initVars + 0x28) != -1) {
        Hud_ExtraLife_Set(*(long*)((char*)m_initVars + 0x28));
        *(long*)((char*)m_initVars + 0x28) = -1;
    }
}

void RS2_Hud_libs::Hud_EmptyEnemyLifeBar() {
    SCR2CPP_Context ctx(m_scr);
    MGM_SetIntProperty_C(0x48b8a85d, 0x4d, 0, 0x64, 0);
    MGM_SetIntProperty_C(0xf1cbf804, 0x4d, 0, 0x64, 0);
    MGM_SetIntProperty_C(0xc974b8cd, 0x4d, 0, 0, 0);
    MGM_SetIntProperty_C(0x406638e8, 0x4d, 0, 0, 0);
    MGM_SetIntProperty_C(0xb29e3612, 0x4d, 0, 0, 0);
    *(float*)((char*)m_initVars + 0x54) = 0.0f;
    *(float*)((char*)m_initVars + 0x4c) = 0.0f;
}

void RS2_Hud_libs::Hud_AlertLife(long a) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0x14) != 0) {
        if (a != 0) {
            MGM_SetIntProperty_C(0xee58fbfb, 0x4d, 0, 1, 0);
            MGM_SetIntProperty_C(0xee58fbfb, 0x4e, 0, 1, 0);
        } else {
            MGM_SetIntProperty_C(0xee58fbfb, 0x4d, 0, 0, 0);
            MGM_SetIntProperty_C(0xee58fbfb, 0x4e, 0, 0, 0);
        }
    }
}

void RS2_Hud_libs::Hud_LifeInit() {
    SCR2CPP_Context ctx(m_scr);
    MGM_SetIntProperty_C(0x5637b81c, 0x4d, 0, 0, 0);
    MGM_SetIntProperty_C(0x5637b81c, 0x4e, 0, 0, 0);
    *(long*)((char*)m_initVars + 0x38) = 0;
    MGM_SetIntProperty_C(0xee58fbfb, 0x4d, 0, 0, 0);
    MGM_SetIntProperty_C(0xee58fbfb, 0x4e, 0, 0, 0);
    MGM_SetIntProperty_C(0x54e6f830, 0x4d, 0, 0, 0);
    MGM_SetIntProperty_C(0x54e6f830, 0x4e, 0, 0, 0);
    MGM_SetIntProperty_C(0x28202c45, 0x4d, 0, 0, 0);
    MGM_SetIntProperty_C(0x28202c45, 0x4e, 0, 0, 0);
    Hud_UpdateEnemyCounter(0);
}

void RS2_Hud_libs::Hud_EnemyAlertLife(long a) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0x14) != 0) {
        if (a != 0) {
            MGM_SetIntProperty_C(0x406638e8, 0x4d, 0, 1, 0);
            MGM_SetIntProperty_C(0x406638e8, 0x4e, 0, 1, 0);
        } else {
            MGM_SetIntProperty_C(0x406638e8, 0x4d, 0, 0, 0);
            MGM_SetIntProperty_C(0x406638e8, 0x4e, 0, 0, 0);
        }
    }
}

// NONMATCHING: 99% constant load register allocation
void RS2_Hud_libs::Hud_UpdateEnemyLifeDisplay(float f, long l) {
    SCR2CPP_Context ctx(m_scr);
    MGM_SetIntProperty_C(0x48b8a85d, 0x4d, 0, 100 - (long)(100.0f * f), 0);
    long head = Hud_GetHead(l);
    MGM_SetIntProperty_C(0xc974b8cd, 0x4d, 0, head, 0);
    *(float*)((char*)m_initVars + 0x4c) = f;
    *(float*)((char*)m_initVars + 0x40) = 0.5f;
    *(long*)((char*)m_initVars + 0x60) = 1;
    *(long*)((char*)m_initVars + 0x48) = 0;
    if (f <= 0.0f) {
        ((RS2_Hud_libs*)SCR_go_GetNativeObject(
            *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_EnemyAlertLife(0);
        MGM_SetIntProperty_C(0xc974b8cd, 0x4d, 0, 0, 0);
        MGM_SetIntProperty_C(0xcc238e71, 0x4d, 0, 1, 0);
    }
}

// NONMATCHING: 95% switch layout of the (b-5) range test and loop
void RS2_Hud_libs::Hud_UpdateEnemyArmorDisplay(long a, long b) {
    SCR2CPP_Context ctx(m_scr);
    long d = *(long*)((char*)m_initVars + 0x5c) - a;
    if (d != 0) {
        long k = b - 5;
        for (long i = a + d; i > a; i--) {
            if ((unsigned long)k > 1) {
                if (b == 3) {
                    switch (i) {
                    case 1: MGM_SetIntProperty_C(0x0eb27f50, 0x4d, 0, 0x33, 0); break;
                    case 2: MGM_SetIntProperty_C(0x97bb2eea, 0x4d, 0, 0x33, 0); break;
                    case 3: MGM_SetIntProperty_C(0xe0bc1e7c, 0x4d, 0, 0x33, 0); break;
                    }
                } else if (b == 4) {
                    switch (i) {
                    case 1: MGM_SetIntProperty_C(0x0eb27f50, 0x4d, 0, 0x33, 0); break;
                    case 2: MGM_SetIntProperty_C(0x0eb27f50, 0x4d, 0, 0x33, 0); break;
                    case 3: MGM_SetIntProperty_C(0x97bb2eea, 0x4d, 0, 0x33, 0); break;
                    case 4: MGM_SetIntProperty_C(0xe0bc1e7c, 0x4d, 0, 0x33, 0); break;
                    }
                }
            } else {
                switch (i) {
                case 1: MGM_SetIntProperty_C(0x0eb27f50, 0x4d, 0, 0x33, 0); break;
                case 2: MGM_SetIntProperty_C(0x97bb2eea, 0x4d, 0, 0x33, 0); break;
                case 3: MGM_SetIntProperty_C(0xe0bc1e7c, 0x4d, 0, 0x33, 0); break;
                case 4: MGM_SetIntProperty_C(0x0eb27f50, 0x4d, 0, 0xa, 0); break;
                case 5: MGM_SetIntProperty_C(0x97bb2eea, 0x4d, 0, 0xa, 0); break;
                case 6: MGM_SetIntProperty_C(0xe0bc1e7c, 0x4d, 0, 0xa, 0); break;
                }
            }
        }
        *(long*)((char*)m_initVars + 0x5c) = a;
    }
}

void RS2_Hud_libs::Hud_EnemyHitGiven() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0x14) != 0) {
        MGM_SetIntProperty_C(0xb29e3612, 0x4d, 0, 1, 0);
        MGM_SetIntProperty_C(0xb29e3612, 0x4e, 0, 1, 0);
    }
}

void RS2_Hud_libs::Hud_EnemyChange(float f, long l, long m) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0x14) != 0) {
        *(long*)((char*)m_initVars + 0x60) = 0;
        *(long*)((char*)m_initVars + 0x48) = 0;
        MGM_SetIntProperty_C(0x48b8a85d, 0x4d, 0, 100 - (long)(100.0f * f), 0);
        long head = Hud_GetHead(l);
        MGM_SetIntProperty_C(0xc974b8cd, 0x4d, 0, head, 0);
        *(float*)((char*)m_initVars + 0x54) = f;
        *(float*)((char*)m_initVars + 0x4c) = f;
        MGM_SetIntProperty_C(0xf1cbf804, 0x4d, 0, 100 - (long)(100.0f * *(float*)((char*)m_initVars + 0x54)), 0);
        if (m != 0) {
            MGM_SetIntProperty_C(0x406638e8, 0x4d, 0, 1, 0);
            MGM_SetIntProperty_C(0x406638e8, 0x4e, 0, 1, 0);
        } else {
            MGM_SetIntProperty_C(0x406638e8, 0x4d, 0, 0, 0);
            MGM_SetIntProperty_C(0x406638e8, 0x4e, 0, 0, 0);
        }
    }
}

void RS2_Hud_libs::Hud_EnemyArmorChange(long a, long b) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 0x5c) = a;
    switch (b) {
    case 3:
        switch (a) {
        case 0:
            MGM_SetIntProperty_C(0x0eb27f50, 0x4d, 0, 0x0, 0);
            MGM_SetIntProperty_C(0x97bb2eea, 0x4d, 0, 0x0, 0);
            MGM_SetIntProperty_C(0xe0bc1e7c, 0x4d, 0, 0x0, 0);
            break;
        case 1:
            MGM_SetIntProperty_C(0x0eb27f50, 0x4d, 0, 0x26, 0);
            MGM_SetIntProperty_C(0x97bb2eea, 0x4d, 0, 0x0, 0);
            MGM_SetIntProperty_C(0xe0bc1e7c, 0x4d, 0, 0x0, 0);
            break;
        case 2:
            MGM_SetIntProperty_C(0x0eb27f50, 0x4d, 0, 0x26, 0);
            MGM_SetIntProperty_C(0x97bb2eea, 0x4d, 0, 0x26, 0);
            MGM_SetIntProperty_C(0xe0bc1e7c, 0x4d, 0, 0x0, 0);
            break;
        case 3:
            MGM_SetIntProperty_C(0x0eb27f50, 0x4d, 0, 0x26, 0);
            MGM_SetIntProperty_C(0x97bb2eea, 0x4d, 0, 0x26, 0);
            MGM_SetIntProperty_C(0xe0bc1e7c, 0x4d, 0, 0x26, 0);
            break;
        }
        break;
    case 4:
        switch (a) {
        case 0:
        case 1:
            MGM_SetIntProperty_C(0x0eb27f50, 0x4d, 0, 0x0, 0);
            MGM_SetIntProperty_C(0x97bb2eea, 0x4d, 0, 0x0, 0);
            MGM_SetIntProperty_C(0xe0bc1e7c, 0x4d, 0, 0x0, 0);
            break;
        case 2:
            MGM_SetIntProperty_C(0x0eb27f50, 0x4d, 0, 0x26, 0);
            MGM_SetIntProperty_C(0x97bb2eea, 0x4d, 0, 0x0, 0);
            MGM_SetIntProperty_C(0xe0bc1e7c, 0x4d, 0, 0x0, 0);
            break;
        case 3:
            MGM_SetIntProperty_C(0x0eb27f50, 0x4d, 0, 0x26, 0);
            MGM_SetIntProperty_C(0x97bb2eea, 0x4d, 0, 0x26, 0);
            MGM_SetIntProperty_C(0xe0bc1e7c, 0x4d, 0, 0x0, 0);
            break;
        case 4:
            MGM_SetIntProperty_C(0x0eb27f50, 0x4d, 0, 0x26, 0);
            MGM_SetIntProperty_C(0x97bb2eea, 0x4d, 0, 0x26, 0);
            MGM_SetIntProperty_C(0xe0bc1e7c, 0x4d, 0, 0x26, 0);
            break;
        }
        break;
    case 5:
    case 6:
        switch (a) {
        case 0:
            MGM_SetIntProperty_C(0x0eb27f50, 0x4d, 0, 0x0, 0);
            MGM_SetIntProperty_C(0x97bb2eea, 0x4d, 0, 0x0, 0);
            MGM_SetIntProperty_C(0xe0bc1e7c, 0x4d, 0, 0x0, 0);
            break;
        case 1:
            MGM_SetIntProperty_C(0x0eb27f50, 0x4d, 0, 0x26, 0);
            MGM_SetIntProperty_C(0x97bb2eea, 0x4d, 0, 0x0, 0);
            MGM_SetIntProperty_C(0xe0bc1e7c, 0x4d, 0, 0x0, 0);
            break;
        case 2:
            MGM_SetIntProperty_C(0x0eb27f50, 0x4d, 0, 0x1, 0);
            MGM_SetIntProperty_C(0x97bb2eea, 0x4d, 0, 0x0, 0);
            MGM_SetIntProperty_C(0xe0bc1e7c, 0x4d, 0, 0x0, 0);
            break;
        case 3:
            MGM_SetIntProperty_C(0x0eb27f50, 0x4d, 0, 0x1, 0);
            MGM_SetIntProperty_C(0x97bb2eea, 0x4d, 0, 0x26, 0);
            MGM_SetIntProperty_C(0xe0bc1e7c, 0x4d, 0, 0x0, 0);
            break;
        case 4:
            MGM_SetIntProperty_C(0x0eb27f50, 0x4d, 0, 0x1, 0);
            MGM_SetIntProperty_C(0x97bb2eea, 0x4d, 0, 0x1, 0);
            MGM_SetIntProperty_C(0xe0bc1e7c, 0x4d, 0, 0x0, 0);
            break;
        case 5:
            MGM_SetIntProperty_C(0x0eb27f50, 0x4d, 0, 0x1, 0);
            MGM_SetIntProperty_C(0x97bb2eea, 0x4d, 0, 0x1, 0);
            MGM_SetIntProperty_C(0xe0bc1e7c, 0x4d, 0, 0x26, 0);
            break;
        case 6:
            MGM_SetIntProperty_C(0x0eb27f50, 0x4d, 0, 0x1, 0);
            MGM_SetIntProperty_C(0x97bb2eea, 0x4d, 0, 0x1, 0);
            MGM_SetIntProperty_C(0xe0bc1e7c, 0x4d, 0, 0x1, 0);
            break;
        }
        break;
    default:
        MGM_SetIntProperty_C(0x0eb27f50, 0x4d, 0, 0x0, 0);
        MGM_SetIntProperty_C(0x97bb2eea, 0x4d, 0, 0x0, 0);
        MGM_SetIntProperty_C(0xe0bc1e7c, 0x4d, 0, 0x0, 0);
        break;
    }
}

void RS2_Hud_libs::Hud_EnemyLifeInit() {
    SCR2CPP_Context ctx(m_scr);
    MGM_SetIntProperty_C(0x5ecd3e26, 0x4d, 0, 0, 0);
    MGM_SetIntProperty_C(0x5ecd3e26, 0x4e, 0, 0, 0);
    *(long*)((char*)m_initVars + 0x3c) = 0;
    MGM_SetIntProperty_C(0x406638e8, 0x4d, 0, 0, 0);
    MGM_SetIntProperty_C(0x406638e8, 0x4e, 0, 0, 0);
    MGM_SetIntProperty_C(0xb29e3612, 0x4d, 0, 0, 0);
    MGM_SetIntProperty_C(0xb29e3612, 0x4e, 0, 0, 0);
}

void RS2_Hud_libs::Hud_DodgeStart(long a) {
    SCR2CPP_Context ctx(m_scr);
    if ((unsigned long)a <= 1) {
        MGM_SetIntProperty_C(0x1c98cece, 0x73, 0, 1, 0);
        MGM_SetIntProperty_C(0x1c98cece, 0x4d, 0, 1, 0);
        MGM_SetIntProperty_C(0x1c98cece, 0x4e, 0, 1, 0);
    } else if (a == 2) {
        MGM_SetIntProperty_C(0x184111c9, 0x73, 0, 1, 0);
        MGM_SetIntProperty_C(0x184111c9, 0x4d, 0, 1, 0);
        MGM_SetIntProperty_C(0x184111c9, 0x4e, 0, 1, 0);
    } else if (a == 3) {
        MGM_SetIntProperty_C(0x7e0b3a86, 0x73, 0, 1, 0);
        MGM_SetIntProperty_C(0x7e0b3a86, 0x4d, 0, 1, 0);
        MGM_SetIntProperty_C(0x7e0b3a86, 0x4e, 0, 1, 0);
    }
}

void RS2_Hud_libs::Hud_GunStandBy() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0x14) != 0) {
        if (*(long*)((char*)m_initVars + 0x8bc) != 0) {
            MGM_SetIntProperty_C(0x1bebcc38, 0x4d, 0, 0x6e, 0);
        } else {
            MGM_SetIntProperty_C(0x1bebcc38, 0x4d, 0, 0, 0);
        }
        MGM_SetIntProperty_C(0x1bebcc38, 0x4e, 0, 1, 0);
    }
}

void RS2_Hud_libs::Hud_GunFire(long a) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0x14) != 0) {
        Hud_AmmoFadeIn();
        if (a != 0) {
            MGM_SetIntProperty_C(0x1bebcc38, 0x4d, 0, 0x32, 0);
        } else if (*(long*)((char*)m_initVars + 0x8bc) != 0) {
            MGM_SetIntProperty_C(0x1bebcc38, 0x4d, 0, 0x96, 0);
        } else {
            MGM_SetIntProperty_C(0x1bebcc38, 0x4d, 0, 0x28, 0);
        }
        MGM_SetIntProperty_C(0x1bebcc38, 0x4e, 0, 1, 0);
    }
}

void RS2_Hud_libs::Hud_GunIsEmpty() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0x14) != 0) {
        if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject(
                *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e70)))->PC_IsAnyGunAvalaible() != 0) {
            Hud_AmmoFadeIn();
            MGM_SetIntProperty_C(0x1bebcc38, 0x4d, 0, 0x32, 0);
        }
    }
}

void RS2_Hud_libs::Hud_GunReload() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0x14) != 0) {
        Hud_AmmoFadeIn();
        MGM_SetIntProperty_C(0x1bebcc38, 0x73, 0, 1, 0);
        if (*(long*)((char*)m_initVars + 0x8bc) == 0) {
            MGM_SetIntProperty_C(0x1bebcc38, 0x4d, 0, 0x14, 0);
        }
        MGM_SetIntProperty_C(0x1bebcc38, 0x4e, 0, 1, 0);
    }
}

