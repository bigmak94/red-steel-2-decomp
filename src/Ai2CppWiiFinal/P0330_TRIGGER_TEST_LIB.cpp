#include "ai2cpp/scr2cpp.h"

// Free functions of the TRIGGER_TEST / TRIGGER_EXEC trigger library (no owning class).

struct ViD_tt_Stock_ { long w[0x14]; };

struct MDF;
struct BVO;
struct GRP;
struct EVE;
struct ACT;
struct MTH_tt_Vector3;

long SCR_ObjMe_C();
SCR* SCR_MdfMe_C();
void* SCR_go_GetUniverseInit();
void* SCR_go_GetGlobalLibVars(unsigned long);
void OBJ_Destroy_C(OBJ* o);
unsigned long SCR_IntToPortal_C(long);
void ViD_SectoSetPortalOpen_C(unsigned long, long);
void K3D_BinkStopCurrentVideo_C();
void K3D_BinkPreload_C(long);
void MDF_ControlApplySet_C(MDF* m, long v);
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
void* WOR_MDFGetByID_C(long a, long b);
void WOR_FlushList_C();
void BVO_Run_C(BVO* b, long t);
void BVO_Stop_C(BVO* b, long v);
void BVO_Pause_C(BVO* b);
void BVO_SyncWithEve_C(BVO* b, long v, float f);
void BVO_Preload_C(BVO* b, long t);
void OBJ_ControlApplySet_C(OBJ* o, long v);
void OBJ_ControlRenderSet_C(OBJ* o, long v);
OBJ* GRP_ObjGetByRank_C(GRP* g, long r);
long GRP_ObjGetCount_C(GRP* g);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* p);
void OBJ_PosSetCut_C(OBJ* o, MTH_tt_Vector3* p);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* p);
void OBJ_SightSet_C(OBJ* o, MTH_tt_Vector3* p, MTH_tt_Vector3* q);
void ACT_KitMerge_C(ACT* a, ACT* b, long v);
void DBG_TraceError_C(SCR* scr, long a, char* s);
void DBG_Error_C(char* s);
void IO_JoystickRumbleSet_C(long a, long b, float f1, float f2);
void EVE_ReinitAll_C(EVE* e);
void EVE_StopAll_C(EVE* e);
void EVE_SetEndAll_C(EVE* e, long v);
void Global_SetIsTransitingMaps(SCR* scr, object o, long v);
void Universe_AskForSave(SCR* scr, object o, long v);
long Global_HasLoadingVideo(SCR* scr, object o, long v);

long TTest_JoyButtonJustPressed(SCR* scr, object o, ViD_tt_Stock_& stk);
long TTest_PivotInBV(SCR* scr, object o, ViD_tt_Stock_& stk);
long TTest_ActorPlayedPivotInBV(SCR* scr, object o, ViD_tt_Stock_& stk);
long TTest_OBJ_CustomBits(SCR* scr, object o, ViD_tt_Stock_& stk);
long TTest_KindOfObjInBV(SCR* scr, object o, ViD_tt_Stock_& stk);
long TTest_ObjIsOnScreen(SCR* scr, object o, ViD_tt_Stock_& stk);
long TTest_CustomBitInBV(SCR* scr, object o, ViD_tt_Stock_& stk);

struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }

long TRIGGER_TTest_JoyButtonJustPressed(void* self, ViD_tt_Stock_& stk) {
    return TTest_JoyButtonJustPressed(SCR_MdfMe_C(), ObjMe(), stk);
}

long TRIGGER_TTest_PivotInBV(void* self, ViD_tt_Stock_& stk) {
    return TTest_PivotInBV(SCR_MdfMe_C(), ObjMe(), stk);
}

long TRIGGER_TTest_ActorPlayedPivotInBV(void* self, ViD_tt_Stock_& stk) {
    return TTest_ActorPlayedPivotInBV(SCR_MdfMe_C(), ObjMe(), stk);
}

long TRIGGER_TTest_OBJ_CustomBits(void* self, ViD_tt_Stock_& stk) {
    return TTest_OBJ_CustomBits(SCR_MdfMe_C(), ObjMe(), stk);
}

long TRIGGER_TTest_KindOfObjInBV(void* self, ViD_tt_Stock_& stk) {
    return TTest_KindOfObjInBV(SCR_MdfMe_C(), ObjMe(), stk);
}

long TRIGGER_TTest_ObjIsOnScreen(void* self, ViD_tt_Stock_& stk) {
    return TTest_ObjIsOnScreen(SCR_MdfMe_C(), ObjMe(), stk);
}

long TRIGGER_TTest_CustomBitInBV(void* self, ViD_tt_Stock_& stk) {
    return TTest_CustomBitInBV(SCR_MdfMe_C(), ObjMe(), stk);
}

void* _TRIGGER_TEST_LIB_vars;

void TRIGGER_TEST_LIB_StaticInit() {}

void TRIGGER_TEST_LIB_Init() {
    _TRIGGER_TEST_LIB_vars = SCR_go_GetGlobalLibVars(0xf3042a4);
}

long TExec_Destroy(SCR* scr, object o, ViD_tt_Stock_& stk) {
    if (stk.w[10] == 0) {
        stk.w[10] = SCR_ObjMe_C();
    }
    OBJ_Destroy_C((OBJ*)stk.w[10]);
    return 1;
}

inline long TExec_ActivatePortal_Inl(SCR* scr, object o, ViD_tt_Stock_& stk) {
    ViD_SectoSetPortalOpen_C(SCR_IntToPortal_C(stk.w[0]), stk.w[1]);
    return 1;
}

long TExec_ActivatePortal(SCR* scr, object o, ViD_tt_Stock_& stk) {
    return TExec_ActivatePortal_Inl(scr, o, stk);
}

inline long TExec_StopAllVideos_Inl(SCR* scr, object o, ViD_tt_Stock_& stk) {
    K3D_BinkStopCurrentVideo_C();
    return 1;
}

long TExec_StopAllVideos(SCR* scr, object o, ViD_tt_Stock_& stk) {
    return TExec_StopAllVideos_Inl(scr, o, stk);
}

long TExec_MultiMdfActive(SCR* scr, object o, ViD_tt_Stock_& stk) {
    if (stk.w[15]) MDF_ControlApplySet_C((MDF*)stk.w[15], stk.w[0]);
    if (stk.w[16]) MDF_ControlApplySet_C((MDF*)stk.w[16], stk.w[1]);
    if (stk.w[17]) MDF_ControlApplySet_C((MDF*)stk.w[17], stk.w[2]);
    if (stk.w[18]) MDF_ControlApplySet_C((MDF*)stk.w[18], stk.w[3]);
    if (stk.w[19]) MDF_ControlApplySet_C((MDF*)stk.w[19], stk.w[4]);
    return 1;
}

long TExec_MdfActive(SCR* scr, object o, ViD_tt_Stock_& stk) {
    if (stk.w[10]) {
        void* m = OBJ_MDFGet_C((OBJ*)stk.w[10], stk.w[1], stk.w[2]);
        if (m) {
            MDF_ControlApplySet_C((MDF*)m, stk.w[0]);
            return 1;
        }
        DBG_TraceError_C(scr, 0, "TrigExec_MdfActive, ce type de modifier n'existe pas sur l'objet");
    } else {
        DBG_TraceError_C(scr, 0, "TrigExec_MdfActive, Object NULL");
    }
    return 0;
}

long TExec_MultiObjActive(SCR* scr, object o, ViD_tt_Stock_& stk) {
    if (stk.w[10]) OBJ_ControlApplySet_C((OBJ*)stk.w[10], stk.w[0]);
    if (stk.w[11]) OBJ_ControlApplySet_C((OBJ*)stk.w[11], stk.w[1]);
    if (stk.w[12]) OBJ_ControlApplySet_C((OBJ*)stk.w[12], stk.w[2]);
    if (stk.w[13]) OBJ_ControlApplySet_C((OBJ*)stk.w[13], stk.w[3]);
    if (stk.w[14]) OBJ_ControlApplySet_C((OBJ*)stk.w[14], stk.w[4]);
    return 1;
}

long TExec_ObjGRPActive(SCR* scr, object o, ViD_tt_Stock_& stk) {
    if (stk.w[10]) {
        GRP* g = (GRP*)OBJ_MDFGet_C((OBJ*)stk.w[10], 4, 0);
        if (g) {
            for (long i = 0; i < GRP_ObjGetCount_C(g); i++) {
                OBJ_ControlApplySet_C(GRP_ObjGetByRank_C(g, i), stk.w[0]);
            }
        }
        OBJ_ControlApplySet_C((OBJ*)stk.w[10], stk.w[0]);
    }
    return 1;
}

long TExec_ObjActive(SCR* scr, object o, ViD_tt_Stock_& stk) {
    if (stk.w[10]) OBJ_ControlApplySet_C((OBJ*)stk.w[10], stk.w[0]);
    return 1;
}

long TExec_ObjGRPRender(SCR* scr, object o, ViD_tt_Stock_& stk) {
    if (stk.w[10]) {
        GRP* g = (GRP*)OBJ_MDFGet_C((OBJ*)stk.w[10], 4, 0);
        if (g) {
            for (long i = 0; i < GRP_ObjGetCount_C(g); i++) {
                OBJ_ControlRenderSet_C(GRP_ObjGetByRank_C(g, i), stk.w[0]);
            }
        }
        OBJ_ControlRenderSet_C((OBJ*)stk.w[10], stk.w[0]);
    }
    return 1;
}

long TExec_ObjRender(SCR* scr, object o, ViD_tt_Stock_& stk) {
    if (stk.w[10]) OBJ_ControlRenderSet_C((OBJ*)stk.w[10], stk.w[0]);
    return 1;
}

long TExec_MultiObjRender(SCR* scr, object o, ViD_tt_Stock_& stk) {
    if (stk.w[10]) OBJ_ControlRenderSet_C((OBJ*)stk.w[10], stk.w[0]);
    if (stk.w[11]) OBJ_ControlRenderSet_C((OBJ*)stk.w[11], stk.w[1]);
    if (stk.w[12]) OBJ_ControlRenderSet_C((OBJ*)stk.w[12], stk.w[2]);
    if (stk.w[13]) OBJ_ControlRenderSet_C((OBJ*)stk.w[13], stk.w[3]);
    if (stk.w[14]) OBJ_ControlRenderSet_C((OBJ*)stk.w[14], stk.w[4]);
    return 1;
}

long TExec_MultiObjActiveAndRender(SCR* scr, object o, ViD_tt_Stock_& stk) {
    if (stk.w[10]) {
        OBJ_ControlApplySet_C((OBJ*)stk.w[10], stk.w[0]);
        OBJ_ControlRenderSet_C((OBJ*)stk.w[10], stk.w[0]);
    }
    if (stk.w[11]) {
        OBJ_ControlApplySet_C((OBJ*)stk.w[11], stk.w[1]);
        OBJ_ControlRenderSet_C((OBJ*)stk.w[11], stk.w[1]);
    }
    if (stk.w[12]) {
        OBJ_ControlApplySet_C((OBJ*)stk.w[12], stk.w[2]);
        OBJ_ControlRenderSet_C((OBJ*)stk.w[12], stk.w[2]);
    }
    if (stk.w[13]) {
        OBJ_ControlApplySet_C((OBJ*)stk.w[13], stk.w[3]);
        OBJ_ControlRenderSet_C((OBJ*)stk.w[13], stk.w[3]);
    }
    if (stk.w[14]) {
        OBJ_ControlApplySet_C((OBJ*)stk.w[14], stk.w[4]);
        OBJ_ControlRenderSet_C((OBJ*)stk.w[14], stk.w[4]);
    }
    return 1;
}

long TExec_GaoControlFlagSet(SCR* scr, object o, ViD_tt_Stock_& stk) {
    OBJ* obj;
    long apply;
    long render;
    switch (stk.w[0]) {
    case 0:
        apply = 0;
        render = 0;
        break;
    case 1:
        apply = 1;
        render = 1;
        break;
    case 2:
        apply = 1;
        render = 0;
        break;
    case 3:
        apply = 0;
        render = 1;
        break;
    default:
        DBG_Error_C("erreur dans la config du trigger TrigExec_GaoControlFlagSet");
        break;
    }
    obj = (OBJ*)stk.w[10];
    if (obj) {
        OBJ_ControlApplySet_C(obj, apply);
        OBJ_ControlRenderSet_C(obj, render);
    }
    obj = (OBJ*)stk.w[11];
    if (obj) {
        OBJ_ControlApplySet_C(obj, apply);
        OBJ_ControlRenderSet_C(obj, render);
    }
    obj = (OBJ*)stk.w[12];
    if (obj) {
        OBJ_ControlApplySet_C(obj, apply);
        OBJ_ControlRenderSet_C(obj, render);
    }
    obj = (OBJ*)stk.w[13];
    if (obj) {
        OBJ_ControlApplySet_C(obj, apply);
        OBJ_ControlRenderSet_C(obj, render);
    }
    obj = (OBJ*)stk.w[14];
    if (obj) {
        OBJ_ControlApplySet_C(obj, apply);
        OBJ_ControlRenderSet_C(obj, render);
    }
    return 1;
}

long TExec_Teleport(SCR* scr, object o, ViD_tt_Stock_& stk) {
    MTH_tt_Vector3 pos;
    MTH_tt_Vector3 sight;
    MTH_tt_Vector3 dir;
    OBJ_PosGet_C((OBJ*)stk.w[11], &pos);
    OBJ_PosSetCut_C((OBJ*)stk.w[10], &pos);
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 1.0f;
    OBJ_SightGet_C((OBJ*)stk.w[11], &sight);
    OBJ_SightSet_C((OBJ*)stk.w[10], &sight, &dir);
    return 1;
}

long TExec_PreloadBink(SCR* scr, object o, ViD_tt_Stock_& stk) {
    K3D_BinkPreload_C(stk.w[0]);
    return 1;
}

void DoPlayVideo(SCR* scr, object o, long id, long time, long mode) {
    void* mdf = WOR_MDFGetByID_C(0x2e, id);
    switch (mode) {
    case 0:
        MDF_ControlApplySet_C((MDF*)mdf, 1);
        BVO_Run_C((BVO*)mdf, time);
        *(long*)((char*)SCR_go_GetUniverseInit() + 0x13eb4) = (long)mdf;
        *(long*)((char*)SCR_go_GetUniverseInit() + 0x13eb8) = time;
        if (id == 7) {
            BVO_SyncWithEve_C((BVO*)mdf, 1, 0.0f);
        }
        break;
    case 1:
        BVO_Stop_C((BVO*)mdf, 0);
        *(long*)((char*)SCR_go_GetUniverseInit() + 0x13eb4) = 0;
        MDF_ControlApplySet_C((MDF*)mdf, 0);
        break;
    case 2:
        BVO_Pause_C((BVO*)mdf);
        break;
    case 3:
        MDF_ControlApplySet_C((MDF*)mdf, 0);
        break;
    case 4:
        MDF_ControlApplySet_C((MDF*)mdf, 1);
        break;
    case 5:
        BVO_Preload_C((BVO*)mdf, time);
        break;
    }
}

long TExec_PlayIngameVideo(SCR* scr, object o, ViD_tt_Stock_& stk) {
    DoPlayVideo(scr, o, 2, stk.w[0], stk.w[1]);
    return 1;
}

long TExec_PlayRodeoVideo(SCR* scr, object o, ViD_tt_Stock_& stk) {
    DoPlayVideo(scr, o, 7, stk.w[0], stk.w[1]);
    return 1;
}

long TExec_PlayIntroVideo(SCR* scr, object o, ViD_tt_Stock_& stk) {
    DoPlayVideo(scr, o, 0, stk.w[0], stk.w[1]);
    return 1;
}

long TExec_PlayLoopVideo(SCR* scr, object o, ViD_tt_Stock_& stk) {
    DoPlayVideo(scr, o, 1, stk.w[0], stk.w[1]);
    return 1;
}

long TExec_ResetEvent(SCR* scr, object o, ViD_tt_Stock_& stk) {
    if ((unsigned long)stk.w[0] <= 1) {
        MDF_ControlApplySet_C((MDF*)stk.w[15], stk.w[0]);
    }
    switch (stk.w[1]) {
    case 1:
        EVE_ReinitAll_C((EVE*)stk.w[15]);
        break;
    case 2:
        EVE_StopAll_C((EVE*)stk.w[15]);
        break;
    case 3:
        EVE_SetEndAll_C((EVE*)stk.w[15], 1);
        break;
    case 4:
        EVE_SetEndAll_C((EVE*)stk.w[15], 0);
        break;
    }
    return 1;
}

long TExec_LoadWorld(SCR* scr, object o, ViD_tt_Stock_& stk) {
    long v = stk.w[0];
    *(long*)((char*)SCR_go_GetUniverseInit() + 0x13c58) = v;
    return 1;
}

long TExec_GameFinished(SCR* scr, object o, ViD_tt_Stock_& stk) {
    long v = 1;
    *(long*)((char*)SCR_go_GetUniverseInit() + 0x13d24) = v;
    return 1;
}

// NONMATCHING: 96.9% the object copy load is scheduled before the 0x13df8 store in the original
long TExec_PreLoadGroupWithStartPoint(SCR* scr, object o, ViD_tt_Stock_& stk) {
    if (*(long*)((char*)SCR_go_GetUniverseInit() + 0x13d10) != 0) {
        return 1;
    }
    long a = stk.w[1];
    *(long*)((char*)SCR_go_GetUniverseInit() + 0x13c58) = a;
    *(long*)((char*)SCR_go_GetUniverseInit() + 0x13ce0) = 0;
    *(long*)((char*)SCR_go_GetUniverseInit() + 0x13db8) = stk.w[2];
    *(long*)((char*)SCR_go_GetUniverseInit() + 0x13d8c) = stk.w[2];
    unsigned long* u = (unsigned long*)SCR_go_GetUniverseInit();
    u[0x13df8 / 4] = stk.w[2];
    Global_SetIsTransitingMaps(scr, o, 1);
    Universe_AskForSave(scr, o, 1);
    if (Global_HasLoadingVideo(scr, o, *(long*)((char*)SCR_go_GetUniverseInit() + 0x13c58))) {
        *(long*)((char*)SCR_go_GetUniverseInit() + 0x13cd0) = stk.w[3];
        *(long*)((char*)SCR_go_GetUniverseInit() + 0x13cd8) = 0;
    }
    return 1;
}

// NONMATCHING: 95.7% the object copy load is scheduled before the 0x13ce0 store in the original
long TExec_PreLoadGroupWiideo(SCR* scr, object o, ViD_tt_Stock_& stk) {
    if (*(long*)((char*)SCR_go_GetUniverseInit() + 0x13d10) != 0) {
        return 1;
    }
    *(long*)((char*)SCR_go_GetUniverseInit() + 0x13c58) = stk.w[1];
    unsigned long* u = (unsigned long*)SCR_go_GetUniverseInit();
    u[0x13df8 / 4] = stk.w[2];
    Global_SetIsTransitingMaps(scr, o, 1);
    if (Global_HasLoadingVideo(scr, o, *(long*)((char*)SCR_go_GetUniverseInit() + 0x13c58))) {
        *(long*)((char*)SCR_go_GetUniverseInit() + 0x13cd0) = stk.w[2];
        *(long*)((char*)SCR_go_GetUniverseInit() + 0x13cd8) = 0;
    }
    return 1;
}

long TExec_FlushLevel(SCR* scr, object o, ViD_tt_Stock_& stk) {
    WOR_FlushList_C();
    return 1;
}

// NONMATCHING: 84.2% original places the "return 0" block between the two tests (block layout)
long TExec_MergeActionKits(SCR* scr, object o, ViD_tt_Stock_& stk) {
    if (stk.w[10] != 0) {
        void* a = OBJ_MDFGet_C((OBJ*)stk.w[10], 0xf, stk.w[0]);
        void* b = OBJ_MDFGet_C((OBJ*)stk.w[11], 0xf, stk.w[1]);
        if (a != 0) {
            if (b != 0) {
                ACT_KitMerge_C((ACT*)a, (ACT*)b, 1);
                return 1;
            }
        }
    }
    return 0;
}

long TExec_RumbleOnWiimote(SCR* scr, object o, ViD_tt_Stock_& stk) {
    float f2;
    switch (stk.w[1]) {
    case 0:
        f2 = 0.1f;
        break;
    case 1:
        f2 = 0.2f;
        break;
    case 2:
        f2 = 0.4f;
        break;
    }
    switch (stk.w[0]) {
    case 0:
        IO_JoystickRumbleSet_C(0, 0, 0.25f, f2);
        break;
    case 1:
        IO_JoystickRumbleSet_C(0, 0, 0.6f, f2);
        break;
    case 2:
        IO_JoystickRumbleSet_C(0, 0, 1.0f, f2);
        break;
    }
    return 1;
}

long TRIGGER_TExec_Destroy(void* self, ViD_tt_Stock_& stk) {
    return TExec_Destroy(SCR_MdfMe_C(), ObjMe(), stk);
}

long TRIGGER_TExec_ActivatePortal(void* self, ViD_tt_Stock_& stk) {
    return TExec_ActivatePortal_Inl(SCR_MdfMe_C(), ObjMe(), stk);
}

long TRIGGER_TExec_StopAllVideos(void* self, ViD_tt_Stock_& stk) {
    return TExec_StopAllVideos_Inl(SCR_MdfMe_C(), ObjMe(), stk);
}

long TRIGGER_TExec_MultiMdfActive(void* self, ViD_tt_Stock_& stk) {
    return TExec_MultiMdfActive(SCR_MdfMe_C(), ObjMe(), stk);
}

long TRIGGER_TExec_MdfActive(void* self, ViD_tt_Stock_& stk) {
    return TExec_MdfActive(SCR_MdfMe_C(), ObjMe(), stk);
}

long TRIGGER_TExec_MultiObjActive(void* self, ViD_tt_Stock_& stk) {
    return TExec_MultiObjActive(SCR_MdfMe_C(), ObjMe(), stk);
}

long TRIGGER_TExec_ObjGRPActive(void* self, ViD_tt_Stock_& stk) {
    return TExec_ObjGRPActive(SCR_MdfMe_C(), ObjMe(), stk);
}

long TRIGGER_TExec_ObjActive(void* self, ViD_tt_Stock_& stk) {
    return TExec_ObjActive(SCR_MdfMe_C(), ObjMe(), stk);
}

long TRIGGER_TExec_ObjGRPRender(void* self, ViD_tt_Stock_& stk) {
    return TExec_ObjGRPRender(SCR_MdfMe_C(), ObjMe(), stk);
}

long TRIGGER_TExec_ObjRender(void* self, ViD_tt_Stock_& stk) {
    return TExec_ObjRender(SCR_MdfMe_C(), ObjMe(), stk);
}

long TRIGGER_TExec_MultiObjRender(void* self, ViD_tt_Stock_& stk) {
    return TExec_MultiObjRender(SCR_MdfMe_C(), ObjMe(), stk);
}

long TRIGGER_TExec_MultiObjActiveAndRender(void* self, ViD_tt_Stock_& stk) {
    return TExec_MultiObjActiveAndRender(SCR_MdfMe_C(), ObjMe(), stk);
}

long TRIGGER_TExec_GaoControlFlagSet(void* self, ViD_tt_Stock_& stk) {
    return TExec_GaoControlFlagSet(SCR_MdfMe_C(), ObjMe(), stk);
}
