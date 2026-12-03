#include "ai2cpp/interfaces.h"

#define IV(T, off) (*(T*)((char*)m_initVars + (off)))

// External helpers (declared only; defined in other translation units).
void* SCR_go_GetNativeObject(SCR* scr);
void* SCR_go_GetUniverseInit();
float TIME_GetDT_C();
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);
extern char lbl_1_bss_288[];
extern void* lbl_1_bss_290;

class RS2_ShopManager_libs {
public:
    long RS2_ShopManager_IsSnapEnable();
};

class RS2_Pawn_Player_libs {
public:
    void* PawnPlr_GetController();
};

class RS2_PlayerController_libs {
public:
    void* PC_GetInput();
};

class RS2_SfxManager_libs {
public:
    long SfxManager_Fx_Launch(object, long, object, long, object, vector, vector, vector, vector, long, float, float, long);
    object SfxManager_GetFxObjectInstance(long);
};

struct SCR_tt_Signal_ { long a, b, c; char pad[0x54 - 12]; };
long SCR_CreateSignal(SCR* scr, char* name, long (*cb)(void*, ViD_tt_Stock_&));
long SCR_ObjMe_C();
long SCR_i_GetMetaLabel();
void SCR_SetMetaLabel(long);
long WOR_IsLoading_C();
long LST_ObjectNbGet_C(long);
void* LST_ObjectGet_C(long, long);
void* SCR_MainActorGet_C(long);
object Global_DuplicateInMyWorld(SCR* scr, object a, object b, object c);
void OBJ_ControlRenderSet_C(OBJ* o, long a);
void OBJ_ControlApplySet_C(OBJ* o, long a);
struct MDF;
void MDF_ControlRenderSet_C(MDF* m, long a);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* p);
void OBJ_PosSet_C(OBJ* o, MTH_tt_Vector3* p);
struct MTH_tt_Matrix44;
void OBJ_RotationGetM44_C(OBJ* o, MTH_tt_Matrix44* m);
void OBJ_RotationSetM44_C(OBJ* o, MTH_tt_Matrix44* m);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* p);
void OBJ_HorizonGet_C(OBJ* o, MTH_tt_Vector3* p);
void MTH_VecRotate_C(MTH_tt_Vector3* v, float f, MTH_tt_Vector3* in, MTH_tt_Vector3* out);
struct SCR_tt_Function_;
void SCR_TrackCurChange_C(SCR_tt_Function_* f);
struct VIS;
void* VIS_MaterialGet_C(VIS* v);
struct K3D_material;
void* MAT_KeyGet_C(K3D_material* k);
long MATANIM_CreateGlobalAnim_C(long a, long b);
void MATANIM_SetInt_C(long a, long b, long c, long d);
long MATANIM_CreateInstanceAnim_C(VIS* a, long b);
void MATANIM_SUBTEX_SetInt_C(long a, long b, long c, long d, long e);
long SCR_CBAdd_C(SCR* scr, long a, SCR_tt_Signal_* sig);
extern void* lbl_1_bss_28C;

class RS2_TutorialManager_libs {
public:
    long RS2_TutorialManager_IsTeleportToTrainingYardInProgress();
};

// Class chain (classgen output). Shop_libs non-virtual part is padded to 0x60 so the
// model's own fields land at 0x60 (sizeof 0x84).
class RS2_SafePlace_Shop_libs : public SCR2CPP_BaseModel, public virtual Ingredient_LIB {
public:
    char pad0C[0x60 - 0xC];
    RS2_SafePlace_Shop_libs(SCR* scr);
    virtual ~RS2_SafePlace_Shop_libs();
    virtual void RS2_SafePlace_Shop_UpdateObject(long, long);
    virtual void RS2_SafePlace_Shop_CheckAbilitiesForce(long);
    virtual void SafePlaceManager_Shop_ChangeRenderList(long);
    virtual void SafePlaceManager_Shop_Menu_Open();
    virtual void SafePlaceManager_SetSnapToPage();
    virtual void SafePlaceManager_Shop_Update3DRepresentation();
    virtual long SafePlaceManager_Shop_IsTrainingSessionLaunched();
    virtual long SafePlaceManager_Shop_GetShopPhase();
    virtual void SafePlaceManager_Shop_UpdateMove();
    virtual long RS2_SafePlace_Shop_GetType();
    virtual void SafePlaceManager_Shop_GetTargetForIngredientTooltip();
    virtual float SafePlaceManager_Shop_GetOffsetForIngredientTooltip();
    virtual long SafePlaceManager_Shop_RewardBuy(long, long);
    virtual void SafePlaceManager_Shop_ManageHiddenMove();
    virtual void SafePlaceManager_Init3DParameters();
    virtual long SafePlaceManager_Shop_GetGroupKeyForHiddenMoveTuto();
    virtual long SafePlaceManager_Shop_GetRenderParamKeyForHiddenMoveTuto();
    virtual long SafePlaceManager_Shop_GetSndStrFadeForHiddenMoveTuto();
    virtual void SafePlaceManager_Shop_ReInit();
    virtual void LibIngredient_Hit();
    virtual float LibIngredient_GetSnapSpeed();
    virtual long LibIngredient_IsAutoSnapNeeded();
    virtual long LibIngredient_IsSnapNeeded();
    virtual long LibIngredient_IsPosLockNeeded();
    virtual long LibIngredient_IsCamSnapNeeded();
    virtual long LibIngredient_IsCamLockNeeded();
    virtual long LibIngredient_IsSlashNeeded();
    virtual long LibIngredient_IsShootNeeded();
    virtual long LibIngredient_IsSnapOnExitNeeded();
    virtual long LibIngredient_GetWMPAnimType();
    virtual long LibIngredient_IsNewSnapNeeded();
    virtual long LibIngredient_IsComplete();
    virtual void LibIngredient_DisplayHint(long, long);
    virtual void LibIngredient_MinigameStart();
    virtual void LibIngredient_MinigameStop();
    virtual void LibIngredient_MinigameEnter();
    virtual void LibIngredient_MinigameExit();
    virtual long SafePlaceManager_Shop_GetUpgradeFromSlot(long);
    virtual long SafePlaceManager_Shop_GetSlotFromUpgrade(long);
    virtual long SafePlaceManager_Shop_GetUpgradeIcones(long);
    virtual long SafePlaceManager_Shop_GetItemFromSlot(long);
    virtual long SafePlaceManager_SlotType(long);
    virtual long SafePlaceManager_Shop_GetSlotFromItem(long);
    virtual long SafePlaceManager_Shop_GetShopHolderFromSlot(long);
    virtual void RS2_SafePlace_Shop_MagmaCallBack(ViD_tt_Stock_&);
    void SafePlaceManager_Shop_CheckPlayerPresence();
};

class RS2_SafePlace_Shop : public RS2_SafePlace_Shop_libs {
public:
    RS2_SafePlace_Shop(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_SafePlace_Shop();
};

class RS2_SafePlaceManager_Dojo_libs : public RS2_SafePlace_Shop {
public:
    RS2_SafePlaceManager_Dojo_libs(SCR* scr);
    virtual ~RS2_SafePlaceManager_Dojo_libs();
    virtual void RS2_SafePlace_Shop_CheckAbilitiesForce(long);
    virtual void SafePlaceManager_Shop_ChangeRenderList(long);
    virtual void SafePlaceManager_Shop_Update3DRepresentation();
    virtual long SafePlaceManager_Shop_IsTrainingSessionLaunched();
    virtual void SafePlaceManager_Shop_UpdateMove();
    virtual long RS2_SafePlace_Shop_GetType();
    virtual void SafePlaceManager_Shop_GetTargetForIngredientTooltip();
    virtual float SafePlaceManager_Shop_GetOffsetForIngredientTooltip();
    virtual long SafePlaceManager_Shop_RewardBuy(long, long);
    virtual void SafePlaceManager_Shop_ManageHiddenMove();
    virtual void SafePlaceManager_Init3DParameters();
    virtual long SafePlaceManager_Shop_GetGroupKeyForHiddenMoveTuto();
    virtual long SafePlaceManager_Shop_GetRenderParamKeyForHiddenMoveTuto();
    virtual long SafePlaceManager_Shop_GetSndStrFadeForHiddenMoveTuto();
    virtual void SafePlaceManager_Shop_ReInit();
    virtual long SafePlaceManager_Shop_GetUpgradeFromSlot(long);
    virtual long SafePlaceManager_Shop_GetSlotFromUpgrade(long);
    virtual long SafePlaceManager_Shop_GetUpgradeIcones(long);
    virtual long SafePlaceManager_Shop_GetItemFromSlot(long);
    virtual long SafePlaceManager_Shop_GetShopHolderFromSlot(long);
    virtual void RS2_SafePlace_Shop_MagmaCallBack(ViD_tt_Stock_&);
    virtual object LibIngredient_GetSnapObj();
    virtual long LibIngredient_IsValidForExit();
    static void StaticInit();
    static long TRIGGER_SafePlaceManager_Dojo_OnDestroy(void*, ViD_tt_Stock_&);
    void SafePlaceManager_Dojo_UpdateSnapPos();
    void SafePlaceManager_Dojo_DuplicateKatana();
    void SafePlaceManager_Dojo_HiddenMove_CheckAbilities();
    void SafePlaceManager_Dojo_SpecialPower_CheckAbilities();
};

class RS2_SafePlaceManager_Dojo : public RS2_SafePlaceManager_Dojo_libs {
public:
    void* m_vars;        // 0x60
    void* m_initVars;    // 0x64
    void* m_staticVars;  // 0x68
    RS2_SafePlaceManager_Dojo(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_SafePlaceManager_Dojo();
    static RS2_SafePlaceManager_Dojo* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    long _SafePlaceManager_Dojo_Init();
    long _SafePlaceManager_Dojo_Loop();
    static void TRACK_SafePlaceManager_Dojo_Init(void* self, unsigned long);
    static long TRACK_SafePlaceManager_Dojo_Loop(void* self, unsigned long);
};

// NONMATCHING: 75% state machine body; register allocation differs (target keeps this in r22, ours r24) and extra hoisted constants
long RS2_SafePlaceManager_Dojo::_SafePlaceManager_Dojo_Init() {
    long r20, r21, r24, r25, r26, r29, r30, st, nz;
    void* r23;
    void* r27;
    object o20, o1c, o18, o30, o2c, o28, o24;
    vector v74, v8c, va4, vbc, v68, v80, v98, vb0, v178, v3d8, v3e4;
    vector t5c, t38, t44, t50, pos;
    char mat[0x40];
    st = SCR_i_GetMetaLabel();
    if (st == 1) goto L_BDA8;
    if (st == 2) goto L_BE80;
    if (st == 3) goto L_C000;
    if (*(long*)((char*)SCR_go_GetUniverseInit() + 0x1391c) == 0) goto L_BD5C;
    r21 = 0;
    r20 = 0;
L_BD0C:
    OBJ_ControlRenderSet_C((OBJ*)*(void**)((char*)m_vars + r20 + 0x18), 0);
    OBJ_ControlApplySet_C((OBJ*)*(void**)((char*)m_vars + r20 + 0x18), 0);
    r21++;
    r20 += 0xc;
    if (r21 < 5) goto L_BD0C;
    OBJ_ControlApplySet_C(m_obj, 0);
    return 2;
L_BD5C:
    IV(void*, 0x8) = OBJ_MDFGet_C(m_obj, 0x13, 0);
    IV(void*, 0xc) = OBJ_MDFGet_C(m_obj, 0x35, 0);
    IV(long, 0x34) = 0;
    SCR_SetMetaLabel(1);
L_BDA8:
    r20 = 0;
    goto L_BE6C;
L_BDB0:
    nz = (r20 == 0);
    r20++;
    if (nz) goto L_BE60;
    return 1;
L_BDC8:
    if (IV(long, 0x18) == 0) goto L_BDFC;
    if (IV(long, 0x10) == 0) goto L_BDFC;
    if (IV(long, 0x14) == 0) goto L_BDFC;
    SCR_SetMetaLabel(0);
    goto L_BE6C;
L_BDFC:
    if (SCR_MainActorGet_C(0) == 0) goto L_BE60;
    IV(void*, 0x10) = OBJ_MDFGet_C((OBJ*)SCR_MainActorGet_C(0), 0, 0);
    if (IV(void*, 0x10) == 0) goto L_BE60;
    IV(void*, 0x18) = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)IV(void*, 0x10)))->PawnPlr_GetController();
    if (IV(void*, 0x18) == 0) goto L_BE60;
    IV(void*, 0x14) = ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)IV(void*, 0x18)))->PC_GetInput();
L_BE60:
    nz = (r20 != 0);
    r20--;
    if (nz) goto L_BDC8;
L_BE6C:
    if (SCR_i_GetMetaLabel() != 0) goto L_BDB0;
    SCR_SetMetaLabel(2);
L_BE80:
    r20 = 0;
    goto L_BEC4;
L_BE88:
    nz = (r20 == 0);
    r20++;
    if (nz) goto L_BEB8;
    return 1;
L_BEA0:
    if (WOR_IsLoading_C() != 0) goto L_BEB8;
    SCR_SetMetaLabel(0);
    goto L_BEC4;
L_BEB8:
    nz = (r20 != 0);
    r20--;
    if (nz) goto L_BEA0;
L_BEC4:
    if (SCR_i_GetMetaLabel() != 0) goto L_BE88;
    r27 = *(void**)((char*)m_vars + 0x64);
    r26 = LST_ObjectNbGet_C(1);
    r20 = 0;
    r24 = 0;
    goto L_BFA4;
L_BEF0:
    r21 = (long)LST_ObjectGet_C(1, r24);
    if (r21 == 0) goto L_BFA0;
    if (*(long*)((char*)m_vars + r20 + 0x70) != 0) goto L_BF5C;
    {
        long t24 = SCR_ObjMe_C();
        o2c.m_handle = m_obj;
        o28.m_handle = r27;
        o24.m_handle = (void*)t24;
        o30 = Global_DuplicateInMyWorld(m_scr, o2c, o28, o24);
        *(void**)((char*)m_vars + r20 + 0x70) = o30.m_handle;
    }
L_BF5C:
    OBJ_PosGet_C((OBJ*)r21, (MTH_tt_Vector3*)&pos);
    OBJ_PosSet_C((OBJ*)*(void**)((char*)m_vars + r20 + 0x70), (MTH_tt_Vector3*)&pos);
    OBJ_RotationGetM44_C((OBJ*)r21, (MTH_tt_Matrix44*)mat);
    OBJ_RotationSetM44_C((OBJ*)*(void**)((char*)m_vars + r20 + 0x70), (MTH_tt_Matrix44*)mat);
    r20 += 0x10;
L_BFA0:
    r24++;
L_BFA4:
    if (r24 >= r26) goto L_BFB4;
    if (r24 < 8) goto L_BEF0;
L_BFB4:
    r21 = 0;
    r20 = 0;
    goto L_BFE8;
L_BFC0:
    r23 = OBJ_MDFGet_C((OBJ*)*(void**)((char*)m_vars + r20 + 0x70), 3, r21 + 1);
    MDF_ControlRenderSet_C((MDF*)r23, 1);
    r21++;
    r20 += 0x10;
L_BFE8:
    if (r21 >= r26) goto L_BFF8;
    if (r21 < 8) goto L_BFC0;
L_BFF8:
    SCR_SetMetaLabel(3);
L_C000:
    r20 = 0;
    goto L_C050;
L_C008:
    nz = (r20 == 0);
    r20++;
    if (nz) goto L_C044;
    return 1;
L_C020:
    if (IV(long, 0x2b8) == 0) {
        SCR_SetMetaLabel(0);
        goto L_C050;
    }
    SafePlaceManager_Dojo_DuplicateKatana();
L_C044:
    nz = (r20 != 0);
    r20--;
    if (nz) goto L_C020;
L_C050:
    if (SCR_i_GetMetaLabel() != 0) goto L_C008;
    if (IV(long, 0x3b8) == -1) {
        SCR_tt_Signal_ sig;
        ((void (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(&sig, m_scr, "SafePlaceManager_Dojo_OnDestroy", &RS2_SafePlaceManager_Dojo_libs::TRIGGER_SafePlaceManager_Dojo_OnDestroy);
        IV(long, 0x3b8) = SCR_CBAdd_C(m_scr, 0xd, &sig);
    }
L_C0AC:
    r23 = (void*)IV(long, 0x58);
    r23 = OBJ_MDFGet_C((OBJ*)r23, 3, 0);
    r23 = VIS_MaterialGet_C((VIS*)r23);
    r23 = MAT_KeyGet_C((K3D_material*)r23);
    IV(long, 0x60) = MATANIM_CreateGlobalAnim_C((long)r23, 3);
    MATANIM_SetInt_C(IV(long, 0x60), 0, 2, 0);
    SafePlaceManager_Dojo_HiddenMove_CheckAbilities();
    SafePlaceManager_Dojo_SpecialPower_CheckAbilities();
    v68 = vector(0.0f, 0.0f, 0.0f);
    IV(vector, 0x178) = v68;
    IV(long, 0x174) = 9;
    r24 = 0;
    r20 = 0;
    r21 = 0;
L_C140:
    r23 = OBJ_MDFGet_C((OBJ*)*(void**)((char*)m_vars + r20 + 0x70), 3, 0);
    IV(long, 0x2c4 + r21) = MATANIM_CreateInstanceAnim_C((VIS*)r23, 0);
    MATANIM_SUBTEX_SetInt_C(IV(long, 0x2c4 + r21), 0, 1, 0x1a, 1);
    IV(long, 0x2e4 + r21) = MATANIM_CreateInstanceAnim_C((VIS*)r23, 1);
    MATANIM_SUBTEX_SetInt_C(IV(long, 0x2e4 + r21), 0, 1, 0x1a, 1);
    r23 = OBJ_MDFGet_C((OBJ*)*(void**)((char*)m_vars + r20 + 0x70), 3, r24 + 1);
    IV(long, 0x304 + r21) = MATANIM_CreateInstanceAnim_C((VIS*)r23, 0);
    MATANIM_SUBTEX_SetInt_C(IV(long, 0x304 + r21), 0, 1, 0x1a, 1);
    IV(long, 0x324 + r21) = MATANIM_CreateInstanceAnim_C((VIS*)r23, 1);
    MATANIM_SUBTEX_SetInt_C(IV(long, 0x324 + r21), 0, 1, 0x1a, 1);
    r23 = OBJ_MDFGet_C((OBJ*)*(void**)((char*)m_vars + r20 + 0x70), 3, r24 + 9);
    IV(long, 0x344 + r21) = MATANIM_CreateInstanceAnim_C((VIS*)r23, 0);
    MATANIM_SUBTEX_SetInt_C(IV(long, 0x344 + r21), 0, 1, 0x1a, 1);
    IV(long, 0x364 + r21) = MATANIM_CreateInstanceAnim_C((VIS*)r23, 1);
    MATANIM_SUBTEX_SetInt_C(IV(long, 0x364 + r21), 0, 1, 0x1a, 1);
    r24++;
    r20 += 0x10;
    r21 += 4;
    if (r24 < 8) goto L_C140;
    r25 = *(long*)lbl_1_bss_288;
    r24 = 0;
    r21 = 0;
    r20 = 0;
    r26 = 0;
L_C318:
    r23 = OBJ_MDFGet_C((OBJ*)*(void**)((char*)m_vars + r21 + 0x18), 3, 0);
    v74 = vector(0.0f, 0.0f, 0.0f);
    v8c = vector(0.0f, 0.0f, 0.0f);
    va4 = vector(0.0f, 0.0f, 0.0f);
    vbc = vector(0.0f, 0.0f, 0.0f);
    o18.m_handle = *(void**)((char*)m_vars + r21 + 0x18);
    o20.m_handle = *(void**)((char*)m_vars + r21 + 0x18);
    o1c.m_handle = (void*)r25;
    {
        RS2_SfxManager_libs* mgr = (RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e90));
        long fx = mgr->SfxManager_Fx_Launch(o20, 0, o1c, -1, o18, vbc, va4, v8c, v74, 1, 0.0f, 1.0f, 0);
        *(long*)((char*)m_vars + r21 + 0x1c) = fx;
    }
    IV(long, 0x384 + r20) = MATANIM_CreateInstanceAnim_C((VIS*)r23, 0);
    MATANIM_SUBTEX_SetInt_C(IV(long, 0x384 + r20), 0, 1, 0x1a, 1);
    r24++;
    r21 += 0xc;
    r20 += 4;
    if (r24 < 5) goto L_C318;
    OBJ_SightGet_C((OBJ*)*(void**)((char*)m_vars + 0xc), (MTH_tt_Vector3*)&t5c);
    IV(vector, 0x3d8) = t5c;
    OBJ_HorizonGet_C((OBJ*)*(void**)((char*)m_vars + 0xc), (MTH_tt_Vector3*)&t38);
    OBJ_SightGet_C((OBJ*)*(void**)((char*)m_vars + 0xc), (MTH_tt_Vector3*)&t44);
    MTH_VecRotate_C((MTH_tt_Vector3*)&t44, -0.55f, (MTH_tt_Vector3*)&t38, (MTH_tt_Vector3*)&t50);
    IV(vector, 0x3e4) = t50;
    SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_28C);
    return 2;
}

long RS2_SafePlaceManager_Dojo::_SafePlaceManager_Dojo_Loop() {
    Ingredient_LIB* ing = this;
    long v;
    {
        SCR2CPP_Context ctx(ing->m_scr);
        v = *(long*)ing->m_ingrUnk8;
    }
    if (v == 0 && !this->SafePlaceManager_Shop_IsTrainingSessionLaunched()) {
        if (((RS2_ShopManager_libs*)SCR_go_GetNativeObject(
                (SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e98)))->RS2_ShopManager_IsSnapEnable()) {
            this->SafePlaceManager_Shop_CheckPlayerPresence();
        }
    } else if (this->SafePlaceManager_Shop_IsTrainingSessionLaunched()) {
        if (!((RS2_TutorialManager_libs*)SCR_go_GetNativeObject(
                (SCR*)OBJ_MDFGet_C((OBJ*)lbl_1_bss_290, 0, 0)))->RS2_TutorialManager_IsTeleportToTrainingYardInProgress()) {
            IV(long, 0x2c0) = 0;
        }
    } else {
        if (IV(long, 0x44) == 0) {
            this->SafePlaceManager_Shop_Menu_Open();
            this->SafePlaceManager_Dojo_UpdateSnapPos();
        } else if (IV(long, 0x44) == 1) {
            this->SafePlaceManager_Shop_UpdateMove();
        }
    }
    float dt = TIME_GetDT_C();
    IV(float, 0x168) -= dt;
    if (IV(float, 0x168) <= 0.0f) {
        IV(float, 0x168) = 5.0f;
        this->SafePlaceManager_Dojo_HiddenMove_CheckAbilities();
        this->SafePlaceManager_Dojo_SpecialPower_CheckAbilities();
    }
    return 2;
}

void RS2_SafePlaceManager_Dojo::TRACK_SafePlaceManager_Dojo_Init(void* self, unsigned long) {
    ((RS2_SafePlaceManager_Dojo*)self)->_SafePlaceManager_Dojo_Init();
}

long RS2_SafePlaceManager_Dojo::TRACK_SafePlaceManager_Dojo_Loop(void* self, unsigned long) {
    return ((RS2_SafePlaceManager_Dojo*)self)->_SafePlaceManager_Dojo_Loop();
}

RS2_SafePlaceManager_Dojo::RS2_SafePlaceManager_Dojo(SCR* scr) : RS2_SafePlaceManager_Dojo_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_SafePlaceManager_Dojo::~RS2_SafePlaceManager_Dojo() {}

RS2_SafePlaceManager_Dojo* RS2_SafePlaceManager_Dojo::Create(SCR* scr) {
    return new RS2_SafePlaceManager_Dojo(scr);
}

void RS2_SafePlaceManager_Dojo::StaticInit() {
    void** p = (void**)lbl_1_bss_288;
    RS2_SafePlaceManager_Dojo_libs::StaticInit();
    p[2] = LOA_pt_KeySearchRealAddress(0x7e305cce, 0);
    p[1] = LOA_pt_KeySearchRealAddress(0x0e306a24, 0);
    p[0] = LOA_pt_KeySearchRealAddress(0x40309078, 0);
}

void RS2_SafePlaceManager_Dojo::Init(SCR* scr) {}

Quest_LIB* RS2_SafePlaceManager_Dojo::Cast_Quest_LIB() {}
Ingredient_LIB* RS2_SafePlaceManager_Dojo::Cast_Ingredient_LIB() { return this; }
Message_LIB* RS2_SafePlaceManager_Dojo::Cast_Message_LIB() {}
CheckPoint_LIB* RS2_SafePlaceManager_Dojo::Cast_CheckPoint_LIB() {}
Damage_LIB* RS2_SafePlaceManager_Dojo::Cast_Damage_LIB() {}
