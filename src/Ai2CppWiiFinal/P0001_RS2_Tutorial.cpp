#include "ai2cpp/interfaces.h"

// RS2_Tutorial_libs introduces the CheckPoint_LIB virtual base (vbptr at +8), see P0001_RS2_Tutorial_Slash_Directional.cpp
class RS2_Tutorial_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    virtual ~RS2_Tutorial_libs();   // defined in the libs unit
};

class RS2_Tutorial : public RS2_Tutorial_libs {
public:
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual ~RS2_Tutorial();   // defined in another unit
};

Quest_LIB* RS2_Tutorial::Cast_Quest_LIB() {}
Ingredient_LIB* RS2_Tutorial::Cast_Ingredient_LIB() {}
Message_LIB* RS2_Tutorial::Cast_Message_LIB() {}
CheckPoint_LIB* RS2_Tutorial::Cast_CheckPoint_LIB() { return this; }
Damage_LIB* RS2_Tutorial::Cast_Damage_LIB() {}
