#include "ai2cpp/interfaces.h"

class RS2_DoorSimple_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    char m_pad14[0xC];   // unknown members up to 0x20
    RS2_DoorSimple_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_DoorSimple_libs();
    long DoorSimple_IsVisualClosed();
    void DoorSimple_EndClosed();
};

class RS2_DoorSimple : public RS2_DoorSimple_libs {
public:
    void* m_vars;   // 0x20
    void* m_initVars;   // 0x24
    void* m_staticVars;   // 0x28
    RS2_DoorSimple(SCR* scr);
    static RS2_DoorSimple* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    long _DoorSimple_Loop();
    static long TRACK_DoorSimple_Loop(void* self, unsigned long);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_DoorSimple();
};

// Loop__14RS2_DoorSimpleFv
long RS2_DoorSimple::_DoorSimple_Loop() {
    if (DoorSimple_IsVisualClosed() != 0) {
        DoorSimple_EndClosed();
    }
    return 2;
}

// TRACK_DoorSimple_Loop__14RS2_DoorSimpleFPvUl
long RS2_DoorSimple::TRACK_DoorSimple_Loop(void* self, unsigned long flag) {
    RS2_DoorSimple* d = (RS2_DoorSimple*)self;
    if (flag != 0) {
        if (d->DoorSimple_IsVisualClosed() != 0) {
            d->DoorSimple_EndClosed();
        }
        return 2;
    }
    if (d->DoorSimple_IsVisualClosed() != 0) {
        d->DoorSimple_EndClosed();
    }
    return 2;
}

RS2_DoorSimple::RS2_DoorSimple(SCR* scr) : RS2_DoorSimple_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_DoorSimple::~RS2_DoorSimple() {}

RS2_DoorSimple* RS2_DoorSimple::Create(SCR* scr) { return new RS2_DoorSimple(scr); }

void RS2_DoorSimple::StaticInit() { RS2_DoorSimple_libs::StaticInit(); }

void RS2_DoorSimple::Init(SCR* scr) {}

#pragma push
#pragma warning off (10184)
Damage_LIB* RS2_DoorSimple::Cast_Damage_LIB() {}
CheckPoint_LIB* RS2_DoorSimple::Cast_CheckPoint_LIB() {}
Message_LIB* RS2_DoorSimple::Cast_Message_LIB() {}
Ingredient_LIB* RS2_DoorSimple::Cast_Ingredient_LIB() {}
Quest_LIB* RS2_DoorSimple::Cast_Quest_LIB() {}
#pragma pop
