#include "ai2cpp/interfaces.h"

struct ViD_tt_Stock_;
struct SCR_tt_Function_;
struct SCR_tt_Signal_ { long a, b, c; char pad[0x54 - 12]; };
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
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
long ZDE_ZdePosOverlap_C(ZDE* z, MTH_tt_Vector3* p);
float MTH_VecDotProduct_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
long SCR_CBAdd_C(SCR* scr, long n, SCR_tt_Signal_* sig);
void SCR_TrackCurChange_C(SCR_tt_Function_* f);
void OBJ_ControlApplySet_C(OBJ* o, long v);
void SCR_CreateSignal(SCR* scr, char* name, long (*fn)(void*, ViD_tt_Stock_&));
void* SCR_go_GetUniverseInit();
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);
extern void* lbl_1_bss_3B8;

class RS2_CliffNotifier_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_CliffNotifier_Functions_Init_14;   // 0x14
    RS2_CliffNotifier_libs(SCR* scr);
    virtual ~RS2_CliffNotifier_libs();
    long CliffNotifier_OnDestroy(ViD_tt_Stock_& stk);
    static long TRIGGER_CliffNotifier_OnDestroy(void* self, ViD_tt_Stock_& stk);
    static void CliffNotifier_Functions_StaticInit();
    void* CliffNotifier_Functions_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

class RS2_CliffNotifier : public RS2_CliffNotifier_libs {
public:
    void* m_vars;   // 0x18
    void* m_initVars;   // 0x1C
    void* m_staticVars;   // 0x20
    RS2_CliffNotifier(SCR* scr);
    virtual ~RS2_CliffNotifier();
    static RS2_CliffNotifier* Create(SCR* scr);
    long _CliffNotifier_Init();
    long _CliffNotifier_Loop();
    static long TRACK_CliffNotifier_Init(void* self, unsigned long);
    static long TRACK_CliffNotifier_Loop(void* self, unsigned long);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB() {}
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() {}
    virtual Message_LIB* Cast_Message_LIB() {}
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Quest_LIB* Cast_Quest_LIB() {}
};

// NONMATCHING: 99% stack frame is 0x30 in ours vs 0x70 in the original (unknown extra locals)
long RS2_CliffNotifier::_CliffNotifier_Init() {
    ((void**)m_initVars)[12] = OBJ_MDFGet_C(m_obj, 0x13, 0);
    for (long i = 0; i < 10; i++) {
        void* el = ((void**)m_initVars)[i + 1];
        if (el) {
            if (OBJ_MDFGet_C((OBJ*)el, 0, 0)) {
                ((FightSituation_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)((void**)m_initVars)[i + 1], 0, 0)))
                    ->FightSituation_RegisterAsCliffNotifier(ObjMe());
            } else {
                ((long*)m_vars)[0] = 0;
                i = 10;
            }
        } else {
            i = 10;
        }
    }
    if (((long*)m_vars)[0] != 0) {
        OBJ_ControlApplySet_C(m_obj, 0);
        SCR_tt_Signal_ sig;
        ((long (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(
            &sig, m_scr, "CliffNotifier_OnDestroy", &RS2_CliffNotifier_libs::TRIGGER_CliffNotifier_OnDestroy);
        SCR_CBAdd_C(m_scr, 0xDFFFF, &sig);
        SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_3B8);
    }
    return 2;
}

// Layout-only view of RS2_Enemy_libs: the Cast_* slots, then dummies up to the vtable slot at 0x4E0 (Enemy_NotifyNearCliff)
struct RS2_Enemy_vt_stub : public SCR2CPP_BaseModel {
    virtual void vt7(); virtual void vt8(); virtual void vt9(); virtual void vt10(); virtual void vt11(); virtual void vt12(); virtual void vt13(); virtual void vt14(); virtual void vt15(); virtual void vt16();
    virtual void vt17(); virtual void vt18(); virtual void vt19(); virtual void vt20(); virtual void vt21(); virtual void vt22(); virtual void vt23(); virtual void vt24(); virtual void vt25(); virtual void vt26();
    virtual void vt27(); virtual void vt28(); virtual void vt29(); virtual void vt30(); virtual void vt31(); virtual void vt32(); virtual void vt33(); virtual void vt34(); virtual void vt35(); virtual void vt36();
    virtual void vt37(); virtual void vt38(); virtual void vt39(); virtual void vt40(); virtual void vt41(); virtual void vt42(); virtual void vt43(); virtual void vt44(); virtual void vt45(); virtual void vt46();
    virtual void vt47(); virtual void vt48(); virtual void vt49(); virtual void vt50(); virtual void vt51(); virtual void vt52(); virtual void vt53(); virtual void vt54(); virtual void vt55(); virtual void vt56();
    virtual void vt57(); virtual void vt58(); virtual void vt59(); virtual void vt60(); virtual void vt61(); virtual void vt62(); virtual void vt63(); virtual void vt64(); virtual void vt65(); virtual void vt66();
    virtual void vt67(); virtual void vt68(); virtual void vt69(); virtual void vt70(); virtual void vt71(); virtual void vt72(); virtual void vt73(); virtual void vt74(); virtual void vt75(); virtual void vt76();
    virtual void vt77(); virtual void vt78(); virtual void vt79(); virtual void vt80(); virtual void vt81(); virtual void vt82(); virtual void vt83(); virtual void vt84(); virtual void vt85(); virtual void vt86();
    virtual void vt87(); virtual void vt88(); virtual void vt89(); virtual void vt90(); virtual void vt91(); virtual void vt92(); virtual void vt93(); virtual void vt94(); virtual void vt95(); virtual void vt96();
    virtual void vt97(); virtual void vt98(); virtual void vt99(); virtual void vt100(); virtual void vt101(); virtual void vt102(); virtual void vt103(); virtual void vt104(); virtual void vt105(); virtual void vt106();
    virtual void vt107(); virtual void vt108(); virtual void vt109(); virtual void vt110(); virtual void vt111(); virtual void vt112(); virtual void vt113(); virtual void vt114(); virtual void vt115(); virtual void vt116();
    virtual void vt117(); virtual void vt118(); virtual void vt119(); virtual void vt120(); virtual void vt121(); virtual void vt122(); virtual void vt123(); virtual void vt124(); virtual void vt125(); virtual void vt126();
    virtual void vt127(); virtual void vt128(); virtual void vt129(); virtual void vt130(); virtual void vt131(); virtual void vt132(); virtual void vt133(); virtual void vt134(); virtual void vt135(); virtual void vt136();
    virtual void vt137(); virtual void vt138(); virtual void vt139(); virtual void vt140(); virtual void vt141(); virtual void vt142(); virtual void vt143(); virtual void vt144(); virtual void vt145(); virtual void vt146();
    virtual void vt147(); virtual void vt148(); virtual void vt149(); virtual void vt150(); virtual void vt151(); virtual void vt152(); virtual void vt153(); virtual void vt154(); virtual void vt155(); virtual void vt156();
    virtual void vt157(); virtual void vt158(); virtual void vt159(); virtual void vt160(); virtual void vt161(); virtual void vt162(); virtual void vt163(); virtual void vt164(); virtual void vt165(); virtual void vt166();
    virtual void vt167(); virtual void vt168(); virtual void vt169(); virtual void vt170(); virtual void vt171(); virtual void vt172(); virtual void vt173(); virtual void vt174(); virtual void vt175(); virtual void vt176();
    virtual void vt177(); virtual void vt178(); virtual void vt179(); virtual void vt180(); virtual void vt181(); virtual void vt182(); virtual void vt183(); virtual void vt184(); virtual void vt185(); virtual void vt186();
    virtual void vt187(); virtual void vt188(); virtual void vt189(); virtual void vt190(); virtual void vt191(); virtual void vt192(); virtual void vt193(); virtual void vt194(); virtual void vt195(); virtual void vt196();
    virtual void vt197(); virtual void vt198(); virtual void vt199(); virtual void vt200(); virtual void vt201(); virtual void vt202(); virtual void vt203(); virtual void vt204(); virtual void vt205(); virtual void vt206();
    virtual void vt207(); virtual void vt208(); virtual void vt209(); virtual void vt210(); virtual void vt211(); virtual void vt212(); virtual void vt213(); virtual void vt214(); virtual void vt215(); virtual void vt216();
    virtual void vt217(); virtual void vt218(); virtual void vt219(); virtual void vt220(); virtual void vt221(); virtual void vt222(); virtual void vt223(); virtual void vt224(); virtual void vt225(); virtual void vt226();
    virtual void vt227(); virtual void vt228(); virtual void vt229(); virtual void vt230(); virtual void vt231(); virtual void vt232(); virtual void vt233(); virtual void vt234(); virtual void vt235(); virtual void vt236();
    virtual void vt237(); virtual void vt238(); virtual void vt239(); virtual void vt240(); virtual void vt241(); virtual void vt242(); virtual void vt243(); virtual void vt244(); virtual void vt245(); virtual void vt246();
    virtual void vt247(); virtual void vt248(); virtual void vt249(); virtual void vt250(); virtual void vt251(); virtual void vt252(); virtual void vt253(); virtual void vt254(); virtual void vt255(); virtual void vt256();
    virtual void vt257(); virtual void vt258(); virtual void vt259(); virtual void vt260(); virtual void vt261(); virtual void vt262(); virtual void vt263(); virtual void vt264(); virtual void vt265(); virtual void vt266();
    virtual void vt267(); virtual void vt268(); virtual void vt269(); virtual void vt270(); virtual void vt271(); virtual void vt272(); virtual void vt273(); virtual void vt274(); virtual void vt275(); virtual void vt276();
    virtual void vt277(); virtual void vt278(); virtual void vt279(); virtual void vt280(); virtual void vt281(); virtual void vt282(); virtual void vt283(); virtual void vt284(); virtual void vt285(); virtual void vt286();
    virtual void vt287(); virtual void vt288(); virtual void vt289(); virtual void vt290(); virtual void vt291(); virtual void vt292(); virtual void vt293(); virtual void vt294(); virtual void vt295(); virtual void vt296();
    virtual void vt297(); virtual void vt298(); virtual void vt299(); virtual void vt300(); virtual void vt301(); virtual void vt302(); virtual void vt303(); virtual void vt304(); virtual void vt305(); virtual void vt306();
    virtual void vt307(); virtual void vt308(); virtual void vt309(); virtual void vt310(); virtual void vt311();
    virtual void Enemy_NotifyNearCliff();
};

// NONMATCHING: 99% original reloads the object handle from the stack for the OBJ_PosGet call (CSE in ours)
long RS2_CliffNotifier::_CliffNotifier_Loop() {
    OBJ* e;
    vector enemyCopy;
    vector meCopy;
    MTH_tt_Vector3 pos;
    vector enemySight;
    vector meSight;
    long n = ((RS2_EnemyManager_libs*)SCR_go_GetNativeObject(
        (SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13E7C)))->EnemyManager_GetEnemyActiveCount();
    for (long i = 0; i < n; i++) {
        RS2_EnemyManager_libs* mgr = (RS2_EnemyManager_libs*)SCR_go_GetNativeObject(
            (SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13E7C));
        object o = mgr->EnemyManager_GetEnemyActive(i);
        e = (OBJ*)o.m_handle;
        OBJ_PosGet_C(e, &pos);
        if (ZDE_ZdePosOverlap_C((ZDE*)((void**)m_initVars)[12], &pos)) {
            OBJ_SightGet_C(e, &enemySight);
            enemyCopy = enemySight;
            enemyCopy.z = 0.0f;
            OBJ_SightGet_C(m_obj, &meSight);
            meCopy = meSight;
            meCopy.z = 0.0f;
            if (MTH_VecDotProduct_C((MTH_tt_Vector3*)&enemyCopy, (MTH_tt_Vector3*)&meCopy) < -0.3f) {
                void* nat = SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(e, 0, 0));
                ((RS2_Enemy_vt_stub*)nat)->Enemy_NotifyNearCliff();
            }
        }
    }
    return 2;
}

// TRACK_CliffNotifier_Init__17RS2_CliffNotifierFPvUl
long RS2_CliffNotifier::TRACK_CliffNotifier_Init(void* self, unsigned long) {
    return ((RS2_CliffNotifier*)self)->_CliffNotifier_Init();
}

// TRACK_CliffNotifier_Loop__17RS2_CliffNotifierFPvUl
long RS2_CliffNotifier::TRACK_CliffNotifier_Loop(void* self, unsigned long) {
    return ((RS2_CliffNotifier*)self)->_CliffNotifier_Loop();
}

// __ct__17RS2_CliffNotifierFP3SCR
RS2_CliffNotifier::RS2_CliffNotifier(SCR* scr) : RS2_CliffNotifier_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__17RS2_CliffNotifierFv
RS2_CliffNotifier::~RS2_CliffNotifier() {}

// Create__17RS2_CliffNotifierFP3SCR
RS2_CliffNotifier* RS2_CliffNotifier::Create(SCR* scr) { return new RS2_CliffNotifier(scr); }

// StaticInit__17RS2_CliffNotifierFv
void RS2_CliffNotifier::StaticInit() {
    RS2_CliffNotifier_libs::StaticInit();
    lbl_1_bss_3B8 = LOA_pt_KeySearchRealAddress(0x1D301FF5, 0);
}

// Init__17RS2_CliffNotifierFP3SCR
void RS2_CliffNotifier::Init(SCR* scr) {}
