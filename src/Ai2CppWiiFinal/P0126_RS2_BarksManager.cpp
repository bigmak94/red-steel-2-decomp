#include "ai2cpp/interfaces.h"

class RS2_BarksManager_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_BarksManager_Functions_Init_14;   // 0x14
    RS2_BarksManager_libs(SCR* scr);
    virtual ~RS2_BarksManager_libs();
    static void StaticInit();
    void Init(SCR* scr);
};

class RS2_BarksManager : public RS2_BarksManager_libs {
public:
    void* m_vars;   // 0x18
    void* m_initVars;   // 0x1C
    void* m_staticVars;   // 0x20
    RS2_BarksManager(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB() {}
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() {}
    virtual Message_LIB* Cast_Message_LIB() {}
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Quest_LIB* Cast_Quest_LIB() {}
    virtual ~RS2_BarksManager();
    static RS2_BarksManager* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    long _BarksManager_Track_Init();
    static long TRACK_BarksManager_Track_Init(void* self, unsigned long);
};

void SCR_TrackCurStop_C();

// NONMATCHING: 97.0% constant hoisting (0, -1, 0.0f) and loop-register assignment differ
long RS2_BarksManager::_BarksManager_Track_Init() {
    long i;
    long s;
    long off;
    long r6;
    for (i = 0; i < 3; i++) {
        for (s = 0, off = 0; s < 9; s++, off += 0x128) {
            *(long*)((char*)m_vars + off + 0x8) = 0;
            r6 = 0;
            for (long r = 0; r < 5; r++, r6 += 0x30) {
                for (long c = 0, r7 = 0; c < 3; c++, r7 += 0x10) {
                    long b = off + r6 + r7;
                    *(long*)((char*)m_vars + b + 0x10) = 0;
                    *(long*)((char*)m_vars + b + 0x18) = 0;
                    *(long*)((char*)m_vars + b + 0x1c) = 0;
                }
            }
            for (i = 0, r6 = 0; i < 3; i++, r6 += 4) {
                *(float*)((char*)m_vars + off + r6 + 0x124) = 0.0f;
                *(long*)((char*)m_vars + off + r6 + 0x118) = -1;
            }
        }
    }
    *(long*)((char*)m_vars + 0xc) = 5;
    *(long*)((char*)m_vars + 0x14) = 0x64;
    *(long*)((char*)m_vars + 0x24) = 0x65;
    *(long*)((char*)m_vars + 0x34) = 0x66;
    *(long*)((char*)m_vars + 0x44) = 0x67;
    *(long*)((char*)m_vars + 0x54) = 0x68;
    *(long*)((char*)m_vars + 0x64) = 0x69;
    *(long*)((char*)m_vars + 0x74) = 0x6a;
    *(long*)((char*)m_vars + 0x84) = 0x6b;
    *(long*)((char*)m_vars + 0x94) = 0x6c;
    *(long*)((char*)m_vars + 0xa4) = 0x6d;
    *(long*)((char*)m_vars + 0xb4) = 0x6e;
    *(long*)((char*)m_vars + 0xc4) = 0x6f;
    *(long*)((char*)m_vars + 0xd4) = 0x70;
    *(long*)((char*)m_vars + 0xe4) = 0x71;
    *(long*)((char*)m_vars + 0xf4) = 0x72;
    SCR_TrackCurStop_C();
    return 2;
}

long RS2_BarksManager::TRACK_BarksManager_Track_Init(void* self, unsigned long) {
    return ((RS2_BarksManager*)self)->_BarksManager_Track_Init();
}

RS2_BarksManager::RS2_BarksManager(SCR* scr) : RS2_BarksManager_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_BarksManager::~RS2_BarksManager() {}

RS2_BarksManager* RS2_BarksManager::Create(SCR* scr) { return new RS2_BarksManager(scr); }

void RS2_BarksManager::StaticInit() { RS2_BarksManager_libs::StaticInit(); }

void RS2_BarksManager::Init(SCR* scr) {}

