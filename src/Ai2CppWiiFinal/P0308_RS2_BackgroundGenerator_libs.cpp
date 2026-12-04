#include "ai2cpp/interfaces.h"
#include "ai2cpp/vector_ops.h"

long SCR_ObjMe_C();
object Global_DuplicateInMyWorld(SCR* scr, object a, object b, object c);
long MTH_IntRand_C(long, long);
long MTH_IntModulo_C(long, long);
float MTH_FloatRand_C(float, float);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* out);
void OBJ_PosSet_C(OBJ* o, MTH_tt_Vector3* in);
void OBJ_HorizonGet_C(OBJ* o, MTH_tt_Vector3* out);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* out);
void OBJ_SightSet_C(OBJ* o, MTH_tt_Vector3* s, MTH_tt_Vector3* b);
void OBJ_BankingGet_C(OBJ* o, MTH_tt_Vector3* out);
void OBJ_ControlRenderSet_C(OBJ* o, long v);
void OBJ_SectoSetMask_C(OBJ* o, long v);
void OBJ_Destroy_C(OBJ* o);
void Debug_Assert(SCR* scr, object o, long c, char* s);
float TIME_GetDT_C();
struct SCR_tt_Function_;
void SCR_TrackCurChangeNow_C(SCR_tt_Function_* f);
long LOA_pt_KeySearchRealAddress(unsigned long key, long idx);

struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }

// raw field access (offsets verified from asm)
#define BGL(p, off) (*(long*)((char*)(p) + (off)))
#define BGF(p, off) (*(float*)((char*)(p) + (off)))
#define BGP(p, off) (*(void**)((char*)(p) + (off)))

class RS2_BackgroundGenerator_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_RS2_BackgroundGenerator_Proc_Init_14;   // 0x14
    void* m_RS2_BackgroundGenerator_Commands_Init_18;   // 0x18
    RS2_BackgroundGenerator_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_BackgroundGenerator_libs();
    long BackGen_ActiveIdGet(long);
    void BackGen_NewSpawnCheck(long, long);
    object BackGen_NewSpawnGaoGet(long);
    vector BackGen_NewSpawnPosGet(long);
    void BackGen_SpawnCreate(long, float);
    void BackGen_SpawnListInit(long);
    void BackGen_SpawnListUpdate(long, float);
    void BackGen_SpawnUpdate(long, long, float);
    void BackGen_Update(float);
    long RS2_BackgroundGenerator_Commands_Init(SCR*);
    static void RS2_BackgroundGenerator_Commands_StaticInit();
    long RS2_BackgroundGenerator_Proc_Init(SCR*);
    static void RS2_BackgroundGenerator_Proc_StaticInit();
    long TExec_BackGen_PoolActiveSet(ViD_tt_Stock_&);
    static long TRIGGER_TExec_BackGen_PoolActiveSet(void*, ViD_tt_Stock_&);
};

#pragma dont_inline on
void RS2_BackgroundGenerator_libs::RS2_BackgroundGenerator_Proc_StaticInit() {}

long RS2_BackgroundGenerator_libs::RS2_BackgroundGenerator_Proc_Init(SCR*) { return 0; }

long RS2_BackgroundGenerator_libs::TRIGGER_TExec_BackGen_PoolActiveSet(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_BackgroundGenerator_libs*)self)->TExec_BackGen_PoolActiveSet(stk);
}

void RS2_BackgroundGenerator_libs::RS2_BackgroundGenerator_Commands_StaticInit() {}

long RS2_BackgroundGenerator_libs::RS2_BackgroundGenerator_Commands_Init(SCR*) { return 0; }
#pragma dont_inline off

RS2_BackgroundGenerator_libs::RS2_BackgroundGenerator_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_RS2_BackgroundGenerator_Proc_Init_14 = (void*)RS2_BackgroundGenerator_Proc_Init(scr);
    m_RS2_BackgroundGenerator_Commands_Init_18 = (void*)RS2_BackgroundGenerator_Commands_Init(scr);
}

RS2_BackgroundGenerator_libs::~RS2_BackgroundGenerator_libs() {}

void RS2_BackgroundGenerator_libs::StaticInit() {
    RS2_BackgroundGenerator_Proc_StaticInit();
    RS2_BackgroundGenerator_Commands_StaticInit();
}

void RS2_BackgroundGenerator_libs::Init(SCR* scr) {
    m_RS2_BackgroundGenerator_Proc_Init_14 = (void*)RS2_BackgroundGenerator_Proc_Init(scr);
    m_RS2_BackgroundGenerator_Commands_Init_18 = (void*)RS2_BackgroundGenerator_Commands_Init(scr);
}

// NONMATCHING: 99.6% add operand order (offset, base) of the two in-loop address computations
long RS2_BackgroundGenerator_libs::BackGen_ActiveIdGet(long id) {
    SCR2CPP_Context ctx(m_scr);
    if (BGL((char*)m_initVars + id * 0x120, 0x3b0) == 0) return -1;
    long idx = 0;
    long remaining = BGL((char*)m_initVars + id * 0x120, 0x3b4) + 1;
    while (remaining != 0) {
        if (BGL((char*)m_vars + id * 0x44 + idx * 4, 0x18) != 0) {
            remaining--;
            if (remaining == 0) return idx;
        }
        idx = MTH_IntModulo_C(idx + 1, BGL((char*)m_initVars + id * 0x120, 0x3ac));
    }
    return -1;
}

object RS2_BackgroundGenerator_libs::BackGen_NewSpawnGaoGet(long id) {
    SCR2CPP_Context ctx(m_scr);
    long idx = BackGen_ActiveIdGet(id);
    if (idx == -1) return object();
    if (BGL((char*)m_initVars + id * 0x120, 0x3b0) > 1) {
        if (BGL((char*)m_vars + id * 0x44, 0x2c) == 0) {
            BGL((char*)m_initVars + id * 0x120, 0x3b4) = MTH_IntRand_C(0, BGL((char*)m_initVars + id * 0x120, 0x3b0));
        } else {
            BGL((char*)m_initVars + id * 0x120, 0x3b4) = MTH_IntModulo_C(BGL((char*)m_initVars + id * 0x120, 0x3b4) + 1, BGL((char*)m_initVars + id * 0x120, 0x3ac));
        }
    }
    return Global_DuplicateInMyWorld(m_scr, ObjFromHandle((long)m_obj), ObjFromHandle(*(long*)((char*)m_vars + id * 0x44 + 4 + idx * 4)), ObjMe());
}

inline vector BG_HorOf(OBJ* o) { vector r; OBJ_HorizonGet_C(o, &r); return r; }
vector RS2_BackgroundGenerator_libs::BackGen_NewSpawnPosGet(long id) {
    SCR2CPP_Context ctx(m_scr);
    vector pos;
    OBJ_PosGet_C((OBJ*)BGP((char*)m_vars + id * 0x44, 0x30), &pos);
    vector r;
    r = pos;
    r += MTH_FloatRand_C(-BGF((char*)m_initVars + id * 0x120, 0x3a8), BGF((char*)m_initVars + id * 0x120, 0x3a8)) * BG_HorOf((OBJ*)m_obj);
    return r;
}

// NONMATCHING: 92.5% loop offset/register allocation
void RS2_BackgroundGenerator_libs::BackGen_SpawnListInit(long id) {
    SCR2CPP_Context ctx(m_scr);
    BGF((char*)m_initVars + id * 0x120, 0x3a8) = 0.5f * BGF((char*)m_vars + id * 0x44, 0x34);
    BGL((char*)m_initVars + id * 0x120, 0x3ac) = 0;
    BGL((char*)m_initVars + id * 0x120, 0x3b0) = 0;
    BGL((char*)m_initVars + id * 0x120, 0x3b8) = -1;
    for (long i = 0; i < 5; i++) {
        long e = id * 0x44 + 4 * i;
        if (BGL((char*)m_vars, e + 4) == 0) break;
        OBJ_ControlRenderSet_C((OBJ*)BGL((char*)m_vars, e + 4), 0);
        BGL((char*)m_initVars + id * 0x120, 0x3ac) = BGL((char*)m_initVars + id * 0x120, 0x3ac) + 1;
        if (BGL((char*)m_vars, e + 0x18) != 0) {
            BGL((char*)m_initVars + id * 0x120, 0x3b0) = BGL((char*)m_initVars + id * 0x120, 0x3b0) + 1;
        }
    }
    if (BGL((char*)m_initVars + id * 0x120, 0x3b0) > 1 && BGL((char*)m_vars + id * 0x44, 0x2c) == 0) {
        BGL((char*)m_initVars + id * 0x120, 0x3b4) = MTH_IntRand_C(0, BGL((char*)m_initVars + id * 0x120, 0x3b0));
    } else {
        BGL((char*)m_initVars + id * 0x120, 0x3b4) = 0;
    }
    BGL((char*)m_initVars + id * 0x120, 0x3a0) = 0;
    BGF((char*)m_initVars + id * 0x120, 0x3a4) = MTH_FloatRand_C(BGF((char*)m_vars + id * 0x44, 0x38), BGF((char*)m_vars + id * 0x44, 0x3c));
    for (long k = 0; k < 20; k++) {
        long o = id * 0x120 + k * 0xc;
        BGP(m_initVars, o + 0x2b0) = 0;
        BGF(m_initVars, o + 0x2b4) = 0.0f;
        BGF(m_initVars, o + 0x2b8) = 0.0f;
    }
}

static char lbl_1_rodata_9BF0[] = "[BackgroundGenerator] Too many objects spawned for this pattern.";
inline vector BG_SightOf(OBJ* o) { vector r; OBJ_SightGet_C(o, &r); return r; }
inline vector BG_BankOf(OBJ* o) { vector r; OBJ_BankingGet_C(o, &r); return r; }
// NONMATCHING: 98.9% gao/assert-arg stack slots swapped, register choice in the 0x2b4..0x3a0 stores
void RS2_BackgroundGenerator_libs::BackGen_SpawnCreate(long id, float dt) {
    SCR2CPP_Context ctx(m_scr);
    Debug_Assert(m_scr, ObjFromHandle((long)m_obj), BGL((char*)m_initVars + id * 0x120, 0x3a0) < 20, lbl_1_rodata_9BF0);
    const object& gao = BackGen_NewSpawnGaoGet(id);
    void* h = gao.m_handle;
    if (*(volatile long*)&gao.m_handle != 0) {
        OBJ_SectoSetMask_C((OBJ*)h, 0);
        BGP((char*)m_initVars + id * 0x120 + BGL((char*)m_initVars + id * 0x120, 0x3a0) * 0xc, 0x2b0) = h;
        vector pos = BackGen_NewSpawnPosGet(id);
        OBJ_PosSet_C((OBJ*)BGP((char*)m_initVars + id * 0x120 + BGL((char*)m_initVars + id * 0x120, 0x3a0) * 0xc, 0x2b0), &pos);
        OBJ_SightSet_C((OBJ*)BGP((char*)m_initVars + id * 0x120 + BGL((char*)m_initVars + id * 0x120, 0x3a0) * 0xc, 0x2b0), &BG_SightOf((OBJ*)m_obj), &BG_BankOf((OBJ*)m_obj));
        OBJ_ControlRenderSet_C((OBJ*)BGP((char*)m_initVars + id * 0x120 + BGL((char*)m_initVars + id * 0x120, 0x3a0) * 0xc, 0x2b0), 1);
        BGF((char*)m_initVars + id * 0x120 + BGL((char*)m_initVars + id * 0x120, 0x3a0) * 0xc, 0x2b4) = 0.0f;
        BGF((char*)m_initVars + id * 0x120 + BGL((char*)m_initVars + id * 0x120, 0x3a0) * 0xc, 0x2b8) = 0.0f;
        BGL((char*)m_initVars + id * 0x120, 0x3a0) = BGL((char*)m_initVars + id * 0x120, 0x3a0) + 1;
        BGF((char*)m_initVars + id * 0x120, 0x3a4) = MTH_FloatRand_C(BGF((char*)m_vars + id * 0x44, 0x40), BGF((char*)m_vars + id * 0x44, 0x44));
        BackGen_SpawnUpdate(id, BGL((char*)m_initVars + id * 0x120, 0x3a0) - 1, dt);
    }
}

// NONMATCHING: 94.4% loop register allocation
void RS2_BackgroundGenerator_libs::BackGen_NewSpawnCheck(long id, long idx) {
    SCR2CPP_Context ctx(m_scr);
    float diff = BGF((char*)m_initVars + id * 0x120 + idx * 0xc, 0x2b4) - BGF((char*)m_initVars + id * 0x120, 0x3a4);
    if (diff > 0.0f) {
        if (BGL((char*)m_initVars + id * 0x120, 0x3b8) != -1) {
            if (BGL((char*)m_initVars + id * 0x120, 0x3b8) == 0) {
                for (long k = 0; k < BGL((char*)m_initVars + id * 0x120, 0x3ac); k++) {
                    BGL((char*)m_vars + id * 0x44, 0x18 + 4 * k) = BGL((char*)m_initVars + id * 0x120, 0x3bc + 4 * k);
                }
                BGL((char*)m_initVars + id * 0x120, 0x3b0) = 0;
                for (long k = 0; k < BGL((char*)m_initVars + id * 0x120, 0x3ac); k++) {
                    if (BGL((char*)m_vars + id * 0x44, 0x18 + 4 * k) != 0) {
                        BGL((char*)m_initVars + id * 0x120, 0x3b0) = BGL((char*)m_initVars + id * 0x120, 0x3b0) + 1;
                    }
                }
            }
            BGL((char*)m_initVars + id * 0x120, 0x3b8) = BGL((char*)m_initVars + id * 0x120, 0x3b8) - 1;
        }
        if (BGL((char*)m_initVars + id * 0x120, 0x3b0) != 0) {
            BackGen_SpawnCreate(id, diff);
        } else {
            BGF((char*)m_initVars + id * 0x120 + idx * 0xc, 0x2b4) = diff;
            BGF((char*)m_initVars + id * 0x120, 0x3a4) = MTH_FloatRand_C(BGF((char*)m_vars + id * 0x44, 0x40), BGF((char*)m_vars + id * 0x44, 0x44));
        }
    }
}

// NONMATCHING: 84.8% register allocation and compaction-loop scheduling
void RS2_BackgroundGenerator_libs::BackGen_SpawnUpdate(long id, long idx, float dt) {
    SCR2CPP_Context ctx(m_scr);
    BGF((char*)m_initVars + id * 0x120 + idx * 0xc, 0x2b4) = BGF((char*)m_initVars + id * 0x120 + idx * 0xc, 0x2b4) + dt;
    BGF((char*)m_initVars + id * 0x120 + idx * 0xc, 0x2b8) = BGF((char*)m_initVars + id * 0x120 + idx * 0xc, 0x2b8) + dt;
    if (BGP((char*)m_initVars + id * 0x120 + idx * 0xc, 0x2b0) != 0) {
        if (dt > 0.0f) {
            vector a;
            vector p;
            OBJ_PosGet_C((OBJ*)BGP((char*)m_initVars + id * 0x120 + idx * 0xc, 0x2b0), &p);
            a = p;
            vector s;
            OBJ_SightGet_C((OBJ*)m_obj, &s);
            a += dt * s;
            OBJ_PosSet_C((OBJ*)BGP((char*)m_initVars + id * 0x120 + idx * 0xc, 0x2b0), &a);
        }
        float g = BGF(m_initVars, 0x2ac);
        if (g < BGF((char*)m_initVars + id * 0x120 + idx * 0xc, 0x2b8)) {
            OBJ_Destroy_C((OBJ*)BGP((char*)m_initVars + id * 0x120 + idx * 0xc, 0x2b0));
            BGL((char*)m_initVars + id * 0x120, 0x3a0) = BGL((char*)m_initVars + id * 0x120, 0x3a0) - 1;
            if (BGL((char*)m_initVars + id * 0x120, 0x3a0) != 0) {
                for (long j = 0; j < BGL((char*)m_initVars + id * 0x120, 0x3a0); j++) {
                    long o = id * 0x120 + j * 0xc;
                    BGP(m_initVars, o + 0x2b0) = BGP(m_initVars, o + 0x2bc);
                    BGF(m_initVars, o + 0x2b4) = BGF(m_initVars, o + 0x2c0);
                    BGF(m_initVars, o + 0x2b8) = BGF(m_initVars, o + 0x2c4);
                }
                long o2 = id * 0x120 + BGL((char*)m_initVars + id * 0x120, 0x3a0) * 0xc;
                BGP(m_initVars, o2 + 0x2b0) = 0;
                BGF(m_initVars, o2 + 0x2b4) = 0.0f;
                BGF(m_initVars, o2 + 0x2b8) = 0.0f;
                BackGen_SpawnUpdate(id, 0, dt);
            } else {
                BGP((char*)m_initVars + id * 0x120, 0x2b0) = 0;
            }
        } else {
            if (idx != 19 && BGP((char*)m_initVars + id * 0x120 + (idx + 1) * 0xc, 0x2b0) != 0) {
                BackGen_SpawnUpdate(id, idx + 1, dt);
            } else {
                BackGen_NewSpawnCheck(id, idx);
            }
        }
    } else {
        BackGen_NewSpawnCheck(id, idx);
    }
}

void RS2_BackgroundGenerator_libs::BackGen_SpawnListUpdate(long id, float dt) {
    SCR2CPP_Context ctx(m_scr);
    BackGen_SpawnUpdate(id, 0, dt);
}

void RS2_BackgroundGenerator_libs::BackGen_Update(float dt) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < BGL(m_initVars, 0xdf0); i++) {
        BackGen_SpawnListUpdate(i, dt);
    }
}

// NONMATCHING: 96.8% register allocation in copy loops
long RS2_BackgroundGenerator_libs::TExec_BackGen_PoolActiveSet(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    char* sp = (char*)&stk;
    long k = 0;
    long a = (long)BGF(sp, 0x14);
    long b = (long)BGF(sp, 0x18);
    BGL((char*)m_initVars + a * 0x120, 0x3b8) = b;
    if (BGL((char*)m_initVars + a * 0x120, 0x3b8) > 0) {
        for (k = 0; k < BGL((char*)m_initVars + a * 0x120, 0x3ac); k++) {
            BGL((char*)m_initVars + a * 0x120, 0x3bc + 4 * k) = BGL((char*)m_vars + a * 0x44, 0x18 + 4 * k);
        }
    }
    BGL((char*)m_vars + a * 0x44, 0x18) = BGL(sp, 0x0);
    BGL((char*)m_vars + a * 0x44, 0x1c) = BGL(sp, 0x4);
    BGL((char*)m_vars + a * 0x44, 0x20) = BGL(sp, 0x8);
    BGL((char*)m_vars + a * 0x44, 0x24) = BGL(sp, 0xc);
    BGL((char*)m_vars + a * 0x44, 0x28) = BGL(sp, 0x10);
    BGL((char*)m_initVars + a * 0x120, 0x3b0) = 0;
    for (long i = 0; i < BGL((char*)m_initVars + a * 0x120, 0x3ac); i++) {
        if (BGL((char*)m_vars + a * 0x44, 0x18 + 4 * i) != 0) {
            BGL((char*)m_initVars + a * 0x120, 0x3b0) = BGL((char*)m_initVars + a * 0x120, 0x3b0) + 1;
        }
    }
    return 0;
}
