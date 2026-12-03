#include "ai2cpp/interfaces.h"

struct SCR_tt_Signal_ { long a, b, c; char pad[0x54 - 12]; };
struct SCR_tt_Function_;

long SCR_i_GetMetaLabel();
void SCR_SetMetaLabel(long v);
void* SCR_go_GetUniverseInit();
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);
void DBG_TraceString_C(SCR* scr, long lvl, char* s);
void DBG_TraceKeyName_C(SCR* scr, long lvl, long key);
void DBG_TraceHexa_C(SCR* scr, long lvl, long v);
void DBG_TraceInt_C(SCR* scr, long lvl, long v);
void WOR_RenderParamWorldChange_C(long v);
long WOR_IsLoading_C();
void WOR_LoadCancel_C(long v);
void WOR_FlushList_C();
void WOR_Reinit_C();
void SCR_TrackChange_C(long a, SCR_tt_Function_* f);
long Global_IsLoadingCheckPoint(SCR* scr, object o);
void Global_SetIsTransitingMaps(SCR* scr, object o, long v);
void Global_SetIsTransitingChapters(SCR* scr, object o, long v);
void Global_TipDisplay(SCR* scr, object o, long a, long b, long c);
void Global_Restart(SCR* scr, object o, long v);
void Universe_AskForSave(SCR* scr, object o, long v);
void Universe_AskForMapSave(SCR* scr, object o);

class RS2_LoadingManager_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_vars;        // 0xC
    void* m_initVars;    // 0x10
    void* m_staticVars;  // 0x14
    long m_chkInit;      // 0x18
    long m_fnInit;       // 0x1C
    long m_pubInit;      // 0x20
    RS2_LoadingManager_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_LoadingManager_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    long LoadingManager_Checkpoints_Init(SCR*);
    static void LoadingManager_Checkpoints_StaticInit();
    long LoadingManager_CurrentLevelGet();
    long LoadingManager_FirstInit(ViD_tt_Stock_&);
    long LoadingManager_LastInit(ViD_tt_Stock_&);
    void LoadingMgr_SetBarksMode(long);
    void RS2_LoadingManager_AnticipateLastLoaded(unsigned long, long);
    void RS2_LoadingManager_CancelCurrentLoad(long, long);
    void RS2_LoadingManager_EnableAIStreaming(long);
    void RS2_LoadingManager_Flush(object);
    long RS2_LoadingManager_Functions_Init(SCR*);
    static void RS2_LoadingManager_Functions_StaticInit();
    long RS2_LoadingManager_GetLastLoaded();
    long RS2_LoadingManager_GetLoadedAIType(long);
    long RS2_LoadingManager_IsBarksMode();
    void RS2_LoadingManager_IsLoadingAboutToFinish();
    long RS2_LoadingManager_IsLoadingfinished();
    long RS2_LoadingManager_IsRunning();
    void RS2_LoadingManager_LoadGroupNoCB(unsigned long, unsigned long, long);
    void RS2_LoadingManager_LoadGroup(object, SCR_tt_Signal_, unsigned long, long, unsigned long, long);
    long RS2_LoadingManager_ManagerCallback(ViD_tt_Stock_&);
    long RS2_LoadingManager_Public_Init(SCR*);
    static void RS2_LoadingManager_Public_StaticInit();
    void RS2_LoadingManager_RegisterMasksSetup(SCR_tt_Signal_, long);
    void RS2_LoadingManager_RegisterWeaponMasks(long);
    void RS2_LoadingManager_RequestSaveAfterfirstLoading(long);
    void RS2_LoadingManager_SecureCheckPoint();
    long RS2_LoadingManager_SetInitialGroup(unsigned long, unsigned long, long);
    void RS2_LoadingManager_SetupMasks(unsigned long, long);
    void RS2_LoadingManager_StartAsyncLoading(long*);
    void RS2_LoadingManager_WarnInstigator(SCR_tt_Signal_, long);
    long TExec_LoadGroup(ViD_tt_Stock_&);
    static long TRIGGER_LoadingManager_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_LoadingManager_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_RS2_LoadingManager_ManagerCallback(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_LoadGroup(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_IsLoadingFinished(void*, ViD_tt_Stock_&);
    long TTest_IsLoadingFinished(ViD_tt_Stock_&);
};

class RS2_LoadingManager : public RS2_LoadingManager_libs {
public:
    void* m_vars;        // 0x24
    void* m_initVars;    // 0x28
    void* m_staticVars;  // 0x2C
    RS2_LoadingManager(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_LoadingManager();
    static RS2_LoadingManager* Create(SCR*);
    static long TRACK_RS2_LoadingManager_Track_Cancelling(void*, unsigned long);
    static long TRACK_RS2_LoadingManager_Track_Completed(void*, unsigned long);
    static long TRACK_RS2_LoadingManager_Track_Idle(void*, unsigned long);
    static long TRACK_RS2_LoadingManager_Track_Init(void*, unsigned long);
    static long TRACK_RS2_LoadingManager_Track_Running(void*, unsigned long);
    long _RS2_LoadingManager_Track_Cancelling();
    long _RS2_LoadingManager_Track_Completed();
    long _RS2_LoadingManager_Track_Idle();
    long _RS2_LoadingManager_Track_Init();
    long _RS2_LoadingManager_Track_Running();
};

// Literal blob: strings of the original at their exact offsets (guide workaround).
static const char lbl_1_rodata_C518[] = "[Loading] LdgMg : \000\000 (\000\000)\n\000\000[Loading] LdgMg: starting run track\n\000\000\000\000[Loading] LdgMg: switching to cancellation track\n\000\000\000[Loading] LdgMg: switching to completion track\n\000[Loading] LdgMg: unexpected, nothing to flush after loading (rq ";

// Static function-pointer labels (adjacent in the original: StaticInit writes them with offsets from D20).
static void* lbl_1_bss_D20;
static void* lbl_1_bss_D24;
static void* lbl_1_bss_D28;
static void* lbl_1_bss_D2C;
static void* lbl_1_bss_D30;

// Packed view of the script state block copied by Track_Idle (0x68 bytes from +0x6C to +4).
struct LmBlob26 { long s0; long arr[20]; long s21; long s22, s23, s24, s25; };

#define IVL(off) (*(long*)((char*)m_initVars + (off)))
#define UNL(off) (*(long*)((char*)SCR_go_GetUniverseInit() + (off)))

// NONMATCHING: 93% state block copy (0x68 bytes) is an index loop, original is a lwzu/stwu bdnz pointer loop
// _RS2_LoadingManager_Track_Idle__18RS2_LoadingManagerFv
long RS2_LoadingManager::_RS2_LoadingManager_Track_Idle() {
    char* sb = (char*)lbl_1_rodata_C518;
    long lab;
    lab = SCR_i_GetMetaLabel();
    if (lab == 1) goto L50;
    if (lab == 2) goto L78;
    SCR_SetMetaLabel(1);
L50:
    if (IVL(0xd8) != 0) goto L68;
    return 1;
L68:
    SCR_SetMetaLabel(0);
    SCR_SetMetaLabel(2);
L78:
    if (UNL(0x13c90) != 0) goto L94;
    return 1;
L94:
    SCR_SetMetaLabel(0);
    if ((unsigned long)IVL(0x290) != (unsigned long)IVL(0xc4)) RS2_LoadingManager_SecureCheckPoint();
    {
        LmBlob26* src = (LmBlob26*)((char*)m_initVars + 0x6c);
        LmBlob26* dst = (LmBlob26*)((char*)m_initVars + 4);
        dst->s0 = src->s0;
        for (long k = 0; k < 20; k++) dst->arr[k] = src->arr[k];
        dst->s21 = src->s21; dst->s22 = src->s22; dst->s23 = src->s23; dst->s24 = src->s24; dst->s25 = src->s25;
    }
    DBG_TraceString_C(m_scr, 5, sb + 0x0);
    DBG_TraceKeyName_C(m_scr, 5, IVL(0x5c));
    DBG_TraceString_C(m_scr, 5, sb + 0x14);
    DBG_TraceHexa_C(m_scr, 5, IVL(0x5c));
    DBG_TraceString_C(m_scr, 5, sb + 0x18);
    UNL(0x13c5c) = IVL(0x5c);
    UNL(0x13c60) = IVL(0x5c);
    IVL(0xd8) = 0;
    IVL(0xd4) = 1;
    IVL(0xdc) = 0;
    SCR_TrackChange_C(0, (SCR_tt_Function_*)lbl_1_bss_D20);
    return 2;
}

// _RS2_LoadingManager_Track_Running__18RS2_LoadingManagerFv
long RS2_LoadingManager::_RS2_LoadingManager_Track_Running() {
    char* sb = (char*)lbl_1_rodata_C518;
    long i;
    long lab;
    long ld;
    lab = SCR_i_GetMetaLabel();
    if (lab == 3) goto L90;
    if (lab == 4) goto LD0;
    DBG_TraceString_C(m_scr, 5, sb + 0x1c);
    if (IVL(0x60) != 0) WOR_RenderParamWorldChange_C(IVL(0x60));
    if (IVL(0xe0) != 0) {
        object o = *(object*)&m_obj;
        long chk = Global_IsLoadingCheckPoint(m_scr, o);
        RS2_LoadingManager_SetupMasks((unsigned long)IVL(0x5c), chk);
    }
    SCR_SetMetaLabel(3);
L90:
    if (UNL(0x13d54) != 0) return 1;
    SCR_SetMetaLabel(0);
    RS2_LoadingManager_StartAsyncLoading((long*)((char*)SCR_go_GetUniverseInit() + 0x13934));
    SCR_SetMetaLabel(4);
LD0:
    i = 0;
    goto L130;
LD8:
    if (i++ == 0) goto L124;
    return 1;
LF0:
    ld = WOR_IsLoading_C();
    if (ld == 1) goto L108;
    SCR_SetMetaLabel(0);
    goto L130;
L108:
    if (IVL(0xd8) == 0) goto L124;
    SCR_SetMetaLabel(0);
    goto L130;
L124:
    if (i-- != 0) goto LF0;
L130:
    if (SCR_i_GetMetaLabel() != 0) goto LD8;
    ld = WOR_IsLoading_C();
    if (ld != 1) goto L170;
    DBG_TraceString_C(m_scr, 5, sb + 0x44);
    SCR_TrackChange_C(0, (SCR_tt_Function_*)lbl_1_bss_D24);
    goto L1E0;
L170:
    if (ld != 2) goto L1A0;
    DBG_TraceString_C(m_scr, 5, sb + 0x78);
    SCR_TrackChange_C(0, (SCR_tt_Function_*)lbl_1_bss_D28);
    goto L1E0;
L1A0:
    DBG_TraceString_C(m_scr, 5, sb + 0xa8);
    DBG_TraceInt_C(m_scr, 5, IVL(0x68));
    DBG_TraceString_C(m_scr, 5, sb + 0x18);
L1E0:
    return 2;
}

// _RS2_LoadingManager_Track_Cancelling__18RS2_LoadingManagerFv
long RS2_LoadingManager::_RS2_LoadingManager_Track_Cancelling() {
    long ld;
    if (SCR_i_GetMetaLabel() == 5) goto L234;
    ld = WOR_IsLoading_C();
    if (ld != 0) WOR_LoadCancel_C(1);
    SCR_SetMetaLabel(5);
L234:
    if (WOR_IsLoading_C() == 0) goto L248;
    return 1;
L248:
    SCR_SetMetaLabel(0);
    {
        SCR_tt_Signal_ sig = *(SCR_tt_Signal_*)((char*)m_initVars + 8);
        RS2_LoadingManager_WarnInstigator(sig, 0);
    }
    IVL(0xd4) = 0;
    if (IVL(0x2bc) != 0) {
        object o = *(object*)&m_obj;
        Global_TipDisplay(m_scr, o, -1, -1, 0);
        UNL(0x13ce0) = 1;
        object o2 = *(object*)&m_obj;
        Global_Restart(m_scr, o2, IVL(0x2c0));
    }
    SCR_TrackChange_C(0, (SCR_tt_Function_*)lbl_1_bss_D2C);
    return 2;
}

// _RS2_LoadingManager_Track_Completed__18RS2_LoadingManagerFv
long RS2_LoadingManager::_RS2_LoadingManager_Track_Completed() {
    long i;
    long lab;
    lab = SCR_i_GetMetaLabel();
    if (lab == 6) goto L3B0;
    if (lab == 7) goto L408;
    DBG_TraceString_C(m_scr, 5, (char*)"[Loading] LdgMg: completion track starting\n");
    {
        SCR_tt_Signal_ sig = *(SCR_tt_Signal_*)((char*)m_initVars + 8);
        RS2_LoadingManager_WarnInstigator(sig, 1);
    }
    SCR_SetMetaLabel(6);
L3B0:
    if (IVL(0xdc) == 0) return 1;
    SCR_SetMetaLabel(0);
    if (IVL(0x2b8) != 0) {
        long v = IVL(0x290);
        *(long*)((char*)SCR_go_GetUniverseInit() + 0x13c64) = v;
        IVL(0x2b8) = 0;
    }
    WOR_FlushList_C();
    SCR_SetMetaLabel(7);
L408:
    i = 0;
    goto L44C;
L410:
    if (i++ != 0) return 1;
    goto L440;
L428:
    if (WOR_IsLoading_C() != 0) goto L440;
    SCR_SetMetaLabel(0);
    goto L44C;
L440:
    if (i-- != 0) goto L428;
L44C:
    if (SCR_i_GetMetaLabel() != 0) goto L410;
    if (UNL(0x13900) != 0) {
        UNL(0x13900) = 0;
        WOR_Reinit_C();
    }
    IVL(0x290) = IVL(0x5c);
    if (IVL(0x60) != 0) IVL(0x294) = IVL(0x60);
    {
        SCR_tt_Signal_ sig = *(SCR_tt_Signal_*)((char*)m_initVars + 8);
        RS2_LoadingManager_WarnInstigator(sig, 3);
    }
    IVL(0xd4) = 0;
    SCR_TrackChange_C(0, (SCR_tt_Function_*)lbl_1_bss_D30);
    return 2;
}

// _RS2_LoadingManager_Track_Init__18RS2_LoadingManagerFv
long RS2_LoadingManager::_RS2_LoadingManager_Track_Init() {
    if (IVL(0xd8) != 0) goto L620;
    UNL(0x13c84) = 0;
    {
        object o = *(object*)&m_obj;
        Global_SetIsTransitingMaps(m_scr, o, 0);
    }
    {
        object o = *(object*)&m_obj;
        Global_SetIsTransitingChapters(m_scr, o, 0);
    }
    if (IVL(0xe8) != 0) {
        {
            object o = *(object*)&m_obj;
            Universe_AskForSave(m_scr, o, 1);
        }
        {
            object o = *(object*)&m_obj;
            Universe_AskForMapSave(m_scr, o);
        }
        IVL(0xe8) = 0;
    }
    if (UNL(0x13c78) != 0) {
        {
            object o = *(object*)&m_obj;
            Universe_AskForSave(m_scr, o, 0);
        }
        UNL(0x13c78) = 0;
    }
    if (IVL(0x294) != 0) WOR_RenderParamWorldChange_C(IVL(0x294));
L620:
    if (IVL(0x290) == 0) DBG_TraceString_C(m_scr, 5, (char*)"[Loading] LdgMg: no initial group ?\n");
    SCR_TrackChange_C(0, (SCR_tt_Function_*)lbl_1_bss_D2C);
    return 2;
}

// TRACK_* thunks: b tail calls
long RS2_LoadingManager::TRACK_RS2_LoadingManager_Track_Idle(void* self, unsigned long) {
    return ((RS2_LoadingManager*)self)->_RS2_LoadingManager_Track_Idle();
}
long RS2_LoadingManager::TRACK_RS2_LoadingManager_Track_Running(void* self, unsigned long) {
    return ((RS2_LoadingManager*)self)->_RS2_LoadingManager_Track_Running();
}
long RS2_LoadingManager::TRACK_RS2_LoadingManager_Track_Cancelling(void* self, unsigned long) {
    return ((RS2_LoadingManager*)self)->_RS2_LoadingManager_Track_Cancelling();
}
long RS2_LoadingManager::TRACK_RS2_LoadingManager_Track_Completed(void* self, unsigned long) {
    return ((RS2_LoadingManager*)self)->_RS2_LoadingManager_Track_Completed();
}
long RS2_LoadingManager::TRACK_RS2_LoadingManager_Track_Init(void* self, unsigned long) {
    return ((RS2_LoadingManager*)self)->_RS2_LoadingManager_Track_Init();
}

// Constructor: __ct__18RS2_LoadingManagerFP3SCR
RS2_LoadingManager::RS2_LoadingManager(SCR* scr) : RS2_LoadingManager_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// Destructor: __dt__18RS2_LoadingManagerFv
RS2_LoadingManager::~RS2_LoadingManager() {}

// Create__18RS2_LoadingManagerFP3SCR
RS2_LoadingManager* RS2_LoadingManager::Create(SCR* scr) { return new RS2_LoadingManager(scr); }

// StaticInit__18RS2_LoadingManagerFv
#pragma push
#pragma opt_propagation off
// NONMATCHING: 99% four stores after the LOA calls differ in the last encoding check (layout otherwise identical)
void RS2_LoadingManager::StaticInit() {
    void** p = (void**)&lbl_1_bss_D20;
    RS2_LoadingManager_libs::StaticInit();
    p[4] = LOA_pt_KeySearchRealAddress(0x1330437d, 0);
    p[3] = LOA_pt_KeySearchRealAddress(0x13303a36, 0);
    p[2] = LOA_pt_KeySearchRealAddress(0x13303a3c, 0);
    p[1] = LOA_pt_KeySearchRealAddress(0x13303a3a, 0);
    p[0] = LOA_pt_KeySearchRealAddress(0x13303a38, 0);
}
#pragma pop

// Init__18RS2_LoadingManagerFP3SCR (bare blr)
void RS2_LoadingManager::Init(SCR* scr) {}

#pragma warning off (10184)
// Cast_* overrides: bare blr for four of them, `return this` for CheckPoint
Damage_LIB* RS2_LoadingManager::Cast_Damage_LIB() {}
CheckPoint_LIB* RS2_LoadingManager::Cast_CheckPoint_LIB() { return this; }
Message_LIB* RS2_LoadingManager::Cast_Message_LIB() {}
Ingredient_LIB* RS2_LoadingManager::Cast_Ingredient_LIB() {}
Quest_LIB* RS2_LoadingManager::Cast_Quest_LIB() {}
#pragma warning on (10184)
