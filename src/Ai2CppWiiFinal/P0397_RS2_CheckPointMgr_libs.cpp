#include "ai2cpp/interfaces.h"
#include "ai2cpp/vector_ops.h"

void* SCR_go_GetNativeObject(SCR* scr);
void* SCR_go_GetUniverseInit();
long SCR_CBGlobalAdd_C(SCR* scr, long a, long b, struct SCR_tt_Signal_* sig);
unsigned long LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long flags);
long LST_ObjectNbGet_C(long list);
OBJ* LST_ObjectGet_C(long list, long idx);
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* out);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* out);
long OBJ_KeyGet_C(OBJ* o);
struct MDF;
OBJ* MDF_OwnerGet_C(MDF* mdf);
long SCR_ObjByKeyTryGet_C(unsigned long key);
long Global_IsTransitingMaps(SCR* scr, object o);
long Global_IsTransitingChapters(SCR* scr, object o);
long Global_IsInChallenge(SCR* scr, object o);
void Global_ResetCheckstock(SCR* scr, object o, long* out);
void Universe_Copy_Raw2Chkp(SCR* scr, object o, long a);
void Universe_Copy_Raw2Map(SCR* scr, object o, long a);
void Universe_Copy_Raw2Save(SCR* scr, object o, long a);
void Univers_CleanAllMapsCheckpointsAndMessages(SCR* scr, object o);
float TIME_RealGet_C();
void DBG_TraceColorSet_C(long c);
void DBG_TraceString_C(SCR* scr, long a, char* s);
void DBG_TraceEOL_C(SCR* scr, long a);
void DBG_TraceKey_C(SCR* scr, long a, long k);
struct SCR_tt_Signal_ { long a, b, c; char pad[0x54 - 12]; };
SCR_tt_Signal_ SCR_CreateSignal(SCR* scr, char* name, long (*fn)(void*, ViD_tt_Stock_&));
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };

class RS2_LoadingManager_libs { public: long RS2_LoadingManager_IsRunning(); };
class RS2_Pawn_Player_libs { public: long PawnPlr_IsInExplorationMode(); };
class RS2_AutoTracking_libs {
public:
    void RS2_AutoTracking_NotifyLastCheckpoint(unsigned long k);
    void RS2_AutoTracking_NotifyCheckpointSave(long v);
};
class RS2_SaveManager_libs { public: void SaveManager_Save(long v); };
class RS2_Hud_libs {
public:
    void Hud_ShowSaveCheckpoint(float f);
    void Hud_Tutorial_Spoiler_ResetPlayerDeath();
};

// Layout of m_initVars (0x10 of the class)
struct CPInit {
    long a;              // 0x00
    float t;             // 0x04 time of last save
    long b;              // 0x08
    long c;              // 0x0C
    long st;             // 0x10 state
    unsigned long key;   // 0x14
    long d;              // 0x18
    long sig;            // 0x1C
    long f;              // 0x20
};


// Helper: universe pointer biased by 0x10000 (addis r,r,1 in the asm)
inline char* UNIVP() { return (char*)SCR_go_GetUniverseInit() + 0x10000; }

// Statics (lbl_1_bss_FB0 holds three words: FB0+0, FB0+4, FB0+8)
static unsigned long lbl_1_bss_FB0;
static unsigned long lbl_1_bss_FB4;
static unsigned long lbl_1_bss_FB8;

// Debug string blob (lbl_1_rodata_CF58), strings at the asm offsets
static char lbl_1_rodata_CF58[] =
    "[Checkpoint] Processing "
    "a Checkpoint | \000Unknown "
    "type\000\000\000\000Level Design : C"
    "allback\000Level Design : E"
    "nd of Wiideo\000\000\000\000Level De"
    "sign : Loading Door\000Leve"
    "l Design : Actionnable\000\000"
    "Automatic : Unloading pr"
    "evention\000\000\000\000Automatic : "
    "Script specific\000 | Respa"
    "wn point : \000 | Save requ"
    "ested\000\000\000 | Save rejected"
    "\000\000\000\000\000\000\000\000 | Without Save\000"
    "[Checkpoint] Postponing "
    "a Checkpoint | \000Cause : "
    "Loading in Progress | \000\000"
    "Cause : Fight Situation "
    "in Progr";

class RS2_CheckPointMgr_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0xC
    void* m_initVars;   // 0x10
    void* m_staticVars;   // 0x14
    void* m_CheckPointMgr_Functions_Init_18;   // 0x18
    void* m_CheckPointMgr_Public_Init_1c;   // 0x1C
    RS2_CheckPointMgr_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_CheckPointMgr_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    long CheckPointMgr_ActualCBCheckpoint(ViD_tt_Stock_&);
    long CheckPointMgr_ActualDoCheckpoint();
    long CheckPointMgr_FirstInit(ViD_tt_Stock_&);
    long CheckPointMgr_Functions_Init(SCR*);
    static void CheckPointMgr_Functions_StaticInit();
    long CheckPointMgr_Public_Init(SCR*);
    static void CheckPointMgr_Public_StaticInit();
    long CheckPointMgr_SaveCheckPointByKey(unsigned long, long, long);
    long CheckPointMgr_SaveCheckPoint(object, long, long);
    void CheckPointMgr_VerbosePostpone(long, long, long);
    void CheckPointMgr_VerboseRequest();
    void CheckPointMgr_Verbose(long, long);
    long TExec_SaveCheckPoint(ViD_tt_Stock_&);
    static long TRIGGER_CheckPointMgr_ActualCBCheckpoint(void*, ViD_tt_Stock_&);
    static long TRIGGER_CheckPointMgr_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_SaveCheckPoint(void*, ViD_tt_Stock_&);
};

// ---- P0397 functions (address order) ----

// NONMATCHING: 99.7% first switch case: the string at offset 0 is addressed as "mr" instead of "addi r5,r31,0"
void RS2_CheckPointMgr_libs::CheckPointMgr_Verbose(long c, long state) {
    char* sb = lbl_1_rodata_CF58;
    SCR2CPP_Context ctx(m_scr);
    DBG_TraceColorSet_C(0xAA8888);
    DBG_TraceString_C(m_scr, 5, sb + 0x0);
    switch (state) {
    case -1:
        DBG_TraceColorSet_C(0x8888DD);
        DBG_TraceString_C(m_scr, 5, sb + 0x28);
        DBG_TraceColorSet_C(0);
        break;
    case 0:
        DBG_TraceColorSet_C(0xDD8888);
        DBG_TraceString_C(m_scr, 5, sb + 0x38);
        DBG_TraceColorSet_C(0);
        break;
    case 4:
        DBG_TraceColorSet_C(0xDD8888);
        DBG_TraceString_C(m_scr, 5, sb + 0x50);
        DBG_TraceColorSet_C(0);
        break;
    case 1:
        DBG_TraceColorSet_C(0xDD8888);
        DBG_TraceString_C(m_scr, 5, sb + 0x70);
        DBG_TraceColorSet_C(0);
        break;
    case 2:
        DBG_TraceColorSet_C(0xDD8888);
        DBG_TraceString_C(m_scr, 5, sb + 0x8c);
        DBG_TraceColorSet_C(0);
        break;
    case 3:
        DBG_TraceColorSet_C(0xDDDD88);
        DBG_TraceString_C(m_scr, 5, sb + 0xa8);
        DBG_TraceColorSet_C(0);
        break;
    case 5:
        DBG_TraceColorSet_C(0xDD88DD);
        DBG_TraceString_C(m_scr, 5, sb + 0xcc);
        DBG_TraceColorSet_C(0);
        break;
    }
    DBG_TraceColorSet_C(0xAA8888);
    if (state != 3) {
        DBG_TraceString_C(m_scr, 5, sb + 0xe8);
        DBG_TraceKey_C(m_scr, 5, ((CPInit*)m_initVars)->key);
    }
    if (c != 0) {
        if (((CPInit*)m_initVars)->a != 0 || Global_IsTransitingMaps(m_scr, *(object*)&m_obj)) {
            DBG_TraceColorSet_C(0x88DD88);
            DBG_TraceString_C(m_scr, 5, sb + 0xfc);
            DBG_TraceColorSet_C(0);
        } else {
            DBG_TraceColorSet_C(0x8888FF);
            DBG_TraceString_C(m_scr, 5, sb + 0x110);
            DBG_TraceColorSet_C(0);
        }
    } else {
        DBG_TraceString_C(m_scr, 5, sb + 0x128);
    }
    DBG_TraceColorSet_C(0);
    DBG_TraceEOL_C(m_scr, 5);
}

void RS2_CheckPointMgr_libs::CheckPointMgr_VerbosePostpone(long, long state, long flag) {
    char* sb = lbl_1_rodata_CF58;
    SCR2CPP_Context ctx(m_scr);
    DBG_TraceColorSet_C(0x888888);
    DBG_TraceString_C(m_scr, 5, sb + 0x138);
    switch (flag) {
    case 0:
        DBG_TraceColorSet_C(0x8888DD);
        DBG_TraceString_C(m_scr, 5, sb + 0x160);
        break;
    case 1:
        DBG_TraceColorSet_C(0x8888DD);
        DBG_TraceString_C(m_scr, 5, sb + 0x180);
        break;
    }
    DBG_TraceColorSet_C(0x888888);
    switch (state) {
    case -1:
        DBG_TraceString_C(m_scr, 5, sb + 0x28);
        break;
    case 0:
        DBG_TraceString_C(m_scr, 5, sb + 0x38);
        break;
    case 4:
        DBG_TraceString_C(m_scr, 5, sb + 0x50);
        break;
    case 1:
        DBG_TraceString_C(m_scr, 5, sb + 0x70);
        break;
    case 2:
        DBG_TraceString_C(m_scr, 5, sb + 0x8c);
        break;
    case 3:
        DBG_TraceString_C(m_scr, 5, sb + 0xa8);
        break;
    case 5:
        DBG_TraceString_C(m_scr, 5, sb + 0xcc);
        break;
    }
    DBG_TraceColorSet_C(0);
    DBG_TraceEOL_C(m_scr, 5);
}

void RS2_CheckPointMgr_libs::CheckPointMgr_VerboseRequest() {
    SCR2CPP_Context ctx(m_scr);
    DBG_TraceColorSet_C(0x888888);
    DBG_TraceString_C(m_scr, 5, "[Checkpoint] A Checkpoint has been requested | Will be done at the end of this frame");
    DBG_TraceColorSet_C(0);
    DBG_TraceEOL_C(m_scr, 5);
}

// NONMATCHING: 96.7% epilogue scheduling and a reloaded constant 1 around the univ store
long RS2_CheckPointMgr_libs::CheckPointMgr_SaveCheckPoint(const object o, long a, long b) {
    SCR2CPP_Context ctx(m_scr);
    CheckPointMgr_VerboseRequest();
    ((CPInit*)m_initVars)->f = 1;
    MTH_tt_Vector3 cur;
    OBJ_PosGet_C((OBJ*)o.m_handle, &cur);
    MTH_tt_Vector3* up = (MTH_tt_Vector3*)(UNIVP() + 0x3c9c);
    long diff = (cur.x != up->x || cur.y != up->y || cur.z != up->z);
    if (diff != 0) {
        vector p;
        OBJ_PosGet_C((OBJ*)o.m_handle, (MTH_tt_Vector3*)&p);
        *(vector*)(UNIVP() + 0x3c9c) = p;
        vector s;
        OBJ_SightGet_C((OBJ*)o.m_handle, (MTH_tt_Vector3*)&s);
        *(vector*)(UNIVP() + 0x3ca8) = s;
        ((CPInit*)m_initVars)->d = 0;
    } else {
        ((CPInit*)m_initVars)->d = 1;
    }
    ((CPInit*)m_initVars)->key = OBJ_KeyGet_C((OBJ*)o.m_handle);
    long one = 1;
    *(long*)(UNIVP() + 0x3c98) = one;
    ((CPInit*)m_initVars)->c = a;
    ((CPInit*)m_initVars)->st = b;
    return 1;
}

// NONMATCHING: 96.3% constant 1 kept in a register before the univ store (opt_propagation off changes the prologue)
long RS2_CheckPointMgr_libs::CheckPointMgr_SaveCheckPointByKey(unsigned long key, long, long) {
    SCR2CPP_Context ctx(m_scr);
    CheckPointMgr_VerboseRequest();
    ((CPInit*)m_initVars)->f = 1;
    if (SCR_ObjByKeyTryGet_C(key) != 0) {
        MTH_tt_Vector3 p;
        OBJ_PosGet_C((OBJ*)SCR_ObjByKeyTryGet_C(key), &p);
        *(vector*)(UNIVP() + 0x3c9c) = *(vector*)&p;
        MTH_tt_Vector3 s;
        OBJ_SightGet_C((OBJ*)SCR_ObjByKeyTryGet_C(key), &s);
        *(vector*)(UNIVP() + 0x3ca8) = *(vector*)&s;
    } else {
        MTH_tt_Vector3 p;
        OBJ_PosGet_C(MDF_OwnerGet_C((MDF*)*(void**)(UNIVP() + 0x3e68)), &p);
        *(vector*)(UNIVP() + 0x3c9c) = *(vector*)&p;
        MTH_tt_Vector3 s;
        OBJ_SightGet_C(MDF_OwnerGet_C((MDF*)*(void**)(UNIVP() + 0x3e68)), &s);
        *(vector*)(UNIVP() + 0x3ca8) = *(vector*)&s;
    }
    long one = 1;
    ((CPInit*)m_initVars)->d = 0;
    *(long*)(UNIVP() + 0x3c98) = one;
    return 1;
}

// NONMATCHING: 97.7% the zero store to univ+0x3cb8 is materialised after the univ call
long RS2_CheckPointMgr_libs::CheckPointMgr_ActualDoCheckpoint() {
    SCR2CPP_Context ctx(m_scr);
    long pf;
    long n;
    long i;
    long st;
    long a1;
    long a2;
    long zero;
    void* md;
    if (((RS2_LoadingManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)(UNIVP() + 0x3e88)))->RS2_LoadingManager_IsRunning()) {
        st = ((CPInit*)m_initVars)->st;
        if (st != 3 && st != 6) {
            goto ZERO;
        }
    }
    if (!((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)*(void**)(UNIVP() + 0x3e6c)))->PawnPlr_IsInExplorationMode()) {
        st = ((CPInit*)m_initVars)->st;
        if (st != 3 && st != 6) {
            goto ONE;
        }
    }
    md = OBJ_MDFGet_C((OBJ*)lbl_1_bss_FB0, 0, 0);
    ((RS2_AutoTracking_libs*)SCR_go_GetNativeObject((SCR*)md))->RS2_AutoTracking_NotifyLastCheckpoint(((CPInit*)m_initVars)->key);
    if (((CPInit*)m_initVars)->c != 0 && ((CPInit*)m_initVars)->a != 0) {
        md = OBJ_MDFGet_C((OBJ*)lbl_1_bss_FB0, 0, 0);
        ((RS2_AutoTracking_libs*)SCR_go_GetNativeObject((SCR*)md))->RS2_AutoTracking_NotifyCheckpointSave(1);
    } else {
        md = OBJ_MDFGet_C((OBJ*)lbl_1_bss_FB0, 0, 0);
        ((RS2_AutoTracking_libs*)SCR_go_GetNativeObject((SCR*)md))->RS2_AutoTracking_NotifyCheckpointSave(0);
    }
    if (((CPInit*)m_initVars)->st != 3) {
        ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)(UNIVP() + 0x3e84)))->Hud_ShowSaveCheckpoint(1.0f);
        if (((CPInit*)m_initVars)->d == 0) {
            ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)(UNIVP() + 0x3e84)))->Hud_Tutorial_Spoiler_ResetPlayerDeath();
        }
    }
    n = LST_ObjectNbGet_C(0xd);
    if (n == 0) {
        return 0;
    }
    a1 = *(long*)(UNIVP() - 0x5f00);
    if (*(long*)(UNIVP() - 0x5efc) != a1) {
        CheckPoint_LIB* p = this;
        p->ChkpPosArray_SmoothSort_smoothSort((unsigned long*)(UNIVP() - 0x5ef8), (long*)(UNIVP() - 0x56f8), (long*)(UNIVP() - 0x4ef8), *(long*)(UNIVP() - 0x5f00));
        a1 = *(long*)(UNIVP() - 0x5f00);
        *(long*)(UNIVP() - 0x5efc) = a1;
    }
    a2 = *(long*)(UNIVP() - 0x46f8);
    if (*(long*)(UNIVP() - 0x46f4) != a2) {
        CheckPoint_LIB* p = this;
        p->ChkpPosArray_SmoothSort_smoothSort((unsigned long*)(UNIVP() - 0x46f0), (long*)(UNIVP() - 0x3b10), (long*)(UNIVP() - 0x2f30), *(long*)(UNIVP() - 0x46f8));
        a2 = *(long*)(UNIVP() - 0x46f8);
        *(long*)(UNIVP() - 0x46f4) = a2;
    }
    for (i = 0; i < n; i++) {
        OBJ* ob = LST_ObjectGet_C(0xd, i);
        md = OBJ_MDFGet_C(ob, 0, 0);
        long l40;
        Global_ResetCheckstock(m_scr, *(object*)&m_obj, &l40);
        CheckPoint_LIB* cp = ((SCR2CPP_BaseModel*)SCR_go_GetNativeObject((SCR*)md))->Cast_CheckPoint_LIB();
        cp->Actor_CheckpointExchange(&l40, 0);
        long key = ((SCR2CPP_BaseModel*)SCR_go_GetNativeObject((SCR*)md))->Cast_CheckPoint_LIB()->Actor_GetValidKey(ObjFromHandle((long)ob));
        CheckPoint_LIB* cp3 = ((SCR2CPP_BaseModel*)SCR_go_GetNativeObject((SCR*)md))->Cast_CheckPoint_LIB();
        cp3->ChkPt_SaveCheckPointInfosForObject(key, &l40);
    }
    CheckPointMgr_Verbose(((CPInit*)m_initVars)->c, ((CPInit*)m_initVars)->st);
    if (Global_IsTransitingChapters(m_scr, *(object*)&m_obj)) {
        Univers_CleanAllMapsCheckpointsAndMessages(m_scr, *(object*)&m_obj);
    }
    if (((CPInit*)m_initVars)->st != 3) {
        Universe_Copy_Raw2Chkp(m_scr, *(object*)&m_obj, 0);
    }
    if (*(long*)(UNIVP() + 0x3cb8) != 0) {
        if (!Global_IsInChallenge(m_scr, *(object*)&m_obj)) {
            Universe_Copy_Raw2Map(m_scr, *(object*)&m_obj, 0);
        }
        zero = 0;
        *(long*)(UNIVP() + 0x3cb8) = zero;
    }
    if (((CPInit*)m_initVars)->c != 0) {
        if (((CPInit*)m_initVars)->a != 0 || Global_IsTransitingMaps(m_scr, *(object*)&m_obj)) {
            if (!Global_IsInChallenge(m_scr, *(object*)&m_obj)) {
                Universe_Copy_Raw2Save(m_scr, *(object*)&m_obj, 0);
                md = OBJ_MDFGet_C((OBJ*)lbl_1_bss_FB4, 0, 0);
                ((RS2_SaveManager_libs*)SCR_go_GetNativeObject((SCR*)md))->SaveManager_Save(1);
                ((CPInit*)m_initVars)->a = 0;
                ((CPInit*)m_initVars)->t = TIME_RealGet_C();
            }
        }
    }
    if (((CPInit*)m_initVars)->st != 3) {
        zero = 0;
        *(long*)(UNIVP() + 0x3908) = zero;
    }
    ((CPInit*)m_initVars)->b = 0;
    *(long*)(UNIVP() + 0x3c94) = 0;
    ((CPInit*)m_initVars)->f = 0;
    return 1;
ONE:
    pf = 1;
    goto POSTPONE;
ZERO:
    pf = 0;
POSTPONE:
    CheckPointMgr_VerbosePostpone(((CPInit*)m_initVars)->c, ((CPInit*)m_initVars)->st, pf);
    ((CPInit*)m_initVars)->b = 1;
    return 0;
}

long RS2_CheckPointMgr_libs::CheckPointMgr_ActualCBCheckpoint(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (((CPInit*)m_initVars)->f != 0) {
        ((CPInit*)m_initVars)->f = 0;
        CheckPointMgr_ActualDoCheckpoint();
        return 1;
    }
    return 0;
}

long RS2_CheckPointMgr_libs::TExec_SaveCheckPoint(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    object o = *(object*)((char*)&stk + 0x28);
    return CheckPointMgr_SaveCheckPoint(o, *(long*)&stk, 0);
}

void RS2_CheckPointMgr_libs::Actor_CheckpointExchange(long*, long) {
    SCR2CPP_Context ctx(m_scr);
}

long RS2_CheckPointMgr_libs::CheckPointMgr_FirstInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    void* mdf = OBJ_MDFGet_C((OBJ*)lbl_1_bss_FB8, 0, 0);
    *(void**)(UNIVP() + 0x3ea0) = mdf;
    if (((CPInit*)m_initVars)->sig == 0) {
        SCR_tt_Signal_ sig;
        ((void (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(&sig, m_scr, "CheckPointMgr_ActualCBCheckpoint", &RS2_CheckPointMgr_libs::TRIGGER_CheckPointMgr_ActualCBCheckpoint);
        ((CPInit*)m_initVars)->sig = SCR_CBGlobalAdd_C(m_scr, 2, 4, &sig);
    }
    return 1;
}

long RS2_CheckPointMgr_libs::TRIGGER_CheckPointMgr_ActualCBCheckpoint(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_CheckPointMgr_libs*)self)->CheckPointMgr_ActualCBCheckpoint(stk);
}

long RS2_CheckPointMgr_libs::TRIGGER_TExec_SaveCheckPoint(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_CheckPointMgr_libs*)self)->TExec_SaveCheckPoint(stk);
}

long RS2_CheckPointMgr_libs::TRIGGER_CheckPointMgr_FirstInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_CheckPointMgr_libs*)self)->CheckPointMgr_FirstInit(stk);
}

#pragma dont_inline on
#pragma push
#pragma opt_propagation off
// NONMATCHING: 99.6% one stw operand differs (statics split into lbl_1_bss_FB0/FB4/FB8)
void RS2_CheckPointMgr_libs::CheckPointMgr_Functions_StaticInit() {
    unsigned long* p = (unsigned long*)&lbl_1_bss_FB0;
    p[2] = LOA_pt_KeySearchRealAddress(0x4d31326d, 0);
    p[1] = LOA_pt_KeySearchRealAddress(0x4d317880, 0);
    p[0] = LOA_pt_KeySearchRealAddress(0x06001962, 0);
}
#pragma pop

long RS2_CheckPointMgr_libs::CheckPointMgr_Functions_Init(SCR*) {
    return 0;
}

void RS2_CheckPointMgr_libs::CheckPointMgr_Public_StaticInit() {}

long RS2_CheckPointMgr_libs::CheckPointMgr_Public_Init(SCR*) {
    return 0;
}
#pragma dont_inline off

RS2_CheckPointMgr_libs::RS2_CheckPointMgr_libs(SCR* scr) {
    CheckPoint_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_CheckPointMgr_Functions_Init_18 = (void*)CheckPointMgr_Functions_Init(scr);
    m_CheckPointMgr_Public_Init_1c = (void*)CheckPointMgr_Public_Init(scr);
}

RS2_CheckPointMgr_libs::~RS2_CheckPointMgr_libs() {}

void RS2_CheckPointMgr_libs::StaticInit() {
    CheckPointMgr_Functions_StaticInit();
    CheckPointMgr_Public_StaticInit();
}

void RS2_CheckPointMgr_libs::Init(SCR* scr) {
    m_CheckPointMgr_Functions_Init_18 = (void*)CheckPointMgr_Functions_Init(scr);
    m_CheckPointMgr_Public_Init_1c = (void*)CheckPointMgr_Public_Init(scr);
}
