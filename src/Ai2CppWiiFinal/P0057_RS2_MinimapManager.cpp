#include "ai2cpp/interfaces.h"

struct SCR_tt_Function_;
void SCR_TrackCurChange_C(SCR_tt_Function_* fn);
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);
extern void* lbl_1_bss_2A8;
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
long SCR_i_GetMetaLabel();
void SCR_SetMetaLabel(long v);
void OBJ_PosGet_C(OBJ* obj, MTH_tt_Vector3* out);
void OBJ_PosSet_C(OBJ* obj, MTH_tt_Vector3* in);

class RS2_Minimap_libs {
public:
    void Minimap_Update(long v);
};

class RS2_LoadingManager_libs {
public:
    long RS2_LoadingManager_IsLoadingfinished();
};

class RS2_Hud_libs {
public:
    long Hud_IsInitMagmaDone();
};

// Same layout as in P0057_RS2_MinimapManager_libs.cpp (declarations only).
class RS2_MinimapManager_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;        // 0x8
    void* m_initVars;    // 0xC
    void* m_staticVars;  // 0x10
    long m_f14;          // 0x14
    long m_f18;          // 0x18
    long m_f1c;          // 0x1C

    RS2_MinimapManager_libs(SCR* scr);
    virtual ~RS2_MinimapManager_libs();
    static void StaticInit();
    void Init(SCR* scr);
    void MinimapManager_Hide();
    void MinimapManager_Show();
};

class RS2_MinimapManager : public RS2_MinimapManager_libs {
public:
    void* m_vars;        // 0x20
    void* m_initVars;    // 0x24
    void* m_staticVars;  // 0x28
    RS2_MinimapManager(SCR* scr);
    virtual ~RS2_MinimapManager();
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    static RS2_MinimapManager* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    long _MinimapManager_Loop();
    long _MinimapManager_Init();
    static long TRACK_MinimapManager_Loop(void* self, unsigned long);
    static long TRACK_MinimapManager_Init(void* self, unsigned long);
};

long RS2_MinimapManager::_MinimapManager_Loop() {
    if (*(long*)((char*)m_initVars + 0x38)) {
        MTH_tt_Vector3 pos;
        OBJ_PosGet_C(*(OBJ**)((char*)m_initVars + 0x48), &pos);
        OBJ_PosSet_C(m_obj, &pos);
        ((RS2_Minimap_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)m_initVars + 0x38)))->Minimap_Update(0);
    }
    return 2;
}

long RS2_MinimapManager::_MinimapManager_Init() {
    if (SCR_i_GetMetaLabel() != 1) {
        SCR_SetMetaLabel(1);
    }
    if (((RS2_LoadingManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e88)))->RS2_LoadingManager_IsLoadingfinished() == 0) {
        return 1;
    }
    SCR_SetMetaLabel(0);
    if (((RS2_Hud_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_IsInitMagmaDone() != 0) {
        if (*(long*)((char*)m_initVars + 0x34) == 0) {
            MinimapManager_Hide();
        } else {
            MinimapManager_Show();
        }
        SCR_TrackCurChange_C((SCR_tt_Function_*)lbl_1_bss_2A8);
    }
    return 2;
}

long RS2_MinimapManager::TRACK_MinimapManager_Loop(void* self, unsigned long) {
    return ((RS2_MinimapManager*)self)->_MinimapManager_Loop();
}

long RS2_MinimapManager::TRACK_MinimapManager_Init(void* self, unsigned long) {
    return ((RS2_MinimapManager*)self)->_MinimapManager_Init();
}

RS2_MinimapManager::RS2_MinimapManager(SCR* scr) : RS2_MinimapManager_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_MinimapManager::~RS2_MinimapManager() {}

RS2_MinimapManager* RS2_MinimapManager::Create(SCR* scr) {
    return new RS2_MinimapManager(scr);
}

void RS2_MinimapManager::StaticInit() {
    RS2_MinimapManager_libs::StaticInit();
    lbl_1_bss_2A8 = LOA_pt_KeySearchRealAddress(0x1d300794, 0);
}

void RS2_MinimapManager::Init(SCR* scr) {}

Damage_LIB* RS2_MinimapManager::Cast_Damage_LIB() {}
CheckPoint_LIB* RS2_MinimapManager::Cast_CheckPoint_LIB() {}
Message_LIB* RS2_MinimapManager::Cast_Message_LIB() {}
Ingredient_LIB* RS2_MinimapManager::Cast_Ingredient_LIB() {}
Quest_LIB* RS2_MinimapManager::Cast_Quest_LIB() {}
