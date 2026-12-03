#include "ai2cpp/interfaces.h"

#define FLD(T, b, o) (*(T*)((char*)(b) + (o)))

// ---- externals (other translation units) ----
struct MTH_tt_Matrix44 { float m[16]; };
struct VIS;
long SCR_ObjMe_C();
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_PosSet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_HorizonGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_HorizonSet_C(OBJ* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void OBJ_BankingGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
void CAM_View2Dto3D_C(long idx, MTH_tt_Vector3* in, MTH_tt_Vector3* out);
float TIME_GetDT_C();
void VIS_RenderListOrderSet_C(VIS* v, long order);
void* LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);
void vAvgInit(SCR* scr, object o, MTH_tt_Matrix44& m, vector v);
vector vAvgUpdate(SCR* scr, object o, MTH_tt_Matrix44& m, vector a, vector b, float dt);

class RS2_Menu_libs {
public:
    void Menu_Shop_Open(object o, long v);
};
class RS2_PlayerController_libs {
public:
    long PC_IsSynchroFinished();
};

object lbl_1_bss_530;  // constructed by this unit's static initializer (fn_1_DCA9C)
#define lbl_1_bss_530 (*(void**)&lbl_1_bss_530)

struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }

// ---- class chain (classgen output, parents are defined in other files) ----
class RS2_SafePlace_Shop_libs : public SCR2CPP_BaseModel, public virtual Ingredient_LIB {
public:
    void* m_vars;   // 0xC
    void* m_initVars;   // 0x10
    void* m_staticVars;   // 0x14
    char m_pad18[0x14];   // unknown members up to 0x2C
    RS2_SafePlace_Shop_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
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
    virtual object SafePlaceManager_Shop_GetTargetForIngredientTooltip();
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
    virtual long RS2_SafePlace_Shop_MagmaCallBack(ViD_tt_Stock_&);
};

class RS2_SafePlace_Shop : public RS2_SafePlace_Shop_libs {
public:
    void* m_vars;   // 0x2C
    void* m_initVars;   // 0x30
    void* m_staticVars;   // 0x34
    RS2_SafePlace_Shop(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_SafePlace_Shop();
};

class RS2_SafePlaceManager_Saloon_libs : public RS2_SafePlace_Shop {
public:
    void* m_vars;   // 0x38
    void* m_initVars;   // 0x3C
    void* m_staticVars;   // 0x40
    long m_ingr44; long m_fk48; long m_hat4c; long m_coat50; long m_health54; long m_func58;
    RS2_SafePlaceManager_Saloon_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_SafePlaceManager_Saloon_libs();
    virtual void RS2_SafePlace_Shop_CheckAbilitiesForce(long);
    virtual void SafePlaceManager_Shop_ChangeRenderList(long);
    virtual void SafePlaceManager_Shop_Menu_Open();
    virtual long SafePlaceManager_Shop_GetShopPhase();
    virtual object SafePlaceManager_Shop_GetTargetForIngredientTooltip();
    virtual float SafePlaceManager_Shop_GetOffsetForIngredientTooltip();
    virtual void SafePlaceManager_Init3DParameters();
    virtual long SafePlaceManager_Shop_GetUpgradeFromSlot(long);
    virtual long SafePlaceManager_Shop_GetItemFromSlot(long);
    virtual long SafePlaceManager_SlotType(long);
    virtual long SafePlaceManager_Shop_GetShopHolderFromSlot(long);
    virtual long RS2_SafePlace_Shop_MagmaCallBack(ViD_tt_Stock_&);
    virtual object LibIngredient_GetSnapObj();
    virtual long LibIngredient_IsValidForExit();
    // non-virtual helpers of this class (defined in other files)
    void SafePlaceManager_Saloon_GetAmorPointed();
    void SafePlaceManager_Saloon_GetCardPointed();
    void SafePlaceManager_Saloon_GetPointedFK();
    void SafePlaceManager_Saloon_GetHealthPointed();
    void SafePlaceManager_Saloon_Card_CheckAbilities();
    void SafePlaceManager_Saloon_Armor_CheckAbilities();
    void SafePlaceManager_Saloon_FK_CheckAbilities();
    void SafePlaceManager_Saloon_Health_CheckAbilities();
    long SafePlaceManager_Saloon_Ingredient_Interface_Init(SCR* scr);
    long SafePlaceManager_Saloon_FK_Functions_Init(SCR* scr);
    long SafePlaceManager_Saloon_Hat_Functions_Init(SCR* scr);
    long SafePlaceManager_Saloon_Coat_Functions_Init(SCR* scr);
    long SafePlaceManager_Saloon_Health_Functions_Init(SCR* scr);
    long SafePlaceManager_Saloon_Functions_Init(SCR* scr);
    static void SafePlaceManager_Saloon_Ingredient_Interface_StaticInit();
    static void SafePlaceManager_Saloon_FK_Functions_StaticInit();
    static void SafePlaceManager_Saloon_Hat_Functions_StaticInit();
    static void SafePlaceManager_Saloon_Coat_Functions_StaticInit();
    static void SafePlaceManager_Saloon_Health_Functions_StaticInit();
    static void SafePlaceManager_Saloon_Functions_StaticInit();
    void SafePlaceManager_Saloon_UpdateSnapPos();
};

// ---------------------------------------------------------------------------
// Functions, address order
// ---------------------------------------------------------------------------

// SafePlaceManager_Shop_ChangeRenderList__32RS2_SafePlaceManager_Saloon_libsFl
void RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Shop_ChangeRenderList(long on) {
    SCR2CPP_Context ctx(m_scr);
    long idx = FLD(long, m_initVars, 0x28);
    if (idx < 0) {
        return;
    }
    void* obj;
    switch (FLD(long, m_initVars, 0x34)) {
    case 4:
        obj = *(void**)((char*)m_vars + idx * 4 + 0x64);
        break;
    case 3:
        obj = *(void**)((char*)m_vars + idx * 4 + 0x4c);
        break;
    default:
        return;
    }
    long order = 0;
    if (on != 0) {
        order = 2;
    }
    void* mdf = OBJ_MDFGet_C((OBJ*)obj, 3, 0);
    if (mdf != 0) {
        VIS_RenderListOrderSet_C((VIS*)mdf, order);
    }
}

// NONMATCHING: 73% stack frame is 0x60 bytes larger than the original (extra locals / temporaries), loop register schedule differs
void RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Saloon_UpdateSnapPos() {
    SCR2CPP_Context ctx(m_scr);
    switch (FLD(long, m_initVars, 0x34)) {
    case 0:
        if (FLD(long, m_initVars, 0x238) == 0 && FLD(long, m_initVars, 0x234) != 0) {
            FLD(long, m_initVars, 0x234) = 0;
            for (long i = 0, p40 = 0, p12 = 0; i < 4; i++, p40 += 0x40, p12 += 0xc) {
                vector a = FLD(vector, (char*)m_initVars + p12, 0x2cc);
                vAvgInit(m_scr, ObjFromHandle((long)m_obj), FLD(MTH_tt_Matrix44, (char*)m_initVars + p40, 0x35c), a);
                vector b = FLD(vector, (char*)m_initVars + p12, 0x2fc);
                vAvgInit(m_scr, ObjFromHandle((long)m_obj), FLD(MTH_tt_Matrix44, (char*)m_initVars + p40, 0x45c), b);
            }
        }
        if (FLD(long, m_initVars, 0x238) == 0) {
            for (long i = 0, p40 = 0, p12 = 0, p4 = 0; i < 4; i++, p40 += 0x40, p12 += 0xc, p4 += 4) {
                vector v13c = vector(0.05f, 0.05f, 0.05f);
                vector a148 = FLD(vector, (char*)m_initVars + p12, 0x23c);
                float dt = TIME_GetDT_C();
                vector r154 = vAvgUpdate(m_scr, ObjFromHandle((long)m_obj), FLD(MTH_tt_Matrix44, (char*)m_initVars + p40, 0x35c), a148, v13c, dt);
                OBJ_PosSet_C((OBJ*)FLD(void*, m_vars, p4 + 0x3c), &r154);
                MTH_tt_Vector3* pv = (MTH_tt_Vector3*)((char*)m_initVars + p12 + 0x29c);
                vector v10c = vector(0.05f, 0.05f, 0.05f);
                vector a118 = FLD(vector, (char*)m_initVars + p12, 0x26c);
                dt = TIME_GetDT_C();
                vector r124 = vAvgUpdate(m_scr, ObjFromHandle((long)m_obj), FLD(MTH_tt_Matrix44, (char*)m_initVars + p40, 0x45c), a118, v10c, dt);
                OBJ_HorizonSet_C((OBJ*)FLD(void*, m_vars, p4 + 0x3c), &r124, pv);
            }
        }
        break;
    case 2:
        SafePlaceManager_Saloon_GetAmorPointed();
        break;
    case 1:
        if (FLD(long, m_initVars, 0x234) == 0 && FLD(long, m_initVars, 0x48) == 0) {
            if (((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e70)))->PC_IsSynchroFinished() != 0) {
                FLD(long, m_initVars, 0x234) = 1;
                FLD(long, m_initVars, 0x238) = 0;
                for (long i = 0, p4 = 0, p12 = 0, p40 = 0; i < 4; i++, p4 += 4, p12 += 0xc, p40 += 0x40) {
                    vector p;
                    OBJ_PosGet_C((OBJ*)FLD(void*, m_vars, p4 + 0x3c), &p);
                    FLD(vector, (char*)m_initVars + p12, 0x23c) = p;
                    vector h;
                    OBJ_HorizonGet_C((OBJ*)FLD(void*, m_vars, p4 + 0x3c), &h);
                    FLD(vector, (char*)m_initVars + p12, 0x26c) = h;
                    float x = 0.2f * (float)(i + 1);
                    vector d0(x, 0.5f, 0.4f);
                    vector dc;
                    CAM_View2Dto3D_C(0, &d0, &dc);
                    FLD(vector, (char*)m_initVars + p12, 0x2cc) = dc;
                    vector c4;
                    OBJ_HorizonGet_C((OBJ*)lbl_1_bss_530, &c4);
                    FLD(vector, (char*)m_initVars + p12, 0x2fc) = c4;
                    vector b8;
                    OBJ_BankingGet_C((OBJ*)FLD(void*, m_vars, p4 + 0x3c), &b8);
                    FLD(vector, (char*)m_initVars + p12, 0x29c) = b8;
                    vector ac = FLD(vector, (char*)m_initVars + p12, 0x23c);
                    vAvgInit(m_scr, ObjFromHandle((long)m_obj), FLD(MTH_tt_Matrix44, (char*)m_initVars + p40, 0x35c), ac);
                    vector a0 = FLD(vector, (char*)m_initVars + p12, 0x26c);
                    vAvgInit(m_scr, ObjFromHandle((long)m_obj), FLD(MTH_tt_Matrix44, (char*)m_initVars + p40, 0x45c), a0);
                }
            }
        }
        if (FLD(long, m_initVars, 0x234) != 0) {
            for (long i = 0, p40 = 0, p12 = 0, p4 = 0; i < 4; i++, p40 += 0x40, p12 += 0xc, p4 += 4) {
                vector v70 = vector(0.05f, 0.05f, 0.05f);
                vector v88 = FLD(vector, (char*)m_initVars + p12, 0x2cc);
                float dt = TIME_GetDT_C();
                vector r94 = vAvgUpdate(m_scr, ObjFromHandle((long)m_obj), FLD(MTH_tt_Matrix44, (char*)m_initVars + p40, 0x35c), v88, v70, dt);
                OBJ_PosSet_C((OBJ*)FLD(void*, m_vars, p4 + 0x3c), &r94);
                vector sight;
                OBJ_SightGet_C((OBJ*)lbl_1_bss_530, &sight);
                vector neg(-sight.x, -sight.y, -sight.z);
                vector v40 = vector(0.05f, 0.05f, 0.05f);
                vector v58 = FLD(vector, (char*)m_initVars + p12, 0x2fc);
                dt = TIME_GetDT_C();
                vector r64 = vAvgUpdate(m_scr, ObjFromHandle((long)m_obj), FLD(MTH_tt_Matrix44, (char*)m_initVars + p40, 0x45c), v58, v40, dt);
                OBJ_HorizonSet_C((OBJ*)FLD(void*, m_vars, p4 + 0x3c), &r64, &neg);
            }
        }
        SafePlaceManager_Saloon_GetCardPointed();
        break;
    case 3:
        SafePlaceManager_Saloon_GetPointedFK();
        break;
    case 4:
        SafePlaceManager_Saloon_GetHealthPointed();
        break;
    }
}

// SafePlaceManager_Shop_Menu_Open__32RS2_SafePlaceManager_Saloon_libsFv
void RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Shop_Menu_Open() {
    SCR2CPP_Context ctx(m_scr);
    if (FLD(long, m_initVars, 0x198) == 0) {
        FLD(long, m_initVars, 0x198) = 1;
        ((RS2_Menu_libs*)SCR_go_GetNativeObject((SCR*)FLD(void*, SCR_go_GetUniverseInit(), 0x13e80)))->Menu_Shop_Open(ObjMe(), 2);
    }
}

// SafePlaceManager_Shop_GetShopPhase__32RS2_SafePlaceManager_Saloon_libsFv
long RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Shop_GetShopPhase() {
    SCR2CPP_Context ctx(m_scr);
    long mode = FLD(long, m_initVars, 0x34);
    if ((unsigned long)(mode - 2) <= 2) {
        if (FLD(long, m_initVars, 0x38) < 3) {
            return 0;
        }
        return 1;
    }
    if (FLD(long, m_initVars, 0x38) < 2) {
        return 0;
    }
    return 1;
}

// SafePlaceManager_Shop_GetTargetForIngredientTooltip__32RS2_SafePlaceManager_Saloon_libsFv
object RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Shop_GetTargetForIngredientTooltip() {
    SCR2CPP_Context ctx(m_scr);
    return *(object*)((char*)m_vars + 0x18);
}

// SafePlaceManager_Shop_GetOffsetForIngredientTooltip__32RS2_SafePlaceManager_Saloon_libsFv
float RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Shop_GetOffsetForIngredientTooltip() {
    SCR2CPP_Context ctx(m_scr);
    return 1.4f;
}

// (the original re-reads m_initVars->0x160 for the store; a volatile read reproduces the reload)
void RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Init3DParameters() {
    SCR2CPP_Context ctx(m_scr);
    if (SafePlaceManager_Shop_GetShopPhase() == 1) {
        switch (FLD(long, m_initVars, 0x34)) {
        case 2:
            FLD(vector, m_initVars, 0x178) = vector(0.0f, 0.0f, 0.0f);
            FLD(vector, m_initVars, 0x184) = vector(0.8f, 0.5f, 1.0f);
            break;
        case 1:
            FLD(vector, m_initVars, 0x178) = vector(0.0f, 0.0f, 0.0f);
            FLD(vector, m_initVars, 0x184) = vector(0.8f, 0.5f, 0.25f);
            break;
        case 4:
            FLD(vector, m_initVars, 0x178) = vector(0.0f, 0.0f, 0.1f);
            FLD(vector, m_initVars, 0x184) = vector(0.8f, 0.5f, 0.8f);
            break;
        case 3:
            FLD(vector, m_initVars, 0x178) = vector(0.0f, 0.0f, 0.1f);
            FLD(vector, m_initVars, 0x184) = vector(0.8f, 0.5f, 0.8f);
            break;
        }
        SafePlaceManager_Saloon_UpdateSnapPos();
        FLD(long, m_initVars, 0x84) = 1;
        if (FLD(long, m_initVars, 0x160) != 0) {
            FLD(long, m_initVars, 0x8c) = *(volatile long*)((char*)m_initVars + 0x160);
        }
    }
}

// RS2_SafePlace_Shop_CheckAbilitiesForce__32RS2_SafePlaceManager_Saloon_libsFl
void RS2_SafePlaceManager_Saloon_libs::RS2_SafePlace_Shop_CheckAbilitiesForce(long v) {
    SCR2CPP_Context ctx(m_scr);
    FLD(long, m_initVars, 0x1a0) = v;
    SafePlaceManager_Saloon_Card_CheckAbilities();
    SafePlaceManager_Saloon_Armor_CheckAbilities();
    SafePlaceManager_Saloon_FK_CheckAbilities();
    SafePlaceManager_Saloon_Health_CheckAbilities();
}

// __ct__32RS2_SafePlaceManager_Saloon_libsFP3SCR
RS2_SafePlaceManager_Saloon_libs::RS2_SafePlaceManager_Saloon_libs(SCR* scr) : RS2_SafePlace_Shop(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

// __dt__32RS2_SafePlaceManager_Saloon_libsFv
RS2_SafePlaceManager_Saloon_libs::~RS2_SafePlaceManager_Saloon_libs() {}

// StaticInit__32RS2_SafePlaceManager_Saloon_libsFv
void RS2_SafePlaceManager_Saloon_libs::StaticInit() {
    SafePlaceManager_Saloon_Ingredient_Interface_StaticInit();
    SafePlaceManager_Saloon_FK_Functions_StaticInit();
    SafePlaceManager_Saloon_Hat_Functions_StaticInit();
    SafePlaceManager_Saloon_Coat_Functions_StaticInit();
    SafePlaceManager_Saloon_Health_Functions_StaticInit();
    SafePlaceManager_Saloon_Functions_StaticInit();
}

// Init__32RS2_SafePlaceManager_Saloon_libsFP3SCR
void RS2_SafePlaceManager_Saloon_libs::Init(SCR* scr) {
    m_ingr44 = SafePlaceManager_Saloon_Ingredient_Interface_Init(scr);
    m_fk48 = SafePlaceManager_Saloon_FK_Functions_Init(scr);
    m_hat4c = SafePlaceManager_Saloon_Hat_Functions_Init(scr);
    m_coat50 = SafePlaceManager_Saloon_Coat_Functions_Init(scr);
    m_health54 = SafePlaceManager_Saloon_Health_Functions_Init(scr);
    m_func58 = SafePlaceManager_Saloon_Functions_Init(scr);
}

// SafePlaceManager_Saloon_Functions_StaticInit__32RS2_SafePlaceManager_Saloon_libsFv
void RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Saloon_Functions_StaticInit() {
    lbl_1_bss_530 = LOA_pt_KeySearchRealAddress(0x1000014e, 0);
}

// SafePlaceManager_Saloon_Functions_Init__32RS2_SafePlaceManager_Saloon_libsFP3SCR
long RS2_SafePlaceManager_Saloon_libs::SafePlaceManager_Saloon_Functions_Init(SCR* scr) {
    return 0;
}

