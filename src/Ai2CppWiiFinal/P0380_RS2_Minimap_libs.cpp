#include "ai2cpp/interfaces.h"

// Engine / script API used by this file (declared locally).
long SCR_ObjMe_C();
object Global_DuplicateInMyWorld(SCR* scr, object a, object b, object c);
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
void DBG_Error_C(char* s);
void DBG_TraceString_C(SCR* scr, long lvl, char* s);
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long flags);
OBJ* OBJ_MDFGet_C(OBJ* o, long a, long b);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_PosSet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_BankingGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightSet_C(OBJ* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void OBJ_ScaleSet_C(OBJ* o, float x, float y, float z);
void OBJ_ControlSet_C(OBJ* o, long a, long b);
void OBJ_ControlRenderSet_C(OBJ* o, long a);
void OBJ_HieSetFather_C(OBJ* o, OBJ* father);
void VIS_ZListOrderSet_C(VIS* v, long a);
long MATANIM_CreateInstanceAnim_C(VIS* v, long a);
void MATANIM_SetInt_C(long a, long b, long c, long d);
long MATANIM_GetInt_C(long a, long b, long c);
void MATANIM_SetFloat_C(long a, long b, long c, float f);
void MATANIM_SetFloat2_C(long a, long b, long c, float f, float g);
float MTH_FloatLimit_C(float a, float b, float c);
float MTH_FloatMax_C(float a, float b);
float MTH_VecAngle_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c);
float MTH_VecSqrDistance_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
OBJ* SCR_MainActorGet_C(long a);
float TIME_GetDT_C();
struct MTH_tt_Matrix44 { float m[16]; };
void OBJ_ScaleGetM44_C(OBJ* o, MTH_tt_Matrix44* m);
void OBJ_MatrixGetM44_C(OBJ* o, MTH_tt_Matrix44* m);
void OBJ_MatrixSetM44_C(OBJ* o, MTH_tt_Matrix44* m);
void OBJ_RotateGlobalY_C(OBJ* o, float f);
void OBJ_RestoreInitPos_C(OBJ* o);
void OBJ_BVMinGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_BVMaxGet_C(OBJ* o, MTH_tt_Vector3* v);

class RS2_PathKey_libs {
public:
    long PathKey_CanLeadToObjective();
    long PathKey_LevelByAreaGet(long a);
    long PathKey_IsEntrance();
    long PathKey_IsClosed();
    long PathKey_AreaByIndexGet(long a);
    long PathKey_ArrowPointFront();
};

class RS2_MinimapManager_libs {
public:
    void MinimapManager_Reset();
    void MinimapManager_IconsNofityUpdateNeeded(long a);
    object MinimapManager_GetMinimapScaleGao();
    object MinimapManager_GetMinimapIconScaleGao();
    void MinimapManager_Register(object o);
};

class RS2_Minimap_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0xC
    void* m_initVars;   // 0x10
    void* m_staticVars;   // 0x14
    char m_pad18[0x10];   // unknown members up to 0x28
    // own part ends at 0x28 (virtual Root starts there in a standalone object)
    RS2_Minimap_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Minimap_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    // non-virtual members (from the original symbols; return types inferred, check them)
    long Minimap_Base_Init(SCR*);
    static void Minimap_Base_StaticInit();
    long Minimap_CB_Init(SCR*);
    static void Minimap_CB_StaticInit();
    void Minimap_ChangeCurrentLevel(long);
    long Minimap_Checkpoint_Init(SCR*);
    static void Minimap_Checkpoint_StaticInit();
    void Minimap_CornerMode();
    long Minimap_FirstInit(ViD_tt_Stock_&);
    long Minimap_GetCurrentMapAreaCode();
    long Minimap_GetCurrentMapArea();
    long Minimap_GetCurrentMapLevel();
    long Minimap_GetCurrentMapPart();
    long Minimap_GetMapPart(long, long);
    vector Minimap_GetMapPartsAveragePosition();
    void Minimap_GotoNextMovingStyle();
    void Minimap_HideAllPart();
    void Minimap_HideIconOutOfMask();
    void Minimap_HideMode();
    void Minimap_Hide();
    void Minimap_Init(object);
    long Minimap_IsActivated();
    long Minimap_LastInit(ViD_tt_Stock_&);
    void Minimap_ObjectAdd(object, long);
    void Minimap_ObjectIconHide();
    void Minimap_ObjectIconInit();
    void Minimap_ObjectModifyState(object, long);
    void Minimap_ObjectRemove(object);
    long Minimap_OnDestroy(ViD_tt_Stock_&);
    void Minimap_PartInit();
    void Minimap_PlayerArrowInit();
    long Minimap_Public_Init(SCR*);
    static void Minimap_Public_StaticInit();
    void Minimap_RotateUV();
    void Minimap_Rotate();
    void Minimap_Scale();
    void Minimap_SetActivate(long);
    void Minimap_SetCurrentMapArea(long, long, object, long);
    void Minimap_SetCurrentMapPart(long, object, long);
    void Minimap_SetMaskActive(long);
    void Minimap_SetNoMaskUV();
    void Minimap_ShowAllIcons();
    void Minimap_TranslateUV();
    void Minimap_Translate();
    void Minimap_UpdateIconsLight();
    void Minimap_UpdateIconsStates();
    void Minimap_UpdateIcons();
    void Minimap_UpdatePlayerIcon();
    void Minimap_Update(long);
    static long TRIGGER_Minimap_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_Minimap_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_Minimap_OnDestroy(void*, ViD_tt_Stock_&);
};

// Static (per-file) script statics: labels lbl_1_bss_E08 / E10 / E14 in the original.
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
struct SCR_tt_Signal_ { long a, b, c; char pad[0x54 - 12]; };
void SCR_CBAdd_C(SCR* scr, long id, SCR_tt_Signal_* sig);
long SCR_CreateSignal(SCR* scr, char* name, long (*fn)(void*, ViD_tt_Stock_&));
static void* lbl_1_bss_E08;
static void* lbl_1_bss_E10;
static void* lbl_1_bss_E14;

// Minimap_IsActivated__16RS2_Minimap_libsFv
long RS2_Minimap_libs::Minimap_IsActivated() {
    SCR2CPP_Context ctx(m_scr);
    long v = *(long*)((char*)m_vars + 4);
    return v;
}

// Minimap_SetActivate__16RS2_Minimap_libsFl
void RS2_Minimap_libs::Minimap_SetActivate(long v) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_vars + 4) = v;
}

// Minimap_Init__16RS2_Minimap_libsF6object
// NONMATCHING: 99.2% register allocation or instruction ordering differs
void RS2_Minimap_libs::Minimap_Init(object o) {
    SCR2CPP_Context ctx(m_scr);
    *(void**)((char*)m_initVars + 0x354) = o.m_handle;
    OBJ_ScaleSet_C(m_obj, 1.0f, 1.0f, 1.0f);
    vector p20;
    OBJ_PosGet_C(*(OBJ**)((char*)m_initVars + 0x354), &p20);
    OBJ_PosSet_C(m_obj, &p20);
    vector p14;
    vector p8;
    OBJ_BankingGet_C(*(OBJ**)((char*)m_initVars + 0x354), &p8);
    OBJ_SightGet_C(*(OBJ**)((char*)m_initVars + 0x354), &p14);
    OBJ_SightSet_C(m_obj, &p14, &p8);
    OBJ_HieSetFather_C(m_obj, *(OBJ**)((char*)m_initVars + 0x354));
    OBJ_ControlSet_C(m_obj, 0x40000, 0);
    OBJ* act = SCR_MainActorGet_C(0);
    if (act != 0) {
        vector sight;
        OBJ_SightGet_C(act, &sight);
        vector up(0.0f, 1.0f, 0.0f);
        vector fwd(0.0f, 0.0f, 1.0f);
        float ang = MTH_VecAngle_C(&sight, &up, &fwd);
        *(float*)((char*)m_initVars + 0x35c) = 1.57079637f * (float)(int)(0.5f + ang / 1.57079637f);
    }
}

// Minimap_ObjectIconInit__16RS2_Minimap_libsFv
// NONMATCHING: 98.6% register allocation or instruction ordering differs
void RS2_Minimap_libs::Minimap_ObjectIconInit() {
    SCR2CPP_Context ctx(m_scr);
    long i = 0;
    long off = 0;
    for (; i < 12; i++, off += 4) {
        vector pos;
        vector sight;
        vector banking;
        object dup = Global_DuplicateInMyWorld(m_scr, ObjFromHandle((long)m_obj), ObjFromHandle((long)lbl_1_bss_E08), ObjFromHandle(SCR_ObjMe_C()));
        *(void**)((char*)m_initVars + 0x2e4 + off) = dup.m_handle;
        OBJ_PosGet_C(*(OBJ**)((char*)m_initVars + 0x10c), &pos);
        OBJ_PosSet_C(*(OBJ**)((char*)m_initVars + 0x2e4 + off), &pos);
        OBJ_BankingGet_C(*(OBJ**)((char*)m_initVars + 0x10c), &banking);
        OBJ_SightGet_C(*(OBJ**)((char*)m_initVars + 0x10c), &sight);
        OBJ_SightSet_C(*(OBJ**)((char*)m_initVars + 0x2e4 + off), &sight, &banking);
        float s = 1.0f / (*(float*)m_vars * 0.25f);
        OBJ_ScaleSet_C(*(OBJ**)((char*)m_initVars + 0x2e4 + off), s, s, 1.0f);
        OBJ_ControlSet_C(*(OBJ**)((char*)m_initVars + 0x2e4 + off), 0x1000, 0);
        OBJ* mdf = OBJ_MDFGet_C(*(OBJ**)((char*)m_initVars + 0x2e4 + off), 3, 0);
        VIS_ZListOrderSet_C((VIS*)mdf, 3);
        *(long*)((char*)m_initVars + 0x318 + off) = MATANIM_CreateInstanceAnim_C((VIS*)mdf, 0);
        MATANIM_SetInt_C(*(long*)((char*)m_initVars + 0x318 + off), -1, 0x10000001, 0);
    }
}

// Minimap_PartInit__16RS2_Minimap_libsFv
// NONMATCHING: 99.8% register allocation or instruction ordering differs
void RS2_Minimap_libs::Minimap_PartInit() {
    SCR2CPP_Context ctx(m_scr);
    long a = 0;
    long b = 0;
    long i = 0;
    for (; i < 30; i++, a += 0xc, b += 4) {
        if (*(long*)((char*)m_initVars + 0x114 + a) != 0) {
            OBJ* mdf = OBJ_MDFGet_C(*(OBJ**)((char*)m_initVars + 0x114 + a), 3, 0);
            *(long*)((char*)m_vars + 0x14 + b) = MATANIM_CreateInstanceAnim_C((VIS*)mdf, 0);
            *(long*)((char*)m_vars + 0x8c + b) = MATANIM_CreateInstanceAnim_C((VIS*)mdf, 1);
            VIS_ZListOrderSet_C((VIS*)mdf, 3);
            OBJ_ControlSet_C(*(OBJ**)((char*)m_initVars + 0x114 + a), 0x1000, 0);
        }
    }
    *(long*)((char*)m_initVars + 0x360) = MATANIM_GetInt_C(*(long*)((char*)m_vars + 0x14), 0, 2);
    *(long*)((char*)m_initVars + 0x364) = MATANIM_GetInt_C(*(long*)((char*)m_vars + 0x8c), 0, 2);
}

// Minimap_PlayerArrowInit__16RS2_Minimap_libsFv
void RS2_Minimap_libs::Minimap_PlayerArrowInit() {
    SCR2CPP_Context ctx(m_scr);
    VIS_ZListOrderSet_C((VIS*)OBJ_MDFGet_C(*(OBJ**)((char*)m_initVars + 0x368), 3, 0), 4);
    OBJ_ControlSet_C(*(OBJ**)((char*)m_initVars + 0x368), 0x1000, 0);
    OBJ_ScaleSet_C(*(OBJ**)((char*)m_initVars + 0x368), 0.5f, 0.5f, 0.5f);
    OBJ_HieSetFather_C(*(OBJ**)((char*)m_initVars + 0x368), *(OBJ**)((char*)m_initVars + 0x10c));
}

// Minimap_ObjectAdd__16RS2_Minimap_libsF6objectl
void RS2_Minimap_libs::Minimap_ObjectAdd(object o, long v) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0x2e0) == 12) {
        DBG_Error_C("Minimap : Error! Too many pathkey! Please delete useless pathkeys");
        return;
    }
    *(object*)((char*)m_initVars + 0x280 + *(long*)((char*)m_initVars + 0x2e0) * 4) = o;
    *(long*)((char*)m_initVars + 0x2b0 + *(long*)((char*)m_initVars + 0x2e0) * 4) = v;
    (*(long*)((char*)m_initVars + 0x2e0))++;
}

// Minimap_ObjectModifyState__16RS2_Minimap_libsF6objectl
void RS2_Minimap_libs::Minimap_ObjectModifyState(object o, long v) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < *(long*)((char*)m_initVars + 0x2e0); i++) {
        char* p = (char*)m_initVars + i * 4;
        if ((unsigned long)*(void**)(p + 0x280) == (unsigned long)o.m_handle) {
            *(long*)(p + 0x2b0) = v;
            i = *(long*)((char*)m_initVars + 0x2e0);
        }
    }
}

// Minimap_ObjectRemove__16RS2_Minimap_libsF6object
// NONMATCHING: 97.6% register allocation or instruction ordering differs
void RS2_Minimap_libs::Minimap_ObjectRemove(object o) {
    SCR2CPP_Context ctx(m_scr);
    long off = 0;
    long i = 0;
    long found = 0;
    for (; i < *(long*)((char*)m_initVars + 0x2e0); i++, off += 4) {
        if (found != 0) {
            *(void**)((char*)m_initVars + (i - 1) * 4 + 0x280) = *(void**)((char*)m_initVars + off + 0x280);
            *(long*)((char*)m_initVars + 0x2ac + off) = *(long*)((char*)m_initVars + 0x2b0 + off);
        } else {
            if ((unsigned long)*(void**)((char*)m_initVars + 0x280 + off) == (unsigned long)o.m_handle) {
                found = 1;
            }
        }
    }
    if (found != 0) {
        long n = *(long*)((char*)m_initVars + 0x2e0);
        *(void**)((char*)m_initVars + 0x280 + (n - 1) * 4) = 0;
        *(long*)((char*)m_initVars + 0x2e0) = *(long*)((char*)m_initVars + 0x2e0) - 1;
    } else {
        DBG_TraceString_C(m_scr, 0, "Minimap : tried to remove an enregistred object\n");
    }
}

// Minimap_ObjectIconHide__16RS2_Minimap_libsFv
// NONMATCHING: 99.6% register allocation or instruction ordering differs
void RS2_Minimap_libs::Minimap_ObjectIconHide() {
    SCR2CPP_Context ctx(m_scr);
    long off = 0;
    long i = 0;
    for (; i < 12; i++, off += 4) {
        OBJ_ControlRenderSet_C(*(OBJ**)((char*)m_initVars + 0x2e4 + off), 0);
    }
}

// Minimap_TranslateUV__16RS2_Minimap_libsFv
// NONMATCHING: 98.9% register allocation or instruction ordering differs
void RS2_Minimap_libs::Minimap_TranslateUV() {
    SCR2CPP_Context ctx(m_scr);
    vector p2c;
    OBJ_PosGet_C(*(OBJ**)((char*)m_initVars + 0x10c), &p2c);
    vector p20;
    OBJ_PosGet_C(*(OBJ**)((char*)m_initVars + 0x114 + *(long*)((char*)m_initVars + 0x110) * 12), &p20);
    vector p14;
    OBJ_PosGet_C(*(OBJ**)((char*)m_initVars + 0x368), &p14);
    long key = *(long*)((char*)m_initVars + 0x118 + *(long*)((char*)m_initVars + 0x110) * 12);
    long i = 0;
    long off12 = 0;
    long off4 = 0;
    for (; i < 30; i++, off12 += 12, off4 += 4) {
        if (*(long*)((char*)m_initVars + 0x118 + off12) == key) {
            OBJ* obj = *(OBJ**)((char*)m_initVars + 0x114 + off12);
            if (obj != 0) {
                vector p8;
                OBJ_PosGet_C(obj, &p8);
                float f30 = 0.5f;
                float f29 = f30;
                MTH_tt_Matrix44 mat;
                OBJ_ScaleGetM44_C(obj, &mat);
                float f28 = 1.5f * mat.m[0];
                float f27 = 1.5f * mat.m[5];
                if (*(long*)((char*)m_initVars + 0x348) != 0) {
                    f30 = 1.5f * (p8.x - p14.x) + f30;
                    f29 = 1.5f * (p8.z - p14.z) + f29;
                } else if (i != *(long*)((char*)m_initVars + 0x110)) {
                    f30 = 1.5f * (p8.x - p20.x) + f30;
                    f29 = 1.5f * (p8.z - p20.z) + f29;
                }
                MATANIM_SetFloat2_C(*(long*)((char*)m_vars + 0x14 + off4), -1, 6, f28, f27);
                MATANIM_SetFloat2_C(*(long*)((char*)m_vars + 0x14 + off4), -1, 9, f30, f29);
                MATANIM_SetFloat2_C(*(long*)((char*)m_vars + 0x8c + off4), -1, 6, f28, f27);
                MATANIM_SetFloat2_C(*(long*)((char*)m_vars + 0x8c + off4), -1, 9, f30, f29);
            }
        }
    }
}

// Minimap_RotateUV__16RS2_Minimap_libsFv
// NONMATCHING: 98.4% register allocation or instruction ordering differs
void RS2_Minimap_libs::Minimap_RotateUV() {
    SCR2CPP_Context ctx(m_scr);
    long key = *(long*)((char*)m_initVars + 0x118 + *(long*)((char*)m_initVars + 0x110) * 12);
    long i = 0;
    long off4 = 0;
    long off12 = 0;
    for (; i < 30; i++, off12 += 12, off4 += 4) {
        if (*(long*)((char*)m_initVars + 0x118 + off12) == key) {
            if (*(long*)((char*)m_initVars + 0x114 + off12) != 0) {
                MATANIM_SetFloat_C(*(long*)((char*)m_vars + 0x14 + off4), -1, 0x19, (-*(float*)((char*)m_initVars + 0x35c)) / 0.01745329238474369f);
                MATANIM_SetFloat_C(*(long*)((char*)m_vars + 0x8c + off4), -1, 0x19, (-*(float*)((char*)m_initVars + 0x35c)) / 0.01745329238474369f);
            }
        }
    }
}

// Minimap_SetNoMaskUV__16RS2_Minimap_libsFv
// NONMATCHING: 98.2% register allocation or instruction ordering differs
void RS2_Minimap_libs::Minimap_SetNoMaskUV() {
    SCR2CPP_Context ctx(m_scr);
    long i = 0;
    long off4 = 0;
    long off = 0;
    for (; i < 30; i++, off += 0xc, off4 += 4) {
        if (*(long*)((char*)m_initVars + 0x114 + off) != 0) {
            MATANIM_SetFloat2_C(*(long*)((char*)m_vars + 0x14 + off4), -1, 6, 0.0001f, 0.0001f);
            MATANIM_SetFloat2_C(*(long*)((char*)m_vars + 0x14 + off4), -1, 9, 0.5f, 0.5f);
            MATANIM_SetFloat_C(*(long*)((char*)m_vars + 0x14 + off4), -1, 0x19, 0.0f);
            MATANIM_SetFloat2_C(*(long*)((char*)m_vars + 0x8c + off4), -1, 6, 0.0001f, 0.0001f);
            MATANIM_SetFloat2_C(*(long*)((char*)m_vars + 0x8c + off4), -1, 9, 0.5f, 0.5f);
            MATANIM_SetFloat_C(*(long*)((char*)m_vars + 0x8c + off4), -1, 0x19, 0.0f);
        }
    }
}

// Minimap_ShowAllIcons__16RS2_Minimap_libsFv
// NONMATCHING: 99.7% register allocation or instruction ordering differs
void RS2_Minimap_libs::Minimap_ShowAllIcons() {
    SCR2CPP_Context ctx(m_scr);
    long off = 0;
    long i = 0;
    for (; i < *(long*)((char*)m_initVars + 0x314); i++, off += 4) {
        OBJ_ControlRenderSet_C(*(OBJ**)((char*)m_initVars + 0x2e4 + off), 1);
    }
}

// Minimap_HideIconOutOfMask__16RS2_Minimap_libsFv
// NONMATCHING: 81.7% register allocation or instruction ordering differs
void RS2_Minimap_libs::Minimap_HideIconOutOfMask() {
    SCR2CPP_Context ctx(m_scr);
    vector p20;
    OBJ_PosGet_C(m_obj, &p20);
    long i = 0;
    long off = 0;
    for (; i < *(long*)((char*)m_initVars + 0x314); i++, off += 4) {
        vector p8;
        OBJ_PosGet_C(*(OBJ**)((char*)m_initVars + 0x2e4 + off), &p8);
        vector p14;
        p14 = p8;
        p14.y = p20.y;
        float d = MTH_VecSqrDistance_C(&p20, &p14);
        OBJ_ControlRenderSet_C(*(OBJ**)((char*)m_initVars + 0x2e4 + off), d <= 0.07f);
    }
}

// Minimap_SetMaskActive__16RS2_Minimap_libsFl
void RS2_Minimap_libs::Minimap_SetMaskActive(long v) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_vars + 0xc) = v;
    if (*(long*)((char*)m_vars + 0xc) == 0) {
        Minimap_SetNoMaskUV();
        Minimap_ShowAllIcons();
    }
}

// Minimap_Hide__16RS2_Minimap_libsFv
// NONMATCHING: 99.1% register allocation or instruction ordering differs
void RS2_Minimap_libs::Minimap_Hide() {
    SCR2CPP_Context ctx(m_scr);
    long off = 0;
    long i = 0;
    for (; i < 30; i++, off += 0xc) {
        if (*(long*)((char*)m_initVars + 0x114 + off) != 0) {
            OBJ_ControlRenderSet_C(*(OBJ**)((char*)m_initVars + 0x114 + off), 0);
        }
    }
    i = 0;
    off = 0;
    for (; i < 12; i++, off += 4) {
        if (*(long*)((char*)m_initVars + 0x2e4 + off) != 0) {
            OBJ_ControlRenderSet_C(*(OBJ**)((char*)m_initVars + 0x2e4 + off), 0);
        }
    }
    OBJ_ControlRenderSet_C(*(OBJ**)((char*)m_initVars + 0x368), 0);
}

// Minimap_Scale__16RS2_Minimap_libsFv
// NONMATCHING: 81.3% register allocation or instruction ordering differs
void RS2_Minimap_libs::Minimap_Scale() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0x350) == 0 || *(long*)((char*)m_initVars + 0x110) == -1) {
        return;
    }
    if (*(float*)((char*)m_initVars + 0x36c) < 0.0f) {
        *(float*)((char*)m_initVars + 0x36c) = -1.0f;
        float lo4c = -9999999.0f;
        float lo50 = -9999999.0f;
        float hi58 = 9999999.0f;
        float hi5c = 9999999.0f;
        long i = 0;
        long off = 0;
        for (; i < 30; i++, off += 12) {
            OBJ* obj = *(OBJ**)((char*)m_initVars + 0x114 + off);
            if (obj != 0 && *(long*)((char*)m_initVars + 0x118 + off) == *(long*)((char*)m_initVars + 0x118 + *(long*)((char*)m_initVars + 0x110) * 12)) {
                MTH_tt_Matrix44 m;
                OBJ_ScaleGetM44_C(obj, &m);
                vector pc;
                OBJ_PosGet_C(*(OBJ**)((char*)m_initVars + 0x114 + *(long*)((char*)m_initVars + 0x110) * 12), &pc);
                vector po;
                OBJ_PosGet_C(obj, &po);
                vector d = po - pc;
                vector bmin;
                OBJ_BVMinGet_C(obj, &bmin);
                vector bmax;
                OBJ_BVMaxGet_C(obj, &bmax);
                float m0 = m.m[0];
                float m5 = m.m[5];
                float dx = d.x;
                bmin.x = m0 * (bmin.x + dx);
                bmax.x = m0 * (bmax.x + dx);
                bmin.y = m5 * (bmin.y + dx);
                bmax.y = m5 * (bmax.y + dx);
                if (bmin.x < hi58) {
                    hi58 = bmin.x;
                }
                if (bmin.y < hi5c) {
                    hi5c = bmin.y;
                }
                if (bmax.x > lo4c) {
                    lo4c = bmax.x;
                }
                if (bmax.y > lo50) {
                    lo50 = bmax.y;
                }
            }
        }
        *(float*)((char*)m_initVars + 0x36c) = MTH_FloatMax_C(lo4c - hi58, lo50 - hi5c);
    }
    float f30 = 1.0f;
    if (*(float*)((char*)m_initVars + 0x36c) > 80.0f) {
        f30 = 80.0f / *(float*)((char*)m_initVars + 0x36c);
    }
    RS2_MinimapManager_libs* mgr = (RS2_MinimapManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13ea8));
    object sc = mgr->MinimapManager_GetMinimapScaleGao();
    MTH_tt_Matrix44 m130;
    OBJ_ScaleGetM44_C((OBJ*)sc.m_handle, &m130);
    OBJ_ScaleSet_C(*(OBJ**)((char*)m_initVars + 0x10c), (1.0f / *(float*)((char*)m_vars + 0x104)) * m130.m[0] * f30, (1.0f / *(float*)((char*)m_vars + 0x104)) * m130.m[0] * f30, 0.02f);
    object sc2 = mgr->MinimapManager_GetMinimapIconScaleGao();
    MTH_tt_Matrix44 mi;
    OBJ_ScaleGetM44_C((OBJ*)sc2.m_handle, &mi);
    float f29 = 0.0075f * mi.m[0];
    MTH_tt_Matrix44 mb;
    OBJ_ScaleGetM44_C(*(OBJ**)((char*)m_initVars + 0x114 + *(long*)((char*)m_initVars + 0x110) * 12), &mb);
    float f28 = mb.m[0];
    if (f28 < f29) {
        f28 = f29;
    }
    long i = 0;
    long off = 0;
    for (; i < *(long*)((char*)m_initVars + 0x314); i++, off += 4) {
        if (1.0f != f28) {
            if (*(long*)((char*)m_initVars + 0x2b0 + off) == 2) {
                float s = 1.4f * f28;
                OBJ_ScaleSet_C(*(OBJ**)((char*)m_initVars + 0x2e4 + off), s, s, s);
            } else {
                OBJ_ScaleSet_C(*(OBJ**)((char*)m_initVars + 0x2e4 + off), f28, f28, f28);
            }
        } else {
            OBJ_ControlRenderSet_C(*(OBJ**)((char*)m_initVars + 0x2e4 + off), 0);
        }
    }
    MTH_tt_Matrix44 m70;
    OBJ_ScaleGetM44_C(*(OBJ**)((char*)m_initVars + 0x368), &m70);
    if (m70.m[0] < f29 * 0.5f) {
        float s = f29 / 1.55f;
        OBJ_ScaleSet_C(*(OBJ**)((char*)m_initVars + 0x368), s, s, s);
    }
}

// Minimap_Rotate__16RS2_Minimap_libsFv
void RS2_Minimap_libs::Minimap_Rotate() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0x350) == 0 || *(long*)((char*)m_initVars + 0x110) == -1) {
        return;
    }
    if (*(long*)((char*)m_initVars + 0x34c) != 0) {
        vector s20;
        OBJ_SightGet_C(*(OBJ**)((char*)m_initVars + 0x368), &s20);
        vector s14;
        OBJ_SightGet_C(*(OBJ**)((char*)m_initVars + 0x10c), &s14);
        vector s8(0.0f, 1.0f, 0.0f);
        *(float*)((char*)m_initVars + 0x35c) = MTH_VecAngle_C(&s20, &s14, &s8);
    } else {
        *(float*)((char*)m_initVars + 0x35c) = 0.0f;
    }
    OBJ_RotateGlobalY_C(*(OBJ**)((char*)m_initVars + 0x10c), *(float*)((char*)m_initVars + 0x35c));
    if (*(long*)((char*)m_vars + 0xc) != 0) {
        Minimap_RotateUV();
    }
}

// Minimap_Translate__16RS2_Minimap_libsFv
// NONMATCHING: 99.9% register allocation or instruction ordering differs
void RS2_Minimap_libs::Minimap_Translate() {
    SCR2CPP_Context ctx(m_scr);
    vector p50;
    OBJ_PosGet_C(*(OBJ**)((char*)m_initVars + 0x10c), &p50);
    vector mv;
    if (*(long*)((char*)m_initVars + 0x348) != 0) {
        vector pa;
        OBJ_PosGet_C(*(OBJ**)((char*)m_initVars + 0x368), &pa);
        mv = p50 - pa;
    } else {
        mv = p50 - Minimap_GetMapPartsAveragePosition();
    }
    vector r(p50.x + mv.x, p50.y + mv.y, p50.z + mv.z);
    OBJ_PosSet_C(*(OBJ**)((char*)m_initVars + 0x10c), &r);
    if (*(long*)((char*)m_vars + 0xc) != 0) {
        Minimap_TranslateUV();
    }
}

// Minimap_UpdatePlayerIcon__16RS2_Minimap_libsFv
void RS2_Minimap_libs::Minimap_UpdatePlayerIcon() {
    SCR2CPP_Context ctx(m_scr);
    OBJ* act = SCR_MainActorGet_C(0);
    if (act == 0) {
        return;
    }
    MTH_tt_Matrix44 m;
    OBJ_MatrixGetM44_C(act, &m);
    OBJ_MatrixSetM44_C(*(OBJ**)((char*)m_initVars + 0x368), &m);
    vector p14;
    OBJ_PosGet_C(*(OBJ**)((char*)m_initVars + 0x114 + *(long*)((char*)m_initVars + 0x110) * 12), &p14);
    vector p8;
    OBJ_PosGet_C(*(OBJ**)((char*)m_initVars + 0x368), &p8);
    p8.z = p14.z;
    OBJ_PosSet_C(*(OBJ**)((char*)m_initVars + 0x368), &p8);
    OBJ_ScaleSet_C(*(OBJ**)((char*)m_initVars + 0x368), 0.5f, 0.5f, 0.5f);
}

// Minimap_UpdateIcons__16RS2_Minimap_libsFv
// NONMATCHING: 85.3% register allocation or instruction ordering differs
void RS2_Minimap_libs::Minimap_UpdateIcons() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0x110) == -1) {
        return;
    }
    long count = 0;
    long i = 0;
    long off4 = 0;
    long off = 0;
    long r18 = 0;
    *(float*)((char*)m_vars + 0x108) = *(float*)((char*)m_vars + 0x108) - TIME_GetDT_C();
    for (; i < *(long*)((char*)m_initVars + 0x2e0); i++, off += 4) {
        if (count >= 12) {
            DBG_TraceString_C(m_scr, 0, "WARNING MINIMAP: TOO MANY ICON TO DISPLAY\n");
            break;
        }
        if (*(void**)((char*)m_initVars + 0x280 + off) == 0) {
            continue;
        }
        OBJ* mdf = OBJ_MDFGet_C(*(OBJ**)((char*)m_initVars + 0x280 + off), 0, 0);
        RS2_PathKey_libs* nat = (RS2_PathKey_libs*)SCR_go_GetNativeObject((SCR*)mdf);
        long lvl = nat->PathKey_LevelByAreaGet(*(long*)((char*)m_initVars + 0x118 + *(long*)((char*)m_initVars + 0x110) * 12));
        if (lvl == -1) {
            continue;
        }
        long st = *(long*)((char*)m_initVars + 0x2b0 + off);
        long s7 = st == 7;
        long s2 = st == 2;
        long s9 = st == 9;
        long mask = *(long*)((char*)m_initVars + 0x11c + *(long*)((char*)m_initVars + 0x110) * 12);
        long r17;
        if (s7) {
            r17 = lvl & (1 << mask);
        } else {
            r17 = mask == lvl;
            if (s2 && r17 == 0 && nat->PathKey_AreaByIndexGet(0) == 0x1f) {
                continue;
            }
        }
        if (s2 || s9 || s7) {
            OBJ* icon = *(OBJ**)((char*)m_initVars + 0x2e4 + off4);
            MTH_tt_Matrix44 m80;
            OBJ_MatrixGetM44_C(*(OBJ**)((char*)m_initVars + 0x280 + off), &m80);
            OBJ_MatrixSetM44_C(icon, &m80);
            vector p38;
            OBJ_PosGet_C(*(OBJ**)((char*)m_initVars + 0x114 + *(long*)((char*)m_initVars + 0x110) * 12), &p38);
            vector p50;
            p50 = p38;
            vector p2c;
            OBJ_PosGet_C(icon, &p2c);
            vector p44;
            p44 = p2c;
            p44.z = 0.002f + p50.z;
            OBJ_PosSet_C(icon, &p44);
            OBJ_HieSetFather_C(icon, *(OBJ**)((char*)m_initVars + 0x10c));
            OBJ_ControlRenderSet_C(icon, 1);
            OBJ_ScaleSet_C(icon, 1.0f, 1.0f, 1.0f);
            MATANIM_SetInt_C(*(long*)((char*)m_initVars + 0x318 + off4), -1, 0x10000001, 0);
            r18 = *(long*)((char*)m_initVars + 0x2b0 + off);
            if (s9) {
                long closed = nat->PathKey_IsClosed();
                long canLead = nat->PathKey_CanLeadToObjective();
                long ent = nat->PathKey_IsEntrance();
                if (closed == 0 && canLead != 0) {
                    r18 = 6;
                } else {
                    r18 = ent != 0;
                }
                if (nat->PathKey_ArrowPointFront() == 0) {
                    vector p20;
                    OBJ_SightGet_C(icon, &p20);
                    vector p68;
                    p68 = p20;
                    vector p14;
                    OBJ_BankingGet_C(icon, &p14);
                    vector p5c;
                    p5c = p14;
                    vector p8(-p68.x, -p68.y, -p68.z);
                    OBJ_SightSet_C(icon, &p8, &p5c);
                }
                if (closed != 0) {
                    MATANIM_SetInt_C(*(long*)((char*)m_initVars + 0x318 + off4), r18, 1, 0xff);
                    MATANIM_SetInt_C(*(long*)((char*)m_initVars + 0x318 + off4), r18, 2, 0xff);
                } else if (canLead != 0) {
                    float t = *(float*)((char*)m_vars + 0x108);
                    if (t < -0.7f) {
                        *(float*)((char*)m_vars + 0x108) = 1.4f + t;
                        MTH_FloatLimit_C(*(float*)((char*)m_vars + 0x108), -0.7f, 0.7f);
                    }
                    float f23 = 255.0f - MTH_FloatLimit_C(255.0f * (*(float*)((char*)m_vars + 0x108) * *(float*)((char*)m_vars + 0x108)), 0.0f, 255.0f);
                    MATANIM_SetInt_C(*(long*)((char*)m_initVars + 0x318 + off4), r18, 1, 0xff00);
                    MATANIM_SetInt_C(*(long*)((char*)m_initVars + 0x318 + off4), r18, 2, (long)f23);
                } else {
                    MATANIM_SetInt_C(*(long*)((char*)m_initVars + 0x318 + off4), r18, 1, 0xddb055);
                    MATANIM_SetInt_C(*(long*)((char*)m_initVars + 0x318 + off4), r18, 2, 0xff);
                }
            } else if (s2) {
                float t = *(float*)((char*)m_vars + 0x108);
                if (t < -0.35f) {
                    *(float*)((char*)m_vars + 0x108) = 0.7f + t;
                    MTH_FloatLimit_C(*(float*)((char*)m_vars + 0x108), 0.0f, 0.35f);
                }
                float f23 = 255.0f - MTH_FloatLimit_C(255.0f * (*(float*)((char*)m_vars + 0x108) * *(float*)((char*)m_vars + 0x108)), 0.0f, 255.0f);
                MATANIM_SetInt_C(*(long*)((char*)m_initVars + 0x318 + off4), r18, 1, 0xff00);
                MATANIM_SetInt_C(*(long*)((char*)m_initVars + 0x318 + off4), r18, 2, (long)f23);
            } else {
                MATANIM_SetInt_C(*(long*)((char*)m_initVars + 0x318 + off4), r18, 1, 0x00ffffff);
                MATANIM_SetInt_C(*(long*)((char*)m_initVars + 0x318 + off4), r18, 2, 0xff);
            }
        }
        if (r17 == 0) {
            long v = MATANIM_GetInt_C(*(long*)((char*)m_initVars + 0x318 + off4), r18, 2);
            MATANIM_SetInt_C(*(long*)((char*)m_initVars + 0x318 + off4), r18, 2, (long)(0.6f * (float)v));
        }
        MATANIM_SetInt_C(*(long*)((char*)m_initVars + 0x318 + off4), r18, 0x10000001, 1);
        count++;
        off4 += 4;
    }
    *(long*)((char*)m_initVars + 0x314) = count;
    for (; count < 12; count++) {
        OBJ_ControlRenderSet_C(*(OBJ**)((char*)m_initVars + 0x2e4 + count * 4), 0);
    }
}

// Minimap_UpdateIconsLight__16RS2_Minimap_libsFv
// NONMATCHING: 96.7% register allocation or instruction ordering differs
void RS2_Minimap_libs::Minimap_UpdateIconsLight() {
    SCR2CPP_Context ctx(m_scr);
    float dtL = TIME_GetDT_C();
    *(float*)((char*)m_vars + 0x108) = *(float*)((char*)m_vars + 0x108) - dtL;
    long i = 0;
    long off = 0;
    for (; i < *(long*)((char*)m_initVars + 0x2e0); i++, off += 4) {
        OBJ* mdf = OBJ_MDFGet_C(*(OBJ**)((char*)m_initVars + 0x280 + off), 0, 0);
        long flag = 0;
        long r29 = 0;
        if (*(long*)((char*)m_initVars + 0x2b0 + off) == 9 && ((RS2_PathKey_libs*)SCR_go_GetNativeObject((SCR*)mdf))->PathKey_CanLeadToObjective() != 0) {
            flag = 1;
            r29 = 6;
        } else if (*(long*)((char*)m_initVars + 0x2b0 + off) == 2) {
            flag = 1;
            r29 = 2;
        }
        if (flag != 0) {
            long lvl = ((RS2_PathKey_libs*)SCR_go_GetNativeObject((SCR*)mdf))->PathKey_LevelByAreaGet(*(long*)((char*)m_initVars + 0x118 + *(long*)((char*)m_initVars + 0x110) * 12));
            if (*(float*)((char*)m_vars + 0x108) < -0.7f) {
                *(float*)((char*)m_vars + 0x108) = 1.4f + *(float*)((char*)m_vars + 0x108);
                MTH_FloatLimit_C(*(float*)((char*)m_vars + 0x108), -0.7f, 0.7f);
            }
            float t = *(float*)((char*)m_vars + 0x108);
            float alpha = 255.0f - MTH_FloatLimit_C(300.0f * (t * t), 0.0f, 255.0f);
            if (lvl != *(long*)((char*)m_initVars + 0x11c + *(long*)((char*)m_initVars + 0x110) * 12)) {
                alpha = 0.6f * alpha;
            }
            MATANIM_SetInt_C(*(long*)((char*)m_initVars + 0x318 + off), r29, 1, 0xff00);
            MATANIM_SetInt_C(*(long*)((char*)m_initVars + 0x318 + off), r29, 2, (long)alpha);
        }
    }
}

// Minimap_Update__16RS2_Minimap_libsFl
void RS2_Minimap_libs::Minimap_Update(long v) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_vars + 0x4) == 0 || *(long*)((char*)m_initVars + 0x350) == 0 || *(long*)((char*)m_initVars + 0x110) == -1) {
        Minimap_Hide();
        return;
    }
    OBJ_RestoreInitPos_C(*(OBJ**)((char*)m_initVars + 0x10c));
    OBJ_ScaleSet_C(*(OBJ**)((char*)m_initVars + 0x10c), 1.0f, 1.0f, 1.0f);
    Minimap_UpdatePlayerIcon();
    if (v != 0) {
        Minimap_UpdateIcons();
        OBJ_ControlRenderSet_C(*(OBJ**)((char*)m_initVars + 0x368), 1);
    } else {
        Minimap_UpdateIconsLight();
    }
    vector p20;
    OBJ_PosGet_C(m_obj, &p20);
    OBJ_PosSet_C(*(OBJ**)((char*)m_initVars + 0x10c), &p20);
    vector p14;
    vector p8;
    OBJ_BankingGet_C(m_obj, &p8);
    OBJ_SightGet_C(m_obj, &p14);
    OBJ_SightSet_C(*(OBJ**)((char*)m_initVars + 0x10c), &p14, &p8);
    Minimap_Scale();
    Minimap_Rotate();
    Minimap_Translate();
    if (*(long*)((char*)m_vars + 0xc) != 0) {
        Minimap_HideIconOutOfMask();
    }
}

// Minimap_GetCurrentMapPart__16RS2_Minimap_libsFv
long RS2_Minimap_libs::Minimap_GetCurrentMapPart() {
    SCR2CPP_Context ctx(m_scr);
    long v = *(long*)((char*)m_initVars + 0x110);
    return v;
}

// Minimap_GetCurrentMapAreaCode__16RS2_Minimap_libsFv
long RS2_Minimap_libs::Minimap_GetCurrentMapAreaCode() {
    SCR2CPP_Context ctx(m_scr);
    long cur = *(long*)((char*)m_initVars + 0x110);
    if (cur == -1) {
        return -1;
    }
    long v = *(long*)((char*)m_initVars + 0x118 + cur * 12) + (*(long*)((char*)m_initVars + 0x11c + cur * 12) << 8);
    return v;
}

// Minimap_GetMapPart__16RS2_Minimap_libsFll
long RS2_Minimap_libs::Minimap_GetMapPart(long a, long b) {
    SCR2CPP_Context ctx(m_scr);
    if (a == -1 || b == -1) {
        return -1;
    }
    long idx = 0;
    for (long k = 0; k < 30; k++) {
        if (*(long*)((char*)m_initVars + 0x114 + k * 12) != 0 && *(long*)((char*)m_initVars + 0x118 + k * 12) == a && *(long*)((char*)m_initVars + 0x11c + k * 12) == b) {
            return idx;
        }
        idx++;
    }
    return -1;
}

// Minimap_GetMapPartsAveragePosition__16RS2_Minimap_libsFv
// NONMATCHING: 98.9% register allocation or instruction ordering differs
vector RS2_Minimap_libs::Minimap_GetMapPartsAveragePosition() {
    SCR2CPP_Context ctx(m_scr);
    long key = *(long*)((char*)m_initVars + 0x118 + *(long*)((char*)m_initVars + 0x110) * 12);
    vector sum(0.0f, 0.0f, 0.0f);
    long n = 0;
    long i = 0;
    long off = 0;
    for (; i < 30; i++, off += 12) {
        if (*(long*)((char*)m_initVars + 0x118 + off) == key && *(long*)((char*)m_initVars + 0x114 + off) != 0) {
            vector p8;
            OBJ_PosGet_C(*(OBJ**)((char*)m_initVars + 0x114 + off), &p8);
            sum.x = sum.x + p8.x;
            sum.y = sum.y + p8.y;
            sum.z = sum.z + p8.z;
            n++;
        }
    }
    sum.x = sum.x / (float)n;
    sum.y = sum.y / (float)n;
    sum.z = sum.z / (float)n;
    return sum;
}

// Minimap_HideAllPart__16RS2_Minimap_libsFv
// NONMATCHING: 99.7% register allocation or instruction ordering differs
void RS2_Minimap_libs::Minimap_HideAllPart() {
    SCR2CPP_Context ctx(m_scr);
    long off = 0;
    long i = 0;
    for (; i < 30; i++, off += 0xc) {
        if (*(long*)((char*)m_initVars + 0x114 + off) != 0) {
            OBJ_ControlRenderSet_C(*(OBJ**)((char*)m_initVars + 0x114 + off), 0);
        }
    }
}

// Minimap_GetCurrentMapArea__16RS2_Minimap_libsFv
long RS2_Minimap_libs::Minimap_GetCurrentMapArea() {
    SCR2CPP_Context ctx(m_scr);
    long cur = *(long*)((char*)m_initVars + 0x110);
    if (cur != -1) {
        long v = *(long*)((char*)m_initVars + 0x118 + cur * 12);
        return v;
    }
    return -1;
}

// Minimap_GetCurrentMapLevel__16RS2_Minimap_libsFv
long RS2_Minimap_libs::Minimap_GetCurrentMapLevel() {
    SCR2CPP_Context ctx(m_scr);
    long cur = *(long*)((char*)m_initVars + 0x110);
    if (cur != -1) {
        long v = *(long*)((char*)m_initVars + 0x11c + cur * 12);
        return v;
    }
    return -1;
}

// Minimap_SetCurrentMapArea__16RS2_Minimap_libsFll6objectl
// NONMATCHING: 96.9% register allocation or instruction ordering differs
void RS2_Minimap_libs::Minimap_SetCurrentMapArea(long a, long b, object o, long v) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_vars + 0x4) == 0) {
        return;
    }
    if (v == 0 && *(long*)((char*)m_initVars + 0x110) != -1) {
        long cur = *(long*)((char*)m_initVars + 0x110);
        if (*(long*)((char*)m_initVars + 0x118 + cur * 12) == a && *(long*)((char*)m_initVars + 0x11c + cur * 12) == b) {
            return;
        }
    }
    *(void**)((char*)m_initVars + 0x27c) = o.m_handle;
    *(long*)((char*)m_initVars + 0x110) = Minimap_GetMapPart(a, b);
    long i = 0;
    long off12 = 0;
    long off4 = 0;
    for (; i < 30; i++, off12 += 12, off4 += 4) {
        if (*(long*)((char*)m_initVars + 0x114 + off12) != 0) {
            OBJ_ControlRenderSet_C(*(OBJ**)((char*)m_initVars + 0x114 + off12), a == *(long*)((char*)m_initVars + 0x118 + off12));
            if (*(long*)((char*)m_initVars + 0x11c + off12) == b) {
                MATANIM_SetInt_C(*(long*)((char*)m_vars + 0x14 + off4), 0, 2, *(long*)((char*)m_initVars + 0x360));
                MATANIM_SetInt_C(*(long*)((char*)m_vars + 0x8c + off4), 0, 2, *(long*)((char*)m_initVars + 0x364));
            } else {
                MATANIM_SetInt_C(*(long*)((char*)m_vars + 0x14 + off4), 0, 2, *(long*)((char*)m_initVars + 0x360) / 2);
                MATANIM_SetInt_C(*(long*)((char*)m_vars + 0x8c + off4), 0, 2, (long)((float)*(long*)((char*)m_initVars + 0x364) / 2.5f));
            }
        }
    }
    *(float*)((char*)m_initVars + 0x36c) = -1.0f;
    Minimap_Update(1);
}

// Minimap_SetCurrentMapPart__16RS2_Minimap_libsFl6objectl
void RS2_Minimap_libs::Minimap_SetCurrentMapPart(long part, object o, long v) {
    SCR2CPP_Context ctx(m_scr);
    long area;
    long level;
    if (part == -1) {
        area = -1;
        level = 0;
    } else {
        area = *(long*)((char*)m_initVars + 0x118 + part * 12);
        level = *(long*)((char*)m_initVars + 0x11c + part * 12);
    }
    if (*(long*)((char*)m_initVars + 0x370) == 0) {
        *(long*)((char*)m_vars + 0x8) = part;
    }
    Minimap_SetCurrentMapArea(area, level, o, v);
    ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13ea8)))->MinimapManager_IconsNofityUpdateNeeded((level << 8) + area);
}

// Minimap_ChangeCurrentLevel__16RS2_Minimap_libsFl
// NONMATCHING: 92.1% register allocation or instruction ordering differs
void RS2_Minimap_libs::Minimap_ChangeCurrentLevel(long lvl) {
    SCR2CPP_Context ctx(m_scr);
    char* iv = (char*)m_initVars;
    long cur = *(long*)(iv + 0x110);
    if (cur == -1 || lvl == *(long*)(iv + 0x11c + cur * 12)) {
        return;
    }
    Minimap_SetCurrentMapArea(*(long*)(iv + 0x118 + cur * 12), lvl, *(object*)(iv + 0x27c), 0);
}

// Minimap_HideMode__16RS2_Minimap_libsFv
void RS2_Minimap_libs::Minimap_HideMode() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 0x350) = 0;
    OBJ_ControlRenderSet_C(*(OBJ**)((char*)m_initVars + 0x10c), 0);
    Minimap_Hide();
}

// Minimap_CornerMode__16RS2_Minimap_libsFv
// NONMATCHING: 99.7% register allocation or instruction ordering differs
void RS2_Minimap_libs::Minimap_CornerMode() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 0x350) = 2;
    vector p24;
    OBJ_PosGet_C(*(OBJ**)((char*)m_initVars + 0x354), &p24);
    OBJ_PosSet_C(m_obj, &p24);
    vector p18;
    vector pc;
    OBJ_BankingGet_C(*(OBJ**)((char*)m_initVars + 0x354), &pc);
    OBJ_SightGet_C(*(OBJ**)((char*)m_initVars + 0x354), &p18);
    OBJ_SightSet_C(m_obj, &p18, &pc);
    *(float*)((char*)m_vars + 0x104) = 0.5f * *(float*)m_vars;
    OBJ_ControlRenderSet_C(*(OBJ**)((char*)m_initVars + 0x368), 1);
    Minimap_SetCurrentMapPart(*(long*)((char*)m_initVars + 0x110), *(object*)((char*)m_initVars + 0x27c), 1);
}

// Minimap_GotoNextMovingStyle__16RS2_Minimap_libsFv
// NONMATCHING: 70.4% register allocation or instruction ordering differs
void RS2_Minimap_libs::Minimap_GotoNextMovingStyle() {
    SCR2CPP_Context ctx(m_scr);
    long t1 = *(long*)((char*)m_initVars + 0x34c) == 0;
    long t2 = *(long*)((char*)m_initVars + 0x348) == 0;
    long v = *(long*)((char*)m_initVars + 0x348);
    *(long*)((char*)SCR_go_GetUniverseInit() + 0x48) = v;
    Minimap_SetMaskActive(*(long*)((char*)m_initVars + 0x348));
}

// Minimap_UpdateIconsStates__16RS2_Minimap_libsFv
void RS2_Minimap_libs::Minimap_UpdateIconsStates() {
    SCR2CPP_Context ctx(m_scr);
    Minimap_Update(1);
}

// Minimap_Base_StaticInit__16RS2_Minimap_libsFv
void RS2_Minimap_libs::Minimap_Base_StaticInit() {
    lbl_1_bss_E08 = (void*)LOA_pt_KeySearchRealAddress(0x1d300873, 0);
}

// Minimap_Base_Init__16RS2_Minimap_libsFP3SCR
long RS2_Minimap_libs::Minimap_Base_Init(SCR*) {
    return 0;
}

// Minimap_Public_StaticInit__16RS2_Minimap_libsFv
void RS2_Minimap_libs::Minimap_Public_StaticInit() {
}

// Minimap_Public_Init__16RS2_Minimap_libsFP3SCR
long RS2_Minimap_libs::Minimap_Public_Init(SCR*) {
    return 0;
}

// Minimap_OnDestroy__16RS2_Minimap_libsFR13ViD_tt_Stock_
long RS2_Minimap_libs::Minimap_OnDestroy(ViD_tt_Stock_&) {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13ea8)))->MinimapManager_Reset();
    return 0;
}

// Minimap_FirstInit__16RS2_Minimap_libsFR13ViD_tt_Stock_
// NONMATCHING: 99.7% register allocation or instruction ordering differs
long RS2_Minimap_libs::Minimap_FirstInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    *(float*)m_vars = *(float*)m_vars * 0.125f;
    *(void**)((char*)m_initVars + 0x368) = lbl_1_bss_E10;
    if (*(long*)((char*)m_vars + 0x4) == 0) {
        return 0;
    }
    Minimap_PartInit();
    Minimap_ObjectIconInit();
    Minimap_PlayerArrowInit();
    ((CheckPoint_LIB*)this)->Actor_UpdateDataFromLastCheckpoint(ObjFromHandle(SCR_ObjMe_C()));
    if (*(long*)((char*)SCR_go_GetUniverseInit() + 0x13ea8) == 0) {
        *(void**)((char*)SCR_go_GetUniverseInit() + 0x13ea8) = (void*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_E14, 0, 0);
    }
    *(long*)((char*)m_initVars + 0x370) = 1;
    ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13ea8)))->MinimapManager_Register(ObjFromHandle(SCR_ObjMe_C()));
    *(long*)((char*)m_initVars + 0x370) = 0;
    SCR_tt_Signal_ sig;
    ((long (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(&sig, m_scr, "Minimap_OnDestroy", &RS2_Minimap_libs::TRIGGER_Minimap_OnDestroy);
    SCR_CBAdd_C(m_scr, 0xDFFFF, &sig);
    return 0;
}

// Minimap_LastInit__16RS2_Minimap_libsFR13ViD_tt_Stock_
long RS2_Minimap_libs::Minimap_LastInit(ViD_tt_Stock_&) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_vars + 0x4) == 0) {
        return 0;
    }
    object none;
    Minimap_SetCurrentMapPart(*(long*)((char*)m_vars + 0x8), none, 1);
    if (*(long*)((char*)SCR_go_GetUniverseInit() + 0x48) != 0) {
        Minimap_GotoNextMovingStyle();
    }
    return 0;
}

// TRIGGER_Minimap_OnDestroy__16RS2_Minimap_libsFPvR13ViD_tt_Stock_
long RS2_Minimap_libs::TRIGGER_Minimap_OnDestroy(void* self, ViD_tt_Stock_& s) {
    return ((RS2_Minimap_libs*)self)->Minimap_OnDestroy(s);
}

// TRIGGER_Minimap_FirstInit__16RS2_Minimap_libsFPvR13ViD_tt_Stock_
long RS2_Minimap_libs::TRIGGER_Minimap_FirstInit(void* self, ViD_tt_Stock_& s) {
    return ((RS2_Minimap_libs*)self)->Minimap_FirstInit(s);
}

// TRIGGER_Minimap_LastInit__16RS2_Minimap_libsFPvR13ViD_tt_Stock_
long RS2_Minimap_libs::TRIGGER_Minimap_LastInit(void* self, ViD_tt_Stock_& s) {
    return ((RS2_Minimap_libs*)self)->Minimap_LastInit(s);
}

// Minimap_CB_StaticInit__16RS2_Minimap_libsFv
void RS2_Minimap_libs::Minimap_CB_StaticInit() {
    lbl_1_bss_E14 = (void*)LOA_pt_KeySearchRealAddress(0x1d3007d6, 0);
    lbl_1_bss_E10 = (void*)LOA_pt_KeySearchRealAddress(0x1d3007e0, 0);
}
