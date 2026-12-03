#include "ai2cpp/interfaces.h"

class RS2_LoadingManager_libs {
public:
    long RS2_LoadingManager_IsLoadingfinished();
};
void* SCR_go_GetNativeObject(SCR* scr);
char* SCR_go_GetUniverseInit();
long SCR_IsValidTrigger_C(SCR_tt_Trigger_* t);
void SCR_CallTrigger_C(SCR_tt_Trigger_* t);
void SCR_TrackCurStop_C();
void OBJ_ControlApplySet_C(OBJ* o, long v);

class RS2_Spawner_Player_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0xC
    void* m_initVars;   // 0x10
    void* m_staticVars;   // 0x14
    char m_pad18[0x10];   // unknown members up to 0x28
    RS2_Spawner_Player_libs(SCR* scr);
    virtual ~RS2_Spawner_Player_libs();
    virtual long Actor_GetValidKey(object);
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    static void StaticInit();
    void Init(SCR* scr);
};

class RS2_Spawner_Player : public RS2_Spawner_Player_libs {
public:
    void* m_vars;   // 0x28
    void* m_initVars;   // 0x2C
    void* m_staticVars;   // 0x30
    RS2_Spawner_Player(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Spawner_Player();
    static RS2_Spawner_Player* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    long _Spawner_Player_Init();
    static long TRACK_Spawner_Player_Init(void* self, unsigned long);
};

// _Spawner_Player_Init__18RS2_Spawner_PlayerFv
long RS2_Spawner_Player::_Spawner_Player_Init() {
    if (((RS2_LoadingManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e88)))->RS2_LoadingManager_IsLoadingfinished()) {
        long o;
        long n;
        n = 0;
        o = 0;
        do {
            if (SCR_IsValidTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + o + 0x118))) SCR_CallTrigger_C((SCR_tt_Trigger_*)((char*)m_initVars + o + 0x118));
            n++;
            o += 0xe0;
        } while (n < 3);
        SCR_TrackCurStop_C();
        OBJ_ControlApplySet_C(m_obj, 0);
    }
    return 2;
}

// TRACK_Spawner_Player_Init__18RS2_Spawner_PlayerFPvUl
long RS2_Spawner_Player::TRACK_Spawner_Player_Init(void* self, unsigned long) {
    return ((RS2_Spawner_Player*)self)->_Spawner_Player_Init();
}

// __ct__18RS2_Spawner_PlayerFP3SCR
RS2_Spawner_Player::RS2_Spawner_Player(SCR* scr) : RS2_Spawner_Player_libs(scr) {
    m_scr = scr; m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr); m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__18RS2_Spawner_PlayerFv
RS2_Spawner_Player::~RS2_Spawner_Player() {}

// Create__18RS2_Spawner_PlayerFP3SCR
RS2_Spawner_Player* RS2_Spawner_Player::Create(SCR* scr) { return new RS2_Spawner_Player(scr); }

// StaticInit__18RS2_Spawner_PlayerFv
void RS2_Spawner_Player::StaticInit() { RS2_Spawner_Player_libs::StaticInit(); }

// Init__18RS2_Spawner_PlayerFP3SCR
void RS2_Spawner_Player::Init(SCR* scr) {}

// Cast_Quest_LIB__18RS2_Spawner_PlayerFv
Quest_LIB* RS2_Spawner_Player::Cast_Quest_LIB() {}

// Cast_Ingredient_LIB__18RS2_Spawner_PlayerFv
Ingredient_LIB* RS2_Spawner_Player::Cast_Ingredient_LIB() {}

// Cast_Message_LIB__18RS2_Spawner_PlayerFv
Message_LIB* RS2_Spawner_Player::Cast_Message_LIB() {}

// Cast_CheckPoint_LIB__18RS2_Spawner_PlayerFv
CheckPoint_LIB* RS2_Spawner_Player::Cast_CheckPoint_LIB() { return this; }

// Cast_Damage_LIB__18RS2_Spawner_PlayerFv
Damage_LIB* RS2_Spawner_Player::Cast_Damage_LIB() {}
