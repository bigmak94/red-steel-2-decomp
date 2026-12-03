#include "ai2cpp/interfaces.h"
#include "ai2cpp/vector_ops.h"
struct OBJ;
struct SCR;
struct MTH_tt_Curve;
void SCR2CPP_PushContext(SCR_tt_MemoContext_& ctx, SCR* scr);
void SCR2CPP_PopContext(SCR_tt_MemoContext_& ctx);
OBJ* OBJ_MDFGet_C(OBJ* o, long a, long b);
void* SCR_go_GetNativeObject(SCR* scr);
long SCR_ObjMe_C();
OBJ* SCR_MainActorGet_C(long a);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
float MTH_VecNormalize_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
float MTH_VecDotProduct_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
static OBJ* lbl_1_bss_CE0;
class RS2_Enemy_libs {
public:
    float Enemy_GetSlotDestinationTime();
    long Enemy_GetSlotDestinationIndex();
    void Enemy_SetSlotDestinationIndex(long);
    long Enemy_GetReflexAttackType();
    long Enemy_ShouldCounterSlashSpam();
    float Enemy_GetDistTargetLocation();
    long Enemy_IsActionSlash();
    long Enemy_IsUsedFirstTicket();
};
class RS2_EnemyPositioningManager_libs {
public:
    long EPM_GetNearSlot(object o, long a, long b, float f, long c);
    void EPM_ReleaseSlot(long idx);
    void EPM_LockSlot(long idx, object o);
    vector EPM_GetSlotPos(long idx);
};
OBJ* SCR_MainActorGet_C(long a);
float TIME_GetDT_C();
float MTH_VecDistance_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
void* LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);
long SCR_ObjMe_C();
void* SCR_go_GetUniverseInit();

static OBJ* lbl_1_bss_CE8;
struct ObjFromHandle : object { ObjFromHandle(void* h) { m_handle = h; } };
OBJ* OBJ_GetModifier(SCR* scr, object a, object b, unsigned long c);
class RS2_Pawn_Player_libs {
public:
    OBJ* PawnPlr_GetController();
};
class RS2_PlayerController_libs {
public:
    void PC_TriggerLock_Forced(object o);
};
static unsigned long lbl_1_bss_CF0;
class EnemyVT_dummy : public virtual SCR2CPP_Root {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual long f6();   // 0x20
    virtual void f7();
    virtual float f8();   // 0x28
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
    virtual long f320();   // 0x508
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
    virtual float f334();   // Enemy_GetOpeningGaugeValue (0x540)
    virtual void f335();
    virtual void f336();
    virtual void f337();
    virtual float f338();   // Enemy_GetAttackGauge (0x550)
    virtual void f339(float);   // Enemy_SetAttackGauge (0x554)
    virtual void f340();
    virtual long f341();   // 0x55c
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
    virtual void f360();   // 0x5a8
    virtual void f361();
};
class RS2_Pawn_libs {
public:
    long Pawn_GetPawnType();
};
float MTH_FloatCurve_C(MTH_tt_Curve* c, float x);
float MTH_FloatLimit_C(float a, float b, float c);
void CAM_View3Dto2D_C(long a, MTH_tt_Vector3* in, MTH_tt_Vector3* out);
long STR_Display_W_C(unsigned short* s, MTH_tt_Vector3* v, float f);
long STR_InsFloat_C(long a, long b, float c, long d);
class FightSituation_libs {
public:
    float FightSituation_GetAttackGauge_AttackTier();
    float FightSituation_GetAttackGauge_ReadyTier();
};
float TIME_Get_C();

#include "ai2cpp/interfaces.h"
struct MTH_tt_Curve;


class RS2_EnemyManager_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    long m_pub14, m_base18, m_fight1C, m_fightCAC20, m_init24, m_headers28, m_triggers2C, m_attackGauge30;   // Init results (0x14-0x30)
    // own part ends at 0x34 (virtual Root starts there in a standalone object)
    RS2_EnemyManager_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_EnemyManager_libs();
    // non-virtual members (from the original symbols; return types inferred, check them)
    void EnemyManager_ActivateCliff(long);
    void EnemyManager_AddEnemyActive(object);
    void EnemyManager_AddEnemy(object);
    void EnemyManager_AddFightSituationWall(long, object);
    void EnemyManager_AddSpawnerEnemy(object);
    long EnemyManager_AllowEnemyAndLaunchReflexAttack(object);
    long EnemyManager_AllowEnemyToRun(object);
    long EnemyManager_AllowEnemyToSlash(object);
    void EnemyManager_AttackBack(object, float);
    long EnemyManager_AttackGauge_Init(SCR*);
    static void EnemyManager_AttackGauge_StaticInit();
    void EnemyManager_Attacking_Remove(object);
    long EnemyManager_Base_Init(SCR*);
    static void EnemyManager_Base_StaticInit();
    long EnemyManager_CanStartAttackBack(object);
    long EnemyManager_CanStartAttack(object, float);
    void EnemyManager_CancelEnemyAttack(object);
    long EnemyManager_CheckEnemyInFrontOfPlayer();
    long EnemyManager_CheckNbOfTicketMaxByPawnType(object);
    void EnemyManager_CheckNoFighterAttakingBack();
    void EnemyManager_CheckStartAttackTime();
    void EnemyManager_CheckTicketAvailability();
    void EnemyManager_Clean();
    long EnemyManager_ComputeAngleBackLimit(float, float&, float);
    vector EnemyManager_ComputeAttackPosition(float, float);
    void EnemyManager_DebugDisplayAllAttackPosition();
    void EnemyManager_DebugDisplayAttackGauge(object);
    void EnemyManager_DebugDisplayAttackPosition(object, float, long);
    void EnemyManager_DebugDisplayHealth(object);
    void EnemyManager_DeliveryEPMSlotToOneEnemy(object);
    void EnemyManager_Detection_Add(object);
    void EnemyManager_Detection_Remove(object);
    void EnemyManager_Detection_Update();
    void EnemyManager_DisableAll();
    long EnemyManager_DisplayGaugeGet();
    void EnemyManager_DisplayGaugeSet(long);
    long EnemyManager_DisplayHealthGet();
    void EnemyManager_DisplayHealthSet(long);
    long EnemyManager_DroneCanAttack();
    long EnemyManager_DroneIsNotPrioritaryFight();
    long EnemyManager_DroneIsPrioritaryFight();
    long EnemyManager_DroneWantAttack();
    void EnemyManager_EnemyInfo(object, long);
    long EnemyManager_EnemyIsAttacking(object);
    long EnemyManager_EnemyIsDefensing(object);
    long EnemyManager_EnemyIsValidToAttack(object);
    long EnemyManager_EnemyStillOnAttackPosition(object&);
    void EnemyManager_ErrorStringAndFloat(char*, float);
    void EnemyManager_ErrorStringAndVector(char*, vector);
    void EnemyManager_ErrorString(char*);
    vector EnemyManager_FS_Backup_Direction(long, long);
    long EnemyManager_FS_Backup_Index();
    void EnemyManager_FS_Backup_Initialize();
    vector EnemyManager_FS_Backup_Position(long, long);
    void EnemyManager_FS_Backup_Reset();
    long EnemyManager_FS_Backup_Type(long, long);
    void EnemyManager_FS_Backup_Update();
    void EnemyManager_FS_Finish();
    void EnemyManager_FS_NextWave();
    void EnemyManager_FS_Sentinel_ReleasePosition(object);
    object EnemyManager_FS_Sentinel_TakePosition(object, object);
    long EnemyManager_FightCAC_Init(SCR*);
    static void EnemyManager_FightCAC_StaticInit();
    long EnemyManager_FightSituationActivate(object);
    long EnemyManager_FightSituationDeactivate(object);
    long EnemyManager_Fight_Init(SCR*);
    static void EnemyManager_Fight_StaticInit();
    void EnemyManager_FinishStartAttack(object);
    long EnemyManager_FirstInit(ViD_tt_Stock_&);
    void EnemyManager_FullRemoveEnemy(object);
    float EnemyManager_GetAttackGauge_Danger(object);
    float EnemyManager_GetAttackGauge_Distance(object);
    float EnemyManager_GetAttackGauge(object);
    vector EnemyManager_GetAttackPosition(object);
    object EnemyManager_GetCurrentFightSituation();
    long EnemyManager_GetEnemyActiveCountByType(long);
    long EnemyManager_GetEnemyActiveCount();
    object EnemyManager_GetEnemyActive(long);
    long EnemyManager_GetEnemyCountAroundPlayer(float);
    long EnemyManager_GetEnemySubType(long);
    object EnemyManager_GetEnemyToSpawn(long);
    object EnemyManager_GetEnemy(long);
    object EnemyManager_GetFirstEnemyActiveFromType(long);
    float EnemyManager_GetGauge(object, MTH_tt_Curve* const*, float);
    object EnemyManager_GetLastEnemyAlive();
    float EnemyManager_GetLimitedAngle(float);
    float EnemyManager_GetMainPlayerLastActionTime();
    float EnemyManager_GetMainPlayerTempo();
    object EnemyManager_GetMostDangerousEnemy();
    long EnemyManager_GetNbOfTicketsCurrent(long);
    long EnemyManager_GetNbOfTicketsCurrent_bis(object);
    long EnemyManager_GetNbOfTicketsLimit(long);
    long EnemyManager_GetNbOfTicketsLimit_bis(object);
    vector EnemyManager_GetRepulsiveVector(object);
    object EnemyManager_GetTargetToParry();
    float EnemyManager_GetTicketTime();
    long EnemyManager_GiveAttackPositionToOneEnemy(object);
    void EnemyManager_GroundDetection_Test(long);
    long EnemyManager_HasBreakableExploded();
    long EnemyManager_Headers_Init(SCR*);
    static void EnemyManager_Headers_StaticInit();
    void EnemyManager_InformLasEnemy();
    void EnemyManager_InformPlayerLockEnemy(object);
    void EnemyManager_InformPlayerParringAttackBack(object);
    void EnemyManager_InitAttackAngle();
    void EnemyManager_InitFightSituationWallPool();
    void EnemyManager_InitStartAttack();
    long EnemyManager_Init_Init(SCR*);
    static void EnemyManager_Init_StaticInit();
    void EnemyManager_Initialize();
    long EnemyManager_IsAnEnemyBetweenMeAndPlayer(object);
    long EnemyManager_IsAnEnemyInFrontOfMe(object, float, float);
    long EnemyManager_IsAnEnemyInMyBack(object, float, float);
    vector EnemyManager_IsAnEnemyInThatDirection(object, vector, float, float);
    long EnemyManager_IsAttackAngleDirect(object);
    long EnemyManager_IsAttackBackForbiden(object);
    long EnemyManager_IsAttackForbiden(object);
    long EnemyManager_IsAttackLaunchedMustBeCancelled();
    long EnemyManager_IsAttackingBack(object);
    long EnemyManager_IsDroneCurrentFighter();
    long EnemyManager_IsEnemyRecylingAllowed();
    long EnemyManager_IsFightingArenaClosed();
    long EnemyManager_IsFightingBark();
    long EnemyManager_IsFightingInProgress();
    long EnemyManager_IsHealingAuthorized(vector&);
    long EnemyManager_IsNewAttackLaunchingMustBeAvoided();
    long EnemyManager_IsPlayerEarthquaking();
    long EnemyManager_IsPlayerShockwaving();
    long EnemyManager_IsPlayerShooting();
    long EnemyManager_IsTargetToParry(object);
    long EnemyManager_IsTicketFree(long);
    long EnemyManager_IsTicketFree_bis(object);
    long EnemyManager_LastInit(ViD_tt_Stock_&);
    void EnemyManager_LaunchEnemyAttack(object, long);
    void EnemyManager_LaunchEnemyReflexAttack(object);
    vector EnemyManager_MoveNPC(object, long);
    long EnemyManager_NPCCanAttack();
    void EnemyManager_NotifyBreakableExplosion();
    void EnemyManager_NotifyGuardBreakerImpossible(object);
    void EnemyManager_NotifyGuardBreakerLaunched(long);
    long EnemyManager_NotifyGuardBreakerWanted(object);
    void EnemyManager_NotifyPlayerEarthquake();
    void EnemyManager_NotifyPlayerGotBackKatana();
    void EnemyManager_NotifyPlayerLoseKatana();
    void EnemyManager_NotifyPlayerPowerAction(object, long);
    void EnemyManager_NotifyPlayerPowerSlash(object, long, long);
    void EnemyManager_NotifyPlayerShockwave();
    void EnemyManager_NotifyPlayerTempo(float);
    void EnemyManager_NotifyReflexAttackLaunched(long);
    void EnemyManager_NotifyRushLongImpossible(object);
    void EnemyManager_NotifyRushLongLaunched(object);
    long EnemyManager_NotifyRushLongWanted(object);
    void EnemyManager_OS_NotifyAction(object, long);
    void EnemyManager_OrderFighterAttackingToDelayAttack(long);
    object EnemyManager_OrderFighterToAttack(long);
    void EnemyManager_PlayerDetection_Test(long);
    long EnemyManager_PlayerLostKatana();
    void EnemyManager_ProcessNPCDemand();
    void EnemyManager_ProcessPlayerShootStart();
    void EnemyManager_ProcessPlayerStartMeleeAttack();
    long EnemyManager_ProcessPlayerUpdateMeleeAttack();
    long EnemyManager_Public_Init(SCR*);
    static void EnemyManager_Public_StaticInit();
    void EnemyManager_RemoveEnemyActive(object);
    void EnemyManager_RemoveEnemy(object);
    void EnemyManager_RemoveFromAttackPosition(object);
    void EnemyManager_ResetAttackTime();
    void EnemyManager_ResetPlayerSlashSpam();
    void EnemyManager_ResetTargetToParry(object);
    void EnemyManager_SetDroneCanAttack(long);
    void EnemyManager_SetFightingBark(long);
    void EnemyManager_SetFightingInProgress(long);
    void EnemyManager_SetInformationOfEnemy(object, long);
    void EnemyManager_SetLastEnemyAttacking(object);
    void EnemyManager_SetLastEnemyImpacted(object);
    void EnemyManager_SetLastEnemySlashing(object);
    void EnemyManager_SetMostDangerousEnemy(object);
    long EnemyManager_SetTargetToParry(object);
    long EnemyManager_ShouldLetAttackDrone();
    vector EnemyManager_SoftColCompute(object);
    object EnemyManager_SpawnEnemy(long, object, vector, vector);
    long EnemyManager_SpecPickUpSetup(object);
    void EnemyManager_StartFightingBySituation(object);
    long EnemyManager_StartFighting_CB(ViD_tt_Stock_&);
    void EnemyManager_StartFighting(long);
    void EnemyManager_StartToCloseArena();
    void EnemyManager_StopFighting(object);
    object EnemyManager_SuggestEnemyToSlash(object, long);
    object EnemyManager_SuggestSpawnerEnemy(object);
    void EnemyManager_ToMoveDetection_Test(long);
    long EnemyManager_Triggers_Init(SCR*);
    static void EnemyManager_Triggers_StaticInit();
    void EnemyManager_UpdateAttackGauge_Strategy();
    void EnemyManager_UpdateAttackGauge();
    void EnemyManager_UpdateDeliveryEPMSlot();
    void EnemyManager_UpdateDistanceAndVitalSpace();
    void EnemyManager_UpdateEnemyInfo();
    void EnemyManager_UpdateStartAttack();
    void EnemyManager_UpdateStrategy_Default();
    void EnemyManager_UpdateStrategy();
    void EnemyManager_UpdateTicketAvailability();
    void EnemyManager_WantOnlyOneFighterAttakingBack();
    static long TRIGGER_EnemyManager_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_EnemyManager_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_EnemyManager_StartFighting_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_EnemyLaunchedStrongGuardBreakerHorizontal(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_EnemyLaunchedStrongGuardBreakerVertical(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_IsAnEnemyLaunchedCounterSpam(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_IsAnEnemyLaunchingAntiSpamAttack(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_ShouldEnemyCounterSpam(void*, ViD_tt_Stock_&);
    long TTest_EnemyLaunchedStrongGuardBreakerHorizontal(ViD_tt_Stock_&);
    long TTest_EnemyLaunchedStrongGuardBreakerVertical(ViD_tt_Stock_&);
    long TTest_IsAnEnemyLaunchedCounterSpam(ViD_tt_Stock_&);
    long TTest_IsAnEnemyLaunchingAntiSpamAttack(ViD_tt_Stock_&);
    long TTest_ShouldEnemyCounterSpam(ViD_tt_Stock_&);
};


void RS2_EnemyManager_libs::EnemyManager_InformPlayerLockEnemy(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (o.m_handle) {
        if ((void*)o.m_handle == *(void**)((char*)m_initVars + 0x968)) {
            object tmp = o;
            EnemyManager_InformPlayerParringAttackBack(tmp);
        }
    }
}

inline vector EPM_PosOf(OBJ* o) { vector r; OBJ_PosGet_C(o, &r); return r; }
inline vector EPM_NormedRef(vector& a) { vector r; MTH_VecNormalize_C(&a, &r); return r; }
// NONMATCHING: 99.7% branch sense of the dot<0 test (cror+bne) not reproduced
void RS2_EnemyManager_libs::EnemyManager_DeliveryEPMSlotToOneEnemy(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (o.m_handle) {
        long isLock = 1;
        if (((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0)))->Enemy_GetSlotDestinationTime() < 0.0f)
            isLock = 0;
        if (((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0)))->Enemy_GetSlotDestinationIndex() != -1 && isLock != 0)
            goto END;
        long slot = -1;
        vector mainPos;
        OBJ_PosGet_C(SCR_MainActorGet_C(0), &mainPos);
        vector mainSight;
        OBJ_SightGet_C(SCR_MainActorGet_C(0), &mainSight);
        vector dir;
        dir = EPM_PosOf((OBJ*)o.m_handle) - mainPos;
        dir = EPM_NormedRef(dir);
        float dot = MTH_VecDotProduct_C(&mainSight, &dir);
        if (dot >= 0.0f) {
            object a1 = o;
            slot = ((RS2_EnemyPositioningManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(lbl_1_bss_CE0, 0, 0)))->EPM_GetNearSlot(a1, 1, 1, 100.0f, isLock);
            if (slot < 0) {
                object a2 = o;
                slot = ((RS2_EnemyPositioningManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(lbl_1_bss_CE0, 0, 0)))->EPM_GetNearSlot(a2, 2, 1, 100.0f, isLock);
            }
            if (slot < 0) {
                object a3 = o;
                slot = ((RS2_EnemyPositioningManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(lbl_1_bss_CE0, 0, 0)))->EPM_GetNearSlot(a3, 3, 0, 100.0f, isLock);
            }
        }
        if (slot >= 0) {
            long idx = ((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0)))->Enemy_GetSlotDestinationIndex();
            if (idx == slot)
                goto END;
            ((RS2_EnemyPositioningManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(lbl_1_bss_CE0, 0, 0)))->EPM_ReleaseSlot(idx);
            object a4 = o;
            ((RS2_EnemyPositioningManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(lbl_1_bss_CE0, 0, 0)))->EPM_LockSlot(slot, a4);
            ((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0)))->Enemy_SetSlotDestinationIndex(slot);
        }
    }
END:
    ;
}

// NONMATCHING: 99.6% register choice of the second loop counter
void RS2_EnemyManager_libs::EnemyManager_UpdateDeliveryEPMSlot() {
    SCR2CPP_Context ctx(m_scr);
    long jj;
    if (SCR_MainActorGet_C(0) != 0 && *(long*)((char*)m_initVars + 0x21c) != 0) {
    if (*(long*)((char*)m_initVars + 0x7c4) == 0)
        return;
    if (*(float*)((char*)m_initVars + 0x914) > 0.0f) {
        float dt = TIME_GetDT_C();
        *(float*)((char*)m_initVars + 0x914) = *(float*)((char*)m_initVars + 0x914) - dt;
        return;
    }
    *(float*)((char*)m_initVars + 0x914) = 1.0f;
    for (long i = 0; i < 6; i++) {
        if (*(OBJ**)((char*)m_initVars + 0x338 + i * 4) == 0)
            continue;
        long idx = ((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(*(OBJ**)((char*)m_initVars + 0x338 + i * 4), 0, 0)))->Enemy_GetSlotDestinationIndex();
        vector slotPos = ((RS2_EnemyPositioningManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(lbl_1_bss_CE0, 0, 0)))->EPM_GetSlotPos(idx);
        vector pos;
        OBJ_PosGet_C(*(OBJ**)((char*)m_initVars + 0x338 + i * 4), &pos);
        float dist = MTH_VecDistance_C(&slotPos, &pos);
        if (idx > 0 && dist > 1.0f) {
            ((RS2_EnemyPositioningManager_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(lbl_1_bss_CE0, 0, 0)))->EPM_ReleaseSlot(idx);
            ((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(*(OBJ**)((char*)m_initVars + 0x338 + i * 4), 0, 0)))->Enemy_SetSlotDestinationIndex(-1);
        }
    }
    for (jj = 0; jj < *(long*)((char*)m_initVars + 0x8f0); jj++) {
        object tmp = *(object*)((char*)m_initVars + 0x8d8 + jj * 4);
        EnemyManager_DeliveryEPMSlotToOneEnemy(tmp);
    }
    for (long k = 0; k < *(long*)((char*)m_initVars + 0x90c); k++) {
        object tmp = *(object*)((char*)m_initVars + 0x8f4 + k * 4);
        EnemyManager_DeliveryEPMSlotToOneEnemy(tmp);
    }
    }
}

// NONMATCHING: 98.9% loop register allocation (base/offset kept in different regs)
void RS2_EnemyManager_libs::EnemyManager_Attacking_Remove(object o) {
    SCR2CPP_Context ctx(m_scr);
    long off = 0;
    long cnt = *(long*)((char*)m_initVars + 0x8d4);
    long i;
    for (i = 0; i < cnt; i++) {
        long* p = (long*)((char*)m_initVars + off + 0x8bc);
        if ((unsigned long)o.m_handle == (unsigned long)*p) {
            *p = *(long*)((char*)m_initVars + (cnt - 1) * 4 + 0x8bc);
            *(long*)((char*)m_initVars + 0x8d4) = *(long*)((char*)m_initVars + 0x8d4) - 1;
            break;
        }
        off += 4;
    }
    if ((unsigned long)*(long*)((char*)m_initVars + 0x828) == (unsigned long)o.m_handle)
        *(long*)((char*)m_initVars + 0x828) = 0;
    if ((unsigned long)*(long*)((char*)m_initVars + 0x820) == (unsigned long)o.m_handle)
        *(long*)((char*)m_initVars + 0x820) = 0;
    if ((unsigned long)*(long*)((char*)m_initVars + 0x830) == (unsigned long)o.m_handle)
        *(long*)((char*)m_initVars + 0x830) = 0;
}

void RS2_EnemyManager_libs::EnemyManager_FullRemoveEnemy(object o) {
    SCR2CPP_Context ctx(m_scr);
    EnemyManager_RemoveEnemy(o);
    EnemyManager_RemoveEnemyActive(o);
    EnemyManager_Detection_Remove(o);
    EnemyManager_Attacking_Remove(o);
    if ((unsigned long)*(long*)((char*)m_initVars + 0x97c) == (unsigned long)o.m_handle) {
        *(long*)((char*)m_initVars + 0x97c) = 0;
        *(long*)((char*)m_initVars + 0x978) = 0;
    }
}

#pragma dont_inline on
static unsigned long lbl_1_bss_CD8[3];
#pragma push
#pragma opt_propagation off
void RS2_EnemyManager_libs::EnemyManager_FightCAC_StaticInit() {
    unsigned long* p = lbl_1_bss_CD8;
    p[2] = (unsigned long)LOA_pt_KeySearchRealAddress(0x0b303a07, 0);
    p[1] = 0x1b30879e;
    p[0] = 0x100004cd;
}
#pragma pop
#pragma dont_inline off

#pragma dont_inline on
long RS2_EnemyManager_libs::EnemyManager_FightCAC_Init(SCR* scr) {
    return 0;
}
#pragma dont_inline off

long RS2_EnemyManager_libs::EnemyManager_FirstInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    OBJ* ob = OBJ_MDFGet_C(lbl_1_bss_CE8, 0, 0);
    char* u = (char*)SCR_go_GetUniverseInit();
    *(OBJ**)(u + 0x13e7c) = ob;
    return 0;
}

long RS2_EnemyManager_libs::EnemyManager_LastInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    EnemyManager_Initialize();
    return 0;
}

long RS2_EnemyManager_libs::TRIGGER_EnemyManager_FirstInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_EnemyManager_libs*)self)->EnemyManager_FirstInit(stk);
}

long RS2_EnemyManager_libs::TRIGGER_EnemyManager_LastInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_EnemyManager_libs*)self)->EnemyManager_LastInit(stk);
}

#pragma dont_inline on
void RS2_EnemyManager_libs::EnemyManager_Init_StaticInit() {
    lbl_1_bss_CE8 = (OBJ*)LOA_pt_KeySearchRealAddress(0x07300082, 0);
}
#pragma dont_inline off

#pragma dont_inline on
long RS2_EnemyManager_libs::EnemyManager_Init_Init(SCR* scr) {
    return 0;
}
#pragma dont_inline off

#pragma dont_inline on
void RS2_EnemyManager_libs::EnemyManager_Headers_StaticInit() {
}
#pragma dont_inline off

#pragma dont_inline on
long RS2_EnemyManager_libs::EnemyManager_Headers_Init(SCR* scr) {
    return 0;
}
#pragma dont_inline off

long RS2_EnemyManager_libs::TTest_IsAnEnemyLaunchingAntiSpamAttack(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 6; i++) {
        OBJ* ob = *(OBJ**)((char*)m_initVars + 0x338 + i * 4);
        if (ob) {
            unsigned long t = (unsigned long)((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(ob, 0, 0)))->Enemy_GetReflexAttackType();
            if (t - 9 <= 3)
                return 1;
        }
    }
    return 0;
}

long RS2_EnemyManager_libs::TTest_ShouldEnemyCounterSpam(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 6; i++) {
        OBJ* ob = *(OBJ**)((char*)m_initVars + 0x338 + i * 4);
        if (ob) {
            if (((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(ob, 0, 0)))->Enemy_ShouldCounterSlashSpam())
                return 1;
        }
    }
    return 0;
}

long RS2_EnemyManager_libs::TTest_IsAnEnemyLaunchedCounterSpam(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    long v = *(long*)((char*)m_initVars + 0x864);
    return v > 0;
}

long RS2_EnemyManager_libs::TTest_EnemyLaunchedStrongGuardBreakerVertical(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0x97c) == 0)
        return 0;
    if (*(long*)((char*)m_initVars + 0x86c) > 0) {
        OBJ* me = SCR_MainActorGet_C(0);
        if (me) {
            OBJ* mod = OBJ_GetModifier(m_scr, ObjFromHandle(m_obj), ObjFromHandle(me), lbl_1_bss_CF0);
            if (mod) {
                OBJ* ctrl = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)mod))->PawnPlr_GetController();
                if (ctrl) {
                    object obj = ObjFromHandle(*(void**)((char*)m_initVars + 0x97c));
                    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)ctrl))->PC_TriggerLock_Forced(obj);
                }
            }
        }
        return 1;
    }
    return 0;
}

long RS2_EnemyManager_libs::TTest_EnemyLaunchedStrongGuardBreakerHorizontal(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0x97c) == 0)
        return 0;
    if (*(long*)((char*)m_initVars + 0x868) > 0) {
        OBJ* me = SCR_MainActorGet_C(0);
        if (me) {
            OBJ* mod = OBJ_GetModifier(m_scr, ObjFromHandle(m_obj), ObjFromHandle(me), lbl_1_bss_CF0);
            if (mod) {
                OBJ* ctrl = ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)mod))->PawnPlr_GetController();
                if (ctrl) {
                    object obj = ObjFromHandle(*(void**)((char*)m_initVars + 0x97c));
                    ((RS2_PlayerController_libs*)SCR_go_GetNativeObject((SCR*)ctrl))->PC_TriggerLock_Forced(obj);
                }
            }
        }
        return 1;
    }
    return 0;
}

long RS2_EnemyManager_libs::TRIGGER_TTest_IsAnEnemyLaunchingAntiSpamAttack(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_EnemyManager_libs*)self)->TTest_IsAnEnemyLaunchingAntiSpamAttack(stk);
}

long RS2_EnemyManager_libs::TRIGGER_TTest_ShouldEnemyCounterSpam(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_EnemyManager_libs*)self)->TTest_ShouldEnemyCounterSpam(stk);
}

long RS2_EnemyManager_libs::TRIGGER_TTest_IsAnEnemyLaunchedCounterSpam(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_EnemyManager_libs*)self)->TTest_IsAnEnemyLaunchedCounterSpam(stk);
}

long RS2_EnemyManager_libs::TRIGGER_TTest_EnemyLaunchedStrongGuardBreakerVertical(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_EnemyManager_libs*)self)->TTest_EnemyLaunchedStrongGuardBreakerVertical(stk);
}

long RS2_EnemyManager_libs::TRIGGER_TTest_EnemyLaunchedStrongGuardBreakerHorizontal(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_EnemyManager_libs*)self)->TTest_EnemyLaunchedStrongGuardBreakerHorizontal(stk);
}

#pragma dont_inline on
void RS2_EnemyManager_libs::EnemyManager_Triggers_StaticInit() {
    lbl_1_bss_CF0 = 0x10000136;
}
#pragma dont_inline off

#pragma dont_inline on
long RS2_EnemyManager_libs::EnemyManager_Triggers_Init(SCR* scr) {
    return 0;
}
#pragma dont_inline off

float RS2_EnemyManager_libs::EnemyManager_GetGauge(object o, MTH_tt_Curve* const* curves, float x) {
    SCR2CPP_Context ctx(m_scr);
    if (o.m_handle) {
        long type = ((RS2_Pawn_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0)))->Pawn_GetPawnType();
        if (type >= 0) {
            MTH_tt_Curve* c = curves[type];
            if (c) {
                float r = MTH_FloatCurve_C(c, x);
                return r;
            }
        }
    }
    return 1.0f;
}

float RS2_EnemyManager_libs::EnemyManager_GetAttackGauge_Distance(object o) {
    SCR2CPP_Context ctx(m_scr);
    float d = ((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0)))->Enemy_GetDistTargetLocation();
    float lim = MTH_FloatLimit_C(d, 3.0f, 25.0f);
    return EnemyManager_GetGauge(o, (MTH_tt_Curve* const*)((char*)m_initVars + 0x9cc), (lim - 3.0f) / 22.0f);
}

float RS2_EnemyManager_libs::EnemyManager_GetAttackGauge_Danger(object o) {
    SCR2CPP_Context ctx(m_scr);
    float v = ((EnemyVT_dummy*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0)))->f334();
    float lim = MTH_FloatLimit_C(v, 0.0f, 1.0f);
    return EnemyManager_GetGauge(o, (MTH_tt_Curve* const*)((char*)m_initVars + 0xae4), lim);
}

float RS2_EnemyManager_libs::EnemyManager_GetAttackGauge(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (o.m_handle) {
        float r = ((EnemyVT_dummy*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0)))->f338();
        return r;
    }
    return 100000.0f;
}

// NONMATCHING: 99.1% register assignment of the loop base constant
void RS2_EnemyManager_libs::EnemyManager_UpdateAttackGauge() {
    SCR2CPP_Context ctx(m_scr);
    long i;
    long off = 0;
    for (i = 0; i < 6; i++) {
        if (*(OBJ**)((char*)m_initVars + 0x338 + off) != 0) {
            object a = *(object*)((char*)m_initVars + 0x338 + off);
            float s = 0.0f;
            s += EnemyManager_GetAttackGauge_Distance(a);
            object b = *(object*)((char*)m_initVars + 0x338 + off);
            s += EnemyManager_GetAttackGauge_Danger(b);
            ((EnemyVT_dummy*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(*(OBJ**)((char*)m_initVars + 0x338 + off), 0, 0)))->f339(s);
        }
        off += 4;
    }
}

// NONMATCHING: 99.2% register order of the constant loads before STR_Display_W_C
static const unsigned short wstr_C28C[] = {0, 0};
static const unsigned short wstr_C290[] = {0x0041, 0};
static const unsigned short wstr_C294[] = {0x0044, 0};
void RS2_EnemyManager_libs::EnemyManager_DebugDisplayAttackGauge(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (o.m_handle) {
        if (((EnemyVT_dummy*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0)))->f6()) {
            float g = ((EnemyVT_dummy*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0)))->f338();
            vector p;
            OBJ_PosGet_C((OBJ*)o.m_handle, &p);
            p.z += 3.0f;
            vector s;
            CAM_View3Dto2D_C(0, &p, &s);
            s.x -= 0.02f;
            long r = STR_Display_W_C((unsigned short*)wstr_C28C, &s, 0.0f);
            STR_InsFloat_C(r, 0x14, g, 2);
            if (EnemyManager_EnemyIsAttacking(o)) {
                s.y -= 0.1f;
                STR_Display_W_C((unsigned short*)wstr_C290, &s, 0.0f);
            } else if (EnemyManager_EnemyIsDefensing(o)) {
                s.y -= 0.1f;
                STR_Display_W_C((unsigned short*)wstr_C294, &s, 0.0f);
            }
        }
    }
}

// NONMATCHING: 99.2% register order of the constant loads before STR_Display_W_C
static const unsigned short wstr_C28C_h[] = {0, 0};
void RS2_EnemyManager_libs::EnemyManager_DebugDisplayHealth(object o) {
    SCR2CPP_Context ctx(m_scr);
    if (o.m_handle) {
        if (((EnemyVT_dummy*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0)))->f6()) {
            ((EnemyVT_dummy*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0)))->f338();
            vector p;
            OBJ_PosGet_C((OBJ*)o.m_handle, &p);
            p.z += 3.0f;
            vector s;
            CAM_View3Dto2D_C(0, &p, &s);
            s.x -= 0.02f;
            if (*(long*)((char*)m_initVars + 0xbfc) != 0)
                s.y += 0.1f;
            long r = STR_Display_W_C((unsigned short*)L"", &s, 0.0f);
            float v = ((EnemyVT_dummy*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)o.m_handle, 0, 0)))->f8();
            STR_InsFloat_C(r, 0x14, v, 0);
        }
    }
}

// NONMATCHING: best attempt, control flow mirrors the original asm (labels kept), register/stack layout differs
#define IVL(o) (*(long*)((char*)m_initVars + (o)))
#define IVP(o) (*(OBJ**)((char*)m_initVars + (o)))
#define IVF(o) (*(float*)((char*)m_initVars + (o)))
void RS2_EnemyManager_libs::EnemyManager_UpdateAttackGauge_Strategy() {
    SCR2CPP_Context ctx(m_scr);
    long a[6];
    long i, off, k, n28, r23, r25, r27, r30, r31, r8, r9, r3v, r5v;
    float f28, f29, f30, f31;
    OBJ* ob;
    long v;
    long* p;
    long prev;

    a[0] = 0;
    IVL(0x8d4) = 0;
    a[1] = 0;
    IVL(0x8f0) = 0;
    a[2] = 0;
    a[3] = 0;
    a[4] = 0;
    a[5] = 0;
    IVL(0x90c) = 0;
    for (i = 0, off = 0; i < 6; i++, off += 4) {
        a[i] = 0;
        IVL(0x8bc + off) = 0;
        IVL(0x8d8 + off) = 0;
        IVL(0x8f4 + off) = 0;
    }

    if (!(IVL(0x7c0) != 0 && EnemyManager_IsFightingInProgress() != 0)) {
        EnemyManager_SetDroneCanAttack(1);
        return;
    }
    if (EnemyManager_IsAttackLaunchedMustBeCancelled() != 0) {
        EnemyManager_OrderFighterAttackingToDelayAttack(0);
        return;
    }
    n28 = 0;
    EnemyManager_UpdateAttackGauge();

    if (IVL(0x21c) == 1) {
        for (i = 0, off = 0; i < 6; i++, off += 4) {
            ob = IVP(0x338 + off);
            if (ob != 0) {
                if (EnemyManager_EnemyIsValidToAttack(ObjFromHandle(ob)) != 0) {
                    IVP(0x8bc + IVL(0x8d4) * 4) = ob;
                    IVL(0x8d4) = IVL(0x8d4) + 1;
                    EnemyManager_LaunchEnemyAttack(ObjFromHandle(IVP(0x338 + off)), 0);
                } else if (EnemyManager_EnemyIsAttacking(ObjFromHandle(ob)) == 0) {
                    IVP(0x8f4 + IVL(0x90c) * 4) = ob;
                    IVL(0x90c) = IVL(0x90c) + 1;
                }
            }
        }
        goto L_AF74;
    }

    r27 = 0;
    for (i = 0, off = 0; i < 6; i++, off += 4) {
        ob = IVP(0x338 + off);
        if (ob == 0)
            continue;
        if (EnemyManager_EnemyIsAttacking(ObjFromHandle(ob)) != 1) {
            if (EnemyManager_EnemyStillOnAttackPosition(*(object*)((char*)m_initVars + 0x338 + off)) == 0)
                goto L9C0;
        }
        if (((EnemyVT_dummy*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(ob, 0, 0)))->f341() == 0)
            goto L9C0;
        IVL(0x8d4) = IVL(0x8d4) + 1;
        if (((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(ob, 0, 0)))->Enemy_IsActionSlash() != 0) {
            n28 = n28 + 1;
        } else {
            if (EnemyManager_ShouldLetAttackDrone() != 0) {
                ((EnemyVT_dummy*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(ob, 0, 0)))->f360();
                continue;
            }
        }
        /* L8F0: insertion into the sorted table */
        for (r30 = IVL(0x8d4) - 1, r25 = r30 * 4; r30 >= 0; r30--, r25 -= 4) {
            if (r30 == 0) {
                IVL(0x8bc + r25) = IVL(0x338 + off);
                continue;
            }
            v = IVL(0x8b8 + r25);
            if (v == 0)
                continue;
            {
                float g1 = EnemyManager_GetAttackGauge(ObjFromHandle((OBJ*)v));
                float g2 = EnemyManager_GetAttackGauge(ObjFromHandle(IVP(0x338 + off)));
                if (!(g2 >= g1)) {
                    IVL(0x8bc + r25) = IVL(0x338 + off);
                    goto next_outer;
                }
            }
            IVL(0x8bc + r25) = IVL(0x8b8 + r25);
            IVL(0x8bc + (r30 - 1) * 4) = r27;
        }
        goto next_outer;
L9C0:
        if (EnemyManager_EnemyIsValidToAttack(ObjFromHandle(ob)) == 0)
            goto AA04;
        if (EnemyManager_ShouldLetAttackDrone() != 0)
            goto AA04;
        if (EnemyManager_NPCCanAttack() != 0)
            goto AA34;
AA04:
        IVL(0x8f4 + IVL(0x90c) * 4) = IVL(0x338 + off);
        IVL(0x90c) = IVL(0x90c) + 1;
        goto next_outer;
AA34:
        r23 = 5;
        r25 = 0x14;
        for (;;) {
            p = (long*)((char*)a + r25);
            if (*p != 0)
                goto next_outer;
            if (r23 == 0) {
                *p = IVL(0x338 + off);
            } else {
                prev = p[-1];
                if (prev != 0) {
                    float g1 = EnemyManager_GetAttackGauge(ObjFromHandle((OBJ*)prev));
                    float g2 = EnemyManager_GetAttackGauge(ObjFromHandle(IVP(0x338 + off)));
                    if (g2 >= g1) {
                        *p = p[-1];
                        p[-1] = r27;
                    } else {
                        *p = IVL(0x338 + off);
                        goto next_outer;
                    }
                }
            }
            r23--;
            r25 -= 4;
            if (r23 < 0)
                break;
        }
next_outer:
        ;
    }

    /* after loop 2 */
    f30 = ((FightSituation_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(IVP(0x7c0), 0, 0)))->FightSituation_GetAttackGauge_AttackTier();
    f28 = 0.0f;
    r27 = 0;
    r25 = 0;
    r23 = 0;
    f31 = 1.0f;
    r31 = 0;
    for (i = 0, off = 0; i < 6; i++, off += 4) {
        r23 = 0;
        v = IVL(0x8bc + off);
        if (v == 0 && a[r25 / 4] != 0) {
            f29 = EnemyManager_GetAttackGauge(ObjFromHandle((OBJ*)a[r25 / 4]));
        } else {
            f29 = EnemyManager_GetAttackGauge(ObjFromHandle((OBJ*)v));
            r23 = 1;
        }
        if (!(f28 + f29 < f30)) {
            goto ABCC;
        }
        if (r27 < 3)
            goto AC04;
        if (a[r25 / 4] != 0) {
            if (((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)a[r25 / 4], 0, 0)))->Enemy_IsUsedFirstTicket() != 0)
                goto ABCC;
        }
        goto AC04;
ABCC:
        if (IVL(0x8bc + off) == 0)
            goto ACAC;
        if (r23 == 0)
            goto ACAC;
        if (((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(IVP(0x8bc + off), 0, 0)))->Enemy_IsActionSlash() == 0)
            goto ACAC;
AC04:
        if (IVL(0x8bc + off) != 0)
            goto AC70;
        if (a[r25 / 4] == 0)
            goto AC70;
        if (!(TIME_Get_C() - IVF(0x3b8) > f31))
            goto AC70;
        if (n28 >= 1)
            goto AC70;
        IVL(0x8bc + off) = a[r25 / 4];
        a[r25 / 4] = r31;
        IVF(0x3b8) = TIME_Get_C();
        r25 += 4;
        IVL(0x8d4) = IVL(0x8d4) + 1;
AC70:
        if (IVL(0x8bc + off) == 0)
            break;
        if (((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(IVP(0x8bc + off), 0, 0)))->Enemy_IsUsedFirstTicket() == 1)
            r27 = r27 + 1;
        f28 = f28 + f29;
        continue;
ACAC:
        if (IVL(0x8bc + off) == 0)
            break;
        if (((RS2_Enemy_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(IVP(0x8bc + off), 0, 0)))->Enemy_IsUsedFirstTicket() != 1)
            continue;
        ((EnemyVT_dummy*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(IVP(0x8bc + off), 0, 0)))->f360();
        IVP(0x8f4 + IVL(0x90c) * 4) = IVP(0x338 + off);
        IVL(0x90c) = IVL(0x90c) + 1;
        IVL(0x8bc + off) = 0;
        IVL(0x8d4) = IVL(0x8d4) - 1;
    }

    /* compaction of the active list */
    r9 = -1;
    r8 = 0;
    r3v = 0;
    r5v = 0;
    for (k = 0; k < 6; k++, r8++, r3v += 4) {
        if (r9 < 0) {
            if (IVL(0x8bc + r3v) == 0)
                r9 = r8;
        } else {
            if (IVL(0x8bc + r3v) != 0) {
                IVL(0x8bc + r9 * 4) = IVL(0x8bc + r3v);
                r9++;
                IVL(0x8bc + r3v) = r5v;
            }
        }
    }

    r23 = 0;
    r27 = 0;
    while (r23 < IVL(0x8d4)) {
        ob = IVP(0x8bc + r27);
        if (ob != 0) {
            if (((EnemyVT_dummy*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(ob, 0, 0)))->f320() == 0) {
                EnemyManager_LaunchEnemyAttack(ObjFromHandle(IVP(0x8bc + r27)), 0);
            }
        }
        r23++;
        r27 += 4;
    }

    f31 = ((FightSituation_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(IVP(0x7c0), 0, 0)))->FightSituation_GetAttackGauge_ReadyTier();
    f28 = 0.0f;
    r31 = 0;
    r27 = 0;
    for (k = 0; k < 6; k++, r27 += 4) {
        r25 = a[k];
        if (r25 == 0)
            continue;
        if (((EnemyVT_dummy*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)r25, 0, 0)))->f320() == 1)
            ((EnemyVT_dummy*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)r25, 0, 0)))->f360();
        {
            float gg = EnemyManager_GetAttackGauge(ObjFromHandle((OBJ*)r25));
            if (f28 + gg < f31) {
                f28 = f28 + gg;
                a[k] = 0;
                IVL(0x8d8 + IVL(0x8f0) * 4) = r25;
                IVL(0x8f0) = IVL(0x8f0) + 1;
            } else {
                IVL(0x8f4 + IVL(0x90c) * 4) = r25;
                a[k] = 0;
                IVL(0x90c) = IVL(0x90c) + 1;
            }
        }
    }

L_AF74:
    if (IVL(0x8d4) > 0)
        EnemyManager_SetDroneCanAttack(0);
    else
        EnemyManager_SetDroneCanAttack(1);

    for (i = 0, off = 0; i < 6; i++, off += 4) {
        if (IVL(0xbfc) != 0)
            EnemyManager_DebugDisplayAttackGauge(ObjFromHandle(IVP(0x338 + off)));
        if (IVL(0xc00) != 0)
            EnemyManager_DebugDisplayHealth(ObjFromHandle(IVP(0x338 + off)));
    }
}

#pragma dont_inline on
void RS2_EnemyManager_libs::EnemyManager_AttackGauge_StaticInit() {
}
#pragma dont_inline off

#pragma dont_inline on
long RS2_EnemyManager_libs::EnemyManager_AttackGauge_Init(SCR* scr) {
    return 0;
}
#pragma dont_inline off

RS2_EnemyManager_libs::RS2_EnemyManager_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

RS2_EnemyManager_libs::~RS2_EnemyManager_libs() {}

void RS2_EnemyManager_libs::StaticInit() {
    EnemyManager_Public_StaticInit();
    EnemyManager_Base_StaticInit();
    EnemyManager_Fight_StaticInit();
    EnemyManager_FightCAC_StaticInit();
    EnemyManager_Init_StaticInit();
    EnemyManager_Headers_StaticInit();
    EnemyManager_Triggers_StaticInit();
    EnemyManager_AttackGauge_StaticInit();
}

void RS2_EnemyManager_libs::Init(SCR* scr) {
    m_pub14 = EnemyManager_Public_Init(scr);
    m_base18 = EnemyManager_Base_Init(scr);
    m_fight1C = EnemyManager_Fight_Init(scr);
    m_fightCAC20 = EnemyManager_FightCAC_Init(scr);
    m_init24 = EnemyManager_Init_Init(scr);
    m_headers28 = EnemyManager_Headers_Init(scr);
    m_triggers2C = EnemyManager_Triggers_Init(scr);
    m_attackGauge30 = EnemyManager_AttackGauge_Init(scr);
}

