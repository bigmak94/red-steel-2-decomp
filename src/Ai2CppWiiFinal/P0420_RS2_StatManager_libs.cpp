#include "ai2cpp/interfaces.h"

// Engine / library declarations used by this file (non-virtual calls, as in the asm).
struct ViD_tt_Stock_;
struct TXT_tt_TextEval_;
class RS2_Enemy_libs {
public:
    long Enemy_iGetPawnType();
    void Enemy_SetStunnedByHiddenMove(long);
    long Enemy_HasBeenStunnedByHiddenMove();
};
class RS2_Hud_libs {
public:
    void RS2_Hud_Stuff_Push(long, unsigned short*, long);
    void Hud_FightScoreAddInputScore(long, unsigned short*, long, long);
};
class RS2_AutoTracking_libs {
public:
    void RS2_AutoTracking_Notify_FightingScore(long);
    void RS2_AutoTracking_Notify_FightReward(long);
};
class RS2_ShopManager_libs {
public:
    void RS2_ShopManager_RewardUnLock(long, long);
};
unsigned short* TXT_cwstr_C(TXT_tt_TextEval_*);
SCR* OBJ_MDFGet_C(OBJ*, long, long);
void* SCR_go_GetNativeObject(SCR*);
void* SCR_go_GetUniverseInit();
void* LOA_pt_KeySearchRealAddress(unsigned long, unsigned long);
struct MDF;
void MDF_ControlApplySet_C(MDF*, long);

class RS2_StatManager_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;        // 0x8
    void* m_initVars;    // 0xC
    void* m_staticVars;  // 0x10
    char m_pad14[0xC];   // unknown members up to 0x20
    RS2_StatManager_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_StatManager_libs();
    void StatManager_AddPickUpMoneyDuringFight(long);
    long StatManager_Base_Init(SCR*);
    static void StatManager_Base_StaticInit();
    long StatManager_CheckPoint_Init(SCR*);
    static void StatManager_CheckPoint_StaticInit();
    long StatManager_FirstInit(ViD_tt_Stock_&);
    void StatManager_GetBasicInputInfos(long, long&, unsigned short*&);
    long StatManager_GetEnemyName(object);
    long StatManager_GetEnemyValue(object);
    void StatManager_GetFinishKillInfos(long, long&, long&, long&, unsigned short*&);
    void StatManager_GetHiddenMoveInfos(long, long&, unsigned short*&);
    void StatManager_GetSpecialPowerInfos(long, long&, unsigned short*&);
    long StatManager_IsActive();
    long StatManager_IsFighting();
    void StatManager_NotifyBanalDead(object);
    void StatManager_NotifyBasicInput(object, long, long);
    void StatManager_NotifyFinishKill(object);
    void StatManager_NotifyHiddenMove(object, long, long);
    void StatManager_NotifySheriffStarShot();
    void StatManager_NotifySpecialPower(object, long, long);
    void StatManager_NotifyTokenGot();
    long StatManager_PCActionToFightScoreHiddenMove(long);
    long StatManager_Public_Init(SCR*);
    static void StatManager_Public_StaticInit();
    void StatManager_ResetFinishKillChain();
    void StatManager_SetActive(long);
    void StatManager_SetCurrentFinishKill(long, long);
    static long TRIGGER_StatManager_FirstInit(void*, ViD_tt_Stock_&);
};

long RS2_StatManager_libs::StatManager_IsActive() {
    SCR2CPP_Context ctx(m_scr);
    long v = *(long*)((char*)m_vars + 0x18);
    return v;
}

void RS2_StatManager_libs::StatManager_SetActive(long v) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_vars + 0x18) = v;
    MDF_ControlApplySet_C((MDF*)m_scr, *(long*)((char*)m_vars + 0x18));
}

void RS2_StatManager_libs::StatManager_NotifyTokenGot() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Hud_libs* hud = (RS2_Hud_libs*)SCR_go_GetNativeObject(
        *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e84));
    hud->RS2_Hud_Stuff_Push(2, (unsigned short*)L"Token", 10);
}

void RS2_StatManager_libs::StatManager_NotifySheriffStarShot() {
    SCR2CPP_Context ctx(m_scr);
    RS2_ShopManager_libs* shop = (RS2_ShopManager_libs*)SCR_go_GetNativeObject(
        *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e98));
    shop->RS2_ShopManager_RewardUnLock(0x1e, 0xbb8);
    RS2_Hud_libs* hud = (RS2_Hud_libs*)SCR_go_GetNativeObject(
        *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e84));
    hud->RS2_Hud_Stuff_Push(1, (unsigned short*)L"Sheriff Star", 0);
}

long RS2_StatManager_libs::StatManager_IsFighting() {
    SCR2CPP_Context ctx(m_scr);
    long v = *(long*)((char*)m_vars + 0x0);
    return v;
}

void RS2_StatManager_libs::StatManager_AddPickUpMoneyDuringFight(long v) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_vars + 0x4) += v;
}

long RS2_StatManager_libs::StatManager_GetEnemyValue(object o) {
    SCR2CPP_Context ctx(m_scr);
    RS2_Enemy_libs* e = (RS2_Enemy_libs*)SCR_go_GetNativeObject(OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0));
    switch (e->Enemy_iGetPawnType()) {
    case 4: return 0x32;
    case 5: return 0x32;
    case 8: return 0x32;
    case 7: return 0x4b;
    case 6: return 0x64;
    case 9: return 0x3e8;
    case 10: return 0xc8;
    case 11: return 0xc8;
    case 13: return 0xc8;
    case 14: return 0xc8;
    case 12: return 0x1f4;
    case 15: return 0x3e8;
    case 16: return 0x1f4;
    case 17: return 0x1f4;
    case 19: return 0x1f4;
    case 20: return 0x1f4;
    case 18: return 0x1f4;
    case 21: return 0x3e8;
    case 22: return 0x1388;
    case 23: return 0x3e8;
    default: return 0;
    }
}

// NONMATCHING: 92.6% else-branch layout (per-path epilogue) differs
long RS2_StatManager_libs::StatManager_GetEnemyName(object o) {
    SCR2CPP_Context ctx(m_scr);
    RS2_Enemy_libs* e = (RS2_Enemy_libs*)SCR_go_GetNativeObject(OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0));
    long pt = e->Enemy_iGetPawnType();
    if (pt == 15) {
        long r = (long)TXT_cwstr_C((TXT_tt_TextEval_*)((char*)m_initVars + 0xe0));
        return r;
    }
    if (pt > 15) {
        if (pt >= 24) { long r = *(long*)((char*)m_vars + 0x24); return r; }
        if (pt >= 22) { long r = (long)TXT_cwstr_C((TXT_tt_TextEval_*)((char*)m_initVars + 0xe8)); return r; }
        long r = (long)TXT_cwstr_C((TXT_tt_TextEval_*)((char*)m_initVars + 0xd0));
        return r;
    }
    if (pt == 9) {
        long r = (long)TXT_cwstr_C((TXT_tt_TextEval_*)((char*)m_initVars + 0xd8));
        return r;
    }
    if (pt > 9) {
        long r = (long)TXT_cwstr_C((TXT_tt_TextEval_*)((char*)m_initVars + 0xc8));
        return r;
    }
    if (pt >= 4) {
        long r = (long)TXT_cwstr_C((TXT_tt_TextEval_*)((char*)m_initVars + 0xc0));
        return r;
    }
    long r = *(long*)((char*)m_vars + 0x24);
    return r;
}

void RS2_StatManager_libs::StatManager_GetBasicInputInfos(long type, long& dv, unsigned short*& str) {
    SCR2CPP_Context ctx(m_scr);
    switch (type) {
    case 2:
        dv = 0x96;
        str = TXT_cwstr_C((TXT_tt_TextEval_*)((char*)m_initVars + 0x38));
        break;
    case 1:
        dv = 0x64;
        str = TXT_cwstr_C((TXT_tt_TextEval_*)((char*)m_initVars + 0x30));
        break;
    case 3:
        dv = 0x96;
        str = TXT_cwstr_C((TXT_tt_TextEval_*)((char*)m_initVars + 0x40));
        break;
    case 0:
        dv = 0x32;
        str = TXT_cwstr_C((TXT_tt_TextEval_*)((char*)m_initVars + 0x28));
        break;
    default:
        dv = 0;
        str = *(unsigned short**)((char*)m_vars + 0x24);
        break;
    }
}

void RS2_StatManager_libs::StatManager_GetSpecialPowerInfos(long type, long& dv, unsigned short*& str) {
    SCR2CPP_Context ctx(m_scr);
    switch (type) {
    case 0:
        dv = 0x1f4;
        str = TXT_cwstr_C((TXT_tt_TextEval_*)((char*)m_initVars + 0x48));
        break;
    case 1:
        dv = 0x1f4;
        str = TXT_cwstr_C((TXT_tt_TextEval_*)((char*)m_initVars + 0x50));
        break;
    case 2:
        dv = 0x1f4;
        str = TXT_cwstr_C((TXT_tt_TextEval_*)((char*)m_initVars + 0x58));
        break;
    case 3:
        dv = 0xfa;
        str = TXT_cwstr_C((TXT_tt_TextEval_*)((char*)m_initVars + 0x60));
        break;
    case 4:
        dv = 0x3e8;
        str = TXT_cwstr_C((TXT_tt_TextEval_*)((char*)m_initVars + 0x68));
        break;
    default:
        dv = 0;
        str = *(unsigned short**)((char*)m_vars + 0x24);
        break;
    }
}

long RS2_StatManager_libs::StatManager_PCActionToFightScoreHiddenMove(long action) {
    SCR2CPP_Context ctx(m_scr);
    switch (action) {
    case 0: return 4;
    case 1: return 3;
    case 2: return 8;
    case 3: return 9;
    case 4: return 5;
    case 5: return 7;
    case 6: return 10;
    case 7: return 6;
    default: return -1;
    }
}

void RS2_StatManager_libs::StatManager_GetHiddenMoveInfos(long type, long& dv, unsigned short*& str) {
    SCR2CPP_Context ctx(m_scr);
    switch (type) {
    case 3: dv = 0xfa; str = TXT_cwstr_C((TXT_tt_TextEval_*)((char*)m_initVars + 0x70)); break;
    case 4: dv = 0x12c; str = TXT_cwstr_C((TXT_tt_TextEval_*)((char*)m_initVars + 0x78)); break;
    case 5: dv = 0x15e; str = TXT_cwstr_C((TXT_tt_TextEval_*)((char*)m_initVars + 0x80)); break;
    case 6: dv = 0x190; str = TXT_cwstr_C((TXT_tt_TextEval_*)((char*)m_initVars + 0x88)); break;
    case 7: dv = 0x1c2; str = TXT_cwstr_C((TXT_tt_TextEval_*)((char*)m_initVars + 0x90)); break;
    case 8: dv = 0x1f4; str = TXT_cwstr_C((TXT_tt_TextEval_*)((char*)m_initVars + 0x98)); break;
    case 9: dv = 0x226; str = TXT_cwstr_C((TXT_tt_TextEval_*)((char*)m_initVars + 0xa0)); break;
    case 10: dv = 0x258; str = TXT_cwstr_C((TXT_tt_TextEval_*)((char*)m_initVars + 0xa8)); break;
    default: dv = 0; str = *(unsigned short**)((char*)m_vars + 0x24); break;
    }
}

static void* lbl_1_bss_1080;

// NONMATCHING: 99.9% register/ordering difference in the score/stun block
void RS2_StatManager_libs::StatManager_NotifyBasicInput(object o, long input, long kind) {
    SCR2CPP_Context ctx(m_scr);
    unsigned short* str;
    long score;
    StatManager_GetBasicInputInfos(input, score, str);
    if (kind == 1) {
        RS2_Enemy_libs* e = (RS2_Enemy_libs*)SCR_go_GetNativeObject(OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0));
        e->Enemy_SetStunnedByHiddenMove(0);
    } else if (kind == 2) {
        score += StatManager_GetEnemyValue(o);
    }
    RS2_Hud_libs* hud = (RS2_Hud_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e84));
    hud->Hud_FightScoreAddInputScore(0, str, score, 0);
    RS2_AutoTracking_libs* at = (RS2_AutoTracking_libs*)SCR_go_GetNativeObject(OBJ_MDFGet_C((OBJ*)lbl_1_bss_1080, 0, 0));
    at->RS2_AutoTracking_Notify_FightingScore(score);
    at = (RS2_AutoTracking_libs*)SCR_go_GetNativeObject(OBJ_MDFGet_C((OBJ*)lbl_1_bss_1080, 0, 0));
    at->RS2_AutoTracking_Notify_FightReward(score);
}

// NONMATCHING: 99.9% register/ordering difference in the score/stun block
void RS2_StatManager_libs::StatManager_NotifySpecialPower(object o, long input, long kind) {
    SCR2CPP_Context ctx(m_scr);
    unsigned short* str;
    long score;
    StatManager_GetSpecialPowerInfos(input, score, str);
    if (kind == 1) {
        RS2_Enemy_libs* e = (RS2_Enemy_libs*)SCR_go_GetNativeObject(OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0));
        e->Enemy_SetStunnedByHiddenMove(0);
    } else if (kind == 2) {
        score += StatManager_GetEnemyValue(o);
    }
    RS2_Hud_libs* hud = (RS2_Hud_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e84));
    hud->Hud_FightScoreAddInputScore(2, str, score, 0);
    RS2_AutoTracking_libs* at = (RS2_AutoTracking_libs*)SCR_go_GetNativeObject(OBJ_MDFGet_C((OBJ*)lbl_1_bss_1080, 0, 0));
    at->RS2_AutoTracking_Notify_FightingScore(score);
    at = (RS2_AutoTracking_libs*)SCR_go_GetNativeObject(OBJ_MDFGet_C((OBJ*)lbl_1_bss_1080, 0, 0));
    at->RS2_AutoTracking_Notify_FightReward(score);
}

// NONMATCHING: 99.9% register/ordering difference in the score/stun block
void RS2_StatManager_libs::StatManager_NotifyHiddenMove(object o, long action, long kind) {
    SCR2CPP_Context ctx(m_scr);
    long type = StatManager_PCActionToFightScoreHiddenMove(action);
    if (type == -1) return;
    unsigned short* str;
    long score;
    StatManager_GetHiddenMoveInfos(type, score, str);
    if (kind == 1) {
        RS2_Enemy_libs* e = (RS2_Enemy_libs*)SCR_go_GetNativeObject(OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0));
        e->Enemy_SetStunnedByHiddenMove(1);
    } else if (kind == 2) {
        score += StatManager_GetEnemyValue(o);
    }
    RS2_Hud_libs* hud = (RS2_Hud_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e84));
    hud->Hud_FightScoreAddInputScore(1, str, score, 0);
    RS2_AutoTracking_libs* at = (RS2_AutoTracking_libs*)SCR_go_GetNativeObject(OBJ_MDFGet_C((OBJ*)lbl_1_bss_1080, 0, 0));
    at->RS2_AutoTracking_Notify_FightingScore(score);
    at = (RS2_AutoTracking_libs*)SCR_go_GetNativeObject(OBJ_MDFGet_C((OBJ*)lbl_1_bss_1080, 0, 0));
    at->RS2_AutoTracking_Notify_FightReward(score);
}

// NONMATCHING: 87.9% shared bodies between the -1 compare chain and case 0..2 are not reproduced
void RS2_StatManager_libs::StatManager_SetCurrentFinishKill(long a, long b) {
    SCR2CPP_Context ctx(m_scr);
    switch (b) {
    case -1:
        if (a == 0) *(long*)((char*)m_vars + 0x8) = 0;
        else if (a == 1) *(long*)((char*)m_vars + 0x8) = 1;
        else if (a == 3) *(long*)((char*)m_vars + 0x8) = 2;
        break;
    case 0: *(long*)((char*)m_vars + 0x8) = 0; break;
    case 1: *(long*)((char*)m_vars + 0x8) = 1; break;
    case 2: *(long*)((char*)m_vars + 0x8) = 2; break;
    case 3: *(long*)((char*)m_vars + 0x8) = 4; break;
    case 4: *(long*)((char*)m_vars + 0x8) = 3; break;
    case 5: *(long*)((char*)m_vars + 0x8) = 8; break;
    case 6: *(long*)((char*)m_vars + 0x8) = 9; break;
    case 7: *(long*)((char*)m_vars + 0x8) = 5; break;
    default: break;
    }
}

// NONMATCHING: 94.4% register allocation and value/count ordering in the flag branch
void RS2_StatManager_libs::StatManager_NotifyFinishKill(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_vars + 0x8) == -1) return;
    long a, b, c;
    unsigned short* str;
    StatManager_GetFinishKillInfos(*(long*)((char*)m_vars + 0x8), a, b, c, str);
    RS2_Enemy_libs* e = (RS2_Enemy_libs*)SCR_go_GetNativeObject(OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0));
    long stunned = e->Enemy_HasBeenStunnedByHiddenMove();
    long flag = (stunned != 0) || (*(long*)((char*)m_vars + 0xc) > 0);
    long value;
    long count;
    if (flag) {
        count = b + *(long*)((char*)m_vars + 0xc);
        value = a;
    } else {
        value = StatManager_GetEnemyValue(o);
        count = b;
    }
    long hk = (c != 0) + 1;
    RS2_Hud_libs* hud = (RS2_Hud_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e84));
    hud->Hud_FightScoreAddInputScore(hk, str, value, count);
    long total = (count != 0) ? count * value : value;
    RS2_AutoTracking_libs* at = (RS2_AutoTracking_libs*)SCR_go_GetNativeObject(OBJ_MDFGet_C((OBJ*)lbl_1_bss_1080, 0, 0));
    at->RS2_AutoTracking_Notify_FightingScore(total);
    at = (RS2_AutoTracking_libs*)SCR_go_GetNativeObject(OBJ_MDFGet_C((OBJ*)lbl_1_bss_1080, 0, 0));
    at->RS2_AutoTracking_Notify_FightReward(total);
    if (flag) {
        *(float*)((char*)m_vars + 0x10) = 0.0f;
        *(long*)((char*)m_vars + 0xc) += 1;
    }
    *(long*)((char*)m_vars + 0x8) = -1;
}

void RS2_StatManager_libs::StatManager_ResetFinishKillChain() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_vars + 0xc) = 0;
    *(float*)((char*)m_vars + 0x10) = -1.0f;
}

void RS2_StatManager_libs::StatManager_NotifyBanalDead(object o) {
    SCR2CPP_Context ctx(m_scr);
    long value = StatManager_GetEnemyValue(o);
    long name = StatManager_GetEnemyName(o);
    RS2_Hud_libs* hud = (RS2_Hud_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e84));
    hud->Hud_FightScoreAddInputScore(0, (unsigned short*)name, value, 0);
}

void RS2_StatManager_libs::StatManager_Base_StaticInit() {
    lbl_1_bss_1080 = LOA_pt_KeySearchRealAddress(0x06001962, 0);
}

long RS2_StatManager_libs::StatManager_Base_Init(SCR* scr) {
    return 0;
}

void RS2_StatManager_libs::StatManager_Public_StaticInit() {
}

long RS2_StatManager_libs::StatManager_Public_Init(SCR* scr) {
    return 0;
}

// NONMATCHING: 98.9% 4-byte difference in the switch layout
void RS2_StatManager_libs::StatManager_GetFinishKillInfos(long kind, long& a, long& b, long& c, unsigned short*& str) {
    SCR2CPP_Context ctx(m_scr);
    switch (kind) {
    case 0: a = 0xc8; b = 2; c = 0; break;
    case 1: a = 0xc8; b = 2; c = 0; break;
    case 2: a = 0xc8; b = 2; c = 0; break;
    case 3: a = 0xfa; b = 3; c = 1; break;
    case 4: a = 0x12c; b = 3; c = 1; break;
    case 5: a = 0x15e; b = 3; c = 1; break;
    case 6: a = 0x190; b = 3; c = 1; break;
    case 7: a = 0x1c2; b = 3; c = 1; break;
    case 8: a = 0x1f4; b = 3; c = 1; break;
    case 9: a = 0x226; b = 3; c = 1; break;
    case 10: a = 0x258; b = 3; c = 1; break;
    default: break;
    }
    if (c == 0) str = TXT_cwstr_C((TXT_tt_TextEval_*)((char*)m_initVars + 0xb0));
    else str = TXT_cwstr_C((TXT_tt_TextEval_*)((char*)m_initVars + 0xb8));
}

long RS2_StatManager_libs::StatManager_FirstInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_vars + 0x14) = 1;
    return 0;
}

long RS2_StatManager_libs::TRIGGER_StatManager_FirstInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_StatManager_libs*)self)->StatManager_FirstInit(stk);
}

void RS2_StatManager_libs::StatManager_CheckPoint_StaticInit() {
}

long RS2_StatManager_libs::StatManager_CheckPoint_Init(SCR* scr) {
    return 0;
}

