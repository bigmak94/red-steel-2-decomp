#include "ai2cpp/scr2cpp.h"

// RS2_Action_Template_libs layout is not decoded yet (0x8..0x27 holds its data).
class RS2_Action_Template_libs : public SCR2CPP_BaseModel {
public:
    char m_pad8[0x20];   // 0x8
    virtual ~RS2_Action_Template_libs();
    virtual void Action_Init();
    virtual void Action_NotifyNewAction(long);
    virtual void Action_NotifyNewIdle(long);
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual void Action_Reinit();
    virtual long Action_GetNextState();
    virtual long Action_GetInterruptingAction(long);
};

class RS2_Action_Template : public RS2_Action_Template_libs {
public:
    virtual ~RS2_Action_Template();
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
};

Quest_LIB* RS2_Action_Template::Cast_Quest_LIB() {}
Ingredient_LIB* RS2_Action_Template::Cast_Ingredient_LIB() {}
Message_LIB* RS2_Action_Template::Cast_Message_LIB() {}
CheckPoint_LIB* RS2_Action_Template::Cast_CheckPoint_LIB() {}
Damage_LIB* RS2_Action_Template::Cast_Damage_LIB() {}
