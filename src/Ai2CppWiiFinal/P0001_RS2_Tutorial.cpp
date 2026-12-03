#include "ai2cpp/scr2cpp.h"

class RS2_Tutorial : public SCR2CPP_BaseModel {
public:
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Damage_LIB* Cast_Damage_LIB();
};

Quest_LIB* RS2_Tutorial::Cast_Quest_LIB() {}
Ingredient_LIB* RS2_Tutorial::Cast_Ingredient_LIB() {}
Message_LIB* RS2_Tutorial::Cast_Message_LIB() {}
// NONMATCHING: 0% needs a virtual-base cast to CheckPoint_LIB (null check + vbase offset)
CheckPoint_LIB* RS2_Tutorial::Cast_CheckPoint_LIB() {}
Damage_LIB* RS2_Tutorial::Cast_Damage_LIB() {}
