#include "ai2cpp/interfaces.h"

struct S_Message { long a, b, c; };
struct SCR_tt_Signal_ { long a, b, c; char pad[0x54 - 12]; };
struct SCR_tt_Trigger_ { char pad[0xE0]; };

void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
long SCR_ObjMe_C();
long SCR_StringIDIsValid_C(SCR_tt_StringID_& id);
long SCR_IsValidTrigger_C(SCR_tt_Trigger_* t);
void SCR_CallTrigger_C(SCR_tt_Trigger_* t);
struct TXT_tt_TextEval_;
unsigned short* TXT_cwstr_C(TXT_tt_TextEval_* p);
long SCR_CreateSignal(SCR* scr, char* name, long (*cb)(void*, ViD_tt_Stock_&));
void SCR_CBAdd_C(SCR* scr, long n, SCR_tt_Signal_* sig);

struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }

class RS2_ShopManager_libs {
public:
    long RS2_ShopManager_IsRewardUnlocked(long, long);
    long RS2_ShopManager_GetRewardNameToInt(long, long);
    void RS2_ShopManager_RewardUnLock(long, long);
};

class RS2_Hud_libs {
public:
    void RS2_Hud_Quests_AddToDisplayCompleteStack(long, float, unsigned short*, long, long, SCR_tt_Trigger_);
};

class RS2_QuestManager_libs {
public:
    long QuestManager_GetCurrentTier();
    long QuestManager_IsUnlockTier();
    long QuestManager_IsQuestValidated(long);
    void QuestManager_UnlockTier(long);
    void QuestManager_SetUpdateMissionBoards(long);
    void QuestManager_SetCurrentTier(long);
    void QuestManager_RegisterQuest(object);
    void QuestManager_UnregisterQuest(object);
};

class RS2_Quest_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB, public virtual Message_LIB {
public:
    void* m_vars;   // 0x10
    void* m_initVars;   // 0x14
    void* m_staticVars;   // 0x18
    char m_pad1C[0xC];   // unknown members up to 0x28
    RS2_Quest_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Quest_libs();
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    long Quest_GetStartParentIDAt(long idx);
    long Quest_GetRelatedSafeplace();
    long Quest_GetMissionBoardSlot();
    long Quest_GetGroupToSpecialChallenge();
    long Quest_GetRPGroupToSpecialChallenge();
    SCR_tt_StringID_ Quest_TxtName();
    SCR_tt_StringID_ Quest_TxtDesc();
    long Quest_TxgBriefing();
    long Quest_Txt_RewardId();
    long Quest_IsRewardWin();
    long Quest_SpecialChallenge_GetState(long);
    object Quest_SpecialChallenge_GetTeleportPoint();
    long Quest_SpecialChallenge_GetDifficulty(long);
    long Quest_SpecialChallenge_GetNumber();
    object Quest_SpecialChallenge_Get(long);
    long Quest_GetQuestMap();
    void Quest_SetSpecialChallenge(long);
    long Quest_GetSafePlaceKey();
    void Quest_UnlockSpecialChallenge();
    void Quest_RemoveChallengeMsgID();
    void Quest_SendChallengeMsgId();
    void Quest_ChangeStateTo(long st, long unused);
    long Quest_AreAllParentsValidated();
    void Quest_CheckAcceptation();
    void Quest_CheckActivation();
    long Quest_GetType();
    long Quest_GetTier();
    long Quest_GetId();
    SCR_tt_StringID_ Quest_NameId();
    long Quest_GetState();
    void Quest_Init();
    void Quest_Update();
    long Quest_OnDestroy(ViD_tt_Stock_& stk);
    long Quest_FirstInit(ViD_tt_Stock_& stk);
    long Quest_LastInit(ViD_tt_Stock_& stk);
    static long TRIGGER_Quest_OnDestroy(void* self, ViD_tt_Stock_& stk);
};

long RS2_Quest_libs::Quest_GetStartParentIDAt(long idx) {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0xa60 + idx * 4);
}

long RS2_Quest_libs::Quest_GetRelatedSafeplace() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0x14);
}

long RS2_Quest_libs::Quest_GetMissionBoardSlot() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0xa5c);
}

long RS2_Quest_libs::Quest_GetGroupToSpecialChallenge() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0xac8);
}

long RS2_Quest_libs::Quest_GetRPGroupToSpecialChallenge() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0xacc);
}

SCR_tt_StringID_ RS2_Quest_libs::Quest_TxtName() {
    SCR2CPP_Context ctx(m_scr);
    SCR_tt_StringID_ r;
    r.id = *(unsigned long*)((char*)m_initVars + 0x2c);
    r.id2 = *(unsigned long*)((char*)m_initVars + 0x30);
    return r;
}

SCR_tt_StringID_ RS2_Quest_libs::Quest_TxtDesc() {
    SCR2CPP_Context ctx(m_scr);
    SCR_tt_StringID_ r;
    r.id = *(unsigned long*)((char*)m_initVars + 0x34);
    r.id2 = *(unsigned long*)((char*)m_initVars + 0x38);
    return r;
}

long RS2_Quest_libs::Quest_TxgBriefing() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0x3c);
}

long RS2_Quest_libs::Quest_Txt_RewardId() {
    SCR2CPP_Context ctx(m_scr);
    RS2_ShopManager_libs* sm = (RS2_ShopManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e98));
    return sm->RS2_ShopManager_GetRewardNameToInt(0x1e, *(long*)((char*)m_initVars + 0x24));
}

long RS2_Quest_libs::Quest_IsRewardWin() {
    SCR2CPP_Context ctx(m_scr);
    RS2_ShopManager_libs* sm = (RS2_ShopManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e98));
    return sm->RS2_ShopManager_IsRewardUnlocked(0x1e, *(long*)((char*)m_initVars + 0x24));
}

long RS2_Quest_libs::Quest_SpecialChallenge_GetState(long) {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

object RS2_Quest_libs::Quest_SpecialChallenge_GetTeleportPoint() {
    SCR2CPP_Context ctx(m_scr);
    return *(object*)((char*)m_initVars + 0xac4);
}

long RS2_Quest_libs::Quest_SpecialChallenge_GetDifficulty(long) {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

long RS2_Quest_libs::Quest_SpecialChallenge_GetNumber() {
    SCR2CPP_Context ctx(m_scr);
    long n = 0;
    for (int i = 0; i < 5; i++) {
        if (*(long*)((char*)m_initVars + 0xab0 + i * 4) == 0) break;
        n++;
    }
    return n;
}

object RS2_Quest_libs::Quest_SpecialChallenge_Get(long idx) {
    SCR2CPP_Context ctx(m_scr);
    return *(object*)((char*)m_initVars + 0xab0 + idx * 4);
}

long RS2_Quest_libs::Quest_GetQuestMap() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0xa58);
}

void RS2_Quest_libs::Quest_SetSpecialChallenge(long v) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 0xb0c) = v;
}

long RS2_Quest_libs::Quest_GetSafePlaceKey() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0xb60);
}

void RS2_Quest_libs::Quest_UnlockSpecialChallenge() {
    SCR2CPP_Context ctx(m_scr);
}

// NONMATCHING: 92.8% register allocation of loop vars and msg slot differs; pre-upcast null check handled via Message_LIB cast
void RS2_Quest_libs::Quest_RemoveChallengeMsgID() {
    SCR2CPP_Context ctx(m_scr);
    int i = 0;
    long off = 0;
    for (; i < 5; i++) {
        if (SCR_StringIDIsValid_C(*(SCR_tt_StringID_*)((char*)m_initVars + 0xad0 + off))) {
            *(long*)((char*)m_initVars + 0xad8 + off) = 3;
            S_Message msg = *(S_Message*)((char*)m_initVars + 0xad0 + off);
            ((Message_LIB*)this)->MSGLIB_SendMessage(msg);
            *(long*)((char*)m_initVars + 0xad4 + off) = 0;
            *(long*)((char*)m_initVars + 0xad0 + off) = 0;
        }
        off += 0xc;
    }
}

// NONMATCHING: 97.8% register allocation of loop/msg pointer differs (target keeps msg addr in r30)
void RS2_Quest_libs::Quest_SendChallengeMsgId() {
    SCR2CPP_Context ctx(m_scr);
    long off = 0;
    for (int i = 0; i < 5; i++) {
        if (SCR_StringIDIsValid_C(*(SCR_tt_StringID_*)((char*)m_initVars + 0xa74 + off))) {
            S_Message msg = *(S_Message*)((char*)m_initVars + 0xa74 + off);
            ((Message_LIB*)this)->MSGLIB_SendMessage(msg);
            char* p = (char*)m_initVars + off;
            long w1 = *(long*)(p + 0xa78);
            long w0 = *(long*)(p + 0xa74);
            *(long*)(p + 0xad0) = w0;
            *(long*)(p + 0xad4) = w1;
            *(long*)(p + 0xad8) = *(long*)(p + 0xa7c);
        }
        off += 0xc;
    }
}

long RS2_Quest_libs::Quest_GetType() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0x18);
}

long RS2_Quest_libs::Quest_GetTier() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0x1c);
}

long RS2_Quest_libs::Quest_GetId() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0x10);
}

SCR_tt_StringID_ RS2_Quest_libs::Quest_NameId() {
    SCR2CPP_Context ctx(m_scr);
    SCR_tt_StringID_ r;
    r.id = *(unsigned long*)((char*)m_initVars + 0x2c);
    r.id2 = *(unsigned long*)((char*)m_initVars + 0x30);
    return r;
}

long RS2_Quest_libs::Quest_GetState() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)m_initVars;
}

void RS2_Quest_libs::Quest_Update() {
    SCR2CPP_Context ctx(m_scr);
    long st = *(long*)m_initVars;
    switch (st) {
    case 0: Quest_CheckActivation(); break;
    case 1: Quest_CheckActivation(); break;
    case 2: case 3: Quest_CheckAcceptation(); break;
    case 5: {
        long t = *(long*)((char*)m_initVars + 0x1c);
        RS2_QuestManager_libs* qm = (RS2_QuestManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 4));
        if (qm->QuestManager_GetCurrentTier() < t) {
            ((RS2_QuestManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 4)))->QuestManager_SetCurrentTier(t);
        }
        break;
    }
    }
}

void RS2_Quest_libs::Quest_CheckAcceptation() {
    SCR2CPP_Context ctx(m_scr);
    long ok = 0;
    if (*(long*)((char*)m_initVars + 0xa5c) < 0) {
        if (*(long*)((char*)m_initVars + 0x8) != 0) {
            ok = Quest_AreAllParentsValidated();
        }
    }
    if (ok) {
        Quest_ChangeStateTo(4, 1);
    }
}

void RS2_Quest_libs::Quest_CheckActivation() {
    SCR2CPP_Context ctx(m_scr);
    RS2_QuestManager_libs* qm = (RS2_QuestManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e94));
    long cur = qm->QuestManager_GetCurrentTier();
    long req = *(long*)((char*)m_initVars + 0x1c);
    if (req > cur + 1) goto CHK;
    if (((RS2_QuestManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e94)))->QuestManager_IsUnlockTier()) goto S3;
CHK:
    if (*(long*)((char*)m_initVars + 0x1c) > cur) goto S1;
S3:
    if (*(long*)m_initVars != 3) Quest_ChangeStateTo(3, 1);
    goto END;
S1:
    if (*(long*)m_initVars != 1) Quest_ChangeStateTo(1, 1);
END:
    ;
}

// NONMATCHING: 99.2% loop counter/offset register allocation differs (two li/addi pairs swapped)
long RS2_Quest_libs::Quest_AreAllParentsValidated() {
    SCR2CPP_Context ctx(m_scr);
    long off = 0;
    long id;
    for (int i = 0; i < 5; i++) {
        id = *(long*)((char*)m_initVars + 0xa60 + off);
        if (id >= 0) {
            if (!((RS2_QuestManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 4)))->QuestManager_IsQuestValidated(id)) {
                return 0;
            }
        }
        off += 4;
    }
    return 1;
}

// ---- ChangeStateTo ----
// NONMATCHING: 93.6% stack slot and register allocation differ in the state 4/5 loops and the trigger copy
void RS2_Quest_libs::Quest_ChangeStateTo(long st, long unused) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)m_initVars != st) {
        switch (st) {
        case 4: {
            long off = 0;
            int i = 0;
            for (; i < 5; i++) {
                if (SCR_IsValidTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + 0xb8 + off))) {
                    SCR_CallTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + 0xb8 + off));
                }
                off += 0xe0;
            }
            i = 0;
            off = 0;
            for (; i < 5; i++) {
                if (SCR_StringIDIsValid_C(*(SCR_tt_StringID_*)((char*)m_initVars + 0x40 + off))) {
                    S_Message msg = *(S_Message*)((char*)m_initVars + 0x40 + off);
                    ((Message_LIB*)this)->MSGLIB_SendMessage(msg);
                }
                off += 0xc;
            }
            break;
        }
        case 5: {
            {
                SCR2CPP_Context ctx2(m_scr);
            }
            *(long*)((char*)m_initVars + 0xb0c) = 0;
            if (*(long*)((char*)m_initVars + 0xc) == 0) {
                ((RS2_ShopManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e98)))->RS2_ShopManager_RewardUnLock(0x1e, *(long*)((char*)m_initVars + 0x24));
                unsigned short* txt = TXT_cwstr_C((TXT_tt_TextEval_*)((char*)m_initVars + 0x2c));
                ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->RS2_Hud_Quests_AddToDisplayCompleteStack(*(long*)((char*)m_initVars + 0x14), *(float*)((char*)m_initVars + 0x28), txt, 0x1e, *(long*)((char*)m_initVars + 0x24), *(SCR_tt_Trigger_*)((char*)m_initVars + 0x974));
            }
            long off = 0;
            int i = 0;
            for (; i < 5; i++) {
                if (SCR_IsValidTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + 0x518 + off))) {
                    SCR_CallTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + 0x518 + off));
                }
                off += 0xe0;
            }
            i = 0;
            off = 0;
            for (; i < 5; i++) {
                if (SCR_StringIDIsValid_C(*(SCR_tt_StringID_*)((char*)m_initVars + 0x7c + off))) {
                    S_Message msg = *(S_Message*)((char*)m_initVars + 0x7c + off);
                    ((Message_LIB*)this)->MSGLIB_SendMessage(msg);
                }
                off += 0xc;
            }
            ((RS2_QuestManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e94)))->QuestManager_UnlockTier(*(long*)((char*)m_initVars + 0x20));
            break;
        }
        }
        *(long*)m_initVars = st;
        ((RS2_QuestManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 4)))->QuestManager_SetUpdateMissionBoards(1);
    }
}

void RS2_Quest_libs::Quest_Init() {
    SCR2CPP_Context ctx(m_scr);
    *(void**)((char*)m_initVars + 4) = *(void**)((char*)SCR_go_GetUniverseInit() + 0x13e94);
}

long RS2_Quest_libs::Quest_OnDestroy(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    object o = ObjMe();
    ((RS2_QuestManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 4)))->QuestManager_UnregisterQuest(o);
    return 0;
}

void RS2_Quest_libs::MSGLIB_RegisterMe() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_Quest_libs::MSGLIB_ParseMessage(SCR_tt_StringID_ id, long arg) {
    SCR2CPP_Context ctx(m_scr);
}

long RS2_Quest_libs::Quest_FirstInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 4) == 0) {
        Quest_Init();
        object o = ObjMe();
        ((RS2_QuestManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 4)))->QuestManager_RegisterQuest(o);
    }
    SCR_tt_Signal_ sig;
    ((long (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(&sig, m_scr, (char*)"Quest_OnDestroy", &RS2_Quest_libs::TRIGGER_Quest_OnDestroy);
    SCR_CBAdd_C(m_scr, 0xdffff, &sig);
    return 1;
}

long RS2_Quest_libs::Quest_LastInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    object o = ObjMe();
    ((CheckPoint_LIB*)this)->Actor_UpdateDataFromLastCheckpoint(o);
    return 1;
}

long RS2_Quest_libs::TRIGGER_Quest_OnDestroy(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Quest_libs*)self)->Quest_OnDestroy(stk);
}
