// Packet P0222 - RS2_Halo
#include "ai2cpp/interfaces.h"

struct SCR_tt_Function_;
struct MDF;

float TIME_GetDT_C();
void OBJ_ScaleSet_C(OBJ* o, float x, float y, float z);
void OBJ_ControlRenderSet_C(OBJ* o, long v);
void MDF_ControlApplySet_C(MDF* m, long v);
void SCR_TrackCurStop_C();

class RS2_Halo_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_Halo_Functions_Init_14;   // 0x14
    void* m_Halo_Public_Init_18;   // 0x18
    RS2_Halo_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Halo_libs();
};

class RS2_Halo : public RS2_Halo_libs {
public:
    void* m_vars;   // 0x1C
    void* m_initVars;   // 0x20
    void* m_staticVars;   // 0x24
    RS2_Halo(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Halo();
    static RS2_Halo* Create(SCR*);
    static long TRACK_Halo_Grow(void*, unsigned long);
    static long TRACK_Halo_Lower(void*, unsigned long);
    long _Halo_Grow();
    long _Halo_Lower();
};

RS2_Halo::RS2_Halo(SCR* scr) : RS2_Halo_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_Halo::~RS2_Halo() {}

RS2_Halo* RS2_Halo::Create(SCR* scr) { return new RS2_Halo(scr); }

long RS2_Halo::TRACK_Halo_Grow(void* self, unsigned long) {
    return ((RS2_Halo*)self)->_Halo_Grow();
}

long RS2_Halo::TRACK_Halo_Lower(void* self, unsigned long) {
    return ((RS2_Halo*)self)->_Halo_Lower();
}

long RS2_Halo::_Halo_Grow() {
    float dt = TIME_GetDT_C();
    ((float*)m_vars)[1] += dt;
    if (((float*)m_vars)[1] >= ((float*)m_vars)[0]) {
        ((float*)m_vars)[1] = ((float*)m_vars)[0];
        OBJ_ScaleSet_C(m_obj, 1.0f, 1.0f, 1.0f);
        SCR_TrackCurStop_C();
        MDF_ControlApplySet_C((MDF*)m_scr, 0);
    } else {
        OBJ_ScaleSet_C(m_obj, 1.0f, 1.0f, ((float*)m_vars)[1] / ((float*)m_vars)[0]);
    }
    return 2;
}

long RS2_Halo::_Halo_Lower() {
    float dt = TIME_GetDT_C();
    ((float*)m_vars)[1] -= dt;
    float zero = 0.0f;
    if (((float*)m_vars)[1] <= zero) {
        ((float*)m_vars)[1] = zero;
        OBJ_ScaleSet_C(m_obj, 1.0f, 1.0f, zero);
        OBJ_ControlRenderSet_C(m_obj, 0);
        SCR_TrackCurStop_C();
        MDF_ControlApplySet_C((MDF*)m_scr, 0);
    } else {
        OBJ_ScaleSet_C(m_obj, 1.0f, 1.0f, ((float*)m_vars)[1] / ((float*)m_vars)[0]);
    }
    return 2;
}

void RS2_Halo::StaticInit() { RS2_Halo_libs::StaticInit(); }

void RS2_Halo::Init(SCR* scr) {}

#pragma warning off (10184)
Damage_LIB* RS2_Halo::Cast_Damage_LIB() {}
CheckPoint_LIB* RS2_Halo::Cast_CheckPoint_LIB() {}
Message_LIB* RS2_Halo::Cast_Message_LIB() {}
Ingredient_LIB* RS2_Halo::Cast_Ingredient_LIB() {}
Quest_LIB* RS2_Halo::Cast_Quest_LIB() {}
#pragma warning default (10184)
