#include "ai2cpp/interfaces.h"
#include "ai2cpp/vector_ops.h"
struct OBJ;
struct SCR;
struct MTH_tt_Curve;
void SCR2CPP_PushContext(SCR_tt_MemoContext_& ctx, SCR* scr);
void SCR2CPP_PopContext(SCR_tt_MemoContext_& ctx);
OBJ* OBJ_MDFGet_C(OBJ* o, long a, long b);
void* SCR_go_GetNativeObject(SCR* scr);
long SCR_ObjMe_C();
OBJ* SCR_MainActorGet_C(long a);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
float MTH_VecNormalize_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
float MTH_VecDotProduct_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
static OBJ* lbl_1_bss_CE0;
class RS2_Enemy_libs {
public:
    float Enemy_GetSlotDestinationTime();
    long Enemy_GetSlotDestinationIndex();
    void Enemy_SetSlotDestinationIndex(long);
};
class RS2_EnemyPositioningManager_libs {
public:
    long EPM_GetNearSlot(object o, long a, long b, float f, long c);
    void EPM_ReleaseSlot(long idx);
    void EPM_LockSlot(long idx, object o);
    vector EPM_GetSlotPos(long idx);
};
OBJ* SCR_MainActorGet_C(long a);
float TIME_GetDT_C();
float MTH_VecDistance_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void* LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);
long SCR_ObjMe_C();
void* SCR_go_GetUniverseInit();

static OBJ* lbl_1_bss_CE8;

