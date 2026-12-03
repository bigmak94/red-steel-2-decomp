#include "ai2cpp/interfaces.h"

class RS2_Action_Template_libs : public SCR2CPP_BaseModel {
public:
    char m_pad8[0x20];   // 0x8
    RS2_Action_Template_libs(SCR* scr);
    virtual ~RS2_Action_Template_libs();
};
class RS2_Action_Template : public RS2_Action_Template_libs {
public:
    RS2_Action_Template(SCR* scr);
    virtual ~RS2_Action_Template();
};

class RS2_Action_DrawGun_libs : public RS2_Action_Template {
public:
    char m_pad28[0x10];  // 0x28
    RS2_Action_DrawGun_libs(SCR* scr);
    virtual ~RS2_Action_DrawGun_libs();
    static void StaticInit();
};

class RS2_Action_DrawGun : public RS2_Action_DrawGun_libs {
public:
    void* m_vars;          // 0x38
    void* m_initVars;      // 0x3C
    void* m_staticVars;    // 0x40
    RS2_Action_DrawGun(SCR* scr);
    virtual ~RS2_Action_DrawGun();
    static RS2_Action_DrawGun* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB() {}
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() {}
    virtual Message_LIB* Cast_Message_LIB() {}
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Quest_LIB* Cast_Quest_LIB() {}
};

// __ct__18RS2_Action_DrawGunFP3SCR
RS2_Action_DrawGun::RS2_Action_DrawGun(SCR* scr) : RS2_Action_DrawGun_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__18RS2_Action_DrawGunFv
RS2_Action_DrawGun::~RS2_Action_DrawGun() {
}

// Create__18RS2_Action_DrawGunFP3SCR
RS2_Action_DrawGun* RS2_Action_DrawGun::Create(SCR* scr) {
    return new RS2_Action_DrawGun(scr);
}

// StaticInit__18RS2_Action_DrawGunFv
void RS2_Action_DrawGun::StaticInit() {
    RS2_Action_DrawGun_libs::StaticInit();
}

// Init__18RS2_Action_DrawGunFP3SCR
void RS2_Action_DrawGun::Init(SCR* scr) {
}
