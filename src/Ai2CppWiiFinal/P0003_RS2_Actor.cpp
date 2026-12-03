#include "ai2cpp/scr2cpp.h"

class Damage_LIB : public virtual SCR2CPP_Root {
};

class RS2_Actor : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Damage_LIB* Cast_Damage_LIB();
};

Quest_LIB* RS2_Actor::Cast_Quest_LIB() {}
Ingredient_LIB* RS2_Actor::Cast_Ingredient_LIB() {}
Message_LIB* RS2_Actor::Cast_Message_LIB() {}
CheckPoint_LIB* RS2_Actor::Cast_CheckPoint_LIB() {}
Damage_LIB* RS2_Actor::Cast_Damage_LIB() {
    return this;
}
