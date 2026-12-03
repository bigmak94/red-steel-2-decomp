#include "ai2cpp/interfaces.h"

struct SCR_tt_Signal_ { long a, b, c; char pad[0x54 - 12]; };
struct MDF;
long SCR_CBAdd_C(SCR* scr, long n, SCR_tt_Signal_* sig);
long SCR_CreateSignal(SCR* scr, char* name, long (*cb)(void*, ViD_tt_Stock_&));
void MDF_ControlApplySet_C(MDF* m, long a);

// Base class lives in another packet's translation unit: declare only.
class RS2_MinimapBeacon_libs : public SCR2CPP_BaseModel, public virtual Message_LIB, public virtual CheckPoint_LIB {
public:
    void* m_vars;        // 0x10
    void* m_initVars;    // 0x14
    void* m_staticVars;  // 0x18
    long m_1C; long m_20; long m_24; long m_28; long m_2C;
    RS2_MinimapBeacon_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_MinimapBeacon_libs();
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_);
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    static long TRIGGER_TExec_MinimapBeacon_Undisplay(void*, ViD_tt_Stock_&);
};

class RS2_MinimapBeacon : public RS2_MinimapBeacon_libs {
public:
    void* m_vars;        // 0x30
    void* m_initVars;    // 0x34
    void* m_staticVars;  // 0x38
    RS2_MinimapBeacon(SCR* scr);
    virtual ~RS2_MinimapBeacon();
    virtual Damage_LIB* Cast_Damage_LIB() {}
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() { return this; }
    virtual Message_LIB* Cast_Message_LIB() { return this; }
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Quest_LIB* Cast_Quest_LIB() {}
    long _MinimapBeacon_Init();
    static long TRACK_MinimapBeacon_Init(void* self, unsigned long);
    static RS2_MinimapBeacon* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

long RS2_MinimapBeacon::_MinimapBeacon_Init() {
    SCR_tt_Signal_ sig;
    ((long (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(&sig, m_scr, "TExec_MinimapBeacon_Undisplay", RS2_MinimapBeacon_libs::TRIGGER_TExec_MinimapBeacon_Undisplay);
    SCR_CBAdd_C(m_scr, 0xdffff, &sig);
    MDF_ControlApplySet_C((MDF*)m_scr, 0);
    return 2;
}

long RS2_MinimapBeacon::TRACK_MinimapBeacon_Init(void* self, unsigned long) {
    return ((RS2_MinimapBeacon*)self)->_MinimapBeacon_Init();
}

RS2_MinimapBeacon::RS2_MinimapBeacon(SCR* scr) : RS2_MinimapBeacon_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_MinimapBeacon::~RS2_MinimapBeacon() {}

RS2_MinimapBeacon* RS2_MinimapBeacon::Create(SCR* scr) {
    return new RS2_MinimapBeacon(scr);
}

void RS2_MinimapBeacon::StaticInit() {
    RS2_MinimapBeacon_libs::StaticInit();
}

void RS2_MinimapBeacon::Init(SCR* scr) {}
