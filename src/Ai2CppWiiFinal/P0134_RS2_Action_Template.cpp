#include "ai2cpp/scr2cpp.h"

struct ViD_tt_Stock_;
int STD_strcmp(const char* s1, const char* s2);

typedef long (*P0134_TriggerFn)(void*, ViD_tt_Stock_&);

// Trigger handlers of other classes (declared only; defined in their own translation units).
long TRIGGER_Callback_100(void*, ViD_tt_Stock_&);
long TRIGGER_Callback_1000(void*, ViD_tt_Stock_&);
long TRIGGER_Callback_101(void*, ViD_tt_Stock_&);
long TRIGGER_Callback_110(void*, ViD_tt_Stock_&);
long TRIGGER_Callback_200(void*, ViD_tt_Stock_&);
long TRIGGER_TExec_ActivatePortal(void*, ViD_tt_Stock_&);
long TRIGGER_TExec_Destroy(void*, ViD_tt_Stock_&);
long TRIGGER_TExec_FlushLevel(void*, ViD_tt_Stock_&);
long TRIGGER_TExec_GameFinished(void*, ViD_tt_Stock_&);
long TRIGGER_TExec_GaoControlFlagSet(void*, ViD_tt_Stock_&);
long TRIGGER_TExec_LoadWorld(void*, ViD_tt_Stock_&);
long TRIGGER_TExec_MdfActive(void*, ViD_tt_Stock_&);
long TRIGGER_TExec_MergeActionKits(void*, ViD_tt_Stock_&);
long TRIGGER_TExec_MultiMdfActive(void*, ViD_tt_Stock_&);
long TRIGGER_TExec_MultiObjActive(void*, ViD_tt_Stock_&);
long TRIGGER_TExec_MultiObjActiveAndRender(void*, ViD_tt_Stock_&);
long TRIGGER_TExec_MultiObjRender(void*, ViD_tt_Stock_&);
long TRIGGER_TExec_ObjActive(void*, ViD_tt_Stock_&);
long TRIGGER_TExec_ObjGRPActive(void*, ViD_tt_Stock_&);
long TRIGGER_TExec_ObjGRPRender(void*, ViD_tt_Stock_&);
long TRIGGER_TExec_ObjRender(void*, ViD_tt_Stock_&);
long TRIGGER_TExec_PlayIngameVideo(void*, ViD_tt_Stock_&);
long TRIGGER_TExec_PlayIntroVideo(void*, ViD_tt_Stock_&);
long TRIGGER_TExec_PlayLoopVideo(void*, ViD_tt_Stock_&);
long TRIGGER_TExec_PlayRodeoVideo(void*, ViD_tt_Stock_&);
long TRIGGER_TExec_PreLoadGroupWiideo(void*, ViD_tt_Stock_&);
long TRIGGER_TExec_PreLoadGroupWithStartPoint(void*, ViD_tt_Stock_&);
long TRIGGER_TExec_PreloadBink(void*, ViD_tt_Stock_&);
long TRIGGER_TExec_ResetEvent(void*, ViD_tt_Stock_&);
long TRIGGER_TExec_RumbleOnWiimote(void*, ViD_tt_Stock_&);
long TRIGGER_TExec_StopAllVideos(void*, ViD_tt_Stock_&);
long TRIGGER_TExec_Teleport(void*, ViD_tt_Stock_&);
long TRIGGER_TTest_ActorPlayedPivotInBV(void*, ViD_tt_Stock_&);
long TRIGGER_TTest_CustomBitInBV(void*, ViD_tt_Stock_&);
long TRIGGER_TTest_False(void*, ViD_tt_Stock_&);
long TRIGGER_TTest_JoyButtonJustPressed(void*, ViD_tt_Stock_&);
long TRIGGER_TTest_JoyButtonPressed(void*, ViD_tt_Stock_&);
long TRIGGER_TTest_KeyPressed(void*, ViD_tt_Stock_&);
long TRIGGER_TTest_KindOfObjInBV(void*, ViD_tt_Stock_&);
long TRIGGER_TTest_MainActor(void*, ViD_tt_Stock_&);
long TRIGGER_TTest_OBJ_CustomBits(void*, ViD_tt_Stock_&);
long TRIGGER_TTest_ObjIsOnScreen(void*, ViD_tt_Stock_&);
long TRIGGER_TTest_ObjectActive(void*, ViD_tt_Stock_&);
long TRIGGER_TTest_PivotInBV(void*, ViD_tt_Stock_&);
long TRIGGER_TTest_True(void*, ViD_tt_Stock_&);
class RS2_LoadingDoor_libs {
public:
    static long TRIGGER_CB_LoadingDoor_Gateway(void*, ViD_tt_Stock_&);
    static long TRIGGER_LoadDoor_InitCB(void*, ViD_tt_Stock_&);
    static long TRIGGER_LoadingDoor_Reset(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_LoadingDoor_SetLoadingActive(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_NotifyDluLoading(void*, ViD_tt_Stock_&);
};
class RS2_PathManager_libs {
public:
    static long TRIGGER_PathManager_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_PathManager_OnDestroy(void*, ViD_tt_Stock_&);
    static long TRIGGER_T_PathManager_ObjectifHideWay(void*, ViD_tt_Stock_&);
    static long TRIGGER_T_PathManager_ObjectifShowWay(void*, ViD_tt_Stock_&);
};
class RS2_AIGrid_libs {
public:
    static long TRIGGER_AIGrid_FirstInit(void*, ViD_tt_Stock_&);
};
class RS2_Tutorial_Dummy_libs {
public:
    static long TRIGGER_Tutorial_Dummy_OnDestroy(void*, ViD_tt_Stock_&);
};
class RS2_SafePlace_Character_libs {
public:
    static long TRIGGER_SafePlace_Character_FirstInit(void*, ViD_tt_Stock_&);
};
class RS2_MissionBoard_libs {
public:
    static long TRIGGER_RS2_MissionBoard_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_RS2_MissionBoard_OnDestroy(void*, ViD_tt_Stock_&);
};
class RS2_Objective_libs {
public:
    static long TRIGGER_Objective_OnDestroy(void*, ViD_tt_Stock_&);
    static long TRIGGER_RS2_Objective_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Objective_Complete(void*, ViD_tt_Stock_&);
};
class RS2_TutorialManager_libs {
public:
    static long TRIGGER_RS2_TutorialManager_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_LoadTrainingDummy(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_ResetTutorial(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_UnlockTutorial(void*, ViD_tt_Stock_&);
};
class RS2_Tutorial_libs {
public:
    static long TRIGGER_RS2_Tutorial_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_Tutorial_OnDestroy(void*, ViD_tt_Stock_&);
};
class RS2_SafePlaceManager_Dojo_libs {
public:
    static long TRIGGER_SafePlaceManager_Dojo_OnDestroy(void*, ViD_tt_Stock_&);
};
class RS2_SafePlace_Shop_libs {
public:
    static long TRIGGER_SafePlaceManager_Shop_Activate(void*, ViD_tt_Stock_&);
};
class RS2_SwitchWMP_libs {
public:
    static long TRIGGER_SwitchWMP_Sfx_Active_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_SwitchWMP_Sfx_Deactive_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_SwitchWMP__LastInit(void*, ViD_tt_Stock_&);
};
class RS2_PickUpSpawner_libs {
public:
    static long TRIGGER_PickUpSpawner_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_PickUpSpawner_Token_DestroyToken(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_PickUpSpawner_Spawn(void*, ViD_tt_Stock_&);
};
class Geea_Spawner_libs {
public:
    static long TRIGGER_Geea_Spawner_OnDestroy(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Geea_Spawner_Activate(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Geea_Spawner_ActivateWave(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Geea_Spawner_MakePlayerIsSeen(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Geea_Spawner_PauseFight(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Geea_Spawner_UnPauseFight(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Geea_Spawner_UnactivateAllMyMover(void*, ViD_tt_Stock_&);
};
class RS2_PickUp_Quest_libs {
public:
    static long TRIGGER_PickUpQuest_FirstInit(void*, ViD_tt_Stock_&);
};
class RS2_SafePlaceManager_libs {
public:
    static long TRIGGER_SafePlaceManager_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_SafePlaceManager_OnDestroy(void*, ViD_tt_Stock_&);
    static long TRIGGER_SafePlaceManager_OnUnapply(void*, ViD_tt_Stock_&);
};
class RS2_SafePlaceManager_TeleportMap_libs {
public:
    static long TRIGGER_SafePlaceManager_TeleportMap_LastInit(void*, ViD_tt_Stock_&);
};
class RS2_BarksBank_libs {
public:
    static long TRIGGER_BarksBank_OnDestroy(void*, ViD_tt_Stock_&);
};
class RS2_BarksManager_libs {
public:
    static long TRIGGER_BarksManager_DoSetup(void*, ViD_tt_Stock_&);
    static long TRIGGER_BarksManager_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_BarksManager_LoadingCallback(void*, ViD_tt_Stock_&);
};
class RS2_Hud_libs {
public:
    static long TRIGGER_CBMagmaHud(void*, ViD_tt_Stock_&);
    static long TRIGGER_Hud_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_DisableTutorialTooltip(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_DisplayAmmo(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_DisplayTextOnHUD_OFF(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_DisplayTextOnHUD_ON(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_EnableTutorialTooltip(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_LaunchMessageScreen(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_ShowInteractButton(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_StartDialogs(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_StartEnemyDialogs(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_TutorialTooltipFeedback(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_TutorialTooltip_RegisterAndAddToStack(void*, ViD_tt_Stock_&);
};
class RS2_SaveManager_libs {
public:
    static long TRIGGER_SAV_Callback(void*, ViD_tt_Stock_&);
    static long TRIGGER_SAV_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_SAV_MagmaCallback(void*, ViD_tt_Stock_&);
};
class RS2_CheckpointableTriggers_libs {
public:
    static long TRIGGER_CheckpointableTrigger_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_CallTrigger(void*, ViD_tt_Stock_&);
};
class RS2_ShopManager_libs {
public:
    static long TRIGGER_RS2_ShopManager_EnableDojoSnap(void*, ViD_tt_Stock_&);
    static long TRIGGER_ShopManager_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_ShopManager_LastInit(void*, ViD_tt_Stock_&);
};
class RS2_FightsBoard_libs {
public:
    static long TRIGGER_FightsBoard_AfterLoad(void*, ViD_tt_Stock_&);
    static long TRIGGER_FightsBoard_AtLoad(void*, ViD_tt_Stock_&);
    static long TRIGGER_FightsBoard_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_FightsBoard_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Repop(void*, ViD_tt_Stock_&);
};
class RS2_SafePlaceMissionBoard_libs {
public:
    static long TRIGGER_SafePlaceMissionBoard_OnDestroy(void*, ViD_tt_Stock_&);
};
class RS2_WiideoMgr_libs {
public:
    static long TRIGGER_TExec_PlayPresentationWiideo(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_PlayRodeoWiideo(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_PlaySafePlaceWiideo(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_PlayWiideo(void*, ViD_tt_Stock_&);
};
class RS2_CheckPointMgr_libs {
public:
    static long TRIGGER_CheckPointMgr_ActualCBCheckpoint(void*, ViD_tt_Stock_&);
    static long TRIGGER_CheckPointMgr_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_SaveCheckPoint(void*, ViD_tt_Stock_&);
};
class RS2_ChestSpawner_libs {
public:
    static long TRIGGER_ChestSpawner_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_ChestSpawner_Spawn_CB(void*, ViD_tt_Stock_&);
};
class RS2_RTCActivator_libs {
public:
    static long TRIGGER_AEVT_CB_AfterApply(void*, ViD_tt_Stock_&);
    static long TRIGGER_RTCActivator_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_RTCActivator_TExec_CamBlendRequest(void*, ViD_tt_Stock_&);
};
class Trigger_Gateway_libs {
public:
    static long TRIGGER_Trigger_Gateway_ManagerCallback(void*, ViD_tt_Stock_&);
};
class RS2_GunTrailManager_libs {
public:
    static long TRIGGER_GunTrailManager_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_GunTrailManager_LastInit(void*, ViD_tt_Stock_&);
};
class RS2_CrossDoor_PullBack_libs {
public:
    static long TRIGGER_TE_CrossDoor_MakeFaceFront(void*, ViD_tt_Stock_&);
};
class RS2_PathKey_libs {
public:
    static long TRIGGER_PathKey_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_PathKey_SetActive(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_PathKey_SetClosed(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_PathKey_SetWayToGoal(void*, ViD_tt_Stock_&);
};
class RS2_Mover_Light_libs {
public:
    static long TRIGGER_MoverLight_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TE_MoverLight_Activate(void*, ViD_tt_Stock_&);
    static long TRIGGER_TE_MoverLight_DeactivateOnPlace(void*, ViD_tt_Stock_&);
    static long TRIGGER_TE_MoverLight_PlayNormal(void*, ViD_tt_Stock_&);
    static long TRIGGER_TE_MoverLight_PlayReverse(void*, ViD_tt_Stock_&);
    static long TRIGGER_TE_MoverLight_SwitchDirection(void*, ViD_tt_Stock_&);
    static long TRIGGER_TE_MoverLight_TeleportTo(void*, ViD_tt_Stock_&);
};
class RS2_AppearanceManager_libs {
public:
    static long TRIGGER_AppearanceManager_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_AppearanceM_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_AppearanceM_Goto(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_AppearanceM_GotoNext(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_AppearanceM_GotoRandom(void*, ViD_tt_Stock_&);
};
class RS2_SliceVolumeManager_libs {
public:
    static long TRIGGER_SliceVolumeManager_LastInit(void*, ViD_tt_Stock_&);
};
class RS2_CliffNotifier_libs {
public:
    static long TRIGGER_CliffNotifier_OnDestroy(void*, ViD_tt_Stock_&);
};
class RS2_Breakable_StateLess_libs {
public:
    static long TRIGGER_Breakable_StateLess_OnApply(void*, ViD_tt_Stock_&);
    static long TRIGGER_Breakable_StateLess_OnDestroy(void*, ViD_tt_Stock_&);
};
class RS2_SwingerShaker_libs {
public:
    static long TRIGGER_SwingerShaker_Explode(void*, ViD_tt_Stock_&);
    static long TRIGGER_SwingerShaker_LastInit(void*, ViD_tt_Stock_&);
};
class RS2_Swinger_libs {
public:
    static long TRIGGER_Swinger_LastInit(void*, ViD_tt_Stock_&);
};
class RS2_Breakable_Fake_libs {
public:
    static long TRIGGER_BreakableFake_Destroy(void*, ViD_tt_Stock_&);
    static long TRIGGER_BreakableFake_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_BreakableFake_OnUnload(void*, ViD_tt_Stock_&);
};
class RS2_PlrPower_Shockwave_libs {
public:
    static long TRIGGER_PlrPower_Shockwave_LastInit(void*, ViD_tt_Stock_&);
};
class RS2_PlrPower_Earthquake_libs {
public:
    static long TRIGGER_PlrPower_Earthquake_LastInit(void*, ViD_tt_Stock_&);
};
class RS2_Spinner_libs {
public:
    static long TRIGGER_Spinner_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_Spinner_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Spinner_Activate(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Spinner_RotationChangeOrder(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Spinner_SetRotationX(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Spinner_SetRotationY(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Spinner_SetRotationZ(void*, ViD_tt_Stock_&);
};
class RS2_Woodman_libs {
public:
    static long TRIGGER_Woodman_DestroyUnregister(void*, ViD_tt_Stock_&);
};
class RS2_MinimapManager_libs {
public:
    static long TRIGGER_MinimapManager_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_MinimapManager_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_MinimapManager_ChangeMapPart(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_MinimapManager_FightModeOff(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_MinimapManager_FightModeOn(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_MinimapManager_Hide(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_MinimapManager_Show(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_MinimapManager_ShowForced(void*, ViD_tt_Stock_&);
    static long TRIGGER_TMinimapManager_PathGoalAdd(void*, ViD_tt_Stock_&);
    static long TRIGGER_TMinimapManager_PathGoalRemove(void*, ViD_tt_Stock_&);
    static long TRIGGER_TMinimapManager_PathKey_Close(void*, ViD_tt_Stock_&);
    static long TRIGGER_TMinimapManager_PathKey_Open(void*, ViD_tt_Stock_&);
};
class RS2_Fence_libs {
public:
    static long TRIGGER_Fence_DestroyUnregister(void*, ViD_tt_Stock_&);
};
class RS2_SliceVolumeFake_libs {
public:
    static long TRIGGER_SVF_BeforeDestroy(void*, ViD_tt_Stock_&);
    static long TRIGGER_SVF_Init(void*, ViD_tt_Stock_&);
    static long TRIGGER_SVFake_LastInit(void*, ViD_tt_Stock_&);
};
class RS2_Minimap_libs {
public:
    static long TRIGGER_Minimap_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_Minimap_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_Minimap_OnDestroy(void*, ViD_tt_Stock_&);
};
class RS2_MinimapBeacon_libs {
public:
    static long TRIGGER_MinimapBeacon_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_MinimapBeacon_Display(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_MinimapBeacon_ModifyIcon(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_MinimapBeacon_Undisplay(void*, ViD_tt_Stock_&);
};
class RS2_DoorSimple_libs {
public:
    static long TRIGGER_DoorSimple_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_DoorSimple_Close(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_DoorSimple_Open(void*, ViD_tt_Stock_&);
};
class RS2_Trigger_Receiver_libs {
public:
    static long TRIGGER_Trigger_Receiver_Decrease(void*, ViD_tt_Stock_&);
    static long TRIGGER_Trigger_Receiver_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_Trigger_Receiver_Increase(void*, ViD_tt_Stock_&);
    static long TRIGGER_Trigger_Receiver_Reset(void*, ViD_tt_Stock_&);
};
class RS2_Elevator_libs {
public:
    static long TRIGGER_Elevator_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_Elevator_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Elevator_GoDown(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Elevator_GoNext(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Elevator_GoUp(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Elevator_GotoFloor(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Elevator_NotifyFloor(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Elevator_SyncPlayer(void*, ViD_tt_Stock_&);
};
class RS2_SliceVolume_libs {
public:
    static long TRIGGER_SliceVolume_DestroyUnregister(void*, ViD_tt_Stock_&);
    static long TRIGGER_SliceVolume_LastInit(void*, ViD_tt_Stock_&);
};
class RS2_Timer_libs {
public:
    static long TRIGGER_TExec_Timer_Activate(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Timer_Deactivate(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Timer_Pause(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Timer_Reset(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Timer_Start(void*, ViD_tt_Stock_&);
    static long TRIGGER_Timer_FirstInit(void*, ViD_tt_Stock_&);
};
class RS2_MsgManager_libs {
public:
    static long TRIGGER_MsgManager_SendMessage_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_MsnManager_FirstInit(void*, ViD_tt_Stock_&);
};
class RS2_EnemyManager_libs {
public:
    static long TRIGGER_EnemyManager_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_EnemyManager_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_EnemyManager_StartFighting_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_EnemyLaunchedStrongGuardBreakerHorizontal(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_EnemyLaunchedStrongGuardBreakerVertical(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_IsAnEnemyLaunchedCounterSpam(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_IsAnEnemyLaunchingAntiSpamAttack(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_ShouldEnemyCounterSpam(void*, ViD_tt_Stock_&);
};
class RS2_Mover_libs {
public:
    static long TRIGGER_CB_Mover_Sfx(void*, ViD_tt_Stock_&);
    static long TRIGGER_Mover_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_Activate(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_DeactivateOnPlace(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_GoNextBlockNormal(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_GoNextBlockReverse(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_GoToThroughtBlock(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_LockKey(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_PauseAnim(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_PlayAnim(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_PlayFromStart(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_PlayNormal(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_PlayReverse(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_StopAnim(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_SwitchDirection(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_TeleportTo(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_UnlockKey(void*, ViD_tt_Stock_&);
};
class RS2_DamagingVolume_libs {
public:
    static long TRIGGER_TExec_DamanagingVolume_Activate(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_DamanagingVolume_Deactivate(void*, ViD_tt_Stock_&);
};
class RS2_QuestManager_libs {
public:
    static long TRIGGER_QuestManager_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_QuestManager_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_QuestManager_ActivateQuest(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_QuestManager_AdvanceToQuest(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_QuestManager_CompleteQuest(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_QuestManager_ObjectiveStart(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_QuestManager_ObjectiveUpdate(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_QuestManager_ObjectiveVerbose(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_QuestManager_QuestUpdate(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_QuestManager_SetDefaultObjectiveVerbose(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_QuestManager_SetDefaultSafePlace(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_QuestManager_UnlockSafePlaceVideo(void*, ViD_tt_Stock_&);
};
class RS2_Quest_libs {
public:
    static long TRIGGER_Quest_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_Quest_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_Quest_OnDestroy(void*, ViD_tt_Stock_&);
};
class FightSituation_libs {
public:
    static long TRIGGER_FightSituation_Activate_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_FightSituation_ChallengeFailed_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_FightSituation_Deactivate_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_FightSituation_EnableCriticalAndRepop_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_FightSituation_EnableCritical_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_FightSituation_EnableForWalkthroughLevel_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_FightSituation_FinishSituation_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_FightSituation_FinishWaveWithDespawn_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_FightSituation_FinishWaveWithoutDespawn_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_FightSituation_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_FightSituation_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_FightSituation_ReInit_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_FightSituation_StartFighting_CB(void*, ViD_tt_Stock_&);
};
class FightWave_libs {
public:
    static long TRIGGER_FightWave_Activate_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_FightWave_Deactivate_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_FightWave_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_FightWave_LastInit(void*, ViD_tt_Stock_&);
};
class RS2_Pawn_Player_libs {
public:
    static long TRIGGER_PawnPlr_CB_AddMixes(void*, ViD_tt_Stock_&);
    static long TRIGGER_PawnPlr_CB_AfterApply(void*, ViD_tt_Stock_&);
    static long TRIGGER_PawnPlr_CB_ApplyTransformations(void*, ViD_tt_Stock_&);
    static long TRIGGER_PawnPlr_CB_BeforeApply(void*, ViD_tt_Stock_&);
    static long TRIGGER_PawnPlr_CB_FinishKillHit(void*, ViD_tt_Stock_&);
    static long TRIGGER_PawnPlr_CB_Magma(void*, ViD_tt_Stock_&);
    static long TRIGGER_PawnPlr_CB_Sfx(void*, ViD_tt_Stock_&);
    static long TRIGGER_PawnPlr_CB_Sound(void*, ViD_tt_Stock_&);
    static long TRIGGER_PawnPlr_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_PawnPlr_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_PawnPlr_SetHooking(void*, ViD_tt_Stock_&);
    static long TRIGGER_PawnPlr_SetupWeaponMsk(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_AttachObjectToPlayer(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_DettachObjectFromPlayer(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_DrawKatana(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_FallClimb_Enter(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_FallClimb_Leave(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_ObstacleCross_Enter(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_ObstacleCross_Leave(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_PlayerGiveAmmo(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_PlayerSetInfiniteAmmo(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_SectorsToKeepActive(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_TeleportPlayer(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_HasAlreadyShot(void*, ViD_tt_Stock_&);
    static long TRIGGER_Texec_PlayerAddKatanaUpgrade(void*, ViD_tt_Stock_&);
    static long TRIGGER_Texec_PlayerBuyArmorUpgrade(void*, ViD_tt_Stock_&);
    static long TRIGGER_Texec_PlayerBuyExtraLifeUpgrade(void*, ViD_tt_Stock_&);
    static long TRIGGER_Texec_PlayerBuyFinishKillUpgrade(void*, ViD_tt_Stock_&);
    static long TRIGGER_Texec_PlayerBuyKatanaUpgrade(void*, ViD_tt_Stock_&);
    static long TRIGGER_Texec_PlayerBuyLifeBonus(void*, ViD_tt_Stock_&);
    static long TRIGGER_Texec_PlayerBuySpecChestKey(void*, ViD_tt_Stock_&);
    static long TRIGGER_Texec_PlayerBuyWeaponUpgrade(void*, ViD_tt_Stock_&);
    static long TRIGGER_Texec_PlayerChapterAchieve(void*, ViD_tt_Stock_&);
    static long TRIGGER_Texec_PlayerDisplayGameOver(void*, ViD_tt_Stock_&);
    static long TRIGGER_Texec_PlayerGiveAllBookieUpgrade(void*, ViD_tt_Stock_&);
    static long TRIGGER_Texec_PlayerGiveAllGunUpgrade(void*, ViD_tt_Stock_&);
    static long TRIGGER_Texec_PlayerGiveAllSpecialPowerUpgrade(void*, ViD_tt_Stock_&);
    static long TRIGGER_Texec_PlayerGiveSpecialPower(void*, ViD_tt_Stock_&);
    static long TRIGGER_Texec_PlayerLaunchScriptedAction(void*, ViD_tt_Stock_&);
    static long TRIGGER_Texec_PlayerTrainEffectSet(void*, ViD_tt_Stock_&);
    static long TRIGGER_Texec_PlayerUnlockHiddenMove(void*, ViD_tt_Stock_&);
};
class FightSpawnPoint_libs {
public:
    static long TRIGGER_FightSpawnPoint_Activate_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_FightSpawnPoint_Deactivate_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_FightSpawnPoint_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_FightSpawnPoint_IfDeactivate_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_FightSpawnPoint_LastInit(void*, ViD_tt_Stock_&);
};
class RS2_WeaponAssaultRifle_libs {
public:
    static long TRIGGER_WeaponAssaultRifle_FirstInit(void*, ViD_tt_Stock_&);
};
class RS2_SfxGroup_libs {
public:
    static long TRIGGER_SfxGroup_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_SfxGroup_OnDestroy(void*, ViD_tt_Stock_&);
    static long TRIGGER_SfxTrigger_Free(void*, ViD_tt_Stock_&);
    static long TRIGGER_SfxTrigger_Play_AutoStopLoop(void*, ViD_tt_Stock_&);
    static long TRIGGER_SfxTrigger_Play_Loop(void*, ViD_tt_Stock_&);
    static long TRIGGER_SfxTrigger_Play_Once(void*, ViD_tt_Stock_&);
    static long TRIGGER_SfxTrigger_Stop(void*, ViD_tt_Stock_&);
};
class RS2_Enemy_libs {
public:
    static long TRIGGER_Enemy_AfterApplyAnimation(void*, ViD_tt_Stock_&);
    static long TRIGGER_Enemy_CB_Sfx(void*, ViD_tt_Stock_&);
    static long TRIGGER_Enemy_CB_Sound(void*, ViD_tt_Stock_&);
    static long TRIGGER_Enemy_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_Enemy_OnDestroy(void*, ViD_tt_Stock_&);
};
class RS2_SoundManager_libs {
public:
    static long TRIGGER_TExec_Music_AddRequest(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Music_RemoveCurrentRequest(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Sound_Play(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Sound_PlayTxg(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Sound_Stop(void*, ViD_tt_Stock_&);
};
class RS2_SfxManager_libs {
public:
    static long TRIGGER_SfxManager_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_SfxManager_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_AFX_FadeRequest(void*, ViD_tt_Stock_&);
};
class RS2_PlayerController_libs {
public:
    static long TRIGGER_PC_AddRemoveWeapons_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_PC_DisplayPointer(void*, ViD_tt_Stock_&);
    static long TRIGGER_PC_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_PC_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_PC_MagmaCallback(void*, ViD_tt_Stock_&);
    static long TRIGGER_PC_PickUpGun_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_PC_PickUpKatana_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_PC_SetupAdvancedPowers_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_PC_SetupPowers_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_ForceLookAtTarget(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_LaunchRumble(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_RTC_CameraBlock(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_SetDashAbility(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_SetMagnumInfiniteAmmoArea(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_SetPlayerActive(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_SetPlayerWalkthroughLevel(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_TeleportLoadAndWalkthrough(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_HasAmmo(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_IsLocked(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_ObjectIsPointed(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_PlayerIsSpamming(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_PlayerWalkthroughLevel(void*, ViD_tt_Stock_&);
};
class RS2_Dialog_libs {
public:
    static long TRIGGER_Dialog_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_Subtitles_Callback(void*, ViD_tt_Stock_&);
};
class RS2_InputManager_libs {
public:
    static long TRIGGER_InputManager_EnterInput_InGameWiideo(void*, ViD_tt_Stock_&);
    static long TRIGGER_InputManager_EnterInput_Ingredient(void*, ViD_tt_Stock_&);
    static long TRIGGER_InputManager_EnterInput_MenuOut(void*, ViD_tt_Stock_&);
    static long TRIGGER_InputManager_EnterInput_None(void*, ViD_tt_Stock_&);
    static long TRIGGER_InputManager_EnterInput_Rodeo(void*, ViD_tt_Stock_&);
    static long TRIGGER_InputManager_EnterInput_RollingWiideo(void*, ViD_tt_Stock_&);
    static long TRIGGER_InputManager_EnterInput_SafePlace(void*, ViD_tt_Stock_&);
    static long TRIGGER_InputManager_EnterInput_SplashScreen(void*, ViD_tt_Stock_&);
    static long TRIGGER_InputManager_ExitInput_InGameWiideo(void*, ViD_tt_Stock_&);
    static long TRIGGER_InputManager_ExitInput_Ingredient(void*, ViD_tt_Stock_&);
    static long TRIGGER_InputManager_ExitInput_MenuOut(void*, ViD_tt_Stock_&);
    static long TRIGGER_InputManager_ExitInput_None(void*, ViD_tt_Stock_&);
    static long TRIGGER_InputManager_ExitInput_Rodeo(void*, ViD_tt_Stock_&);
    static long TRIGGER_InputManager_ExitInput_RollingWiideo(void*, ViD_tt_Stock_&);
    static long TRIGGER_InputManager_ExitInput_SafePlace(void*, ViD_tt_Stock_&);
    static long TRIGGER_InputManager_ExitInput_SplashScreen(void*, ViD_tt_Stock_&);
    static long TRIGGER_InputManager_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_InputManager_UpdateInput_CustomSensibilityMenu(void*, ViD_tt_Stock_&);
    static long TRIGGER_InputManager_UpdateInput_DebugMenu(void*, ViD_tt_Stock_&);
    static long TRIGGER_InputManager_UpdateInput_Game(void*, ViD_tt_Stock_&);
    static long TRIGGER_InputManager_UpdateInput_InGameWiideo(void*, ViD_tt_Stock_&);
    static long TRIGGER_InputManager_UpdateInput_Ingredient(void*, ViD_tt_Stock_&);
    static long TRIGGER_InputManager_UpdateInput_MenuOut(void*, ViD_tt_Stock_&);
    static long TRIGGER_InputManager_UpdateInput_None(void*, ViD_tt_Stock_&);
    static long TRIGGER_InputManager_UpdateInput_Pause(void*, ViD_tt_Stock_&);
    static long TRIGGER_InputManager_UpdateInput_Rodeo(void*, ViD_tt_Stock_&);
    static long TRIGGER_InputManager_UpdateInput_RollingWiideo(void*, ViD_tt_Stock_&);
    static long TRIGGER_InputManager_UpdateInput_SafePlace(void*, ViD_tt_Stock_&);
    static long TRIGGER_InputManager_UpdateInput_SplashScreen(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_InputManager_PopContext(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_InputManager_PushContext(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_DetectButton(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_DetectButtonJustPressed(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_DetectNunchukMove(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_DetectSlash(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_DetectStick(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_SlashDetected(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_SlashLightPowerDown(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_SlashPowerTypeLight(void*, ViD_tt_Stock_&);
};
class RS2_UniversalTrigger_libs {
public:
    static long TRIGGER_CB_OnActivateUTrigger(void*, ViD_tt_Stock_&);
};
class RS2_MultiTimedTrigger_libs {
public:
    static long TRIGGER_CB_OnActivateMultiTimedTrigger(void*, ViD_tt_Stock_&);
};
class RS2_Shockwave_libs {
public:
    static long TRIGGER_Shockwave_LastInit(void*, ViD_tt_Stock_&);
};
class RS2_CheckpointableState_libs {
public:
    static long TRIGGER_RS2_CheckpointableState_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_State_Change(void*, ViD_tt_Stock_&);
};
class LoadingMonitor_libs {
public:
    static long TRIGGER_LoadingMonitor_ManagerCallback(void*, ViD_tt_Stock_&);
};
class RS2_LoadingManager_libs {
public:
    static long TRIGGER_LoadingManager_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_LoadingManager_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_RS2_LoadingManager_ManagerCallback(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_LoadGroup(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_IsLoadingFinished(void*, ViD_tt_Stock_&);
};
class RS2_Cam_FPS_libs {
public:
    static long TRIGGER_CamFPS_CB_AfterApply(void*, ViD_tt_Stock_&);
    static long TRIGGER_CamFPS_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_CamFPS_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_CamFPS_ResetShake(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_CamFPS_Shake(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_CamFPS_TrainShake(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_CamMode(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_CineCamSettings(void*, ViD_tt_Stock_&);
};
class RS2_Targetting_Manager_libs {
public:
    static long TRIGGER_TgtMgr_LastInit(void*, ViD_tt_Stock_&);
};
class RS2_Spawner_Player_libs {
public:
    static long TRIGGER_Spawner_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_Spawner_OnDestroy(void*, ViD_tt_Stock_&);
    static long TRIGGER_Spawner_SetupMasks(void*, ViD_tt_Stock_&);
};
class RS2_Actor_libs {
public:
    static long TRIGGER_TExec_Activate(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_GiveDamage(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_RegisterForTargetting(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_SetCurrentHealth(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_IsActive(void*, ViD_tt_Stock_&);
    static long TRIGGER_TTest_IsDead(void*, ViD_tt_Stock_&);
};
class RS2_Menu_libs {
public:
    static long TRIGGER_Menu_CB_Magma(void*, ViD_tt_Stock_&);
    static long TRIGGER_Menu_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_LeaveMapRequest(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_PlayQTE_SetRodeoFrame(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_PlayQTE_ToggleRodeo(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_ShowHUD(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_ShowPauseMenu(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_ShowScreen(void*, ViD_tt_Stock_&);
};
class RS2_MenuOut_libs {
public:
    static long TRIGGER_CBMagmaMenuOut(void*, ViD_tt_Stock_&);
    static long TRIGGER_MenuOut_FirstInit(void*, ViD_tt_Stock_&);
};
class RS2_PickUp_Weapon_libs {
public:
    static long TRIGGER_PickUp_Weapon_BossStop_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_PickUp_Weapon_Disable_CB(void*, ViD_tt_Stock_&);
};
class RS2_Weapon_libs {
public:
    static long TRIGGER_Weapon_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_Weapon_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_Weapon_OnDestroy(void*, ViD_tt_Stock_&);
    static long TRIGGER_Weapon_SfxFeedbackShoot(void*, ViD_tt_Stock_&);
    static long TRIGGER_Weapon_Upgrade(void*, ViD_tt_Stock_&);
};
class RS2_InventoryManager_libs {
public:
    static long TRIGGER_InventoryManager_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_InventoryManager_LastInit(void*, ViD_tt_Stock_&);
};
class RS2_BashDoor_libs {
public:
    static long TRIGGER_BashDoor_NotifyDluLoading(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_BashDoor_TriggerClose(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_BashDoor_TriggerOpen(void*, ViD_tt_Stock_&);
};
class RS2_Breakable_libs {
public:
    static long TRIGGER_Breakable_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_Breakable_IsDestroyedCB(void*, ViD_tt_Stock_&);
    static long TRIGGER_Breakable_Kill_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_Breakable_OnApply(void*, ViD_tt_Stock_&);
    static long TRIGGER_Breakable_OnEngineDestroy(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Breakable_GotoTransition(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Breakable_Reset(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Breakable_TakeDamage(void*, ViD_tt_Stock_&);
};
class RS2_Actionnable_libs {
public:
    static long TRIGGER_Actionnable_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_Actionnable_IsOn_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_Actionnable_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_Actionnable_ResetSwitch_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_Actionnable_Sfx_Active_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_Actionnable_Sfx_Deactive_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_Actionnable_Switch(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Actionnable_SetActive(void*, ViD_tt_Stock_&);
};
class RS2_SafePlaceTeleporter_libs {
public:
    static long TRIGGER_SafePlace_Teleporter_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_SafePlace_Teleporter_WaitForLoading(void*, ViD_tt_Stock_&);
};
class RS2_PatternGenerator_libs {
public:
    static long TRIGGER_CB_Destroy(void*, ViD_tt_Stock_&);
};
class Geea_Repulseur_libs {
public:
    static long TRIGGER_TExec_Geea_Repulseur_Activate(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Geea_Repulseur_UnActivate(void*, ViD_tt_Stock_&);
};
class RS2_Input_Base_libs {
public:
    static long TRIGGER_InputBase_FirstInit(void*, ViD_tt_Stock_&);
};
class RS2_PickUp_libs {
public:
    static long TRIGGER_PickUp_CallbackUnApply(void*, ViD_tt_Stock_&);
    static long TRIGGER_PickUp_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_PickUp_OnEngineDestroy(void*, ViD_tt_Stock_&);
};
class RS2_SafeLock_libs {
public:
    static long TRIGGER_SafeLock_LastInit(void*, ViD_tt_Stock_&);
};
class RS2_AutoTracking_libs {
public:
    static long TRIGGER_AutoTracking_Last_Init(void*, ViD_tt_Stock_&);
};
class RS2_BackgroundGenerator_libs {
public:
    static long TRIGGER_TExec_BackGen_PoolActiveSet(void*, ViD_tt_Stock_&);
};
class RS2_SingleTrigger_libs {
public:
    static long TRIGGER_SingleTrigger_FirstInit(void*, ViD_tt_Stock_&);
};
class RS2_BigDestroyablePrefab_libs {
public:
    static long TRIGGER_BigDestroyable_Destroy_CB(void*, ViD_tt_Stock_&);
    static long TRIGGER_BigDestroyable_FirstInit(void*, ViD_tt_Stock_&);
};
class RS2_DoorDevice_libs {
public:
    static long TRIGGER_DoorDevice_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_DoorDevice_SetHacked(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_DoorDevice_SetLocked(void*, ViD_tt_Stock_&);
};
class RS2_Trigger_Volume_libs {
public:
    static long TRIGGER_TriggerVolume_FirstInit(void*, ViD_tt_Stock_&);
};
class RS2_MessageAble_libs {
public:
    static long TRIGGER_MessageAble_FirstInit(void*, ViD_tt_Stock_&);
};
class RS2_Trigger_Volume_Oriented_libs {
public:
    static long TRIGGER_TriggerVolumeOriented_FirstInit(void*, ViD_tt_Stock_&);
};
class RS2_MinimapAreaTrigger_libs {
public:
    static long TRIGGER_MinimapAeraTrigger_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_MinimapAeraTrigger_SetClosed(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_MinimapAreaTrigger_GotoPartAfterTrigger(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_MinimapAreaTrigger_GotoPartBeforeTrigger(void*, ViD_tt_Stock_&);
};
class RS2_RestartPoint_libs {
public:
    static long TRIGGER_RestartPoint_UpdateUniverseValue(void*, ViD_tt_Stock_&);
};
class RS2_StatManager_libs {
public:
    static long TRIGGER_StatManager_FirstInit(void*, ViD_tt_Stock_&);
};
class RS2_CrossDoor_PullLat_libs {
public:
    static long TRIGGER_CrossDoor_PullLat_InitCB(void*, ViD_tt_Stock_&);
};
class GEEA_Mover_libs {
public:
    static long TRIGGER_GEEA_Mover_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_GEEA_Mover_OnDestroy(void*, ViD_tt_Stock_&);
};
class RS2_DoorTeleporter_libs {
public:
    static long TRIGGER_DoorTeleporter_LastInit(void*, ViD_tt_Stock_&);
};
class RS2_CrossDoor_libs {
public:
    static long TRIGGER_CB_CrossDoor_Gateway(void*, ViD_tt_Stock_&);
    static long TRIGGER_CrossDoor_InitCB(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_CrossDoor_Open(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_CrossDoor_StartLoading(void*, ViD_tt_Stock_&);
};
class RS2_SafePlaceManager_Sheriff_libs {
public:
    static long TRIGGER_SafePlaceManager_Sheriff_OnDestroy(void*, ViD_tt_Stock_&);
    static long TRIGGER_SafePlaceManager_Sheriff_OnLoad(void*, ViD_tt_Stock_&);
};

// String table: offsets match the original rodata block of the trigger names.
static const char P0134_names[] =
    "\012Error: Unlinked function called in module %s.\012\000SCR2CPP_init.cpp\000\000\000\000Address"
    ":      Back Chain    LR Save\012\000\000\000\0000x%08x:   0x%08x    0x%08x\012\000\012\000\000\000"
    "\000\000\000\000call to unresolved rso function\000TExec_Timer_Deactivate\000\000TExec_Timer_Res"
    "et\000\000\000TExec_Timer_Activate\000\000\000\000TExec_Timer_Start\000\000\000TExec_Timer_Pause"
    "\000\000\000TExec_Spinner_SetRotationY\000\000TExec_Spinner_SetRotationZ\000\000TExec_Spinner_Ac"
    "tivate\000\000TExec_Spinner_RotationChangeOrder\000\000\000TExec_Spinner_SetRotationX\000\000TEx"
    "ec_Mover_PlayFromStart\000\000\000TExec_Mover_LockKey\000TExec_Mover_DeactivateOnPlace\000\000\000"
    "TExec_Mover_PauseAnim\000\000\000TExec_Mover_SwitchDirection\000CB_Mover_Sfx\000\000\000\000TExe"
    "c_Mover_PlayReverse\000TExec_Mover_PlayAnim\000\000\000\000TExec_Mover_GoNextBlockReverse\000\000"
    "TExec_Mover_StopAnim\000\000\000\000TExec_Mover_GoToThroughtBlock\000\000\000TExec_Mover_Activat"
    "e\000\000\000\000TExec_Mover_GoNextBlockNormal\000\000\000TExec_Mover_TeleportTo\000\000TExec_Mo"
    "ver_PlayNormal\000\000TExec_Mover_UnlockKey\000\000\000RS2_MissionBoard_OnDestroy\000\000RS2_Mis"
    "sionBoard_FirstInit\000\000TExec_Elevator_NotifyFloor\000\000TExec_Elevator_GoDown\000\000\000TE"
    "xec_Elevator_GoNext\000\000\000TExec_Elevator_GotoFloor\000\000\000\000TExec_Elevator_SyncPlayer"
    "\000\000\000TExec_Elevator_GoUp\000PickUpSpawner_FirstInit\000TExec_PickUpSpawner_Spawn\000\000\000"
    "\000\000\000\000SfxTrigger_Stop\000SfxTrigger_Play_Once\000\000\000\000SfxTrigger_Play_Loop\000\000"
    "\000\000SfxTrigger_Free\000SfxGroup_OnDestroy\000\000SfxTrigger_Play_AutoStopLoop\000\000\000\000"
    "TMinimapManager_PathGoalRemove\000\000TMinimapManager_PathKey_Open\000\000\000\000TExec_MinimapM"
    "anager_Show\000\000\000TMinimapManager_PathKey_Close\000\000\000MinimapManager_FirstInit\000\000"
    "\000\000TExec_MinimapManager_Hide\000\000\000MinimapManager_LastInit\000TExec_MinimapManager_Fig"
    "htModeOff\000\000\000TExec_MinimapManager_ChangeMapPart\000\000TExec_MinimapManager_FightModeOn\000"
    "\000\000\000TMinimapManager_PathGoalAdd\000TExec_MinimapManager_ShowForced\000TExec_MinimapAeraT"
    "rigger_SetClosed\000\000TExec_MinimapAreaTrigger_GotoPartBeforeTrigger\000\000MinimapAeraTrigger"
    "_LastInit\000TExec_MinimapAreaTrigger_GotoPartAfterTrigger\000\000\000TExec_DisplayAmmo\000\000\000"
    "TExec_StartDialogs\000\000TExec_DisplayTextOnHUD_ON\000\000\000TExec_ShowInteractButton\000\000\000"
    "\000TExec_StartEnemyDialogs\000TExec_LaunchMessageScreen\000\000\000TExec_DisplayTextOnHUD_OFF\000"
    "\000DoorTeleporter_LastInit\000CrossDoor_InitCB\000\000\000\000TExec_CrossDoor_StartLoading\000\000"
    "\000\000CB_CrossDoor_Gateway\000\000\000\000TExec_CrossDoor_Open\000\000\000\000EnemyManager_Sta"
    "rtFighting_CB\000\000\000Enemy_CB_Sound\000\000Enemy_CB_Sfx\000\000\000\000\000\000\000\000Enemy"
    "_FirstInit\000Spawner_FirstInit\000\000\000Spawner_SetupMasks\000\000Spawner_OnDestroy\000\000\000"
    "TExec_QuestManager_AdvanceToQuest\000\000\000TExec_QuestManager_ObjectiveStart\000\000\000TExec_"
    "QuestManager_QuestUpdate\000\000TExec_QuestManager_ObjectiveUpdate\000\000TExec_QuestManager_Unl"
    "ockSafePlaceVideo\000TExec_QuestManager_CompleteQuest\000\000\000\000TExec_QuestManager_SetDefau"
    "ltObjectiveVerbose\000\000\000TExec_QuestManager_SetDefaultSafePlace\000\000TExec_QuestManager_O"
    "bjectiveVerbose\000TExec_QuestManager_ActivateQuest\000\000\000\000\000\000\000\000Quest_OnDestr"
    "oy\000Quest_FirstInit\000Quest_LastInit\000\000TTest_PlayerIsSpamming\000\000TExec_RTC_CameraBlo"
    "ck\000\000\000TExec_LaunchRumble\000\000\000\000\000\000TExec_SetMagnumInfiniteAmmoArea\000PC_Pi"
    "ckUpKatana_CB\000\000TTest_IsLocked\000\000PC_SetupPowers_CB\000\000\000TExec_ForceLookAtTarget\000"
    "PC_AddRemoveWeapons_CB\000\000TTest_ObjectIsPointed\000\000\000PC_SetupAdvancedPowers_CB\000\000"
    "\000TExec_SetDashAbility\000\000\000\000\000\000\000\000PC_PickUpGun_CB\000TTest_HasAmmo\000\000"
    "\000InputManager_ExitInput_None\000InputManager_ExitInput_Rodeo\000\000\000\000InputManager_Exit"
    "Input_SplashScreen\000InputManager_ExitInput_MenuOut\000\000InputManager_EnterInput_RollingWiide"
    "o\000\000\000InputManager_UpdateInput_Game\000\000\000InputManager_UpdateInput_SafePlace\000\000"
    "InputManager_EnterInput_SplashScreen\000\000\000\000InputManager_EnterInput_Ingredient\000\000In"
    "putManager_UpdateInput_InGameWiideo\000\000\000InputManager_UpdateInput_Ingredient\000InputManag"
    "er_UpdateInput_DebugMenu\000\000InputManager_EnterInput_SafePlace\000\000\000TExec_InputManager_"
    "PushContext\000\000InputManager_UpdateInput_Rodeo\000\000\000\000\000\000InputManager_EnterInput"
    "_MenuOut\000InputManager_ExitInput_SafePlace\000\000\000\000InputManager_ExitInput_InGameWiideo\000"
    "InputManager_ExitInput_Ingredient\000\000\000InputManager_EnterInput_None\000\000\000\000InputMa"
    "nager_UpdateInput_MenuOut\000\000\000\000InputManager_UpdateInput_None\000\000\000InputManager_E"
    "xitInput_RollingWiideo\000\000\000\000InputManager_EnterInput_InGameWiideo\000\000\000\000TExec_"
    "InputManager_PopContext\000\000\000InputManager_UpdateInput_Pause\000\000InputManager_EnterInput"
    "_Rodeo\000\000\000InputManager_UpdateInput_RollingWiideo\000\000InputManager_UpdateInput_CustomS"
    "ensibilityMenu\000\000InputManager_UpdateInput_SplashScreen\000\000\000CamFPS_FirstInit\000\000\000"
    "\000TExec_CamFPS_Shake\000\000TExec_CamFPS_ResetShake\000TExec_CamFPS_TrainShake\000CamFPS_LastI"
    "nit\000TTest_IsActive\000\000TExec_Activate\000\000TExec_GiveDamage\000\000\000\000TExec_Registe"
    "rForTargetting\000TExec_SetCurrentHealth\000\000TTest_IsDead\000\000\000\000TExec_LoadWorld\000T"
    "Exec_PlayLoopVideo\000TExec_ResetEvent\000\000\000\000TExec_Destroy\000\000\000TExec_PlayIngameV"
    "ideo\000\000\000TExec_MergeActionKits\000\000\000TExec_PreloadBink\000\000\000\000\000\000\000TE"
    "xec_ObjRender\000TExec_ObjGRPRender\000\000TExec_RumbleOnWiimote\000\000\000TExec_Teleport\000\000"
    "\000\000\000\000TExec_GaoControlFlagSet\000TExec_MultiObjActiveAndRender\000\000\000TExec_ObjAct"
    "ive\000TExec_ObjGRPActive\000\000\000\000\000\000TExec_MdfActive\000TExec_PreLoadGroupWithStartP"
    "oint\000\000\000\000TExec_FlushLevel\000\000\000\000TExec_GameFinished\000\000TExec_ActivatePort"
    "al\000\000\000\000TExec_PlayIntroVideo\000\000\000\000TExec_MultiObjRender\000\000\000\000TExec_"
    "StopAllVideos\000TExec_MultiObjActive\000\000\000\000TExec_MultiMdfActive\000\000\000\000TExec_P"
    "reLoadGroupWiideo\000\000\000\000TExec_PlayRodeoVideo\000\000\000\000TTest_CustomBitInBV\000TTes"
    "t_KeyPressed\000\000\000\000TTest_False\000TTest_ObjectActive\000\000\000\000\000\000TTest_Pivot"
    "InBV\000TTest_JoyButtonPressed\000\000TTest_MainActor\000TTest_KindOfObjInBV\000TTest_OBJ_Custom"
    "Bits\000\000\000\000TTest_ActorPlayedPivotInBV\000\000TTest_JoyButtonJustPressed\000\000TTest_Ob"
    "jIsOnScreen\000TTest_True\000\000Callback_200\000\000\000\000Callback_101\000\000\000\000Callbac"
    "k_1000\000\000\000Callback_110\000\000\000\000Callback_100\000\000\000\000TExec_PlayPresentation"
    "Wiideo\000\000\000\000TExec_PlayWiideo\000\000\000\000TExec_PlaySafePlaceWiideo\000\000\000TExec"
    "_PlayRodeoWiideo\000\000\000TE_MoverLight_SwitchDirection\000\000\000TE_MoverLight_PlayNormal\000"
    "\000\000\000TE_MoverLight_Activate\000\000TE_MoverLight_TeleportTo\000\000\000\000MoverLight_Las"
    "tInit\000TE_MoverLight_DeactivateOnPlace\000TE_MoverLight_PlayReverse\000\000\000BreakableFake_L"
    "astInit\000\000BreakableFake_Destroy\000\000\000BreakableFake_OnUnload\000\000GunTrailManager_Fi"
    "rstInit\000\000\000GunTrailManager_LastInit\000\000\000\000TExec_EnableTutorialTooltip\000TExec_"
    "TutorialTooltip_RegisterAndAddToStack\000TExec_DisableTutorialTooltip\000\000\000\000TExec_Tutor"
    "ialTooltipFeedback\000\000\000\000\000\000\000SingleTrigger_FirstInit\000Texec_PlayerBuyLifeBonu"
    "s\000\000\000\000Texec_PlayerBuyWeaponUpgrade\000\000\000\000Texec_PlayerGiveAllGunUpgrade\000\000"
    "\000Texec_PlayerBuyFinishKillUpgrade\000\000\000\000Texec_PlayerUnlockHiddenMove\000\000\000\000"
    "Texec_PlayerAddKatanaUpgrade\000\000\000\000Texec_PlayerChapterAchieve\000\000Texec_PlayerBuySpe"
    "cChestKey\000Texec_PlayerBuyExtraLifeUpgrade\000Texec_PlayerGiveAllSpecialPowerUpgrade\000\000Te"
    "xec_PlayerLaunchScriptedAction\000\000\000\000Texec_PlayerTrainEffectSet\000\000Texec_PlayerBuyA"
    "rmorUpgrade\000TExec_DrawKatana\000\000\000\000TExec_PlayerGiveAmmo\000\000\000\000TTest_HasAlre"
    "adyShot\000\000\000\000Texec_PlayerGiveAllBookieUpgrade\000\000\000\000TExec_PlayerSetInfiniteAm"
    "mo\000Texec_PlayerDisplayGameOver\000Texec_PlayerGiveSpecialPower\000\000\000\000Texec_PlayerBuy"
    "KatanaUpgrade\000\000\000\000PawnPlr_CB_AddMixes\000PawnPlr_CB_ApplyTransformations\000Objective"
    "_OnDestroy\000RS2_Objective_LastInit\000\000\000\000\000\000TExec_Geea_Spawner_UnPauseFight\000T"
    "Exec_Geea_Spawner_MakePlayerIsSeen\000TExec_Geea_Spawner_PauseFight\000\000\000\000\000\000\000T"
    "Exec_Geea_Spawner_ActivateWave\000TExec_Geea_Spawner_Activate\000\000\000\000\000TExec_Geea_Spaw"
    "ner_UnactivateAllMyMover\000MessageAble_FirstInit\000\000\000Actionnable_ResetSwitch_CB\000\000A"
    "ctionnable_Switch\000\000Actionnable_IsOn_CB\000TExec_Actionnable_SetActive\000TExec_Breakable_G"
    "otoTransition\000\000TExec_Breakable_TakeDamage\000\000TExec_Breakable_Reset\000\000\000Breakabl"
    "e_OnEngineDestroy\000\000\000Breakable_OnApply\000\000\000\000\000\000\000Breakable_IsDestroyedC"
    "B\000Breakable_Kill_CB\000\000\000RS2_ShopManager_EnableDojoSnap\000\000Menu_FirstInit\000\000TE"
    "xec_ShowHUD\000\000\000TExec_LeaveMapRequest\000\000\000TExec_ShowScreen\000\000\000\000TExec_Sh"
    "owPauseMenu\000TExec_PlayQTE_SetRodeoFrame\000TExec_PlayQTE_ToggleRodeo\000\000\000Menu_CB_Magma"
    "\000\000\000SliceVolumeManager_LastInit\000SVFake_LastInit\000CB_OnActivateMultiTimedTrigger\000"
    "\000TExec_CallTrigger\000\000\000\000\000\000\000CheckpointableTrigger_FirstInit\000TE_CrossDoor"
    "_MakeFaceFront\000\000FightsBoard_FirstInit\000\000\000FightsBoard_AfterLoad\000\000\000FightsBo"
    "ard_LastInit\000\000\000\000TExec_Repop\000FightsBoard_AtLoad\000\000FightWave_LastInit\000\000F"
    "ightWave_FirstInit\000FightSituation_Deactivate_CB\000\000\000\000FightSituation_FinishWaveWitho"
    "utDespawn_CB\000\000FightSituation_ChallengeFailed_CB\000\000\000\000\000\000\000FightSituation_"
    "FinishWaveWithDespawn_CB\000FightSituation_EnableForWalkthroughLevel_CB\000FightSituation_Enable"
    "CriticalAndRepop_CB\000\000\000\000FightSituation_ReInit_CB\000\000\000\000FightSituation_Enable"
    "Critical_CB\000\000\000\000FightSituation_FinishSituation_CB\000\000\000\000\000\000\000FightSit"
    "uation_StartFighting_CB\000FightSituation_Activate_CB\000\000ChestSpawner_LastInit\000\000\000Ch"
    "estSpawner_Spawn_CB\000\000\000SafePlaceManager_OnUnapply\000\000SafePlaceManager_FirstInit\000\000"
    "SafePlaceManager_OnDestroy\000\000PathManager_FirstInit\000\000\000PathManager_OnDestroy\000\000"
    "\000MenuOut_FirstInit\000\000\000CBMagmaMenuOut\000\000Trigger_Receiver_Reset\000\000Trigger_Rec"
    "eiver_Decrease\000\000\000Trigger_Receiver_Increase\000\000\000Weapon_FirstInit\000\000\000\000W"
    "eapon_LastInit\000Weapon_OnDestroy\000\000\000\000\000\000\000\000Weapon_SfxFeedbackShoot\000PC_"
    "MagmaCallback\000\000\000\000PC_LastInit\000PC_FirstInit\000\000\000\000PawnPlr_LastInit\000\000"
    "\000\000PawnPlr_SetupWeaponMsk\000\000PawnPlr_CB_Magma\000\000\000\000PawnPlr_CB_Sfx\000\000Pawn"
    "Plr_FirstInit\000\000\000PawnPlr_CB_Sound\000\000\000\000PawnPlr_CB_FinishKillHit\000\000\000\000"
    "CB_Destroy\000\000Tutorial_OnDestroy\000\000RS2_Tutorial_LastInit\000\000\000TExec_AppearanceM_F"
    "irstInit\000TExec_AppearanceM_GotoNext\000\000TExec_AppearanceM_Goto\000\000TExec_AppearanceM_Go"
    "toRandom\000\000\000\000SafePlace_Teleporter_WaitForLoading\000SafePlace_Teleporter_LastInit\000"
    "\000\000TExec_AFX_FadeRequest\000\000\000SfxManager_LastInit\000SfxManager_FirstInit\000\000\000"
    "\000TExec_MinimapBeacon_Display\000TExec_MinimapBeacon_Undisplay\000\000\000TExec_MinimapBeacon_"
    "ModifyIcon\000\000Trigger_Receiver_FirstInit\000\000TExec_DoorSimple_Open\000\000\000DoorSimple_"
    "LastInit\000TExec_DoorSimple_Close\000\000TgtMgr_LastInit\000PawnPlr_SetHooking\000\000TExec_Det"
    "tachObjectFromPlayer\000\000\000TExec_TeleportPlayer\000\000\000\000TExec_AttachObjectToPlayer\000"
    "\000TExec_ObstacleCross_Enter\000\000\000TExec_ObstacleCross_Leave\000\000\000PawnPlr_CB_BeforeA"
    "pply\000\000TExec_FallClimb_Enter\000\000\000TExec_FallClimb_Leave\000\000\000TExec_SectorsToKee"
    "pActive\000\000\000PawnPlr_CB_AfterApply\000\000\000TTest_DetectButtonJustPressed\000\000\000TTe"
    "st_DetectSlash\000\000\000TTest_DetectStick\000\000\000TTest_SlashDetected\000TTest_SlashPowerTy"
    "peLight\000\000\000TTest_DetectButton\000\000TTest_SlashLightPowerDown\000\000\000\000\000\000\000"
    "TTest_DetectNunchukMove\000LoadingManager_LastInit\000RS2_LoadingManager_ManagerCallback\000\000"
    "LoadingManager_FirstInit\000\000\000\000TTest_IsLoadingFinished\000TExec_LoadGroup\000AIGrid_Fir"
    "stInit\000\000\000\000\000\000\000\000TExec_LoadTrainingDummy\000TExec_ResetTutorial\000TExec_Un"
    "lockTutorial\000\000\000\000SwitchWMP_Sfx_Deactive_CB\000\000\000SwitchWMP_Sfx_Active_CB\000Swit"
    "chWMP__LastInit\000ShopManager_LastInit\000\000\000\000ShopManager_FirstInit\000\000\000T_PathMa"
    "nager_ObjectifHideWay\000\000\000T_PathManager_ObjectifShowWay\000\000\000\000\000\000\000TExec_"
    "PathKey_SetActive\000TExec_PathKey_SetWayToGoal\000\000\000\000\000\000TExec_PathKey_SetClosed\000"
    "Minimap_FirstInit\000\000\000Minimap_LastInit\000\000\000\000Minimap_OnDestroy\000\000\000SliceV"
    "olume_DestroyUnregister\000\000\000SliceVolume_LastInit\000\000\000\000TTest_IsAnEnemyLaunchingA"
    "ntiSpamAttack\000\000\000\000\000\000TTest_EnemyLaunchedStrongGuardBreakerHorizontal\000TTest_En"
    "emyLaunchedStrongGuardBreakerVertical\000\000\000TTest_ShouldEnemyCounterSpam\000\000\000\000TTe"
    "st_IsAnEnemyLaunchedCounterSpam\000\000TTest_PlayerWalkthroughLevel\000\000\000\000\000\000\000\000"
    "TExec_SetPlayerWalkthroughLevel\000TExec_TeleportLoadAndWalkthrough\000\000\000\000InputBase_Fir"
    "stInit\000GEEA_Mover_OnDestroy\000\000\000\000GEEA_Mover_FirstInit\000\000\000\000Tutorial_Dummy"
    "_OnDestroy\000\000\000\000AppearanceManager_FirstInit\000SafePlace_Character_FirstInit\000\000\000"
    "FightWave_Deactivate_CB\000FightWave_Activate_CB\000\000\000RS2_TutorialManager_FirstInit\000\000"
    "\000Spinner_LastInit\000\000\000\000Spinner_FirstInit\000\000\000RS2_CheckpointableState_FirstIn"
    "it\000\000\000TExec_State_Change\000\000SafePlaceManager_TeleportMap_LastInit\000\000\000Hud_Fir"
    "stInit\000\000\000TExec_DamanagingVolume_Activate\000TExec_DamanagingVolume_Deactivate\000\000\000"
    "CB_OnActivateUTrigger\000\000\000BashDoor_NotifyDluLoading\000\000\000TExec_BashDoor_TriggerOpen"
    "\000\000TExec_BashDoor_TriggerClose\000TExec_LoadingDoor_SetLoadingActive\000\000CB_LoadingDoor_"
    "Gateway\000\000TExec_NotifyDluLoading\000\000EnemyManager_LastInit\000\000\000EnemyManager_First"
    "Init\000\000BarksManager_FirstInit\000\000BarksManager_LoadingCallback\000\000\000\000BarksManag"
    "er_DoSetup\000\000\000\000\000\000\000\000Enemy_OnDestroy\000Enemy_AfterApplyAnimation\000\000\000"
    "TExec_Objective_Complete\000\000\000\000InventoryManager_LastInit\000\000\000InventoryManager_Fi"
    "rstInit\000\000SafePlaceManager_Dojo_OnDestroy\000SVF_Init\000\000\000\000SVF_BeforeDestroy\000\000"
    "\000CrossDoor_PullLat_InitCB\000\000\000\000\000\000\000\000LoadDoor_InitCB\000Shockwave_LastIni"
    "t\000\000MsnManager_FirstInit\000\000\000\000Woodman_DestroyUnregister\000\000\000Fence_DestroyU"
    "nregister\000Breakable_StateLess_OnApply\000Breakable_StateLess_OnDestroy\000\000\000Subtitles_C"
    "allback\000\000TExec_DoorDevice_SetLocked\000\000TExec_DoorDevice_SetHacked\000\000TExec_CineCam"
    "Settings\000\000\000TExec_CamMode\000\000\000LoadingMonitor_ManagerCallback\000\000RTCActivator_"
    "TExec_CamBlendRequest\000\000\000\000\000\000TExec_Geea_Repulseur_UnActivate\000TExec_Geea_Repul"
    "seur_Activate\000\000\000SwingerShaker_LastInit\000\000SwingerShaker_Explode\000\000\000Breakabl"
    "e_FirstInit\000CBMagmaHud\000\000LoadingDoor_Reset\000\000\000FightSpawnPoint_Deactivate_CB\000\000"
    "\000\000\000\000\000FightSpawnPoint_IfDeactivate_CB\000FightSpawnPoint_Activate_CB\000\000\000\000"
    "\000FightSituation_LastInit\000FightSituation_FirstInit\000\000\000\000SAV_Callback\000\000\000\000"
    "SAV_MagmaCallback\000\000\000SAV_FirstInit\000\000\000CheckPointMgr_FirstInit\000TExec_SaveCheck"
    "Point\000\000\000\000CheckPointMgr_ActualCBCheckpoint\000\000\000\000RTCActivator_FirstInit\000\000"
    "Geea_Spawner_OnDestroy\000\000\000\000\000\000Mover_FirstInit\000CliffNotifier_OnDestroy\000Acti"
    "onnable_LastInit\000\000\000\000Actionnable_Sfx_Active_CB\000\000\000Actionnable_FirstInit\000\000"
    "\000Actionnable_Sfx_Deactive_CB\000TExec_Sound_Stop\000\000\000\000TExec_Sound_PlayTxg\000TExec_"
    "Sound_Play\000\000\000\000TExec_Music_RemoveCurrentRequest\000\000\000\000TExec_Music_AddRequest"
    "\000\000MinimapBeacon_LastInit\000\000Dialog_FirstInit\000\000\000\000\000\000\000\000TriggerVol"
    "ume_FirstInit\000Trigger_Gateway_ManagerCallback\000FightSpawnPoint_LastInit\000\000\000\000Figh"
    "tSpawnPoint_FirstInit\000\000\000QuestManager_LastInit\000\000\000QuestManager_FirstInit\000\000"
    "PlrPower_Earthquake_LastInit\000\000\000\000AutoTracking_Last_Init\000\000BigDestroyable_FirstIn"
    "it\000\000\000\000BigDestroyable_Destroy_CB\000\000\000SafePlaceManager_Sheriff_OnLoad\000SafePl"
    "aceManager_Sheriff_OnDestroy\000\000PC_DisplayPointer\000\000\000TExec_SetPlayerActive\000\000\000"
    "CamFPS_CB_AfterApply\000\000\000\000AEVT_CB_AfterApply\000\000PickUp_OnEngineDestroy\000\000Pick"
    "Up_FirstInit\000\000\000\000TriggerVolumeOriented_FirstInit\000WeaponAssaultRifle_FirstInit\000\000"
    "\000\000RestartPoint_UpdateUniverseValue\000\000\000\000PlrPower_Shockwave_LastInit\000SafeLock_"
    "LastInit\000\000\000\000\000\000\000Timer_FirstInit\000TExec_BackGen_PoolActiveSet\000PickUp_Wea"
    "pon_Disable_CB\000\000\000\000PickUp_Weapon_BossStop_CB\000\000\000PickUpQuest_FirstInit\000\000"
    "\000SfxGroup_LastInit\000\000\000DoorDevice_FirstInit\000\000\000\000Elevator_LastInit\000\000\000"
    "Elevator_FirstInit\000\000Swinger_LastInit\000\000\000\000PickUpSpawner_Token_DestroyToken\000\000"
    "\000\000BarksBank_OnDestroy\000StatManager_FirstInit\000\000\000InputManager_FirstInit\000\000Pi"
    "ckUp_CallbackUnApply\000\000\000\000\000\000SafePlaceMissionBoard_OnDestroy\000SafePlaceManager_"
    "Shop_Activate\000\000PathKey_LastInit\000\000\000\000Weapon_Upgrade\000\000MsgManager_SendMessag"
    "e_CB\000"
;

extern "C" void* SCR2CPP_pfn_GetModelRuleFunctions() {
    return 0;
}

extern "C" P0134_TriggerFn SCR2CPP_pfn_GetTriggerFunction(long id, const char* name) {
    const char* s = P0134_names;
    switch (id) {
    case 0xf3042a5:
        break;
    case 0x1c300cba:
        break;
    case 0x7e305397:
        break;
    case 0x1d30052c:
        if (!STD_strcmp(name, s + 0xb0)) return RS2_Timer_libs::TRIGGER_TExec_Timer_Deactivate;
        if (!STD_strcmp(name, s + 0xc8)) return RS2_Timer_libs::TRIGGER_TExec_Timer_Reset;
        if (!STD_strcmp(name, s + 0xdc)) return RS2_Timer_libs::TRIGGER_TExec_Timer_Activate;
        if (!STD_strcmp(name, s + 0xf4)) return RS2_Timer_libs::TRIGGER_TExec_Timer_Start;
        if (!STD_strcmp(name, s + 0x108)) return RS2_Timer_libs::TRIGGER_TExec_Timer_Pause;
        return 0;
    case 0x1d3015de:
        if (!STD_strcmp(name, s + 0x11c)) return RS2_Spinner_libs::TRIGGER_TExec_Spinner_SetRotationY;
        if (!STD_strcmp(name, s + 0x138)) return RS2_Spinner_libs::TRIGGER_TExec_Spinner_SetRotationZ;
        if (!STD_strcmp(name, s + 0x154)) return RS2_Spinner_libs::TRIGGER_TExec_Spinner_Activate;
        if (!STD_strcmp(name, s + 0x16c)) return RS2_Spinner_libs::TRIGGER_TExec_Spinner_RotationChangeOrder;
        if (!STD_strcmp(name, s + 0x190)) return RS2_Spinner_libs::TRIGGER_TExec_Spinner_SetRotationX;
        return 0;
    case 0x1d3001d4:
        if (!STD_strcmp(name, s + 0x1ac)) return RS2_Mover_libs::TRIGGER_TExec_Mover_PlayFromStart;
        if (!STD_strcmp(name, s + 0x1c8)) return RS2_Mover_libs::TRIGGER_TExec_Mover_LockKey;
        if (!STD_strcmp(name, s + 0x1dc)) return RS2_Mover_libs::TRIGGER_TExec_Mover_DeactivateOnPlace;
        if (!STD_strcmp(name, s + 0x1fc)) return RS2_Mover_libs::TRIGGER_TExec_Mover_PauseAnim;
        if (!STD_strcmp(name, s + 0x214)) return RS2_Mover_libs::TRIGGER_TExec_Mover_SwitchDirection;
        if (!STD_strcmp(name, s + 0x230)) return RS2_Mover_libs::TRIGGER_CB_Mover_Sfx;
        if (!STD_strcmp(name, s + 0x240)) return RS2_Mover_libs::TRIGGER_TExec_Mover_PlayReverse;
        if (!STD_strcmp(name, s + 0x258)) return RS2_Mover_libs::TRIGGER_TExec_Mover_PlayAnim;
        if (!STD_strcmp(name, s + 0x270)) return RS2_Mover_libs::TRIGGER_TExec_Mover_GoNextBlockReverse;
        if (!STD_strcmp(name, s + 0x290)) return RS2_Mover_libs::TRIGGER_TExec_Mover_StopAnim;
        if (!STD_strcmp(name, s + 0x2a8)) return RS2_Mover_libs::TRIGGER_TExec_Mover_GoToThroughtBlock;
        if (!STD_strcmp(name, s + 0x2c8)) return RS2_Mover_libs::TRIGGER_TExec_Mover_Activate;
        if (!STD_strcmp(name, s + 0x2e0)) return RS2_Mover_libs::TRIGGER_TExec_Mover_GoNextBlockNormal;
        if (!STD_strcmp(name, s + 0x300)) return RS2_Mover_libs::TRIGGER_TExec_Mover_TeleportTo;
        if (!STD_strcmp(name, s + 0x318)) return RS2_Mover_libs::TRIGGER_TExec_Mover_PlayNormal;
        if (!STD_strcmp(name, s + 0x330)) return RS2_Mover_libs::TRIGGER_TExec_Mover_UnlockKey;
        return 0;
    case 0x7e30680e:
        if (!STD_strcmp(name, s + 0x348)) return RS2_MissionBoard_libs::TRIGGER_RS2_MissionBoard_OnDestroy;
        if (!STD_strcmp(name, s + 0x364)) return RS2_MissionBoard_libs::TRIGGER_RS2_MissionBoard_FirstInit;
        return 0;
    case 0x1d30069a:
        if (!STD_strcmp(name, s + 0x380)) return RS2_Elevator_libs::TRIGGER_TExec_Elevator_NotifyFloor;
        if (!STD_strcmp(name, s + 0x39c)) return RS2_Elevator_libs::TRIGGER_TExec_Elevator_GoDown;
        if (!STD_strcmp(name, s + 0x3b4)) return RS2_Elevator_libs::TRIGGER_TExec_Elevator_GoNext;
        if (!STD_strcmp(name, s + 0x3cc)) return RS2_Elevator_libs::TRIGGER_TExec_Elevator_GotoFloor;
        if (!STD_strcmp(name, s + 0x3e8)) return RS2_Elevator_libs::TRIGGER_TExec_Elevator_SyncPlayer;
        if (!STD_strcmp(name, s + 0x404)) return RS2_Elevator_libs::TRIGGER_TExec_Elevator_GoUp;
        return 0;
    case 0x7e3013fd:
        if (!STD_strcmp(name, s + 0x418)) return RS2_PickUpSpawner_libs::TRIGGER_PickUpSpawner_FirstInit;
        if (!STD_strcmp(name, s + 0x430)) return RS2_PickUpSpawner_libs::TRIGGER_TExec_PickUpSpawner_Spawn;
        return 0;
    case 0x1b30787b:
        if (!STD_strcmp(name, s + 0x450)) return RS2_SfxGroup_libs::TRIGGER_SfxTrigger_Stop;
        if (!STD_strcmp(name, s + 0x460)) return RS2_SfxGroup_libs::TRIGGER_SfxTrigger_Play_Once;
        if (!STD_strcmp(name, s + 0x478)) return RS2_SfxGroup_libs::TRIGGER_SfxTrigger_Play_Loop;
        if (!STD_strcmp(name, s + 0x490)) return RS2_SfxGroup_libs::TRIGGER_SfxTrigger_Free;
        if (!STD_strcmp(name, s + 0x4a0)) return RS2_SfxGroup_libs::TRIGGER_SfxGroup_OnDestroy;
        if (!STD_strcmp(name, s + 0x4b4)) return RS2_SfxGroup_libs::TRIGGER_SfxTrigger_Play_AutoStopLoop;
        return 0;
    case 0x1d300791:
        if (!STD_strcmp(name, s + 0x4d4)) return RS2_MinimapManager_libs::TRIGGER_TMinimapManager_PathGoalRemove;
        if (!STD_strcmp(name, s + 0x4f4)) return RS2_MinimapManager_libs::TRIGGER_TMinimapManager_PathKey_Open;
        if (!STD_strcmp(name, s + 0x514)) return RS2_MinimapManager_libs::TRIGGER_TExec_MinimapManager_Show;
        if (!STD_strcmp(name, s + 0x530)) return RS2_MinimapManager_libs::TRIGGER_TMinimapManager_PathKey_Close;
        if (!STD_strcmp(name, s + 0x550)) return RS2_MinimapManager_libs::TRIGGER_MinimapManager_FirstInit;
        if (!STD_strcmp(name, s + 0x56c)) return RS2_MinimapManager_libs::TRIGGER_TExec_MinimapManager_Hide;
        if (!STD_strcmp(name, s + 0x588)) return RS2_MinimapManager_libs::TRIGGER_MinimapManager_LastInit;
        if (!STD_strcmp(name, s + 0x5a0)) return RS2_MinimapManager_libs::TRIGGER_TExec_MinimapManager_FightModeOff;
        if (!STD_strcmp(name, s + 0x5c4)) return RS2_MinimapManager_libs::TRIGGER_TExec_MinimapManager_ChangeMapPart;
        if (!STD_strcmp(name, s + 0x5e8)) return RS2_MinimapManager_libs::TRIGGER_TExec_MinimapManager_FightModeOn;
        if (!STD_strcmp(name, s + 0x60c)) return RS2_MinimapManager_libs::TRIGGER_TMinimapManager_PathGoalAdd;
        if (!STD_strcmp(name, s + 0x628)) return RS2_MinimapManager_libs::TRIGGER_TExec_MinimapManager_ShowForced;
        return 0;
    case 0xaa304181:
        if (!STD_strcmp(name, s + 0x648)) return RS2_MinimapAreaTrigger_libs::TRIGGER_TExec_MinimapAeraTrigger_SetClosed;
        if (!STD_strcmp(name, s + 0x66c)) return RS2_MinimapAreaTrigger_libs::TRIGGER_TExec_MinimapAreaTrigger_GotoPartBeforeTrigger;
        if (!STD_strcmp(name, s + 0x69c)) return RS2_MinimapAreaTrigger_libs::TRIGGER_MinimapAeraTrigger_LastInit;
        if (!STD_strcmp(name, s + 0x6b8)) return RS2_MinimapAreaTrigger_libs::TRIGGER_TExec_MinimapAreaTrigger_GotoPartAfterTrigger;
        return 0;
    case 0x4d31235e:
        if (!STD_strcmp(name, s + 0x6e8)) return RS2_Hud_libs::TRIGGER_TExec_DisplayAmmo;
        if (!STD_strcmp(name, s + 0x6fc)) return RS2_Hud_libs::TRIGGER_TExec_StartDialogs;
        if (!STD_strcmp(name, s + 0x710)) return RS2_Hud_libs::TRIGGER_TExec_DisplayTextOnHUD_ON;
        if (!STD_strcmp(name, s + 0x72c)) return RS2_Hud_libs::TRIGGER_TExec_ShowInteractButton;
        if (!STD_strcmp(name, s + 0x748)) return RS2_Hud_libs::TRIGGER_TExec_StartEnemyDialogs;
        if (!STD_strcmp(name, s + 0x760)) return RS2_Hud_libs::TRIGGER_TExec_LaunchMessageScreen;
        if (!STD_strcmp(name, s + 0x77c)) return RS2_Hud_libs::TRIGGER_TExec_DisplayTextOnHUD_OFF;
        return 0;
    case 0xaa301174:
        if (!STD_strcmp(name, s + 0x798)) return RS2_DoorTeleporter_libs::TRIGGER_DoorTeleporter_LastInit;
        return 0;
    case 0xaa300e90:
        if (!STD_strcmp(name, s + 0x7b0)) return RS2_CrossDoor_libs::TRIGGER_CrossDoor_InitCB;
        if (!STD_strcmp(name, s + 0x7c4)) return RS2_CrossDoor_libs::TRIGGER_TExec_CrossDoor_StartLoading;
        if (!STD_strcmp(name, s + 0x7e4)) return RS2_CrossDoor_libs::TRIGGER_CB_CrossDoor_Gateway;
        if (!STD_strcmp(name, s + 0x7fc)) return RS2_CrossDoor_libs::TRIGGER_TExec_CrossDoor_Open;
        return 0;
    case 0x7300262:
        if (!STD_strcmp(name, s + 0x814)) return RS2_EnemyManager_libs::TRIGGER_EnemyManager_StartFighting_CB;
        return 0;
    case 0x1b30806b:
        if (!STD_strcmp(name, s + 0x834)) return RS2_Enemy_libs::TRIGGER_Enemy_CB_Sound;
        if (!STD_strcmp(name, s + 0x844)) return RS2_Enemy_libs::TRIGGER_Enemy_CB_Sfx;
        if (!STD_strcmp(name, s + 0x858)) return RS2_Enemy_libs::TRIGGER_Enemy_FirstInit;
        return 0;
    case 0x1000012f:
        if (!STD_strcmp(name, s + 0x868)) return RS2_Spawner_Player_libs::TRIGGER_Spawner_FirstInit;
        if (!STD_strcmp(name, s + 0x87c)) return RS2_Spawner_Player_libs::TRIGGER_Spawner_SetupMasks;
        if (!STD_strcmp(name, s + 0x890)) return RS2_Spawner_Player_libs::TRIGGER_Spawner_OnDestroy;
        return 0;
    case 0x1d300182:
        if (!STD_strcmp(name, s + 0x8a4)) return RS2_QuestManager_libs::TRIGGER_TExec_QuestManager_AdvanceToQuest;
        if (!STD_strcmp(name, s + 0x8c8)) return RS2_QuestManager_libs::TRIGGER_TExec_QuestManager_ObjectiveStart;
        if (!STD_strcmp(name, s + 0x8ec)) return RS2_QuestManager_libs::TRIGGER_TExec_QuestManager_QuestUpdate;
        if (!STD_strcmp(name, s + 0x90c)) return RS2_QuestManager_libs::TRIGGER_TExec_QuestManager_ObjectiveUpdate;
        if (!STD_strcmp(name, s + 0x930)) return RS2_QuestManager_libs::TRIGGER_TExec_QuestManager_UnlockSafePlaceVideo;
        if (!STD_strcmp(name, s + 0x958)) return RS2_QuestManager_libs::TRIGGER_TExec_QuestManager_CompleteQuest;
        if (!STD_strcmp(name, s + 0x97c)) return RS2_QuestManager_libs::TRIGGER_TExec_QuestManager_SetDefaultObjectiveVerbose;
        if (!STD_strcmp(name, s + 0x9ac)) return RS2_QuestManager_libs::TRIGGER_TExec_QuestManager_SetDefaultSafePlace;
        if (!STD_strcmp(name, s + 0x9d4)) return RS2_QuestManager_libs::TRIGGER_TExec_QuestManager_ObjectiveVerbose;
        if (!STD_strcmp(name, s + 0x9f8)) return RS2_QuestManager_libs::TRIGGER_TExec_QuestManager_ActivateQuest;
        return 0;
    case 0x1d30016e:
        if (!STD_strcmp(name, s + 0xa20)) return RS2_Quest_libs::TRIGGER_Quest_OnDestroy;
        if (!STD_strcmp(name, s + 0xa30)) return RS2_Quest_libs::TRIGGER_Quest_FirstInit;
        if (!STD_strcmp(name, s + 0xa40)) return RS2_Quest_libs::TRIGGER_Quest_LastInit;
        return 0;
    case 0xa0002434:
        if (!STD_strcmp(name, s + 0xa50)) return RS2_PlayerController_libs::TRIGGER_TTest_PlayerIsSpamming;
        if (!STD_strcmp(name, s + 0xa68)) return RS2_PlayerController_libs::TRIGGER_TExec_RTC_CameraBlock;
        return 0;
    case 0x10000113:
        if (!STD_strcmp(name, s + 0xa80)) return RS2_PlayerController_libs::TRIGGER_TExec_LaunchRumble;
        if (!STD_strcmp(name, s + 0xa98)) return RS2_PlayerController_libs::TRIGGER_TExec_SetMagnumInfiniteAmmoArea;
        if (!STD_strcmp(name, s + 0xab8)) return RS2_PlayerController_libs::TRIGGER_PC_PickUpKatana_CB;
        if (!STD_strcmp(name, s + 0xacc)) return RS2_PlayerController_libs::TRIGGER_TTest_IsLocked;
        if (!STD_strcmp(name, s + 0xadc)) return RS2_PlayerController_libs::TRIGGER_PC_SetupPowers_CB;
        if (!STD_strcmp(name, s + 0xaf0)) return RS2_PlayerController_libs::TRIGGER_TExec_ForceLookAtTarget;
        if (!STD_strcmp(name, s + 0xb08)) return RS2_PlayerController_libs::TRIGGER_PC_AddRemoveWeapons_CB;
        if (!STD_strcmp(name, s + 0xb20)) return RS2_PlayerController_libs::TRIGGER_TTest_ObjectIsPointed;
        if (!STD_strcmp(name, s + 0xb38)) return RS2_PlayerController_libs::TRIGGER_PC_SetupAdvancedPowers_CB;
        if (!STD_strcmp(name, s + 0xb54)) return RS2_PlayerController_libs::TRIGGER_TExec_SetDashAbility;
        if (!STD_strcmp(name, s + 0xb70)) return RS2_PlayerController_libs::TRIGGER_PC_PickUpGun_CB;
        if (!STD_strcmp(name, s + 0xb80)) return RS2_PlayerController_libs::TRIGGER_TTest_HasAmmo;
        return 0;
    case 0x8301710:
        if (!STD_strcmp(name, s + 0xb90)) return RS2_InputManager_libs::TRIGGER_InputManager_ExitInput_None;
        if (!STD_strcmp(name, s + 0xbac)) return RS2_InputManager_libs::TRIGGER_InputManager_ExitInput_Rodeo;
        if (!STD_strcmp(name, s + 0xbcc)) return RS2_InputManager_libs::TRIGGER_InputManager_ExitInput_SplashScreen;
        if (!STD_strcmp(name, s + 0xbf0)) return RS2_InputManager_libs::TRIGGER_InputManager_ExitInput_MenuOut;
        if (!STD_strcmp(name, s + 0xc10)) return RS2_InputManager_libs::TRIGGER_InputManager_EnterInput_RollingWiideo;
        if (!STD_strcmp(name, s + 0xc38)) return RS2_InputManager_libs::TRIGGER_InputManager_UpdateInput_Game;
        if (!STD_strcmp(name, s + 0xc58)) return RS2_InputManager_libs::TRIGGER_InputManager_UpdateInput_SafePlace;
        if (!STD_strcmp(name, s + 0xc7c)) return RS2_InputManager_libs::TRIGGER_InputManager_EnterInput_SplashScreen;
        if (!STD_strcmp(name, s + 0xca4)) return RS2_InputManager_libs::TRIGGER_InputManager_EnterInput_Ingredient;
        if (!STD_strcmp(name, s + 0xcc8)) return RS2_InputManager_libs::TRIGGER_InputManager_UpdateInput_InGameWiideo;
        if (!STD_strcmp(name, s + 0xcf0)) return RS2_InputManager_libs::TRIGGER_InputManager_UpdateInput_Ingredient;
        if (!STD_strcmp(name, s + 0xd14)) return RS2_InputManager_libs::TRIGGER_InputManager_UpdateInput_DebugMenu;
        if (!STD_strcmp(name, s + 0xd38)) return RS2_InputManager_libs::TRIGGER_InputManager_EnterInput_SafePlace;
        if (!STD_strcmp(name, s + 0xd5c)) return RS2_InputManager_libs::TRIGGER_TExec_InputManager_PushContext;
        if (!STD_strcmp(name, s + 0xd7c)) return RS2_InputManager_libs::TRIGGER_InputManager_UpdateInput_Rodeo;
        if (!STD_strcmp(name, s + 0xda0)) return RS2_InputManager_libs::TRIGGER_InputManager_EnterInput_MenuOut;
        if (!STD_strcmp(name, s + 0xdc0)) return RS2_InputManager_libs::TRIGGER_InputManager_ExitInput_SafePlace;
        if (!STD_strcmp(name, s + 0xde4)) return RS2_InputManager_libs::TRIGGER_InputManager_ExitInput_InGameWiideo;
        if (!STD_strcmp(name, s + 0xe08)) return RS2_InputManager_libs::TRIGGER_InputManager_ExitInput_Ingredient;
        if (!STD_strcmp(name, s + 0xe2c)) return RS2_InputManager_libs::TRIGGER_InputManager_EnterInput_None;
        if (!STD_strcmp(name, s + 0xe4c)) return RS2_InputManager_libs::TRIGGER_InputManager_UpdateInput_MenuOut;
        if (!STD_strcmp(name, s + 0xe70)) return RS2_InputManager_libs::TRIGGER_InputManager_UpdateInput_None;
        if (!STD_strcmp(name, s + 0xe90)) return RS2_InputManager_libs::TRIGGER_InputManager_ExitInput_RollingWiideo;
        if (!STD_strcmp(name, s + 0xeb8)) return RS2_InputManager_libs::TRIGGER_InputManager_EnterInput_InGameWiideo;
        if (!STD_strcmp(name, s + 0xee0)) return RS2_InputManager_libs::TRIGGER_TExec_InputManager_PopContext;
        if (!STD_strcmp(name, s + 0xf00)) return RS2_InputManager_libs::TRIGGER_InputManager_UpdateInput_Pause;
        if (!STD_strcmp(name, s + 0xf20)) return RS2_InputManager_libs::TRIGGER_InputManager_EnterInput_Rodeo;
        if (!STD_strcmp(name, s + 0xf40)) return RS2_InputManager_libs::TRIGGER_InputManager_UpdateInput_RollingWiideo;
        if (!STD_strcmp(name, s + 0xf68)) return RS2_InputManager_libs::TRIGGER_InputManager_UpdateInput_CustomSensibilityMenu;
        if (!STD_strcmp(name, s + 0xf98)) return RS2_InputManager_libs::TRIGGER_InputManager_UpdateInput_SplashScreen;
        return 0;
    case 0xe308a3f:
        if (!STD_strcmp(name, s + 0xfc0)) return RS2_Cam_FPS_libs::TRIGGER_CamFPS_FirstInit;
        if (!STD_strcmp(name, s + 0xfd4)) return RS2_Cam_FPS_libs::TRIGGER_TExec_CamFPS_Shake;
        if (!STD_strcmp(name, s + 0xfe8)) return RS2_Cam_FPS_libs::TRIGGER_TExec_CamFPS_ResetShake;
        if (!STD_strcmp(name, s + 0x1000)) return RS2_Cam_FPS_libs::TRIGGER_TExec_CamFPS_TrainShake;
        if (!STD_strcmp(name, s + 0x1018)) return RS2_Cam_FPS_libs::TRIGGER_CamFPS_LastInit;
        return 0;
    case 0xf3050f7:
        if (!STD_strcmp(name, s + 0x1028)) return RS2_Actor_libs::TRIGGER_TTest_IsActive;
        if (!STD_strcmp(name, s + 0x1038)) return RS2_Actor_libs::TRIGGER_TExec_Activate;
        if (!STD_strcmp(name, s + 0x1048)) return RS2_Actor_libs::TRIGGER_TExec_GiveDamage;
        if (!STD_strcmp(name, s + 0x105c)) return RS2_Actor_libs::TRIGGER_TExec_RegisterForTargetting;
        if (!STD_strcmp(name, s + 0x1078)) return RS2_Actor_libs::TRIGGER_TExec_SetCurrentHealth;
        if (!STD_strcmp(name, s + 0x1090)) return RS2_Actor_libs::TRIGGER_TTest_IsDead;
        return 0;
    case 0xf3042a6:
        if (!STD_strcmp(name, s + 0x10a0)) return TRIGGER_TExec_LoadWorld;
        if (!STD_strcmp(name, s + 0x10b0)) return TRIGGER_TExec_PlayLoopVideo;
        if (!STD_strcmp(name, s + 0x10c4)) return TRIGGER_TExec_ResetEvent;
        if (!STD_strcmp(name, s + 0x10d8)) return TRIGGER_TExec_Destroy;
        if (!STD_strcmp(name, s + 0x10e8)) return TRIGGER_TExec_PlayIngameVideo;
        if (!STD_strcmp(name, s + 0x1100)) return TRIGGER_TExec_MergeActionKits;
        if (!STD_strcmp(name, s + 0x1118)) return TRIGGER_TExec_PreloadBink;
        if (!STD_strcmp(name, s + 0x1130)) return TRIGGER_TExec_ObjRender;
        if (!STD_strcmp(name, s + 0x1140)) return TRIGGER_TExec_ObjGRPRender;
        if (!STD_strcmp(name, s + 0x1154)) return TRIGGER_TExec_RumbleOnWiimote;
        if (!STD_strcmp(name, s + 0x116c)) return TRIGGER_TExec_Teleport;
        if (!STD_strcmp(name, s + 0x1180)) return TRIGGER_TExec_GaoControlFlagSet;
        if (!STD_strcmp(name, s + 0x1198)) return TRIGGER_TExec_MultiObjActiveAndRender;
        if (!STD_strcmp(name, s + 0x11b8)) return TRIGGER_TExec_ObjActive;
        if (!STD_strcmp(name, s + 0x11c8)) return TRIGGER_TExec_ObjGRPActive;
        if (!STD_strcmp(name, s + 0x11e0)) return TRIGGER_TExec_MdfActive;
        if (!STD_strcmp(name, s + 0x11f0)) return TRIGGER_TExec_PreLoadGroupWithStartPoint;
        if (!STD_strcmp(name, s + 0x1214)) return TRIGGER_TExec_FlushLevel;
        if (!STD_strcmp(name, s + 0x1228)) return TRIGGER_TExec_GameFinished;
        if (!STD_strcmp(name, s + 0x123c)) return TRIGGER_TExec_ActivatePortal;
        if (!STD_strcmp(name, s + 0x1254)) return TRIGGER_TExec_PlayIntroVideo;
        if (!STD_strcmp(name, s + 0x126c)) return TRIGGER_TExec_MultiObjRender;
        if (!STD_strcmp(name, s + 0x1284)) return TRIGGER_TExec_StopAllVideos;
        if (!STD_strcmp(name, s + 0x1298)) return TRIGGER_TExec_MultiObjActive;
        if (!STD_strcmp(name, s + 0x12b0)) return TRIGGER_TExec_MultiMdfActive;
        if (!STD_strcmp(name, s + 0x12c8)) return TRIGGER_TExec_PreLoadGroupWiideo;
        if (!STD_strcmp(name, s + 0x12e4)) return TRIGGER_TExec_PlayRodeoVideo;
        return 0;
    case 0xf3042a4:
        if (!STD_strcmp(name, s + 0x12fc)) return TRIGGER_TTest_CustomBitInBV;
        if (!STD_strcmp(name, s + 0x1310)) return TRIGGER_TTest_KeyPressed;
        if (!STD_strcmp(name, s + 0x1324)) return TRIGGER_TTest_False;
        if (!STD_strcmp(name, s + 0x1330)) return TRIGGER_TTest_ObjectActive;
        if (!STD_strcmp(name, s + 0x1348)) return TRIGGER_TTest_PivotInBV;
        if (!STD_strcmp(name, s + 0x1358)) return TRIGGER_TTest_JoyButtonPressed;
        if (!STD_strcmp(name, s + 0x1370)) return TRIGGER_TTest_MainActor;
        if (!STD_strcmp(name, s + 0x1380)) return TRIGGER_TTest_KindOfObjInBV;
        if (!STD_strcmp(name, s + 0x1394)) return TRIGGER_TTest_OBJ_CustomBits;
        if (!STD_strcmp(name, s + 0x13ac)) return TRIGGER_TTest_ActorPlayedPivotInBV;
        if (!STD_strcmp(name, s + 0x13c8)) return TRIGGER_TTest_JoyButtonJustPressed;
        if (!STD_strcmp(name, s + 0x13e4)) return TRIGGER_TTest_ObjIsOnScreen;
        if (!STD_strcmp(name, s + 0x13f8)) return TRIGGER_TTest_True;
        return 0;
    case 0x4d316e92:
        if (!STD_strcmp(name, s + 0x1404)) return TRIGGER_Callback_200;
        if (!STD_strcmp(name, s + 0x1414)) return TRIGGER_Callback_101;
        if (!STD_strcmp(name, s + 0x1424)) return TRIGGER_Callback_1000;
        if (!STD_strcmp(name, s + 0x1434)) return TRIGGER_Callback_110;
        if (!STD_strcmp(name, s + 0x1444)) return TRIGGER_Callback_100;
        return 0;
    case 0x4d315093:
        if (!STD_strcmp(name, s + 0x1454)) return RS2_WiideoMgr_libs::TRIGGER_TExec_PlayPresentationWiideo;
        if (!STD_strcmp(name, s + 0x1474)) return RS2_WiideoMgr_libs::TRIGGER_TExec_PlayWiideo;
        if (!STD_strcmp(name, s + 0x1488)) return RS2_WiideoMgr_libs::TRIGGER_TExec_PlaySafePlaceWiideo;
        if (!STD_strcmp(name, s + 0x14a4)) return RS2_WiideoMgr_libs::TRIGGER_TExec_PlayRodeoWiideo;
        return 0;
    case 0x1d302d9b:
        if (!STD_strcmp(name, s + 0x14bc)) return RS2_Mover_Light_libs::TRIGGER_TE_MoverLight_SwitchDirection;
        if (!STD_strcmp(name, s + 0x14dc)) return RS2_Mover_Light_libs::TRIGGER_TE_MoverLight_PlayNormal;
        if (!STD_strcmp(name, s + 0x14f8)) return RS2_Mover_Light_libs::TRIGGER_TE_MoverLight_Activate;
        if (!STD_strcmp(name, s + 0x1510)) return RS2_Mover_Light_libs::TRIGGER_TE_MoverLight_TeleportTo;
        if (!STD_strcmp(name, s + 0x152c)) return RS2_Mover_Light_libs::TRIGGER_MoverLight_LastInit;
        if (!STD_strcmp(name, s + 0x1540)) return RS2_Mover_Light_libs::TRIGGER_TE_MoverLight_DeactivateOnPlace;
        if (!STD_strcmp(name, s + 0x1560)) return RS2_Mover_Light_libs::TRIGGER_TE_MoverLight_PlayReverse;
        return 0;
    case 0x1d302302:
        if (!STD_strcmp(name, s + 0x157c)) return RS2_Breakable_Fake_libs::TRIGGER_BreakableFake_LastInit;
        if (!STD_strcmp(name, s + 0x1594)) return RS2_Breakable_Fake_libs::TRIGGER_BreakableFake_Destroy;
        if (!STD_strcmp(name, s + 0x15ac)) return RS2_Breakable_Fake_libs::TRIGGER_BreakableFake_OnUnload;
        return 0;
    case 0x1d303b8e:
        if (!STD_strcmp(name, s + 0x15c4)) return RS2_GunTrailManager_libs::TRIGGER_GunTrailManager_FirstInit;
        if (!STD_strcmp(name, s + 0x15e0)) return RS2_GunTrailManager_libs::TRIGGER_GunTrailManager_LastInit;
        return 0;
    case 0x5e000b0:
        if (!STD_strcmp(name, s + 0x15fc)) return RS2_Hud_libs::TRIGGER_TExec_EnableTutorialTooltip;
        if (!STD_strcmp(name, s + 0x1618)) return RS2_Hud_libs::TRIGGER_TExec_TutorialTooltip_RegisterAndAddToStack;
        if (!STD_strcmp(name, s + 0x1644)) return RS2_Hud_libs::TRIGGER_TExec_DisableTutorialTooltip;
        if (!STD_strcmp(name, s + 0x1664)) return RS2_Hud_libs::TRIGGER_TExec_TutorialTooltipFeedback;
        return 0;
    case 0xad308899:
        if (!STD_strcmp(name, s + 0x1688)) return RS2_SingleTrigger_libs::TRIGGER_SingleTrigger_FirstInit;
        return 0;
    case 0xe304462:
        if (!STD_strcmp(name, s + 0x16a0)) return RS2_Pawn_Player_libs::TRIGGER_Texec_PlayerBuyLifeBonus;
        if (!STD_strcmp(name, s + 0x16bc)) return RS2_Pawn_Player_libs::TRIGGER_Texec_PlayerBuyWeaponUpgrade;
        if (!STD_strcmp(name, s + 0x16dc)) return RS2_Pawn_Player_libs::TRIGGER_Texec_PlayerGiveAllGunUpgrade;
        if (!STD_strcmp(name, s + 0x16fc)) return RS2_Pawn_Player_libs::TRIGGER_Texec_PlayerBuyFinishKillUpgrade;
        if (!STD_strcmp(name, s + 0x1720)) return RS2_Pawn_Player_libs::TRIGGER_Texec_PlayerUnlockHiddenMove;
        if (!STD_strcmp(name, s + 0x1740)) return RS2_Pawn_Player_libs::TRIGGER_Texec_PlayerAddKatanaUpgrade;
        if (!STD_strcmp(name, s + 0x1760)) return RS2_Pawn_Player_libs::TRIGGER_Texec_PlayerChapterAchieve;
        if (!STD_strcmp(name, s + 0x177c)) return RS2_Pawn_Player_libs::TRIGGER_Texec_PlayerBuySpecChestKey;
        if (!STD_strcmp(name, s + 0x1798)) return RS2_Pawn_Player_libs::TRIGGER_Texec_PlayerBuyExtraLifeUpgrade;
        if (!STD_strcmp(name, s + 0x17b8)) return RS2_Pawn_Player_libs::TRIGGER_Texec_PlayerGiveAllSpecialPowerUpgrade;
        if (!STD_strcmp(name, s + 0x17e0)) return RS2_Pawn_Player_libs::TRIGGER_Texec_PlayerLaunchScriptedAction;
        if (!STD_strcmp(name, s + 0x1804)) return RS2_Pawn_Player_libs::TRIGGER_Texec_PlayerTrainEffectSet;
        if (!STD_strcmp(name, s + 0x1820)) return RS2_Pawn_Player_libs::TRIGGER_Texec_PlayerBuyArmorUpgrade;
        if (!STD_strcmp(name, s + 0x183c)) return RS2_Pawn_Player_libs::TRIGGER_TExec_DrawKatana;
        if (!STD_strcmp(name, s + 0x1850)) return RS2_Pawn_Player_libs::TRIGGER_TExec_PlayerGiveAmmo;
        if (!STD_strcmp(name, s + 0x1868)) return RS2_Pawn_Player_libs::TRIGGER_TTest_HasAlreadyShot;
        if (!STD_strcmp(name, s + 0x1880)) return RS2_Pawn_Player_libs::TRIGGER_Texec_PlayerGiveAllBookieUpgrade;
        if (!STD_strcmp(name, s + 0x18a4)) return RS2_Pawn_Player_libs::TRIGGER_TExec_PlayerSetInfiniteAmmo;
        if (!STD_strcmp(name, s + 0x18c0)) return RS2_Pawn_Player_libs::TRIGGER_Texec_PlayerDisplayGameOver;
        if (!STD_strcmp(name, s + 0x18dc)) return RS2_Pawn_Player_libs::TRIGGER_Texec_PlayerGiveSpecialPower;
        if (!STD_strcmp(name, s + 0x18fc)) return RS2_Pawn_Player_libs::TRIGGER_Texec_PlayerBuyKatanaUpgrade;
        return 0;
    case 0xe3019b6:
        if (!STD_strcmp(name, s + 0x191c)) return RS2_Pawn_Player_libs::TRIGGER_PawnPlr_CB_AddMixes;
        if (!STD_strcmp(name, s + 0x1930)) return RS2_Pawn_Player_libs::TRIGGER_PawnPlr_CB_ApplyTransformations;
        return 0;
    case 0x7e3060a2:
        if (!STD_strcmp(name, s + 0x1950)) return RS2_Objective_libs::TRIGGER_Objective_OnDestroy;
        if (!STD_strcmp(name, s + 0x1964)) return RS2_Objective_libs::TRIGGER_RS2_Objective_LastInit;
        return 0;
    case 0x7e30536d:
        if (!STD_strcmp(name, s + 0x1980)) return Geea_Spawner_libs::TRIGGER_TExec_Geea_Spawner_UnPauseFight;
        if (!STD_strcmp(name, s + 0x19a0)) return Geea_Spawner_libs::TRIGGER_TExec_Geea_Spawner_MakePlayerIsSeen;
        if (!STD_strcmp(name, s + 0x19c4)) return Geea_Spawner_libs::TRIGGER_TExec_Geea_Spawner_PauseFight;
        if (!STD_strcmp(name, s + 0x19e8)) return Geea_Spawner_libs::TRIGGER_TExec_Geea_Spawner_ActivateWave;
        if (!STD_strcmp(name, s + 0x1a08)) return Geea_Spawner_libs::TRIGGER_TExec_Geea_Spawner_Activate;
        if (!STD_strcmp(name, s + 0x1a28)) return Geea_Spawner_libs::TRIGGER_TExec_Geea_Spawner_UnactivateAllMyMover;
        return 0;
    case 0xad30407f:
        if (!STD_strcmp(name, s + 0x1a50)) return RS2_MessageAble_libs::TRIGGER_MessageAble_FirstInit;
        return 0;
    case 0xe303230:
        if (!STD_strcmp(name, s + 0x1a68)) return RS2_Actionnable_libs::TRIGGER_Actionnable_ResetSwitch_CB;
        if (!STD_strcmp(name, s + 0x1a84)) return RS2_Actionnable_libs::TRIGGER_Actionnable_Switch;
        if (!STD_strcmp(name, s + 0x1a98)) return RS2_Actionnable_libs::TRIGGER_Actionnable_IsOn_CB;
        if (!STD_strcmp(name, s + 0x1aac)) return RS2_Actionnable_libs::TRIGGER_TExec_Actionnable_SetActive;
        return 0;
    case 0xe30326a:
        if (!STD_strcmp(name, s + 0x1ac8)) return RS2_Breakable_libs::TRIGGER_TExec_Breakable_GotoTransition;
        if (!STD_strcmp(name, s + 0x1ae8)) return RS2_Breakable_libs::TRIGGER_TExec_Breakable_TakeDamage;
        if (!STD_strcmp(name, s + 0x1b04)) return RS2_Breakable_libs::TRIGGER_TExec_Breakable_Reset;
        if (!STD_strcmp(name, s + 0x1b1c)) return RS2_Breakable_libs::TRIGGER_Breakable_OnEngineDestroy;
        if (!STD_strcmp(name, s + 0x1b38)) return RS2_Breakable_libs::TRIGGER_Breakable_OnApply;
        if (!STD_strcmp(name, s + 0x1b50)) return RS2_Breakable_libs::TRIGGER_Breakable_IsDestroyedCB;
        if (!STD_strcmp(name, s + 0x1b68)) return RS2_Breakable_libs::TRIGGER_Breakable_Kill_CB;
        return 0;
    case 0xe30e24f:
        if (!STD_strcmp(name, s + 0x1b7c)) return RS2_ShopManager_libs::TRIGGER_RS2_ShopManager_EnableDojoSnap;
        return 0;
    case 0xf308bc2:
        if (!STD_strcmp(name, s + 0x1b9c)) return RS2_Menu_libs::TRIGGER_Menu_FirstInit;
        if (!STD_strcmp(name, s + 0x1bac)) return RS2_Menu_libs::TRIGGER_TExec_ShowHUD;
        if (!STD_strcmp(name, s + 0x1bbc)) return RS2_Menu_libs::TRIGGER_TExec_LeaveMapRequest;
        if (!STD_strcmp(name, s + 0x1bd4)) return RS2_Menu_libs::TRIGGER_TExec_ShowScreen;
        if (!STD_strcmp(name, s + 0x1be8)) return RS2_Menu_libs::TRIGGER_TExec_ShowPauseMenu;
        if (!STD_strcmp(name, s + 0x1bfc)) return RS2_Menu_libs::TRIGGER_TExec_PlayQTE_SetRodeoFrame;
        if (!STD_strcmp(name, s + 0x1c18)) return RS2_Menu_libs::TRIGGER_TExec_PlayQTE_ToggleRodeo;
        if (!STD_strcmp(name, s + 0x1c34)) return RS2_Menu_libs::TRIGGER_Menu_CB_Magma;
        return 0;
    case 0x1d3010d0:
        if (!STD_strcmp(name, s + 0x1c44)) return RS2_SliceVolumeManager_libs::TRIGGER_SliceVolumeManager_LastInit;
        return 0;
    case 0xad3070a6:
        if (!STD_strcmp(name, s + 0x1c60)) return RS2_SliceVolumeFake_libs::TRIGGER_SVFake_LastInit;
        return 0;
    case 0x1a303537:
        if (!STD_strcmp(name, s + 0x1c70)) return RS2_MultiTimedTrigger_libs::TRIGGER_CB_OnActivateMultiTimedTrigger;
        return 0;
    case 0x4d32de84:
        if (!STD_strcmp(name, s + 0x1c90)) return RS2_CheckpointableTriggers_libs::TRIGGER_TExec_CallTrigger;
        if (!STD_strcmp(name, s + 0x1ca8)) return RS2_CheckpointableTriggers_libs::TRIGGER_CheckpointableTrigger_FirstInit;
        return 0;
    case 0x1d302f24:
        if (!STD_strcmp(name, s + 0x1cc8)) return RS2_CrossDoor_PullBack_libs::TRIGGER_TE_CrossDoor_MakeFaceFront;
        return 0;
    case 0x4d32dc65:
        if (!STD_strcmp(name, s + 0x1ce4)) return RS2_FightsBoard_libs::TRIGGER_FightsBoard_FirstInit;
        if (!STD_strcmp(name, s + 0x1cfc)) return RS2_FightsBoard_libs::TRIGGER_FightsBoard_AfterLoad;
        if (!STD_strcmp(name, s + 0x1d14)) return RS2_FightsBoard_libs::TRIGGER_FightsBoard_LastInit;
        if (!STD_strcmp(name, s + 0x1d2c)) return RS2_FightsBoard_libs::TRIGGER_TExec_Repop;
        if (!STD_strcmp(name, s + 0x1d38)) return RS2_FightsBoard_libs::TRIGGER_FightsBoard_AtLoad;
        return 0;
    case 0x1c300cbb:
        if (!STD_strcmp(name, s + 0x1d4c)) return FightWave_libs::TRIGGER_FightWave_LastInit;
        if (!STD_strcmp(name, s + 0x1d60)) return FightWave_libs::TRIGGER_FightWave_FirstInit;
        return 0;
    case 0x1c30017e:
        if (!STD_strcmp(name, s + 0x1d74)) return FightSituation_libs::TRIGGER_FightSituation_Deactivate_CB;
        if (!STD_strcmp(name, s + 0x1d94)) return FightSituation_libs::TRIGGER_FightSituation_FinishWaveWithoutDespawn_CB;
        if (!STD_strcmp(name, s + 0x1dc0)) return FightSituation_libs::TRIGGER_FightSituation_ChallengeFailed_CB;
        if (!STD_strcmp(name, s + 0x1de8)) return FightSituation_libs::TRIGGER_FightSituation_FinishWaveWithDespawn_CB;
        if (!STD_strcmp(name, s + 0x1e10)) return FightSituation_libs::TRIGGER_FightSituation_EnableForWalkthroughLevel_CB;
        if (!STD_strcmp(name, s + 0x1e3c)) return FightSituation_libs::TRIGGER_FightSituation_EnableCriticalAndRepop_CB;
        if (!STD_strcmp(name, s + 0x1e68)) return FightSituation_libs::TRIGGER_FightSituation_ReInit_CB;
        if (!STD_strcmp(name, s + 0x1e84)) return FightSituation_libs::TRIGGER_FightSituation_EnableCritical_CB;
        if (!STD_strcmp(name, s + 0x1ea8)) return FightSituation_libs::TRIGGER_FightSituation_FinishSituation_CB;
        if (!STD_strcmp(name, s + 0x1ed0)) return FightSituation_libs::TRIGGER_FightSituation_StartFighting_CB;
        if (!STD_strcmp(name, s + 0x1ef0)) return FightSituation_libs::TRIGGER_FightSituation_Activate_CB;
        return 0;
    case 0x1d3038e4:
        if (!STD_strcmp(name, s + 0x1f0c)) return RS2_ChestSpawner_libs::TRIGGER_ChestSpawner_LastInit;
        if (!STD_strcmp(name, s + 0x1f24)) return RS2_ChestSpawner_libs::TRIGGER_ChestSpawner_Spawn_CB;
        return 0;
    case 0x6b30051e:
        if (!STD_strcmp(name, s + 0x1f3c)) return RS2_SafePlaceManager_libs::TRIGGER_SafePlaceManager_OnUnapply;
        if (!STD_strcmp(name, s + 0x1f58)) return RS2_SafePlaceManager_libs::TRIGGER_SafePlaceManager_FirstInit;
        if (!STD_strcmp(name, s + 0x1f74)) return RS2_SafePlaceManager_libs::TRIGGER_SafePlaceManager_OnDestroy;
        return 0;
    case 0x1d30289f:
        if (!STD_strcmp(name, s + 0x1f90)) return RS2_PathManager_libs::TRIGGER_PathManager_FirstInit;
        if (!STD_strcmp(name, s + 0x1fa8)) return RS2_PathManager_libs::TRIGGER_PathManager_OnDestroy;
        return 0;
    case 0xf306b0b:
        if (!STD_strcmp(name, s + 0x1fc0)) return RS2_MenuOut_libs::TRIGGER_MenuOut_FirstInit;
        if (!STD_strcmp(name, s + 0x1fd4)) return RS2_MenuOut_libs::TRIGGER_CBMagmaMenuOut;
        return 0;
    case 0x1d300704:
        if (!STD_strcmp(name, s + 0x1fe4)) return RS2_Trigger_Receiver_libs::TRIGGER_Trigger_Receiver_Reset;
        if (!STD_strcmp(name, s + 0x1ffc)) return RS2_Trigger_Receiver_libs::TRIGGER_Trigger_Receiver_Decrease;
        if (!STD_strcmp(name, s + 0x2018)) return RS2_Trigger_Receiver_libs::TRIGGER_Trigger_Receiver_Increase;
        return 0;
    case 0xb301936:
        if (!STD_strcmp(name, s + 0x2034)) return RS2_Weapon_libs::TRIGGER_Weapon_FirstInit;
        if (!STD_strcmp(name, s + 0x2048)) return RS2_Weapon_libs::TRIGGER_Weapon_LastInit;
        if (!STD_strcmp(name, s + 0x2058)) return RS2_Weapon_libs::TRIGGER_Weapon_OnDestroy;
        if (!STD_strcmp(name, s + 0x2070)) return RS2_Weapon_libs::TRIGGER_Weapon_SfxFeedbackShoot;
        return 0;
    case 0x8303812:
        if (!STD_strcmp(name, s + 0x2088)) return RS2_PlayerController_libs::TRIGGER_PC_MagmaCallback;
        if (!STD_strcmp(name, s + 0x209c)) return RS2_PlayerController_libs::TRIGGER_PC_LastInit;
        if (!STD_strcmp(name, s + 0x20a8)) return RS2_PlayerController_libs::TRIGGER_PC_FirstInit;
        return 0;
    case 0x1b30806e:
        if (!STD_strcmp(name, s + 0x20b8)) return RS2_Pawn_Player_libs::TRIGGER_PawnPlr_LastInit;
        if (!STD_strcmp(name, s + 0x20cc)) return RS2_Pawn_Player_libs::TRIGGER_PawnPlr_SetupWeaponMsk;
        if (!STD_strcmp(name, s + 0x20e4)) return RS2_Pawn_Player_libs::TRIGGER_PawnPlr_CB_Magma;
        if (!STD_strcmp(name, s + 0x20f8)) return RS2_Pawn_Player_libs::TRIGGER_PawnPlr_CB_Sfx;
        if (!STD_strcmp(name, s + 0x2108)) return RS2_Pawn_Player_libs::TRIGGER_PawnPlr_FirstInit;
        if (!STD_strcmp(name, s + 0x211c)) return RS2_Pawn_Player_libs::TRIGGER_PawnPlr_CB_Sound;
        if (!STD_strcmp(name, s + 0x2130)) return RS2_Pawn_Player_libs::TRIGGER_PawnPlr_CB_FinishKillHit;
        return 0;
    case 0xe0099ec:
        if (!STD_strcmp(name, s + 0x214c)) return RS2_PatternGenerator_libs::TRIGGER_CB_Destroy;
        return 0;
    case 0x7e305df9:
        if (!STD_strcmp(name, s + 0x2158)) return RS2_Tutorial_libs::TRIGGER_Tutorial_OnDestroy;
        if (!STD_strcmp(name, s + 0x216c)) return RS2_Tutorial_libs::TRIGGER_RS2_Tutorial_LastInit;
        return 0;
    case 0x1d3004e5:
        if (!STD_strcmp(name, s + 0x2184)) return RS2_AppearanceManager_libs::TRIGGER_TExec_AppearanceM_FirstInit;
        if (!STD_strcmp(name, s + 0x21a0)) return RS2_AppearanceManager_libs::TRIGGER_TExec_AppearanceM_GotoNext;
        if (!STD_strcmp(name, s + 0x21bc)) return RS2_AppearanceManager_libs::TRIGGER_TExec_AppearanceM_Goto;
        if (!STD_strcmp(name, s + 0x21d4)) return RS2_AppearanceManager_libs::TRIGGER_TExec_AppearanceM_GotoRandom;
        return 0;
    case 0x830fa76:
        if (!STD_strcmp(name, s + 0x21f4)) return RS2_SafePlaceTeleporter_libs::TRIGGER_SafePlace_Teleporter_WaitForLoading;
        if (!STD_strcmp(name, s + 0x2218)) return RS2_SafePlaceTeleporter_libs::TRIGGER_SafePlace_Teleporter_LastInit;
        return 0;
    case 0xbb300468:
        if (!STD_strcmp(name, s + 0x2238)) return RS2_SfxManager_libs::TRIGGER_TExec_AFX_FadeRequest;
        return 0;
    case 0x1b307459:
        if (!STD_strcmp(name, s + 0x2250)) return RS2_SfxManager_libs::TRIGGER_SfxManager_LastInit;
        if (!STD_strcmp(name, s + 0x2264)) return RS2_SfxManager_libs::TRIGGER_SfxManager_FirstInit;
        return 0;
    case 0x1d300884:
        if (!STD_strcmp(name, s + 0x227c)) return RS2_MinimapBeacon_libs::TRIGGER_TExec_MinimapBeacon_Display;
        if (!STD_strcmp(name, s + 0x2298)) return RS2_MinimapBeacon_libs::TRIGGER_TExec_MinimapBeacon_Undisplay;
        if (!STD_strcmp(name, s + 0x22b8)) return RS2_MinimapBeacon_libs::TRIGGER_TExec_MinimapBeacon_ModifyIcon;
        return 0;
    case 0xad3043d9:
        if (!STD_strcmp(name, s + 0x22d8)) return RS2_Trigger_Receiver_libs::TRIGGER_Trigger_Receiver_FirstInit;
        return 0;
    case 0x1d30062f:
        if (!STD_strcmp(name, s + 0x22f4)) return RS2_DoorSimple_libs::TRIGGER_TExec_DoorSimple_Open;
        if (!STD_strcmp(name, s + 0x230c)) return RS2_DoorSimple_libs::TRIGGER_DoorSimple_LastInit;
        if (!STD_strcmp(name, s + 0x2320)) return RS2_DoorSimple_libs::TRIGGER_TExec_DoorSimple_Close;
        return 0;
    case 0x100004d2:
        if (!STD_strcmp(name, s + 0x2338)) return RS2_Targetting_Manager_libs::TRIGGER_TgtMgr_LastInit;
        return 0;
    case 0xe3019be:
        if (!STD_strcmp(name, s + 0x2348)) return RS2_Pawn_Player_libs::TRIGGER_PawnPlr_SetHooking;
        if (!STD_strcmp(name, s + 0x235c)) return RS2_Pawn_Player_libs::TRIGGER_TExec_DettachObjectFromPlayer;
        if (!STD_strcmp(name, s + 0x237c)) return RS2_Pawn_Player_libs::TRIGGER_TExec_TeleportPlayer;
        if (!STD_strcmp(name, s + 0x2394)) return RS2_Pawn_Player_libs::TRIGGER_TExec_AttachObjectToPlayer;
        return 0;
    case 0xe3019a4:
        if (!STD_strcmp(name, s + 0x23b0)) return RS2_Pawn_Player_libs::TRIGGER_TExec_ObstacleCross_Enter;
        if (!STD_strcmp(name, s + 0x23cc)) return RS2_Pawn_Player_libs::TRIGGER_TExec_ObstacleCross_Leave;
        if (!STD_strcmp(name, s + 0x23e8)) return RS2_Pawn_Player_libs::TRIGGER_PawnPlr_CB_BeforeApply;
        if (!STD_strcmp(name, s + 0x2400)) return RS2_Pawn_Player_libs::TRIGGER_TExec_FallClimb_Enter;
        if (!STD_strcmp(name, s + 0x2418)) return RS2_Pawn_Player_libs::TRIGGER_TExec_FallClimb_Leave;
        if (!STD_strcmp(name, s + 0x2430)) return RS2_Pawn_Player_libs::TRIGGER_TExec_SectorsToKeepActive;
        if (!STD_strcmp(name, s + 0x244c)) return RS2_Pawn_Player_libs::TRIGGER_PawnPlr_CB_AfterApply;
        return 0;
    case 0x1a3010e4:
        if (!STD_strcmp(name, s + 0x2464)) return RS2_InputManager_libs::TRIGGER_TTest_DetectButtonJustPressed;
        if (!STD_strcmp(name, s + 0x2484)) return RS2_InputManager_libs::TRIGGER_TTest_DetectSlash;
        if (!STD_strcmp(name, s + 0x2498)) return RS2_InputManager_libs::TRIGGER_TTest_DetectStick;
        if (!STD_strcmp(name, s + 0x24ac)) return RS2_InputManager_libs::TRIGGER_TTest_SlashDetected;
        if (!STD_strcmp(name, s + 0x24c0)) return RS2_InputManager_libs::TRIGGER_TTest_SlashPowerTypeLight;
        if (!STD_strcmp(name, s + 0x24dc)) return RS2_InputManager_libs::TRIGGER_TTest_DetectButton;
        if (!STD_strcmp(name, s + 0x24f0)) return RS2_InputManager_libs::TRIGGER_TTest_SlashLightPowerDown;
        if (!STD_strcmp(name, s + 0x2510)) return RS2_InputManager_libs::TRIGGER_TTest_DetectNunchukMove;
        return 0;
    case 0x13303a33:
        if (!STD_strcmp(name, s + 0x2528)) return RS2_LoadingManager_libs::TRIGGER_LoadingManager_LastInit;
        if (!STD_strcmp(name, s + 0x2540)) return RS2_LoadingManager_libs::TRIGGER_RS2_LoadingManager_ManagerCallback;
        if (!STD_strcmp(name, s + 0x2564)) return RS2_LoadingManager_libs::TRIGGER_LoadingManager_FirstInit;
        if (!STD_strcmp(name, s + 0x2580)) return RS2_LoadingManager_libs::TRIGGER_TTest_IsLoadingFinished;
        if (!STD_strcmp(name, s + 0x2598)) return RS2_LoadingManager_libs::TRIGGER_TExec_LoadGroup;
        return 0;
    case 0x4d3393a6:
        if (!STD_strcmp(name, s + 0x25a8)) return RS2_AIGrid_libs::TRIGGER_AIGrid_FirstInit;
        return 0;
    case 0x7e305df6:
        if (!STD_strcmp(name, s + 0x25c0)) return RS2_TutorialManager_libs::TRIGGER_TExec_LoadTrainingDummy;
        if (!STD_strcmp(name, s + 0x25d8)) return RS2_TutorialManager_libs::TRIGGER_TExec_ResetTutorial;
        if (!STD_strcmp(name, s + 0x25ec)) return RS2_TutorialManager_libs::TRIGGER_TExec_UnlockTutorial;
        return 0;
    case 0x7b30477d:
        if (!STD_strcmp(name, s + 0x2604)) return RS2_SwitchWMP_libs::TRIGGER_SwitchWMP_Sfx_Deactive_CB;
        if (!STD_strcmp(name, s + 0x2620)) return RS2_SwitchWMP_libs::TRIGGER_SwitchWMP_Sfx_Active_CB;
        if (!STD_strcmp(name, s + 0x2638)) return RS2_SwitchWMP_libs::TRIGGER_SwitchWMP__LastInit;
        return 0;
    case 0x4d330634:
        if (!STD_strcmp(name, s + 0x264c)) return RS2_ShopManager_libs::TRIGGER_ShopManager_LastInit;
        if (!STD_strcmp(name, s + 0x2664)) return RS2_ShopManager_libs::TRIGGER_ShopManager_FirstInit;
        return 0;
    case 0x1d303799:
        if (!STD_strcmp(name, s + 0x267c)) return RS2_PathManager_libs::TRIGGER_T_PathManager_ObjectifHideWay;
        if (!STD_strcmp(name, s + 0x269c)) return RS2_PathManager_libs::TRIGGER_T_PathManager_ObjectifShowWay;
        return 0;
    case 0x1d3036f4:
        if (!STD_strcmp(name, s + 0x26c0)) return RS2_PathKey_libs::TRIGGER_TExec_PathKey_SetActive;
        if (!STD_strcmp(name, s + 0x26d8)) return RS2_PathKey_libs::TRIGGER_TExec_PathKey_SetWayToGoal;
        if (!STD_strcmp(name, s + 0x26f8)) return RS2_PathKey_libs::TRIGGER_TExec_PathKey_SetClosed;
        return 0;
    case 0x1d300888:
        if (!STD_strcmp(name, s + 0x2710)) return RS2_Minimap_libs::TRIGGER_Minimap_FirstInit;
        if (!STD_strcmp(name, s + 0x2724)) return RS2_Minimap_libs::TRIGGER_Minimap_LastInit;
        if (!STD_strcmp(name, s + 0x2738)) return RS2_Minimap_libs::TRIGGER_Minimap_OnDestroy;
        return 0;
    case 0x1d30059f:
        if (!STD_strcmp(name, s + 0x274c)) return RS2_SliceVolume_libs::TRIGGER_SliceVolume_DestroyUnregister;
        if (!STD_strcmp(name, s + 0x276c)) return RS2_SliceVolume_libs::TRIGGER_SliceVolume_LastInit;
        return 0;
    case 0x1a3037fa:
        if (!STD_strcmp(name, s + 0x2784)) return RS2_EnemyManager_libs::TRIGGER_TTest_IsAnEnemyLaunchingAntiSpamAttack;
        if (!STD_strcmp(name, s + 0x27b0)) return RS2_EnemyManager_libs::TRIGGER_TTest_EnemyLaunchedStrongGuardBreakerHorizontal;
        if (!STD_strcmp(name, s + 0x27e0)) return RS2_EnemyManager_libs::TRIGGER_TTest_EnemyLaunchedStrongGuardBreakerVertical;
        if (!STD_strcmp(name, s + 0x2810)) return RS2_EnemyManager_libs::TRIGGER_TTest_ShouldEnemyCounterSpam;
        if (!STD_strcmp(name, s + 0x2830)) return RS2_EnemyManager_libs::TRIGGER_TTest_IsAnEnemyLaunchedCounterSpam;
        return 0;
    case 0x83016cc:
        if (!STD_strcmp(name, s + 0x2854)) return RS2_PlayerController_libs::TRIGGER_TTest_PlayerWalkthroughLevel;
        if (!STD_strcmp(name, s + 0x2878)) return RS2_PlayerController_libs::TRIGGER_TExec_SetPlayerWalkthroughLevel;
        if (!STD_strcmp(name, s + 0x2898)) return RS2_PlayerController_libs::TRIGGER_TExec_TeleportLoadAndWalkthrough;
        return 0;
    case 0x830172c:
        if (!STD_strcmp(name, s + 0x28bc)) return RS2_Input_Base_libs::TRIGGER_InputBase_FirstInit;
        return 0;
    case 0xa9300172:
        if (!STD_strcmp(name, s + 0x28d0)) return GEEA_Mover_libs::TRIGGER_GEEA_Mover_OnDestroy;
        if (!STD_strcmp(name, s + 0x28e8)) return GEEA_Mover_libs::TRIGGER_GEEA_Mover_FirstInit;
        return 0;
    case 0x7e305fec:
        if (!STD_strcmp(name, s + 0x2900)) return RS2_Tutorial_Dummy_libs::TRIGGER_Tutorial_Dummy_OnDestroy;
        return 0;
    case 0xad3043d0:
        if (!STD_strcmp(name, s + 0x291c)) return RS2_AppearanceManager_libs::TRIGGER_AppearanceManager_FirstInit;
        return 0;
    case 0x7e3065ba:
        if (!STD_strcmp(name, s + 0x2938)) return RS2_SafePlace_Character_libs::TRIGGER_SafePlace_Character_FirstInit;
        return 0;
    case 0x1c3004e1:
        if (!STD_strcmp(name, s + 0x2958)) return FightWave_libs::TRIGGER_FightWave_Deactivate_CB;
        if (!STD_strcmp(name, s + 0x2970)) return FightWave_libs::TRIGGER_FightWave_Activate_CB;
        return 0;
    case 0x7e305cc3:
        if (!STD_strcmp(name, s + 0x2988)) return RS2_TutorialManager_libs::TRIGGER_RS2_TutorialManager_FirstInit;
        return 0;
    case 0xad30d8f7:
        if (!STD_strcmp(name, s + 0x29a8)) return RS2_Spinner_libs::TRIGGER_Spinner_LastInit;
        if (!STD_strcmp(name, s + 0x29bc)) return RS2_Spinner_libs::TRIGGER_Spinner_FirstInit;
        return 0;
    case 0x13304f41:
        if (!STD_strcmp(name, s + 0x29d0)) return RS2_CheckpointableState_libs::TRIGGER_RS2_CheckpointableState_FirstInit;
        if (!STD_strcmp(name, s + 0x29f4)) return RS2_CheckpointableState_libs::TRIGGER_TExec_State_Change;
        return 0;
    case 0x7b304377:
        if (!STD_strcmp(name, s + 0x2a08)) return RS2_SafePlaceManager_TeleportMap_libs::TRIGGER_SafePlaceManager_TeleportMap_LastInit;
        return 0;
    case 0x4d31115c:
        if (!STD_strcmp(name, s + 0x2a30)) return RS2_Hud_libs::TRIGGER_Hud_FirstInit;
        return 0;
    case 0x1d30033b:
        if (!STD_strcmp(name, s + 0x2a40)) return RS2_DamagingVolume_libs::TRIGGER_TExec_DamanagingVolume_Activate;
        if (!STD_strcmp(name, s + 0x2a60)) return RS2_DamagingVolume_libs::TRIGGER_TExec_DamanagingVolume_Deactivate;
        return 0;
    case 0x1a30388a:
        if (!STD_strcmp(name, s + 0x2a84)) return RS2_UniversalTrigger_libs::TRIGGER_CB_OnActivateUTrigger;
        return 0;
    case 0xe304c3f:
        if (!STD_strcmp(name, s + 0x2a9c)) return RS2_BashDoor_libs::TRIGGER_BashDoor_NotifyDluLoading;
        if (!STD_strcmp(name, s + 0x2ab8)) return RS2_BashDoor_libs::TRIGGER_TExec_BashDoor_TriggerOpen;
        if (!STD_strcmp(name, s + 0x2ad4)) return RS2_BashDoor_libs::TRIGGER_TExec_BashDoor_TriggerClose;
        return 0;
    case 0x1a303a06:
        if (!STD_strcmp(name, s + 0x2af0)) return RS2_LoadingDoor_libs::TRIGGER_TExec_LoadingDoor_SetLoadingActive;
        if (!STD_strcmp(name, s + 0x2b14)) return RS2_LoadingDoor_libs::TRIGGER_CB_LoadingDoor_Gateway;
        if (!STD_strcmp(name, s + 0x2b2c)) return RS2_LoadingDoor_libs::TRIGGER_TExec_NotifyDluLoading;
        return 0;
    case 0x1c300e82:
        if (!STD_strcmp(name, s + 0x2b44)) return RS2_EnemyManager_libs::TRIGGER_EnemyManager_LastInit;
        if (!STD_strcmp(name, s + 0x2b5c)) return RS2_EnemyManager_libs::TRIGGER_EnemyManager_FirstInit;
        return 0;
    case 0x4e300c46:
        if (!STD_strcmp(name, s + 0x2b74)) return RS2_BarksManager_libs::TRIGGER_BarksManager_FirstInit;
        if (!STD_strcmp(name, s + 0x2b8c)) return RS2_BarksManager_libs::TRIGGER_BarksManager_LoadingCallback;
        if (!STD_strcmp(name, s + 0x2bac)) return RS2_BarksManager_libs::TRIGGER_BarksManager_DoSetup;
        return 0;
    case 0x7300055:
        if (!STD_strcmp(name, s + 0x2bc8)) return RS2_Enemy_libs::TRIGGER_Enemy_OnDestroy;
        if (!STD_strcmp(name, s + 0x2bd8)) return RS2_Enemy_libs::TRIGGER_Enemy_AfterApplyAnimation;
        return 0;
    case 0x7e3060d2:
        if (!STD_strcmp(name, s + 0x2bf4)) return RS2_Objective_libs::TRIGGER_TExec_Objective_Complete;
        return 0;
    case 0xe30750c:
        if (!STD_strcmp(name, s + 0x2c10)) return RS2_InventoryManager_libs::TRIGGER_InventoryManager_LastInit;
        if (!STD_strcmp(name, s + 0x2c2c)) return RS2_InventoryManager_libs::TRIGGER_InventoryManager_FirstInit;
        return 0;
    case 0x7e305c78:
        if (!STD_strcmp(name, s + 0x2c48)) return RS2_SafePlaceManager_Dojo_libs::TRIGGER_SafePlaceManager_Dojo_OnDestroy;
        return 0;
    case 0x1d300e69:
        if (!STD_strcmp(name, s + 0x2c68)) return RS2_SliceVolumeFake_libs::TRIGGER_SVF_Init;
        if (!STD_strcmp(name, s + 0x2c74)) return RS2_SliceVolumeFake_libs::TRIGGER_SVF_BeforeDestroy;
        return 0;
    case 0xaa301989:
        if (!STD_strcmp(name, s + 0x2c88)) return RS2_CrossDoor_PullLat_libs::TRIGGER_CrossDoor_PullLat_InitCB;
        return 0;
    case 0xad308239:
        if (!STD_strcmp(name, s + 0x2ca8)) return RS2_LoadingDoor_libs::TRIGGER_LoadDoor_InitCB;
        return 0;
    case 0x1a30140a:
        if (!STD_strcmp(name, s + 0x2cb8)) return RS2_Shockwave_libs::TRIGGER_Shockwave_LastInit;
        return 0;
    case 0x1c3007a9:
        if (!STD_strcmp(name, s + 0x2ccc)) return RS2_MsgManager_libs::TRIGGER_MsnManager_FirstInit;
        return 0;
    case 0x1d3014b9:
        if (!STD_strcmp(name, s + 0x2ce4)) return RS2_Woodman_libs::TRIGGER_Woodman_DestroyUnregister;
        return 0;
    case 0x1d300ccc:
        if (!STD_strcmp(name, s + 0x2d00)) return RS2_Fence_libs::TRIGGER_Fence_DestroyUnregister;
        return 0;
    case 0x1d302853:
        if (!STD_strcmp(name, s + 0x2d18)) return RS2_Breakable_StateLess_libs::TRIGGER_Breakable_StateLess_OnApply;
        if (!STD_strcmp(name, s + 0x2d34)) return RS2_Breakable_StateLess_libs::TRIGGER_Breakable_StateLess_OnDestroy;
        return 0;
    case 0x113085d6:
        if (!STD_strcmp(name, s + 0x2d54)) return RS2_Dialog_libs::TRIGGER_Subtitles_Callback;
        return 0;
    case 0xaa301705:
        if (!STD_strcmp(name, s + 0x2d68)) return RS2_DoorDevice_libs::TRIGGER_TExec_DoorDevice_SetLocked;
        if (!STD_strcmp(name, s + 0x2d84)) return RS2_DoorDevice_libs::TRIGGER_TExec_DoorDevice_SetHacked;
        return 0;
    case 0x10000145:
        if (!STD_strcmp(name, s + 0x2da0)) return RS2_Cam_FPS_libs::TRIGGER_TExec_CineCamSettings;
        if (!STD_strcmp(name, s + 0x2db8)) return RS2_Cam_FPS_libs::TRIGGER_TExec_CamMode;
        return 0;
    case 0x133073d9:
        if (!STD_strcmp(name, s + 0x2dc8)) return LoadingMonitor_libs::TRIGGER_LoadingMonitor_ManagerCallback;
        return 0;
    case 0xbb300c6a:
        if (!STD_strcmp(name, s + 0x2de8)) return RS2_RTCActivator_libs::TRIGGER_RTCActivator_TExec_CamBlendRequest;
        return 0;
    case 0x9300c34:
        if (!STD_strcmp(name, s + 0x2e10)) return Geea_Repulseur_libs::TRIGGER_TExec_Geea_Repulseur_UnActivate;
        if (!STD_strcmp(name, s + 0x2e30)) return Geea_Repulseur_libs::TRIGGER_TExec_Geea_Repulseur_Activate;
        return 0;
    case 0x1d302888:
        if (!STD_strcmp(name, s + 0x2e50)) return RS2_SwingerShaker_libs::TRIGGER_SwingerShaker_LastInit;
        if (!STD_strcmp(name, s + 0x2e68)) return RS2_SwingerShaker_libs::TRIGGER_SwingerShaker_Explode;
        return 0;
    case 0xad303fbb:
        if (!STD_strcmp(name, s + 0x2e80)) return RS2_Breakable_libs::TRIGGER_Breakable_FirstInit;
        return 0;
    case 0x4d311163:
        if (!STD_strcmp(name, s + 0x2e94)) return RS2_Hud_libs::TRIGGER_CBMagmaHud;
        return 0;
    case 0x1a303a0b:
        if (!STD_strcmp(name, s + 0x2ea0)) return RS2_LoadingDoor_libs::TRIGGER_LoadingDoor_Reset;
        return 0;
    case 0x1c3004e3:
        if (!STD_strcmp(name, s + 0x2eb4)) return FightSpawnPoint_libs::TRIGGER_FightSpawnPoint_Deactivate_CB;
        if (!STD_strcmp(name, s + 0x2ed8)) return FightSpawnPoint_libs::TRIGGER_FightSpawnPoint_IfDeactivate_CB;
        if (!STD_strcmp(name, s + 0x2ef8)) return FightSpawnPoint_libs::TRIGGER_FightSpawnPoint_Activate_CB;
        return 0;
    case 0x1c300cbd:
        if (!STD_strcmp(name, s + 0x2f18)) return FightSituation_libs::TRIGGER_FightSituation_LastInit;
        if (!STD_strcmp(name, s + 0x2f30)) return FightSituation_libs::TRIGGER_FightSituation_FirstInit;
        return 0;
    case 0x4d317890:
        if (!STD_strcmp(name, s + 0x2f4c)) return RS2_SaveManager_libs::TRIGGER_SAV_Callback;
        if (!STD_strcmp(name, s + 0x2f5c)) return RS2_SaveManager_libs::TRIGGER_SAV_MagmaCallback;
        if (!STD_strcmp(name, s + 0x2f70)) return RS2_SaveManager_libs::TRIGGER_SAV_FirstInit;
        return 0;
    case 0x4d313267:
        if (!STD_strcmp(name, s + 0x2f80)) return RS2_CheckPointMgr_libs::TRIGGER_CheckPointMgr_FirstInit;
        if (!STD_strcmp(name, s + 0x2f98)) return RS2_CheckPointMgr_libs::TRIGGER_TExec_SaveCheckPoint;
        if (!STD_strcmp(name, s + 0x2fb0)) return RS2_CheckPointMgr_libs::TRIGGER_CheckPointMgr_ActualCBCheckpoint;
        return 0;
    case 0xbb300aa7:
        if (!STD_strcmp(name, s + 0x2fd4)) return RS2_RTCActivator_libs::TRIGGER_RTCActivator_FirstInit;
        return 0;
    case 0xa930006e:
        if (!STD_strcmp(name, s + 0x2fec)) return Geea_Spawner_libs::TRIGGER_Geea_Spawner_OnDestroy;
        return 0;
    case 0xad304068:
        if (!STD_strcmp(name, s + 0x3008)) return RS2_Mover_libs::TRIGGER_Mover_FirstInit;
        return 0;
    case 0x1d301ff0:
        if (!STD_strcmp(name, s + 0x3018)) return RS2_CliffNotifier_libs::TRIGGER_CliffNotifier_OnDestroy;
        return 0;
    case 0xad30406b:
        if (!STD_strcmp(name, s + 0x3030)) return RS2_Actionnable_libs::TRIGGER_Actionnable_LastInit;
        if (!STD_strcmp(name, s + 0x3048)) return RS2_Actionnable_libs::TRIGGER_Actionnable_Sfx_Active_CB;
        if (!STD_strcmp(name, s + 0x3064)) return RS2_Actionnable_libs::TRIGGER_Actionnable_FirstInit;
        if (!STD_strcmp(name, s + 0x307c)) return RS2_Actionnable_libs::TRIGGER_Actionnable_Sfx_Deactive_CB;
        return 0;
    case 0x1b307902:
        if (!STD_strcmp(name, s + 0x3098)) return RS2_SoundManager_libs::TRIGGER_TExec_Sound_Stop;
        if (!STD_strcmp(name, s + 0x30ac)) return RS2_SoundManager_libs::TRIGGER_TExec_Sound_PlayTxg;
        if (!STD_strcmp(name, s + 0x30c0)) return RS2_SoundManager_libs::TRIGGER_TExec_Sound_Play;
        if (!STD_strcmp(name, s + 0x30d4)) return RS2_SoundManager_libs::TRIGGER_TExec_Music_RemoveCurrentRequest;
        if (!STD_strcmp(name, s + 0x30f8)) return RS2_SoundManager_libs::TRIGGER_TExec_Music_AddRequest;
        return 0;
    case 0xad304316:
        if (!STD_strcmp(name, s + 0x3110)) return RS2_MinimapBeacon_libs::TRIGGER_MinimapBeacon_LastInit;
        return 0;
    case 0x1130872b:
        if (!STD_strcmp(name, s + 0x3128)) return RS2_Dialog_libs::TRIGGER_Dialog_FirstInit;
        return 0;
    case 0xad303fb9:
        if (!STD_strcmp(name, s + 0x3140)) return RS2_Trigger_Volume_libs::TRIGGER_TriggerVolume_FirstInit;
        return 0;
    case 0x20308378:
        if (!STD_strcmp(name, s + 0x3158)) return Trigger_Gateway_libs::TRIGGER_Trigger_Gateway_ManagerCallback;
        return 0;
    case 0x1c300cb9:
        if (!STD_strcmp(name, s + 0x3178)) return FightSpawnPoint_libs::TRIGGER_FightSpawnPoint_LastInit;
        if (!STD_strcmp(name, s + 0x3194)) return FightSpawnPoint_libs::TRIGGER_FightSpawnPoint_FirstInit;
        return 0;
    case 0xad30bf93:
        if (!STD_strcmp(name, s + 0x31b0)) return RS2_QuestManager_libs::TRIGGER_QuestManager_LastInit;
        if (!STD_strcmp(name, s + 0x31c8)) return RS2_QuestManager_libs::TRIGGER_QuestManager_FirstInit;
        return 0;
    case 0x1d301b37:
        if (!STD_strcmp(name, s + 0x31e0)) return RS2_PlrPower_Earthquake_libs::TRIGGER_PlrPower_Earthquake_LastInit;
        return 0;
    case 0x6000b27:
        if (!STD_strcmp(name, s + 0x3200)) return RS2_AutoTracking_libs::TRIGGER_AutoTracking_Last_Init;
        return 0;
    case 0xad30a0ac:
        if (!STD_strcmp(name, s + 0x3218)) return RS2_BigDestroyablePrefab_libs::TRIGGER_BigDestroyable_FirstInit;
        return 0;
    case 0xad30a0b5:
        if (!STD_strcmp(name, s + 0x3234)) return RS2_BigDestroyablePrefab_libs::TRIGGER_BigDestroyable_Destroy_CB;
        return 0;
    case 0x7e305396:
        if (!STD_strcmp(name, s + 0x3250)) return RS2_SafePlaceManager_Sheriff_libs::TRIGGER_SafePlaceManager_Sheriff_OnLoad;
        if (!STD_strcmp(name, s + 0x3270)) return RS2_SafePlaceManager_Sheriff_libs::TRIGGER_SafePlaceManager_Sheriff_OnDestroy;
        return 0;
    case 0x83016c6:
        if (!STD_strcmp(name, s + 0x3294)) return RS2_PlayerController_libs::TRIGGER_PC_DisplayPointer;
        if (!STD_strcmp(name, s + 0x32a8)) return RS2_PlayerController_libs::TRIGGER_TExec_SetPlayerActive;
        return 0;
    case 0x10000338:
        if (!STD_strcmp(name, s + 0x32c0)) return RS2_Cam_FPS_libs::TRIGGER_CamFPS_CB_AfterApply;
        return 0;
    case 0x3700ba3c:
        if (!STD_strcmp(name, s + 0x32d8)) return RS2_RTCActivator_libs::TRIGGER_AEVT_CB_AfterApply;
        return 0;
    case 0xad304085:
        if (!STD_strcmp(name, s + 0x32ec)) return RS2_PickUp_libs::TRIGGER_PickUp_OnEngineDestroy;
        if (!STD_strcmp(name, s + 0x3304)) return RS2_PickUp_libs::TRIGGER_PickUp_FirstInit;
        return 0;
    case 0xad303fc1:
        if (!STD_strcmp(name, s + 0x3318)) return RS2_Trigger_Volume_Oriented_libs::TRIGGER_TriggerVolumeOriented_FirstInit;
        return 0;
    case 0x1b30838f:
        if (!STD_strcmp(name, s + 0x3338)) return RS2_WeaponAssaultRifle_libs::TRIGGER_WeaponAssaultRifle_FirstInit;
        return 0;
    case 0xad301a54:
        if (!STD_strcmp(name, s + 0x3358)) return RS2_RestartPoint_libs::TRIGGER_RestartPoint_UpdateUniverseValue;
        return 0;
    case 0x1d301a81:
        if (!STD_strcmp(name, s + 0x337c)) return RS2_PlrPower_Shockwave_libs::TRIGGER_PlrPower_Shockwave_LastInit;
        return 0;
    case 0xad3043d4:
        if (!STD_strcmp(name, s + 0x3398)) return RS2_SafeLock_libs::TRIGGER_SafeLock_LastInit;
        return 0;
    case 0xad304073:
        if (!STD_strcmp(name, s + 0x33b0)) return RS2_Timer_libs::TRIGGER_Timer_FirstInit;
        return 0;
    case 0xbb3057b0:
        if (!STD_strcmp(name, s + 0x33c0)) return RS2_BackgroundGenerator_libs::TRIGGER_TExec_BackGen_PoolActiveSet;
        return 0;
    case 0xe304b0b:
        if (!STD_strcmp(name, s + 0x33dc)) return RS2_PickUp_Weapon_libs::TRIGGER_PickUp_Weapon_Disable_CB;
        if (!STD_strcmp(name, s + 0x33f8)) return RS2_PickUp_Weapon_libs::TRIGGER_PickUp_Weapon_BossStop_CB;
        return 0;
    case 0x7b304ddd:
        if (!STD_strcmp(name, s + 0x3414)) return RS2_PickUp_Quest_libs::TRIGGER_PickUpQuest_FirstInit;
        return 0;
    case 0xad30b83a:
        if (!STD_strcmp(name, s + 0x342c)) return RS2_SfxGroup_libs::TRIGGER_SfxGroup_LastInit;
        return 0;
    case 0xad308221:
        if (!STD_strcmp(name, s + 0x3440)) return RS2_DoorDevice_libs::TRIGGER_DoorDevice_FirstInit;
        return 0;
    case 0xad30453d:
        if (!STD_strcmp(name, s + 0x3458)) return RS2_Elevator_libs::TRIGGER_Elevator_LastInit;
        if (!STD_strcmp(name, s + 0x346c)) return RS2_Elevator_libs::TRIGGER_Elevator_FirstInit;
        return 0;
    case 0x1d30232c:
        if (!STD_strcmp(name, s + 0x3480)) return RS2_Swinger_libs::TRIGGER_Swinger_LastInit;
        return 0;
    case 0x7e3013ff:
        if (!STD_strcmp(name, s + 0x3494)) return RS2_PickUpSpawner_libs::TRIGGER_PickUpSpawner_Token_DestroyToken;
        return 0;
    case 0x4e300c7a:
        if (!STD_strcmp(name, s + 0x34b8)) return RS2_BarksBank_libs::TRIGGER_BarksBank_OnDestroy;
        return 0;
    case 0xaa303b48:
        if (!STD_strcmp(name, s + 0x34cc)) return RS2_StatManager_libs::TRIGGER_StatManager_FirstInit;
        return 0;
    case 0x8301724:
        if (!STD_strcmp(name, s + 0x34e4)) return RS2_InputManager_libs::TRIGGER_InputManager_FirstInit;
        return 0;
    case 0x83016de:
        if (!STD_strcmp(name, s + 0x34fc)) return RS2_PickUp_libs::TRIGGER_PickUp_CallbackUnApply;
        return 0;
    case 0x4d3212f0:
        if (!STD_strcmp(name, s + 0x3518)) return RS2_SafePlaceMissionBoard_libs::TRIGGER_SafePlaceMissionBoard_OnDestroy;
        return 0;
    case 0x7e305398:
        if (!STD_strcmp(name, s + 0x3538)) return RS2_SafePlace_Shop_libs::TRIGGER_SafePlaceManager_Shop_Activate;
        return 0;
    case 0x1d3028a6:
        if (!STD_strcmp(name, s + 0x3558)) return RS2_PathKey_libs::TRIGGER_PathKey_LastInit;
        return 0;
    case 0xe3089d8:
        if (!STD_strcmp(name, s + 0x356c)) return RS2_Weapon_libs::TRIGGER_Weapon_Upgrade;
        return 0;
    case 0x1c3007bb:
        if (!STD_strcmp(name, s + 0x357c)) return RS2_MsgManager_libs::TRIGGER_MsgManager_SendMessage_CB;
        return 0;
    }
    return 0;
}
