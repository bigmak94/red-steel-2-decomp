#include "ai2cpp/interfaces.h"

// Geea_Manager_libs (P0178). Generated skeleton from tools/classgen.py, members filled in from the asm.


void DBG_Assert_C(long cond, char* msg);
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
void* SCR_go_GetNativeObject(SCR* s);
float MTH_FloatRand_C(float lo, float hi);
long MTH_IntRand_C(long lo, long hi);
float TIME_GetDT_C();

// Fight ticket record (sTickets): see P0178_sTickets.cpp for the layout comments.
class sTickets {
public:
    long f00;
    long f04;
    long f08;
    long f0C;
    float f10;
    long f14;
    long f18;
    long objs[32];
    long f9C;
    float fA0;
    long fA4;
    long fA8;
    long fAC;
    float fB0;
    float fB4;
    float fB8;
    sTickets& operator=(const sTickets& o);
};

// m_initVars layout
struct GeeaInit {
    char p0[0x10];
    long f10;
    char p14[0xBC - 0x14];
    long cntBC;
    char pC0[0xC8 - 0xC0];
    long spawners[(0x8D4 - 0xC8) / 4];
    long tailNS;        // 0x8D4
    long headNS;        // 0x8D8
    long objNS[64];     // 0x8DC
    long delayedNS;     // 0x9DC
    char p9E0[4];
    long firstLongNS;   // 0x9E4
    long detRestartNS;  // 0x9E8
    long shootDoneNS;   // 0x9EC
    float randomWaitNS; // 0x9F0
    float detRandNS;    // 0x9F4
    char p9F8[4];
    long flag;          // 0x9FC
    long nbFights;      // 0xA00
    long curFight;      // 0xA04
    sTickets fights[4]; // 0xA08
    long state;         // 0xCF8
};

// m_vars layout
struct GeeaVars {
    long nbNS;      // 0x0
    float timerNS;  // 0x4
};

// Native object used by the Geea_Mover side (only the calls matter).
class GEEA_Mover_libs {
public:
    long GEEA_Mover_GetType();
    float GEEA_Mover_Function_Get_DetectionRestartWait();
    float GEEA_Mover_Function_Get_DetectionRestartRandomWait();
    float GEEA_Mover_Function_Get_RandomWait();
    long GEEA_Mover_Function_Get_ShootDoneOrCancelRestartTimer();
    long GEEA_Mover_Function_Get_bDetectionRestartWait();
    long GEEA_Mover_Function_Get_FirstIsLong();
    float GEEA_Mover_Function_Get_TimeToWaitBeetwenShoot();
    long GEEA_Mover_Function_Get_NbTicket();
    long GEEA_Mover_Function_Get_Priority();
    void GEEA_Mover_AttackAllowed();
    object GEEA_Mover_GetSpawner();
};

class Geea_Spawner_libs {
public:
    void Geea_Spawner_PlayerHasBeenSeen();
};

// Generic object whose virtual slot 6 is called on a native object.
class GeeaVCall : public virtual SCR2CPP_Root {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual long v6();
};

struct ObjFromHandle : object {
    ObjFromHandle(long h) { m_handle = (void*)h; }
};

#define IV ((GeeaInit*)m_initVars)
#define MV ((GeeaVars*)m_vars)

class Geea_Manager_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    char m_pad14[0x18];   // unknown members up to 0x2C
    Geea_Manager_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~Geea_Manager_libs();

    long GeeaManager_IsDroneFightingInProgress();
    long GeeaManager_EnemyManagerAuthorization();
    long GeeaManager_IsDroneFightingAuthorized();
    long GeeaManager_IsDroneCurrentFighter();
    long GeeaManager_EnemyManagerAskStopAttack();
    long Geea_Manager_Function_TNFS_CheckLoop(long v);
    long Geea_Manager_Function_TNFS_CheckLoopDown(long v);
    long Geea_Manager_Function_TNFS_SimultaneousFight();
    void Geea_Manager_Function_TNFS_CleanUpFight();
    long Geea_Manager_Function_TNFS_SetTemplateInfos(long type, long priority, long nbTicket, float timeToWait, long firstIsLong, long bDetect, long shootDone, float randomWait, float drRandWait, float drWait);
    long Geea_Manager_Function_TNFS_GetFight(object o);
    float Geea_Manager_TNFS_Get_TimeToWaitBeetwenShoot(long idx);
    long Geea_Manager_TNFS_Get_TailWantedToShoot(long idx);
    long Geea_Manager_TNFS_Get_HeadWantedToShoot(long idx);
    long Geea_Manager_TNFS_Get_DelayedShoot(long idx);
    float Geea_Manager_TNFS_Get_TimerToWaitShoot(long idx);
    long Geea_Manager_TNFS_Get_FirstIsLong(long idx);
    long Geea_Manager_TNFS_Get_DetectionRestartWait(long idx);
    long Geea_Manager_TNFS_Get_ShootDoneOrCancelRestartTimer(long idx);
    float Geea_Manager_TNFS_Get_RandomWait(long idx);
    float Geea_Manager_TNFS_Get_DetectionRestartRandomWait(long idx);
    object Geea_Manager_TNFS_Get_ObjectWantedToShoot(long idx, long j);
    void Geea_Manager_TNFS_Set_ObjectWantedToShoot(long idx, long j, object o);
    void Geea_Manager_TNFS_Set_TailWantedToShoot(long idx, long v);
    void Geea_Manager_TNFS_Set_HeadWantedToShoot(long idx, long v);
    void Geea_Manager_TNFS_Set_DelayedShoot(long idx, long v);
    void Geea_Manager_TNFS_DEC_DelayedShoot(long idx);
    void Geea_Manager_TNFS_INC_DelayedShoot(long idx);
    void Geea_Manager_TNFS_Set_TimerToWaitShoot(long idx, float v);
    void Geea_Manager_TNFS_REM_TimerToWaitShoot(long idx, float v);
    void Geea_Manager_TNFS_ADD_TimerToWaitShoot(long idx, float v);
    long Geea_Manager_TNFS_CurrentFightCanDistribTicket();
    void Geea_Manager_TNFS_CheckChangeCurrentFight();
    long Geea_Manager_TNFS_Get_NbTicket(long idx);
    long Geea_Manager_TNFS_Get_NbInitialTicket(long idx);
    void Geea_Manager_TNFS_CheckTicketRefill();
    void Geea_Manager_TNFS_INC_NbTicket(long idx);
    void Geea_Manager_TNFS_Set_NbTicket(long idx, long v);
    void Geea_Manager_TNFS_DEC_NbTicket(long idx);
    void Geea_Manager_Function_TNFS_SetTimeToWaitBtShoot(float v);
    void Geea_Manager_Function_TNFS_SetNbTicket(long v);
    long Geea_Manager_TNFS_Get_SyncWithNPC();
    void Geea_Manager_Function_TNFS_CallBackObject(object o);
    long Geea_Manager_Function_TNFS_NbWantedToShoot(long idx);
    void Geea_Manager_Function_TNFS_AllowToShoot(long idx);
    void Geea_Manager_Function_TNFS_Delayed_AllowToShoot();
    long Geea_Manager_Function_TNFS_WantToShoot(object o);
    void Geea_Manager_Function_TNFS_ShootIsDone(object o);
    long Geea_Manager_Function_TNFS_CancelShoot(object o);
    void GeeaManager_PreventAllSpawner();
    void GeeaManager_PlayerIsDetected();
    static void Geea_Manager_Functions_TicketNoFrameSync_StaticInit();
};

// ---------------------------------------------------------------------------

long Geea_Manager_libs::GeeaManager_IsDroneCurrentFighter() {
    SCR2CPP_Context ctx(m_scr);
    if (GeeaManager_IsDroneFightingInProgress() == 0) return 0;
    long r = 0;
    if (IV->state == 4) {
        if (IV->fights[IV->curFight].f9C == 0) r = 1;
    }
    return r == 0;
}

long Geea_Manager_libs::GeeaManager_EnemyManagerAskStopAttack() {
    SCR2CPP_Context ctx(m_scr);
    long rv = (GeeaManager_EnemyManagerAuthorization() == 0);
    return rv;
}

long Geea_Manager_libs::Geea_Manager_Function_TNFS_CheckLoop(long v) {
    SCR2CPP_Context ctx(m_scr);
    long m = 0x40;
    if (IV->flag != 0) m = 0x20;
    if (v >= m) v -= m;
    return v;
}

long Geea_Manager_libs::Geea_Manager_Function_TNFS_CheckLoopDown(long v) {
    SCR2CPP_Context ctx(m_scr);
    long m = 0x40;
    if (IV->flag != 0) m = 0x20;
    if (v < 0) v += m;
    return v;
}

long Geea_Manager_libs::Geea_Manager_Function_TNFS_SimultaneousFight() {
    SCR2CPP_Context ctx(m_scr);
    long n = IV->nbFights;
    if (n > 0) {
        long c = 1;
        long id = IV->fights[0].f04;
        for (long i = 1; i < n; i++) {
            if (IV->fights[i].f04 == id) c++;
        }
        return c;
    }
    return 0;
}

// NONMATCHING: 98.8% register order of the two loop counters differs
void Geea_Manager_libs::Geea_Manager_Function_TNFS_CleanUpFight() {
    SCR2CPP_Context ctx(m_scr);
    long removed = 0;
    for (long i = 0; i < IV->nbFights; i++) {
        if (IV->fights[i].f14 == IV->fights[i].f18) {
            if (IV->fights[i].f08 == IV->fights[i].f0C) {
                removed++;
                if (i < IV->curFight) IV->curFight--;
                continue;
            }
        }
        if (removed > 0) IV->fights[i - removed] = IV->fights[i];
    }
    IV->nbFights = IV->nbFights - removed;
}

// NONMATCHING: 99.4% local/temporary register allocation differs slightly
long Geea_Manager_libs::Geea_Manager_Function_TNFS_SetTemplateInfos(long type, long priority, long nbTicket, float timeToWait, long firstIsLong, long bDetect, long shootDone, float randomWait, float drRandWait, float drWait) {
    SCR2CPP_Context ctx(m_scr);
    if (IV->flag == 0) return 0;
    for (long i = 0; i < IV->nbFights; i++) {
        if (type == IV->fights[i].f00) return i;
    }
    Geea_Manager_Function_TNFS_CleanUpFight();
    DBG_Assert_C(IV->nbFights < 4, "il n'y a pas assez de slot de combat dans le drone manager");
    sTickets nt;
    long* z = nt.objs;
    long* zend = nt.objs + 32;
    do {
        *z = 0;
        z++;
    } while (z < zend);
    nt.f00 = type;
    nt.f04 = priority;
    nt.f08 = nbTicket;
    nt.f0C = nbTicket;
    nt.f10 = timeToWait;
    nt.fA4 = firstIsLong;
    nt.fA8 = bDetect;
    nt.fAC = shootDone;
    nt.fB0 = randomWait;
    nt.fB4 = drRandWait;
    nt.fB8 = drWait;
    nt.f14 = 0;
    nt.f18 = 0;
    nt.f9C = 0;
    nt.fA0 = 0.0f;
    long idx = IV->nbFights;
    for (long k = 0; k < IV->nbFights; k++) {
        if (IV->fights[k].f04 < priority) {
            idx = k;
            break;
        }
    }
    if (idx < IV->nbFights) {
        if (IV->curFight >= idx) IV->curFight = IV->curFight + 1;
        for (long n = IV->nbFights; n > idx; n--) {
            IV->fights[n] = IV->fights[n - 1];
        }
    }
    IV->fights[idx] = nt;
    IV->nbFights = IV->nbFights + 1;
    return idx;
}

// NONMATCHING: 98.4% register allocation of the native-object calls differs
long Geea_Manager_libs::Geea_Manager_Function_TNFS_GetFight(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (IV->flag == 0) return 0;
    OBJ* x = (OBJ*)OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0);
    long ty = ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)x))->GEEA_Mover_GetType();
    long i;
    for (i = 0; i < IV->nbFights; i++) {
        if (ty == IV->fights[i].f00) return i;
    }
    float drw = ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)x))->GEEA_Mover_Function_Get_DetectionRestartWait();
    float drr = ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)x))->GEEA_Mover_Function_Get_DetectionRestartRandomWait();
    float rw = ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)x))->GEEA_Mover_Function_Get_RandomWait();
    long sd = ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)x))->GEEA_Mover_Function_Get_ShootDoneOrCancelRestartTimer();
    long bd = ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)x))->GEEA_Mover_Function_Get_bDetectionRestartWait();
    long fl = ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)x))->GEEA_Mover_Function_Get_FirstIsLong();
    float ttw = ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)x))->GEEA_Mover_Function_Get_TimeToWaitBeetwenShoot();
    long nbt = ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)x))->GEEA_Mover_Function_Get_NbTicket();
    long pr = ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)x))->GEEA_Mover_Function_Get_Priority();
    return Geea_Manager_Function_TNFS_SetTemplateInfos(ty, pr, nbt, ttw, fl, bd, sd, rw, drr, drw);
}

float Geea_Manager_libs::Geea_Manager_TNFS_Get_TimeToWaitBeetwenShoot(long idx) {
    SCR2CPP_Context ctx(m_scr);
    if (IV->flag != 0) {
        if (IV->nbFights > 0) { float rv = IV->fights[idx].f10; return rv; }
        return 0.0f;
    }
    { float rv = MV->timerNS; return rv; }
}

long Geea_Manager_libs::Geea_Manager_TNFS_Get_TailWantedToShoot(long idx) {
    SCR2CPP_Context ctx(m_scr);
    if (IV->flag != 0) {
        if (IV->nbFights > 0) { long rv = IV->fights[idx].f14; return rv; }
        return 0;
    }
    { long rv = IV->tailNS; return rv; }
}

long Geea_Manager_libs::Geea_Manager_TNFS_Get_HeadWantedToShoot(long idx) {
    SCR2CPP_Context ctx(m_scr);
    if (IV->flag != 0) {
        if (IV->nbFights > 0) { long rv = IV->fights[idx].f18; return rv; }
        return 0;
    }
    { long rv = IV->headNS; return rv; }
}

long Geea_Manager_libs::Geea_Manager_TNFS_Get_DelayedShoot(long idx) {
    SCR2CPP_Context ctx(m_scr);
    if (IV->flag != 0) {
        if (IV->nbFights > 0) { long rv = IV->fights[idx].f9C; return rv; }
        return 0;
    }
    { long rv = IV->delayedNS; return rv; }
}

float Geea_Manager_libs::Geea_Manager_TNFS_Get_TimerToWaitShoot(long idx) {
    SCR2CPP_Context ctx(m_scr);
    if (IV->flag != 0) {
        if (IV->nbFights > 0) { float rv = IV->fights[idx].f10; return rv; }
        return 0.0f;
    }
    { float rv = MV->timerNS; return rv; }
}

long Geea_Manager_libs::Geea_Manager_TNFS_Get_FirstIsLong(long idx) {
    SCR2CPP_Context ctx(m_scr);
    if (IV->flag != 0) {
        if (IV->nbFights > 0) { long rv = IV->fights[idx].fA4; return rv; }
        return 1;
    }
    { long rv = IV->firstLongNS; return rv; }
}

long Geea_Manager_libs::Geea_Manager_TNFS_Get_DetectionRestartWait(long idx) {
    SCR2CPP_Context ctx(m_scr);
    if (IV->flag != 0) {
        if (IV->nbFights > 0) { long rv = IV->fights[idx].fA8; return rv; }
        return 1;
    }
    { long rv = IV->detRestartNS; return rv; }
}

long Geea_Manager_libs::Geea_Manager_TNFS_Get_ShootDoneOrCancelRestartTimer(long idx) {
    SCR2CPP_Context ctx(m_scr);
    if (IV->flag != 0) {
        if (IV->nbFights > 0) { long rv = IV->fights[idx].fAC; return rv; }
        return 1;
    }
    { long rv = IV->shootDoneNS; return rv; }
}

float Geea_Manager_libs::Geea_Manager_TNFS_Get_RandomWait(long idx) {
    SCR2CPP_Context ctx(m_scr);
    if (IV->flag != 0) {
        if (IV->nbFights > 0) { float rv = IV->fights[idx].fB0; return rv; }
        return 0.0f;
    }
    { float rv = IV->randomWaitNS; return rv; }
}

float Geea_Manager_libs::Geea_Manager_TNFS_Get_DetectionRestartRandomWait(long idx) {
    SCR2CPP_Context ctx(m_scr);
    if (IV->flag != 0) {
        if (IV->nbFights > 0) { float rv = IV->fights[idx].fB4; return rv; }
        return 0.0f;
    }
    { float rv = IV->detRandNS; return rv; }
}

object Geea_Manager_libs::Geea_Manager_TNFS_Get_ObjectWantedToShoot(long idx, long j) {
    SCR2CPP_Context ctx(m_scr);
    if (IV->flag != 0) {
        if (IV->nbFights > 0) return *(object*)&IV->fights[idx].objs[j];
        return object();
    }
    return *(object*)&IV->objNS[j];
}

// NONMATCHING: 99.5% one scheduling difference in the flagged branch
void Geea_Manager_libs::Geea_Manager_TNFS_Set_ObjectWantedToShoot(long idx, long j, object o) {
    SCR2CPP_Context ctx(m_scr);
    if (IV->flag != 0) {
        if (IV->nbFights > 0) IV->fights[idx].objs[j] = (long)o.m_handle;
    } else {
        IV->objNS[j] = (long)o.m_handle;
    }
}

void Geea_Manager_libs::Geea_Manager_TNFS_Set_TailWantedToShoot(long idx, long v) {
    SCR2CPP_Context ctx(m_scr);
    if (IV->flag != 0) {
        if (IV->nbFights > 0) IV->fights[idx].f14 = v;
    } else {
        IV->tailNS = v;
    }
}

void Geea_Manager_libs::Geea_Manager_TNFS_Set_HeadWantedToShoot(long idx, long v) {
    SCR2CPP_Context ctx(m_scr);
    if (IV->flag != 0) {
        if (IV->nbFights > 0) IV->fights[idx].f18 = v;
    } else {
        IV->headNS = v;
    }
}

void Geea_Manager_libs::Geea_Manager_TNFS_Set_DelayedShoot(long idx, long v) {
    SCR2CPP_Context ctx(m_scr);
    if (IV->flag != 0) {
        if (IV->nbFights > 0) IV->fights[idx].f9C = v;
    } else {
        IV->delayedNS = v;
    }
}

void Geea_Manager_libs::Geea_Manager_TNFS_DEC_DelayedShoot(long idx) {
    SCR2CPP_Context ctx(m_scr);
    if (IV->flag != 0) {
        IV->fights[idx].f9C = IV->fights[idx].f9C - 1;
    } else {
        IV->delayedNS = IV->delayedNS - 1;
    }
}

void Geea_Manager_libs::Geea_Manager_TNFS_INC_DelayedShoot(long idx) {
    SCR2CPP_Context ctx(m_scr);
    if (IV->flag != 0) {
        if (IV->nbFights > 0) IV->fights[idx].f9C = IV->fights[idx].f9C + 1;
    } else {
        IV->delayedNS = IV->delayedNS + 1;
    }
}

void Geea_Manager_libs::Geea_Manager_TNFS_Set_TimerToWaitShoot(long idx, float v) {
    SCR2CPP_Context ctx(m_scr);
    if (IV->flag != 0) {
        if (IV->nbFights > 0) IV->fights[idx].f10 = v;
    } else {
        MV->timerNS = v;
    }
}

void Geea_Manager_libs::Geea_Manager_TNFS_REM_TimerToWaitShoot(long idx, float v) {
    SCR2CPP_Context ctx(m_scr);
    if (IV->flag != 0) {
        if (IV->nbFights > 0) IV->fights[idx].f10 = IV->fights[idx].f10 - v;
    } else {
        MV->timerNS = MV->timerNS - v;
    }
}

// NONMATCHING: 99.8% one float operand order difference
void Geea_Manager_libs::Geea_Manager_TNFS_ADD_TimerToWaitShoot(long idx, float v) {
    SCR2CPP_Context ctx(m_scr);
    if (IV->flag != 0) {
        if (IV->nbFights > 0) IV->fights[idx].f10 = IV->fights[idx].f10 + v;
    } else {
        MV->timerNS = MV->timerNS + v;
    }
}

long Geea_Manager_libs::Geea_Manager_TNFS_CurrentFightCanDistribTicket() {
    SCR2CPP_Context ctx(m_scr);
    if (GeeaManager_EnemyManagerAskStopAttack() != 0) return 0;
    long r = 0;
    if (Geea_Manager_Function_TNFS_SimultaneousFight() == 1 || IV->state < 2) r = 1;
    return r;
}

void Geea_Manager_libs::Geea_Manager_TNFS_CheckChangeCurrentFight() {
    SCR2CPP_Context ctx(m_scr);
    if (IV->state == 4) {
        if (IV->fights[IV->curFight].f9C == 0) {
            Geea_Manager_Function_TNFS_CleanUpFight();
            long n = Geea_Manager_Function_TNFS_SimultaneousFight();
            if (n >= 1) {
                IV->curFight = MTH_IntRand_C(0, n);
                IV->state = 0;
            } else {
                IV->curFight = 0;
            }
        }
    }
}

long Geea_Manager_libs::Geea_Manager_TNFS_Get_NbTicket(long idx) {
    SCR2CPP_Context ctx(m_scr);
    if (IV->flag != 0) {
        if (Geea_Manager_TNFS_CurrentFightCanDistribTicket()) {
            long rv = IV->fights[idx].f08;
            return rv;
        }
        return 0;
    }
    long rv2 = MV->nbNS;
    return rv2;
}

long Geea_Manager_libs::Geea_Manager_TNFS_Get_NbInitialTicket(long idx) {
    SCR2CPP_Context ctx(m_scr);
    if (IV->flag != 0) {
        if (Geea_Manager_TNFS_CurrentFightCanDistribTicket()) {
            long rv = IV->fights[idx].f0C;
            return rv;
        }
        return 0;
    }
    return 0;
}

// NONMATCHING: 98.8% state update branch layout differs
void Geea_Manager_libs::Geea_Manager_TNFS_CheckTicketRefill() {
    SCR2CPP_Context ctx(m_scr);
    long c = IV->curFight;
    if (IV->fights[c].f08 == IV->fights[c].f0C) {
        IV->state = 4;
    } else if (IV->state == 1 && IV->fights[c].f08 == 1) {
        IV->state = 3;
    } else if (IV->state == 1) {
        IV->state = 2;
    }
    Geea_Manager_TNFS_CheckChangeCurrentFight();
}

// NONMATCHING: 99.0% assert argument expression form differs (carry chain)
void Geea_Manager_libs::Geea_Manager_TNFS_INC_NbTicket(long idx) {
    SCR2CPP_Context ctx(m_scr);
    if (IV->flag != 0) {
        IV->fights[idx].f08 = IV->fights[idx].f08 + 1;
        DBG_Assert_C(IV->fights[idx].f0C >= IV->fights[idx].f08, "drone ticket : erreur - cr\351ation de ticket");
        if (IV->curFight == idx) Geea_Manager_TNFS_CheckTicketRefill();
    } else {
        MV->nbNS = MV->nbNS + 1;
    }
}

// NONMATCHING: 99.6% one register/branch difference
void Geea_Manager_libs::Geea_Manager_TNFS_Set_NbTicket(long idx, long v) {
    SCR2CPP_Context ctx(m_scr);
    if (IV->flag != 0) {
        DBG_Assert_C(v >= 0, "[gestion de ticket des drones] set du nombre de ticket \340 un nombre n\351gatif");
        if (v > IV->fights[idx].f08) {
            IV->fights[idx].f08 = v;
            if (IV->curFight == idx) Geea_Manager_TNFS_CheckTicketRefill();
        } else if (v < IV->fights[idx].f08) {
            IV->fights[idx].f08 = v;
            if (IV->state == 0) IV->state = 1;
        }
    } else {
        MV->nbNS = v;
    }
}

void Geea_Manager_libs::Geea_Manager_TNFS_DEC_NbTicket(long idx) {
    SCR2CPP_Context ctx(m_scr);
    if (IV->flag != 0) {
        DBG_Assert_C(IV->fights[idx].f08 > 0, "[gestion de ticket des drones] set du nombre de ticket \340 un nombre n\351gatif");
        if (IV->state == 0) IV->state = 1;
        IV->fights[idx].f08 = IV->fights[idx].f08 - 1;
    } else {
        MV->nbNS = MV->nbNS - 1;
    }
}

void Geea_Manager_libs::Geea_Manager_Function_TNFS_SetTimeToWaitBtShoot(float v) {
    SCR2CPP_Context ctx(m_scr);
    MV->timerNS = v;
}

void Geea_Manager_libs::Geea_Manager_Function_TNFS_SetNbTicket(long v) {
    SCR2CPP_Context ctx(m_scr);
    MV->nbNS = v;
}

long Geea_Manager_libs::Geea_Manager_TNFS_Get_SyncWithNPC() {
    SCR2CPP_Context ctx(m_scr);
    if (IV->flag != 0) {
        long rv = GeeaManager_IsDroneFightingAuthorized();
        return rv;
    }
    return 1;
}

void Geea_Manager_libs::Geea_Manager_Function_TNFS_CallBackObject(object o) {
    SCR2CPP_Context ctx(m_scr);
    OBJ* x = (OBJ*)OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0);
    ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)x))->GEEA_Mover_AttackAllowed();
}

// NONMATCHING: 99.7% one instruction difference
long Geea_Manager_libs::Geea_Manager_Function_TNFS_NbWantedToShoot(long idx) {
    SCR2CPP_Context ctx(m_scr);
    long m = 0x40;
    if (IV->flag != 0) m = 0x20;
    long d = Geea_Manager_TNFS_Get_TailWantedToShoot(idx) - Geea_Manager_TNFS_Get_HeadWantedToShoot(idx);
    if (d < 0) {
        long rv = d + m;
        return rv;
    }
    long rv2 = d;
    return rv2;
}

void Geea_Manager_libs::Geea_Manager_Function_TNFS_AllowToShoot(long idx) {
    SCR2CPP_Context ctx(m_scr);
    Geea_Manager_TNFS_DEC_NbTicket(idx);
    if (IV->curFight == idx) {
        if (Geea_Manager_TNFS_Get_TimeToWaitBeetwenShoot(idx) <= 0.0f) {
            if (Geea_Manager_TNFS_Get_SyncWithNPC()) {
                long h = Geea_Manager_TNFS_Get_HeadWantedToShoot(IV->curFight);
                Geea_Manager_Function_TNFS_CallBackObject(Geea_Manager_TNFS_Get_ObjectWantedToShoot(IV->curFight, h));
                Geea_Manager_TNFS_Set_HeadWantedToShoot(IV->curFight, Geea_Manager_Function_TNFS_CheckLoop(Geea_Manager_TNFS_Get_HeadWantedToShoot(IV->curFight) + 1));
                goto END;
            }
        }
    }
    if (Geea_Manager_TNFS_Get_FirstIsLong(idx) != 0) {
        if (Geea_Manager_TNFS_Get_DelayedShoot(idx) == 0) {
            float rnd = MTH_FloatRand_C(0.0f, Geea_Manager_TNFS_Get_RandomWait(idx));
            Geea_Manager_TNFS_Set_TimerToWaitShoot(idx, -rnd);
        }
    }
    Geea_Manager_TNFS_INC_DelayedShoot(idx);
END:
    ;
}

// NONMATCHING: 99.8% one float operand order difference
void Geea_Manager_libs::Geea_Manager_Function_TNFS_Delayed_AllowToShoot() {
    SCR2CPP_Context ctx(m_scr);
    if (Geea_Manager_TNFS_Get_DelayedShoot(IV->curFight) > 0) {
        float ttw = Geea_Manager_TNFS_Get_TimeToWaitBeetwenShoot(IV->curFight);
        if (Geea_Manager_TNFS_Get_TimerToWaitShoot(IV->curFight) >= ttw) {
            if (Geea_Manager_TNFS_Get_SyncWithNPC()) {
                long h = Geea_Manager_TNFS_Get_HeadWantedToShoot(IV->curFight);
                Geea_Manager_Function_TNFS_CallBackObject(Geea_Manager_TNFS_Get_ObjectWantedToShoot(IV->curFight, h));
                Geea_Manager_TNFS_Set_HeadWantedToShoot(IV->curFight, Geea_Manager_Function_TNFS_CheckLoop(Geea_Manager_TNFS_Get_HeadWantedToShoot(IV->curFight) + 1));
                Geea_Manager_TNFS_DEC_DelayedShoot(IV->curFight);
                float rnd = MTH_FloatRand_C(0.0f, Geea_Manager_TNFS_Get_RandomWait(IV->curFight));
                Geea_Manager_TNFS_REM_TimerToWaitShoot(IV->curFight, rnd + Geea_Manager_TNFS_Get_TimeToWaitBeetwenShoot(IV->curFight));
            }
        }
    } else {
        if (Geea_Manager_Function_TNFS_NbWantedToShoot(IV->curFight) > 0) {
            if (Geea_Manager_TNFS_Get_NbTicket(IV->curFight) > 0) {
                Geea_Manager_Function_TNFS_AllowToShoot(IV->curFight);
            }
        }
    }
    Geea_Manager_TNFS_ADD_TimerToWaitShoot(IV->curFight, TIME_GetDT_C());
    float t = Geea_Manager_TNFS_Get_TimeToWaitBeetwenShoot(IV->curFight);
    if (Geea_Manager_TNFS_Get_TimerToWaitShoot(IV->curFight) >= t) {
        Geea_Manager_TNFS_Set_TimerToWaitShoot(IV->curFight, Geea_Manager_TNFS_Get_TimeToWaitBeetwenShoot(IV->curFight));
    }
}

// NONMATCHING: 95.3% temporary object copy layout / register allocation differs
long Geea_Manager_libs::Geea_Manager_Function_TNFS_WantToShoot(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (o.m_handle == 0) {
        object t = o;
        long f = Geea_Manager_Function_TNFS_GetFight(t);
        return Geea_Manager_Function_TNFS_NbWantedToShoot(f);
    }
    object t1 = o;
    long f = Geea_Manager_Function_TNFS_GetFight(t1);
    object t2 = o;
    long tail = Geea_Manager_TNFS_Get_TailWantedToShoot(f);
    Geea_Manager_TNFS_Set_ObjectWantedToShoot(f, tail, t2);
    Geea_Manager_TNFS_Set_TailWantedToShoot(f, Geea_Manager_Function_TNFS_CheckLoop(Geea_Manager_TNFS_Get_TailWantedToShoot(f) + 1));
    if (Geea_Manager_TNFS_Get_NbTicket(f) > 0) {
        Geea_Manager_Function_TNFS_AllowToShoot(f);
    }
    return Geea_Manager_Function_TNFS_NbWantedToShoot(f);
}

void Geea_Manager_libs::Geea_Manager_Function_TNFS_ShootIsDone(object o) {
    SCR2CPP_Context ctx(m_scr);
    object t = o;
    long f = Geea_Manager_Function_TNFS_GetFight(t);
    DBG_Assert_C(IV->curFight - f == 0, "un shoot est termin\351 alors qu'il n'est pas dans le combat courant");
    if (Geea_Manager_TNFS_Get_ShootDoneOrCancelRestartTimer(IV->curFight) != 0) {
        float rnd = MTH_FloatRand_C(0.0f, Geea_Manager_TNFS_Get_RandomWait(IV->curFight));
        Geea_Manager_TNFS_Set_TimerToWaitShoot(IV->curFight, -rnd);
    }
    Geea_Manager_TNFS_INC_NbTicket(IV->curFight);
    if (Geea_Manager_TNFS_Get_NbTicket(IV->curFight) > 0) {
        long d = Geea_Manager_TNFS_Get_DelayedShoot(IV->curFight);
        if (Geea_Manager_Function_TNFS_NbWantedToShoot(IV->curFight) > d) {
            Geea_Manager_Function_TNFS_AllowToShoot(IV->curFight);
        }
    }
}

// NONMATCHING: 98.2% stack slot order of the object temporaries differs
long Geea_Manager_libs::Geea_Manager_Function_TNFS_CancelShoot(object o) {
    SCR2CPP_Context ctx(m_scr);
    object t = o;
    long f = Geea_Manager_Function_TNFS_GetFight(t);
    if (Geea_Manager_TNFS_Get_ShootDoneOrCancelRestartTimer(f) != 0) {
        float rnd = MTH_FloatRand_C(0.0f, Geea_Manager_TNFS_Get_RandomWait(f));
        Geea_Manager_TNFS_Set_TimerToWaitShoot(f, -rnd);
    }
    long n = 0;
    long head = Geea_Manager_TNFS_Get_HeadWantedToShoot(f);
    long tail = Geea_Manager_TNFS_Get_TailWantedToShoot(f);
    while (head != tail) {
        object o1 = Geea_Manager_TNFS_Get_ObjectWantedToShoot(f, head);
        if ((unsigned long)o1.m_handle == (unsigned long)o.m_handle) {
            n++;
        } else if (n > 0) {
            object o2 = Geea_Manager_TNFS_Get_ObjectWantedToShoot(f, head);
            Geea_Manager_TNFS_Set_ObjectWantedToShoot(f, Geea_Manager_Function_TNFS_CheckLoopDown(head - n), o2);
        }
        head = Geea_Manager_Function_TNFS_CheckLoop(head + 1);
    }
    Geea_Manager_TNFS_Set_TailWantedToShoot(f, Geea_Manager_Function_TNFS_CheckLoopDown(Geea_Manager_TNFS_Get_TailWantedToShoot(f) - n));
    long nw = Geea_Manager_Function_TNFS_NbWantedToShoot(f);
    if (Geea_Manager_TNFS_Get_DelayedShoot(f) > nw) {
        long d = Geea_Manager_TNFS_Get_DelayedShoot(f);
        Geea_Manager_TNFS_Set_NbTicket(f, Geea_Manager_TNFS_Get_NbTicket(f) + d - nw);
        object t2 = o;
        long f2 = Geea_Manager_Function_TNFS_GetFight(t2);
        Geea_Manager_TNFS_Set_DelayedShoot(f2, nw);
    }
    return n;
}

void Geea_Manager_libs::GeeaManager_PreventAllSpawner() {
    SCR2CPP_Context ctx(m_scr);
    IV->f10 = 1;
    for (long i = 0; i < IV->cntBC; i++) {
        long h = IV->spawners[i];
        if (h != 0) {
            OBJ* o = (OBJ*)OBJ_MDFGet_C((OBJ*)h, 0, 0);
            if (o != 0) {
                void* nat = SCR_go_GetNativeObject((SCR*)o);
                if (((GeeaVCall*)nat)->v6() != 0) {
                    object sp = ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)o))->GEEA_Mover_GetSpawner();
                    if (sp.m_handle != 0) {
                        OBJ* o2 = (OBJ*)OBJ_MDFGet_C((OBJ*)sp.m_handle, 0, 0);
                        if (o2 != 0) {
                            ((Geea_Spawner_libs*)SCR_go_GetNativeObject((SCR*)o2))->Geea_Spawner_PlayerHasBeenSeen();
                        }
                    }
                }
            }
        }
    }
    IV->f10 = 0;
}

// NONMATCHING: 99.4% one float register/operand difference
void Geea_Manager_libs::GeeaManager_PlayerIsDetected() {
    SCR2CPP_Context ctx(m_scr);
    if (IV->f10 != 0) return;
    GeeaManager_PreventAllSpawner();
    if (Geea_Manager_TNFS_Get_DetectionRestartWait(IV->curFight) != 0) {
        float wf;
        float rnd = MTH_FloatRand_C(0.0f, Geea_Manager_TNFS_Get_DetectionRestartRandomWait(IV->curFight));
        wf = (float)Geea_Manager_TNFS_Get_DetectionRestartWait(IV->curFight);
        float ttw = Geea_Manager_TNFS_Get_TimeToWaitBeetwenShoot(IV->curFight);
        Geea_Manager_TNFS_Set_TimerToWaitShoot(IV->curFight, (ttw - wf) - rnd);
    }
}

void Geea_Manager_libs::Geea_Manager_Functions_TicketNoFrameSync_StaticInit() {
}
