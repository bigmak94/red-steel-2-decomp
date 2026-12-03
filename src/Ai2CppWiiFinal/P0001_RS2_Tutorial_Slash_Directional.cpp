#include "ai2cpp/scr2cpp.h"

class RS2_Tutorial_Slash_Directional_libs {
public:
    static void StaticInit();
};

class RS2_Tutorial_Slash_Directional : public SCR2CPP_BaseModel {
public:
    RS2_Tutorial_Slash_Directional(SCR* scr);
    ~RS2_Tutorial_Slash_Directional();
    static RS2_Tutorial_Slash_Directional* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Damage_LIB* Cast_Damage_LIB();
};

// NONMATCHING: 0% ctor/dtor need the Slash_Directional_libs base layout (not attempted)
RS2_Tutorial_Slash_Directional::RS2_Tutorial_Slash_Directional(SCR* scr) {}
RS2_Tutorial_Slash_Directional::~RS2_Tutorial_Slash_Directional() {}
// NONMATCHING: 99.9% only the ctor call differs (ctor body is a stub)
RS2_Tutorial_Slash_Directional* RS2_Tutorial_Slash_Directional::Create(SCR* scr) {
    return new RS2_Tutorial_Slash_Directional(scr);
}
void RS2_Tutorial_Slash_Directional::StaticInit() {
    RS2_Tutorial_Slash_Directional_libs::StaticInit();
}
void RS2_Tutorial_Slash_Directional::Init(SCR* scr) {}
Quest_LIB* RS2_Tutorial_Slash_Directional::Cast_Quest_LIB() {}
Ingredient_LIB* RS2_Tutorial_Slash_Directional::Cast_Ingredient_LIB() {}
Message_LIB* RS2_Tutorial_Slash_Directional::Cast_Message_LIB() {}
// NONMATCHING: 0% needs a virtual-base cast to CheckPoint_LIB
CheckPoint_LIB* RS2_Tutorial_Slash_Directional::Cast_CheckPoint_LIB() {}
Damage_LIB* RS2_Tutorial_Slash_Directional::Cast_Damage_LIB() {}
