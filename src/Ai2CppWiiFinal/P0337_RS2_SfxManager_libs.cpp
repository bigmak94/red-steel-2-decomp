#include "ai2cpp/vector_ops.h"
#include "ai2cpp/interfaces.h"
struct MTH_tt_Curve;
struct Root;
class RS2_Pawn_Player_libs {
public:
    void PawnPlr_SlowMotion_SetAffectedMode(long);
    float PawnPlr_GetSpecialPowerUpgradeValue(long, long, long&);
};
class RS2_Hud_libs { public: void Hud_SetQTEFX(long); };
SCR* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR*);
unsigned long LOA_pt_KeySearchRealAddress(unsigned long, unsigned long);
static unsigned long lbl_1_bss_C54;
static unsigned long lbl_1_bss_C50;
void OBJ_PosGet_C(OBJ*, MTH_tt_Vector3*);
void DBG_TraceString_C(SCR*, long, char*);
void DBG_TraceInt_C(SCR*, long, long);
void DBG_TraceObj_C(SCR*, long, OBJ*);
void DBG_TraceEOL_C(SCR*, long);
unsigned long SCR_ObjRefResolve_C(unsigned long);
unsigned long OBJ_ObjRefGet_C(OBJ*);
void OBJ_ControlApplySet_C(OBJ*, long);
void OBJ_ControlRenderSet_C(OBJ*, long);
void OBJ_HieResetFather_C(OBJ*);
void OBJ_PosSet_C(OBJ*, MTH_tt_Vector3*);
void OBJ_SightGet_C(OBJ*, MTH_tt_Vector3*);
void OBJ_SightSet_C(OBJ*, MTH_tt_Vector3*, MTH_tt_Vector3*);
struct ObjFromHandle : object { ObjFromHandle(unsigned long h) { m_handle = (void*)h; } };
object Global_DuplicateInMostSwitableWorld(SCR*, object, object);
long Universe_IsMenuMap(SCR*, object);
float TIME_GetFactor_C();
float SlowMotion_GetRealDT(SCR*, object);
float MTH_FloatCurve_C(MTH_tt_Curve*, float);
float MTH_FloatMin_C(float, float);
void CAM_ViewPosGet_C(long, MTH_tt_Vector3*);
float MTH_VecNorm_C(MTH_tt_Vector3*);
void TIME_SetFactor_C(float);
long MTH_FloatNullEpsilon_C(float);
void SlowMotion_SetFactor(SCR*, object, float);
float SlowMotion_GetFactor(SCR*, object);


class RS2_SfxManager_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    char m_pad14[0x20];   // unknown members up to 0x34
    // own part ends at 0x34 (virtual Root starts there in a standalone object)
    RS2_SfxManager_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_SfxManager_libs();
    // non-virtual members (from the original symbols; return types inferred, check them)
    void SfxManager_AFX_BlackAndWhiteRequest(long, float);
    void SfxManager_AFX_BlendStart(float, long);
    void SfxManager_AFX_BrightnessSet(float);
    void SfxManager_AFX_ColorAddCoefSet(float);
    void SfxManager_AFX_ColorAddSet(vector);
    void SfxManager_AFX_ContrastSet(float);
    void SfxManager_AFX_FadeRequest(long, float);
    void SfxManager_AFX_FlashRequest(long, float);
    void SfxManager_AFX_Init();
    void SfxManager_AFX_ModeSet(long);
    long SfxManager_AFX_NeutralEffectCheck();
    void SfxManager_AFX_SafePlaceOutRequest();
    void SfxManager_AFX_SaturationSet(float);
    void SfxManager_AFX_Update();
    long SfxManager_AfterFX_Init(SCR*);
    static void SfxManager_AfterFX_StaticInit();
    long SfxManager_CheckIdAndOwner(object, long);
    long SfxManager_CheckId_IsActive(long);
    long SfxManager_CheckId_IsValid(long);
    void SfxManager_DBG_StrObj(char*, object);
    void SfxManager_Filter_BlendAlpha(long, float, long, long);
    void SfxManager_Filter_BlendThreshold(long, float, long, long);
    long SfxManager_Filter_CheckType(long);
    long SfxManager_Filter_RenderSet(long, long);
    void SfxManager_Filter_SetAlpha(long, long);
    void SfxManager_Filter_SetColor(long, long);
    void SfxManager_Filter_SetSpeedU(long, long, float);
    void SfxManager_Filter_SetSpeedV(long, long, float);
    void SfxManager_Filter_SetTargetMode(long, long);
    void SfxManager_Filter_SetThreshold(long, long);
    long SfxManager_Filters_Init(SCR*);
    static void SfxManager_Filters_StaticInit();
    long SfxManager_FirstInit(ViD_tt_Stock_&);
    long SfxManager_Fx_FindSpecificId(object, long, object, long);
    void SfxManager_Fx_Fire_AtFather(object, long, object, object);
    void SfxManager_Fx_Fire_AtPosition(object, long, object, vector, vector, vector);
    long SfxManager_Fx_GetFreeId(object, long, object);
    long SfxManager_Fx_GetId(object, long, object);
    long SfxManager_Fx_GetImpactSfxType(long, long);
    long SfxManager_Fx_GetSpecificId(object, long, object, long);
    long SfxManager_Fx_Launch(object, long, object, long, object, vector, vector, vector, vector, long, float, float, long);
    void SfxManager_Fx_SetId_Free(object, long);
    void SfxManager_Fx_SetId_PlayMute(object, long);
    void SfxManager_Fx_SetId_Play(object, long);
    void SfxManager_Fx_SetId_Reset(object, long);
    void SfxManager_Fx_SetId_SetActivity(object, long, long);
    void SfxManager_Fx_SetId_SetAttractorOffset(object, long, vector);
    void SfxManager_Fx_SetId_SetAutoStopLoop(object, long, float);
    void SfxManager_Fx_SetId_SetColor(object, long, long);
    void SfxManager_Fx_SetId_SetFather(object, long, object);
    void SfxManager_Fx_SetId_SetOffset(object, long, vector, long);
    void SfxManager_Fx_SetId_SetPosition(object, long, vector, vector, vector);
    void SfxManager_Fx_SetId_SetScale(object, long, float);
    void SfxManager_Fx_SetId_StopThenFree(object, long);
    void SfxManager_Fx_SetId_Stop(object, long);
    long SfxManager_Fx_Wpn_GetDecType(long);
    float SfxManager_Fx_Wpn_GetImpScale(long);
    long SfxManager_Fx_Wpn_GetImpType(long);
    long SfxManager_Fx_Wpn_GetMuzzle(long);
    long SfxManager_Fx_Wpn_GetSlashType(long);
    void SfxManager_Fx_Wpn_LaunchImpact(long, long, vector, vector, long, object);
    long SfxManager_GameMat_Init(SCR*);
    static void SfxManager_GameMat_StaticInit();
    long SfxManager_GetAndSet_Init(SCR*);
    static void SfxManager_GetAndSet_StaticInit();
    object SfxManager_GetFxObjectInstance(long);
    vector SfxManager_GetFxPosition(long);
    long SfxManager_GetIdInArea(object, long, object, long, long*, long);
    void SfxManager_IdFree(long);
    long SfxManager_IdGet(object, long, object, long, long);
    void SfxManager_IdPlayMute(long);
    void SfxManager_IdPlay(long);
    void SfxManager_IdReset(long);
    void SfxManager_IdSetAttractorOffset(long, vector);
    void SfxManager_IdSetColor(long, long);
    void SfxManager_IdSetFather(long, object);
    void SfxManager_IdSetLoop(long, float);
    void SfxManager_IdSetOffset(long, vector, long);
    void SfxManager_IdSetOrientation(long, vector, vector);
    void SfxManager_IdSetPos(long, vector);
    void SfxManager_IdSetScale(long, float);
    void SfxManager_IdSetSoundState(long, long);
    void SfxManager_IdStopThenFree(long);
    void SfxManager_IdStop(long);
    void SfxManager_IdUpdateOffset(long);
    long SfxManager_Initialize_Init(SCR*);
    static void SfxManager_Initialize_StaticInit();
    long SfxManager_LastInit(ViD_tt_Stock_&);
    long SfxManager_Public_Init(SCR*);
    static void SfxManager_Public_StaticInit();
    void SfxManager_RegisterFilter(long, object, long, long, long, vector, long, long);
    long SfxManager_RegisterGroup(long, object, long, long, long, long);
    void SfxManager_RemoveBreakable(object);
    void SfxManager_RemoveEnemy(object);
    void SfxManager_Reset();
    object SfxManager_Sfx_SheriffStarHaloGet(object);
    void SfxManager_Sfx_SheriffStarHaloGiveBack(object);
    object SfxManager_Sfx_SwitchHaloGet(object, object);
    void SfxManager_Sfx_SwitchHaloGiveBack(object, object);
    void SfxManager_SlowMotion_ControlledTimeSet(float);
    long SfxManager_SlowMotion_GetType();
    long SfxManager_SlowMotion_Init(SCR*);
    void SfxManager_SlowMotion_SetParams(long, float, float, float, float, MTH_tt_Curve*);
    void SfxManager_SlowMotion_SetType(long);
    static void SfxManager_SlowMotion_StaticInit();
    void SfxManager_SlowMotion_StopControlledTimeSet();
    void SfxManager_SlowMotion_Update();
    void SfxManager_UnRegisterGroup(long, object, long);
    void SfxManager_UpdateFilterAlpha(long, long);
    void SfxManager_UpdateIdArea(object, long, object, long, long&, long*);
    void SfxManager_UpdateInstance_Pos(long);
    long SfxManager_UpdateInstance_State(long);
    long SfxManager_Update_Init(SCR*);
    static void SfxManager_Update_StaticInit();
    void TExec_AFX_FadeRequest(ViD_tt_Stock_&);
    static long TRIGGER_SfxManager_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_SfxManager_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_AFX_FadeRequest(void*, ViD_tt_Stock_&);
};


long RS2_SfxManager_libs::SfxManager_Fx_GetId(const object a, long b, object c) {
    SCR2CPP_Context ctx(m_scr);
    object c0 = c;
    long id = SfxManager_IdGet(a, b, c0, -1, 1);
    if (SfxManager_CheckId_IsValid(id)) {
        SfxManager_IdSetLoop(id, 0.0f);
        SfxManager_IdSetFather(id, a);
        return id;
    }
    return -1;
}

long RS2_SfxManager_libs::SfxManager_Fx_GetFreeId(const object a, long b, object c) {
    SCR2CPP_Context ctx(m_scr);
    object c0 = c;
    long id = SfxManager_IdGet(a, b, c0, -1, 0);
    if (SfxManager_CheckId_IsValid(id)) {
        SfxManager_IdSetLoop(id, 0.0f);
        SfxManager_IdSetFather(id, a);
        return id;
    }
    return -1;
}

long RS2_SfxManager_libs::SfxManager_Fx_GetSpecificId(const object a, long b, const object c, long d) {
    SCR2CPP_Context ctx(m_scr);
    object c0 = c;
    long id = SfxManager_IdGet(a, b, c0, d, 1);
    if (SfxManager_CheckId_IsValid(id)) {
        return id;
    }
    return -1;
}

object RS2_SfxManager_libs::SfxManager_GetFxObjectInstance(long id) {
    SCR2CPP_Context ctx(m_scr);
    if (SfxManager_CheckId_IsValid(id)) {
        return *(object*)((char*)m_initVars + id * 0x44 + 0x3df0);
    }
    return object();
}

inline vector PosOfFx(OBJ* o) { vector r; OBJ_PosGet_C(o, &r); return r; }
vector RS2_SfxManager_libs::SfxManager_GetFxPosition(long id) {
    SCR2CPP_Context ctx(m_scr);
    if (SfxManager_CheckId_IsValid(id)) {
        return PosOfFx(*(OBJ**)((char*)m_initVars + id * 0x44 + 0x3df0));
    }
    return vector(0.0f, 0.0f, 0.0f);
}

long RS2_SfxManager_libs::SfxManager_Fx_FindSpecificId(const object a, long b, const object c, long d) {
    long y[10];
    long x;
    SCR2CPP_Context ctx(m_scr);
    SfxManager_UpdateIdArea(a, b, c, d, x, y);
    return y[0];
}

void RS2_SfxManager_libs::SfxManager_Fx_SetId_SetAutoStopLoop(object o, long id, float f) {
    SCR2CPP_Context ctx(m_scr);
    if (!SfxManager_CheckIdAndOwner(o, id)) {
        return;
    }
    SfxManager_IdSetLoop(id, f);
}

static const char lbl_1_rodata_BD30[] =
    "SfxManager failed to proceed Group object : \000\000\000\000 Called by"
    " : \000\000\000 --> Group Not Found\000\000\000\000SfxManager failed t"
    "o proceed Group with iMainType [\000]-[\000] Called by : \000\000 --> "
    "IdInGroup exceed group instances Nb\000\000\000\000 --> Group with inv"
    "alid SfxType !\000\000\000\000\000\000\000\077\200\000\000A \000\000<#"
    "\327\012SfxManager failed to proceed Instance Id n\260\000 --> Only ow"
    "ner can set instance\000\000\000\000 --> Instance is free (no owner)\0"
    "00\000\000\000\000\000\000\000 --> Id Invalid\000 --> Invalid Set Acti"
    "vit";
void RS2_SfxManager_libs::SfxManager_Fx_SetId_SetActivity(object o, long id, long mode) {
    const char* sb = lbl_1_rodata_BD30;
    SCR2CPP_Context ctx(m_scr);
    if (!SfxManager_CheckIdAndOwner(o, id)) {
        return;
    }
    switch (mode) {
    case 1:
        SfxManager_IdPlay(id);
        break;
    case 2:
        SfxManager_IdStop(id);
        break;
    case 3:
        SfxManager_IdReset(id);
        break;
    case 4:
        SfxManager_IdFree(id);
        break;
    case 5:
        SfxManager_IdStopThenFree(id);
        break;
    default:
        DBG_TraceString_C(m_scr, 0, (char*)sb + 0x100);
        DBG_TraceInt_C(m_scr, 0, id);
        DBG_TraceString_C(m_scr, 0, (char*)sb + 0x30);
        DBG_TraceObj_C(m_scr, 0, (OBJ*)o.m_handle);
        DBG_TraceString_C(m_scr, 0, (char*)sb + 0x188);
        DBG_TraceEOL_C(m_scr, 0);
    }
}

void RS2_SfxManager_libs::SfxManager_Fx_SetId_Play(object o, long id) {
    SCR2CPP_Context ctx(m_scr);
    SfxManager_Fx_SetId_SetActivity(o, id, 1);
}

void RS2_SfxManager_libs::SfxManager_Fx_SetId_Stop(object o, long id) {
    SCR2CPP_Context ctx(m_scr);
    SfxManager_Fx_SetId_SetActivity(o, id, 2);
}

void RS2_SfxManager_libs::SfxManager_Fx_SetId_StopThenFree(object o, long id) {
    SCR2CPP_Context ctx(m_scr);
    SfxManager_Fx_SetId_SetActivity(o, id, 5);
}

void RS2_SfxManager_libs::SfxManager_Fx_SetId_Reset(object o, long id) {
    SCR2CPP_Context ctx(m_scr);
    SfxManager_Fx_SetId_SetActivity(o, id, 3);
}

void RS2_SfxManager_libs::SfxManager_Fx_SetId_Free(object o, long id) {
    SCR2CPP_Context ctx(m_scr);
    SfxManager_Fx_SetId_SetActivity(o, id, 4);
}

void RS2_SfxManager_libs::SfxManager_Fx_SetId_PlayMute(object o, long id) {
    SCR2CPP_Context ctx(m_scr);
    if (!SfxManager_CheckIdAndOwner(o, id)) {
        return;
    }
    SfxManager_IdPlayMute(id);
}

void RS2_SfxManager_libs::SfxManager_Fx_SetId_SetFather(object o, long id, object f) {
    SCR2CPP_Context ctx(m_scr);
    if (!SfxManager_CheckIdAndOwner(o, id)) {
        return;
    }
    SfxManager_IdSetFather(id, f);
}

void RS2_SfxManager_libs::SfxManager_Fx_SetId_SetPosition(const object o, long id, const vector a, const vector b, const vector c) {
    SCR2CPP_Context ctx(m_scr);
    if (!SfxManager_CheckIdAndOwner(o, id)) {
        return;
    }
    SfxManager_IdSetPos(id, a);
    SfxManager_IdSetOrientation(id, b, c);
}

void RS2_SfxManager_libs::SfxManager_Fx_SetId_SetOffset(const object o, long id, const vector v, long l) {
    SCR2CPP_Context ctx(m_scr);
    if (!SfxManager_CheckIdAndOwner(o, id)) {
        return;
    }
    SfxManager_IdSetOffset(id, v, l);
}

void RS2_SfxManager_libs::SfxManager_Fx_SetId_SetScale(object o, long id, float f) {
    SCR2CPP_Context ctx(m_scr);
    if (!SfxManager_CheckIdAndOwner(o, id)) {
        return;
    }
    SfxManager_IdSetScale(id, f);
}

void RS2_SfxManager_libs::SfxManager_Fx_SetId_SetColor(object o, long id, long col) {
    SCR2CPP_Context ctx(m_scr);
    if (!SfxManager_CheckIdAndOwner(o, id)) {
        return;
    }
    SfxManager_IdSetColor(id, col);
}

void RS2_SfxManager_libs::SfxManager_Fx_SetId_SetAttractorOffset(const object o, long id, const vector v) {
    SCR2CPP_Context ctx(m_scr);
    if (!SfxManager_CheckIdAndOwner(o, id)) {
        return;
    }
    SfxManager_IdSetAttractorOffset(id, v);
}

long RS2_SfxManager_libs::SfxManager_Fx_Launch(const object a, long b, const object c, long d, const object e, const vector p, const vector q, const vector w, const vector s, long t, float h, float i, long u) {
    SCR2CPP_Context ctx(m_scr);
    long id = SfxManager_IdGet(a, b, c, d, 1);
    if (SfxManager_CheckId_IsValid(id)) {
        SfxManager_IdSetFather(id, e);
        SfxManager_IdSetPos(id, p);
        SfxManager_IdSetOrientation(id, q, w);
        SfxManager_IdSetOffset(id, s, t);
        SfxManager_IdSetLoop(id, h);
        SfxManager_IdSetScale(id, i);
        SfxManager_IdSetColor(id, u);
        SfxManager_IdPlay(id);
        return id;
    }
    return -1;
}

void RS2_SfxManager_libs::SfxManager_Fx_Fire_AtFather(const object a, long b, const object c, const object e) {
    SCR2CPP_Context ctx(m_scr);
    object c0 = c;
    long id = SfxManager_IdGet(a, b, c0, -1, 1);
    if (id != -1) {
        SfxManager_IdSetFather(id, e);
        SfxManager_IdSetLoop(id, 1.0f);
        SfxManager_IdPlay(id);
    }
}

void RS2_SfxManager_libs::SfxManager_Fx_Fire_AtPosition(const object a, long b, const object c, const vector p, const vector q, const vector w) {
    SCR2CPP_Context ctx(m_scr);
    long id = SfxManager_IdGet(a, b, c, -1, 1);
    if (id != -1) {
        SfxManager_IdSetPos(id, p);
        SfxManager_IdSetOrientation(id, q, w);
        SfxManager_IdSetLoop(id, 1.0f);
        SfxManager_IdPlay(id);
    }
}

object RS2_SfxManager_libs::SfxManager_Sfx_SheriffStarHaloGet(object o) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 10; i++) {
        if (SCR_ObjRefResolve_C(*(unsigned long*)((char*)m_initVars + i * 4 + 0x9b10)) == 0) {
            *(unsigned long*)((char*)m_initVars + 0x9b10 + i * 4) = OBJ_ObjRefGet_C((OBJ*)o.m_handle);
            return ObjFromHandle(SCR_ObjRefResolve_C(*(unsigned long*)((char*)m_initVars + 0x9ae8 + i * 4)));
        }
    }
    return object();
}

void RS2_SfxManager_libs::SfxManager_Sfx_SheriffStarHaloGiveBack(const object o) {
    SCR2CPP_Context ctx(m_scr);
    void* h;
    for (long i = 0; i < 10; i++) {
        h = o.m_handle;
        if (h == (void*)SCR_ObjRefResolve_C(((unsigned long*)m_initVars)[i + 0x26ba])) {
            *(unsigned long*)((char*)m_initVars + 0x9b10 + i * 4) = 0;
            OBJ_ControlApplySet_C((OBJ*)h, 0);
            OBJ_ControlRenderSet_C((OBJ*)h, 0);
            OBJ_HieResetFather_C((OBJ*)h);
            return;
        }
    }
}

// NONMATCHING: 99.9% two object temp slots (0x10/0x14) swapped
object RS2_SfxManager_libs::SfxManager_Sfx_SwitchHaloGet(object a, object b) {
    SCR2CPP_Context ctx(m_scr);
    long j;
    void* hb;
    void* hd;
    long i;
    void* ha;
    if (*(unsigned long*)((char*)m_initVars + 0x9b38) == 0) {
        hb = b.m_handle;
        *(unsigned long*)((char*)m_initVars + 0x9b38) = OBJ_ObjRefGet_C((OBJ*)hb);
        OBJ_ControlApplySet_C((OBJ*)hb, 0);
        OBJ_ControlRenderSet_C((OBJ*)hb, 0);
        *(unsigned long*)((char*)m_initVars + 0x9b50) = 0;
        if (!Universe_IsMenuMap(m_scr, *(object*)&m_obj)) {
            for (long k = 1; k < 6; k++) {
                object dup = Global_DuplicateInMostSwitableWorld(m_scr, *(object*)&m_obj, ObjFromHandle(SCR_ObjRefResolve_C(*(unsigned long*)((char*)m_initVars + 0x9b38))));
                hd = dup.m_handle;
                ((unsigned long*)m_initVars)[k + 0x26ce] = OBJ_ObjRefGet_C((OBJ*)*(void* volatile*)&dup.m_handle);
                OBJ_ControlApplySet_C((OBJ*)hd, 0);
                OBJ_ControlRenderSet_C((OBJ*)hd, 0);
                ((unsigned long*)m_initVars)[k + 0x26d4] = 0;
            }
        }
    }
    for (i = 0; i < 6; i++) {
        ha = a.m_handle;
        if ((void*)SCR_ObjRefResolve_C(((unsigned long*)m_initVars)[i + 0x26d4]) == ha) {
            return ObjFromHandle(SCR_ObjRefResolve_C(*(unsigned long*)((char*)m_initVars + 0x9b38 + i * 4)));
        }
    }
    for (j = 0; j < 6; j++) {
        if (SCR_ObjRefResolve_C(((unsigned long*)m_initVars)[j + 0x26d4]) == 0) {
            *(unsigned long*)((char*)m_initVars + 0x9b50 + j * 4) = OBJ_ObjRefGet_C((OBJ*)a.m_handle);
            return ObjFromHandle(SCR_ObjRefResolve_C(*(unsigned long*)((char*)m_initVars + 0x9b38 + j * 4)));
        }
    }
    return object();
}


void RS2_SfxManager_libs::SfxManager_Sfx_SwitchHaloGiveBack(const object a, const object b) {
    SCR2CPP_Context ctx(m_scr);
    void* h;
    for (long i = 0; i < 6; i++) {
        h = b.m_handle;
        if (h == (void*)SCR_ObjRefResolve_C(((unsigned long*)m_initVars)[i + 0x26ce])) {
            h = a.m_handle;
            if ((void*)SCR_ObjRefResolve_C(*(unsigned long*)((char*)m_initVars + 0x9b50 + i * 4)) == h) {
                *(unsigned long*)((char*)m_initVars + 0x9b50 + i * 4) = 0;
                OBJ_ControlApplySet_C((OBJ*)b.m_handle, 0);
                OBJ_ControlRenderSet_C((OBJ*)b.m_handle, 0);
                OBJ_HieResetFather_C((OBJ*)b.m_handle);
            }
            return;
        }
    }
}

void RS2_SfxManager_libs::SfxManager_GetAndSet_StaticInit() {
}

long RS2_SfxManager_libs::SfxManager_GetAndSet_Init(SCR* scr) {
    return 0;
}

struct MDF;
long MDF_Geti_C(MDF*, long, long);
long RS2_SfxManager_libs::SfxManager_UpdateInstance_State(long id) {
    SCR2CPP_Context ctx(m_scr);
    if (MDF_Geti_C(*(MDF**)((char*)m_initVars + id * 0x44 + 0x3df4), 0x3b, 0) != 0) {
        SfxManager_IdFree(id);
    }
    return *(long*)((char*)m_initVars + id * 0x44 + 0x3e00);
}

// Follows the instance's father object (+0x3e10): type 2 copies its position, type 3 its sight.
void RS2_SfxManager_libs::SfxManager_UpdateInstance_Pos(long id) {
    SCR2CPP_Context ctx(m_scr);
    OBJ* father = *(OBJ**)((char*)m_initVars + id * 0x44 + 0x3e10);
    if (father != 0) {
        switch (*(long*)((char*)m_initVars + id * 0x44 + 0x3e04)) {
        case 2: {
            vector p;
            OBJ_PosGet_C(father, &p);
            OBJ_PosSet_C(*(OBJ**)((char*)m_initVars + id * 0x44 + 0x3df0), &p);
            SfxManager_IdUpdateOffset(id);
            break;
        }
        case 3: {
            vector s;
            vector up;
            up.x = 0.0f;
            up.y = 0.0f;
            up.z = 1.0f;
            OBJ_SightGet_C(father, &s);
            OBJ_SightSet_C(*(OBJ**)((char*)m_initVars + id * 0x44 + 0x3df0), &s, &up);
            SfxManager_IdUpdateOffset(id);
            break;
        }
        }
    }
}

void RS2_SfxManager_libs::SfxManager_Update_StaticInit() {
}

long RS2_SfxManager_libs::SfxManager_Update_Init(SCR* scr) {
    return 0;
}

void RS2_SfxManager_libs::SfxManager_SlowMotion_SetParams(long mode, float a, float b, float c, float d, MTH_tt_Curve* cur) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 0x9b6c) = mode;
    *(float*)((char*)m_initVars + 0x9b7c) = (c + b) + d;
    *(float*)((char*)m_initVars + 0x9b80) = c;
    *(float*)((char*)m_initVars + 0x9b84) = d;
    *(MTH_tt_Curve**)((char*)m_initVars + 0x9b90) = cur;
    *(float*)((char*)m_initVars + 0x9b88) = 0.0f;
    object mo = *(object*)&m_obj;
    SlowMotion_SetFactor(m_scr, mo, TIME_GetFactor_C());
    if (MTH_FloatNullEpsilon_C(c) != 0) {
        TIME_SetFactor_C(a);
        *(float*)((char*)m_initVars + 0x9b70) = a;
        *(float*)((char*)m_initVars + 0x9b74) = a;
        *(float*)((char*)m_initVars + 0x9b78) = 1.0f;
    } else {
        *(float*)((char*)m_initVars + 0x9b70) = SlowMotion_GetFactor(m_scr, *(object*)&m_obj);
        *(float*)((char*)m_initVars + 0x9b74) = SlowMotion_GetFactor(m_scr, *(object*)&m_obj);
        *(float*)((char*)m_initVars + 0x9b78) = a;
    }
}

void RS2_SfxManager_libs::SfxManager_SlowMotion_ControlledTimeSet(float f) {
    SCR2CPP_Context ctx(m_scr);
    MTH_tt_Curve* c = (MTH_tt_Curve*)lbl_1_bss_C50;
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_SlowMotion_SetAffectedMode(0);
    SfxManager_SlowMotion_SetParams(1, f, 0.0f, 0.0f, 0.0f, c);
    *(long*)((char*)m_initVars + 0x9b8c) = 1;
}

void RS2_SfxManager_libs::SfxManager_SlowMotion_StopControlledTimeSet() {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c)))->PawnPlr_SlowMotion_SetAffectedMode(-1);
    SfxManager_SlowMotion_SetParams(0, 1.0f, 0.0f, 0.0f, 0.0f, 0);
    *(long*)((char*)m_initVars + 0x9b8c) = 0;
}

long RS2_SfxManager_libs::SfxManager_SlowMotion_GetType() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0x9b6c);
}

static inline RS2_Pawn_Player_libs* SfxPlayerNative() {
    return (RS2_Pawn_Player_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e6c));
}
#define SM_IV9B8C (*(long*)((char*)m_initVars + 0x9b8c))
void RS2_SfxManager_libs::SfxManager_SlowMotion_SetType(long t) {
    MTH_tt_Curve* crv;
    SCR2CPP_Context ctx(m_scr);
    switch ((unsigned long)t) {
    case 3:
        crv = (MTH_tt_Curve*)lbl_1_bss_C50;
        SfxPlayerNative()->PawnPlr_SlowMotion_SetAffectedMode(0);
        SfxManager_SlowMotion_SetParams(4, 0.07f, 0.1f, 0.0f, 0.0f, crv);
        SM_IV9B8C = 0;
        break;
    case 4:
        crv = (MTH_tt_Curve*)lbl_1_bss_C50;
        SfxPlayerNative()->PawnPlr_SlowMotion_SetAffectedMode(0);
        SfxManager_SlowMotion_SetParams(4, 0.07f, 0.32f, 0.0f, 0.0f, crv);
        SM_IV9B8C = 0;
        break;
    case 5:
        crv = (MTH_tt_Curve*)lbl_1_bss_C50;
        SfxPlayerNative()->PawnPlr_SlowMotion_SetAffectedMode(0);
        SfxManager_SlowMotion_SetParams(5, 0.15f, 2.0f, 0.0f, 0.0f, crv);
        SM_IV9B8C = 0;
        break;
    case 0:
        SfxPlayerNative()->PawnPlr_SlowMotion_SetAffectedMode(-1);
        SfxManager_SlowMotion_SetParams(0, 1.0f, 0.0f, 0.0f, 0.0f, 0);
        SM_IV9B8C = 0;
        break;
    case 2:
        crv = (MTH_tt_Curve*)lbl_1_bss_C50;
        SfxPlayerNative()->PawnPlr_SlowMotion_SetAffectedMode(2);
        SfxManager_SlowMotion_SetParams(2, 0.2f, 1.2f, 0.2f, 0.0f, crv);
        SM_IV9B8C = 1;
        break;
    case 8:
        crv = (MTH_tt_Curve*)lbl_1_bss_C50;
        SfxPlayerNative()->PawnPlr_SlowMotion_SetAffectedMode(2);
        SfxManager_SlowMotion_SetParams(8, 0.2f, 2.0f, 0.2f, 0.0f, crv);
        SM_IV9B8C = 1;
        break;
    case 6:
        crv = (MTH_tt_Curve*)lbl_1_bss_C50;
        SfxPlayerNative()->PawnPlr_SlowMotion_SetAffectedMode(0);
        SfxManager_SlowMotion_SetParams(6, 0.6f, 1.0f, 0.0f, 0.0f, crv);
        ((RS2_Hud_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_SetQTEFX(1);
        SM_IV9B8C = 0;
        break;
    case 9:
        crv = (MTH_tt_Curve*)lbl_1_bss_C50;
        SfxPlayerNative()->PawnPlr_SlowMotion_SetAffectedMode(0);
        SfxManager_SlowMotion_SetParams(9, 0.25f, 1.0f, 0.25f, 0.0f, crv);
        SM_IV9B8C = 0;
        break;
    case 10:
        crv = (MTH_tt_Curve*)lbl_1_bss_C50;
        SfxPlayerNative()->PawnPlr_SlowMotion_SetAffectedMode(0);
        SfxManager_SlowMotion_SetParams(10, 0.07f, 0.5f, 0.0f, 0.0f, crv);
        SM_IV9B8C = 0;
        break;
    case 11:
        crv = (MTH_tt_Curve*)lbl_1_bss_C54;
        SfxPlayerNative()->PawnPlr_SlowMotion_SetAffectedMode(0);
        SfxManager_SlowMotion_SetParams(11, 0.2f, 0.3f, 0.25f, 0.2f, crv);
        SM_IV9B8C = 0;
        break;
    case 12:
        crv = (MTH_tt_Curve*)lbl_1_bss_C54;
        SfxPlayerNative()->PawnPlr_SlowMotion_SetAffectedMode(0);
        SfxManager_SlowMotion_SetParams(12, 0.2f, 0.5f, 0.2f, 0.0f, crv);
        SM_IV9B8C = 0;
        break;
    case 13:
        crv = (MTH_tt_Curve*)lbl_1_bss_C54;
        SfxPlayerNative()->PawnPlr_SlowMotion_SetAffectedMode(0);
        SfxManager_SlowMotion_SetParams(13, 0.2f, 0.5f, 0.2f, 0.1f, crv);
        SM_IV9B8C = 0;
        break;
    case 14:
        crv = (MTH_tt_Curve*)lbl_1_bss_C50;
        SfxPlayerNative()->PawnPlr_SlowMotion_SetAffectedMode(0);
        SfxManager_SlowMotion_SetParams(14, 0.15f, 0.1f, 0.15f, 0.15f, crv);
        SM_IV9B8C = 0;
        break;
    case 15:
        crv = (MTH_tt_Curve*)lbl_1_bss_C54;
        SfxPlayerNative()->PawnPlr_SlowMotion_SetAffectedMode(2);
        SfxManager_SlowMotion_SetParams(15, 0.07f, 1.2f, 0.0f, 1.0f, crv);
        SM_IV9B8C = 1;
        break;
    case 16: {
        crv = (MTH_tt_Curve*)lbl_1_bss_C50;
        SfxPlayerNative()->PawnPlr_SlowMotion_SetAffectedMode(2);
        long lvl;
        float x = SfxPlayerNative()->PawnPlr_GetSpecialPowerUpgradeValue(3, 0, lvl);
        if (lvl == -1) {
            x = 1.0f;
        } else {
            x += 1.0f;
        }
        SfxManager_SlowMotion_SetParams(16, 0.15f, 1.6f * x, 0.2f, 0.2f, crv);
        SM_IV9B8C = 0;
        break;
    }
    case 18: {
        crv = (MTH_tt_Curve*)lbl_1_bss_C50;
        SfxPlayerNative()->PawnPlr_SlowMotion_SetAffectedMode(2);
        long lvl;
        float x = SfxPlayerNative()->PawnPlr_GetSpecialPowerUpgradeValue(3, 0, lvl);
        if (lvl == -1) {
            x = 1.0f;
        } else {
            x += 1.0f;
        }
        SfxManager_SlowMotion_SetParams(18, 0.35f, 0.6f * x, 0.2f, 0.2f, crv);
        SM_IV9B8C = 0;
        break;
    }
    case 17:
        crv = (MTH_tt_Curve*)lbl_1_bss_C50;
        SfxPlayerNative()->PawnPlr_SlowMotion_SetAffectedMode(2);
        SfxManager_SlowMotion_SetParams(17, 0.2f, 1.2f, 0.2f, 0.8f, crv);
        SM_IV9B8C = 0;
        break;
    case 19:
        crv = (MTH_tt_Curve*)lbl_1_bss_C50;
        SfxPlayerNative()->PawnPlr_SlowMotion_SetAffectedMode(0);
        SfxManager_SlowMotion_SetParams(19, 0.15f, 0.35f, 0.1f, 0.1f, crv);
        SM_IV9B8C = 0;
        break;
    }
}

#define SMF(off) (*(float*)((char*)m_initVars + (off)))
void RS2_SfxManager_libs::SfxManager_SlowMotion_Update() {
    SCR2CPP_Context ctx(m_scr);
    float dt = SlowMotion_GetRealDT(m_scr, *(object*)&m_obj);
    float f = SMF(0x9b70);
    if (SMF(0x9b80) > 0.0f) {
        float c = MTH_FloatCurve_C(*(MTH_tt_Curve**)((char*)m_initVars + 0x9b90), SMF(0x9b88));
        f = c * (SMF(0x9b78) - SMF(0x9b74)) + SMF(0x9b74);
        SMF(0x9b88) += dt / SMF(0x9b80);
        if (SMF(0x9b88) > 1.0f) {
            f = SMF(0x9b78);
            SMF(0x9b80) = 0.0f;
            SMF(0x9b88) = 0.0f;
            SMF(0x9b74) = SMF(0x9b78);
            SMF(0x9b78) = 1.0f;
        }
        TIME_SetFactor_C(f);
    } else if (SMF(0x9b84) > 0.0f) {
        if (SMF(0x9b7c) < SMF(0x9b84)) {
            float c = MTH_FloatCurve_C(*(MTH_tt_Curve**)((char*)m_initVars + 0x9b90), SMF(0x9b88));
            f = c * (SMF(0x9b78) - SMF(0x9b74)) + SMF(0x9b74);
            SMF(0x9b88) += dt / SMF(0x9b84);
            SMF(0x9b88) = MTH_FloatMin_C(1.0f, SMF(0x9b88));
            TIME_SetFactor_C(f);
        } else if (*(long*)((char*)m_initVars + 0x9b8c) != 0) {
            float c = MTH_FloatCurve_C(*(MTH_tt_Curve**)((char*)m_initVars + 0x9b90), SMF(0x9b88));
            f = SMF(0x9b74) * c + SMF(0x9b74);
            SMF(0x9b88) += dt / SMF(0x9b84);
            SMF(0x9b88) = MTH_FloatMin_C(1.0f, SMF(0x9b88));
            f = MTH_FloatMin_C(1.0f, f);
            TIME_SetFactor_C(f);
        }
    }
    SlowMotion_SetFactor(m_scr, *(object*)&m_obj, SMF(0x9b70));
    SMF(0x9b70) = f;
}

void RS2_SfxManager_libs::SfxManager_SlowMotion_StaticInit() {
    unsigned long k = 0x1b30;
    lbl_1_bss_C54 = LOA_pt_KeySearchRealAddress(k * 0x10000 + 0x799f, 0);
    lbl_1_bss_C50 = LOA_pt_KeySearchRealAddress(k * 0x10000 + 0x79a1, 0);
}

long RS2_SfxManager_libs::SfxManager_SlowMotion_Init(SCR* scr) {
    return 0;
}

float RS2_SfxManager_libs::SfxManager_Fx_Wpn_GetImpScale(long t) {
    SCR2CPP_Context ctx(m_scr);
    return 1.0f;
}

long RS2_SfxManager_libs::SfxManager_Fx_Wpn_GetMuzzle(long t) {
    SCR2CPP_Context ctx(m_scr);
    switch (t) {
    case 5:
        return 0x20006;
    case 6:
        return 0x20008;
    default:
        return 0x20006;
    }
}

long RS2_SfxManager_libs::SfxManager_Fx_Wpn_GetSlashType(long t) {
    SCR2CPP_Context ctx(m_scr);
    switch ((unsigned long)t) {
    case 1: { long rv = 0x70001; return rv; }
    case 4: { long rv = 0x70004; return rv; }
    case 6: { long rv = 0x70006; return rv; }
    case 2: { long rv = 0x70002; return rv; }
    case 7: { long rv = 0x70007; return rv; }
    case 5: { long rv = 0x70005; return rv; }
    case 3: { long rv = 0x70003; return rv; }
    case 8: { long rv = 0x70008; return rv; }
    case 9: { long rv = 0x70009; return rv; }
    case 0:
    default: { long rv = 0x70000; return rv; }
    }
}

long RS2_SfxManager_libs::SfxManager_Fx_Wpn_GetImpType(long t) {
    SCR2CPP_Context ctx(m_scr);
    switch ((unsigned long)t) {
    case 1: return 0x10001;
    case 4: return 0x10004;
    case 6: return 0x10006;
    case 2: return 0x10002;
    case 7: return 0x10007;
    case 5: return 0x10005;
    case 3: return 0x10003;
    case 8: return 0x10008;
    case 9: return 0x10009;
    case 10: return 0x50011;
    case 0:
    default: return 0x10000;
    }
}

long RS2_SfxManager_libs::SfxManager_Fx_GetImpactSfxType(long a, long b) {
    SCR2CPP_Context ctx(m_scr);
    long r;
    if (a == 1) {
        r = SfxManager_Fx_Wpn_GetSlashType(b);
    } else {
        r = SfxManager_Fx_Wpn_GetImpType(b);
    }
    return r;
}

long RS2_SfxManager_libs::SfxManager_Fx_Wpn_GetDecType(long t) {
    SCR2CPP_Context ctx(m_scr);
    switch ((unsigned long)t) {
    case 1:
        return 0x60001;
    case 4:
        return 0x60004;
    case 0:
    case 2:
        return 0x60000;
    case 3:
    case 6:
        return 0x60003;
    case 5:
    case 7:
        return 0;
    default:
        return 0x60000;
    }
}

long SCR_ObjMe_C();
inline object LI_ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }
inline vector LI_PosOf(OBJ* o) { vector r; OBJ_PosGet_C(o, (MTH_tt_Vector3*)&r); return r; }
// Impact FX: when attached to an object the position becomes an offset from that object (and the world
// position argument is zeroed); the decal scale grows with the distance to the camera.
void RS2_SfxManager_libs::SfxManager_Fx_Wpn_LaunchImpact(long a, long b, const vector p, const vector n, long c, const object o) {
    SCR2CPP_Context ctx(m_scr);
    vector off(0.0f, 0.0f, 0.0f);
    vector pos = p;
    vector cam;
    if (o.m_handle != 0) {
        off = p - LI_PosOf((OBJ*)o.m_handle);
        pos = vector(0.0f, 0.0f, 0.0f);
    }
    long imp = SfxManager_Fx_Wpn_GetImpType(b);
    float sc = SfxManager_Fx_Wpn_GetImpScale(a);
    ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90)))->SfxManager_Fx_Launch(LI_ObjMe(), imp, object(), -1, o, pos, n, vector(0.0f, 0.0f, 0.0f), off, 0, 1.0f, sc, 0);
    if (c != 0) {
        long dec = SfxManager_Fx_Wpn_GetDecType(b);
        if (dec != 0) {
            CAM_ViewPosGet_C(0, (MTH_tt_Vector3*)&cam);
            sc += 0.05f * MTH_VecNorm_C((MTH_tt_Vector3*)&(p - cam));
            ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90)))->SfxManager_Fx_Launch(LI_ObjMe(), dec, object(), -1, o, pos, n, vector(0.0f, 0.0f, 0.0f), off, 0, 1.0f, sc, 0);
        }
    }
}

void RS2_SfxManager_libs::SfxManager_GameMat_StaticInit() {
}

long RS2_SfxManager_libs::SfxManager_GameMat_Init(SCR* scr) {
    return 0;
}

