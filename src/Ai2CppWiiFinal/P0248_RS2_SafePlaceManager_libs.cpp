#pragma pool_data on
#pragma readonly_strings on
#pragma merge_float_consts on
#include "ai2cpp/interfaces.h"

// Script-side types used by this class (sizes from other packets / asm).
struct ViD_tt_Stock_ { long pad[0x23]; };
struct SCR_tt_Signal_ { long a, b, c; char pad[0x54 - 12]; };
struct MDF;

// Universe / global access (SCR_go_GetUniverseInit() + off gives a SCR* or handle slot).
#define IV(off) (*(long*)((char*)m_initVars + (off)))
#define UNIV_PTR(off) (*(void**)((char*)SCR_go_GetUniverseInit() + (off)))
#define UNIV_NATIVE(off) SCR_go_GetNativeObject((SCR*)UNIV_PTR(off))

// Script-side handle wrapper used to pass an object by value.
long SCR_CreateSignal(SCR* scr, char* name, long (*cb)(void*, ViD_tt_Stock_&));
long SCR_CBAdd_C(SCR* scr, long n, SCR_tt_Signal_* sig);
void* SCR_go_GetNativeObject(SCR* scr);
void* SCR_go_GetUniverseInit();
unsigned long LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);
SCR* OBJ_MDFGet_C(OBJ* o, long a, long b);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_ControlSet_C(OBJ* o, long a, long b);
OBJ* MDF_OwnerGet_C(MDF* m);
long ZDE_ZdePosOverlap_C(ZDE* z, MTH_tt_Vector3* v);
long ZDE_ZdeMdfGetAllOverlaps_C(ZDE* z, OBJ** out, long max, long flags);
long SCR_IsModel_C(SCR* scr, unsigned long id);
void SCR_ResetStock_C(ViD_tt_Stock_* stk);
long SCR_IsValidTrigger_C(SCR_tt_Trigger_* t);
void SCR_CallTrigger_C(SCR_tt_Trigger_* t);
void Global_Pause(SCR* scr, object o, long a, long b);
void Global_UnPause(SCR* scr, object o, long a, long b);

class RS2_PlayerController_libs {
public:
    void PC_SetShootAbility(long v);
    void PC_SetSlashAbility(long v);
    void PC_Reset();
};
class RS2_Menu_libs {
public:
    void Menu_Enable(long v);
};
class RS2_Pawn_Player_libs {
public:
    void PawnPlr_Teleport(ViD_tt_Stock_& stk);
    long PawnPlr_GetCrossing();
};
class RS2_WiideoMgr_libs {
public:
    long WiideoMgr_IsPlayingVideo();
    void WiideoMgr_StartSpecificWiideo(long a, long b, long c, long d, long e);
    void WiideoMgr_SetCantBeInterrupted(long v);
};
class RS2_LoadingManager_libs {
public:
    long RS2_LoadingManager_IsLoadingfinished();
};
class RS2_CheckPointMgr_libs {
public:
    void CheckPointMgr_SaveCheckPoint(object o, long a, long b);
};

// Converting helper: builds an object from a handle inside the call argument.
struct ObjFromHandle : object {
    ObjFromHandle(void* h) { m_handle = h; }
};
inline object ObjFromPtr(void* h) { return ObjFromHandle(h); }

// Statics (labels as in the original .bss). Built with data pooling like the original: the Video unit's
// statics (8D0..8DC) come first so the pooled base is lbl_1_bss_8D0; lbl_1_bss_8C8 belongs to the previous
// unit (its own static initializer fn_1_17E03C would need this file split at 0x17E03C).
// lbl_1_bss_8D0 / 8D4 are script objects: constructed by this unit's static initializer (fn_1_17E7F4)
static object lbl_1_bss_8D0;
static object lbl_1_bss_8D4;
#define lbl_1_bss_8D0 (*(OBJ**)&lbl_1_bss_8D0)
#define lbl_1_bss_8D4 (*(OBJ**)&lbl_1_bss_8D4)
static unsigned long lbl_1_bss_8D8;
static unsigned long lbl_1_bss_8DC;
static OBJ* lbl_1_bss_8C8;

class RS2_SafePlaceManager_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_vars;          // 0xC
    void* m_initVars;      // 0x10
    void* m_staticVars;    // 0x14
    long m_functionsInit;  // 0x18
    long m_publicInit;     // 0x1C
    long m_videoInit;      // 0x20
    long m_checkpointInit; // 0x24
    // own part ends at 0x28 (virtual Root starts there in a standalone object)
    RS2_SafePlaceManager_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_SafePlaceManager_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    // non-virtual members
    void RS2_SafePlaceManager_CheckVideo();
    long RS2_SafePlaceManager_Checkpoint_Init(SCR*);
    static void RS2_SafePlaceManager_Checkpoint_StaticInit();
    long RS2_SafePlaceManager_IsPlayerInSafePlace();
    void RS2_SafePlaceManager_VideoLoop();
    long RS2_SafePlaceManager_Video_Init(SCR*);
    void RS2_SafePlaceManager_Video_Play();
    static void RS2_SafePlaceManager_Video_StaticInit();
    void SafePlaceManager_CheckPlayerPresence();
    long SafePlaceManager_FirstInit(ViD_tt_Stock_&);
    long SafePlaceManager_Functions_Init(SCR*);
    static void SafePlaceManager_Functions_StaticInit();
    object SafePlaceManager_GetDoorTeleporter();
    long SafePlaceManager_GetTargetSafePlaceDoor();
    long SafePlaceManager_GetTargetSafePlace();
    long SafePlaceManager_GetType();
    long SafePlaceManager_IsPlayingVideo();
    long SafePlaceManager_LoadingState();
    long SafePlaceManager_OnDestroy(ViD_tt_Stock_&);
    long SafePlaceManager_OnUnapply(ViD_tt_Stock_&);
    void SafePlaceManager_PlayerTeleport();
    long SafePlaceManager_Public_Init(SCR*);
    static void SafePlaceManager_Public_StaticInit();
    void SafePlaceManager_SetLoadingState(long);
    void SafePlaceManager_SetPause();
    void SafePlaceManager_SetTargetSafePlaceDoor(unsigned long);
    void SafePlaceManager_SetTargetSafePlace(unsigned long);
    void SafePlaceManager_SetUnPause();
    void SafePlaceManager_SetVideoLevel(long);
    void SafePlaceManager_VideoTriggerEnd();
    static long TRIGGER_SafePlaceManager_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_SafePlaceManager_OnDestroy(void*, ViD_tt_Stock_&);
    static long TRIGGER_SafePlaceManager_OnUnapply(void*, ViD_tt_Stock_&);
};

// ---- constructor / destructor / init (callers first, so helpers are not inlined into them) ----

RS2_SafePlaceManager_libs::RS2_SafePlaceManager_libs(SCR* scr) {
    CheckPoint_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}
RS2_SafePlaceManager_libs::~RS2_SafePlaceManager_libs() {}

void RS2_SafePlaceManager_libs::StaticInit() {
    SafePlaceManager_Functions_StaticInit();
    SafePlaceManager_Public_StaticInit();
    RS2_SafePlaceManager_Video_StaticInit();
    RS2_SafePlaceManager_Checkpoint_StaticInit();
}

void RS2_SafePlaceManager_libs::Init(SCR* scr) {
    m_functionsInit = SafePlaceManager_Functions_Init(scr);
    m_publicInit = SafePlaceManager_Public_Init(scr);
    m_videoInit = RS2_SafePlaceManager_Video_Init(scr);
    m_checkpointInit = RS2_SafePlaceManager_Checkpoint_Init(scr);
}

// ---- trigger thunks (tail calls) ----

long RS2_SafePlaceManager_libs::TRIGGER_SafePlaceManager_FirstInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_SafePlaceManager_libs*)self)->SafePlaceManager_FirstInit(stk);
}
long RS2_SafePlaceManager_libs::TRIGGER_SafePlaceManager_OnDestroy(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_SafePlaceManager_libs*)self)->SafePlaceManager_OnDestroy(stk);
}
long RS2_SafePlaceManager_libs::TRIGGER_SafePlaceManager_OnUnapply(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_SafePlaceManager_libs*)self)->SafePlaceManager_OnUnapply(stk);
}

// ---- main per-frame logic ----

void RS2_SafePlaceManager_libs::RS2_SafePlaceManager_VideoLoop() {
    SCR2CPP_Context ctx(m_scr);
    if (((RS2_LoadingManager_libs*)UNIV_NATIVE(0x13e88))->RS2_LoadingManager_IsLoadingfinished() != 0) {
        if (RS2_SafePlaceManager_IsPlayerInSafePlace() != 0) {
            IV(0xa4) = SafePlaceManager_IsPlayingVideo();
            if (IV(0xa4) != 0) {
                IV(0xa8) = 0;
            }
            if (IV(0xa4) == 0 && IV(0xac) != 0) {
                SafePlaceManager_SetUnPause();
                SafePlaceManager_VideoTriggerEnd();
            }
            if (IV(0xac) == 0 && IV(0xa4) != 0) {
                SafePlaceManager_PlayerTeleport();
                SafePlaceManager_SetPause();
                ((RS2_WiideoMgr_libs*)SCR_go_GetNativeObject(OBJ_MDFGet_C(lbl_1_bss_8D4, 0, 0)))->WiideoMgr_SetCantBeInterrupted(0);
            }
            if (IV(0x4c) > -1 && IV(0xb0) != 0) {
                if (IV(0xa4) == 0 && *(long*)((char*)m_initVars + IV(0x4c) * 4 + 0x7c) == 0) {
                    RS2_SafePlaceManager_CheckVideo();
                }
            } else {
                if (IV(0x4c) > -1 && IV(0xa8) == 0 && IV(0xa4) == 0 && *(long*)((char*)m_initVars + IV(0x4c) * 4 + 0x7c) == 0) {
                    RS2_SafePlaceManager_Video_Play();
                }
            }
        }
    }
}

void RS2_SafePlaceManager_libs::RS2_SafePlaceManager_CheckVideo() {
    SCR2CPP_Context ctx(m_scr);
    OBJ* arr[5];
    arr[0] = 0;
    arr[1] = 0;
    arr[2] = 0;
    arr[3] = 0;
    arr[4] = 0;
    long n = ZDE_ZdeMdfGetAllOverlaps_C(*(ZDE**)((char*)m_vars + 0xc), arr, 5, 4);
    if (n > 0) {
        for (long i = 0; i < n; i++) {
            SCR* mdf = OBJ_MDFGet_C(arr[i], 0, 0);
            if (mdf != 0) {
                if (SCR_IsModel_C(mdf, lbl_1_bss_8DC) != 0 || SCR_IsModel_C(mdf, lbl_1_bss_8D8) != 0) {
                    if (IV(0x4c) >= 0) {
                        RS2_SafePlaceManager_Video_Play();
                    }
                }
            }
        }
    }
}

void RS2_SafePlaceManager_libs::RS2_SafePlaceManager_Video_Play() {
    SCR2CPP_Context ctx(m_scr);
    long idx = IV(0x4c);
    long e = *(long*)((char*)m_initVars + 0x24 + idx * 4) - 1;
    if (idx < 0 || e < 0) {
        return;
    }
    ((RS2_WiideoMgr_libs*)SCR_go_GetNativeObject(OBJ_MDFGet_C(lbl_1_bss_8D4, 0, 0)))->WiideoMgr_StartSpecificWiideo(6, e, 1, 1, 1);
    IV(0xa8) = 1;
    IV(0xb0) = 0;
}

long RS2_SafePlaceManager_libs::RS2_SafePlaceManager_IsPlayerInSafePlace() {
    SCR2CPP_Context ctx(m_scr);
    if (((RS2_Pawn_Player_libs*)UNIV_NATIVE(0x13e6c))->PawnPlr_GetCrossing() != 0) {
        return 0;
    }
    return 1;
}

void RS2_SafePlaceManager_libs::SafePlaceManager_VideoTriggerEnd() {
    SCR2CPP_Context ctx(m_scr);
    long o;
    long o4;
    long i;
    i = 0;
    o = 0;
    o4 = 0;
    for (; i < 10; i++, o += 0xe0, o4 += 4) {
        if (SCR_IsValidTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + o + 0xdc)) != 0) {
            if (IV(0x4c) == *(long*)((char*)m_initVars + o4 + 0xb4)) {
                SCR_CallTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + o + 0xdc));
            }
        }
    }
    long idx = IV(0x4c);
    *(long*)((char*)m_initVars + 0x7c + idx * 4) = 1;
    ((RS2_CheckPointMgr_libs*)UNIV_NATIVE(0x13ea0))->CheckPointMgr_SaveCheckPoint(ObjFromPtr(MDF_OwnerGet_C((MDF*)UNIV_PTR(0x13e6c))), 0, 4);
}

// ---- trigger-driven functions ----

long RS2_SafePlaceManager_libs::SafePlaceManager_OnDestroy(ViD_tt_Stock_& stk) {
    {
        SCR2CPP_Context ctx(m_scr);
        ((RS2_PlayerController_libs*)UNIV_NATIVE(0x13e70))->PC_SetShootAbility(1);
        ((RS2_PlayerController_libs*)UNIV_NATIVE(0x13e70))->PC_SetSlashAbility(1);
    }
    return 1;
}

long RS2_SafePlaceManager_libs::SafePlaceManager_OnUnapply(ViD_tt_Stock_& stk) {
    {
        SCR2CPP_Context ctx(m_scr);
        ((RS2_PlayerController_libs*)UNIV_NATIVE(0x13e70))->PC_SetShootAbility(1);
        ((RS2_PlayerController_libs*)UNIV_NATIVE(0x13e70))->PC_SetSlashAbility(1);
    }
    return 1;
}

long RS2_SafePlaceManager_libs::SafePlaceManager_FirstInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    SCR_tt_Signal_ sig1;
    SCR_tt_Signal_ sig2;
    ((long (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(&sig1, m_scr, (char*)"SafePlaceManager_OnDestroy", &RS2_SafePlaceManager_libs::TRIGGER_SafePlaceManager_OnDestroy);
    SCR_CBAdd_C(m_scr, 0xdffff, &sig1);
    ((long (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(&sig2, m_scr, (char*)"SafePlaceManager_OnUnapply", &RS2_SafePlaceManager_libs::TRIGGER_SafePlaceManager_OnUnapply);
    SCR_CBAdd_C(m_scr, 0x15ffff, &sig2);
    return 1;
}

// ---- simple accessors ----

long RS2_SafePlaceManager_libs::SafePlaceManager_GetType() {
    SCR2CPP_Context ctx(m_scr);
    return IV(0x1c);
}

void RS2_SafePlaceManager_libs::SafePlaceManager_SetVideoLevel(long lvl) {
    SCR2CPP_Context ctx(m_scr);
    if (IV(0x4c) <= lvl) {
        IV(0xb0) = 1;
    }
    IV(0x4c) = lvl;
}

object RS2_SafePlaceManager_libs::SafePlaceManager_GetDoorTeleporter() {
    SCR2CPP_Context ctx(m_scr);
    return *(object*)((char*)m_initVars + 0x20);
}

void RS2_SafePlaceManager_libs::SafePlaceManager_SetTargetSafePlace(unsigned long v) {
    SCR2CPP_Context ctx(m_scr);
    *(unsigned long*)m_vars = v;
}

long RS2_SafePlaceManager_libs::SafePlaceManager_GetTargetSafePlace() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)m_vars;
}

void RS2_SafePlaceManager_libs::SafePlaceManager_SetTargetSafePlaceDoor(unsigned long v) {
    SCR2CPP_Context ctx(m_scr);
    *((unsigned long*)m_vars + 1) = v;
}

long RS2_SafePlaceManager_libs::SafePlaceManager_GetTargetSafePlaceDoor() {
    SCR2CPP_Context ctx(m_scr);
    return *((long*)m_vars + 1);
}

long RS2_SafePlaceManager_libs::SafePlaceManager_LoadingState() {
    SCR2CPP_Context ctx(m_scr);
    return *((long*)m_vars + 2);
}

void RS2_SafePlaceManager_libs::SafePlaceManager_SetLoadingState(long v) {
    SCR2CPP_Context ctx(m_scr);
    *((long*)m_vars + 2) = v;
}

void RS2_SafePlaceManager_libs::SafePlaceManager_CheckPlayerPresence() {
    SCR2CPP_Context ctx(m_scr);
    MTH_tt_Vector3 pos;
    OBJ_PosGet_C(lbl_1_bss_8C8, &pos);
    if (ZDE_ZdePosOverlap_C(*(ZDE**)((char*)m_vars + 0xc), &pos) != 0) {
        if (IV(0x78) != 0) {
            ((RS2_PlayerController_libs*)UNIV_NATIVE(0x13e70))->PC_SetShootAbility(0);
            ((RS2_PlayerController_libs*)UNIV_NATIVE(0x13e70))->PC_SetSlashAbility(0);
        }
        return;
    } else {
        ((RS2_PlayerController_libs*)UNIV_NATIVE(0x13e70))->PC_SetShootAbility(1);
        ((RS2_PlayerController_libs*)UNIV_NATIVE(0x13e70))->PC_SetSlashAbility(1);
    }
}

void RS2_SafePlaceManager_libs::SafePlaceManager_PlayerTeleport() {
    SCR2CPP_Context ctx(m_scr);
    ViD_tt_Stock_ stk;
    vector p;
    vector s;
    if (IV(0x4c) != -1) {
        if (*(OBJ**)((char*)m_initVars + 0x50 + IV(0x4c) * 4) != 0) {
            SCR_ResetStock_C(&stk);
            OBJ_PosGet_C(*(OBJ**)((char*)m_initVars + 0x50 + IV(0x4c) * 4), &p);
            *(vector*)((char*)&stk + 0x50) = p;
            OBJ_SightGet_C(*(OBJ**)((char*)m_initVars + 0x50 + IV(0x4c) * 4), &s);
            *(vector*)((char*)&stk + 0x5c) = s;
            ((RS2_Pawn_Player_libs*)UNIV_NATIVE(0x13e6c))->PawnPlr_Teleport(stk);
        }
    }
}

void RS2_SafePlaceManager_libs::SafePlaceManager_SetPause() {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_Menu_libs*)UNIV_NATIVE(0x13e80))->Menu_Enable(0);
    OBJ_ControlSet_C(lbl_1_bss_8D0, 0, 0x8000);
    OBJ_ControlSet_C(MDF_OwnerGet_C((MDF*)m_scr), 0x8000, 0);
    Global_Pause(m_scr, *(object*)&m_obj, 1, 1);
    IV(0xac) = 1;
}

long RS2_SafePlaceManager_libs::SafePlaceManager_IsPlayingVideo() {
    SCR2CPP_Context ctx(m_scr);
    long rv = ((RS2_WiideoMgr_libs*)SCR_go_GetNativeObject(OBJ_MDFGet_C(lbl_1_bss_8D4, 0, 0)))->WiideoMgr_IsPlayingVideo();
    return rv;
}

void RS2_SafePlaceManager_libs::SafePlaceManager_SetUnPause() {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_Menu_libs*)UNIV_NATIVE(0x13e80))->Menu_Enable(1);
    OBJ_ControlSet_C(lbl_1_bss_8D0, 0x8000, 0);
    ((RS2_PlayerController_libs*)UNIV_NATIVE(0x13e70))->PC_Reset();
    Global_UnPause(m_scr, *(object*)&m_obj, 1, 1);
    IV(0xac) = 0;
}

// ---- static init (defined after their callers) ----

void RS2_SafePlaceManager_libs::SafePlaceManager_Functions_StaticInit() {
    lbl_1_bss_8C8 = (OBJ*)LOA_pt_KeySearchRealAddress(0x1000014e, 0);
}

long RS2_SafePlaceManager_libs::SafePlaceManager_Functions_Init(SCR* scr) {
    return 0;
}

void RS2_SafePlaceManager_libs::SafePlaceManager_Public_StaticInit() {}

long RS2_SafePlaceManager_libs::SafePlaceManager_Public_Init(SCR* scr) {
    return 0;
}

void RS2_SafePlaceManager_libs::RS2_SafePlaceManager_Video_StaticInit() {
    lbl_1_bss_8DC = 0x10000136;
    lbl_1_bss_8D8 = 0x10000066;
    lbl_1_bss_8D4 = (OBJ*)LOA_pt_KeySearchRealAddress(0x4d315097, 0);
    lbl_1_bss_8D0 = (OBJ*)LOA_pt_KeySearchRealAddress(0x0b301ef0, 0);
}

long RS2_SafePlaceManager_libs::RS2_SafePlaceManager_Video_Init(SCR* scr) {
    return 0;
}

void RS2_SafePlaceManager_libs::Actor_CheckpointExchange(long* data, long mode) {
    SCR2CPP_Context ctx(m_scr);
    if (mode != 0) {
        for (long i = 0; i < 10; i++) {
            *(long*)((char*)m_initVars + 0x7c + i * 4) = (*data >> (31 - i)) & 1;
        }
    } else {
        for (long i = 0; i < 10; i++) {
            *data = *data | ((*(long*)((char*)m_initVars + i * 4 + 0x7c) & 1) << (31 - i));
        }
    }
}

long RS2_SafePlaceManager_libs::Actor_CheckpointPersistancy() {
    {
        SCR2CPP_Context ctx(m_scr);
    }
    return 4;
}

void RS2_SafePlaceManager_libs::RS2_SafePlaceManager_Checkpoint_StaticInit() {}

long RS2_SafePlaceManager_libs::RS2_SafePlaceManager_Checkpoint_Init(SCR* scr) {
    return 0;
}
