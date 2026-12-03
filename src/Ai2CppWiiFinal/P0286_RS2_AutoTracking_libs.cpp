#include "ai2cpp/interfaces.h"

struct ViD_tt_Stock_ { long w[2]; };
struct SCR_tt_Trigger_;
class RS2_Pawn_Player_libs {
public:
    long PawnPlr_GetGunType();
};
long SCR_ObjMe_C();
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
void OBJ_ControlSet_C(OBJ* o, long a, long b);
unsigned long LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);
object lbl_1_bss_A18;  // constructed by this unit's static initializer (fn_1_1B0A94)
#define lbl_1_bss_A18 (*(void**)&lbl_1_bss_A18)

struct ObjFromHandle : object {
    ObjFromHandle(long h) { m_handle = (void*)h; }
};
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }

// own-part fields accessed through m_vars (verified offsets from the asm)
#define AT_L(off) (*(long*)((char*)m_vars + (off)))
#define AT_F(off) (*(float*)((char*)m_vars + (off)))

class RS2_AutoTracking_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0xC
    void* m_initVars;   // 0x10
    void* m_staticVars;   // 0x14
    long m_initDump;    // 0x18
    long m_initBase;    // 0x1C
    long m_initChk;     // 0x20
    long m_initPub;     // 0x24
    // own part ends at 0x28 (virtual Root starts there in a standalone object)
    RS2_AutoTracking_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_AutoTracking_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    // non-virtual members (from the original symbols; return types inferred, check them)
    long AutoTracking_Last_Init(ViD_tt_Stock_&);
    void CleanLine(long);
    void DumpLine(long);
    long RS2_AutoTracking_Base_Init(SCR*);
    static void RS2_AutoTracking_Base_StaticInit();
    long RS2_AutoTracking_Checkpoints_Init(SCR*);
    static void RS2_AutoTracking_Checkpoints_StaticInit();
    void RS2_AutoTracking_DebugPause(long);
    void RS2_AutoTracking_Dump_AllRecords();
    long RS2_AutoTracking_Dump_Init(SCR*);
    void RS2_AutoTracking_Dump_Progressive();
    static void RS2_AutoTracking_Dump_StaticInit();
    unsigned long RS2_AutoTracking_GetCurrentMapKey();
    long RS2_AutoTracking_IsCombatRecordingActionActive();
    long RS2_AutoTracking_IsDumpFinished();
    long RS2_AutoTracking_IsRecordingActive();
    long RS2_AutoTracking_IsTrackingActive();
    void RS2_AutoTracking_Log_Ammo();
    void RS2_AutoTracking_Log_CheckPointEvent(long);
    void RS2_AutoTracking_Log_Combat_Actions();
    void RS2_AutoTracking_Log_Combat_Clear();
    void RS2_AutoTracking_Log_Combat_FK();
    void RS2_AutoTracking_Log_Combat_Hidden();
    void RS2_AutoTracking_Log_Combat_Moves();
    void RS2_AutoTracking_Log_Combat_Power();
    void RS2_AutoTracking_Log_Combat_Report();
    void RS2_AutoTracking_Log_Combat_Shoot();
    void RS2_AutoTracking_Log_FightSituation();
    long RS2_AutoTracking_Log_IsCombatActionHappended(long);
    void RS2_AutoTracking_Log_MoneyExchange();
    void RS2_AutoTracking_Log_Money();
    void RS2_AutoTracking_Log_PlayerInfos();
    void RS2_AutoTracking_Log_PlayerPosition();
    void RS2_AutoTracking_Log_SessionIdentifier();
    void RS2_AutoTracking_Log_TokenExchange();
    void RS2_AutoTracking_Log_Token();
    void RS2_AutoTracking_Log_World();
    void RS2_AutoTracking_MenuPause(long);
    void RS2_AutoTracking_NotifyCheckpointSave(long);
    void RS2_AutoTracking_NotifyFightToken(long);
    void RS2_AutoTracking_NotifyLastCheckpoint(unsigned long);
    void RS2_AutoTracking_NotifyPlayerDeath();
    void RS2_AutoTracking_NotifyQuestMoneyReward(long);
    void RS2_AutoTracking_NotifyQuestTokenReward(long);
    void RS2_AutoTracking_NotifySherifStarToken(long);
    void RS2_AutoTracking_NotifyTrackingStatus(long);
    void RS2_AutoTracking_Notify_Combat_Action(long, long);
    void RS2_AutoTracking_Notify_Combat(long);
    void RS2_AutoTracking_Notify_Dash(long);
    void RS2_AutoTracking_Notify_DroneKilled();
    void RS2_AutoTracking_Notify_EnemyKilled(long);
    void RS2_AutoTracking_Notify_FightReward(long);
    void RS2_AutoTracking_Notify_FightingScore(long);
    void RS2_AutoTracking_Notify_FinishKill(long, long);
    void RS2_AutoTracking_Notify_HiddenMove(long);
    void RS2_AutoTracking_Notify_Map_Event(long);
    void RS2_AutoTracking_Notify_MoneyGain_SafeLock(long);
    void RS2_AutoTracking_Notify_MoneyGain_Tutorial(long);
    void RS2_AutoTracking_Notify_Parry(long);
    void RS2_AutoTracking_Notify_Pickup(long, long, long);
    void RS2_AutoTracking_Notify_Power(long);
    void RS2_AutoTracking_Notify_SheriffStarShot();
    void RS2_AutoTracking_Notify_Shoot();
    void RS2_AutoTracking_Notify_Slash(long);
    long RS2_AutoTracking_Public_Init(SCR*);
    static void RS2_AutoTracking_Public_StaticInit();
    void RS2_AutoTracking_Record(long, float, long*);
    void RS2_AutoTracking_SetCombatRecording(long);
    void RS2_AutoTracking_SetRecording(long);
    void RS2_AutoTracking_SetTracking(long);
    static long TRIGGER_AutoTracking_Last_Init(void*, ViD_tt_Stock_&);
};

void RS2_AutoTracking_libs::RS2_AutoTracking_NotifyTrackingStatus(long v) {
    long b[9];
    SCR2CPP_Context ctx(m_scr);
    if (RS2_AutoTracking_IsRecordingActive()) {
        float f = AT_F(0);
        b[0] = v;
        RS2_AutoTracking_Record(0, f, b);
    }
}

void RS2_AutoTracking_libs::RS2_AutoTracking_NotifySherifStarToken(long v) {
    SCR2CPP_Context ctx(m_scr);
    if (RS2_AutoTracking_IsRecordingActive()) {
        AT_L(0x11c) += v;
    }
}

void RS2_AutoTracking_libs::RS2_AutoTracking_NotifyFightToken(long v) {
    SCR2CPP_Context ctx(m_scr);
    if (RS2_AutoTracking_IsRecordingActive()) {
        AT_L(0x114) += v;
    }
}

void RS2_AutoTracking_libs::RS2_AutoTracking_NotifyQuestMoneyReward(long v) {
    SCR2CPP_Context ctx(m_scr);
    if (RS2_AutoTracking_IsRecordingActive()) {
        AT_L(0x104) += v;
    }
}

void RS2_AutoTracking_libs::RS2_AutoTracking_NotifyQuestTokenReward(long v) {
    SCR2CPP_Context ctx(m_scr);
    if (RS2_AutoTracking_IsRecordingActive()) {
        AT_L(0x120) += v;
    }
}

void RS2_AutoTracking_libs::RS2_AutoTracking_Notify_FightReward(long v) {
    SCR2CPP_Context ctx(m_scr);
    AT_L(0xf8) += v;
}

void RS2_AutoTracking_libs::RS2_AutoTracking_Notify_Pickup(long a, long b, long c) {
    SCR2CPP_Context ctx(m_scr);
    if (RS2_AutoTracking_IsRecordingActive()) {
        switch (c) {
        case 1:
            switch (a) {
            case 2: AT_L(0xfc) += b; break;
            case 3: AT_L(0x100) += b; break;
            case 1: break;
            case 8: AT_L(0x10c) += b; break;
            case 7: AT_L(0x108) += b; break;
            default: AT_L(0x110) += b; break;
            }
            break;
        case 7:
            AT_L(0xf4) += 5000;
            break;
        }
    }
}

void RS2_AutoTracking_libs::RS2_AutoTracking_Notify_FightingScore(long v) {
    SCR2CPP_Context ctx(m_scr);
    AT_L(0xec) += v;
}

void RS2_AutoTracking_libs::RS2_AutoTracking_NotifyLastCheckpoint(unsigned long v) {
    SCR2CPP_Context ctx(m_scr);
    AT_L(0x134) = v;
}

void RS2_AutoTracking_libs::RS2_AutoTracking_NotifyPlayerDeath() {
    long b[9];
    SCR2CPP_Context ctx(m_scr);
    if (RS2_AutoTracking_IsRecordingActive()) {
        AT_L(0x38) = 1;
        if (AT_L(0x24) == 0 && AT_L(0x20) == 0) goto L_A8C;
        if (AT_L(0x1c) != 0 && AT_L(0x24) != 0) {
            float f = AT_F(0);
            b[0] = 1; b[1] = AT_L(0x1c); b[2] = 0;
            RS2_AutoTracking_Record(12, f, b);
        }
        if (AT_L(0x18) != 0 && AT_L(0x20) != 0) {
            float f = AT_F(0);
            b[0] = 1; b[1] = AT_L(0x18); b[2] = 0;
            RS2_AutoTracking_Record(3, f, b);
        }
        AT_L(0x18) = 0;
        AT_L(0x1c) = 0;
        AT_L(0x24) = 0;
        AT_L(0x20) = 0;
        RS2_AutoTracking_Log_Combat_Actions();
        RS2_AutoTracking_SetCombatRecording(0);
    L_A8C:
        {
            float f = AT_F(0);
            b[0] = 0; b[1] = 0;
            RS2_AutoTracking_Record(13, f, b);
        }
    }
}

void RS2_AutoTracking_libs::RS2_AutoTracking_Notify_Combat_Action(long p1, long p2) {
    SCR2CPP_Context ctx(m_scr);
    if (RS2_AutoTracking_IsCombatRecordingActionActive()) {
        switch (p1) {
        case 0: *(long*)((char*)m_vars + 0x40 + p2 * 4) += 1; break;
        case 1: *(long*)((char*)m_vars + 0x64 + p2 * 4) += 1; break;
        case 2: *(long*)((char*)m_vars + 0x74 + p2 * 4) += 1; break;
        case 3: *(long*)((char*)m_vars + 0x88 + p2 * 4) += 1; break;
        case 4: *(long*)((char*)m_vars + 0xac + p2 * 4) += 1; break;
        case 5: *(long*)((char*)m_vars + 0xd8 + p2 * 4) += 1; break;
        }
    }
}

void RS2_AutoTracking_libs::RS2_AutoTracking_Notify_Slash(long p) {
    SCR2CPP_Context ctx(m_scr);
    long code;
    switch (p) {
    case 1: case 2: code = 0; break;
    case 3: code = 1; break;
    case 4: case 5: code = 2; break;
    }
    RS2_AutoTracking_Notify_Combat_Action(0, code);
}

void RS2_AutoTracking_libs::RS2_AutoTracking_Notify_Shoot() {
    SCR2CPP_Context ctx(m_scr);
    long g = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13E6C)))->PawnPlr_GetGunType();
    long code = g;
    switch (g) {
    case 0: code = 0; break;
    case 1: code = 1; break;
    case 2: code = 2; break;
    case 3: code = 3; break;
    }
    RS2_AutoTracking_Notify_Combat_Action(1, code);
}

void RS2_AutoTracking_libs::RS2_AutoTracking_Notify_HiddenMove(long p) {
    SCR2CPP_Context ctx(m_scr);
    switch (p) {
    case 6: RS2_AutoTracking_Notify_Combat_Action(3, 7); break;
    case 3: RS2_AutoTracking_Notify_Combat_Action(3, 6); break;
    case 2: RS2_AutoTracking_Notify_Combat_Action(3, 5); break;
    case 7: RS2_AutoTracking_Notify_Combat_Action(3, 3); break;
    case 1: RS2_AutoTracking_Notify_Combat_Action(3, 0); break;
    case 5: RS2_AutoTracking_Notify_Combat_Action(3, 4); break;
    case 0: RS2_AutoTracking_Notify_Combat_Action(3, 1); break;
    case 4: RS2_AutoTracking_Notify_Combat_Action(3, 2); break;
    }
}

void RS2_AutoTracking_libs::RS2_AutoTracking_Log_Combat_Power() {
    SCR2CPP_Context ctx(m_scr);
    float f = AT_F(0);
    long b[9];
    b[0] = AT_L(0x74); b[1] = AT_L(0x78); b[2] = AT_L(0x7c); b[3] = AT_L(0x80); b[4] = AT_L(0x84);
    b[5] = 0; b[6] = 0; b[7] = 0; b[8] = 0;
    RS2_AutoTracking_Record(0x13, f, b);
}

void RS2_AutoTracking_libs::RS2_AutoTracking_Log_Combat_Moves() {
    SCR2CPP_Context ctx(m_scr);
    float f = AT_F(0);
    long b[9];
    b[0] = AT_L(0x40); b[1] = AT_L(0x44); b[2] = AT_L(0x48); b[3] = AT_L(0x4c); b[4] = AT_L(0x50);
    b[5] = AT_L(0x54); b[6] = AT_L(0x58); b[7] = AT_L(0x5c); b[8] = AT_L(0x60);
    RS2_AutoTracking_Record(0x11, f, b);
}

void RS2_AutoTracking_libs::RS2_AutoTracking_Log_Combat_Shoot() {
    SCR2CPP_Context ctx(m_scr);
    float f = AT_F(0);
    long b[9];
    b[0] = AT_L(0x64); b[1] = AT_L(0x68); b[2] = AT_L(0x6c); b[3] = AT_L(0x70);
    b[4] = 0; b[5] = 0; b[6] = 0; b[7] = 0; b[8] = 0;
    RS2_AutoTracking_Record(0x12, f, b);
}

void RS2_AutoTracking_libs::RS2_AutoTracking_Log_Combat_Hidden() {
    SCR2CPP_Context ctx(m_scr);
    float f = AT_F(0);
    long b[9];
    b[0] = AT_L(0x88); b[1] = AT_L(0x8c); b[2] = AT_L(0x90); b[3] = AT_L(0x94);
    b[4] = AT_L(0x98); b[5] = AT_L(0x9c); b[6] = AT_L(0xa0); b[7] = AT_L(0xa4); b[8] = 0;
    RS2_AutoTracking_Record(0x14, f, b);
}

void RS2_AutoTracking_libs::RS2_AutoTracking_Log_Combat_FK() {
    SCR2CPP_Context ctx(m_scr);
    float f = AT_F(0);
    long b[9];
    b[0] = AT_L(0xac); b[1] = AT_L(0xb0); b[2] = AT_L(0xb4);
    b[3] = 0; b[4] = 0; b[5] = 0; b[6] = 0; b[7] = 0; b[8] = 0;
    RS2_AutoTracking_Record(0x15, f, b);
    b[0] = AT_L(0xb8); b[1] = AT_L(0xbc); b[2] = AT_L(0xc0); b[3] = AT_L(0xc4);
    b[4] = AT_L(0xc8); b[5] = AT_L(0xcc); b[6] = AT_L(0xd0); b[7] = AT_L(0xd4);
    RS2_AutoTracking_Record(0x16, f, b);
}

void RS2_AutoTracking_libs::RS2_AutoTracking_Log_Combat_Clear() {
    SCR2CPP_Context ctx(m_scr);
    long i;
    for (i = 0; i < 11; i++) *(long*)((char*)m_vars + 0xac + i * 4) = 0;
    for (i = 0; i < 9; i++) *(long*)((char*)m_vars + 0x88 + i * 4) = 0;
    for (i = 0; i < 9; i++) *(long*)((char*)m_vars + 0x40 + i * 4) = 0;
    for (i = 0; i < 5; i++) *(long*)((char*)m_vars + 0x74 + i * 4) = 0;
    for (i = 0; i < 4; i++) *(long*)((char*)m_vars + 0x64 + i * 4) = 0;
    for (i = 0; i < 6; i++) *(long*)((char*)m_vars + 0xd8 + i * 4) = 0;
}

long RS2_AutoTracking_libs::RS2_AutoTracking_Log_IsCombatActionHappended(long p) {
    SCR2CPP_Context ctx(m_scr);
    long i;
    switch (p) {
    case 4:
        for (i = 0; i < 11; i++) if (*(long*)((char*)m_vars + 0xac + i * 4)) { long rv = 1; return rv; }
        { long rv = 0; return rv; }
    case 3:
        for (i = 0; i < 9; i++) if (*(long*)((char*)m_vars + 0x88 + i * 4)) { long rv = 1; return rv; }
        { long rv = 0; return rv; }
    case 0:
        for (i = 0; i < 9; i++) if (*(long*)((char*)m_vars + 0x40 + i * 4)) { long rv = 1; return rv; }
        { long rv = 0; return rv; }
    case 2:
        for (i = 0; i < 5; i++) if (*(long*)((char*)m_vars + 0x74 + i * 4)) { long rv = 1; return rv; }
        { long rv = 0; return rv; }
    case 1:
        for (i = 0; i < 4; i++) if (*(long*)((char*)m_vars + 0x64 + i * 4)) { long rv = 1; return rv; }
        { long rv = 0; return rv; }
    case 5:
        for (i = 0; i < 6; i++) if (*(long*)((char*)m_vars + 0xd8 + i * 4)) { long rv = 1; return rv; }
        { long rv = 0; return rv; }
    }
    return 0;
}

void RS2_AutoTracking_libs::RS2_AutoTracking_Log_Combat_Report() {
    SCR2CPP_Context ctx(m_scr);
    float f = AT_F(0);
    long b[9];
    b[0] = AT_L(0xd8); b[1] = AT_L(0xdc); b[2] = AT_L(0xe0); b[3] = AT_L(0xe4);
    b[4] = AT_L(0xe8); b[5] = AT_L(0xec); b[6] = 0; b[7] = 0; b[8] = 0;
    RS2_AutoTracking_Record(0x17, f, b);
}

void RS2_AutoTracking_libs::RS2_AutoTracking_Log_Combat_Actions() {
    SCR2CPP_Context ctx(m_scr);
    if (RS2_AutoTracking_Log_IsCombatActionHappended(4)) RS2_AutoTracking_Log_Combat_FK();
    if (RS2_AutoTracking_Log_IsCombatActionHappended(3)) RS2_AutoTracking_Log_Combat_Hidden();
    if (RS2_AutoTracking_Log_IsCombatActionHappended(0)) RS2_AutoTracking_Log_Combat_Moves();
    if (RS2_AutoTracking_Log_IsCombatActionHappended(2)) RS2_AutoTracking_Log_Combat_Power();
    if (RS2_AutoTracking_Log_IsCombatActionHappended(1)) RS2_AutoTracking_Log_Combat_Shoot();
    if (RS2_AutoTracking_Log_IsCombatActionHappended(5)) RS2_AutoTracking_Log_Combat_Report();
    RS2_AutoTracking_Log_Combat_Clear();
}

void RS2_AutoTracking_libs::RS2_AutoTracking_Notify_Power(long p) {
    SCR2CPP_Context ctx(m_scr);
    RS2_AutoTracking_Notify_Combat_Action(2, p);
}

void RS2_AutoTracking_libs::RS2_AutoTracking_Notify_FinishKill(long a, long b) {
    SCR2CPP_Context ctx(m_scr);
    switch (a + 1) {
    case 0:
        switch (b) {
        case 3: RS2_AutoTracking_Notify_Combat_Action(4, 1); break;
        case 1: RS2_AutoTracking_Notify_Combat_Action(4, 2); break;
        case 0: RS2_AutoTracking_Notify_Combat_Action(4, 0); break;
        }
        break;
    case 7: RS2_AutoTracking_Notify_Combat_Action(4, 10); break;
    case 4: RS2_AutoTracking_Notify_Combat_Action(4, 9); break;
    case 3: RS2_AutoTracking_Notify_Combat_Action(4, 8); break;
    case 8: RS2_AutoTracking_Notify_Combat_Action(4, 6); break;
    case 2: RS2_AutoTracking_Notify_Combat_Action(4, 3); break;
    case 6: RS2_AutoTracking_Notify_Combat_Action(4, 7); break;
    case 1: RS2_AutoTracking_Notify_Combat_Action(4, 4); break;
    case 5: RS2_AutoTracking_Notify_Combat_Action(4, 5); break;
    }
    RS2_AutoTracking_Notify_Combat_Action(5, 1);
}

void RS2_AutoTracking_libs::RS2_AutoTracking_Notify_Dash(long p) {
    SCR2CPP_Context ctx(m_scr);
    switch (p) {
    case 0: case 1: RS2_AutoTracking_Notify_Combat_Action(0, 3); break;
    case 2: RS2_AutoTracking_Notify_Combat_Action(0, 4); break;
    case 3: RS2_AutoTracking_Notify_Combat_Action(0, 5); break;
    }
}

void RS2_AutoTracking_libs::RS2_AutoTracking_Notify_EnemyKilled(long p) {
    SCR2CPP_Context ctx(m_scr);
    switch (p) {
    case 1: RS2_AutoTracking_Notify_Combat_Action(5, 2); break;
    case 2: RS2_AutoTracking_Notify_Combat_Action(5, 3); break;
    }
    RS2_AutoTracking_Notify_Combat_Action(5, 0);
}

void RS2_AutoTracking_libs::RS2_AutoTracking_Notify_Parry(long p) {
    SCR2CPP_Context ctx(m_scr);
    RS2_AutoTracking_Notify_Combat_Action(0, p);
}

void RS2_AutoTracking_libs::RS2_AutoTracking_Notify_DroneKilled() {
    SCR2CPP_Context ctx(m_scr);
    RS2_AutoTracking_Notify_Combat_Action(5, 4);
    RS2_AutoTracking_Notify_Combat_Action(5, 0);
}

void RS2_AutoTracking_libs::RS2_AutoTracking_Log_PlayerInfos() {
    SCR2CPP_Context ctx(m_scr);
    RS2_AutoTracking_Log_SessionIdentifier();
    RS2_AutoTracking_Log_World();
    RS2_AutoTracking_Log_Ammo();
    RS2_AutoTracking_Log_Money();
    RS2_AutoTracking_Log_MoneyExchange();
}



void RS2_AutoTracking_libs::Actor_CheckpointExchange(long* data, long mode) {
    SCR2CPP_Context ctx(m_scr);
    if (mode != 0) {
        AT_L(0x138) = data[0];
        AT_L(0x134) = data[1];
        if ((unsigned long)AT_L(0x138) != RS2_AutoTracking_GetCurrentMapKey()) {
            RS2_AutoTracking_Notify_Map_Event(0);
            AT_L(0x138) = (long)RS2_AutoTracking_GetCurrentMapKey();
            AT_L(0x134) = -1;
        } else {
            if ((unsigned long)AT_L(0x134) == 0xffffffff) {
                RS2_AutoTracking_Notify_Map_Event(1);
                RS2_AutoTracking_Log_CheckPointEvent(mode);
            } else {
                RS2_AutoTracking_Log_CheckPointEvent(mode);
            }
        }
    } else {
        data[0] = AT_L(0x138);
        data[1] = AT_L(0x134);
        RS2_AutoTracking_Log_PlayerInfos();
        RS2_AutoTracking_Log_CheckPointEvent(mode);
    }
}

long RS2_AutoTracking_libs::Actor_CheckpointPersistancy() {
    SCR2CPP_Context ctx(m_scr);
    return 4;
}

long RS2_AutoTracking_libs::AutoTracking_Last_Init(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    OBJ_ControlSet_C(m_obj, 0x8000, 0);
    ((CheckPoint_LIB*)this)->Actor_UpdateDataFromLastCheckpoint(ObjMe());
    return 1;
}

long RS2_AutoTracking_libs::TRIGGER_AutoTracking_Last_Init(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_AutoTracking_libs*)self)->AutoTracking_Last_Init(stk);
}





RS2_AutoTracking_libs::RS2_AutoTracking_libs(SCR* scr) {
    CheckPoint_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

RS2_AutoTracking_libs::~RS2_AutoTracking_libs() {}

void RS2_AutoTracking_libs::StaticInit() {
    RS2_AutoTracking_Dump_StaticInit();
    RS2_AutoTracking_Base_StaticInit();
    RS2_AutoTracking_Checkpoints_StaticInit();
    RS2_AutoTracking_Public_StaticInit();
}

void RS2_AutoTracking_libs::Init(SCR* scr) {
    m_initDump = RS2_AutoTracking_Dump_Init(scr);
    m_initBase = RS2_AutoTracking_Base_Init(scr);
    m_initChk = RS2_AutoTracking_Checkpoints_Init(scr);
    m_initPub = RS2_AutoTracking_Public_Init(scr);
}

void RS2_AutoTracking_libs::RS2_AutoTracking_Base_StaticInit() {
    lbl_1_bss_A18 = (void*)LOA_pt_KeySearchRealAddress(0xa9300199, 0);
}

long RS2_AutoTracking_libs::RS2_AutoTracking_Base_Init(SCR* scr) {
    return 0;
}

void RS2_AutoTracking_libs::RS2_AutoTracking_Checkpoints_StaticInit() {
}

long RS2_AutoTracking_libs::RS2_AutoTracking_Checkpoints_Init(SCR* scr) {
    return 0;
}

void RS2_AutoTracking_libs::RS2_AutoTracking_Public_StaticInit() {
}

long RS2_AutoTracking_libs::RS2_AutoTracking_Public_Init(SCR* scr) {
    return 0;
}
