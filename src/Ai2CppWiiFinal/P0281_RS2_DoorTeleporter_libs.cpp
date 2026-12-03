#include "ai2cpp/interfaces.h"

struct MDF;
struct MTH_tt_Matrix44 {
    float m[16];
    MTH_tt_Matrix44() {}
    MTH_tt_Matrix44(const MTH_tt_Matrix44&);
    MTH_tt_Matrix44& operator=(const MTH_tt_Matrix44&);
};
void OBJ_MatrixGetM44_C(OBJ* o, MTH_tt_Matrix44* m);
void OBJ_MatrixSetM44_C(OBJ* o, MTH_tt_Matrix44* m);
void MTH_M44Invert_C(MTH_tt_Matrix44* a, MTH_tt_Matrix44* r);
void MTH_M44Mul_C(MTH_tt_Matrix44* a, MTH_tt_Matrix44* b, MTH_tt_Matrix44* r);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_PosSetCut_C(OBJ* o, MTH_tt_Vector3* v);
OBJ* MDF_OwnerGet_C(MDF* m);
long SCR_ObjMe_C();
void* SCR_go_GetUniverseInit();

// Model vars (m_vars at this+0xC): 10 OBJ handles at +0x4, a handle at +0x0, two doors at +0x2C / +0x30, flag at +0x34.
struct DoorTeleporter_Vars {
    OBJ* m_owner;      // 0x0
    OBJ* m_objs[10];   // 0x4
    OBJ* m_doorA;      // 0x2C
    OBJ* m_doorB;      // 0x30
    long m_side;       // 0x34
};

struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }

class RS2_DoorTeleporter_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0xC
    void* m_initVars;   // 0x10
    void* m_staticVars;   // 0x14
    long m_baseRes;     // 0x18
    long m_publicRes;   // 0x1C
    long m_checkRes;    // 0x20
    // own part ends at 0x24 (virtual Root starts there in a standalone object)
    RS2_DoorTeleporter_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_DoorTeleporter_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    // non-virtual members (from the original symbols; return types inferred, check them)
    long DoorTeleporter_Base_Init(SCR*);
    static void DoorTeleporter_Base_StaticInit();
    long DoorTeleporter_Checkpoint_Init(SCR*);
    static void DoorTeleporter_Checkpoint_StaticInit();
    void DoorTeleporter_DoTeleport();
    void DoorTeleporter_ForceDoorTeleportTo(long);
    long DoorTeleporter_GetCurrentLocation();
    long DoorTeleporter_LastInit(ViD_tt_Stock_&);
    long DoorTeleporter_Public_Init(SCR*);
    static void DoorTeleporter_Public_StaticInit();
    void DoorTeleporter_TeleportDoor(long);
    void DoorTeleporter_TeleportTo(long);
    static long TRIGGER_DoorTeleporter_LastInit(void*, ViD_tt_Stock_&);
};

void RS2_DoorTeleporter_libs::DoorTeleporter_TeleportTo(long idx) {
    SCR2CPP_Context ctx(m_scr);
    DoorTeleporter_Vars* v = (DoorTeleporter_Vars*)m_vars;
    OBJ* a;
    OBJ* b;
    if (idx == v->m_side) {
        return;
    }
    if (idx == 1) {
        a = v->m_doorA;
        b = v->m_doorB;
        v->m_side = 1;
    } else {
        a = v->m_doorB;
        b = v->m_doorA;
        v->m_side = 0;
    }
    MTH_tt_Matrix44 m220, m1e0, m1a0, m160, m120, me0, ma0, m60, m20;
    MTH_tt_Vector3 pos;
    OBJ_MatrixGetM44_C(a, &m120);
    MTH_M44Invert_C(&m120, &m1e0);
    OBJ_MatrixGetM44_C(b, &m1a0);
    MTH_M44Mul_C(&m1e0, &m1a0, &m160);
    for (long i = 0; i < 10; i++) {
        if (((DoorTeleporter_Vars*)m_vars)->m_objs[i] != 0) {
            OBJ_MatrixGetM44_C(((DoorTeleporter_Vars*)m_vars)->m_objs[i], &ma0);
            MTH_M44Mul_C(&ma0, &m160, &me0);
            m220 = me0;
            OBJ_MatrixSetM44_C(((DoorTeleporter_Vars*)m_vars)->m_objs[i], &m220);
        }
    }
    if (((DoorTeleporter_Vars*)m_vars)->m_owner == 0) {
        ((DoorTeleporter_Vars*)m_vars)->m_owner = MDF_OwnerGet_C(*(MDF**)((char*)SCR_go_GetUniverseInit() + 0x13e6c));
    }
    OBJ_MatrixGetM44_C(((DoorTeleporter_Vars*)m_vars)->m_owner, &m20);
    MTH_M44Mul_C(&m20, &m160, &m60);
    m220 = m60;
    OBJ_MatrixSetM44_C(((DoorTeleporter_Vars*)m_vars)->m_owner, &m220);
    OBJ_PosGet_C(((DoorTeleporter_Vars*)m_vars)->m_owner, &pos);
    OBJ_PosSetCut_C(((DoorTeleporter_Vars*)m_vars)->m_owner, &pos);
}

void RS2_DoorTeleporter_libs::DoorTeleporter_ForceDoorTeleportTo(long idx) {
    SCR2CPP_Context ctx(m_scr);
    OBJ* a;
    OBJ* b;
    if (idx == 1) {
        DoorTeleporter_Vars* v = (DoorTeleporter_Vars*)m_vars;
        a = v->m_doorA;
        b = v->m_doorB;
        v->m_side = 1;
    } else {
        return;
    }
    MTH_tt_Matrix44 m198, m158, m118, md8, m98, m58, m18;
    OBJ_MatrixGetM44_C(a, &m98);
    MTH_M44Invert_C(&m98, &m158);
    OBJ_MatrixGetM44_C(b, &m118);
    MTH_M44Mul_C(&m158, &m118, &md8);
    for (long i = 0; i < 10; i++) {
        if (((DoorTeleporter_Vars*)m_vars)->m_objs[i] != 0) {
            OBJ_MatrixGetM44_C(((DoorTeleporter_Vars*)m_vars)->m_objs[i], &m18);
            MTH_M44Mul_C(&m18, &md8, &m58);
            m198 = m58;
            OBJ_MatrixSetM44_C(((DoorTeleporter_Vars*)m_vars)->m_objs[i], &m198);
        }
    }
}

void RS2_DoorTeleporter_libs::DoorTeleporter_DoTeleport() {
    SCR2CPP_Context ctx(m_scr);
    DoorTeleporter_TeleportTo(((DoorTeleporter_Vars*)m_vars)->m_side == 0);
}

void RS2_DoorTeleporter_libs::DoorTeleporter_TeleportDoor(long idx) {
    SCR2CPP_Context ctx(m_scr);
    DoorTeleporter_Vars* v = (DoorTeleporter_Vars*)m_vars;
    if (idx == v->m_side) {
        return;
    }
    OBJ* a;
    OBJ* b;
    if (idx == 1) {
        a = v->m_doorA;
        b = v->m_doorB;
        v->m_side = 1;
    } else {
        a = v->m_doorB;
        b = v->m_doorA;
        v->m_side = 0;
    }
    MTH_tt_Matrix44 m198, m158, m118, md8, m98, m58, m18;
    OBJ_MatrixGetM44_C(a, &m98);
    MTH_M44Invert_C(&m98, &m158);
    OBJ_MatrixGetM44_C(b, &m118);
    MTH_M44Mul_C(&m158, &m118, &md8);
    for (long i = 0; i < 10; i++) {
        if (((DoorTeleporter_Vars*)m_vars)->m_objs[i] != 0) {
            OBJ_MatrixGetM44_C(((DoorTeleporter_Vars*)m_vars)->m_objs[i], &m18);
            MTH_M44Mul_C(&m18, &md8, &m58);
            m198 = m58;
            OBJ_MatrixSetM44_C(((DoorTeleporter_Vars*)m_vars)->m_objs[i], &m198);
        }
    }
}

long RS2_DoorTeleporter_libs::DoorTeleporter_GetCurrentLocation() {
    SCR2CPP_Context ctx(m_scr);
    long rv = ((DoorTeleporter_Vars*)m_vars)->m_side;
    return rv;
}

long RS2_DoorTeleporter_libs::DoorTeleporter_LastInit(ViD_tt_Stock_&) {
    SCR2CPP_Context ctx(m_scr);
    ((CheckPoint_LIB*)this)->Actor_UpdateDataFromLastCheckpoint(ObjMe());
    DoorTeleporter_ForceDoorTeleportTo(((DoorTeleporter_Vars*)m_vars)->m_side);
    return 0;
}

long RS2_DoorTeleporter_libs::TRIGGER_DoorTeleporter_LastInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_DoorTeleporter_libs*)self)->DoorTeleporter_LastInit(stk);
}

void RS2_DoorTeleporter_libs::Actor_CheckpointExchange(long* data, long mode) {
    SCR2CPP_Context ctx(m_scr);
    if (mode != 0) {
        ((DoorTeleporter_Vars*)m_vars)->m_side = *data;
    } else {
        if (((DoorTeleporter_Vars*)m_vars)->m_side == 0) {
            *data = 1;
        } else {
            *data = 0;
        }
    }
}

long RS2_DoorTeleporter_libs::Actor_CheckpointPersistancy() {
    SCR2CPP_Context ctx(m_scr);
    return 3;
}

RS2_DoorTeleporter_libs::RS2_DoorTeleporter_libs(SCR* scr) {
    CheckPoint_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

RS2_DoorTeleporter_libs::~RS2_DoorTeleporter_libs() {}

void RS2_DoorTeleporter_libs::StaticInit() {
    DoorTeleporter_Base_StaticInit();
    DoorTeleporter_Public_StaticInit();
    DoorTeleporter_Checkpoint_StaticInit();
}

void RS2_DoorTeleporter_libs::Init(SCR* scr) {
    m_baseRes = DoorTeleporter_Base_Init(scr);
    m_publicRes = DoorTeleporter_Public_Init(scr);
    m_checkRes = DoorTeleporter_Checkpoint_Init(scr);
}

void RS2_DoorTeleporter_libs::DoorTeleporter_Base_StaticInit() {}
long RS2_DoorTeleporter_libs::DoorTeleporter_Base_Init(SCR*) { return 0; }
void RS2_DoorTeleporter_libs::DoorTeleporter_Public_StaticInit() {}
long RS2_DoorTeleporter_libs::DoorTeleporter_Public_Init(SCR*) { return 0; }
void RS2_DoorTeleporter_libs::DoorTeleporter_Checkpoint_StaticInit() {}
long RS2_DoorTeleporter_libs::DoorTeleporter_Checkpoint_Init(SCR*) { return 0; }
