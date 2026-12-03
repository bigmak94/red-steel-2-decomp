#include "ai2cpp/interfaces.h"

struct ViD_tt_Stock_;
struct FightSituation_libs {
    void FightSituation_RegisterAsCliffNotifier(object o);
    void FightSituation_UnregisterAsCliffNotifier(object o);
};
struct RS2_EnemyManager_libs {
    long EnemyManager_GetEnemyActiveCount();
    object EnemyManager_GetEnemyActive(long i);
};
struct ObjFromHandle : object {
    ObjFromHandle(long h) { m_handle = (void*)h; }
};
long SCR_ObjMe_C();
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }
long OBJ_IsDying_C(OBJ* o);
void* SCR_go_GetNativeObject(SCR* scr);
void* OBJ_MDFGet_C(OBJ* o, long a, long b);

class RS2_CliffNotifier_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_CliffNotifier_Functions_Init_14;   // 0x14
    // own part ends at 0x18 (virtual Root starts there in a standalone object)
    RS2_CliffNotifier_libs(SCR* scr);
    virtual ~RS2_CliffNotifier_libs();
    long CliffNotifier_OnDestroy(ViD_tt_Stock_& stk);
    static long TRIGGER_CliffNotifier_OnDestroy(void* self, ViD_tt_Stock_& stk);
    static void CliffNotifier_Functions_StaticInit();
    void* CliffNotifier_Functions_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

// CliffNotifier_OnDestroy__22RS2_CliffNotifier_libsFR13ViD_tt_Stock_
long RS2_CliffNotifier_libs::CliffNotifier_OnDestroy(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 10; i++) {
        void* o = ((void**)m_initVars)[i + 1];
        if (o) {
            if (!OBJ_IsDying_C((OBJ*)o)) {
                ((FightSituation_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)((void**)m_initVars)[i + 1], 0, 0)))
                    ->FightSituation_UnregisterAsCliffNotifier(ObjMe());
            }
        } else {
            i = 10;
        }
    }
    return 1;
}

// TRIGGER_CliffNotifier_OnDestroy__22RS2_CliffNotifier_libsFPvR13ViD_tt_Stock_
long RS2_CliffNotifier_libs::TRIGGER_CliffNotifier_OnDestroy(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_CliffNotifier_libs*)self)->CliffNotifier_OnDestroy(stk);
}

// __ct__22RS2_CliffNotifier_libsFP3SCR
RS2_CliffNotifier_libs::RS2_CliffNotifier_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_CliffNotifier_Functions_Init_14 = CliffNotifier_Functions_Init(scr);
}

// __dt__22RS2_CliffNotifier_libsFv
RS2_CliffNotifier_libs::~RS2_CliffNotifier_libs() {}

// StaticInit__22RS2_CliffNotifier_libsFv
void RS2_CliffNotifier_libs::StaticInit() { CliffNotifier_Functions_StaticInit(); }

// Init__22RS2_CliffNotifier_libsFP3SCR
void RS2_CliffNotifier_libs::Init(SCR* scr) {
    m_CliffNotifier_Functions_Init_14 = CliffNotifier_Functions_Init(scr);
}

// CliffNotifier_Functions_StaticInit__22RS2_CliffNotifier_libsFv
void RS2_CliffNotifier_libs::CliffNotifier_Functions_StaticInit() {}

// CliffNotifier_Functions_Init__22RS2_CliffNotifier_libsFP3SCR
void* RS2_CliffNotifier_libs::CliffNotifier_Functions_Init(SCR* scr) { return 0; }
