#pragma pool_data on
#pragma merge_float_consts on
#include "ai2cpp/interfaces.h"
#include "ai2cpp/vector_ops.h"

struct ZDE;
struct SCR_tt_Function_;
void OBJ_ControlApplySet_C(OBJ* o, long v);
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
OBJ* OBJ_GetModifier(SCR* scr, object a, object b, unsigned long k);
void* SCR_go_GetNativeObject(SCR* scr);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void ZDE_SortRef_C(ZDE* z, long a);
long ZDE_TypeGet_C(ZDE* z);
float ZDE_SizeGet_C(ZDE* z);
void ZDE_GetMin_C(ZDE* z, MTH_tt_Vector3* v);
void ZDE_GetMax_C(ZDE* z, MTH_tt_Vector3* v);
long ZDE_ZdeMdfGetAllOverlaps_C(ZDE* z, OBJ** arr, long max, long flag);
float TIME_GetDT_C();
float MTH_VecNorm_C(MTH_tt_Vector3* v);
float MTH_VecSqrNorm_C(MTH_tt_Vector3* v);
void MTH_VecSetNormalize_C(MTH_tt_Vector3* v);
long MTH_VecNullEpsilon_C(MTH_tt_Vector3* v);
long MTH_FloatNullEpsilon_C(float f);
float MTH_FloatPow_C(float a, float b);
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);

// Script-side state of the Geea_Manager library (only the count query is used here).
class Geea_Manager_libs {
public:
    long GeeaManager_GetEnemyActiveCount();
};

// Native mover object (vtable slot at +0x20 is the query used here).
class GEEA_Mover_libs : public virtual SCR2CPP_Root {
public:
    virtual void gm_f0();
    virtual void gm_f1();
    virtual void gm_f2();
    virtual void gm_f3();
    virtual void gm_f4();
    virtual void gm_f5();
    virtual long gm_f6();
    void GEEA_Mover_AddExternalForce(vector v);
};

// Static (bss) block of the Repulseur functions.
// (pooled: separate statics in address order; the unit's static initializer fn_1_2077D0 constructs the two objects)
static object lbl_1_bss_C70;
static unsigned long lbl_1_bss_C74;
static object lbl_1_bss_C78;

// m_initVars layout of the Repulseur.
struct GeeaRepIV {
    ZDE* zde;         // +0x0
    float f4;         // +0x4
    float f8;         // +0x8
    float fC;         // +0xC
    float f10;        // +0x10
    long k14;         // +0x14
    float f18;        // +0x18
    float f1C;        // +0x1C
    float f20;        // +0x20
    float f24;        // +0x24
    float f28;        // +0x28
    long f2C;         // +0x2C
    long f30;         // +0x30
};

class Geea_Repulseur_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    long m_funcInit;   // 0x14
    Geea_Repulseur_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~Geea_Repulseur_libs();
    long Geea_Repulseur_Functions_Init(SCR*);
    static void Geea_Repulseur_Functions_StaticInit();
    long Geea_Repulseur_Initialize();
    void Geea_Repulseur_Update();
    long TExec_Geea_Repulseur_Activate(ViD_tt_Stock_&);
    long TExec_Geea_Repulseur_UnActivate(ViD_tt_Stock_&);
    static long TRIGGER_TExec_Geea_Repulseur_Activate(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Geea_Repulseur_UnActivate(void*, ViD_tt_Stock_&);
};

long Geea_Repulseur_libs::TExec_Geea_Repulseur_Activate(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    OBJ_ControlApplySet_C(m_obj, 1);
    return 0;
}

long Geea_Repulseur_libs::TExec_Geea_Repulseur_UnActivate(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    OBJ_ControlApplySet_C(m_obj, 0);
    return 0;
}

inline vector ZdeMinOf(ZDE* z) { vector r; ZDE_GetMin_C(z, (MTH_tt_Vector3*)&r); return r; }
inline vector ZdeMaxOf(ZDE* z) { vector r; ZDE_GetMax_C(z, (MTH_tt_Vector3*)&r); return r; }

long Geea_Repulseur_libs::Geea_Repulseur_Initialize() {
    SCR2CPP_Context ctx(m_scr);
    ((GeeaRepIV*)m_initVars)->zde = (ZDE*)OBJ_MDFGet_C(m_obj, 0x13, ((GeeaRepIV*)m_initVars)->k14);
    ZDE_SortRef_C(((GeeaRepIV*)m_initVars)->zde, 2);
    if (ZDE_TypeGet_C(((GeeaRepIV*)m_initVars)->zde) == 0) {
        ((GeeaRepIV*)m_initVars)->f4 = ZDE_SizeGet_C(((GeeaRepIV*)m_initVars)->zde);
    } else {
        vector d = ZdeMaxOf(((GeeaRepIV*)m_initVars)->zde) - ZdeMinOf(((GeeaRepIV*)m_initVars)->zde);
        if (((GeeaRepIV*)m_initVars)->f2C != 0) {
            d.z = 0.0f;
        }
        float nrm = MTH_VecNorm_C((MTH_tt_Vector3*)&d);
        float half = 0.5f;
        ((GeeaRepIV*)m_initVars)->f4 = nrm * half;
    }
    if (((GeeaRepIV*)m_initVars)->f18 > 0.0f) {
        ((GeeaRepIV*)m_initVars)->f8 = ((GeeaRepIV*)m_initVars)->f4 * ((GeeaRepIV*)m_initVars)->f18;
    } else if (((GeeaRepIV*)m_initVars)->f1C > 0.0f) {
        ((GeeaRepIV*)m_initVars)->f8 = ((GeeaRepIV*)m_initVars)->f1C;
    } else {
        ((GeeaRepIV*)m_initVars)->f8 = 0.0f;
    }
    ((GeeaRepIV*)m_initVars)->fC = ((GeeaRepIV*)m_initVars)->f4 * ((GeeaRepIV*)m_initVars)->f4;
    ((GeeaRepIV*)m_initVars)->f10 = ((GeeaRepIV*)m_initVars)->f8 * ((GeeaRepIV*)m_initVars)->f8;
    return ((GeeaRepIV*)m_initVars)->zde != 0;
}

// NONMATCHING: 98% register allocation / stack-slot order of the loop locals (logic matches)
void Geea_Repulseur_libs::Geea_Repulseur_Update() {
    SCR2CPP_Context ctx(m_scr);
    if (((Geea_Manager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_C70.m_handle, 0, 0)))->GeeaManager_GetEnemyActiveCount() > 0) {
        OBJ* ov[8];
        ov[0] = 0; ov[1] = 0; ov[2] = 0; ov[3] = 0;
        ov[4] = 0; ov[5] = 0; ov[6] = 0; ov[7] = 0;
        float dt = TIME_GetDT_C();
        long n = ZDE_ZdeMdfGetAllOverlaps_C(((GeeaRepIV*)m_initVars)->zde, ov, 8, 1);
        long off = 0;
        for (long i = 0; i < n; i++) {
            OBJ* mdf = OBJ_GetModifier(m_scr, *(object*)&m_obj, *(object*)((char*)ov + off), lbl_1_bss_C74);
            if (mdf != 0) {
                if (((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)mdf))->gm_f6()) {
                    vector pa;
                    OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&pa);
                    vector pb;
                    OBJ_PosGet_C(*(OBJ**)((char*)ov + off), (MTH_tt_Vector3*)&pb);
                    vector d;
                    d = pb - pa;
                    if (((GeeaRepIV*)m_initVars)->f2C != 0) {
                        d.z = 0.0f;
                    }
                    float sq = MTH_VecSqrNorm_C((MTH_tt_Vector3*)&d);
                    if (MTH_FloatNullEpsilon_C(sq)) {
                        vector pc;
                        OBJ_PosGet_C((OBJ*)lbl_1_bss_C78.m_handle, (MTH_tt_Vector3*)&pc);
                        vector pm;
                        OBJ_PosGet_C(m_obj, (MTH_tt_Vector3*)&pm);
                        d = pm - pc;
                        if (((GeeaRepIV*)m_initVars)->f2C != 0) {
                            d.z = 0.0f;
                        }
                        if (MTH_VecNullEpsilon_C((MTH_tt_Vector3*)&d)) {
                            d = vector(0.0f, 1.0f, 0.0f);
                        }
                    }
                    if (sq <= ((GeeaRepIV*)m_initVars)->fC) {
                        if (((GeeaRepIV*)m_initVars)->f30 != 0) {
                            MTH_VecSetNormalize_C((MTH_tt_Vector3*)&d);
                            float k = sq / ((GeeaRepIV*)m_initVars)->fC;
                            d.x = d.x / k;
                            d.y = d.y / k;
                            d.z = d.z / k;
                            vector a = d * ((GeeaRepIV*)m_initVars)->f20;
                            vector b = a * dt;
                            ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)mdf))->GEEA_Mover_AddExternalForce(b);
                        } else {
                            if (sq <= ((GeeaRepIV*)m_initVars)->f10) {
                                vector c = d * ((GeeaRepIV*)m_initVars)->f20;
                                vector e = c * dt;
                                ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)mdf))->GEEA_Mover_AddExternalForce(e);
                            } else {
                                MTH_VecSetNormalize_C((MTH_tt_Vector3*)&d);
                                float t = (sq - ((GeeaRepIV*)m_initVars)->f10) / (((GeeaRepIV*)m_initVars)->fC - ((GeeaRepIV*)m_initVars)->f10);
                                float r = 1.0f - t;
                                if (1.0f != ((GeeaRepIV*)m_initVars)->f24) {
                                    if (2.0f == ((GeeaRepIV*)m_initVars)->f24) {
                                        r = r * r;
                                    } else {
                                        r = MTH_FloatPow_C(r, ((GeeaRepIV*)m_initVars)->f24);
                                    }
                                }
                                vector g = d * (r * ((GeeaRepIV*)m_initVars)->f20);
                                vector h = g * dt;
                                ((GEEA_Mover_libs*)SCR_go_GetNativeObject((SCR*)mdf))->GEEA_Mover_AddExternalForce(h);
                            }
                        }
                    }
                }
            }
            off += 4;
        }
    }
}

long Geea_Repulseur_libs::TRIGGER_TExec_Geea_Repulseur_Activate(void* self, ViD_tt_Stock_& stk) {
    return ((Geea_Repulseur_libs*)self)->TExec_Geea_Repulseur_Activate(stk);
}

long Geea_Repulseur_libs::TRIGGER_TExec_Geea_Repulseur_UnActivate(void* self, ViD_tt_Stock_& stk) {
    return ((Geea_Repulseur_libs*)self)->TExec_Geea_Repulseur_UnActivate(stk);
}

#pragma push
#pragma opt_propagation off
void Geea_Repulseur_libs::Geea_Repulseur_Functions_StaticInit() {
    lbl_1_bss_C78.m_handle = (void*)LOA_pt_KeySearchRealAddress(0x1000014e, 0);
    lbl_1_bss_C74 = 0xa930001a;
    lbl_1_bss_C70.m_handle = (void*)LOA_pt_KeySearchRealAddress(0xa9300199, 0);
}
#pragma pop

#pragma dont_inline on
long Geea_Repulseur_libs::Geea_Repulseur_Functions_Init(SCR* scr) {
    return 0;
}
#pragma dont_inline off

Geea_Repulseur_libs::Geea_Repulseur_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_funcInit = Geea_Repulseur_Functions_Init(scr);
}

Geea_Repulseur_libs::~Geea_Repulseur_libs() {}

void Geea_Repulseur_libs::StaticInit() {
    Geea_Repulseur_Functions_StaticInit();
}

void Geea_Repulseur_libs::Init(SCR* scr) {
    m_funcInit = Geea_Repulseur_Functions_Init(scr);
}
