#include "ai2cpp/interfaces.h"

void* SCR_go_GetUniverseInit();

// Declarations of the _libs base (defined in another packet's file).
class RS2_AIGrid_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_AIGrid_Functions_Init_14;   // 0x14
    RS2_AIGrid_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_AIGrid_libs();
    void AIGrid_Clean();
    long AIGrid_FirstInit(ViD_tt_Stock_&);
    long AIGrid_Functions_Init(SCR*);
    static void AIGrid_Functions_StaticInit();
    void AIGrid_UpdateBlend();
    void AIGrid_Update();
    void Grid_ResetCache();
    static long TRIGGER_AIGrid_FirstInit(void*, ViD_tt_Stock_&);
};

class RS2_AIGrid : public RS2_AIGrid_libs {
public:
    void* m_vars;   // 0x18
    void* m_initVars;   // 0x1C
    void* m_staticVars;   // 0x20
    RS2_AIGrid(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_AIGrid();
    static RS2_AIGrid* Create(SCR*);
    static long TRACK_AIGrid_Init(void*, unsigned long);
    long _AIGrid_Init();
};

// _AIGrid_Init__10RS2_AIGridFv
long RS2_AIGrid::_AIGrid_Init() {
    if (*(long*)((char*)SCR_go_GetUniverseInit() + 0x1417c) != 0) {
        AIGrid_Update();
        *(long*)((char*)m_initVars + 0x124) = 1;
    } else {
        if (*(long*)((char*)m_initVars + 0x124) != 0) {
            AIGrid_Clean();
            *(long*)((char*)m_initVars + 0x124) = 0;
        }
    }
    return 2;
}

// TRACK_AIGrid_Init__10RS2_AIGridFPvUl
long RS2_AIGrid::TRACK_AIGrid_Init(void* self, unsigned long) {
    return ((RS2_AIGrid*)self)->_AIGrid_Init();
}

// __ct__10RS2_AIGridFP3SCR
RS2_AIGrid::RS2_AIGrid(SCR* scr) : RS2_AIGrid_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__10RS2_AIGridFv
RS2_AIGrid::~RS2_AIGrid() {}

// Create__10RS2_AIGridFP3SCR
RS2_AIGrid* RS2_AIGrid::Create(SCR* scr) {
    return new RS2_AIGrid(scr);
}

// StaticInit__10RS2_AIGridFv
void RS2_AIGrid::StaticInit() {
    RS2_AIGrid_libs::StaticInit();
}

// Init__10RS2_AIGridFP3SCR
void RS2_AIGrid::Init(SCR* scr) {}

// Cast_*__10RS2_AIGridFv
#pragma push
#pragma warning off (10184)
Damage_LIB* RS2_AIGrid::Cast_Damage_LIB() {}
CheckPoint_LIB* RS2_AIGrid::Cast_CheckPoint_LIB() {}
Message_LIB* RS2_AIGrid::Cast_Message_LIB() {}
Ingredient_LIB* RS2_AIGrid::Cast_Ingredient_LIB() {}
Quest_LIB* RS2_AIGrid::Cast_Quest_LIB() {}
#pragma pop
