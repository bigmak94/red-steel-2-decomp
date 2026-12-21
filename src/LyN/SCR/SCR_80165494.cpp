// Script API: SCR2CPP module loader (symbol names at lbl_80427978), SCR2CPP wrappers over the loaded module,
// SCR2CPP_InitializeModels (static-init sequence) and the SCR object heap helpers. 0x80165494-0x80165E38. Whole TU.
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                // K3D heap manager (same heap as the other SCR files)
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);   // realloc
extern "C" void fn_800403C4(void* heap, void* p);                        // free
extern "C" void* memset(void* p, int c, unsigned long n);
void SCR_Delete(void* p);

void* SCR_go_Realloc(void* p, unsigned long size) { return fn_800404E8(lbl_804A807C, p, size); }

void SCR_go_Free(void* p) { fn_800403C4(lbl_804A807C, p); }

// SCR2CPP module loader: handle in lbl_8054DF34, the symbol table entries in lbl_8054DF38..58
extern long lbl_8054DF30;                       // loaded flag (result of SCR2CPP_InitializeGame)
extern void* lbl_8054DF34;                      // module handle
extern void* lbl_8054DF38;
extern void* lbl_8054DF3C;
extern void* lbl_8054DF40;
extern void* lbl_8054DF44;
extern void* lbl_8054DF48;
extern void* lbl_8054DF4C;
extern void* lbl_8054DF50;
extern void* lbl_8054DF54;
extern void* lbl_8054DF58;
extern char lbl_804B2768[0x200];                // universe init block
extern char lbl_804B2904[0x40];                 // registration table (fn_80025B18)

extern "C" void* fn_8019A040(char* a);
extern "C" void* fn_8019A044(void* a);
extern "C" void* fn_8019A048(void* a, char* b);
extern "C" const char* fn_8003D028();
extern "C" char* fn_8003C134(char* dst, const char* src);
char* STD_strcat(char* dst, const char* src);
void SCR2CPP_GetModuleFileName(char* buf);
extern "C" long SCR2CPP_InitializeGame();
extern "C" long SCR2CPP_WorCompiled();
extern "C" void fn_80025B18(void* tbl, long key, void* entry);

// The module symbol names are string literals pooled in .rodata at lbl_80427978 (0x110 bytes): pool_data on makes the
// compiler address them all from one base register (r31) like the original.
#pragma push
#pragma pool_data on
extern "C" long fn_801654B8() {
    char sp408[0x400];
    char sp8[0x400];
    if (lbl_8054DF30 != 0) return 1;
    SCR2CPP_GetModuleFileName(sp8);
    if (sp8[0] == 0) return 0;
    fn_8003C134(sp408, fn_8003D028());
    STD_strcat(sp8, ".rso");
    STD_strcat(sp408, sp8);
    void* h = fn_8019A040(sp408);
    lbl_8054DF34 = h;
    if (h != 0) {
        lbl_8054DF38 = fn_8019A048(h, "SCR2CPP_InitializeGame");
        lbl_8054DF3C = fn_8019A048(lbl_8054DF34, "SCR2CPP_WorCompiled");
        lbl_8054DF40 = fn_8019A048(lbl_8054DF34, "SCR2CPP_InitializeModels");
        lbl_8054DF44 = fn_8019A048(lbl_8054DF34, "SCR2CPP_InitializeGlobalLibrary");
        lbl_8054DF48 = fn_8019A048(lbl_8054DF34, "SCR2CPP_DestroyModel");
        lbl_8054DF4C = fn_8019A048(lbl_8054DF34, "SCR2CPP_pfn_GetCreateModelFunction");
        lbl_8054DF50 = fn_8019A048(lbl_8054DF34, "SCR2CPP_pfn_GetModelTrackFunction");
        lbl_8054DF54 = fn_8019A048(lbl_8054DF34, "SCR2CPP_pfn_GetModelRuleFunctions");
        void* t = fn_8019A048(lbl_8054DF34, "SCR2CPP_pfn_GetTriggerFunction");
        lbl_8054DF58 = t;
        if (lbl_8054DF38 && lbl_8054DF3C && lbl_8054DF40 && lbl_8054DF44 && lbl_8054DF4C && lbl_8054DF48 &&
            lbl_8054DF50 && lbl_8054DF54 && t) {
            lbl_8054DF30 = SCR2CPP_InitializeGame();
        }
    }
    if (lbl_8054DF30 == 0 && lbl_8054DF34 != 0) {
        fn_8019A044(lbl_8054DF34);
        lbl_8054DF34 = 0;
    }
    return lbl_8054DF30;
}
#pragma pop

extern "C" long fn_80165678() { return lbl_8054DF30; }

struct SCR2CPP {
    bool b_IsWorldEnabled();
    void AfterLoading();
};

bool SCR2CPP::b_IsWorldEnabled() {
    bool r = lbl_8054DF30 != 0;
    if (r) r = SCR2CPP_WorCompiled() != 0;
    return r;
}

void SCR2CPP::AfterLoading() {
    if (lbl_8054DF30 == 0) return;
    if (lbl_8054DF44 != 0) ((void (*)())lbl_8054DF44)();
    char* u = lbl_804B2768;
    if (*(long*)(u + 0x17C) == 0) {
        char* o = *(char**)(u + 0x24);
        if (o != 0) {
            void* f = *(void**)(o + 0x440);
            if (f != 0) *(long*)(u + 0x17C) = ((long (*)(char*))f)(u);
        }
    }
}

extern "C" long SCR2CPP_InitializeGame() { return 1; }

extern "C" long SCR2CPP_WorCompiled() { return 1; }

struct Damage_LIB { static void StaticInit(); };
struct CheckPoint_LIB { static void StaticInit(); };
struct Message_LIB { static void StaticInit(); };
struct Ingredient_LIB { static void StaticInit(); };
struct Quest_LIB { static void StaticInit(); };
struct LoadingMonitor { static void StaticInit(); };
struct RS2_Actor { static void StaticInit(); };
struct RS2_Actor_Enhanced { static void StaticInit(); };
struct RS2_CheckPointMgr { static void StaticInit(); };
struct RS2_LoadingManager { static void StaticInit(); };
struct RS2_MsgManager { static void StaticInit(); };
struct RS2_Pawn { static void StaticInit(); };
struct RS2_SaveManager { static void StaticInit(); };
struct RS2_Action_Template { static void StaticInit(); };
struct RS2_Action_Actionnable { static void StaticInit(); };
struct RS2_Action_ComboShoot { static void StaticInit(); };
struct RS2_Action_HiddenMove { static void StaticInit(); };
struct RS2_Action_Controlled { static void StaticInit(); };
struct RS2_Action_CounterAttack { static void StaticInit(); };
struct RS2_Action_Counter_Failed { static void StaticInit(); };
struct RS2_Action_CounteredAttack { static void StaticInit(); };
struct RS2_Action_CounteredAttackPushBack { static void StaticInit(); };
struct RS2_Action_Cross_Door { static void StaticInit(); };
struct RS2_Action_Dash_Dazed { static void StaticInit(); };
struct RS2_Action_Dash_Double { static void StaticInit(); };
struct RS2_Action_Dash_Shoot { static void StaticInit(); };
struct RS2_Action_Dash_Slash { static void StaticInit(); };
struct RS2_Action_Death { static void StaticInit(); };
struct RS2_Action_DeathFall { static void StaticInit(); };
struct RS2_Action_Dodge { static void StaticInit(); };
struct RS2_Action_Door_Device { static void StaticInit(); };
struct RS2_Action_DrawGun { static void StaticInit(); };
struct RS2_Action_ExtraLife { static void StaticInit(); };
struct RS2_Action_FKSynchro { static void StaticInit(); };
struct RS2_Action_Fire_And_Forget_Shoot { static void StaticInit(); };
struct RS2_Action_Fire_And_Forget_Target { static void StaticInit(); };
struct RS2_Action_Grabbed { static void StaticInit(); };
struct RS2_Action_Grip_Fall { static void StaticInit(); };
struct RS2_Action_Hitted { static void StaticInit(); };
struct RS2_Action_Ingredient { static void StaticInit(); };
struct RS2_Action_Ingredient_Gun { static void StaticInit(); };
struct RS2_Action_Ingredient_Slash { static void StaticInit(); };
struct RS2_Action_Interaction { static void StaticInit(); };
struct RS2_Action_Jump { static void StaticInit(); };
struct RS2_Action_Scripted { static void StaticInit(); };
struct RS2_Action_Land { static void StaticInit(); };
struct RS2_Action_Obstacle_Cross { static void StaticInit(); };
struct RS2_Action_ParadeSlash { static void StaticInit(); };
struct RS2_Action_Parried { static void StaticInit(); };
struct RS2_Action_Parry { static void StaticInit(); };
struct RS2_Action_PowerSlash { static void StaticInit(); };
struct RS2_Action_Power_Charging { static void StaticInit(); };
struct RS2_Action_Power_Earthquake { static void StaticInit(); };
struct RS2_Action_Power_Lift { static void StaticInit(); };
struct RS2_Action_Power_Shockwave { static void StaticInit(); };
struct RS2_Action_Reloading { static void StaticInit(); };
struct RS2_Action_Sheath { static void StaticInit(); };
struct RS2_Action_ShieldCounter { static void StaticInit(); };
struct RS2_Action_Shoot1 { static void StaticInit(); };
struct RS2_Action_Shoot6 { static void StaticInit(); };
struct RS2_Action_FallClimb { static void StaticInit(); };
struct RS2_Action_Slash2 { static void StaticInit(); };
struct RS2_Action_Slash4 { static void StaticInit(); };
struct RS2_Action_Slash5 { static void StaticInit(); };
struct RS2_Action_Slash6 { static void StaticInit(); };
struct RS2_Action_SlashSpam { static void StaticInit(); };
struct RS2_Action_Slash_Parried { static void StaticInit(); };
struct RS2_Action_Sprint { static void StaticInit(); };
struct RS2_Action_Stab { static void StaticInit(); };
struct RS2_Action_Stunned { static void StaticInit(); };
struct RS2_Action_Synchro { static void StaticInit(); };
struct RS2_Action_WaitGun { static void StaticInit(); };
struct RS2_Action_WaitKatana { static void StaticInit(); };
struct RS2_Action_WaitNeutral { static void StaticInit(); };
struct RS2_AutoTracking { static void StaticInit(); };
struct RS2_Cam_FPS { static void StaticInit(); };
struct RS2_ComboNode { static void StaticInit(); };
struct RS2_InputManager { static void StaticInit(); };
struct RS2_Input_Base { static void StaticInit(); };
struct RS2_Input_PS2 { static void StaticInit(); };
struct RS2_Input_Wiimote { static void StaticInit(); };
struct RS2_Input_X360 { static void StaticInit(); };
struct RS2_InventoryManager { static void StaticInit(); };
struct RS2_Objective { static void StaticInit(); };
struct RS2_PlrPower_Shockwave { static void StaticInit(); };
struct RS2_Pawn_Player { static void StaticInit(); };
struct RS2_PlayerController { static void StaticInit(); };
struct RS2_PlrPower_Earthquake { static void StaticInit(); };
struct RS2_Quest { static void StaticInit(); };
struct RS2_QuestManager { static void StaticInit(); };
struct RS2_Quest_Special_Challenge { static void StaticInit(); };
struct RS2_RestartPoint { static void StaticInit(); };
struct RS2_Spawner_Player { static void StaticInit(); };
struct RS2_StatManager { static void StaticInit(); };
struct RS2_Targetting_Manager { static void StaticInit(); };
struct RS2_Shockwave { static void StaticInit(); };
struct RS2_EnemyEnforcerCommander { static void StaticInit(); };
struct RS2_EnemyEnforcerTank { static void StaticInit(); };
struct RS2_EnemyJackalTank { static void StaticInit(); };
struct FightCoverPoint { static void StaticInit(); };
struct FightShootPoint { static void StaticInit(); };
struct FightSituation { static void StaticInit(); };
struct FightSpawnPoint { static void StaticInit(); };
struct FightWave { static void StaticInit(); };
struct RS2_FightsBoard { static void StaticInit(); };
struct RS2_EnemySword { static void StaticInit(); };
struct FakeNpcShadow { static void StaticInit(); };
struct RS2_BarksBank { static void StaticInit(); };
struct RS2_BarksManager { static void StaticInit(); };
struct RS2_Enemy { static void StaticInit(); };
struct RS2_EnemyEnforcerOkaji { static void StaticInit(); };
struct RS2_EnemyEnforcerHeavy { static void StaticInit(); };
struct RS2_EnemyEnforcerSupport { static void StaticInit(); };
struct RS2_EnemyEnforcerTroop { static void StaticInit(); };
struct RS2_EnemyJackalBossPayne { static void StaticInit(); };
struct RS2_EnemyJackalCommander { static void StaticInit(); };
struct RS2_EnemyJackalHeavy { static void StaticInit(); };
struct RS2_EnemyJackalSupport_2Guns { static void StaticInit(); };
struct RS2_EnemyJackalTrooper { static void StaticInit(); };
struct RS2_EnemyManager { static void StaticInit(); };
struct RS2_EnemyNinjaCommander { static void StaticInit(); };
struct RS2_EnemyNinjaHeavy { static void StaticInit(); };
struct RS2_EnemyNinjaSupport { static void StaticInit(); };
struct RS2_EnemyNinjaTank { static void StaticInit(); };
struct RS2_EnemyNinjaTroop { static void StaticInit(); };
struct RS2_EnemyPositioningManager { static void StaticInit(); };
struct RS2_EnemyPuppet { static void StaticInit(); };
struct RS2_EnemyShinjiro { static void StaticInit(); };
struct RS2_EnemyShinjiroLight { static void StaticInit(); };
struct RS2_Weapon { static void StaticInit(); };
struct RS2_WeaponAssaultRifle { static void StaticInit(); };
struct RS2_WeaponAuto { static void StaticInit(); };
struct RS2_WeaponGatling { static void StaticInit(); };
struct RS2_WeaponGrenade { static void StaticInit(); };
struct RS2_WeaponMagnumFps { static void StaticInit(); };
struct RS2_WeaponPayneGun { static void StaticInit(); };
struct RS2_WeaponShotgunFPS { static void StaticInit(); };
struct RS2_WeaponTommyGunFps { static void StaticInit(); };
struct RS2_WeaponWinchesterFps { static void StaticInit(); };
struct RS2_BashDoor { static void StaticInit(); };
struct RS2_CrossDoor { static void StaticInit(); };
struct RS2_CrossDoor_PullBack { static void StaticInit(); };
struct RS2_CrossDoor_PullLat { static void StaticInit(); };
struct RS2_CrossDoor_Simple { static void StaticInit(); };
struct RS2_DoorDevice { static void StaticInit(); };
struct RS2_DoorSimple { static void StaticInit(); };
struct RS2_DoorTeleporter { static void StaticInit(); };
struct RS2_LoadingDoor { static void StaticInit(); };
struct RS2_CheckpointableTriggers { static void StaticInit(); };
struct RS2_MultiTimedTrigger { static void StaticInit(); };
struct RS2_MultiTrigger { static void StaticInit(); };
struct RS2_SingleTrigger { static void StaticInit(); };
struct RS2_Trigger_Base { static void StaticInit(); };
struct Trigger_Gateway { static void StaticInit(); };
struct RS2_Trigger_Receiver { static void StaticInit(); };
struct RS2_Trigger_Volume { static void StaticInit(); };
struct RS2_Trigger_Volume_Oriented { static void StaticInit(); };
struct RS2_UniversalTrigger { static void StaticInit(); };
struct RS2_DamagingVolume { static void StaticInit(); };
struct RS2_SliceVolume { static void StaticInit(); };
struct RS2_SliceVolumeFake { static void StaticInit(); };
struct RS2_SliceVolumeManager { static void StaticInit(); };
struct RS2_SliceVolumeUpperPart { static void StaticInit(); };
struct RS2_Dialog { static void StaticInit(); };
struct RS2_Hud { static void StaticInit(); };
struct RS2_Menu { static void StaticInit(); };
struct RS2_MenuOut { static void StaticInit(); };
struct RS2_Minimap { static void StaticInit(); };
struct RS2_MinimapAreaTrigger { static void StaticInit(); };
struct RS2_MinimapBeacon { static void StaticInit(); };
struct RS2_MinimapManager { static void StaticInit(); };
struct RS2_PathKey { static void StaticInit(); };
struct RS2_PathManager { static void StaticInit(); };
struct RS2_Tuto_ObjectWithTooltip { static void StaticInit(); };
struct RS2_GunTrailManager { static void StaticInit(); };
struct RS2_FlickeringLight { static void StaticInit(); };
struct RS2_SfxFilter { static void StaticInit(); };
struct RS2_SfxGroup { static void StaticInit(); };
struct RS2_SfxManager { static void StaticInit(); };
struct RS2_SafePlaceManager_Dojo { static void StaticInit(); };
struct RS2_SafePlaceManager_Saloon { static void StaticInit(); };
struct RS2_SafePlaceManager_Sheriff { static void StaticInit(); };
struct RS2_SafePlaceManager_TeleportMap { static void StaticInit(); };
struct RS2_SafePlace_Shop { static void StaticInit(); };
struct RS2_SafePlaceManager { static void StaticInit(); };
struct RS2_SafePlaceMissionBoard { static void StaticInit(); };
struct RS2_SafePlaceTeleporter { static void StaticInit(); };
struct RS2_SafePlace_Character { static void StaticInit(); };
struct RS2_ShopManager { static void StaticInit(); };
struct RS2_Breakable { static void StaticInit(); };
struct RS2_Breakable_Directional { static void StaticInit(); };
struct RS2_Breakable_Fake { static void StaticInit(); };
struct RS2_Breakable_Manager { static void StaticInit(); };
struct RS2_Breakable_StateLess { static void StaticInit(); };
struct RS2_ChestSpawner { static void StaticInit(); };
struct RS2_PickUp { static void StaticInit(); };
struct RS2_PickUpManager { static void StaticInit(); };
struct RS2_PickUpSpawner { static void StaticInit(); };
struct RS2_PickUp_Quest { static void StaticInit(); };
struct RS2_PickUp_Weapon { static void StaticInit(); };
struct RS2_SoundManager { static void StaticInit(); };
struct RS2_Actionnable { static void StaticInit(); };
struct RS2_AppearanceManager { static void StaticInit(); };
struct RS2_BackgroundGenerator { static void StaticInit(); };
struct RS2_BigDestroyablePrefab { static void StaticInit(); };
struct RS2_BossVideoTeleporter { static void StaticInit(); };
struct RS2_Swinger { static void StaticInit(); };
struct RS2_CheckpointableState { static void StaticInit(); };
struct RS2_CliffNotifier { static void StaticInit(); };
struct RS2_DamageReceiver { static void StaticInit(); };
struct RS2_Elevator { static void StaticInit(); };
struct RS2_Fence { static void StaticInit(); };
struct RS2_FenceUP { static void StaticInit(); };
struct RS2_Halo { static void StaticInit(); };
struct RS2_MessageAble { static void StaticInit(); };
struct RS2_MissionBoard { static void StaticInit(); };
struct RS2_Mover { static void StaticInit(); };
struct RS2_Mover_Light { static void StaticInit(); };
struct RS2_SlowMotionBullet { static void StaticInit(); };
struct RS2_Spinner { static void StaticInit(); };
struct RS2_SwingerShaker { static void StaticInit(); };
struct RS2_SwingerZ { static void StaticInit(); };
struct RS2_SwitchWMP { static void StaticInit(); };
struct RS2_Timer { static void StaticInit(); };
struct RS2_WiideoMgr { static void StaticInit(); };
struct RS2_Woodman { static void StaticInit(); };
struct RS2_SafeLock { static void StaticInit(); };
struct _RS2_Univers_SCR { static void StaticInit(); };
struct RS2_Tutorial { static void StaticInit(); };
struct RS2_TutorialManager { static void StaticInit(); };
struct RS2_Tutorial_Block { static void StaticInit(); };
struct RS2_Tutorial_Dodge { static void StaticInit(); };
struct RS2_Tutorial_Dodge_Reminder { static void StaticInit(); };
struct RS2_Tutorial_Door_Dynamite { static void StaticInit(); };
struct RS2_Tutorial_Dummy { static void StaticInit(); };
struct RS2_Tutorial_Dummy_Spawner { static void StaticInit(); };
struct RS2_Tutorial_HiddenMove { static void StaticInit(); };
struct RS2_Tutorial_MissionBoard { static void StaticInit(); };
struct RS2_Tutorial_Move { static void StaticInit(); };
struct RS2_Tutorial_Parry { static void StaticInit(); };
struct RS2_Tutorial_Parry_Directional { static void StaticInit(); };
struct RS2_Tutorial_Power_Earthquake { static void StaticInit(); };
struct RS2_Tutorial_Power_FireAndForget { static void StaticInit(); };
struct RS2_Tutorial_Power_Lift { static void StaticInit(); };
struct RS2_Tutorial_Power_Shockwave { static void StaticInit(); };
struct RS2_Tutorial_SafeLock { static void StaticInit(); };
struct RS2_Tutorial_Shoot { static void StaticInit(); };
struct RS2_Tutorial_Shop_Dojo { static void StaticInit(); };
struct RS2_Tutorial_Slash { static void StaticInit(); };
struct RS2_Tutorial_Slash_Directional { static void StaticInit(); };
struct RS2_Tutorial_Slash_Strong { static void StaticInit(); };
struct RS2_Tutorial_Slash_Strong_Bamboo { static void StaticInit(); };
struct RS2_Tutorial_Slash_Strong_Reminder { static void StaticInit(); };
struct RS2_Tutorial_Switch { static void StaticInit(); };
struct RS2_Tutorial_Video_Manager { static void StaticInit(); };
struct RS2_Camera3rd { static void StaticInit(); };
struct RS2_AIGrid { static void StaticInit(); };
struct RS2_DebugMenu { static void StaticInit(); };
struct Geea_Manager { static void StaticInit(); };
struct Geea_Spawner { static void StaticInit(); };
struct GEEA_Mover { static void StaticInit(); };
struct Geea_Repulseur { static void StaticInit(); };
struct Geea_DBG_StaticMine { static void StaticInit(); };
struct RS2_RTCManager { static void StaticInit(); };
struct RS2_RTCActivator_Heavy { static void StaticInit(); };
struct RS2_RTCActivator { static void StaticInit(); };
struct RS2_PatternGenerator { static void StaticInit(); };
struct _LIBS { static void StaticInit(); };
void SingletonAccessors_StaticInit();
void Utilities_StaticInit();
void LD_LIB_StaticInit();
void SlowMotion_Lib_StaticInit();
void Debug_Lib_StaticInit();
void Global_LIB_StaticInit();
void Universe_LIB_StaticInit();
void AnimCallbacks_LIB_StaticInit();
void TRIGGER_TEST_LIB_StaticInit();
void TRIGGER_EXEC_LIB_StaticInit();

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

void SCR_Delete(void* p);
extern "C" void SCR2CPP_DestroyModel(void* p) { SCR_Delete(p); }

// The four SCR2CPP module-slot wrappers below (fn_801657A4, fn_801657C4, fn_801657E4, fn_80165808) have the
// same logic as the target (null-slot test, tail call through the slot with bctr). The target has no blr after
// the bctr (its 28/32-byte size), ours emits an extra blr there, so each is 4 bytes longer. Four attempts with
// other layouts (ternary, local pointer, inverted test, void prototype) did not remove it.
// The target's dead blr words are the 4-byte fn_801657C0 / fn_801657E0 / fn_80165804 / fn_80165824 (no references).
// NONMATCHING: 85.7% tail call through module slot: extra blr after bctr (target has none)
extern "C" long fn_801657A4() {
    if (lbl_8054DF4C == 0) return 0;
    return ((long (*)())lbl_8054DF4C)();
}

// Not a real function: the dead blr ending fn_801657A4 (symbols.txt split).
extern "C" void fn_801657C0() {}

// NONMATCHING: 85.7% tail call through module slot: extra blr after bctr (target has none)
extern "C" long fn_801657C4() {
    if (lbl_8054DF50 == 0) return 0;
    return ((long (*)())lbl_8054DF50)();
}

// Not a real function: the dead blr ending fn_801657C4 (symbols.txt split).
extern "C" void fn_801657E0() {}

// NONMATCHING: 87.5% tail call through module slot with arg truncation: extra blr after bctr (target has none)
extern "C" long fn_801657E4(long a, unsigned long b) {
    if (lbl_8054DF54 == 0) return 0;
    return ((long (*)(long, unsigned short))lbl_8054DF54)(a, (unsigned short)b);
}

// Not a real function: the dead blr ending fn_801657E4 (symbols.txt split).
extern "C" void fn_80165804() {}

// NONMATCHING: 85.7% tail call through module slot: extra blr after bctr (target has none)
extern "C" long fn_80165808() {
    if (lbl_8054DF58 == 0) return 0;
    return ((long (*)())lbl_8054DF58)();
}

// Not a real function: the dead blr ending fn_80165808 (symbols.txt split).
extern "C" void fn_80165824() {}

struct SCR_Reg3 { void (*fn)(); long key; long pad; };   // 12-byte entry: fn, key, zero word

extern "C" void fn_80165EE4();
extern "C" void fn_80166064();
extern "C" void fn_8016618C();
extern "C" void fn_80166294();
extern "C" void fn_80166384();
extern "C" void fn_80166468();
extern "C" void fn_801665E0();
extern "C" void fn_8016677C();
extern "C" void fn_80166938();
extern "C" void fn_80166AD0();
extern "C" void fn_80166C04();
extern "C" void fn_80166D38();
extern "C" void fn_80166E6C();
extern "C" void fn_80166FA0();
extern "C" void fn_80167090();
extern "C" void fn_801671E4();
extern "C" void fn_801672DC();
extern "C" void fn_8016742C();
extern "C" void fn_8016753C();
extern "C" void fn_80167744();
extern "C" void fn_801678C8();
extern "C" void fn_801679F0();
extern "C" void fn_80167B70();
extern "C" void fn_80167D48();
extern "C" void fn_80167E28();
extern "C" void fn_80167F04();
extern "C" void fn_80167FCC();
extern "C" void fn_801680FC();
extern "C" void fn_801682D8();

extern "C" void fn_80165828(void* arg0) {
#define SCR_ID(a) (*(unsigned short*)((char*)(a) + 0xA))
    SCR_Reg3 e0;
    SCR_Reg3 e1;
    SCR_Reg3 e2;
    SCR_Reg3 e3;
    SCR_Reg3 e4;
    SCR_Reg3 e5;
    SCR_Reg3 e6;
    SCR_Reg3 e7;
    SCR_Reg3 e8;
    SCR_Reg3 e9;
    SCR_Reg3 e10;
    SCR_Reg3 e11;
    SCR_Reg3 e12;
    SCR_Reg3 e13;
    SCR_Reg3 e14;
    SCR_Reg3 e15;
    SCR_Reg3 e16;
    SCR_Reg3 e17;
    SCR_Reg3 e18;
    SCR_Reg3 e19;
    SCR_Reg3 e20;
    SCR_Reg3 e21;
    SCR_Reg3 e22;
    SCR_Reg3 e23;
    SCR_Reg3 e24;
    SCR_Reg3 e25;
    SCR_Reg3 e26;
    SCR_Reg3 e27;
    SCR_Reg3 e28;
    memset(&e0, 0, 12);
    e0.fn = fn_80166064;
    e0.key = (long)SCR_ID(arg0) + 0x10000;
    fn_80025B18(lbl_804B2904, e0.key, &e0);
    memset(&e1, 0, 12);
    e1.fn = fn_80166294;
    e1.key = (long)SCR_ID(arg0) + 0x20000;
    fn_80025B18(lbl_804B2904, e1.key, &e1);
    memset(&e2, 0, 12);
    e2.fn = fn_8016618C;
    e2.key = (long)SCR_ID(arg0) + 0x30000;
    fn_80025B18(lbl_804B2904, e2.key, &e2);
    memset(&e3, 0, 12);
    e3.fn = fn_80166384;
    e3.key = (long)SCR_ID(arg0) + 0x40000;
    fn_80025B18(lbl_804B2904, e3.key, &e3);
    memset(&e4, 0, 12);
    e4.fn = fn_80166468;
    e4.key = (long)SCR_ID(arg0) + 0x50000;
    fn_80025B18(lbl_804B2904, e4.key, &e4);
    memset(&e5, 0, 12);
    e5.fn = fn_8016677C;
    e5.key = (long)SCR_ID(arg0) + 0x60000;
    fn_80025B18(lbl_804B2904, e5.key, &e5);
    memset(&e6, 0, 12);
    e6.fn = fn_801671E4;
    e6.key = (long)SCR_ID(arg0) + 0x70000;
    fn_80025B18(lbl_804B2904, e6.key, &e6);
    memset(&e7, 0, 12);
    e7.fn = fn_80165EE4;
    e7.key = (long)SCR_ID(arg0) + 0x80000;
    fn_80025B18(lbl_804B2904, e7.key, &e7);
    memset(&e8, 0, 12);
    e8.fn = fn_80166938;
    e8.key = (long)SCR_ID(arg0) + 0x90000;
    fn_80025B18(lbl_804B2904, e8.key, &e8);
    memset(&e9, 0, 12);
    e9.fn = fn_80166AD0;
    e9.key = (long)SCR_ID(arg0) + 0xA0000;
    fn_80025B18(lbl_804B2904, e9.key, &e9);
    memset(&e10, 0, 12);
    e10.fn = fn_80166D38;
    e10.key = (long)SCR_ID(arg0) + 0xB0000;
    fn_80025B18(lbl_804B2904, e10.key, &e10);
    memset(&e11, 0, 12);
    e11.fn = fn_80166C04;
    e11.key = (long)SCR_ID(arg0) + 0xC0000;
    fn_80025B18(lbl_804B2904, e11.key, &e11);
    memset(&e12, 0, 12);
    e12.fn = fn_80166E6C;
    e12.key = (long)SCR_ID(arg0) + 0xD0000;
    fn_80025B18(lbl_804B2904, e12.key, &e12);
    memset(&e13, 0, 12);
    e13.fn = fn_80166FA0;
    e13.key = (long)SCR_ID(arg0) + 0xE0000;
    fn_80025B18(lbl_804B2904, e13.key, &e13);
    memset(&e14, 0, 12);
    e14.fn = fn_80167090;
    e14.key = (long)SCR_ID(arg0) + 0xF0000;
    fn_80025B18(lbl_804B2904, e14.key, &e14);
    memset(&e15, 0, 12);
    e15.fn = fn_801672DC;
    e15.key = (long)SCR_ID(arg0) + 0x100000;
    fn_80025B18(lbl_804B2904, e15.key, &e15);
    memset(&e16, 0, 12);
    e16.fn = fn_8016742C;
    e16.key = (long)SCR_ID(arg0) + 0x110000;
    fn_80025B18(lbl_804B2904, e16.key, &e16);
    memset(&e17, 0, 12);
    e17.fn = fn_8016753C;
    e17.key = (long)SCR_ID(arg0) + 0x120000;
    fn_80025B18(lbl_804B2904, e17.key, &e17);
    memset(&e18, 0, 12);
    e18.fn = fn_80167744;
    e18.key = (long)SCR_ID(arg0) + 0x130000;
    fn_80025B18(lbl_804B2904, e18.key, &e18);
    memset(&e19, 0, 12);
    e19.fn = fn_801678C8;
    e19.key = (long)SCR_ID(arg0) + 0x140000;
    fn_80025B18(lbl_804B2904, e19.key, &e19);
    memset(&e20, 0, 12);
    e20.fn = fn_801679F0;
    e20.key = (long)SCR_ID(arg0) + 0x150000;
    fn_80025B18(lbl_804B2904, e20.key, &e20);
    memset(&e21, 0, 12);
    e21.fn = fn_80167B70;
    e21.key = (long)SCR_ID(arg0) + 0x160000;
    fn_80025B18(lbl_804B2904, e21.key, &e21);
    memset(&e22, 0, 12);
    e22.fn = fn_80167D48;
    e22.key = (long)SCR_ID(arg0) + 0x170000;
    fn_80025B18(lbl_804B2904, e22.key, &e22);
    memset(&e23, 0, 12);
    e23.fn = fn_80167E28;
    e23.key = (long)SCR_ID(arg0) + 0x180000;
    fn_80025B18(lbl_804B2904, e23.key, &e23);
    memset(&e24, 0, 12);
    e24.fn = fn_80167F04;
    e24.key = (long)SCR_ID(arg0) + 0x190000;
    fn_80025B18(lbl_804B2904, e24.key, &e24);
    memset(&e25, 0, 12);
    e25.fn = fn_801665E0;
    e25.key = (long)SCR_ID(arg0) + 0x1A0000;
    fn_80025B18(lbl_804B2904, e25.key, &e25);
    memset(&e26, 0, 12);
    e26.fn = fn_80167FCC;
    e26.key = (long)SCR_ID(arg0) + 0x1B0000;
    fn_80025B18(lbl_804B2904, e26.key, &e26);
    memset(&e27, 0, 12);
    e27.fn = fn_801680FC;
    e27.key = (long)SCR_ID(arg0) + 0x1C0000;
    fn_80025B18(lbl_804B2904, e27.key, &e27);
    memset(&e28, 0, 12);
    e28.fn = fn_801682D8;
    e28.key = (long)SCR_ID(arg0) + 0x640000;
    fn_80025B18(lbl_804B2904, e28.key, &e28);
#undef SCR_ID
}
