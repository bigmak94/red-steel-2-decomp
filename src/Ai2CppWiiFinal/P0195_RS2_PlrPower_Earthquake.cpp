#include "ai2cpp/interfaces.h"

struct SCR_tt_Function_;
struct MDF;
struct ViD_tt_Stock_;

float TIME_GetDT_C();
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
void SCR_TrackCurChange_C(SCR_tt_Function_* fn);
void OBJ_PosGet_C(OBJ* obj, MTH_tt_Vector3* out);
void OBJ_PosSet_C(OBJ* obj, MTH_tt_Vector3* pos);
OBJ* SCR_MainActorGet_C(long idx);
void MDF_ControlApplySet_C(MDF* mdf, long v);
long SCR_ObjMe_C();
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }

class RS2_SfxManager_libs {
public:
    void SfxManager_Fx_Fire_AtFather(object, long, object, object);
    void SfxManager_SlowMotion_SetType(long);
};

extern void* lbl_1_bss_6A8;

struct EQInit {
    float t0;     // 0x0
    float t4;     // 0x4
    float t8;     // 0x8
    char pad0[0x10 - 0xC];
    float pos[3]; // 0x10
    char pad1[0x40 - 0x1C];
    long type;    // 0x40
    char pad2[0xB8 - 0x44];
    long b8;      // 0xB8
};

class RS2_PlrPower_Earthquake_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    void* m_PlrPower_Earthquake_Functions_Init_18;
    void* m_PlrPower_Earthquake_Public_Init_1c;
    RS2_PlrPower_Earthquake_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_PlrPower_Earthquake_libs();
    float PlrPower_EarthQuake_GetDistMax();
    long PlrPower_Earthquake_AdjustWaveCheckPos(object);
    float PlrPower_Earthquake_AdjustWave();
    long PlrPower_Earthquake_CheckNewNPC(object);
    long PlrPower_Earthquake_CheckRightPos(object);
    long PlrPower_Earthquake_DealDamage();
    long PlrPower_Earthquake_Functions_Init(SCR*);
    static void PlrPower_Earthquake_Functions_StaticInit();
    long PlrPower_Earthquake_LastInit(ViD_tt_Stock_&);
    long PlrPower_Earthquake_Launch(S_DamageContext, vector, vector, float);
    long PlrPower_Earthquake_NotifyEnemyManagerEnd();
    long PlrPower_Earthquake_NotifyEnemyManagerStart();
    long PlrPower_Earthquake_PlaySound();
    long PlrPower_Earthquake_Public_Init(SCR*);
    static void PlrPower_Earthquake_Public_StaticInit();
    long PlrPower_Earthquake_RegisterNPC(object);
    long PlrPower_Earthquake_Stop();
    static long TRIGGER_PlrPower_Earthquake_LastInit(void*, ViD_tt_Stock_&);
};

class RS2_PlrPower_Earthquake : public RS2_PlrPower_Earthquake_libs {
public:
    void* m_vars;        // 0x20
    void* m_initVars;    // 0x24
    void* m_staticVars;  // 0x28
    RS2_PlrPower_Earthquake(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_PlrPower_Earthquake();
    static RS2_PlrPower_Earthquake* Create(SCR*);
    static long TRACK_PlrPower_Earthquake_DealDamage(void*, unsigned long);
    static long TRACK_PlrPower_Earthquake_Wait(void*, unsigned long);
    long _PlrPower_Earthquake_DealDamage();
    long _PlrPower_Earthquake_Wait();
};

// __ct__23RS2_PlrPower_EarthquakeFP3SCR
RS2_PlrPower_Earthquake::RS2_PlrPower_Earthquake(SCR* scr) : RS2_PlrPower_Earthquake_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__23RS2_PlrPower_EarthquakeFv
RS2_PlrPower_Earthquake::~RS2_PlrPower_Earthquake() {}

// _PlrPower_Earthquake_Wait__23RS2_PlrPower_EarthquakeFv
long RS2_PlrPower_Earthquake::_PlrPower_Earthquake_Wait() {
    float dt = TIME_GetDT_C();
    EQInit* iv = (EQInit*)m_initVars;
    iv->t0 = iv->t0 - dt;
    if (((EQInit*)m_initVars)->t0 <= 0.0f) {
        if (((EQInit*)m_initVars)->type == 4) {
            ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90)))
                ->SfxManager_Fx_Fire_AtFather(ObjMe(), 0x4000b, object(), ObjMe());
        } else {
            ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90)))
                ->SfxManager_Fx_Fire_AtFather(ObjMe(), 0x4000c, object(), ObjMe());
        }
        ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90)))
            ->SfxManager_SlowMotion_SetType(0x11);
        MTH_tt_Vector3 p;
        OBJ_PosGet_C(SCR_MainActorGet_C(0), &p);
        EQInit* q = (EQInit*)m_initVars;
        q->pos[0] = p.x;
        q->pos[1] = p.y;
        q->pos[2] = p.z;
        OBJ_PosSet_C(m_obj, (MTH_tt_Vector3*)&((EQInit*)m_initVars)->pos[0]);
        PlrPower_Earthquake_AdjustWave();
        PlrPower_Earthquake_PlaySound();
        PlrPower_Earthquake_NotifyEnemyManagerStart();
        ((EQInit*)m_initVars)->b8 = 0;
        SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_6A8);
    }
    return 2;
}

// _PlrPower_Earthquake_DealDamage__23RS2_PlrPower_EarthquakeFv
long RS2_PlrPower_Earthquake::_PlrPower_Earthquake_DealDamage() {
    float dt = TIME_GetDT_C();
    ((EQInit*)m_initVars)->t8 = ((EQInit*)m_initVars)->t8 + dt;
    if (((EQInit*)m_initVars)->t8 >= ((EQInit*)m_initVars)->t4) {
        PlrPower_Earthquake_NotifyEnemyManagerEnd();
        MDF_ControlApplySet_C((MDF*)m_scr, 0);
        ((EQInit*)m_initVars)->t8 = ((EQInit*)m_initVars)->t4;
    }
    PlrPower_Earthquake_DealDamage();
    return 2;
}

// Create__23RS2_PlrPower_EarthquakeFP3SCR
RS2_PlrPower_Earthquake* RS2_PlrPower_Earthquake::Create(SCR* scr) {
    return new RS2_PlrPower_Earthquake(scr);
}

// StaticInit__23RS2_PlrPower_EarthquakeFv
void RS2_PlrPower_Earthquake::StaticInit() {
    RS2_PlrPower_Earthquake_libs::StaticInit();
    lbl_1_bss_6A8 = LOA_pt_KeySearchRealAddress(0x1d301d3a, 0);
}

// Init__23RS2_PlrPower_EarthquakeFP3SCR
void RS2_PlrPower_Earthquake::Init(SCR* scr) {}

// TRACK_PlrPower_Earthquake_Wait__23RS2_PlrPower_EarthquakeFPvUl
long RS2_PlrPower_Earthquake::TRACK_PlrPower_Earthquake_Wait(void* self, unsigned long) {
    return ((RS2_PlrPower_Earthquake*)self)->_PlrPower_Earthquake_Wait();
}

// TRACK_PlrPower_Earthquake_DealDamage__23RS2_PlrPower_EarthquakeFPvUl
long RS2_PlrPower_Earthquake::TRACK_PlrPower_Earthquake_DealDamage(void* self, unsigned long) {
    return ((RS2_PlrPower_Earthquake*)self)->_PlrPower_Earthquake_DealDamage();
}

// Cast_*_LIB__23RS2_PlrPower_EarthquakeFv
Damage_LIB* RS2_PlrPower_Earthquake::Cast_Damage_LIB() { return this; }
CheckPoint_LIB* RS2_PlrPower_Earthquake::Cast_CheckPoint_LIB() {}
Message_LIB* RS2_PlrPower_Earthquake::Cast_Message_LIB() {}
Ingredient_LIB* RS2_PlrPower_Earthquake::Cast_Ingredient_LIB() {}
Quest_LIB* RS2_PlrPower_Earthquake::Cast_Quest_LIB() {}
