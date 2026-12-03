#include "ai2cpp/interfaces.h"

class RS2_ComboNode_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    long m_ComboNode_Functions_Init_14;   // 0x14
    long m_ComboNode_Public_Init_18;   // 0x18
    RS2_ComboNode_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_ComboNode_libs();
    long ComboNode_Functions_Init(SCR*);
    static void ComboNode_Functions_StaticInit();
    long ComboNode_Public_Init(SCR*);
    static void ComboNode_Public_StaticInit();
};

class RS2_ComboNode : public RS2_ComboNode_libs {
public:
    void* m_vars;   // 0x1C
    void* m_initVars;   // 0x20
    void* m_staticVars;   // 0x24
    RS2_ComboNode(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
#pragma push
#pragma warning off (10184)
    virtual Damage_LIB* Cast_Damage_LIB() {}
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() {}
    virtual Message_LIB* Cast_Message_LIB() {}
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Quest_LIB* Cast_Quest_LIB() {}
#pragma pop
    virtual ~RS2_ComboNode();
    static RS2_ComboNode* Create(SCR*);
    static long TRACK_ComboNode_RenderLinks(void*, unsigned long);
    long _ComboNode_RenderLinks();
};

// __ct__13RS2_ComboNodeFP3SCR
RS2_ComboNode::RS2_ComboNode(SCR* scr) : RS2_ComboNode_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__13RS2_ComboNodeFv
RS2_ComboNode::~RS2_ComboNode() {}

// Create__13RS2_ComboNodeFP3SCR
RS2_ComboNode* RS2_ComboNode::Create(SCR* scr) { return new RS2_ComboNode(scr); }

// StaticInit__13RS2_ComboNodeFv
void RS2_ComboNode::StaticInit() { RS2_ComboNode_libs::StaticInit(); }

// Init__13RS2_ComboNodeFP3SCR
void RS2_ComboNode::Init(SCR* scr) {}

// _ComboNode_RenderLinks__13RS2_ComboNodeFv
long RS2_ComboNode::_ComboNode_RenderLinks() { return 2; }

// TRACK_ComboNode_RenderLinks__13RS2_ComboNodeFPvUl
long RS2_ComboNode::TRACK_ComboNode_RenderLinks(void*, unsigned long) { return 2; }
