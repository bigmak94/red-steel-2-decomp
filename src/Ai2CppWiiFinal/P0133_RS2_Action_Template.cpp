#include "ai2cpp/interfaces.h"

void* SCR_go_GetUniverseInit();
void* SCR_New(unsigned long n);
void SCR_Delete(void* p);

class RS2_Action_Template_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_Action_functions_Init_14;   // 0x14
    void* m_Action_Public_Init_18;   // 0x18
    RS2_Action_Template_libs(SCR* scr);
    virtual ~RS2_Action_Template_libs();
    virtual void Action_Init();
    virtual void Action_NotifyNewAction(long);
    virtual void Action_NotifyNewIdle(long);
    virtual void Action_OnEnter();
    virtual long Action_bUpdate();
    virtual void Action_Reinit();
    virtual long Action_GetNextState();
    virtual long Action_GetInterruptingAction(long);
    float Action_GetTimer();
    void Action_ResetStackedAction();
    static void Action_functions_StaticInit();
    void* Action_functions_Init(SCR* scr);
    static void Action_Public_StaticInit();
    void* Action_Public_Init(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

class RS2_Action_Template : public RS2_Action_Template_libs {
public:
    void* m_vars;   // 0x1C
    void* m_initVars;   // 0x20
    void* m_staticVars;   // 0x24
    RS2_Action_Template(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Action_Template();
    static RS2_Action_Template* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
};

// __ct__19RS2_Action_TemplateFP3SCR
RS2_Action_Template::RS2_Action_Template(SCR* scr) : RS2_Action_Template_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__19RS2_Action_TemplateFv
RS2_Action_Template::~RS2_Action_Template() {}

// Create__19RS2_Action_TemplateFP3SCR
RS2_Action_Template* RS2_Action_Template::Create(SCR* scr) {
    return new RS2_Action_Template(scr);
}

// StaticInit__19RS2_Action_TemplateFv
void RS2_Action_Template::StaticInit() {
    RS2_Action_Template_libs::StaticInit();
}

// Init__19RS2_Action_TemplateFP3SCR
void RS2_Action_Template::Init(SCR* scr) {}

// __nw__FUl
void* operator new(unsigned long n) {
    return SCR_New(n);
}

// __dl__FPv
void operator delete(void* p) {
    SCR_Delete(p);
}


// ---- global support functions (declarations of referenced script classes) ----

void AnimCallbacks_LIB_Init();
void AnimCallbacks_LIB_StaticInit();
void Debug_Lib_Init();
void Debug_Lib_StaticInit();
void Global_LIB_Init();
void Global_LIB_StaticInit();
void LD_LIB_Init();
void LD_LIB_StaticInit();
void SingletonAccessors_Init();
void SingletonAccessors_StaticInit();
void SlowMotion_Lib_Init();
void SlowMotion_Lib_StaticInit();
void TRIGGER_EXEC_LIB_Init();
void TRIGGER_EXEC_LIB_StaticInit();
void TRIGGER_TEST_LIB_Init();
void TRIGGER_TEST_LIB_StaticInit();
void Universe_LIB_Init();
void Universe_LIB_StaticInit();
void Utilities_Init();
void Utilities_StaticInit();
class FakeNpcShadow {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_FakeNpcShadow_Init(void*, unsigned long);
    static long TRACK_FakeNpcShadow_Loop(void*, unsigned long);
};
class FightCoverPoint {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class FightShootPoint {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_FightShootPoint_InitLocal(void*, unsigned long);
};
class FightSituation {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_FightSituation_Activate(void*, unsigned long);
    static long TRACK_FightSituation_Loop(void*, unsigned long);
    static long TRACK_FightSituation_Wait(void*, unsigned long);
};
class FightSpawnPoint {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_FightSpawnPoint_Activate(void*, unsigned long);
    static long TRACK_FightSpawnPoint_Wait(void*, unsigned long);
};
class FightWave {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_FightWave_Activate(void*, unsigned long);
    static long TRACK_FightWave_Wait(void*, unsigned long);
};
class GEEA_Mover {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_GEEA_Mover_FirstInit(void*, unsigned long);
    static long TRACK_GEEA_Mover_Idle(void*, unsigned long);
    static long TRACK_GEEA_Mover_Shoot(void*, unsigned long);
};
class Geea_DBG_StaticMine {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_Geea_DBG_StaticMine_Track(void*, unsigned long);
};
class Geea_Manager {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_Geea_Manager_Track(void*, unsigned long);
    static long TRACK_Geea_Manager_Track_Init(void*, unsigned long);
};
class Geea_Repulseur {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_Geea_Repulseur_Init(void*, unsigned long);
    static long TRACK_Geea_Repulseur_Update(void*, unsigned long);
};
class Geea_Spawner {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_Geea_Spawner_Track_Init(void*, unsigned long);
    static long TRACK_Geea_Spawner_Track_Loop(void*, unsigned long);
};
class LoadingMonitor {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_Control(void*, unsigned long);
    static long TRACK_Init(void*, unsigned long);
    static long TRACK_Loop(void*, unsigned long);
};
class RS2_AIGrid {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_AIGrid_Init(void*, unsigned long);
};
class RS2_Action_Actionnable {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_ComboShoot {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Controlled {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_CounterAttack {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Counter_Failed {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_CounteredAttack {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_CounteredAttackPushBack {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Cross_Door {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Dash_Dazed {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Dash_Double {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Dash_Shoot {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Dash_Slash {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Death {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_DeathFall {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Dodge {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Door_Device {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_DrawGun {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_ExtraLife {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_FKSynchro {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_FallClimb {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Fire_And_Forget_Shoot {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Fire_And_Forget_Target {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Grabbed {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Grip_Fall {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_HiddenMove {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Hitted {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Ingredient {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Ingredient_Gun {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Ingredient_Slash {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Interaction {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Jump {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Land {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Obstacle_Cross {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_ParadeSlash {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Parried {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Parry {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_PowerSlash {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Power_Charging {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Power_Earthquake {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Power_Lift {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Power_Shockwave {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Reloading {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Scripted {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Sheath {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_ShieldCounter {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Shoot1 {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Shoot6 {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Slash2 {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Slash4 {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Slash5 {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Slash6 {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_SlashSpam {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Slash_Parried {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Sprint {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Stab {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Stunned {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_Synchro {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_WaitGun {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_WaitKatana {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Action_WaitNeutral {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Actionnable {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_Actionnable_CheckZDE(void*, unsigned long);
    static long TRACK_Actionnable_Init(void*, unsigned long);
    static long TRACK_Actionnable_Loop(void*, unsigned long);
    static long TRACK_Actionnable_Reset(void*, unsigned long);
    static long TRACK_Actionnable_Saving(void*, unsigned long);
    static long TRACK_Actionnable_TechDeskWaitBeforeActivate(void*, unsigned long);
    static long TRACK_Actionnable_TimedReset(void*, unsigned long);
};
class RS2_Actor {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Actor_Enhanced {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_AppearanceManager {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_AutoTracking {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_RS2_AutoTracking_Loop(void*, unsigned long);
};
class RS2_BackgroundGenerator {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_RS2_BackgroundGenerator_Init(void*, unsigned long);
    static long TRACK_RS2_BackgroundGenerator_Loop(void*, unsigned long);
};
class RS2_BarksBank {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_BarksBank_Track_Init(void*, unsigned long);
};
class RS2_BarksManager {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_BarksManager_Track_Init(void*, unsigned long);
};
class RS2_BashDoor {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_BashDoor_Init(void*, unsigned long);
    static long TRACK_BashDoor_Loop(void*, unsigned long);
    static long TRACK_LoadingDoor_Init_Child(void*, unsigned long);
    static long TRACK_LoadingDoor_Loop(void*, unsigned long);
};
class RS2_BigDestroyablePrefab {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_BossVideoTeleporter {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_BossVideoTeleporter_Loop(void*, unsigned long);
};
class RS2_Breakable {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_Breakable_Blink(void*, unsigned long);
    static long TRACK_Breakable_DoT(void*, unsigned long);
    static long TRACK_Breakable_FadeOut(void*, unsigned long);
    static long TRACK_Breakable_Init(void*, unsigned long);
    static long TRACK_Breakable_Loop(void*, unsigned long);
};
class RS2_Breakable_Directional {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Breakable_Fake {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Breakable_Manager {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_Breakable_Manager_Init(void*, unsigned long);
    static long TRACK_Breakable_Manager_Loop(void*, unsigned long);
};
class RS2_Breakable_StateLess {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_Breakable_StateLess_Loop(void*, unsigned long);
};
class RS2_Cam_FPS {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_tck_CinematicCam(void*, unsigned long);
    static long TRACK_tck_ControlledCam(void*, unsigned long);
    static long TRACK_tck_DisplayDebug(void*, unsigned long);
    static long TRACK_tck_Init(void*, unsigned long);
    static long TRACK_tck_LockedCam(void*, unsigned long);
    static long TRACK_tck_NormalCam(void*, unsigned long);
    static long TRACK_tck_WaitForSetup(void*, unsigned long);
};
class RS2_Camera3rd {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_tck_Init(void*, unsigned long);
    static long TRACK_tck_Update(void*, unsigned long);
    static long TRACK_tck_WaitForSetup(void*, unsigned long);
};
class RS2_CheckPointMgr {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_CheckPointMgr_Idle(void*, unsigned long);
};
class RS2_CheckpointableState {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_RS2_CheckpointableState_Track_Init(void*, unsigned long);
};
class RS2_CheckpointableTriggers {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_ChestSpawner {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_CliffNotifier {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_CliffNotifier_Init(void*, unsigned long);
    static long TRACK_CliffNotifier_Loop(void*, unsigned long);
};
class RS2_ComboNode {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_ComboNode_RenderLinks(void*, unsigned long);
};
class RS2_CrossDoor {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_CrossDoor_Init(void*, unsigned long);
    static long TRACK_CrossDoor_Loop(void*, unsigned long);
};
class RS2_CrossDoor_PullBack {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_CrossDoor_Loop(void*, unsigned long);
};
class RS2_CrossDoor_PullLat {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_CrossDoor_Loop(void*, unsigned long);
};
class RS2_CrossDoor_Simple {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_CrossDoor_Loop(void*, unsigned long);
};
class RS2_DamageReceiver {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_DamagingVolume {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_DamagingVolume_Init(void*, unsigned long);
    static long TRACK_DamagingVolume_Loop(void*, unsigned long);
};
class RS2_DebugMenu {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_DebugMenu_Init(void*, unsigned long);
    static long TRACK_DebugMenu_Loop(void*, unsigned long);
    static long TRACK_DebugMenu_PageShift(void*, unsigned long);
};
class RS2_Dialog {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_tck_Idle(void*, unsigned long);
    static long TRACK_tck_Playing(void*, unsigned long);
};
class RS2_DoorDevice {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_DoorDevice_Init(void*, unsigned long);
    static long TRACK_DoorDevice_Loop(void*, unsigned long);
};
class RS2_DoorSimple {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_DoorSimple_Loop(void*, unsigned long);
};
class RS2_DoorTeleporter {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_DoorTeleporter_Init(void*, unsigned long);
};
class RS2_Elevator {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_Elevator_Loop(void*, unsigned long);
};
class RS2_Enemy {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_Enemy_Action_Combo(void*, unsigned long);
    static long TRACK_Enemy_Action_Dodge(void*, unsigned long);
    static long TRACK_Enemy_Action_GridMove(void*, unsigned long);
    static long TRACK_Enemy_Action_Kick(void*, unsigned long);
    static long TRACK_Enemy_Action_Move(void*, unsigned long);
    static long TRACK_Enemy_Action_MoveBackAndTaunt(void*, unsigned long);
    static long TRACK_Enemy_Action_RosaceMove(void*, unsigned long);
    static long TRACK_Enemy_Action_Shift(void*, unsigned long);
    static long TRACK_Enemy_Action_Shoot(void*, unsigned long);
    static long TRACK_Enemy_Action_Slash(void*, unsigned long);
    static long TRACK_Enemy_Action_Taunt(void*, unsigned long);
    static long TRACK_Enemy_PostTick(void*, unsigned long);
    static long TRACK_Enemy_PreTick(void*, unsigned long);
    static long TRACK_Enemy_State_Attack(void*, unsigned long);
    static long TRACK_Enemy_State_Buffed(void*, unsigned long);
    static long TRACK_Enemy_State_Bumped(void*, unsigned long);
    static long TRACK_Enemy_State_Combo_Project(void*, unsigned long);
    static long TRACK_Enemy_State_CounterAttack(void*, unsigned long);
    static long TRACK_Enemy_State_Cover(void*, unsigned long);
    static long TRACK_Enemy_State_Death(void*, unsigned long);
    static long TRACK_Enemy_State_DeathFall(void*, unsigned long);
    static long TRACK_Enemy_State_DeathLift(void*, unsigned long);
    static long TRACK_Enemy_State_Defense(void*, unsigned long);
    static long TRACK_Enemy_State_Dodge(void*, unsigned long);
    static long TRACK_Enemy_State_DodgeBullet(void*, unsigned long);
    static long TRACK_Enemy_State_DodgeDash(void*, unsigned long);
    static long TRACK_Enemy_State_DodgeEnemy(void*, unsigned long);
    static long TRACK_Enemy_State_DodgeSlash(void*, unsigned long);
    static long TRACK_Enemy_State_Enter(void*, unsigned long);
    static long TRACK_Enemy_State_Falling(void*, unsigned long);
    static long TRACK_Enemy_State_FinishKill_Synchro(void*, unsigned long);
    static long TRACK_Enemy_State_GetUp(void*, unsigned long);
    static long TRACK_Enemy_State_Grab(void*, unsigned long);
    static long TRACK_Enemy_State_Idle(void*, unsigned long);
    static long TRACK_Enemy_State_Impact(void*, unsigned long);
    static long TRACK_Enemy_State_ImpactEarthquake(void*, unsigned long);
    static long TRACK_Enemy_State_ImpactLift(void*, unsigned long);
    static long TRACK_Enemy_State_ImpactShockWave(void*, unsigned long);
    static long TRACK_Enemy_State_ImpactShotOnGround(void*, unsigned long);
    static long TRACK_Enemy_State_Inactive(void*, unsigned long);
    static long TRACK_Enemy_State_Init(void*, unsigned long);
    static long TRACK_Enemy_State_Interaction_Synchro(void*, unsigned long);
    static long TRACK_Enemy_State_LastStanding(void*, unsigned long);
    static long TRACK_Enemy_State_Lift(void*, unsigned long);
    static long TRACK_Enemy_State_LyingOnGround(void*, unsigned long);
    static long TRACK_Enemy_State_Move(void*, unsigned long);
    static long TRACK_Enemy_State_MoveBackFast(void*, unsigned long);
    static long TRACK_Enemy_State_ProjectOnGround(void*, unsigned long);
    static long TRACK_Enemy_State_Protect(void*, unsigned long);
    static long TRACK_Enemy_State_ProtectBroken(void*, unsigned long);
    static long TRACK_Enemy_State_ProtectWeaken(void*, unsigned long);
    static long TRACK_Enemy_State_ShootAndRun(void*, unsigned long);
    static long TRACK_Enemy_State_Wait(void*, unsigned long);
};
class RS2_EnemyEnforcerCommander {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_EnemyEnforcerCommander_State_InitDrones(void*, unsigned long);
};
class RS2_EnemyEnforcerHeavy {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_EnemyEnforcerHeavy_State_Defense(void*, unsigned long);
    static long TRACK_EnemyEnforcerHeavy_State_Protect(void*, unsigned long);
};
class RS2_EnemyEnforcerOkaji {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_EnemyEnforcerOkaji_RestoreArmour(void*, unsigned long);
    static long TRACK_EnemyEnforcerOkaji_State_Defense(void*, unsigned long);
    static long TRACK_EnemyEnforcerOkaji_State_Idle(void*, unsigned long);
};
class RS2_EnemyEnforcerSupport {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_EnemyEnforcerSupport_State_Cover(void*, unsigned long);
    static long TRACK_EnemyEnforcerSupport_State_Defense(void*, unsigned long);
    static long TRACK_EnemyEnforcerSupport_State_Protect(void*, unsigned long);
};
class RS2_EnemyEnforcerTank {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_EnemyEnforcerTroop {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_EnemyEnforcerTroop_State_Defense(void*, unsigned long);
};
class RS2_EnemyJackalBossPayne {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_EnemyJackalBossPayne_State_Buff(void*, unsigned long);
    static long TRACK_EnemyJackalBossPayne_State_Cinematic(void*, unsigned long);
};
class RS2_EnemyJackalCommander {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_EnemyJackalCommander_State_Buff(void*, unsigned long);
};
class RS2_EnemyJackalHeavy {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_EnemyJackalSupport_2Guns {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_EnemyJackalSupport_2Guns_State_Attack(void*, unsigned long);
    static long TRACK_RS2_EnemyJackalSupport_2Guns_State_Defense(void*, unsigned long);
};
class RS2_EnemyJackalTank {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_EnemyJackalTrooper {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_EnemyManager {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_EnemyManager_State_Init(void*, unsigned long);
    static long TRACK_EnemyManager_State_Loop(void*, unsigned long);
};
class RS2_EnemyNinjaCommander {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_EnemyNinjaCommander_State_Defense(void*, unsigned long);
};
class RS2_EnemyNinjaHeavy {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_EnemyNinjaHeavy_State_Defense(void*, unsigned long);
    static long TRACK_EnemyNinjaHeavy_State_Protect(void*, unsigned long);
    static long TRACK_EnemyNinjaHeavy_State_Wait(void*, unsigned long);
};
class RS2_EnemyNinjaSupport {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_EnemyNinjaSupport_State_Defense(void*, unsigned long);
    static long TRACK_EnemyNinjaSupport_State_DodgeBullet(void*, unsigned long);
    static long TRACK_EnemyNinjaSupport_State_ShootAndRun(void*, unsigned long);
    static long TRACK_EnemyNinjaSupport_State_Wait(void*, unsigned long);
};
class RS2_EnemyNinjaTank {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_EnemyNinjaTank_Buff(void*, unsigned long);
    static long TRACK_EnemyNinjaTank_Buffed(void*, unsigned long);
};
class RS2_EnemyNinjaTroop {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_EnemyNinjaTroop_State_Defense(void*, unsigned long);
    static long TRACK_EnemyNinjaTroop_State_Vanish(void*, unsigned long);
    static long TRACK_EnemyNinjaTroop_State_Wait(void*, unsigned long);
};
class RS2_EnemyPositioningManager {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_EPM_TCK_INIT(void*, unsigned long);
    static long TRACK_EPM_TCK_RUN(void*, unsigned long);
};
class RS2_EnemyPuppet {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_EnemyPuppet_State_Wait(void*, unsigned long);
};
class RS2_EnemyShinjiro {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_EnemyShinjiro_State_Protect(void*, unsigned long);
};
class RS2_EnemyShinjiroLight {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_EnemySword {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Fence {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_Fence_Fade(void*, unsigned long);
    static long TRACK_Fence_FadeF(void*, unsigned long);
    static long TRACK_Fence_FallF(void*, unsigned long);
    static long TRACK_Fence_FallH(void*, unsigned long);
    static long TRACK_Fence_FallV(void*, unsigned long);
    static long TRACK_Fence_FallW(void*, unsigned long);
    static long TRACK_Fence_Init(void*, unsigned long);
    static long TRACK_Fence_Loop(void*, unsigned long);
    static long TRACK_Fence_Shake(void*, unsigned long);
};
class RS2_FenceUP {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_FenceUP_Fall(void*, unsigned long);
};
class RS2_FightsBoard {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_FlickeringLight {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_RS2_FlickeringLight_Loop(void*, unsigned long);
};
class RS2_GunTrailManager {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_GunTrailManager_Loop(void*, unsigned long);
};
class RS2_Halo {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_Halo_Grow(void*, unsigned long);
    static long TRACK_Halo_Lower(void*, unsigned long);
};
class RS2_Hud {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_Hud_Dialogs(void*, unsigned long);
    static long TRACK_Hud_Idle(void*, unsigned long);
    static long TRACK_Hud_Init(void*, unsigned long);
};
class RS2_InputManager {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_InputManager_Loop(void*, unsigned long);
    static long TRACK_InputManager_WaitForSetup(void*, unsigned long);
};
class RS2_Input_Base {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Input_PS2 {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_tck_AcquirePad(void*, unsigned long);
    static long TRACK_tck_Loop(void*, unsigned long);
    static long TRACK_tck_WaitForSetup(void*, unsigned long);
};
class RS2_Input_Wiimote {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_tck_AcquirePad(void*, unsigned long);
    static long TRACK_tck_Init(void*, unsigned long);
    static long TRACK_tck_InvalidSignal(void*, unsigned long);
    static long TRACK_tck_ValidSignal(void*, unsigned long);
    static long TRACK_tck_WaitForSetup(void*, unsigned long);
};
class RS2_Input_X360 {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_tck_AcquirePad(void*, unsigned long);
    static long TRACK_tck_Loop(void*, unsigned long);
    static long TRACK_tck_WaitForSetup(void*, unsigned long);
};
class RS2_InventoryManager {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_LoadingDoor {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_LoadingDoor_Init(void*, unsigned long);
    static long TRACK_LoadingDoor_Init_Child(void*, unsigned long);
    static long TRACK_LoadingDoor_Loop(void*, unsigned long);
};
class RS2_LoadingManager {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_RS2_LoadingManager_Track_Cancelling(void*, unsigned long);
    static long TRACK_RS2_LoadingManager_Track_Completed(void*, unsigned long);
    static long TRACK_RS2_LoadingManager_Track_Idle(void*, unsigned long);
    static long TRACK_RS2_LoadingManager_Track_Init(void*, unsigned long);
    static long TRACK_RS2_LoadingManager_Track_Running(void*, unsigned long);
};
class RS2_Menu {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_Menu_CustomSensibility(void*, unsigned long);
    static long TRACK_Menu_Init(void*, unsigned long);
    static long TRACK_Menu_MissionBoard(void*, unsigned long);
    static long TRACK_Menu_PadCheck(void*, unsigned long);
    static long TRACK_Menu_PadCheckInit(void*, unsigned long);
    static long TRACK_Menu_Pause(void*, unsigned long);
    static long TRACK_Menu_Player(void*, unsigned long);
    static long TRACK_Menu_Playing(void*, unsigned long);
    static long TRACK_Menu_Shop(void*, unsigned long);
};
class RS2_MenuOut {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_MenuOut_Calibration(void*, unsigned long);
    static long TRACK_MenuOut_Init(void*, unsigned long);
    static long TRACK_MenuOut_Rolling(void*, unsigned long);
};
class RS2_MessageAble {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Minimap {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_Minimap_Init(void*, unsigned long);
};
class RS2_MinimapAreaTrigger {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_MinimapAreaTrigger_Init(void*, unsigned long);
};
class RS2_MinimapBeacon {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_MinimapBeacon_Init(void*, unsigned long);
};
class RS2_MinimapManager {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_MinimapManager_Init(void*, unsigned long);
    static long TRACK_MinimapManager_Loop(void*, unsigned long);
};
class RS2_MissionBoard {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_RS2_MissionBoard_Init(void*, unsigned long);
    static long TRACK_RS2_MissionBoard_Loop(void*, unsigned long);
};
class RS2_Mover {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_Mover_Init(void*, unsigned long);
    static long TRACK_Mover_Loop(void*, unsigned long);
};
class RS2_Mover_Light {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_Mover_Light_Loop(void*, unsigned long);
};
class RS2_MsgManager {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_MsgManager_Update(void*, unsigned long);
};
class RS2_MultiTimedTrigger {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_RS2_Trigger_Exec_Else(void*, unsigned long);
    static long TRACK_RS2_Trigger_Test(void*, unsigned long);
    static long TRACK_RS2_Trigger_Test00(void*, unsigned long);
};
class RS2_MultiTrigger {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_RS2_Trigger_Test(void*, unsigned long);
    static long TRACK_RS2_Trigger_Test00(void*, unsigned long);
};
class RS2_Objective {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_RS2_Objective_Init(void*, unsigned long);
    static long TRACK_RS2_Objective_Wait(void*, unsigned long);
};
class RS2_PathKey {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_PathManager {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_PathManager_Init(void*, unsigned long);
    static long TRACK_PathManager_Loop(void*, unsigned long);
};
class RS2_PatternGenerator {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_RS2_PatternGenerator_Init(void*, unsigned long);
    static long TRACK_RS2_PatternGenerator_Run(void*, unsigned long);
};
class RS2_Pawn {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Pawn_Player {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_PawnPlayer_Add_Impact(void*, unsigned long);
    static long TRACK_PawnPlayer_Add_Parried(void*, unsigned long);
    static long TRACK_PawnPlayer_Main_CrossDoor(void*, unsigned long);
    static long TRACK_PawnPlayer_Main_DashedLift(void*, unsigned long);
    static long TRACK_PawnPlayer_Main_DoorDevice(void*, unsigned long);
    static long TRACK_PawnPlayer_Main_FinishKill(void*, unsigned long);
    static long TRACK_PawnPlayer_Main_Lifted(void*, unsigned long);
    static long TRACK_PawnPlayer_Main_Normal(void*, unsigned long);
    static long TRACK_PawnPlayer_Main_ObstacleCross(void*, unsigned long);
    static long TRACK_PawnPlayer_State_Death(void*, unsigned long);
    static long TRACK_PawnPlayer_State_Init(void*, unsigned long);
    static long TRACK_PawnPlayer_State_Loop(void*, unsigned long);
    static long TRACK_PawnPlayer_State_WaitForSetup(void*, unsigned long);
};
class RS2_PickUp {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_PickUp_Init(void*, unsigned long);
    static long TRACK_PickUp_State_Loop(void*, unsigned long);
};
class RS2_PickUpManager {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_PickUpManager_Init(void*, unsigned long);
};
class RS2_PickUpSpawner {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_PickUpSpawner_Init(void*, unsigned long);
};
class RS2_PickUp_Quest {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_PickUp_Quest_Loop(void*, unsigned long);
};
class RS2_PickUp_Weapon {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_PickUp_Weapon_Init(void*, unsigned long);
    static long TRACK_PickUp_Weapon_Loop(void*, unsigned long);
};
class RS2_PlayerController {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_PC_State_Death(void*, unsigned long);
    static long TRACK_tck_ClosingIn(void*, unsigned long);
    static long TRACK_tck_Init(void*, unsigned long);
    static long TRACK_tck_Loop(void*, unsigned long);
    static long TRACK_tck_WaitForSetup(void*, unsigned long);
};
class RS2_PlrPower_Earthquake {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_PlrPower_Earthquake_DealDamage(void*, unsigned long);
    static long TRACK_PlrPower_Earthquake_Wait(void*, unsigned long);
};
class RS2_PlrPower_Shockwave {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_PlrPower_Shockwave_Fade(void*, unsigned long);
    static long TRACK_PlrPower_Shockwave_Loop(void*, unsigned long);
};
class RS2_Quest {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_Quest_Init(void*, unsigned long);
};
class RS2_QuestManager {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_QuestManager_Loop(void*, unsigned long);
};
class RS2_Quest_Special_Challenge {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_RTCActivator {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_RS2_RTCActivator_Init(void*, unsigned long);
    static long TRACK_RS2_RTCActivator_Run(void*, unsigned long);
    static long TRACK_RS2_RTCActivator_Wait(void*, unsigned long);
};
class RS2_RTCActivator_Heavy {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_RTCManager {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_RestartPoint {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_SafeLock {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_SafeLock_Init(void*, unsigned long);
    static long TRACK_SafeLock_Loop(void*, unsigned long);
};
class RS2_SafePlaceManager {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_RS2_SafePlaceManager_Loop(void*, unsigned long);
    static long TRACK_SafePlaceManager_Init(void*, unsigned long);
};
class RS2_SafePlaceManager_Dojo {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_SafePlaceManager_Dojo_Init(void*, unsigned long);
    static long TRACK_SafePlaceManager_Dojo_Loop(void*, unsigned long);
};
class RS2_SafePlaceManager_Saloon {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_SafePlaceManager_Saloon_Init(void*, unsigned long);
    static long TRACK_SafePlaceManager_Saloon_Loop(void*, unsigned long);
};
class RS2_SafePlaceManager_Sheriff {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_SafePlaceManager_Sheriff_Init(void*, unsigned long);
    static long TRACK_SafePlaceManager_Sheriff_Loop(void*, unsigned long);
};
class RS2_SafePlaceManager_TeleportMap {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_SafePlaceManager_TeleportMap_Init(void*, unsigned long);
    static long TRACK_SafePlaceManager_TeleportMap_Loop(void*, unsigned long);
};
class RS2_SafePlaceMissionBoard {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_SafePlaceMissionBoard_Init(void*, unsigned long);
    static long TRACK_SafePlaceMissionBoard_Loop(void*, unsigned long);
};
class RS2_SafePlaceTeleporter {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_SafePlaceTeleporter_Loop(void*, unsigned long);
};
class RS2_SafePlace_Character {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_RS2_SafePlace_Character_Init(void*, unsigned long);
    static long TRACK_RS2_SafePlace_Character_Loop(void*, unsigned long);
};
class RS2_SafePlace_Shop {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_RS2_SafePlace_Shop_Init(void*, unsigned long);
};
class RS2_SaveManager {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_SaveManager_Check(void*, unsigned long);
    static long TRACK_SaveManager_DBG_Profile(void*, unsigned long);
    static long TRACK_SaveManager_Delete(void*, unsigned long);
    static long TRACK_SaveManager_EndLoad(void*, unsigned long);
    static long TRACK_SaveManager_EndSave(void*, unsigned long);
    static long TRACK_SaveManager_Error(void*, unsigned long);
    static long TRACK_SaveManager_Idle(void*, unsigned long);
    static long TRACK_SaveManager_Init(void*, unsigned long);
    static long TRACK_SaveManager_Load(void*, unsigned long);
    static long TRACK_SaveManager_Save(void*, unsigned long);
    static long TRACK_SaveManager_Wait(void*, unsigned long);
};
class RS2_SfxFilter {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_SfxFilter_Init(void*, unsigned long);
};
class RS2_SfxGroup {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_SfxGroup_Init(void*, unsigned long);
};
class RS2_SfxManager {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_SfxManager_Idle(void*, unsigned long);
    static long TRACK_SfxManager_Init(void*, unsigned long);
    static long TRACK_SfxManager_Loop(void*, unsigned long);
};
class RS2_Shockwave {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_tck_Fade(void*, unsigned long);
    static long TRACK_tck_Loop(void*, unsigned long);
};
class RS2_ShopManager {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_RS2_ShopManager_Init(void*, unsigned long);
};
class RS2_SingleTrigger {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_RS2_Trigger_Test(void*, unsigned long);
    static long TRACK_RS2_Trigger_Test00(void*, unsigned long);
};
class RS2_SliceVolume {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_SliceVolume_Fade(void*, unsigned long);
    static long TRACK_SliceVolume_Init(void*, unsigned long);
    static long TRACK_SliceVolume_Loop(void*, unsigned long);
    static long TRACK_SliceVolume_ReturnToPillar(void*, unsigned long);
};
class RS2_SliceVolumeFake {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_SliceVolumeFake_AccessoriesUpdate(void*, unsigned long);
    static long TRACK_SliceVolumeFake_Loop(void*, unsigned long);
};
class RS2_SliceVolumeManager {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_SliceVolumeUpperPart {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_SliceVolumeUpperPart_Loop(void*, unsigned long);
    static long TRACK_SliceVolumeUpperPart_PerfectLoop(void*, unsigned long);
    static long TRACK_SliceVolumeUpperPart_ShowLoop(void*, unsigned long);
};
class RS2_SlowMotionBullet {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_tck_Loop(void*, unsigned long);
};
class RS2_SoundManager {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_SoundManager_Init(void*, unsigned long);
    static long TRACK_SoundManager_Loop(void*, unsigned long);
    static long TRACK_SoundManager_PageDebug(void*, unsigned long);
};
class RS2_Spawner_Player {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_Spawner_Player_Init(void*, unsigned long);
};
class RS2_Spinner {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_Spinner_Loop(void*, unsigned long);
};
class RS2_StatManager {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_StatManager_Init(void*, unsigned long);
    static long TRACK_StatManager_State_Loop(void*, unsigned long);
};
class RS2_Swinger {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_Swinger_Loop(void*, unsigned long);
};
class RS2_SwingerShaker {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_SwingerShaker_Loop(void*, unsigned long);
};
class RS2_SwingerZ {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_SwingerZ_Loop(void*, unsigned long);
};
class RS2_SwitchWMP {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_SwitchWMP_Init(void*, unsigned long);
    static long TRACK_SwitchWMP_Loop(void*, unsigned long);
    static long TRACK_SwitchWMP_Saving(void*, unsigned long);
};
class RS2_Targetting_Manager {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_tck_Init(void*, unsigned long);
};
class RS2_Timer {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_Timer_Loop(void*, unsigned long);
};
class RS2_Trigger_Base {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_RS2_Trigger_Exec(void*, unsigned long);
    static long TRACK_RS2_Trigger_Test(void*, unsigned long);
};
class RS2_Trigger_Receiver {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_Trigger_Receiver_Loop(void*, unsigned long);
};
class RS2_Trigger_Volume {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_Trigger_Volume_Init(void*, unsigned long);
    static long TRACK_Trigger_Volume_Run(void*, unsigned long);
};
class RS2_Trigger_Volume_Oriented {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_Trigger_Volume_Oriented_Init(void*, unsigned long);
    static long TRACK_Trigger_Volume_Oriented_Run(void*, unsigned long);
};
class RS2_Tuto_ObjectWithTooltip {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_Tuto_ObjectWithTooltip_Init(void*, unsigned long);
};
class RS2_Tutorial {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_RS2_Tutorial_Init(void*, unsigned long);
    static long TRACK_RS2_Tutorial_Loop(void*, unsigned long);
};
class RS2_TutorialManager {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_RS2_TutorialManager_Init(void*, unsigned long);
    static long TRACK_RS2_TutorialManager_Loop(void*, unsigned long);
};
class RS2_Tutorial_Block {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Tutorial_Dodge {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Tutorial_Dodge_Reminder {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Tutorial_Door_Dynamite {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Tutorial_Dummy {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_RS2_Tutorial_Dummy_Block(void*, unsigned long);
    static long TRACK_RS2_Tutorial_Dummy_Death(void*, unsigned long);
    static long TRACK_RS2_Tutorial_Dummy_Dodge(void*, unsigned long);
    static long TRACK_RS2_Tutorial_Dummy_EarthQuake(void*, unsigned long);
    static long TRACK_RS2_Tutorial_Dummy_FandF(void*, unsigned long);
    static long TRACK_RS2_Tutorial_Dummy_HiddenMove(void*, unsigned long);
    static long TRACK_RS2_Tutorial_Dummy_ImpactAdd(void*, unsigned long);
    static long TRACK_RS2_Tutorial_Dummy_Init(void*, unsigned long);
    static long TRACK_RS2_Tutorial_Dummy_Lift(void*, unsigned long);
    static long TRACK_RS2_Tutorial_Dummy_Parry(void*, unsigned long);
    static long TRACK_RS2_Tutorial_Dummy_Parry_Directional(void*, unsigned long);
    static long TRACK_RS2_Tutorial_Dummy_Shockwave(void*, unsigned long);
    static long TRACK_RS2_Tutorial_Dummy_Slash(void*, unsigned long);
    static long TRACK_RS2_Tutorial_Dummy_Slash_Directional(void*, unsigned long);
    static long TRACK_RS2_Tutorial_Dummy_StrongSlash(void*, unsigned long);
    static long TRACK_RS2_Tutorial_Dummy_SuperBlock(void*, unsigned long);
    static long TRACK_RS2_Tutorial_Dummy_Targetting(void*, unsigned long);
    static long TRACK_RS2_Tutorial_Dummy_WaitForSplashScreenEnd(void*, unsigned long);
};
class RS2_Tutorial_Dummy_Spawner {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_RS2_Tutorial_Dummy_Spawner_Init(void*, unsigned long);
};
class RS2_Tutorial_HiddenMove {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Tutorial_MissionBoard {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Tutorial_Move {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Tutorial_Parry {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Tutorial_Parry_Directional {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Tutorial_Power_Earthquake {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Tutorial_Power_FireAndForget {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Tutorial_Power_Lift {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Tutorial_Power_Shockwave {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Tutorial_SafeLock {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Tutorial_Shoot {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Tutorial_Shop_Dojo {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Tutorial_Slash {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Tutorial_Slash_Directional {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Tutorial_Slash_Strong {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Tutorial_Slash_Strong_Bamboo {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Tutorial_Slash_Strong_Reminder {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Tutorial_Switch {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_Tutorial_Video_Manager {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_Tutorial_Video_Manager_Init(void*, unsigned long);
    static long TRACK_Tutorial_Video_Manager_Loop(void*, unsigned long);
};
class RS2_UniversalTrigger {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_UniversalTrigger_Exec(void*, unsigned long);
    static long TRACK_UniversalTrigger_Init(void*, unsigned long);
    static long TRACK_UniversalTrigger_Test(void*, unsigned long);
};
class RS2_Weapon {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_Weapon_State_Init(void*, unsigned long);
    static long TRACK_Weapon_State_Loop(void*, unsigned long);
};
class RS2_WeaponAssaultRifle {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_WeaponAssaultRifle_Loop(void*, unsigned long);
};
class RS2_WeaponAuto {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_WeaponAuto_Loop(void*, unsigned long);
};
class RS2_WeaponGatling {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_WeaponGatling_Loop(void*, unsigned long);
};
class RS2_WeaponGrenade {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_WeaponGrenade_Init(void*, unsigned long);
    static long TRACK_WeaponGrenade_Update(void*, unsigned long);
};
class RS2_WeaponMagnumFps {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_WeaponMagnumFps_Init(void*, unsigned long);
};
class RS2_WeaponPayneGun {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class RS2_WeaponShotgunFPS {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_WeaponShotgunFPS_Init(void*, unsigned long);
};
class RS2_WeaponTommyGunFps {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_WeaponTommyGunFps_Init(void*, unsigned long);
};
class RS2_WeaponWinchesterFps {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_WeaponWinchesterFps_Init(void*, unsigned long);
};
class RS2_WiideoMgr {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_WiideoMgr_Fade(void*, unsigned long);
    static long TRACK_WiideoMgr_Idle(void*, unsigned long);
    static long TRACK_WiideoMgr_Init(void*, unsigned long);
};
class RS2_Woodman {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_Woodman_Fade(void*, unsigned long);
    static long TRACK_Woodman_Init(void*, unsigned long);
    static long TRACK_Woodman_Loop(void*, unsigned long);
};
class Trigger_Gateway {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK_Tck_Init(void*, unsigned long);
    static long TRACK_Tck_Run(void*, unsigned long);
};
class _LIBS {
public:
    static void* Create(SCR*);
    static void StaticInit();
};
class _RS2_Univers_SCR {
public:
    static void* Create(SCR*);
    static void StaticInit();
    static long TRACK__RS2_Univers_Idle(void*, unsigned long);
    static long TRACK__RS2_Univers_Init(void*, unsigned long);
    static long TRACK__RS2_Univers_InitDBG(void*, unsigned long);
    static long TRACK__RS2_Univers_Loading(void*, unsigned long);
    static long TRACK__RS2_Univers_Select(void*, unsigned long);
};


extern "C" void OSReport(const char* fmt, ...);
extern "C" void OSFatal(void* fg, void* bg, const char* msg);
extern "C" void* OSGetStackPointer();
struct GXColorLike_ { unsigned char r, g, b, a; };
extern "C" GXColorLike_ fg;
extern "C" GXColorLike_ bg;

// NONMATCHING: 94% debug stack dump; first arg addi r3,base,0 (ours mr); fg/bg addr folded differently
static const char sb[] = "\nError: Unlinked function called in module %s.\n\000SCR2CPP_init.cpp\000\000\000\000Address:      Back Chain    LR Save\n\000\000\000\0000x%08x:   0x%08x    0x%08x\n\000\n\000\000\000\000\000\000\000call to unresolved rso function\000";

extern "C" void _unresolved() {
    const char* base = sb;
    OSReport(base + 0x00, base + 0x30);
    OSReport(base + 0x44);
    unsigned long n = 0;
    unsigned long* sp = (unsigned long*)OSGetStackPointer();
    while (sp != 0 && (unsigned long)sp + 0x10000 != 0xffff && n++ < 0x10) {
        OSReport(base + 0x6c, sp, sp[0], sp[1]);
        sp = (unsigned long*)sp[0];
    }
    OSReport(base + 0x88);
    GXColorLike_ fgl;
    GXColorLike_ bgl = bg;
    *(unsigned long*)&fgl = *(unsigned long*)&fg;
    OSFatal(&fgl, &bgl, base + 0x90);
}

extern "C" long SCR2CPP_InitializeGame() {
    return 1;
}
extern "C" long SCR2CPP_WorCompiled() {
    return 1;
}
extern "C" void SCR2CPP_DestroyModel(void* p) {
    SCR_Delete(p);
}
extern "C" void SCR2CPP_InitializeGlobalLibrary() {
    SingletonAccessors_Init();
    Utilities_Init();
    LD_LIB_Init();
    SlowMotion_Lib_Init();
    Debug_Lib_Init();
    Global_LIB_Init();
    Universe_LIB_Init();
    AnimCallbacks_LIB_Init();
    TRIGGER_TEST_LIB_Init();
    TRIGGER_EXEC_LIB_Init();
}
extern "C" void SCR2CPP_InitializeModels() {
    SingletonAccessors_StaticInit();
    Utilities_StaticInit();
    LD_LIB_StaticInit();
    SlowMotion_Lib_StaticInit();
    Debug_Lib_StaticInit();
    Global_LIB_StaticInit();
    Universe_LIB_StaticInit();
    AnimCallbacks_LIB_StaticInit();
    TRIGGER_TEST_LIB_StaticInit();
    TRIGGER_EXEC_LIB_StaticInit();
    Damage_LIB::StaticInit();
    CheckPoint_LIB::StaticInit();
    Message_LIB::StaticInit();
    Ingredient_LIB::StaticInit();
    Quest_LIB::StaticInit();
    LoadingMonitor::StaticInit();
    RS2_Actor::StaticInit();
    RS2_Actor_Enhanced::StaticInit();
    RS2_CheckPointMgr::StaticInit();
    RS2_LoadingManager::StaticInit();
    RS2_MsgManager::StaticInit();
    RS2_Pawn::StaticInit();
    RS2_SaveManager::StaticInit();
    RS2_Action_Template::StaticInit();
    RS2_Action_Actionnable::StaticInit();
    RS2_Action_ComboShoot::StaticInit();
    RS2_Action_HiddenMove::StaticInit();
    RS2_Action_Controlled::StaticInit();
    RS2_Action_CounterAttack::StaticInit();
    RS2_Action_Counter_Failed::StaticInit();
    RS2_Action_CounteredAttack::StaticInit();
    RS2_Action_CounteredAttackPushBack::StaticInit();
    RS2_Action_Cross_Door::StaticInit();
    RS2_Action_Dash_Dazed::StaticInit();
    RS2_Action_Dash_Double::StaticInit();
    RS2_Action_Dash_Shoot::StaticInit();
    RS2_Action_Dash_Slash::StaticInit();
    RS2_Action_Death::StaticInit();
    RS2_Action_DeathFall::StaticInit();
    RS2_Action_Dodge::StaticInit();
    RS2_Action_Door_Device::StaticInit();
    RS2_Action_DrawGun::StaticInit();
    RS2_Action_ExtraLife::StaticInit();
    RS2_Action_FKSynchro::StaticInit();
    RS2_Action_Fire_And_Forget_Shoot::StaticInit();
    RS2_Action_Fire_And_Forget_Target::StaticInit();
    RS2_Action_Grabbed::StaticInit();
    RS2_Action_Grip_Fall::StaticInit();
    RS2_Action_Hitted::StaticInit();
    RS2_Action_Ingredient::StaticInit();
    RS2_Action_Ingredient_Gun::StaticInit();
    RS2_Action_Ingredient_Slash::StaticInit();
    RS2_Action_Interaction::StaticInit();
    RS2_Action_Jump::StaticInit();
    RS2_Action_Scripted::StaticInit();
    RS2_Action_Land::StaticInit();
    RS2_Action_Obstacle_Cross::StaticInit();
    RS2_Action_ParadeSlash::StaticInit();
    RS2_Action_Parried::StaticInit();
    RS2_Action_Parry::StaticInit();
    RS2_Action_PowerSlash::StaticInit();
    RS2_Action_Power_Charging::StaticInit();
    RS2_Action_Power_Earthquake::StaticInit();
    RS2_Action_Power_Lift::StaticInit();
    RS2_Action_Power_Shockwave::StaticInit();
    RS2_Action_Reloading::StaticInit();
    RS2_Action_Sheath::StaticInit();
    RS2_Action_ShieldCounter::StaticInit();
    RS2_Action_Shoot1::StaticInit();
    RS2_Action_Shoot6::StaticInit();
    RS2_Action_FallClimb::StaticInit();
    RS2_Action_Slash2::StaticInit();
    RS2_Action_Slash4::StaticInit();
    RS2_Action_Slash5::StaticInit();
    RS2_Action_Slash6::StaticInit();
    RS2_Action_SlashSpam::StaticInit();
    RS2_Action_Slash_Parried::StaticInit();
    RS2_Action_Sprint::StaticInit();
    RS2_Action_Stab::StaticInit();
    RS2_Action_Stunned::StaticInit();
    RS2_Action_Synchro::StaticInit();
    RS2_Action_WaitGun::StaticInit();
    RS2_Action_WaitKatana::StaticInit();
    RS2_Action_WaitNeutral::StaticInit();
    RS2_AutoTracking::StaticInit();
    RS2_Cam_FPS::StaticInit();
    RS2_ComboNode::StaticInit();
    RS2_InputManager::StaticInit();
    RS2_Input_Base::StaticInit();
    RS2_Input_PS2::StaticInit();
    RS2_Input_Wiimote::StaticInit();
    RS2_Input_X360::StaticInit();
    RS2_InventoryManager::StaticInit();
    RS2_Objective::StaticInit();
    RS2_PlrPower_Shockwave::StaticInit();
    RS2_Pawn_Player::StaticInit();
    RS2_PlayerController::StaticInit();
    RS2_PlrPower_Earthquake::StaticInit();
    RS2_Quest::StaticInit();
    RS2_QuestManager::StaticInit();
    RS2_Quest_Special_Challenge::StaticInit();
    RS2_RestartPoint::StaticInit();
    RS2_Spawner_Player::StaticInit();
    RS2_StatManager::StaticInit();
    RS2_Targetting_Manager::StaticInit();
    RS2_Shockwave::StaticInit();
    RS2_EnemyEnforcerCommander::StaticInit();
    RS2_EnemyEnforcerTank::StaticInit();
    RS2_EnemyJackalTank::StaticInit();
    FightCoverPoint::StaticInit();
    FightShootPoint::StaticInit();
    FightSituation::StaticInit();
    FightSpawnPoint::StaticInit();
    FightWave::StaticInit();
    RS2_FightsBoard::StaticInit();
    RS2_EnemySword::StaticInit();
    FakeNpcShadow::StaticInit();
    RS2_BarksBank::StaticInit();
    RS2_BarksManager::StaticInit();
    RS2_Enemy::StaticInit();
    RS2_EnemyEnforcerOkaji::StaticInit();
    RS2_EnemyEnforcerHeavy::StaticInit();
    RS2_EnemyEnforcerSupport::StaticInit();
    RS2_EnemyEnforcerTroop::StaticInit();
    RS2_EnemyJackalBossPayne::StaticInit();
    RS2_EnemyJackalCommander::StaticInit();
    RS2_EnemyJackalHeavy::StaticInit();
    RS2_EnemyJackalSupport_2Guns::StaticInit();
    RS2_EnemyJackalTrooper::StaticInit();
    RS2_EnemyManager::StaticInit();
    RS2_EnemyNinjaCommander::StaticInit();
    RS2_EnemyNinjaHeavy::StaticInit();
    RS2_EnemyNinjaSupport::StaticInit();
    RS2_EnemyNinjaTank::StaticInit();
    RS2_EnemyNinjaTroop::StaticInit();
    RS2_EnemyPositioningManager::StaticInit();
    RS2_EnemyPuppet::StaticInit();
    RS2_EnemyShinjiro::StaticInit();
    RS2_EnemyShinjiroLight::StaticInit();
    RS2_Weapon::StaticInit();
    RS2_WeaponAssaultRifle::StaticInit();
    RS2_WeaponAuto::StaticInit();
    RS2_WeaponGatling::StaticInit();
    RS2_WeaponGrenade::StaticInit();
    RS2_WeaponMagnumFps::StaticInit();
    RS2_WeaponPayneGun::StaticInit();
    RS2_WeaponShotgunFPS::StaticInit();
    RS2_WeaponTommyGunFps::StaticInit();
    RS2_WeaponWinchesterFps::StaticInit();
    RS2_BashDoor::StaticInit();
    RS2_CrossDoor::StaticInit();
    RS2_CrossDoor_PullBack::StaticInit();
    RS2_CrossDoor_PullLat::StaticInit();
    RS2_CrossDoor_Simple::StaticInit();
    RS2_DoorDevice::StaticInit();
    RS2_DoorSimple::StaticInit();
    RS2_DoorTeleporter::StaticInit();
    RS2_LoadingDoor::StaticInit();
    RS2_CheckpointableTriggers::StaticInit();
    RS2_MultiTimedTrigger::StaticInit();
    RS2_MultiTrigger::StaticInit();
    RS2_SingleTrigger::StaticInit();
    RS2_Trigger_Base::StaticInit();
    Trigger_Gateway::StaticInit();
    RS2_Trigger_Receiver::StaticInit();
    RS2_Trigger_Volume::StaticInit();
    RS2_Trigger_Volume_Oriented::StaticInit();
    RS2_UniversalTrigger::StaticInit();
    RS2_DamagingVolume::StaticInit();
    RS2_SliceVolume::StaticInit();
    RS2_SliceVolumeFake::StaticInit();
    RS2_SliceVolumeManager::StaticInit();
    RS2_SliceVolumeUpperPart::StaticInit();
    RS2_Dialog::StaticInit();
    RS2_Hud::StaticInit();
    RS2_Menu::StaticInit();
    RS2_MenuOut::StaticInit();
    RS2_Minimap::StaticInit();
    RS2_MinimapAreaTrigger::StaticInit();
    RS2_MinimapBeacon::StaticInit();
    RS2_MinimapManager::StaticInit();
    RS2_PathKey::StaticInit();
    RS2_PathManager::StaticInit();
    RS2_Tuto_ObjectWithTooltip::StaticInit();
    RS2_GunTrailManager::StaticInit();
    RS2_FlickeringLight::StaticInit();
    RS2_SfxFilter::StaticInit();
    RS2_SfxGroup::StaticInit();
    RS2_SfxManager::StaticInit();
    RS2_SafePlaceManager_Dojo::StaticInit();
    RS2_SafePlaceManager_Saloon::StaticInit();
    RS2_SafePlaceManager_Sheriff::StaticInit();
    RS2_SafePlaceManager_TeleportMap::StaticInit();
    RS2_SafePlace_Shop::StaticInit();
    RS2_SafePlaceManager::StaticInit();
    RS2_SafePlaceMissionBoard::StaticInit();
    RS2_SafePlaceTeleporter::StaticInit();
    RS2_SafePlace_Character::StaticInit();
    RS2_ShopManager::StaticInit();
    RS2_Breakable::StaticInit();
    RS2_Breakable_Directional::StaticInit();
    RS2_Breakable_Fake::StaticInit();
    RS2_Breakable_Manager::StaticInit();
    RS2_Breakable_StateLess::StaticInit();
    RS2_ChestSpawner::StaticInit();
    RS2_PickUp::StaticInit();
    RS2_PickUpManager::StaticInit();
    RS2_PickUpSpawner::StaticInit();
    RS2_PickUp_Quest::StaticInit();
    RS2_PickUp_Weapon::StaticInit();
    RS2_SoundManager::StaticInit();
    RS2_Actionnable::StaticInit();
    RS2_AppearanceManager::StaticInit();
    RS2_BackgroundGenerator::StaticInit();
    RS2_BigDestroyablePrefab::StaticInit();
    RS2_BossVideoTeleporter::StaticInit();
    RS2_Swinger::StaticInit();
    RS2_CheckpointableState::StaticInit();
    RS2_CliffNotifier::StaticInit();
    RS2_DamageReceiver::StaticInit();
    RS2_Elevator::StaticInit();
    RS2_Fence::StaticInit();
    RS2_FenceUP::StaticInit();
    RS2_Halo::StaticInit();
    RS2_MessageAble::StaticInit();
    RS2_MissionBoard::StaticInit();
    RS2_Mover::StaticInit();
    RS2_Mover_Light::StaticInit();
    RS2_SlowMotionBullet::StaticInit();
    RS2_Spinner::StaticInit();
    RS2_SwingerShaker::StaticInit();
    RS2_SwingerZ::StaticInit();
    RS2_SwitchWMP::StaticInit();
    RS2_Timer::StaticInit();
    RS2_WiideoMgr::StaticInit();
    RS2_Woodman::StaticInit();
    RS2_SafeLock::StaticInit();
    _RS2_Univers_SCR::StaticInit();
    RS2_Tutorial::StaticInit();
    RS2_TutorialManager::StaticInit();
    RS2_Tutorial_Block::StaticInit();
    RS2_Tutorial_Dodge::StaticInit();
    RS2_Tutorial_Dodge_Reminder::StaticInit();
    RS2_Tutorial_Door_Dynamite::StaticInit();
    RS2_Tutorial_Dummy::StaticInit();
    RS2_Tutorial_Dummy_Spawner::StaticInit();
    RS2_Tutorial_HiddenMove::StaticInit();
    RS2_Tutorial_MissionBoard::StaticInit();
    RS2_Tutorial_Move::StaticInit();
    RS2_Tutorial_Parry::StaticInit();
    RS2_Tutorial_Parry_Directional::StaticInit();
    RS2_Tutorial_Power_Earthquake::StaticInit();
    RS2_Tutorial_Power_FireAndForget::StaticInit();
    RS2_Tutorial_Power_Lift::StaticInit();
    RS2_Tutorial_Power_Shockwave::StaticInit();
    RS2_Tutorial_SafeLock::StaticInit();
    RS2_Tutorial_Shoot::StaticInit();
    RS2_Tutorial_Shop_Dojo::StaticInit();
    RS2_Tutorial_Slash::StaticInit();
    RS2_Tutorial_Slash_Directional::StaticInit();
    RS2_Tutorial_Slash_Strong::StaticInit();
    RS2_Tutorial_Slash_Strong_Bamboo::StaticInit();
    RS2_Tutorial_Slash_Strong_Reminder::StaticInit();
    RS2_Tutorial_Switch::StaticInit();
    RS2_Tutorial_Video_Manager::StaticInit();
    RS2_Camera3rd::StaticInit();
    RS2_AIGrid::StaticInit();
    RS2_DebugMenu::StaticInit();
    Geea_Manager::StaticInit();
    Geea_Spawner::StaticInit();
    GEEA_Mover::StaticInit();
    Geea_Repulseur::StaticInit();
    Geea_DBG_StaticMine::StaticInit();
    RS2_RTCManager::StaticInit();
    RS2_RTCActivator_Heavy::StaticInit();
    RS2_RTCActivator::StaticInit();
    RS2_PatternGenerator::StaticInit();
    _LIBS::StaticInit();
}
// NONMATCHING: 94% same 261 keys; target has 4 extra range-check pivots (bge) in the decision tree; sorted case order is worse (93.7%)
extern "C" void* SCR2CPP_pfn_GetCreateModelFunction(long id) {
    switch (id) {
    case 321913537: return (void*)&LoadingMonitor::Create;
    case 120586704: return (void*)&RS2_Actor::Create;
    case 452994364: return (void*)&RS2_Actor_Enhanced::Create;
    case 1295069797: return (void*)&RS2_CheckPointMgr::Create;
    case 321927730: return (void*)&RS2_LoadingManager::Create;
    case 472909727: return (void*)&RS2_MsgManager::Create;
    case 268435737: return (void*)&RS2_Pawn::Create;
    case 1295087731: return (void*)&RS2_SaveManager::Create;
    case 238035502: return (void*)&RS2_Action_Template::Create;
    case 234969195: return (void*)&RS2_Action_Actionnable::Create;
    case 137372428: return (void*)&RS2_Action_ComboShoot::Create;
    case 453016045: return (void*)&RS2_Action_HiddenMove::Create;
    case 234963256: return (void*)&RS2_Action_Controlled::Create;
    case 234963503: return (void*)&RS2_Action_CounterAttack::Create;
    case 137371935: return (void*)&RS2_Action_Counter_Failed::Create;
    case 234963536: return (void*)&RS2_Action_CounteredAttack::Create;
    case 234963579: return (void*)&RS2_Action_CounteredAttackPushBack::Create;
    case 2855276183: return (void*)&RS2_Action_Cross_Door::Create;
    case 234955472: return (void*)&RS2_Action_Dash_Dazed::Create;
    case 234955477: return (void*)&RS2_Action_Dash_Double::Create;
    case 234955492: return (void*)&RS2_Action_Dash_Shoot::Create;
    case 234955487: return (void*)&RS2_Action_Dash_Slash::Create;
    case 234963335: return (void*)&RS2_Action_Death::Create;
    case 452993108: return (void*)&RS2_Action_DeathFall::Create;
    case 234955457: return (void*)&RS2_Action_Dodge::Create;
    case 2855278453: return (void*)&RS2_Action_Door_Device::Create;
    case 234955370: return (void*)&RS2_Action_DrawGun::Create;
    case 234955385: return (void*)&RS2_Action_ExtraLife::Create;
    case 234963709: return (void*)&RS2_Action_FKSynchro::Create;
    case 234955365: return (void*)&RS2_Action_Fire_And_Forget_Shoot::Create;
    case 238035530: return (void*)&RS2_Action_Fire_And_Forget_Target::Create;
    case 154162711: return (void*)&RS2_Action_Grabbed::Create;
    case 234955530: return (void*)&RS2_Action_Grip_Fall::Create;
    case 238035922: return (void*)&RS2_Action_Hitted::Create;
    case 234965744: return (void*)&RS2_Action_Ingredient::Create;
    case 234972779: return (void*)&RS2_Action_Ingredient_Gun::Create;
    case 234955522: return (void*)&RS2_Action_Ingredient_Slash::Create;
    case 154162708: return (void*)&RS2_Action_Interaction::Create;
    case 234955430: return (void*)&RS2_Action_Jump::Create;
    case 234955435: return (void*)&RS2_Action_Scripted::Create;
    case 234955510: return (void*)&RS2_Action_Land::Create;
    case 137371389: return (void*)&RS2_Action_Obstacle_Cross::Create;
    case 234963518: return (void*)&RS2_Action_ParadeSlash::Create;
    case 234963323: return (void*)&RS2_Action_Parried::Create;
    case 234955740: return (void*)&RS2_Action_Parry::Create;
    case 234955647: return (void*)&RS2_Action_PowerSlash::Create;
    case 234955462: return (void*)&RS2_Action_Power_Charging::Create;
    case 452991812: return (void*)&RS2_Action_Power_Earthquake::Create;
    case 234955482: return (void*)&RS2_Action_Power_Lift::Create;
    case 452991598: return (void*)&RS2_Action_Power_Shockwave::Create;
    case 234963652: return (void*)&RS2_Action_Reloading::Create;
    case 234955375: return (void*)&RS2_Action_Sheath::Create;
    case 452992303: return (void*)&RS2_Action_ShieldCounter::Create;
    case 234955328: return (void*)&RS2_Action_Shoot1::Create;
    case 234955380: return (void*)&RS2_Action_Shoot6::Create;
    case 234955330: return (void*)&RS2_Action_FallClimb::Create;
    case 234955334: return (void*)&RS2_Action_Slash2::Create;
    case 234955390: return (void*)&RS2_Action_Slash4::Create;
    case 234955395: return (void*)&RS2_Action_Slash5::Create;
    case 238035592: return (void*)&RS2_Action_Slash6::Create;
    case 234955717: return (void*)&RS2_Action_SlashSpam::Create;
    case 120589481: return (void*)&RS2_Action_Slash_Parried::Create;
    case 137371656: return (void*)&RS2_Action_Sprint::Create;
    case 234973286: return (void*)&RS2_Action_Stab::Create;
    case 234955525: return (void*)&RS2_Action_Stunned::Create;
    case 234963247: return (void*)&RS2_Action_Synchro::Create;
    case 234955319: return (void*)&RS2_Action_WaitGun::Create;
    case 238035516: return (void*)&RS2_Action_WaitKatana::Create;
    case 234963223: return (void*)&RS2_Action_WaitNeutral::Create;
    case 100663503: return (void*)&RS2_AutoTracking::Create;
    case 268435558: return (void*)&RS2_Cam_FPS::Create;
    case 137372333: return (void*)&RS2_ComboNode::Create;
    case 137369359: return (void*)&RS2_InputManager::Create;
    case 137369386: return (void*)&RS2_Input_Base::Create;
    case 137369384: return (void*)&RS2_Input_PS2::Create;
    case 268435772: return (void*)&RS2_Input_Wiimote::Create;
    case 137370680: return (void*)&RS2_Input_X360::Create;
    case 234976523: return (void*)&RS2_InventoryManager::Create;
    case 2117099678: return (void*)&RS2_Objective::Create;
    case 452991615: return (void*)&RS2_PlrPower_Shockwave::Create;
    case 268435766: return (void*)&RS2_Pawn_Player::Create;
    case 268435722: return (void*)&RS2_PlayerController::Create;
    case 452991796: return (void*)&RS2_PlrPower_Earthquake::Create;
    case 452985195: return (void*)&RS2_Quest::Create;
    case 452985193: return (void*)&RS2_QuestManager::Create;
    case 2117094753: return (void*)&RS2_Quest_Special_Challenge::Create;
    case 1295079139: return (void*)&RS2_RestartPoint::Create;
    case 268435739: return (void*)&RS2_Spawner_Player::Create;
    case 2855282567: return (void*)&RS2_StatManager::Create;
    case 268436683: return (void*)&RS2_Targetting_Manager::Create;
    case 439358472: return (void*)&RS2_Shockwave::Create;
    case 456165278: return (void*)&RS2_EnemyEnforcerCommander::Create;
    case 456163512: return (void*)&RS2_EnemyEnforcerTank::Create;
    case 456164835: return (void*)&RS2_EnemyJackalTank::Create;
    case 2066753223: return (void*)&FightCoverPoint::Create;
    case 187714378: return (void*)&FightShootPoint::Create;
    case 472907970: return (void*)&FightSpawnPoint::Create;
    case 1295053468: return (void*)&RS2_FightsBoard::Create;
    case 120586321: return (void*)&RS2_EnemySword::Create;
    case 456166157: return (void*)&FakeNpcShadow::Create;
    case 1295256694: return (void*)&RS2_BarksBank::Create;
    case 1295256644: return (void*)&RS2_BarksManager::Create;
    case 268436685: return (void*)&RS2_Enemy::Create;
    case 456166070: return (void*)&RS2_EnemyEnforcerOkaji::Create;
    case 456165000: return (void*)&RS2_EnemyEnforcerHeavy::Create;
    case 456163854: return (void*)&RS2_EnemyEnforcerSupport::Create;
    case 120589535: return (void*)&RS2_EnemyEnforcerTroop::Create;
    case 120590438: return (void*)&RS2_EnemyJackalBossPayne::Create;
    case 456162911: return (void*)&RS2_EnemyJackalCommander::Create;
    case 120589832: return (void*)&RS2_EnemyJackalHeavy::Create;
    case 154163279: return (void*)&RS2_EnemyJackalSupport_2Guns::Create;
    case 453016487: return (void*)&RS2_EnemyJackalTrooper::Create;
    case 120586369: return (void*)&RS2_EnemyManager::Create;
    case 120593955: return (void*)&RS2_EnemyNinjaCommander::Create;
    case 154164834: return (void*)&RS2_EnemyNinjaHeavy::Create;
    case 154164476: return (void*)&RS2_EnemyNinjaSupport::Create;
    case 120596889: return (void*)&RS2_EnemyNinjaTank::Create;
    case 154163966: return (void*)&RS2_EnemyNinjaTroop::Create;
    case 154155273: return (void*)&RS2_EnemyPositioningManager::Create;
    case 120588293: return (void*)&RS2_EnemyPuppet::Create;
    case 120593725: return (void*)&RS2_EnemyShinjiro::Create;
    case 187750786: return (void*)&RS2_EnemyShinjiroLight::Create;
    case 187700892: return (void*)&RS2_Weapon::Create;
    case 456164238: return (void*)&RS2_WeaponAssaultRifle::Create;
    case 154148010: return (void*)&RS2_WeaponAuto::Create;
    case 456165675: return (void*)&RS2_WeaponGatling::Create;
    case 456164250: return (void*)&RS2_WeaponGrenade::Create;
    case 154148006: return (void*)&RS2_WeaponMagnumFps::Create;
    case 456166264: return (void*)&RS2_WeaponPayneGun::Create;
    case 137373195: return (void*)&RS2_WeaponShotgunFPS::Create;
    case 234977952: return (void*)&RS2_WeaponTommyGunFps::Create;
    case 234976471: return (void*)&RS2_WeaponWinchesterFps::Create;
    case 234966084: return (void*)&RS2_BashDoor::Create;
    case 2855276174: return (void*)&RS2_CrossDoor::Create;
    case 452996897: return (void*)&RS2_CrossDoor_PullBack::Create;
    case 2855278984: return (void*)&RS2_CrossDoor_PullLat::Create;
    case 2855276224: return (void*)&RS2_CrossDoor_Simple::Create;
    case 2855278252: return (void*)&RS2_DoorDevice::Create;
    case 452986411: return (void*)&RS2_DoorSimple::Create;
    case 2855276914: return (void*)&RS2_DoorTeleporter::Create;
    case 439368191: return (void*)&RS2_LoadingDoor::Create;
    case 1295179395: return (void*)&RS2_CheckpointableTriggers::Create;
    case 439366959: return (void*)&RS2_MultiTimedTrigger::Create;
    case 137446034: return (void*)&RS2_MultiTrigger::Create;
    case 137449756: return (void*)&RS2_SingleTrigger::Create;
    case 137449735: return (void*)&RS2_Trigger_Base::Create;
    case 540050289: return (void*)&Trigger_Gateway::Create;
    case 452986626: return (void*)&RS2_Trigger_Receiver::Create;
    case 137443250: return (void*)&RS2_Trigger_Volume::Create;
    case 2855277206: return (void*)&RS2_Trigger_Volume_Oriented::Create;
    case 439367816: return (void*)&RS2_UniversalTrigger::Create;
    case 452985118: return (void*)&RS2_DamagingVolume::Create;
    case 452986270: return (void*)&RS2_SliceVolume::Create;
    case 452988519: return (void*)&RS2_SliceVolumeFake::Create;
    case 452989133: return (void*)&RS2_SliceVolumeManager::Create;
    case 452986301: return (void*)&RS2_SliceVolumeUpperPart::Create;
    case 288392656: return (void*)&RS2_Dialog::Create;
    case 1295061333: return (void*)&RS2_Hud::Create;
    case 137442810: return (void*)&RS2_Menu::Create;
    case 254831362: return (void*)&RS2_MenuOut::Create;
    case 452986820: return (void*)&RS2_Minimap::Create;
    case 2855289216: return (void*)&RS2_MinimapAreaTrigger::Create;
    case 452987008: return (void*)&RS2_MinimapBeacon::Create;
    case 452986765: return (void*)&RS2_MinimapManager::Create;
    case 452995237: return (void*)&RS2_PathKey::Create;
    case 452995228: return (void*)&RS2_PathManager::Create;
    case 98566324: return (void*)&RS2_Tuto_ObjectWithTooltip::Create;
    case 453000077: return (void*)&RS2_GunTrailManager::Create;
    case 1311770508: return (void*)&RS2_FlickeringLight::Create;
    case 453016159: return (void*)&RS2_SfxFilter::Create;
    case 453014626: return (void*)&RS2_SfxGroup::Create;
    case 456160335: return (void*)&RS2_SfxManager::Create;
    case 234973724: return (void*)&RS2_SafePlaceManager_Dojo::Create;
    case 234975737: return (void*)&RS2_SafePlaceManager_Saloon::Create;
    case 234974976: return (void*)&RS2_SafePlaceManager_Sheriff::Create;
    case 2066760564: return (void*)&RS2_SafePlaceManager_TeleportMap::Create;
    case 234975169: return (void*)&RS2_SafePlace_Shop::Create;
    case 1798309145: return (void*)&RS2_SafePlaceManager::Create;
    case 1798311064: return (void*)&RS2_SafePlaceMissionBoard::Create;
    case 137427573: return (void*)&RS2_SafePlaceTeleporter::Create;
    case 137430189: return (void*)&RS2_SafePlace_Character::Create;
    case 2117095015: return (void*)&RS2_ShopManager::Create;
    case 137368431: return (void*)&RS2_Breakable::Create;
    case 489692072: return (void*)&RS2_Breakable_Directional::Create;
    case 452993792: return (void*)&RS2_Breakable_Fake::Create;
    case 234969803: return (void*)&RS2_Breakable_Manager::Create;
    case 452995151: return (void*)&RS2_Breakable_StateLess::Create;
    case 452999395: return (void*)&RS2_ChestSpawner::Create;
    case 137369306: return (void*)&RS2_PickUp::Create;
    case 137369319: return (void*)&RS2_PickUpManager::Create;
    case 238035421: return (void*)&RS2_PickUpSpawner::Create;
    case 2066763224: return (void*)&RS2_PickUp_Quest::Create;
    case 234965769: return (void*)&RS2_PickUp_Weapon::Create;
    case 456161533: return (void*)&RS2_SoundManager::Create;
    case 234959401: return (void*)&RS2_Actionnable::Create;
    case 452986084: return (void*)&RS2_AppearanceManager::Create;
    case 2855275373: return (void*)&RS2_BackgroundGenerator::Create;
    case 2905645223: return (void*)&RS2_BigDestroyablePrefab::Create;
    case 137430058: return (void*)&RS2_BossVideoTeleporter::Create;
    case 452993834: return (void*)&RS2_Swinger::Create;
    case 321933120: return (void*)&RS2_CheckpointableState::Create;
    case 452993006: return (void*)&RS2_CliffNotifier::Create;
    case 439368153: return (void*)&RS2_DamageReceiver::Create;
    case 452986517: return (void*)&RS2_Elevator::Create;
    case 452988106: return (void*)&RS2_Fence::Create;
    case 452988142: return (void*)&RS2_FenceUP::Create;
    case 452989188: return (void*)&RS2_Halo::Create;
    case 2905616531: return (void*)&RS2_MessageAble::Create;
    case 2117101575: return (void*)&RS2_MissionBoard::Create;
    case 452985285: return (void*)&RS2_Mover::Create;
    case 452996496: return (void*)&RS2_Mover_Light::Create;
    case 187746424: return (void*)&RS2_SlowMotionBullet::Create;
    case 452990426: return (void*)&RS2_Spinner::Create;
    case 452995204: return (void*)&RS2_SwingerShaker::Create;
    case 452994889: return (void*)&RS2_SwingerZ::Create;
    case 2066761509: return (void*)&RS2_SwitchWMP::Create;
    case 452986150: return (void*)&RS2_Timer::Create;
    case 1295077518: return (void*)&RS2_WiideoMgr::Create;
    case 452990135: return (void*)&RS2_Woodman::Create;
    case 2066745019: return (void*)&RS2_SafeLock::Create;
    case 540025899: return (void*)&_RS2_Univers_SCR::Create;
    case 2117098486: return (void*)&RS2_Tutorial::Create;
    case 2117098484: return (void*)&RS2_TutorialManager::Create;
    case 452999155: return (void*)&RS2_Tutorial_Block::Create;
    case 2117098786: return (void*)&RS2_Tutorial_Dodge_Reminder::Create;
    case 2117098784: return (void*)&RS2_Tutorial_Door_Dynamite::Create;
    case 2117099498: return (void*)&RS2_Tutorial_Dummy::Create;
    case 2117099576: return (void*)&RS2_Tutorial_Dummy_Spawner::Create;
    case 2117098782: return (void*)&RS2_Tutorial_HiddenMove::Create;
    case 2117098765: return (void*)&RS2_Tutorial_Move::Create;
    case 2117098798: return (void*)&RS2_Tutorial_Parry_Directional::Create;
    case 137430166: return (void*)&RS2_Tutorial_Power_Earthquake::Create;
    case 2117099760: return (void*)&RS2_Tutorial_Power_FireAndForget::Create;
    case 2117098800: return (void*)&RS2_Tutorial_Power_Lift::Create;
    case 137430246: return (void*)&RS2_Tutorial_Power_Shockwave::Create;
    case 2117098788: return (void*)&RS2_Tutorial_SafeLock::Create;
    case 2117098714: return (void*)&RS2_Tutorial_Slash::Create;
    case 452997850: return (void*)&RS2_Tutorial_Slash_Directional::Create;
    case 2117098790: return (void*)&RS2_Tutorial_Slash_Strong::Create;
    case 2117099416: return (void*)&RS2_Tutorial_Slash_Strong_Bamboo::Create;
    case 2117098796: return (void*)&RS2_Tutorial_Slash_Strong_Reminder::Create;
    case 2117098794: return (void*)&RS2_Tutorial_Switch::Create;
    case 98566471: return (void*)&RS2_Tutorial_Video_Manager::Create;
    case 2684361494: return (void*)&RS2_Camera3rd::Create;
    case 1295225763: return (void*)&RS2_AIGrid::Create;
    case 1295256268: return (void*)&RS2_DebugMenu::Create;
    case 2684354677: return (void*)&Geea_Manager::Create;
    case 2838495341: return (void*)&Geea_Spawner::Create;
    case 2838495258: return (void*)&GEEA_Mover::Create;
    case 154143791: return (void*)&Geea_Repulseur::Create;
    case 154146567: return (void*)&Geea_DBG_StaticMine::Create;
    case 3140485450: return (void*)&RS2_RTCManager::Create;
    case 2855279666: return (void*)&RS2_RTCActivator_Heavy::Create;
    case 452985529: return (void*)&RS2_RTCActivator::Create;
    case 234920420: return (void*)&RS2_PatternGenerator::Create;
    case 1295089793: return (void*)&_LIBS::Create;
    case 472907967: return (void*)0;
    case 2117098779: return (void*)0;
    case 2117098775: return (void*)0;
    case 2117098773: return (void*)0;
    case 2117098777: return (void*)0;
    }
    return 0;
}
// NONMATCHING: 86% same 373 keys; target decision tree has ~50 more compare nodes (423 vs 373 cases), size 11708 vs 10752
extern "C" void* SCR2CPP_pfn_GetModelTrackFunction(long id) {
    switch (id) {
    case 234920427: return (void*)&RS2_PatternGenerator::TRACK_RS2_PatternGenerator_Run;
    case 234920423: return (void*)&RS2_PatternGenerator::TRACK_RS2_PatternGenerator_Init;
    case 98570356: return (void*)&RS2_Tutorial_Dummy::TRACK_RS2_Tutorial_Dummy_WaitForSplashScreenEnd;
    case 238045977: return (void*)&RS2_PickUp_Weapon::TRACK_PickUp_Weapon_Loop;
    case 254831364: return (void*)&RS2_MenuOut::TRACK_MenuOut_Init;
    case 452998587: return (void*)&RS2_SliceVolumeFake::TRACK_SliceVolumeFake_AccessoriesUpdate;
    case 452989335: return (void*)&RS2_SliceVolumeFake::TRACK_SliceVolumeFake_Loop;
    case 540050301: return (void*)&Trigger_Gateway::TRACK_Tck_Init;
    case 540050299: return (void*)&Trigger_Gateway::TRACK_Tck_Run;
    case 321880594: return (void*)&RS2_EnemyEnforcerSupport::TRACK_EnemyEnforcerSupport_State_Protect;
    case 321880598: return (void*)&RS2_EnemyEnforcerSupport::TRACK_EnemyEnforcerSupport_State_Defense;
    case 187729791: return (void*)&RS2_Enemy::TRACK_Enemy_State_DodgeEnemy;
    case 100665545: return (void*)&RS2_Enemy::TRACK_Enemy_Action_Move;
    case 540047497: return (void*)&RS2_SaveManager::TRACK_SaveManager_Save;
    case 540047493: return (void*)&RS2_SaveManager::TRACK_SaveManager_Load;
    case 540047501: return (void*)&RS2_SaveManager::TRACK_SaveManager_EndLoad;
    case 540047499: return (void*)&RS2_SaveManager::TRACK_SaveManager_Delete;
    case 540047491: return (void*)&RS2_SaveManager::TRACK_SaveManager_DBG_Profile;
    case 452985560: return (void*)&RS2_RTCActivator::TRACK_RS2_RTCActivator_Init;
    case 2684361503: return (void*)&RS2_Camera3rd::TRACK_tck_WaitForSetup;
    case 2684368832: return (void*)&RS2_Tutorial_Dummy::TRACK_RS2_Tutorial_Dummy_HiddenMove;
    case 2117099519: return (void*)&RS2_Tutorial_Dummy::TRACK_RS2_Tutorial_Dummy_Init;
    case 2117098700: return (void*)&RS2_Tutorial::TRACK_RS2_Tutorial_Init;
    case 452990433: return (void*)&RS2_Spinner::TRACK_Spinner_Loop;
    case 2905639205: return (void*)&RS2_Actionnable::TRACK_Actionnable_Saving;
    case 3140486320: return (void*)&RS2_SafePlace_Character::TRACK_RS2_SafePlace_Character_Loop;
    case 254817791: return (void*)&RS2_Menu::TRACK_Menu_Playing;
    case 254817789: return (void*)&RS2_Menu::TRACK_Menu_Init;
    case 452986631: return (void*)&RS2_Trigger_Receiver::TRACK_Trigger_Receiver_Loop;
    case 2855276231: return (void*)&RS2_CrossDoor_Simple::TRACK_CrossDoor_Loop;
    case 2855276229: return (void*)&RS2_CrossDoor::TRACK_CrossDoor_Loop;
    case 2855276227: return (void*)&RS2_CrossDoor::TRACK_CrossDoor_Init;
    case 238046265: return (void*)&RS2_BashDoor::TRACK_BashDoor_Init;
    case 238046267: return (void*)&RS2_BashDoor::TRACK_BashDoor_Loop;
    case 187718926: return (void*)&RS2_EnemyNinjaSupport::TRACK_EnemyNinjaSupport_State_Wait;
    case 187718922: return (void*)&RS2_EnemyNinjaSupport::TRACK_EnemyNinjaSupport_State_Defense;
    case 452992349: return (void*)&RS2_Enemy::TRACK_Enemy_State_ImpactEarthquake;
    case 187709403: return (void*)&RS2_Enemy::TRACK_Enemy_Action_GridMove;
    case 100663930: return (void*)&RS2_Enemy::TRACK_Enemy_State_LyingOnGround;
    case 100663928: return (void*)&RS2_Enemy::TRACK_Enemy_State_GetUp;
    case 100663926: return (void*)&RS2_Enemy::TRACK_Enemy_State_ProjectOnGround;
    case 540047507: return (void*)&RS2_SaveManager::TRACK_SaveManager_Error;
    case 154143795: return (void*)&Geea_Repulseur::TRACK_Geea_Repulseur_Update;
    case 154143793: return (void*)&Geea_Repulseur::TRACK_Geea_Repulseur_Init;
    case 2684361505: return (void*)&RS2_Camera3rd::TRACK_tck_Update;
    case 2684361507: return (void*)&RS2_Camera3rd::TRACK_tck_Init;
    case 452999167: return (void*)&RS2_Tutorial_Dummy::TRACK_RS2_Tutorial_Dummy_Block;
    case 2684369402: return (void*)&RS2_Tutorial_Dummy::TRACK_RS2_Tutorial_Dummy_SuperBlock;
    case 2117098719: return (void*)&RS2_Tutorial::TRACK_RS2_Tutorial_Loop;
    case 922788671: return (void*)&_RS2_Univers_SCR::TRACK__RS2_Univers_InitDBG;
    case 1295164216: return (void*)&_RS2_Univers_SCR::TRACK__RS2_Univers_Select;
    case 452985290: return (void*)&RS2_Mover::TRACK_Mover_Loop;
    case 452985288: return (void*)&RS2_Mover::TRACK_Mover_Init;
    case 2684365856: return (void*)&RS2_Breakable::TRACK_Breakable_Loop;
    case 456160361: return (void*)&RS2_SfxGroup::TRACK_SfxGroup_Init;
    case 389094680: return (void*)&RS2_Menu::TRACK_Menu_PadCheckInit;
    case 254817804: return (void*)&RS2_Menu::TRACK_Menu_Pause;
    case 288392665: return (void*)&RS2_Dialog::TRACK_tck_Playing;
    case 288392661: return (void*)&RS2_Dialog::TRACK_tck_Idle;
    case 321883625: return (void*)&RS2_Enemy::TRACK_Enemy_State_ProtectWeaken;
    case 187718664: return (void*)&RS2_Enemy::TRACK_Enemy_State_ImpactShockWave;
    case 187711595: return (void*)&RS2_Enemy::TRACK_Enemy_State_ImpactShotOnGround;
    case 187711587: return (void*)&RS2_Enemy::TRACK_Enemy_Action_RosaceMove;
    case 100664213: return (void*)&RS2_Enemy::TRACK_Enemy_State_Dodge;
    case 100663938: return (void*)&RS2_Enemy::TRACK_Enemy_State_Attack;
    case 100663936: return (void*)&RS2_Enemy::TRACK_Enemy_State_Impact;
    case 187761487: return (void*)&RS2_Input_Wiimote::TRACK_tck_AcquirePad;
    case 2684368875: return (void*)&RS2_Tutorial_Dummy::TRACK_RS2_Tutorial_Dummy_Slash;
    case 452990193: return (void*)&RS2_Woodman::TRACK_Woodman_Loop;
    case 187746428: return (void*)&RS2_SlowMotionBullet::TRACK_tck_Loop;
    case 238035423: return (void*)&RS2_PickUpSpawner::TRACK_PickUpSpawner_Init;
    case 472909591: return (void*)&RS2_PickUp::TRACK_PickUp_Init;
    case 238053918: return (void*)&RS2_SafePlaceManager_Dojo::TRACK_SafePlaceManager_Dojo_Init;
    case 98566326: return (void*)&RS2_Tuto_ObjectWithTooltip::TRACK_Tuto_ObjectWithTooltip_Init;
    case 452997279: return (void*)&RS2_DoorSimple::TRACK_DoorSimple_Loop;
    case 2855278990: return (void*)&RS2_CrossDoor_PullLat::TRACK_CrossDoor_Loop;
    case 1311777629: return (void*)&RS2_EnemyNinjaSupport::TRACK_EnemyNinjaSupport_State_ShootAndRun;
    case 1311777626: return (void*)&RS2_EnemyNinjaSupport::TRACK_EnemyNinjaSupport_State_DodgeBullet;
    case 187718412: return (void*)&RS2_EnemyNinjaTroop::TRACK_EnemyNinjaTroop_State_Defense;
    case 321882829: return (void*)&RS2_EnemyEnforcerOkaji::TRACK_EnemyEnforcerOkaji_State_Defense;
    case 100664499: return (void*)&RS2_Enemy::TRACK_Enemy_State_Idle;
    case 187761494: return (void*)&RS2_PlayerController::TRACK_tck_Loop;
    case 2838495504: return (void*)&Geea_Manager::TRACK_Geea_Manager_Track;
    case 452997564: return (void*)&RS2_Tutorial_Dummy::TRACK_RS2_Tutorial_Dummy_ImpactAdd;
    case 452997285: return (void*)&RS2_Tutorial_Dummy::TRACK_RS2_Tutorial_Dummy_Parry_Directional;
    case 1311787155: return (void*)&RS2_SwitchWMP::TRACK_SwitchWMP_Saving;
    case 452990485: return (void*)&RS2_Fence::TRACK_Fence_FallF;
    case 452989938: return (void*)&RS2_Fence::TRACK_Fence_FallW;
    case 1311788512: return (void*)&RS2_PickUp_Quest::TRACK_PickUp_Quest_Loop;
    case 137369317: return (void*)&RS2_PickUp::TRACK_PickUp_State_Loop;
    case 238053924: return (void*)&RS2_SafePlaceManager_Dojo::TRACK_SafePlaceManager_Dojo_Loop;
    case 456161204: return (void*)&RS2_SfxManager::TRACK_SfxManager_Loop;
    case 254824901: return (void*)&RS2_SingleTrigger::TRACK_RS2_Trigger_Test;
    case 238062362: return (void*)&RS2_WeaponWinchesterFps::TRACK_WeaponWinchesterFps_Init;
    case 238062364: return (void*)&RS2_WeaponShotgunFPS::TRACK_WeaponShotgunFPS_Init;
    case 187709716: return (void*)&RS2_EnemyPositioningManager::TRACK_EPM_TCK_RUN;
    case 187709714: return (void*)&RS2_EnemyPositioningManager::TRACK_EPM_TCK_INIT;
    case 321881746: return (void*)&RS2_EnemyEnforcerHeavy::TRACK_EnemyEnforcerHeavy_State_Protect;
    case 321881750: return (void*)&RS2_EnemyEnforcerHeavy::TRACK_EnemyEnforcerHeavy_State_Defense;
    case 1311777647: return (void*)&RS2_Enemy::TRACK_Enemy_State_ShootAndRun;
    case 100665602: return (void*)&RS2_Enemy::TRACK_Enemy_Action_Shift;
    case 100665600: return (void*)&RS2_Enemy::TRACK_Enemy_Action_Taunt;
    case 472907983: return (void*)&FightSituation::TRACK_FightSituation_Wait;
    case 187731477: return (void*)&RS2_EnemyEnforcerCommander::TRACK_EnemyEnforcerCommander_State_InitDrones;
    case 489692285: return (void*)&RS2_PlrPower_Shockwave::TRACK_PlrPower_Shockwave_Fade;
    case 137370682: return (void*)&RS2_Input_X360::TRACK_tck_AcquirePad;
    case 154146569: return (void*)&Geea_DBG_StaticMine::TRACK_Geea_DBG_StaticMine_Track;
    case 2838495261: return (void*)&GEEA_Mover::TRACK_GEEA_Mover_Idle;
    case 2117099578: return (void*)&RS2_Tutorial_Dummy_Spawner::TRACK_RS2_Tutorial_Dummy_Spawner_Init;
    case 3140486385: return (void*)&RS2_Tutorial_Dummy::TRACK_RS2_Tutorial_Dummy_Shockwave;
    case 452997852: return (void*)&RS2_Tutorial_Dummy::TRACK_RS2_Tutorial_Dummy_Slash_Directional;
    case 452996219: return (void*)&RS2_Tutorial_Dummy::TRACK_RS2_Tutorial_Dummy_Dodge;
    case 90259473: return (void*)&_RS2_Univers_SCR::TRACK__RS2_Univers_Idle;
    case 540025901: return (void*)&_RS2_Univers_SCR::TRACK__RS2_Univers_Init;
    case 1311770315: return (void*)&RS2_SafeLock::TRACK_SafeLock_Init;
    case 1311770313: return (void*)&RS2_SafeLock::TRACK_SafeLock_Loop;
    case 137369336: return (void*)&RS2_PickUpManager::TRACK_PickUpManager_Init;
    case 1295256890: return (void*)&RS2_Menu::TRACK_Menu_MissionBoard;
    case 254824920: return (void*)&RS2_MultiTrigger::TRACK_RS2_Trigger_Test00;
    case 439368218: return (void*)&RS2_BashDoor::TRACK_LoadingDoor_Init_Child;
    case 439368212: return (void*)&RS2_LoadingDoor::TRACK_LoadingDoor_Loop;
    case 439368210: return (void*)&RS2_LoadingDoor::TRACK_LoadingDoor_Init;
    case 2066753185: return (void*)&RS2_EnemyEnforcerSupport::TRACK_EnemyEnforcerSupport_State_Cover;
    case 321882863: return (void*)&RS2_EnemyEnforcerOkaji::TRACK_EnemyEnforcerOkaji_RestoreArmour;
    case 187714903: return (void*)&RS2_Enemy::TRACK_Enemy_State_Defense;
    case 100665087: return (void*)&RS2_Enemy::TRACK_Enemy_State_ProtectBroken;
    case 100664269: return (void*)&RS2_Enemy::TRACK_Enemy_State_Protect;
    case 472907997: return (void*)&FightSituation::TRACK_FightSituation_Activate;
    case 187760987: return (void*)&RS2_PlayerController::TRACK_tck_Init;
    case 187760982: return (void*)&RS2_PlayerController::TRACK_tck_WaitForSetup;
    case 2684363471: return (void*)&RS2_Cam_FPS::TRACK_tck_ControlledCam;
    case 452996225: return (void*)&RS2_Tutorial_Dummy::TRACK_RS2_Tutorial_Dummy_Targetting;
    case 452986165: return (void*)&RS2_Timer::TRACK_Timer_Loop;
    case 452996506: return (void*)&RS2_Mover_Light::TRACK_Mover_Light_Loop;
    case 100665364: return (void*)&RS2_EnemyPuppet::TRACK_EnemyPuppet_State_Wait;
    case 1311777678: return (void*)&RS2_EnemyNinjaTroop::TRACK_EnemyNinjaTroop_State_Vanish;
    case 1311778757: return (void*)&RS2_EnemyJackalSupport_2Guns::TRACK_RS2_EnemyJackalSupport_2Guns_State_Defense;
    case 100677335: return (void*)&RS2_EnemyJackalBossPayne::TRACK_EnemyJackalBossPayne_State_Cinematic;
    case 453017137: return (void*)&RS2_Enemy::TRACK_Enemy_State_DodgeSlash;
    case 2684364840: return (void*)&RS2_Enemy::TRACK_Enemy_State_FinishKill_Synchro;
    case 187709204: return (void*)&RS2_Enemy::TRACK_Enemy_Action_Shoot;
    case 187709202: return (void*)&RS2_Enemy::TRACK_Enemy_Action_Slash;
    case 1311771780: return (void*)&RS2_BarksManager::TRACK_BarksManager_Track_Init;
    case 1311771776: return (void*)&RS2_BarksBank::TRACK_BarksBank_Track_Init;
    case 187714381: return (void*)&FightShootPoint::TRACK_FightShootPoint_InitLocal;
    case 922817018: return (void*)&RS2_Spawner_Player::TRACK_Spawner_Player_Init;
    case 137372341: return (void*)&RS2_ComboNode::TRACK_ComboNode_RenderLinks;
    case 154144426: return (void*)&GEEA_Mover::TRACK_GEEA_Mover_FirstInit;
    case 1295225765: return (void*)&RS2_AIGrid::TRACK_AIGrid_Init;
    case 452996250: return (void*)&RS2_Tutorial_Dummy::TRACK_RS2_Tutorial_Dummy_Death;
    case 452994891: return (void*)&RS2_SwingerZ::TRACK_SwingerZ_Loop;
    case 452989443: return (void*)&RS2_Fence::TRACK_Fence_FallV;
    case 452995153: return (void*)&RS2_Breakable_StateLess::TRACK_Breakable_StateLess_Loop;
    case 3140483708: return (void*)&RS2_SafePlaceTeleporter::TRACK_SafePlaceTeleporter_Loop;
    case 1311785846: return (void*)&RS2_SafePlaceManager_TeleportMap::TRACK_SafePlaceManager_TeleportMap_Loop;
    case 1295226852: return (void*)&RS2_SfxManager::TRACK_SfxManager_Idle;
    case 2684371383: return (void*)&RS2_MenuOut::TRACK_MenuOut_Calibration;
    case 2855277693: return (void*)&RS2_Trigger_Volume_Oriented::TRACK_Trigger_Volume_Oriented_Run;
    case 2855277691: return (void*)&RS2_Trigger_Volume_Oriented::TRACK_Trigger_Volume_Oriented_Init;
    case 321881263: return (void*)&RS2_WeaponGrenade::TRACK_WeaponGrenade_Update;
    case 187719288: return (void*)&RS2_EnemyNinjaHeavy::TRACK_EnemyNinjaHeavy_State_Wait;
    case 90243529: return (void*)&RS2_EnemyManager::TRACK_EnemyManager_State_Init;
    case 2684364849: return (void*)&RS2_Enemy::TRACK_Enemy_State_Combo_Project;
    case 100665379: return (void*)&RS2_Enemy::TRACK_Enemy_State_Falling;
    case 472909655: return (void*)&FightSituation::TRACK_FightSituation_Loop;
    case 452991622: return (void*)&RS2_PlrPower_Shockwave::TRACK_PlrPower_Shockwave_Loop;
    case 137369373: return (void*)&RS2_InputManager::TRACK_InputManager_Loop;
    case 187760746: return (void*)&RS2_Cam_FPS::TRACK_tck_NormalCam;
    case 187760744: return (void*)&RS2_Cam_FPS::TRACK_tck_Init;
    case 100663505: return (void*)&RS2_AutoTracking::TRACK_RS2_AutoTracking_Loop;
    case 2838495310: return (void*)&GEEA_Mover::TRACK_GEEA_Mover_Shoot;
    case 1311771539: return (void*)&RS2_DebugMenu::TRACK_DebugMenu_PageShift;
    case 3140486440: return (void*)&RS2_Tutorial_Dummy::TRACK_RS2_Tutorial_Dummy_FandF;
    case 452996259: return (void*)&RS2_Tutorial_Dummy::TRACK_RS2_Tutorial_Dummy_Parry;
    case 452989194: return (void*)&RS2_Halo::TRACK_Halo_Lower;
    case 452989190: return (void*)&RS2_Halo::TRACK_Halo_Grow;
    case 452991366: return (void*)&RS2_Fence::TRACK_Fence_FadeF;
    case 452988111: return (void*)&RS2_Fence::TRACK_Fence_Init;
    case 2117100985: return (void*)&RS2_SafePlace_Character::TRACK_RS2_SafePlace_Character_Init;
    case 2117096366: return (void*)&RS2_SafePlace_Shop::TRACK_RS2_SafePlace_Shop_Init;
    case 452987019: return (void*)&RS2_MinimapBeacon::TRACK_MinimapBeacon_Init;
    case 1295257212: return (void*)&RS2_Menu::TRACK_Menu_CustomSensibility;
    case 2855278255: return (void*)&RS2_DoorDevice::TRACK_DoorDevice_Init;
    case 187717133: return (void*)&RS2_Enemy::TRACK_Enemy_State_LastStanding;
    case 187707337: return (void*)&RS2_Enemy::TRACK_Enemy_State_DeathLift;
    case 456166163: return (void*)&FakeNpcShadow::TRACK_FakeNpcShadow_Loop;
    case 321882897: return (void*)&FakeNpcShadow::TRACK_FakeNpcShadow_Init;
    case 137369376: return (void*)&RS2_InputManager::TRACK_InputManager_WaitForSetup;
    case 187762113: return (void*)&RS2_Cam_FPS::TRACK_tck_LockedCam;
    case 321927374: return (void*)&LoadingMonitor::TRACK_Control;
    case 1311771561: return (void*)&RS2_DebugMenu::TRACK_DebugMenu_Init;
    case 452993839: return (void*)&RS2_Swinger::TRACK_Swinger_Loop;
    case 3140486191: return (void*)&RS2_BossVideoTeleporter::TRACK_BossVideoTeleporter_Loop;
    case 238039597: return (void*)&RS2_Actionnable::TRACK_Actionnable_Init;
    case 238039595: return (void*)&RS2_Actionnable::TRACK_Actionnable_CheckZDE;
    case 456161560: return (void*)&RS2_SoundManager::TRACK_SoundManager_PageDebug;
    case 453015830: return (void*)&RS2_SoundManager::TRACK_SoundManager_Loop;
    case 453015826: return (void*)&RS2_SoundManager::TRACK_SoundManager_Init;
    case 452988114: return (void*)&RS2_Breakable::TRACK_Breakable_Blink;
    case 2117096369: return (void*)&RS2_ShopManager::TRACK_RS2_ShopManager_Init;
    case 2117100189: return (void*)&RS2_SafePlaceManager::TRACK_RS2_SafePlaceManager_Loop;
    case 1311785881: return (void*)&RS2_SafePlaceManager_TeleportMap::TRACK_SafePlaceManager_TeleportMap_Init;
    case 453000083: return (void*)&RS2_GunTrailManager::TRACK_GunTrailManager_Loop;
    case 452996818: return (void*)&RS2_PathManager::TRACK_PathManager_Init;
    case 452996824: return (void*)&RS2_SliceVolume::TRACK_SliceVolume_Fade;
    case 221258820: return (void*)&RS2_SingleTrigger::TRACK_RS2_Trigger_Test00;
    case 254824713: return (void*)&RS2_Trigger_Base::TRACK_RS2_Trigger_Exec;
    case 2855278260: return (void*)&RS2_DoorDevice::TRACK_DoorDevice_Loop;
    case 2684364343: return (void*)&RS2_Weapon::TRACK_Weapon_State_Loop;
    case 187714149: return (void*)&RS2_Enemy::TRACK_Enemy_Action_Dodge;
    case 120586721: return (void*)&RS2_Enemy::TRACK_Enemy_PreTick;
    case 137364230: return (void*)&RS2_Pawn_Player::TRACK_PawnPlayer_State_Death;
    case 187761046: return (void*)&RS2_Pawn_Player::TRACK_PawnPlayer_State_Init;
    case 2117100999: return (void*)&RS2_Objective::TRACK_RS2_Objective_Wait;
    case 137369399: return (void*)&RS2_Input_PS2::TRACK_tck_WaitForSetup;
    case 137369397: return (void*)&RS2_Input_PS2::TRACK_tck_AcquirePad;
    case 321930109: return (void*)&RS2_LoadingManager::TRACK_RS2_LoadingManager_Track_Init;
    case 452995206: return (void*)&RS2_SwingerShaker::TRACK_SwingerShaker_Loop;
    case 452988139: return (void*)&RS2_Fence::TRACK_Fence_FallH;
    case 452985686: return (void*)&RS2_Breakable::TRACK_Breakable_DoT;
    case 238055923: return (void*)&RS2_SafePlaceManager_Saloon::TRACK_SafePlaceManager_Saloon_Loop;
    case 238055927: return (void*)&RS2_SafePlaceManager_Saloon::TRACK_SafePlaceManager_Saloon_Init;
    case 452986776: return (void*)&RS2_MinimapManager::TRACK_MinimapManager_Init;
    case 452986772: return (void*)&RS2_MinimapManager::TRACK_MinimapManager_Loop;
    case 2117100739: return (void*)&RS2_Menu::TRACK_Menu_Player;
    case 922817085: return (void*)&RS2_Menu::TRACK_Menu_PadCheck;
    case 540026160: return (void*)&RS2_Hud::TRACK_Hud_Dialogs;
    case 254824720: return (void*)&RS2_Trigger_Base::TRACK_RS2_Trigger_Test;
    case 2855276920: return (void*)&RS2_DoorTeleporter::TRACK_DoorTeleporter_Init;
    case 238065451: return (void*)&RS2_Enemy::TRACK_Enemy_State_Grab;
    case 187717155: return (void*)&RS2_Enemy::TRACK_Enemy_State_Interaction_Synchro;
    case 187706828: return (void*)&RS2_Enemy::TRACK_Enemy_State_ImpactLift;
    case 254816845: return (void*)&RS2_Enemy::TRACK_Enemy_State_Inactive;
    case 187706816: return (void*)&RS2_Enemy::TRACK_Enemy_State_Lift;
    case 187715250: return (void*)&RS2_EnemyEnforcerTroop::TRACK_EnemyEnforcerTroop_State_Defense;
    case 187761877: return (void*)&RS2_Targetting_Manager::TRACK_tck_Init;
    case 2838495347: return (void*)&Geea_Spawner::TRACK_Geea_Spawner_Track_Loop;
    case 2838495345: return (void*)&Geea_Spawner::TRACK_Geea_Spawner_Track_Init;
    case 452988147: return (void*)&RS2_FenceUP::TRACK_FenceUP_Fall;
    case 452986527: return (void*)&RS2_Elevator::TRACK_Elevator_Loop;
    case 321933124: return (void*)&RS2_CheckpointableState::TRACK_RS2_CheckpointableState_Track_Init;
    case 238039626: return (void*)&RS2_Actionnable::TRACK_Actionnable_Loop;
    case 1311770510: return (void*)&RS2_FlickeringLight::TRACK_RS2_FlickeringLight_Loop;
    case 452995230: return (void*)&RS2_PathManager::TRACK_PathManager_Loop;
    case 1295256714: return (void*)&RS2_Menu::TRACK_Menu_Shop;
    case 452996853: return (void*)&RS2_SliceVolume::TRACK_SliceVolume_ReturnToPillar;
    case 3140482949: return (void*)&RS2_WeaponGatling::TRACK_WeaponGatling_Loop;
    case 3140482953: return (void*)&RS2_WeaponAuto::TRACK_WeaponAuto_Loop;
    case 137426823: return (void*)&RS2_WeaponAssaultRifle::TRACK_WeaponAssaultRifle_Loop;
    case 100673071: return (void*)&RS2_EnemyNinjaCommander::TRACK_EnemyNinjaCommander_State_Defense;
    case 321881594: return (void*)&RS2_EnemyJackalCommander::TRACK_EnemyJackalCommander_State_Buff;
    case 100667344: return (void*)&RS2_Enemy::TRACK_Enemy_State_DodgeBullet;
    case 187716907: return (void*)&RS2_Enemy::TRACK_Enemy_State_Bumped;
    case 187715278: return (void*)&RS2_Enemy::TRACK_Enemy_Action_Combo;
    case 100666531: return (void*)&RS2_Enemy::TRACK_Enemy_State_CounterAttack;
    case 100665996: return (void*)&RS2_Enemy::TRACK_Enemy_Action_MoveBackAndTaunt;
    case 187709291: return (void*)&RS2_Enemy::TRACK_Enemy_Action_Kick;
    case 100664631: return (void*)&RS2_Enemy::TRACK_Enemy_State_Enter;
    case 100664628: return (void*)&RS2_Enemy::TRACK_Enemy_State_MoveBackFast;
    case 187761889: return (void*)&RS2_Enemy::TRACK_Enemy_State_Wait;
    case 472908094: return (void*)&FightWave::TRACK_FightWave_Activate;
    case 472908092: return (void*)&FightWave::TRACK_FightWave_Wait;
    case 90243317: return (void*)&RS2_Enemy::TRACK_Enemy_State_Move;
    case 137369425: return (void*)&RS2_Input_PS2::TRACK_tck_Loop;
    case 439360157: return (void*)&RS2_Cam_FPS::TRACK_tck_CinematicCam;
    case 321913550: return (void*)&LoadingMonitor::TRACK_Init;
    case 321913539: return (void*)&LoadingMonitor::TRACK_Loop;
    case 1311771342: return (void*)&RS2_DebugMenu::TRACK_DebugMenu_Loop;
    case 98566477: return (void*)&RS2_Tutorial_Video_Manager::TRACK_Tutorial_Video_Manager_Loop;
    case 452990348: return (void*)&RS2_Woodman::TRACK_Woodman_Fade;
    case 452990078: return (void*)&RS2_Fence::TRACK_Fence_Loop;
    case 2905630409: return (void*)&RS2_Actionnable::TRACK_Actionnable_Reset;
    case 1295256730: return (void*)&RS2_SafePlaceMissionBoard::TRACK_SafePlaceMissionBoard_Init;
    case 2855291906: return (void*)&RS2_MinimapAreaTrigger::TRACK_MinimapAreaTrigger_Init;
    case 2684366842: return (void*)&RS2_SliceVolumeUpperPart::TRACK_SliceVolumeUpperPart_PerfectLoop;
    case 254818230: return (void*)&RS2_Trigger_Volume::TRACK_Trigger_Volume_Run;
    case 254818228: return (void*)&RS2_Trigger_Volume::TRACK_Trigger_Volume_Init;
    case 439366965: return (void*)&RS2_MultiTimedTrigger::TRACK_RS2_Trigger_Exec_Else;
    case 187746837: return (void*)&RS2_EnemyShinjiro::TRACK_EnemyShinjiro_State_Protect;
    case 187717738: return (void*)&RS2_EnemyJackalSupport_2Guns::TRACK_EnemyJackalSupport_2Guns_State_Attack;
    case 187761908: return (void*)&RS2_Enemy::TRACK_Enemy_State_Init;
    case 2117099681: return (void*)&RS2_Objective::TRACK_RS2_Objective_Init;
    case 472909742: return (void*)&RS2_MsgManager::TRACK_MsgManager_Update;
    case 154144242: return (void*)&Geea_Manager::TRACK_Geea_Manager_Track_Init;
    case 98566486: return (void*)&RS2_Tutorial_Video_Manager::TRACK_Tutorial_Video_Manager_Init;
    case 238049997: return (void*)&RS2_Breakable_Manager::TRACK_Breakable_Manager_Loop;
    case 238035308: return (void*)&RS2_Breakable::TRACK_Breakable_Init;
    case 453016161: return (void*)&RS2_SfxFilter::TRACK_SfxFilter_Init;
    case 540041717: return (void*)&RS2_MenuOut::TRACK_MenuOut_Rolling;
    case 452989812: return (void*)&RS2_SliceVolumeUpperPart::TRACK_SliceVolumeUpperPart_ShowLoop;
    case 452989809: return (void*)&RS2_SliceVolume::TRACK_SliceVolume_Loop;
    case 1311784858: return (void*)&RS2_WeaponGrenade::TRACK_WeaponGrenade_Init;
    case 187700894: return (void*)&RS2_Weapon::TRACK_Weapon_State_Init;
    case 2855276422: return (void*)&RS2_Pawn_Player::TRACK_PawnPlayer_Main_CrossDoor;
    case 137378718: return (void*)&RS2_Pawn_Player::TRACK_PawnPlayer_Main_DashedLift;
    case 137378712: return (void*)&RS2_Pawn_Player::TRACK_PawnPlayer_Add_Impact;
    case 2684368781: return (void*)&RS2_Tutorial_Dummy::TRACK_RS2_Tutorial_Dummy_Lift;
    case 1295080091: return (void*)&_RS2_Univers_SCR::TRACK__RS2_Univers_Loading;
    case 238050004: return (void*)&RS2_Breakable_Manager::TRACK_Breakable_Manager_Init;
    case 1295256758: return (void*)&RS2_SafePlaceMissionBoard::TRACK_SafePlaceMissionBoard_Loop;
    case 1798310544: return (void*)&RS2_SafePlaceManager::TRACK_SafePlaceManager_Init;
    case 452986847: return (void*)&RS2_Minimap::TRACK_Minimap_Init;
    case 452986292: return (void*)&RS2_SliceVolume::TRACK_SliceVolume_Init;
    case 452996910: return (void*)&RS2_CrossDoor_PullBack::TRACK_CrossDoor_Loop;
    case 452992282: return (void*)&RS2_Enemy::TRACK_Enemy_State_DeathFall;
    case 187718582: return (void*)&RS2_Enemy::TRACK_Enemy_State_DodgeDash;
    case 2855282691: return (void*)&RS2_StatManager::TRACK_StatManager_Init;
    case 452985213: return (void*)&RS2_Quest::TRACK_Quest_Init;
    case 321927736: return (void*)&RS2_LoadingManager::TRACK_RS2_LoadingManager_Track_Running;
    case 321927734: return (void*)&RS2_LoadingManager::TRACK_RS2_LoadingManager_Track_Idle;
    case 2684368794: return (void*)&RS2_Tutorial_Dummy::TRACK_RS2_Tutorial_Dummy_StrongSlash;
    case 100677206: return (void*)&RS2_WiideoMgr::TRACK_WiideoMgr_Fade;
    case 1311786797: return (void*)&RS2_SwitchWMP::TRACK_SwitchWMP_Loop;
    case 1311786792: return (void*)&RS2_SwitchWMP::TRACK_SwitchWMP_Init;
    case 238055185: return (void*)&RS2_SafePlaceManager_Sheriff::TRACK_SafePlaceManager_Sheriff_Loop;
    case 238055189: return (void*)&RS2_SafePlaceManager_Sheriff::TRACK_SafePlaceManager_Sheriff_Init;
    case 452986305: return (void*)&RS2_SliceVolumeUpperPart::TRACK_SliceVolumeUpperPart_Loop;
    case 439367828: return (void*)&RS2_UniversalTrigger::TRACK_UniversalTrigger_Init;
    case 321884378: return (void*)&RS2_EnemyEnforcerOkaji::TRACK_EnemyEnforcerOkaji_State_Idle;
    case 2855282706: return (void*)&RS2_StatManager::TRACK_StatManager_State_Loop;
    case 452985217: return (void*)&RS2_QuestManager::TRACK_QuestManager_Loop;
    case 452992293: return (void*)&RS2_PlrPower_Earthquake::TRACK_PlrPower_Earthquake_Wait;
    case 137378750: return (void*)&RS2_Pawn_Player::TRACK_PawnPlayer_Main_Lifted;
    case 137363781: return (void*)&RS2_Pawn_Player::TRACK_PawnPlayer_State_Loop;
    case 3140486301: return (void*)&RS2_Tutorial_Dummy::TRACK_RS2_Tutorial_Dummy_EarthQuake;
    case 452990142: return (void*)&RS2_Woodman::TRACK_Woodman_Init;
    case 452988507: return (void*)&RS2_Fence::TRACK_Fence_Fade;
    case 452988501: return (void*)&RS2_Fence::TRACK_Fence_Shake;
    case 3140488050: return (void*)&RS2_BackgroundGenerator::TRACK_RS2_BackgroundGenerator_Loop;
    case 3140488048: return (void*)&RS2_BackgroundGenerator::TRACK_RS2_BackgroundGenerator_Init;
    case 2855296871: return (void*)&RS2_Actionnable::TRACK_Actionnable_TechDeskWaitBeforeActivate;
    case 452985510: return (void*)&RS2_Actionnable::TRACK_Actionnable_TimedReset;
    case 238045966: return (void*)&RS2_PickUp_Weapon::TRACK_PickUp_Weapon_Init;
    case 1295254612: return (void*)&RS2_Breakable::TRACK_Breakable_FadeOut;
    case 238043781: return (void*)&RS2_SfxManager::TRACK_SfxManager_Init;
    case 254821019: return (void*)&RS2_MultiTrigger::TRACK_RS2_Trigger_Test;
    case 187718623: return (void*)&RS2_EnemyNinjaTroop::TRACK_EnemyNinjaTroop_State_Wait;
    case 1311783816: return (void*)&RS2_Enemy::TRACK_Enemy_State_Cover;
    case 187715897: return (void*)&RS2_Enemy::TRACK_Enemy_PostTick;
    case 452992314: return (void*)&RS2_PlrPower_Earthquake::TRACK_PlrPower_Earthquake_DealDamage;
    case 137364885: return (void*)&RS2_PlayerController::TRACK_PC_State_Death;
    case 137363801: return (void*)&RS2_PlayerController::TRACK_tck_ClosingIn;
    case 2855296326: return (void*)&RS2_Pawn_Player::TRACK_PawnPlayer_Main_DoorDevice;
    case 154142399: return (void*)&RS2_Cam_FPS::TRACK_tck_DisplayDebug;
    case 238075607: return (void*)&RS2_SaveManager::TRACK_SaveManager_EndSave;
    case 540047481: return (void*)&RS2_SaveManager::TRACK_SaveManager_Check;
    case 540047477: return (void*)&RS2_SaveManager::TRACK_SaveManager_Init;
    case 238075604: return (void*)&RS2_CheckPointMgr::TRACK_CheckPointMgr_Idle;
    case 268436307: return (void*)0;
    case 100663756: return (void*)0;
    case 100668162: return (void*)0;
    case 100674011: return (void*)0;
    case 137370685: return (void*)0;
    case 137378707: return (void*)0;
    case 137378715: return (void*)0;
    case 187719285: return (void*)0;
    case 238062359: return (void*)0;
    case 187761043: return (void*)0;
    case 187761049: return (void*)0;
    case 439367825: return (void*)0;
    case 439358482: return (void*)0;
    case 321927739: return (void*)0;
    case 439366962: return (void*)0;
    case 439368215: return (void*)0;
    case 452985128: return (void*)0;
    case 472908125: return (void*)0;
    case 452993012: return (void*)0;
    case 922794562: return (void*)0;
    case 540021080: return (void*)0;
    case 540037265: return (void*)0;
    case 540047485: return (void*)0;
    case 2117098689: return (void*)0;
    case 2117101586: return (void*)0;
    }
    return 0;
}
