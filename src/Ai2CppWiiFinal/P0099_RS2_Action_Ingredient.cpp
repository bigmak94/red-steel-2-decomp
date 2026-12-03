#include "ai2cpp/interfaces.h"

// Layout chain (classgen + vtables), declared locally.
class RS2_Action_Template_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    void* m_Action_functions_Init_14;
    void* m_Action_Public_Init_18;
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
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    virtual ~RS2_Action_Template();
};

class RS2_Action_Ingredient_libs : public RS2_Action_Template {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    void* m_Ingredient_Functions_Init_34;
    RS2_Action_Ingredient_libs(SCR* scr);
    virtual ~RS2_Action_Ingredient_libs();
    virtual void Action_Init();
    virtual void Action_NotifyNewAction(long);
    virtual void Action_NotifyNewIdle(long);
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual void Action_Reinit();
    virtual long Action_GetNextState();
};

class RS2_Action_Ingredient : public RS2_Action_Ingredient_libs {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    RS2_Action_Ingredient(SCR* scr);
    virtual ~RS2_Action_Ingredient();
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
};

// Cast_Quest_LIB__21RS2_Action_IngredientFv
Quest_LIB* RS2_Action_Ingredient::Cast_Quest_LIB() {}

// Cast_Ingredient_LIB__21RS2_Action_IngredientFv
Ingredient_LIB* RS2_Action_Ingredient::Cast_Ingredient_LIB() {}

// Cast_Message_LIB__21RS2_Action_IngredientFv
Message_LIB* RS2_Action_Ingredient::Cast_Message_LIB() {}

// Cast_CheckPoint_LIB__21RS2_Action_IngredientFv
CheckPoint_LIB* RS2_Action_Ingredient::Cast_CheckPoint_LIB() {}

// Cast_Damage_LIB__21RS2_Action_IngredientFv
Damage_LIB* RS2_Action_Ingredient::Cast_Damage_LIB() {}
