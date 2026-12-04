#include "ai2cpp/interfaces.h"

// m_vars field access (m_vars is the _libs state block at +0x10)
#define IV(T, off) (*(T*)((char*)m_vars + (off)))
#define NATIVE(T, x) ((T*)SCR_go_GetNativeObject((SCR*)(x)))

struct TXT_tt_TextEval_ { long a; long b; };
struct MDF;

// ---- helper classes referenced from this file (declared only) ----
class RS2_Objective_libs {
public:
    TXT_tt_TextEval_ RS2_Objective_GetUpdateText();
    long RS2_Objective_GetSubObjectiveCount();
    long RS2_Objective_GetSubObjectiveMax();
    long RS2_Objective_GetRelativeQuest();
    void RS2_Objective_Complete();
};

class RS2_Quest_libs {
public:
    long Quest_Txt_RewardId();
    long Quest_IsRewardWin();
    long Quest_GetState();
    long Quest_GetId();
    long Quest_GetTier();
    void Quest_ChangeStateTo(long, long);
};

class RS2_SafePlaceManager_libs {
public:
    object SafePlaceManager_GetDoorTeleporter();
    long SafePlaceManager_GetType();
    void SafePlaceManager_SetVideoLevel(long);
};

class RS2_SafePlaceMissionBoard_libs {
public:
    void SafePlaceMissionBoard_SetPlayerCanExit(long);
    void SafePlaceMissionBoard_Exit();
};

class RS2_DoorTeleporter_libs {
public:
    void DoorTeleporter_TeleportDoor(long);
};

// ---- free functions (declared only) ----
void SCR_string2unichar_C(long* d, char* s, long n);
void SCR_strformat_i_C(long* d, long* fmt, long n, long v);
char* SCR_unichar2string_C(long* s);
unsigned short* SCR_string2wstring_C(char* s);
long SCR_wstring2int_C(unsigned short* s);
char* SCR_wstring2string_C(unsigned short* s);
unsigned short* TXT_cwstr_C(TXT_tt_TextEval_* t);
void Debug_SetOutputNum(SCR* s, object o, long v);
void Debug_TraceString(SCR* s, object o, char* str);
void Debug_RestoreOutputNum(SCR* s, object o);
void Debug_Error(SCR* s, object o, char* str);
MDF* SCR_MdfRefResolve_C(unsigned long h);
unsigned long MDF_MdfRefGet_C(MDF* m);
float TIME_GetDT_C();
void* SCR_go_GetUniverseInit();
void* SCR_go_Realloc(void* p, unsigned long n);
void SCR_go_Free(void* p);
MDF* OBJ_MDFGet_C(OBJ* o, long a, long b);
void* SCR_go_GetNativeObject(SCR* s);

class RS2_QuestManager_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    char pad0C[4];
    void* m_vars;   // 0x10
    RS2_QuestManager_libs(SCR* scr);
    virtual ~RS2_QuestManager_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();

    // helpers defined in other packets (declared only)
    long QuestManager_GetCurrentObjective();
    SCR* QuestManager_Objectives_GetObj(long);
    long QuestManager_Objectives_GetObjQuestRelative(long);
    long QuestManager_Objectives_GetObjState(long);
    long QuestManager_Objectives_IsCompleteRelativeQuest(long);
    SCR* QuestIDToObj(long);
    TXT_tt_TextEval_ QuestManager_TxtName(long);
    TXT_tt_TextEval_ QuestManager_TxtDesc(long);
    long QuestManager_GetQuestState(long);
    long QuestManager_GetQuestStartParentIDAt(long, long);

    // functions of this packet
    TXT_tt_TextEval_ QuestManager_Txt_CurObjective();
    long QuestManager_GetCurObjectiveCount();
    long QuestManager_GetCurObjectiveMaxCount();
    long QuestManager_IsCurObjectiveCount();
    TXT_tt_TextEval_ QuestManager_Txt_Update(long);
    long QuestManager_Txt_RewardId(long);
    long QuestManager_IsRewardWin(long);
    long QuestManager_QuestName(long);
    char* QuestManager_QuestStringName(long);
    long QuestManager_QuestDesc(long);
    char* QuestManager_QuestStringDesc(long);
    long QuestManager_CurObjective();
    long QuestManager_QuestUpdate(long);
    char* QuestManager_QuestStringUpdate(long);
    long QuestManager_QuestReward(long);
    void QuestManager_QuestQueries_StaticInit();
    long QuestManager_QuestQueries_Init(SCR* scr);
    long QuestManager_CheckValideStateChange(MDF* mdf, long state);
    void QuestManager_DisplayLoop();
    void QuestManager_Warning(char* msg);
    void QuestManager_MenuInit();
    void QuestManager_ChangeQuestState(long idx, long state);
    void QuestManager_RegisterQuest(object o);
    long QuestManager_IsQuestValidated(long id);
    void QuestManager_UnregisterQuest(object o);
    long QuestManager_CheckUpdateMissionBoards();
    void QuestManager_SetUpdateMissionBoards(long v);
    void QuestManager_SetPlayerMissonBoardSnap(long v);
    void QuestManager_DeSnapFromMissionBoard();
    long QuestManager_TeleportSafePlaceDoor(long v);
    long QuestManager_SafePlaceManagerInit(MDF* mdf);
    void QuestManager_SafePlaceManagerVideoSet();
    long QuestManager_IsInSpecialChallenge();
    void QuestManager_StartSpecialChallenge(MDF* mdf);
    void QuestManager_StopSpecialChallenge();
    void QuestManager_CompleteAllRelativeObjective(long rel);
    long QuestManager_IsQuestInFamilyTree(long q);
    long QuestManager_BuildQuestFamilyTree(long root);
    void QuestManager_AdvanceToQuest(long q);
    long QuestManager_GetCurrentTier();
    void QuestManager_SetCurrentTier(long v);
    void QuestManager_UnlockTier(long t);
    void QuestManager_ValidNewUnlockTier();
    long QuestManager_IsMissionBoardUse();
    void QuestManager_UseMissionBoard(long v);
    long QuestManager_IsNewTier();
    void QuestManager_SetNewTier(long v);
    long QuestManager_IsUnlockTier();
    long QuestManager_GetTierNbQuest(long t);
    void QuestManager_TierUpdate();
};

TXT_tt_TextEval_ RS2_QuestManager_libs::QuestManager_Txt_CurObjective() {
    SCR2CPP_Context ctx(m_scr);
    long cur = QuestManager_GetCurrentObjective();
    if (cur >= 0) {
        RS2_Objective_libs* o = NATIVE(RS2_Objective_libs, QuestManager_Objectives_GetObj(cur));
        TXT_tt_TextEval_ r;
        TXT_tt_TextEval_ t = o->RS2_Objective_GetUpdateText();
        r.a = t.a;
        r.b = t.b;
        return r;
    }
    TXT_tt_TextEval_ res;
    MDF* mdf = SCR_MdfRefResolve_C(IV(unsigned long, 0x654));
    if (mdf != 0 && IV(long, 0x60) != 0) {
        res.a = IV(long, 0x34);
        res.b = IV(long, 0x38);
    } else {
        long n = IV(long, 0x0);
        res.a = *(long*)((char*)m_vars + 0xc + n * 8);
        res.b = *(long*)((char*)m_vars + 0x10 + n * 8);
    }
    return res;
}

long RS2_QuestManager_libs::QuestManager_GetCurObjectiveCount() {
    SCR2CPP_Context ctx(m_scr);
    long mx = 0;
    long sub = 0;
    long cur = QuestManager_GetCurrentObjective();
    if (cur >= 0) {
        sub = NATIVE(RS2_Objective_libs, QuestManager_Objectives_GetObj(cur))->RS2_Objective_GetSubObjectiveCount();
        mx = NATIVE(RS2_Objective_libs, QuestManager_Objectives_GetObj(cur))->RS2_Objective_GetSubObjectiveMax();
    }
    if (mx > 0) {
        long b2[10];
        long b1[10];
        SCR_string2unichar_C(b1, "%d", 10);
        SCR_strformat_i_C(b2, b1, 10, sub);
        return SCR_wstring2int_C(SCR_string2wstring_C(SCR_unichar2string_C(b2)));
    }
    return SCR_wstring2int_C(SCR_string2wstring_C(" "));
}

long RS2_QuestManager_libs::QuestManager_GetCurObjectiveMaxCount() {
    SCR2CPP_Context ctx(m_scr);
    long mx = 0;
    long cur = QuestManager_GetCurrentObjective();
    if (cur >= 0) {
        mx = NATIVE(RS2_Objective_libs, QuestManager_Objectives_GetObj(cur))->RS2_Objective_GetSubObjectiveMax();
    }
    if (mx > 0) {
        long b2[10];
        long b1[10];
        SCR_string2unichar_C(b1, "%d", 10);
        SCR_strformat_i_C(b2, b1, 10, mx);
        return SCR_wstring2int_C(SCR_string2wstring_C(SCR_unichar2string_C(b2)));
    }
    return SCR_wstring2int_C(SCR_string2wstring_C(" "));
}

long RS2_QuestManager_libs::QuestManager_IsCurObjectiveCount() {
    SCR2CPP_Context ctx(m_scr);
    long mx = 0;
    long cur = QuestManager_GetCurrentObjective();
    if (cur >= 0) {
        mx = NATIVE(RS2_Objective_libs, QuestManager_Objectives_GetObj(cur))->RS2_Objective_GetSubObjectiveMax();
    }
    if (mx > 0) {
        return 1;
    }
    return 0;
}

// NONMATCHING: 99.9% stack slots of the loop 2/3 result copies (target puts them below all call temps, reversed)
TXT_tt_TextEval_ RS2_QuestManager_libs::QuestManager_Txt_Update(long id) {
    SCR2CPP_Context ctx(m_scr);
    QuestIDToObj(id);
    TXT_tt_TextEval_ res;
    long i;
    for (i = 0; i < IV(long, 0x284); i++) {
        long rel = QuestManager_Objectives_GetObjQuestRelative((*(long*)((char*)m_vars + i * 4 + 0x1b8)));
        long st = QuestManager_Objectives_GetObjState((*(long*)((char*)m_vars + i * 4 + 0x1b8)));
        if (id == rel && (unsigned long)(st - 2) <= 1) {
            RS2_Objective_libs* o = NATIVE(RS2_Objective_libs, QuestManager_Objectives_GetObj((*(long*)((char*)m_vars + i * 4 + 0x1b8))));
            res = o->RS2_Objective_GetUpdateText();
            return res;
        }
    }
    for (i = 0; i < IV(long, 0x284); i++) {
        long rel = QuestManager_Objectives_GetObjQuestRelative((*(long*)((char*)m_vars + i * 4 + 0x1b8)));
        long st = QuestManager_Objectives_GetObjState((*(long*)((char*)m_vars + i * 4 + 0x1b8)));
        if (id == rel && st == 1) {
            RS2_Objective_libs* o = NATIVE(RS2_Objective_libs, QuestManager_Objectives_GetObj((*(long*)((char*)m_vars + i * 4 + 0x1b8))));
            TXT_tt_TextEval_ r;
            r = o->RS2_Objective_GetUpdateText();
            return r;
        }
    }
    for (i = 0; i < IV(long, 0x284); i++) {
        long rel = QuestManager_Objectives_GetObjQuestRelative((*(long*)((char*)m_vars + i * 4 + 0x1b8)));
        long st = QuestManager_Objectives_GetObjState((*(long*)((char*)m_vars + i * 4 + 0x1b8)));
        if (id == rel && st == 4 && QuestManager_Objectives_IsCompleteRelativeQuest((*(long*)((char*)m_vars + i * 4 + 0x1b8))) != 0) {
            RS2_Objective_libs* o = NATIVE(RS2_Objective_libs, QuestManager_Objectives_GetObj((*(long*)((char*)m_vars + i * 4 + 0x1b8))));
            TXT_tt_TextEval_ r;
            r = o->RS2_Objective_GetUpdateText();
            return r;
        }
    }
    return res;
}

long RS2_QuestManager_libs::QuestManager_Txt_RewardId(long id) {
    SCR2CPP_Context ctx(m_scr);
    SCR* q = QuestIDToObj(id);
    if (q != 0) {
        long r = NATIVE(RS2_Quest_libs, q)->Quest_Txt_RewardId();
        return r;
    }
    return -1;
}

long RS2_QuestManager_libs::QuestManager_IsRewardWin(long id) {
    SCR2CPP_Context ctx(m_scr);
    SCR* q = QuestIDToObj(id);
    if (q != 0) {
        long r = NATIVE(RS2_Quest_libs, q)->Quest_IsRewardWin();
        return r;
    }
    return -1;
}

long RS2_QuestManager_libs::QuestManager_QuestName(long id) {
    SCR2CPP_Context ctx(m_scr);
    if (id < 0) {
        return 0;
    }
    TXT_tt_TextEval_ t = QuestManager_TxtName(id);
    return SCR_wstring2int_C(TXT_cwstr_C(&t));
}

char* RS2_QuestManager_libs::QuestManager_QuestStringName(long id) {
    SCR2CPP_Context ctx(m_scr);
    if (id < 0) {
        char* e = "";
        return e;
    }
    TXT_tt_TextEval_ t = QuestManager_TxtName(id);
    char* r = SCR_wstring2string_C(TXT_cwstr_C(&t));
    return r;
}

long RS2_QuestManager_libs::QuestManager_QuestDesc(long id) {
    SCR2CPP_Context ctx(m_scr);
    if (id < 0) {
        return 0;
    }
    TXT_tt_TextEval_ t = QuestManager_TxtDesc(id);
    return SCR_wstring2int_C(TXT_cwstr_C(&t));
}

char* RS2_QuestManager_libs::QuestManager_QuestStringDesc(long id) {
    SCR2CPP_Context ctx(m_scr);
    if (id < 0) {
        char* e = "";
        return e;
    }
    TXT_tt_TextEval_ t = QuestManager_TxtDesc(id);
    char* r = SCR_wstring2string_C(TXT_cwstr_C(&t));
    return r;
}

long RS2_QuestManager_libs::QuestManager_CurObjective() {
    SCR2CPP_Context ctx(m_scr);
    TXT_tt_TextEval_ t = QuestManager_Txt_CurObjective();
    return SCR_wstring2int_C(TXT_cwstr_C(&t));
}

long RS2_QuestManager_libs::QuestManager_QuestUpdate(long id) {
    SCR2CPP_Context ctx(m_scr);
    if (id < 0) {
        return 0;
    }
    TXT_tt_TextEval_ t = QuestManager_Txt_Update(id);
    return SCR_wstring2int_C(TXT_cwstr_C(&t));
}

char* RS2_QuestManager_libs::QuestManager_QuestStringUpdate(long id) {
    SCR2CPP_Context ctx(m_scr);
    if (id < 0) {
        char* e = "";
        return e;
    }
    TXT_tt_TextEval_ t = QuestManager_Txt_Update(id);
    char* r = SCR_wstring2string_C(TXT_cwstr_C(&t));
    return r;
}

long RS2_QuestManager_libs::QuestManager_QuestReward(long id) {
    SCR2CPP_Context ctx(m_scr);
    if (id < 0) {
        return 0;
    }
    long r = QuestManager_Txt_RewardId(id);
    return r;
}

void RS2_QuestManager_libs::QuestManager_QuestQueries_StaticInit() {
}

long RS2_QuestManager_libs::QuestManager_QuestQueries_Init(SCR* scr) {
    return 0;
}

long RS2_QuestManager_libs::QuestManager_CheckValideStateChange(MDF* mdf, long ns) {
    SCR2CPP_Context ctx(m_scr);
    long r = 0;
    long st = NATIVE(RS2_Quest_libs, mdf)->Quest_GetState();
    switch (st) {
    case 0:
        if (ns == 4) r = 1;
        break;
    case 3:
        if (ns == 4) r = 1;
        break;
    case 4:
        if (ns == 5 || ns == 7) r = 1;
        break;
    case 5:
        if (ns > 1) r = 1;
        break;
    case 7:
        if ((unsigned long)(ns - 3) <= 1) r = 1;
        break;
    }
    return r;
}

struct RS2_QM_DispEntry_ { long f0, f1, f2, f3, f4, f5; float f6; };   // 0x1c bytes at m_vars+0x3d0

void RS2_QuestManager_libs::QuestManager_DisplayLoop() {
    SCR2CPP_Context ctx(m_scr);
    if (IV(long, 0x3c8) > 0) {
        if (IV(float, 0x3e8) <= 0.0f) {
            for (int i = 0; i < 4; i++) {
                (*(long*)((char*)m_vars + i * 0x1c + 0x3d0)) = (*(long*)((char*)m_vars + i * 0x1c + 0x3ec));
                (*(long*)((char*)m_vars + i * 0x1c + 0x3d4)) = (*(long*)((char*)m_vars + i * 0x1c + 0x3f0));
                (*(long*)((char*)m_vars + i * 0x1c + 0x3d8)) = (*(long*)((char*)m_vars + i * 0x1c + 0x3f4));
                (*(long*)((char*)m_vars + i * 0x1c + 0x3dc)) = (*(long*)((char*)m_vars + i * 0x1c + 0x3f8));
                (*(long*)((char*)m_vars + i * 0x1c + 0x3e0)) = (*(long*)((char*)m_vars + i * 0x1c + 0x3fc));
                (*(long*)((char*)m_vars + i * 0x1c + 0x3e4)) = (*(long*)((char*)m_vars + i * 0x1c + 0x400));
                (*(float*)((char*)m_vars + i * 0x1c + 0x3e8)) = (*(float*)((char*)m_vars + i * 0x1c + 0x404));
            }
            IV(long, 0x3c8) = IV(long, 0x3c8) - 1;
            if (IV(long, 0x3c8) == 0) {
                IV(float, 0x3e8) = -1.0f;
            }
        }
        IV(float, 0x3e8) -= TIME_GetDT_C();
    }
}

void RS2_QuestManager_libs::QuestManager_Warning(char* msg) {
    SCR2CPP_Context ctx(m_scr);
    Debug_SetOutputNum(m_scr, *(object*)&m_obj, 2);
    Debug_TraceString(m_scr, *(object*)&m_obj, "Quest Manager : ");
    Debug_TraceString(m_scr, *(object*)&m_obj, msg);
    Debug_RestoreOutputNum(m_scr, *(object*)&m_obj);
}

void RS2_QuestManager_libs::QuestManager_MenuInit() {
    SCR2CPP_Context ctx(m_scr);
}

void RS2_QuestManager_libs::QuestManager_ChangeQuestState(long idx, long state) {
    SCR2CPP_Context ctx(m_scr);
    MDF* q = (MDF*)(*(long*)((char*)m_vars + idx * 4 + 0x6c));
    if (q != 0) {
        if (QuestManager_CheckValideStateChange(q, state)) {
            NATIVE(RS2_Quest_libs, q)->Quest_ChangeStateTo(state, 1);
            *(long*)((char*)SCR_go_GetUniverseInit() + 0x13908) = 1;
        }
    } else {
        QuestManager_Warning("Trying to change state of an unreferenced Quest Id\n");
    }
}

static char lbl_1_rodata_1730[] = "Quest Manager : Quest has registred with an Id already used\n";
static char lbl_1_rodata_1770[] = "Quest Manager : Quest has registred with an invalid Id\n";
void RS2_QuestManager_libs::QuestManager_RegisterQuest(object o) {
    SCR2CPP_Context ctx(m_scr);
    MDF* mdf = OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0);
    long id = NATIVE(RS2_Quest_libs, mdf)->Quest_GetId();
    if ((unsigned long)id <= 0x1d) {
        if ((*(long*)((char*)m_vars + id * 4 + 0x6c)) == 0) {
            IV(MDF*, 0x6c + id * 4) = mdf;
            (*(long*)((char*)m_vars + NATIVE(RS2_Quest_libs, mdf)->Quest_GetTier() * 4 + 0x40)) += 1;
            IV(long, 0xe8) = IV(long, 0xe8) + 1;
        } else {
            Debug_Error(m_scr, *(object*)&m_obj, lbl_1_rodata_1730);
            return;
        }
    } else {
        Debug_Error(m_scr, *(object*)&m_obj, lbl_1_rodata_1770);
        return;
    }
}

long RS2_QuestManager_libs::QuestManager_IsQuestValidated(long id) {
    SCR2CPP_Context ctx(m_scr);
    long st = 0;
    if ((unsigned long)id <= 0x1d) {
        if ((*(long*)((char*)m_vars + id * 4 + 0x6c)) != 0) {
            st = NATIVE(RS2_Quest_libs, (*(long*)((char*)m_vars + id * 4 + 0x6c)))->Quest_GetState();
        } else {
            QuestManager_Warning("Trying to reach an unreferenced Quest Id\n");
        }
        if (st >= 5) {
            return 1;
        }
        return 0;
    }
    return 1;
}

void RS2_QuestManager_libs::QuestManager_UnregisterQuest(object o) {
    SCR2CPP_Context ctx(m_scr);
    MDF* mdf = OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0);
    for (long i = 0; i < 30; i++) {
        if ((unsigned long)mdf == (*(unsigned long*)((char*)m_vars + i * 4 + 0x6c))) {
            (*(long*)((char*)m_vars + i * 4 + 0x6c)) = 0;
            break;
        }
    }
}

long RS2_QuestManager_libs::QuestManager_CheckUpdateMissionBoards() {
    SCR2CPP_Context ctx(m_scr);
    return IV(long, 0x644);
}

void RS2_QuestManager_libs::QuestManager_SetUpdateMissionBoards(long v) {
    SCR2CPP_Context ctx(m_scr);
    IV(long, 0x644) = v;
}

void RS2_QuestManager_libs::QuestManager_SetPlayerMissonBoardSnap(long v) {
    SCR2CPP_Context ctx(m_scr);
    IV(long, 0x640) = v;
}

void RS2_QuestManager_libs::QuestManager_DeSnapFromMissionBoard() {
    SCR2CPP_Context ctx(m_scr);
    if (IV(long, 0x63c) != 0) {
        NATIVE(RS2_SafePlaceMissionBoard_libs, IV(long, 0x63c))->SafePlaceMissionBoard_SetPlayerCanExit(1);
        NATIVE(RS2_SafePlaceMissionBoard_libs, IV(long, 0x63c))->SafePlaceMissionBoard_Exit();
    }
}

long RS2_QuestManager_libs::QuestManager_TeleportSafePlaceDoor(long v) {
    SCR2CPP_Context ctx(m_scr);
    MDF* mdf = SCR_MdfRefResolve_C(IV(unsigned long, 0x654));
    if (mdf != 0) {
        object dt = NATIVE(RS2_SafePlaceManager_libs, mdf)->SafePlaceManager_GetDoorTeleporter();
        MDF* tp = OBJ_MDFGet_C((OBJ*)dt.m_handle, 0, 0);
        NATIVE(RS2_DoorTeleporter_libs, tp)->DoorTeleporter_TeleportDoor(v);
        return 1;
    }
    IV(long, 0x654) = 0;
    return 0;
}

long RS2_QuestManager_libs::QuestManager_SafePlaceManagerInit(MDF* mdf) {
    SCR2CPP_Context ctx(m_scr);
    IV(unsigned long, 0x654) = MDF_MdfRefGet_C(mdf);
    long t = NATIVE(RS2_SafePlaceManager_libs, mdf)->SafePlaceManager_GetType();
    if ((unsigned long)t <= 4) {
        return (*(long*)((char*)m_vars + t * 4 + 0x290));
    }
    return -1;
}

void RS2_QuestManager_libs::QuestManager_SafePlaceManagerVideoSet() {
    long v;
    SCR2CPP_Context ctx(m_scr);
    if (IV(long, 0x654) != 0) {
        MDF* mdf = SCR_MdfRefResolve_C(IV(unsigned long, 0x654));
        if (mdf != 0) {
            long t = NATIVE(RS2_SafePlaceManager_libs, mdf)->SafePlaceManager_GetType();
            if ((unsigned long)t <= 4) {
                v = (*(long*)((char*)m_vars + t * 4 + 0x290));
                if (v > -1) {
                    NATIVE(RS2_SafePlaceManager_libs, mdf)->SafePlaceManager_SetVideoLevel(v);
                }
            }
        }
    }
}

long RS2_QuestManager_libs::QuestManager_IsInSpecialChallenge() {
    SCR2CPP_Context ctx(m_scr);
    return IV(long, 0x658);
}

void RS2_QuestManager_libs::QuestManager_StartSpecialChallenge(MDF* mdf) {
    SCR2CPP_Context ctx(m_scr);
    IV(long, 0x658) = 1;
    IV(MDF*, 0x65c) = mdf;
}

void RS2_QuestManager_libs::QuestManager_StopSpecialChallenge() {
    SCR2CPP_Context ctx(m_scr);
    IV(long, 0x658) = 0;
    IV(long, 0x65c) = 0;
    *(long*)((char*)SCR_go_GetUniverseInit() + 0x13e40) = -1;
}

void RS2_QuestManager_libs::QuestManager_CompleteAllRelativeObjective(long rel) {
    SCR2CPP_Context ctx(m_scr);
    long off;
    long i = 0;
    off = 0;
    for (; i < IV(long, 0x284); i++, off += 4) {
        if (NATIVE(RS2_Objective_libs, (*(long*)((char*)m_vars + off + 0xf0)))->RS2_Objective_GetRelativeQuest() == rel) {
            NATIVE(RS2_Objective_libs, (*(long*)((char*)m_vars + off + 0xf0)))->RS2_Objective_Complete();
        }
    }
}

long RS2_QuestManager_libs::QuestManager_IsQuestInFamilyTree(long q) {
    SCR2CPP_Context ctx(m_scr);
    long n = IV(long, 0x62c);
    for (long i = 0; i < n; i++) {
        if (q == ((long*)IV(void*, 0x634))[i]) {
            return 1;
        }
    }
    return 0;
}

long RS2_QuestManager_libs::QuestManager_BuildQuestFamilyTree(long root) {
    SCR2CPP_Context ctx(m_scr);
    long init; char* v; long grow; long rv; long i; long p;
    init = 100;
    for (i = 0; i < 5; i++) {
        p = QuestManager_GetQuestStartParentIDAt(root, i);
        if (p != -1) {
            if (QuestManager_IsQuestInFamilyTree(p) == 0) {
                v = (char*)m_vars;
                unsigned long cap = *(unsigned long*)(v + 0x630);
                if (*(unsigned long*)(v + 0x62c) == cap) {
                    unsigned long c1 = cap + 1;
                    if (c1 > cap) {
                        if (*(long*)(v + 0x628) == 0) {
                            *(long*)(v + 0x628) = init;
                        }
                        grow = c1 + *(long*)(v + 0x628);
                        *(void**)(v + 0x634) = SCR_go_Realloc(*(void**)(v + 0x634), grow * 4);
                        *(long*)(v + 0x630) = grow;
                    }
                }
                long cnt = *(long*)(v + 0x62c);
                ((long*)*(void**)(v + 0x634))[cnt] = p;
                *(long*)(v + 0x62c) = *(long*)(v + 0x62c) + 1;
                QuestManager_BuildQuestFamilyTree(p);
            }
        }
    }
    rv = IV(long, 0x62c);
    return rv;
}

struct QM_Arr { long count; long cap; void* data; };   // family-tree array at m_vars+0x62c
void RS2_QuestManager_libs::QuestManager_AdvanceToQuest(long q) {
    SCR2CPP_Context ctx(m_scr);
    long n = QuestManager_BuildQuestFamilyTree(q);
    for (long i = 0; i < n; i++) {
        long id = ((long*)IV(void*, 0x634))[i];
        if (id < 200) {
            long h = *(long*)((char*)m_vars + id * 4 + 0x6c);
            if (h != 0) {
                QuestManager_CompleteAllRelativeObjective(id);
                NATIVE(RS2_Quest_libs, h)->Quest_ChangeStateTo(5, 0);
            }
        }
    }
    if (q < 200) {
        if (*(long*)((char*)m_vars + q * 4 + 0x6c) != 0) {
            NATIVE(RS2_Quest_libs, *(long*)((char*)m_vars + q * 4 + 0x6c))->Quest_ChangeStateTo(4, 1);
        }
    }
    QM_Arr* a = (QM_Arr*)((char*)m_vars + 0x62c);
    if (a->data != 0) {
        SCR_go_Free(a->data);
    }
    a->data = 0;
    a->count = 0;
    a->cap = 0;
}

long RS2_QuestManager_libs::QuestManager_GetCurrentTier() {
    SCR2CPP_Context ctx(m_scr);
    return IV(long, 0x3c);
}

void RS2_QuestManager_libs::QuestManager_SetCurrentTier(long v) {
    SCR2CPP_Context ctx(m_scr);
    IV(long, 0x3c) = v;
}

void RS2_QuestManager_libs::QuestManager_UnlockTier(long t) {
    SCR2CPP_Context ctx(m_scr);
    if (IV(long, 0x3c) < t) {
        IV(long, 0x3c) = t - 1;
        IV(long, 0x5c) = 1;
    }
}

void RS2_QuestManager_libs::QuestManager_ValidNewUnlockTier() {
    SCR2CPP_Context ctx(m_scr);
    if (IV(long, 0x60) != 0) {
        IV(long, 0x3c) = IV(long, 0x3c) + 1;
        IV(long, 0x60) = 0;
    }
}

long RS2_QuestManager_libs::QuestManager_IsMissionBoardUse() {
    SCR2CPP_Context ctx(m_scr);
    return IV(long, 0x64c);
}

void RS2_QuestManager_libs::QuestManager_UseMissionBoard(long v) {
    SCR2CPP_Context ctx(m_scr);
    IV(long, 0x64c) = v;
}

long RS2_QuestManager_libs::QuestManager_IsNewTier() {
    SCR2CPP_Context ctx(m_scr);
    return IV(long, 0x60);
}

void RS2_QuestManager_libs::QuestManager_SetNewTier(long v) {
    SCR2CPP_Context ctx(m_scr);
    IV(long, 0x60) = v;
}

long RS2_QuestManager_libs::QuestManager_IsUnlockTier() {
    SCR2CPP_Context ctx(m_scr);
    return IV(long, 0x5c);
}

long RS2_QuestManager_libs::QuestManager_GetTierNbQuest(long t) {
    SCR2CPP_Context ctx(m_scr);
    if ((unsigned long)t <= 6) {
        return (*(long*)((char*)m_vars + t * 4 + 0x40));
    }
    return 0;
}

void RS2_QuestManager_libs::QuestManager_TierUpdate() {
    SCR2CPP_Context ctx(m_scr);
    if (IV(long, 0x5c) != 0) {
        IV(long, 0x60) = 1;
        IV(long, 0x5c) = 0;
    }
    for (long i = 0; i < 0x1e; i++) {
        if ((*(long*)((char*)m_vars + i * 4 + 0x6c)) != 0) {
            if (QuestManager_GetQuestState(i) == 3 || QuestManager_GetQuestState(i) == 2) {
                NATIVE(RS2_Quest_libs, (*(long*)((char*)m_vars + i * 4 + 0x6c)))->Quest_ChangeStateTo(4, 1);
            }
        }
    }
}
