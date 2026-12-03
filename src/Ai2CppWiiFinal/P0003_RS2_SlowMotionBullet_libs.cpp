#include "ai2cpp/scr2cpp.h"

struct SCR_tt_Function_;
struct MDF;
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);
extern void* lbl_1_bss_20;
void OBJ_PosSet_C(OBJ* obj, MTH_tt_Vector3* pos);
void OBJ_SightSet_C(OBJ* obj, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
object SCR_ObjMe_C();
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
void MDF_ControlApplySet_C(MDF* mdf, long v);
void SCR_TrackChange_C(long a, SCR_tt_Function_* fn);
void OBJ_SightGet_C(OBJ* obj, MTH_tt_Vector3* out);
void OBJ_PosGet_C(OBJ* obj, MTH_tt_Vector3* out);
float TIME_GetDT_C();
void MTH_VecNormalize_C(MTH_tt_Vector3* in, MTH_tt_Vector3* out);
void MTH_VecBlend_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b, float t, MTH_tt_Vector3* out);
float MTH_VecSqrDistance_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);

class RS2_Targetting_Manager_libs {
public:
    void TgtMgr_AddTarget(object o, long l);
};

class Damage_LIB : public virtual SCR2CPP_Root {
public:
    Damage_LIB();
    ~Damage_LIB();
};

class RS2_Actor : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    RS2_Actor(SCR* scr);
    ~RS2_Actor();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Damage_LIB* Cast_Damage_LIB();
};

class RS2_SlowMotionBullet_libs : public RS2_Actor {
public:
    char m_pad0[0x24];   // RS2_Actor non-virtual part is 0xC bytes
    void* m_vars;        // 0x30
    void* m_initVars;    // 0x34
    void* m_staticVars;  // 0x38
    long m_functionsInit;  // 0x3c
    long m_publicInit;     // 0x40

    RS2_SlowMotionBullet_libs(SCR* scr);
    ~RS2_SlowMotionBullet_libs();
    static void StaticInit();
    void Init(SCR* scr);
    void Shoot(vector pos, object obj);
    long UpdateMove(float a, float b);
    static void SlowMotionBullet_Functions_StaticInit();
    long SlowMotionBullet_Functions_Init(SCR* scr);
    static void SlowMotionBullet_Public_StaticInit();
    long SlowMotionBullet_Public_Init(SCR* scr);
};

#pragma dont_inline on
void RS2_SlowMotionBullet_libs::SlowMotionBullet_Functions_StaticInit() {
    lbl_1_bss_20 = LOA_pt_KeySearchRealAddress(0x0b30c87c, 0);
}

long RS2_SlowMotionBullet_libs::SlowMotionBullet_Functions_Init(SCR* scr) {
    return 0;
}

void RS2_SlowMotionBullet_libs::SlowMotionBullet_Public_StaticInit() {}

long RS2_SlowMotionBullet_libs::SlowMotionBullet_Public_Init(SCR* scr) {
    return 0;
}

#pragma dont_inline off
void RS2_SlowMotionBullet_libs::StaticInit() {
    SlowMotionBullet_Functions_StaticInit();
    SlowMotionBullet_Public_StaticInit();
}

#pragma dont_inline off
void RS2_SlowMotionBullet_libs::Init(SCR* scr) {
    m_functionsInit = SlowMotionBullet_Functions_Init(scr);
    m_publicInit = SlowMotionBullet_Public_Init(scr);
}

#pragma dont_inline on
// NONMATCHING: 96.5% register and stack slot allocation of locals differs
long RS2_SlowMotionBullet_libs::UpdateMove(float speed, float rate) {
    SCR_tt_MemoContext_ ctx;
    SCR2CPP_PushContext(ctx, m_scr);
    MTH_tt_Vector3 sight;
    OBJ_SightGet_C(m_obj, &sight);
    float dt = TIME_GetDT_C();
    vector step(sight.x * (rate * dt), sight.y * (rate * dt), sight.z * (rate * dt));
    MTH_tt_Vector3 pos;
    OBJ_PosGet_C(m_obj, &pos);
    vector np = (*(vector*)&pos) + step;
    OBJ_PosSet_C(m_obj, &np);
    MTH_tt_Vector3 tgt;
    OBJ_PosGet_C((OBJ*)((void**)m_vars)[1], &tgt);
    vector off(0.0f, 0.0f, 1.5f);
    vector t68 = (*(vector*)&tgt) + off;
    float dt2 = TIME_GetDT_C();
    vector dir(t68.x - np.x, t68.y - np.y, t68.z - np.z);
    MTH_tt_Vector3 nd;
    MTH_VecNormalize_C(&dir, &nd);
    MTH_tt_Vector3 blended;
    MTH_VecBlend_C(&sight, &nd, speed * dt2, &blended);
    vector up(0.0f, 0.0f, 1.0f);
    OBJ_SightSet_C(m_obj, &blended, &up);
    float d = MTH_VecSqrDistance_C(&np, &t68);
    if (d <= 1.0f) {
        SCR2CPP_PopContext(ctx);
        return 1;
    }
    SCR2CPP_PopContext(ctx);
    return 0;
}
#pragma dont_inline off

// NONMATCHING: 96.8% vector param copy adds 0x10 to frame and temp stack slots differ
void RS2_SlowMotionBullet_libs::Shoot(vector pos, object obj) {
    SCR2CPP_Context ctx(m_scr);
    ((void**)m_vars)[1] = obj.m_handle;
    OBJ_PosSet_C(m_obj, &pos);
    vector b(0.0f, 0.0f, 1.0f);
    vector a(0.0f, 0.0f, 1.0f);
    OBJ_SightSet_C(m_obj, &a, &b);
    object me = SCR_ObjMe_C();
    void* u = SCR_go_GetUniverseInit();
    void* s = *(void**)((char*)u + 0x13ea4);
    RS2_Targetting_Manager_libs* tm = (RS2_Targetting_Manager_libs*)SCR_go_GetNativeObject((SCR*)s);
    tm->TgtMgr_AddTarget(me, 1);
    MDF_ControlApplySet_C((MDF*)m_scr, 1);
    *(long*)m_vars = 1;
    SCR_TrackChange_C(0, (SCR_tt_Function_*)lbl_1_bss_20);
}

// NONMATCHING: 88.5% Damage_LIB virtual base vptr setup emitted in libs ctor not reproduced
RS2_SlowMotionBullet_libs::RS2_SlowMotionBullet_libs(SCR* scr) : RS2_Actor(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_functionsInit = SlowMotionBullet_Functions_Init(scr);
    m_publicInit = SlowMotionBullet_Public_Init(scr);
}

// NONMATCHING: 87.1% virtual base (Damage_LIB) teardown not reproduced
RS2_SlowMotionBullet_libs::~RS2_SlowMotionBullet_libs() {}
