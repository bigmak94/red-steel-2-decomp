#include "ai2cpp/interfaces.h"
#include "ai2cpp/vector_ops.h"

struct MDF;
object lbl_1_bss_A60;  // constructed by this unit's static initializer (fn_1_1BE65C)
#define lbl_1_bss_A60 (*(void**)&lbl_1_bss_A60)
void* LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);

void* OBJ_MDFGet_C(OBJ* o, long a, long b);
void* SCR_go_GetNativeObject(SCR* scr);
char* SCR_go_GetUniverseInit();
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_PosSetCut_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightSet_C(OBJ* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
OBJ* MDF_OwnerGet_C(MDF* m);
long SCR_IsValidTrigger_C(SCR_tt_Trigger_* t);
void SCR_CallTrigger_C(SCR_tt_Trigger_* t);
void SCR_TrackCurStop_C();
void OBJ_ControlApplySet_C(OBJ* o, long v);

class RS2_WiideoMgr_libs {
public:
    long WiideoMgr_IsPlayingVideo();
    long WiideoMgr_GetRunningVideoIndex();
};
class RS2_EnemyManager_libs {
public:
    object EnemyManager_GetFirstEnemyActiveFromType(long t);
};
class RS2_Pawn_Player_libs {
public:
    void PawnPlr_Reset();
};

// Init vars of the teleporter (model m_initVars).
struct BVT_IV {
    long m_idx;        // 0x0
    long m_active;     // 0x4
    OBJ* m_obj8;       // 0x8
    OBJ* m_obj12;      // 0xC
    char m_trig[0xE0]; // 0x10 SCR_tt_Trigger_
    long m_enemyType;  // 0xF0
    long m_flagF4;     // 0xF4
};

class RS2_BossVideoTeleporter_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_BossVideoTeleporter_Functions_Init_14;   // 0x14
    RS2_BossVideoTeleporter_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_BossVideoTeleporter_libs();
    long BossVideoTeleporter_Functions_Init(SCR*);
    void BossVideoTeleporter_Functions_MyFunction();
    static void BossVideoTeleporter_Functions_StaticInit();
};

class RS2_BossVideoTeleporter : public RS2_BossVideoTeleporter_libs {
public:
    void* m_vars;   // 0x18
    void* m_initVars;   // 0x1C
    void* m_staticVars;   // 0x20
    RS2_BossVideoTeleporter(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_BossVideoTeleporter();
    static RS2_BossVideoTeleporter* Create(SCR*);
    static long TRACK_BossVideoTeleporter_Loop(void*, unsigned long);
    long _BossVideoTeleporter_Loop();
};

// BossVideoTeleporter_Functions_MyFunction__28RS2_BossVideoTeleporter_libsFv
void RS2_BossVideoTeleporter_libs::BossVideoTeleporter_Functions_MyFunction() {
    SCR2CPP_Context ctx(m_scr);
}

// BossVideoTeleporter_Functions_StaticInit__28RS2_BossVideoTeleporter_libsFv
#pragma dont_inline on
void RS2_BossVideoTeleporter_libs::BossVideoTeleporter_Functions_StaticInit() {}
#pragma dont_inline off

// BossVideoTeleporter_Functions_Init__28RS2_BossVideoTeleporter_libsFP3SCR
#pragma dont_inline on
long RS2_BossVideoTeleporter_libs::BossVideoTeleporter_Functions_Init(SCR*) {
    return 0;
}
#pragma dont_inline off

// __ct__28RS2_BossVideoTeleporter_libsFP3SCR
RS2_BossVideoTeleporter_libs::RS2_BossVideoTeleporter_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_BossVideoTeleporter_Functions_Init_14 = (void*)BossVideoTeleporter_Functions_Init(scr);
}

// Init__28RS2_BossVideoTeleporter_libsFP3SCR
void RS2_BossVideoTeleporter_libs::Init(SCR* scr) {
    m_BossVideoTeleporter_Functions_Init_14 = (void*)BossVideoTeleporter_Functions_Init(scr);
}

// _BossVideoTeleporter_Loop__23RS2_BossVideoTeleporterFv
long RS2_BossVideoTeleporter::_BossVideoTeleporter_Loop() {
    long playing = ((RS2_WiideoMgr_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_A60, 0, 0)))->WiideoMgr_IsPlayingVideo();
    if (playing) {
        if (((BVT_IV*)m_initVars)->m_idx == ((RS2_WiideoMgr_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_A60, 0, 0)))->WiideoMgr_GetRunningVideoIndex()) {
            ((BVT_IV*)m_initVars)->m_flagF4 = 1;
        }
    }
    if (((BVT_IV*)m_initVars)->m_flagF4 != 0 && ((BVT_IV*)m_initVars)->m_active != 0 && playing != 0) {
        if (((BVT_IV*)m_initVars)->m_obj12 != 0) {
            object e = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)(SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_GetFirstEnemyActiveFromType(((BVT_IV*)m_initVars)->m_enemyType);
            if (e.m_handle != 0) {
                vector p;
                vector sg;
                OBJ_PosGet_C(((BVT_IV*)m_initVars)->m_obj12, &p);
                OBJ_PosSetCut_C((OBJ*)e.m_handle, &p);
                vector up(0.0f, 0.0f, 1.0f);
                OBJ_SightGet_C(((BVT_IV*)m_initVars)->m_obj12, &sg);
                OBJ_SightSet_C((OBJ*)e.m_handle, &sg, &up);
            }
        }
        if (((BVT_IV*)m_initVars)->m_obj8 != 0) {
            vector p2;
            vector sg2;
            OBJ_PosGet_C(((BVT_IV*)m_initVars)->m_obj8, &p2);
            OBJ_PosSetCut_C(MDF_OwnerGet_C(*(MDF**)(SCR_go_GetUniverseInit() + 0x13e6c)), &p2);
            vector up2(0.0f, 0.0f, 1.0f);
            OBJ_SightGet_C(((BVT_IV*)m_initVars)->m_obj8, &sg2);
            OBJ_SightSet_C(MDF_OwnerGet_C(*(MDF**)(SCR_go_GetUniverseInit() + 0x13e6c)), &sg2, &up2);
            ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)(SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_Reset();
        }
        if (SCR_IsValidTrigger_C((SCR_tt_Trigger_*)((BVT_IV*)m_initVars)->m_trig)) {
            SCR_CallTrigger_C((SCR_tt_Trigger_*)((BVT_IV*)m_initVars)->m_trig);
        }
        ((BVT_IV*)m_initVars)->m_flagF4 = 0;
        SCR_TrackCurStop_C();
        OBJ_ControlApplySet_C((OBJ*)m_obj, 0);
    } else {
        if (((BVT_IV*)m_initVars)->m_flagF4 != 0 && ((BVT_IV*)m_initVars)->m_active == 0 && playing == 0) {
            if (((BVT_IV*)m_initVars)->m_obj12 != 0) {
                object e2 = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(*(SCR**)(SCR_go_GetUniverseInit() + 0x13e7c)))->EnemyManager_GetFirstEnemyActiveFromType(((BVT_IV*)m_initVars)->m_enemyType);
                if (e2.m_handle != 0) {
                    vector p3;
                    vector sg3;
                    OBJ_PosGet_C(((BVT_IV*)m_initVars)->m_obj12, &p3);
                    OBJ_PosSetCut_C((OBJ*)e2.m_handle, &p3);
                    vector up3(0.0f, 0.0f, 1.0f);
                    OBJ_SightGet_C(((BVT_IV*)m_initVars)->m_obj12, &sg3);
                    OBJ_SightSet_C((OBJ*)e2.m_handle, &sg3, &up3);
                }
            }
            if (((BVT_IV*)m_initVars)->m_obj8 != 0) {
                vector p4;
                vector sg4;
                OBJ_PosGet_C(((BVT_IV*)m_initVars)->m_obj8, &p4);
                OBJ_PosSetCut_C(MDF_OwnerGet_C(*(MDF**)(SCR_go_GetUniverseInit() + 0x13e6c)), &p4);
                vector up4(0.0f, 0.0f, 1.0f);
                OBJ_SightGet_C(((BVT_IV*)m_initVars)->m_obj8, &sg4);
                OBJ_SightSet_C(MDF_OwnerGet_C(*(MDF**)(SCR_go_GetUniverseInit() + 0x13e6c)), &sg4, &up4);
                ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)(SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_Reset();
            }
            if (SCR_IsValidTrigger_C((SCR_tt_Trigger_*)((BVT_IV*)m_initVars)->m_trig)) {
                SCR_CallTrigger_C((SCR_tt_Trigger_*)((BVT_IV*)m_initVars)->m_trig);
            }
            ((BVT_IV*)m_initVars)->m_flagF4 = 0;
            SCR_TrackCurStop_C();
            OBJ_ControlApplySet_C((OBJ*)m_obj, 0);
        }
    }
    return 2;
}

// TRACK_BossVideoTeleporter_Loop__23RS2_BossVideoTeleporterFPvUl
long RS2_BossVideoTeleporter::TRACK_BossVideoTeleporter_Loop(void* self, unsigned long) {
    return ((RS2_BossVideoTeleporter*)self)->_BossVideoTeleporter_Loop();
}

// __ct__23RS2_BossVideoTeleporterFP3SCR
RS2_BossVideoTeleporter::RS2_BossVideoTeleporter(SCR* scr) : RS2_BossVideoTeleporter_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__23RS2_BossVideoTeleporterFv
RS2_BossVideoTeleporter::~RS2_BossVideoTeleporter() {}

// Create__23RS2_BossVideoTeleporterFP3SCR
RS2_BossVideoTeleporter* RS2_BossVideoTeleporter::Create(SCR* scr) {
    return new RS2_BossVideoTeleporter(scr);
}

// StaticInit__23RS2_BossVideoTeleporterFv
void RS2_BossVideoTeleporter::StaticInit() {
    RS2_BossVideoTeleporter_libs::StaticInit();
    lbl_1_bss_A60 = LOA_pt_KeySearchRealAddress(0x4d315097, 0);
}

// StaticInit__28RS2_BossVideoTeleporter_libsFv
void RS2_BossVideoTeleporter_libs::StaticInit() {
    BossVideoTeleporter_Functions_StaticInit();
}

// __dt__28RS2_BossVideoTeleporter_libsFv
#pragma dont_inline on
RS2_BossVideoTeleporter_libs::~RS2_BossVideoTeleporter_libs() {}
#pragma dont_inline off

// Init__23RS2_BossVideoTeleporterFP3SCR
void RS2_BossVideoTeleporter::Init(SCR* scr) {}

// Cast_*_LIB__23RS2_BossVideoTeleporterFv
#pragma warning off (10184)
Quest_LIB* RS2_BossVideoTeleporter::Cast_Quest_LIB() {}
Ingredient_LIB* RS2_BossVideoTeleporter::Cast_Ingredient_LIB() {}
Message_LIB* RS2_BossVideoTeleporter::Cast_Message_LIB() {}
CheckPoint_LIB* RS2_BossVideoTeleporter::Cast_CheckPoint_LIB() {}
Damage_LIB* RS2_BossVideoTeleporter::Cast_Damage_LIB() {}
#pragma warning reset (10184)
