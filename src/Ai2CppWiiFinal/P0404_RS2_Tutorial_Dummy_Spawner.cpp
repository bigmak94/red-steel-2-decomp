#include "ai2cpp/interfaces.h"

long SCR_i_GetMetaLabel();
void SCR_SetMetaLabel(long);
void SCR_TrackCurStop_C();
void* LOA_pt_KeySearchRealAddress(unsigned long, unsigned long);
unsigned long OBJ_KeyGet_C(OBJ* o);
OBJ* OBJ_MDFGet_C(OBJ* obj, long a, long b);
void* SCR_go_GetNativeObject(SCR* scr);

struct RS2_TM_ObjRef {
    unsigned long h;
    RS2_TM_ObjRef() {}
    RS2_TM_ObjRef(const RS2_TM_ObjRef& o) { h = o.h; }
};
class RS2_TutorialManager_libs {
public:
    RS2_TM_ObjRef RS2_TutorialManager_GetTrainingDummy();
    void RS2_TutorialManager_SetDummyPos(unsigned long key);
};

class RS2_Tutorial_Dummy_Spawner_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;        // 0x8
    void* m_initVars;    // 0xC
    void* m_staticVars;  // 0x10
    RS2_Tutorial_Dummy_Spawner_libs(SCR* scr);
    virtual ~RS2_Tutorial_Dummy_Spawner_libs();
    static void StaticInit();
    void Init(SCR* scr);
};

#pragma warning off (10184)   // Cast_*_LIB overrides are bare blr
class RS2_Tutorial_Dummy_Spawner : public RS2_Tutorial_Dummy_Spawner_libs {
public:
    void* m_vars;        // 0x14
    void* m_initVars;    // 0x18
    void* m_staticVars;  // 0x1C
    RS2_Tutorial_Dummy_Spawner(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB() {}
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() {}
    virtual Message_LIB* Cast_Message_LIB() {}
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Quest_LIB* Cast_Quest_LIB() {}
    virtual ~RS2_Tutorial_Dummy_Spawner();
    static RS2_Tutorial_Dummy_Spawner* Create(SCR* scr);
    static long TRACK_RS2_Tutorial_Dummy_Spawner_Init(void* self, unsigned long);
    long _RS2_Tutorial_Dummy_Spawner_Init();
};
#pragma warning on (10184)

object lbl_1_bss_1000;  // constructed by this unit's static initializer (fn_1_269428)
#define lbl_1_bss_1000 (*(OBJ**)&lbl_1_bss_1000)

// _RS2_Tutorial_Dummy_Spawner_Init__26RS2_Tutorial_Dummy_SpawnerFv
long RS2_Tutorial_Dummy_Spawner::_RS2_Tutorial_Dummy_Spawner_Init() {
    if (SCR_i_GetMetaLabel() != 1) SCR_SetMetaLabel(1);
    long n = 0;
    while (SCR_i_GetMetaLabel() != 0) {
        if (n++ != 0) return 1;
        while (n-- != 0) {
            RS2_TM_ObjRef d = ((RS2_TutorialManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(lbl_1_bss_1000, 0, 0)))->RS2_TutorialManager_GetTrainingDummy();
            if (d.h == 0) continue;
            SCR_SetMetaLabel(0);
            break;
        }
    }
    OBJ* o = lbl_1_bss_1000;
    unsigned long key = OBJ_KeyGet_C(m_obj);
    ((RS2_TutorialManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(o, 0, 0)))->RS2_TutorialManager_SetDummyPos(key);
    SCR_TrackCurStop_C();
    return 2;
}

// TRACK_RS2_Tutorial_Dummy_Spawner_Init__26RS2_Tutorial_Dummy_SpawnerFPvUl
long RS2_Tutorial_Dummy_Spawner::TRACK_RS2_Tutorial_Dummy_Spawner_Init(void* self, unsigned long) {
    return ((RS2_Tutorial_Dummy_Spawner*)self)->_RS2_Tutorial_Dummy_Spawner_Init();
}

// __ct__26RS2_Tutorial_Dummy_SpawnerFP3SCR
RS2_Tutorial_Dummy_Spawner::RS2_Tutorial_Dummy_Spawner(SCR* scr) : RS2_Tutorial_Dummy_Spawner_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__26RS2_Tutorial_Dummy_SpawnerFv
RS2_Tutorial_Dummy_Spawner::~RS2_Tutorial_Dummy_Spawner() {}

// Create__26RS2_Tutorial_Dummy_SpawnerFP3SCR
RS2_Tutorial_Dummy_Spawner* RS2_Tutorial_Dummy_Spawner::Create(SCR* scr) {
    return new RS2_Tutorial_Dummy_Spawner(scr);
}

// StaticInit__26RS2_Tutorial_Dummy_SpawnerFv
void RS2_Tutorial_Dummy_Spawner::StaticInit() {
    RS2_Tutorial_Dummy_Spawner_libs::StaticInit();
    lbl_1_bss_1000 = (OBJ*)LOA_pt_KeySearchRealAddress(0x7e305cce, 0);
}

// Init__26RS2_Tutorial_Dummy_SpawnerFP3SCR
void RS2_Tutorial_Dummy_Spawner::Init(SCR* scr) {}
