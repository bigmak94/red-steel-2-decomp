#include "ai2cpp/interfaces.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

long ViD_IsRetailVersion_C();
float TIME_GetDT_C();

class RS2_AutoTracking_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0xC
    void* m_initVars;   // 0x10
    void* m_staticVars;   // 0x14
    char m_pad18[0x10];   // unknown members up to 0x28
    RS2_AutoTracking_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_AutoTracking_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    long RS2_AutoTracking_IsRecordingActive();
    long RS2_AutoTracking_IsTrackingActive();
    void RS2_AutoTracking_Dump_Progressive();
    void RS2_AutoTracking_Log_Ammo();
    void RS2_AutoTracking_Log_FightSituation();
    void RS2_AutoTracking_Log_Money();
    void RS2_AutoTracking_Log_MoneyExchange();
    void RS2_AutoTracking_Log_World();
    void RS2_AutoTracking_Log_SessionIdentifier();
};

class RS2_AutoTracking : public RS2_AutoTracking_libs {
public:
    void* m_vars;   // 0x28
    void* m_initVars;   // 0x2C
    void* m_staticVars;   // 0x30
    RS2_AutoTracking(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_AutoTracking();
    static RS2_AutoTracking* Create(SCR*);
    static long TRACK_RS2_AutoTracking_Loop(void*, unsigned long);
    long _RS2_AutoTracking_Loop();
};

// __ct__16RS2_AutoTrackingFP3SCR
RS2_AutoTracking::RS2_AutoTracking(SCR* scr) : RS2_AutoTracking_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__16RS2_AutoTrackingFv
RS2_AutoTracking::~RS2_AutoTracking() {}

// Create__16RS2_AutoTrackingFP3SCR
RS2_AutoTracking* RS2_AutoTracking::Create(SCR* scr) {
    return new RS2_AutoTracking(scr);
}

// _RS2_AutoTracking_Loop__16RS2_AutoTrackingFv
long RS2_AutoTracking::_RS2_AutoTracking_Loop() {
    if (ViD_IsRetailVersion_C() == 0) {
        if (RS2_AutoTracking_IsTrackingActive() != 0) {
            if (RS2_AutoTracking_IsRecordingActive() != 0) {
                float dt = TIME_GetDT_C();
                FLD(float, m_vars, 0x0) += dt;
                RS2_AutoTracking_Log_FightSituation();
                if (FLD(float, m_vars, 0x4) < 0.0f) {
                    RS2_AutoTracking_Log_SessionIdentifier();
                    RS2_AutoTracking_Log_World();
                    FLD(float, m_vars, 0x4) = 30.0f;
                } else {
                    dt = TIME_GetDT_C();
                    FLD(float, m_vars, 0x4) -= dt;
                }
                if (FLD(float, m_vars, 0x8) < 0.0f) {
                    RS2_AutoTracking_Log_Ammo();
                    RS2_AutoTracking_Log_Money();
                    RS2_AutoTracking_Log_MoneyExchange();
                    FLD(float, m_vars, 0x8) = 10.0f;
                } else {
                    dt = TIME_GetDT_C();
                    FLD(float, m_vars, 0x8) -= dt;
                }
            }
            if (FLD(float, m_vars, 0x128) >= 0.5f) {
                RS2_AutoTracking_Dump_Progressive();
                FLD(float, m_vars, 0x128) = 0.0f;
            } else {
                float dt2 = TIME_GetDT_C();
                FLD(float, m_vars, 0x128) += dt2;
            }
        }
    }
    return 2;
}

// TRACK_RS2_AutoTracking_Loop__16RS2_AutoTrackingFPvUl
long RS2_AutoTracking::TRACK_RS2_AutoTracking_Loop(void* self, unsigned long) {
    return ((RS2_AutoTracking*)self)->_RS2_AutoTracking_Loop();
}

void RS2_AutoTracking::StaticInit() { RS2_AutoTracking_libs::StaticInit(); }
void RS2_AutoTracking::Init(SCR* scr) {}

Damage_LIB* RS2_AutoTracking::Cast_Damage_LIB() {}
CheckPoint_LIB* RS2_AutoTracking::Cast_CheckPoint_LIB() { return this; }
Message_LIB* RS2_AutoTracking::Cast_Message_LIB() {}
Ingredient_LIB* RS2_AutoTracking::Cast_Ingredient_LIB() {}
Quest_LIB* RS2_AutoTracking::Cast_Quest_LIB() {}
