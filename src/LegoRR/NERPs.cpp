// NERPsFile.cpp : 
//

#include "../Gods98/3DSound.h"
#include "../Gods98/Files.h"
#include "../Gods98/Maths.h"
#include "../Gods98/Memory.h"
#include "../Gods98/Utils.h"
#include "../Gods98/Containers.h"
#include "../Gods98/Viewports.h"
#include "../Gods98/Images.h"
#include "../legacy.h"

#include "SFX.h"
#include "Advisor.h"
#include "Interface.h"
#include "Text.h"
#include "AITask.h"
#include "Stats.h"
#include "Map3D.h"
#include "Lego.h"
#include "NERPs.h"
#include "NERPs_Functions.h"
#include "Message.h"
// Counter compensation for this file's include spellings (VC5_SYMPAD, see common.h).
VC5_SYMPAD_Y(66, 0);

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

// <LegoRR.exe @>
//LegoRR::_Globs & LegoRR::Globs = *(LegoRR::_Globs*)0x;

namespace LegoRR {
// No const so that we can hook functions.
// <LegoRR.exe @004a5948>
NERPsFunctionSignature c_nerpsFunctions[294] = {
	{ "Stop", NERPFunc__False, NERPS_ARGS_0_NORETURN },
	{ "True", NERPFunc__True, NERPS_ARGS_0 },
	{ "False", NERPFunc__False, NERPS_ARGS_0 },
	{ "Null", NERPFunc__False, NERPS_ARGS_0 },
	{ "GetRandom", NERPFunc__GetRandom, NERPS_ARGS_0 },
	{ "GetRandom10", NERPFunc__GetRandom10, NERPS_ARGS_0 },
	{ "GetRandom100", NERPFunc__GetRandom100, NERPS_ARGS_0 },
	{ "GetRandomTrueFalse", NERPFunc__GetRandomTrueFalse, NERPS_ARGS_0 },
	{ "SetLevelCompleted", NERPFunc__SetLevelCompleted, NERPS_ARGS_0_NORETURN },
	{ "SetLevelFail", NERPFunc__SetLevelFail, NERPS_ARGS_0_NORETURN },
	{ "SetGameCompleted", NERPFunc__SetLevelCompleted, NERPS_ARGS_0_NORETURN },
	{ "SetGameFail", NERPFunc__SetGameFail, NERPS_ARGS_0_NORETURN },
	{ "GetCrystalsPickedUp", NERPFunc__GetCrystalsPickedUp, NERPS_ARGS_0 },
	{ "GetCrystalsCurrentlyStored", NERPFunc__GetCrystalsCurrentlyStored, NERPS_ARGS_0 },
	{ "GetCrystalsUsed", NERPFunc__False, NERPS_ARGS_0 },
	{ "GetCrystalsStolen", NERPFunc__False, NERPS_ARGS_0 },
	{ "SetMessage", NERPFunc__SetMessage, NERPS_ARGS_2_NORETURN },
	{ "GetR0", NERPFunc__GetR0, NERPS_ARGS_0 },
	{ "GetR1", NERPFunc__GetR1, NERPS_ARGS_0 },
	{ "GetR2", NERPFunc__GetR2, NERPS_ARGS_0 },
	{ "GetR3", NERPFunc__GetR3, NERPS_ARGS_0 },
	{ "GetR4", NERPFunc__GetR4, NERPS_ARGS_0 },
	{ "GetR5", NERPFunc__GetR5, NERPS_ARGS_0 },
	{ "GetR6", NERPFunc__GetR6, NERPS_ARGS_0 },
	{ "GetR7", NERPFunc__GetR7, NERPS_ARGS_0 },
	{ "SetR0", NERPFunc__SetR0, NERPS_ARGS_1_NORETURN },
	{ "SetR1", NERPFunc__SetR1, NERPS_ARGS_1_NORETURN },
	{ "SetR2", NERPFunc__SetR2, NERPS_ARGS_1_NORETURN },
	{ "SetR3", NERPFunc__SetR3, NERPS_ARGS_1_NORETURN },
	{ "SetR4", NERPFunc__SetR4, NERPS_ARGS_1_NORETURN },
	{ "SetR5", NERPFunc__SetR5, NERPS_ARGS_1_NORETURN },
	{ "SetR6", NERPFunc__SetR6, NERPS_ARGS_1_NORETURN },
	{ "SetR7", NERPFunc__SetR7, NERPS_ARGS_1_NORETURN },
	{ "AddR0", NERPFunc__AddR0, NERPS_ARGS_1_NORETURN },
	{ "AddR1", NERPFunc__AddR1, NERPS_ARGS_1_NORETURN },
	{ "AddR2", NERPFunc__AddR2, NERPS_ARGS_1_NORETURN },
	{ "AddR3", NERPFunc__AddR3, NERPS_ARGS_1_NORETURN },
	{ "AddR4", NERPFunc__AddR4, NERPS_ARGS_1_NORETURN },
	{ "AddR5", NERPFunc__AddR5, NERPS_ARGS_1_NORETURN },
	{ "AddR6", NERPFunc__AddR6, NERPS_ARGS_1_NORETURN },
	{ "AddR7", NERPFunc__AddR7, NERPS_ARGS_1_NORETURN },
	{ "SubR0", NERPFunc__SubR0, NERPS_ARGS_1_NORETURN },
	{ "SubR1", NERPFunc__SubR1, NERPS_ARGS_1_NORETURN },
	{ "SubR2", NERPFunc__SubR2, NERPS_ARGS_1_NORETURN },
	{ "SubR3", NERPFunc__SubR3, NERPS_ARGS_1_NORETURN },
	{ "SubR4", NERPFunc__SubR4, NERPS_ARGS_1_NORETURN },
	{ "SubR5", NERPFunc__SubR5, NERPS_ARGS_1_NORETURN },
	{ "SubR6", NERPFunc__SubR6, NERPS_ARGS_1_NORETURN },
	{ "SubR7", NERPFunc__SubR7, NERPS_ARGS_1_NORETURN },
	{ "SetMessagePermit", NERPFunc__SetMessagePermit, NERPS_ARGS_1_NORETURN },
	{ "GetObjectiveShowing", NERPFunc__GetObjectiveShowing, NERPS_ARGS_0 },
	{ "GetTeleportIconClicked", NERPFunc__GetTeleportIconClicked, NERPS_ARGS_0 },
	{ "GetMiniFiguresOnLevel", NERPFunc__GetMiniFiguresOnLevel, NERPS_ARGS_0 },
	{ "GetBuildIconClicked", NERPFunc__GetBuildIconClicked, NERPS_ARGS_0 },
	{ "SetBuildIconClicked", NERPFunc__SetBuildIconClicked, NERPS_ARGS_1_NORETURN },
	{ "SetTeleportIconClicked", NERPFunc__SetTeleportIconClicked, NERPS_ARGS_1_NORETURN },
	{ "SetToolStoreIconClicked", NERPFunc__SetToolStoreIconClicked, NERPS_ARGS_1_NORETURN },
	{ "GetToolStoreIconClicked", NERPFunc__GetToolStoreIconClicked, NERPS_ARGS_0 },
	{ "FlashToolStoreIcon", NERPFunc__FlashToolStoreIcon, NERPS_ARGS_1_NORETURN },
	{ "FlashBuildIcon", NERPFunc__FlashBuildIcon, NERPS_ARGS_1_NORETURN },
	{ "FlashTeleportIcon", NERPFunc__FlashTeleportIcon, NERPS_ARGS_1_NORETURN },
	{ "SetGoBackIconClicked", NERPFunc__SetGoBackIconClicked, NERPS_ARGS_1_NORETURN },
	{ "GetGoBackIconClicked", NERPFunc__GetGoBackIconClicked, NERPS_ARGS_0 },
	{ "FlashGoBackIcon", NERPFunc__FlashGoBackIcon, NERPS_ARGS_1_NORETURN },
	{ "SetDigIconClicked", NERPFunc__SetDigIconClicked, NERPS_ARGS_1_NORETURN },
	{ "GetDigIconClicked", NERPFunc__GetDigIconClicked, NERPS_ARGS_0 },
	{ "FlashDigIcon", NERPFunc__FlashDigIcon, NERPS_ARGS_1_NORETURN },
	{ "GetTimer0", NERPFunc__GetTimer0, NERPS_ARGS_0 },
	{ "GetTimer1", NERPFunc__GetTimer1, NERPS_ARGS_0 },
	{ "GetTimer2", NERPFunc__GetTimer2, NERPS_ARGS_0 },
	{ "GetTimer3", NERPFunc__GetTimer3, NERPS_ARGS_0 },
	{ "SetTimer0", NERPFunc__SetTimer0, NERPS_ARGS_1_NORETURN },
	{ "SetTimer1", NERPFunc__SetTimer1, NERPS_ARGS_1_NORETURN },
	{ "SetTimer2", NERPFunc__SetTimer2, NERPS_ARGS_1_NORETURN },
	{ "SetTimer3", NERPFunc__SetTimer3, NERPS_ARGS_1_NORETURN },
	{ "GetBarracksBuilt", NERPFunc__GetBarracksBuilt, NERPS_ARGS_0 },
	{ "GetOreRefineriesBuilt", NERPFunc__GetOreRefineriesBuilt, NERPS_ARGS_0 },
	{ "GetToolStoresBuilt", NERPFunc__GetToolStoresBuilt, NERPS_ARGS_0 },
	{ "GetStudCount", NERPFunc__GetStudCount, NERPS_ARGS_0 },
	{ "GetTeleportsBuilt", NERPFunc__GetTeleportsBuilt, NERPS_ARGS_0 },
	{ "GetMiniFigureSelected", NERPFunc__GetMiniFigureSelected, NERPS_ARGS_0 },
	{ "GetSmallDiggerSelected", NERPFunc__GetSmallDiggerSelected, NERPS_ARGS_0 },
	{ "GetMiniFigureinSmallDigger", NERPFunc__GetMiniFigureinSmallDigger, NERPS_ARGS_0 },
	{ "GetTrainFlags", NERPFunc__GetTrainFlags, NERPS_ARGS_0 },
	{ "SetTrainFlags", NERPFunc__SetTrainFlags, NERPS_ARGS_1_NORETURN },
	{ "SetIconPos", NERPFunc__SetIconPos, NERPS_ARGS_2_NORETURN },
	{ "SetIconSpace", NERPFunc__SetIconSpace, NERPS_ARGS_1_NORETURN },
	{ "SetIconWidth", NERPFunc__SetIconWidth, NERPS_ARGS_1_NORETURN },
	{ "SetMessageWait", NERPFunc__SetMessageWait, NERPS_ARGS_1_NORETURN },
	{ "GetMountIconClicked", NERPFunc__GetMountIconClicked, NERPS_ARGS_0 },
	{ "SetMountIconClicked", NERPFunc__SetMountIconClicked, NERPS_ARGS_1_NORETURN },
	{ "FlashMountIcon", NERPFunc__FlashMountIcon, NERPS_ARGS_1_NORETURN },
	{ "SetTutorialPointer", NERPFunc__SetTutorialPointer, NERPS_ARGS_2_NORETURN },
	{ "GetTutorialFlags", NERPFunc__GetTutorialFlags, NERPS_ARGS_0 },
	{ "SetTutorialFlags", NERPFunc__SetTutorialFlags, NERPS_ARGS_1_NORETURN },
	{ "SetRockMonster", NERPFunc__SetRockMonster, NERPS_ARGS_2_NORETURN },
	{ "GetOrePickedUp", NERPFunc__GetOrePickedUp, NERPS_ARGS_0 },
	{ "GetOreCurrentlyStored", NERPFunc__GetOreCurrentlyStored, NERPS_ARGS_0 },
	{ "GetOreUsed", NERPFunc__False, NERPS_ARGS_0 },
	{ "GetOreStolen", NERPFunc__False, NERPS_ARGS_0 },
	{ "GetCrystalRefineriesBuilt", NERPFunc__GetCrystalRefineriesBuilt, NERPS_ARGS_0 },
	{ "FlashLayPathIcon", NERPFunc__FlashLayPathIcon, NERPS_ARGS_1_NORETURN },
	{ "SetLayPathIconClicked", NERPFunc__SetLayPathIconClicked, NERPS_ARGS_1_NORETURN },
	{ "GetLayPathIconClicked", NERPFunc__GetLayPathIconClicked, NERPS_ARGS_0 },
	{ "GetTeleportPadIconClicked", NERPFunc__GetTeleportPadIconClicked, NERPS_ARGS_0 },
	{ "SetTeleportPadIconClicked", NERPFunc__SetTeleportPadIconClicked, NERPS_ARGS_1_NORETURN },
	{ "FlashTeleportPadIcon", NERPFunc__FlashTeleportPadIcon, NERPS_ARGS_1_NORETURN },
	{ "GetMessageTimer", NERPFunc__GetMessageTimer, NERPS_ARGS_0 },
	{ "SetMessageTimerValues", NERPFunc__SetMessageTimerValues, NERPS_ARGS_3_NORETURN },
	{ "GetTutorialBlockClicks", NERPFunc__GetTutorialBlockClicks, NERPS_ARGS_1 },
	{ "SetTutorialBlockClicks", NERPFunc__SetTutorialBlockClicks, NERPS_ARGS_2_NORETURN },
	{ "GetTutorialCrystals", NERPFunc__GetTutorialCrystals, NERPS_ARGS_1 },
	{ "SetTutorialCrystals", NERPFunc__SetTutorialCrystals, NERPS_ARGS_2_NORETURN },
	{ "GetPathsBuilt", NERPFunc__GetPathsBuilt, NERPS_ARGS_0 },
	{ "GetTutorialBlockIsGround", NERPFunc__GetTutorialBlockIsGround, NERPS_ARGS_1 },
	{ "SetCameraGotoTutorial", NERPFunc__SetCameraGotoTutorial, NERPS_ARGS_1_NORETURN },
	{ "FlashDynamiteIcon", NERPFunc__FlashDynamiteIcon, NERPS_ARGS_1_NORETURN },
	{ "GetDynamiteClicked", NERPFunc__GetDynamiteClicked, NERPS_ARGS_0 },
	{ "SetDynamiteClicked", NERPFunc__SetDynamiteClicked, NERPS_ARGS_1_NORETURN },
	{ "AddPoweredCrystals", NERPFunc__AddPoweredCrystals, NERPS_ARGS_1_NORETURN },
	{ "GetGraniteGrinderSelected", NERPFunc__GetGraniteGrinderSelected, NERPS_ARGS_0 },
	{ "GetChromeCrusherSelected", NERPFunc__GetChromeCrusherSelected, NERPS_ARGS_0 },
	{ "GetTutorialBlockIsPath", NERPFunc__GetTutorialBlockIsPath, NERPS_ARGS_1 },
	{ "GetGunstationIconClicked", NERPFunc__GetGunstationIconClicked, NERPS_ARGS_0 },
	{ "SetGunstationIconClicked", NERPFunc__SetGunstationIconClicked, NERPS_ARGS_1_NORETURN },
	{ "FlashGunstationIcon", NERPFunc__FlashGunstationIcon, NERPS_ARGS_1_NORETURN },
	{ "GetGunstationsBuilt", NERPFunc__GetGunstationsBuilt, NERPS_ARGS_0 },
	{ "SetOreAtIconPositions", NERPFunc__SetOreAtIconPositions, NERPS_ARGS_2_NORETURN },
	{ "GetVehicleTeleportsBuilt", NERPFunc__GetVehicleTeleportsBuilt, NERPS_ARGS_0 },
	{ "GetVehicleTransportIconClicked", NERPFunc__GetVehicleTransportIconClicked, NERPS_ARGS_0 },
	{ "SetVehicleTransportIconClicked", NERPFunc__SetVehicleTransportIconClicked, NERPS_ARGS_1_NORETURN },
	{ "FlashVehicleTransportIcon", NERPFunc__FlashVehicleTransportIcon, NERPS_ARGS_1_NORETURN },
	{ "GetUpgradeStationIconClicked", NERPFunc__GetUpgradeStationIconClicked, NERPS_ARGS_0 },
	{ "SetUpgradeStationIconClicked", NERPFunc__SetUpgradeStationIconClicked, NERPS_ARGS_1_NORETURN },
	{ "FlashUpgradeStationIcon", NERPFunc__FlashUpgradeStationIcon, NERPS_ARGS_1_NORETURN },
	{ "GetUpgradeStationsBuilt", NERPFunc__GetUpgradeStationsBuilt, NERPS_ARGS_0 },
	{ "SetTutorialBlockIsGround", NERPFunc__SetTutorialBlockIsGround, NERPS_ARGS_2_NORETURN },
	{ "SetTutorialBlockIsPath", NERPFunc__SetTutorialBlockIsPath, NERPS_ARGS_2_NORETURN },
	{ "CameraLockOnObject", NERPFunc__CameraLockOnObject, NERPS_ARGS_1_NORETURN },
	{ "CameraUnlock", NERPFunc__CameraUnlock, NERPS_ARGS_0_NORETURN },
	{ "CameraZoomIn", NERPFunc__CameraZoomIn, NERPS_ARGS_1_NORETURN },
	{ "CameraZoomOut", NERPFunc__CameraZoomOut, NERPS_ARGS_1_NORETURN },
	{ "CameraRotate", NERPFunc__CameraRotate, NERPS_ARGS_1_NORETURN },
	{ "GetCameraAtTutorial", NERPFunc__GetCameraAtTutorial, NERPS_ARGS_1 },
	{ "GetSelectedRecordObject", NERPFunc__GetSelectedRecordObject, NERPS_ARGS_0 },
	{ "GetSmallHelicopterSelected", NERPFunc__GetSmallHelicopterSelected, NERPS_ARGS_0 },
	{ "GetRapidRiderSelected", NERPFunc__GetRapidRiderSelected, NERPS_ARGS_0 },
	{ "GetMiniFigureinRapidRider", NERPFunc__GetMiniFigureinRapidRider, NERPS_ARGS_0 },
	{ "GetDismountIconClicked", NERPFunc__GetDismountIconClicked, NERPS_ARGS_0 },
	{ "SetDismountIconClicked", NERPFunc__SetDismountIconClicked, NERPS_ARGS_1_NORETURN },
	{ "FlashDismountIcon", NERPFunc__FlashDismountIcon, NERPS_ARGS_1_NORETURN },
	{ "GetGetToolIconClicked", NERPFunc__GetGetToolIconClicked, NERPS_ARGS_0 },
	{ "SetGetToolIconClicked", NERPFunc__SetGetToolIconClicked, NERPS_ARGS_1_NORETURN },
	{ "FlashGetToolIcon", NERPFunc__FlashGetToolIcon, NERPS_ARGS_1_NORETURN },
	{ "GetAnyKeyPressed", NERPFunc__GetAnyKeyPressed, NERPS_ARGS_0 },
	{ "SetPauseGame", NERPFunc__SetPauseGame, NERPS_ARGS_1_NORETURN },
	{ "GetGetLaserIconClicked", NERPFunc__GetGetLaserIconClicked, NERPS_ARGS_0 },
	{ "SetGetLaserIconClicked", NERPFunc__SetGetLaserIconClicked, NERPS_ARGS_1_NORETURN },
	{ "FlashGetLaserIcon", NERPFunc__FlashGetLaserIcon, NERPS_ARGS_1_NORETURN },
	{ "SetRockMonsterAtTutorial", NERPFunc__SetRockMonsterAtTutorial, NERPS_ARGS_1_NORETURN },
	{ "GetCallToArmsButtonClicked", NERPFunc__GetCallToArmsButtonClicked, NERPS_ARGS_0 },
	{ "GetRockMonstersDestroyed", NERPFunc__GetRockMonstersDestroyed, NERPS_ARGS_0 },
	{ "SetGetPusherIconClicked", NERPFunc__SetGetPusherIconClicked, NERPS_ARGS_1_NORETURN },
	{ "GetGetPusherIconClicked", NERPFunc__GetGetPusherIconClicked, NERPS_ARGS_0 },
	{ "FlashGetPusherIcon", NERPFunc__FlashGetPusherIcon, NERPS_ARGS_1_NORETURN },
	{ "GetRockMonsterRunningAway", NERPFunc__GetRockMonsterRunningAway, NERPS_ARGS_0 },
	{ "SetCallToArms", NERPFunc__SetCallToArms, NERPS_ARGS_1_NORETURN },
	{ "FlashPowerStationIcon", NERPFunc__FlashPowerStationIcon, NERPS_ARGS_1_NORETURN },
	{ "SetPowerstationIconClicked", NERPFunc__SetPowerstationIconClicked, NERPS_ARGS_1_NORETURN },
	{ "GetPowerstationIconClicked", NERPFunc__GetPowerstationIconClicked, NERPS_ARGS_0 },
	{ "GetPowerstationsBuilt", NERPFunc__GetPowerstationsBuilt, NERPS_ARGS_0 },
	{ "SetAttackDefer", NERPFunc__SetAttackDefer, NERPS_ARGS_1_NORETURN },
	{ "SetRockMonsterPainThreshold", NERPFunc__SetRockMonsterPainThreshold, NERPS_ARGS_1_NORETURN },
	{ "SetRockMonsterHealth", NERPFunc__SetRockMonsterHealth, NERPS_ARGS_1_NORETURN },
	{ "SetGameSpeed", NERPFunc__SetGameSpeed, NERPS_ARGS_2_NORETURN },
	{ "FlashBarracksIcon", NERPFunc__FlashBarracksIcon, NERPS_ARGS_1_NORETURN },
	{ "SetBarracksIconClicked", NERPFunc__SetBarracksIconClicked, NERPS_ARGS_1_NORETURN },
	{ "GetBarracksIconClicked", NERPFunc__GetBarracksIconClicked, NERPS_ARGS_0 },
	{ "GetRecordObjectAtTutorial", NERPFunc__GetRecordObjectAtTutorial, NERPS_ARGS_1 },
	{ "GetHiddenObjectsFound", NERPFunc__GetHiddenObjectsFound, NERPS_ARGS_0 },
	{ "SetHiddenObjectsFound", NERPFunc__SetHiddenObjectsFound, NERPS_ARGS_1_NORETURN },
	{ "GetOxygenLevel", NERPFunc__GetOxygenLevel, NERPS_ARGS_0 },
	{ "FlashGeodomeIcon", NERPFunc__FlashGeodomeIcon, NERPS_ARGS_1_NORETURN },
	{ "GetGeodomeIconClicked", NERPFunc__GetGeodomeIconClicked, NERPS_ARGS_0 },
	{ "SetGeodomeIconClicked", NERPFunc__SetGeodomeIconClicked, NERPS_ARGS_1_NORETURN },
	{ "GetGeodomeBuilt", NERPFunc__GetGeodomeBuilt, NERPS_ARGS_0 },
	{ "AddStoredOre", NERPFunc__AddStoredOre, NERPS_ARGS_1_NORETURN },
	{ "GenerateSlug", NERPFunc__GenerateSlug, NERPS_ARGS_0_NORETURN },
	{ "GetSlugsOnLevel", NERPFunc__GetSlugsOnLevel, NERPS_ARGS_0 },
	{ "GetMonstersOnLevel", NERPFunc__GetMonstersOnLevel, NERPS_ARGS_0 },
	{ "SetCongregationAtTutorial", NERPFunc__SetCongregationAtTutorial, NERPS_ARGS_2_NORETURN },
	{ "SetObjectiveSwitch", NERPFunc__SetObjectiveSwitch, NERPS_ARGS_1_NORETURN },
	{ "GetObjectiveSwitch", NERPFunc__GetObjectiveSwitch, NERPS_ARGS_0 },
	{ "GetGraniteGrindersOnLevel", NERPFunc__GetGraniteGrindersOnLevel, NERPS_ARGS_0 },
	{ "GetSmallDiggersOnLevel", NERPFunc__GetSmallDiggersOnLevel, NERPS_ARGS_0 },
	{ "GetDocksBuilt", NERPFunc__GetDocksBuilt, NERPS_ARGS_0 },
	{ "GetRapidRidersOnLevel", NERPFunc__GetRapidRidersOnLevel, NERPS_ARGS_0 },
	{ "GetUnitAtBlock", NERPFunc__GetUnitAtBlock, NERPS_ARGS_1 },
	{ "GetSmallHelicoptersOnLevel", NERPFunc__GetSmallHelicoptersOnLevel, NERPS_ARGS_0 },
	{ "GetRecordObjectAmountAtTutorial", NERPFunc__GetRecordObjectAmountAtTutorial, NERPS_ARGS_1 },
	{ "AdvanceMessage", NERPFunc__AdvanceMessage, NERPS_ARGS_0_NORETURN },
	{ "AllowCameraMovement", NERPFunc__AllowCameraMovement, NERPS_ARGS_1_NORETURN },
	{ "ClickOnlyObjects", NERPFunc__ClickOnlyObjects, NERPS_ARGS_0_NORETURN },
	{ "ClickOnlyMap", NERPFunc__ClickOnlyMap, NERPS_ARGS_0_NORETURN },
	{ "ClickOnlyIcon", NERPFunc__ClickOnlyIcon, NERPS_ARGS_0_NORETURN },
	{ "DisallowAll", NERPFunc__DisallowAll, NERPS_ARGS_0_NORETURN },
	{ "SupressArrow", NERPFunc__SupressArrow, NERPS_ARGS_1_NORETURN },
	{ "GetMiniFigureinGraniteGrinder", NERPFunc__GetMiniFigureinGraniteGrinder, NERPS_ARGS_0 },
	{ "GetMiniFigureinChromeCrusher", NERPFunc__GetMiniFigureinChromeCrusher, NERPS_ARGS_0 },
	{ "GetMessagesAreUpToDate", NERPFunc__GetMessagesAreUpToDate, NERPS_ARGS_0 },
	{ "SetCrystalPriority", NERPFunc__SetCrystalPriority, NERPS_ARGS_1_NORETURN },
	{ "MakeSomeoneOnThisBlockPickUpSomethingOnThisBlock", NERPFunc__MakeSomeoneOnThisBlockPickUpSomethingOnThisBlock, NERPS_ARGS_1_NORETURN },
	{ "SetTrainIconClicked", NERPFunc__SetTrainIconClicked, NERPS_ARGS_1_NORETURN },
	{ "GetTrainIconClicked", NERPFunc__GetTrainIconClicked, NERPS_ARGS_0 },
	{ "FlashTrainIcon", NERPFunc__FlashTrainIcon, NERPS_ARGS_1_NORETURN },
	{ "SetTrainDriverIconClicked", NERPFunc__SetTrainDriverIconClicked, NERPS_ARGS_1_NORETURN },
	{ "GetTrainDriverIconClicked", NERPFunc__GetTrainDriverIconClicked, NERPS_ARGS_0 },
	{ "FlashTrainDriverIcon", NERPFunc__FlashTrainDriverIcon, NERPS_ARGS_1_NORETURN },
	{ "SetTrainPilotIconClicked", NERPFunc__SetTrainPilotIconClicked, NERPS_ARGS_1_NORETURN },
	{ "GetTrainPilotIconClicked", NERPFunc__GetTrainPilotIconClicked, NERPS_ARGS_0 },
	{ "FlashTrainPilotIcon", NERPFunc__FlashTrainPilotIcon, NERPS_ARGS_1_NORETURN },
	{ "SetTrainSailorIconClicked", NERPFunc__SetTrainSailorIconClicked, NERPS_ARGS_1_NORETURN },
	{ "GetTrainSailorIconClicked", NERPFunc__GetTrainSailorIconClicked, NERPS_ARGS_0 },
	{ "FlashTrainSailorIcon", NERPFunc__FlashTrainSailorIcon, NERPS_ARGS_1_NORETURN },
	{ "GetSmallTruckSelected", NERPFunc__GetSmallTruckSelected, NERPS_ARGS_0 },
	{ "GetMiniFigureinSmallTruck", NERPFunc__GetMiniFigureinSmallTruck, NERPS_ARGS_0 },
	{ "GetMiniFigureinSmallHelicopter", NERPFunc__GetMiniFigureinSmallHelicopter, NERPS_ARGS_0 },
	{ "SetBarracksLevel", NERPFunc__SetBarracksLevel, NERPS_ARGS_1_NORETURN },
	{ "SetDocksLevel", NERPFunc__SetDocksLevel, NERPS_ARGS_1_NORETURN },
	{ "SetGeoDomeLevel", NERPFunc__SetGeoDomeLevel, NERPS_ARGS_1_NORETURN },
	{ "SetPowerstationLevel", NERPFunc__SetPowerstationLevel, NERPS_ARGS_1_NORETURN },
	{ "SetToolStoreLevel", NERPFunc__SetToolStoreLevel, NERPS_ARGS_1_NORETURN },
	{ "SetGunstationLevel", NERPFunc__SetGunstationLevel, NERPS_ARGS_1_NORETURN },
	{ "SetTeleportPadLevel", NERPFunc__SetTeleportPadLevel, NERPS_ARGS_1_NORETURN },
	{ "SetSuperTeleportLevel", NERPFunc__SetSuperTeleportLevel, NERPS_ARGS_1_NORETURN },
	{ "SetUpgradeStationLevel", NERPFunc__SetUpgradeStationLevel, NERPS_ARGS_1_NORETURN },
	{ "GetBarracksSelected", NERPFunc__GetBarracksSelected, NERPS_ARGS_0 },
	{ "GetDocksSelected", NERPFunc__GetDocksSelected, NERPS_ARGS_0 },
	{ "GetGeoDomeSelected", NERPFunc__GetGeoDomeSelected, NERPS_ARGS_0 },
	{ "GetPowerstationSelected", NERPFunc__GetPowerstationSelected, NERPS_ARGS_0 },
	{ "GetToolStoreSelected", NERPFunc__GetToolStoreSelected, NERPS_ARGS_0 },
	{ "GetGunstationSelected", NERPFunc__GetGunstationSelected, NERPS_ARGS_0 },
	{ "GetTeleportPadSelected", NERPFunc__GetTeleportPadSelected, NERPS_ARGS_0 },
	{ "GetSuperTeleportSelected", NERPFunc__GetSuperTeleportSelected, NERPS_ARGS_0 },
	{ "GetUpgradeStationSelected", NERPFunc__GetUpgradeStationSelected, NERPS_ARGS_0 },
	{ "SetUpgradeBuildingIconClicked", NERPFunc__SetUpgradeBuildingIconClicked, NERPS_ARGS_1_NORETURN },
	{ "GetUpgradeBuildingIconClicked", NERPFunc__GetUpgradeBuildingIconClicked, NERPS_ARGS_0 },
	{ "FlashUpgradeBuildingIcon", NERPFunc__FlashUpgradeBuildingIcon, NERPS_ARGS_1_NORETURN },
	{ "GetBuildingsTeleported", NERPFunc__GetBuildingsTeleported, NERPS_ARGS_0 },
	{ "SetBuildingsTeleported", NERPFunc__SetBuildingsTeleported, NERPS_ARGS_1_NORETURN },
	{ "CameraLockOnMonster", NERPFunc__CameraLockOnMonster, NERPS_ARGS_1_NORETURN },
	{ "SetMonsterAttackPowerstation", NERPFunc__SetMonsterAttackPowerstation, NERPS_ARGS_1_NORETURN },
	{ "ClickOnlyCalltoarms", NERPFunc__ClickOnlyCalltoarms, NERPS_ARGS_0_NORETURN },
	{ "FlashCallToArmsIcon", NERPFunc__FlashCallToArmsIcon, NERPS_ARGS_1_NORETURN },
	{ "SetRecordObjectPointer", NERPFunc__SetRecordObjectPointer, NERPS_ARGS_1_NORETURN },
	{ "GetGetSonicBlasterIconClicked", NERPFunc__GetGetSonicBlasterIconClicked, NERPS_ARGS_0 },
	{ "SetGetSonicBlasterIconClicked", NERPFunc__SetGetSonicBlasterIconClicked, NERPS_ARGS_1_NORETURN },
	{ "FlashGetSonicBlasterIcon", NERPFunc__FlashGetSonicBlasterIcon, NERPS_ARGS_1_NORETURN },
	{ "GetDropSonicBlasterIconClicked", NERPFunc__GetDropSonicBlasterIconClicked, NERPS_ARGS_0 },
	{ "SetDropSonicBlasterIconClicked", NERPFunc__SetDropSonicBlasterIconClicked, NERPS_ARGS_1_NORETURN },
	{ "FlashDropSonicBlasterIcon", NERPFunc__FlashDropSonicBlasterIcon, NERPS_ARGS_1_NORETURN },
	{ "GetMonsterAtTutorial", NERPFunc__GetMonsterAtTutorial, NERPS_ARGS_1 },
	{ "SetMonsterAttackNowt", NERPFunc__SetMonsterAttackNowt, NERPS_ARGS_1_NORETURN },
	{ "GetPlaceFenceIconClicked", NERPFunc__GetPlaceFenceIconClicked, NERPS_ARGS_0 },
	{ "SetPlaceFenceIconClicked", NERPFunc__SetPlaceFenceIconClicked, NERPS_ARGS_1_NORETURN },
	{ "FlashPlaceFenceIcon", NERPFunc__FlashPlaceFenceIcon, NERPS_ARGS_1_NORETURN },
	{ "GetLevel1BarracksBuilt", NERPFunc__GetLevel1BarracksBuilt, NERPS_ARGS_0 },
	{ "GetLevel1DocksBuilt", NERPFunc__GetLevel1DocksBuilt, NERPS_ARGS_0 },
	{ "GetLevel1GeodomeBuilt", NERPFunc__GetLevel1GeodomeBuilt, NERPS_ARGS_0 },
	{ "GetLevel1PowerstationsBuilt", NERPFunc__GetLevel1PowerstationsBuilt, NERPS_ARGS_0 },
	{ "GetLevel1ToolStoresBuilt", NERPFunc__GetLevel1ToolStoresBuilt, NERPS_ARGS_0 },
	{ "GetLevel1GunstationsBuilt", NERPFunc__GetLevel1GunstationsBuilt, NERPS_ARGS_0 },
	{ "GetLevel1TeleportsBuilt", NERPFunc__GetLevel1TeleportsBuilt, NERPS_ARGS_0 },
	{ "GetLevel1VehicleTeleportsBuilt", NERPFunc__GetLevel1VehicleTeleportsBuilt, NERPS_ARGS_0 },
	{ "GetLevel1UpgradeStationsBuilt", NERPFunc__GetLevel1UpgradeStationsBuilt, NERPS_ARGS_0 },
	{ "GetLevel2BarracksBuilt", NERPFunc__GetLevel2BarracksBuilt, NERPS_ARGS_0 },
	{ "GetLevel2DocksBuilt", NERPFunc__GetLevel2DocksBuilt, NERPS_ARGS_0 },
	{ "GetLevel2GeodomeBuilt", NERPFunc__GetLevel2GeodomeBuilt, NERPS_ARGS_0 },
	{ "GetLevel2PowerstationsBuilt", NERPFunc__GetLevel2PowerstationsBuilt, NERPS_ARGS_0 },
	{ "GetLevel2ToolStoresBuilt", NERPFunc__GetLevel2ToolStoresBuilt, NERPS_ARGS_0 },
	{ "GetLevel2GunstationsBuilt", NERPFunc__GetLevel2GunstationsBuilt, NERPS_ARGS_0 },
	{ "GetLevel2TeleportsBuilt", NERPFunc__GetLevel2TeleportsBuilt, NERPS_ARGS_0 },
	{ "GetLevel2VehicleTeleportsBuilt", NERPFunc__GetLevel2VehicleTeleportsBuilt, NERPS_ARGS_0 },
	{ "GetLevel2UpgradeStationsBuilt", NERPFunc__GetLevel2UpgradeStationsBuilt, NERPS_ARGS_0 },
	{ "GetPoweredBarracksBuilt", NERPFunc__GetPoweredBarracksBuilt, NERPS_ARGS_0 },
	{ "GetPoweredDocksBuilt", NERPFunc__GetPoweredDocksBuilt, NERPS_ARGS_0 },
	{ "GetPoweredGeodomeBuilt", NERPFunc__GetPoweredGeodomeBuilt, NERPS_ARGS_0 },
	{ "GetPoweredPowerstationsBuilt", NERPFunc__GetPoweredPowerstationsBuilt, NERPS_ARGS_0 },
	{ "GetPoweredToolStoresBuilt", NERPFunc__GetPoweredToolStoresBuilt, NERPS_ARGS_0 },
	{ "GetPoweredGunstationsBuilt", NERPFunc__GetPoweredGunstationsBuilt, NERPS_ARGS_0 },
	{ "GetPoweredTeleportsBuilt", NERPFunc__GetPoweredTeleportsBuilt, NERPS_ARGS_0 },
	{ "GetPoweredVehicleTeleportsBuilt", NERPFunc__GetPoweredVehicleTeleportsBuilt, NERPS_ARGS_0 },
	{ "GetPoweredUpgradeStationsBuilt", NERPFunc__GetPoweredUpgradeStationsBuilt, NERPS_ARGS_0 },
	{ "**End Of List**", NERPFunc__False, NERPS_END_OF_LIST },
};
// <LegoRR.exe @004a6710>
const char* c_nerpsOperators[11] = { "+", "#", "/", "\\", "?", ">", "<", "=", ">=", "<=", "!=" };
// <LegoRR.exe @004a673c>
bool32 nerpsHasNextButton = true;
// <LegoRR.exe @004a6740>
bool32 nerpsBOOL_004a7740 = true;
// Not constant
// <LegoRR.exe @004a6748>
real32 nerpsMessageTimerValues[3] = { 1000.0f, 500.0f, 4000.0f };
/// HARDCODED SCREEN RESOLUTION:
// <LegoRR.exe @004a6758>
Point2F nerpsIconPos = { 260.0f, 386.0f };
// <LegoRR.exe @004a6760>
sint32 nerpsIconWidth = 20;
// <LegoRR.exe @004a6764>
sint32 nerpsIconSpace = 40;
// <LegoRR.exe @004a6768>
sint32 nerpsUnkSampleIndex = -1;
// <LegoRR.exe @004a676c>
NERPsBlockPointerCallback c_NERPsRuntime_TutorialActionCallback = NERPsRuntime_TutorialActionCallback;
// <LegoRR.exe @004ff958>
NERPsRuntime_Globs nerpsruntimeGlobs;
// <LegoRR.exe @00555d40>
__declspec(selectany) NERPsFile_Globs nerpsfileGlobs = { 0 };
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @00452df0>

bool32 __cdecl LegoRR::NERPsFile_LoadScriptFile(const char* filename)
{
	int clearCount;
	NERPsFile_Globs *fileGlobsCursor;
	NERPsRuntime_Globs *runtimeCursor;
	int permitArg;
	
	fileGlobsCursor = &nerpsfileGlobs;
	for (clearCount = 0x2d; clearCount != 0; clearCount = clearCount + -1) {
		fileGlobsCursor->camIsLockedOn = 0;
		fileGlobsCursor = (NERPsFile_Globs *)&fileGlobsCursor->camLockOnRecord;
	}
	permitArg = TRUE;
	Text_Clear();
	nerpsfileGlobs.scriptSize = 0;
	runtimeCursor = &nerpsruntimeGlobs;
	nerpsfileGlobs.instructions = (NERPsInstruction *)0x0;
	for (clearCount = 0xb; clearCount != 0; clearCount = clearCount + -1) {
		runtimeCursor->registers[0] = 0;
		runtimeCursor = (NERPsRuntime_Globs *)(runtimeCursor->registers + 1);
	}
	nerpsruntimeGlobs.messagePermit = TRUE;
	NERPFunc__SetMessagePermit(&permitArg);
	nerpsfileGlobs.instructions =
		(NERPsInstruction *)File_LoadBinary(filename, &nerpsfileGlobs.scriptSize);
	return (uint)(nerpsfileGlobs.instructions != (NERPsInstruction *)0x0);
}

// <LegoRR.exe @00452e70>
bool32 __cdecl LegoRR::NERPsFile_LoadMessageFile(const char* filename)
{

	// Stock body: buffer is not null-terminated; keys skipped with sscanf; lists grown with
	// Mem_Alloc + copy + Mem_Free; lines collected in locals; the carriage flag reuses newLine.
	bool32 newLine = true;
	uint32 lineCount = 0;
	uint32 fileSize;
	char** linesList;
	char imageName[128];
	char imageKeyBuff[128];
	char soundName[4096];
	char soundKeyBuff[4096];
	char* s;

	if ((nerpsfileGlobs.messageBuffer = (char*)Gods98::File_LoadBinary(filename, &fileSize)) != nullptr) {
		for (s = nerpsfileGlobs.messageBuffer; (uint32)(s - nerpsfileGlobs.messageBuffer) < fileSize; s++) {
			if (*s == '_') *s = ' ';
			if ((uchar8)*s < ' ') {
				*s = '\0';
				newLine = true;
			}
			else {
				if (newLine) {
					if (*s == ':') {
						char* imageKey = ++s;
						if (std::sscanf(s, "%s", imageKeyBuff) != 0) {
							s += std::strlen(imageKeyBuff);
							newLine = false;
							while ((uchar8)*s < '!' && (uint32)(s - nerpsfileGlobs.messageBuffer) < fileSize) {
								if (*s == '\r') newLine = true;
								*s = '\0';
								s++;
							}
							if (std::sscanf(s, "%s", imageName) != 0 && !newLine) {
								Gods98::Image* image;
								s += std::strlen(imageName);
								if ((image = Gods98::Image_LoadBMPScaled(imageName, 0, 0)) != nullptr) {
									NERPMessageImage* newList = (NERPMessageImage*)Gods98::Mem_Alloc((nerpsfileGlobs.imageCount + 1) * sizeof(NERPMessageImage));
									uint32 i;
									for (i = 0; i < nerpsfileGlobs.imageCount; i++) newList[i] = nerpsfileGlobs.imageList[i];
									if (nerpsfileGlobs.imageCount) Gods98::Mem_Free(nerpsfileGlobs.imageList);
									newList[nerpsfileGlobs.imageCount].key = imageKey;
									newList[nerpsfileGlobs.imageCount].image = image;
									nerpsfileGlobs.imageList = newList;
									nerpsfileGlobs.imageCount++;
								}
							}
						}
				}
				if (*s == '$') {
					char* soundKey = ++s;
					if (std::sscanf(s, "%s", soundKeyBuff) != 0) {
						s += std::strlen(soundKeyBuff);
						newLine = false;
						while ((uchar8)*s < '!' && (uint32)(s - nerpsfileGlobs.messageBuffer) < fileSize) {
							if (*s == '\r') newLine = true;
							*s = '\0';
							s++;
						}
						if (std::sscanf(s, "%s", soundName) != 0 && !newLine) {
							sint32 sound3DHandle;
							s += std::strlen(soundName);
							if ((sound3DHandle = Gods98::Sound3D_Load(soundName, true, false, 0)) != 0) {
								NERPMessageSound* newList = (NERPMessageSound*)Gods98::Mem_Alloc((nerpsfileGlobs.soundCount + 1) * sizeof(NERPMessageSound));
								uint32 i;
								for (i = 0; i < nerpsfileGlobs.soundCount; i++) newList[i] = nerpsfileGlobs.soundList[i];
								if (nerpsfileGlobs.soundCount) Gods98::Mem_Free(nerpsfileGlobs.soundList);
								newList[nerpsfileGlobs.soundCount].key = soundKey;
								newList[nerpsfileGlobs.soundCount].sound3DHandle = sound3DHandle;
								nerpsfileGlobs.soundList = newList;
								nerpsfileGlobs.soundCount++;
								nerpsfileGlobs.messageHistory[0] = nerpsfileGlobs.soundCount;
							}
						}
					}
				}
				else {
					char** newLines = (char**)Gods98::Mem_Alloc((lineCount + 1) * sizeof(char*));
					uint32 i;
					for (i = 0; i < lineCount; i++) newLines[i] = linesList[i];
					if (lineCount) Gods98::Mem_Free(linesList);
					newLines[lineCount] = s;
					linesList = newLines;
					lineCount++;
				}
				}
				newLine = false;
			}
		}
		nerpsfileGlobs.lineCount = lineCount;
		nerpsfileGlobs.lineList = linesList;
		return true;
	}
	nerpsfileGlobs.messageHistory[0] = nerpsfileGlobs.soundCount;
	return false;

}

// <LegoRR.exe: no separate copy>
char* __cdecl LegoRR::NERPsFile_GetMessageLine(uint32 lineIndex)
{
	if (lineIndex < nerpsfileGlobs.lineCount) {
		return nerpsfileGlobs.lineList[lineIndex];
	}
	return nullptr;
}

// <LegoRR.exe @00453220>
bool32 __cdecl LegoRR::NERPsFile_Free(void)
{
	if (nerpsfileGlobs.scriptSize != 0) {
		Gods98::Mem_Free(nerpsfileGlobs.instructions);
	}

	if (nerpsfileGlobs.messageBuffer != nullptr) {
		Gods98::Mem_Free(nerpsfileGlobs.messageBuffer);
		if (nerpsfileGlobs.lineList != nullptr) {
			Gods98::Mem_Free(nerpsfileGlobs.lineList);
		}
	}

	nerpsfileGlobs.messageBuffer = nullptr;
	nerpsfileGlobs.lineList = nullptr;
	nerpsfileGlobs.lineCount = 0;
	nerpsfileGlobs.scriptSize = 0;

	for (uint32 i = 0; i < nerpsfileGlobs.soundCount; i++) {
		Gods98::Sound3D_Remove(nerpsfileGlobs.soundList[i].sound3DHandle);
	}

	if (nerpsfileGlobs.soundCount > 0) {
		if (nerpsfileGlobs.soundList != nullptr) {
			Gods98::Mem_Free(nerpsfileGlobs.soundList);
			nerpsfileGlobs.soundList = nullptr;
		}
		nerpsfileGlobs.soundCount = 0;
	}

	std::memset(&nerpsfileGlobs, 0, sizeof(nerpsfileGlobs));

	Text_Clear();
	return true;
}

// Helper function that converts an instruction for a call with zero arguments into its literal return value.
// <LegoRR.exe @004532e0>

void __cdecl LegoRR::NERPsRuntime_LoadLiteral(IN OUT NERPsInstruction* instruction)
{
	uint32 instr = *(uint32*)instruction;
	uint32 opcode = instr;
	uint32 operand = instr;
	
	opcode &= 0xffff0000;
	operand &= 0xffff;
	
	if (opcode == 0x20000 && 
	    c_nerpsFunctions[operand].arguments == NERPS_ARGS_0) {
		
		instr = (uint32)(*c_nerpsFunctions[operand].function)((int*)0x0);
	}
	
	*(uint32*)instruction = instr;
}

// <LegoRR.exe @00453320>

// Stock body: instructions handled as raw DWORDs (hiword opcode, loword operand)
// in if/else chains; the counter is only ever incremented (kept by VC5).
#define NERPS_OPERAND(x)	((x) & 0xffff)
void __cdecl LegoRR::NERPsRuntime_Execute(real32 elapsedAbs)
{
	uint32 i, regB, execCount = 0;
	const uint32* instructions;
	uint32 argsStack[3];
	uint32 count;
	char logBuff[512];
	uint32 regA, cmp, negate, argc;

	if (nerpsfileGlobs.instructions == nullptr) return;

	instructions = (const uint32*)nerpsfileGlobs.instructions;
	count = nerpsfileGlobs.scriptSize / 4;

	for (i = 0, regA = 0, cmp = 0, negate = 0; i < count; i++) {
		argc = 0;
		if (instructions[i] & 0x20000) {
			if (NERPS_OPERAND(instructions[i]) == 0 && (regA || cmp == 0)) break;
			uint32 nargs = c_nerpsFunctions[NERPS_OPERAND(instructions[i])].arguments;
			if (nargs == NERPS_ARGS_0 || nargs == NERPS_ARGS_1 || nargs == NERPS_ARGS_2) {
				if (nargs == NERPS_ARGS_0) {
					regB = c_nerpsFunctions[NERPS_OPERAND(instructions[i])].function(nullptr);
				} else if (nargs == NERPS_ARGS_1) {
					argsStack[0] = instructions[i+1];
					NERPsRuntime_LoadLiteral((NERPsInstruction*)&argsStack[0]);
					regB = c_nerpsFunctions[NERPS_OPERAND(instructions[i])].function((sint32*)argsStack);
					argc = 1;
				} else if (nargs == NERPS_ARGS_2) {
					argsStack[0] = instructions[i+1];
					argsStack[1] = instructions[i+2];
					NERPsRuntime_LoadLiteral((NERPsInstruction*)&argsStack[0]);
					NERPsRuntime_LoadLiteral((NERPsInstruction*)&argsStack[1]);
					regB = c_nerpsFunctions[NERPS_OPERAND(instructions[i])].function((sint32*)argsStack);
					argc = 2;
				}
				i += argc;
				if (negate) regB = !regB;
				if (cmp == 0) regA = regB;
				else if (cmp == 1) regA = (regA && regB);
				else if (cmp == 2) regA = (regA || regB);
				else if (cmp == 3) regA = (regA > regB);
				else if (cmp == 4) regA = (regA < regB);
				else if (cmp == 5) regA = (regA == regB);
				else if (cmp == 6) regA = (regA >= regB);
				else if (cmp == 7) regA = (regA <= regB);
				else if (cmp == 8) regA = (regA != regB);
				negate = 0;
				cmp = 1;
			} else if (nargs == NERPS_ARGS_0_NORETURN) {
				if (regA) {
					if (nerpsruntimeGlobs.logFuncCalls) std::sprintf(logBuff, "Func Call %s", c_nerpsFunctions[NERPS_OPERAND(instructions[i])].name);
					c_nerpsFunctions[NERPS_OPERAND(instructions[i])].function(nullptr);
				}
				regA = 0;
				cmp = 0;
				negate = 0;
				execCount++;
			} else if (nargs == NERPS_ARGS_1_NORETURN) {
				if (regA) {
					if (nerpsruntimeGlobs.logFuncCalls) std::sprintf(logBuff, "Func Call %s", c_nerpsFunctions[NERPS_OPERAND(instructions[i])].name);
					argsStack[0] = instructions[i+1];
					NERPsRuntime_LoadLiteral((NERPsInstruction*)&argsStack[0]);
					c_nerpsFunctions[NERPS_OPERAND(instructions[i])].function((sint32*)argsStack);
				}
				i += 1;
				regA = 0;
				cmp = 0;
				negate = 0;
				execCount++;
			} else if (nargs == NERPS_ARGS_2_NORETURN) {
				if (regA) {
					argsStack[0] = instructions[i+1];
					argsStack[1] = instructions[i+2];
					NERPsRuntime_LoadLiteral((NERPsInstruction*)&argsStack[0]);
					NERPsRuntime_LoadLiteral((NERPsInstruction*)&argsStack[1]);
					c_nerpsFunctions[NERPS_OPERAND(instructions[i])].function((sint32*)argsStack);
				}
				i += 2;
				regA = 0;
				cmp = 0;
				negate = 0;
				execCount++;
			} else if (nargs == NERPS_ARGS_3_NORETURN) {
				if (regA) {
					argsStack[0] = instructions[i+1];
					argsStack[1] = instructions[i+2];
					argsStack[2] = instructions[i+3];
					NERPsRuntime_LoadLiteral((NERPsInstruction*)&argsStack[0]);
					NERPsRuntime_LoadLiteral((NERPsInstruction*)&argsStack[1]);
					NERPsRuntime_LoadLiteral((NERPsInstruction*)&argsStack[2]);
					c_nerpsFunctions[NERPS_OPERAND(instructions[i])].function((sint32*)argsStack);
				}
				i += 3;
				regA = 0;
				cmp = 0;
				negate = 0;
				execCount++;
			}
		} else if (instructions[i] & 0x10000) {
			negate = 0;
			if (NERPS_OPERAND(instructions[i]) == 0) cmp = 1;
			else if (NERPS_OPERAND(instructions[i]) == 2) cmp = 2;
			else if (NERPS_OPERAND(instructions[i]) == 1) negate = 1;
			else if (NERPS_OPERAND(instructions[i]) == 5) cmp = 3;
			else if (NERPS_OPERAND(instructions[i]) == 6) cmp = 4;
			else if (NERPS_OPERAND(instructions[i]) == 7) cmp = 5;
			else if (NERPS_OPERAND(instructions[i]) == 8) cmp = 6;
			else if (NERPS_OPERAND(instructions[i]) == 9) cmp = 7;
			else if (NERPS_OPERAND(instructions[i]) == 10) cmp = 8;
		} else if (instructions[i] & 0x40000) {
			regA = 0;
			cmp = 0;
			negate = 0;
			execCount++;
		} else if (instructions[i] & 0x80000) {
			if (regA) i = NERPS_OPERAND(instructions[i]);
			regA = 0;
			cmp = 0;
			negate = 0;
			execCount++;
		} else {
			regB = (sint32)(sint16)instructions[i];
			if (negate) regB = !regB;
			if (cmp == 0) regA = regB;
			else if (cmp == 1) regA = (regA && regB);
			else if (cmp == 2) regA = (regA || regB);
			else if (cmp == 3) regA = (regA > regB);
			else if (cmp == 4) regA = (regA < regB);
			else if (cmp == 5) regA = (regA == regB);
			else if (cmp == 6) regA = (regA >= regB);
			else if (cmp == 7) regA = (regA <= regB);
			else if (cmp == 8) regA = (regA != regB);
			negate = 0;
			cmp = 1;
		}
	}

	NERPsRuntime_EndExecute(elapsedAbs);
}
#undef NERPS_OPERAND

VC5_SYMPAD_Y(6, 900713);

// <LegoRR.exe @00453900>
void __cdecl LegoRR::NERPs_SetHasNextButton(bool32 hasNextButton)
{
	// (global)
	nerpsHasNextButton = hasNextButton;
}

// <LegoRR.exe @00453910>
void __cdecl LegoRR::NERPsRuntime_RepeatMessage(void)
{
	// (global)
	if (nerpsHasNextButton) {
		NERPs_RestartMessageSample();
	}
}

// <LegoRR.exe @00453920>

void __cdecl LegoRR::NERPsRuntime_AdvanceMessage(void)
{
	sint32 gameSpeedStack[2];
	gameSpeedStack[0] = 100;
	gameSpeedStack[1] = FALSE;
	
	Lego_SetPointerSFX(PointerSFX_Okay);
	if (nerpsfileGlobs.historyBackOffset != 0) {
		nerpsfileGlobs.historyBackOffset = nerpsfileGlobs.historyBackOffset + -1;
		if (3 < nerpsfileGlobs.historyBackOffset) {
			nerpsfileGlobs.historyBackOffset = 3;
		}
		if (nerpsfileGlobs.historyBackOffset > (sint32)nerpsfileGlobs.historyCount) {
			nerpsfileGlobs.historyBackOffset = (sint32)nerpsfileGlobs.historyCount;
		}
		char* text = NERPsFile_GetMessageLine(nerpsfileGlobs.messageHistory[nerpsfileGlobs.historyCount - nerpsfileGlobs.historyBackOffset]);
		Text_SetNERPsMessage(text, FALSE);
		if (nerpsfileGlobs.historyBackOffset == 0) {
			Lego_SetMessageNextAndCameraMoving(FALSE, TRUE);
			sint32 tutorialFlags = NERPFunc__GetTutorialFlags((sint32 *)0x0);
			if (tutorialFlags != 0) {
				NERPFunc__SetGameSpeed(gameSpeedStack);
			}
		}
		Lego_SetFlags2_80(TRUE);
		return;
	}
	if (nerpsBOOL_004a7740 != 0) {
		nerpsfileGlobs.linesRead = nerpsfileGlobs.linesRead + 1;
	}
	nerpsBOOL_004a7740 = FALSE;
	return;
}

// <LegoRR.exe @00453bb0>

void __cdecl LegoRR::NERPsRuntime_UpdateTimers(real32 elapsed)
{
	real32 delta = elapsed * 1000.0f;
	delta *= 0.04f;
	for (uint32 i = 0; i < NERPS_TIMERCOUNT; i++) {
		real32 timer = nerpsruntimeGlobs.timers[i];
		timer += delta;
		nerpsruntimeGlobs.timers[i] = timer;
	}

	if (nerpsruntimeGlobs.messageTimer == 0.0f) {
		return;
	}
	if (!(nerpsruntimeGlobs.messageTimer < 0.0f)) {
		if (!nerpsHasNextButton || nerpsruntimeGlobs.nextArrowDisabled) {
			nerpsruntimeGlobs.messageTimer = nerpsruntimeGlobs.messageTimer - delta;
			if (nerpsruntimeGlobs.messageTimer > 0.0f) goto done;
		}
		else {
			if (nerpsruntimeGlobs.prevAdvancePending &&
				((nerpsfileGlobs.historyBackOffset > 0 && nerpsruntimeGlobs.supressArrow) || !nerpsruntimeGlobs.supressArrow)) {
				Lego_SetMessageNextAndCameraMoving(nerpsBOOL_004a7740, true);
			}
			nerpsruntimeGlobs.prevAdvancePending = nerpsBOOL_004a7740;
			if (nerpsBOOL_004a7740) goto done;
			goto zero;
		}
	}
zero:
	nerpsruntimeGlobs.messageTimer = 0.0f;
done:
	if (nerpsfileGlobs.AdvisorTalkingMode && nerpsruntimeGlobs.messageTimer < 1000.0f) {
		Advisor_End();
		return;
	}
	return;
}

// <LegoRR.exe @00453da0>

void __cdecl LegoRR::NERPsRuntime_EndExecute(real32 elapsedAbs)
{
	Point2I camLockOnBlock;

	// Update camera object lock-on.
	if (nerpsfileGlobs.camIsLockedOn) {
		// Smooth track object.
		if (nerpsfileGlobs.camLockOnObject != nullptr) {
			// Locked-on to a real object.
			LegoObject_GetBlockPos(nerpsfileGlobs.camLockOnObject, &camLockOnBlock.x, &camLockOnBlock.y);
			LegoObject_GetPosition(nerpsfileGlobs.camLockOnObject, &nerpsfileGlobs.camLockOnPos.x, &nerpsfileGlobs.camLockOnPos.y);
			Lego_Goto(nerpsfileGlobs.camLockOnObject, nullptr, true);
		}
		else if (nerpsfileGlobs.camLockOnRecord < OBJECT_MAXRECORDOBJECTS) { // (0-indexed)
			// Locked-on to a record object pointer.
			LegoObject* recordObj;
			if (!Lego_GetRecordObject(nerpsfileGlobs.camLockOnRecord, &recordObj)) {
				nerpsfileGlobs.camIsLockedOn = false; // Record object likely no longer exists.
			}
			else {
				LegoObject_GetBlockPos(recordObj, &camLockOnBlock.x, &camLockOnBlock.y);
				LegoObject_GetPosition(recordObj, &nerpsfileGlobs.camLockOnPos.x, &nerpsfileGlobs.camLockOnPos.y);
				Lego_Goto(recordObj, nullptr, true);
			}
		}
	}

	// Update camera zooming.
	if (nerpsfileGlobs.camIsZooming) {
		real32 zoomAmount = nerpsfileGlobs.camZoomTotal / (elapsedAbs * STANDARD_FRAMERATE);
		nerpsfileGlobs.camZoomMoved += zoomAmount;

		if ((nerpsfileGlobs.camZoomMoved > nerpsfileGlobs.camZoomTotal - 5.0f) &&
			(nerpsfileGlobs.camZoomMoved < nerpsfileGlobs.camZoomTotal + 5.0f))
		{
			nerpsfileGlobs.camIsZooming = false;
			nerpsfileGlobs.camZoomMoved = 0.0f;
		}

		Camera_AddZoom(legoGlobs.cameraMain, zoomAmount);
	}

	// Update camera rotating.
	if (nerpsfileGlobs.camIsRotating) {
		real32 rotateLeft;
		if (nerpsfileGlobs.camRotTotal > 0.0f)
			rotateLeft = (nerpsfileGlobs.camRotTotal - nerpsfileGlobs.camRotMoved) / 6.0f;
		else
			rotateLeft = (nerpsfileGlobs.camRotTotal + nerpsfileGlobs.camRotMoved) / 6.0f;
		real32 rotateAmount = noinline(Lego_GetElapsedAbs)() * rotateLeft / 3.0f;
		nerpsfileGlobs.camRotMoved += rotateAmount;

		if ((nerpsfileGlobs.camRotTotal > 0.0f && (nerpsfileGlobs.camRotTotal - 1.0f < (real64)nerpsfileGlobs.camRotMoved)) ||
			(nerpsfileGlobs.camRotTotal < 0.0f && (nerpsfileGlobs.camRotTotal + 1.0f > (real64)nerpsfileGlobs.camRotMoved)))
		{
			nerpsfileGlobs.camIsRotating = false;
			nerpsfileGlobs.camRotMoved = 0.0f;
		}
		Camera_AddRotation(legoGlobs.cameraMain, rotateAmount * (M_PI / 180.0f)); // Degrees to radians.
	}

	// Set game speed to 100% during level outro(?) and outro objective message.
	if (noinline(Lego_GetLevel)()->status != LEVELSTATUS_INCOMPLETE) {
		sint32 gameSpeedStack[2] = { 100, false, };
		NERPFunc__SetGameSpeed(gameSpeedStack);
	}
}

// <LegoRR.exe @00454020>
bool32 __cdecl LegoRR::NERPs_LiveObject_Callback_FindGatheringRockMonster(LegoObject* liveObj, void* pOutLiveObj)
{
	if (liveObj != nullptr && LegoObject_IsRockMonsterCanGather(liveObj)) {
		*(LegoObject**)pOutLiveObj = liveObj;
		return true;
	}
	return false;
}

// DATA: SearchNERPsSetMonsterAttack* search
// <LegoRR.exe @00454300>

bool32 __cdecl LegoRR::NERPs_LegoObject_Callback_SetMonsterAttack(LegoObject* liveObj, void* pSearch)
{
	SearchNERPsSetMonsterAttack* search = (SearchNERPsSetMonsterAttack*)pSearch;
	if (liveObj != nullptr) {
		Point2I blockPos;
		LegoObject_GetBlockPos(liveObj, &blockPos.x, &blockPos.y);

		if (Level_Block_IsSolidBuilding(blockPos.x, blockPos.y, true)) {
			StatsFlags2 sflags2 = StatsObject_GetStatsFlags2(liveObj);

			if ((search->sflags2Exclude & sflags2) != 0 || search->sflags2Include != (StatsFlags2)-1) {
				if ((search->sflags2Include & StatsObject_GetStatsFlags2(liveObj)) == 0) {
					return false;
				}
				if (search->sflags2Exclude != (StatsFlags2)-1) {
					return false;
				}
			}

			switch (search->stopAttacking) {
			case 0:
				AITask_DoRepair(liveObj);
				break;
			case 1:
				AITask_StopRepairForObject(liveObj);
				return false;
			}
		}
	}
	return false;
}

// <LegoRR.exe @00454410>
void __cdecl LegoRR::NERPs_SetObjectsLevel(const char* objName, uint32 objLevel)
{
	struct SearchSetObjectsLevel {
		char objName[128];
		uint32 objLevel;
		LegoObject_Type objType;
		LegoObject_ID objID;
	} search;
	std::sprintf(search.objName, "%s", objName);
	search.objLevel = objLevel;
	Lego_GetObjectByName(objName, &search.objType, &search.objID, nullptr);
	LegoObject_RunThroughListsSkipUpgradeParts(NERPs_LiveObject_Callback_SetLevelOfObjects, &search);
}

// DATA: SearchSetObjectsLevel_8c*
// <LegoRR.exe @00454480>
bool32 __cdecl LegoRR::NERPs_LiveObject_Callback_SetLevelOfObjects(LegoObject* liveObj, void* pSearch)
{
	struct SearchSetObjectsLevel {
		char objName[128];
		uint32 objLevel;
		LegoObject_Type objType;
		LegoObject_ID objID;
	};
	const SearchSetObjectsLevel* search = static_cast<const SearchSetObjectsLevel*>(pSearch);
	if (liveObj != nullptr && liveObj->type == search->objType && liveObj->id == search->objID) {
		StatsObject_SetObjectLevel(liveObj, search->objLevel);
	}
	return false;
}

// DATA: SearchNERPsCountRecordObjects*
// <LegoRR.exe @004544c0>
bool32 __cdecl LegoRR::NERPs_LiveObject_Callback_CountRecordObjectsAtBlock(BlockPointer* blockPointer, uint32 bx, uint32 by, void* pSearch)
{
	SearchNERPsCountRecordObjects* search = static_cast<SearchNERPsCountRecordObjects*>(pSearch);

	Lego_Level* level = noinline(Lego_GetLevel)();
	real32 worldPos[3];
	LegoObject_GetPosition(search->recordObj, &worldPos[0], &worldPos[1]);

	Point2I blockPos;

	Map3D_WorldToBlockPos_NoZ(level->map, worldPos[0], worldPos[1], &blockPos.x, &blockPos.y);

	if (static_cast<sint32>(bx) == blockPos.x && static_cast<sint32>(by) == blockPos.y) {
		search->count++;
	}
	return true;
}

// <LegoRR.exe: address not established>
//void __cdecl LegoRR::NERPsRuntime_DrawTutorialIcon(Lego_Level* level, Gods98::Viewport* viewMain, real32 elapsedGame, real32 elapsedAbs);

// <LegoRR.exe: address not established>
//sint32 __cdecl LegoRR::NERPs_GetIconClicked(Interface_MenuItemType* pMenuIcon);

// <LegoRR.exe: address not established>
//void __cdecl LegoRR::NERPsRuntime_IncHiddenObjectsFound(LegoObject_Type unused_objType);

// <LegoRR.exe: address not established>
//void __cdecl LegoRR::NERPsRuntime_ClearHiddenObjectsFound(void);

// DATA: SearchNERPsSetObjectHealthPain* search
// <LegoRR.exe @004549b0>

bool32 __cdecl LegoRR::NERPs_LiveObject_Callback_SetRockMonsterHealthType(LegoObject* liveObj, void* pSearch)
{
	SearchNERPsSetObjectHealthPain* search = (SearchNERPsSetObjectHealthPain*)pSearch;

	uint32 type = search->type;
	if (type == 0 || type == 1 || type == 2) {
		if (liveObj->type == LegoObject_RockMonster) {

			switch (search->type) {
			case SearchNERPsSetObjectHealthPain::Type::GetRunningAway:
				{
					if (liveObj->health > 0.0f) {
						if (liveObj->health < (liveObj->stats->PainThreshold - (liveObj->stats->PainThreshold / 100.0f) * 20.0f)) {
							LegoObject_Route_End(liveObj, false);
							search->runningAwayCount++;
						}
					}
				}
				break;

			case SearchNERPsSetObjectHealthPain::Type::SetPainThreshold:
				liveObj->stats->PainThreshold = search->painHealthValue;
				break;

			case SearchNERPsSetObjectHealthPain::Type::SetHealth:
				liveObj->health = search->painHealthValue;
				break;
			}
		}
	}
	return false;
}

// <LegoRR.exe: address not established>
//sint32 __cdecl LegoRR::NERPsRuntime_SetSubmenuIconClicked(const char* itemName, sint32 clickedCount);

// <LegoRR.exe: address not established>
//sint32 __cdecl LegoRR::NERPsRuntime_FlashSubmenuIcon(const char* objName, bool32 flash);

// <LegoRR.exe: address not established>
//bool32 __cdecl LegoRR::NERPsRuntime_Enumerate_SetTutorialBlockClicks(BlockPointer* blockPointer, uint32 bx, uint32 by, void* pClickCount);

// <LegoRR.exe: address not established>
//bool32 __cdecl LegoRR::NERPsRuntime_Enumerate_SetTutorialCrystals(BlockPointer* blockPointer, uint32 bx, uint32 by, void* pCrystalCount);

// <LegoRR.exe: address not established>
//bool32 __cdecl LegoRR::NERPs_SetOreAtBlock(BlockPointer* blockPointer, uint32 bx, uint32 by, void* pGenerateOre);

// <LegoRR.exe: address not established>
//sint32 __cdecl LegoRR::NERPsRuntime_CountSelectedUnits_ByObjectName(const char* objName);

// <LegoRR.exe: address not established>
//bool32 __cdecl LegoRR::NERPs_Game_DoCallbacks_ByObjectName(const char* objName);

// <LegoRR.exe: address not established>
//bool32 __cdecl LegoRR::NERPs_LiveObject_Callback_ByObjectTypeIndex_IsDriving(LegoObject* liveObj1, LegoObject* liveObj_template);

// <LegoRR.exe: address not established>
//bool32 __cdecl LegoRR::NERPsRuntime_Callback_GetTutorialCrystals(BlockPointer* blockPointer, uint32 bx, uint32 by, OUT void* pTutorialCrystals);

// <LegoRR.exe: address not established>
//bool32 __cdecl LegoRR::NERPsRuntime_Callback_GetTutorialBlockClicks(BlockPointer* blockPointer, uint32 bx, uint32 by, OUT void* pClicks);

// <LegoRR.exe: address not established>
//sint32 __cdecl LegoRR::NERPsRuntime_GetLevelObjectsBuilt(const char* objName, sint32 objLevel);

// <LegoRR.exe: address not established>
//bool32 __cdecl LegoRR::NERPsRuntime_LiveObjectCallback_GetPoweredObjectsBuilt(LegoObject* liveObj, void* search);

// <LegoRR.exe: address not established>
//uint32 __cdecl LegoRR::NERPsRuntime_GetPreviousLevelObjectsBuilt(const char* objName, sint32 objLevel);

// <LegoRR.exe: address not established>
//sint32 __cdecl LegoRR::NERPs_SubMenu_GetBuildingVehicleIcon_ByObjectName(const char* objName);

// <LegoRR.exe: address not established>
//bool32 __cdecl LegoRR::NERPsRuntime_FlashIcon(Interface_MenuItemType menuIcon, bool32 flash);

// <LegoRR.exe: address not established>
//bool32 __cdecl LegoRR::NERPsRuntime_IsMessagePermit(void);

// <LegoRR.exe: address not established>
//bool32 __cdecl LegoRR::NERPsRuntime_GetMessageWait(void);

// <LegoRR.exe: address not established>

// <LegoRR.exe: address not established>
//void __cdecl LegoRR::NERPsRuntime_EnumerateBlockPointers(sint32 blockPointerID, NERPsBlockPointerCallback callback, void* data);

// DATA: SearchNERPsTutorialAction* search
// <LegoRR.exe @00454600>

void __cdecl LegoRR::NERPsRuntime_DrawTutorialIcon(Lego_Level* level, Gods98::Viewport* viewMain, real32 elapsedGame, real32 elapsedAbs)
{
	// The sine stays double until after the timer update: narrowing it there gives stock's late bob store.
	const real64 sinVal = std::sin(nerpsruntimeGlobs.tutorialIconTimer);
	// Stock 0x004548c0 multiplies twice (no constant folding) by 25.0f and -1/75 and subtracts.
	real32 fr = elapsedAbs * 25.0f;
	nerpsruntimeGlobs.tutorialIconTimer -= fr * -0.013333334f;
	const real32 bob = (real32)sinVal;

	if (nerpsfileGlobs.RecordObjectPointer == 0) {
		return;
	}

	LegoObject* recordObj;
	if (Lego_GetRecordObject(nerpsfileGlobs.RecordObjectPointer - 1, &recordObj)) {
		recordObj->bool_3f8 = true;

		Vector3F worldPos;
		LegoObject_GetPosition(recordObj, &worldPos.x, &worldPos.y);
		worldPos.z = Map3D_GetWorldZ(level->map, worldPos.x, worldPos.y);

		Point2F screenPos;
		Gods98::Viewport_WorldToScreen(viewMain, &screenPos, &worldPos);
		Gods98::Image* icon = legoGlobs.TutorialIcon;
		screenPos.x -= (real32)((sint32)icon->width / 2);
		// Both addends parenthesised: VC5 then keeps +20.0f (faddp) and still converts the height first.
		// Unparenthesised it rewrites the sum as height - bob * -20.0f.
		screenPos.y -= ((real32)((sint32)icon->height * 2)) + (bob * 20.0f);
		Gods98::Image_DisplayScaled(icon, nullptr, &screenPos, nullptr);
	}
}

// <LegoRR.exe @00454710>
sint32 __cdecl LegoRR::NERPs_GetIconClicked(Interface_MenuItemType* pMenuIcon)
{
	return Interface_GetIconClicked(*pMenuIcon);
}

// <LegoRR.exe @00454880>
void __cdecl LegoRR::NERPsRuntime_IncHiddenObjectsFound(LegoObject_Type unused_objType)
{
	nerpsruntimeGlobs.hiddenObjectsFound += 1;
}

// <LegoRR.exe @00454890>
void __cdecl LegoRR::NERPsRuntime_ClearHiddenObjectsFound(void)
{
	nerpsruntimeGlobs.hiddenObjectsFound = 0;
}

// <LegoRR.exe @00454bd0>
sint32 __cdecl LegoRR::NERPsRuntime_SetSubmenuIconClicked(const char* itemName, sint32 clickedCount)
{
	LegoObject_Type objType;
	LegoObject_ID objID;
	Lego_GetObjectByName(itemName, &objType, &objID, nullptr);
	return Interface_SetSubmenuIconClicked(objType, objID, clickedCount);
}

// <LegoRR.exe @00454c10>
sint32 __cdecl LegoRR::NERPsRuntime_FlashSubmenuIcon(const char* objName, bool32 flash)
{
	LegoObject_Type objType;
	LegoObject_ID objID;
	Lego_GetObjectByName(objName, &objType, &objID, nullptr);
	Interface_SetSubmenuIconFlash(objType, objID, flash);
	return static_cast<sint32>(objType);
}

// DATA: sint32* pClickCount
// <LegoRR.exe @00454c50>
bool32 __cdecl LegoRR::NERPsRuntime_Enumerate_SetTutorialBlockClicks(BlockPointer* blockPointer, uint32 bx, uint32 by, void* pClickCount)
{
	Lego_Level* level = noinline(Lego_GetLevel)();
	level->blocks[level->width * by + bx].clickCount = *(sint32*)pClickCount;
	return true;
}

// DATA: sint32* pCrystalCount
// <LegoRR.exe @00454ca0>

bool32 __cdecl LegoRR::NERPsRuntime_Enumerate_SetTutorialCrystals(BlockPointer* blockPointer, uint32 bx, uint32 by, void* pCrystalCount)
{
	Lego_Level* level = noinline(Lego_GetLevel)();
	Point2I blockPos;
	sint32 i;
	
	blockPos.x = bx;
	blockPos.y = by;
	level->blocks[level->width * by + bx].generateCrystals = *(sint32*)pCrystalCount;
	i = 0;
	if (0 < *(sint32*)pCrystalCount) {
		do {
			Level_GenerateCrystal(&blockPos, 0, nullptr, true);
			i = i + 1;
		} while (i < *(sint32*)pCrystalCount);
	}
	return true;
}

// <LegoRR.exe @00454d30>
bool32 __cdecl LegoRR::NERPs_SetOreAtBlock(BlockPointer* blockPointer, uint32 bx, uint32 by, void* pGenerateOre)
{
	Lego_Level* level = noinline(Lego_GetLevel)();
	Point2I blockPos = { static_cast<sint32>(bx), static_cast<sint32>(by) };
	level->blocks[level->width * by + bx].generateOre = *static_cast<sint32*>(pGenerateOre);
	Level_GenerateOre(&blockPos, 0, nullptr, false);
	return true;
}

// <LegoRR.exe @00454db0>
sint32 __cdecl LegoRR::NERPsRuntime_CountSelectedUnits_ByObjectName(const char* objName)
{
	LegoObject_Type objType;
	LegoObject_ID objID;
	sint32 count = 0;
	uint32 i;
	LegoObject** pUnit;

	Lego_GetObjectByName(objName, &objType, &objID, nullptr);
	pUnit = Message_GetSelectedUnits();
	for (i = 0; i < Message_GetNumSelectedUnits(); i++, pUnit++) {
		if ((*pUnit)->type == objType && (*pUnit)->id == objID) {
			count++;
		}
	}
	return count;
}

// <LegoRR.exe @00455060>
bool32 __cdecl LegoRR::NERPs_Game_DoCallbacks_ByObjectName(const char* objName)
{
	struct {
		LegoObject_Type objType;
		LegoObject_ID objID;
		sint32 count;
	} s;

	Lego_GetObjectByName(objName, &s.objType, &s.objID, nullptr);
	s.count = 0;
	LegoObject_RunThroughListsSkipUpgradeParts(NERPs_LiveObject_Callback_ByObjectTypeIndex_IsDriving, &s);
	return s.count;
}

// DATA: Search object type, ID, and matching-driver count.
// <LegoRR.exe @004550a0>
bool32 __cdecl LegoRR::NERPs_LiveObject_Callback_ByObjectTypeIndex_IsDriving(LegoObject* liveObj, void* pSearch)
{
	struct SearchDrivingObject {
		LegoObject_Type objType;
		LegoObject_ID objID;
		sint32 count;
	};
	SearchDrivingObject* search = (SearchDrivingObject*)pSearch;
	if (liveObj->type == search->objType && liveObj->id == search->objID && liveObj->driveObject != nullptr) {
		search->count++;
	}
	return false;
}

// DATA: sint32* pTutorialCrystals
// <LegoRR.exe @00455130>
bool32 __cdecl LegoRR::NERPsRuntime_Callback_GetTutorialCrystals(BlockPointer* blockPointer, uint32 bx, uint32 by, void* pTutorialCrystals)
{
	Lego_Level* level = noinline(Lego_GetLevel)();
	sint32* count = (sint32*)pTutorialCrystals;
	*count += level->blocks[level->width * by + bx].generateCrystals;
	return true;
}

// DATA: sint32* pClicks
// <LegoRR.exe @00455190>
bool32 __cdecl LegoRR::NERPsRuntime_Callback_GetTutorialBlockClicks(BlockPointer* blockPointer, uint32 bx, uint32 by, void* pClicks)
{
	Lego_Level* level = noinline(Lego_GetLevel)();
	sint32* count = (sint32*)pClicks;
	*count += level->blocks[level->width * by + bx].clickCount;
	return true;
}

// <LegoRR.exe @004551f0>
int __cdecl LegoRR::NERPsRuntime_GetLevelObjectsBuilt(const char* objName, sint32 objLevel)
{
	LegoObject_Type objType;
	LegoObject_ID objID;
	uint32 levels;
	uint32 i;
	uint32 totalCount;
	
	Lego_GetObjectByName(objName, &objType, &objID, nullptr);
	
	if (objLevel < 0) {
		totalCount = 0;
		for (i = 0; i < Stats_GetLevels(objType, objID); i++) {
			if (objLevel == -1) {
				levels = LegoObject_GetLevelObjectsBuilt(objType, objID, i, TRUE);
				totalCount = levels + totalCount;
			}
			if (objLevel == -2) {
				struct SearchObjectTypeCount_c {
					LegoObject_Type objType;
					LegoObject_ID objIndex;
					uint32 count;
				} searchCounts;
				searchCounts.objType = objType;
				searchCounts.objIndex = objID;
				searchCounts.count = 0;
				LegoObject_RunThroughListsSkipUpgradeParts(NERPsRuntime_LiveObjectCallback_GetPoweredObjectsBuilt, &searchCounts);
				totalCount = totalCount + searchCounts.count;
			}
		}
		return totalCount;
	}
	levels = LegoObject_GetLevelObjectsBuilt(objType, objID, objLevel, TRUE);
	return levels;
}

// <LegoRR.exe: address not established>

// <LegoRR.exe: address not established>

// DATA: SearchObjectTypeCount_c*
// <LegoRR.exe @004552c0>
bool32 __cdecl LegoRR::NERPsRuntime_LiveObjectCallback_GetPoweredObjectsBuilt(LegoObject* liveObj, void* pSearch)
{
	struct SearchObjectTypeCount {
		LegoObject_Type objType;
		LegoObject_ID objID;
		uint32 count;
	};
	SearchObjectTypeCount* search = static_cast<SearchObjectTypeCount*>(pSearch);
	if (liveObj->type == search->objType && liveObj->id == search->objID) {
		search->count = (liveObj->flags3 & LIVEOBJ3_HASPOWER) ? (search->count + 1) : 0;
	}
	return false;
}

// <LegoRR.exe @00455300>
uint32 __cdecl LegoRR::NERPsRuntime_GetPreviousLevelObjectsBuilt(const char* objName, sint32 objLevel)
{
	LegoObject_Type objType;
	LegoObject_ID objID;
	Lego_GetObjectByName(objName, &objType, &objID, nullptr);
	return LegoObject_GetPreviousLevelObjectsBuilt(objType, objID, static_cast<uint32>(objLevel));
}

// <LegoRR.exe @00455340>
sint32 __cdecl LegoRR::NERPs_SubMenu_GetBuildingVehicleIcon_ByObjectName(const char* objName)
{
	LegoObject_Type objType;
	LegoObject_ID objID;
	Lego_GetObjectByName(objName, &objType, &objID, nullptr);
	return Interface_GetSubmenuIconClicked(objType, objID);
}

// <LegoRR.exe @00455370>
bool32 __cdecl LegoRR::NERPsRuntime_FlashIcon(Interface_MenuItemType menuIcon, bool32 flash)
{
	if (flash == true) {
		if (Interface_SetAdvisorPointToFashingIcon(menuIcon, true)) {
			Interface_SetIconFlash(menuIcon, true);
			return true;
		}
	}
	else {
		Advisor_End();
		Interface_SetIconFlash(menuIcon, false);
	}
	return false;
}

// <LegoRR.exe: no separate copy>
bool32 __cdecl LegoRR::NERPsRuntime_IsMessagePermit(void)
{
	return nerpsruntimeGlobs.messagePermit;
}

// <LegoRR.exe @00456650>
bool32 __cdecl LegoRR::NERPsRuntime_GetMessageWait(void)
{
	return nerpsruntimeGlobs.messageWait;
}

// <LegoRR.exe @00456810>
void __cdecl LegoRR::NERPs_RestartMessageSample(void)
{
	if (nerpsUnkSampleIndex != -1) {
		Gods98::Sound3D_Play2(Gods98::Sound3DPlay::Normal, nullptr, nerpsUnkSampleIndex, false, nullptr);
	}
}

void __cdecl LegoRR::NERPs_Level_NERPMessage_Parse(const char* text, OPTIONAL OUT char* buffer, bool32 updateTimer)
{
	Gods98::Image* images[20] = { nullptr };
	uint8 imageCount = 0;
	real32 newTimerValue;
	char keyBuff[256];
	char* buffPtr;
	const char* s;
	uint8 i;

	newTimerValue = nerpsMessageTimerValues[2];
	s = text;
	buffPtr = buffer;

	if (nerpsfileGlobs.imageCount == 0 && nerpsfileGlobs.soundCount == 0 && buffer != nullptr) {
		std::strcpy(buffer, text);
	}
	else {
		while (*s != '\0') {
			if (*s == '<') {
				s++;
				char* keyPtr = keyBuff;
				bool keyClosed = false;
				while (*s != '\0' && !keyClosed) {
					if (*s != '>') {
						*keyPtr++ = *s++;
					}
					else {
						*keyPtr++ = '\0';
						s++;
						for (i = 0; i < nerpsfileGlobs.imageCount; i++) {
							if (::_stricmp(nerpsfileGlobs.imageList[i].key, keyBuff) == 0) {
								Gods98::Image* image = nerpsfileGlobs.imageList[i].image;
								keyClosed = true;
								images[imageCount++] = image;
								break;
							}
						}
					}
				}
			}
			else if (*s == '#') {
				s++;
				char* keyPtr = keyBuff;
				bool keyClosed = false;
				while (*s != '\0' && !keyClosed) {
					if (*s != '#') {
						*keyPtr++ = *s++;
					}
					else {
						*keyPtr++ = '\0';
						s++;
						for (i = 0; i < nerpsfileGlobs.soundCount; i++) {
							if (::_stricmp(nerpsfileGlobs.soundList[i].key, keyBuff) == 0) {
								sint32 sound3DHandle = nerpsfileGlobs.soundList[i].sound3DHandle;
								if (nerpsfileGlobs.messageHistory[0] != i) {
									nerpsfileGlobs.messageHistory[0] = i;
									newTimerValue = (Gods98::Sound3D_GetSamplePlayTime(sound3DHandle) * nerpsMessageTimerValues[0]) + nerpsMessageTimerValues[1];
									if (SFX_IsSoundOn()) {
										SFX_StopGlobalSample();
										SFX_SetGlobalSampleDurationIfLE0_AndNullifyHandle(Gods98::Sound3D_GetSamplePlayTime(sound3DHandle) * STANDARD_FRAMERATE);
										Gods98::Sound3D_Play2(Gods98::Sound3DPlay::Normal, nullptr, sound3DHandle, false, nullptr);
										nerpsUnkSampleIndex = sound3DHandle;
										if (!NERPFunc__GetTutorialFlags(nullptr)) {
											Advisor_Start(Advisor_TalkInGame, true);
											nerpsfileGlobs.AdvisorTalkingMode = true;
										}
									}
								}
								break;
							}
						}
						keyClosed = true;
					}
				}
			}
			else {
				if (buffer) *buffPtr++ = *s;
				s++;
			}
		}

		if (buffer) *buffPtr = '\0';

		for (i = 0; i < imageCount; i++) {
			Point2F destPos = nerpsIconPos;
			destPos.x -= (real32)(uint32)(nerpsIconWidth * imageCount);
			destPos.x += (real32)(uint32)(nerpsIconSpace * i);
			Gods98::Image_DisplayScaled(images[i], nullptr, &destPos, nullptr);
		}
	}

	if (updateTimer) {
		nerpsruntimeGlobs.messageTimer = newTimerValue;
	}
}

// <LegoRR.exe @00456b80>
void __cdecl LegoRR::NERPs_InitBlockPointersTable(Lego_Level* level)
{
	for (uint32 i = 0; i < LEGO_MAXBLOCKPOINTERS - 1; i++) {
		level->blockPointers[i] = nullptr;
	}
	for (uint32 x = 0; x < level->width; x++) {
		for (uint32 y = 0; y < level->height; y++) {
			if (level->blocks[y * level->width + x].blockpointer != 0) {
				BlockPointer* blockPointer = (BlockPointer*)Gods98::Mem_Alloc(sizeof(BlockPointer));
				const uint32 blockPointerID = level->blocks[y * level->width + x].blockpointer;
				blockPointer->blockPos.x = x;
				blockPointer->blockPos.y = y;
				blockPointer->next = level->blockPointers[blockPointerID];
				level->blockPointers[blockPointerID] = blockPointer;
				level->blocks[y * level->width + x].blockpointer = 0;
			}
		}
	}
}

// <LegoRR.exe @00456c30>
LegoRR::BlockPointer* __cdecl LegoRR::NERPs_GetBlockPointer(Lego_Level* level, sint32 blockPointerID)
{
	if (blockPointerID >= 0 && blockPointerID < LEGO_MAXBLOCKPOINTERS - 1 && level->blockPointers[blockPointerID] != nullptr) {
		return level->blockPointers[blockPointerID];
	}
	return nullptr;
}

// <LegoRR.exe @00456c60>
void __cdecl LegoRR::NERPs_FreeBlockPointers(void)
{
	Lego_Level* level = noinline(Lego_GetLevel)();
	for (sint32 id = 0; id < LEGO_MAXBLOCKPOINTERS - 1; id++) {
		BlockPointer* blockPointer = NERPs_GetBlockPointer(level, id);
		while (blockPointer != nullptr) {
			BlockPointer* next = blockPointer->next;
			Gods98::Mem_Free(blockPointer);
			blockPointer = next;
		}
		level->blockPointers[id] = nullptr;
	}
}

// <LegoRR.exe @00456cb0>
void __cdecl LegoRR::NERPsRuntime_EnumerateBlockPointers(sint32 blockPointerID, NERPsBlockPointerCallback callback, void* data)
{
	Lego_Level* level = noinline(Lego_GetLevel)();
	BlockPointer* blockPointer = NERPs_GetBlockPointer(level, blockPointerID);
	while (blockPointer != nullptr && callback(blockPointer, blockPointer->blockPos.x, blockPointer->blockPos.y, data)) {
		blockPointer = blockPointer->next;
	}
}

bool32 __cdecl LegoRR::NERPsRuntime_TutorialActionCallback(BlockPointer* unused, uint32 bx, uint32 by, void* pSearch)
{
	Lego_Level* level = noinline(Lego_GetLevel)();
	SearchNERPsTutorialAction* search = (SearchNERPsTutorialAction*)pSearch;

	Point2I blockPos;
	blockPos.x = bx;
	blockPos.y = by;

	switch (search->action) {
	case NERPS_TUTORIAL_GETBLOCKISGROUND:
		search->result += (blockValue(level, bx, by).flags1 & BLOCK1_FLOOR);
		return true;

	case NERPS_TUTORIAL_SETBLOCKISGROUND:
		Level_DestroyWall(noinline(Lego_GetLevel)(), bx, by, false);
		return true;

	case NERPS_TUTORIAL_GETBLOCKISPATH:
		search->result += Level_Block_IsPath(&blockPos);
		return true;

	case NERPS_TUTORIAL_SETBLOCKISPATH:
		{
			Lego_Block* block = &blockValue(level, bx, by);
			block->flags1 &= ~BLOCK1_RUBBLE_FULL;
		}
		Level_Block_ClearRubbleLayer(&blockPos);
		Level_Block_SetPath(&blockPos);
		return true;

	case NERPS_TUTORIAL_SETCAMERAGOTOTUTORIAL:
		Lego_Goto(nullptr, &blockPos, true);
		return true;

	case NERPS_TUTORIAL_GETCAMERAATTUTORIAL:
		{
			Vector3F camWorldPos;
			Point2I camBlockPos;
			Gods98::Container_GetPosition(legoGlobs.cameraMain->cont3, nullptr, &camWorldPos);
			Map3D_WorldToBlockPos_NoZ(level->map, camWorldPos.x, camWorldPos.y, &camBlockPos.x, &camBlockPos.y);
			if (blockPos.x == camBlockPos.x && blockPos.y == camBlockPos.y) {
				search->result = true;
				return true;
			}
		}
		break;

	case NERPS_TUTORIAL_SETROCKMONSTERATTUTORIAL:
		{
			LegoObject_ID objID = noinline(Lego_GetEmergeCreatureID)();
			LegoObject* monsterObj = LegoObject_TryGenerateRMonster(&legoGlobs.rockMonsterData[objID], LegoObject_RockMonster, objID, blockPos.x, blockPos.y);
			if (monsterObj != nullptr) {

				monsterObj->stats->PainThreshold = 60.0f;
				return true;
			}
		}
		break;

	case NERPS_TUTORIAL_SETCONGREGATIONATTUTORIAL_START:
		AITask_DoGoto_Congregate(&blockPos);
		return true;

	case NERPS_TUTORIAL_SETCONGREGATIONATTUTORIAL_STOP:
		AITask_StopGoto_Congregate(&blockPos);
		return true;

	case NERPS_TUTORIAL_GETUNITATBLOCK:
		{
			SearchNERPsTutorialAction search2;
			memset(&search2, 0, sizeof(search2));
			search2.blockPos.x = bx;
			search2.blockPos.y = by;
			LegoObject_RunThroughListsSkipUpgradeParts(NERPs_LiveObject_Callback_CountAtTutorialBlock, &search2);
			search->result += search2.result;
			return true;
		}

	case NERPS_TUTORIAL_SETTUTORIALPOINTER_UNK:
		{
			SearchNERPsTutorialAction search2;
			memset(&search2, 0, sizeof(search2));
			search2.blockPos.x = bx;
			search2.blockPos.y = by;
			search2.markMode = true;
			LegoObject_RunThroughListsSkipUpgradeParts(NERPs_LiveObject_Callback_MarkIfAtTutorialBlock, &search2);
			return true;
		}

	case NERPS_TUTORIAL_MAKESOMEONEPICKUP:
		{
			SearchNERPsTutorialAction search2;
			memset(&search2, 0, sizeof(search2));
			search2.blockPos.x = bx;
			search2.blockPos.y = by;
			search2.matchType = true;
			search2.objectType = LegoObject_MiniFigure;
			LegoObject_RunThroughListsSkipUpgradeParts(NERPs_LiveObject_Callback_CountAtTutorialBlock, &search2);
			if (search2.result) {
				LegoObject* foundObj = search2.foundObject;

				search2.objectType = LegoObject_PowerCrystal;
				LegoObject_RunThroughListsSkipUpgradeParts(NERPs_LiveObject_Callback_CountAtTutorialBlock, &search2);
				if (search2.result) {
					LegoObject_TryCollectObject(foundObj, search2.foundObject);
					return true;
				}
			}
		}
		break;

	case NERPS_TUTORIAL_GETMONSTERATTUTORIAL:
		{
			SearchNERPsTutorialAction search2;
			memset(&search2, 0, sizeof(search2));
			search2.blockPos.x = bx;
			search2.blockPos.y = by;
			LegoObject_RunThroughListsSkipUpgradeParts(NERPs_LiveObject_Callback_CountAtTutorialBlock, &search2);
			search->result += search2.result;
		}
		break;
	}
	return true;
}

// DATA: SearchNERPsTutorialAction*
// <LegoRR.exe @00457060>
bool32 __cdecl LegoRR::NERPs_LiveObject_Callback_CountAtTutorialBlock(LegoObject* liveObj, void* pSearch)
{
	if (liveObj != nullptr) {
		sint32 pos[2];
		LegoObject_GetBlockPos(liveObj, &pos[0], &pos[1]);
		SearchNERPsTutorialAction* search = static_cast<SearchNERPsTutorialAction*>(pSearch);
		if (pos[0] == search->blockPos.x && pos[1] == search->blockPos.y) {
			if (search->matchType != 0 && liveObj->type == search->objectType) {
				search->foundObject = liveObj;
				search->result = true;
				return true;
			}
			search->result++;
		}
	}
	return false;
}

// DATA: SearchNERPsTutorialAction*
// <LegoRR.exe @004570d0>
bool32 __cdecl LegoRR::NERPs_LiveObject_Callback_MarkIfAtTutorialBlock(LegoObject* liveObj, void* pSearch)
{
	sint32 blockPos[2];
	
	if (liveObj != nullptr) {
		LegoObject_GetBlockPos(liveObj, &blockPos[0], &blockPos[1]);
		SearchNERPsTutorialAction* search = static_cast<SearchNERPsTutorialAction*>(pSearch);
		if (blockPos[0] == search->blockPos.x && blockPos[1] == search->blockPos.y) {
			liveObj->bool_3f8 = TRUE;
			return false;
		}
		liveObj->bool_3f8 = FALSE;
	}
	return false;
}

// <LegoRR.exe @00457170>
//void __cdecl LegoRR::NERPsRuntime_SetTutorialPointer(sint32 blockPointerIdx, sint32 unkMode0_1);

#pragma endregion

void __cdecl LegoRR::NERPsRuntime_SetTutorialPointer(sint32 blockPointerIdx, sint32 unkMode0_1)
{
	Lego_Level* level;
	BlockPointer* blockPointer;
	sint32 bx;
	sint32 by;
	SearchNERPsTutorialAction search;
	
	level = noinline(Lego_GetLevel)();
	blockPointer = NERPs_GetBlockPointer(level, blockPointerIdx);
	while (blockPointer != nullptr) {
		if (unkMode0_1 == 1) {
			level->blocks[level->width * blockPointer->blockPos.y + blockPointer->blockPos.x].blockpointer = (uint8)blockPointerIdx;
			search.blockPointerIdx = blockPointerIdx;
			search.result = 0;
			search.action = NERPS_TUTORIAL_SETTUTORIALPOINTER_UNK;
			NERPsRuntime_EnumerateBlockPointers(blockPointerIdx, c_NERPsRuntime_TutorialActionCallback, &search);
		}
		if (unkMode0_1 == 0) {
			level->blocks[level->width * blockPointer->blockPos.y + blockPointer->blockPos.x].blockpointer = 0;
		}
		blockPointer = blockPointer->next;
	}
	
	if (nerpsfileGlobs.RecordObjectPointer != 0 &&
		Lego_GetRecordObject(nerpsfileGlobs.RecordObjectPointer - 1, (LegoObject**)&unkMode0_1))
	{
		LegoObject_GetBlockPos((LegoObject*)unkMode0_1, &bx, &by);
		search.blockPos.x = bx;
		search.blockPos.y = by;
		NERPs_LiveObject_Callback_MarkIfAtTutorialBlock((LegoObject*)unkMode0_1, &search);
	}
}

// Unused by every function on the disc (no name in the exe): the original's unused globals here.
namespace LegoRR
{
// <LegoRR.exe @004ff9c0>
__declspec(selectany) char unused_004ff9c0[512] = { 0 };
// <LegoRR.exe @00555df4>
__declspec(selectany) char unused_00555df4[12] = { 0 };
}
