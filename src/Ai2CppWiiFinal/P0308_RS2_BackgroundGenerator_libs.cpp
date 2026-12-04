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

// struct views of m_initVars / m_vars (record strides 0x120 / 0x44)
struct BG_Spawn { void* o; float t1; float t2; };
struct BG_Pat { BG_Spawn sp[20]; long count; float next; float range; long nb; long nbActive; long cur; long poolTimer; long pool[5]; };
struct BG_IV { char pad[0x2ac]; float life; BG_Pat pat[10]; long nbPat; };
struct BG_VRec { void* objs[5]; long active[5]; long random; void* posObj; float range; float r0; float r1; float n0; float n1; };
struct BG_V { long pad; BG_VRec rec[10]; };
#define BIV ((BG_IV*)m_initVars)
#define BVV ((BG_V*)m_vars)
#define BG_SP(id) ((BG_Spawn*)((char*)m_initVars + (id) * 0x120 + 0x2b0))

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

// BackGen_ActiveIdGet__28RS2_BackgroundGenerator_libsFl
long RS2_BackgroundGenerator_libs::BackGen_ActiveIdGet(long id) {
    SCR2CPP_Context ctx(m_scr);
    if (BIV->pat[id].nbActive == 0) return -1;
    long idx = 0;
    long remaining = BIV->pat[id].cur + 1;
    while (remaining != 0) {
        if (BVV->rec[id].active[idx] != 0) {
            remaining--;
            if (remaining == 0) return idx;
        }
        idx = MTH_IntModulo_C(idx + 1, BIV->pat[id].nb);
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

// BackGen_SpawnListInit__28RS2_BackgroundGenerator_libsFl
void RS2_BackgroundGenerator_libs::BackGen_SpawnListInit(long id) {
    SCR2CPP_Context ctx(m_scr);
    BIV->pat[id].range = 0.5f * BVV->rec[id].range;
    BIV->pat[id].nb = 0;
    BIV->pat[id].nbActive = 0;
    BIV->pat[id].poolTimer = -1;
    for (long i = 0; i < 5; i++) {
        if (BVV->rec[id].objs[i] == 0) break;
        OBJ_ControlRenderSet_C((OBJ*)BVV->rec[id].objs[i], 0);
        BIV->pat[id].nb++;
        if (BVV->rec[id].active[i] != 0) {
            BIV->pat[id].nbActive++;
        }
    }
    if (BIV->pat[id].nbActive > 1 && BVV->rec[id].random == 0) {
        BIV->pat[id].cur = MTH_IntRand_C(0, BIV->pat[id].nbActive);
    } else {
        *(long*)((char*)m_initVars + id * 0x120 + 0x3b4) = 0;
    }
    BIV->pat[id].count = 0;
    BIV->pat[id].next = MTH_FloatRand_C(BVV->rec[id].r0, BVV->rec[id].r1);
    for (long k = 0; k < 20; k++) {
        BG_SP(id)[k].o = 0;
        BIV->pat[id].sp[k].t1 = 0.0f;
        BIV->pat[id].sp[k].t2 = 0.0f;
    }
}

static char lbl_1_rodata_9BF0[] = "[BackgroundGenerator] Too many objects spawned for this pattern.";
inline vector BG_SightOf(OBJ* o) { vector r; OBJ_SightGet_C(o, &r); return r; }
inline vector BG_BankOf(OBJ* o) { vector r; OBJ_BankingGet_C(o, &r); return r; }
// BackGen_SpawnCreate__28RS2_BackgroundGenerator_libsFlf
inline const object& BG_RefO(const object& o) { return o; }
void RS2_BackgroundGenerator_libs::BackGen_SpawnCreate(long id, float dt) {
    SCR2CPP_Context ctx(m_scr);
    Debug_Assert(m_scr, ObjFromHandle((long)m_obj), BIV->pat[id].count < 20, lbl_1_rodata_9BF0);
    const object& gao = BG_RefO(BackGen_NewSpawnGaoGet(id));
    void* h = gao.m_handle;
    if (*(volatile long*)&gao.m_handle != 0) {
        OBJ_SectoSetMask_C((OBJ*)h, 0);
        BIV->pat[id].sp[BIV->pat[id].count].o = h;
        vector pos = BackGen_NewSpawnPosGet(id);
        OBJ_PosSet_C((OBJ*)BIV->pat[id].sp[BIV->pat[id].count].o, &pos);
        OBJ_SightSet_C((OBJ*)BIV->pat[id].sp[BIV->pat[id].count].o, &BG_SightOf((OBJ*)m_obj), &BG_BankOf((OBJ*)m_obj));
        OBJ_ControlRenderSet_C((OBJ*)BIV->pat[id].sp[BIV->pat[id].count].o, 1);
        BIV->pat[id].sp[BIV->pat[id].count].t1 = 0.0f;
        BIV->pat[id].sp[BIV->pat[id].count].t2 = 0.0f;
        BIV->pat[id].count++;
        BIV->pat[id].next = MTH_FloatRand_C(*(float*)((char*)m_vars + 0x40 + id * 0x44), *(float*)((char*)m_vars + 0x44 + id * 0x44));
        BackGen_SpawnUpdate(id, BIV->pat[id].count - 1, dt);
    }
}

// BackGen_NewSpawnCheck__28RS2_BackgroundGenerator_libsFll
void RS2_BackgroundGenerator_libs::BackGen_NewSpawnCheck(long id, long idx) {
    SCR2CPP_Context ctx(m_scr);
    float diff = BIV->pat[id].sp[idx].t1 - BIV->pat[id].next;
    if (diff > 0.0f) {
        if (BIV->pat[id].poolTimer != -1) {
            if (BIV->pat[id].poolTimer == 0) {
                for (long k = 0; k < BIV->pat[id].nb; k++) {
                    BVV->rec[id].active[k] = BIV->pat[id].pool[k];
                }
                BIV->pat[id].nbActive = 0;
                for (long k = 0; k < BIV->pat[id].nb; k++) {
                    if (BVV->rec[id].active[k] != 0) {
                        BIV->pat[id].nbActive++;
                    }
                }
            }
            BIV->pat[id].poolTimer--;
        }
        if (BIV->pat[id].nbActive != 0) {
            BackGen_SpawnCreate(id, diff);
        } else {
            BIV->pat[id].sp[idx].t1 = diff;
            BIV->pat[id].next = MTH_FloatRand_C(BVV->rec[id].n0, BVV->rec[id].n1);
        }
    }
}

// BackGen_SpawnUpdate__28RS2_BackgroundGenerator_libsFllf
inline vector BG_PosOf(void* o) { vector r; OBJ_PosGet_C((OBJ*)o, &r); return r; }
inline vector BG_SightOf2(OBJ* o) { vector r; OBJ_SightGet_C(o, &r); return r; }
void RS2_BackgroundGenerator_libs::BackGen_SpawnUpdate(long id, long idx, float dt) {
    SCR2CPP_Context ctx(m_scr);
    BG_SP(id)[idx].t1 += dt;
    BG_SP(id)[idx].t2 += dt;
    if (BG_SP(id)[idx].o != 0) {
        if (dt > 0.0f) {
            vector a;
            a = BG_PosOf(BG_SP(id)[idx].o);
            a += dt * BG_SightOf2((OBJ*)m_obj);
            OBJ_PosSet_C((OBJ*)BG_SP(id)[idx].o, &a);
        }
        if (BG_SP(id)[idx].t2 > *(float*)((char*)m_initVars + 0x2ac)) {
            OBJ_Destroy_C((OBJ*)BG_SP(id)[idx].o);
            BIV->pat[id].count--;
            if (BIV->pat[id].count != 0) {
                for (long j = 0; j < BIV->pat[id].count; j++) {
                    BG_SP(id)[j].o = BG_SP(id)[j + 1].o;
                    BIV->pat[id].sp[j].t1 = BIV->pat[id].sp[j + 1].t1;
                    BIV->pat[id].sp[j].t2 = BIV->pat[id].sp[j + 1].t2;
                }
                BG_SP(id)[BIV->pat[id].count].o = 0;
                BG_SP(id)[BIV->pat[id].count].t1 = 0.0f;
                BG_SP(id)[BIV->pat[id].count].t2 = 0.0f;
                BackGen_SpawnUpdate(id, 0, dt);
            } else {
                BG_SP(id)[BIV->pat[id].count].o = 0;
            }
        } else {
            if (idx == 19 || *(void**)((char*)m_initVars + id * 0x120 + (idx + 1) * 0xc + 0x2b0) == 0) {
                BackGen_NewSpawnCheck(id, idx);
            } else {
                BackGen_SpawnUpdate(id, idx + 1, dt);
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

// TExec_BackGen_PoolActiveSet__28RS2_BackgroundGenerator_libsFR13ViD_tt_Stock_
long RS2_BackgroundGenerator_libs::TExec_BackGen_PoolActiveSet(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    char* sp = (char*)&stk;
    long k;
    long a = (long)BGF(sp, 0x14);
    long b = (long)BGF(sp, 0x18);
    BIV->pat[a].poolTimer = b;
    if (BIV->pat[a].poolTimer > 0) {
        for (k = 0; k < BIV->pat[a].nb; k++) {
            BIV->pat[a].pool[k] = BVV->rec[a].active[k];
        }
    }
    BVV->rec[a].active[0] = BGL(sp, 0x0);
    BVV->rec[a].active[1] = BGL(sp, 0x4);
    BVV->rec[a].active[2] = BGL(sp, 0x8);
    BVV->rec[a].active[3] = BGL(sp, 0xc);
    BVV->rec[a].active[4] = BGL(sp, 0x10);
    BIV->pat[a].nbActive = 0;
    for (long i = 0; i < BIV->pat[a].nb; i++) {
        if (BVV->rec[a].active[i] != 0) {
            BIV->pat[a].nbActive++;
        }
    }
    return 0;
}
