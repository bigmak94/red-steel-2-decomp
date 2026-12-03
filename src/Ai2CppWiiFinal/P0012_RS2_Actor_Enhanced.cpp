#include "ai2cpp/interfaces.h"

// Layout: Y holds the model base and the Damage vbptr (0x8); the CheckPoint vbptr lands after Y at 0x50.
class RS2_Actor_Enhanced_Y : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    char pad[0x50 - 0x0C];
};

class RS2_Actor_Enhanced : public RS2_Actor_Enhanced_Y, public virtual CheckPoint_LIB {
public:
    RS2_Actor_Enhanced(SCR* scr);
    virtual ~RS2_Actor_Enhanced();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Damage_LIB* Cast_Damage_LIB();
};

Quest_LIB* RS2_Actor_Enhanced::Cast_Quest_LIB() {}
Ingredient_LIB* RS2_Actor_Enhanced::Cast_Ingredient_LIB() {}
Message_LIB* RS2_Actor_Enhanced::Cast_Message_LIB() {}
CheckPoint_LIB* RS2_Actor_Enhanced::Cast_CheckPoint_LIB() {}
Damage_LIB* RS2_Actor_Enhanced::Cast_Damage_LIB() {
    return this;
}
