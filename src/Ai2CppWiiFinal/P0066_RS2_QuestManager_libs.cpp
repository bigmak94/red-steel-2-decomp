#include "ai2cpp/interfaces.h"

// Quest object (RS2_Quest_libs methods live in another packet's file; declared only).
struct QM_tt_Text_ { long a; long b; };
struct TXT_tt_TextEval_ { long a; long b; };

class RS2_Objective_libs {
public:
    long RS2_Objective_GetSubObjectiveCount();
    long RS2_Objective_GetSubObjectiveMax();
};

class RS2_Quest_libs {
public:
    QM_tt_Text_ Quest_TxtName();
    QM_tt_Text_ Quest_TxtDesc();
    long Quest_TxgBriefing();
    long Quest_GetId();
    long Quest_GetType();
    long Quest_GetTier();
    long Quest_GetState();
    long Quest_GetStartParentIDAt(long);
    long Quest_GetRelatedSafeplace();
    long Quest_GetQuestMap();
    void Quest_ChangeStateTo(long, long);
    long Quest_GetMissionBoardSlot();
};

class RS2_SafePlaceMissionBoard_libs {
public:
    void SafePlaceMissionBoard_SetQuestOnSlot(long, long);
};
struct MDF;

long MTH_IntMax_C(long a, long b);
void TXT_GetByRank_C(long a, long b, TXT_tt_TextEval_* t);
unsigned short* TXT_cwstr_C(TXT_tt_TextEval_* t);
void SCR_string2unichar_C(long* d, char* s, long n);
void SCR_strformat_i_C(long* d, long* fmt, long n, long v);
char* SCR_unichar2string_C(long* s);
unsigned short* SCR_string2wstring_C(char* s);
long SCR_wstring2int_C(unsigned short* s);
void* SCR_go_GetNativeObject(SCR* scr);
void* SCR_go_GetUniverseInit();

class RS2_QuestManager_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_initVars;    // 0xC
    void* m_vars;        // 0x10: quest handles at +0x6C[30], tier offset +0x64, max tier +0x68
    RS2_QuestManager_libs(SCR* scr);
    virtual ~RS2_QuestManager_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    long QuestIDToObj(long id);
    void QuestManager_SetAllQuest(long state);
    void QuestManager_StartedAccessibleQuest();
    void QuestManager_SetQuestCompleted(long idx);
    void QuestManager_SetCurQuestsCompleted();
    long QuestManager_GetQuestType(long id);
    long QuestManager_GetTier(long id);
    long QuestManager_GetMaxTier();
    long QuestManager_GetTierOffset();
    long QuestManager_GetQuestMenuPlayerFromSlot(long slot);
    long QuestManager_GetQuestState(long id);
    long QuestManager_GetQuestStartParentIDAt(long id, long idx);
    long QuestManager_GetQuestRelatedSafeplace(long id);
    long QuestManager_GetQuestMap(long id);
    void QuestManager_Objectives_CompleteCurQuestAllObjectives(long id);
    long QuestManager_QuestIsGhost(long id);
    void QuestManager_ChangeQuestStateTo(long id, long a, long b);
    void QuestManager_MissionBoardInit(MDF* mdf);
    long QuestManager_Objectives_GetObjQuestRelative(long obj);
    long QuestManager_Objectives_GetObjState(long obj);
    long QuestManager_Objectives_IsOrphanCritic(long obj);
    SCR* QuestManager_Objectives_GetObj(long obj);
    long QuestManager_GetQuestUpdateCount(long id);
    long QuestManager_GetQuestUpdateMaxCount(long id);
    long QuestManager_IsQuestUpdateCount(long id);
    long QuestManager_GetQuestNameToInt(long unused, long idx);
    unsigned short* QuestManager_GetQuestNameToString(long unused, long idx);
    long QuestManager_GetCurrentObjective();
    QM_tt_Text_ QuestManager_TxtName(long id);
    QM_tt_Text_ QuestManager_TxtDesc(long id);
    long QuestManager_TxgBriefing(long id);
};

long RS2_QuestManager_libs::QuestIDToObj(long id) {
    SCR2CPP_Context ctx(m_scr);
    long off;
    long i = 0;
    off = 0;
    for (; i < 0x1E; i++, off += 4) {
        long q = *(long*)((char*)m_vars + off + 0x6C);
        if (q != 0) {
            if (((RS2_Quest_libs*)SCR_go_GetNativeObject((SCR*)q))->Quest_GetId() == id) {
                return *(long*)((char*)m_vars + off + 0x6C);
            }
        }
    }
    return 0;
}

void RS2_QuestManager_libs::QuestManager_SetAllQuest(long state) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 0x1E; i++) {
        long q = ((long*)((char*)m_vars + 0x6C))[i];
        if (q != 0) {
            if (QuestManager_GetQuestState(i) < state) {
                ((RS2_Quest_libs*)SCR_go_GetNativeObject((SCR*)((long*)((char*)m_vars + 0x6C))[i]))->Quest_ChangeStateTo(state, 0);
            }
        }
    }
}

void RS2_QuestManager_libs::QuestManager_StartedAccessibleQuest() {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 0x1E; i++) {
        long q = ((long*)((char*)m_vars + 0x6C))[i];
        if (q != 0) {
            if (QuestManager_GetQuestState(i) == 3 || QuestManager_GetQuestState(i) == 2) {
                ((RS2_Quest_libs*)SCR_go_GetNativeObject((SCR*)((long*)((char*)m_vars + 0x6C))[i]))->Quest_ChangeStateTo(4, 1);
            }
        }
    }
}

void RS2_QuestManager_libs::QuestManager_SetQuestCompleted(long idx) {
    SCR2CPP_Context ctx(m_scr);
    long q = ((long*)((char*)m_vars + 0x6C))[idx];
    if (q != 0) {
        ((RS2_Quest_libs*)SCR_go_GetNativeObject((SCR*)q))->Quest_ChangeStateTo(5, 0);
    }
}

long RS2_QuestManager_libs::QuestManager_GetQuestType(long id) {
    SCR2CPP_Context ctx(m_scr);
    long q = QuestIDToObj(id);
    if (q != 0) {
        return ((RS2_Quest_libs*)SCR_go_GetNativeObject((SCR*)q))->Quest_GetType();
    }
    return -1;
}

long RS2_QuestManager_libs::QuestManager_GetTier(long id) {
    SCR2CPP_Context ctx(m_scr);
    long q = QuestIDToObj(id);
    if (q != 0) {
        return ((RS2_Quest_libs*)SCR_go_GetNativeObject((SCR*)q))->Quest_GetTier();
    }
    return -1;
}

long RS2_QuestManager_libs::QuestManager_GetQuestState(long id) {
    SCR2CPP_Context ctx(m_scr);
    long q = QuestIDToObj(id);
    if (q != 0) {
        return ((RS2_Quest_libs*)SCR_go_GetNativeObject((SCR*)q))->Quest_GetState();
    }
    return -1;
}

long RS2_QuestManager_libs::QuestManager_GetQuestStartParentIDAt(long id, long idx) {
    SCR2CPP_Context ctx(m_scr);
    long q = QuestIDToObj(id);
    if (q != 0) {
        return ((RS2_Quest_libs*)SCR_go_GetNativeObject((SCR*)q))->Quest_GetStartParentIDAt(idx);
    }
    return -1;
}

long RS2_QuestManager_libs::QuestManager_GetQuestRelatedSafeplace(long id) {
    SCR2CPP_Context ctx(m_scr);
    long q = QuestIDToObj(id);
    if (q != 0) {
        return ((RS2_Quest_libs*)SCR_go_GetNativeObject((SCR*)q))->Quest_GetRelatedSafeplace();
    }
    return -1;
}

long RS2_QuestManager_libs::QuestManager_GetQuestMap(long id) {
    SCR2CPP_Context ctx(m_scr);
    long q = QuestIDToObj(id);
    if (q != 0) {
        return ((RS2_Quest_libs*)SCR_go_GetNativeObject((SCR*)q))->Quest_GetQuestMap();
    }
    return -1;
}

long RS2_QuestManager_libs::QuestManager_GetTierOffset() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_vars + 0x64);
}

long RS2_QuestManager_libs::QuestManager_GetMaxTier() {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 0x1E; i++) {
        long t = QuestManager_GetTier(i);
        *(long*)((char*)m_vars + 0x68) = MTH_IntMax_C(*(long*)((char*)m_vars + 0x68), t);
    }
    return *(long*)((char*)m_vars + 0x68);
}

void RS2_QuestManager_libs::QuestManager_SetCurQuestsCompleted() {
    SCR2CPP_Context ctx(m_scr);
    long off;
    long i = 0;
    off = 0;
    for (; i < 0x1E; i++, off += 4) {
        if (*(long*)((char*)m_vars + off + 0x6C) != 0) {
            if (QuestManager_GetQuestState(i) == 4) {
                QuestManager_Objectives_CompleteCurQuestAllObjectives(i);
                ((RS2_Quest_libs*)SCR_go_GetNativeObject((SCR*)*(long*)((char*)m_vars + off + 0x6C)))->Quest_ChangeStateTo(5, 1);
            }
        }
    }
}

long RS2_QuestManager_libs::QuestManager_QuestIsGhost(long id) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 5; i++) {
        long parent = QuestManager_GetQuestStartParentIDAt(id, i);
        if (parent != -1) {
            if (QuestManager_GetQuestState(parent) == 1) return 1;
        }
    }
    return 0;
}

void RS2_QuestManager_libs::QuestManager_ChangeQuestStateTo(long id, long a, long b) {
    SCR2CPP_Context ctx(m_scr);
    long q = QuestIDToObj(id);
    if (q != 0) {
        ((RS2_Quest_libs*)SCR_go_GetNativeObject((SCR*)q))->Quest_ChangeStateTo(a, b);
        *(long*)((char*)SCR_go_GetUniverseInit() + 0x13908) = 1;
    }
}

// NONMATCHING: 98.8% loop register allocation differs
void RS2_QuestManager_libs::QuestManager_MissionBoardInit(MDF* mdf) {
    SCR2CPP_Context ctx(m_scr);
    *(void**)((char*)m_vars + 0x63C) = mdf;
    long i = 0;
    long off = 0;
    for (; i < 0x1E; i++) {
        long q = *(long*)((char*)m_vars + off + 0x6C);
        if (q != 0) {
            long slot = ((RS2_Quest_libs*)SCR_go_GetNativeObject((SCR*)q))->Quest_GetMissionBoardSlot();
            if (slot != -1) {
                long id = ((RS2_Quest_libs*)SCR_go_GetNativeObject((SCR*)*(long*)((char*)m_vars + off + 0x6C)))->Quest_GetId();
                ((RS2_SafePlaceMissionBoard_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)m_vars + 0x63C)))->SafePlaceMissionBoard_SetQuestOnSlot(id, slot);
            }
        }
        off += 4;
    }
}

QM_tt_Text_ RS2_QuestManager_libs::QuestManager_TxtName(long id) {
    SCR2CPP_Context ctx(m_scr);
    QM_tt_Text_ r;
    long q = QuestIDToObj(id);
    if (q != 0) {
        r = ((RS2_Quest_libs*)SCR_go_GetNativeObject((SCR*)q))->Quest_TxtName();
    }
    return r;
}

QM_tt_Text_ RS2_QuestManager_libs::QuestManager_TxtDesc(long id) {
    SCR2CPP_Context ctx(m_scr);
    QM_tt_Text_ r;
    long q = QuestIDToObj(id);
    if (q != 0) {
        r = ((RS2_Quest_libs*)SCR_go_GetNativeObject((SCR*)q))->Quest_TxtDesc();
    }
    return r;
}

long RS2_QuestManager_libs::QuestManager_TxgBriefing(long id) {
    SCR2CPP_Context ctx(m_scr);
    long r;
    long q = QuestIDToObj(id);
    if (q != 0) {
        r = ((RS2_Quest_libs*)SCR_go_GetNativeObject((SCR*)q))->Quest_TxgBriefing();
    }
    return r;
}

// NONMATCHING: 98% objective register allocation differs
long RS2_QuestManager_libs::QuestManager_GetCurrentObjective() {
    SCR2CPP_Context ctx(m_scr);
    long r24 = -1;
    long r25 = -1;
    long i = 0;
    long off = 0;
    for (; i < *(long*)((char*)m_vars + 0x284); i++) {
        long rel = QuestManager_Objectives_GetObjQuestRelative(*(long*)((char*)m_vars + off + 0x1B8));
        long st = QuestManager_Objectives_GetObjState(*(long*)((char*)m_vars + off + 0x1B8));
        long orphan = QuestManager_Objectives_IsOrphanCritic(*(long*)((char*)m_vars + off + 0x1B8));
        if (rel >= 0) {
            long qs = QuestManager_GetQuestState(rel);
            if (QuestManager_GetQuestType(rel) == 1) {
                if (qs == 4) {
                    if (st == 3) r25 = *(long*)((char*)m_vars + off + 0x1B8);
                }
            }
        } else {
            if (st == 3) {
                if (orphan != 0) r24 = *(long*)((char*)m_vars + off + 0x1B8);
            }
        }
        off += 4;
    }
    if (r25 >= 0) return r25;
    if (r24 >= 0) return r24;
    return -1;
}

// NONMATCHING: 98.9% counter/offset register allocation differs
long RS2_QuestManager_libs::QuestManager_IsQuestUpdateCount(long id) {
    SCR2CPP_Context ctx(m_scr);
    long max = 0;
    long i = 0;
    long off = 0;
    for (; i < *(long*)((char*)m_vars + 0x284); i++) {
        long rel = QuestManager_Objectives_GetObjQuestRelative(*(long*)((char*)m_vars + off + 0x1B8));
        long st = QuestManager_Objectives_GetObjState(*(long*)((char*)m_vars + off + 0x1B8));
        if (rel == id) {
            if ((unsigned long)(st - 2) <= 1) {
                max = ((RS2_Objective_libs*)SCR_go_GetNativeObject((SCR*)QuestManager_Objectives_GetObj(*(long*)((char*)m_vars + off + 0x1B8))))->RS2_Objective_GetSubObjectiveMax();
            }
        }
        off += 4;
    }
    if (max > 0) return 1;
    return 0;
}

// NONMATCHING: 98% counter/offset register allocation; format buffer layout
static char lbl_1_rodata_16DC[] = "%d";
static char lbl_1_rodata_16E0[] = " ";

// NONMATCHING: 98.6% counter/offset register allocation; format buffer layout
long RS2_QuestManager_libs::QuestManager_GetQuestUpdateMaxCount(long id) {
    SCR2CPP_Context ctx(m_scr);
    long max = 0;
    long i = 0;
    long off = 0;
    for (; i < *(long*)((char*)m_vars + 0x284); i++) {
        long rel = QuestManager_Objectives_GetObjQuestRelative(*(long*)((char*)m_vars + off + 0x1B8));
        long st = QuestManager_Objectives_GetObjState(*(long*)((char*)m_vars + off + 0x1B8));
        if (rel == id) {
            if ((unsigned long)(st - 2) <= 1) {
                max = ((RS2_Objective_libs*)SCR_go_GetNativeObject((SCR*)QuestManager_Objectives_GetObj(*(long*)((char*)m_vars + off + 0x1B8))))->RS2_Objective_GetSubObjectiveMax();
            }
        }
        off += 4;
    }
    if (max > 0) {
        long buf18[10];
        long buf40[13];
        SCR_string2unichar_C(buf18, lbl_1_rodata_16DC, 10);
        SCR_strformat_i_C(buf40, buf18, 10, max);
        return SCR_wstring2int_C(SCR_string2wstring_C(SCR_unichar2string_C(buf40)));
    }
    return SCR_wstring2int_C(SCR_string2wstring_C(lbl_1_rodata_16E0));
}

// NONMATCHING: 98.8% counter/offset register allocation
long RS2_QuestManager_libs::QuestManager_GetQuestUpdateCount(long id) {
    SCR2CPP_Context ctx(m_scr);
    long cnt = 0;
    long max = 0;
    long i = 0;
    long off = 0;
    for (; i < *(long*)((char*)m_vars + 0x284); i++) {
        long rel = QuestManager_Objectives_GetObjQuestRelative(*(long*)((char*)m_vars + off + 0x1B8));
        long st = QuestManager_Objectives_GetObjState(*(long*)((char*)m_vars + off + 0x1B8));
        if (rel == id) {
            if ((unsigned long)(st - 2) <= 1) {
                cnt = ((RS2_Objective_libs*)SCR_go_GetNativeObject((SCR*)QuestManager_Objectives_GetObj(*(long*)((char*)m_vars + off + 0x1B8))))->RS2_Objective_GetSubObjectiveCount();
                max = ((RS2_Objective_libs*)SCR_go_GetNativeObject((SCR*)QuestManager_Objectives_GetObj(*(long*)((char*)m_vars + off + 0x1B8))))->RS2_Objective_GetSubObjectiveMax();
            }
        }
        off += 4;
    }
    if (max > 0) {
        long buf18[10];
        long buf40[13];
        SCR_string2unichar_C(buf18, lbl_1_rodata_16DC, 10);
        SCR_strformat_i_C(buf40, buf18, 10, cnt);
        return SCR_wstring2int_C(SCR_string2wstring_C(SCR_unichar2string_C(buf40)));
    }
    return SCR_wstring2int_C(SCR_string2wstring_C(lbl_1_rodata_16E0));
}

static unsigned short lbl_1_rodata_16D8[] = { 0x0020, 0x0000 };

long RS2_QuestManager_libs::QuestManager_GetQuestNameToInt(long, long idx) {
    SCR2CPP_Context ctx(m_scr);
    if (idx >= 0) {
        TXT_tt_TextEval_ t3;
        TXT_tt_TextEval_ t2;
        TXT_tt_TextEval_ t1;
        TXT_GetByRank_C(*(long*)((char*)m_vars + 0x650), idx, &t1);
        t2 = t1;
        t3 = t1;
        t1 = t3;
        return SCR_wstring2int_C(TXT_cwstr_C(&t3));
    }
    return SCR_wstring2int_C(lbl_1_rodata_16D8);
}

unsigned short* RS2_QuestManager_libs::QuestManager_GetQuestNameToString(long, long idx) {
    SCR2CPP_Context ctx(m_scr);
    TXT_tt_TextEval_ t3;
    TXT_tt_TextEval_ t2;
    TXT_tt_TextEval_ t1;
    TXT_GetByRank_C(*(long*)((char*)m_vars + 0x650), idx, &t1);
    t2 = t1;
    t3 = t1;
    t1 = t3;
    return TXT_cwstr_C(&t3);
}

// NONMATCHING: 99% register allocation in the loop (counter/offset/value)
long RS2_QuestManager_libs::QuestManager_GetQuestMenuPlayerFromSlot(long slot) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_vars + 0x68) > 0) {
        *(long*)((char*)m_vars + 0x64) = MTH_IntMax_C(4 - *(long*)((char*)m_vars + 0x68), 0);
    } else {
        *(long*)((char*)m_vars + 0x64) = 0;
    }
    for (long r29 = 0; r29 < 0x1E; r29++) {
        long off = *(long*)((char*)m_vars + 0x64);
        long v = (QuestManager_GetQuestType(r29) - 1) * 6;
        if (QuestManager_GetTier(r29) + off + v == slot) {
            if (off > 0) {
                if (QuestManager_GetTier(r29) == 0) return -1;
            }
            if (QuestManager_GetTier(r29) >= 0) return r29;
            return -1;
        }
    }
    return -1;
}
