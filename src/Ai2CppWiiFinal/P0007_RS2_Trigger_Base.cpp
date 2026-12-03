#include "ai2cpp/interfaces.h"

struct RS2_Trigger_Base_pad24 { char m_pad[0x24]; };

class RS2_Trigger_Base : public SCR2CPP_BaseModel, public virtual Damage_LIB, public RS2_Trigger_Base_pad24, public virtual Message_LIB {
public:
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
};

// NONMATCHING: 99.8% Damage vbase slot is at +0x2c here instead of +0x8 (base layout not reproduced)
Damage_LIB* RS2_Trigger_Base::Cast_Damage_LIB() { return this; }
CheckPoint_LIB* RS2_Trigger_Base::Cast_CheckPoint_LIB() { }
Message_LIB* RS2_Trigger_Base::Cast_Message_LIB() { return this; }
Ingredient_LIB* RS2_Trigger_Base::Cast_Ingredient_LIB() { }
Quest_LIB* RS2_Trigger_Base::Cast_Quest_LIB() { }
