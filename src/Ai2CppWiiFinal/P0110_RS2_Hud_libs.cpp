#include "ai2cpp/interfaces.h"

// External helpers used by this file.
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
float TIME_GetDT_C();
long SCR_IsModel_C(SCR* scr, unsigned long);
long SCR_ObjMe_C();

class RS2_InputManager_libs {
public:
    vector InputManager_GetPadNormAndAngle();
    long InputManager_DefenseDetected();
    long InputManager_SpecialMoveDetected();
};

class RS2_PlayerController_libs {
public:
    long PC_GetAction();
    long PC_GetSlashPower();
};

class RS2_Pawn_Player_libs {
public:
    long PawnPlr_CheckDodgeDir(vector v);
    long PawnPlr_GetDodgeDir();
    long PawnPlr_IsDodging();
    long PawnPlr_IsPowerCharged();
};

// Universe-level handles (offsets from SCR_go_GetUniverseInit()).
#define UNIV_PTR(off) (*(SCR**)((char*)SCR_go_GetUniverseInit() + (off)))

struct ObjFromHandle : object { ObjFromHandle(void* h) { m_handle = h; } };
struct HudNpcStatics { unsigned long k0, k4, k8, kC, k10, k14, k18; };
static HudNpcStatics lbl_1_bss_3C8;
static unsigned long lbl_1_bss_3D0;
SCR* OBJ_GetModifier(SCR* scr, object a, object b, unsigned long k);
long SCR_IsModel_C(SCR* scr, unsigned long k);
SKL* OBJ_MDFGet_C(OBJ* o, long a, long b);
void* SKL_ObjGetByChannel_C(SKL* s, long ch);
float MTH_FloatPow_C(float a, float b);
void MGM_SetIntProperty_C(long a, long b, long c, long d, long e);
struct TXT_tt_TextEval_ { unsigned long a, b; };
void TXT_GetByRank_C(long id, long rank, TXT_tt_TextEval_* out);
void* TXT_cwstr_C(TXT_tt_TextEval_* ev);

class RS2_Hud_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0xC
    void* m_initVars;   // 0x10
    void* m_staticVars;   // 0x14
    char m_pad18[0x38];   // unknown members up to 0x50
    // own part ends at 0x50 (virtual Root starts there in a standalone object)
    RS2_Hud_libs(SCR* scr);
    virtual ~RS2_Hud_libs();
    virtual long Hud_Tutorial_Spoiler_EQ();
    virtual long Hud_Tutorial_Spoiler_SW();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    static void Hud_Public_StaticInit();
    long Hud_Public_Init(SCR* scr);
    static void Hud_Internals_StaticInit();
    long Hud_Internals_Init(SCR* scr);
    void Hud_SetInfiniteAmmo(long v);
    long Hud_IsInitMagmaDone();
    long Hud_Tutorial_Spoiler_GetPlayerDeath();
    long Hud_Tutorial_Spoiler_GetNPC(object o);
    object Hud_Tutorial_Spoiler_GetRefBone();
    float Hud_Tutorial_Spoiler_GetMaxTutoInFight(long k);
    float Hud_Tutorial_Spoiler_GetMaxTutoGlobal(long k);
    float Hud_Tutorial_Spoiler_GetBaseTimeFirstPop(long k);
    float Hud_Tutorial_Spoiler_GetLifeImpactPower_Display(long k);
    float Hud_Tutorial_Spoiler_GetLifeImpactPower_BeetweenDisplay(long k);
    float Hud_Tutorial_Spoiler_GetBaseTimeSecondPop(long k);
    float Hud_Tutorial_Spoiler_GetTimeFirstPop(long k);
    void Hud_Tutorial_Spoiler_IsValidateTutoNPC(object o, long v);
    void Hud_Tutorial_Spoiler_HideTutoNPC(object o, long v);
    long Hud_Tutorial_Spoiler_IsTutoSpoilerActivated(object o);
    void Hud_Tutorial_Spoiler_AllowShowTutoNPC(object o, long v);
    void Hud_Tutorial_Spoiler_ResetTutoNPC(object o);
    void Hud_Tutorial_Spoiler_FillSpoiler(long k);
    long Hud_Tutorial_Spoiler_CheckValidating(long k);
    void Hud_Tutorial_Spoiler_UpdateValidating();
    void Hud_Tutorial_Video_Border(long v);
    void Hud_Tutorial_Spoiler_RegisterNPC(object o);
    void Hud_Tutorial_Spoiler_UnregisterNPC(object o);
    void Hud_TutorialTooltips_Multi_Disable();
    void Hud_TutorialTooltips_Disable();
    long Hud_Tutorial_Spoiler_GetNbDeathBeforeShow(long k);
    float Hud_Tutorial_Spoiler_GetTimeSecondPop(long k);
    void Hud_Tutorial_Spoiler_SetPlayerDeath(long v);
    void Hud_Tutorial_Spoiler_AddPlayerDeath();
    void Hud_Tutorial_Spoiler_ResetPlayerDeath();
    void Hud_Tutorial_Spoiler_PlayerIsDead();
    long Hud_Tutorial_Spoiler_IsPlayerMovingLeftRight();
    long Hud_Tutorial_Spoiler_IsPlayerDodging();
    long Hud_Tutorial_Spoiler_IsPlayerDefensing();
    long Hud_Tutorial_Spoiler_IsPlayerPowerCharged();
    long Hud_Tutorial_Spoiler_IsPlayerStrongSlashing();
    long Hud_Tutorial_Spoiler_ShieldCounter();
    void Hud_Tutorial_Spoiler_RefreshUpdate();
};

// Hud_Public_StaticInit__12RS2_Hud_libsFv
void RS2_Hud_libs::Hud_Public_StaticInit() {}

// Hud_Public_Init__12RS2_Hud_libsFP3SCR
long RS2_Hud_libs::Hud_Public_Init(SCR* scr) { return 0; }

// Hud_Internals_StaticInit__12RS2_Hud_libsFv
void RS2_Hud_libs::Hud_Internals_StaticInit() {}

// Hud_Internals_Init__12RS2_Hud_libsFP3SCR
long RS2_Hud_libs::Hud_Internals_Init(SCR* scr) { return 0; }

// Hud_SetInfiniteAmmo__12RS2_Hud_libsFl
void RS2_Hud_libs::Hud_SetInfiniteAmmo(long v) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 0x8bc) = v;
}

// Hud_IsInitMagmaDone__12RS2_Hud_libsFv
long RS2_Hud_libs::Hud_IsInitMagmaDone() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0x24);
}

// Hud_Tutorial_Spoiler_GetPlayerDeath__12RS2_Hud_libsFv
long RS2_Hud_libs::Hud_Tutorial_Spoiler_GetPlayerDeath() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)SCR_go_GetUniverseInit() + 0x14184) & 0xf;
}

// Hud_Tutorial_Spoiler_SetPlayerDeath__12RS2_Hud_libsFl
void RS2_Hud_libs::Hud_Tutorial_Spoiler_SetPlayerDeath(long v) {
    SCR2CPP_Context ctx(m_scr);
    if (v > 15) v = 15;
    *(long*)((char*)SCR_go_GetUniverseInit() + 0x14184) = v;
}

// Hud_Tutorial_Spoiler_AddPlayerDeath__12RS2_Hud_libsFv
void RS2_Hud_libs::Hud_Tutorial_Spoiler_AddPlayerDeath() {
    SCR2CPP_Context ctx(m_scr);
    Hud_Tutorial_Spoiler_SetPlayerDeath(Hud_Tutorial_Spoiler_GetPlayerDeath() + 1);
}

// Hud_Tutorial_Spoiler_ResetPlayerDeath__12RS2_Hud_libsFv
void RS2_Hud_libs::Hud_Tutorial_Spoiler_ResetPlayerDeath() {
    SCR2CPP_Context ctx(m_scr);
    Hud_Tutorial_Spoiler_SetPlayerDeath(0);
    *(long*)((char*)SCR_go_GetUniverseInit() + 0x14188) = 0;
}

// Hud_Tutorial_Spoiler_PlayerIsDead__12RS2_Hud_libsFv
void RS2_Hud_libs::Hud_Tutorial_Spoiler_PlayerIsDead() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0x854)) Hud_Tutorial_Spoiler_AddPlayerDeath();
}

// Hud_Tutorial_Spoiler_IsPlayerMovingLeftRight__12RS2_Hud_libsFv
long RS2_Hud_libs::Hud_Tutorial_Spoiler_IsPlayerMovingLeftRight() {
    SCR2CPP_Context ctx(m_scr);
    vector a;
    vector t = ((RS2_InputManager_libs*)SCR_go_GetNativeObject(UNIV_PTR(0x13e78)))->InputManager_GetPadNormAndAngle();
    a.x = t.x; a.y = t.y; a.z = t.z;
    if ((unsigned long)((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(UNIV_PTR(0x13e6c)))->PawnPlr_CheckDodgeDir(a) <= 1) return 1;
    return 0;
}

// Hud_Tutorial_Spoiler_IsPlayerDodging__12RS2_Hud_libsFv
long RS2_Hud_libs::Hud_Tutorial_Spoiler_IsPlayerDodging() {
    SCR2CPP_Context ctx(m_scr);
    if ((unsigned long)((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(UNIV_PTR(0x13e6c)))->PawnPlr_GetDodgeDir() <= 1) {
        if (((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(UNIV_PTR(0x13e6c)))->PawnPlr_IsDodging()) return 1;
    }
    return 0;
}

// Hud_Tutorial_Spoiler_IsPlayerDefensing__12RS2_Hud_libsFv
long RS2_Hud_libs::Hud_Tutorial_Spoiler_IsPlayerDefensing() {
    SCR2CPP_Context ctx(m_scr);
    return ((RS2_InputManager_libs*)SCR_go_GetNativeObject(UNIV_PTR(0x13e78)))->InputManager_DefenseDetected();
}

// Hud_Tutorial_Spoiler_IsPlayerPowerCharged__12RS2_Hud_libsFv
long RS2_Hud_libs::Hud_Tutorial_Spoiler_IsPlayerPowerCharged() {
    SCR2CPP_Context ctx(m_scr);
    if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject(UNIV_PTR(0x13e70)))->PC_GetAction() == 0x12) {
        if (((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(UNIV_PTR(0x13e6c)))->PawnPlr_IsPowerCharged()) return 1;
    }
    if (Hud_Tutorial_Spoiler_EQ() || Hud_Tutorial_Spoiler_SW()) return 1;
    return 0;
}

// Hud_Tutorial_Spoiler_IsPlayerStrongSlashing__12RS2_Hud_libsFv
long RS2_Hud_libs::Hud_Tutorial_Spoiler_IsPlayerStrongSlashing() {
    SCR2CPP_Context ctx(m_scr);
    if (((RS2_InputManager_libs*)SCR_go_GetNativeObject(UNIV_PTR(0x13e78)))->InputManager_SpecialMoveDetected()) {
        if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject(UNIV_PTR(0x13e70)))->PC_GetSlashPower() >= 3) return 1;
    }
    return 0;
}

// Hud_Tutorial_Spoiler_ShieldCounter__12RS2_Hud_libsFv
long RS2_Hud_libs::Hud_Tutorial_Spoiler_ShieldCounter() {
    SCR2CPP_Context ctx(m_scr);
    if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject(UNIV_PTR(0x13e70)))->PC_GetAction() == 0x2a) return 1;
    return 0;
}

// Hud_Tutorial_Spoiler_RefreshUpdate__12RS2_Hud_libsFv
void RS2_Hud_libs::Hud_Tutorial_Spoiler_RefreshUpdate() {
    SCR2CPP_Context ctx(m_scr);
    if (*(float*)((char*)m_initVars + 0x858) <= 0.0f) {
        *(float*)((char*)m_initVars + 0x858) = TIME_GetDT_C() / 2.0f;
    }
}

// Hud_Tutorial_Spoiler_GetNPC__12RS2_Hud_libsF6object
long RS2_Hud_libs::Hud_Tutorial_Spoiler_GetNPC(object o) {
    HudNpcStatics& S = lbl_1_bss_3C8;
    SCR2CPP_Context ctx(m_scr);
    SCR* mdf = OBJ_GetModifier(m_scr, ObjFromHandle(m_obj), o, S.k8);
    if (SCR_IsModel_C(mdf, S.k0)) return 0x10;
    if (SCR_IsModel_C(mdf, S.k4)) return 0x8;
    if (SCR_IsModel_C(mdf, S.kC)) return 0x40;
    if (SCR_IsModel_C(mdf, S.k14)) return 0x80;
    if (SCR_IsModel_C(mdf, S.k18)) return 0x100;
    if (SCR_IsModel_C(mdf, S.k10)) return 0x20;
    return 0;
}

// Hud_Tutorial_Spoiler_GetRefBone__12RS2_Hud_libsFv
object RS2_Hud_libs::Hud_Tutorial_Spoiler_GetRefBone() {
    SCR2CPP_Context ctx(m_scr);
    object r;
    OBJ_GetModifier(m_scr, ObjFromHandle(m_obj), ObjFromHandle(*(void**)((char*)m_initVars + 0x854)), lbl_1_bss_3D0);
    SKL* mdf = (SKL*)OBJ_MDFGet_C(*(OBJ**)((char*)m_initVars + 0x854), 6, 0);
    if (mdf) r.m_handle = SKL_ObjGetByChannel_C(mdf, 0xf);
    return r;
}

// Hud_Tutorial_Spoiler_GetMaxTutoInFight__12RS2_Hud_libsFl
float RS2_Hud_libs::Hud_Tutorial_Spoiler_GetMaxTutoInFight(long k) {
    SCR2CPP_Context ctx(m_scr);
    switch (k) {
    case 0x10: return 8.0f;
    case 0x8: return 3.0f;
    case 0x40: return 5.0f;
    case 0x20: return 5.0f;
    case 0x80: return 5.0f;
    case 0x100: return 5.0f;
    default: return 0.0f;
    }
}

// Hud_Tutorial_Spoiler_GetMaxTutoGlobal__12RS2_Hud_libsFl
float RS2_Hud_libs::Hud_Tutorial_Spoiler_GetMaxTutoGlobal(long k) {
    SCR2CPP_Context ctx(m_scr);
    switch (k) {
    case 0x10: return 30.0f;
    case 0x8: return 12.0f;
    case 0x40: return 20.0f;
    case 0x20: return 20.0f;
    case 0x80: return 30.0f;
    case 0x100: return 20.0f;
    default: return 0.0f;
    }
}

// Hud_Tutorial_Spoiler_GetBaseTimeFirstPop__12RS2_Hud_libsFl
float RS2_Hud_libs::Hud_Tutorial_Spoiler_GetBaseTimeFirstPop(long k) {
    SCR2CPP_Context ctx(m_scr);
    switch (k) {
    case 0x10: return 10.0f;
    case 0x8: return 7.0f;
    case 0x40: return 10.0f;
    case 0x20: return 10.0f;
    case 0x80: return 8.0f;
    case 0x100: return 10.0f;
    default: return 0.0f;
    }
}

// Hud_Tutorial_Spoiler_GetLifeImpactPower_Display__12RS2_Hud_libsFl
float RS2_Hud_libs::Hud_Tutorial_Spoiler_GetLifeImpactPower_Display(long k) {
    SCR2CPP_Context ctx(m_scr);
    switch (k) {
    case 0x10: return 0.2f;
    case 0x8: return 0.2f;
    case 0x40: return 0.2f;
    case 0x20: return 0.2f;
    case 0x80: return 0.1f;
    case 0x100: return 0.2f;
    default: return 0.0f;
    }
}

// Hud_Tutorial_Spoiler_GetLifeImpactPower_BeetweenDisplay__12RS2_Hud_libsFl
float RS2_Hud_libs::Hud_Tutorial_Spoiler_GetLifeImpactPower_BeetweenDisplay(long k) {
    SCR2CPP_Context ctx(m_scr);
    switch (k) {
    case 0x10: return 0.2f;
    case 0x8: return 0.2f;
    case 0x40: return 0.2f;
    case 0x20: return 0.2f;
    case 0x80: return 0.1f;
    case 0x100: return 0.2f;
    default: return 0.0f;
    }
}

// Hud_Tutorial_Spoiler_GetBaseTimeSecondPop__12RS2_Hud_libsFl
float RS2_Hud_libs::Hud_Tutorial_Spoiler_GetBaseTimeSecondPop(long k) {
    SCR2CPP_Context ctx(m_scr);
    switch (k) {
    case 0x10: return 15.0f;
    case 0x8: return 15.0f;
    case 0x40: return 15.0f;
    case 0x20: return 15.0f;
    case 0x80: return 15.0f;
    case 0x100: return 15.0f;
    default: return 0.0f;
    }
}

// Hud_Tutorial_Spoiler_GetTimeFirstPop__12RS2_Hud_libsFl
float RS2_Hud_libs::Hud_Tutorial_Spoiler_GetTimeFirstPop(long k) {
    SCR2CPP_Context ctx(m_scr);
    float base = Hud_Tutorial_Spoiler_GetBaseTimeFirstPop(k);
    float d = (float)Hud_Tutorial_Spoiler_GetPlayerDeath();
    if (d <= 0.0f) d = 1.0f;
    float p = MTH_FloatPow_C(d, Hud_Tutorial_Spoiler_GetLifeImpactPower_Display(k));
    float r = base / p;
    return r;
}

// Hud_Tutorial_Spoiler_GetNbDeathBeforeShow__12RS2_Hud_libsFl
long RS2_Hud_libs::Hud_Tutorial_Spoiler_GetNbDeathBeforeShow(long k) {
    SCR2CPP_Context ctx(m_scr);
    switch (k) {
    case 0x10: return 2;
    case 0x8: return 2;
    case 0x40: return 2;
    case 0x20: return 2;
    case 0x80: return 2;
    case 0x100: return 2;
    default: return 0;
    }
}

// Hud_Tutorial_Spoiler_GetTimeSecondPop__12RS2_Hud_libsFl
float RS2_Hud_libs::Hud_Tutorial_Spoiler_GetTimeSecondPop(long k) {
    SCR2CPP_Context ctx(m_scr);
    float base = Hud_Tutorial_Spoiler_GetBaseTimeSecondPop(k);
    float d = (float)Hud_Tutorial_Spoiler_GetPlayerDeath();
    if (d <= 0.0f) d = 1.0f;
    float p = MTH_FloatPow_C(d, Hud_Tutorial_Spoiler_GetLifeImpactPower_BeetweenDisplay(k));
    float r = base / p;
    return r;
}

// Hud_Tutorial_Spoiler_IsValidateTutoNPC__12RS2_Hud_libsF6objectl
void RS2_Hud_libs::Hud_Tutorial_Spoiler_IsValidateTutoNPC(object o, long v) {
    SCR2CPP_Context ctx(m_scr);
    if (v != *(long*)((char*)m_initVars + 0x864)) {
        *(long*)((char*)m_initVars + 0x864) = v;
        Hud_Tutorial_Spoiler_RefreshUpdate();
    }
}

// Hud_Tutorial_Spoiler_HideTutoNPC__12RS2_Hud_libsF6objectl
void RS2_Hud_libs::Hud_Tutorial_Spoiler_HideTutoNPC(object o, long v) {
    SCR2CPP_Context ctx(m_scr);
    if (v != *(long*)((char*)m_initVars + 0x85c)) {
        *(long*)((char*)m_initVars + 0x85c) = v;
        Hud_Tutorial_Spoiler_RefreshUpdate();
    }
}

// Hud_Tutorial_Spoiler_IsTutoSpoilerActivated__12RS2_Hud_libsF6object
long RS2_Hud_libs::Hud_Tutorial_Spoiler_IsTutoSpoilerActivated(object o) {
    SCR2CPP_Context ctx(m_scr);
    return *(void**)((char*)m_initVars + 0x854) == o.m_handle;
}

// Hud_Tutorial_Spoiler_AllowShowTutoNPC__12RS2_Hud_libsF6objectl
void RS2_Hud_libs::Hud_Tutorial_Spoiler_AllowShowTutoNPC(object o, long v) {
    SCR2CPP_Context ctx(m_scr);
    if (*(void**)((char*)m_initVars + 0x854) == o.m_handle) {
        if (v != *(long*)((char*)m_initVars + 0x878)) {
            *(long*)((char*)m_initVars + 0x878) = v;
            Hud_Tutorial_Spoiler_RefreshUpdate();
        }
    }
}

// Hud_Tutorial_Spoiler_ResetTutoNPC__12RS2_Hud_libsF6object
void RS2_Hud_libs::Hud_Tutorial_Spoiler_ResetTutoNPC(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (*(void**)((char*)m_initVars + 0x854) == o.m_handle) {
        *(float*)((char*)m_initVars + 0x858) = Hud_Tutorial_Spoiler_GetTimeSecondPop(Hud_Tutorial_Spoiler_GetNPC(o));
        *(long*)((char*)m_initVars + 0x86c) = 0;
    }
}

// Hud_Tutorial_Spoiler_RegisterNPC__12RS2_Hud_libsF6object
void RS2_Hud_libs::Hud_Tutorial_Spoiler_RegisterNPC(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (*(void**)((char*)m_initVars + 0x854) != o.m_handle) {
        long npc = Hud_Tutorial_Spoiler_GetNPC(o);
        if (npc != 0 && (npc & *(long*)((char*)SCR_go_GetUniverseInit() + 0xEA68)) == 0) {
            float t = Hud_Tutorial_Spoiler_GetTimeFirstPop(npc);
            Hud_Tutorial_Spoiler_FillSpoiler(npc);
            *(void**)((char*)m_initVars + 0x854) = o.m_handle;
            *(float*)((char*)m_initVars + 0x858) = t;
            long n = Hud_Tutorial_Spoiler_GetNbDeathBeforeShow(npc);
            long d = Hud_Tutorial_Spoiler_GetPlayerDeath();
            *(long*)((char*)m_initVars + 0x85c) = (n > d);
            *(long*)((char*)m_initVars + 0x860) = 0;
            *(long*)((char*)m_initVars + 0x864) = 0;
            *(long*)((char*)m_initVars + 0x868) = 0;
            *(long*)((char*)m_initVars + 0x86c) = 0;
            *(long*)((char*)m_initVars + 0x874) = 0;
            *(long*)((char*)m_initVars + 0x878) = 1;
        }
    }
}

// Hud_Tutorial_Spoiler_UnregisterNPC__12RS2_Hud_libsF6object
void RS2_Hud_libs::Hud_Tutorial_Spoiler_UnregisterNPC(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (*(void**)((char*)m_initVars + 0x854) == o.m_handle) {
        long npc = Hud_Tutorial_Spoiler_GetNPC(o);
        Hud_TutorialTooltips_Multi_Disable();
        Hud_TutorialTooltips_Disable();
        *(long*)((char*)SCR_go_GetUniverseInit() + 0xEA68) |= npc;
        *(void**)((char*)m_initVars + 0x854) = 0;
        *(float*)((char*)m_initVars + 0x858) = -1.0f;
        *(long*)((char*)m_initVars + 0x86c) = 0;
    }
}

// Hud_Tutorial_Spoiler_FillSpoiler__12RS2_Hud_libsFl
void RS2_Hud_libs::Hud_Tutorial_Spoiler_FillSpoiler(long k) {
    SCR2CPP_Context ctx(m_scr);
    TXT_tt_TextEval_ c0;
    TXT_tt_TextEval_ c1;
    TXT_tt_TextEval_ c2;
    TXT_tt_TextEval_ c3;
    TXT_tt_TextEval_ c4;
    TXT_tt_TextEval_ c5;
    TXT_tt_TextEval_ c6;
    TXT_tt_TextEval_ c7;
    TXT_tt_TextEval_ c8;
    TXT_tt_TextEval_ t0;
    TXT_tt_TextEval_ t1;
    TXT_tt_TextEval_ t2;
    TXT_tt_TextEval_ t3;
    TXT_tt_TextEval_ t4;
    TXT_tt_TextEval_ t5;
    TXT_tt_TextEval_ t6;
    TXT_tt_TextEval_ t7;
    TXT_tt_TextEval_ t8;
    switch (k) {
    case 0x10:
        *(long*)((char*)m_initVars + 0x87c) = 0x2dc;
        TXT_GetByRank_C(0x95302f9a, 5, &t0);
        c0 = t0; *(void**)((char*)m_initVars + 0x880) = TXT_cwstr_C(&c0);
        *(long*)((char*)m_initVars + 0x884) = 2;
        TXT_GetByRank_C(0x95302f9a, 9, &t1);
        c1 = t1; *(void**)((char*)m_initVars + 0x888) = TXT_cwstr_C(&c1);
        *(long*)((char*)m_initVars + 0x88c) = -1;
        break;
    case 0x8:
        *(long*)((char*)m_initVars + 0x87c) = 0x352;
        TXT_GetByRank_C(0x953023d6, 4, &t2);
        c2 = t2; *(void**)((char*)m_initVars + 0x880) = TXT_cwstr_C(&c2);
        *(long*)((char*)m_initVars + 0x884) = -1;
        *(long*)((char*)m_initVars + 0x88c) = -1;
        break;
    case 0x40:
    case 0x20:
        *(long*)((char*)m_initVars + 0x87c) = 0x2a8;
        TXT_GetByRank_C(0x95302f9a, 5, &t3);
        c3 = t3; *(void**)((char*)m_initVars + 0x880) = TXT_cwstr_C(&c3);
        *(long*)((char*)m_initVars + 0x884) = 0x3ca;
        TXT_GetByRank_C(0x95302f9a, 0xb, &t4);
        c4 = t4; *(void**)((char*)m_initVars + 0x888) = TXT_cwstr_C(&c4);
        *(long*)((char*)m_initVars + 0x88c) = -1;
        break;
    case 0x80:
        *(long*)((char*)m_initVars + 0x87c) = 0x186;
        TXT_GetByRank_C(0x95302f9a, 5, &t5);
        c5 = t5; *(void**)((char*)m_initVars + 0x880) = TXT_cwstr_C(&c5);
        *(long*)((char*)m_initVars + 0x884) = 0x262;
        TXT_GetByRank_C(0x95302f9a, 2, &t6);
        c6 = t6; *(void**)((char*)m_initVars + 0x888) = TXT_cwstr_C(&c6);
        *(long*)((char*)m_initVars + 0x88c) = -1;
        break;
    case 0x100:
        *(long*)((char*)m_initVars + 0x87c) = 0x186;
        TXT_GetByRank_C(0x95302f9a, 5, &t7);
        c7 = t7; *(void**)((char*)m_initVars + 0x880) = TXT_cwstr_C(&c7);
        *(long*)((char*)m_initVars + 0x884) = 0x334;
        TXT_GetByRank_C(0x95302f9a, 7, &t8);
        c8 = t8; *(void**)((char*)m_initVars + 0x888) = TXT_cwstr_C(&c8);
        *(long*)((char*)m_initVars + 0x88c) = -1;
        break;
    default:
        *(long*)((char*)m_initVars + 0x87c) = -1;
        *(long*)((char*)m_initVars + 0x884) = -1;
        *(long*)((char*)m_initVars + 0x88c) = -1;
        break;
    }
}

// Hud_Tutorial_Spoiler_CheckValidating__12RS2_Hud_libsFl
long RS2_Hud_libs::Hud_Tutorial_Spoiler_CheckValidating(long k) {
    SCR2CPP_Context ctx(m_scr);
    switch (k) {
    case 0x2dc: return Hud_Tutorial_Spoiler_IsPlayerMovingLeftRight();
    case 0x2: return Hud_Tutorial_Spoiler_IsPlayerDodging();
    case 0x2a8: return Hud_Tutorial_Spoiler_IsPlayerDefensing();
    case 0x186: return Hud_Tutorial_Spoiler_IsPlayerPowerCharged();
    case 0x352: return Hud_Tutorial_Spoiler_IsPlayerStrongSlashing();
    case 0x3ca: return Hud_Tutorial_Spoiler_ShieldCounter();
    case 0x262: return Hud_Tutorial_Spoiler_EQ();
    case 0x334: return Hud_Tutorial_Spoiler_SW();
    default: return 0;
    }
}

// Hud_Tutorial_Spoiler_UpdateValidating__12RS2_Hud_libsFv
void RS2_Hud_libs::Hud_Tutorial_Spoiler_UpdateValidating() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0x854) != 0) {
        long off;
        long i;
        long count;
        count = 0;
        i = 0;
        off = 0;
        for (; i < 3; i++, off += 8) {
            if (*(long*)((char*)m_initVars + 0x87c + off) > 0) {
                if (!Hud_Tutorial_Spoiler_CheckValidating(*(long*)((char*)m_initVars + 0x87c + off))) break;
                count++;
            } else {
                *(long*)((char*)m_initVars + 0x86c) = 1;
                *(float*)((char*)m_initVars + 0x870) = 0.7f;
                break;
            }
        }
        Hud_Tutorial_Spoiler_IsValidateTutoNPC(ObjFromHandle(*(void**)((char*)m_initVars + 0x854)), count);
    }
}

// Hud_Tutorial_Video_Border__12RS2_Hud_libsFl
void RS2_Hud_libs::Hud_Tutorial_Video_Border(long v) {
    SCR2CPP_Context ctx(m_scr);
    if (v) MGM_SetIntProperty_C(0xa406c16d, 0x4d, 0, 0, 0);
    else MGM_SetIntProperty_C(0xa406c16d, 0x4d, 0, 1, 0);
}
