// NERPsFunctions.cpp : 
//

#include "../Gods98/DirectDraw.h"
// Counter compensation for this file's include spellings (VC5_SYMPAD, see common.h).
VC5_SYMPAD_Y(9, 0);
#include "../Gods98/Input.h"
#include "../Gods98/Keys.h"

#include "Rewards.h"
#include "Advisor.h"
#include "Interface.h"
#include "Panels.h"
#include "Text.h"
#include "AITask.h"
#include "Teleporter.h"
#include "Lego.h"
#include "../Gods98/Maths.h"

#include "Message.h"
#include "Objective.h"
#include "NERPs_Functions.h"

using Gods98::Keys;

/**********************************************************************************
 ******** Macros
 **********************************************************************************/

#pragma region Macros

#define return_DUMMY()				return 0

#define return_NOT_IMPLEMENTED()	return 0

#define return_VOID(r)				return r

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @004538a0>

sint32 __cdecl LegoRR::NERPFunc__SetGameSpeed(sint32* stack)
{
	Lego_Level *level;
	
	if (*stack == 0 && (level = noinline(Lego_GetLevel)(), level->status != LEVELSTATUS_INCOMPLETE)) {
		return 0;
	}
	noinline(Lego_LockGameSpeed)(stack[1]);
	Lego_SetGameSpeed((float)(uint32)*stack * *(float*)0x49e530);
	noinline(Lego_LockGameSpeed)(stack[1]);
	return 0;
}

// <LegoRR.exe @004539f0>
sint32 __cdecl LegoRR::NERPFunc__GetMessagesAreUpToDate(sint32* stack)
{
	return (nerpsfileGlobs.linesRead >= nerpsfileGlobs.lineCount);
}

// <LegoRR.exe @00453a10>
sint32 __cdecl LegoRR::NERPFunc__SupressArrow(sint32* stack)
{
	nerpsruntimeGlobs.supressArrow = stack[0];
	if (nerpsfileGlobs.historyBackOffset == 0) {
		Lego_SetMessageNextAndCameraMoving(!nerpsruntimeGlobs.supressArrow, true);
	}
	else {
		Lego_SetMessageNextAndCameraMoving(true, true);
	}
	return_VOID(0);
}

// <LegoRR.exe @00453a50>
sint32 __cdecl LegoRR::NERPFunc__AdvanceMessage(sint32* stack)
{
	if (nerpsfileGlobs.historyBackOffset > 1) {
		nerpsfileGlobs.historyBackOffset = 1;
	}
	NERPsRuntime_AdvanceMessage();
	return_VOID(0);
}

// <LegoRR.exe @00453a70>
sint32 __cdecl LegoRR::NERPFunc__AllowCameraMovement(sint32* stack)
{
	/// JANK: Change argument behaviour to behave the same for all non-zero values.
	///       STACK[0] IS ASSUMED TO BE A BOOL IN THE RANGE 0-1.
	
	nerpsruntimeGlobs.allowCameraMovement = stack[0] << 12; // (0x1000) This is used to negative TUTORIAL_FLAG_NOCAMERA.
	return_VOID(0);
}

// <LegoRR.exe @00453a90>

sint32 __cdecl LegoRR::NERPFunc__ClickOnlyObjects(sint32* stack)
{
	/// JANK: Treat allowCameraMovement as a bool instead of a flag to subtract.
	sint32 tflags = 0x1ff3 - nerpsruntimeGlobs.allowCameraMovement;

	NERPFunc__SetTutorialFlags(&tflags);
	return_VOID(0);
}

// <LegoRR.exe @00453ac0>

sint32 __cdecl LegoRR::NERPFunc__ClickOnlyMap(sint32* stack)
{
	/// JANK: Treat allowCameraMovement as a bool instead of a flag to subtract.
	sint32 tflags = 0x1ffb - nerpsruntimeGlobs.allowCameraMovement;

	NERPFunc__SetTutorialFlags(&tflags);
	return_VOID(0);
}

// <LegoRR.exe @00453af0>

sint32 __cdecl LegoRR::NERPFunc__ClickOnlyIcon(sint32* stack)
{
	/// JANK: Treat allowCameraMovement as a bool instead of a flag to subtract.
	sint32 tflags = 0x1ffe - nerpsruntimeGlobs.allowCameraMovement;

	NERPFunc__SetTutorialFlags(&tflags);
	return_VOID(0);
}

// <LegoRR.exe @00453b20>

sint32 __cdecl LegoRR::NERPFunc__ClickOnlyCalltoarms(sint32* stack)
{
	/// JANK: Treat allowCameraMovement as a bool instead of a flag to subtract.
	sint32 tflags = 0x1f7f - nerpsruntimeGlobs.allowCameraMovement;

	NERPFunc__SetTutorialFlags(&tflags);
	return_VOID(0);
}

// <LegoRR.exe @00453b50>

sint32 __cdecl LegoRR::NERPFunc__DisallowAll(sint32* stack)
{
	/// JANK: Treat allowCameraMovement as a bool instead of a flag to subtract.
	sint32 tflags = 0x1fff - nerpsruntimeGlobs.allowCameraMovement;

	NERPFunc__SetTutorialFlags(&tflags);
	return_VOID(0);
}

// <LegoRR.exe @00453b80>
sint32 __cdecl LegoRR::NERPFunc__FlashCallToArmsIcon(sint32* stack)
{
	if (stack[0]) {
		Panel_SetCurrentAdvisorFromButton(Panel_TopPanel, PanelButton_TopPanel_CallToArms, true);
	}
	else {
		Advisor_End();
	}
	return_VOID(0);
}

// <LegoRR.exe @00453ca0>
sint32 __cdecl LegoRR::NERPFunc__GetTimer0(sint32* stack)
{
	return static_cast<sint32>(nerpsruntimeGlobs.timers[0]);
}

// <LegoRR.exe @00453cb0>
sint32 __cdecl LegoRR::NERPFunc__GetTimer1(sint32* stack)
{
	return static_cast<sint32>(nerpsruntimeGlobs.timers[1]);
}

// <LegoRR.exe @00453cc0>
sint32 __cdecl LegoRR::NERPFunc__GetTimer2(sint32* stack)
{
	return static_cast<sint32>(nerpsruntimeGlobs.timers[2]);
}

// <LegoRR.exe @00453cd0>
sint32 __cdecl LegoRR::NERPFunc__GetTimer3(sint32* stack)
{
	return static_cast<sint32>(nerpsruntimeGlobs.timers[3]);
}

// <LegoRR.exe @00453ce0>
sint32 __cdecl LegoRR::NERPFunc__SetTimer0(sint32* stack)
{
	nerpsruntimeGlobs.timers[0] = static_cast<real32>(static_cast<uint32>(stack[0]));
	return_VOID(1);
}

// <LegoRR.exe @00453d10>
sint32 __cdecl LegoRR::NERPFunc__SetTimer1(sint32* stack)
{
	nerpsruntimeGlobs.timers[1] = static_cast<real32>(static_cast<uint32>(stack[0]));
	return_VOID(1);
}

// <LegoRR.exe @00453d40>
sint32 __cdecl LegoRR::NERPFunc__SetTimer2(sint32* stack)
{
	nerpsruntimeGlobs.timers[2] = static_cast<real32>(static_cast<uint32>(stack[0]));
	return_VOID(1);
}

// <LegoRR.exe @00453d70>
sint32 __cdecl LegoRR::NERPFunc__SetTimer3(sint32* stack)
{
	nerpsruntimeGlobs.timers[3] = static_cast<real32>(static_cast<uint32>(stack[0]));
	return_VOID(1);
}

// <LegoRR.exe @00453fe0>
sint32 __cdecl LegoRR::NERPFunc__CameraLockOnMonster(sint32* stack)
{
	if (stack[0]) {
		LegoObject_RunThroughListsSkipUpgradeParts(NERPs_LiveObject_Callback_FindGatheringRockMonster, &nerpsfileGlobs.camLockOnObject);
		nerpsfileGlobs.camIsLockedOn = true;
	}
	else {
		nerpsfileGlobs.camLockOnObject = nullptr;
		nerpsfileGlobs.camIsLockedOn = false;
	}
	return_VOID(0);
}

// <LegoRR.exe @00454050>
sint32 __cdecl LegoRR::NERPFunc__CameraLockOnObject(sint32* stack)
{
	if (stack[0]) { // 0 is 'no record object', so do nothing.
		nerpsfileGlobs.camLockOnRecord = (stack[0] - 1); // To 0-indexed.
		nerpsfileGlobs.camIsLockedOn = true;
	}
	return_VOID(0);
}

// <LegoRR.exe @00454070>
sint32 __cdecl LegoRR::NERPFunc__CameraUnlock(sint32* stack)
{
	nerpsfileGlobs.camIsLockedOn = false;
	nerpsfileGlobs.camLockOnRecord = static_cast<uint32>(-1);
	nerpsfileGlobs.camLockOnObject = nullptr;
	return_VOID(0);
}

// <LegoRR.exe @00454090>
sint32 __cdecl LegoRR::NERPFunc__CameraZoomIn(sint32* stack)
{
	// Flush remaining zoom amount.
	if (nerpsfileGlobs.camZoomMoved != 0.0f) {
		/// NOTE: No special handling needed for negative zoom amounts.
		const real32 zoomLeft = nerpsfileGlobs.camZoomTotal - nerpsfileGlobs.camZoomMoved;

		Camera_AddZoom(legoGlobs.cameraMain, zoomLeft);
		nerpsfileGlobs.camZoomMoved = 0.0f;
	}

	// Negative zoom total.
	nerpsfileGlobs.camZoomTotal = -static_cast<real32>(static_cast<uint32>(stack[0]));
	if (nerpsfileGlobs.camZoomTotal != 0.0f) {
		nerpsfileGlobs.camIsZooming = true;
	}
	return_VOID(0);
}

// <LegoRR.exe @00454110>
sint32 __cdecl LegoRR::NERPFunc__CameraZoomOut(sint32* stack)
{
	// Flush remaining zoom amount.
	if (nerpsfileGlobs.camZoomMoved != 0.0f) {
		/// NOTE: No special handling needed for negative zoom amounts.
		const real32 zoomLeft = nerpsfileGlobs.camZoomTotal - nerpsfileGlobs.camZoomMoved;

		Camera_AddZoom(legoGlobs.cameraMain, zoomLeft);

	}

	// Positive zoom total.
	nerpsfileGlobs.camZoomTotal = static_cast<real32>(static_cast<uint32>(stack[0]));
	if (nerpsfileGlobs.camZoomTotal != 0.0f) {
		nerpsfileGlobs.camIsZooming = true;
	}
	return_VOID(0);
}

// <LegoRR.exe @00454180>
sint32 __cdecl LegoRR::NERPFunc__CameraRotate(sint32* stack)
{
	// Flush remaining rotation amount.
	if (nerpsfileGlobs.camRotMoved != 0.0f) {
		/// NOTE: No special handling needed for negative rotation amounts.
		const real32 rotateLeft = nerpsfileGlobs.camRotTotal - nerpsfileGlobs.camRotMoved;

		Camera_AddRotation(legoGlobs.cameraMain, rotateLeft * (M_PI / 180.0f)); // Degrees to radians.
		nerpsfileGlobs.camRotMoved = 0.0;
	}

	nerpsfileGlobs.camRotTotal = static_cast<real32>(static_cast<uint32>(stack[0]));
	if (nerpsfileGlobs.camRotTotal > 180.0f) {
		nerpsfileGlobs.camRotTotal -= 360.0f; // Rotate counter-clockwise.
	}
	if (nerpsfileGlobs.camRotTotal != 0.0f) {
		nerpsfileGlobs.camIsRotating = true;
	}
	return_VOID(0);
}

// <LegoRR.exe @00454220>
sint32 __cdecl LegoRR::NERPFunc__GetSelectedRecordObject(sint32* stack)
{
	for (uint32 i = 0; i < OBJECT_MAXRECORDOBJECTS; i++) {
		LegoObject* recordObj = nullptr;
		if (Lego_GetRecordObject(i, &recordObj)) {

			if (Message_IsUnitSelected(recordObj, nullptr)) {
				return (i + 1); // (1-indexed) record object pointer.
			}
		}
	}
	return 0;
}

// <LegoRR.exe @00454270>
sint32 __cdecl LegoRR::NERPFunc__SetCrystalPriority(sint32* stack)
{
	AITask_Game_SetPriorityOff(AI_Priority_Crystal, !stack[0]);
	return_VOID(0);
}

// <LegoRR.exe @00454290>
sint32 __cdecl LegoRR::NERPFunc__SetMonsterAttackPowerstation(sint32* stack)
{
	if (stack[0] == TRUE) {
		SearchNERPsSetMonsterAttack search;
		search.sflags2Exclude = STATS2_GENERATEPOWER;
		search.sflags2Include = STATS2_FLAGS_ALL;
		search.stopAttacking = true;
		LegoObject_RunThroughListsSkipUpgradeParts(NERPs_LegoObject_Callback_SetMonsterAttack, &search);
	}
	else {
		SearchNERPsSetMonsterAttack search;
		search.sflags2Exclude = STATS2_NONE;
		search.sflags2Include = STATS2_FLAGS_ALL;
		search.stopAttacking = false;
		LegoObject_RunThroughListsSkipUpgradeParts(NERPs_LegoObject_Callback_SetMonsterAttack, &search);
	}
	return_VOID(0);
}

// <LegoRR.exe @004543a0>
sint32 __cdecl LegoRR::NERPFunc__SetMonsterAttackNowt(sint32* stack)
{
	if (stack[0] == TRUE) {
		SearchNERPsSetMonsterAttack search;
		search.sflags2Exclude = STATS2_NONE;
		search.sflags2Include = STATS2_FLAGS_ALL;
		search.stopAttacking = true;
		LegoObject_RunThroughListsSkipUpgradeParts(NERPs_LegoObject_Callback_SetMonsterAttack, &search);
	}
	else {
		SearchNERPsSetMonsterAttack search;
		search.sflags2Exclude = STATS2_NONE;
		search.sflags2Include = STATS2_FLAGS_ALL;
		search.stopAttacking = false;
		LegoObject_RunThroughListsSkipUpgradeParts(NERPs_LegoObject_Callback_SetMonsterAttack, &search);
	}
	return_VOID(0);
}

// <LegoRR.exe @00454530>
sint32 __cdecl LegoRR::NERPFunc__GetRecordObjectAtTutorial(sint32* stack)
{
	for (uint32 i = 0; i < OBJECT_MAXRECORDOBJECTS; i++) {
		LegoObject* recordObj = nullptr;
		if (Lego_GetRecordObject(i, &recordObj)) {
			SearchNERPsCountRecordObjects search;
			search.recordObj = recordObj;
			search.count = 0;
			NERPsRuntime_EnumerateBlockPointers(stack[0], NERPs_LiveObject_Callback_CountRecordObjectsAtBlock, &search);
			if (search.count != 0) {
				return (i + 1);
			}
		}
	}
	return 0;
}

// <LegoRR.exe @004545a0>
sint32 __cdecl LegoRR::NERPFunc__GetRecordObjectAmountAtTutorial(sint32* stack)
{
	SearchNERPsCountRecordObjects search;
	search.count = 0;

	for (uint32 i = 0; i < OBJECT_MAXRECORDOBJECTS; i++) {
		LegoObject* recordObj = nullptr;
		if (Lego_GetRecordObject(i, &recordObj)) {

			search.recordObj = recordObj;
			NERPsRuntime_EnumerateBlockPointers(stack[0], NERPs_LiveObject_Callback_CountRecordObjectsAtBlock, &search);
		}
	}
	return search.count;
}

// <LegoRR.exe @00454700>

sint32 __cdecl LegoRR::NERPFunc__SetRecordObjectPointer(sint32* stack)
{
	sint32 value = stack[0];
	nerpsfileGlobs.RecordObjectPointer = value;
	return value;
}

// <LegoRR.exe @00454720>
sint32 __cdecl LegoRR::NERPFunc__GetOxygenLevel(sint32* stack)
{

	real32 oxygen = legoGlobs.currLevel->oxygenLevel;
	if (oxygen < 1.0f) oxygen = 0.0f;
	if (oxygen == 0.0f) {
		if (!Teleporter_ServiceAll(OBJECT_TYPE_FLAGS_TELEPORTED)) {
			oxygen = 1.0f;
		}
	}
	if (oxygen < 1.0f) oxygen = 1.0f;
	return static_cast<sint32>(oxygen);

}

// <LegoRR.exe @004547a0>

sint32 __cdecl LegoRR::NERPFunc__GenerateSlug(sint32* stack)
{
	LegoObject_Type objType;
	LegoObject_ID objID;
	ObjectModel* objModel;
	Lego_GetObjectByName(OBJECT_NAME_SLUG, &objType, &objID, &objModel);
	LegoObject_TryGenerateSlug(nullptr, objID);
	return_VOID(0);
}

// <LegoRR.exe @004547e0>
sint32 __cdecl LegoRR::NERPFunc__SetAttackDefer(sint32* stack)
{
	Lego_SetAttackDefer(stack[0]);
	return_VOID(0);
}

// <LegoRR.exe @00454800>
sint32 __cdecl LegoRR::NERPFunc__SetCallToArms(sint32* stack)
{
	Lego_SetCallToArmsOn(stack[0]);
	return_VOID(0);
}

// <LegoRR.exe @00454820>
sint32 __cdecl LegoRR::NERPFunc__GetCallToArmsButtonClicked(sint32* stack)
{
	return (legoGlobs.flags2 & GAME2_CALLTOARMS);
}

// <LegoRR.exe @00454830>
sint32 __cdecl LegoRR::NERPFunc__SetRockMonster(sint32* stack)
{

	LegoObject_ID objID = noinline(Lego_GetEmergeCreatureID)();

		uint32 bx = static_cast<uint32>(stack[0] - 1);
		uint32 by = static_cast<uint32>(stack[1] - 1);
		LegoObject_TryGenerateRMonster(&legoGlobs.rockMonsterData[objID], LegoObject_RockMonster, objID, bx, by);

	return_VOID(1);
}

// <LegoRR.exe @00454870>
sint32 __cdecl LegoRR::NERPFunc__GetRockMonstersDestroyed(sint32* stack)
{
	return rewardGlobs.current.items[Reward_RockMonsters].numDestroyed;
}

// <LegoRR.exe @004548a0>
sint32 __cdecl LegoRR::NERPFunc__GetHiddenObjectsFound(sint32* stack)
{
	return nerpsruntimeGlobs.hiddenObjectsFound;
}

// <LegoRR.exe @004548b0>
sint32 __cdecl LegoRR::NERPFunc__SetHiddenObjectsFound(sint32* stack)
{
	nerpsruntimeGlobs.hiddenObjectsFound = stack[0];
	return_VOID(stack[0]);
}

// <LegoRR.exe @004548c0>
sint32 __cdecl LegoRR::NERPFunc__SetUpgradeBuildingIconClicked(sint32* stack)
{
	auto r = Interface_SetIconClicked(Interface_MenuItem_UpgradeBuilding, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @004548e0>
sint32 __cdecl LegoRR::NERPFunc__GetUpgradeBuildingIconClicked(sint32* stack)
{

	Interface_MenuItemType menuIcon = Interface_MenuItem_UpgradeBuilding;
	return NERPs_GetIconClicked(&menuIcon);

}

// <LegoRR.exe @00454900>
sint32 __cdecl LegoRR::NERPFunc__FlashUpgradeBuildingIcon(sint32* stack)
{
	auto r = NERPsRuntime_FlashIcon(Interface_MenuItem_UpgradeBuilding, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00454920>
sint32 __cdecl LegoRR::NERPFunc__SetGoBackIconClicked(sint32* stack)
{
	auto r = Interface_SetIconClicked(Interface_MenuItem_Back, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00454940>
sint32 __cdecl LegoRR::NERPFunc__GetGoBackIconClicked(sint32* stack)
{

	Interface_MenuItemType menuIcon = Interface_MenuItem_Back;
	return NERPs_GetIconClicked(&menuIcon);

}

// <LegoRR.exe @00454960>
sint32 __cdecl LegoRR::NERPFunc__FlashGoBackIcon(sint32* stack)
{
	auto r = NERPsRuntime_FlashIcon(Interface_MenuItem_Back, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00454980>
sint32 __cdecl LegoRR::NERPFunc__GetRockMonsterRunningAway(sint32* stack)
{
	SearchNERPsSetObjectHealthPain search;
	search.type = SearchNERPsSetObjectHealthPain::Type::GetRunningAway;
	search.runningAwayCount = 0;
	LegoObject_RunThroughListsSkipUpgradeParts(NERPs_LiveObject_Callback_SetRockMonsterHealthType, &search);
	return search.runningAwayCount;
}

// <LegoRR.exe @00454a60>
sint32 __cdecl LegoRR::NERPFunc__SetRockMonsterPainThreshold(sint32* stack)
{
	SearchNERPsSetObjectHealthPain search;
	search.type = SearchNERPsSetObjectHealthPain::Type::SetPainThreshold;
	search.painHealthValue = static_cast<real32>(static_cast<uint32>(stack[0]));
	LegoObject_RunThroughListsSkipUpgradeParts(NERPs_LiveObject_Callback_SetRockMonsterHealthType, &search);
	return_VOID(0);
}

// <LegoRR.exe @00454aa0>
sint32 __cdecl LegoRR::NERPFunc__SetRockMonsterHealth(sint32* stack)
{
	SearchNERPsSetObjectHealthPain search;
	search.type = SearchNERPsSetObjectHealthPain::Type::SetHealth;
	search.painHealthValue = static_cast<real32>(static_cast<uint32>(stack[0]));
	LegoObject_RunThroughListsSkipUpgradeParts(NERPs_LiveObject_Callback_SetRockMonsterHealthType, &search);
	return_VOID(0);
}

// <LegoRR.exe @00454ae0>
sint32 __cdecl LegoRR::NERPFunc__SetPauseGame(sint32* stack)
{
	Lego_SetPaused(false, stack[0]);
	return_VOID(1);
}

// <LegoRR.exe @00454b00>
sint32 __cdecl LegoRR::NERPFunc__GetAnyKeyPressed(sint32* stack)
{
	return Gods98::Input_AnyKeyPressed();
}

// <LegoRR.exe @00454b10>
sint32 __cdecl LegoRR::NERPFunc__SetIconPos(sint32* stack)
{
	nerpsIconPos.x = static_cast<real32>(static_cast<uint32>(stack[0]));
	nerpsIconPos.y = static_cast<real32>(static_cast<uint32>(stack[1]));
	return_VOID(0);
}

// <LegoRR.exe @00454b50>
sint32 __cdecl LegoRR::NERPFunc__SetIconSpace(sint32* stack)
{
	// (global)
	nerpsIconSpace = stack[0];
	return_VOID(0);
}

// <LegoRR.exe @00454b60>
sint32 __cdecl LegoRR::NERPFunc__SetIconWidth(sint32* stack)
{
	// (global)
	nerpsIconWidth = stack[0];
	return_VOID(0);
}

// <LegoRR.exe @00454b70>
sint32 __cdecl LegoRR::NERPFunc__SetLevelCompleted(sint32* stack)
{
	Objective_SetStatus(LEVELSTATUS_COMPLETE);
	return_VOID(1);
}

// <LegoRR.exe @00454b80>
sint32 __cdecl LegoRR::NERPFunc__SetLevelFail(sint32* stack)
{
	if ((legoGlobs.flags1 & GAME1_LEVELENDING) == GAME1_NONE) {
		Objective_SetStatus(LEVELSTATUS_FAILED);
	}
	return_VOID(1);
}

// <LegoRR.exe @00454ba0>
sint32 __cdecl LegoRR::NERPFunc__SetGameFail(sint32* stack)
{
	Objective_SetStatus(LEVELSTATUS_FAILED);
	return_VOID(1);
}

// <LegoRR.exe @00454bb0>
sint32 __cdecl LegoRR::NERPFunc__SetTutorialPointer(sint32* stack)
{
	NERPsRuntime_SetTutorialPointer(stack[0], stack[1]);
	return_VOID(1);
}

// [NERPsRuntime...]

// <LegoRR.exe @00454c80>

sint32 __cdecl LegoRR::NERPFunc__SetTutorialBlockClicks(sint32* stack)
{
	NERPsRuntime_EnumerateBlockPointers(stack[0], NERPsRuntime_Enumerate_SetTutorialBlockClicks, stack + 1);
	return 1;
}

// [NERPsRuntime...]

// <LegoRR.exe @00454d10>

sint32 __cdecl LegoRR::NERPFunc__SetTutorialCrystals(sint32* stack)
{
	NERPsRuntime_EnumerateBlockPointers(stack[0], NERPsRuntime_Enumerate_SetTutorialCrystals, stack + 1);
	return 1;
}

// [NERPsRuntime...]

// <LegoRR.exe @00454d90>

sint32 __cdecl LegoRR::NERPFunc__SetOreAtIconPositions(sint32* stack)
{
	NERPsRuntime_EnumerateBlockPointers(stack[0], NERPs_SetOreAtBlock, stack + 1);
	return 1;
}

// [NERPsRuntime...]

// <LegoRR.exe @00454e10>
sint32 __cdecl LegoRR::NERPFunc__GetMiniFigureSelected(sint32* stack)
{
	return NERPsRuntime_CountSelectedUnits_ByObjectName(OBJECT_NAME_PILOT);
}

// <LegoRR.exe @00454e20>

sint32 __cdecl LegoRR::NERPFunc__GetSmallTruckSelected(sint32* stack)
{
	const LegoObject* unit = Interface_GetPrimarySelectedUnit();

	LegoObject_Type objType;
	LegoObject_ID objID;
	if (unit == nullptr) return false;
	Lego_GetObjectByName(OBJECT_NAME_SMALLTRUCK, &objType, &objID, nullptr);
	if (unit->id != objID) return false;
	return (unit->type == objType);

}

// <LegoRR.exe @00454e80>

sint32 __cdecl LegoRR::NERPFunc__GetSmallDiggerSelected(sint32* stack)
{
	const LegoObject* unit = Interface_GetPrimarySelectedUnit();

	LegoObject_Type objType;
	LegoObject_ID objID;
	if (unit == nullptr) return false;
	Lego_GetObjectByName(OBJECT_NAME_SMALLDIGGER, &objType, &objID, nullptr);
	if (unit->id != objID) return false;
	return (unit->type == objType);

}

// <LegoRR.exe @00454ee0>

sint32 __cdecl LegoRR::NERPFunc__GetRapidRiderSelected(sint32* stack)
{
	const LegoObject* unit = Interface_GetPrimarySelectedUnit();

	LegoObject_Type objType;
	LegoObject_ID objID;
	if (unit == nullptr) return false;
	Lego_GetObjectByName(OBJECT_NAME_RAPIDRIDER, &objType, &objID, nullptr);
	if (unit->id != objID) return false;
	return (unit->type == objType);

}

// <LegoRR.exe @00454f40>

sint32 __cdecl LegoRR::NERPFunc__GetSmallHelicopterSelected(sint32* stack)
{
	const LegoObject* unit = Interface_GetPrimarySelectedUnit();

	LegoObject_Type objType;
	LegoObject_ID objID;
	if (unit == nullptr) return false;
	Lego_GetObjectByName(OBJECT_NAME_TUNNELSCOUT, &objType, &objID, nullptr);
	if (unit->id != objID) return false;
	return (unit->type == objType);

}

// <LegoRR.exe @00454fa0>

sint32 __cdecl LegoRR::NERPFunc__GetGraniteGrinderSelected(sint32* stack)
{
	const LegoObject* unit = Interface_GetPrimarySelectedUnit();

	LegoObject_Type objType;
	LegoObject_ID objID;
	if (unit == nullptr) return false;
	Lego_GetObjectByName(OBJECT_NAME_GRANITEGRINDER, &objType, &objID, nullptr);
	if (unit->id != objID) return false;
	return (unit->type == objType);

}

// <LegoRR.exe @00455000>

sint32 __cdecl LegoRR::NERPFunc__GetChromeCrusherSelected(sint32* stack)
{
	const LegoObject* unit = Interface_GetPrimarySelectedUnit();

	LegoObject_Type objType;
	LegoObject_ID objID;
	if (unit == nullptr) return false;
	Lego_GetObjectByName(OBJECT_NAME_CHROMECRUSHER, &objType, &objID, nullptr);
	if (unit->id != objID) return false;
	return (unit->type == objType);

}

// [NERPsRuntime...]

// <LegoRR.exe @004550d0>

sint32 __cdecl LegoRR::NERPFunc__AddPoweredCrystals(sint32* stack)
{

	for (uint32 i = 0; i < static_cast<uint32>(stack[0]); i++) {
		Level_IncCrystalsStored();
	}

	LegoObject_RequestPowerGridUpdate();
	return stack[0];
}

// <LegoRR.exe @00455100>

sint32 __cdecl LegoRR::NERPFunc__AddStoredOre(sint32* stack)
{

	for (uint32 i = 0; i < static_cast<uint32>(stack[0]); i++) {
		Level_IncOreStored(false);
	}

	return stack[0];
}

// [NERPsRuntime...]

// <LegoRR.exe @00455160>
sint32 __cdecl LegoRR::NERPFunc__GetTutorialCrystals(sint32* stack)
{
	sint32 crystals = 0;
	NERPsRuntime_EnumerateBlockPointers(stack[0], NERPsRuntime_Callback_GetTutorialCrystals, &crystals);
	return crystals;
}

// [NERPsRuntime...]

// <LegoRR.exe @004551c0>
sint32 __cdecl LegoRR::NERPFunc__GetTutorialBlockClicks(sint32* stack)
{
	sint32 clicks = 0;
	NERPsRuntime_EnumerateBlockPointers(stack[0], NERPsRuntime_Callback_GetTutorialBlockClicks, &clicks);
	return clicks;
}

// [NERPsRuntime...]

// <LegoRR.exe @004553c0>
sint32 __cdecl LegoRR::NERPFunc__GetMiniFigureinGraniteGrinder(sint32* stack)
{
	return NERPs_Game_DoCallbacks_ByObjectName("Walkerdigger");
}

// <LegoRR.exe @004553d0>
sint32 __cdecl LegoRR::NERPFunc__GetMiniFigureinChromeCrusher(sint32* stack)
{
	return NERPs_Game_DoCallbacks_ByObjectName(OBJECT_NAME_CHROMECRUSHER);
}

// <LegoRR.exe @004553e0>
sint32 __cdecl LegoRR::NERPFunc__GetMiniFigureinSmallDigger(sint32* stack)
{
	return NERPs_Game_DoCallbacks_ByObjectName(OBJECT_NAME_SMALLDIGGER);
}

// <LegoRR.exe @004553f0>
sint32 __cdecl LegoRR::NERPFunc__GetMiniFigureinRapidRider(sint32* stack)
{
	return NERPs_Game_DoCallbacks_ByObjectName(OBJECT_NAME_RAPIDRIDER);
}

// <LegoRR.exe @00455400>
sint32 __cdecl LegoRR::NERPFunc__GetMiniFigureinSmallTruck(sint32* stack)
{
	return NERPs_Game_DoCallbacks_ByObjectName(OBJECT_NAME_SMALLTRUCK);
}

// <LegoRR.exe @00455410>
sint32 __cdecl LegoRR::NERPFunc__GetMiniFigureinSmallHelicopter(sint32* stack)
{
	return NERPs_Game_DoCallbacks_ByObjectName(OBJECT_NAME_TUNNELSCOUT);
}

// <LegoRR.exe @00455420>
sint32 __cdecl LegoRR::NERPFunc__SetBarracksLevel(sint32* stack)
{
	NERPs_SetObjectsLevel(OBJECT_NAME_BARRACKS, stack[0]);
	return_VOID(0);
}

// <LegoRR.exe @00455440>
sint32 __cdecl LegoRR::NERPFunc__SetDocksLevel(sint32* stack)
{
	NERPs_SetObjectsLevel(OBJECT_NAME_DOCKS, stack[0]);
	return_VOID(0);
}

// <LegoRR.exe @00455460>
sint32 __cdecl LegoRR::NERPFunc__SetGeoDomeLevel(sint32* stack)
{
	NERPs_SetObjectsLevel(OBJECT_NAME_GEODOME, stack[0]);
	return_VOID(0);
}

// <LegoRR.exe @00455480>
sint32 __cdecl LegoRR::NERPFunc__SetPowerstationLevel(sint32* stack)
{
	NERPs_SetObjectsLevel(OBJECT_NAME_POWERSTATION, stack[0]);
	return_VOID(0);
}

// <LegoRR.exe @004554a0>
sint32 __cdecl LegoRR::NERPFunc__SetToolStoreLevel(sint32* stack)
{
	NERPs_SetObjectsLevel(OBJECT_NAME_TOOLSTORE, stack[0]);
	return_VOID(0);
}

// <LegoRR.exe @004554c0>
sint32 __cdecl LegoRR::NERPFunc__SetGunstationLevel(sint32* stack)
{
	NERPs_SetObjectsLevel(OBJECT_NAME_GUNSTATION, stack[0]);
	return_VOID(0);
}

// <LegoRR.exe @004554e0>
sint32 __cdecl LegoRR::NERPFunc__SetTeleportPadLevel(sint32* stack)
{
	NERPs_SetObjectsLevel(OBJECT_NAME_TELEPORTPAD, stack[0]);
	return_VOID(0);
}

// <LegoRR.exe @00455500>
sint32 __cdecl LegoRR::NERPFunc__SetSuperTeleportLevel(sint32* stack)
{
	NERPs_SetObjectsLevel(OBJECT_NAME_SUPERTELEPORT, stack[0]);
	return_VOID(0);
}

// <LegoRR.exe @00455520>
sint32 __cdecl LegoRR::NERPFunc__SetUpgradeStationLevel(sint32* stack)
{
	NERPs_SetObjectsLevel(OBJECT_NAME_UPGRADESTATION, stack[0]);
	return_VOID(0);
}

// <LegoRR.exe @00455540>
sint32 __cdecl LegoRR::NERPFunc__GetBarracksSelected(sint32* stack)
{
	return NERPsRuntime_CountSelectedUnits_ByObjectName(OBJECT_NAME_BARRACKS);
}

// <LegoRR.exe @00455550>
sint32 __cdecl LegoRR::NERPFunc__GetDocksSelected(sint32* stack)
{
	return NERPsRuntime_CountSelectedUnits_ByObjectName(OBJECT_NAME_DOCKS);
}

// <LegoRR.exe @00455560>
sint32 __cdecl LegoRR::NERPFunc__GetGeoDomeSelected(sint32* stack)
{
	return NERPsRuntime_CountSelectedUnits_ByObjectName("Geo-Dome");
}

// <LegoRR.exe @00455570>
sint32 __cdecl LegoRR::NERPFunc__GetPowerstationSelected(sint32* stack)
{
	return NERPsRuntime_CountSelectedUnits_ByObjectName(OBJECT_NAME_POWERSTATION);
}

// <LegoRR.exe @00455580>
sint32 __cdecl LegoRR::NERPFunc__GetToolStoreSelected(sint32* stack)
{
	return NERPsRuntime_CountSelectedUnits_ByObjectName(OBJECT_NAME_TOOLSTORE);
}

// <LegoRR.exe @00455590>
sint32 __cdecl LegoRR::NERPFunc__GetGunstationSelected(sint32* stack)
{
	return NERPsRuntime_CountSelectedUnits_ByObjectName(OBJECT_NAME_GUNSTATION);
}

// <LegoRR.exe @004555a0>
sint32 __cdecl LegoRR::NERPFunc__GetTeleportPadSelected(sint32* stack)
{
	return NERPsRuntime_CountSelectedUnits_ByObjectName(OBJECT_NAME_TELEPORTPAD);
}

// <LegoRR.exe @004555b0>
sint32 __cdecl LegoRR::NERPFunc__GetSuperTeleportSelected(sint32* stack)
{
	return NERPsRuntime_CountSelectedUnits_ByObjectName(OBJECT_NAME_SUPERTELEPORT);
}

// <LegoRR.exe @004555c0>
sint32 __cdecl LegoRR::NERPFunc__GetUpgradeStationSelected(sint32* stack)
{
	return NERPsRuntime_CountSelectedUnits_ByObjectName(OBJECT_NAME_UPGRADESTATION);
}

// <LegoRR.exe @004555d0>
sint32 __cdecl LegoRR::NERPFunc__GetPoweredBarracksBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_BARRACKS, NERPS_GETLEVELS_POWERED);
}

// <LegoRR.exe @004555e0>
sint32 __cdecl LegoRR::NERPFunc__GetPoweredDocksBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_DOCKS, NERPS_GETLEVELS_POWERED);
}

// <LegoRR.exe @004555f0>
sint32 __cdecl LegoRR::NERPFunc__GetPoweredGeodomeBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_GEODOME, NERPS_GETLEVELS_POWERED);
}

// <LegoRR.exe @00455600>
sint32 __cdecl LegoRR::NERPFunc__GetPoweredPowerstationsBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_POWERSTATION, NERPS_GETLEVELS_POWERED);
}

// <LegoRR.exe @00455610>
sint32 __cdecl LegoRR::NERPFunc__GetPoweredToolStoresBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_TOOLSTORE, NERPS_GETLEVELS_POWERED);
}

// <LegoRR.exe @00455620>
sint32 __cdecl LegoRR::NERPFunc__GetPoweredGunstationsBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt("GunStation", NERPS_GETLEVELS_POWERED);
}

// <LegoRR.exe @00455630>
sint32 __cdecl LegoRR::NERPFunc__GetPoweredTeleportsBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_TELEPORTPAD, NERPS_GETLEVELS_POWERED);
}

// <LegoRR.exe @00455640>
sint32 __cdecl LegoRR::NERPFunc__GetPoweredVehicleTeleportsBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_SUPERTELEPORT, NERPS_GETLEVELS_POWERED);
}

// <LegoRR.exe @00455650>
sint32 __cdecl LegoRR::NERPFunc__GetPoweredUpgradeStationsBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_UPGRADESTATION, NERPS_GETLEVELS_POWERED);
}

// <LegoRR.exe @00455660>
sint32 __cdecl LegoRR::NERPFunc__GetBarracksBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_BARRACKS, NERPS_GETLEVELS_ALL);
}

// <LegoRR.exe @00455670>
sint32 __cdecl LegoRR::NERPFunc__GetDocksBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_DOCKS, NERPS_GETLEVELS_ALL);
}

// <LegoRR.exe @00455680>
sint32 __cdecl LegoRR::NERPFunc__GetGeodomeBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_GEODOME, NERPS_GETLEVELS_ALL);
}

// <LegoRR.exe @00455690>
sint32 __cdecl LegoRR::NERPFunc__GetPowerstationsBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_POWERSTATION, NERPS_GETLEVELS_ALL);
}

// <LegoRR.exe @004556a0>
sint32 __cdecl LegoRR::NERPFunc__GetToolStoresBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_TOOLSTORE, NERPS_GETLEVELS_ALL);
}

// <LegoRR.exe @004556b0>
sint32 __cdecl LegoRR::NERPFunc__GetGunstationsBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt("GunStation", NERPS_GETLEVELS_ALL);
}

// <LegoRR.exe @004556c0>
sint32 __cdecl LegoRR::NERPFunc__GetTeleportsBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_TELEPORTPAD, NERPS_GETLEVELS_ALL);
}

// <LegoRR.exe @004556d0>
sint32 __cdecl LegoRR::NERPFunc__GetVehicleTeleportsBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_SUPERTELEPORT, NERPS_GETLEVELS_ALL);
}

// <LegoRR.exe @004556e0>
sint32 __cdecl LegoRR::NERPFunc__GetUpgradeStationsBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_UPGRADESTATION, NERPS_GETLEVELS_ALL);
}

// <LegoRR.exe @004556f0>
sint32 __cdecl LegoRR::NERPFunc__GetLevel1BarracksBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_BARRACKS, 1);
}

// <LegoRR.exe @00455700>
sint32 __cdecl LegoRR::NERPFunc__GetLevel1DocksBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_DOCKS, 1);
}

// <LegoRR.exe @00455710>
sint32 __cdecl LegoRR::NERPFunc__GetLevel1GeodomeBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_GEODOME, 1);
}

// <LegoRR.exe @00455720>
sint32 __cdecl LegoRR::NERPFunc__GetLevel1PowerstationsBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_POWERSTATION, 1);
}

// <LegoRR.exe @00455730>
sint32 __cdecl LegoRR::NERPFunc__GetLevel1ToolStoresBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_TOOLSTORE, 1);
}

// <LegoRR.exe @00455740>
sint32 __cdecl LegoRR::NERPFunc__GetLevel1GunstationsBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt("GunStation", 1);
}

// <LegoRR.exe @00455750>
sint32 __cdecl LegoRR::NERPFunc__GetLevel1TeleportsBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_TELEPORTPAD, 1);
}

// <LegoRR.exe @00455760>
sint32 __cdecl LegoRR::NERPFunc__GetLevel1VehicleTeleportsBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_SUPERTELEPORT, 1);
}

// <LegoRR.exe @00455770>
sint32 __cdecl LegoRR::NERPFunc__GetLevel1UpgradeStationsBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_UPGRADESTATION, 1);
}

// <LegoRR.exe @00455780>
sint32 __cdecl LegoRR::NERPFunc__GetLevel2BarracksBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_BARRACKS, 2);
}

// <LegoRR.exe @00455790>
sint32 __cdecl LegoRR::NERPFunc__GetLevel2DocksBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_DOCKS, 2);
}

// <LegoRR.exe @004557a0>
sint32 __cdecl LegoRR::NERPFunc__GetLevel2GeodomeBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_GEODOME, 2);
}

// <LegoRR.exe @004557b0>
sint32 __cdecl LegoRR::NERPFunc__GetLevel2PowerstationsBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_POWERSTATION, 2);
}

// <LegoRR.exe @004557c0>
sint32 __cdecl LegoRR::NERPFunc__GetLevel2ToolStoresBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_TOOLSTORE, 2);
}

// <LegoRR.exe @004557d0>
sint32 __cdecl LegoRR::NERPFunc__GetLevel2GunstationsBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt("GunStation", 2);
}

// <LegoRR.exe @004557e0>
sint32 __cdecl LegoRR::NERPFunc__GetLevel2TeleportsBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_TELEPORTPAD, 2);
}

// <LegoRR.exe @004557f0>
sint32 __cdecl LegoRR::NERPFunc__GetLevel2VehicleTeleportsBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_SUPERTELEPORT, 2);
}

// <LegoRR.exe @00455800>
sint32 __cdecl LegoRR::NERPFunc__GetLevel2UpgradeStationsBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_UPGRADESTATION, 2);
}

// <LegoRR.exe @00455810>
sint32 __cdecl LegoRR::NERPFunc__GetBarracksIconClicked(sint32* stack)
{
	return NERPs_SubMenu_GetBuildingVehicleIcon_ByObjectName(OBJECT_NAME_BARRACKS);

}

// <LegoRR.exe @00455820>
sint32 __cdecl LegoRR::NERPFunc__GetGeodomeIconClicked(sint32* stack)
{
	return NERPs_SubMenu_GetBuildingVehicleIcon_ByObjectName(OBJECT_NAME_GEODOME);

}

// <LegoRR.exe @00455830>
sint32 __cdecl LegoRR::NERPFunc__GetPowerstationIconClicked(sint32* stack)
{
	return NERPs_SubMenu_GetBuildingVehicleIcon_ByObjectName(OBJECT_NAME_POWERSTATION);

}

// <LegoRR.exe @00455840>
sint32 __cdecl LegoRR::NERPFunc__GetToolStoreIconClicked(sint32* stack)
{
	return NERPs_SubMenu_GetBuildingVehicleIcon_ByObjectName(OBJECT_NAME_TOOLSTORE);

}

// <LegoRR.exe @00455850>
sint32 __cdecl LegoRR::NERPFunc__GetGunstationIconClicked(sint32* stack)
{
	return NERPs_SubMenu_GetBuildingVehicleIcon_ByObjectName(OBJECT_NAME_GUNSTATION);

}

// <LegoRR.exe @00455860>
sint32 __cdecl LegoRR::NERPFunc__GetTeleportPadIconClicked(sint32* stack)
{
	return NERPs_SubMenu_GetBuildingVehicleIcon_ByObjectName(OBJECT_NAME_TELEPORTPAD);
}

// <LegoRR.exe @00455870>
sint32 __cdecl LegoRR::NERPFunc__GetVehicleTransportIconClicked(sint32* stack)
{
	return NERPs_SubMenu_GetBuildingVehicleIcon_ByObjectName(OBJECT_NAME_SUPERTELEPORT);
}

// <LegoRR.exe @00455880>
sint32 __cdecl LegoRR::NERPFunc__GetUpgradeStationIconClicked(sint32* stack)
{
	return NERPs_SubMenu_GetBuildingVehicleIcon_ByObjectName(OBJECT_NAME_UPGRADESTATION);
}

// <LegoRR.exe @00455890>
sint32 __cdecl LegoRR::NERPFunc__SetBarracksIconClicked(sint32* stack)
{
	auto r = NERPsRuntime_SetSubmenuIconClicked(OBJECT_NAME_BARRACKS, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @004558b0>
sint32 __cdecl LegoRR::NERPFunc__SetGeodomeIconClicked(sint32* stack)
{
	auto r = NERPsRuntime_SetSubmenuIconClicked(OBJECT_NAME_GEODOME, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @004558d0>
sint32 __cdecl LegoRR::NERPFunc__SetPowerstationIconClicked(sint32* stack)
{
	auto r = NERPsRuntime_SetSubmenuIconClicked(OBJECT_NAME_POWERSTATION, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @004558f0>
sint32 __cdecl LegoRR::NERPFunc__SetToolStoreIconClicked(sint32* stack)
{
	auto r = NERPsRuntime_SetSubmenuIconClicked(OBJECT_NAME_TOOLSTORE, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00455910>
sint32 __cdecl LegoRR::NERPFunc__SetGunstationIconClicked(sint32* stack)
{
	auto r = NERPsRuntime_SetSubmenuIconClicked(OBJECT_NAME_GUNSTATION, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00455930>
sint32 __cdecl LegoRR::NERPFunc__SetTeleportPadIconClicked(sint32* stack)
{
	auto r = NERPsRuntime_SetSubmenuIconClicked(OBJECT_NAME_TELEPORTPAD, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00455950>
sint32 __cdecl LegoRR::NERPFunc__SetVehicleTransportIconClicked(sint32* stack)
{
	auto r = NERPsRuntime_SetSubmenuIconClicked(OBJECT_NAME_SUPERTELEPORT, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00455970>
sint32 __cdecl LegoRR::NERPFunc__SetUpgradeStationIconClicked(sint32* stack)
{
	auto r = NERPsRuntime_SetSubmenuIconClicked(OBJECT_NAME_UPGRADESTATION, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00455990>
sint32 __cdecl LegoRR::NERPFunc__FlashBarracksIcon(sint32* stack)
{
	auto r = NERPsRuntime_FlashSubmenuIcon(OBJECT_NAME_BARRACKS, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @004559b0>
sint32 __cdecl LegoRR::NERPFunc__FlashGeodomeIcon(sint32* stack)
{
	auto r = NERPsRuntime_FlashSubmenuIcon(OBJECT_NAME_GEODOME, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @004559d0>
sint32 __cdecl LegoRR::NERPFunc__FlashPowerStationIcon(sint32* stack)
{
	auto r = NERPsRuntime_FlashSubmenuIcon(OBJECT_NAME_POWERSTATION, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @004559f0>
sint32 __cdecl LegoRR::NERPFunc__FlashToolStoreIcon(sint32* stack)
{
	auto r = NERPsRuntime_FlashSubmenuIcon(OBJECT_NAME_TOOLSTORE, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00455a10>
sint32 __cdecl LegoRR::NERPFunc__FlashGunstationIcon(sint32* stack)
{
	auto r = NERPsRuntime_FlashSubmenuIcon(OBJECT_NAME_GUNSTATION, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00455a30>
sint32 __cdecl LegoRR::NERPFunc__FlashTeleportPadIcon(sint32* stack)
{
	auto r = NERPsRuntime_FlashSubmenuIcon(OBJECT_NAME_TELEPORTPAD, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00455a50>
sint32 __cdecl LegoRR::NERPFunc__FlashVehicleTransportIcon(sint32* stack)
{
	auto r = NERPsRuntime_FlashSubmenuIcon(OBJECT_NAME_SUPERTELEPORT, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00455a70>
sint32 __cdecl LegoRR::NERPFunc__FlashUpgradeStationIcon(sint32* stack)
{
	auto r = NERPsRuntime_FlashSubmenuIcon(OBJECT_NAME_UPGRADESTATION, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00455a90>
sint32 __cdecl LegoRR::NERPFunc__GetPathsBuilt(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_PATH, NERPS_GETLEVELS_ALL);
}

// <LegoRR.exe @00455aa0>
sint32 __cdecl LegoRR::NERPFunc__GetStudCount(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_STUD, NERPS_GETLEVELS_ALL);
}

// <LegoRR.exe @00455ab0>
sint32 __cdecl LegoRR::NERPFunc__GetSmallHelicoptersOnLevel(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_TUNNELSCOUT, NERPS_GETLEVELS_ALL);
}

// <LegoRR.exe @00455ac0>
sint32 __cdecl LegoRR::NERPFunc__GetGraniteGrindersOnLevel(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_GRANITEGRINDER, NERPS_GETLEVELS_ALL);
}

// <LegoRR.exe @00455ad0>
sint32 __cdecl LegoRR::NERPFunc__GetRapidRidersOnLevel(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_RAPIDRIDER, NERPS_GETLEVELS_ALL);
}

// <LegoRR.exe @00455ae0>
sint32 __cdecl LegoRR::NERPFunc__GetSmallDiggersOnLevel(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_SMALLDIGGER, NERPS_GETLEVELS_ALL);
}

// <LegoRR.exe @00455af0>
sint32 __cdecl LegoRR::NERPFunc__GetSlugsOnLevel(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_SLUG, NERPS_GETLEVELS_ALL);
}

// <LegoRR.exe @00455b00>
sint32 __cdecl LegoRR::NERPFunc__GetMiniFiguresOnLevel(sint32* stack)
{
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_PILOT, NERPS_GETLEVELS_ALL);
}

// <LegoRR.exe @00455b10>
sint32 __cdecl LegoRR::NERPFunc__GetOreRefineriesBuilt(sint32* stack)
{
	/// FIXME: This references an object name that is not used by the game: "Refinery".
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_LEGACY_NAME_OREREFINERY, NERPS_GETLEVELS_ALL);
}

// <LegoRR.exe @00455b20>
sint32 __cdecl LegoRR::NERPFunc__GetCrystalRefineriesBuilt(sint32* stack)
{
	/// TODO: This references an object name that is not used by the game: "CrystalRefinery".
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_LEGACY_NAME_CRYSTALREFINERY, NERPS_GETLEVELS_ALL);
}

// <LegoRR.exe @00455b30>
sint32 __cdecl LegoRR::NERPFunc__GetTeleportIconClicked(sint32* stack)
{

	Interface_MenuItemType menuIcon = Interface_MenuItem_TeleportMan;
	return NERPs_GetIconClicked(&menuIcon);

}

// <LegoRR.exe @00455b50>
sint32 __cdecl LegoRR::NERPFunc__GetDynamiteClicked(sint32* stack)
{

	Interface_MenuItemType menuIcon = Interface_MenuItem_Dynamite;
	return NERPs_GetIconClicked(&menuIcon);

}

// <LegoRR.exe @00455b70>
sint32 __cdecl LegoRR::NERPFunc__GetMountIconClicked(sint32* stack)
{

	Interface_MenuItemType menuIcon = Interface_MenuItem_GetIn;
	return NERPs_GetIconClicked(&menuIcon);

}

// <LegoRR.exe @00455b90>
sint32 __cdecl LegoRR::NERPFunc__GetTrainIconClicked(sint32* stack)
{

	Interface_MenuItemType menuIcon = Interface_MenuItem_TrainSkill;
	return NERPs_GetIconClicked(&menuIcon);

}

// <LegoRR.exe @00455bb0>
sint32 __cdecl LegoRR::NERPFunc__GetDropSonicBlasterIconClicked(sint32* stack)
{

	Interface_MenuItemType menuIcon = Interface_MenuItem_DropBirdScarer;
	return NERPs_GetIconClicked(&menuIcon);

}

// <LegoRR.exe @00455bd0>
sint32 __cdecl LegoRR::NERPFunc__GetGetToolIconClicked(sint32* stack)
{

	Interface_MenuItemType menuIcon = Interface_MenuItem_GetTool;
	return NERPs_GetIconClicked(&menuIcon);

}

// <LegoRR.exe @00455bf0>
sint32 __cdecl LegoRR::NERPFunc__GetGetPusherIconClicked(sint32* stack)
{

	Interface_MenuItemType menuIcon = Interface_MenuItem_GetPusherGun;
	return NERPs_GetIconClicked(&menuIcon);

}

// <LegoRR.exe @00455c10>
sint32 __cdecl LegoRR::NERPFunc__GetGetSonicBlasterIconClicked(sint32* stack)
{

	Interface_MenuItemType menuIcon = Interface_MenuItem_GetBirdScarer;
	return NERPs_GetIconClicked(&menuIcon);

}

// <LegoRR.exe @00455c30>
sint32 __cdecl LegoRR::NERPFunc__GetTrainSailorIconClicked(sint32* stack)
{

	Interface_MenuItemType menuIcon = Interface_MenuItem_TrainSailor;
	return NERPs_GetIconClicked(&menuIcon);

}

// <LegoRR.exe @00455c50>
sint32 __cdecl LegoRR::NERPFunc__GetTrainPilotIconClicked(sint32* stack)
{

	Interface_MenuItemType menuIcon = Interface_MenuItem_TrainPilot;
	return NERPs_GetIconClicked(&menuIcon);

}

// <LegoRR.exe @00455c70>
sint32 __cdecl LegoRR::NERPFunc__GetTrainDriverIconClicked(sint32* stack)
{

	Interface_MenuItemType menuIcon = Interface_MenuItem_TrainDriver;
	return NERPs_GetIconClicked(&menuIcon);

}

// <LegoRR.exe @00455c90>
sint32 __cdecl LegoRR::NERPFunc__GetGetLaserIconClicked(sint32* stack)
{

	Interface_MenuItemType menuIcon = Interface_MenuItem_GetLaser;
	return NERPs_GetIconClicked(&menuIcon);

}

// <LegoRR.exe @00455cb0>
sint32 __cdecl LegoRR::NERPFunc__GetDismountIconClicked(sint32* stack)
{

	Interface_MenuItemType menuIcon = Interface_MenuItem_GetOut;
	return NERPs_GetIconClicked(&menuIcon);

}

// <LegoRR.exe @00455cd0>
sint32 __cdecl LegoRR::NERPFunc__GetDigIconClicked(sint32* stack)
{

	Interface_MenuItemType menuIcon = Interface_MenuItem_Dig;
	return NERPs_GetIconClicked(&menuIcon);

}

// <LegoRR.exe @00455cf0>
sint32 __cdecl LegoRR::NERPFunc__GetBuildIconClicked(sint32* stack)
{

	Interface_MenuItemType menuIcon = Interface_MenuItem_BuildBuilding;
	return NERPs_GetIconClicked(&menuIcon);

}

// <LegoRR.exe @00455d10>
sint32 __cdecl LegoRR::NERPFunc__GetLayPathIconClicked(sint32* stack)
{

	Interface_MenuItemType menuIcon = Interface_MenuItem_LayPath;
	return NERPs_GetIconClicked(&menuIcon);

}

// <LegoRR.exe @00455d30>
sint32 __cdecl LegoRR::NERPFunc__GetPlaceFenceIconClicked(sint32* stack)
{

	Interface_MenuItemType menuIcon = Interface_MenuItem_PlaceFence;
	return NERPs_GetIconClicked(&menuIcon);

}

// <LegoRR.exe @00455d50>
sint32 __cdecl LegoRR::NERPFunc__SetTeleportIconClicked(sint32* stack)
{
	auto r = Interface_SetIconClicked(Interface_MenuItem_TeleportMan, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00455d70>
sint32 __cdecl LegoRR::NERPFunc__SetDynamiteClicked(sint32* stack)
{
	auto r = Interface_SetIconClicked(Interface_MenuItem_Dynamite, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00455d90>
sint32 __cdecl LegoRR::NERPFunc__SetTrainIconClicked(sint32* stack)
{
	auto r = Interface_SetIconClicked(Interface_MenuItem_TrainSkill, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00455db0>
sint32 __cdecl LegoRR::NERPFunc__SetTrainDriverIconClicked(sint32* stack)
{
	auto r = Interface_SetIconClicked(Interface_MenuItem_TrainDriver, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00455dd0>
sint32 __cdecl LegoRR::NERPFunc__SetTrainSailorIconClicked(sint32* stack)
{
	auto r = Interface_SetIconClicked(Interface_MenuItem_TrainSailor, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00455df0>
sint32 __cdecl LegoRR::NERPFunc__SetGetToolIconClicked(sint32* stack)
{
	auto r = Interface_SetIconClicked(Interface_MenuItem_GetTool, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00455e10>
sint32 __cdecl LegoRR::NERPFunc__SetDropSonicBlasterIconClicked(sint32* stack)
{
	auto r = Interface_SetIconClicked(Interface_MenuItem_DropBirdScarer, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00455e30>
sint32 __cdecl LegoRR::NERPFunc__SetGetLaserIconClicked(sint32* stack)
{
	auto r = Interface_SetIconClicked(Interface_MenuItem_GetLaser, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00455e50>
sint32 __cdecl LegoRR::NERPFunc__SetGetPusherIconClicked(sint32* stack)
{
	auto r = Interface_SetIconClicked(Interface_MenuItem_GetPusherGun, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00455e70>
sint32 __cdecl LegoRR::NERPFunc__SetGetSonicBlasterIconClicked(sint32* stack)
{
	auto r = Interface_SetIconClicked(Interface_MenuItem_GetBirdScarer, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00455e90>
sint32 __cdecl LegoRR::NERPFunc__SetDismountIconClicked(sint32* stack)
{
	auto r = Interface_SetIconClicked(Interface_MenuItem_GetOut, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00455eb0>
sint32 __cdecl LegoRR::NERPFunc__SetTrainPilotIconClicked(sint32* stack)
{
	auto r = Interface_SetIconClicked(Interface_MenuItem_TrainPilot, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00455ed0>
sint32 __cdecl LegoRR::NERPFunc__SetMountIconClicked(sint32* stack)
{
	auto r = Interface_SetIconClicked(Interface_MenuItem_GetIn, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00455ef0>
sint32 __cdecl LegoRR::NERPFunc__SetDigIconClicked(sint32* stack)
{
	auto r = Interface_SetIconClicked(Interface_MenuItem_Dig, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00455f10>
sint32 __cdecl LegoRR::NERPFunc__SetBuildIconClicked(sint32* stack)
{
	auto r = Interface_SetIconClicked(Interface_MenuItem_BuildBuilding, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00455f30>
sint32 __cdecl LegoRR::NERPFunc__SetLayPathIconClicked(sint32* stack)
{
	auto r = Interface_SetIconClicked(Interface_MenuItem_LayPath, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00455f50>
sint32 __cdecl LegoRR::NERPFunc__SetPlaceFenceIconClicked(sint32* stack)
{
	auto r = Interface_SetIconClicked(Interface_MenuItem_PlaceFence, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00455f70>
sint32 __cdecl LegoRR::NERPFunc__FlashTeleportIcon(sint32* stack)
{
	auto r = NERPsRuntime_FlashIcon(Interface_MenuItem_TeleportMan, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00455f90>
sint32 __cdecl LegoRR::NERPFunc__FlashDynamiteIcon(sint32* stack)
{
	auto r = NERPsRuntime_FlashIcon(Interface_MenuItem_Dynamite, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00455fb0>
sint32 __cdecl LegoRR::NERPFunc__FlashMountIcon(sint32* stack)
{
	auto r = NERPsRuntime_FlashIcon(Interface_MenuItem_GetIn, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00455fd0>
sint32 __cdecl LegoRR::NERPFunc__FlashTrainIcon(sint32* stack)
{
	auto r = NERPsRuntime_FlashIcon(Interface_MenuItem_TrainSkill, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00455ff0>
sint32 __cdecl LegoRR::NERPFunc__FlashTrainDriverIcon(sint32* stack)
{
	auto r = NERPsRuntime_FlashIcon(Interface_MenuItem_TrainDriver, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00456010>
sint32 __cdecl LegoRR::NERPFunc__FlashTrainPilotIcon(sint32* stack)
{
	auto r = NERPsRuntime_FlashIcon(Interface_MenuItem_TrainPilot, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00456030>
sint32 __cdecl LegoRR::NERPFunc__FlashTrainSailorIcon(sint32* stack)
{
	auto r = NERPsRuntime_FlashIcon(Interface_MenuItem_TrainSailor, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00456050>
sint32 __cdecl LegoRR::NERPFunc__FlashDismountIcon(sint32* stack)
{
	auto r = NERPsRuntime_FlashIcon(Interface_MenuItem_GetOut, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00456070>
sint32 __cdecl LegoRR::NERPFunc__FlashGetToolIcon(sint32* stack)
{
	auto r = NERPsRuntime_FlashIcon(Interface_MenuItem_GetTool, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00456090>
sint32 __cdecl LegoRR::NERPFunc__FlashDropSonicBlasterIcon(sint32* stack)
{
	auto r = NERPsRuntime_FlashIcon(Interface_MenuItem_DropBirdScarer, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @004560b0>
sint32 __cdecl LegoRR::NERPFunc__FlashGetLaserIcon(sint32* stack)
{
	auto r = NERPsRuntime_FlashIcon(Interface_MenuItem_GetLaser, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @004560d0>
sint32 __cdecl LegoRR::NERPFunc__FlashGetPusherIcon(sint32* stack)
{
	auto r = NERPsRuntime_FlashIcon(Interface_MenuItem_GetPusherGun, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @004560f0>
sint32 __cdecl LegoRR::NERPFunc__FlashGetSonicBlasterIcon(sint32* stack)
{
	auto r = NERPsRuntime_FlashIcon(Interface_MenuItem_GetBirdScarer, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00456110>
sint32 __cdecl LegoRR::NERPFunc__FlashDigIcon(sint32* stack)
{
	auto r = NERPsRuntime_FlashIcon(Interface_MenuItem_Dig, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00456130>
sint32 __cdecl LegoRR::NERPFunc__FlashBuildIcon(sint32* stack)
{
	auto r = NERPsRuntime_FlashIcon(Interface_MenuItem_BuildBuilding, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00456150>
sint32 __cdecl LegoRR::NERPFunc__FlashLayPathIcon(sint32* stack)
{
	auto r = NERPsRuntime_FlashIcon(Interface_MenuItem_LayPath, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00456170>
sint32 __cdecl LegoRR::NERPFunc__FlashPlaceFenceIcon(sint32* stack)
{
	auto r = NERPsRuntime_FlashIcon(Interface_MenuItem_PlaceFence, stack[0]);
	return_VOID(r);
}

// <LegoRR.exe @00456190>
sint32 __cdecl LegoRR::NERPFunc__GetRandom(sint32* stack)
{
	return Gods98::Maths_Rand() & 0xfff;
}

// <LegoRR.exe @004561a0>
sint32 __cdecl LegoRR::NERPFunc__GetRandomTrueFalse(sint32* stack)
{
	return static_cast<bool>(Gods98::Maths_Rand() & 0x1);
}

// <LegoRR.exe @004561b0>
sint32 __cdecl LegoRR::NERPFunc__GetRandom10(sint32* stack)
{
	sint16 randValue;
	
	randValue = Gods98::Maths_Rand();
	return (sint32)randValue % 10;
}

// <LegoRR.exe @004561d0>
sint32 __cdecl LegoRR::NERPFunc__GetRandom100(sint32* stack)
{
	sint16 randValue;
	
	randValue = Gods98::Maths_Rand();
	return (sint32)randValue % 100;
}

// <LegoRR.exe @004561f0>
sint32 __cdecl LegoRR::NERPFunc__GetCrystalsPickedUp(sint32* stack)
{
	return Lego_GetLevel()->crystalsPickedUp;
}

// <LegoRR.exe @00456200>
sint32 __cdecl LegoRR::NERPFunc__GetCrystalsCurrentlyStored(sint32* stack)
{
	return Level_GetCrystalCount(true); // Total number of crystals
}

// MERGED FUNCTION
// <LegoRR.exe @00456210>
sint32 __cdecl LegoRR::NERPFunc__False(sint32* stack)
{
	return false;
}

// <LegoRR.exe @00456220>
sint32 __cdecl LegoRR::NERPFunc__GetOrePickedUp(sint32* stack)
{
	return Lego_GetLevel()->orePickedUp;
}

// <LegoRR.exe @00456230>
sint32 __cdecl LegoRR::NERPFunc__GetOreCurrentlyStored(sint32* stack)
{
	return Lego_GetLevel()->ore;
}

// <LegoRR.exe @00456240>
sint32 __cdecl LegoRR::NERPFunc__GetTutorialFlags(sint32* stack)
{
	return static_cast<sint32>(nerpsruntimeGlobs.tutorialFlags);
}

// <LegoRR.exe @00456250>
sint32 __cdecl LegoRR::NERPFunc__GetR0(sint32* stack)
{
	return nerpsruntimeGlobs.registers[0];
}

// <LegoRR.exe @00456260>
sint32 __cdecl LegoRR::NERPFunc__GetR1(sint32* stack)
{
	return nerpsruntimeGlobs.registers[1];
}

// <LegoRR.exe @00456270>
sint32 __cdecl LegoRR::NERPFunc__GetR2(sint32* stack)
{
	return nerpsruntimeGlobs.registers[2];
}

// <LegoRR.exe @00456280>
sint32 __cdecl LegoRR::NERPFunc__GetR3(sint32* stack)
{
	return nerpsruntimeGlobs.registers[3];
}

// <LegoRR.exe @00456290>
sint32 __cdecl LegoRR::NERPFunc__GetR4(sint32* stack)
{
	return nerpsruntimeGlobs.registers[4];
}

// <LegoRR.exe @004562a0>
sint32 __cdecl LegoRR::NERPFunc__GetR5(sint32* stack)
{
	return nerpsruntimeGlobs.registers[5];
}

// <LegoRR.exe @004562b0>
sint32 __cdecl LegoRR::NERPFunc__GetR6(sint32* stack)
{
	return nerpsruntimeGlobs.registers[6];
}

// <LegoRR.exe @004562c0>
sint32 __cdecl LegoRR::NERPFunc__GetR7(sint32* stack)
{
	return nerpsruntimeGlobs.registers[7];
}

// <LegoRR.exe @004562d0>
sint32 __cdecl LegoRR::NERPFunc__AddR0(sint32* stack)
{
	nerpsruntimeGlobs.registers[0] += stack[0];
	return_VOID(nerpsruntimeGlobs.registers[0]);
}

// <LegoRR.exe @004562f0>
sint32 __cdecl LegoRR::NERPFunc__AddR1(sint32* stack)
{
	nerpsruntimeGlobs.registers[1] += stack[0];
	return_VOID(nerpsruntimeGlobs.registers[1]);
}

// <LegoRR.exe @00456310>
sint32 __cdecl LegoRR::NERPFunc__AddR2(sint32* stack)
{
	nerpsruntimeGlobs.registers[2] += stack[0];
	return_VOID(nerpsruntimeGlobs.registers[2]);
}

// <LegoRR.exe @00456330>
sint32 __cdecl LegoRR::NERPFunc__AddR3(sint32* stack)
{
	nerpsruntimeGlobs.registers[3] += stack[0];
	return_VOID(nerpsruntimeGlobs.registers[3]);
}

// <LegoRR.exe @00456350>
sint32 __cdecl LegoRR::NERPFunc__AddR4(sint32* stack)
{
	nerpsruntimeGlobs.registers[4] += stack[0];
	return_VOID(nerpsruntimeGlobs.registers[4]);
}

// <LegoRR.exe @00456370>
sint32 __cdecl LegoRR::NERPFunc__AddR5(sint32* stack)
{
	nerpsruntimeGlobs.registers[5] += stack[0];
	return_VOID(nerpsruntimeGlobs.registers[5]);
}

// <LegoRR.exe @00456390>
sint32 __cdecl LegoRR::NERPFunc__AddR6(sint32* stack)
{
	nerpsruntimeGlobs.registers[6] += stack[0];
	return_VOID(nerpsruntimeGlobs.registers[6]);
}

// <LegoRR.exe @004563b0>
sint32 __cdecl LegoRR::NERPFunc__AddR7(sint32* stack)
{
	nerpsruntimeGlobs.registers[7] += stack[0];
	return_VOID(nerpsruntimeGlobs.registers[7]);
}

// <LegoRR.exe @004563d0>
sint32 __cdecl LegoRR::NERPFunc__SubR0(sint32* stack)
{
	nerpsruntimeGlobs.registers[0] -= stack[0];
	return_VOID(nerpsruntimeGlobs.registers[0]);
}

// <LegoRR.exe @004563f0>
sint32 __cdecl LegoRR::NERPFunc__SubR1(sint32* stack)
{
	nerpsruntimeGlobs.registers[1] -= stack[0];
	return_VOID(nerpsruntimeGlobs.registers[1]);
}

// <LegoRR.exe @00456410>
sint32 __cdecl LegoRR::NERPFunc__SubR2(sint32* stack)
{
	nerpsruntimeGlobs.registers[2] -= stack[0];
	return_VOID(nerpsruntimeGlobs.registers[2]);
}

// <LegoRR.exe @00456430>
sint32 __cdecl LegoRR::NERPFunc__SubR3(sint32* stack)
{
	nerpsruntimeGlobs.registers[3] -= stack[0];
	return_VOID(nerpsruntimeGlobs.registers[3]);
}

// <LegoRR.exe @00456450>
sint32 __cdecl LegoRR::NERPFunc__SubR4(sint32* stack)
{
	nerpsruntimeGlobs.registers[4] -= stack[0];
	return_VOID(nerpsruntimeGlobs.registers[4]);
}

// <LegoRR.exe @00456470>
sint32 __cdecl LegoRR::NERPFunc__SubR5(sint32* stack)
{
	nerpsruntimeGlobs.registers[5] -= stack[0];
	return_VOID(nerpsruntimeGlobs.registers[5]);
}

// <LegoRR.exe @00456490>
sint32 __cdecl LegoRR::NERPFunc__SubR6(sint32* stack)
{
	nerpsruntimeGlobs.registers[6] -= stack[0];
	return_VOID(nerpsruntimeGlobs.registers[6]);
}

// <LegoRR.exe @004564b0>
sint32 __cdecl LegoRR::NERPFunc__SubR7(sint32* stack)
{
	nerpsruntimeGlobs.registers[7] -= stack[0];
	return_VOID(nerpsruntimeGlobs.registers[7]);
}

// <LegoRR.exe @004564d0>
sint32 __cdecl LegoRR::NERPFunc__SetR0(sint32* stack)
{
	nerpsruntimeGlobs.registers[0] = stack[0];
	return_VOID(stack[0]);
}

// <LegoRR.exe @004564e0>
sint32 __cdecl LegoRR::NERPFunc__SetR1(sint32* stack)
{
	nerpsruntimeGlobs.registers[1] = stack[0];
	return_VOID(stack[0]);
}

// <LegoRR.exe @004564f0>
sint32 __cdecl LegoRR::NERPFunc__SetR2(sint32* stack)
{
	nerpsruntimeGlobs.registers[2] = stack[0];
	return_VOID(stack[0]);
}

// <LegoRR.exe @00456500>
sint32 __cdecl LegoRR::NERPFunc__SetR3(sint32* stack)
{
	nerpsruntimeGlobs.registers[3] = stack[0];
	return_VOID(stack[0]);
}

// <LegoRR.exe @00456510>
sint32 __cdecl LegoRR::NERPFunc__SetR4(sint32* stack)
{
	nerpsruntimeGlobs.registers[4] = stack[0];
	return_VOID(stack[0]);
}

// <LegoRR.exe @00456520>
sint32 __cdecl LegoRR::NERPFunc__SetR5(sint32* stack)
{
	nerpsruntimeGlobs.registers[5] = stack[0];
	return_VOID(stack[0]);
}

// <LegoRR.exe @00456530>
sint32 __cdecl LegoRR::NERPFunc__SetR6(sint32* stack)
{
	nerpsruntimeGlobs.registers[6] = stack[0];
	return_VOID(stack[0]);
}

// <LegoRR.exe @00456540>
sint32 __cdecl LegoRR::NERPFunc__SetR7(sint32* stack)
{
	nerpsruntimeGlobs.registers[7] = stack[0];
	return_VOID(stack[0]);
}

// <LegoRR.exe @00456550>
sint32 __cdecl LegoRR::NERPFunc__SetTutorialFlags(sint32* stack)
{
	NERPs_SetTutorialFlags(static_cast<TutorialFlags>(stack[0]));
	return_VOID(stack[0]);
}

// <LegoRR.exe @00456560>
sint32 __cdecl LegoRR::NERPFunc__GetTrainFlags(sint32* stack)
{
	return static_cast<sint32>(objectGlobs.NERPs_TrainFlags);
}

// <LegoRR.exe @00456570>

sint32 __cdecl LegoRR::NERPFunc__SetTrainFlags(sint32* stack)
{
	sint32 value = stack[0];
	objectGlobs.NERPs_TrainFlags = value;
	return value;
}

VC5_SYMPAD_Y(56, 2581);
// <LegoRR.exe @00456580>
sint32 __cdecl LegoRR::NERPFunc__GetMonstersOnLevel(sint32* stack)
{
	/// HARDCODED: Monster types.
	/// ALT: Maybe fix by using the 'CanGather' check for rock monsters.
	return NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_ICEMONSTER, 0) +
	       (NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_ROCKMONSTER, 0) +
	        NERPsRuntime_GetLevelObjectsBuilt(OBJECT_NAME_LAVAMONSTER, 0));
}

// <LegoRR.exe @004565c0>
sint32 __cdecl LegoRR::NERPFunc__GetBuildingsTeleported(sint32* stack)
{
	// (inlined)
	return LegoObject_GetNumBuildingsTeleported();
	//return objectGlobs.BuildingsTeleported;
}

// <LegoRR.exe @004565d0>
sint32 __cdecl LegoRR::NERPFunc__SetBuildingsTeleported(sint32* stack)
{
	LegoObject_SetNumBuildingsTeleported(stack[0]);
	return_VOID(0);
}

// <LegoRR.exe @004565f0>
sint32 __cdecl LegoRR::NERPFunc__SetMessagePermit(sint32* stack)
{
	nerpsruntimeGlobs.messagePermit = stack[0];
	/// FIXME: Exact boolean.
	if (stack[0] == TRUE) {
		Lego_SetMessageNextAndCameraMoving(false, true);
		Lego_SetFlags2_80(false);
	}
	textGlobs.jankCounter = 0;
	textGlobs.currText = nullptr;
	return_VOID(stack[0]);
}

// <LegoRR.exe @00456660>

sint32 __cdecl LegoRR::NERPFunc__SetMessageWait(sint32* stack)
{
	sint32 value = *stack;
	nerpsruntimeGlobs.messageWait = value;
	return value;
}

// <LegoRR.exe @00456670>
sint32 __cdecl LegoRR::NERPFunc__SetMessageTimerValues(sint32* stack)
{
	// Set wait times (sample length multiplier, time added after sample, time for no sample).
	nerpsMessageTimerValues[0] = static_cast<real32>(static_cast<uint32>(stack[0]));
	nerpsMessageTimerValues[1] = static_cast<real32>(static_cast<uint32>(stack[1]));
	nerpsMessageTimerValues[2] = static_cast<real32>(static_cast<uint32>(stack[2]));
	return_VOID(1);
}

// <LegoRR.exe @004566c0>
sint32 __cdecl LegoRR::NERPFunc__GetMessageTimer(sint32* stack)
{
	return static_cast<sint32>(nerpsruntimeGlobs.messageTimer);
}

// <LegoRR.exe @004566d0>

sint32 __cdecl LegoRR::NERPFunc__SetMessage(sint32* stack)
{
	if (NERPsRuntime_IsMessagePermit()) {
		return 0;
	}

	uint32 lineIndex = stack[0];
	if (lineIndex != 0) {
		lineIndex--; // 1-indexed, unless someone messed up and used 0-indexed...
	}

	const char* text = NERPsFile_GetMessageLine(lineIndex);

	if (lineIndex != nerpsfileGlobs.messageHistory[nerpsfileGlobs.historyCount]) {
		if (nerpsfileGlobs.historyCount == 8) {
			nerpsfileGlobs.messageHistory[1] = nerpsfileGlobs.messageHistory[5];
			nerpsfileGlobs.messageHistory[2] = nerpsfileGlobs.messageHistory[6];
			nerpsfileGlobs.messageHistory[3] = nerpsfileGlobs.messageHistory[7];
			nerpsfileGlobs.messageHistory[4] = nerpsfileGlobs.messageHistory[8];
			nerpsfileGlobs.historyCount = 4;
		}

		nerpsfileGlobs.messageHistory[nerpsfileGlobs.historyCount + 1] = lineIndex;
		nerpsfileGlobs.historyCount++;

		if (nerpsfileGlobs.historyCount != 0) {
			Lego_SetFlags2_80(true);
		}
		if (nerpsfileGlobs.historyBackOffset != 0) {
			nerpsfileGlobs.historyBackOffset++;
		}
	}

	Text_SetNERPsMessage(text, stack[1]);
	nerpsruntimeGlobs.nextArrowDisabled = stack[1];
	nerpsBOOL_004a7740 = true;

	// The original passes an (unused) argument here.
	if (((bool32 (__cdecl*)(sint32))NERPsRuntime_GetMessageWait)(0)) {
		// Ensure the screen has rendered before going into the endless wait loop.
		Gods98::DirectDraw_Flip();

		// Wait until RETURN is pressed.
		while (!(Gods98::INPUT.Key_Map[Keys::KEY_RETURN] &&
				 (Gods98::INPUT.prevKey_Map[Keys::KEY_RETURN] ^ Gods98::INPUT.Key_Map[Keys::KEY_RETURN])))
		{
			Gods98::Input_ReadKeys();
		}
	}

	return stack[0];
}

// <LegoRR.exe @004567c0>
sint32 __cdecl LegoRR::NERPFunc__SetObjectiveSwitch(sint32* stack)
{
	nerpsruntimeGlobs.objectiveSwitch = stack[0];
	return_VOID(stack[0]);
}

// <LegoRR.exe @004567d0>
sint32 __cdecl LegoRR::NERPFunc__GetObjectiveSwitch(sint32* stack)
{
	/// JANK: This function is poorly named, it's intended to be a fire once state for the moment the objective switches from showing.
	if (nerpsruntimeGlobs.objectiveSwitch) {
		nerpsruntimeGlobs.objectiveSwitch = false;
		return true;
	}
	return false;
}

// <LegoRR.exe @004567f0>
sint32 __cdecl LegoRR::NERPFunc__GetObjectiveShowing(sint32* stack)
{
	sint32 showing = false;
	if (Objective_IsShowing()) {
		showing = true;
	}
	return showing;
}

// [NERPsRuntime...]

// <LegoRR.exe @00457130>

sint32 __cdecl LegoRR::NERPFunc__MakeSomeoneOnThisBlockPickUpSomethingOnThisBlock(sint32* stack)
{
	SearchNERPsTutorialAction search;
	
	search.result = 0;
	search.blockPointerIdx = *stack;
	search.action = NERPS_TUTORIAL_MAKESOMEONEPICKUP;
	NERPsRuntime_EnumerateBlockPointers(search.blockPointerIdx, c_NERPsRuntime_TutorialActionCallback, &search);
	return search.result;
}

// [NERPsRuntime...]

// <LegoRR.exe @00457260>

sint32 __cdecl LegoRR::NERPFunc__SetCongregationAtTutorial(sint32* stack)
{
	SearchNERPsTutorialAction search;
	sint32 idx;

	search.result = 0;
	idx = stack[0];
	search.blockPointerIdx = idx;
	search.action = stack[1] ? NERPS_TUTORIAL_SETCONGREGATIONATTUTORIAL_START : NERPS_TUTORIAL_SETCONGREGATIONATTUTORIAL_STOP;
	NERPsRuntime_EnumerateBlockPointers(idx, c_NERPsRuntime_TutorialActionCallback, &search);
	return search.result;
}

// <LegoRR.exe @004572a0>
sint32 __cdecl LegoRR::NERPFunc__SetRockMonsterAtTutorial(sint32* stack)
{

	SearchNERPsTutorialAction search;

	search.action = NERPS_TUTORIAL_SETROCKMONSTERATTUTORIAL;

	search.result = 0;

	search.blockPointerIdx = *stack;

	NERPsRuntime_EnumerateBlockPointers(search.blockPointerIdx, c_NERPsRuntime_TutorialActionCallback, &search);

	return search.result;

}

// <LegoRR.exe @004572e0>
sint32 __cdecl LegoRR::NERPFunc__SetCameraGotoTutorial(sint32* stack)
{

	SearchNERPsTutorialAction search;

	search.action = NERPS_TUTORIAL_SETCAMERAGOTOTUTORIAL;

	search.result = 0;

	search.blockPointerIdx = *stack;

	NERPsRuntime_EnumerateBlockPointers(search.blockPointerIdx, c_NERPsRuntime_TutorialActionCallback, &search);

	return search.result;

}

// <LegoRR.exe @00457320>
sint32 __cdecl LegoRR::NERPFunc__GetCameraAtTutorial(sint32* stack)
{
	SearchNERPsTutorialAction search;
	
	search.action = NERPS_TUTORIAL_GETCAMERAATTUTORIAL;
	search.result = 0;
	search.blockPointerIdx = *stack;
	NERPsRuntime_EnumerateBlockPointers(search.blockPointerIdx, c_NERPsRuntime_TutorialActionCallback, &search);
	return search.result;
}

// <LegoRR.exe @00457360>
sint32 __cdecl LegoRR::NERPFunc__GetTutorialBlockIsGround(sint32* stack)
{
	SearchNERPsTutorialAction search;
	
	search.action = NERPS_TUTORIAL_GETBLOCKISGROUND;
	search.result = 0;
	search.blockPointerIdx = *stack;
	NERPsRuntime_EnumerateBlockPointers(search.blockPointerIdx, c_NERPsRuntime_TutorialActionCallback, &search);
	return search.result;
}

// <LegoRR.exe @004573a0>
sint32 __cdecl LegoRR::NERPFunc__GetTutorialBlockIsPath(sint32* stack)
{
	SearchNERPsTutorialAction search;
	
	search.action = NERPS_TUTORIAL_GETBLOCKISPATH;
	search.result = 0;
	search.blockPointerIdx = *stack;
	NERPsRuntime_EnumerateBlockPointers(search.blockPointerIdx, c_NERPsRuntime_TutorialActionCallback, &search);
	return search.result;
}

// <LegoRR.exe @004573e0>
sint32 __cdecl LegoRR::NERPFunc__SetTutorialBlockIsGround(sint32* stack)
{

	SearchNERPsTutorialAction search;

	search.action = NERPS_TUTORIAL_SETBLOCKISGROUND;

	search.result = 0;

	search.blockPointerIdx = *stack;

	NERPsRuntime_EnumerateBlockPointers(search.blockPointerIdx, c_NERPsRuntime_TutorialActionCallback, &search);

	return search.result;

}

// <LegoRR.exe @00457420>
sint32 __cdecl LegoRR::NERPFunc__SetTutorialBlockIsPath(sint32* stack)
{

	SearchNERPsTutorialAction search;

	search.action = NERPS_TUTORIAL_SETBLOCKISPATH;

	search.result = 0;

	search.blockPointerIdx = *stack;

	NERPsRuntime_EnumerateBlockPointers(search.blockPointerIdx, c_NERPsRuntime_TutorialActionCallback, &search);

	return search.result;

}

// <LegoRR.exe @00457460>
sint32 __cdecl LegoRR::NERPFunc__GetUnitAtBlock(sint32* stack)
{
	SearchNERPsTutorialAction search;
	
	search.action = NERPS_TUTORIAL_GETUNITATBLOCK;
	search.result = 0;
	search.blockPointerIdx = *stack;
	NERPsRuntime_EnumerateBlockPointers(search.blockPointerIdx, c_NERPsRuntime_TutorialActionCallback, &search);
	return search.result;
}

// <LegoRR.exe @004574a0>
sint32 __cdecl LegoRR::NERPFunc__GetMonsterAtTutorial(sint32* stack)
{
	SearchNERPsTutorialAction search;
	
	search.action = NERPS_TUTORIAL_GETMONSTERATTUTORIAL;
	search.result = 0;
	search.blockPointerIdx = *stack;
	NERPsRuntime_EnumerateBlockPointers(search.blockPointerIdx, c_NERPsRuntime_TutorialActionCallback, &search);
	return search.result;
}

// MERGED FUNCTION
// <LegoRR.exe @00484b90>
sint32 __cdecl LegoRR::NERPFunc__True(sint32* stack)
{
	return true;
}

#pragma endregion
