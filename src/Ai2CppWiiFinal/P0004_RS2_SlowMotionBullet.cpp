#include "ai2cpp/scr2cpp.h"

// NONMATCHING: 0% compiler-generated thunk @88@12@__dt__20RS2_SlowMotionBulletFv (not emitted as C++)
// NONMATCHING: 25% Cast_Damage_LIB returns the Damage_LIB subobject pointer (not modelled)
class RS2_SlowMotionBullet_libs : public SCR2CPP_BaseModel {
public:
    static void StaticInit();
};

class RS2_SlowMotionBullet : public RS2_SlowMotionBullet_libs {
public:
    char m_pad[0x58];
    RS2_SlowMotionBullet(SCR* scr);
    ~RS2_SlowMotionBullet();
    static RS2_SlowMotionBullet* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    long _tck_Loop();
    static long TRACK_tck_Loop(void* self, unsigned long);
    virtual Quest_LIB* Cast_Quest_LIB() {}
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Message_LIB* Cast_Message_LIB() {}
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() {}
    virtual Damage_LIB* Cast_Damage_LIB() {}
};

long RS2_SlowMotionBullet::TRACK_tck_Loop(void* self, unsigned long) {
    return ((RS2_SlowMotionBullet*)self)->_tck_Loop();
}

// NONMATCHING: 0% placeholder, body not attempted
long RS2_SlowMotionBullet::_tck_Loop() {
    return 0;
}

// NONMATCHING: 0% placeholder, body not attempted
RS2_SlowMotionBullet::RS2_SlowMotionBullet(SCR* scr) {}

// NONMATCHING: 0% placeholder, body not attempted
RS2_SlowMotionBullet::~RS2_SlowMotionBullet() {}

RS2_SlowMotionBullet* RS2_SlowMotionBullet::Create(SCR* scr) {
    return new RS2_SlowMotionBullet(scr);
}

void RS2_SlowMotionBullet::StaticInit() {
    RS2_SlowMotionBullet_libs::StaticInit();
}

void RS2_SlowMotionBullet::Init(SCR* scr) {}
