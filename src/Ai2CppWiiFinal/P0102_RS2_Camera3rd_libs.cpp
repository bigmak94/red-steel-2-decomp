#include "ai2cpp/interfaces.h"
#include "ai2cpp/vector_ops.h"

struct MDF;
struct MTH_tt_Curve;
struct MTH_tt_Matrix44;
struct SCR_tt_Function_;

void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
void SCR_AddFilter_C(long a, long b, long c, long d, long e);
void SCR_TrackCurChange_C(SCR_tt_Function_* fn);
void MDF_ControlApplySet_C(MDF* mdf, long v);
void* MDF_OwnerGet_C(MDF* mdf);
void* RAY_CastWorld_C(MTH_tt_Vector3* from, MTH_tt_Vector3* to, long flags);
void RAY_PosGet_C(MTH_tt_Vector3* out);
float MTH_VecDistance_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
float MTH_FloatLimit_C(float v, float lo, float hi);
float DegToRad(SCR* scr, object o, float a);
float TIME_GetDT_C();
long IO_JoystickButtonPressed_C(long a, long b);
float fAvgUpdate(SCR* scr, object o, vector& v, float a, float b, float c);
float fAvgAngleUpdate(SCR* scr, object o, vector& v, float a, float b, float c);
vector vAvgUpdate(SCR* scr, object o, MTH_tt_Matrix44& m, vector a, vector b, float dt);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* out);
void OBJ_BankingGet_C(OBJ* o, MTH_tt_Vector3* out);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* out);
void OBJ_PosSet_C(OBJ* o, MTH_tt_Vector3* p);
void OBJ_SightSet_C(OBJ* o, MTH_tt_Vector3* p, MTH_tt_Vector3* s);
void MTH_VecBlend_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b, float t, MTH_tt_Vector3* out);
void MTH_VecBlendRotate_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b, float t, MTH_tt_Vector3* out);
void MTH_VecRotate_C(MTH_tt_Vector3* a, float ang, MTH_tt_Vector3* b, MTH_tt_Vector3* out);
float MTH_VecAngle_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c);
void MTH_VecCrossProduct_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* out);
float MTH_FloatCurve_C(MTH_tt_Curve* c, float v);
extern void* lbl_1_bss_3A0;
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);

// Declared only (defined in another packet).
class RS2_PlayerController_libs {
public:
    object PC_GetPawnObj();
};

struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
#define CF(off) (*(float*)((char*)m_vars + (off)))
#define CV(off) (*(vector*)((char*)m_vars + (off)))
#define CP(off) (*(void**)((char*)m_vars + (off)))

class RS2_Camera3rd_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_Camera3rd_Functions_Init_14;   // 0x14
    void* m_Camera3rd_Public_Init_18;   // 0x18
    RS2_Camera3rd_libs(SCR* scr);
    virtual ~RS2_Camera3rd_libs();
    long Cam3rd_GetViewportIndex();
    void Cam3rd_SetPawn(object p);
    void Cam3rd_UpdateTilt();
    void Cam3rd_UpdateRail();
    void Cam3rd_UpdateSecureCamera();
    void Cam3rd_UpdateIdealCamera();
    void Cam3rd_UpdateCameraRailCursor();
    void Cam3rd_UpdateFocal();
    void Cam3rd_ComputeCollisions();
    void Cam3rd_ApplyTransformations();
    static void Camera3rd_Functions_StaticInit();
    void* Camera3rd_Functions_Init(SCR* scr);
    static void Camera3rd_Public_StaticInit();
    void* Camera3rd_Public_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

// Cam3rd_GetViewportIndex__18RS2_Camera3rd_libsFv
long RS2_Camera3rd_libs::Cam3rd_GetViewportIndex() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_vars + 0x44);
}

// Cam3rd_SetPawn__18RS2_Camera3rd_libsF6object
// NONMATCHING: 89% object copy/reload order around SCR_go_GetUniverseInit (store to +0x48 must follow the handle compare)
void RS2_Camera3rd_libs::Cam3rd_SetPawn(object p) {
    SCR2CPP_Context ctx(m_scr);
    CP(0x4c) = p.m_handle;
    char* u = (char*)SCR_go_GetUniverseInit();
    void* hz = p.m_handle;
    CP(0x48) = *(void**)(u + 0x13e70);
    if (hz == 0) {
        MDF_ControlApplySet_C((MDF*)m_scr, 0);
    } else {
        MDF_ControlApplySet_C((MDF*)m_scr, 1);
        SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_3A0);
    }
}

// Cam3rd_UpdateTilt__18RS2_Camera3rd_libsFv
// NONMATCHING: 87% object copy temp register (this moves to r30) and extra float constant ordering
void RS2_Camera3rd_libs::Cam3rd_UpdateTilt() {
    SCR2CPP_Context ctx(m_scr);
    float f31, f30;
    if (IO_JoystickButtonPressed_C(0x14, 0x1000)) {
        f31 = -1.0f;
        f30 = CF(0x40);
    } else if (IO_JoystickButtonPressed_C(0x14, 0x4000)) {
        f31 = 1.0f;
        f30 = CF(0x3c);
    } else {
        f31 = 0.0f;
        f30 = CF(0x38);
    }
    float dt = TIME_GetDT_C();
    object o = *(object*)&m_obj;
    CF(0xcc) = fAvgUpdate(m_scr, o, CV(0x120), f31, f30, dt);
    CF(0xcc) = MTH_FloatLimit_C(CF(0xcc), -1.0f, 1.0f);
}

// Cam3rd_UpdateRail__18RS2_Camera3rd_libsFv
// NONMATCHING: 82% out-of-line vector ctor __ct__6vectorFfff is inlined here; temp/copy layout differs
void RS2_Camera3rd_libs::Cam3rd_UpdateRail() {
    SCR2CPP_Context ctx(m_scr);
    vector p9c = vector(CF(0x28), CF(0x28), CF(0x28));
    vector pa8;
    OBJ_PosGet_C((OBJ*)CP(0x4c), &pa8);
    object o14 = *(object*)&m_obj;
    float dt = TIME_GetDT_C();
    CV(0x50) = vAvgUpdate(m_scr, o14, *(MTH_tt_Matrix44*)((char*)m_vars + 0xd4), pa8, p9c, dt);
    vector v78;
    OBJ_BankingGet_C((OBJ*)CP(0x4c), &v78);
    object o10 = *(object*)&m_obj;
    float a10 = DegToRad(m_scr, o10, CF(0x0));
    vector v84;
    OBJ_SightGet_C((OBJ*)CP(0x4c), &v84);
    vector vcc;
    MTH_VecRotate_C(&v84, a10, &v78, &vcc);
    vector v60;
    OBJ_BankingGet_C((OBJ*)CP(0x4c), &v60);
    vector v6c(0.0f, 1.0f, 0.0f);
    float ang = MTH_VecAngle_C(&v6c, &vcc, &v60);
    object oc = *(object*)&m_obj;
    float dt2 = TIME_GetDT_C();
    float r = fAvgAngleUpdate(m_scr, oc, CV(0x114), ang, CF(0x2c), dt2);
    vector v3c;
    OBJ_BankingGet_C((OBJ*)CP(0x4c), &v3c);
    vector v48(0.0f, 1.0f, 0.0f);
    vector v54;
    MTH_VecRotate_C(&v48, -r, &v3c, &v54);
    CV(0x5c) = v54;
    vector v30;
    OBJ_BankingGet_C((OBJ*)CP(0x4c), &v30);
    CV(0x68) = v30;
    vector v24;
    MTH_VecCrossProduct_C(&CV(0x5c), &CV(0x68), &v24);
    CV(0x74) = v24;
    object o8 = *(object*)&m_obj;
    float c = MTH_FloatCurve_C((MTH_tt_Curve*)CP(0x30), CF(0xcc));
    float a8 = DegToRad(m_scr, o8, c);
    vector v18;
    MTH_VecRotate_C(&CV(0x5c), a8, &CV(0x74), &v18);
    CV(0x5c) = v18;
}

// Cam3rd_UpdateSecureCamera__18RS2_Camera3rd_libsFv
// NONMATCHING: 96% object copy scheduling before MTH_FloatCurve_C
void RS2_Camera3rd_libs::Cam3rd_UpdateSecureCamera() {
    SCR2CPP_Context ctx(m_scr);
    CV(0x80) = CV(0x50);
    vector t4c = CV(0x74) * CF(0x4);
    CV(0x80) += t4c;
    vector t40 = CV(0x5c) * (-CF(0x8));
    CV(0x80) += t40;
    vector t34 = CV(0x68) * CF(0xc);
    CV(0x80) += t34;
    object o = ObjFromHandle((long)m_obj);
    float c = MTH_FloatCurve_C((MTH_tt_Curve*)CP(0x34), CF(0xcc));
    float ang = DegToRad(m_scr, o, c);
    vector t28;
    MTH_VecRotate_C(&CV(0x5c), ang, &CV(0x74), &t28);
    CV(0x8c) = t28;
    vector t1c;
    MTH_VecRotate_C(&CV(0x68), ang, &CV(0x74), &t1c);
    CV(0x98) = t1c;
    object o8 = *(object*)&m_obj;
    MTH_tt_Vector3* p5c = (MTH_tt_Vector3*)&CV(0x5c);
    float ang2 = DegToRad(m_scr, o8, CF(0x10));
    vector t10;
    MTH_VecRotate_C(&CV(0x98), ang2, p5c, &t10);
    CV(0x98) = t10;
}

// Cam3rd_UpdateIdealCamera__18RS2_Camera3rd_libsFv
// NONMATCHING: 96% object copy scheduling before MTH_FloatCurve_C
void RS2_Camera3rd_libs::Cam3rd_UpdateIdealCamera() {
    SCR2CPP_Context ctx(m_scr);
    CV(0xa4) = CV(0x50);
    vector t4c = CV(0x5c) * (-CF(0x18));
    CV(0xa4) += t4c;
    vector t40 = CV(0x68) * CF(0x1c);
    CV(0xa4) += t40;
    vector t34 = CV(0x74) * CF(0x14);
    CV(0xa4) += t34;
    object o = *(object*)&m_obj;
    float c = MTH_FloatCurve_C((MTH_tt_Curve*)CP(0x34), CF(0xcc));
    float ang = DegToRad(m_scr, o, c);
    vector t28;
    MTH_VecRotate_C(&CV(0x5c), ang, &CV(0x74), &t28);
    CV(0xb0) = t28;
    vector t1c;
    MTH_VecRotate_C(&CV(0x68), ang, &CV(0x74), &t1c);
    CV(0xbc) = t1c;
    object o8 = *(object*)&m_obj;
    MTH_tt_Vector3* p5c = (MTH_tt_Vector3*)&CV(0x5c);
    float ang2 = DegToRad(m_scr, o8, CF(0x20));
    vector t10;
    MTH_VecRotate_C(&CV(0xbc), ang2, p5c, &t10);
    CV(0xbc) = t10;
}

// Cam3rd_UpdateCameraRailCursor__18RS2_Camera3rd_libsFv
void RS2_Camera3rd_libs::Cam3rd_UpdateCameraRailCursor() {
    SCR2CPP_Context ctx(m_scr);
    CF(0xc8) = 1.0f;
    CF(0xc8) = MTH_FloatLimit_C(CF(0xc8), 0.0f, 1.0f);
}

// Cam3rd_UpdateFocal__18RS2_Camera3rd_libsFv
void RS2_Camera3rd_libs::Cam3rd_UpdateFocal() {
    SCR2CPP_Context ctx(m_scr);
    object o = *(object*)&m_obj;
    CF(0xd0) = DegToRad(m_scr, o, CF(0x24));
}

// Cam3rd_ComputeCollisions__18RS2_Camera3rd_libsFv
void RS2_Camera3rd_libs::Cam3rd_ComputeCollisions() {
    SCR2CPP_Context ctx(m_scr);
    SCR_AddFilter_C(0x10001, 0x14, 0, 0, 0);
    vector d(CF(0xa4) - CF(0x80), CF(0xa8) - CF(0x84), CF(0xac) - CF(0x88));
    MDF* hit = (MDF*)RAY_CastWorld_C(&CV(0x80), &d, 0);
    if (hit == 0) goto END;
    {
        object pawn = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)CP(0x48)))->PC_GetPawnObj();
        void* ph = pawn.m_handle;
        if (MDF_OwnerGet_C(hit) == ph) goto END;
    }
    {
        vector hp;
        RAY_PosGet_C(&hp);
        float d1 = MTH_VecDistance_C(&CV(0x80), &hp);
        float d2 = MTH_VecDistance_C(&CV(0x80), &CV(0xa4));
        CF(0xc8) = d1 / d2;
        CF(0xc8) = MTH_FloatLimit_C(CF(0xc8), 0.0f, 1.0f);
    }
END:
    ;
}

// Cam3rd_ApplyTransformations__18RS2_Camera3rd_libsFv
void RS2_Camera3rd_libs::Cam3rd_ApplyTransformations() {
    SCR2CPP_Context ctx(m_scr);
    vector pos;
    MTH_VecBlend_C(&CV(0x80), &CV(0xa4), CF(0xc8), &pos);
    OBJ_PosSet_C(m_obj, &pos);
    vector rb;
    vector ra;
    MTH_VecBlendRotate_C(&CV(0x98), &CV(0xbc), CF(0xc8), &ra);
    MTH_VecBlendRotate_C(&CV(0x8c), &CV(0xb0), CF(0xc8), &rb);
    OBJ_SightSet_C(m_obj, &rb, &ra);
}

// __ct__18RS2_Camera3rd_libsFP3SCR
RS2_Camera3rd_libs::RS2_Camera3rd_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_Camera3rd_Functions_Init_14 = Camera3rd_Functions_Init(scr);
    m_Camera3rd_Public_Init_18 = Camera3rd_Public_Init(scr);
}

// __dt__18RS2_Camera3rd_libsFv
RS2_Camera3rd_libs::~RS2_Camera3rd_libs() {}

// StaticInit__18RS2_Camera3rd_libsFv
void RS2_Camera3rd_libs::StaticInit() {
    Camera3rd_Functions_StaticInit();
    Camera3rd_Public_StaticInit();
}

// Init__18RS2_Camera3rd_libsFP3SCR
void RS2_Camera3rd_libs::Init(SCR* scr) {
    m_Camera3rd_Functions_Init_14 = Camera3rd_Functions_Init(scr);
    m_Camera3rd_Public_Init_18 = Camera3rd_Public_Init(scr);
}

// Camera3rd_Functions_StaticInit__18RS2_Camera3rd_libsFv
void RS2_Camera3rd_libs::Camera3rd_Functions_StaticInit() {
    lbl_1_bss_3A0 = LOA_pt_KeySearchRealAddress(0xa0001b23, 0);
}

// Camera3rd_Functions_Init__18RS2_Camera3rd_libsFP3SCR
void* RS2_Camera3rd_libs::Camera3rd_Functions_Init(SCR* scr) { return 0; }

// Camera3rd_Public_StaticInit__18RS2_Camera3rd_libsFv
void RS2_Camera3rd_libs::Camera3rd_Public_StaticInit() {}

// Camera3rd_Public_Init__18RS2_Camera3rd_libsFP3SCR
void* RS2_Camera3rd_libs::Camera3rd_Public_Init(SCR* scr) { return 0; }
