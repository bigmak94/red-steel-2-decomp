#include "ai2cpp/scr2cpp.h"

class RS2_Mover_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;        // 0x8
    void* m_initVars;    // 0xC
    void* m_staticVars;  // 0x10
    char m_pad14[0x8];   // 0x14
    void* m_public;      // 0x1C
    void* m_base;        // 0x20
    void* m_callbacks;   // 0x24
    void* m_msgImpl;     // 0x28
    void* m_checkpoints; // 0x2C
    void* m_initCallback;// 0x30

    RS2_Mover_libs(SCR* scr);
    ~RS2_Mover_libs();
    static void StaticInit();
    void Init(SCR* scr);
    void* Mover_Public_Init(SCR* scr);
    void* Mover_Base_Init(SCR* scr);
    void* Mover_Callbacks_Init(SCR* scr);
    void* Mover_MessageImplementation_Init(SCR* scr);
    void* Mover_Checkpoints_Init(SCR* scr);
    void* Mover_InitCallback_Init(SCR* scr);
};

void RS2_Mover_libs::Init(SCR* scr) {
    m_public = Mover_Public_Init(scr);
    m_base = Mover_Base_Init(scr);
    m_callbacks = Mover_Callbacks_Init(scr);
    m_msgImpl = Mover_MessageImplementation_Init(scr);
    m_checkpoints = Mover_Checkpoints_Init(scr);
    m_initCallback = Mover_InitCallback_Init(scr);
}
