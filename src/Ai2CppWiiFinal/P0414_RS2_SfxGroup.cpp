#include "ai2cpp/interfaces.h"

long SCR_ObjMe_C();
void SCR_TrackCurStop_C();
struct MDF;
OBJ* OBJ_MDFGet_C(OBJ* o, long a, long b);
void MDF_ControlApplySet_C(MDF* m, long v);

class RS2_SfxGroup_libs : public SCR2CPP_BaseModel, public virtual Message_LIB, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0x10
    void* m_initVars;   // 0x14
    void* m_staticVars;   // 0x18
    char m_pad1C[0x10];   // unknown members up to 0x2C
    RS2_SfxGroup_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_SfxGroup_libs();
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
};

class RS2_SfxGroup : public RS2_SfxGroup_libs {
public:
    void* m_vars;   // 0x2C
    void* m_initVars;   // 0x30
    void* m_staticVars;   // 0x34
    RS2_SfxGroup(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_SfxGroup();
    static RS2_SfxGroup* Create(SCR* scr);
    static long TRACK_SfxGroup_Init(void* self, unsigned long);
    long _SfxGroup_Init();
};

// _SfxGroup_Init__12RS2_SfxGroupFv
long RS2_SfxGroup::_SfxGroup_Init() {
    SCR_TrackCurStop_C();
    MDF* mdf = (MDF*)OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0);
    MDF_ControlApplySet_C(mdf, 0);
    return 2;
}

// TRACK_SfxGroup_Init__12RS2_SfxGroupFPvUl
long RS2_SfxGroup::TRACK_SfxGroup_Init(void* self, unsigned long) {
    SCR_TrackCurStop_C();
    MDF* mdf = (MDF*)OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0);
    MDF_ControlApplySet_C(mdf, 0);
    return 2;
}

// __ct__12RS2_SfxGroupFP3SCR
RS2_SfxGroup::RS2_SfxGroup(SCR* scr) : RS2_SfxGroup_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__12RS2_SfxGroupFv
RS2_SfxGroup::~RS2_SfxGroup() {}

// Create__12RS2_SfxGroupFP3SCR
RS2_SfxGroup* RS2_SfxGroup::Create(SCR* scr) { return new RS2_SfxGroup(scr); }

// StaticInit__12RS2_SfxGroupFv
void RS2_SfxGroup::StaticInit() { RS2_SfxGroup_libs::StaticInit(); }

// Init__12RS2_SfxGroupFP3SCR
void RS2_SfxGroup::Init(SCR* scr) {}

// Cast_Quest_LIB__12RS2_SfxGroupFv
Quest_LIB* RS2_SfxGroup::Cast_Quest_LIB() {}

// Cast_Ingredient_LIB__12RS2_SfxGroupFv
Ingredient_LIB* RS2_SfxGroup::Cast_Ingredient_LIB() {}

// Cast_Message_LIB__12RS2_SfxGroupFv
Message_LIB* RS2_SfxGroup::Cast_Message_LIB() { return this; }

// Cast_CheckPoint_LIB__12RS2_SfxGroupFv
CheckPoint_LIB* RS2_SfxGroup::Cast_CheckPoint_LIB() { return this; }

// Cast_Damage_LIB__12RS2_SfxGroupFv
Damage_LIB* RS2_SfxGroup::Cast_Damage_LIB() {}
