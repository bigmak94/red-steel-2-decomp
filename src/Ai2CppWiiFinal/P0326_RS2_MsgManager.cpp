#include "ai2cpp/interfaces.h"
#include "ai2cpp/vector_ops.h"

// Engine helpers (declared locally).
long MTH_FloatNullEpsilon_C(float f);
float MTH_FloatMax_C(float a, float b);
float MTH_FloatBlend_C(float a, float b, float c);
float MTH_FloatModulo_C(float a, float b);
float MTH_FloatATan_C(float f);
float MTH_FloatSign_C(float f);
float MTH_FloatAbs_C(float f);
float MTH_FloatSqrt_C(float f);
float MTH_VecDotProduct_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void* SCR_go_GetGlobalLibVars(unsigned long idx);
void* SCR_go_GetUniverseInit();
long MTH_VecNullEpsilon_C(MTH_tt_Vector3* v);
void MTH_VecNormalize_C(MTH_tt_Vector3* in, MTH_tt_Vector3* out);
void MTH_VecCrossProduct_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* out);
void OBJ_ScaleSet_C(OBJ* o, float x, float y, float z);
void OBJ_PosSet_C(OBJ* o, MTH_tt_Vector3* p);
void OBJ_BankingSet_C(OBJ* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void CAM_View2Dto3D_C(long cam, MTH_tt_Vector3* in, MTH_tt_Vector3* out);
void DBG_RenderTriangle_C(SCR* s, MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c, unsigned long col);

struct S_Message { long a, b, c; };
struct SCR_tt_TypeRule_ { char pad[0x10]; };
struct MDF;
MDF* OBJ_MDFGet_C(OBJ* o, long a, long b);
long SCR_IsModel_C(SCR* s, unsigned long k);
void MDF_ControlApplySet_C(MDF* m, long v);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* p);
void SCR_RulePause_C(SCR* s, SCR_tt_TypeRule_* r);
void SCR_RulePauseMe_C(SCR* s);
struct MTH_tt_Matrix44 { float m[16]; };

class RS2_MsgManager_libs : public SCR2CPP_BaseModel, public virtual Message_LIB, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0x10
    void* m_initVars;   // 0x14
    void* m_staticVars;   // 0x18
    char m_pad1C[0xC];   // unknown members up to 0x28
    RS2_MsgManager_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_MsgManager_libs();
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    long MsgManager_AddMsg(object, SCR_tt_StringID_, long);
    long MsgManager_Base_Init(SCR*);
    static void MsgManager_Base_StaticInit();
    void MsgManager_CheckMessages(object, SCR_tt_StringID_*, long);
    long MsgManager_Commands_Init(SCR*);
    static void MsgManager_Commands_StaticInit();
    long MsgManager_GetMessage(SCR_tt_StringID_);
    long MsgManager_SendMessage_CB(ViD_tt_Stock_&);
    void MsgManager_UpdateMsg();
    long MsnManager_Checkpoints_Init(SCR*);
    static void MsnManager_Checkpoints_StaticInit();
    long MsnManager_FirstInit(ViD_tt_Stock_&);
    static long TRIGGER_MsgManager_SendMessage_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_MsnManager_FirstInit(void*, ViD_tt_Stock_&);
};

class RS2_MsgManager : public RS2_MsgManager_libs {
public:
    void* m_vars;   // 0x28
    void* m_initVars;   // 0x2C
    void* m_staticVars;   // 0x30
    RS2_MsgManager(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_MsgManager();
    static RS2_MsgManager* Create(SCR*);
    static long TRACK_MsgManager_Update(void*, unsigned long);
    long _MsgManager_Update();
};

// ---- RS2_MsgManager ----

// _MsgManager_Update__14RS2_MsgManagerFv
long RS2_MsgManager::_MsgManager_Update() {
    if (*(long*)((char*)m_initVars + 0xa4) != 0) MsgManager_UpdateMsg();
    if (*(long*)((char*)m_initVars + 0xcbc) != 0) {
        S_Message msg = *(S_Message*)((char*)m_initVars + 0xcb0);
        ((Message_LIB*)this)->MSGLIB_SendMessage(msg);
        *(long*)((char*)m_initVars + 0xcbc) = 0;
    }
    return 2;
}

// TRACK_MsgManager_Update__14RS2_MsgManagerFPvUl
long RS2_MsgManager::TRACK_MsgManager_Update(void* self, unsigned long) {
    return ((RS2_MsgManager*)self)->_MsgManager_Update();
}

// __ct__14RS2_MsgManagerFP3SCR
RS2_MsgManager::RS2_MsgManager(SCR* scr) : RS2_MsgManager_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__14RS2_MsgManagerFv
RS2_MsgManager::~RS2_MsgManager() {}

// Create__14RS2_MsgManagerFP3SCR
RS2_MsgManager* RS2_MsgManager::Create(SCR* scr) { return new RS2_MsgManager(scr); }

void RS2_MsgManager::StaticInit() { RS2_MsgManager_libs::StaticInit(); }
void RS2_MsgManager::Init(SCR* scr) {}

// Cast_Quest_LIB__14RS2_MsgManagerFv
Quest_LIB* RS2_MsgManager::Cast_Quest_LIB() {}
// Cast_Ingredient_LIB__14RS2_MsgManagerFv
Ingredient_LIB* RS2_MsgManager::Cast_Ingredient_LIB() {}
// Cast_Message_LIB__14RS2_MsgManagerFv
Message_LIB* RS2_MsgManager::Cast_Message_LIB() { return this; }
// Cast_CheckPoint_LIB__14RS2_MsgManagerFv
CheckPoint_LIB* RS2_MsgManager::Cast_CheckPoint_LIB() { return this; }
// Cast_Damage_LIB__14RS2_MsgManagerFv
Damage_LIB* RS2_MsgManager::Cast_Damage_LIB() {}

// foo__FP3SCR6object
void foo(SCR* scr, object o) {
    *(long*)SCR_go_GetUniverseInit() = 5;
}

void SingletonAccessors_StaticInit() {}
static void* _SingletonAccessors_vars;
void SingletonAccessors_Init() {
    _SingletonAccessors_vars = SCR_go_GetGlobalLibVars(0x1000015c);
}

// DegToRad__FP3SCR6objectf
float DegToRad(SCR* scr, object o, float f) { return f * 3.1415927f / 180.0f; }
// RadToDeg__FP3SCR6objectf
float RadToDeg(SCR* scr, object o, float f) { return 180.0f * f / 3.1415927f; }

// fAtan2__FP3SCR6objectff
float fAtan2(SCR* scr, object o, float a, float b) {
    if (a == a + b) {
        if (a >= 0.0f) return 1.5707964f;
        return -1.5707964f;
    }
    float r = MTH_FloatATan_C(a / b);
    if (b < 0.0f) {
        if (r <= 0.0f) return r + 3.1415927f;
        return r - 3.1415927f;
    }
    return r;
}

// NormalizeAngle__FP3SCR6objectf
float NormalizeAngle(SCR* scr, object o, float x) {
    if (x > 0.0f) {
        x = MTH_FloatModulo_C(x, 6.2831855f);
    } else {
        x = -MTH_FloatModulo_C(-x, 6.2831855f);
    }
    if (x > 3.1415927f) {
        x = x - 3.1415927f;
    } else if (x < -3.1415927f) {
        x += 3.1415927f;
    }
    return x;
}

// NormalizeAngle2Pi__FP3SCR6objectf
float NormalizeAngle2Pi(SCR* scr, object o, float x) {
    float r = MTH_FloatModulo_C(x, 6.2831855f);
    if (r < 0.0f) r += 6.2831855f;
    return r;
}

// AnglesBeNice__FP3SCR6objectRfRf
void AnglesBeNice(SCR* scr, object o, float& A, float& B) {
    float d = A - B;
    if (d > 3.1415927f) {
        B += 6.2831855f;
    } else if (d < -3.1415927f) {
        A += 6.2831855f;
    }
}

// AngleBlend__FP3SCR6objectfff
float AngleBlend(SCR* scr, object o, float a, float b, float t) {
    if (a > b) {
        float tmp = a;
        a = b;
        b = tmp;
        t = 1.0f - t;
    }
    float d = b - a;
    if (d > 3.1415927f) {
        d = -(6.2831855f - d);
    }
    return NormalizeAngle2Pi(scr, o, d * t + a);
}

// fAvgInit__FP3SCR6objectR6vectorf
void fAvgInit(SCR* scr, object o, vector& v, float f) {
    vector t(f, f, 0.0f);
    v = t;
}

// fAvgUpdate__FP3SCR6objectR6vectorfff
// NONMATCHING: 99% final-value register allocation differs (fmadds dest f0 vs f1)
void fAvgUpdate(SCR* scr, object o, vector& v, float val, float dt, float tau) {
    if (MTH_FloatNullEpsilon_C(dt) != 0) {
        v.x = (float)(double)val;
        v.y = val;
    } else {
        float mx = MTH_FloatMax_C(dt, tau);
        float x0 = v.x;
        float bl = MTH_FloatBlend_C(val, v.y, 0.5f);
        v.y = val;
        v.x = (bl - x0) * (tau / mx) + x0;
    }
}

// fAvgAngleInit__FP3SCR6objectR6vectorf
void fAvgAngleInit(SCR* scr, object o, vector& v, float f) {
    float a = NormalizeAngle2Pi(scr, o, f);
    vector t(a, a, 0.0f);
    v = t;
}

// fAvgAngleUpdate__FP3SCR6objectR6vectorfff
// NONMATCHING: 92% statement/temp scheduling of object copies and frsp
void fAvgAngleUpdate(SCR* scr, object o, vector& v, float val, float dt, float tau) {
    if (MTH_FloatNullEpsilon_C(dt) != 0) {
        v.x = (float)(double)val;
        v.y = val;
    } else {
        float mx = MTH_FloatMax_C(dt, tau);
        float x0 = v.x;
        float bl = AngleBlend(scr, o, val, v.y, 0.5f);
        AnglesBeNice(scr, o, x0, bl);
        float r = tau / mx;
        float res = NormalizeAngle2Pi(scr, o, (bl - x0) * r + x0);
        v.x = res;
        v.y = val;
    }
}

// vAvgInit__FP3SCR6objectR15MTH_tt_Matrix446vector
// NONMATCHING: 98% component load order (register assignment of x/y/z)
void vAvgInit(SCR* scr, object o, MTH_tt_Matrix44& m, vector v) {
    float z = v.z;
    float y = v.y;
    float x = v.x;
    m.m[0] = x;
    m.m[1] = x;
    m.m[4] = y;
    m.m[5] = y;
    m.m[8] = z;
    m.m[9] = z;
}

// vAvgUpdate__FP3SCR6objectR15MTH_tt_Matrix446vector6vectorf
// NONMATCHING: 95% load placement of the next Max() argument
vector vAvgUpdate(SCR* scr, object o, MTH_tt_Matrix44& m, vector b, vector c, float dt) {
    float mx = MTH_FloatMax_C(c.x, dt);
    float m0 = m.m[0];
    float bl = MTH_FloatBlend_C(b.x, m.m[1], 0.5f);
    float r = dt / mx;
    m.m[1] = b.x;
    float d0 = bl - m0;
    m.m[0] = d0 * r + m0;
    mx = MTH_FloatMax_C(c.y, dt);
    float m4 = m.m[4];
    bl = MTH_FloatBlend_C(b.y, m.m[5], 0.5f);
    r = dt / mx;
    m.m[5] = b.y;
    float d4 = bl - m4;
    m.m[4] = d4 * r + m4;
    mx = MTH_FloatMax_C(c.z, dt);
    float m8 = m.m[8];
    bl = MTH_FloatBlend_C(b.z, m.m[9], 0.5f);
    r = dt / mx;
    m.m[9] = b.z;
    float d8 = bl - m8;
    m.m[8] = d8 * r + m8;
    return vector(m.m[0], m.m[4], m.m[8]);
}

// DBG_Render2DBox__FP3SCR6objectl6vector6vectorUl
// NONMATCHING: 78% scheduling of the vector copies (CSE of component loads)
void DBG_Render2DBox(SCR* scr, object o, long cam, vector a, vector b, unsigned long col) {
    vector p0 = a;
    vector p1;
    p1.x = b.x;
    p1.y = a.y;
    p1.z = b.z;
    vector p2 = b;
    vector p3;
    p3.x = a.x;
    p3.y = b.y;
    p3.z = a.z;
    vector o0;
    CAM_View2Dto3D_C(cam, &p0, &o0);
    p0 = o0;
    vector o1;
    CAM_View2Dto3D_C(cam, &p1, &o1);
    p1 = o1;
    vector o2;
    CAM_View2Dto3D_C(cam, &p2, &o2);
    p2 = o2;
    vector o3;
    CAM_View2Dto3D_C(cam, &p3, &o3);
    p3 = o3;
    DBG_RenderTriangle_C(scr, &p0, &p1, &p2, col);
    DBG_RenderTriangle_C(scr, &p2, &p0, &p3, col);
}

// DBG_RenderPlane__FP3SCR6object6object6vector6vector
// NONMATCHING: 99% stack slot of the normalised temporary
void DBG_RenderPlane(SCR* scr, object o1, object o2, vector a, vector b) {
    OBJ_ScaleSet_C((OBJ*)o2.m_handle, 10.0f, 10.0f, 0.1f);
    OBJ_PosSet_C((OBJ*)o2.m_handle, &b);
    vector n(0.0f, 1.0f, 0.0f);
    vector cr;
    MTH_VecCrossProduct_C(&n, &a, &cr);
    if (MTH_VecNullEpsilon_C(&cr) != 0) {
        n = vector(0.0f, 0.0f, 1.0f);
    }
    vector nn;
    MTH_VecNormalize_C(&a, &nn);
    a = nn;
    OBJ_BankingSet_C((OBJ*)o2.m_handle, &a, &n);
    OBJ_BankingSet_C((OBJ*)o2.m_handle, &a, &n);
}

// OBJ_GetModifier__FP3SCR6object6objectUl
MDF* OBJ_GetModifier(SCR* scr, object o1, object o2, unsigned long k) {
    MDF* r = 0;
    long i = 0;
    while (OBJ_MDFGet_C((OBJ*)o2.m_handle, 0, i) != 0) {
        MDF* m = OBJ_MDFGet_C((OBJ*)o2.m_handle, 0, i);
        if (SCR_IsModel_C((SCR*)m, k)) {
            r = m;
            break;
        }
        i++;
    }
    return r;
}

// RayPlaneIntersection__FP3SCR6objectRlR6vector6vector6vector6vectorf
void RayPlaneIntersection(SCR* scr, object o, long& flag, vector& q, vector p, vector nrm, vector dir, float f) {
    vector nn;
    MTH_VecNormalize_C(&nrm, &nn);
    nrm = nn;
    float denom = MTH_VecDotProduct_C(&dir, &nrm);
    if (0.0f == denom) {
        flag = 0;
        return;
    }
    if (denom > 0.0f) {
        vector tn(-nrm.x, -nrm.y, -nrm.z);
        nrm = tn;
    }
    float t = -(f + MTH_VecDotProduct_C(&dir, &p)) / denom;
    if (t < 0.0f) {
        flag = 0;
        return;
    }
    flag = 1;
    q = p + t * nrm;
}

// SegmentBVIntersection__FP3SCR6object6vector6vector6vector6vectorR6vectorR6vector
long SegmentBVIntersection(SCR* scr, object o, vector A, vector B, vector C, vector D, vector& out1, vector& out2) {
    long count = 0;
    vector dir(B.x - A.x, B.y - A.y, B.z - A.z);
    float t1;
    float t2;
    vector q;
    if (MTH_FloatNullEpsilon_C(dir.x) == 0) {
        t1 = (C.x - A.x) / dir.x;
        if (t1 >= 0.0f && t1 <= 1.0f) {
            q = A + t1 * dir;
            if (q.y >= C.y && q.y <= D.y) {
                out1 = q;
                count = 1;
            }
        }
        float tc = (D.x - A.x) / dir.x;
        if (tc >= 0.0f && tc <= 1.0f) {
            if (count == 0) {
                q = A + tc * dir;
                if (q.y >= C.y && q.y <= D.y) {
                    out1 = q;
                    t1 = tc;
                    count++;
                }
            } else {
                q = A + tc * dir;
                if (q.y >= C.y && q.y <= D.y) {
                    out2 = q;
                    t2 = tc;
                    count++;
                }
            }
        }
    }
    if (MTH_FloatNullEpsilon_C(dir.y) == 0 && count != 2) {
        float ty = (C.y - A.y) / dir.y;
        if (ty >= 0.0f && ty <= 1.0f) {
            if (count == 0) {
                q = A + ty * dir;
                if (q.x >= C.x && q.x <= D.x) {
                    out1 = q;
                    t1 = ty;
                    count++;
                }
            } else {
                q = A + ty * dir;
                if (q.x >= C.x && q.x <= D.x) {
                    out2 = q;
                    t2 = ty;
                    count++;
                }
            }
        }
        ty = (D.y - A.y) / dir.y;
        if (ty >= 0.0f && ty <= 1.0f) {
            if (count == 0) {
                q = A + ty * dir;
                if (q.x >= C.x && q.x <= D.x) {
                    out1 = q;
                    t1 = ty;
                    count++;
                }
            } else {
                q = A + ty * dir;
                if (q.x >= C.x && q.x <= D.x) {
                    out2 = q;
                    t2 = ty;
                    count++;
                }
            }
        }
    }
    if (count == 2) {
        if (t1 > t2) {
            q = out1;
            out1 = out2;
            out2 = q;
        }
    }
    return count;
}

// SegmentScreenIntersection__FP3SCR6objectR6vectorR6vector
// NONMATCHING: 99% constant-pool register choice for 0.0/1.0
void SegmentScreenIntersection(SCR* scr, object o, vector& A, vector& B) {
    long flag = 0;
    float dx, dy;
    if (A.x > B.x) {
        dx = B.x - A.x;
        dy = B.y - A.y;
        flag = 1;
    } else {
        dx = A.x - B.x;
        dy = A.y - B.y;
    }
    if (0.0f == dx) {
        A.x = A.x;
        B.x = A.x;
        A.y = 0.0f;
        B.y = 1.0f;
    } else {
        float t = dy / dx;
        float c = A.y - t * A.x;
        A.y = c;
        if (c < 0.0f) {
            A.y = 0.0f;
            A.x = -c / t;
        } else if (c > 1.0f) {
            A.y = 1.0f;
            A.x = (1.0f - c) / t;
        } else {
            A.x = 0.0f;
        }
        float e = t + c;
        B.y = e;
        if (e < 0.0f) {
            B.y = 0.0f;
            B.x = -c / t;
        } else if (e > 1.0f) {
            B.y = 1.0f;
            B.x = (1.0f - c) / t;
        } else {
            B.x = 0.0f;
        }
    }
    if (flag != 0) {
        vector tmp = A;
        A = B;
        B = tmp;
    }
}

// ResolveSecondDegreeEquation__FP3SCR6objectfffRfRf
long ResolveSecondDegreeEquation(SCR* scr, object o, float a, float b, float c, float& x1, float& x2) {
    float D = b * b - 4.0f * a * c;
    long count = 0;
    float sg = MTH_FloatSign_C(D);
    if (0.0f == sg) {
        count = 1;
        x1 = (-b + MTH_FloatSqrt_C(D)) / (2.0f * a);
    } else if (1.0f == sg) {
        count = 2;
        x1 = (-b + MTH_FloatSqrt_C(D)) / (2.0f * a);
        x2 = (-b - MTH_FloatSqrt_C(D)) / (2.0f * a);
    }
    return count;
}

// ComputeCircleCircleIntersection__FP3SCR6object6vectorf6vectorfR6vectorR6vector
// NONMATCHING: 86% register allocation and op order inside the two branches
void ComputeCircleCircleIntersection(SCR* scr, object o, vector c1, float r1, vector c2, float r2, vector& o1, vector& o2) {
    float r1s = r1 * r1;
    float r2s = r2 * r2;
    float c1x2 = c1.x * c1.x;
    float c2x2 = c2.x * c2.x;
    float c1y2 = c1.y * c1.y;
    float c2y2 = c2.y * c2.y;
    float ax = MTH_FloatAbs_C(c1.x - c2.x);
    float ay = MTH_FloatAbs_C(c1.y - c2.y);
    if (ay > ax) {
        float t1 = (r2s - r1s) - c2x2;
        float dy = c1.y - c2.y;
        float dx = c1.x - c2.x;
        float s8 = (c1x2 + t1) - c2y2;
        float k = dx / dy;
        float m = (c1y2 + s8) / (2.0f * dy);
        float A = k * k + 1.0f;
        float B = (2.0f * c1.y * k - 2.0f * m * k) - 2.0f * c1.x;
        float C = (m * m + (c1x2 + c1y2) - r1s) - 2.0f * m * c1.y;
        long n = ResolveSecondDegreeEquation(scr, o, A, B, C, o1.x, o2.x);
        if (n != 0) o1.y = m - k * o1.x;
        if (n == 2) o2.y = m - k * o2.x;
    } else {
        float t1 = (r2s - r1s) - c2x2;
        float dy = c1.y - c2.y;
        float dx = c1.x - c2.x;
        float s8 = (c1x2 + t1) - c2y2;
        float k = dy / dx;
        float m = (c1y2 + s8) / (2.0f * dx);
        float A = k * k + 1.0f;
        float B = (2.0f * c1.x * k - 2.0f * m * k) - 2.0f * c1.y;
        float C = (m * m + (c1x2 + c1y2) - r1s) - 2.0f * m * c1.x;
        long n = ResolveSecondDegreeEquation(scr, o, A, B, C, o1.y, o2.y);
        if (n != 0) o1.x = m - k * o1.y;
        if (n == 2) o2.x = m - k * o2.y;
    }
    o1.z = 0.0f;
    o2.z = 0.0f;
}

// Utilities_StaticInit__Fv
// Utilities_Init__Fv
static void* _Utilities_vars;
void Utilities_StaticInit() {}
void Utilities_Init() {
    _Utilities_vars = SCR_go_GetGlobalLibVars(0x10000334);
}

// _LD_Activate_Event__FP3SCR6object6objectl
void _LD_Activate_Event(SCR* scr, object o1, object o2, long p) {
    if (o2.m_handle != 0) {
        MDF* m = OBJ_MDFGet_C((OBJ*)o1.m_handle, 0xd, p);
        if (m != 0) MDF_ControlApplySet_C(m, 1);
    }
}

// _LD_Desactivate_Event__FP3SCR6object6objectl
void _LD_Desactivate_Event(SCR* scr, object o1, object o2, long p) {
    if (o2.m_handle != 0) {
        MDF* m = OBJ_MDFGet_C((OBJ*)o1.m_handle, 0xd, p);
        if (m != 0) MDF_ControlApplySet_C(m, 0);
    }
}

// _LD_Teleport__FP3SCR6object6object6object
void _LD_Teleport(SCR* scr, object o1, object o2, object o3) {
    if (o2.m_handle != 0) {
        if (o3.m_handle != 0) {
            vector p;
            OBJ_PosGet_C((OBJ*)o3.m_handle, &p);
            OBJ_PosSet_C((OBJ*)o2.m_handle, &p);
        }
    }
}

// _LD_RulePause__FP3SCR6object16SCR_tt_TypeRule_
void _LD_RulePause(SCR* scr, object o, SCR_tt_TypeRule_ r) {
    SCR_RulePause_C(scr, &r);
}

// _LD_PauseThisRule__FP3SCR6object
void _LD_PauseThisRule(SCR* scr, object o) {
    SCR_RulePauseMe_C(scr);
}

void LD_LIB_StaticInit() {}
