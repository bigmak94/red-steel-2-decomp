#include "ai2cpp/vector_ops.h"
#include "ai2cpp/interfaces.h"

struct MDF;
struct EPM_Circle { float f0; float f4; float f8; float fc; long count; long start; };   // 0x18 bytes

// Slot record (stride 0x58 inside m_initVars). Only the fields used by these functions.
struct EPM_Slot {
    char p0[0x38];
    long type;        // 0x38
    vector pos;       // 0x3C
    char p48[0x24];
    vector off;       // 0x6C
    long f78;         // 0x78
    long f7c;         // 0x7C
    long f80;         // 0x80
    long owner;       // 0x84
    float frac;      // 0x88 (set by EPM_Init)
    float score;      // 0x8C
};

void MDF_ControlApplySet_C(MDF* mdf, long v);
float TIME_GetDT_C();
void SCR_AddFilter_C(long, long, long, long, long);
float MTH_VecDotProduct_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
MDF* RAY_CastWorld_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b, long c);
void RAY_PosGet_C(MTH_tt_Vector3* out);
struct GRI;
GRI* GRID_GetBestGrid_C(MTH_tt_Vector3*);
void GRID_PosGet_C(GRI* g, MTH_tt_Vector3* in, MTH_tt_Vector3* out);
long GRID_CapaGet_C(MTH_tt_Vector3*);
float MTH_FloatAbs_C(float v);
void OBJ_PosGet_C(OBJ* obj, MTH_tt_Vector3* out);
void OBJ_SightGet_C(OBJ* obj, MTH_tt_Vector3* out);
float MTH_VecSqrDistance_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
float DegToRad(SCR* scr, object o, float deg);
float MTH_FloatCos_C(float a);
float MTH_FloatSin_C(float a);
void MTH_VecNormalize_C(MTH_tt_Vector3* in, MTH_tt_Vector3* out);
void MTH_VecCrossProduct_C(MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_Vector3*);

class RS2_EnemyPositioningManager_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;        // 0x8
    void* m_initVars;    // 0xC
    void* m_staticVars;  // 0x10
    long m_init14;       // 0x14
    long m_public18;     // 0x18
    long m_accessor1C;   // 0x1C
    long m_update20;     // 0x20
    long m_display24;    // 0x24
    RS2_EnemyPositioningManager_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_EnemyPositioningManager_libs();
    long EPM_Accessor_Init(SCR*);
    static void EPM_Accessor_StaticInit();
    void EPM_Activate(long);
    void EPM_CircleDisplay(EPM_Circle&);
    long EPM_CircleInit(EPM_Circle&, long);
    void EPM_CircleUpdate_Col(EPM_Circle&, long);
    void EPM_CircleUpdate_Position(EPM_Circle&, long);
    void EPM_CircleUpdate(EPM_Circle&, long);
    long EPM_Display_Init(SCR*);
    static void EPM_Display_StaticInit();
    void EPM_Display();
    long EPM_GetAvailableSlot(object, long, long, float);
    long EPM_GetNearSlot(object, long, long, float, long);
    vector EPM_GetSlotPos(long);
    long EPM_GetSlotType(long);
    long EPM_Init_Init(SCR*);
    static void EPM_Init_StaticInit();
    long EPM_Init();
    long EPM_IsSlotInFrustum(long);
    long EPM_IsSlotReachable(long);
    long EPM_LockSlot(long, object);
    long EPM_Public_Init(SCR*);
    static void EPM_Public_StaticInit();
    long EPM_ReleaseSlot(long);
    long EPM_Update_Init(SCR*);
    static void EPM_Update_StaticInit();
    void EPM_Update();
};

unsigned long COLOR_SetRGBA_C(long r, long g, long b, long a);
void DBG_RenderDisc_C(SCR* scr, MTH_tt_Vector3* center, MTH_tt_Vector3* normal, float radius, unsigned long col);
void DBG_RasterStart_C(SCR* scr, char* s);
void DBG_RasterStop_C(SCR* scr, char* s);
OBJ* SCR_MainActorGet_C(long a);
OBJ* OBJ_MDFGet_C(OBJ* o, long a, long b);
OBJ* SCR_go_GetNativeObject(SCR*);
void OBJ_SightGet_C(OBJ* obj, MTH_tt_Vector3* out);
class RS2_Pawn_Player_libs {
public:
    void* PawnPlr_GetController();
};
class RS2_PlayerController_libs {
public:
    object PC_GetPawnObj();
};

inline const vector& EPM_Ref(const vector& v) { return v; }
long RS2_EnemyPositioningManager_libs::EPM_CircleInit(EPM_Circle& c, long n) {
    SCR2CPP_Context ctx(m_scr);
    float circ = c.f0 * 6.2831855f;
    long count = (long)(circ / ((2.0f * c.fc) * c.f8));
    if ((unsigned long)(count - 1) > 0x7f) {
        return 0;
    }
    c.count = count;
    c.start = *(long*)((char*)m_initVars + 0x2c3c);
    float step = circ / (float)count;
    float stepRad = step / c.f0;
    object t;
    t.m_handle = m_obj;
    float start = DegToRad(m_scr, t, c.f4);
    for (long i = c.start; i < c.start + count; i++) {
        float ang = stepRad * (float)i + start;
        *(float*)((char*)m_initVars + i * 0x58 + 0x3c) = c.f0 * MTH_FloatCos_C(ang);
        ang = stepRad * (float)i + start;
        *(float*)((char*)m_initVars + i * 0x58 + 0x40) = c.f0 * MTH_FloatSin_C(ang);
        *(float*)((char*)m_initVars + i * 0x58 + 0x44) = 0.25f;
        vector nrm;
        vector rt;
        MTH_VecNormalize_C((MTH_tt_Vector3*)((char*)m_initVars + i * 0x58 + 0x3c), &nrm);
        vector up(0.0f, 0.0f, 1.0f);
        MTH_VecCrossProduct_C(&nrm, &up, &rt);
        *(vector*)((char*)m_initVars + i * 0x58 + 0x48) = *(vector*)((char*)m_initVars + i * 0x58 + 0x3c) + (nrm + rt) * c.fc;
        *(vector*)((char*)m_initVars + i * 0x58 + 0x54) = *(vector*)((char*)m_initVars + i * 0x58 + 0x3c) + EPM_Ref(vector(nrm.x - rt.x, nrm.y - rt.y, nrm.z - rt.z)) * c.fc;
        *(vector*)((char*)m_initVars + i * 0x58 + 0x60) = vector(0.0f, 0.0f, 0.0f);
        *(vector*)((char*)m_initVars + i * 0x58 + 0x6c) = vector(0.0f, 0.0f, 0.0f);
        *(long*)((char*)m_initVars + i * 0x58 + 0x78) = 1;
        *(long*)((char*)m_initVars + i * 0x58 + 0x80) = 0;
        *(long*)((char*)m_initVars + i * 0x58 + 0x84) = 0;
        *(long*)((char*)m_initVars + i * 0x58 + 0x38) = n;
        *(float*)((char*)m_initVars + i * 0x58 + 0x88) = 0.0f;
    }
    *(long*)((char*)m_initVars + 0x2c3c) += count;
    return 1;
}

long RS2_EnemyPositioningManager_libs::EPM_Init() {
    SCR2CPP_Context ctx(m_scr);
    *(float*)((char*)m_initVars + 0x2c40) = *(float*)((char*)m_initVars + 0x0);
    *(float*)((char*)m_initVars + 0x2c44) = *(float*)((char*)m_initVars + 0x4);
    *(float*)((char*)m_initVars + 0x2c48) = *(float*)((char*)m_initVars + 0xc);
    *(float*)((char*)m_initVars + 0x2c4c) = *(float*)((char*)m_initVars + 0x8);
    if (EPM_CircleInit((EPM_Circle&)*(EPM_Circle*)((char*)m_initVars + 0x2c40), 1) == 0) {
        return 0;
    }
    *(float*)((char*)m_initVars + 0x2c58) = *(float*)((char*)m_initVars + 0x10);
    *(float*)((char*)m_initVars + 0x2c5c) = *(float*)((char*)m_initVars + 0x14);
    *(float*)((char*)m_initVars + 0x2c60) = *(float*)((char*)m_initVars + 0x1c);
    *(float*)((char*)m_initVars + 0x2c64) = *(float*)((char*)m_initVars + 0x18);
    *(long*)((char*)m_initVars + 0x2c6c) = *(long*)((char*)m_initVars + 0x2c3c);
    if (EPM_CircleInit((EPM_Circle&)*(EPM_Circle*)((char*)m_initVars + 0x2c58), 2) == 0) {
        return 0;
    }
    float c = 0.25f / (float)*(long*)((char*)m_initVars + 0x2c3c);
    for (long k = 0; k < *(long*)((char*)m_initVars + 0x2c3c); k++) {
        *(float*)((char*)m_initVars + k * 0x58 + 0x88) = (float)k * c + c;
    }
    return 1;
}

#pragma dont_inline on
void RS2_EnemyPositioningManager_libs::EPM_Init_StaticInit() {}
#pragma dont_inline off

#pragma dont_inline on
long RS2_EnemyPositioningManager_libs::EPM_Init_Init(SCR* scr) { return 0; }
#pragma dont_inline off

#pragma dont_inline on
void RS2_EnemyPositioningManager_libs::EPM_Public_StaticInit() {}
#pragma dont_inline off

#pragma dont_inline on
long RS2_EnemyPositioningManager_libs::EPM_Public_Init(SCR* scr) { return 0; }
#pragma dont_inline off

void RS2_EnemyPositioningManager_libs::EPM_Activate(long l) {
    SCR2CPP_Context ctx(m_scr);
    MDF_ControlApplySet_C((MDF*)m_scr, l);
}

long RS2_EnemyPositioningManager_libs::EPM_GetAvailableSlot(object o, long mask, long flag, float d) {
    SCR2CPP_Context ctx(m_scr);
    long i;
    vector pos;
    vector sight;
    vector tmp;
    if (o.m_handle != 0) {
        OBJ_PosGet_C((OBJ*)o.m_handle, &pos);
        float maxD2 = d * d;
        float scoreA = -1.0f;
        float scoreB = -1.0f;
        long idxA = -1;
        long idxB = -1;
        OBJ_SightGet_C(m_obj, &sight);
        for (i = 0; i < *(long*)((char*)m_initVars + 0x2c3c); i++) {
            if ((((EPM_Slot*)((char*)m_initVars + i * 0x58))->type & mask) != 0) {
                if (((EPM_Slot*)((char*)m_initVars + i * 0x58))->f78 != 0 || *(void**)&((EPM_Slot*)((char*)m_initVars + i * 0x58))->owner == o.m_handle) {
                    if (((EPM_Slot*)((char*)m_initVars + i * 0x58))->f80 != 0) {
                        vector t2 = ((EPM_Slot*)((char*)m_initVars + i * 0x58))->off + ((EPM_Slot*)((char*)m_initVars + i * 0x58))->pos;
                        float d2 = MTH_VecSqrDistance_C(&pos, &t2);
                        if (d2 <= maxD2) {
                            if (((EPM_Slot*)((char*)m_initVars + i * 0x58))->f7c != 0) {
                                if (((EPM_Slot*)((char*)m_initVars + i * 0x58))->score > scoreA) {
                                    scoreA = ((EPM_Slot*)((char*)m_initVars + i * 0x58))->score;
                                    idxA = i;
                                }
                            } else if (flag == 0) {
                                if (((EPM_Slot*)((char*)m_initVars + i * 0x58))->score > scoreB) {
                                    scoreB = ((EPM_Slot*)((char*)m_initVars + i * 0x58))->score;
                                    idxB = i;
                                }
                            }
                        }
                    }
                }
            }
        }
        if (idxA >= 0) {
            return idxA;
        }
        return idxB;
    }
    return -1;
}

// NONMATCHING: 99.4% f29/f30 swapped between the squared radius d and bestD (the in-loop -1.0f literal compare is right)
long RS2_EnemyPositioningManager_libs::EPM_GetNearSlot(object o, long mask, long a, float d, long b) {
    SCR2CPP_Context ctx(m_scr);
    long i;
    vector pos;
    vector sight;
    vector tmp;
    if (o.m_handle != 0) {
        OBJ_PosGet_C((OBJ*)o.m_handle, &pos);
        float bestD = -1.0f;
        d *= d;
        long idx = -1;
        OBJ_SightGet_C(m_obj, &sight);
        for (i = 0; i < *(long*)((char*)m_initVars + 0x2c3c); i++) {
            if ((((EPM_Slot*)((char*)m_initVars + i * 0x58))->type & mask) != 0) {
                if (((EPM_Slot*)((char*)m_initVars + i * 0x58))->f78 != 0 || (b == 1 && *(void**)&((EPM_Slot*)((char*)m_initVars + i * 0x58))->owner == o.m_handle)) {
                    if (((EPM_Slot*)((char*)m_initVars + i * 0x58))->f80 == 1) {
                        if (((EPM_Slot*)((char*)m_initVars + i * 0x58))->f7c == 1 || a == 0) {
                            vector t2 = ((EPM_Slot*)((char*)m_initVars + i * 0x58))->off + ((EPM_Slot*)((char*)m_initVars + i * 0x58))->pos;
                            float d2 = MTH_VecSqrDistance_C(&pos, &t2);
                            if (d2 <= d) {
                                if (d2 < bestD || bestD == -1.0f) {
                                    bestD = d2;
                                    idx = i;
                                }
                            }
                        }
                    }
                }
            }
        }
        return idx;
    }
    return -1;
}

long RS2_EnemyPositioningManager_libs::EPM_LockSlot(long i, const object o) {
    SCR2CPP_Context ctx(m_scr);
    if (i >= 0) {
        if (o.m_handle != 0) {
            if (((EPM_Slot*)((char*)m_initVars + i * 0x58))->f78 != 0) {
                ((EPM_Slot*)((char*)m_initVars + i * 0x58))->f78 = 0;
                ((EPM_Slot*)((char*)m_initVars + i * 0x58))->owner = *(volatile long*)&o.m_handle;
                return 1;
            }
        }
    }
    return 0;
}

long RS2_EnemyPositioningManager_libs::EPM_ReleaseSlot(long i) {
    SCR2CPP_Context ctx(m_scr);
    if (i >= 0) {
        ((EPM_Slot*)((char*)m_initVars + i * 0x58))->f78 = 1;
        ((EPM_Slot*)((char*)m_initVars + i * 0x58))->owner = 0;
        return 1;
    }
    return 0;
}

vector RS2_EnemyPositioningManager_libs::EPM_GetSlotPos(long i) {
    SCR2CPP_Context ctx(m_scr);
    if (i >= 0) {
        EPM_Slot* s = (EPM_Slot*)((char*)m_initVars + i * 0x58);
        return s->off + s->pos;
    }
    return vector(0.0f, 0.0f, 0.0f);
}

long RS2_EnemyPositioningManager_libs::EPM_GetSlotType(long i) {
    SCR2CPP_Context ctx(m_scr);
    if (i >= 0) {
        EPM_Slot* s = (EPM_Slot*)((char*)m_initVars + i * 0x58);
        return s->type;
    }
    return -1;
}

long RS2_EnemyPositioningManager_libs::EPM_IsSlotReachable(long i) {
    SCR2CPP_Context ctx(m_scr);
    if (i >= 0) {
        EPM_Slot* s = (EPM_Slot*)((char*)m_initVars + i * 0x58);
        return s->f80;
    }
    return 0;
}

long RS2_EnemyPositioningManager_libs::EPM_IsSlotInFrustum(long i) {
    SCR2CPP_Context ctx(m_scr);
    if (i >= 0) {
        EPM_Slot* s = (EPM_Slot*)((char*)m_initVars + i * 0x58);
        return s->f7c;
    }
    return 0;
}

#pragma dont_inline on
void RS2_EnemyPositioningManager_libs::EPM_Accessor_StaticInit() {}
#pragma dont_inline off

#pragma dont_inline on
long RS2_EnemyPositioningManager_libs::EPM_Accessor_Init(SCR* scr) { return 0; }
#pragma dont_inline off
// (fixed two inverted float guards: the update runs when the timer is <= 0, and the in-front flag is cleared when dot <= 0.8)
// Slot records as an array view (stride 0x58 from m_initVars+0x38): r[k].off forms keep only m_initVars in a register.
struct EPM_Rec { long type; vector pos; vector v48; vector v54; vector v60; vector off; long f78; long f7c; long f80; long owner; float frac; float score; };
struct EPM_RecView { char pad[0x38]; EPM_Rec r[128]; };
#define EPM_R(i) (((EPM_RecView*)m_initVars)->r[i])
void RS2_EnemyPositioningManager_libs::EPM_CircleUpdate(EPM_Circle& c, long flag) {
    SCR2CPP_Context ctx(m_scr);
    for (long k = c.start; k < c.start + c.count; k++) {
        *(float*)((char*)m_initVars + k * 0x58 + 0x88) -= TIME_GetDT_C();
        if (*(float*)((char*)m_initVars + k * 0x58 + 0x88) <= 0.0f) {
            vector va4;
            vector v98;
            vector v8c;
            vector v80;
            *(vector*)((char*)m_initVars + k * 0x58 + 0x6c) = *(vector*)((char*)m_initVars + 0x20);
            *(long*)((char*)m_initVars + k * 0x58 + 0x7c) = 1;
            MTH_VecNormalize_C((MTH_tt_Vector3*)((char*)m_initVars + k * 0x58 + 0x3c), &v8c);
            if (flag != 0) {
                *(float*)((char*)m_initVars + k * 0x58 + 0x8c) = MTH_VecDotProduct_C((MTH_tt_Vector3*)((char*)m_initVars + 0x2c), &v8c);
                if (*(float*)((char*)m_initVars + k * 0x58 + 0x8c) <= 0.8f) {
                    *(long*)((char*)m_initVars + k * 0x58 + 0x7c) = 0;
                }
            }
            SCR_AddFilter_C(0x10001, 0x14, 0, 0, 0);
            SCR_AddFilter_C(0x90001, 0, 0, 0, 0);
            va4 = EPM_R(k).off + EPM_R(k).pos + vector(0.0f, 0.0f, 1.0f);
            v98 = EPM_R(k).off + EPM_R(k).pos - vector(0.0f, 0.0f, 10.0f);
            if (RAY_CastWorld_C(&va4, &(v98 - va4), 0) != 0) {
                RAY_PosGet_C(&v80);
                *(float*)((char*)m_initVars + k * 0x58 + 0x68) = 0.1f + (v80.z - (((vector*)((char*)m_initVars + k * 0x58 + 0x6c))->z + ((vector*)((char*)m_initVars + k * 0x58 + 0x3c))->z));
            } else {
                *(float*)((char*)m_initVars + k * 0x58 + 0x68) = 0.1f;
            }
            *(long*)((char*)m_initVars + k * 0x58 + 0x80) = 0;
            vector v74 = EPM_R(k).off + EPM_R(k).pos + EPM_R(k).v60;
            GRI* grid = GRID_GetBestGrid_C(&v74);
            if (grid != 0) {
                vector v68;
                GRID_PosGet_C(grid, &v74, &v68);
                if (MTH_FloatAbs_C(v74.z - v68.z) < 1.0f) {
                    if (GRID_CapaGet_C(&v74) != 1) {
                        *(long*)((char*)m_initVars + k * 0x58 + 0x80) = 1;
                    }
                }
            } else {
                *(long*)((char*)m_initVars + k * 0x58 + 0x80) = 1;
            }
        }
    }
}

#pragma dont_inline off
void RS2_EnemyPositioningManager_libs::EPM_CircleUpdate_Position(EPM_Circle& c, long flag) {
    SCR2CPP_Context ctx(m_scr);
    vector v2c;
    long off = *(long*)((char*)m_initVars + 0x2c38) * 0x58;
    *(vector*)((char*)m_initVars + off + 0x6c) = *(vector*)((char*)m_initVars + 0x20);
    *(long*)((char*)m_initVars + off + 0x7c) = 1;
    MTH_VecNormalize_C((MTH_tt_Vector3*)((char*)m_initVars + off + 0x3c), &v2c);
    long bad = 0;
    if (flag != 0) {
        *(float*)((char*)m_initVars + off + 0x8c) = MTH_VecDotProduct_C((MTH_tt_Vector3*)((char*)m_initVars + 0x2c), &v2c);
        if (*(float*)((char*)m_initVars + off + 0x8c) <= 0.8f) {
            *(long*)((char*)m_initVars + off + 0x7c) = 0;
        }
    }
    bad = 0;
    vector v20 = *(vector*)((char*)m_initVars + off + 0x6c) + *(vector*)((char*)m_initVars + off + 0x3c) + *(vector*)((char*)m_initVars + 0x60 + off);
    GRI* g = GRID_GetBestGrid_C(&v20);
    if (g != 0) {
        vector v14;
        GRID_PosGet_C(g, &v20, &v14);
        if (MTH_FloatAbs_C(v20.z - v14.z) < 1.0f) {
            if (GRID_CapaGet_C(&v20) != 1) {
                bad = 1;
            }
        }
    } else {
        bad = 1;
    }
    if (bad == 0) {
        if (*(long*)((char*)m_initVars + off + 0x80) == 1) {
            *(long*)((char*)m_initVars + off + 0x80) = 0;
        }
    }
}

#pragma dont_inline off
#define COL_V(o) EPM_R(idx).o
void RS2_EnemyPositioningManager_libs::EPM_CircleUpdate_Col(EPM_Circle& c, long flag) {
    SCR2CPP_Context ctx(m_scr);
    vector f8;
    vector ec;
    vector e0;
    long idx = *(long*)((char*)m_initVars + 0x2c38);
    long off = idx * 0x58;
    *(long*)((char*)m_initVars + off + 0x80) = 1;
    SCR_AddFilter_C(0x10001, 0x14, 0, 0, 0);
    SCR_AddFilter_C(0x90001, 0, 0, 0, 0);
    f8 = COL_V(off) + COL_V(pos) + vector(0.0f, 0.0f, 1.0f);
    ec = COL_V(off) + COL_V(pos) - vector(0.0f, 0.0f, 10.0f);
    if (RAY_CastWorld_C(&f8, &(ec - f8), 0) != 0) {
        RAY_PosGet_C(&e0);
        *(float*)((char*)m_initVars + off + 0x68) = 0.1f + (e0.z - (((vector*)((char*)m_initVars + off + 0x6c))->z + ((vector*)((char*)m_initVars + off + 0x3c))->z));
    } else {
        *(float*)((char*)m_initVars + off + 0x68) = 0.1f;
        *(long*)((char*)m_initVars + off + 0x80) = 0;
    }
    *(float*)((char*)m_initVars + off + 0x88) = 0.25f + *(float*)((char*)m_initVars + off + 0x88);
    if (*(long*)((char*)m_initVars + off + 0x80) != 0) {
        f8 = COL_V(off);
        f8.z += 0.25f;
        *(long*)((char*)m_initVars + off + 0x80) = 1;
        ec = COL_V(off) + COL_V(v48) + COL_V(v60);
        SCR_AddFilter_C(0x10001, 0x14, 0, 0, 0);
        SCR_AddFilter_C(0x90001, 0, 0, 0, 0);
        if (RAY_CastWorld_C(&f8, &(ec - f8), 0) != 0) {
            *(long*)((char*)m_initVars + off + 0x80) = 0;
        } else {
            ec = COL_V(off) + COL_V(v54) + COL_V(v60);
            SCR_AddFilter_C(0x10001, 0x14, 0, 0, 0);
            SCR_AddFilter_C(0x90001, 0, 0, 0, 0);
            if (RAY_CastWorld_C(&f8, &(ec - f8), 0) != 0) {
                *(long*)((char*)m_initVars + off + 0x80) = 0;
            } else {
                f8 = COL_V(off) + COL_V(v48) + COL_V(v60);
                ec = COL_V(off) + COL_V(v54) + COL_V(v60);
                SCR_AddFilter_C(0x10001, 0x14, 0, 0, 0);
                SCR_AddFilter_C(0x90001, 0, 0, 0, 0);
                if (RAY_CastWorld_C(&f8, &(ec - f8), 0) != 0) {
                    *(long*)((char*)m_initVars + off + 0x80) = 0;
                }
            }
        }
    }
}
#undef COL_V

#pragma dont_inline off
static char lbl_1_rodata_C058[] = "EPM_RayCasting";
void RS2_EnemyPositioningManager_libs::EPM_Update() {
    SCR2CPP_Context ctx(m_scr);
    DBG_RasterStart_C(m_scr, lbl_1_rodata_C058);
    OBJ* actor = SCR_MainActorGet_C(0);
    if (actor != 0) {
        OBJ* mdf = OBJ_MDFGet_C(actor, 0, 0);
        if (mdf != 0) {
            RS2_Pawn_Player_libs* pl = (RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)mdf);
            void* pc = pl->PawnPlr_GetController();
            vector pos;
            OBJ_PosGet_C(actor, &pos);
            *(vector*)((char*)m_initVars + 0x20) = pos;
            RS2_PlayerController_libs* pcn = (RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)pc);
            object pawn = pcn->PC_GetPawnObj();
            vector sight;
            OBJ_SightGet_C((OBJ*)pawn.m_handle, &sight);
            *(vector*)((char*)m_initVars + 0x2c) = sight;
            if (*(long*)((char*)m_initVars + 0x2c38) >= *(long*)((char*)m_initVars + 0x2c54) && *(long*)((char*)m_initVars + 0x2c38) < *(long*)((char*)m_initVars + 0x2c54) + *(long*)((char*)m_initVars + 0x2c50)) {
                EPM_CircleUpdate_Position(*(EPM_Circle*)((char*)m_initVars + 0x2c40), 1);
                EPM_CircleUpdate_Col(*(EPM_Circle*)((char*)m_initVars + 0x2c40), 1);
            } else if (*(long*)((char*)m_initVars + 0x2c38) >= *(long*)((char*)m_initVars + 0x2c6c) && *(long*)((char*)m_initVars + 0x2c38) < *(long*)((char*)m_initVars + 0x2c6c) + *(long*)((char*)m_initVars + 0x2c68)) {
                EPM_CircleUpdate_Position(*(EPM_Circle*)((char*)m_initVars + 0x2c58), 1);
                EPM_CircleUpdate_Col(*(EPM_Circle*)((char*)m_initVars + 0x2c58), 1);
            }
            if (*(long*)((char*)m_initVars + 0x2c38) >= *(long*)((char*)m_initVars + 0x2c3c)) {
                *(long*)((char*)m_initVars + 0x2c38) = 0;
            } else {
                *(long*)((char*)m_initVars + 0x2c38) = *(long*)((char*)m_initVars + 0x2c38) + 1;
            }
        }
    }
    DBG_RasterStop_C(m_scr, lbl_1_rodata_C058);
}

#pragma dont_inline on
void RS2_EnemyPositioningManager_libs::EPM_Update_StaticInit() {}
#pragma dont_inline off

#pragma dont_inline on
long RS2_EnemyPositioningManager_libs::EPM_Update_Init(SCR* scr) { return 0; }
#pragma dont_inline off

inline MTH_tt_Vector3* EPM_VP(const vector& v) { return (MTH_tt_Vector3*)&v; }
void RS2_EnemyPositioningManager_libs::EPM_CircleDisplay(EPM_Circle& c) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = c.start; i < c.start + c.count; i++) {
        vector b0;
        vector a4;
        vector c98;
        b0 = EPM_R(i).off + EPM_R(i).pos + EPM_R(i).v60;
        a4 = EPM_R(i).off + EPM_R(i).v48 + EPM_R(i).v60;
        c98 = EPM_R(i).off + EPM_R(i).v54 + EPM_R(i).v60;
        if (EPM_R(i).f80 != 0) {
            if (EPM_R(i).f78 != 0) {
                if (EPM_R(i).f7c != 0) {
                    { unsigned long col = COLOR_SetRGBA_C(0, 0xff, 0, 0x80); float rad = c.fc; DBG_RenderDisc_C(m_scr, &b0, EPM_VP(vector(0.0f, 0.0f, 1.0f)), rad, col); }
                } else {
                    { unsigned long col = COLOR_SetRGBA_C(0, 0x40, 0, 0x80); float rad = c.fc; DBG_RenderDisc_C(m_scr, &b0, EPM_VP(vector(0.0f, 0.0f, 1.0f)), rad, col); }
                }
            } else if (EPM_R(i).owner != 0) {
                if (EPM_R(i).f7c != 0) {
                    { unsigned long col = COLOR_SetRGBA_C(0, 0, 0xff, 0x80); float rad = c.fc; DBG_RenderDisc_C(m_scr, &b0, EPM_VP(vector(0.0f, 0.0f, 1.0f)), rad, col); }
                } else {
                    { unsigned long col = COLOR_SetRGBA_C(0, 0, 0x40, 0x80); float rad = c.fc; DBG_RenderDisc_C(m_scr, &b0, EPM_VP(vector(0.0f, 0.0f, 1.0f)), rad, col); }
                }
            } else {
                { unsigned long col = COLOR_SetRGBA_C(0xff, 0xff, 0xff, 0x80); float rad = c.fc; DBG_RenderDisc_C(m_scr, &b0, EPM_VP(vector(0.0f, 0.0f, 1.0f)), rad, col); }
            }
        } else {
            { unsigned long col = COLOR_SetRGBA_C(0xff, 0, 0, 0x80); float rad = c.fc; DBG_RenderDisc_C(m_scr, &b0, EPM_VP(vector(0.0f, 0.0f, 1.0f)), rad, col); }
        }
    }
}

#pragma dont_inline off
void RS2_EnemyPositioningManager_libs::EPM_Display() {
    SCR2CPP_Context ctx(m_scr);
    EPM_CircleDisplay(*(EPM_Circle*)((char*)m_initVars + 0x2c40));
    EPM_CircleDisplay(*(EPM_Circle*)((char*)m_initVars + 0x2c58));
}

#pragma dont_inline on
void RS2_EnemyPositioningManager_libs::EPM_Display_StaticInit() {}
#pragma dont_inline off

#pragma dont_inline on
long RS2_EnemyPositioningManager_libs::EPM_Display_Init(SCR* scr) { return 0; }
#pragma dont_inline off

RS2_EnemyPositioningManager_libs::RS2_EnemyPositioningManager_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

RS2_EnemyPositioningManager_libs::~RS2_EnemyPositioningManager_libs() {}

#pragma dont_inline on
void RS2_EnemyPositioningManager_libs::StaticInit() {
    EPM_Init_StaticInit();
    EPM_Public_StaticInit();
    EPM_Accessor_StaticInit();
    EPM_Update_StaticInit();
    EPM_Display_StaticInit();
}
#pragma dont_inline off

#pragma dont_inline on
void RS2_EnemyPositioningManager_libs::Init(SCR* scr) {
    m_init14 = EPM_Init_Init(scr);
    m_public18 = EPM_Public_Init(scr);
    m_accessor1C = EPM_Accessor_Init(scr);
    m_update20 = EPM_Update_Init(scr);
    m_display24 = EPM_Display_Init(scr);
}
#pragma dont_inline off
