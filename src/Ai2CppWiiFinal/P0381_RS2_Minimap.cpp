#include "ai2cpp/interfaces.h"

long SCR_i_GetMetaLabel();
void SCR_SetMetaLabel(long v);
void SCR_TrackCurStop_C();
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);

class RS2_LoadingManager_libs {
public:
    long RS2_LoadingManager_IsLoadingfinished();
};
class RS2_Hud_libs {
public:
    long Hud_IsInitMagmaDone();
};
class RS2_MinimapManager_libs {
public:
    void MinimapManager_IconsNofityUpdateNeeded(long);
};

class RS2_Minimap_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0xC
    void* m_initVars;   // 0x10
    void* m_staticVars;   // 0x14
    long m_initRes18;
    long m_initRes1C;
    long m_initRes20;
    long m_initRes24;
    RS2_Minimap_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Minimap_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    long Minimap_Base_Init(SCR*);
    static void Minimap_Base_StaticInit();
    long Minimap_CB_Init(SCR*);
    static void Minimap_CB_StaticInit();
    long Minimap_Checkpoint_Init(SCR*);
    static void Minimap_Checkpoint_StaticInit();
    long Minimap_Public_Init(SCR*);
    static void Minimap_Public_StaticInit();
    void Minimap_SetMaskActive(long);
};

class RS2_Minimap : public RS2_Minimap_libs {
public:
    void* m_vars;   // 0x28
    void* m_initVars;   // 0x2C
    void* m_staticVars;   // 0x30
    RS2_Minimap(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Minimap();
    static RS2_Minimap* Create(SCR*);
    static long TRACK_Minimap_Init(void*, unsigned long);
    long _Minimap_Init();
};

// NONMATCHING: 95.9% register allocation: original keeps m_initVars and idx*12 in callee-saved regs across the universe call (3 saved regs), ours folds them
long RS2_Minimap::_Minimap_Init() {
    if (SCR_i_GetMetaLabel() != 1) {
        SCR_SetMetaLabel(1);
    }
    if (!((RS2_LoadingManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e88)))->RS2_LoadingManager_IsLoadingfinished()) {
        return 1;
    }
    SCR_SetMetaLabel(0);
    if (((RS2_Hud_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_IsInitMagmaDone()) {
        if (*(long*)((char*)m_vars + 0x8) != -1) {
            long off = *(long*)((char*)m_vars + 0x8) * 0xc;
            char* iv = (char*)m_initVars;
            ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13ea8)))->MinimapManager_IconsNofityUpdateNeeded(
                (*(long*)(iv + off + 0x11c) << 8) + *(long*)(iv + off + 0x118));
        } else {
            ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13ea8)))->MinimapManager_IconsNofityUpdateNeeded(0x1f);
        }
        Minimap_SetMaskActive(*(long*)((char*)m_initVars + 0x348));
        *(long*)((char*)m_initVars + 0x370) = 1;
        SCR_TrackCurStop_C();
    }
    return 2;
}

long RS2_Minimap::TRACK_Minimap_Init(void* self, unsigned long) {
    return ((RS2_Minimap*)self)->_Minimap_Init();
}

RS2_Minimap::RS2_Minimap(SCR* scr) : RS2_Minimap_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_Minimap::~RS2_Minimap() {}

RS2_Minimap* RS2_Minimap::Create(SCR* scr) {
    return new RS2_Minimap(scr);
}

void RS2_Minimap::StaticInit() {
    RS2_Minimap_libs::StaticInit();
}

void RS2_Minimap::Init(SCR* scr) {}

#pragma warning off (10184)
Quest_LIB* RS2_Minimap::Cast_Quest_LIB() {}
Ingredient_LIB* RS2_Minimap::Cast_Ingredient_LIB() {}
Message_LIB* RS2_Minimap::Cast_Message_LIB() {}
CheckPoint_LIB* RS2_Minimap::Cast_CheckPoint_LIB() { return this; }
Damage_LIB* RS2_Minimap::Cast_Damage_LIB() {}
#pragma warning on (10184)
