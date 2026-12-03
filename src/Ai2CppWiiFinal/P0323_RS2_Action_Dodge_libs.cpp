#include "ai2cpp/interfaces.h"

// Layout chain (classgen): RS2_Action_Template_libs -> RS2_Action_Template -> RS2_Action_Dodge_libs.
class RS2_Action_Template_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    void* m_Action_functions_Init_14;
    void* m_Action_Public_Init_18;
    RS2_Action_Template_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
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
    RS2_Action_Template(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Action_Template();
};

class RS2_Action_Dodge_libs : public RS2_Action_Template {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    long m_Dodge_Functions_Init_34;
    RS2_Action_Dodge_libs(SCR* scr);
    virtual ~RS2_Action_Dodge_libs();
    virtual void Action_Init();
    virtual void Action_NotifyNewAction(long);
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual void Action_Reinit();
    virtual long Action_GetNextState();
    long Dodge_Functions_Init(SCR* scr);
    static void Dodge_Functions_StaticInit();
    static void StaticInit();
    void Init(SCR* scr);
};

// External helpers (declared only).
extern unsigned long lbl_1_bss_B98;
void* SCR_go_GetNativeObject(SCR* scr);
char* SCR_go_GetUniverseInit();
void* OBJ_GetModifier(SCR* scr, object a, object b, unsigned long key);

class RS2_InputManager_libs {
public:
    vector InputManager_GetPadNormAndAngle();
};

class RS2_Pawn_Player_libs {
public:
    void PawnPlr_SetDodgeDir(vector v);
    void PawnPlr_SetDodgeDamage(long);
    void PawnPlr_WMPMixOFF();
    long PawnPlr_GetDodgeDir();
    void PawnPlr_EnterDodge();
    void PawnPlr_ExitDodge();
    long PawnPlr_IsHiddenMoveActivated(long);
    long PawnPlr_CheckDodgeDir(vector v);
    long PawnPlr_IsFallingFromAirDash();
};

class RS2_PlayerController_libs {
public:
    void PC_LockStick(long);
    void PC_SetInvincibility(long);
    object PC_GetLockedTarget();
    long PC_IsEnemyCurrentlyFKAble();
};

class RS2_Pawn_libs {
public:
    float Pawn_GetCurAnimCursor();
    long Pawn_IsAnimFinished();
};

class RS2_SfxManager_libs {
public:
    void SfxManager_SlowMotion_SetType(long);
};

class RS2_Enemy_libs {
public:
    long Enemy_IsLifted();
    void Enemy_NotifyEntryMoveStart();
    void Enemy_NotifyEntryMoveEnd();
};

// Dummy with the RS2_Enemy_libs vtable prefix: slot Enemy_NotifyDodge(long) is at vptr+0x65c (index 405).
class RS2_Enemy_vslots : public virtual SCR2CPP_Root {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual void f25();
    virtual void f26();
    virtual void f27();
    virtual void f28();
    virtual void f29();
    virtual void f30();
    virtual void f31();
    virtual void f32();
    virtual void f33();
    virtual void f34();
    virtual void f35();
    virtual void f36();
    virtual void f37();
    virtual void f38();
    virtual void f39();
    virtual void f40();
    virtual void f41();
    virtual void f42();
    virtual void f43();
    virtual void f44();
    virtual void f45();
    virtual void f46();
    virtual void f47();
    virtual void f48();
    virtual void f49();
    virtual void f50();
    virtual void f51();
    virtual void f52();
    virtual void f53();
    virtual void f54();
    virtual void f55();
    virtual void f56();
    virtual void f57();
    virtual void f58();
    virtual void f59();
    virtual void f60();
    virtual void f61();
    virtual void f62();
    virtual void f63();
    virtual void f64();
    virtual void f65();
    virtual void f66();
    virtual void f67();
    virtual void f68();
    virtual void f69();
    virtual void f70();
    virtual void f71();
    virtual void f72();
    virtual void f73();
    virtual void f74();
    virtual void f75();
    virtual void f76();
    virtual void f77();
    virtual void f78();
    virtual void f79();
    virtual void f80();
    virtual void f81();
    virtual void f82();
    virtual void f83();
    virtual void f84();
    virtual void f85();
    virtual void f86();
    virtual void f87();
    virtual void f88();
    virtual void f89();
    virtual void f90();
    virtual void f91();
    virtual void f92();
    virtual void f93();
    virtual void f94();
    virtual void f95();
    virtual void f96();
    virtual void f97();
    virtual void f98();
    virtual void f99();
    virtual void f100();
    virtual void f101();
    virtual void f102();
    virtual void f103();
    virtual void f104();
    virtual void f105();
    virtual void f106();
    virtual void f107();
    virtual void f108();
    virtual void f109();
    virtual void f110();
    virtual void f111();
    virtual void f112();
    virtual void f113();
    virtual void f114();
    virtual void f115();
    virtual void f116();
    virtual void f117();
    virtual void f118();
    virtual void f119();
    virtual void f120();
    virtual void f121();
    virtual void f122();
    virtual void f123();
    virtual void f124();
    virtual void f125();
    virtual void f126();
    virtual void f127();
    virtual void f128();
    virtual void f129();
    virtual void f130();
    virtual void f131();
    virtual void f132();
    virtual void f133();
    virtual void f134();
    virtual void f135();
    virtual void f136();
    virtual void f137();
    virtual void f138();
    virtual void f139();
    virtual void f140();
    virtual void f141();
    virtual void f142();
    virtual void f143();
    virtual void f144();
    virtual void f145();
    virtual void f146();
    virtual void f147();
    virtual void f148();
    virtual void f149();
    virtual void f150();
    virtual void f151();
    virtual void f152();
    virtual void f153();
    virtual void f154();
    virtual void f155();
    virtual void f156();
    virtual void f157();
    virtual void f158();
    virtual void f159();
    virtual void f160();
    virtual void f161();
    virtual void f162();
    virtual void f163();
    virtual void f164();
    virtual void f165();
    virtual void f166();
    virtual void f167();
    virtual void f168();
    virtual void f169();
    virtual void f170();
    virtual void f171();
    virtual void f172();
    virtual void f173();
    virtual void f174();
    virtual void f175();
    virtual void f176();
    virtual void f177();
    virtual void f178();
    virtual void f179();
    virtual void f180();
    virtual void f181();
    virtual void f182();
    virtual void f183();
    virtual void f184();
    virtual void f185();
    virtual void f186();
    virtual void f187();
    virtual void f188();
    virtual void f189();
    virtual void f190();
    virtual void f191();
    virtual void f192();
    virtual void f193();
    virtual void f194();
    virtual void f195();
    virtual void f196();
    virtual void f197();
    virtual void f198();
    virtual void f199();
    virtual void f200();
    virtual void f201();
    virtual void f202();
    virtual void f203();
    virtual void f204();
    virtual void f205();
    virtual void f206();
    virtual void f207();
    virtual void f208();
    virtual void f209();
    virtual void f210();
    virtual void f211();
    virtual void f212();
    virtual void f213();
    virtual void f214();
    virtual void f215();
    virtual void f216();
    virtual void f217();
    virtual void f218();
    virtual void f219();
    virtual void f220();
    virtual void f221();
    virtual void f222();
    virtual void f223();
    virtual void f224();
    virtual void f225();
    virtual void f226();
    virtual void f227();
    virtual void f228();
    virtual void f229();
    virtual void f230();
    virtual void f231();
    virtual void f232();
    virtual void f233();
    virtual void f234();
    virtual void f235();
    virtual void f236();
    virtual void f237();
    virtual void f238();
    virtual void f239();
    virtual void f240();
    virtual void f241();
    virtual void f242();
    virtual void f243();
    virtual void f244();
    virtual void f245();
    virtual void f246();
    virtual void f247();
    virtual void f248();
    virtual void f249();
    virtual void f250();
    virtual void f251();
    virtual void f252();
    virtual void f253();
    virtual void f254();
    virtual void f255();
    virtual void f256();
    virtual void f257();
    virtual void f258();
    virtual void f259();
    virtual void f260();
    virtual void f261();
    virtual void f262();
    virtual void f263();
    virtual void f264();
    virtual void f265();
    virtual void f266();
    virtual void f267();
    virtual void f268();
    virtual void f269();
    virtual void f270();
    virtual void f271();
    virtual void f272();
    virtual void f273();
    virtual void f274();
    virtual void f275();
    virtual void f276();
    virtual void f277();
    virtual void f278();
    virtual void f279();
    virtual void f280();
    virtual void f281();
    virtual void f282();
    virtual void f283();
    virtual void f284();
    virtual void f285();
    virtual void f286();
    virtual void f287();
    virtual void f288();
    virtual void f289();
    virtual void f290();
    virtual void f291();
    virtual void f292();
    virtual void f293();
    virtual void f294();
    virtual void f295();
    virtual void f296();
    virtual void f297();
    virtual void f298();
    virtual void f299();
    virtual void f300();
    virtual void f301();
    virtual void f302();
    virtual void f303();
    virtual void f304();
    virtual void f305();
    virtual void f306();
    virtual void f307();
    virtual void f308();
    virtual void f309();
    virtual void f310();
    virtual void f311();
    virtual void f312();
    virtual void f313();
    virtual void f314();
    virtual void f315();
    virtual void f316();
    virtual void f317();
    virtual void f318();
    virtual void f319();
    virtual void f320();
    virtual void f321();
    virtual void f322();
    virtual void f323();
    virtual void f324();
    virtual void f325();
    virtual void f326();
    virtual void f327();
    virtual void f328();
    virtual void f329();
    virtual void f330();
    virtual void f331();
    virtual void f332();
    virtual void f333();
    virtual void f334();
    virtual void f335();
    virtual void f336();
    virtual void f337();
    virtual void f338();
    virtual void f339();
    virtual void f340();
    virtual void f341();
    virtual void f342();
    virtual void f343();
    virtual void f344();
    virtual void f345();
    virtual void f346();
    virtual void f347();
    virtual void f348();
    virtual void f349();
    virtual void f350();
    virtual void f351();
    virtual void f352();
    virtual void f353();
    virtual void f354();
    virtual void f355();
    virtual void f356();
    virtual void f357();
    virtual void f358();
    virtual void f359();
    virtual void f360();
    virtual void f361();
    virtual void f362();
    virtual void f363();
    virtual void f364();
    virtual void f365();
    virtual void f366();
    virtual void f367();
    virtual void f368();
    virtual void f369();
    virtual void f370();
    virtual void f371();
    virtual void f372();
    virtual void f373();
    virtual void f374();
    virtual void f375();
    virtual void f376();
    virtual void f377();
    virtual void f378();
    virtual void f379();
    virtual void f380();
    virtual void f381();
    virtual void f382();
    virtual void f383();
    virtual void f384();
    virtual void f385();
    virtual void f386();
    virtual void f387();
    virtual void f388();
    virtual void f389();
    virtual void f390();
    virtual void f391();
    virtual void f392();
    virtual void f393();
    virtual void f394();
    virtual void f395();
    virtual void f396();
    virtual void f397();
    virtual void f398();
    virtual void f399();
    virtual void f400();
    virtual void f401();
    virtual void f402();
    virtual void f403();
    virtual void f404();
    virtual void Enemy_NotifyDodge(long);
};


// Accessors into the vars block (m_vars = pointer at 0x28 of the model).
#define VARL(off) (*(long*)((char*)m_vars + (off)))
#define VARF(off) (*(float*)((char*)m_vars + (off)))
#define NATIVE(h) SCR_go_GetNativeObject((SCR*)(h))
#define PCO(h) ((RS2_PlayerController_libs*)NATIVE(h))
#define PAWN(h) ((RS2_Pawn_Player_libs*)NATIVE(h))
#define UNIV(off) (*(void**)(SCR_go_GetUniverseInit() + (off)))

// Action_Init__21RS2_Action_Dodge_libsFv
void RS2_Action_Dodge_libs::Action_Init() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Init();
    VARL(0x1c) = 0x1f;
    VARL(0x20) = 1;
    VARL(0x40) = 0x1e;
    VARL(0x28) = 2;
    VARL(0x64) = 0x29;
    VARL(0x34) = 0x1c;
    VARL(0x74) = 0x2d;
    VARL(0x70) = 0x2c;
    VARL(0x84) = 0xf;
    VARL(0x4c) = 0x1d;
    VARL(0x54) = 0x1d;
    VARL(0x78) = 0x35;
    VARL(0x88) = 0x30;
}

// Action_OnEnter__21RS2_Action_Dodge_libsFv
void RS2_Action_Dodge_libs::Action_OnEnter() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_OnEnter();
    vector pad = ((RS2_InputManager_libs*)NATIVE(UNIV(0x13e78)))->InputManager_GetPadNormAndAngle();
    PAWN(VARL(0xe4))->PawnPlr_SetDodgeDir(pad);
    PCO(VARL(0xe8))->PC_LockStick(1);
    PAWN(VARL(0xe4))->PawnPlr_SetDodgeDamage(1);
    PAWN(VARL(0xe4))->PawnPlr_WMPMixOFF();
    object tgt = PCO(VARL(0xe8))->PC_GetLockedTarget();
    void* mod = 0;
    if (tgt.m_handle != 0) {
        mod = OBJ_GetModifier(m_scr, *(object*)&m_obj, tgt, lbl_1_bss_B98);
    }
    long dir = PAWN(VARL(0xe4))->PawnPlr_GetDodgeDir();
    PAWN(VARL(0xe4))->PawnPlr_EnterDodge();
    if (mod != 0) {
        ((RS2_Enemy_vslots*)NATIVE(mod))->Enemy_NotifyDodge(dir);
        if (PCO(VARL(0xe8))->PC_IsEnemyCurrentlyFKAble()) {
            ((RS2_SfxManager_libs*)NATIVE(UNIV(0x13e90)))->SfxManager_SlowMotion_SetType(12);
            ((RS2_Enemy_libs*)NATIVE(mod))->Enemy_NotifyEntryMoveStart();
        }
    }
}

// Action_bUpdate__21RS2_Action_Dodge_libsFv
long RS2_Action_Dodge_libs::Action_bUpdate() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_bUpdate();
    if (((RS2_Pawn_libs*)NATIVE(VARL(0xe4)))->Pawn_GetCurAnimCursor() > 0.375f) {
        PCO(VARL(0xe8))->PC_LockStick(0);
        PAWN(VARL(0xe4))->PawnPlr_SetDodgeDamage(0);
    }
    if (VARL(0x10) != -1) {
        if (VARF(0x18) > VARF(0x0)) {
            goto RET0;
        }
    }
    if (!((RS2_Pawn_libs*)NATIVE(VARL(0xe4)))->Pawn_IsAnimFinished()) {
        goto RET1;
    }
RET0:
    return 0;
RET1:
    return 1;
}

// NONMATCHING: 97.3% register allocation of the mod/flag locals and branch form of the cror float compare
// Action_NotifyNewAction__21RS2_Action_Dodge_libsFl
void RS2_Action_Dodge_libs::Action_NotifyNewAction(long a) {
    SCR2CPP_Context ctx(m_scr);
    if (a != -1) {
        if (((long*)((char*)m_vars + 0x1c))[a] != -1) {
            if (!(VARF(0x18) >= VARF(0x4))) {
                if (a == 0x1a) {
                    if (!PAWN(VARL(0xe4))->PawnPlr_IsHiddenMoveActivated(0)) {
                        return;
                    }
                    object tgt = PCO(VARL(0xe8))->PC_GetLockedTarget();
                    void* mod = 0;
                    if (tgt.m_handle != 0) {
                        mod = OBJ_GetModifier(m_scr, *(object*)&m_obj, tgt, lbl_1_bss_B98);
                    }
                    vector pad = ((RS2_InputManager_libs*)NATIVE(UNIV(0x13e78)))->InputManager_GetPadNormAndAngle();
                    long r28 = 1;
                    long r29 = 1;
                    if (PAWN(VARL(0xe4))->PawnPlr_CheckDodgeDir(pad) == 2) {
                        if (PAWN(VARL(0xe4))->PawnPlr_GetDodgeDir() != 0) {
                            r28 = 0;
                        }
                    }
                    if (r28 == 0) {
                        if (PAWN(VARL(0xe4))->PawnPlr_GetDodgeDir() != 1) {
                            r29 = 0;
                        }
                    }
                    if (r29 != 0) {
                        return;
                    }
                    if (VARF(0x18) > 0.4f) {
                        return;
                    }
                    if (mod != 0) {
                        if (((RS2_Enemy_libs*)NATIVE(mod))->Enemy_IsLifted()) {
                            return;
                        }
                        if (PAWN(VARL(0xe4))->PawnPlr_IsFallingFromAirDash()) {
                            return;
                        }
                    }
                }
                VARL(0x10) = a;
            }
        }
    }
}

// Action_Reinit__21RS2_Action_Dodge_libsFv
void RS2_Action_Dodge_libs::Action_Reinit() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Action_Template_libs::Action_Reinit();
    PCO(VARL(0xe8))->PC_SetInvincibility(0);
    PAWN(VARL(0xe4))->PawnPlr_SetDodgeDamage(0);
    PAWN(VARL(0xe4))->PawnPlr_ExitDodge();
}

// Action_GetNextState__21RS2_Action_Dodge_libsFv
long RS2_Action_Dodge_libs::Action_GetNextState() {
    SCR2CPP_Context ctx(m_scr);
    long old;
    long nxt;
    Action_Reinit();
    ((RS2_SfxManager_libs*)NATIVE(UNIV(0x13e90)))->SfxManager_SlowMotion_SetType(0);
    if (VARL(0x10) != 0x1a) {
        object tgt = PCO(VARL(0xe8))->PC_GetLockedTarget();
        if (tgt.m_handle != 0) {
            void* mod = OBJ_GetModifier(m_scr, *(object*)&m_obj, tgt, lbl_1_bss_B98);
            if (mod != 0) {
                ((RS2_Enemy_libs*)NATIVE(mod))->Enemy_NotifyEntryMoveEnd();
            }
        }
    }
    if (VARL(0x10) != -1) {
        old = VARL(0x10);
        VARL(0x10) = -1;
        nxt = *(long*)((char*)m_vars + 0x1c + old * 4);
        return nxt;
    }
    return 0;
}

// __ct__21RS2_Action_Dodge_libsFP3SCR
RS2_Action_Dodge_libs::RS2_Action_Dodge_libs(SCR* scr) : RS2_Action_Template(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_Dodge_Functions_Init_34 = Dodge_Functions_Init(scr);
}

// __dt__21RS2_Action_Dodge_libsFv
RS2_Action_Dodge_libs::~RS2_Action_Dodge_libs() {}

// StaticInit__21RS2_Action_Dodge_libsFv
void RS2_Action_Dodge_libs::StaticInit() { Dodge_Functions_StaticInit(); }

// Init__21RS2_Action_Dodge_libsFP3SCR
void RS2_Action_Dodge_libs::Init(SCR* scr) {
    m_Dodge_Functions_Init_34 = Dodge_Functions_Init(scr);
}

// Dodge_Functions_StaticInit__21RS2_Action_Dodge_libsFv
void RS2_Action_Dodge_libs::Dodge_Functions_StaticInit() {
    lbl_1_bss_B98 = 0x100004cd;
}

// Dodge_Functions_Init__21RS2_Action_Dodge_libsFP3SCR
long RS2_Action_Dodge_libs::Dodge_Functions_Init(SCR* scr) {
    return 0;
}

