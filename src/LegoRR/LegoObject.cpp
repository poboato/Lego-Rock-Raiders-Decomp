// Object.cpp : 
//

#include "../Gods98/Maths.h"
// Counter compensation for this file's include spellings (VC5_SYMPAD, see common.h).
VC5_SYMPAD_Y(59, 0);
#include "../Gods98/Utils.h"
#include "../Gods98/Input.h"

#include "SFX.h"
#include "DamageFont.h"
#include "Effects.h"
#include "Rewards.h"
#include "Bubble.h"
#include "Encyclopedia.h"
#include "HelpWindow.h"
#include "Info.h"
#include "Interface.h"
#include "Pointer.h"
#include "RadarMap.h"
#include "Text.h"
#include "Message.h"
#include "NERPs.h"
#include "NERPs_Functions.h"
#include "Construction.h"
#include "ElectricFence.h"
#include "Debug.h"
#include "Lego.h"
#include "AITask.h"
#include "Flocks.h"
#include "MeshLOD.h"
#include "Stats.h"
#include "Collision.h"
#include "LegoObject.h"

/**********************************************************************************
 ******** Constants
 **********************************************************************************/

#pragma region Constants

// Logic for how often survey scan is performed, and speed at which dots extend out on radar map.
#define OBJECT_SURVEY_CYCLEDURATION		(STANDARD_FRAMERATE * 1.0f)

#pragma endregion

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// Static variable used in LegoObject_Callback_Update.
// <LegoRR.exe @004a48b0>
real32 s_objectDamageShakeTimer = 1.0f;
// Static variable used in LegoObject_Callback_Update. Assigned to but never used.
// <LegoRR.exe @00556090>
__declspec(selectany) LegoObject* s_currentUpdateObject = { 0 };
// <LegoRR.exe @004de790>
LegoObject_Globs objectGlobs;
}

LegoRR::LegoObject_ListSet LegoRR::objectListSet = LegoRR::LegoObject_ListSet(LegoRR::objectGlobs);

#pragma endregion

/**********************************************************************************
 ******** Class Functions
 **********************************************************************************/

#pragma region Class Functions

extern int vcm_unused_0;
extern int vcm_unused_1;
extern int vcm_unused_2;
extern int vcm_unused_3;
extern int vcm_unused_4;

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @00436c20>
void __cdecl LegoRR::LegoObject_Initialise(void)
{

	std::memset(&objectGlobs, 0, 0xc63c);

	Activity_RegisterName(Activity_Stand);
	Activity_RegisterName(Activity_Route);
	Activity_RegisterName(Activity_RouteRubble);
	Activity_RegisterName(Activity_RunPanic);
	Activity_RegisterName(Activity_Drill);
	Activity_RegisterName(Activity_Teleport);
	Activity_RegisterName(Activity_Walk);
	Activity_RegisterName(Activity_Reinforce);
	Activity_RegisterName(Activity_Reverse);
	Activity_RegisterName(Activity_TurnLeft);
	Activity_RegisterName(Activity_TurnRight);
	Activity_RegisterName(Activity_CantDo);
	Activity_RegisterName(Activity_Emerge);
	Activity_RegisterName(Activity_Enter);
	Activity_RegisterName(Activity_EnterRein);
	Activity_RegisterName(Activity_Collect);
	Activity_RegisterName(Activity_Gather);
	Activity_RegisterName(Activity_Carry);
	Activity_RegisterName(Activity_CarryRubble);
	Activity_RegisterName(Activity_Throw);
	Activity_RegisterName(Activity_CarryTurnLeft);
	Activity_RegisterName(Activity_CarryTurnRight);
	Activity_RegisterName(Activity_CarryStand);
	Activity_RegisterName(Activity_HitLeft);
	Activity_RegisterName(Activity_HitRight);
	Activity_RegisterName(Activity_HitFront);
	Activity_RegisterName(Activity_HitBack);
	Activity_RegisterName(Activity_HitHard);
	Activity_RegisterName(Activity_Dynamite);
	Activity_RegisterName(Activity_Deposit);
	Activity_RegisterName(Activity_Clear);
	Activity_RegisterName(Activity_Place);
	Activity_RegisterName(Activity_Repair);
	Activity_RegisterName(Activity_Slip);
	Activity_RegisterName(Activity_Rest);
	Activity_RegisterName(Activity_Eat);
	Activity_RegisterName(Activity_Stamp);
	Activity_RegisterName(Activity_ThrowMan);
	Activity_RegisterName(Activity_ThrownByRockMonster);
	Activity_RegisterName(Activity_GetUp);
	Activity_RegisterName(Activity_BuildPath);
	Activity_RegisterName(Activity_Upgrade);
	Activity_RegisterName(Activity_Explode);
	Activity_RegisterName(Activity_Unpowered);
	Activity_RegisterName(Activity_FireLaser);
	Activity_RegisterName(Activity_Freezed);
	Activity_RegisterName(Activity_FreezeStart);
	Activity_RegisterName(Activity_FreezeMelt);
	Activity_RegisterName(Activity_Recharge);
	Activity_RegisterName(Activity_WakeUp);
	Activity_RegisterName(Activity_Train);
	Activity_RegisterName(Activity_FloatOn);
	Activity_RegisterName(Activity_FloatOff);
	Activity_RegisterName(Activity_Opening);
	Activity_RegisterName(Activity_Closing);
	Activity_RegisterName(Activity_Open);
	Activity_RegisterName(Activity_Waiting1);
	Activity_RegisterName(Activity_Waiting2);
	Activity_RegisterName(Activity_Waiting3);
	Activity_RegisterName(Activity_Waiting4);
	Activity_RegisterName(Activity_Waiting5);
	Activity_RegisterName(Activity_Waiting6);
	Activity_RegisterName(Activity_Waiting7);
	Activity_RegisterName(Activity_Waiting8);
	Activity_RegisterName(Activity_Waiting9);
	Activity_RegisterName(Activity_Waiting10);
	Activity_RegisterName(Activity_Waiting11);
	Activity_RegisterName(Activity_Waiting12);
	Activity_RegisterName(Activity_Waiting13);
	Activity_RegisterName(Activity_Waiting14);
	Activity_RegisterName(Activity_Waiting15);
	Activity_RegisterName(Activity_Waiting16);
	Activity_RegisterName(Activity_Waiting17);
	Activity_RegisterName(Activity_Waiting18);
	Activity_RegisterName(Activity_Waiting19);
	Activity_RegisterName(Activity_Waiting20);
	Activity_RegisterName(Activity_Waiting21);
	Activity_RegisterName(Activity_Crumble);
	Activity_RegisterName(Activity_TeleportIn);

	AbilityType_RegisterName(LegoObject_AbilityType_Pilot);
	AbilityType_RegisterName(LegoObject_AbilityType_Sailor);
	AbilityType_RegisterName(LegoObject_AbilityType_Driver);
	AbilityType_RegisterName(LegoObject_AbilityType_Dynamite);
	AbilityType_RegisterName(LegoObject_AbilityType_Repair);
	AbilityType_RegisterName(LegoObject_AbilityType_Scanner);

	std::memset(objectGlobs.listSet, 0, sizeof(objectGlobs.listSet));

	ToolType_RegisterName(LegoObject_ToolType_Drill);
	ToolType_RegisterName(LegoObject_ToolType_Spade);
	ToolType_RegisterName(LegoObject_ToolType_Hammer);
	ToolType_RegisterName(LegoObject_ToolType_Spanner);
	ToolType_RegisterName(LegoObject_ToolType_Laser);
	ToolType_RegisterName(LegoObject_ToolType_PusherGun);
	ToolType_RegisterName(LegoObject_ToolType_BirdScarer);
	ToolType_RegisterName(LegoObject_ToolType_FreezerGun);

	objectGlobs.toolNullIndex[LegoObject_ToolType_Drill]      = 0;
	objectGlobs.toolNullIndex[LegoObject_ToolType_Spade]      = 0;
	objectGlobs.toolNullIndex[LegoObject_ToolType_Hammer]     = 1;
	objectGlobs.toolNullIndex[LegoObject_ToolType_Spanner]    = 1;
	objectGlobs.toolNullIndex[LegoObject_ToolType_Barrier]    = 3;
	objectGlobs.toolNullIndex[LegoObject_ToolType_Dynamite]   = 2;
	objectGlobs.toolNullIndex[LegoObject_ToolType_CryOre]     = 4;
	objectGlobs.toolNullIndex[LegoObject_ToolType_FreezerGun] = 4;
	objectGlobs.toolNullIndex[LegoObject_ToolType_Laser]      = 4;
	objectGlobs.toolNullIndex[LegoObject_ToolType_PusherGun]  = 4;
	objectGlobs.toolNullIndex[LegoObject_ToolType_BirdScarer] = 4;

	objectGlobs.freeList = nullptr;
	objectGlobs.listCount = 0;

	objectGlobs.flags = LegoObject_GlobFlags::OBJECT_GLOB_FLAG_INITIALISED;
}

// <LegoRR.exe @00437050>
void __cdecl LegoRR::LegoObject_Shutdown(void)
{

	LegoObject_RemoveAll();

	for (uint32 loop = 0; loop < OBJECT_MAXLISTS; loop++) {
		if (objectGlobs.listSet[loop]) Gods98::Mem_Free(objectGlobs.listSet[loop]);
	}
	objectGlobs.freeList = nullptr;
	objectGlobs.flags = LegoObject_GlobFlags::OBJECT_GLOB_FLAG_NONE;

	if (objectGlobs.routeBuildListScores != nullptr) {
		Gods98::Mem_Free(objectGlobs.routeBuildListScores);
	}

	objectGlobs.flags &= ~LegoObject_GlobFlags::OBJECT_GLOB_FLAG_INITIALISED;

}

// <LegoRR.exe @004370b0>
void __cdecl LegoRR::Object_Save_CopyStruct18(OUT SaveStruct_18* saveStruct18)
{
	*saveStruct18 = objectGlobs.savestruct18_c01c;
}

// <LegoRR.exe @004370d0>
void __cdecl LegoRR::Object_Save_OverwriteStruct18(OPTIONAL const SaveStruct_18* saveStruct18)
{
	if (saveStruct18 != nullptr) {
		objectGlobs.savestruct18_c01c = *saveStruct18;
	}
	else {
		std::memset(&objectGlobs.savestruct18_c01c, 0, sizeof(SaveStruct_18));
	}
}

// <LegoRR.exe @00437100>
uint32 __cdecl LegoRR::LegoObject_GetObjectsBuilt(LegoObject_Type objType, bool32 excludeToolStore)
{
	uint32 builtCount = 0;

	for (uint32 objID = 0; objID < 0xf; objID++) {

			for (uint32 objLevel = 0; objLevel < OBJECT_MAXLEVELS; objLevel++) {

			if (!excludeToolStore || !(Stats_GetStatsFlags1(objType, (LegoObject_ID)objID) & STATS1_STOREOBJECTS)) {

				builtCount += LegoObject_GetLevelObjectsBuilt(objType, (LegoObject_ID)objID, objLevel, true);
			}
		}
	}
	return builtCount;
}

// <LegoRR.exe @00437150>

void __cdecl LegoRR::Object_LoadToolTipIcons(const Gods98::Config* config)
{
	const Gods98::Config* prop;

	prop = Gods98::Config_FindArray(config, Lego_ID("ToolTipIcons"));
	while (prop != nullptr) {
		uint32 i;
		for (i = 0; i < LegoObject_ToolType_Count; i++) {
			if (legoGlobs.toolName[i] != nullptr && ::_stricmp(prop->itemName, legoGlobs.toolName[i]) == 0) {
				objectGlobs.ToolTipIcons_Tools[i] = Gods98::Image_LoadBMPScaled(prop->dataString, 0, 0);
				break;
			}
		}

		if (i == LegoObject_ToolType_Count) {
			for (i = 0; i < LegoObject_AbilityType_Count; i++) {
				if (objectGlobs.abilityName[i] != nullptr && ::_stricmp(prop->itemName, objectGlobs.abilityName[i]) == 0) {
					objectGlobs.ToolTipIcons_Abilities[i] = Gods98::Image_LoadBMPScaled(prop->dataString, 0, 0);
					break;
				}
			}
		}

		if (i == LegoObject_AbilityType_Count) {
			if (::_stricmp(prop->itemName, "Blank") == 0) {
				objectGlobs.ToolTipIcon_Blank = Gods98::Image_LoadBMPScaled(prop->dataString, 0, 0);
			}
			else if (::_stricmp(prop->itemName, "Ore") == 0) {
				objectGlobs.ToolTipIcon_Ore = Gods98::Image_LoadBMPScaled(prop->dataString, 0, 0);
			}
		}

		prop = Gods98::Config_GetNextItem(prop);
	}

	if (objectGlobs.ToolTipIcon_Ore != nullptr) {
		Gods98::Image_SetupTrans(objectGlobs.ToolTipIcon_Ore, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
	}
}

// <LegoRR.exe @004372a0>
void __cdecl LegoRR::LegoObject_CleanupLevel(void)
{
	LegoObject_RemoveAll();
	LegoObject_CleanupObjectLevels();
	HiddenObject_RemoveAll();

	std::memset(objectGlobs.slugHoleBlocks, 0, sizeof(objectGlobs.slugHoleBlocks));
	std::memset(objectGlobs.rechargeSeamBlocks, 0, sizeof(objectGlobs.rechargeSeamBlocks));

	objectGlobs.slugHoleCount = 0;
	objectGlobs.rechargeSeamCount = 0;
	objectGlobs.dischargeBuildup = 0.0f;

	std::memset(objectGlobs.liveObjArray100_c43c, 0, sizeof(objectGlobs.liveObjArray100_c43c));

	objectGlobs.uintCount_c5cc = 0;

	LegoObject_SetNumBuildingsTeleported(0);
}

VC5_SYMPAD_Y(33, 20001);
// <LegoRR.exe @004373d0>
bool32 __cdecl LegoRR::LegoObject_DoOpeningClosing(LegoObject* liveObj, bool32 open)
{
	if (!open && (liveObj->flags4 & LIVEOBJ4_UNK_2000)) {
		liveObj->flags4 = (liveObj->flags4 & ~LIVEOBJ4_UNK_2000) | LIVEOBJ4_UNK_4000;
		LegoObject_SetActivity(liveObj, Activity_Closing, 0);
		return LegoObject_UpdateActivityChange(liveObj);
	}
	if (open && !(liveObj->flags4 & LIVEOBJ4_UNK_2000)) {
		liveObj->flags4 |= LIVEOBJ4_UNK_1000;
		LegoObject_SetActivity(liveObj, Activity_Opening, 0);
	}
	return LegoObject_UpdateActivityChange(liveObj);
}

// <LegoRR.exe @00437440>
void __cdecl LegoRR::LegoObject_CleanupObjectLevels(void)
{
	std::memset(objectGlobs.objectPrevLevels, 0, sizeof(objectGlobs.objectPrevLevels));
	std::memset(objectGlobs.objectTotalLevels, 0, sizeof(objectGlobs.objectTotalLevels));
}

// <LegoRR.exe @00437460>
uint32 __cdecl LegoRR::LegoObject_GetLevelObjectsBuilt(LegoObject_Type objType, LegoObject_ID objID, uint32 objLevel, bool32 currentCount)
{
	uint32 levelsCount = objectGlobs.objectTotalLevels[objType][objID][objLevel];
	if (currentCount) {
		// Subtract objects that have been removed from the total.
		levelsCount -= objectGlobs.objectPrevLevels[objType][objID][objLevel];
	}
	return levelsCount;
}

// <LegoRR.exe @004374a0>
uint32 __cdecl LegoRR::LegoObject_GetPreviousLevelObjectsBuilt(LegoObject_Type objType, LegoObject_ID objID, uint32 objLevel)
{
	uint32 idx = objType;
	idx = idx + idx * 2;
	idx = objID + idx * 4;
	idx = idx + objType * 3;
	idx = idx * 16 + objLevel;
	return ((uint32*)&objectGlobs.objectPrevLevels)[idx];
}

// <LegoRR.exe @004374d0>
void __cdecl LegoRR::LegoObject_IncLevelPathsBuilt(bool32 incCurrent)
{
	if (incCurrent) {
		objectGlobs.objectTotalLevels[LegoObject_Path][0][0]++;
	}
	else {
		objectGlobs.objectPrevLevels[LegoObject_Path][0][0]++;
	}
}

// Removes all route-to references that match the specified object.
// Does nothing if routeToObj is a Boulder type.
// <LegoRR.exe @004374f0>
void __cdecl LegoRR::LegoObject_RemoveRouteToReferences(LegoObject* routeToObj)
{
	if (routeToObj->type != LegoObject_Boulder) {
		LegoObject_RunThroughListsSkipUpgradeParts(LegoObject_Callback_RemoveRouteToReference, routeToObj);
	}
}

// Removes the route-to reference if it matches the specified object.
// DATA: LegoObject* routeToObj
// <LegoRR.exe @00437510>
bool32 __cdecl LegoRR::LegoObject_Callback_RemoveRouteToReference(LegoObject* liveObj, void* pRouteToObj)
{
	const LegoObject* routeToObj = (LegoObject*)pRouteToObj;
	if (liveObj->routeToObject == routeToObj) {
		LegoObject_Route_End(liveObj, false);
		liveObj->routeToObject = nullptr;
	}
	return false;
}

// <LegoRR.exe @00437540>

bool32 __cdecl LegoRR::LegoObject_Remove(LegoObject* deadObj)
{
	objectGlobs.objectPrevLevels[deadObj->type][deadObj->id][deadObj->objLevel]++;

	if (deadObj->flags4 & LIVEOBJ4_DRILLSOUNDPLAYING) {
		SFX_Sound3D_StopSound(deadObj->drillSoundHandle);
	}
	if (deadObj->flags4 & LIVEOBJ4_ENGINESOUNDPLAYING) {
		SFX_Sound3D_StopSound(deadObj->engineSoundHandle);
	}

	LegoObject_RunThroughListsSkipUpgradeParts(reinterpret_cast<LegoObject_RunThroughListsCallback>(Weapon_Callback_RemoveProjectileReference), deadObj);

	if (deadObj->type == LegoObject_RockMonster) {
		AITask_RemoveAttackRockMonsterReferences(deadObj);
	}
	if (deadObj->contMiniTeleportUp != nullptr) {
		Gods98::Container_Remove(deadObj->contMiniTeleportUp);
	}
	if (deadObj->carryingThisObject != nullptr) {
		LegoObject_DropCarriedObject(deadObj->carryingThisObject, false);
	}
	if (deadObj->flags4 & LIVEOBJ4_DOCKOCCUPIED) {
		deadObj->flags4 &= ~LIVEOBJ4_DOCKOCCUPIED;
		if (deadObj->routeToObject != nullptr) {
			deadObj->routeToObject->flags4 &= ~LIVEOBJ4_DOCKOCCUPIED;
		}
	}
	LegoObject_WaterVehicle_Unregister(deadObj);
	if (deadObj->flags4 & LIVEOBJ4_LASERTRACKERMODE) {
		legoGlobs.flags1 &= ~GAME1_LASERTRACKER;
	}
	if (deadObj->flags4 & LIVEOBJ4_ENTRANCEOCCUPIED) {
		LegoObject* routeToObj = deadObj->routeToObject;
		if (routeToObj != nullptr) {
			routeToObj->flags4 &= ~LIVEOBJ4_ENTRANCEOCCUPIED;
		}
		deadObj->routeToObject = nullptr;
	}

	LegoObject_Route_End(deadObj, false);
	LegoObject_DoBuildingsCallback_AttackByBoulder(deadObj);
	LegoObject_DropCarriedObject(deadObj, false);
	AITask_RemoveTargetObjectReferences(deadObj);
	LegoObject_RemoveTeleportDownReference(deadObj);
	Encyclopedia_RemoveCurrentReference(deadObj);

	if ((StatsObject_GetStatsFlags1(deadObj) & STATS1_PROCESSCRYSTAL) ||
		(StatsObject_GetStatsFlags1(deadObj) & STATS1_PROCESSORE))
	{
		AITask_LiveObject_CancelDepositsTo(deadObj);
	}

	Message_RemoveObjectReference(deadObj);
	Info_RemoveObjectReferences(deadObj);
	Bubble_RemoveObjectReferences(deadObj);
	LegoObject_RemoveRouteToReferences(deadObj);
	Lego_RemoveRecordObject(deadObj);

	if (deadObj->type == LegoObject_Vehicle) {
		Vehicle_Remove(deadObj->vehicle);
		Gods98::Mem_Free(deadObj->vehicle);
	}
	else if (deadObj->type == LegoObject_MiniFigure) {
		Creature_Remove(deadObj->miniFigure);
		Gods98::Mem_Free(deadObj->miniFigure);
	}
	else if (deadObj->type == LegoObject_RockMonster) {
		if (StatsObject_GetStatsFlags1(deadObj) & STATS1_FLOCKS) {
			LegoObject_FlocksDestroy(deadObj);
		}
		Creature_Remove(deadObj->rockMonster);
		Gods98::Mem_Free(deadObj->rockMonster);
	}
	else if (deadObj->type == LegoObject_Building) {
		Building_Remove(deadObj->building);
		Gods98::Mem_Free(deadObj->building);
	}
	else if (deadObj->flags3 & LIVEOBJ3_SIMPLEOBJECT) {
		Gods98::Container_Remove(deadObj->other);
	}
	else if (deadObj->type == LegoObject_UpgradePart) {
		Upgrade_Part_Remove(deadObj->upgradePart);
		Gods98::Mem_Free(deadObj->upgradePart);
	}

	deadObj->nextFree = objectGlobs.freeList;
	objectGlobs.freeList = deadObj;
	return false;
}

// <LegoRR.exe @004377b0>
bool32 __cdecl LegoRR::LegoObject_RunThroughListsSkipUpgradeParts(LegoObject_RunThroughListsCallback callback, void* data)
{
	return LegoObject_RunThroughLists(callback, data, true);
}

// <LegoRR.exe @004377d0>

bool32 __cdecl LegoRR::LegoObject_RunThroughLists(LegoObject_RunThroughListsCallback callback, void* data, bool32 skipUpgradeParts)
{
	uint32 list, count, loop;
	LegoObject* item;

	for (list = 0; list < objectGlobs.listCount; list++) {
		if (objectGlobs.listSet[list]) {
			count = 0x00000001 << list;
			for (loop = 0; loop < count; loop++) {
				if (item = &objectGlobs.listSet[list][loop]) {
					if (item->nextFree == item) {
						if (!skipUpgradeParts || !(item->flags3 & LIVEOBJ3_UPGRADEPART)) {
							if (callback(item, data)) return true;
						}
					}
				}
			}
		}
	}
	return false;
}

// <LegoRR.exe @00437880>

void __cdecl LegoRR::LegoObject_SetCustomName(LegoObject* liveObj, OPTIONAL const char* newCustomName)
{
	if (newCustomName != nullptr && *newCustomName != '\0') {
		// Add or Set custom name.
		if (liveObj->customName == nullptr) {

			// Original allocates 11 bytes but writes to index 11 (works due to malloc granularity).
			liveObj->customName = (char*)Gods98::Mem_Alloc(OBJECT_MAXCUSTOMNAMECHARS);

		}

		std::strncpy(liveObj->customName, newCustomName, OBJECT_MAXCUSTOMNAMECHARS);
		liveObj->customName[OBJECT_MAXCUSTOMNAMECHARS] = '\0';
	}
	else {
		// Remove custom name.
		if (liveObj->customName != nullptr) {
			Gods98::Mem_Free(liveObj->customName);
		}
		liveObj->customName = nullptr;
	}
}

// <LegoRR.exe @004378e0>
void __cdecl LegoRR::HiddenObject_RemoveAll(void)
{
	for (uint32 i = 0; i < objectGlobs.hiddenObjectCount; i++) {
		HiddenObject* hiddenObj = &objectGlobs.hiddenObjects[i];
		
		if (hiddenObj->olistDrivingID != nullptr) {
			Gods98::Mem_Free(hiddenObj->olistDrivingID);
		}

		if (hiddenObj->olistID != nullptr) {
			Gods98::Mem_Free(hiddenObj->olistID);
		}
	}
	objectGlobs.hiddenObjectCount = 0;

	memset(objectGlobs.hiddenObjects, 0, 0xc8 * sizeof(uint32));

	NERPsRuntime_ClearHiddenObjectsFound();
}

// <LegoRR.exe @00437940>
void __cdecl LegoRR::HiddenObject_ExposeBlock(const Point2I* blockPos)
{

	// Stock body: no zero-initialised arrays, the rotation is the unsigned rounding ((r & 1) + r) >> 1,
	// the hidden object's own type decides positioning and collecting, and the list entry is
	// replaced after the count is decremented.
	LegoObject* exposedObjs[OBJECT_MAXHIDDENOBJECTS];
	char* exposedOListDrivingIDs[OBJECT_MAXHIDDENOBJECTS];
	char* exposedOListIDs[OBJECT_MAXHIDDENOBJECTS];
	uint32 exposedCount = 0;
	uint32 i, j;
	uint32 shapeCount;
	LegoObject* liveObj;

	for (i = 0; i < objectGlobs.hiddenObjectCount; i++) {
		HiddenObject* hiddenObj = &objectGlobs.hiddenObjects[i];
		if (hiddenObj->blockPos.x == blockPos->x && hiddenObj->blockPos.y == blockPos->y) {
			if (hiddenObj->type == LegoObject_Building) {
				const Point2I* shapePoints = Building_GetShapePoints(&legoGlobs.buildingData[hiddenObj->id], &shapeCount);
				// Two statements: in one expression VC5 folds the two constants into a single multiply.
				real32 turns = hiddenObj->heading * 0.15915494f;
				uint32 rotation = (uint32)(turns * 8.0f);
				rotation = ((rotation & 1) + rotation) >> 1;
				const Point2I* finalShapePoints = SelectPlace_TransformShapePoints(&hiddenObj->blockPos, shapePoints, shapeCount, (Direction)rotation);
				liveObj = Construction_SpawnBuilding(hiddenObj->id, &hiddenObj->blockPos, (Direction)rotation, finalShapePoints, shapeCount, false);
			}
			else {
				liveObj = LegoObject_Create(hiddenObj->model, hiddenObj->type, hiddenObj->id);
			}

			if (liveObj != nullptr) {
				if (hiddenObj->type != LegoObject_Building) {
					LegoObject_SetPositionAndHeading(liveObj, hiddenObj->worldPos.x, hiddenObj->worldPos.y, hiddenObj->heading, true);
				}
				if (hiddenObj->type == LegoObject_PowerCrystal || hiddenObj->type == LegoObject_Ore ||
					hiddenObj->type == LegoObject_Dynamite || hiddenObj->type == LegoObject_Barrier)
				{
					AITask_DoCollect(liveObj, 0.0f);
				}
				liveObj->health = hiddenObj->health;
				if (liveObj->type == LegoObject_MiniFigure) {
					NERPsRuntime_IncHiddenObjectsFound(liveObj->type);
					Info_Send(Info_FoundMinifigure, nullptr, liveObj, nullptr);
				}
				liveObj->flags4 |= LIVEOBJ4_DONTSHOWHELPWINDOW;
				LegoObject_FinishArrival(liveObj);
				if (liveObj->type == LegoObject_ElectricFence) {
					ElectricFence_CreateFence(liveObj);
				}
				exposedObjs[exposedCount] = liveObj;
				exposedOListIDs[exposedCount] = hiddenObj->olistID;
				exposedOListDrivingIDs[exposedCount] = hiddenObj->olistDrivingID;
				exposedCount++;
				hiddenObj->olistID = nullptr;
			}

			objectGlobs.hiddenObjectCount--;
			objectGlobs.hiddenObjects[i] = objectGlobs.hiddenObjects[objectGlobs.hiddenObjectCount];
			i--;
		}
	}

	for (i = 0; i < exposedCount; i++) {
		char* olistDrivingID = exposedOListDrivingIDs[i];
		if (olistDrivingID != nullptr) {
			for (j = 0; j < exposedCount; j++) {
				if (i != j && ::_stricmp(exposedOListIDs[j], olistDrivingID) == 0) {
					LegoObject* driverObj = exposedObjs[i];
					LegoObject* vehicleObj = exposedObjs[j];
					// Stored through the array element: with driverObj-> here VC5 loads flags2 before this store.
					exposedObjs[i]->routeToObject = vehicleObj;
					driverObj->flags2 |= LIVEOBJ2_UNK_4;
					if (StatsObject_GetStatsFlags3(vehicleObj) & STATS3_NEEDSPILOT) {
						LegoObject_TrainMiniFigureInstant(driverObj, ABILITY_FLAG_PILOT);
					}
					else if (StatsObject_GetStatsFlags1(vehicleObj) & STATS1_CROSSWATER) {
						if (StatsObject_GetStatsFlags1(vehicleObj) & STATS1_CROSSLAND) {
							LegoObject_TrainMiniFigureInstant(driverObj, ABILITY_FLAG_PILOT);
						}
						else {
							LegoObject_TrainMiniFigureInstant(driverObj, ABILITY_FLAG_SAILOR);
						}
					}
					else {
						LegoObject_TrainMiniFigureInstant(driverObj, ABILITY_FLAG_DRIVER);
					}
					LegoObject_ClearDockOccupiedFlag(driverObj, vehicleObj);
				}
			}
		}
	}

	for (i = 0; i < exposedCount; i++) {
		if (exposedOListDrivingIDs[i] != nullptr) {
			Gods98::Mem_Free(exposedOListDrivingIDs[i]);
		}
		if (exposedOListIDs[i] != nullptr) {
			Gods98::Mem_Free(exposedOListIDs[i]);
		}
	}

}
// The vanilla body above has a different number of locals; 4 pad symbols keep the later matches in
// this file (1, 2, 3, 5 and 7 lose or change later functions).
VC5_SYMPAD_Y(4, 1142);

// <LegoRR.exe @00437c20>

#pragma inline_depth(0)
void __cdecl LegoRR::HiddenObject_Add(ObjectModel* objModel, LegoObject_Type objType, LegoObject_ID objID, const Point2F* worldPos, real32 heading, real32 health, const char* olistID, const char* olistDrivingID)
{
	uint32 index = objectGlobs.hiddenObjectCount;
	HiddenObject* hiddenObj = &objectGlobs.hiddenObjects[index];
	objectGlobs.hiddenObjectCount = index + 1;

	hiddenObj->worldPos = *worldPos;
	hiddenObj->heading = heading;
	hiddenObj->model = objModel;
	hiddenObj->type = objType;
	hiddenObj->id = objID;
	hiddenObj->health = health;

	if (olistID != nullptr) {
		hiddenObj->olistID = Gods98::Util_StrCpy(olistID);
	}

	if (olistDrivingID != nullptr) {
		hiddenObj->olistDrivingID = Gods98::Util_StrCpy(olistDrivingID);
	}

	Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), worldPos->x, worldPos->y, &hiddenObj->blockPos.x, &hiddenObj->blockPos.y);

}
#pragma inline_depth()

// <LegoRR.exe @00437cc0>
bool32 __cdecl LegoRR::LegoObject_CanShootObject(LegoObject* liveObj)
{
	const StatsFlags2 sflags2 = StatsObject_GetStatsFlags2(liveObj);
	if (sflags2 & STATS2_CANBESHOTAT) {
		if (liveObj->health > StatsObject_GetPainThreshold(liveObj)) {
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @00437d00>
LegoRR::LegoObject* __cdecl LegoRR::LegoObject_Create(ObjectModel* objModel, LegoObject_Type objType, LegoObject_ID objID)
{
	LegoObject* liveObj = LegoObject_Create_internal();
	if (liveObj) {
	liveObj->type = objType;
	liveObj->id = objID;
	liveObj->flags3 = LIVEOBJ3_NONE;
	liveObj->health = 100.0f;
	liveObj->energy = 100.0f;

	Gods98::Container_EnableSoundTriggers(false);
	const bool32 isSoundOn = SFX_IsSoundOn();
	SFX_SetSoundOn(false, false);

	if (liveObj->type == LegoObject_Vehicle) {
		VehicleModel* srcVehicleModel = (VehicleModel*)objModel;
		liveObj->vehicle = (VehicleModel*)Gods98::Mem_Alloc(sizeof(VehicleModel));
		Vehicle_Clone(srcVehicleModel, liveObj->vehicle);
		Vehicle_SetOwnerObject(liveObj->vehicle, liveObj);
		liveObj->carryNullFrames = Vehicle_GetCarryNullFrames(liveObj->vehicle);
		Vehicle_SetUpgradeLevel(liveObj->vehicle, 0);
		liveObj->abilityFlags = ABILITY_FLAG_SCANNER;
		liveObj->flags3 |= (LIVEOBJ3_CANFIRSTPERSON|LIVEOBJ3_CANYESSIR|LIVEOBJ3_CANSELECT|
							LIVEOBJ3_CENTERBLOCKIDLE|LIVEOBJ3_CANDAMAGE|LIVEOBJ3_AITASK_UNK_400000);
		StatsObject_SetObjectLevel(liveObj, 0);
		if (srcVehicleModel->drillNullName != nullptr) {
			liveObj->flags3 |= LIVEOBJ3_CANDIG;
		}
		if (srcVehicleModel->carryNullName != nullptr) {
			liveObj->flags3 |= LIVEOBJ3_CANCARRY;
			const StatsFlags1 sflags1 = StatsObject_GetStatsFlags1(liveObj);
			if (sflags1 & STATS1_CROSSLAND) {
				liveObj->flags3 |= LIVEOBJ3_CANPICKUP;
			}
		}
	}
	else if (liveObj->type == LegoObject_MiniFigure) {
		CreatureModel* srcCreatureModel = (CreatureModel*)objModel;
		liveObj->miniFigure = (CreatureModel*)Gods98::Mem_Alloc(sizeof(CreatureModel));
		Creature_Clone(srcCreatureModel, liveObj->miniFigure);
		Creature_SetOwnerObject(liveObj->miniFigure, liveObj);
		liveObj->carryNullFrames = Creature_GetCarryNullFrames(liveObj->miniFigure);
		liveObj->flags3 |= (LIVEOBJ3_UNK_1|LIVEOBJ3_CANREINFORCE|LIVEOBJ3_CANFIRSTPERSON|
							LIVEOBJ3_CANCARRY|LIVEOBJ3_CANPICKUP|LIVEOBJ3_CANYESSIR|
							LIVEOBJ3_CANSELECT|LIVEOBJ3_CANDAMAGE|LIVEOBJ3_AITASK_UNK_400000);
		if (srcCreatureModel->drillNullName != nullptr) {
			liveObj->flags3 |= LIVEOBJ3_CANDIG;
		}
		StatsObject_SetObjectLevel(liveObj, 0);
		liveObj->flags3 |= LIVEOBJ3_CANDYNAMITE;
		LegoObject_MiniFigure_EquipTool(liveObj, LegoObject_ToolType_Drill);
	}
	else if (liveObj->type == LegoObject_RockMonster) {
		CreatureModel* srcCreatureModel = (CreatureModel*)objModel;
		liveObj->rockMonster = (CreatureModel*)Gods98::Mem_Alloc(sizeof(CreatureModel));
		Creature_Clone(srcCreatureModel, liveObj->rockMonster);
		Creature_SetOwnerObject(liveObj->rockMonster, liveObj);
		liveObj->carryNullFrames = Creature_GetCarryNullFrames(liveObj->rockMonster);
		liveObj->flags3 |= (LIVEOBJ3_UNK_200|LIVEOBJ3_CANDAMAGE|LIVEOBJ3_AITASK_UNK_400000|LIVEOBJ3_MONSTER_UNK_8000000);
		if (srcCreatureModel->drillNullName != nullptr) {
			liveObj->flags3 |= LIVEOBJ3_CANDIG;
		}
		StatsObject_SetObjectLevel(liveObj, 0);
		StatsFlags1 sflags1 = StatsObject_GetStatsFlags1(liveObj);
		if (sflags1 & STATS1_FLOCKS) {
			LegoObject_Flocks_Initialise(liveObj);
			sflags1 = StatsObject_GetStatsFlags1(liveObj);
			if (!(sflags1 & STATS1_FLOCKS_DEBUG)) {
				LegoObject_Hide(liveObj, true);
				liveObj->flags3 &= ~LIVEOBJ3_CANSELECT;
			}
		}
		else {
			liveObj->flocks = nullptr;
		}
		if (LegoObject_CanShootObject(liveObj)) {
			AITask_DoAttackRockMonster_Target(liveObj);
		}
		liveObj->flags3 |= LIVEOBJ3_POWEROFF;
	}
	else if (liveObj->type == LegoObject_Building) {
		BuildingModel* srcBuildingModel = (BuildingModel*)objModel;
		liveObj->building = (BuildingModel*)Gods98::Mem_Alloc(sizeof(BuildingModel));
		Building_Clone(srcBuildingModel, liveObj->building);
		Building_SetOwnerObject(liveObj->building, liveObj);
		liveObj->carryNullFrames = Building_GetCarryNullFrames(liveObj->building);
		liveObj->flags3 |= (LIVEOBJ3_CANSELECT|LIVEOBJ3_CANDAMAGE);
		Building_SetUpgradeLevel(liveObj->building, 0);
		StatsObject_SetObjectLevel(liveObj, 0);
		StatsFlags1 sflags1 = StatsObject_GetStatsFlags1(liveObj);
		if (sflags1 & STATS1_SMALLTELEPORTER) {
			legoGlobs.placeDestSmallTeleporter = liveObj;
		}
		sflags1 = StatsObject_GetStatsFlags1(liveObj);
		if (sflags1 & STATS1_BIGTELEPORTER) {
			legoGlobs.placeDestBigTeleporter = liveObj;
		}
		sflags1 = StatsObject_GetStatsFlags1(liveObj);
		if (sflags1 & STATS1_WATERTELEPORTER) {
			legoGlobs.placeDestWaterTeleporter = liveObj;
		}
		StatsObject_GetStatsFlags1(liveObj);
		sflags1 = StatsObject_GetStatsFlags1(liveObj);
		if (sflags1 & STATS1_SNAXULIKE) {
			AITask_DoGotoEat(liveObj);
		}
		AITask_DoRepair(liveObj);
		liveObj->abilityFlags = ABILITY_FLAG_SCANNER;
		LegoObject_RequestPowerGridUpdate();
	}
	else if (liveObj->type == LegoObject_UpgradePart) {
		liveObj->upgradePart = (Upgrade_PartModel*)Gods98::Mem_Alloc(sizeof(Upgrade_PartModel));
		Upgrade_Part_Clone((Upgrade_PartModel*)objModel, liveObj->upgradePart);
		liveObj->stats = &c_ObjectStats_Upgrade;
		liveObj->flags3 |= LIVEOBJ3_UPGRADEPART;
	}
	else {
		liveObj->other = Gods98::Container_Clone((Gods98::Container*)objModel);
		Gods98::Container_SetUserData(liveObj->other, liveObj);
		liveObj->flags3 |= LIVEOBJ3_SIMPLEOBJECT;
		if (liveObj->type == LegoObject_ElectricFence) {
			liveObj->flags3 |= (LIVEOBJ3_CANDAMAGE|LIVEOBJ3_CANSELECT);
		}
		if (liveObj->type == LegoObject_Ore || liveObj->type == LegoObject_PowerCrystal) {
			liveObj->flags3 |= (LIVEOBJ3_ALLOWCULLING_UNK|LIVEOBJ3_CANSELECT);
		}
		else if (liveObj->type == LegoObject_Dynamite || liveObj->type == LegoObject_OohScary) {
			liveObj->flags3 |= LIVEOBJ3_CANDAMAGE;
		}
		LegoObject_SetCrystalPoweredColour(liveObj, true);
		switch (liveObj->type) {
		case LegoObject_Dynamite:
			liveObj->stats = &c_ObjectStats_Dynamite;
			break;
		case LegoObject_Barrier:
			liveObj->stats = &c_ObjectStats_Barrier;
			break;
		default:
			StatsObject_SetObjectLevel(liveObj, 0);
			break;
		case LegoObject_SpiderWeb:
		case LegoObject_OohScary:
		case LegoObject_ElectricFenceStud:
		case LegoObject_Pusher:
		case LegoObject_Freezer:
		case LegoObject_IceCube:
		case LegoObject_LaserShot:
			liveObj->stats = &c_ObjectStats_Other;
			break;
		}
	}

	liveObj->activityName2 = objectGlobs.activityName[Activity_Stand];
	liveObj->activityName1 = objectGlobs.activityName[Activity_TurnLeft];
	if (LegoObject_UpdateActivityChange(liveObj)) {
		liveObj->flags3 |= LIVEOBJ3_CANTURN;
	}
	liveObj->activityName1 = objectGlobs.activityName[Activity_Gather];
	if (LegoObject_UpdateActivityChange(liveObj)) {
		liveObj->flags3 |= LIVEOBJ3_CANGATHER;
	}
	liveObj->activityName1 = objectGlobs.activityName[Activity_RouteRubble];
	if (LegoObject_UpdateActivityChange(liveObj)) {
		liveObj->flags3 |= LIVEOBJ3_CANROUTERUBBLE;
	}
	liveObj->activityName1 = objectGlobs.activityName[Activity_Stand];
	LegoObject_UpdateActivityChange(liveObj);

	AITask_LiveObject_FinishAnimationWait(liveObj);

	Gods98::Container_EnableSoundTriggers(true);
	if (isSoundOn) SFX_SetSoundOn(true, false);

	LegoObject_UpdatePowerConsumption(liveObj);

	objectGlobs.objectTotalLevels[liveObj->type][liveObj->id][0] =
		objectGlobs.objectTotalLevels[liveObj->type][liveObj->id][0] + 1;

	const StatsFlags2 sflags2 = StatsObject_GetStatsFlags2(liveObj);
	if (sflags2 & STATS2_UNSELECTABLE) {
		liveObj->flags3 &= ~LIVEOBJ3_CANSELECT;
	}

	return liveObj;
	}
	return nullptr;
}

// <LegoRR.exe @004382c0>

LegoRR::LegoObject* __cdecl LegoRR::LegoObject_Create_internal(void)
{
	if (objectGlobs.freeList == nullptr)
		LegoObject_AddList();

	LegoObject* newLiveObj = objectGlobs.freeList;
	objectGlobs.freeList = newLiveObj->nextFree;
	std::memset(newLiveObj, 0, sizeof(LegoObject));
	newLiveObj->nextFree = newLiveObj;

	newLiveObj->targetBlockPos.y = -1.0f;
	newLiveObj->targetBlockPos.x = -1.0f;

	return newLiveObj;
}

// <LegoRR.exe @00438310>

void __cdecl LegoRR::LegoObject_AddList(void)
{
	LegoObject* list;
	uint32 loop, count;

	count = 0x00000001 << objectGlobs.listCount;

	if ((list = objectGlobs.listSet[objectGlobs.listCount] = (LegoObject*)Gods98::Mem_Alloc(sizeof(LegoObject) * count)) != nullptr) {

		objectGlobs.listCount++;

		for (loop = 1; loop < count; loop++) {

			list[loop - 1].nextFree = &list[loop];
		}
		list[count - 1].nextFree = objectGlobs.freeList;
		objectGlobs.freeList = list;
	}
}

// <LegoRR.exe @00438390>
uint32 __cdecl LegoRR::LegoObject_GetNumBuildingsTeleported(void)
{
	return objectGlobs.BuildingsTeleported;
}

// <LegoRR.exe @004383a0>
void __cdecl LegoRR::LegoObject_SetNumBuildingsTeleported(uint32 numTeleported)
{
	objectGlobs.BuildingsTeleported = numTeleported;
}

// <LegoRR.exe @004383b0>

void __cdecl LegoRR::LegoObject_SetCrystalPoweredColour(LegoObject* liveObj, bool32 powered)
{
	if (liveObj->type == LegoObject_PowerCrystal) {
		real32 r, g, b;
		if (powered)
		{
			r = legoGlobs.PowerCrystalRGB.r;
			g = legoGlobs.PowerCrystalRGB.g;
			b = legoGlobs.PowerCrystalRGB.b;
		}
		else
		{
			r = legoGlobs.UnpoweredCrystalRGB.r;
			g = legoGlobs.UnpoweredCrystalRGB.g;
			b = legoGlobs.UnpoweredCrystalRGB.b;
		}

		for (uint32 groupID = 0; groupID < Gods98::Container_Mesh_GetGroupCount(liveObj->other); groupID++) {

			Gods98::Container_Mesh_SetColourAlpha(liveObj->other, groupID, r, g, b, 1.0f);
			Gods98::Container_Mesh_SetEmissive(liveObj->other, groupID, r, g, b);
		}
	}
}

// <LegoRR.exe @00438460>
void __cdecl LegoRR::LegoObject_FinishArrival(LegoObject* liveObj)
{
	if (liveObj->type == LegoObject_Building) {
		LegoObject_UpdateActivityChange(liveObj);

		liveObj->flags3 |= LIVEOBJ3_CANCARRY; // Temporarily set flag, not sure if other cases unset it.

		if (StatsObject_GetStatsFlags1(liveObj) & STATS1_STOREOBJECTS) {
			AITask_LiveObject_QueueStorageAndRetryRequests(liveObj);
		}
		else if (StatsObject_GetStatsFlags1(liveObj) & STATS1_PROCESSORE) {
			AITask_DoDeposit_ObjectType(liveObj, LegoObject_Ore, (LegoObject_ID)0, 0);
		}
		else if (StatsObject_GetStatsFlags1(liveObj) & STATS1_PROCESSCRYSTAL) {
			AITask_DoDeposit_ObjectType(liveObj, LegoObject_PowerCrystal, (LegoObject_ID)0, 0);
		}
		else {
			liveObj->flags3 &= ~LIVEOBJ3_CANCARRY; // Unset temporary flag.
		}

		LegoObject_RequestPowerGridUpdate();
		liveObj->flags4 |= LIVEOBJ4_UNK_200000;
	}
	else if (liveObj->type == LegoObject_Vehicle) {
		Vehicle_HideWheels(liveObj->vehicle, false);
	}

	if (liveObj->type == LegoObject_MiniFigure || liveObj->type == LegoObject_Vehicle) {
		LegoObject_RemoveTeleportDownReference(liveObj);
	}

	HelpWindow_RecallDependencies(liveObj->type, liveObj->id, 0, (liveObj->flags4 & LIVEOBJ4_DONTSHOWHELPWINDOW));

	if (liveObj->type == LegoObject_Building) {
		objectGlobs.BuildingsTeleported++;
	}
	if (liveObj->type == LegoObject_MiniFigure || liveObj->type == LegoObject_Vehicle) {
		AITask_DoAttackObject(liveObj);
	}
	if (liveObj->type == LegoObject_Vehicle || liveObj->type == LegoObject_Building) {
		liveObj->flags4 |= LIVEOBJ4_UNK_40000;
	}
}

// <LegoRR.exe @00438580>
void __cdecl LegoRR::LegoObject_SetPowerOn(LegoObject* liveObj, bool32 on)
{
	if (on) {
		liveObj->flags3 &= ~LIVEOBJ3_POWEROFF;
	} else {
		liveObj->flags3 |= LIVEOBJ3_POWEROFF;
	}
	/// TODO: Can we choose to skip this when the flag is unchanged?
	LegoObject_RequestPowerGridUpdate();
}

// <LegoRR.exe @004385b0>
bool32 __cdecl LegoRR::LegoObject_IsActive(LegoObject* liveObj, bool32 ignoreUnpowered)
{
	uint32 flags1 = liveObj->flags1;
	
	if ((((((flags1 & (LIVEOBJ1_TELEPORTINGUP | LIVEOBJ1_TELEPORTINGDOWN | LIVEOBJ1_CRUMBLING | LIVEOBJ1_EXPANDING)) == LIVEOBJ1_NONE) &&
	       ((liveObj->flags2 & LIVEOBJ2_GETTINGSERVICED) == LIVEOBJ2_NONE)) &&
	      (liveObj->health >= 0.0f)) &&
	     ((flags1 & LIVEOBJ1_ENTERING_WALLHOLE) == LIVEOBJ1_NONE)) &&
	    ((ignoreUnpowered != 0 ||
	     (((liveObj->flags3 & LIVEOBJ3_HASPOWER) != LIVEOBJ3_NONE &&
	      ((liveObj->flags3 & LIVEOBJ3_POWEROFF) == LIVEOBJ3_NONE))))))
	{
		return true;
	}
	return false;
}

// <LegoRR.exe @00438610>
LegoRR::LegoObject* __cdecl LegoRR::LegoObject_CreateInWorld(ObjectModel* objModel, LegoObject_Type objType, LegoObject_ID objID, uint32 objLevel, real32 xPos, real32 yPos, real32 heading)
{
	LegoObject* liveObj = LegoObject_Create(objModel, objType, objID);
	if (liveObj != nullptr) {
		LegoObject_SetPositionAndHeading(liveObj, xPos, yPos, heading, true);
		if (liveObj->type == LegoObject_PowerCrystal || liveObj->type == LegoObject_Ore) {
			LegoObject_SetLevel(liveObj, objLevel);
		}
		return liveObj;
	}
	return nullptr;
}

// <LegoRR.exe @00438670>
LegoRR::LegoObject* __cdecl LegoRR::LegoObject_FindPoweredBuildingAtBlockPos(const Point2I* blockPos)
{
	SearchObjectBlockXY_c search;

	search.resultObj = nullptr;
	search.bx = blockPos->x;
	search.by = blockPos->y;

	LegoObject_RunThroughListsSkipUpgradeParts(LegoObject_Callback_FindPoweredBuildingAtBlockPos, &search);
	return search.resultObj;
}

// DATA: SearchObjectBlockXY_c* search
// <LegoRR.exe @004386b0>
bool32 __cdecl LegoRR::LegoObject_Callback_FindPoweredBuildingAtBlockPos(LegoObject* liveObj, void* pSearch)
{
	SearchObjectBlockXY_c* search = (SearchObjectBlockXY_c*)pSearch;

	if (liveObj->type == LegoObject_Building) {
		const StatsFlags2 sflags2 = StatsObject_GetStatsFlags2(liveObj);
		if (sflags2 & STATS2_GENERATEPOWER) {
			if (LegoObject_IsActive(liveObj, false)) {
				Point2I blockPos;
				LegoObject_GetBlockPos(liveObj, &blockPos.x, &blockPos.y);
				if (blockPos.x == search->bx && blockPos.y == search->by) {
					search->resultObj = liveObj;
					return true;
				}
			}
		}
	}
	return false;
}

// <LegoRR.exe @00438720>
/// Spend crystals from the power grid. On a NoDrain level the cost is waived;
/// if there aren't enough crystals the player is told (Info_NoPower).
bool32 __cdecl LegoRR::LegoObject_AddThisDrainedCrystals(LegoObject* liveObj, sint32 crystalDrainedAmount)
{
	if (legoGlobs.currLevel->NoDrain != 0) {
		crystalDrainedAmount = 0;
	}
	const sint32 count = Level_GetCrystalCount(false);
	if (count >= crystalDrainedAmount) {
		Level_AddCrystalsDrained(crystalDrainedAmount);
		return true;
	}
	Info_Send(Info_NoPower, nullptr, liveObj, nullptr);
	return false;
}
// <LegoRR.exe @00438770>
/// Can this building be upgraded, and what would it cost? Returns false when
/// there is no further level, or when neither ore nor studs can pay for it.
/// `oreCost` is set to 0 when ore covers the whole cost, otherwise to the studs
/// amount that can pay instead.
bool32 __cdecl LegoRR::LegoObject_GetBuildingUpgradeCost(LegoObject* liveObj, OPTIONAL OUT uint32* oreCost)
{
	uint32 levels;
	uint32 oreCount;

	levels = Stats_GetLevels(liveObj->type, liveObj->id);
	if (liveObj->objLevel + 1 < levels) {
		oreCount = Level_GetOreCount(false);
		if (oreCount >= (uint32)legoGlobs.BuildingUpgradeCostOre) {
			if (oreCost != nullptr) {
				*oreCost = 0;
				return true;
			}
		}
		else {
			oreCount = Level_GetOreCount(true);
			if (oreCount < (uint32)legoGlobs.BuildingUpgradeCostStuds) {
				return false;
			}
			if (oreCost != nullptr) {
				*oreCost = (uint32)legoGlobs.BuildingUpgradeCostStuds;
			}
		}
		return true;
	}
	return false;
}
// <LegoRR.exe @004387f0>
/// Apply a building upgrade: pay for it, bump the building/object level, spawn
/// the upgrade effect, and refresh the dependency/help data.
void __cdecl LegoRR::LegoObject_UpgradeBuilding(LegoObject* liveObj)
{
	if (liveObj->type != LegoObject_Building) {
		return;
	}

	uint32 oreCost;
	if (!LegoObject_GetBuildingUpgradeCost(liveObj, &oreCost)) {
		return;
	}

	// A cost of 0 means the building had enough ore; in that case the standard
	// ore amount is spent. Otherwise the reported (studs) amount is used.
	uint32 amount = oreCost;
	if (oreCost == 0) {
		amount = (uint32)legoGlobs.BuildingUpgradeCostOre;
	}
	Level_SubtractOreStored((oreCost != 0), amount);

	liveObj->elapsedTime2 = 0.0f;
	Building_SetUpgradeLevel(liveObj->building, liveObj->objLevel + 1);
	StatsObject_SetObjectLevel(liveObj, liveObj->objLevel + 1);

	Vector3F spawnEffectPos;
	Gods98::Container_GetPosition(LegoObject_GetActivityContainer(liveObj), nullptr, &spawnEffectPos);
	Effect_Spawn_Particle(MISCOBJECT_UPGRADEEFFECT, &spawnEffectPos, nullptr);
	HelpWindow_RecallDependencies(liveObj->type, liveObj->id, liveObj->objLevel, false);
}
VC5_SYMPAD_Y(9, 20002);
// <LegoRR.exe @00438960>
/// Find the nearest Docks (and optionally, with `rejectFlagged`, a powered building
/// too) to the given object.
undefined4 __cdecl LegoRR::LegoObject_FindNearestPoweredBuilding(LegoObject* opt_liveObj, bool32 rejectFlagged)
{

	SearchObjectFind_c search;
	// The volatile self-read keeps rejectFlagged live across the init stores (stock's first load), which lowers its
	// register priority so the zero constant gets eax; routing the flags temporary through rejectFlagged puts it in
	// the same ecx web, which fixes the lea registers at the end.
	rejectFlagged = *(volatile uint32*)&rejectFlagged;
	search.resultObj = nullptr;
	search.x = 0.0f;
	search.y = 0.0f;
	search.maxDistance = 10000.0f;
	search.flags = SEARCHOBJ_FLAG_POWEREDBUILDING;
	search.objType = (LegoObject_Type)0;
	search.objID = (LegoObject_ID)0;
	search.objLevel = 0;
	search.abilityFlags = 0;

	if (rejectFlagged != 0) {
		rejectFlagged = *(volatile uint32*)&search.flags;
		search.flags = (SearchObjectFindFlags)(rejectFlagged | 0x4000);
	}
	if (opt_liveObj != nullptr) {
		LegoObject_GetPosition(opt_liveObj, &search.x, &search.y);
	}
	LegoObject_RunThroughListsSkipUpgradeParts(
		(LegoObject_RunThroughListsCallback)LegoObject_Callback_SearchFind, &search);
	return (undefined4)search.resultObj;

}
// <LegoRR.exe @004389e0>
/// Find the nearest Docks; `activeOnly` also ignores unpowered objects.
undefined4 __cdecl LegoRR::LegoObject_FindNearestDocks(LegoObject* liveObj, bool32 activeOnly)
{
	SearchObjectFind_c search;
	search.resultObj = nullptr;
	search.x = 0.0f;
	search.y = 0.0f;
	search.maxDistance = 10000.0f;
	search.flags = SEARCHOBJ_FLAG_DOCKS;
	search.objType = (LegoObject_Type)0;
	search.objID = (LegoObject_ID)0;
	search.objLevel = 0;
	search.abilityFlags = 0;

	LegoObject_GetPosition(liveObj, &search.x, &search.y);
	if (activeOnly != 0) {
		search.flags = (SearchObjectFindFlags)(search.flags | SEARCHOBJ_FLAG_ACTIVE);
	}
	LegoObject_RunThroughListsSkipUpgradeParts(
		(LegoObject_RunThroughListsCallback)LegoObject_Callback_SearchFind, &search);
	return (undefined4)search.resultObj;
}
// <LegoRR.exe @00438a60>
/// Find the nearest store able to spawn the given object type/id/level near a
/// block (search origin = that block's world position).
LegoRR::LegoObject* __cdecl LegoRR::LegoObject_FindStoreForObject(const Point2I* blockPos, LegoObject_Type objType, LegoObject_ID objID, uint32 objLevel)
{
	SearchObjectFind_c search;
	search.resultObj = nullptr;
	search.x = 0.0f;
	search.y = 0.0f;
	search.maxDistance = 10000.0f;
	search.flags = SEARCHOBJ_FLAG_STOREOBJECTS;
	search.objType = objType;
	search.objID = objID;
	search.objLevel = objLevel;
	search.abilityFlags = 0;

	Map3D_BlockToWorldPos(LegoRR::noinline(Lego_GetMap)(), blockPos->x, blockPos->y, &search.x, &search.y);
	LegoObject_RunThroughListsSkipUpgradeParts(
		(LegoObject_RunThroughListsCallback)LegoObject_Callback_SearchFind, &search);
	return search.resultObj;
}
// <LegoRR.exe @00438ae0>
/// Find the nearest building that processes the given resource (ore or crystal),
/// measured from `liveObj` if given, else from `blockPos`.
LegoRR::LegoObject* __cdecl LegoRR::LegoObject_FindResourceProcessingBuilding(LegoObject* liveObj, const Point2I* blockPos, LegoObject_Type objType, uint32 objLevel)
{
	SearchObjectFind_c search;
	search.resultObj = nullptr;
	search.x = 0.0f;
	search.y = 0.0f;
	search.maxDistance = 10000.0f;
	search.flags = SEARCHOBJ_FLAG_PROCESSOR;
	search.objType = objType;
	search.objID = 0;
	search.objLevel = objLevel;
	search.abilityFlags = 0;

	if (liveObj != nullptr) {
		LegoObject_GetPosition(liveObj, &search.x, &search.y);
	}
	else {
		Map3D_BlockToWorldPos(LegoRR::noinline(Lego_GetMap)(), blockPos->x, blockPos->y, &search.x, &search.y);
	}
	LegoObject_RunThroughListsSkipUpgradeParts(
		(LegoObject_RunThroughListsCallback)LegoObject_Callback_SearchFind, &search);
	return search.resultObj;
}
// <LegoRR.exe: no separate copy>
/// Generic criteria search from an object's position, with the criteria bits
/// supplied by the caller.
undefined4 __cdecl LegoRR::LegoObject_SearchNearest(LegoObject* liveObj, undefined4 flags)
{
	SearchObjectFind_c search;
	search.resultObj = nullptr;
	search.x = 0.0f;
	search.y = 0.0f;
	search.maxDistance = 10000.0f;
	search.flags = (SearchObjectFindFlags)flags;
	search.objType = 0;
	search.objID = 0;
	search.objLevel = 0;
	search.abilityFlags = 0;

	LegoObject_GetPosition(liveObj, &search.x, &search.y);
	LegoObject_RunThroughListsSkipUpgradeParts(
		(LegoObject_RunThroughListsCallback)LegoObject_Callback_SearchFind, &search);
	return (undefined4)search.resultObj;
}
// <LegoRR.exe @00438bf0>
/// Find the nearest small teleporter or plain building (used by vehicle AI).
undefined4 __cdecl LegoRR::LegoObject_FindNearestTeleporterOrBuilding(LegoObject* liveObj)
{
	SearchObjectFind_c search;
	search.resultObj = nullptr;
	search.x = 0.0f;
	search.y = 0.0f;
	search.maxDistance = 10000.0f;
	search.flags = (SearchObjectFindFlags)0x80;
	search.objType = 0;
	search.objID = 0;
	search.objLevel = 0;
	search.abilityFlags = 0;

	LegoObject_GetPosition(liveObj, &search.x, &search.y);
	LegoObject_RunThroughListsSkipUpgradeParts(
		(LegoObject_RunThroughListsCallback)LegoObject_Callback_SearchFind, &search);
	return (undefined4)search.resultObj;
}
// <LegoRR.exe @00438c60>
/// Find the nearest building that serves snacks.
LegoRR::LegoObject* __cdecl LegoRR::LegoObject_FindSnackServingBuilding(LegoObject* liveObj)
{
	SearchObjectFind_c search;
	search.resultObj = nullptr;
	search.x = 0.0f;
	search.y = 0.0f;
	search.maxDistance = 10000.0f;
	search.flags = SEARCHOBJ_FLAG_SNACK;
	search.objType = 0;
	search.objID = 0;
	search.objLevel = 0;
	search.abilityFlags = 0;

	LegoObject_GetPosition(liveObj, &search.x, &search.y);
	LegoObject_RunThroughListsSkipUpgradeParts(
		(LegoObject_RunThroughListsCallback)LegoObject_Callback_SearchFind, &search);
	return search.resultObj;
}
// <LegoRR.exe @00438cd0>
/// Find the nearest big teleporter to a world position.
LegoRR::LegoObject* __cdecl LegoRR::LegoObject_FindBigTeleporter(const Point2F* worldPos)
{
	SearchObjectFind_c search;
	search.resultObj = nullptr;
	search.x = worldPos->x;
	search.y = worldPos->y;
	search.maxDistance = 10000.0f;
	search.flags = SEARCHOBJ_FLAG_BIGTELEPORTER;
	search.objType = 0;
	search.objID = 0;
	search.objLevel = 0;
	search.abilityFlags = 0;

	LegoObject_RunThroughListsSkipUpgradeParts(
		(LegoObject_RunThroughListsCallback)LegoObject_Callback_SearchFind, &search);
	return search.resultObj;
}
// <LegoRR.exe @00438d30>
/// Find the nearest small teleporter to a world position.
LegoRR::LegoObject* __cdecl LegoRR::LegoObject_FindSmallTeleporter(const Point2F* worldPos)
{
	SearchObjectFind_c search;
	search.resultObj = nullptr;
	search.x = worldPos->x;
	search.y = worldPos->y;
	search.maxDistance = 10000.0f;
	search.flags = SEARCHOBJ_FLAG_SMALLTELEPORTER;
	search.objType = 0;
	search.objID = 0;
	search.objLevel = 0;
	search.abilityFlags = 0;

	LegoObject_RunThroughListsSkipUpgradeParts(
		(LegoObject_RunThroughListsCallback)LegoObject_Callback_SearchFind, &search);
	return search.resultObj;
}
// <LegoRR.exe @00438d90>
/// Find the nearest water teleporter to a world position.
LegoRR::LegoObject* __cdecl LegoRR::LegoObject_FindWaterTeleporter(const Point2F* worldPos)
{
	SearchObjectFind_c search;
	search.resultObj = nullptr;
	search.x = worldPos->x;
	search.y = worldPos->y;
	search.maxDistance = 10000.0f;
	search.flags = SEARCHOBJ_FLAG_WATERTELEPORTER;
	search.objType = 0;
	search.objID = 0;
	search.objLevel = 0;
	search.abilityFlags = 0;

	LegoObject_RunThroughListsSkipUpgradeParts(
		(LegoObject_RunThroughListsCallback)LegoObject_Callback_SearchFind, &search);
	return search.resultObj;
}
// <LegoRR.exe @00438df0>
/// Find the building occupying a world position (search radius 10000, flag 0x8 only).
LegoRR::LegoObject* __cdecl LegoRR::Level_GetBuildingAtPosition(const Point2F* worldPos)
{
	SearchObjectFind_c search;
	search.resultObj = nullptr;
	search.x = worldPos->x;
	search.y = worldPos->y;
	search.maxDistance = 10000.0f;
	search.flags = SEARCHOBJ_FLAG_TOOLSTORE; // 0x8
	search.objType = (LegoObject_Type)0;
	search.objID = (LegoObject_ID)0;
	search.objLevel = 0;
	search.abilityFlags = (LegoObject_AbilityFlags)0;
	LegoObject_RunThroughListsSkipUpgradeParts(
		reinterpret_cast<LegoObject_RunThroughListsCallback>(LegoObject_Callback_SearchFind), &search);
	return search.resultObj;
}

// <LegoRR.exe @00438e50>
/// Find the nearest building that trains the given ability, optionally measured
/// from an explicit world position (else from the object).
undefined4 __cdecl LegoRR::LegoObject_FindTrainingBuilding(LegoObject* liveObj, const Point2F* worldPos, LegoObject_AbilityFlags abilityFlags)
{
	SearchObjectFind_c search;
	
	search.resultObj = nullptr;
	search.x = 0.0f;
	search.y = 0.0f;
	search.maxDistance = 10000.0f;
	search.flags = SEARCHOBJ_FLAG_TRAINING;
	search.objType = 0;
	search.objID = 0;
	search.objLevel = 0;
	search.abilityFlags = abilityFlags;

	if (worldPos != nullptr) {
		search.x = worldPos->x;
		search.y = worldPos->y;
	}
	if (liveObj != nullptr) {
		LegoObject_GetPosition(liveObj, &search.x, &search.y);
	}
	LegoObject_RunThroughListsSkipUpgradeParts(
		(LegoObject_RunThroughListsCallback)LegoObject_Callback_SearchFind, &search);
	return (undefined4)search.resultObj;
}
// <LegoRR.exe @00438ed0>
/// Can this building train the given ability? (Each training type is a stats flag.)
bool32 __cdecl LegoRR::LegoObject_HasTraining(LegoObject* liveObj, LegoObject_AbilityFlags abilityFlags)
{
	StatsFlags2 sflags2;

	sflags2 = StatsObject_GetStatsFlags2(liveObj);
	if ((sflags2 & STATS2_TRAINPILOT) == STATS2_NONE || abilityFlags != ABILITY_FLAG_PILOT) {
		sflags2 = StatsObject_GetStatsFlags2(liveObj);
		if ((sflags2 & STATS2_TRAINSAILOR) == STATS2_NONE || abilityFlags != ABILITY_FLAG_SAILOR) {
			sflags2 = StatsObject_GetStatsFlags2(liveObj);
			if ((sflags2 & STATS2_TRAINDRIVER) == STATS2_NONE || abilityFlags != ABILITY_FLAG_DRIVER) {
				sflags2 = StatsObject_GetStatsFlags2(liveObj);
				if ((sflags2 & STATS2_TRAINDYNAMITE) == STATS2_NONE || abilityFlags != ABILITY_FLAG_DYNAMITE) {
					sflags2 = StatsObject_GetStatsFlags2(liveObj);
					if ((sflags2 & STATS2_TRAINREPAIR) == STATS2_NONE || abilityFlags != ABILITY_FLAG_REPAIR) {
						sflags2 = StatsObject_GetStatsFlags2(liveObj);
						if ((sflags2 & STATS2_TRAINSCANNER) == STATS2_NONE || abilityFlags != ABILITY_FLAG_SCANNER) {
							return false;
						}
					}
				}
			}
		}
	}
	return true;
}
// <LegoRR.exe @00438f60>
/// Is this object the level's "Docks" building (looked up by name)?
bool32 __cdecl LegoRR::LegoObject_IsDocksBuilding(LegoObject* liveObj)
{
	LegoObject_Type objType;
	LegoObject_ID objID;
	if (Lego_GetObjectByName("Docks", &objType, &objID, nullptr) &&
		liveObj->type == objType && liveObj->id == objID)
	{
		return true;
	}
	return false;
}
// <LegoRR.exe @00438fb0>
/// RunThroughLists callback for `SearchObjectFind_c`: test this object against
/// the criteria bits and, if it matches and is nearer than the current best,
/// record it. Always returns false so the walk continues.

bool32 __cdecl LegoRR::LegoObject_Callback_SearchFind(LegoObject* liveObj, SearchObjectFind_c* search)
{
	uint32 flags = search->flags;
	bool32 matched = false;

	if (!LegoObject_IsActive(liveObj, flags & 0x400)) {
		return false;
	}
	flags &= 0xfffffbff;
	if ((flags & 0x4000) != 0 && (liveObj->flags4 & LIVEOBJ4_UNK_10) != LIVEOBJ4_NONE) {
		return false;
	}
	if (flags == 0) {
		if (liveObj->type != LegoObject_Building) goto check;
	}
	else {
		if ((flags & 1) != 0 &&
			(StatsObject_GetStatsFlags1(liveObj) & STATS1_STOREOBJECTS) != STATS1_NONE &&
			((bool32 (__cdecl*)(LegoObject*, LegoObject_Type, LegoObject_ID, uint32))LegoObject_CanSpawnCarryableObject)(liveObj, search->objType, search->objID, search->objLevel))
		{
			matched = true;
		}
		if ((flags & 0x1000) != 0 && LegoObject_IsDocksBuilding(liveObj)) {
			matched = true;
		}
		if ((flags & 0x2000) != 0 &&
			(StatsObject_GetStatsFlags2(liveObj) & STATS2_SELFPOWERED) == STATS2_NONE &&
			(StatsObject_GetStatsFlags2(liveObj) & STATS2_GENERATEPOWER) == STATS2_NONE &&
			LegoObject_IsActive(liveObj, false))
		{
			matched = true;
		}
		if ((flags & 0x100) != 0 && LegoObject_HasTraining(liveObj, search->abilityFlags)) {
			matched = true;
		}
		if ((flags & 0x40) != 0 &&
			(StatsObject_GetStatsFlags1(liveObj) & STATS1_STOREOBJECTS) == STATS1_NONE &&
			liveObj->type == LegoObject_Building)
		{
			matched = true;
		}
		if ((flags & 0x80) != 0 &&
			(StatsObject_GetStatsFlags2(liveObj) & STATS2_UPGRADEBUILDING) != STATS2_NONE &&
			liveObj->interactObject == nullptr)
		{
			matched = true;
		}
		if ((flags & 0x800) != 0 &&
			(StatsObject_GetStatsFlags1(liveObj) & STATS1_MANTELEPORTER) != STATS1_NONE)
		{
			matched = true;
		}
		if ((flags & 0x10) != 0 &&
			(StatsObject_GetStatsFlags1(liveObj) & STATS1_SMALLTELEPORTER) != STATS1_NONE)
		{
			matched = true;
		}
		if ((flags & 0x20) != 0 &&
			(StatsObject_GetStatsFlags1(liveObj) & STATS1_BIGTELEPORTER) != STATS1_NONE)
		{
			matched = true;
		}
		if ((flags & 0x200) != 0 &&
			(StatsObject_GetStatsFlags1(liveObj) & STATS1_WATERTELEPORTER) != STATS1_NONE)
		{
			matched = true;
		}
		if ((flags & 2) != 0 &&
			(((StatsObject_GetStatsFlags1(liveObj) & STATS1_PROCESSORE) != STATS1_NONE && search->objType == LegoObject_Ore) ||
			 ((StatsObject_GetStatsFlags1(liveObj) & STATS1_PROCESSCRYSTAL) != STATS1_NONE && search->objType == LegoObject_PowerCrystal)))
		{
			matched = true;
		}
		if ((flags & 4) != 0 &&
			(StatsObject_GetStatsFlags1(liveObj) & STATS1_SNAXULIKE) != STATS1_NONE)
		{
			matched = true;
		}
		if ((flags & 8) == 0 ||
			(StatsObject_GetStatsFlags1(liveObj) & STATS1_TOOLSTORE) == STATS1_NONE)
			goto check;
	}
	matched = true;
check:
	if (matched) {
		Point2F pos;
		LegoObject_GetPosition(liveObj, &pos.x, &pos.y);
		real32 dist;
		if ((dist = std::sqrt((search->x - pos.x) * (search->x - pos.x) +
							  (search->y - pos.y) * (search->y - pos.y))) < search->maxDistance) {
			search->maxDistance = dist;
			search->resultObj = liveObj;
			return false;
		}
	}
	return false;
}

// <LegoRR.exe @00439200>
/// Is any store in the level able to spawn this object type right now? Buildings,
/// vehicles and mini-figures aren't "stored objects" and are rejected outright.
bool32 __cdecl LegoRR::LegoObject_CanStoredObjectTypeBeSpawned(LegoObject_Type objType)
{
	if (objType != LegoObject_Vehicle && objType != LegoObject_MiniFigure &&
		objType != LegoObject_Building)
	{
		if (LegoObject_RunThroughListsSkipUpgradeParts(
			(LegoObject_RunThroughListsCallback)LegoObject_Callback_CanSpawnStoredObjects, &objType))
		{
			return true;
		}
	}
	return false;
}
// <LegoRR.exe @00439240>
/// RunThroughLists callback: can this store spawn the searched object type?

bool32 __cdecl LegoRR::LegoObject_Callback_CanSpawnStoredObjects(LegoObject* liveObj, LegoObject* spawnObj)
{
	if ((StatsObject_GetStatsFlags1(liveObj) & STATS1_STOREOBJECTS) != STATS1_NONE) {
		if (((bool32 (__cdecl*)(LegoObject*, LegoObject_Type, LegoObject_ID, uint32))LegoObject_CanSpawnCarryableObject)(liveObj, spawnObj->type, (LegoObject_ID)0, 0)) {
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @00439280>
/// Generate the crystals and ore deposits described by this block's cry-ore data.
void __cdecl LegoRR::LegoObject_PTL_GenerateFromCryOre(const Point2I* blockPos)
{
	uint32 crystalLv0, crystalLv1, oreLv0, oreLv1;
	if (!Lego_GetBlockCryOre(blockPos, &crystalLv0, &crystalLv1, &oreLv0, &oreLv1))
		return;

	for (uint32 i = 0; i < crystalLv0; ++i)
		Level_GenerateCrystal(blockPos, 0, nullptr, true);
	for (uint32 i = 0; i < crystalLv1; ++i)
		Level_GenerateCrystal(blockPos, 1, nullptr, true);
	for (uint32 i = 0; i < oreLv0; ++i)
		Level_GenerateOre(blockPos, 0, nullptr, true);
	for (uint32 i = 0; i < oreLv1; ++i)
		Level_GenerateOre(blockPos, 1, nullptr, true);
}

// <LegoRR.exe @00439340>
/// Generate one crystal and one ore deposit of the requested level at this block.
void __cdecl LegoRR::LegoObject_PTL_GenerateCrystalsAndOre(const Point2I* blockPos, uint32 objLevel)
{
	Level_GenerateCrystal(blockPos, objLevel, nullptr, true);
	Level_GenerateOre(blockPos, objLevel, nullptr, true);
}

// <LegoRR.exe @00439370>
/// Spawn a crystal at worldPos, or at a random spot in the block (kept a quarter
/// block in from the edges), and optionally announce it and count it on the block.

void __cdecl LegoRR::Level_GenerateCrystal(const Point2I* blockPos, uint32 objLevel, OPTIONAL const Point2F* worldPos, bool32 showInfoMessage)
{
	const real32 margin = Map3D_BlockSize(noinline(Lego_GetMap)()) * 0.5f - Map3D_BlockSize(noinline(Lego_GetMap)()) * 0.25f;
	Point2F pos;
	if (!(worldPos == nullptr)) {
		pos = *worldPos;
	} else {
		Vector3F vertPoses[4];
		Map3D_GetBlockVertexPositions(noinline(Lego_GetMap)(), blockPos->x, blockPos->y, vertPoses);
		pos.x = Gods98::Maths_RandRange(vertPoses[0].x + margin, vertPoses[2].x - margin);
		pos.y = Gods98::Maths_RandRange(vertPoses[0].y - margin, vertPoses[2].y + margin);
	}
	LegoObject* crystalObj = LegoObject_CreateInWorld(legoGlobs.contCrystal, LegoObject_PowerCrystal, (LegoObject_ID)0, objLevel,
													  pos.x, pos.y, 0.0f);
	((void (__cdecl*)(Message_Type, LegoObject*, uint32, const Point2I*))Message_PostEvent)(Message_GenerateCrystalComplete, crystalObj, 0, nullptr);
	if (showInfoMessage) {
		Info_Send(Info_CrystalFound, nullptr, nullptr, blockPos);
		Text_DisplayMessage(Text_CrystalFound, true, false);
		blockValue(noinline(Lego_GetLevel)(), blockPos->x, blockPos->y).generateCrystals++;
	}
}

// <LegoRR.exe @004394b0>
/// Spawn an ore at worldPos, or at a random spot in the block (kept a quarter block
/// in from the edges), and optionally count it on the block.

void __cdecl LegoRR::Level_GenerateOre(const Point2I* blockPos, uint32 objLevel, OPTIONAL const Point2F* worldPos, bool32 showInfoMessage)
{
	const real32 margin = Map3D_BlockSize(noinline(Lego_GetMap)()) * 0.5f - Map3D_BlockSize(noinline(Lego_GetMap)()) * 0.25f;
	Point2F pos;
	if (!(worldPos == nullptr)) {
		pos = *worldPos;
	} else {
		Vector3F vertPoses[4];
		Map3D_GetBlockVertexPositions(noinline(Lego_GetMap)(), blockPos->x, blockPos->y, vertPoses);
		pos.x = Gods98::Maths_RandRange(vertPoses[0].x + margin, vertPoses[2].x - margin);
		pos.y = Gods98::Maths_RandRange(vertPoses[0].y - margin, vertPoses[2].y + margin);
	}
	LegoObject* oreObj = LegoObject_CreateInWorld(legoGlobs.contOresTable[0], LegoObject_Ore, (LegoObject_ID)0, objLevel,
												  pos.x, pos.y, 0.0f);
	((void (__cdecl*)(Message_Type, LegoObject*, uint32, const Point2I*))Message_PostEvent)(Message_GenerateOreComplete, oreObj, 0, nullptr);
	/// NOTE: Unlike crystals, vanilla shows the "ore found" text even when showInfoMessage is false.
	Text_DisplayMessage(Text_OreFound, true, false);
	if (showInfoMessage) {
		blockValue(noinline(Lego_GetLevel)(), blockPos->x, blockPos->y).generateOre++;
	}
}

// <LegoRR.exe @004395e0>
/// Display name for this object (from the language strings loaded from Lego.cfg).
const char* __cdecl LegoRR::LegoObject_GetLangName(LegoObject* liveObj)
{
	switch (liveObj->type) {
	case LegoObject_MiniFigure:    return legoGlobs.langMiniFigure_name[liveObj->miniFigure->objID];
	case LegoObject_RockMonster:   return legoGlobs.langRockMonster_name[liveObj->rockMonster->objID];
	case LegoObject_Vehicle:       return legoGlobs.langVehicle_name[liveObj->vehicle->objID];
	case LegoObject_Building:      return legoGlobs.langBuilding_name[liveObj->building->objID];
	case LegoObject_UpgradePart:   return legoGlobs.langUpgrade_name[liveObj->upgradePart->objID];
	case LegoObject_PowerCrystal:  return legoGlobs.langPowerCrystal_name;
	/// NOTE: Vanilla indexes from langOre_name by ID, so ID 1 reads langProcessedOre_name.
	case LegoObject_Ore:           return (&legoGlobs.langOre_name)[liveObj->id];
	case LegoObject_Dynamite:      return legoGlobs.langDynamite_name;
	case LegoObject_Barrier:       return legoGlobs.langBarrier_name;
	case LegoObject_ElectricFence: return legoGlobs.langElectricFence_name;
	case LegoObject_SpiderWeb:     return legoGlobs.langSpiderWeb_name;
	case LegoObject_OohScary:      return legoGlobs.langOohScary_name;
	case LegoObject_Path:          return legoGlobs.langPath_name;
	default:                       return nullptr;
	}
}
// <LegoRR.exe @004396c0>
/// Config type name for an object type and ID (the names used in Lego.cfg and level files).
const char* __cdecl LegoRR::Object_GetTypeName(LegoObject_Type objType, LegoObject_ID objID)
{
	switch ((uint32)objType) {
	case LegoObject_PowerCrystal:  return "PowerCrystal";
	case LegoObject_Ore:           return (objID == 0) ? "Ore" : "ProcessedOre";
	case LegoObject_Vehicle:       return legoGlobs.vehicleName[objID];
	case LegoObject_MiniFigure:    return legoGlobs.miniFigureName[objID];
	case LegoObject_RockMonster:   return legoGlobs.rockMonsterName[objID];
	case LegoObject_Building:      return legoGlobs.buildingName[objID];
	case LegoObject_Dynamite:      return "Dynamite";
	case LegoObject_ElectricFence: return "ElectricFence";
	case LegoObject_Barrier:       return "Barrier";
	case LegoObject_SpiderWeb:     return "SpiderWeb";
	case LegoObject_TVCamera:      return "tvcamera";
	case LegoObject_OohScary:      return "OohScary";
	}
	return nullptr;
}

// <LegoRR.exe @00439790>
/// Language "the name" string for an object type and ID (cfg: ObjectTheNames).
const char* __cdecl LegoRR::Object_GetLangTheName(LegoObject_Type objType, LegoObject_ID objID)
{
	switch (objType) {
	case LegoObject_MiniFigure:    return legoGlobs.langMiniFigure_theName[objID];
	case LegoObject_RockMonster:   return legoGlobs.langRockMonster_theName[objID];
	case LegoObject_Vehicle:       return legoGlobs.langVehicle_theName[objID];
	case LegoObject_Building:      return legoGlobs.langBuilding_theName[objID];
	case LegoObject_UpgradePart:   return legoGlobs.langUpgrade_theName[objID];
	case LegoObject_PowerCrystal:  return legoGlobs.langPowerCrystal_theName;
	/// NOTE: Vanilla indexes from langOre_theName by ID, so ID 1 reads langProcessedOre_theName.
	case LegoObject_Ore:           return (&legoGlobs.langOre_theName)[objID];
	case LegoObject_Dynamite:      return legoGlobs.langDynamite_theName;
	case LegoObject_Barrier:       return legoGlobs.langBarrier_theName;
	case LegoObject_ElectricFence: return legoGlobs.langElectricFence_theName;
	case LegoObject_SpiderWeb:     return legoGlobs.langSpiderWeb_theName;
	case LegoObject_OohScary:      return legoGlobs.langOohScary_theName;
	case LegoObject_Path:          return legoGlobs.langPath_theName;
	default:                       return nullptr;
	}
}

// <LegoRR.exe @00439860>
/// Language display name for an object type and ID (cfg: ObjectNames).
const char* __cdecl LegoRR::Object_GetLangName(LegoObject_Type objType, LegoObject_ID objID)
{
	switch (objType) {
	case LegoObject_MiniFigure:    return legoGlobs.langMiniFigure_name[objID];
	case LegoObject_RockMonster:   return legoGlobs.langRockMonster_name[objID];
	case LegoObject_Vehicle:       return legoGlobs.langVehicle_name[objID];
	case LegoObject_Building:      return legoGlobs.langBuilding_name[objID];
	case LegoObject_UpgradePart:   return legoGlobs.langUpgrade_name[objID];
	case LegoObject_PowerCrystal:  return legoGlobs.langPowerCrystal_name;
	/// NOTE: Vanilla indexes from langOre_name by ID, so ID 1 reads langProcessedOre_name.
	case LegoObject_Ore:           return (&legoGlobs.langOre_name)[objID];
	case LegoObject_Dynamite:      return legoGlobs.langDynamite_name;
	case LegoObject_Barrier:       return legoGlobs.langBarrier_name;
	case LegoObject_ElectricFence: return legoGlobs.langElectricFence_name;
	case LegoObject_SpiderWeb:     return legoGlobs.langSpiderWeb_name;
	case LegoObject_OohScary:      return legoGlobs.langOohScary_name;
	case LegoObject_Path:          return legoGlobs.langPath_name;
	default:                       return nullptr;
	}
}

// <LegoRR.exe @00439930>
/// Read out this object's type and id.
void __cdecl LegoRR::LegoObject_GetTypeAndID(LegoObject* liveObj, OUT LegoObject_Type* objType, OUT LegoObject_ID* objID)
{
	*objType = liveObj->type;
	*objID = liveObj->id;
}
// <LegoRR.exe @00439950>
/// Load each tool's display name from `<gameName>::ToolNames::<toolName>`.
void __cdecl LegoRR::Object_LoadToolNames(const Gods98::Config* config, const char* gameName)
{
	for (uint32 i = 0; i < LegoObject_ToolType_Count; i++) {
		legoGlobs.langTool_name[i] = Gods98::Config_GetStringValue(config,
			Gods98::Config_BuildStringID(gameName, "ToolNames", legoGlobs.toolName[i], nullptr));
	}
}

// <LegoRR.exe @00439990>
void __cdecl LegoRR::LegoObject_RequestPowerGridUpdate(void)
{
	if (objectGlobs.flags & LegoObject_GlobFlags::OBJECT_GLOB_FLAG_UPDATING) {
		// We're in the update loop. Recalculating power now is dangerous when only some of the
		// objects have been update while others are awaiting an update.
		// Delay recalculation until the end of the update loop.
		objectGlobs.flags |= LegoObject_GlobFlags::OBJECT_GLOB_FLAG_POWERNEEDSUPDATE;
	}
	else {
		// Not in the update loop, go straight to power grid recalculation mode.
		objectGlobs.flags |= LegoObject_GlobFlags::OBJECT_GLOB_FLAG_POWERUPDATING;

		// We need to reset this before PowerGrid recalculation.
		Level_ResetCrystalsDrained();
	}
}

// <LegoRR.exe @004399c0>
/// Is a carrying vehicle still filling up? Returns true once it is either full
/// or has spent too long (75 s) trying. Used by both AI assignment passes to
/// decide whether a vehicle is still "busy" collecting.
bool32 __cdecl LegoRR::LegoObject_IsVehicleDoneLoading(LegoObject* liveObj)
{
	if ((liveObj->flags1 & LIVEOBJ1_CARRYING) != LIVEOBJ1_NONE) {
		if (liveObj->type == LegoObject_Vehicle) {
			const uint32 limit = (liveObj->carryNullFrames < StatsObject_GetMaxCarry(liveObj)) ?
				liveObj->carryNullFrames : StatsObject_GetMaxCarry(liveObj);
			if (liveObj->numCarriedObjects < limit && liveObj->elapsedTime1 < 75.0f) {
				return false;
			}
		}
		return true;
	}
	return false;
}
// <LegoRR.exe @00439a20>
/// Start a collect route to a compatible target. If both objects occupy the
/// same block, build the one-step route directly; otherwise use the scored
/// route builder and release its temporary block lists afterward.

bool32 __cdecl LegoRR::LegoObject_TryCollectObject(LegoObject* liveObj, LegoObject* targetObj)
{
	uint32 routeCount;
	sint32* byList;
	sint32* bxList;
	Point2F liveWorldPos;
	Point2F targetWorldPos;

	if (LegoObject_IsVehicleDoneLoading(liveObj) ||
		!LegoObject_CanCarryObject(liveObj, targetObj, true))
	{
		return false;
	}

	{
		sint32 targetBX, targetBY;
		sint32 liveBX, liveBY;
		LegoObject_GetPosition(targetObj, &targetWorldPos.x, &targetWorldPos.y);
		Map3D_WorldToBlockPos_NoZ(LegoRR::noinline(Lego_GetMap)(), targetWorldPos.x, targetWorldPos.y,
			&targetBX, &targetBY);

		LegoObject_GetPosition(liveObj, &liveWorldPos.x, &liveWorldPos.y);
		Map3D_WorldToBlockPos_NoZ(LegoRR::noinline(Lego_GetMap)(), liveWorldPos.x, liveWorldPos.y,
			&liveBX, &liveBY);

		if (liveBX == targetBX && liveBY == targetBY) {
			LegoObject_Route_Begin(liveObj, 1, &targetBX, &targetBY, &targetWorldPos);
		}
		else {
			if (!LegoObject_Route_BuildList(liveObj,
				static_cast<uint32>(liveBX), static_cast<uint32>(liveBY),
				static_cast<uint32>(targetBX), static_cast<uint32>(targetBY),
				&bxList, &byList, &routeCount, nullptr, nullptr))
			{
				return false;
			}
			LegoObject_Route_Begin(liveObj, routeCount, bxList, byList, &targetWorldPos);
			Gods98::Mem_Free(bxList);
			Gods98::Mem_Free(byList);
		}
	}

	liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].actionByte = ROUTE_ACTION_GATHERROCK;
	liveObj->routeToObject = targetObj;
	return true;
}

// <LegoRR.exe @00439b80>
/// Can this vehicle deliver the given object? A vehicle can only carry objects
/// with the generic id 0, and unless it can enter a tool store it needs a
/// resource-processing building for that type/level.
bool32 __cdecl LegoRR::LegoObject_CanVehicleDeliver(LegoObject* liveObj, LegoObject* otherObj)
{
	if (liveObj->type == LegoObject_Vehicle) {
		if (otherObj->id == 0) {
			if ((StatsObject_GetStatsFlags3(liveObj) & STATS3_ENTERTOOLSTORE) == STATS3_NONE) {
				return LegoObject_FindResourceProcessingBuilding(
					liveObj, nullptr, otherObj->type, otherObj->objLevel) != nullptr;
			}
		} else {
			return 0;
		}
	}
	return 1;
}
// <LegoRR.exe @00439bd0>
/// Can this unit pick up / carry the given target at all? Checks carrying
/// capability, movement, the extra flag bundle, and processing-type limits
/// (crystal-only / ore-only processors), and that anything already carried is
/// the same type as the target.
bool32 __cdecl LegoRR::LegoObject_CanCarryObject(LegoObject* liveObj, LegoObject* targetObj, bool32 checkBusy)
{
	if (liveObj->type == LegoObject_RockMonster) {
		if ((liveObj->flags3 & LIVEOBJ3_MONSTER_UNK_8000000) == LIVEOBJ3_NONE) {
			return false;
		}
	}
	else if ((liveObj->flags3 & LIVEOBJ3_CANCARRY) == LIVEOBJ3_NONE) {
		return false;
	}

	if ((liveObj->flags1 & LIVEOBJ1_MOVING) != LIVEOBJ1_NONE) {
		return false;
	}
	if (checkBusy && LegoObject_IsBusy(liveObj)) {
		return false;
	}

	if ((StatsObject_GetStatsFlags1(liveObj) & STATS1_PROCESSCRYSTAL) != STATS1_NONE &&
		targetObj->type != LegoObject_PowerCrystal)
	{
		return false;
	}
	if ((StatsObject_GetStatsFlags1(liveObj) & STATS1_PROCESSORE) != STATS1_NONE &&
		targetObj->type != LegoObject_Ore)
	{
		return false;
	}
	if (liveObj->numCarriedObjects != 0 && liveObj->carriedObjects[0]->type != targetObj->type) {
		return false;
	}
	return true;
}
// <LegoRR.exe @00439c80>
/// A vehicle upgrade finished: set the corresponding upgrade-level bit, sync the
/// object level, and tell the player.
void __cdecl LegoRR::LegoObject_CompleteVehicleUpgrade(LegoObject* liveObj)
{
	if (liveObj->type == LegoObject_Vehicle) {
		uint32 objLevel = Vehicle_GetUpgradeLevel(liveObj->vehicle);
		objLevel |= 1u << (uint32)liveObj->upgradingType;
		Vehicle_SetUpgradeLevel(liveObj->vehicle, objLevel);
		StatsObject_SetObjectLevel(liveObj, objLevel);
		Text_DisplayMessage(Text_UnitUpgraded, true, false);
	}
}
// <LegoRR.exe @00439cd0>
/// Change this object's level (upgrade tier); the stats layer does the work.
bool32 __cdecl LegoRR::LegoObject_SetLevel(LegoObject* liveObj, uint32 newLevel)
{
	return StatsObject_SetObjectLevel(liveObj, newLevel);
}
// <LegoRR.exe @00439cf0>
bool32 __cdecl LegoRR::LegoObject_IsSmallTeleporter(LegoObject* liveObj)
{
	return StatsObject_GetStatsFlags1(liveObj) & STATS1_SMALLTELEPORTER;
}
// <LegoRR.exe @00439d10>
bool32 __cdecl LegoRR::LegoObject_IsBigTeleporter(LegoObject* liveObj)
{
	return StatsObject_GetStatsFlags1(liveObj) & STATS1_BIGTELEPORTER;
}
// <LegoRR.exe @00439d30>
bool32 __cdecl LegoRR::LegoObject_IsWaterTeleporter(LegoObject* liveObj)
{
	return StatsObject_GetStatsFlags1(liveObj) & STATS1_WATERTELEPORTER;
}
// <LegoRR.exe @00439d50>
/// Find the first of the four orthogonally adjacent ground blocks this object can
/// cross terrain onto (used for vehicle boarding / getting out). Writes that block's
/// absolute position (own block + direction) to `blockPos` when found.
bool32 __cdecl LegoRR::LegoObject_FindAdjacentCrossBlock(LegoObject* liveObj, OPTIONAL OUT Point2I* blockPos)
{
	Point2I directions[4] = { { 0, -1 }, { 1, 0 }, { 0, 1 }, { -1, 0 } };

	Point2I here;
	LegoObject_GetBlockPos(liveObj, &here.x, &here.y);

	for (uint32 i = 0; i < 4; i++) {
		directions[i].x += here.x;
		directions[i].y += here.y;
		if (Level_Block_IsGround(directions[i].x, directions[i].y)) {
			if (Lego_GetCrossTerrainType(nullptr, directions[i].x, directions[i].y, directions[i].x, directions[i].y, 0) != 0) {
				if (blockPos != nullptr) {
					*blockPos = directions[i];
				}
				return true;
			}
		}
	}
	return false;
}
// <LegoRR.exe @00439e10>
/// If this object can get out at land, find the adjacent block to do it on.
bool32 __cdecl LegoRR::LegoObject_FindGetOutAtLandBlock(LegoObject* liveObj, OUT Point2I* blockPos)
{
	if ((StatsObject_GetStatsFlags3(liveObj) & STATS3_GETOUTATLAND) != STATS3_NONE) {
		return LegoObject_FindAdjacentCrossBlock(liveObj, blockPos);
	}
	return false;
}
// <LegoRR.exe @00439e40>
/// If this object can get in at land, find the adjacent block to do it on.
/// (Out-param despite the community prototype's `const`; kept as written.)
bool32 __cdecl LegoRR::LegoObject_FindGetInAtLandBlock(LegoObject* liveObj, const Point2I* blockPos)
{
	if ((StatsObject_GetStatsFlags3(liveObj) & STATS3_GETINATLAND) != STATS3_NONE) {
		return LegoObject_FindAdjacentCrossBlock(liveObj,
			const_cast<Point2I*>(blockPos));
	}
	return false;
}
// <LegoRR.exe @00439e70>
/// Drop the objects carried by a unit, or put them into the routed store.
void __cdecl LegoRR::LegoObject_DropCarriedObject(LegoObject* liveObj, bool32 putAway)
{
	const LiveFlags1 liveFlags = liveObj->flags1;
	const bool32 gathering = liveFlags & LIVEOBJ1_GATHERINGROCK;
	if ((liveFlags & LIVEOBJ1_CARRYING) == LIVEOBJ1_NONE ||
		((liveFlags & LIVEOBJ1_STORING) != LIVEOBJ1_NONE && !putAway))
	{
		return;
	}

	LegoObject* destObj = liveObj->routeToObject;
	bool32 canStore = 0;
	if (destObj != nullptr) {
		canStore = (bool32)(StatsObject_GetStatsFlags1(destObj) & STATS1_STOREOBJECTS);
	}
	if (!canStore && putAway) {
		AITask_LiveObject_CompleteTask(liveObj, AITask_Type_Dump, nullptr, true);
		AITask_LiveObject_CompleteTask(liveObj, AITask_Type_Dynamite, nullptr, true);
		AITask_LiveObject_CompleteTask(liveObj, AITask_Type_ElecFence, nullptr, true);
		AITask_LiveObject_CompleteTask(liveObj, AITask_Type_BirdScarer, nullptr, true);
	}

	for (uint32 i = 0; i < liveObj->numCarriedObjects; i++) {
		LegoObject* carriedObj = liveObj->carriedObjects[i];
		liveObj->carriedObjects[i] = nullptr;
		carriedObj->carryingThisObject = nullptr;
		carriedObj->interactObject = nullptr;

		if (!canStore || !putAway) {
			Point2I blockPos;
			LegoObject_GetBlockPos(carriedObj, &blockPos.x, &blockPos.y);
			if (!Level_Block_IsGround(blockPos.x, blockPos.y) ||
				Level_Block_IsLava(&blockPos) ||
				Level_Block_IsSolidBuilding(blockPos.x, blockPos.y, false))
			{
				Gods98::Container* cont = LegoObject_GetActivityContainer(carriedObj);
				Vector3F liveWorldPos;
				Vector3F contWorldPos;
				LegoObject_GetPosition(liveObj, &liveWorldPos.x, &liveWorldPos.y);
				Gods98::Container_GetPosition(cont, nullptr, &contWorldPos);
				Gods98::Container_SetPosition(cont, nullptr,
					liveWorldPos.x, liveWorldPos.y, contWorldPos.z);
			}

			if (putAway) {
				AITask_LiveObject_CompleteTask(liveObj, AITask_Type_Request, carriedObj,
					i == liveObj->numCarriedObjects - 1);
				if (carriedObj->type != LegoObject_Ore && carriedObj->type != LegoObject_PowerCrystal)
					carriedObj->flags1 |= LIVEOBJ1_PLACING;
			} else {
				if (gathering) {
					AITask_LiveObject_CancelDelivery(liveObj, AITask_Type_Collect, carriedObj);
				} else {
					AITask_LiveObject_CancelDelivery(liveObj, AITask_Type_Deposit, carriedObj);
					AITask_LiveObject_CancelDelivery(liveObj, AITask_Type_Dump, carriedObj);
					AITask_LiveObject_CancelDelivery(liveObj, AITask_Type_Dynamite, carriedObj);
					AITask_LiveObject_CancelDelivery(liveObj, AITask_Type_ElecFence, carriedObj);
					AITask_LiveObject_CancelDelivery(liveObj, AITask_Type_Request, carriedObj);
					AITask_LiveObject_CancelDelivery(liveObj, AITask_Type_Gather, nullptr);
					AITask_LiveObject_CancelDelivery(liveObj, AITask_Type_BirdScarer, carriedObj);
				}
			}

			if (carriedObj->type == LegoObject_Boulder)
				LegoObject_DestroyBoulder_AndCreateExplode(carriedObj);
		}
		else {
			AITask_LiveObject_CompleteTask(liveObj, AITask_Type_Deposit, carriedObj, true);
			LegoObject_PutAwayCarriedObject(destObj, carriedObj);
			LegoObject_RequestPowerGridUpdate();
		}
	}

	liveObj->numCarriedObjects = 0;
	liveObj->flags1 &= ~LIVEOBJ1_CARRYING;
	for (uint32 i = 0; i < liveObj->routeBlocksTotal; i++) {
		if (liveObj->routeBlocks[i].actionByte == ROUTE_ACTION_STORE ||
			liveObj->routeBlocks[i].actionByte == ROUTE_ACTION_UNK_5)
		{
			liveObj->routeBlocks[i].actionByte = ROUTE_ACTION_NONE;
		}
	}
}

// <LegoRR.exe @0043a120>
/// Route a carrying unit to a request/dump block, setting the final action and
/// optional block-local placement offset. Vehicles choose one of four edge
/// offsets and always receive route flag 8, matching the original RNG path.
bool32 __cdecl LegoRR::LegoObject_TryRequestOrDumpCarried(LegoObject* liveObj,
	const Point2I* blockPos, const Point2F* worldPos, bool32 place, bool32 setRouteFlag8)
{
	sint32* bxList;
	sint32* byList;
	sint32 bx, by;
	uint32 routeCount;
	Point2F offsetPos;
	bool32 result = false;
	if ((liveObj->flags1 & LIVEOBJ1_CARRYING) != LIVEOBJ1_NONE) {
		LegoObject_GetBlockPos(liveObj, &bx, &by);
		if (bx == blockPos->x && by == blockPos->y) {
			result = LegoObject_Route_Begin(liveObj, 1, &blockPos->x, &blockPos->y, nullptr);
		}
		else {
			if (LegoObject_Route_BuildList(liveObj,
				static_cast<uint32>(bx), static_cast<uint32>(by),
				static_cast<uint32>(blockPos->x), static_cast<uint32>(blockPos->y),
				&bxList, &byList, &routeCount, nullptr, nullptr))
			{
				result = LegoObject_Route_Begin(liveObj, routeCount, bxList, byList, nullptr);
				Gods98::Mem_Free(bxList);
				Gods98::Mem_Free(byList);
			}
		}
		if (result) {
			if (liveObj->type == LegoObject_Vehicle) {
				real32 offset = Gods98::Maths_RandRange(0.55f, 0.75f);
				sint32 quadrant = Gods98::Maths_Rand() % 4;
				setRouteFlag8 = true;
				switch (quadrant) {
				case 0: offsetPos.x = 0.5f; offsetPos.y = offset; break;
				case 1: offsetPos.x = offset; offsetPos.y = 0.5f; break;
				case 2: offsetPos.x = 0.5f; offsetPos.y = 1.0f - offset; break;
				case 3: offsetPos.x = 1.0f - offset; offsetPos.y = 0.5f; break;
				}
			}
			else {
				offsetPos = *worldPos;
			}

			if (place)
				liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].actionByte = ROUTE_ACTION_PLACE;
			else
				liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].actionByte = ROUTE_ACTION_DROP;
			if (worldPos != nullptr) {
				liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].blockOffset = offsetPos;
			}
			if (setRouteFlag8)
				liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].flagsByte |= ROUTE_FLAG_UNK_8;
		}
	}
	VC5_SYMPAD_Y(1, 2974);
	return result;
}

// <LegoRR.exe @0043a300>
/// Route a carrying unit into a processor or a compatible store/building.

/// Stock 0x0043a300 (partial): stats flags re-read at each test, one shared `return false`,
/// direction left unset when there is no attach null (stock reads garbage there), routeToObject
/// stored twice on the place path. Open: the processor block is laid out last in ours.
bool32 __cdecl LegoRR::LegoObject_TryDepositCarried(LegoObject* liveObj, LegoObject* destObj)
{
	Gods98::Container* attach;
	Vector3F attachWorldPos, orientation;
	Point2F targetWorldPos, liveWorldPos;
	bool32 routeStarted;
	uint32 direction;

	if (liveObj->flags1 & LIVEOBJ1_CARRYING) {
		// Stock lays this block out inline after the second test. A plain `a || b` condition makes VC5
		// move the block to the end of the function; the jump into the block keeps it in place.
		if (StatsObject_GetStatsFlags1(liveObj) & STATS1_PROCESSCRYSTAL) goto process;
		if (StatsObject_GetStatsFlags1(liveObj) & STATS1_PROCESSORE) {
		process:
			liveObj->flags1 |= LIVEOBJ1_STORING;
			LegoObject_SetActivity(liveObj, Activity_Deposit, true);
			LegoObject_UpdateActivityChange(liveObj);
			LegoObject_MoveAnimation(liveObj, 1.0f);
			return true;
		}

		if (LegoObject_CanCarryObject(destObj, liveObj->carriedObjects[0], false) || (StatsObject_GetStatsFlags1(destObj) & STATS1_STOREOBJECTS)) {
			// Scalars, not Point2I, and declared in this block: stock keeps the destination block x/y in
			// the two parameters' home slots (declared at function scope, y lands in a frame slot).
			sint32 destBx, destBy, liveBx, liveBy;
			attach = nullptr;
			if (StatsObject_GetStatsFlags1(destObj) & STATS1_STOREOBJECTS)
				attach = Building_GetToolNull(destObj->building, objectGlobs.toolNullIndex[10]);
			else if (destObj->type == LegoObject_Building)
				attach = Building_GetDepositNull(destObj->building);

			if (attach != nullptr) {
				Gods98::Container_GetPosition(attach, nullptr, &attachWorldPos);
				Gods98::Container_GetOrientation(attach, nullptr, &orientation, nullptr);
				targetWorldPos.x = attachWorldPos.x;
				targetWorldPos.y = attachWorldPos.y;
				if (std::fabs(orientation.x) > std::fabs(orientation.y)) {
					if (orientation.x > 0.0f) direction = 3;
					else direction = 1;
				}
				else {
					if (orientation.y > 0.0f) direction = 2;
					else direction = 0;
				}
			}
			else {
				LegoObject_GetPosition(destObj, &targetWorldPos.x, &targetWorldPos.y);
			}

			Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), targetWorldPos.x, targetWorldPos.y, &destBx, &destBy);
			LegoObject_GetPosition(liveObj, &liveWorldPos.x, &liveWorldPos.y);
			Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), liveWorldPos.x, liveWorldPos.y, &liveBx, &liveBy);

			if (liveBx == destBx && liveBy == destBy) {
				routeStarted = LegoObject_Route_Begin(liveObj, 1, &destBx, &destBy, &targetWorldPos);
			}
			else {
				// Declared in this block so their slots can be shared (stock frame is 0x3c).
				sint32* bxList;
				sint32* byList;
				uint32 routeCount;
				if (!LegoObject_Route_BuildList(liveObj, liveBx, liveBy, destBx, destBy,
					&bxList, &byList, &routeCount, nullptr, nullptr))
				{
					return false;
				}
				routeStarted = LegoObject_Route_Begin(liveObj, routeCount, bxList, byList, &targetWorldPos);
				Gods98::Mem_Free(bxList);
				Gods98::Mem_Free(byList);
			}

			if (routeStarted) {
				liveObj->routeToObject = destObj;
				if (StatsObject_GetStatsFlags1(destObj) & STATS1_STOREOBJECTS) {
					liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].actionByte = ROUTE_ACTION_PLACE;
					liveObj->routeToObject = destObj;
					return true;
				}
				liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].actionByte = ROUTE_ACTION_STORE;
				liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].flagsByte |= ROUTE_FLAG_GOTOBUILDING;
				*(uint8*)&liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].flagsByte |= (uint8)(direction & 0x3);
			}
			return true;
		}
	}
	return false;
}
// The scalar locals above move VC5's symbol counter; 4 pad symbols keep the later matches in this file
// (3 since the stock-form Search_FUN_00438c20 body, which uses one more counter number).
VC5_SYMPAD_Y(3, 3073);

VC5_SYMPAD_Y(2, 3170); // symbol-counter phase after the stock TryDepositCarried body (SolidBlockCheck matches in this phase)

// <LegoRR.exe @0043a5f0>
/// The container this object deposits into (its "deposit null" attachment),
/// falling back to its current activity container. Used by the AI scorer to
/// find where a unit should drop things off.
Gods98::Container* __cdecl LegoRR::LegoObject_GetDepositNull(LegoObject* liveObj)
{
	Gods98::Container* cont;
	LegoObject_Type objType;
	
	cont = (Gods98::Container*)0;
	objType = liveObj->type;
	if (objType == LegoObject_Building) {
		cont = Building_GetDepositNull(liveObj->building);
	}
	else if (objType == LegoObject_RockMonster) {
		cont = Creature_GetDepositNull(liveObj->rockMonster);
	}
	else if (objType == LegoObject_MiniFigure) {
		cont = Creature_GetDepositNull(liveObj->miniFigure);
	}
	else if (objType == LegoObject_Vehicle) {
		cont = Vehicle_GetDepositNull(liveObj->vehicle);
	}
	if (cont == (Gods98::Container*)0) {
		cont = LegoObject_GetActivityContainer(liveObj);
	}
	return cont;
}
// <LegoRR.exe @0043a650>
/// Spawn one of the carried objects from a store's inventory.

LegoRR::LegoObject* __cdecl LegoRR::LegoObject_SpawnCarryableObject(LegoObject* liveObj,
	LegoObject_Type objType, LegoObject_ID objID, sint32 objLevel)
{
	if (!((bool32 (__cdecl*)(LegoObject*, LegoObject_Type, LegoObject_ID, sint32))LegoObject_CanSpawnCarryableObject)(liveObj, objType, objID, objLevel))
		goto fail;

	LegoObject_ToolType toolType;
	switch (objType) {
	case LegoObject_Barrier:
		toolType = LegoObject_ToolType_Barrier;
		break;
	case LegoObject_PowerCrystal:
	case LegoObject_Ore:
		toolType = LegoObject_ToolType_CryOre;
		break;
	case LegoObject_Dynamite:
		toolType = LegoObject_ToolType_Dynamite;
		break;
	default:
		toolType = LegoObject_ToolType_Drill;
		break;
	}

	Gods98::Container* cont;
	cont = Building_GetToolNull(liveObj->building,
		objectGlobs.toolNullIndex[toolType]);
	Vector3F worldPos;
	Gods98::Container_GetPosition(cont, nullptr, &worldPos);

	ObjectModel* objectModel;
	if (objType == LegoObject_PowerCrystal) {
		objectModel = legoGlobs.contCrystal;
		LegoObject_RequestPowerGridUpdate();
		Level_SubtractCrystalsStored(1);
	}
	else if (objType == LegoObject_Ore) {
		objectModel = legoGlobs.contOresTable[objID];
		Level_SubtractOreStored(objID, 1);
	}
	else if (objType == LegoObject_Barrier) {
		objectModel = legoGlobs.contBarrier;
	}
	else if (objType == LegoObject_Dynamite) {
		objectModel = legoGlobs.contDynamite;
	}
	else if (objType == LegoObject_ElectricFence) {
		objectModel = legoGlobs.contElectricFence;
	}
	else if (objType == LegoObject_OohScary) {
		objectModel = legoGlobs.contOohScary;
	}
	else {
		goto fail;
	}

	{
		LegoObject* spawnedObj = LegoObject_CreateInWorld(objectModel, objType, objID,
			static_cast<uint32>(objLevel), worldPos.x, worldPos.y, 0.0f);
		if (objType == LegoObject_Ore)
			((void (__cdecl*)(Message_Type, LegoObject*, uint32, const Point2I*))Message_PostEvent)(Message_GenerateOreComplete, spawnedObj, 0, nullptr);
		else
			((void (__cdecl*)(Message_Type, LegoObject*, uint32, const Point2I*))Message_PostEvent)(Message_GenerateCrystalComplete, spawnedObj, 0, nullptr);

		if (objType == LegoObject_Barrier) {
			Gods98::Container_SetActivity(spawnedObj->other, "Short");
			return spawnedObj;
		}
		if (objType == LegoObject_Dynamite) {
			Gods98::Container_SetActivity(spawnedObj->other, "Normal");
		}
		return spawnedObj;
	}
fail:
	VC5_SYMPAD_Y(1, 3276);
	return nullptr;
}

// <LegoRR.exe @0043a7c0>
/// Can this store building spawn the given object type from its stock right now?
bool32 __cdecl LegoRR::LegoObject_CanSpawnCarryableObject(LegoObject* liveObj, LegoObject_Type objType, LegoObject_ID objID)
{
	StatsFlags1 sflags1;
	int rsrcCount;
	
	sflags1 = StatsObject_GetStatsFlags1(liveObj);
	if ((sflags1 & STATS1_STOREOBJECTS) != STATS1_NONE) {
		if (objType == LegoObject_PowerCrystal) {
			rsrcCount = Level_GetCrystalCount(true);
			if (rsrcCount != 0) {
				return true;
			}
		}
		if (objType == LegoObject_Ore) {
			rsrcCount = Level_GetOreCount(objID);
			if (rsrcCount != 0) {
				return true;
			}
		}
		if (objType == LegoObject_Barrier) {
			return true;
		}
		if (objType == LegoObject_Dynamite) {
			return true;
		}
		if (objType == LegoObject_ElectricFence) {
			return true;
		}
		if (objType == LegoObject_OohScary) {
			return true;
		}
	}
	return false;
}
// <LegoRR.exe @0043a850>
/// Store a carried object into this building/vehicle: increment the stored
/// resource counters (or, for a rock monster, its stolen-crystal tally), detach
/// the object and remove it, then retry any outstanding requests.
void __cdecl LegoRR::LegoObject_PutAwayCarriedObject(LegoObject* liveObj, LegoObject* carriedObj)
{
	// Rock monsters keep a per-level tally of stolen crystals (lazily allocated).
	if (liveObj->type == LegoObject_RockMonster && liveObj->stolenCrystalLevels == nullptr) {
		sint32* levels = (sint32*)Gods98::Mem_Alloc(6 * sizeof(sint32));
		liveObj->stolenCrystalLevels = levels;
		for (sint32 i = 0; i < 6; i++) {
			levels[i] = 0;
		}
	}

	if (carriedObj->type == LegoObject_PowerCrystal) {
		if (liveObj->type == LegoObject_RockMonster) {
			liveObj->stolenCrystalLevels[carriedObj->objLevel]++;
		}
		else {
			Level_IncCrystalsStored();
		}
	}
	else if (carriedObj->type == LegoObject_Ore && liveObj->type != LegoObject_RockMonster) {
		Level_IncOreStored(carriedObj->id);
	}

	carriedObj->carryingThisObject = nullptr;
	LegoObject_Remove(carriedObj);

	if (liveObj->type != LegoObject_RockMonster) {
		AITask_DoRequestObjectCallbacks(liveObj);
	}
}
// <LegoRR.exe @0043a8f0>
/// Add stored crystals one at a time, then request a power-grid refresh. The
/// object argument is unused by the original routine.
void __cdecl LegoRR::LegoObject_AddCrystalsStored(LegoObject* liveObj_unused, uint32 crystalAmount)
{
	uint32 count;
	
	count = crystalAmount;
	crystalAmount--;
	if (count > 0) {
		count = crystalAmount + 1;
		do {
			Level_IncCrystalsStored();
			count--;
		} while (count != 0);
	}
	LegoObject_RequestPowerGridUpdate();
}

// <LegoRR.exe @0043a910>
/// Add unprocessed ore to storage (the original passes ore type zero).
void __cdecl LegoRR::LegoObject_AddOreStored(LegoObject* liveObj_unused, uint32 oreAmount)
{
	uint32 count;
	
	count = oreAmount;
	oreAmount--;
	if (count > 0) {
		count = oreAmount + 1;
		do {
			Level_IncOreStored(0);
			count--;
		} while (count != 0);
	}
}

// <LegoRR.exe @0043a930>
/// Remove this vehicle from the water-vehicle list (clears its slot).
void __cdecl LegoRR::LegoObject_WaterVehicle_Unregister(LegoObject* liveObj)
{
	for (uint32 i = 0; i < objectGlobs.uintCount_c5cc; i++) {
		if (liveObj == objectGlobs.liveObjArray100_c43c[i]) {
			objectGlobs.liveObjArray100_c43c[i] = nullptr;
		}
	}
}
// <LegoRR.exe @0043a960>
/// Track a non-amphibious vehicle that is sitting on a lake block, so the water
/// logic can find it (list capped at 100).
void __cdecl LegoRR::LegoObject_WaterVehicle_Register(LegoObject* liveObj)
{
	if (liveObj->type != LegoObject_Vehicle) {
		return;
	}
	if ((StatsObject_GetStatsFlags1(liveObj) & STATS1_CROSSLAND) != STATS1_NONE) {
		return;
	}

	Point2I blockPos;
	LegoObject_GetBlockPos(liveObj, &blockPos.x, &blockPos.y);

	const Lego_Block* block = &legoGlobs.currLevel->blocks[
		legoGlobs.currLevel->width * blockPos.y + blockPos.x];
	if (block->terrain == Lego_SurfaceType_Lake && objectGlobs.uintCount_c5cc < 100) {
		objectGlobs.liveObjArray100_c43c[objectGlobs.uintCount_c5cc] = liveObj;
		objectGlobs.uintCount_c5cc++;
	}
}
// <LegoRR.exe @0043a9e0>
/// Vehicle registration entry point (the water variant).
void __cdecl LegoRR::LegoObject_RegisterVehicle__callsForWater(LegoObject* liveObj)
{
	LegoObject_WaterVehicle_Register(liveObj);
}
// <LegoRR.exe @0043a9f0>
/// A healthy unencumbered object meeting another object that is carrying a
/// crystal plays the "Stamp" activity (a celebratory stamp, used by rock
/// monsters).
void __cdecl LegoRR::LegoObject_TryStampAtCrystalCarrier(LegoObject* liveObj1, LegoObject* liveObj2)
{
	Point2I blockPos1;
	Point2I blockPos2;
	
	if (((((liveObj1->flags1 & LIVEOBJ1_CARRYING) == LIVEOBJ1_NONE) &&
	       ((liveObj1->flags2 & LIVEOBJ2_THROWING) == LIVEOBJ2_NONE)) &&
	      ((liveObj1->flags1 & (LIVEOBJ1_REPAIRDRAINING | LIVEOBJ1_EXPANDING)) == LIVEOBJ1_NONE)) &&
	     (((liveObj1->health > 0.0f &&
	       ((liveObj2->flags1 & LIVEOBJ1_CARRYING) != LIVEOBJ1_NONE)) &&
	      (liveObj2->carriedObjects[0]->type == LegoObject_PowerCrystal)))) {
		LegoObject_GetBlockPos(liveObj1, &blockPos1.x, &blockPos1.y);
		LegoObject_GetBlockPos(liveObj2, &blockPos2.x, &blockPos2.y);
		
		if (objectGlobs.activityName[0x24] != liveObj1->activityName1) {
			LegoObject_SetActivity(liveObj1, Activity_Stamp, 0);
			LegoObject_UpdateActivityChange(liveObj1);
			liveObj1->flags2 = liveObj1->flags2 | LIVEOBJ2_ATTACKINGPATH;
		}
	}
}
// <LegoRR.exe @0043aab0>
/// A healthy rock monster stamps a path block when it is close enough to it.

void __cdecl LegoRR::LegoObject_RockMonster_TryStampPath(LegoObject* liveObj)
{
	StatsFlags2 sflags2;
	BOOL blockTest;
	Map3D *map;
	float distance;
	Point2F blockWorldPos;
	Point2F objectPos;
	Point2I blockPos;
	
	if (liveObj->type == LegoObject_RockMonster) {
		sflags2 = StatsObject_GetStatsFlags2(liveObj);
		if ((sflags2 & STATS2_ATTACKPATHS) != STATS2_NONE) {
			if (StatsObject_GetPainThreshold(liveObj) < liveObj->health) {
				if (objectGlobs.activityName[Activity_Stamp] != liveObj->activityName1) {
					if ((liveObj->flags1 & LIVEOBJ1_CARRYING) == LIVEOBJ1_NONE) {
						LegoObject_GetBlockPos(liveObj, &blockPos.x, &blockPos.y);
						blockTest = Level_Block_IsPath(&blockPos);
						if (blockTest != 0) {
							blockTest = Level_Block_IsPathBuilding(&blockPos);
							if (blockTest == 0) {
								LegoObject_GetPosition(liveObj, &objectPos.x, &objectPos.y);
								Map3D_BlockToWorldPos(noinline(Lego_GetMap)(), blockPos.x, blockPos.y, &blockWorldPos.x, &blockWorldPos.y);
								
								distance = sqrt((objectPos.x - blockWorldPos.x) * (objectPos.x - blockWorldPos.x) + 
									(objectPos.y - blockWorldPos.y) * (objectPos.y - blockWorldPos.y));
								
								map = noinline(Lego_GetMap)();
								if (distance < Map3D_BlockSize(map) * (1.0f / 3.0f)) {
									LegoObject_SetActivity(liveObj, Activity_Stamp, 0);
									LegoObject_UpdateActivityChange(liveObj);
									liveObj->flags2 = liveObj->flags2 | LIVEOBJ2_ATTACKINGPATH;
								}
							}
						}
					}
				}
			}
		}
	}
	return;
}

// <LegoRR.exe @0043abf0>
void __cdecl LegoRR::LegoObject_AttackPath(LegoObject* liveObj)
{
	Point2I blockPos;
	LegoObject_GetBlockPos(liveObj, &blockPos.x, &blockPos.y);

	// 1-in-5 chance to generate landslides near the stamped block.
	if ((Gods98::Maths_Rand() % 5) == 0) {
		Level_GenerateLandSlideNearBlock(&blockPos, 3, true);
	}

	// Stamp and destroy the path.
	if (Level_Block_IsPath(&blockPos)) {
		Effect_Spawn_SmashPath(liveObj, nullptr);
		AITask_DoClearTypeAction(&blockPos, Message_ClearRemovePathComplete);
		Level_BlockUpdateSurface(Lego_GetLevel(), blockPos.x, blockPos.y, 0);
	}

	// Cause any Mini-Figures carrying crystals within the stamp radius to drop everything.
	LegoObject_RunThroughListsSkipUpgradeParts(LegoObject_Callback_StampMiniFigureWithCrystal, liveObj);
}

// <LegoRR.exe @0043ac90>
bool32 __cdecl LegoRR::LegoObject_Callback_StampMiniFigureWithCrystal(LegoObject* targetObj, void* pStamperObj)
{
	LegoObject* stamperObj = (LegoObject*)pStamperObj;

	if (targetObj->type == LegoObject_MiniFigure && (targetObj->flags1 & LIVEOBJ1_CARRYING) &&
		targetObj->carriedObjects[0]->type == LegoObject_PowerCrystal)
	{

		Point2F stamperPos;
		Point2F targetPos;
		real32 dist;

		LegoObject_GetPosition(stamperObj, &stamperPos.x, &stamperPos.y);

		LegoObject_GetPosition(targetObj, &targetPos.x, &targetPos.y);

		dist = (real32)sqrt((targetPos.x - stamperPos.x) * (targetPos.x - stamperPos.x) +
							(targetPos.y - stamperPos.y) * (targetPos.y - stamperPos.y));
		if (dist < StatsObject_GetStampRadius(stamperObj)) {

			LegoObject_DropCarriedObject(targetObj, false);
			LegoObject_Route_End(targetObj, false);
		}
	}
	return false;
}

// <LegoRR.exe @0043ad50>

LegoRR::LegoObject* __cdecl LegoRR::LegoObject_TryGenerateSlug(LegoObject* originObj, LegoObject_ID objID)
{
	const Point2I* hole;
	LegoObject* slugObj = nullptr;
	if (objectGlobs.slugHoleCount != 0) {
		real32 randAngle = Gods98::Maths_RandRange(0.0f, 6.2831855f);
		Point2F dir;
		Point2I blockPos;
		Point2F blockWorldPos;
		dir.x = (real32)sin(randAngle);
		dir.y = (real32)cos(randAngle);
		if (originObj != nullptr) {
			LegoObject_FindNearestSlugHole(originObj, &blockPos);
		} else {
			const uint32 holeIndex = ((uint32)Gods98::Maths_Rand() % objectGlobs.slugHoleCount);
			hole = &objectGlobs.slugHoleBlocks[holeIndex];
			blockPos.x = hole->x;
			blockPos.y = hole->y;
		}
		Map3D_BlockToWorldPos(noinline(Lego_GetMap)(), blockPos.x, blockPos.y, &blockWorldPos.x, &blockWorldPos.y);
		dir.x *= 12.75f;
		blockWorldPos.x += dir.x;
		dir.y *= 12.75f;
		blockWorldPos.y += dir.y;
		slugObj = LegoObject_CreateInWorld(&legoGlobs.rockMonsterData[objID], LegoObject_RockMonster, objID, 0,
										   blockWorldPos.x, blockWorldPos.y, randAngle);
		if (slugObj != nullptr) {
			slugObj->flags1 |= LIVEOBJ1_EXPANDING;
			slugObj->flags3 &= ~LIVEOBJ3_POWEROFF;
			LegoObject_SetActivity(slugObj, Activity_Emerge, 0);
			LegoObject_UpdateActivityChange(slugObj);
			AITask_DoAnimationWait(slugObj);
			Info_Send(Info_SlugEmerge, nullptr, slugObj, nullptr);
		}
	}
	return slugObj;
}

// <LegoRR.exe @0043aea0>
/// Try up to 1,000 randomly selected blocks when spawning a rock monster.

VC5_SYMPAD_Y(34, 20003);
LegoRR::LegoObject* __cdecl LegoRR::LegoObject_TryGenerateRMonsterAtRandomBlock(void)
{
	const LegoObject_ID objID = noinline(Lego_GetEmergeCreatureID)();
	Point2I dims;
	dims.x = noinline(Lego_GetMap)()->blockWidth;
	dims.y = noinline(Lego_GetMap)()->blockHeight;

	for (uint32 i = 0; i < 1000; ++i) {
		const uint32 bx = static_cast<uint32>(static_cast<sint32>(static_cast<sint16>(Gods98::Maths_Rand())) % dims.x);
		const uint32 by = static_cast<uint32>(static_cast<sint32>(static_cast<sint16>(Gods98::Maths_Rand())) % dims.y);
		LegoObject* rmonsterObj = LegoObject_TryGenerateRMonster(
			legoGlobs.rockMonsterData + objID, LegoObject_RockMonster, objID, bx, by);
		if (rmonsterObj != nullptr)
			return rmonsterObj;
	}
	return nullptr;
}

VC5_SYMPAD_Y(6, 902723);

// <LegoRR.exe @0043af30>
/// Spawn a rock monster from a wall block into the first suitable adjacent ground block.

// Stock form (0x0043af30): local offset/heading arrays (offsets updated in place), scalar world coords, ((g * 10) + (w * 9)) for
// stock's faddp, a named container local for call order, and the if (!found) info chain.
LegoRR::LegoObject* __cdecl LegoRR::LegoObject_TryGenerateRMonster(
	CreatureModel* objModel, LegoObject_Type objType, LegoObject_ID objID, uint32 bx, uint32 by)
{
	const Point2I wallBlockPos = { static_cast<sint32>(bx), static_cast<sint32>(by) };
	if (objType != LegoObject_RockMonster)
		return nullptr;

	if (!Level_Block_IsWall(bx, by) || Level_Block_IsReinforced(bx, by) ||
		Level_Block_IsCorner(bx, by) || Level_Block_IsImmovable(&wallBlockPos) ||
		Level_Block_IsBusy(&wallBlockPos))
	{
		return nullptr;
	}

	Point2I offsets[4] = { { 0, -1 }, { 1, 0 }, { 0, 1 }, { -1, 0 } };
	real32 headings[4] = { 0.0f, 1.5707964f, 3.1415927f, 4.712389f };
	uint32 i;
	for (i = 0; i < 4; i++) {
		offsets[i].x += bx;
		offsets[i].y += by;
		if (Level_Block_IsGround(offsets[i].x, offsets[i].y) &&
			!Level_Block_IsFoundationOrBusyFloor(&offsets[i]) &&
			Lego_GetCrossTerrainType(nullptr, offsets[i].x, offsets[i].y, offsets[i].x, offsets[i].y, false) != 0)
		{
			break;
		}
	}
	if (i >= 4)
		return nullptr;

	real32 wallX, wallY, groundX, groundY;
	Map3D_BlockToWorldPos(noinline(Lego_GetMap)(), bx, by, &wallX, &wallY);
	Map3D_BlockToWorldPos(noinline(Lego_GetMap)(), offsets[i].x, offsets[i].y, &groundX, &groundY);
	groundX = ((groundX * 10.0f) + (wallX * 9.0f)) * 0.05263158f;
	groundY = ((groundY * 10.0f) + (wallY * 9.0f)) * 0.05263158f;

	LegoObject* liveObj = LegoObject_CreateInWorld(objModel, LegoObject_RockMonster, objID, 0,
		groundX, groundY, headings[i]);
	liveObj->flags1 |= LIVEOBJ1_EXPANDING;
	LegoObject_RockMonster_DoWakeUp(liveObj);
	LegoObject_SetActivity(liveObj, Activity_Emerge, 0);
	LegoObject_UpdateActivityChange(liveObj);
	AITask_DoAnimationWait(liveObj);
	Gods98::Container* cont = LegoObject_GetActivityContainer(liveObj);
	SFX_Random_PlaySound3DOnContainer(cont, SFX_RockMonster2, false, true, nullptr);
	Level_Block_SetBusy(&wallBlockPos, true);
	liveObj->targetBlockPos.x = static_cast<real32>(wallBlockPos.x);
	liveObj->targetBlockPos.y = static_cast<real32>(wallBlockPos.y);

	LegoObject_Type namedType;
	LegoObject_ID namedID;
	bool32 found = false;
	if (Lego_GetObjectByName("RockMonster", &namedType, &namedID, nullptr) &&
		namedType == liveObj->type && namedID == liveObj->id)
	{
		Info_Send(Info_RockMonster, nullptr, liveObj, nullptr);
		found = true;
	}
	if (!found) {
		if (Lego_GetObjectByName("Lavamonster", &namedType, &namedID, nullptr) &&
			namedType == liveObj->type && namedID == liveObj->id)
		{
			Info_Send(Info_LavaRockMonster, nullptr, liveObj, nullptr);
			found = true;
		}
	}
	if (!found) {
		if (Lego_GetObjectByName("Icemonster", &namedType, &namedID, nullptr) &&
			namedType == liveObj->type && namedID == liveObj->id)
		{
			Info_Send(Info_IceRockMonster, nullptr, liveObj, nullptr);
			found = true;
		}
	}
	if (found)
		Info_Send(Info_GenericMonster, nullptr, liveObj, nullptr);

	RewardQuota_RockMonsterGenerated();
	return liveObj;
}

VC5_SYMPAD_Y(1, 3967); // symbol-counter phase after the stock-form TryGenerateRMonster body (1 keeps CalculateSpeeds and FP_UpdateMovement)

VC5_SYMPAD_Y(4, 20004);
// <LegoRR.exe @0043b270>
void __cdecl LegoRR::LegoObject_UpdateAll(real32 elapsedGame)
{
	// Were we updating our power grid after the update loop last tick?
	if (objectGlobs.flags & LegoObject_GlobFlags::OBJECT_GLOB_FLAG_POWERUPDATING) {
		Level_PowerGrid_UnpowerPoweredBlocks();
	}

	objectGlobs.flags |= LegoObject_GlobFlags::OBJECT_GLOB_FLAG_UPDATING;

	LegoObject_RunThroughLists(LegoObject_Callback_Update, &elapsedGame, false);
	
	objectGlobs.flags &= ~LegoObject_GlobFlags::OBJECT_GLOB_FLAG_UPDATING;

	// Were we updating our power grid after the update loop last tick?
	if (objectGlobs.flags & LegoObject_GlobFlags::OBJECT_GLOB_FLAG_POWERUPDATING) {
		Level_PowerGrid_UpdateUnpoweredBlockSurfaces();
	}

	// If a recalculation is needed, restart the request for a power grid update.
	if (objectGlobs.flags & LegoObject_GlobFlags::OBJECT_GLOB_FLAG_POWERNEEDSUPDATE) {
		LegoObject_RequestPowerGridUpdate();
		objectGlobs.flags &= ~LegoObject_GlobFlags::OBJECT_GLOB_FLAG_POWERNEEDSUPDATE;
	}
	else {
		// Stop updating power grid if a recalculation is no longer needed.
		objectGlobs.flags &= ~LegoObject_GlobFlags::OBJECT_GLOB_FLAG_POWERUPDATING;
	}

	LegoObject_Flocks_UpdateDestroying(&elapsedGame);

	objectGlobs.s_sound3DUpdateTimer -= elapsedGame;
	if (objectGlobs.s_sound3DUpdateTimer <= 0.0f) {
		objectGlobs.s_sound3DUpdateTimer = 5.0f * STANDARD_FRAMERATE; // Every 5 seconds
		Lego_UpdateAll3DSounds(true);
	}
}

// <LegoRR.exe @0043b320>
void __cdecl LegoRR::LegoObject_RemoveAll(void)
{
	objectGlobs.flags |= LegoObject_GlobFlags::OBJECT_GLOB_FLAG_REMOVING;

	LegoObject_RunThroughListsSkipUpgradeParts(LegoObject_Callback_Remove, nullptr);

	objectGlobs.flags &= ~LegoObject_GlobFlags::OBJECT_GLOB_FLAG_REMOVING;
}

// RunThroughLists wrapper for LegoObject_Remove.
// <LegoRR.exe @0043b350>
bool32 __cdecl LegoRR::LegoObject_Callback_Remove(LegoObject* liveObj, void* unused)
{
	return LegoObject_Remove(liveObj);
}

// <LegoRR.exe @0043b360>
bool32 __cdecl LegoRR::LegoObject_DoPickSphereSelection(uint32 mouseX, uint32 mouseY, LegoObject** selectedObj)
{
	SearchObjectMouseXY_c search;
	search.refObj = selectedObj;
	search.mouseX = (real32)mouseX;
	*selectedObj = nullptr;
	search.mouseY = (real32)mouseY;
	return LegoObject_RunThroughListsSkipUpgradeParts(
		(LegoObject_RunThroughListsCallback)LegoObject_Callback_PickSphereSelection, &search);
}

// <LegoRR.exe @0043b3b0>
/// Mouse picking: cast a ray through the cursor and test it against the object's
/// pick sphere, centred half a collision height below the ground at its position.
/// Buildings test one sphere per footprint tile. Stops the search on a hit.




bool32 __cdecl LegoRR::LegoObject_Callback_PickSphereSelection(LegoObject* liveObj, SearchObjectMouseXY_c* search)
{
	Gods98::Viewport* view = legoGlobs.viewMain;
	Vector4F screenPos = { search->mouseX, search->mouseY, 0.0f, 1.0f };
	if (!LegoObject_IsActive(liveObj, true))
		return false;

	/// NOTE: Vanilla has room for 10 sphere centres and does not bound-check building footprints.
	Vector3F centers[10];
	uint32 centerCount;
	Point2I blockPos;
	LegoObject_GetBlockPos(liveObj, &blockPos.x, &blockPos.y);
	LegoObject_GetPosition(liveObj, &centers[0].x, &centers[0].y);
	centers[0].z = Map3D_GetWorldZ(noinline(Lego_GetMap)(), centers[0].x, centers[0].y);
	centers[0].z = centers[0].z - StatsObject_GetCollHeight(liveObj) * 0.5f;

	if (liveObj->type == LegoObject_Building) {
		Vector3F dir;
		Gods98::Container* cont = LegoObject_GetActivityContainer(liveObj);
		Gods98::Container_GetOrientation(cont, nullptr, &dir, nullptr);
		Direction rotation;
		if (std::fabs(dir.x) > std::fabs(dir.y)) {
			rotation = (dir.x > 0.0f) ? DIRECTION_RIGHT : DIRECTION_LEFT;
		}
		else {
			rotation = (dir.y > 0.0f) ? DIRECTION_UP : DIRECTION_DOWN;
		}

		uint32 shapeCount;
		const Point2I* shapePoints = Building_GetShapePoints(&legoGlobs.buildingData[liveObj->id], &shapeCount);
		const Point2I* shapeBlocks = SelectPlace_TransformShapePoints(&blockPos, shapePoints, shapeCount, rotation);
		centerCount = 0;
		for (uint32 i = 0; i < shapeCount; i++) {
			const Point2I* next = &shapeBlocks[i + 1];
			bool32 dup;
			if (i != (shapeCount - 1) && shapeBlocks[i].x == next->x && shapeBlocks[i].y == next->y) dup = TRUE;
			else dup = FALSE;
			if (!dup) {
				Map3D_BlockToWorldPos(noinline(Lego_GetMap)(), shapeBlocks[i].x, shapeBlocks[i].y, &centers[centerCount].x, &centers[centerCount].y);
				centers[centerCount].z = Map3D_GetWorldZ(noinline(Lego_GetMap)(), centers[centerCount].x, centers[centerCount].y);
				centers[centerCount].z = centers[centerCount].z - StatsObject_GetCollHeight(liveObj) * 0.5f;
				centerCount++;
			}
			else {
				i++;
			}
		}
	}
	else {
		centerCount = 1;
	}

	Vector3F rayNear, rayFar;
	Gods98::Viewport_InverseTransform(view, &rayNear, &screenPos);
	screenPos.z = 1.0f;
	Gods98::Viewport_InverseTransform(view, &rayFar, &screenPos);
	Vector3F rayDir;
	Gods98::Maths_Vector3DSubtract(&rayDir, &rayFar, &rayNear);
	Gods98::Maths_Vector3DNormalize(&rayDir);

	for (uint32 i = 0; i < centerCount; i++) {
		if (Gods98::Maths_RaySphereIntersection(&centers[i], StatsObject_GetPickSphere(liveObj), &rayNear, &rayDir)) {
			*search->refObj = liveObj;
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @0043b6c0>
/// Select every object whose position falls inside the dragged rectangle, then
/// trim the selection to what the player can command together.
void __cdecl LegoRR::LegoObject_DoDragSelection(Gods98::Viewport* view, const Point2F* dragStart, const Point2F* dragEnd)
{
	if (NERPFunc__GetTutorialFlags(nullptr) & TUTORIAL_FLAG_NOOBJECTS)
		return;

	SearchViewportWindow_14 search;
	search.view = view;

	// Stock shape: x picks a value directly (copied through an integer register), y is selected at
	// double precision (both operands loaded, result stored with fstp).
	search.dragStart.x = (dragStart->x < dragEnd->x) ? dragStart->x : dragEnd->x;
	if ((double)dragStart->y < (double)dragEnd->y) search.dragStart.y = (real32)((double)dragStart->y); else search.dragStart.y = (real32)((double)dragEnd->y); // stores in the branches: VC5 cross-jumps them, leaving stock's single fstp at the join
	search.dragEnd.x = (dragStart->x > dragEnd->x) ? dragStart->x : dragEnd->x;
	// Through a local: stock stores this one after the callback arguments are pushed.
	real32 maxY = (real32)(((double)dragStart->y > (double)dragEnd->y) ? (double)dragStart->y : (double)dragEnd->y);
	search.dragEnd.y = maxY;

	LegoObject_RunThroughListsSkipUpgradeParts(
		reinterpret_cast<LegoObject_RunThroughListsCallback>(LegoObject_CallbackDoSelection), &search);

	((void (__cdecl*)(Message_Type, LegoObject*, uint32, const Point2I*))Message_PostEvent)(Message_ReduceSelection, nullptr, 0, nullptr);

}
// The maxY local above moves VC5's symbol counter. The 2 pad symbols that kept Route_SolidBlockCheck,
// Route_AimCarriedObjectAtTarget and LegoObject_Hit on their matching phase are now supplied by the
// stock-form PickSphereSelection body (4 extra front-end symbols); see the pad after CanSupportOxygenForType.

// <LegoRR.exe @0043b770>
/// Post a select message for this object if its projected position lies inside
/// the drag rectangle (edges inclusive). Always continues the search.

bool32 __cdecl LegoRR::LegoObject_CallbackDoSelection(LegoObject* liveObj, SearchViewportWindow_14* search)
{
	Vector3F wPos;
	Vector4F screenPos;
	Gods98::Container* cont = LegoObject_GetActivityContainer(liveObj);
	Gods98::Container_GetPosition(cont, nullptr, &wPos);
	Gods98::Viewport_Transform(search->view, &screenPos, &wPos);
	screenPos.x = screenPos.x / screenPos.w;
	screenPos.y = screenPos.y / screenPos.w;
	if (screenPos.x >= search->dragStart.x && screenPos.y >= search->dragStart.y &&
		screenPos.x <= search->dragEnd.x && screenPos.y <= search->dragEnd.y)
	{
		((void (__cdecl*)(Message_Type, LegoObject*, uint32, const Point2I*))Message_PostEvent)(Message_Select, liveObj, 1, nullptr);
	}
	return false;
}

// Context shared by the first-person LOD search and its object-list callback.
struct LegoObjectFPPolyRangeSearch_c
{
	LegoRR::LegoObject* liveObj; // 0x00
	bool32 onCont; // 0x04
	real32 medPolyRange; // 0x08
	real32 highPolyRange; // 0x0c
	Vector3F origin; // 0x10
};
assert_sizeof_at(LegoObjectFPPolyRangeSearch_c, 0x1c, 4267);

// <LegoRR.exe @0043b820>
void __cdecl LegoRR::LegoObject_SwapPolyFP(LegoObject* liveObj, uint32 cameraNo, bool32 on)
{
	if (liveObj->type == LegoObject_MiniFigure) {
		Creature_SwapPolyFP(liveObj->miniFigure, on, cameraNo);
	}
	else if (liveObj->driveObject != nullptr && liveObj->driveObject->type == LegoObject_MiniFigure) {
		Creature_SwapPolyFP(liveObj->driveObject->miniFigure, on, cameraNo);
	}
}

// <LegoRR.exe @0043b850>

// <LegoRR.exe @0043b850>
void __cdecl LegoRR::LegoObject_FP_SetRanges(LegoObject* liveObj, Gods98::Container* cont, real32 medPolyRange, real32 highPolyRange, bool32 onCont)
{
	LegoObjectFPPolyRangeSearch_c search;
	search.liveObj = liveObj;
	search.onCont = onCont;
	search.medPolyRange = medPolyRange;
	search.highPolyRange = highPolyRange;
	std::memset(&search.origin, 0, sizeof(search.origin));

	if (liveObj->type != LegoObject_MiniFigure && liveObj->driveObject != nullptr &&
		liveObj->driveObject->type == LegoObject_MiniFigure) {
		search.liveObj = liveObj->driveObject;
	}
	if (onCont)
		Gods98::Container_GetPosition(cont, nullptr, &search.origin);

	LegoObject_RunThroughListsSkipUpgradeParts(LegoObject_FP_Callback_SwapPolyMeshParts, &search);
}

bool32 __cdecl LegoRR::LegoObject_FP_Callback_SwapPolyMeshParts(LegoObject* liveObj, void* data)
{
	LegoObjectFPPolyRangeSearch_c* search = (LegoObjectFPPolyRangeSearch_c*)data;
	real32 distance;
	if (liveObj != search->liveObj) {
		if (search->onCont) {
			if (liveObj->polyLOD == LOD_LowPoly) {
				Gods98::Container* cont = LegoObject_GetActivityContainer(liveObj);
				Vector3F position;
				Gods98::Container_GetPosition(cont, nullptr, &position);
				if ((distance = Gods98::Maths_Vector3DDistance(&search->origin, &position)) <= search->highPolyRange) {
					if (liveObj->type == LegoObject_MiniFigure)
						Creature_SwapPolyHigh(liveObj->miniFigure, true);
					else if (liveObj->type == LegoObject_RockMonster)
						Creature_SwapPolyHigh(liveObj->rockMonster, true);
					else if (liveObj->type == LegoObject_Vehicle)
						Vehicle_SwapPolyHigh(liveObj->vehicle, true);
					liveObj->polyLOD = LOD_HighPoly;
					return false;
				}
				if (distance <= search->medPolyRange) {
					if (liveObj->type == LegoObject_MiniFigure)
						Creature_SwapPolyMedium(liveObj->miniFigure, true);
					else if (liveObj->type == LegoObject_RockMonster)
						Creature_SwapPolyMedium(liveObj->rockMonster, true);
					else if (liveObj->type == LegoObject_Vehicle)
						Vehicle_SwapPolyMedium(liveObj->vehicle, true);
					liveObj->polyLOD = LOD_MediumPoly;
				}
			}
		}
		else {
			if (liveObj->polyLOD == LOD_MediumPoly) {
				if (liveObj->type == LegoObject_MiniFigure)
					Creature_SwapPolyMedium(liveObj->miniFigure, false);
				else if (liveObj->type == LegoObject_RockMonster)
					Creature_SwapPolyMedium(liveObj->rockMonster, false);
				else if (liveObj->type == LegoObject_Vehicle)
					Vehicle_SwapPolyMedium(liveObj->vehicle, false);
			}
			else if (liveObj->polyLOD == LOD_HighPoly) {
				if (liveObj->type == LegoObject_MiniFigure)
					Creature_SwapPolyHigh(liveObj->miniFigure, false);
				else if (liveObj->type == LegoObject_RockMonster)
					Creature_SwapPolyHigh(liveObj->rockMonster, false);
				else if (liveObj->type == LegoObject_Vehicle)
					Vehicle_SwapPolyHigh(liveObj->vehicle, false);
			}
			liveObj->polyLOD = LOD_LowPoly;
		}
	}
	return false;
}

// <LegoRR.exe @0043baf0>
/// Check whether this object is busy with an action that prevents waiting.
bool32 __cdecl LegoRR::LegoObject_IsBusy(LegoObject* liveObj)
{
	const LiveFlags1 blockingFlags1 = LIVEOBJ1_UNUSED_10000000 | LIVEOBJ1_TELEPORTINGUP |
		LIVEOBJ1_TELEPORTINGDOWN | LIVEOBJ1_CRUMBLING | LIVEOBJ1_PLACING |
		LIVEOBJ1_CLEARING | LIVEOBJ1_STORING | LIVEOBJ1_GETTINGHIT |
		LIVEOBJ1_GATHERINGROCK | LIVEOBJ1_EXPANDING | LIVEOBJ1_TURNRIGHT |
		LIVEOBJ1_REINFORCING | LIVEOBJ1_DRILLINGSTART | LIVEOBJ1_DRILLING |
		LIVEOBJ1_TURNING | LIVEOBJ1_LIFTING;
	if ((liveObj->flags1 & blockingFlags1) != LIVEOBJ1_NONE)
		return true;

	const LiveFlags2 blockingFlags2 = LIVEOBJ2_FIRINGFREEZER | LIVEOBJ2_FIRINGPUSHER |
		LIVEOBJ2_FIRINGLASER | LIVEOBJ2_BUILDPATH | LIVEOBJ2_THROWN | LIVEOBJ2_THROWING;
	return (liveObj->flags2 & blockingFlags2) != LIVEOBJ2_NONE;
}

// <LegoRR.exe @0043bb20>
/// Update building carry state and attempt deposit when a processor is ready.
void __cdecl LegoRR::LegoObject_UpdateBuildingDeposit(LegoObject* liveObj)
{
	uint32 carryCapacity;
	uint32 carryFrames;
	StatsFlags1 sflags1;

	if (liveObj->type == LegoObject_Building) {
		sflags1 = StatsObject_GetStatsFlags1(liveObj);
		if ((sflags1 & STATS1_PROCESSORE) != STATS1_NONE) {
			carryFrames = liveObj->carryNullFrames;
			carryCapacity = (StatsObject_GetMaxCarry(liveObj) > carryFrames) ? carryFrames : StatsObject_GetMaxCarry(liveObj);
		}
		else {
			carryCapacity = liveObj->numCarriedObjects;
		}
		if (((liveObj->numCarriedObjects < carryCapacity) ||
			((liveObj->flags1 & LIVEOBJ1_STORING) != LIVEOBJ1_NONE)) ||
			((liveObj->flags3 & LIVEOBJ3_UNK_1000000) != LIVEOBJ3_NONE)) {
			liveObj->flags3 = liveObj->flags3 & ~LIVEOBJ3_UNK_1000000;
		}
		else {
			sflags1 = StatsObject_GetStatsFlags1(liveObj);
			if (((sflags1 & STATS1_PROCESSCRYSTAL) != STATS1_NONE) ||
				(sflags1 = StatsObject_GetStatsFlags1(liveObj),
				(sflags1 & STATS1_PROCESSORE) != STATS1_NONE)) {
				LegoObject_TryDepositCarried(liveObj, (LegoObject *)0x0);
				return;
			}
		}
	}
	return;
}

// <LegoRR.exe @0043bbc0>
void __cdecl LegoRR::LegoObject_FinishEnteringWallHole(LegoObject* liveObj)
{
	if (liveObj->type != LegoObject_RockMonster)
		return;

	LegoObject* crystalObj = liveObj->carriedObjects[0];
	if (crystalObj != nullptr && crystalObj->type == LegoObject_PowerCrystal) {
		liveObj->carriedObjects[0] = nullptr;
		liveObj->numCarriedObjects = 0;
		crystalObj->carryingThisObject = nullptr;
		liveObj->flags1 &= ~LIVEOBJ1_CARRYING;
		crystalObj->health = -1.0f;
	}
	if (liveObj->stolenCrystalLevels != nullptr)
		Level_AddStolenCrystals(*liveObj->stolenCrystalLevels);

	liveObj->health = -1.0f;
	liveObj->flags3 |= LIVEOBJ3_REMOVING;
}

// <LegoRR.exe @0043bc40>
void __cdecl LegoRR::LegoObject_UpdateRemoval(LegoObject* liveObj)
{
	VC5_SYMPAD_Y(1, 4495);
	if (liveObj->type != LegoObject_Building) {
		if ((liveObj->flags2 & LIVEOBJ2_FROZEN) != LIVEOBJ2_NONE)
			return;
		if ((liveObj->flags1 & LIVEOBJ1_TELEPORTINGDOWN) != LIVEOBJ1_NONE)
			return;
	}

	if (liveObj->health > 0.0f)
		return;

	StatsFlags1 sflags1 = StatsObject_GetStatsFlags1(liveObj);
	if (((sflags1 & STATS1_ANYTELEPORTER) != STATS1_NONE) &&
		liveObj->teleportDownObject != nullptr &&
		(liveObj->teleportDownObject->flags1 & LIVEOBJ1_TELEPORTINGDOWN) != LIVEOBJ1_NONE)
	{
		liveObj->teleportDownObject->health = -1.0f;
		liveObj->teleportDownObject->flags1 &= ~LIVEOBJ1_TELEPORTINGDOWN;
		LegoObject_FinishArrival(liveObj);
		LegoObject_SetActivity(liveObj->teleportDownObject, Activity_Stand, true);
		LegoObject_UpdateActivityChange(liveObj->teleportDownObject);
	}

	LiveFlags3 lflags3 = liveObj->flags3;
	if ((lflags3 & LIVEOBJ3_REMOVING) != LIVEOBJ3_NONE) {
		if (liveObj->driveObject != nullptr) {
			Interface_ChangeMenu_IfPrimarySelectedVehicle_IsLiveObject(liveObj);
			liveObj->driveObject->flags2 &= ~LIVEOBJ2_DRIVING;
			liveObj->driveObject->driveObject = nullptr;
			liveObj->driveObject = nullptr;
		}
		if (liveObj->type == LegoObject_MiniFigure && (liveObj->flags4 & LIVEOBJ4_UNK_8) != LIVEOBJ4_NONE) {
			ObjectRecall_StoreMiniFigure(liveObj);
		}
		if (liveObj->type == LegoObject_Vehicle) {
			Vehicle_SetUpgradeLevel(liveObj->vehicle, 0);
		}
		LegoObject_DropVehicleCrystalCost(liveObj);
		if (liveObj->type == LegoObject_Boulder) {
			LegoObject_DestroyBoulder_AndCreateExplode(liveObj);
			return;
		}
		if (liveObj->type == LegoObject_Building) {
			Construction_RemoveBuildingObject(liveObj);
			return;
		}
		LegoObject_Remove(liveObj);
		return;
	}

	LegoObject_Type objType = liveObj->type;
	if (objType == LegoObject_RockMonster) {
		StatsFlags2 sflags2 = StatsObject_GetStatsFlags2(liveObj);
		if ((sflags2 & STATS2_SPLITONZEROHEALTH) != STATS2_NONE) {
			if ((liveObj->flags1 & LIVEOBJ1_CRUMBLING) != LIVEOBJ1_NONE)
				return;
			LegoObject_StartCrumbling(liveObj);
			return;
		}
		sflags2 = StatsObject_GetStatsFlags2(liveObj);
		if ((sflags2 & STATS2_USEHOLES) == STATS2_NONE)
			return;
		LegoObject_Interrupt(liveObj, false, true);
		liveObj->flags1 |= LIVEOBJ1_ENTERING_WALLHOLE;
		LegoObject_SetActivity(liveObj, Activity_Enter, false);
		LegoObject_UpdateActivityChange(liveObj);
		return;
	}

	if (objType != LegoObject_MiniFigure && objType != LegoObject_Vehicle && objType != LegoObject_ElectricFence &&
		!(objType == LegoObject_Building && ((liveObj->teleporter_modeFlags & 4) || (liveObj->flags4 & LIVEOBJ4_UNK_8))))
	{
		if (objType == LegoObject_Building) {
			if ((liveObj->flags2 & LIVEOBJ2_GETTINGSERVICED) != LIVEOBJ2_NONE)
				return;
			liveObj->flags2 |= LIVEOBJ2_GETTINGSERVICED;
			Construction_CleanupBuildingFoundation(liveObj);
			LegoObject_SetActivity(liveObj, Activity_Explode, 0);
			LegoObject_UpdateActivityChange(liveObj);
			AITask_StopRepairForObject(liveObj);
			goto done;
		}
		if (objType != LegoObject_PowerCrystal)
			return;
		liveObj->flags3 = lflags3 | LIVEOBJ3_REMOVING;
		return;
	}

	if ((lflags3 & LIVEOBJ3_CANDAMAGE) == LIVEOBJ3_NONE)
		return;
	if ((liveObj->flags1 & LIVEOBJ1_TELEPORTINGUP) != LIVEOBJ1_NONE)
		return;

	{
		const char* actName = liveObj->activityName1;
		Gods98::Container* cont = LegoObject_GetActivityContainer(liveObj);
		if ((liveObj->flags4 & LIVEOBJ4_UNK_8) != LIVEOBJ4_NONE) {
			LegoObject_DropVehicleCrystalCost(liveObj);
		}
		if (liveObj->type == LegoObject_Building) {
			Construction_CleanupBuildingFoundation(liveObj);
		}
		if ((liveObj->flags4 & LIVEOBJ4_ENTRANCEOCCUPIED) != LIVEOBJ4_NONE) {
			LegoObject* teleObj = liveObj->routeToObject;
			if (teleObj != nullptr) {
				teleObj->flags4 &= ~LIVEOBJ4_ENTRANCEOCCUPIED;
			}
			liveObj->routeToObject = nullptr;
		}
		if (liveObj->driveObject != nullptr) {
			Point2I blockPos2;
			LegoObject_GetBlockPos(liveObj, &blockPos2.x, &blockPos2.y);
			StatsFlags3 sflags3 = StatsObject_GetStatsFlags3(liveObj);
			if ((sflags3 & STATS3_CARRYVEHICLES) != STATS3_NONE &&
				(liveObj->flags1 & LIVEOBJ1_CARRYING) != LIVEOBJ1_NONE &&
				liveObj->carriedObjects[0] != nullptr &&
				Lego_GetCrossTerrainType(liveObj->carriedObjects[0], blockPos2.x, blockPos2.y, blockPos2.x, blockPos2.y, true) == 0)
			{
				liveObj->carriedObjects[0]->health = -1.0f;
			}
			sflags1 = StatsObject_GetStatsFlags1(liveObj);
			if ((sflags1 & STATS1_CANBEDRIVEN) == STATS1_NONE ||
				Lego_GetCrossTerrainType(liveObj->driveObject, blockPos2.x, blockPos2.y, blockPos2.x, blockPos2.y, true) != 0)
			{
				Interface_ChangeMenu_IfPrimarySelectedVehicle_IsLiveObject(liveObj);
				liveObj->driveObject->flags2 &= ~LIVEOBJ2_DRIVING;
				if (liveObj->driveObject->type == LegoObject_MiniFigure) {
					Creature_SetActivity(liveObj->driveObject->miniFigure, objectGlobs.activityName[Activity_Stand], 0.0f);
				}
				liveObj->driveObject->driveObject = nullptr;
				liveObj->driveObject = nullptr;
			}
			else {
				liveObj->driveObject->health = -1.0f;
			}
		}
		if (liveObj->type == LegoObject_ElectricFence) {
			ElectricFence_RemoveFence(liveObj);
		}
		Point2I blockPos;
		LegoObject_GetBlockPos(liveObj, &blockPos.x, &blockPos.y);
		objType = liveObj->type;
		if (objType == LegoObject_MiniFigure || objType == LegoObject_Vehicle || objType == LegoObject_Building) {
			Info_Send(Info_GenericDeath, nullptr, nullptr, &blockPos);
		}
		objType = liveObj->type;
		if (objType == LegoObject_MiniFigure) {
			Info_Send(Info_LegoManDeath, nullptr, nullptr, &blockPos);
		}
		else if (objType == LegoObject_Vehicle) {
			Info_Send(Info_VehicleDeath, nullptr, nullptr, &blockPos);
		}
		else if (objType == LegoObject_Building) {
			Info_Send(Info_BuildingDeath, nullptr, nullptr, &blockPos);
		}
		if ((liveObj->flags2 & LIVEOBJ2_THROWN) != LIVEOBJ2_NONE) {
			LegoObject_Interrupt(liveObj, true, true);
		}
		else {
			LegoObject_Interrupt(liveObj, false, true);
			Gods98::Container_SetActivity(cont, actName);
			liveObj->activityName2 = liveObj->activityName1;
		}
		liveObj->flags1 |= LIVEOBJ1_TELEPORTINGUP;
		cont = Gods98::Container_Clone(legoGlobs.contMiniTeleportUp);
		liveObj->contMiniTeleportUp = cont;
		Gods98::Container_SetAnimationTime(cont, 0.0f);
		Gods98::Container_Hide(liveObj->contMiniTeleportUp, false);
		Gods98::Container_SetPosition(liveObj->contMiniTeleportUp, LegoObject_GetActivityContainer(liveObj), 0.0f, 0.0f, 0.0f);
		Gods98::Container_SetOrientation(liveObj->contMiniTeleportUp, nullptr, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, -1.0f);
		if (liveObj->type == LegoObject_Building) {
			real32 collRadius = StatsObject_GetCollRadius(liveObj);
			if (collRadius <= 0.0f) {
				collRadius = 4.0f;
			}
			if (collRadius > 0.0f) {
				Gods98::Container_AddScale(liveObj->contMiniTeleportUp, Gods98::Container_Combine::Before,
										   collRadius * 0.25f, 1.0f, collRadius * 0.25f);
			}
		}
	}
done:
	Message_DeselectObject(liveObj);
	Message_RemoveObjectReference(liveObj);
}

// <LegoRR.exe @0043c200>
/// Can this producer keep the existing consumers and this new type supplied?
bool32 __cdecl LegoRR::LegoObject_CanSupportOxygenForType(
	LegoObject_Type consumerType, LegoObject_ID consumerID,
	LegoObject_Type producerType, LegoObject_ID producerID)
{
	if (Stats_GetOxygenCoef(consumerType, consumerID) == 0.0f) {
		return true;
	}
	real32 totalOxygenCoef = 0.0f;
	LegoObject_RunThroughListsSkipUpgradeParts(
		(int (__cdecl *)(LegoObject *, void *))LegoObject_Callback_SumOfOxygenCoefs, 
		&totalOxygenCoef);
	if (Stats_GetOxygenCoef(producerType, producerID) + Stats_GetOxygenCoef(consumerType, consumerID) + totalOxygenCoef <= 0.0f)
		return false;
	return true;
}

VC5_SYMPAD_Y(1, 4699); // symbol-counter phase after CanSupportOxygenForType with the stock-form PickSphereSelection body (moved from before it)
// <LegoRR.exe @0043c280>
/// Accumulate oxygen use/production from active objects; continue enumeration.
bool32 __cdecl LegoRR::LegoObject_Callback_SumOfOxygenCoefs(LegoObject* liveObj, real32* oxygenCoef)
{
	if (liveObj->type == LegoObject_Building && !LegoObject_IsActive(liveObj, false))
		return false;
	*oxygenCoef += StatsObject_GetOxygenCoef(liveObj);
	return false;
}

// DRAW MODE: Only Draw API drawing calls can be used within this function.
// DATA: bool32* inRadarMapView
// <LegoRR.exe @0043c2f0>

bool32 __cdecl LegoRR::LegoObject_Callback_UpdateRadarSurvey(LegoObject* liveObj, void* pInRadarMapView)
{
	// Stock form: inRadarMapView is read only when drawing, no dummy initialisers, signed radius
	// (fimul), and the map/radar getters are the out-of-line functions. (Stock computes the range
	// before the scanner test. Computed straight into range, VC5 splits the test into
	// mov al,[mem]/test al; computing into a temp and copying it keeps stock's fused
	// test byte [mem] scheduled before the store.)
	const real32 cycle = objectGlobs.radarSurveyCycleTimer * (1.0f / OBJECT_SURVEY_CYCLEDURATION);
	const real32 range = cycle;
	if (!(liveObj->abilityFlags & ABILITY_FLAG_SCANNER))
		return false;

	sint32 surveyRadius = StatsObject_GetSurveyRadius(liveObj);
	if (surveyRadius == 0)
		return false;

	if (liveObj->type == LegoObject_Building && !LegoObject_IsActive(liveObj, false))
		return false;

	if (0.0f == objectGlobs.radarSurveyCycleTimer) { // stock loads the constant and compares against the timer
		Point2I blockPos;
		LegoObject_GetBlockPos(liveObj, &blockPos.x, &blockPos.y);
		Level_Block_SurveyRadius(&blockPos, surveyRadius);
	}
	else if (*static_cast<bool32*>(pInRadarMapView)) {
		Point2F centerPos;
		LegoObject_GetPosition(liveObj, &centerPos.x, &centerPos.y);
		RadarMap_DrawSurveyDotCircle(noinline(Lego_GetRadarMap)(), &centerPos,
									 ((real32)(Map3D_BlockSize(noinline(Lego_GetMap)()) * range)) * surveyRadius, 1.0f - range);
	}
	return false;
}

VC5_SYMPAD_Y(3, 4798); // symbol-counter phase after the stock-form UpdateRadarSurvey body

// <LegoRR.exe @0043c3e0>
/// Can an attacking mini-figure stop its route and fire at the current rock-monster target?
bool32 __cdecl LegoRR::LegoObject_CanFireAtRockMonster(LegoObject* liveObj)
{
	if (liveObj != nullptr) {
		switch (liveObj->type) {
		case LegoObject_MiniFigure:
			if (liveObj->aiTask != nullptr && liveObj->aiTask->taskType == AITask_Type_AttackRockMonster &&
				Weapon_LegoObject_WithinWeaponRange(liveObj, liveObj->aiTask->targetObject) &&
				!Weapon_LegoObject_IsLineOfSightBlocked(liveObj, liveObj->aiTask->targetObject))
			{
				return true;
			}
			break;
		}
	}
	VC5_SYMPAD_Y(1, 4816);
	return false;
}

// <LegoRR.exe @0043c440>
/// Return the best available beam weapon in vanilla's preference order.
LegoRR::Weapon_KnownType __cdecl LegoRR::LegoObject_GetEquippedBeam(LegoObject* liveObj)
{
	if (LegoObject_HasToolEquipped(liveObj, LegoObject_ToolType_Laser))
		return Weapon_KnownType_Laser;
	if (LegoObject_HasToolEquipped(liveObj, LegoObject_ToolType_PusherGun))
		return Weapon_KnownType_Pusher;
	if (LegoObject_HasToolEquipped(liveObj, LegoObject_ToolType_FreezerGun))
		return Weapon_KnownType_Freezer;
	return static_cast<Weapon_KnownType>(0);
}

// <LegoRR.exe @0043c490>
bool32 __cdecl LegoRR::LegoObject_IsTargetActiveAndValidWeapon(LegoObject*, LegoObject* routeToObject, Weapon_KnownType knownWeapon)
{
	return LegoObject_IsActive(routeToObject, true) && knownWeapon != Weapon_KnownType_None;
}

// <LegoRR.exe @0043c4c0>
void __cdecl LegoRR::LegoObject_FireAtRockMonsterTarget(LegoObject* liveObj)
{
	if (liveObj->routeToObject != nullptr) {
		const Weapon_KnownType knownWeapon = LegoObject_GetEquippedBeam(liveObj);
		if (LegoObject_IsTargetActiveAndValidWeapon(liveObj, liveObj->routeToObject, knownWeapon)) {
			LegoObject_FireBeamWeaponAtObject(liveObj, liveObj->routeToObject, knownWeapon);
		}
	}
	liveObj->flags2 &= ~LIVEOBJ2_ATTACKINGMONSTER;
	AITask_LiveObject_CompleteTask(liveObj, AITask_Type_AttackRockMonster, nullptr, true);
}

// <LegoRR.exe @0043c530>
void __cdecl LegoRR::LegoObject_UpdateAttackRockMonsterTask(LegoObject* liveObj)
{
	if (liveObj != nullptr && (liveObj->type - 2) == 0 && liveObj->aiTask != nullptr && liveObj->aiTask->taskType == AITask_Type_AttackRockMonster) {
		liveObj->flags2 |= LIVEOBJ2_ATTACKINGMONSTER;
		LegoObject_FireAtRockMonsterTarget(liveObj);
	}
}

// <LegoRR.exe @0043c570>
void __cdecl LegoRR::LegoObject_UpdatePowerConsumption(LegoObject* liveObj)
{
	int crystalDrainedAmount;
	BOOL checkOk;
	StatsFlags2 sflags2;
	int crystals;
	Point2I blockPos;
	
	if ((liveObj->type == LegoObject_Building) &&
		((liveObj->flags3 & LIVEOBJ3_POWEROFF) == 0)) {
		
		crystalDrainedAmount = StatsObject_GetCrystalDrain(liveObj);
		LegoObject_GetBlockPos(liveObj, &blockPos.x, &blockPos.y);
		
		sflags2 = StatsObject_GetStatsFlags2(liveObj);
		if ((sflags2 & STATS2_GENERATEPOWER) == 0) {
			sflags2 = StatsObject_GetStatsFlags2(liveObj);
			if ((sflags2 & STATS2_SELFPOWERED) == 0) {
				checkOk = Construction_PowerGrid_DrainAdjacentBlocks(&blockPos, crystalDrainedAmount);
				if (checkOk == 0) {
					liveObj->flags3 = liveObj->flags3 & ~LIVEOBJ3_HASPOWER;
					Bubble_ShowPowerOff(liveObj);
					return;
				}
			}
		}
		
		liveObj->flags3 = liveObj->flags3 | LIVEOBJ3_HASPOWER;
		sflags2 = StatsObject_GetStatsFlags2(liveObj);
		if ((sflags2 & STATS2_GENERATEPOWER) != 0) {
			checkOk = LegoObject_IsActive(liveObj, FALSE);
			if (checkOk != 0) {
				crystals = Level_GetCrystalCount(TRUE);
				if (crystals != 0) {
					Construction_PowerGrid_PowerAdjacentBlocks(&blockPos);
				}
			}
		}
	}
}

// <LegoRR.exe @0043c650>
bool32 __cdecl LegoRR::LegoObject_CheckCanSteal(LegoObject* liveObj)
{
	uint32 capacity;
	StatsFlags1 sflags1;
	
	sflags1 = StatsObject_GetStatsFlags1(liveObj);
	if ((sflags1 & STATS1_CANSTEAL) != 0) {
		capacity = StatsObject_GetCapacity(liveObj);
		if (((capacity != 0) && (liveObj->stolenCrystalLevels != nullptr)) &&
		   (capacity = StatsObject_GetCapacity(liveObj), (uint32)*liveObj->stolenCrystalLevels >= capacity)) {
			return false;
		}
		if ((liveObj->flags3 & LIVEOBJ3_POWEROFF) == 0) {
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @0043c6b0>

void __cdecl LegoRR::LegoObject_UpdateElapsedTimes(LegoObject* liveObj, real32 elapsed)
{
	real32 newElapsedTime2;
	real32 lastElapsedTime2;
	real32 lastElapsedTime1;
	LegoObject_Type objType;
	
	newElapsedTime2 = elapsed + liveObj->elapsedTime2;
	lastElapsedTime2 = liveObj->elapsedTime2;
	lastElapsedTime1 = liveObj->elapsedTime1;
	liveObj->elapsedTime2 = newElapsedTime2;
	objType = liveObj->type;
	liveObj->elapsedTime1 = elapsed + liveObj->elapsedTime1;
	liveObj->eatWaitTimer = elapsed + liveObj->eatWaitTimer;
	
	if (objType == LegoObject_MiniFigure) {
		if (noinline(Lego_GetObjectUpgradeTime)((LegoObject_Type)0x2) != 0.0f) {
			if (noinline(Lego_GetObjectUpgradeTime)(liveObj->type) <= liveObj->elapsedTime2) {
				if (lastElapsedTime2 < noinline(Lego_GetObjectUpgradeTime)(liveObj->type)) {
					Info_Send(Info_CanUpgradeMinifigure, (char*)0x0, liveObj, (Point2I*)0x0);
				}
			}
		}
		if (noinline(Lego_GetTrainTime)() != 0.0f) {
			if (noinline(Lego_GetTrainTime)() <= liveObj->elapsedTime1) {
				if (lastElapsedTime1 < noinline(Lego_GetTrainTime)()) {
					Info_Send(Info_CanTrainMinifigure, (char*)0x0, liveObj, (Point2I*)0x0);
					return;
				}
			}
		}
	}
	else if (((objType == LegoObject_PowerCrystal) || (objType == LegoObject_Ore) ||
	          (objType == LegoObject_Barrier) ||
	          (objType == LegoObject_ElectricFence && (liveObj->flags2 & LIVEOBJ2_ACTIVEELECTRICFENCE) == 0))
	         && (newElapsedTime2 >= 750.0f && lastElapsedTime2 < 750.0f)) {
		liveObj->elapsedTime2 = 0.0f;
		AITask_LiveObject_RequestCollectNearby(liveObj);
	}
}

void __cdecl vcm_00484c90(const void* a, const void* b, int c);

// <LegoRR.exe: no separate copy>

// Inline real32 read: gives stock's `fld [mem]; push ecx; fstp [esp]` float argument push.
static __inline real32 Object_CBU_ReadReal(const real32* p) { return *p; }
bool32 __cdecl LegoRR::LegoObject_Callback_Update(LegoObject* liveObj, void* pElapsed)
{
	real32 elapsed = *(real32*)pElapsed;

	bool32 shouldStopDrillSound = true;
	bool32 reinforcingFinished;

	//bool32 reinforcingFinished = false; // dummy init
	real32 dummyOutTransSpeed; // stock: one function-scope slot, never initialised

	// Assigned to but never used.
	//static LegoObject* s_currentUpdateObject = nullptr;
	s_currentUpdateObject = liveObj;
	//liveObj_00 = liveObj;

	// Used for LIVEOBJ2_DAMAGESHAKING flag.
	//static real32 s_objectDamageShakeTimer = 1.0f;

	LegoObject_UpdateElapsedTimes(liveObj, elapsed);

	if (liveObj->flags4 & LIVEOBJ4_UNK_200000) {
		// Some kind of update/end/change activity flag.
		liveObj->activityName1 = nullptr;
		LegoObject_UpdateActivityChange(liveObj);
		liveObj->flags4 &= ~LIVEOBJ4_UNK_200000;
	}

	if (liveObj->flags2 & LIVEOBJ2_FROZEN) {
		// Object can't do anything else while frozen.
		if (liveObj->freezeTimer <= 0.0f) {
			LegoObject_ExpireFreeze(liveObj);
		}
		liveObj->freezeTimer -= elapsed;
		return false;
	}

	if (liveObj->flags4 & LIVEOBJ4_UNK_40000) {
		Gods98::Container* cont = LegoObject_GetActivityContainer(liveObj);
		if (cont != nullptr) {
			const SFX_ID engineSFXID = StatsObject_GetEngineSound(liveObj);
			if (engineSFXID != SFX_NULL) {
				liveObj->engineSoundHandle = SFX_Random_PlaySound3DOnContainer(cont, engineSFXID, true, true, nullptr);
				liveObj->flags4 |= LIVEOBJ4_ENGINESOUNDPLAYING;
			}
		}
		liveObj->flags4 &= ~LIVEOBJ4_UNK_40000;
	}

	if ((legoGlobs.flags2 & GAME2_CALLTOARMS) && LegoObject_MiniFigureHasBeamEquipped2(liveObj)) {
		// Update MiniFigure with Call-to-arms behavior?
		Bubble_ShowCallToArms(liveObj);
		liveObj->flags4 |= LIVEOBJ4_CALLTOARMS;
	}
	else {
		Bubble_SetCallToArmsTimer(liveObj, 0.0f);
		liveObj->flags4 &= ~LIVEOBJ4_CALLTOARMS;
	}

	if (liveObj->type == LegoObject_Vehicle && (liveObj->flags4 & LIVEOBJ4_DOCKOCCUPIED) &&
		liveObj->routeToObject == nullptr && liveObj->driveObject == nullptr)
	{
		liveObj->flags4 &= ~LIVEOBJ4_DOCKOCCUPIED;
		LegoObject_WaterVehicle_Register(liveObj);
	}

	if (liveObj->type == LegoObject_MiniFigure || liveObj->type == LegoObject_Vehicle) {
		Lego_Level* level = noinline(Lego_GetLevel)();
		Point2I blockPos; // (stock: uninitialised)
		LegoObject_GetBlockPos(liveObj, &blockPos.x, &blockPos.y);
		if (blockValue(level, blockPos.x, blockPos.y).flags2 & BLOCK2_EMERGE_TRIGGER) {
			Level_HandleEmergeTriggers(level, &blockPos, nullptr);
		}
	}

	LegoObject_UpdateBuildingDeposit(liveObj);

	if (liveObj->type == LegoObject_MiniFigure && (liveObj->flags2 & LIVEOBJ2_DRIVING) &&
		liveObj->driveObject != nullptr && liveObj->driveObject->type == LegoObject_Vehicle)
	{
		Creature_SetAnimationTime(liveObj->miniFigure, Vehicle_GetAnimationTime(liveObj->driveObject->vehicle));

	}
	else {
		// dummyOutTransSpeed is only passed to a function as a dummy output argument.
		dummyOutTransSpeed = LegoObject_MoveAnimation(liveObj, elapsed);
	}

	if (StatsObject_GetStatsFlags1(liveObj) & STATS1_ANYTELEPORTER) {
		LegoObject_UpdateTeleporter(liveObj);
	}

	if (liveObj->type != LegoObject_Building || LegoObject_IsActive(liveObj, false)) {
		Level_ConsumeObjectOxygen(liveObj, elapsed);
	}

	if (objectGlobs.flags & LegoObject_GlobFlags::OBJECT_GLOB_FLAG_POWERUPDATING) {
		LegoObject_UpdatePowerConsumption(liveObj);
	}
	else {
		liveObj->flags3 &= ~LIVEOBJ3_UNK_40000000;
	}

	if (liveObj->flags1 & LIVEOBJ1_TELEPORTINGUP) {
		if (liveObj->contMiniTeleportUp != nullptr) {
			Gods98::Container* cont = LegoObject_GetActivityContainer(liveObj);
			Gods98::Container_AddTranslation(cont, Gods98::Container_Combine::After, 0.0f, 0.0f, -elapsed);
			const real32 animOverrun = Gods98::Container_MoveAnimation(liveObj->contMiniTeleportUp, elapsed);
			if (animOverrun > 0.0f) {
				// Teleport animation finished. Done teleporting up.
				liveObj->health = -1.0f;
				liveObj->flags3 |= LIVEOBJ3_REMOVING;
				liveObj->flags1 &= ~LIVEOBJ1_TELEPORTINGUP;
				Gods98::Container_Remove(liveObj->contMiniTeleportUp);
			}
		}
		else {
			// Teleporting, but no teleport animation, so finish instantly??
			// This seems bugged, since it doesn't unset the LIVEOBJ1_TELEPORTINGUP flag.
			// Nor does it set health to -1.0f.
			liveObj->flags3 |= LIVEOBJ3_REMOVING;
		}
		return false;
	}

	if (liveObj->flags1 & LIVEOBJ1_DRILLING) {

		if (liveObj->flags1 & LIVEOBJ1_DRILLINGSTART) {
			Gods98::Container* cont = LegoObject_GetActivityContainer(liveObj);
			liveObj->drillSoundHandle = SFX_Random_PlaySound3DOnContainer(cont, StatsObject_GetDrillSoundType(liveObj, false), true, true, nullptr);

			liveObj->flags4 |= LIVEOBJ4_DRILLSOUNDPLAYING;
			liveObj->flags1 &= ~LIVEOBJ1_DRILLINGSTART;
		}

		// Stock form: target is re-read from targetBlockPos at every use, routeBlockPos is read
		// before the check, and the stop-drill-sound tail is written out on both paths (VC5
		// tail-merges the two copies).
		Gods98::Container* drillCont;
		sint32 routeBlockX, routeBlockY;
		if (liveObj->routeBlocks != nullptr) {
			const Point2I* rbp = &liveObj->routeBlocks[liveObj->routeBlocksCurrent].blockPos;
			routeBlockX = rbp->x;
			routeBlockY = rbp->y;
		}
		real32 drillNullPosY, drillNullPosX; // (stock: uninitialised)
		sint32 drillNullBlockX, drillNullBlockY;

		if (liveObj->routeBlocks == nullptr ||
			!LiveObject_CanDrillBlock(liveObj, (sint32)liveObj->targetBlockPos.x, (sint32)liveObj->targetBlockPos.y,
												(liveObj->flags3 & LIVEOBJ3_UNK_2000000), true))
		{
			liveObj->flags1 &= ~LIVEOBJ1_DRILLING;
			liveObj->flags3 &= ~LIVEOBJ3_UNK_2000000;

			drillCont = LegoObject_GetActivityContainer(liveObj);
			SFX_Sound3D_StopSound(liveObj->drillSoundHandle);
			liveObj->flags4 &= ~LIVEOBJ4_DRILLSOUNDPLAYING;
			/// TODO: What is happening with the drill sound here?
			///       We're stopping it then playing it again without storing the handle...
			SFX_Random_PlaySound3DOnContainer(drillCont, StatsObject_GetDrillSoundType(liveObj, true), false, true, nullptr);

			vcm_00484c90(nullptr, nullptr, 0); // logf_removed (File_ErrorFile, an empty stub in stock)

			liveObj->flags3 &= ~LIVEOBJ3_UNK_4000;
		}
		else if (LegoObject_GetDrillNullPosition(liveObj, &drillNullPosX, &drillNullPosY)) {

			if (liveObj->type == LegoObject_MiniFigure) {

				// logf_removed (File_ErrorFile, an empty stub in stock)
				vcm_00484c90(Creature_GetDrillNull(liveObj->miniFigure), Lego_GetCurrentCamera_Container(), 0);

			}

			real32 drillTime = StatsObject_GetDrillTimeType(liveObj, Lego_GetBlockTerrain((sint32)liveObj->targetBlockPos.x, (sint32)liveObj->targetBlockPos.y));
			if ((StatsObject_GetStatsFlags1(liveObj) & STATS1_SINGLEWIDTHDIG) &&
				(liveObj->flags3 & LIVEOBJ3_UNK_2000000))
			{
				drillTime /= 2.0f;
			}

			if (Level_Block_Damage((sint32)liveObj->targetBlockPos.x, (sint32)liveObj->targetBlockPos.y, drillTime, elapsed)) {
				if (LiveObject_CanDrillBlock(liveObj, (sint32)liveObj->targetBlockPos.x, (sint32)liveObj->targetBlockPos.y,
															(liveObj->flags3 & LIVEOBJ3_UNK_2000000), true))
				{
					Point2I target = {
						(sint32)liveObj->targetBlockPos.x,
						(sint32)liveObj->targetBlockPos.y,
					};
					bool32 wallDestroyed;
					if (liveObj->flags3 & LIVEOBJ3_UNK_2000000) {
						wallDestroyed = Level_DestroyWallConnection(noinline(Lego_GetLevel)(), (uint32)target.x, (uint32)target.y);
					}
					else {
						wallDestroyed = Level_DestroyWall(noinline(Lego_GetLevel)(), (uint32)routeBlockX, (uint32)routeBlockY, false);
					}

					if (wallDestroyed) {
						AITask_LiveObject_CompleteTask(liveObj, AITask_Type_Dig, nullptr, true);
						liveObj->flags1 &= ~LIVEOBJ1_DRILLING;

						Level_Block_SetBusy(&target, false);

						if (liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].actionByte == ROUTE_ACTION_UNK_1) {
							liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].actionByte = ROUTE_ACTION_NONE;
						}

						drillCont = LegoObject_GetActivityContainer(liveObj);
						SFX_Sound3D_StopSound(liveObj->drillSoundHandle);
						liveObj->flags4 &= ~LIVEOBJ4_DRILLSOUNDPLAYING;
						/// TODO: What is happening with the drill sound here?
						///       We're stopping it then playing it again without storing the handle...
						SFX_Random_PlaySound3DOnContainer(drillCont, StatsObject_GetDrillSoundType(liveObj, true), false, true, nullptr);

						vcm_00484c90(nullptr, nullptr, 0); // logf_removed (File_ErrorFile, an empty stub in stock)

						liveObj->flags3 &= ~LIVEOBJ3_UNK_4000;
					}
				}
			}
			else {

				if (Lego_WorldToBlockPos_NoZ(drillNullPosX, drillNullPosY, &drillNullBlockX, &drillNullBlockY) &&
					drillNullBlockX == routeBlockX && drillNullBlockY == routeBlockY)
				{
					liveObj->flags3 |= LIVEOBJ3_UNK_4000;
				}
			}
		}
	}

	if (liveObj->flags2 & LIVEOBJ2_PUSHED) {
		LegoObject_UpdatePushing(liveObj, elapsed);
	}

	if ((liveObj->flags2 & LIVEOBJ2_DAMAGESHAKING) && elapsed > 0.0f) {
		Gods98::Container* cont = LegoObject_GetActivityContainer(liveObj);
		if (cont != nullptr) {
			Vector3F dir, up;
			Gods98::Container_GetOrientation(cont, nullptr, &dir, &up);
			Gods98::Maths_Vector3DScale(&up, &up, 10.0f);

			Vector3F rngVec;
			Gods98::Maths_Vector3DRandom(&rngVec);

			/// FIXME: We shouldn't be using a static variable here if this flag is used by more than one object at a time.
			Gods98::Maths_Vector3DAdd(&up, &up, &rngVec);
			Gods98::Maths_Vector3DScale(&up, &up, 0.1f * s_objectDamageShakeTimer);
			up.z = -1.0f;

			/// TODO: Do we not need to normalize up before passing it to SetOrientation?
			Gods98::Container_SetOrientation(cont, nullptr, dir.x, dir.y, dir.z, up.x, up.y, up.z);

			s_objectDamageShakeTimer -= elapsed * 0.16f;
			if (s_objectDamageShakeTimer < 0.0f) {
				s_objectDamageShakeTimer = 1.0f;
				liveObj->flags2 &= ~LIVEOBJ2_DAMAGESHAKING;
			}
		}
	}

	if (liveObj->flags1 & LIVEOBJ1_CRUMBLING) {
		LegoObject_FinishRockMonsterCrumble(liveObj);
		goto objectupdate_end;
	}

	if (liveObj->flags1 & LIVEOBJ1_SLIPPING) {
		if (liveObj->animTime > 0.0f) {
			liveObj->flags1 &= ~LIVEOBJ1_SLIPPING;
		}
		goto objectupdate_end;
	}

	if (liveObj->flags4 & LIVEOBJ4_UNK_1000) {
		if (liveObj->animTime > 0.0f) {
			liveObj->flags4 &= ~LIVEOBJ4_UNK_1000;
			liveObj->flags4 |= LIVEOBJ4_UNK_2000;
		}
		goto objectupdate_end;
	}

	if (liveObj->flags4 & LIVEOBJ4_UNK_4000) {
		if (liveObj->animTime > 0.0f) {
			liveObj->flags4 &= ~LIVEOBJ4_UNK_4000;
			LegoObject_SetActivity(liveObj, Activity_Stand, 0);
		}
		goto objectupdate_end;
	}

	if (liveObj->flags4 & LIVEOBJ4_UNK_2000) {
		LegoObject_SetActivity(liveObj, Activity_Open, 0);
		goto objectupdate_end;
	}

	if (liveObj->flags2 & LIVEOBJ2_PUSHED) {
		// Can't do anything while pushed?
		goto objectupdate_end;
	}

	/// TODO: Is this flag name accurate?
	if (liveObj->flags1 & LIVEOBJ1_TURNING) {
		/// FIXME: Is turning not based on elapsed time???
		if (liveObj->flags1 & LIVEOBJ1_TURNRIGHT) {
			if (liveObj->animTime > 0.0f) {
				Gods98::Container* cont = LegoObject_GetActivityContainer(liveObj);
				Gods98::Container_AddRotation(cont, Gods98::Container_Combine::Before, 0.0f, 1.0f, 0.0f, (M_PI / 2.0f));
				Gods98::Container_SetAnimationTime(cont, 0.0f);
				liveObj->flags1 &= ~LIVEOBJ1_TURNRIGHT;
			}
		}
		else if (liveObj->animTime > 0.0f) {
			Gods98::Container* cont = LegoObject_GetActivityContainer(liveObj);
			// Stock form: two calls (VC5 merges their common tail), not a ternary angle.
			if (objectGlobs.activityName[Activity_TurnLeft] == liveObj->activityName1 ||
				objectGlobs.activityName[Activity_CarryTurnLeft] == liveObj->activityName1)
			{
				Gods98::Container_AddRotation(cont, Gods98::Container_Combine::Before, 0.0f, 1.0f, 0.0f, -(M_PI / 2.0f));
			}
			else {
				Gods98::Container_AddRotation(cont, Gods98::Container_Combine::Before, 0.0f, 1.0f, 0.0f, (M_PI / 2.0f));
			}

			liveObj->flags1 &= ~LIVEOBJ1_TURNING;
			liveObj->flags1 |= LIVEOBJ1_MOVING;

			if (liveObj->routeBlocksTotal != 0) {
				if ((liveObj->flags1 & LIVEOBJ1_RUNNINGAWAY) && liveObj->type == LegoObject_MiniFigure) {
					LegoObject_SetActivity(liveObj, Activity_RunPanic, 0);
				}
				else {
					LegoObject_SetActivity(liveObj, Activity_Route, 0);
				}
			}
			else {
				LegoObject_SetActivity(liveObj, Activity_Stand, 0);
			}
		}
		goto objectupdate_end;
	}

	if (liveObj->flags2 & LIVEOBJ2_DEPARTING) {
		LegoObject_TryDepart(liveObj);
		goto objectupdate_end;
	}

	if (liveObj->flags1 & LIVEOBJ1_CANTDO) {
		if (liveObj->animTime > 0.0f) {
			liveObj->flags1 &= ~LIVEOBJ1_CANTDO;
		}
		goto objectupdate_end;
	}

	if (liveObj->flags1 & LIVEOBJ1_UNUSED_10000000) {
		if (liveObj->animTime > 0.0f) {
			Gods98::Container* cont = LegoObject_GetActivityContainer(liveObj);
			liveObj->flags1 &= ~LIVEOBJ1_UNUSED_10000000;
			Gods98::Container_SetOrientation(cont, nullptr, Object_CBU_ReadReal(&liveObj->dirVector_2c8.x), Object_CBU_ReadReal(&liveObj->dirVector_2c8.y), 0.0f, 0.0f, 0.0f, -1.0f);
			LegoObject_SetActivity(liveObj, Activity_Stand, 0);
		}
		goto objectupdate_end;
	}

	if (liveObj->flags2 & LIVEOBJ2_FIRINGLASER) {
		if (liveObj->flags2 & LIVEOBJ2_TRIGGERFRAMECALLBACK) {
			LegoObject_CreateWeaponProjectile(liveObj, Weapon_KnownType_Laser);
		}
		if (liveObj->animTime > 0.0f) {
			liveObj->flags2 &= ~LIVEOBJ2_FIRINGLASER;

			if (!(liveObj->flags2 & LIVEOBJ2_ACTIVITYCHANGING)) {
				LegoObject_CreateWeaponProjectile(liveObj, Weapon_KnownType_Laser);
			}
		}
		goto objectupdate_end;
	}

	if (liveObj->flags4 & LIVEOBJ4_UNK_8000) {
		if (liveObj->animTime > 0.0f) {
			liveObj->flags4 &= ~LIVEOBJ4_UNK_8000;

			if (liveObj->routeToObject != nullptr) {
				Gods98::Container* cont = LegoObject_GetDepositNull(liveObj->routeToObject);
				if (cont != nullptr) {
					Vector3F wPos, dir;
					Gods98::Container_GetPosition(cont, nullptr, &wPos);
					Gods98::Container_GetOrientation(cont, nullptr, &dir, nullptr);

					// Stock: the object's own activity container is moved onto the deposit null.
					Gods98::Container_SetPosition(LegoObject_GetActivityContainer(liveObj), nullptr, wPos.x, wPos.y,
												  (real32)(Map3D_GetWorldZ(noinline(Lego_GetMap)(), wPos.x, wPos.y)));
					Gods98::Container_SetOrientation(LegoObject_GetActivityContainer(liveObj), nullptr, dir.x, dir.y, dir.z, 0.0f, 0.0f, -1.0f);

				}

				LegoObject_DoOpeningClosing(liveObj->routeToObject, false);
			}
			LegoObject_SetActivity(liveObj, Activity_Stand, 0);
		}
		goto objectupdate_end;
	}

	if (liveObj->flags2 & LIVEOBJ2_UNK_80000000) {
		if (liveObj->routeToObject != nullptr) {
			Gods98::Container* cont = LegoObject_GetActivityContainer(liveObj);
			Gods98::Container* routeToCont = LegoObject_GetActivityContainer(liveObj->routeToObject);
			LegoObject* routeToObj = liveObj->routeToObject;

			Vector3F wPos, dir, up;
			Gods98::Container_GetPosition(routeToCont, nullptr, &wPos);
			Gods98::Container_GetOrientation(routeToCont, nullptr, &dir, &up);
			Gods98::Container_SetPosition(cont, nullptr, wPos.x, wPos.y, wPos.z);
			Gods98::Container_SetOrientation(cont, nullptr, dir.x, dir.y, dir.z, up.x, up.y, up.z);

			if (liveObj->animTime > 0.0f) {
				routeToObj->carriedObjects[routeToObj->numCarriedObjects] = liveObj;
				routeToObj->carriedObjects[routeToObj->numCarriedObjects]->carryingThisObject = routeToObj;
				routeToObj->carriedObjects[routeToObj->numCarriedObjects]->carryingIndex = routeToObj->numCarriedObjects;

				routeToObj->flags1 |= LIVEOBJ1_CARRYING;
				LegoObject_DoOpeningClosing(routeToObj, false);
				routeToObj->numCarriedObjects++;

				liveObj->flags2 &= ~LIVEOBJ2_UNK_80000000;
				LegoObject_SetActivity(liveObj, Activity_Stand, 0);
				AITask_LiveObject_CompleteTask(liveObj, AITask_Type_FindLoad, nullptr, true);

				routeToObj->flags4 &= ~LIVEOBJ4_UNK_10000;
			}
		}
		else {
			liveObj->flags2 &= ~LIVEOBJ2_UNK_80000000;
		}
		goto objectupdate_end;
	}

	if (liveObj->flags2 & LIVEOBJ2_RECHARGING) {
		if (liveObj->animTime > 0.0f) {
			liveObj->flags2 &= ~LIVEOBJ2_RECHARGING;

			if (liveObj->flags1 & LIVEOBJ1_CARRYING) {
				liveObj->carriedObjects[0]->flags3 &= ~LIVEOBJ3_POWEROFF;

				Vector3F wPos;
				Gods98::Container_GetPosition(LegoObject_GetActivityContainer(liveObj->carriedObjects[0]), nullptr, &wPos);
				SFX_Random_PlaySound3DOnContainer(nullptr, SFX_CrystalRecharge, false, false, &wPos);
				LegoObject_SetCrystalPoweredColour(liveObj->carriedObjects[0], true);
			}
		}
		goto objectupdate_end;
	}

	if (liveObj->flags2 & LIVEOBJ2_FIRINGPUSHER) {
		if (liveObj->flags2 & LIVEOBJ2_TRIGGERFRAMECALLBACK) {
			LegoObject_CreateWeaponProjectile(liveObj, Weapon_KnownType_Pusher);
		}

		if (liveObj->animTime > 0.0f) {
			liveObj->flags2 &= ~LIVEOBJ2_FIRINGPUSHER;

			if (!(liveObj->flags2 & LIVEOBJ2_ACTIVITYCHANGING)) {
				LegoObject_CreateWeaponProjectile(liveObj, Weapon_KnownType_Pusher);
			}
		}
		goto objectupdate_end;
	}

	if (liveObj->flags2 & LIVEOBJ2_FIRINGFREEZER) {
		if (liveObj->flags2 & LIVEOBJ2_TRIGGERFRAMECALLBACK) {
			LegoObject_CreateWeaponProjectile(liveObj, Weapon_KnownType_Freezer);
		}

		if (liveObj->animTime > 0.0f) {
			liveObj->flags2 &= ~LIVEOBJ2_FIRINGFREEZER;

			if (!(liveObj->flags2 & LIVEOBJ2_ACTIVITYCHANGING)) {
				LegoObject_CreateWeaponProjectile(liveObj, Weapon_KnownType_Freezer);
			}
		}
		goto objectupdate_end;
	}

	if (liveObj->flags1 & LIVEOBJ1_UNK_800) {
		if (liveObj->type == LegoObject_RockMonster && Creature_CheckThrowNull(liveObj->rockMonster)) {
			LegoObject_RockMonster_ResumeGatherAfterThrowFailure(liveObj);
		}

		if (liveObj->animTime > 0.0f) {
			liveObj->flags1 &= ~LIVEOBJ1_UNK_800;
		}
		goto objectupdate_end;
	}

	if (liveObj->flags1 & LIVEOBJ1_UNK_4000) {
		LegoObject* routeToObj = liveObj->routeToObject;
		if (routeToObj != nullptr && !(routeToObj->flags1 & LIVEOBJ1_STORING) &&
			!(routeToObj->flags3 & LIVEOBJ3_UNK_1000000) && routeToObj->numCarriedObjects != routeToObj->carryNullFrames)
		{
			liveObj->flags1 &= ~LIVEOBJ1_UNK_4000;
			liveObj->flags1 |= LIVEOBJ1_STORING;

		}
		goto objectupdate_end;
	}

	if (liveObj->flags1 & LIVEOBJ1_STORING) {
		if (liveObj->animTime > 0.0f) {
			liveObj->flags1 &= ~LIVEOBJ1_STORING;

			AITask_LiveObject_CompleteTask(liveObj, AITask_Type_Deposit, liveObj, true);
			LegoObject_ProccessCarriedObjects(liveObj);
		}
		else if (liveObj->routeToObject != nullptr) {
			liveObj->routeToObject->flags3 |= LIVEOBJ3_UNK_1000000;
		}
		goto objectupdate_end;
	}

	if (liveObj->flags1 & LIVEOBJ1_RESTING) {
		if (liveObj->animTime > 0.0f) {
			liveObj->flags1 &= ~LIVEOBJ1_RESTING;
			liveObj->flags3 &= ~LIVEOBJ3_UNK_4000;
		}
		goto objectupdate_end;
	}

	if (liveObj->flags2 & LIVEOBJ2_ATTACKINGPATH) {
		if (liveObj->flags2 & LIVEOBJ2_TRIGGERFRAMECALLBACK) {
			LegoObject_AttackPath(liveObj);
		}

		if (liveObj->animTime > 0.0f) {
			liveObj->flags2 &= ~LIVEOBJ2_ATTACKINGPATH;

			AITask_LiveObject_CompleteTask(liveObj, AITask_Type_AttackPath, nullptr, true);
			if (!(liveObj->flags2 & LIVEOBJ2_ACTIVITYCHANGING)) {
				LegoObject_AttackPath(liveObj);
			}
		}
		goto objectupdate_end;
	}

	if (liveObj->flags2 & LIVEOBJ2_BUMPDAMAGING) {
		if (liveObj->flags2 & LIVEOBJ2_TRIGGERFRAMECALLBACK) {
			LegoObject_BumpDamageRouteObject(liveObj);
		}

		if (liveObj->animTime > 0.0f) {
			liveObj->flags2 &= ~LIVEOBJ2_BUMPDAMAGING;

			if (!(liveObj->flags2 & LIVEOBJ2_ACTIVITYCHANGING)) {
				LegoObject_BumpDamageRouteObject(liveObj);
			}
		}
		goto objectupdate_end;
	}

	if (liveObj->flags2 & LIVEOBJ2_WAKINGUP) {
		if (liveObj->animTime > 0.0f) {
			liveObj->flags2 &= ~LIVEOBJ2_WAKINGUP;
			liveObj->flags3 &= ~LIVEOBJ3_POWEROFF;
		}
		goto objectupdate_end;
	}

	if (liveObj->flags1 & LIVEOBJ1_REPAIRDRAINING) {
		if ((StatsObject_GetStatsFlags2(liveObj) & STATS2_DRAINPOWER) && liveObj->routeToObject != nullptr &&
			!(liveObj->routeToObject->flags4 & LIVEOBJ4_UNK_10))
		{
			if (LegoObject_IsActive(liveObj->routeToObject, false)) {
				Info_Send(Info_PowerDrain, nullptr, liveObj->routeToObject, nullptr);
				Lego_SetCallToArmsOn(true);
			}
			liveObj->routeToObject->flags4 |= LIVEOBJ4_UNK_10;
			LegoObject_RequestPowerGridUpdate();
		}

		if ((liveObj->flags2 & LIVEOBJ2_TRIGGERFRAMECALLBACK) && LegoObject_UpdateRepairDrain(liveObj)) {
			liveObj->flags2 &= ~LIVEOBJ2_UNK_80000;
		}

		if (liveObj->animTime > 0.0f) {
			if (!(liveObj->flags2 & LIVEOBJ2_ACTIVITYCHANGING) && LegoObject_UpdateRepairDrain(liveObj)) {
				liveObj->flags2 &= ~LIVEOBJ2_UNK_80000;

				AITask_LiveObject_CompleteTask(liveObj, AITask_Type_Repair, nullptr, true);
			}

			if (liveObj->flags2 & LIVEOBJ2_UNK_80000) {
				Gods98::Container* cont = LegoObject_GetActivityContainer(liveObj);
				Gods98::Container_SetAnimationTime(cont, liveObj->animTime);
			}
			else {
				liveObj->flags1 &= ~LIVEOBJ1_REPAIRDRAINING;

				if (liveObj->routeToObject != nullptr) {
					liveObj->routeToObject->flags4 &= ~LIVEOBJ4_UNK_10;
					LegoObject_RequestPowerGridUpdate();
					liveObj->routeToObject = nullptr;
				}
				AITask_LiveObject_CompleteTask(liveObj, AITask_Type_Repair, nullptr, true);
			}
		}
		goto objectupdate_end;
	}

	if (liveObj->flags1 & LIVEOBJ1_EATING) {
		if (liveObj->animTime > 0.0f) {
			if (LegoObject_Add25EnergyAndSetHealth(liveObj)) {
				liveObj->flags1 &= ~LIVEOBJ1_EATING;

				AITask_LiveObject_CompleteTask(liveObj, AITask_Type_Eat, nullptr, true);
				AITask_LiveObject_CompleteTask(liveObj, AITask_Type_GotoEat, nullptr, true);
			}
			else {
				Gods98::Container* cont = LegoObject_GetActivityContainer(liveObj);
				Gods98::Container_SetAnimationTime(cont, liveObj->animTime);
			}
		}
		goto objectupdate_end;
	}

	if (liveObj->flags2 & LIVEOBJ2_GETTINGTOOL) {
		liveObj->flags2 &= ~LIVEOBJ2_GETTINGTOOL;

		if (liveObj->aiTask != nullptr) {
			LegoObject_MiniFigure_EquipTool(liveObj, liveObj->aiTask->toolType);
			AITask_LiveObject_CompleteTask(liveObj, AITask_Type_GetTool, nullptr, true);
		}
		goto objectupdate_end;
	}

	if (liveObj->flags2 & LIVEOBJ2_TRAINING) {
		if (liveObj->animTime > 0.0f) {
			liveObj->flags2 &= ~LIVEOBJ2_TRAINING;

			AITask_LiveObject_CompleteTask(liveObj, AITask_Type_Train, nullptr, true);
		}
		goto objectupdate_end;
	}

	if (liveObj->flags2 & LIVEOBJ2_UPGRADING) {
		if (liveObj->type == LegoObject_MiniFigure) {
			if (liveObj->routeToObject != nullptr) {
				const real32 animTime = Creature_GetAnimationTime(liveObj->miniFigure);
				const real32 upgradeTime = StatsObject_GetUpgradeTime(liveObj);
				const real32 upgradeDuration = StatsObject_GetFunctionCoef(liveObj->routeToObject) * upgradeTime;
				if (animTime >= upgradeDuration) {
					AITask_LiveObject_CompleteTask(liveObj, AITask_Type_Upgrade, nullptr, true);
					LegoObject_SetActivity(liveObj, Activity_Stand, 0);
					LegoObject_UpdateActivityChange(liveObj);
					const uint32 newObjLevel = liveObj->objLevel + 1;
					const uint32 maxObjLevels = Stats_GetLevels(liveObj->type, liveObj->id);
					if (newObjLevel < maxObjLevels) {
						StatsObject_SetObjectLevel(liveObj, newObjLevel);
						HelpWindow_RecallDependencies(liveObj->type, liveObj->id, liveObj->objLevel, false);
					}
					liveObj->routeToObject = nullptr;
					liveObj->flags2 &= ~LIVEOBJ2_UPGRADING;
				}
			}
			else {
				liveObj->flags2 &= ~LIVEOBJ2_UPGRADING;
			}
			goto objectupdate_end;
		}

		if (liveObj->animTime > 0.0f) {

			if (liveObj->routeToObject == nullptr ||
				!(StatsObject_GetStatsFlags2(liveObj->routeToObject) & STATS2_UPGRADEBUILDING))
			{
				liveObj->flags2 &= ~LIVEOBJ2_UPGRADING;
			}
			else if (!(liveObj->routeToObject->flags2 & LIVEOBJ2_UPGRADING)) {

				AITask_LiveObject_CompleteTask(liveObj, AITask_Type_Upgrade, nullptr, true);

				if ((uint32)Level_GetOreCount(false) >= Stats_GetUpgradeCostOre(liveObj->type, liveObj->id, liveObj->upgradingType)) {
					LegoObject_CompleteVehicleUpgrade(liveObj);
					Level_SubtractOreStored(false, Stats_GetUpgradeCostOre(liveObj->type, liveObj->id, liveObj->upgradingType));
				}
				else {
					if ((uint32)Level_GetOreCount(true) >= Stats_GetUpgradeCostStuds(liveObj->type, liveObj->id, liveObj->upgradingType)) {
						LegoObject_CompleteVehicleUpgrade(liveObj);
						Level_SubtractOreStored(true, Stats_GetUpgradeCostStuds(liveObj->type, liveObj->id, liveObj->upgradingType));
					}
				}

				liveObj->routeToObject->interactObject = nullptr;
				liveObj->routeToObject = nullptr;
				liveObj->flags2 &= ~LIVEOBJ2_UPGRADING;
			}
		}
		goto objectupdate_end;
	}

	if (liveObj->flags1 & LIVEOBJ1_PLACING) {
		Gods98::Container* cont = LegoObject_GetActivityContainer(liveObj);
		Gods98::Container_ForceAnimationUpdate(cont);

		if ((liveObj->flags2 & LIVEOBJ2_TRIGGERFRAMECALLBACK) && (liveObj->flags1 & LIVEOBJ1_CARRYING) &&
			liveObj->carriedObjects[0] != nullptr)
		{
			Vector3F wPos;
			Gods98::Container_GetPosition(LegoObject_GetActivityContainer(liveObj->carriedObjects[0]), nullptr, &wPos);

			// Stock form: one call per type (VC5 merges their common tail).
			if (liveObj->carriedObjects[0]->type == LegoObject_Ore) {
				SFX_Random_PlaySound3DOnContainer(nullptr, SFX_PlaceOre, false, false, &wPos);
			}
			else if (liveObj->carriedObjects[0]->type == LegoObject_PowerCrystal) {
				SFX_Random_PlaySound3DOnContainer(nullptr, SFX_PlaceCrystal, false, false, &wPos);
			}
			else {
				SFX_Random_PlaySound3DOnContainer(nullptr, SFX_Place, false, false, &wPos);
			}
		}

		if (liveObj->animTime > 0.0f) {
			liveObj->flags1 &= ~LIVEOBJ1_PLACING;

			LegoObject_DropCarriedObject(liveObj, true);
		}
		goto objectupdate_end;
	}

	if (liveObj->flags1 & LIVEOBJ1_GETTINGHIT) {
		if (liveObj->animTime > 0.0f) {
			liveObj->flags1 &= ~LIVEOBJ1_GETTINGHIT;
		}
		goto objectupdate_end;
	}

	if (liveObj->carryingThisObject != nullptr) {
		goto objectupdate_end;
	}

	if ((liveObj->flags1 & LIVEOBJ1_MOVING) && LegoObject_CanFireAtRockMonster(liveObj)) {
		LegoObject_Route_End(liveObj, true);
		LegoObject_UpdateAttackRockMonsterTask(liveObj);
		goto objectupdate_end;
	}

	if (liveObj->flags1 & LIVEOBJ1_MOVING) {
		LegoObject_Route_UpdateMovement(liveObj, elapsed);
		LegoObject_UpdateCarryingEnergy(liveObj, elapsed);
		LegoObject_RockMonster_TryStampPath(liveObj);

		if (liveObj->flags2 & LIVEOBJ2_ATTACKINGMONSTER) {
			if (!Weapon_LegoObject_WithinWeaponRange(liveObj, liveObj->aiTask->targetObject) ||
				Weapon_LegoObject_IsLineOfSightBlocked(liveObj, liveObj->aiTask->targetObject))
			{
				liveObj->flags2 &= ~LIVEOBJ2_ATTACKINGMONSTER;
			}
			else {
				LegoObject_FireAtRockMonsterTarget(liveObj);
			}
			goto objectupdate_end;
		}

		if (liveObj->flags1 & LIVEOBJ1_DRILLING) {
			const Point2I target = {
				(sint32)liveObj->targetBlockPos.x,
				(sint32)liveObj->targetBlockPos.y,
			};
			LegoObject_SetActivity(liveObj, Activity_Drill, 0);
			Level_Block_SetBusy(&target, true);
			goto objectupdate_end;
		}

		if (liveObj->flags1 & LIVEOBJ1_LIFTING) {
			LegoObject_SetActivity(liveObj, Activity_Reverse, 0);
			goto objectupdate_end;
		}

		if (liveObj->flags2 & LIVEOBJ2_TRAINING) {
			LegoObject_SetActivity(liveObj, Activity_Train, 0);
			goto objectupdate_end;
		}

		if (liveObj->flags2 & LIVEOBJ2_RECHARGING) {
			LegoObject_SetActivity(liveObj, Activity_Recharge, 0);
			goto objectupdate_end;
		}

		if (liveObj->flags1 & LIVEOBJ1_CLEARING) {
			// repeatCount = (liveObj->type != LegoObject_MiniFigure) - 1 & 2;
			LegoObject_SetActivity(liveObj, Activity_Clear, (liveObj->type == LegoObject_MiniFigure ? 2 : 0));
			goto objectupdate_end;
		}

		if (liveObj->flags2 & LIVEOBJ2_UNK_80000000) {
			LegoObject_SetActivity(liveObj, Activity_FloatOn, 0);
			goto objectupdate_end;
		}

		if (liveObj->flags2 & LIVEOBJ2_UNK_4) {
			if (liveObj->routeToObject != nullptr) {
				LegoObject_ClearDockOccupiedFlag(liveObj, liveObj->routeToObject);
			}
			goto objectupdate_end;
		}

		if (liveObj->flags1 & LIVEOBJ1_REINFORCING) {
			const Point2I target = {
				(sint32)liveObj->targetBlockPos.x,
				(sint32)liveObj->targetBlockPos.y,
			};
			Level_Block_SetBusy(&target, true);
			LegoObject_SetActivity(liveObj, Activity_Reinforce, legoGlobs.ReinforceHits);
			goto objectupdate_end;
		}

		if (liveObj->flags1 & LIVEOBJ1_PLACING) {
			LegoObject_SetActivity(liveObj, Activity_Place, 0);
			goto objectupdate_end;
		}

		if (liveObj->flags1 & LIVEOBJ1_ENTERING_WALLHOLE) {
			const Point2I target = {
				(sint32)liveObj->targetBlockPos.x,
				(sint32)liveObj->targetBlockPos.y,
			};
			if (!(StatsObject_GetStatsFlags2(liveObj) & STATS2_USEHOLES) &&
				!Level_Block_IsWall((uint32)target.x, (uint32)target.y))
			{
				liveObj->flags1 &= ~LIVEOBJ1_ENTERING_WALLHOLE;
				liveObj->flags2 |= LIVEOBJ2_DEPARTING;
			}
			else if (Level_Block_IsReinforced((uint32)target.x, (uint32)target.y)) {
				LegoObject_SetActivity(liveObj, Activity_EnterRein, 0);
				if (!LegoObject_UpdateActivityChange(liveObj)) {
					LegoObject_SetActivity(liveObj, Activity_Enter, 0);
					LegoObject_UpdateActivityChange(liveObj);
				}

				if (StatsObject_GetStatsFlags2(liveObj) & STATS2_REMOVEREINFORCEMENT) {
					Level_Block_RemoveReinforcement(&target);
				}
			}
			else {
				LegoObject_SetActivity(liveObj, Activity_Enter, 0);
			}
			goto objectupdate_end;
		}

		if (liveObj->flags1 & LIVEOBJ1_REPAIRDRAINING) {
			LegoObject_SetActivity(liveObj, Activity_Repair, 0);
			goto objectupdate_end;
		}

		if (liveObj->flags2 & LIVEOBJ2_ATTACKINGPATH) {
			LegoObject_SetActivity(liveObj, Activity_Stamp, 0);
			goto objectupdate_end;
		}

		if (liveObj->flags2 & LIVEOBJ2_UPGRADING) {
			if (liveObj->type == LegoObject_MiniFigure) {
				LegoObject_SetActivity(liveObj, Activity_Train, 100);
			}
			else {
				LegoObject_SetActivity(liveObj, Activity_Upgrade, 0);
				LegoObject_SetActivity(liveObj->routeToObject, Activity_Upgrade, 0);
				LegoObject_UpdateActivityChange(liveObj->routeToObject);
				liveObj->routeToObject->flags2 |= LIVEOBJ2_UPGRADING;
			}
			goto objectupdate_end;
		}

		if (liveObj->flags1 & LIVEOBJ1_EATING) {
			LegoObject_SetActivity(liveObj, Activity_Eat, 0);
			goto objectupdate_end;
		}

		if (liveObj->flags1 & LIVEOBJ1_GATHERINGROCK) {
			if (liveObj->routeToObject == nullptr || liveObj->routeToObject->carryingThisObject != nullptr) {
				liveObj->flags1 &= ~LIVEOBJ1_GATHERINGROCK;
			}
			else {
				LegoObject_SetActivity(liveObj, Activity_Collect, 0);
				if (liveObj->type == LegoObject_RockMonster) {
					if (liveObj->routeToObject->type == LegoObject_Boulder) {
						LegoObject_SetActivity(liveObj, Activity_Gather, 0);
					}
					else if (liveObj->routeToObject->type == LegoObject_PowerCrystal) {
						LegoObject_SetActivity(liveObj, Activity_Eat, 0);
					}
				}

				liveObj->carriedObjects[liveObj->numCarriedObjects] = liveObj->routeToObject;
				liveObj->routeToObject = nullptr;
				liveObj->carriedObjects[liveObj->numCarriedObjects]->carryingThisObject = liveObj;
				liveObj->carriedObjects[liveObj->numCarriedObjects]->carryingIndex = liveObj->numCarriedObjects;

				liveObj->flags1 |= LIVEOBJ1_CARRYING;
				AITask_LiveObject_CompleteTask(liveObj, AITask_Type_Collect, liveObj->carriedObjects[liveObj->numCarriedObjects], true);
				AITask_DoAnimationWait(liveObj);
				liveObj->numCarriedObjects++;
			}
			goto objectupdate_end;
		}

		if (liveObj->flags1 & LIVEOBJ1_STORING) {
			LegoObject_SetActivity(liveObj, Activity_Deposit, 0);

			LegoObject* routeToObj = liveObj->routeToObject;
			if (routeToObj != nullptr && ((StatsObject_GetStatsFlags1(routeToObj) & STATS1_PROCESSCRYSTAL) ||
										  (StatsObject_GetStatsFlags1(routeToObj) & STATS1_PROCESSORE)))
			{
				if (!(liveObj->routeToObject->flags1 & LIVEOBJ1_STORING) && !(liveObj->routeToObject->flags3 & LIVEOBJ3_UNK_1000000) &&
					liveObj->routeToObject->numCarriedObjects != liveObj->routeToObject->carryNullFrames)
				{
					liveObj->routeToObject->flags3 |= LIVEOBJ3_UNK_1000000;
				}
				else {
					liveObj->flags1 &= ~LIVEOBJ1_STORING;
					liveObj->flags1 |= LIVEOBJ1_UNK_4000;
				}
			}
			goto objectupdate_end;
		}

		if (liveObj->flags1 & LIVEOBJ1_UNK_800) {
			LegoObject_SetActivity(liveObj, Activity_Throw, 0);
			goto objectupdate_end;
		}

		if ((liveObj->flags1 & LIVEOBJ1_TURNING) || (liveObj->flags1 & LIVEOBJ1_RESTING)) {
			goto objectupdate_end;
		}

		if (liveObj->flags1 & LIVEOBJ1_CARRYING) {
			Point2I blockPos; // (stock: uninitialised)
			LegoObject_GetBlockPos(liveObj, &blockPos.x, &blockPos.y);

			const uint32 rubbleLayers = Level_Block_GetRubbleLayers(&blockPos);
			if ((rubbleLayers > (LEGO_RUBBLELAYERCOUNT - 2) ||
				 blockValue(legoGlobs.currLevel, blockPos.x, blockPos.y).terrain == Lego_SurfaceType_Lake) &&
				(liveObj->flags3 & LIVEOBJ3_CANROUTERUBBLE))
			{
				LegoObject_SetActivity(liveObj, Activity_CarryRubble, 0);
			}
			else {
				LegoObject_SetActivity(liveObj, Activity_Carry, 0);
			}
			goto objectupdate_end;
		}

		if (liveObj->flags1 & LIVEOBJ1_CANTDO) {
			LegoObject_Route_End(liveObj, false);
			LegoObject_SetActivity(liveObj, Activity_CantDo, 1);
			goto objectupdate_end;
		}

		if (liveObj->flags1 & LIVEOBJ1_MOVING) {
			Point2I blockPos; // (stock: uninitialised)
			LegoObject_GetBlockPos(liveObj, &blockPos.x, &blockPos.y);

			if ((liveObj->flags1 & LIVEOBJ1_RUNNINGAWAY) && liveObj->type == LegoObject_MiniFigure) {
				LegoObject_SetActivity(liveObj, Activity_RunPanic, 0);
			}
			else {
				const uint32 rubbleLayers = Level_Block_GetRubbleLayers(&blockPos);
				if ((rubbleLayers > (LEGO_RUBBLELAYERCOUNT - 2) ||
					 blockValue(legoGlobs.currLevel, blockPos.x, blockPos.y).terrain == Lego_SurfaceType_Lake) &&
					(liveObj->flags3 & LIVEOBJ3_CANROUTERUBBLE))
				{
					LegoObject_SetActivity(liveObj, Activity_RouteRubble, 0);
				}
				else {
					LegoObject_SetActivity(liveObj, Activity_Route, 0);
				}
			}
			goto objectupdate_end;
		}

		// End of large LIVEOBJ1_MOVING block (not the block just above this).
		goto objectupdate_end;
	}

	if (liveObj->flags1 & LIVEOBJ1_TELEPORTINGDOWN) {
		if (liveObj->animTime > 0.0f) {
			liveObj->flags1 &= ~LIVEOBJ1_TELEPORTINGDOWN;

			if (liveObj->type == LegoObject_Vehicle) {
				LegoObject_SetActivity(liveObj, Activity_Route, 0);
				LegoObject_UpdateActivityChange(liveObj);
			}
			LegoObject_SetActivity(liveObj, Activity_Stand, 0);
			LegoObject_FinishArrival(liveObj);
		}
		LegoObject_UpdateWorldStickyPosition(liveObj, elapsed);

		Gods98::Container* cont = LegoObject_GetActivityContainer(liveObj);
		if (cont != nullptr) {
			// Change up orientation to (0.0f, 0.0f, -1.0f).
			Vector3F dir;
			Gods98::Container_GetOrientation(cont, nullptr, &dir, nullptr);
			Gods98::Container_SetOrientation(cont, nullptr, dir.x, dir.y, dir.z, 0.0f, 0.0f, -1.0f);
		}
		goto objectupdate_end;
	}

	{
		if (LegoObject_Update_Reinforcing(liveObj, elapsed, &reinforcingFinished)) {
			if (reinforcingFinished) {
				AITask_LiveObject_CompleteTask(liveObj, AITask_Type_Reinforce, nullptr, true);
			}
			goto objectupdate_end;
		}
	}

	if (liveObj->flags1 & LIVEOBJ1_EXPANDING) {
		if (liveObj->animTime > 0.0f) {
			liveObj->flags1 &= ~LIVEOBJ1_EXPANDING;

			if (LegoObject_IsRockMonsterCanGather(liveObj)) {
				const Point2I target = {
					(sint32)liveObj->targetBlockPos.x,
					(sint32)liveObj->targetBlockPos.y,
				};
				// Message_Argument is passed by value as a plain 32-bit word (its constructor is not inlined here).
				typedef void (__cdecl* PostEventFunc)(Message_Type, LegoObject*, uint32, const Point2I*);
				((PostEventFunc)Message_PostEvent)(Message_GenerateRockMonsterComplete, liveObj, 0, nullptr);
				Level_Block_SetBusy(&target, false);
			}
		}
		goto objectupdate_end;
	}

	if (liveObj->flags2 & LIVEOBJ2_GETTINGSERVICED) {
		if (liveObj->animTime > 0.0f) {
			liveObj->flags2 &= ~LIVEOBJ2_GETTINGSERVICED;
			liveObj->flags3 |= LIVEOBJ3_REMOVING;
		}
		goto objectupdate_end;
	}

	if (liveObj->flags2 & LIVEOBJ2_UNK_4) {
		liveObj->flags2 &= ~LIVEOBJ2_UNK_4;

		LegoObject* routeToObj = liveObj->routeToObject;

		AITask_LiveObject_CompleteTask(liveObj, AITask_Type_FindDriver, nullptr, true);

		liveObj->flags2 |= LIVEOBJ2_DRIVING;
		routeToObj->flags4 &= ~LIVEOBJ4_ENTRANCEOCCUPIED;
		if (routeToObj->routeToObject != nullptr) {
			routeToObj->routeToObject->flags4 &= ~LIVEOBJ4_ENTRANCEOCCUPIED;
		}
		routeToObj->flags2 &= ~LIVEOBJ2_FINDINGDRIVER;

		routeToObj->routeToObject = nullptr;
		liveObj->driveObject = routeToObj;
		routeToObj->driveObject = liveObj;
		liveObj->routeToObject = nullptr;

		Interface_ChangeMenu_IfVehicleMounted_IsLiveObject(liveObj->driveObject);
		LegoObject_UpdateWorldStickyPosition(liveObj, elapsed);

		routeToObj->activityName2 = nullptr;
		LegoObject_UpdateActivityChange(routeToObj);

		goto objectupdate_end;
	}

	if (liveObj->flags2 & LIVEOBJ2_DRIVING) {
		// A driver can't perform any of the remaining actions.
		goto objectupdate_end;
	}

	if (liveObj->flags1 & LIVEOBJ1_ENTERING_WALLHOLE) {
		if (liveObj->animTime > 0.0f) {
			liveObj->flags1 &= ~LIVEOBJ1_ENTERING_WALLHOLE;
			liveObj->flags2 &= ~LIVEOBJ2_DEPARTING;
			LegoObject_FinishEnteringWallHole(liveObj);
		}
		goto objectupdate_end;
	}

	if (liveObj->flags2 & LIVEOBJ2_BUILDPATH) {
		if (liveObj->animTime > 0.0f) {
			Point2I blockPos; // (stock: uninitialised)
			LegoObject_GetBlockPos(liveObj, &blockPos.x, &blockPos.y);

			Construction_Zone* construct = Construction_Zone_FindByHandleOrAtBlock(&blockPos, nullptr);
			if (construct != nullptr && (construct->flags & CONSTRUCTION_FLAG_LAYPATH)) {
				Level_Block_SetPath(&blockPos);
				Construction_Zone_CompletePath(&blockPos);
				Info_Send(Info_PathCompleted, nullptr, nullptr, &blockPos);
				AITask_DoAttackPath(&blockPos);
			}

			liveObj->flags2 &= ~LIVEOBJ2_BUILDPATH;
			AITask_LiveObject_CompleteTask(liveObj, AITask_Type_BuildPath, nullptr, true);
		}
		goto objectupdate_end;
	}

	if (liveObj->flags1 & LIVEOBJ1_CLEARING) {
		if (liveObj->type == LegoObject_Vehicle) {
			LegoObject_UpdateWorldStickyPosition(liveObj, elapsed);
		}

		if (liveObj->animTime > 0.0f) {
			liveObj->flags1 &= ~LIVEOBJ1_CLEARING;

			AITask_LiveObject_CompleteTask(liveObj, AITask_Type_Clear, nullptr, true);
			if (liveObj->type == LegoObject_Vehicle) {
				LegoObject_SetActivity(liveObj, Activity_Stand, 0);
			}
		}
		goto objectupdate_end;
	}

	if (liveObj->flags1 & LIVEOBJ1_CANTDO) {
		if (liveObj->animTime > 0.0f) {
			liveObj->flags1 &= ~LIVEOBJ1_CANTDO;
		}
		goto objectupdate_end;
	}

	if (liveObj->flags2 & LIVEOBJ2_GETTINGUP) {
		if (liveObj->animTime > 0.0f) {
			liveObj->flags2 &= ~LIVEOBJ2_GETTINGUP;
		}
		goto objectupdate_end;
	}

	if (liveObj->flags1 & LIVEOBJ1_SPIDERCANWANDER) {
		if ((Gods98::Maths_Rand() % 10) != 0) {
			LegoObject_TryFindRandomRoute(liveObj);
		}
		liveObj->flags1 &= ~LIVEOBJ1_SPIDERCANWANDER;

		goto objectupdate_end;
	}

	if (liveObj->flags2 & LIVEOBJ2_THROWN) {
		if (!(liveObj->throwObject->flags2 & LIVEOBJ2_THROWING) || liveObj->animTime > 0.0f) {
			liveObj->flags2 &= ~LIVEOBJ2_THROWN;

			LegoObject_SetActivity(liveObj, Activity_GetUp, 0);
			LegoObject_UpdateActivityChange(liveObj);
			liveObj->flags2 |= LIVEOBJ2_GETTINGUP;
		}
		goto objectupdate_end;
	}

	if (liveObj->flags2 & LIVEOBJ2_THROWING) {
		Vector3F wPos;
		if (liveObj->flags2 & LIVEOBJ2_TRIGGERFRAMECALLBACK) {
			LegoObject_GetPosition(liveObj, &wPos.x, &wPos.y);
			LegoObject_SetPositionAndHeading(liveObj->throwObject, wPos.x, wPos.y, LegoObject_GetHeading(liveObj), true);
		}

		if (liveObj->animTime > 0.0f) {
			Gods98::Container* depositNull = LegoObject_GetDepositNull(liveObj);
			Gods98::Container_GetPosition(depositNull, nullptr, &wPos);
			LegoObject_SetPositionAndHeading(liveObj, wPos.x, wPos.y, 0.0f, false);
			liveObj->flags2 &= ~LIVEOBJ2_THROWING;
			LegoObject_AddDamage2(liveObj->throwObject, 10.0f, true, elapsed);
			LegoObject_SetActivity(liveObj, Activity_Stand, 0);
		}
		goto objectupdate_end;
	}

	if (LiveObject_UpdateRandomMove(liveObj, elapsed, false)) {
		goto objectupdate_end;
	}

	{
		// dummyOutTransSpeed: the function-scope slot
		const sint32 fpState = LegoObject_FP_UpdateMovement(liveObj, elapsed, &dummyOutTransSpeed);
		if (fpState != 0) {
			// Stock form: an if/else chain in the order 1, 4, 2, 3 (no jump table).
			if (fpState == 1) {
				if (liveObj->flags1 & LIVEOBJ1_CARRYING) {
					LegoObject_SetActivity(liveObj, Activity_Carry, 0);
				}
				else {
					LegoObject_SetActivity(liveObj, Activity_Route, 0);
				}
			}
			else if (fpState == 4) {
				LegoObject_SetActivity(liveObj, Activity_Stand, 0);
			}
			else if (fpState == 2) {
				LegoObject_SetActivity(liveObj, Activity_Walk, 0);
			}
			else if (fpState == 3) {
				real32 fpDrillY, fpDrillX;
				if (LegoObject_GetDrillNullPosition(liveObj, &fpDrillX, &fpDrillY)) {
					Point2I blockPos; // (stock: uninitialised)
					if (Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), fpDrillX, fpDrillY, &blockPos.x, &blockPos.y) &&
						Level_Block_IsWall((uint32)blockPos.x, (uint32)blockPos.y))
					{
						const real32 drillTime = StatsObject_GetDrillTimeType(liveObj, Lego_GetBlockTerrain(blockPos.x, blockPos.y));
						if (!(liveObj->flags4 & LIVEOBJ4_UNK_20000)) {
							// Return value not used (stock still makes the call).
							LegoObject_GetActivityContainer(liveObj);
							liveObj->drillSoundHandle = SFX_Random_PlaySoundNormal(StatsObject_GetDrillSoundType(liveObj, false), true);
							liveObj->flags4 |= (LIVEOBJ4_UNK_20000|LIVEOBJ4_DRILLSOUNDPLAYING);
						}

						shouldStopDrillSound = false;

						LegoObject_SetActivity(liveObj, Activity_Drill, 0);

						if (Level_Block_Damage((uint32)blockPos.x, (uint32)blockPos.y, drillTime, elapsed) &&
							LiveObject_CanDrillBlock(liveObj, (uint32)blockPos.x, (uint32)blockPos.y, false, true))
						{
							Level_DestroyWall(noinline(Lego_GetLevel)(), (uint32)blockPos.x, (uint32)blockPos.y, false);
						}
					}
				}
			}

			if (liveObj->type == LegoObject_MiniFigure) {
				/// FIXME: Step SFX is not effected by elapsed time.
				if (0 == (objectGlobs.s_stepCounter_c63c & 0x3)) {
					SFX_Random_PlaySoundNormal(SFX_Step, false);
				}
				objectGlobs.s_stepCounter_c63c++;
			}
			goto objectupdate_end;
		}
	}

	if (liveObj->flags1 & LIVEOBJ1_GATHERINGROCK) {
		if (liveObj->animTime > 0.0f) {
			liveObj->flags1 &= ~LIVEOBJ1_GATHERINGROCK;

			if (liveObj->flags1 & LIVEOBJ1_CARRYING) {
				if (liveObj->type == LegoObject_RockMonster) {
					LegoObject* carriedObj = liveObj->carriedObjects[0];
					if (carriedObj->type == LegoObject_Boulder) {
						// Message_Argument is passed by value as a plain 32-bit word (its constructor is not inlined here).
						typedef void (__cdecl* PostEventObjFunc)(Message_Type, LegoObject*, uint32, const Point2I*);
						const uint32 searchArg = LegoObject_SearchNearest(liveObj, 0x400);
						((PostEventObjFunc)Message_PostEvent)(Message_GatherRockComplete, liveObj, searchArg, nullptr);
					}
					else {
						liveObj->carriedObjects[0] = nullptr;
						liveObj->numCarriedObjects = 0;
						carriedObj->carryingThisObject = nullptr;
						carriedObj->interactObject = nullptr;

						AITask_LiveObject_CompleteTask(liveObj, AITask_Type_Collect, carriedObj, true);
						LegoObject_PutAwayCarriedObject(liveObj, carriedObj);

						liveObj->flags1 &= ~LIVEOBJ1_CARRYING;
					}
				}
				else {
					// A named pointer used in both compares reuses the dying index register, which keeps VC5's
					// scratch-register rotation for the later single-use pushes in step with stock.
					LegoObject* carried = liveObj->carriedObjects[liveObj->numCarriedObjects - 1];
					if (carried->type == LegoObject_PowerCrystal) {
						Level_IncCrystalsPickedUp();
					}
					else if (carried->type == LegoObject_Ore) {
						Level_IncOrePickedUp();
						Info_Send(Info_OreCollected, nullptr, liveObj, nullptr);
					}
				}
			}
		}
		goto objectupdate_end;
	}

	if (liveObj->flags1 & LIVEOBJ1_WAITING) {
		if (liveObj->animTime > 0.0f) {
			liveObj->flags1 &= ~LIVEOBJ1_WAITING;
		}
		goto objectupdate_end;
	}

	if (liveObj->flags1 & LIVEOBJ1_TURNING) {
		goto objectupdate_end;
	}

	// Final behaviour:
	if (liveObj->flags1 & LIVEOBJ1_CARRYING) {

		LegoObject_SetActivity(liveObj, Activity_CarryStand, 0);
	}
	else if (liveObj->type == LegoObject_Building && (!(liveObj->flags3 & LIVEOBJ3_HASPOWER) ||
													  (liveObj->flags3 & LIVEOBJ3_POWEROFF)))
	{
		LegoObject_SetActivity(liveObj, Activity_Unpowered, 0);
	}
	else if (liveObj->type == LegoObject_RockMonster && (liveObj->flags3 & LIVEOBJ3_POWEROFF)) {

		LegoObject_SetActivity(liveObj, Activity_Unpowered, 0);
	}
	else if (liveObj->type == LegoObject_Vehicle && (liveObj->flags4 & LIVEOBJ4_UNK_2000)) {

		LegoObject_SetActivity(liveObj, Activity_Open, 0);
	}
	else {
		LegoObject_SetActivity(liveObj, Activity_Stand, 0);
	}
	LegoObject_UpdateWorldStickyPosition(liveObj, elapsed);
	goto objectupdate_end;

objectupdate_end:

	if (shouldStopDrillSound && (liveObj->flags4 & LIVEOBJ4_UNK_20000)) {
		// Return value not used (stock still makes the call).
		LegoObject_GetActivityContainer(liveObj);
		SFX_Sound3D_StopSound(liveObj->drillSoundHandle);
		liveObj->flags4 &= ~LIVEOBJ4_DRILLSOUNDPLAYING;

		/// TODO: What is happening with the drill sound here?
		///       We're stopping it then playing it again without storing the handle...
		SFX_Random_PlaySoundNormal(StatsObject_GetDrillSoundType(liveObj, true), false);
		liveObj->flags4 &= ~LIVEOBJ4_UNK_20000;
	}

	LegoObject_UpdateActivityChange(liveObj);

	if (liveObj->driveObject != nullptr && liveObj->type != LegoObject_MiniFigure) {
		LegoObject_UpdateDriverStickyPosition(liveObj);
	}

	if (liveObj->flags1 & LIVEOBJ1_CARRYING) {
		LegoObject_UpdateCarrying(liveObj);
	}

	if (Weapon_LegoObject_IsActiveWithTracker(liveObj)) {
		Weapon_LegoObject_UpdateTracker(liveObj, elapsed);
	}

	LegoObject_UpdateSlipAndScare(liveObj, elapsed);
	LegoObject_Flocks_UpdateObject(liveObj, *(real32*)pElapsed); // stock re-reads the argument here
	LegoObject_UpdateEnergyHealthAndContact(liveObj, elapsed);

	if (liveObj->flags2 & LIVEOBJ2_TRIGGERFRAMECALLBACK) {
		liveObj->flags2 &= ~LIVEOBJ2_TRIGGERFRAMECALLBACK;
		liveObj->flags2 |= LIVEOBJ2_ACTIVITYCHANGING;
	}

	liveObj->flags4 &= ~LIVEOBJ4_DOUBLESELECTREADY;

	LegoObject_UpdateRemoval(liveObj);

	return false;
}

VC5_SYMPAD_Y(2, 6443); // symbol-counter phase after the stock-form Callback_Update body

VC5_SYMPAD_Y(2, 7865); // symbol-counter phase after the stock-form Callback_Update body

// <LegoRR.exe @0043eea0>

void __cdecl LegoRR::LegoObject_ProccessCarriedObjects(LegoObject* liveObj)
{
	// Stock form (0x0043eea0): canProcess from two flag reads, ore stud/overflow under one deposit-null fetch,
	// carried slots walked by pointer inside a guarded do-while and cleared per iteration. The stud test is an
	// if/else-assigned bool32 compared as `TRUE == first` (stock's `sete cl; cmp ecx,1`).
	LegoObject* routeToObj = liveObj->routeToObject;
	bool32 canProcess = ((StatsObject_GetStatsFlags1(liveObj) & STATS1_PROCESSCRYSTAL) || (StatsObject_GetStatsFlags1(liveObj) & STATS1_PROCESSORE));
	uint32 i;

	LegoObject** carriedPtr;
	i = 0;
	if (i < liveObj->numCarriedObjects) {
		carriedPtr = liveObj->carriedObjects;
		do {
			LegoObject* carriedObj = *carriedPtr;
			carriedObj->routeToObject = nullptr;

			if (canProcess) {
				carriedObj->carryingThisObject = nullptr;
				carriedObj->interactObject = nullptr;

				if (carriedObj->type == LegoObject_Ore) {
					if (i == 0 || i >= (uint32)StatsObject_GetMaxCarry(liveObj)) {
						Gods98::Container* depositNull = Building_GetDepositNull(liveObj->building);
						bool32 first;
						if (i == 0) first = TRUE;
						else first = FALSE;
						if (TRUE == first) {
							Vector3F depositNullPos;
							Gods98::Container_GetPosition(depositNull, nullptr, &depositNullPos);
							LegoObject* studObj = LegoObject_CreateInWorld(legoGlobs.contOresTable[LegoObject_ID_ProcessedOre],
																		   LegoObject_Ore, LegoObject_ID_ProcessedOre, 0,
																		   depositNullPos.x, depositNullPos.y, 0.0f);
							((void (__cdecl*)(Message_Type, LegoObject*, uint32, const Point2I*))Message_PostEvent)(Message_GenerateOreComplete, studObj, 0, nullptr);
						}
						else {
							Level_IncOreStored(false);
						}
					}
					LegoObject_Remove(carriedObj);
				}
				else {
					LegoObject_PutAwayCarriedObject(liveObj, carriedObj);
					if (liveObj->type == LegoObject_Building) {
						Building_ChangePowerLevel(liveObj->building, true);
					}
					LegoObject_RequestPowerGridUpdate();
				}
			}
			else if (routeToObj->numCarriedObjects != routeToObj->carryNullFrames) {
				routeToObj->carriedObjects[routeToObj->numCarriedObjects] = carriedObj;
				carriedObj->carryingThisObject = routeToObj;
				carriedObj->carryingIndex = routeToObj->numCarriedObjects;
				routeToObj->numCarriedObjects++;
				routeToObj->flags1 |= LIVEOBJ1_CARRYING;

				((void (__cdecl*)(Message_Type, LegoObject*, uint32, const Point2I*))Message_PostEvent)(Message_CrystalToRefineryComplete, nullptr, 0, nullptr);
				if (StatsObject_GetStatsFlags1(routeToObj) & STATS1_PROCESSCRYSTAL) {
					Info_Send(Info_CrystalPower, nullptr, routeToObj, nullptr);
				}
			}
			else {
				for (uint32 j = i; j < liveObj->numCarriedObjects; j++) {
					liveObj->carriedObjects[j - i] = liveObj->carriedObjects[j];
				}
				liveObj->numCarriedObjects -= i;
				return;
			}
			*carriedPtr = nullptr;
			i++;
			carriedPtr++;
		} while (i < liveObj->numCarriedObjects);
	}

	liveObj->numCarriedObjects = 0;
	liveObj->routeToObject = nullptr;
	liveObj->flags1 &= ~LIVEOBJ1_CARRYING;
}

// <LegoRR.exe @0043f100>
void __cdecl LegoRR::LegoObject_ClearDockOccupiedFlag(LegoObject* unused_liveObj, LegoObject* liveObj)
{
	liveObj->flags4 &= ~LIVEOBJ4_DOCKOCCUPIED;
	if (liveObj->routeToObject != nullptr) {
		liveObj->routeToObject->flags4 &= ~LIVEOBJ4_DOCKOCCUPIED;
	}
}

// <LegoRR.exe @0043f130>
void __cdecl LegoRR::LegoObject_TriggerFrameCallback(Gods98::Container* cont, void* data)
{
	LegoObject* liveObj = (LegoObject*)Gods98::Container_GetUserData(cont);
	if (liveObj != nullptr) {
		liveObj->flags2 |= LIVEOBJ2_TRIGGERFRAMECALLBACK;
	}
}

// <LegoRR.exe @0043f150>
bool32 __cdecl LegoRR::LegoObject_QueueTeleport(LegoObject* unused_liveObj, LegoObject_Type objType, LegoObject_ID objID)
{
	/// CONSTANT: Max queued teleport units.
	if (legoGlobs.objTeleportQueue_COUNT < 9) {
		legoGlobs.objTeleportQueueTypes_TABLE[legoGlobs.objTeleportQueue_COUNT] = objType;
		legoGlobs.objTeleportQueueIDs_TABLE[legoGlobs.objTeleportQueue_COUNT] = objID;
		legoGlobs.objTeleportQueue_COUNT++;
		return true;
	}
	return false;
}

// <LegoRR.exe @0043f190>

void __cdecl LegoRR::LegoObject_UpdateTeleporter(LegoObject* liveObj)
{
	// Stock form (0x0043f190): stats getters re-called per teleporter pair, table entries re-read by index,
	// count decremented before the shift loop (written over i+1), all locals at function scope.
	bool32 teleporterFound = false;
	LegoObject_Type barracksType;
	LegoObject_ID barracksID;
	ObjectModel* objModel;
	Point2I blockPos;
	Vector3F wPos, dir;
	Gods98::Container* depositNull;
	uint32 i;

	if (!LegoObject_IsActive(liveObj, false) || legoGlobs.objTeleportQueue_COUNT <= 0 ||
		(liveObj->teleportDownObject != nullptr && (liveObj->teleportDownObject->flags1 & LIVEOBJ1_TELEPORTINGDOWN)) ||
		(liveObj->flags4 & (LIVEOBJ4_DOCKOCCUPIED|LIVEOBJ4_ENTRANCEOCCUPIED)))
	{
		return;
	}

	for (i = 0; i < legoGlobs.objTeleportQueue_COUNT; i++) {
		if (((Stats_GetStatsFlags2(legoGlobs.objTeleportQueueTypes_TABLE[i], legoGlobs.objTeleportQueueIDs_TABLE[i]) & STATS2_USESMALLTELEPORTER) && (StatsObject_GetStatsFlags1(liveObj) & STATS1_SMALLTELEPORTER)) ||
			((Stats_GetStatsFlags2(legoGlobs.objTeleportQueueTypes_TABLE[i], legoGlobs.objTeleportQueueIDs_TABLE[i]) & STATS2_USEBIGTELEPORTER) && (StatsObject_GetStatsFlags1(liveObj) & STATS1_BIGTELEPORTER)) ||
			((Stats_GetStatsFlags2(legoGlobs.objTeleportQueueTypes_TABLE[i], legoGlobs.objTeleportQueueIDs_TABLE[i]) & STATS2_USEWATERTELEPORTER) && (StatsObject_GetStatsFlags1(liveObj) & STATS1_WATERTELEPORTER)) ||
			((Stats_GetStatsFlags2(legoGlobs.objTeleportQueueTypes_TABLE[i], legoGlobs.objTeleportQueueIDs_TABLE[i]) & STATS2_USELEGOMANTELEPORTER) && (StatsObject_GetStatsFlags1(liveObj) & STATS1_MANTELEPORTER)))
		{
			if (Stats_GetCostCrystal(legoGlobs.objTeleportQueueTypes_TABLE[i], legoGlobs.objTeleportQueueIDs_TABLE[i], 0) <= Level_GetCrystalCount(false)) {
				Lego_GetObjectByName("Barracks", &barracksType, &barracksID, nullptr);
				if (LegoObject_CanSupportOxygenForType(legoGlobs.objTeleportQueueTypes_TABLE[i], legoGlobs.objTeleportQueueIDs_TABLE[i], barracksType, barracksID)) {
					teleporterFound = true;
					break;
				}
			}
		}
	}

	if (teleporterFound) {

		/// TODO: We should sanity check for success with Lego_GetObjectTypeModel.
		Lego_GetObjectTypeModel(legoGlobs.objTeleportQueueTypes_TABLE[i], legoGlobs.objTeleportQueueIDs_TABLE[i], &objModel);
		liveObj->teleportDownObject = LegoObject_CreateInWorld(objModel, legoGlobs.objTeleportQueueTypes_TABLE[i], legoGlobs.objTeleportQueueIDs_TABLE[i], 0, 0.0f, 0.0f, 0.0f);

		Level_SubtractCrystalsStored(Stats_GetCostCrystal(legoGlobs.objTeleportQueueTypes_TABLE[i], legoGlobs.objTeleportQueueIDs_TABLE[i], 0));
		LegoObject_RequestPowerGridUpdate();

		if (StatsObject_GetStatsFlags1(liveObj) & STATS1_WATERTELEPORTER) {
			liveObj->teleportDownObject->flags4 |= LIVEOBJ4_DOCKOCCUPIED;
			liveObj->flags4 |= LIVEOBJ4_DOCKOCCUPIED;
			liveObj->teleportDownObject->routeToObject = liveObj;
		}
		else if (StatsObject_GetStatsFlags1(liveObj->teleportDownObject) & STATS1_CANBEDRIVEN) {
			liveObj->teleportDownObject->flags4 |= LIVEOBJ4_ENTRANCEOCCUPIED;
			liveObj->flags4 |= LIVEOBJ4_ENTRANCEOCCUPIED;
			liveObj->teleportDownObject->routeToObject = liveObj;
		}

		depositNull = Building_GetDepositNull(liveObj->building);
		Gods98::Container_GetPosition(depositNull, nullptr, &wPos);
		Gods98::Container_GetOrientation(depositNull, nullptr, &dir, nullptr);

		if (legoGlobs.objTeleportQueueTypes_TABLE[i] == LegoObject_Vehicle && (Stats_GetStatsFlags2(LegoObject_Vehicle, legoGlobs.objTeleportQueueIDs_TABLE[i]) & STATS2_USESMALLTELEPORTER)) {
			// Because the Teleport Pad also supports Rock Raiders,
			//  extra logic is used here to choose the position of teleported vehicles.
			// This simply gets the center of the destination block.
			Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), wPos.x, wPos.y, &blockPos.x, &blockPos.y);
				
			Map3D_BlockToWorldPos(noinline(Lego_GetMap)(), blockPos.x, blockPos.y, &wPos.x, &wPos.y);
		}

		LegoObject_SetPositionAndHeading(liveObj->teleportDownObject, wPos.x, wPos.y, 0.0f, false);
		LegoObject_SetHeadingOrDirection(liveObj->teleportDownObject, 0.0f, &dir);
		ObjectRecall_RecallMiniFigure(liveObj->teleportDownObject);

		liveObj->teleportDownObject->flags1 |= LIVEOBJ1_TELEPORTINGDOWN;

		LegoObject_SetActivity(liveObj->teleportDownObject, Activity_TeleportIn, 1);
		LegoObject_UpdateActivityChange(liveObj->teleportDownObject);

		if (liveObj->teleportDownObject->type == LegoObject_Vehicle) {
			// Wheels are built into the teleport-down animation, unlike the animations when active.
			Vehicle_HideWheels(liveObj->teleportDownObject->vehicle, true);
		}

		legoGlobs.objTeleportQueue_COUNT--;
		for (; i < legoGlobs.objTeleportQueue_COUNT; i++) {
			uint32 j = i + 1;
			legoGlobs.objTeleportQueueTypes_TABLE[i] = legoGlobs.objTeleportQueueTypes_TABLE[j];
			legoGlobs.objTeleportQueueIDs_TABLE[i] = legoGlobs.objTeleportQueueIDs_TABLE[j];
		}
	}
}

VC5_SYMPAD_Y(1, 8263); // symbol-counter parity after the stock-form UpdateTeleporter body (SolidBlockCheck/AimCarried/Hit)

// <LegoRR.exe @0043f560>
bool32 __cdecl LegoRR::LegoObject_RemoveTeleportDownReference(LegoObject* teleportDownObj)
{
	return LegoObject_RunThroughListsSkipUpgradeParts(LegoObject_Callback_RemoveTeleportDownReference, teleportDownObj);
}

// <LegoRR.exe @0043f580>
bool32 __cdecl LegoRR::LegoObject_Callback_RemoveTeleportDownReference(LegoObject* liveObj, void* pTeleportDownObj)
{
	LegoObject* teleportDownObj = (LegoObject*)pTeleportDownObj;

	if (liveObj->teleportDownObject == teleportDownObj) {
		liveObj->teleportDownObject = nullptr;
		return true;
	}
	return false;
}

// <LegoRR.exe @0043f5b0>
void __cdecl LegoRR::LegoObject_TrainMiniFigureInstant(LegoObject* liveObj, LegoObject_AbilityFlags trainFlags)
{
	if (liveObj->type == LegoObject_MiniFigure) {
		liveObj->abilityFlags |= trainFlags;
		objectGlobs.NERPs_TrainFlags |= trainFlags;

		/// FIXME: This should really allow training all types at once...
		if (trainFlags & ABILITY_FLAG_PILOT) {
			Info_Send(Info_TrainPilot, nullptr, liveObj, nullptr);
		}
		else if (trainFlags & ABILITY_FLAG_SAILOR) {
			Info_Send(Info_TrainSailor, nullptr, liveObj, nullptr);
		}
		else if (trainFlags & ABILITY_FLAG_DRIVER) {
			Info_Send(Info_TrainDriver, nullptr, liveObj, nullptr);
		}
		else if (trainFlags & ABILITY_FLAG_DYNAMITE) {
			Info_Send(Info_TrainDynamite, nullptr, liveObj, nullptr);
		}
		else if (trainFlags & ABILITY_FLAG_REPAIR) {
			Info_Send(Info_TrainRepair, nullptr, liveObj, nullptr);
		}
		else if (trainFlags & ABILITY_FLAG_SCANNER) {
			Info_Send(Info_TrainScanner, nullptr, liveObj, nullptr);
		}

		liveObj->elapsedTime1 = 0.0f;
	}
}

// <LegoRR.exe @0043f6a0>
void __cdecl LegoRR::LegoObject_AddDamage2(LegoObject* liveObj, real32 damage, bool32 showVisual, real32 elapsed)
{
	if (LegoObject_IsActive(liveObj, true) && liveObj->carryingThisObject == nullptr) {

		if (liveObj->type == LegoObject_Building && damage != 0.0f && liveObj->health == 100.0f) {
			AITask_DoRepair_Target(liveObj, false);
		}

		if (LegoObject_IsRockMonsterCanGather(liveObj)) {
			real32 rate = StatsObject_GetHealthDecayRate(liveObj);
			real32 perFrame = rate * (1.0f / STANDARD_FRAMERATE);
			uint32 decayVal = (uint32)(sint32)(perFrame * elapsed * 10010.0f);
			if ((uint32)(sint32)(damage * 10000.0f) > decayVal) {
				RewardQuota_RockMonsterDamageDealt(damage);
			}
		}

		if (liveObj->type == LegoObject_MiniFigure) {
			RewardQuota_MiniFigureDamageTaken(damage);
		}

		liveObj->health -= damage;

		if (showVisual && damage > 0.0f) {
			liveObj->flags2 |= (LIVEOBJ2_SHOWDAMAGEDELAY|LIVEOBJ2_SHOWDAMAGENUMBERS);
			liveObj->damageNumbers += damage;
			Bubble_ShowHealthBar(liveObj);
		}

		StatsFlags2 sflags2 = StatsObject_GetStatsFlags2(liveObj);
		if ((sflags2 & STATS2_DAMAGECAUSESCALLTOARMS) && damage > 0.0f) {
			Lego_SetCallToArmsOn(true);
		}
	}
}

// <LegoRR.exe @0043f7d0>

void __cdecl LegoRR::LegoObject_UpdateEnergyHealthAndContact(LegoObject* liveObj, real32 elapsed)
{
	real32 damage = 0.0f;
	uint32 d;

	if (liveObj->type != LegoObject_UpgradePart && liveObj->type != LegoObject_Boulder) {
		if (liveObj->health > 0.0f) {
			if (!(liveObj->flags3 & LIVEOBJ3_POWEROFF)) {
				LegoObject_AddDamage2(liveObj, (elapsed * (StatsObject_GetHealthDecayRate(liveObj) / STANDARD_FRAMERATE)), false, elapsed);
			}
		}
		else {
			liveObj->health = 0.0f;
		}

		d = 0;
		if (liveObj->energy > 0.0f) {
			if (!(liveObj->flags3 & LIVEOBJ3_POWEROFF)) {
				liveObj->energy = liveObj->energy - (elapsed * (StatsObject_GetEnergyDecayRate(liveObj) / STANDARD_FRAMERATE));
			}
		}
		else {
			liveObj->energy = 0.0f;
		}

		Point2I blockPos2;
		LegoObject_GetBlockPos(liveObj, &blockPos2.x, &blockPos2.y);

		if (liveObj->carryingThisObject == nullptr &&
			blockValue(legoGlobs.currLevel, blockPos2.x, blockPos2.y).terrain == Lego_SurfaceType_Lava &&
			(liveObj->type == LegoObject_Ore || liveObj->type == LegoObject_PowerCrystal))
		{
			Level_AddStolenCrystals(1);
			liveObj->health = -1.0f;
			liveObj->flags3 |= LIVEOBJ3_REMOVING;
		}

		if (Level_GetObjectDamageFromSurface(liveObj, blockPos2.x, blockPos2.y, elapsed, &damage)) {
			LegoObject_AddDamage2(liveObj, damage, true, elapsed);
		}

		if ((StatsObject_GetStatsFlags2(liveObj) & STATS2_CANBEHITBYFENCE) &&
			!(liveObj->flags1 & (LIVEOBJ1_EXPANDING|LIVEOBJ1_CRUMBLING)) &&
			!(liveObj->flags2 & LIVEOBJ2_FROZEN))
		{
			ElectricFence_TrySparkObject(liveObj);
		}

		if (!(legoGlobs.flags2 & GAME2_NOAUTOEAT) && liveObj->type == LegoObject_MiniFigure &&
			liveObj->energy < (liveObj->health / 100.0f) * legoGlobs.MinEnergyForEat &&
			liveObj->eatWaitTimer > (STANDARD_FRAMERATE * 5.0f))
		{
			liveObj->eatWaitTimer = 0.0f;
			LegoObject* snacksObj;
			if (liveObj->driveObject == nullptr &&
				!AITask_LiveObject_IsCurrentTaskType(liveObj, AITask_Type_GotoEat) &&
				(snacksObj = LegoObject_FindSnackServingBuilding(liveObj)) != nullptr)
			{
				Point2I DIRECTIONS[4];
				Point2I blockPos;
				Point2I snacksBlockPos;
				DIRECTIONS[0].y = -1;
				DIRECTIONS[3].x = -1;
				DIRECTIONS[0].x = 0;
				DIRECTIONS[1].x = 1;
				DIRECTIONS[1].y = 0;
				DIRECTIONS[2].x = 0;
				DIRECTIONS[2].y = 1;
				DIRECTIONS[3].y = 0;
				LegoObject_GetBlockPos(liveObj, &blockPos.x, &blockPos.y);
				LegoObject_GetBlockPos(snacksObj, &snacksBlockPos.x, &snacksBlockPos.y);

				for (d = 0; d < 4; d++) {
					sint32* bxList;
					sint32* byList;
					uint32 count;
					if (LegoObject_Route_BuildList(liveObj, blockPos.x, blockPos.y,
												   snacksBlockPos.x + DIRECTIONS[d].x,
												   DIRECTIONS[d].y + snacksBlockPos.y,
												   &bxList, &byList, &count, nullptr, nullptr))
					{
						Gods98::Mem_Free(bxList);
						Gods98::Mem_Free(byList);
						AITask_QueueGotoEat_Target(liveObj, snacksObj);
						break;
					}
				}
				d = 0;
			}
		}

		if (liveObj->energy > liveObj->health) {
			liveObj->energy = liveObj->health;
		}

		LegoObject_MiniFigurePlayHurtSound(liveObj, elapsed, damage);

		if ((liveObj->flags2 & LIVEOBJ2_SHOWDAMAGENUMBERS) && !(liveObj->flags2 & LIVEOBJ2_SHOWDAMAGEDELAY)) {
			DamageText_ShowNumber(liveObj, (uint32)(sint32)liveObj->damageNumbers);
			liveObj->flags2 &= ~LIVEOBJ2_SHOWDAMAGENUMBERS;
			liveObj->damageNumbers = 0.0f;
		}

		liveObj->flags2 &= ~LIVEOBJ2_SHOWDAMAGEDELAY;
	}
}

// <LegoRR.exe @0043fb40>
bool32 __cdecl LegoRR::LegoObject_MiniFigurePlayHurtSound(LegoObject* liveObj, real32 elapsed, real32 damage)
{
	if (liveObj->type == LegoObject_MiniFigure && damage != 0.0f) {
		SFX_ID hurtSFXID;
		if (SFX_GetType("SND_Hurt", &hurtSFXID)) {
			if (!(liveObj->hurtSoundTimer == 0.0f)) {
				// Update the sound timer.
				liveObj->hurtSoundTimer += elapsed / STANDARD_FRAMERATE;

				// Reset timer after twice the hurt SFX duration has passed.
				const real32 resetTime = (liveObj->hurtSoundDuration * 2.0f);
				if (liveObj->hurtSoundTimer > resetTime) {
					liveObj->hurtSoundTimer = 0.0f;
					liveObj->hurtSoundDuration = 0.0f;
					return true;
				}
			} else {
				// Play a new sound.
				SFX_Random_PlaySound3DOnContainer(LegoObject_GetActivityContainer(liveObj), hurtSFXID, false, true, nullptr);
				/// FIXME: hurtSoundTimer adds amount in standard units, but below it adds amount in seconds...
				liveObj->hurtSoundTimer += elapsed;
				liveObj->hurtSoundDuration = SFX_Random_GetSamplePlayTime(hurtSFXID);
			}
		}
	}
	return true;
}

// <LegoRR.exe @0043fc20>
/// Unload a carried unit when its carrier's load point is on unsupported terrain.

bool32 __cdecl LegoRR::LegoObject_TryUnloadCarriedOnInvalidTerrain(LegoObject* carriedObj)
{
	LegoObject* liveObj = carriedObj->carryingThisObject;
	if (liveObj != nullptr) {
		Gods98::Container* depositNull = LegoObject_GetDepositNull(liveObj);
		if (depositNull != nullptr) {
			Vector3F wPos;
			Point2I blockPos;
			Gods98::Container_GetPosition(depositNull, nullptr, &wPos);
			if (Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), wPos.x, wPos.y, &blockPos.x, &blockPos.y)) {
				if (Lego_GetCrossTerrainType(carriedObj, blockPos.x, blockPos.y, blockPos.x, blockPos.y, false)) {
					Gods98::Container* carriedCont = LegoObject_GetActivityContainer(carriedObj);
					if (carriedCont != nullptr) {
						Gods98::Container* cont = LegoObject_GetActivityContainer(liveObj);
						if (cont != nullptr) {
							Vector3F dir;
							Vector3F up;
							carriedObj->carryingThisObject = nullptr;
							liveObj->carriedObjects[0] = nullptr;
							liveObj->flags1 &= ~LIVEOBJ1_CARRYING;
							liveObj->numCarriedObjects = 0;
							Gods98::Container_GetPosition(cont, nullptr, &wPos);
							Gods98::Container_GetOrientation(cont, nullptr, &dir, &up);
							Gods98::Container_SetPosition(carriedCont, nullptr, wPos.x, wPos.y, wPos.z);
							Gods98::Container_SetOrientation(carriedCont, nullptr,
								dir.x, dir.y, dir.z, up.x, up.y, up.z);
							LegoObject_DoOpeningClosing(liveObj, true);
							AITask_DoAnimationWait(liveObj);
							LegoObject_SetActivity(carriedObj, Activity_FloatOff, 0);
							LegoObject_UpdateActivityChange(carriedObj);
							AITask_DoAnimationWait(carriedObj);
							carriedObj->routeToObject = liveObj;
							carriedObj->flags4 |= LIVEOBJ4_UNK_8000;
							return true;
						}
					}
				}
			}
		}
	}
	return false;
}

// <LegoRR.exe @0043fdc0>
/// Check whether the vehicle carried by this transporter can cross its deposit block.
bool32 __cdecl LegoRR::LegoObject_CanUnloadCarriedVehicle(LegoObject* liveObj)
{
	if ((StatsObject_GetStatsFlags3(liveObj) & STATS3_CARRYVEHICLES) != STATS3_NONE &&
		(liveObj->flags1 & LIVEOBJ1_CARRYING) != LIVEOBJ1_NONE &&
		liveObj->carriedObjects[0] != nullptr &&
		liveObj->carriedObjects[0]->type == LegoObject_Vehicle)
	{
		Gods98::Container* depositNull = LegoObject_GetDepositNull(liveObj);
		if (depositNull != nullptr)
		{
			Vector3F depositWorldPos;
			Gods98::Container_GetPosition(depositNull, nullptr, &depositWorldPos);
			Point2I depositBlockPos;
			if (Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), depositWorldPos.x, depositWorldPos.y,
				&depositBlockPos.x, &depositBlockPos.y))
			{
				if (Lego_GetCrossTerrainType(liveObj->carriedObjects[0],
					depositBlockPos.x, depositBlockPos.y, depositBlockPos.x, depositBlockPos.y, true))
				{
					return true;
				}
			}
		}
	}
	return false;
}

// <LegoRR.exe @0043fe70>
/// Route a carryable vehicle to the load point of a vehicle transporter.

bool32 __cdecl LegoRR::LegoObject_TryFindLoad(
	LegoObject* liveObj, LegoObject* targetObj)
{
	Point2I block;
	Point2I load;
	uint32 routeCount;
	Vector3F loadWorldPos;
	bool32 routeStarted = 0;

	if ((StatsObject_GetStatsFlags3(liveObj) & STATS3_VEHICLECANBECARRIED) != STATS3_NONE) {
		if ((StatsObject_GetStatsFlags3(targetObj) & STATS3_CARRYVEHICLES) != STATS3_NONE &&
			liveObj->carryingThisObject == nullptr)
		{
			LegoObject_GetBlockPos(liveObj, &block.x, &block.y);
			Gods98::Container* cont = LegoObject_GetDepositNull(targetObj);
			if (cont != nullptr) {
				Gods98::Container_GetPosition(cont, nullptr, &loadWorldPos);
				if (Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), loadWorldPos.x, loadWorldPos.y,
					&load.x, &load.y))
				{
					if (load.x == block.x && load.y == block.y) {
						routeStarted = LegoObject_Route_Begin(liveObj, 1,
							&load.x, &load.y, (Point2F*)&loadWorldPos);
					}
					else {
						sint32* bxList;
						sint32* byList;
						if (LegoObject_Route_BuildList(liveObj, (uint32)block.x, (uint32)block.y, (uint32)load.x, (uint32)load.y,
							(sint32**)&bxList, (sint32**)&byList, &routeCount, nullptr, nullptr))
						{
							routeStarted = LegoObject_Route_Begin(liveObj, routeCount,
								bxList, byList, (Point2F*)&loadWorldPos);
							Gods98::Mem_Free(bxList);
							Gods98::Mem_Free(byList);
						}
						else {
							return 0;
						}
					}
					if (routeStarted != 0) {
						liveObj->routeToObject = targetObj;
						liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].actionByte = ROUTE_ACTION_21;
						LegoObject_DoOpeningClosing(targetObj, true);
						return 1;
					}
				}
			}
		}
	}
	return routeStarted;
}

// <LegoRR.exe @0043fff0>
/// Route a vehicle to the nearest powered Docks building and set the dock action.

bool32 __cdecl LegoRR::LegoObject_TryDock(LegoObject* liveObj)
{
	Point2I liveBlock;
	Point2I dockBlock;
	Vector3F dockPos;
	uint32 routeCount;
	bool32 ok;

	LegoObject_GetBlockPos(liveObj, &liveBlock.x, &liveBlock.y);
	LegoObject* docksObj = (LegoObject*)LegoObject_FindNearestDocks(liveObj, true);
	if (docksObj != nullptr) {
		Gods98::Container* cont = LegoObject_GetDepositNull(docksObj);
		if (cont != nullptr) {
			Gods98::Container_GetPosition(cont, nullptr, &dockPos);
			ok = Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), dockPos.x, dockPos.y,
				&dockBlock.x, &dockBlock.y);
			if (ok) {
				if (dockBlock.x == liveBlock.x && dockBlock.y == liveBlock.y) {
					ok = LegoObject_Route_Begin(liveObj, 1, &dockBlock.x, &dockBlock.y, (Point2F*)&dockPos);
				}
				else {
					sint32* bxList;
					sint32* byList;
					ok = LegoObject_Route_BuildList(liveObj, liveBlock.x, liveBlock.y, dockBlock.x, dockBlock.y,
						&bxList, &byList, &routeCount, nullptr, nullptr);
					if (!ok) {
						return false;
					}
					ok = LegoObject_Route_Begin(liveObj, routeCount, bxList, byList, (Point2F*)&dockPos);
					Gods98::Mem_Free(bxList);
					Gods98::Mem_Free(byList);
				}
				if (ok) {
					liveObj->routeToObject = docksObj;
					liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].actionByte = ROUTE_ACTION_DOCK;
					return true;
				}
			}
		}
	}
	return false;
}

// <LegoRR.exe @00440130>
void __cdecl LegoRR::LegoObject_DockQueuedBoatsAtBlock(LegoObject* liveObj, const Point2I* blockPos)
{
	for (uint32 i = 0; i < objectGlobs.uintCount_c5cc; i++) {
		LegoObject* occupant = objectGlobs.liveObjArray100_c43c[i];
		if (occupant == nullptr)
			continue;

		Point2I occupantBlockPos;
		LegoObject_GetBlockPos(occupant, &occupantBlockPos.x, &occupantBlockPos.y);
		if (occupantBlockPos.x == blockPos->x && occupantBlockPos.y == blockPos->y) {
			occupant->routeToObject = liveObj;
			LegoObject_TryDock_AtObject2FC(occupant);
			objectGlobs.liveObjArray100_c43c[i] = nullptr;
		}
	}
}

// <LegoRR.exe @004401b0>
/// Update the driver attached to a vehicle, ejecting them at a valid exit when needed.

bool32 __cdecl LegoRR::LegoObject_UpdateDriverState(LegoObject* liveObj, bool32 skipLandExit)
{
	// Stock form (0x004401b0): dock-occupied branch first, no heading seed (stock leaves direction unset on the
	// terrain-exit paths), and GetWorldZ passed straight to Container_SetPosition through a (real32)(...) cast.
	LegoObject* drivenObj = liveObj->driveObject;

	if ((StatsObject_GetStatsFlags1(liveObj) & STATS1_CANBEDRIVEN) == STATS1_NONE)
		return false;

	if (drivenObj == nullptr || (drivenObj->flags1 & LIVEOBJ1_MOVING) != LIVEOBJ1_NONE)
		return false;

	Gods98::Container* depositNull = LegoObject_GetDepositNull(liveObj);
	Gods98::Container* drivenCont = LegoObject_GetActivityContainer(drivenObj);
	Vector3F worldPos;
	Gods98::Container_GetPosition(depositNull, nullptr, &worldPos);

	Point2I depositBlockPos;
	if (!Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), worldPos.x, worldPos.y,
		&depositBlockPos.x, &depositBlockPos.y)) {
		return false;
	}

	Vector3F direction;

	if ((StatsObject_GetStatsFlags1(liveObj) & STATS1_CROSSLAND) != STATS1_NONE &&
		Lego_GetCrossTerrainType(drivenObj, depositBlockPos.x, depositBlockPos.y,
			depositBlockPos.x, depositBlockPos.y, true) != 0) {
		goto detachDriver;
	}

	if (liveObj->flags4 & LIVEOBJ4_DOCKOCCUPIED) {
		LegoObject* routeToObj = liveObj->routeToObject;
		if (routeToObj != nullptr && routeToObj->type == LegoObject_Building) {
			Gods98::Container* entranceNull = Building_GetEntranceNull(routeToObj->building);
			if (entranceNull != nullptr) {
				Gods98::Container_GetPosition(entranceNull, nullptr, &worldPos);
				Gods98::Container_GetOrientation(entranceNull, nullptr, &direction, nullptr);
				goto detachDriver;
			}
		}
	}
	else {
		Point2I exitBlockPos;
		if (!skipLandExit && LegoObject_FindGetOutAtLandBlock(liveObj, &exitBlockPos)) {
			Map3D_BlockToWorldPos(noinline(Lego_GetMap)(), exitBlockPos.x, exitBlockPos.y,
				&worldPos.x, &worldPos.y);
			goto detachDriver;
		}

		if ((StatsObject_GetStatsFlags1(liveObj) & STATS1_CROSSLAND) == STATS1_NONE)
			AITask_DoDock(liveObj);
	}

	return false;

detachDriver:
	liveObj->driveObject = nullptr;
	drivenObj->driveObject = nullptr;
	drivenObj->flags2 &= ~LIVEOBJ2_DRIVING;
	Gods98::Container_SetPosition(drivenCont, nullptr, worldPos.x, worldPos.y, (real32)(Map3D_GetWorldZ(noinline(Lego_GetMap)(), worldPos.x, worldPos.y)));
	Gods98::Container_SetOrientation(drivenCont, nullptr,
		direction.x, direction.y, 0.0f, 0.0f, 0.0f, -1.0f);
	LegoObject_SetActivity(drivenObj, Activity_Stand, 0);
	drivenObj->activityName2 = nullptr;
	LegoObject_UpdateActivityChange(drivenObj);
	Message_DeselectObject(liveObj);
	return true;
}

VC5_SYMPAD_Y(1, 9118); // symbol-counter parity after the stock-form UpdateDriverState body (SolidBlockCheck/AimCarried/Hit)

// <LegoRR.exe @004403d0>
/// Route a trained mini-figure to a compatible vehicle or boat to take the controls.

bool32 __cdecl LegoRR::LegoObject_TryFindDriver(
	LegoObject* liveObj, LegoObject* drivableObj)
{
	Gods98::Container* cont = nullptr;
	uint32 direction;
	sint32 bx, by;
	Direction routeDir;
	Vector3F wPos, dir;
	Point2I targetBlockPos, liveBlockPos;
	Vector3F livePos;
	bool32 routeStarted;
	sint32* bxList;
	sint32* byList;
	uint32 count;

	if (liveObj->aiTask != nullptr &&
		!(liveObj->aiTask->taskType == AITask_Type_FindDriver && liveObj->aiTask->next == nullptr))
		return false;
	if (liveObj->driveObject != nullptr || drivableObj->driveObject != nullptr ||
		liveObj->type != LegoObject_MiniFigure)
		return false;

	if ((liveObj->abilityFlags & ABILITY_FLAG_DRIVER || liveObj->abilityFlags & ABILITY_FLAG_PILOT) &&
		(StatsObject_GetStatsFlags1(drivableObj) & STATS1_CROSSLAND) &&
		(StatsObject_GetStatsFlags1(drivableObj) & STATS1_CANBEDRIVEN) &&
		!(drivableObj->flags4 & LIVEOBJ4_DOCKOCCUPIED))
	{
		cont = LegoObject_GetActivityContainer(drivableObj);
	}
	else {
		if ((liveObj->abilityFlags & ABILITY_FLAG_SAILOR) &&
			(StatsObject_GetStatsFlags1(drivableObj) & STATS1_CANBEDRIVEN) &&
			(drivableObj->flags4 & LIVEOBJ4_DOCKOCCUPIED) &&
			drivableObj->routeToObject != nullptr &&
			drivableObj->routeToObject->type == LegoObject_Building)
		{
			cont = Building_GetEntranceNull(drivableObj->routeToObject->building);
		}
		else if ((liveObj->abilityFlags & ABILITY_FLAG_SAILOR) &&
				 (StatsObject_GetStatsFlags1(drivableObj) & STATS1_CANBEDRIVEN) &&
				 LegoObject_FindGetInAtLandBlock(drivableObj, nullptr))
		{
			LegoObject_GetBlockPos(drivableObj, &bx, &by);
			if (LegoObject_Route_SelectEntryIntoBlock(liveObj, bx, by, false, &routeDir, true)) {
				liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].blockOffset.x =
					liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].blockOffset.y = 0.5f;
				switch (routeDir) {
				case DIRECTION_UP:    liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].blockOffset.y = 0.1f; break;
				case DIRECTION_RIGHT: liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].blockOffset.x = 0.1f; break;
				case DIRECTION_DOWN:  liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].blockOffset.y = 0.9f; break;
				case DIRECTION_LEFT:  liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].blockOffset.x = 0.9f; break;
				}
				liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].flagsByte |= ROUTE_FLAG_UNK_8;
				liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].actionByte = ROUTE_ACTION_UNK_12;
				liveObj->routeToObject = drivableObj;
				return true;
			}
		}
	}

	if (cont != nullptr) {
		Gods98::Container_GetPosition(cont, nullptr, &wPos);
		Gods98::Container_GetOrientation(cont, nullptr, &dir, nullptr);
		if (std::fabs(dir.x) > std::fabs(dir.y)) {
			if (dir.x > 0.0f) direction = 1;
			else direction = 3;
		}
		else {
			if (dir.y > 0.0f) direction = 0;
			else direction = 2;
		}

		Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), wPos.x, wPos.y, &targetBlockPos.x, &targetBlockPos.y);
		LegoObject_GetPosition(liveObj, &livePos.x, &livePos.y);
		Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), livePos.x, livePos.y, &liveBlockPos.x, &liveBlockPos.y);

		if (liveBlockPos.x == targetBlockPos.x && liveBlockPos.y == targetBlockPos.y) {
			routeStarted = LegoObject_Route_Begin(liveObj, 1, &targetBlockPos.x, &targetBlockPos.y, (Point2F*)&wPos);
		}
		else {
			if (!LegoObject_Route_BuildList(liveObj, liveBlockPos.x, liveBlockPos.y, targetBlockPos.x, targetBlockPos.y,
											&bxList, &byList, &count, nullptr, nullptr))
				return false;
			routeStarted = LegoObject_Route_Begin(liveObj, count, bxList, byList, (Point2F*)&wPos);
			Gods98::Mem_Free(bxList);
			Gods98::Mem_Free(byList);
		}

		if (routeStarted) {
			liveObj->routeToObject = drivableObj;
			liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].actionByte = ROUTE_ACTION_UNK_12;
			liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].flagsByte |= ROUTE_FLAG_GOTOBUILDING;
			liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].flagsByte |= (RouteFlags)(direction & ROUTE_DIRECTION_MASK);
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @004407b0>
void __cdecl LegoRR::LegoObject_DoDynamiteExplosionRadiusCallbacks(
	LegoObject* liveObj, real32 damageRadius, real32 maxDamage, real32 wakeRadius)
{
	SearchDynamiteRadius search;
	search.liveObj = liveObj;
	LegoObject_GetPosition(liveObj, &search.worldPos.x, &search.worldPos.y);
	search.radius = damageRadius;
	search.maxDamage = maxDamage;
	search.wakeRadius = wakeRadius;
	LegoObject_RunThroughListsSkipUpgradeParts(
		LegoObject_Callback_DynamiteExplosion, &search);
}

// <LegoRR.exe @00440800>
bool32 __cdecl LegoRR::LegoObject_Callback_DynamiteExplosion(LegoObject* liveObj, void* data)
{
	const SearchDynamiteRadius* search = static_cast<const SearchDynamiteRadius*>(data);
	if (liveObj != search->liveObj && (liveObj->flags3 & LIVEOBJ3_CANDAMAGE) != LIVEOBJ3_NONE) {
		Point2F objectPos;
		LegoObject_GetPosition(liveObj, &objectPos.x, &objectPos.y);
		const real32 distance = std::sqrt(
			(objectPos.y - search->worldPos.y) * (objectPos.y - search->worldPos.y) +
			(objectPos.x - search->worldPos.x) * (objectPos.x - search->worldPos.x));
		if (distance < search->radius) {
			const real32 damage = (1.0f - distance / search->radius) * search->maxDamage;
			LegoObject_AddDamage2(liveObj, damage, true, 1.0f);
		}
		if (liveObj->type == LegoObject_RockMonster && distance < search->wakeRadius)
			LegoObject_RockMonster_DoWakeUp(liveObj);
	}
	return false;
}

// <LegoRR.exe @004408c0>
void __cdecl LegoRR::LegoObject_DoBirdScarerRadiusCallbacks(
	LegoObject* liveObj, const Point2F* worldPos, real32 radius)
{
	SearchDynamiteRadius search;
	search.liveObj = liveObj;
	if (worldPos != nullptr)
		search.worldPos = *worldPos;
	else
		LegoObject_GetPosition(liveObj, &search.worldPos.x, &search.worldPos.y);
	search.radius = radius;
	LegoObject_RunThroughListsSkipUpgradeParts(LegoObject_Callback_BirdScarer, &search);
}

// <LegoRR.exe @00440920>
bool32 __cdecl LegoRR::LegoObject_Callback_BirdScarer(LegoObject* liveObj, void* data)
{
	const SearchDynamiteRadius* search = static_cast<const SearchDynamiteRadius*>(data);
	if (liveObj != search->liveObj &&
		(StatsObject_GetStatsFlags2(liveObj) & STATS2_SCAREDBYBIGBANGS) != STATS2_NONE)
	{
		Point2F objectPos;
		LegoObject_GetPosition(liveObj, &objectPos.x, &objectPos.y);
		Point2F direction = { objectPos.x - search->worldPos.x,
			objectPos.y - search->worldPos.y };
		const real32 distance = std::sqrt(direction.x * direction.x + direction.y * direction.y);
		if (distance < search->radius) {
			if (liveObj->type == LegoObject_RockMonster)
				LegoObject_RockMonster_DoWakeUp(liveObj);
			const real32 inverseDistance = 1.0f / distance;
			direction.x *= inverseDistance;
			direction.y *= inverseDistance;
			LegoObject_TryRunAway(liveObj, &direction);
		}
	}
	return false;
}

// <LegoRR.exe @004409e0>
void __cdecl LegoRR::LegoObject_SetActivity(LegoObject* liveObj, Activity_Type activityType, uint32 repeatCount)
{
	liveObj->activityName1 = objectGlobs.activityName[activityType];
	liveObj->animRepeat = repeatCount;
	liveObj->animTime = 0.0f;
}

// <LegoRR.exe @00440a10>
/// Snap every carried object (not yet released) to its carrier's carry null,
/// recording the movement as the carried object's face direction.

void __cdecl LegoRR::LegoObject_UpdateCarrying(LegoObject* liveObj)
{
	// Stock form (0x00440a10): carryNull is uninitialised; VC5 homes it in liveObj's parameter slot, so it starts
	// as the carrier pointer. Type if-chain, inline Subtract/Modulus/Scale for the face direction.
	Gods98::Container* carryNull;
	for (uint32 i = 0; i < liveObj->numCarriedObjects; i++) {
		LegoObject* carriedObj = liveObj->carriedObjects[i];
		if (carriedObj->flags3 & LIVEOBJ3_UNK_2000)
			continue;

		if (liveObj->type == LegoObject_RockMonster) {
			carryNull = Creature_GetCarryNull(liveObj->rockMonster);
		}
		else if (liveObj->type == LegoObject_MiniFigure) {
			if (liveObj->driveObject != nullptr && liveObj->driveObject->type == LegoObject_Vehicle) {
				carryNull = Vehicle_GetCarryNull(liveObj->driveObject->vehicle, StatsObject_GetCarryStart(liveObj->driveObject));
			}
			else {
				carryNull = Creature_GetCarryNull(liveObj->miniFigure);
			}
		}
		else if (liveObj->type == LegoObject_Building) {
			carryNull = Building_GetCarryNull(liveObj->building, carriedObj->carryingIndex);
		}
		else if (liveObj->type == LegoObject_Vehicle) {
			carryNull = Vehicle_GetCarryNull(liveObj->vehicle, StatsObject_GetCarryStart(liveObj) + carriedObj->carryingIndex);
		}

		if (carryNull != nullptr) {
			Gods98::Container* cont = LegoObject_GetActivityContainer(carriedObj);
			Gods98::Container_GetPosition(cont, nullptr, &carriedObj->tempPosition);
			Gods98::Container_SetPosition(cont, carryNull, 0.0f, 0.0f, 0.0f);
			Gods98::Container_SetOrientation(cont, carryNull, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f);

			Vector3F delta;
			Gods98::Container_GetPosition(cont, nullptr, &delta);
			Gods98::Maths_Vector3DSubtract(&delta, &delta, &carriedObj->tempPosition);
			carriedObj->faceDirectionLength = Gods98::Maths_Vector3DModulus(&delta);
			Gods98::Maths_Vector3DScale(&carriedObj->faceDirection, &delta, 1.0f / carriedObj->faceDirectionLength);
		}
	}
}

VC5_SYMPAD_Y(1, 9518); // symbol-counter parity after the stock-form UpdateCarrying body (SolidBlockCheck/AimCarried/Hit)

// <LegoRR.exe @00440bf0>
/// Apply the supplied texture to every mesh group on a live boulder.
void __cdecl LegoRR::LegoObject_SetBoulderTexture(
	LegoObject* liveObj, Gods98::Container_Texture* contTexture)
{
	if (liveObj->type != LegoObject_Boulder)
		return;

	const uint32 groupCount = Gods98::Container_Mesh_GetGroupCount(liveObj->other);
	for (uint32 groupID = 0; groupID < groupCount; groupID++)
		Gods98::Container_Mesh_SetTexture(liveObj->other, groupID, contTexture);
}

// <LegoRR.exe @00440c30>
bool32 __cdecl LegoRR::LegoObject_Route_BuildListToTarget(LegoObject* liveObj, uint32 bx, uint32 by, uint32 bxTarget, uint32 byTarget, OUT sint32** bxList, OUT sint32** byList, OUT uint32* count)
{
	return LegoObject_Route_BuildList(liveObj, bx, by, bxTarget, byTarget, bxList, byList, count, nullptr, nullptr);
}

// <LegoRR.exe @00440c70>

bool32 __cdecl LegoRR::LegoObject_Route_BuildListWithoutScore(LegoObject* liveObj, uint32 bx, uint32 by, uint32 bxTarget, uint32 byTarget, OUT sint32** bxList, OUT sint32** byList, OUT uint32* count, OPTIONAL LegoObject_RouteChooseBlockCallback callback, void* data)
{
	const Point2I DIRECTIONS[DIRECTION__COUNT] = {
		{  0, -1 },
		{  1,  0 },
		{  0,  1 },
		{ -1,  0 },
	};
	sint32 success = 0;
	Map3D* map = noinline(Lego_GetMap)();
	uint32 blockHeight, blockWidth;
	blockWidth = map->blockWidth;
	blockHeight = map->blockHeight;
	RoutingBlock blockList[2][100];
	uint32 currCount, i, listCount;
	sint32 j;
	uint32 x, y;
	sint32* bxCurrList;
	sint32* byCurrList;
	uint32 bxCurr, byCurr;
	sint32 direction;

	if (bx >= blockWidth || by >= blockHeight)
		return false;
	if (callback == nullptr) {
		if (bxTarget >= blockWidth || byTarget >= blockHeight)
			return false;
		if (!Lego_GetCrossTerrainType(liveObj, bxTarget, byTarget, bxTarget, byTarget, false))
			return false;
	}

	if (objectGlobs.routeBuildListLengths == nullptr || objectGlobs.routeBuildListCount != blockWidth * blockHeight) {
		if (objectGlobs.routeBuildListLengths != nullptr)
			Gods98::Mem_Free(objectGlobs.routeBuildListLengths);
		objectGlobs.routeBuildListCount = blockWidth * blockHeight;
		objectGlobs.routeBuildListLengths = (uint32*)Gods98::Mem_Alloc(blockWidth * blockHeight * sizeof(uint32));
	}
	if (objectGlobs.routeBuildListLengths != nullptr) {
	std::memset(objectGlobs.routeBuildListLengths, 0, blockWidth * blockHeight * sizeof(uint32));
	uint32 swapIndex = 0;

	{
	uint32 countList[2];
	currCount = 1;
	objectGlobs.routeBuildListLengths[blockWidth * by + bx] = currCount;
	blockList[0][0].blockPos.x = bx;
	blockList[0][0].blockPos.y = by;
	countList[0] = 1;
	countList[1] = 0;

	do {
		currCount++;
		for (i = 0; i < countList[swapIndex]; i++) {
			for (j = 0; j < DIRECTION__COUNT; j++) {
				x = blockList[swapIndex][i].blockPos.x;
				y = blockList[swapIndex][i].blockPos.y;
				if (j == 0) y--;
				else if (j == 1) x++;
				else if (j == 2) y++;
				else if (j == 3) x--;

				if (x < blockWidth && y < blockHeight) {
					bool32 cross = Lego_GetCrossTerrainType(liveObj, x, y, x + DIRECTIONS[j].x, y + DIRECTIONS[j].y, false);
					if (objectGlobs.routeBuildListLengths[blockWidth * y + x] == 0 && cross) {
						const uint32 next = (swapIndex == 0);
						blockList[next][countList[next]].blockPos.x = x;
						blockList[next][countList[next]].blockPos.y = y;
						objectGlobs.routeBuildListLengths[blockWidth * y + x] = currCount;
						countList[next]++;
						if (callback != nullptr) {
							Point2I callbackBlockPos;
							callbackBlockPos.x = x;
							callbackBlockPos.y = y;
							if (callback(liveObj, &callbackBlockPos, data)) {
								success = 1;
								bxTarget = x;
								byTarget = y;
							}
						}
						else if (x == bxTarget && y == byTarget) {
							success = 1;
						}
					}
				}
			}
		}
		countList[swapIndex] = 0;
		swapIndex = (swapIndex == 0);
		if (countList[swapIndex] == 0)
			success = -1;
	} while (success == 0);
	}
	direction = 0;

	if (success == -1)
		return false;

	listCount = currCount;
	bxCurrList = (sint32*)Gods98::Mem_Alloc(listCount * sizeof(sint32));
	if (bxCurrList != nullptr) {
	byCurrList = (sint32*)Gods98::Mem_Alloc(listCount * sizeof(sint32));
	if (byCurrList != nullptr) {
	bxCurr = bxTarget;
	byCurr = byTarget;
	bxCurrList[--currCount] = bxCurr;
	byCurrList[currCount] = byCurr;
	bxCurrList[0] = bx;
	byCurrList[0] = by;
	while (currCount != 1) {
		for (j = 0; j < DIRECTION__COUNT; j++) {
			x = bxCurr;
			y = byCurr;
			if (direction == 0) y = byCurr - 1;
			else if (direction == 1) x = bxCurr + 1;
			else if (direction == 2) y = byCurr + 1;
			else if (direction == 3) x = bxCurr - 1;

			if (x < blockWidth && y < blockHeight && objectGlobs.routeBuildListLengths[blockWidth * y + x] == currCount) {
				bxCurrList[currCount - 1] = x;
				byCurrList[currCount - 1] = y;
				bxCurr = x;
				byCurr = y;
				break;
			}
			if (++direction >= DIRECTION__COUNT)
				direction = 0;
		}
		currCount--;
	}
	*bxList = bxCurrList;
	*byList = byCurrList;
	*count = listCount;
	}
	}
	}
	return true;
}

VC5_SYMPAD_Y(2, 9868); // symbol-counter phase after the stock-form Route_BuildListWithoutScore body

// <LegoRR.exe: no separate copy>

// Stock form; the adjacency helper's parameter order is load-bearing (it sets stock's hoisted load order).
static inline bool32 _Route_IsAdjacent(sint32 a1, sint32 a0, sint32 b1, sint32 b0)
{
	return (a0 == a1 && std::abs(b0 - b1) == 1);
}

bool32 __cdecl LegoRR::LegoObject_Route_BuildList(LegoObject* liveObj, uint32 bx, uint32 by, uint32 bxTarget, uint32 byTarget, OUT sint32** bxList, OUT sint32** byList, OUT uint32* count, OPTIONAL LegoObject_RouteChooseBlockCallback callback, void* data)
{
	// Stock form (0x004410f0): scores-only grid, RoutingBlock[2][100] lists, IsPath then cross-terrain before the score
	// test, backtrack on the smallest positive score difference, adjacency check via the inline helper above.
	const Point2I DIRECTIONS[DIRECTION__COUNT] = {
		{  0, -1 },
		{  1,  0 },
		{  0,  1 },
		{ -1,  0 },
	};
	sint32 success = 0;
	bool32 targetSuccess = false;
	Map3D* map = noinline(Lego_GetMap)();
	uint32 blockHeight, blockWidth;
	blockWidth = map->blockWidth;
	blockHeight = map->blockHeight;
	RoutingBlock blockList[2][100];
	uint32 swapIndex, currCount, backupCount, i, listCount;
	sint32 j;
	uint32 x, y;
	Point2I blockOff2Pos;
	uint32 x2, y2;
	real32 scoreModifier, lastScore, minScore, score;
	sint32* bxCurrList;
	sint32* byCurrList;
	uint32 bxCurr, byCurr;

	if (bx >= blockWidth || by >= blockHeight)
		return false;
	if (callback == nullptr) {
		if (bxTarget >= blockWidth || byTarget >= blockHeight)
			return false;
		if (!Lego_GetCrossTerrainType(liveObj, bxTarget, byTarget, bxTarget, byTarget, false))
			return false;
	}

	if (objectGlobs.routeBuildListScores == nullptr || objectGlobs.routeBuildListCount != blockWidth * blockHeight) {
		if (objectGlobs.routeBuildListScores != nullptr)
			Gods98::Mem_Free(objectGlobs.routeBuildListScores);
		objectGlobs.routeBuildListCount = blockWidth * blockHeight;
		objectGlobs.routeBuildListScores = (real32*)Gods98::Mem_Alloc(blockWidth * blockHeight * sizeof(real32));
	}
	if (objectGlobs.routeBuildListScores != nullptr) {
	std::memset(objectGlobs.routeBuildListScores, 0, blockWidth * blockHeight * sizeof(real32));

	{
	uint32 countList[2];
	currCount = 1;
	swapIndex = 0;
	objectGlobs.routeBuildListScores[blockWidth * by + bx] = 1.0f;
	blockList[0][0].blockPos.x = bx;
	blockList[0][0].blockPos.y = by;
	countList[0] = 1;
	countList[1] = 0;

	do {
		currCount++;
		for (i = 0; i < countList[swapIndex]; i++) {
			lastScore = objectGlobs.routeBuildListScores[blockWidth * blockList[swapIndex][i].blockPos.y + blockList[swapIndex][i].blockPos.x];
			for (j = 0; j < DIRECTION__COUNT; j++) {
				x = blockList[swapIndex][i].blockPos.x;
				y = blockList[swapIndex][i].blockPos.y;
				if (j == 0) y--;
				else if (j == 1) x++;
				else if (j == 2) y++;
				else if (j == 3) x--;

				if (x < blockWidth && y < blockHeight) {
					scoreModifier = 1.0f;
					x2 = x + DIRECTIONS[j].x;
					y2 = y + DIRECTIONS[j].y;
					blockOff2Pos.x = x2;
					blockOff2Pos.y = y2;
					if (Level_Block_IsPath(&blockOff2Pos))
						scoreModifier = 0.5f;
					if (Lego_GetCrossTerrainType(liveObj, x, y, x2, y2, false) &&
						(objectGlobs.routeBuildListScores[blockWidth * y + x] == 0.0f ||
						 objectGlobs.routeBuildListScores[blockWidth * y + x] > (real32)(scoreModifier + lastScore)))
					{
						const uint32 next = (swapIndex == 0);
						blockList[next][countList[next]].blockPos.x = x;
						blockList[next][countList[next]].blockPos.y = y;
						countList[next]++;
						objectGlobs.routeBuildListScores[blockWidth * y + x] = scoreModifier + lastScore;
						if (callback != nullptr) {
							Point2I callbackBlockPos;
							callbackBlockPos.x = x;
							callbackBlockPos.y = y;
							if (callback(liveObj, &callbackBlockPos, data)) {
								success = 1;
								bxTarget = x;
								byTarget = y;
							}
						}
						else if (x == bxTarget && y == byTarget) {
							targetSuccess = true;
							backupCount = currCount;
						}
					}
				}
			}
		}
		countList[swapIndex] = 0;
		swapIndex = (swapIndex == 0);
		if (countList[swapIndex] == 0)
			success = -1;
	} while (success == 0);
	}

	if (targetSuccess) {
		success = 1;
		currCount = backupCount;
	}
	if (success == -1)
		return false;

	listCount = currCount;
	bxCurrList = (sint32*)Gods98::Mem_Alloc(listCount * sizeof(sint32));
	if (bxCurrList != nullptr) {
	byCurrList = (sint32*)Gods98::Mem_Alloc(listCount * sizeof(sint32));
	if (byCurrList != nullptr) {
	bxCurr = bxTarget;
	byCurr = byTarget;
	bxCurrList[--currCount] = bxCurr;
	byCurrList[currCount] = byCurr;
	bxCurrList[0] = bx;
	byCurrList[0] = by;
	while (currCount != 1) {
		Point2I minPos;
		minScore = 10000.0f;
		for (j = 0; j < DIRECTION__COUNT; j++) {
			x = bxCurr;
			y = byCurr;
			if (j == 0) y = byCurr - 1;
			else if (j == 1) x = bxCurr + 1;
			else if (j == 2) y = byCurr + 1;
			else if (j == 3) x = bxCurr - 1;
			Point2I blockOffPos;
			blockOffPos.x = x;
			blockOffPos.y = y;
			if (x < blockWidth && y < blockHeight) {
				score = objectGlobs.routeBuildListScores[blockWidth * byCurr + bxCurr];
				score -= objectGlobs.routeBuildListScores[blockWidth * y + x];
				if ((score > 0.0f && score < minScore) || (score == minScore && Level_Block_IsPath(&blockOffPos))) {
					minScore = score;
					minPos.x = x;
					minPos.y = y;
				}
			}
		}
		currCount--;
		bxCurrList[currCount] = minPos.x;
		byCurrList[currCount] = minPos.y;
		bxCurr = minPos.x;
		byCurr = minPos.y;
	}
	*bxList = bxCurrList;
	*byList = byCurrList;
	*count = listCount;
	if (!(_Route_IsAdjacent(bxCurrList[1], bxCurrList[0], byCurrList[1], byCurrList[0]) ||
		  _Route_IsAdjacent(byCurrList[1], byCurrList[0], bxCurrList[1], bxCurrList[0])))
	{
		Gods98::Mem_Free(bxCurrList);
		Gods98::Mem_Free(byCurrList);
		return LegoObject_Route_BuildListWithoutScore(liveObj, bx, by, bxTarget, byTarget, bxList, byList, count, callback, data);
	}
	}
	}
	}
	return true;
}

VC5_SYMPAD_Y(8, 10325); // symbol-counter phase after the stock-form Route_BuildList body (keeps FP_UpdateMovement)

// <LegoRR.exe @00441700>



bool32 __cdecl LegoRR::LegoObject_Route_Begin(LegoObject* liveObj, uint32 count, const sint32* bxList, const sint32* byList, OPTIONAL const Point2F* finalPosition)
{
	if (!LegoObject_IsBusy(liveObj)) {
		sint32 lastRouteCmp = -1;
		bool32 failed = false;
		Point2F blockCenter = { 0.5f, 0.5f };

		if (liveObj->flags4 & LIVEOBJ4_DOCKOCCUPIED) {
			liveObj->flags4 &= ~LIVEOBJ4_DOCKOCCUPIED;
			liveObj->routeToObject = nullptr;
		}

		RoutingBlock* routeBlocks = (RoutingBlock*)Gods98::Mem_Alloc(count * sizeof(RoutingBlock));
		if (routeBlocks != nullptr) {
			for (uint32 i = 0; i < count; i++) {
				
				routeBlocks[i].blockPos.x = bxList[i]; routeBlocks[i].blockPos.y = byList[i];

				if (finalPosition != nullptr && i == (count - 1)) {
					Map3D_WorldToBlockOffset(noinline(Lego_GetMap)(), finalPosition, nullptr, &blockCenter);
					routeBlocks[i].blockOffset = blockCenter;
				}
				else if (!(liveObj->flags3 & LIVEOBJ3_CENTERBLOCKIDLE) &&
						 (StatsObject_GetStatsFlags1(liveObj) & STATS1_ROUTEAVOIDANCE))
				{
					routeBlocks[i].blockOffset.x = Gods98::Maths_RandRange(0.3f, 0.7f); routeBlocks[i].blockOffset.y = Gods98::Maths_RandRange(0.3f, 0.7f);
				}
				else {
					routeBlocks[i].blockOffset.y = 0.5f; routeBlocks[i].blockOffset.x = 0.5f;
				}

				routeBlocks[i].flagsByte = ROUTE_FLAG_NONE;
				routeBlocks[i].actionByte = ROUTE_ACTION_NONE;

				if (i < (count - 1)) {
					const sint32 routeCmp = Map3D_CheckRoutingComparison(bxList[i + 1], byList[i + 1], bxList[i], byList[i]);
					if (routeCmp == -1) {
						failed = true;
						break;
					}
					if (i != 0 && lastRouteCmp != routeCmp && Lego_GetCrossTerrainType(liveObj, bxList[i + 1], byList[i + 1], bxList[i - 1], byList[i - 1], false) == 2) {
						routeBlocks[i].flagsByte |= ROUTE_FLAG_UNK_10;
					}
					lastRouteCmp = routeCmp;
				}
			}
		}

		if (!failed) {
			LegoObject_Route_End(liveObj, false);

			liveObj->flags1 |= LIVEOBJ1_MOVING;
			liveObj->flags3 &= ~LIVEOBJ3_UNK_400;
			liveObj->routeBlocks = routeBlocks;
			liveObj->routeBlocksTotal = count;
			liveObj->routeBlocksCurrent = 0;
			liveObj->routeCurveCurrDist = 0.0f;
			liveObj->routeCurveTotalDist = 0.0f;
			return true;
		}

		Gods98::Mem_Free(routeBlocks);
	}
	return false;
}

VC5_SYMPAD_Y(14, 906309);


// <LegoRR.exe @00441940>
void __cdecl LegoRR::LegoObject_Route_End(LegoObject* liveObj, bool32 completed)
{
	if (liveObj->routeBlocks != nullptr) {
		if (completed) { // If completed.
			if (liveObj->type == LegoObject_MiniFigure) {
				Creature_SetOrientation(liveObj->miniFigure, liveObj->routeDir.x, liveObj->routeDir.y);
				liveObj->faceDirection.x = liveObj->routeDir.x;
				liveObj->faceDirection.y = liveObj->routeDir.y;
			}
		} else {
			// Loop from current block to total blocks (ignoring 0-current).
			for (uint32 i = liveObj->routeBlocksCurrent; i < liveObj->routeBlocksTotal; i++) {
				const RouteAction action = liveObj->routeBlocks[i].actionByte;

				if (action == ROUTE_ACTION_GATHERROCK) {
					if (liveObj->routeToObject != nullptr) {
						if (liveObj->routeToObject->type == LegoObject_Boulder) {
							LegoObject_DestroyBoulder_AndCreateExplode(liveObj->routeToObject);
						}
						else {
							liveObj->routeToObject->interactObject = nullptr;
						}
						liveObj->routeToObject = nullptr;
					}
					break; // Finish the loop early.
				}
				else if (action == ROUTE_ACTION_STORE) {
					liveObj->routeToObject = nullptr;
					break; // Finish the loop early.
				}
			}

			if (liveObj->type == LegoObject_RockMonster) {
				if ((liveObj->flags1 & LIVEOBJ1_CARRYING) && liveObj->carriedObjects[0]->type == LegoObject_Boulder) {
					LegoObject_DropCarriedObject(liveObj, false);
				}

				AITask_LiveObject_CancelDelivery(liveObj, AITask_Type_Gather, nullptr);
				AITask_LiveObject_CancelDelivery(liveObj, AITask_Type_Repair, nullptr);
			}

			if (liveObj->flags1 & LIVEOBJ1_DRILLING) {
				const Point2I targetBlockPos = {
					(sint32)liveObj->targetBlockPos.x,
					(sint32)liveObj->targetBlockPos.y,
				};
				Level_Block_SetBusy(&targetBlockPos, false);
			}

			AITask_LiveObject_AbandonDynamite(liveObj);
		}

		Gods98::Mem_Free(liveObj->routeBlocks);
		liveObj->routeBlocks = nullptr;

		AITask_Route_End(liveObj, completed);
	}

	liveObj->routeBlocksTotal = 0;
	liveObj->routeBlocksCurrent = 0;
	liveObj->routeCurveCurrDist = 0.0f;
	liveObj->routeCurveTotalDist = 0.0f;
	liveObj->routeCurveInitialDist = 0.0f;
	
	liveObj->flags1 &= ~(LIVEOBJ1_MOVING|LIVEOBJ1_RUNNINGAWAY);
	liveObj->flags3 &= ~(LIVEOBJ3_UNK_400|LIVEOBJ3_UNK_4000);

	if (liveObj->routeToObject != nullptr) {
		liveObj->routeToObject->flags4 &= ~LIVEOBJ4_UNK_10;
	}

	if (liveObj->flags1 & LIVEOBJ1_LIFTING) {
		// Invert face direction.
		Gods98::Maths_Vector3DScale(&liveObj->faceDirection, &liveObj->faceDirection, -1.0f);
		liveObj->flags1 &= ~LIVEOBJ1_LIFTING;
	}

	LegoObject_SetActivity(liveObj, Activity_Stand, 0);
}

// <LegoRR.exe @00441b30>
/// Stop whatever the object is doing: end its route, optionally drop what it
/// carries, unwind throws, deposits, repair/drain, upgrades, placing and
/// reinforcing, and clear the per-action state flags. Optionally return to Stand.
void __cdecl LegoRR::LegoObject_Interrupt(LegoObject* liveObj, bool32 actStand, bool32 dropCarried)
{
	LegoObject_Route_End(liveObj, false);
	if (dropCarried) {
		LegoObject_DropCarriedObject(liveObj, false);
	}

	if (liveObj->flags2 & LIVEOBJ2_THROWN) {
		liveObj->flags2 &= ~LIVEOBJ2_THROWN;
		LegoObject_SetActivity(liveObj, Activity_GetUp, 0);
		LegoObject_UpdateActivityChange(liveObj);
		liveObj->flags2 |= LIVEOBJ2_GETTINGUP;
		LegoObject* throwerObj = liveObj->throwObject;
		if (throwerObj->flags2 & LIVEOBJ2_THROWING) {
			throwerObj->flags2 &= ~LIVEOBJ2_THROWING;
			/// NOTE: Vanilla sets Stand on the thrown object here, not on the thrower.
			LegoObject_SetActivity(liveObj, Activity_Stand, 0);
		}
	}
	if (liveObj->flags2 & LIVEOBJ2_THROWING) {
		liveObj->flags2 &= ~LIVEOBJ2_THROWING;
		LegoObject_SetActivity(liveObj, Activity_Stand, 0);
		LegoObject* thrownObj = liveObj->throwObject;
		if (thrownObj->flags2 & LIVEOBJ2_THROWN) {
			thrownObj->flags2 &= ~LIVEOBJ2_THROWN;
			LegoObject_SetActivity(liveObj->throwObject, Activity_GetUp, 0);
			LegoObject_UpdateActivityChange(liveObj->throwObject);
			liveObj->throwObject->flags2 |= LIVEOBJ2_GETTINGUP;
		}
	}

	liveObj->flags2 &= ~(LIVEOBJ2_FIRINGFREEZER|LIVEOBJ2_FIRINGPUSHER|LIVEOBJ2_FIRINGLASER|
						 LIVEOBJ2_PUSHED|LIVEOBJ2_DEPARTING);
	liveObj->flags1 &= ~(LIVEOBJ1_CANTDO|LIVEOBJ1_UNUSED_10000000|LIVEOBJ1_UNK_800);
	if (liveObj->flags1 & LIVEOBJ1_STORING) {
		liveObj->flags1 &= ~LIVEOBJ1_STORING;
		AITask_LiveObject_CompleteTask(liveObj, AITask_Type_Deposit, liveObj, true);
		LegoObject_ProccessCarriedObjects(liveObj);
		if (liveObj->routeToObject != nullptr) {
			liveObj->routeToObject->flags3 &= ~LIVEOBJ3_UNK_1000000;
		}
	}

	liveObj->flags1 &= ~(LIVEOBJ1_RESTING|LIVEOBJ1_GATHERINGROCK);
	liveObj->flags3 &= ~LIVEOBJ3_UNK_4000;
	if (liveObj->flags2 & LIVEOBJ2_ATTACKINGPATH) {
		liveObj->flags2 &= ~LIVEOBJ2_ATTACKINGPATH;
	}
	liveObj->flags2 &= ~LIVEOBJ2_BUMPDAMAGING;
	if (liveObj->flags1 & LIVEOBJ1_REPAIRDRAINING) {
		liveObj->flags2 &= ~LIVEOBJ2_UNK_80000;
		AITask_LiveObject_CompleteTask(liveObj, AITask_Type_Repair, nullptr, true);
		liveObj->flags1 &= ~LIVEOBJ1_REPAIRDRAINING;
	}
	if (liveObj->flags1 & LIVEOBJ1_EATING) {
		liveObj->flags1 &= ~LIVEOBJ1_EATING;
	}
	if (liveObj->flags2 & LIVEOBJ2_GETTINGTOOL) {
		liveObj->flags2 &= ~LIVEOBJ2_GETTINGTOOL;
	}
	if (liveObj->flags2 & LIVEOBJ2_TRAINING) {
		liveObj->flags2 &= ~LIVEOBJ2_TRAINING;
	}

	if (liveObj->flags2 & LIVEOBJ2_UPGRADING) {
		if (liveObj->routeToObject != nullptr && (StatsObject_GetStatsFlags2(liveObj->routeToObject) & STATS2_UPGRADEBUILDING)) {
			if (!(liveObj->routeToObject->flags2 & LIVEOBJ2_UPGRADING)) {
				AITask_LiveObject_CompleteTask(liveObj, AITask_Type_Upgrade, nullptr, true);
				liveObj->routeToObject->interactObject = nullptr;
				liveObj->routeToObject = nullptr;
			} else {
				// The station is already upgrading this unit; leave it alone.
				goto end_upgrade;
			}
		}
		liveObj->flags2 &= ~LIVEOBJ2_UPGRADING;
		end_upgrade:;
	}

	if (liveObj->flags1 & LIVEOBJ1_PLACING) {
		liveObj->flags1 &= ~LIVEOBJ1_PLACING;
		LegoObject_DropCarriedObject(liveObj, true);
	}
	liveObj->flags1 &= ~LIVEOBJ1_GETTINGHIT;
	if (liveObj->flags1 & LIVEOBJ1_REINFORCING) {
		const Point2I blockPos = { (sint32)liveObj->targetBlockPos.x, (sint32)liveObj->targetBlockPos.y };
		liveObj->flags1 = (liveObj->flags1 & ~LIVEOBJ1_REINFORCING) | LIVEOBJ1_CANTDO;
		Level_Block_SetBusy(&blockPos, false);
	}
	liveObj->flags1 &= ~LIVEOBJ1_SLIPPING;
	if (liveObj->flags2 & LIVEOBJ2_UNK_4) {
		liveObj->routeToObject = nullptr;
		liveObj->flags2 &= ~LIVEOBJ2_UNK_4;
	}
	/// NOTE: This also clears the CANTDO just set for reinforcing, and the GETTINGUP
	///       set above for a thrown object (but not on its thrower's victim).
	liveObj->flags1 &= ~(LIVEOBJ1_CANTDO|LIVEOBJ1_CLEARING|LIVEOBJ1_SPIDERCANWANDER|LIVEOBJ1_WAITING);
	liveObj->flags2 &= ~(LIVEOBJ2_ACTIVITYCHANGING|LIVEOBJ2_TRIGGERFRAMECALLBACK|LIVEOBJ2_BUILDPATH|LIVEOBJ2_GETTINGUP);

	if (actStand) {
		AITask_LiveObject_FinishAnimationWait(liveObj);
		LegoObject_SetActivity(liveObj, Activity_Stand, 1);
		LegoObject_UpdateActivityChange(liveObj);
	}
}

// <LegoRR.exe @00441ea0>
/// Spawn the boulder explosion and remove the boulder outside object teardown.
void __cdecl LegoRR::LegoObject_DestroyBoulder_AndCreateExplode(LegoObject* liveObj)
{
	if ((objectGlobs.flags & LegoObject_GlobFlags::OBJECT_GLOB_FLAG_REMOVING) == LegoObject_GlobFlags::OBJECT_GLOB_FLAG_NONE &&
		liveObj->type == LegoObject_Boulder)
	{
		Effect_Spawn_BoulderExplode_AtSimpleObject(liveObj);
		LegoObject_Remove(liveObj);
	}
}

// <LegoRR.exe @00441ed0>
/// Turn toward a rock monster and start the fire-laser animation for a beam
/// weapon, storing the aim (from/to at half collision height) for the projectile.

bool32 __cdecl LegoRR::LegoObject_FireBeamWeaponAtObject(LegoObject* liveObj, LegoObject* targetObj, Weapon_KnownType knownWeapon)
{
	if (liveObj->weaponRechargeTimer > 0.0f || (legoGlobs.flags2 & GAME2_ATTACKDEFER) ||
		targetObj->type != LegoObject_RockMonster)
	{
		return false;
	}
	if (LegoObject_IsBusy(liveObj))
		return false;

	LegoObject_Route_End(liveObj, false);
	Vector3F targetPos, fromPos, dir;
	Gods98::Container_GetPosition(LegoObject_GetActivityContainer(targetObj), nullptr, &targetPos);
	Gods98::Container_GetPosition(LegoObject_GetActivityContainer(liveObj), nullptr, &fromPos);
	fromPos.z = fromPos.z - StatsObject_GetCollHeight(liveObj) * 0.5f;
	targetPos.z = targetPos.z - StatsObject_GetCollHeight(targetObj) * 0.5f;

	Gods98::Maths_Vector3DSubtract(&dir, &targetPos, &fromPos);
	Gods98::Maths_Vector3DNormalise(&dir);
	LegoObject_SetHeadingOrDirection(liveObj, 0.0f, &dir);

	switch (knownWeapon) {
	case Weapon_KnownType_Laser:
		LegoObject_SetActivity(liveObj, Activity_FireLaser, 1);
		LegoObject_UpdateActivityChange(liveObj);
		liveObj->flags2 |= LIVEOBJ2_FIRINGLASER;
		break;
	case Weapon_KnownType_Pusher:
		LegoObject_SetActivity(liveObj, Activity_FireLaser, 1);
		LegoObject_UpdateActivityChange(liveObj);
		liveObj->flags2 |= LIVEOBJ2_FIRINGPUSHER;
		break;
	case Weapon_KnownType_Freezer:
		LegoObject_SetActivity(liveObj, Activity_FireLaser, 1);
		LegoObject_UpdateActivityChange(liveObj);
		liveObj->flags2 |= LIVEOBJ2_FIRINGFREEZER;
		break;
	default:
		break;
	}
	liveObj->weaponVector_3a8 = targetPos;
	liveObj->beamVector_39c = dir;
	return true;
}

// <LegoRR.exe @004420d0>
/// Fire a projectile from half the object's collision height above the ground,
/// then reset the weapon recharge timer.
void __cdecl LegoRR::LegoObject_CreateWeaponProjectile(LegoObject* liveObj, Weapon_KnownType knownWeapon)
{
	Vector3F wPos;
	LegoObject_GetPosition(liveObj, &wPos.x, &wPos.y);
	const real32 groundZ = Map3D_GetWorldZ(noinline(Lego_GetMap)(), wPos.x, wPos.y);
	wPos.z = groundZ - StatsObject_GetCollHeight(liveObj) * 0.5f;

	uint32 weaponID;
	switch (knownWeapon) {
	case Weapon_KnownType_Laser:
		weaponID = Weapon_GetWeaponIDByName("Lazer");
		Weapon_Projectile_AddStraightPath(liveObj, &wPos, &liveObj->beamVector_39c, weaponID, Weapon_KnownType_Laser);
		break;
	case Weapon_KnownType_Pusher:
		weaponID = Weapon_GetWeaponIDByName("Pusher");
		Weapon_Projectile_AddStraightPath(liveObj, &wPos, &liveObj->beamVector_39c, weaponID, Weapon_KnownType_Pusher);
		break;
	case Weapon_KnownType_Freezer:
		weaponID = Weapon_GetWeaponIDByName("Freezer");
		Weapon_Projectile_AddStraightPath(liveObj, &wPos, &liveObj->beamVector_39c, weaponID, Weapon_KnownType_Freezer);
		break;
	case Weapon_KnownType_Boulder:
		/// NOTE: Vanilla uses the "Lazer" weapon's ID (and recharge time) for thrown boulders.
		weaponID = Weapon_GetWeaponIDByName("Lazer");
		Weapon_Projectile_AddCurvedPath(liveObj, &wPos, &liveObj->weaponVector_3a8, weaponID, Weapon_KnownType_Boulder);
		break;
	default:
		/// NOTE: Vanilla leaves the weapon ID uninitialised here; the register it reads
		///       holds the liveObj argument, so the pointer value is used as the ID.
		break;
	}
	liveObj->weaponRechargeTimer = Weapon_GetRechargeTime(weaponID);
}

// <LegoRR.exe @00442210>
void __cdecl LegoRR::LegoObject_StartCrumbling(LegoObject* liveObj)
{
	LegoObject_Interrupt(liveObj, false, true);

	LegoObject_SetActivity(liveObj, Activity_Crumble, 1);
	if (LegoObject_UpdateActivityChange(liveObj)) {
		liveObj->flags1 |= LIVEOBJ1_CRUMBLING;
	}

	liveObj->health = -1.0f;
}

// <LegoRR.exe @00442260>
void __cdecl LegoRR::LegoObject_GetPosition(LegoObject* liveObj, OUT real32* xPos, OUT real32* yPos)
{
	Gods98::Container* cont = LegoObject_GetActivityContainer(liveObj);
	Vector3F wPos;
	Gods98::Container_GetPosition(cont, nullptr, &wPos);
	*xPos = wPos.x;
	*yPos = wPos.y;
}

// <LegoRR.exe @004422a0>

void __cdecl LegoRR::LegoObject_GetFaceDirection(LegoObject* liveObj, OUT Point2F* dir2D)
{
	Vector3F dir3D;
	
	Gods98::Container* cont = LegoObject_GetActivityContainer(liveObj);
	Gods98::Container_GetOrientation(cont, nullptr, &dir3D, nullptr);
	
	float norm = 1.0f / sqrtf(dir3D.y * dir3D.y + dir3D.x * dir3D.x);
	
	dir2D->x = norm * dir3D.x;
	dir2D->y = norm * dir3D.y;
}

// <LegoRR.exe @00442300>
void __cdecl LegoRR::LegoObject_SetHeadingOrDirection(LegoObject* liveObj, real32 theta, OPTIONAL const Vector3F* dir)
{
	Vector3F newDir;
	Vector3F axis;
	if (dir != nullptr) {
		newDir = *dir;
	}
	else {
		newDir.z = 0.0f;
		newDir.x = 0.0f;
		newDir.y = 1.0f;
		axis.y = 0.0f;
		axis.x = 0.0f;
		axis.z = -1.0f;
		Gods98::Maths_Vector3DRotate(&newDir, &newDir, &axis, theta);
	}

	if (liveObj->type == LegoObject_Vehicle) {
		Vehicle_SetOrientation(liveObj->vehicle, newDir.x, newDir.y, newDir.z);
	}
	else if (liveObj->type == LegoObject_MiniFigure) {
		Creature_SetOrientation(liveObj->miniFigure, newDir.x, newDir.y);
	}
	else if (liveObj->type == LegoObject_RockMonster) {
		Creature_SetOrientation(liveObj->rockMonster, newDir.x, newDir.y);
	}
	else if (liveObj->type == LegoObject_Building) {
		Building_SetOrientation(liveObj->building, newDir.x, newDir.y);
	}
	else if (liveObj->flags3 & LIVEOBJ3_SIMPLEOBJECT) {
		Gods98::Container_SetOrientation(liveObj->other, nullptr, newDir.x, newDir.y, newDir.z,
										 0.0f, 0.0f, -1.0f);
	}

	liveObj->faceDirectionLength = 0.01f;
	liveObj->faceDirection = newDir;
	Gods98::Maths_Vector3DScale(&liveObj->tempPosition, &liveObj->faceDirection, -liveObj->faceDirectionLength);
}

// <LegoRR.exe @00442480>
real32 __cdecl LegoRR::LegoObject_GetHeading(LegoObject* liveObj)
{
	VC5_SYMPAD_Y(1, 10909);
	Point2F dir2D;
	LegoObject_GetFaceDirection(liveObj, &dir2D);

	const Point2F up = { 0.0f, 1.0f };
	real32 theta = Maths_ACos(Gods98::Maths_Vector2DDotProduct(&dir2D, &up) /
		(Gods98::Maths_Vector2DModulus(&dir2D) * Gods98::Maths_Vector2DModulus(&up)));

	if (dir2D.x < 0.0f) {
		// Handle ranges between [M_PI, M_PI*2].
		theta = (M_PI * 2.0f) - theta;
	}
	return theta;
}

// <LegoRR.exe @004424f0>
bool32 __cdecl LegoRR::LegoObject_GetBlockPos(LegoObject* liveObj, OUT sint32* bx, OUT sint32* by)
{
	Gods98::Container* cont = LegoObject_GetActivityContainer(liveObj);
	Vector3F wPos;
	Gods98::Container_GetPosition(cont, nullptr, &wPos);
	/// REFACTOR: We can just use LegoObject_GetPosition here instead.
	//Point2F wPos = { 0.0f, 0.0f }; // dummy init
	//LegoObject_GetPosition(liveObj, &wPos.x, &wPos.y);
	return Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), wPos.x, wPos.y, bx, by);
}

// <LegoRR.exe @00442540>
real32 __cdecl LegoRR::LegoObject_GetWorldZCallback(real32 xPos, real32 yPos, Map3D* map)
{
	return Map3D_GetWorldZ(map, xPos, yPos);
}

// <LegoRR.exe @00442560>
real32 __cdecl LegoRR::LegoObject_GetWorldZCallback_Lake(real32 xPos, real32 yPos, Map3D* map)
{
	real32 zModifier = 0.0f;
	Point2I blockPos;
	if (Map3D_WorldToBlockPos(map, xPos, yPos, &blockPos.x, &blockPos.y, &zModifier)) {
		if (blockValue(legoGlobs.currLevel, blockPos.x, blockPos.y).terrain == Lego_SurfaceType_Lake) {
			zModifier *= 8.0f;
		}
		else {
			zModifier = 0.0f;
		}
	}
	return (Map3D_GetWorldZ(map, xPos, yPos) + zModifier);
}

VC5_SYMPAD_Y(16, 10964); // keeps UpdateRoutingVectors' symbol phase with the stock-form SlipAndScare body later in the file
// <LegoRR.exe @004425f0>

// Stock form (0x004425f0): per-type container getters (if/else chain, no default), the new position built
// in faceDirection, tempPosition = oldPos, then Subtract/Modulus/Scale on the object; out-of-line Lego_GetMap.
void __cdecl LegoRR::LegoObject_UpdateRoutingVectors(LegoObject* liveObj, real32 xPos, real32 yPos)
{
	Gods98::Container* cont;
	Vector3F oldPos;

	if (liveObj->type == LegoObject_Vehicle) cont = Vehicle_GetActivityContainer(liveObj->vehicle);
	else if (liveObj->type == LegoObject_MiniFigure) cont = Creature_GetActivityContainer(liveObj->miniFigure);
	else if (liveObj->type == LegoObject_RockMonster) cont = Creature_GetActivityContainer(liveObj->rockMonster);

	Gods98::Container_GetPosition(cont, nullptr, &oldPos);
	if (xPos != oldPos.x || yPos != oldPos.y) {
		liveObj->faceDirection.x = xPos;
		liveObj->faceDirection.y = yPos;
		liveObj->faceDirection.z = 0.0f;
		liveObj->tempPosition = oldPos;
		Gods98::Maths_Vector3DSubtract(&liveObj->faceDirection, &liveObj->faceDirection, &liveObj->tempPosition);
		liveObj->faceDirection.z = 0.0f;
		liveObj->faceDirectionLength = Gods98::Maths_Vector3DModulus(&liveObj->faceDirection);
		Gods98::Maths_Vector3DScale(&liveObj->faceDirection, &liveObj->faceDirection, 1.0f / liveObj->faceDirectionLength);
	}

	if (liveObj->type == LegoObject_Vehicle) {
		if (liveObj->flags1 & LIVEOBJ1_LIFTING) Vehicle_SetOrientation(liveObj->vehicle, -liveObj->faceDirection.x, -liveObj->faceDirection.y, -liveObj->faceDirection.z);
		else Vehicle_SetOrientation(liveObj->vehicle, liveObj->faceDirection.x, liveObj->faceDirection.y, liveObj->faceDirection.z);
		Vehicle_SetPosition(liveObj->vehicle, xPos, yPos, LegoObject_GetWorldZCallback, _noinline_Lego_GetMap());
	}
	else if (liveObj->type == LegoObject_MiniFigure) {
		if (liveObj->flags1 & LIVEOBJ1_LIFTING) Creature_SetOrientation(liveObj->miniFigure, -liveObj->faceDirection.x, -liveObj->faceDirection.y);
		else Creature_SetOrientation(liveObj->miniFigure, liveObj->faceDirection.x, liveObj->faceDirection.y);
		Creature_SetPosition(liveObj->miniFigure, xPos, yPos, LegoObject_GetWorldZCallback_Lake, _noinline_Lego_GetMap());
	}
	else if (liveObj->type == LegoObject_RockMonster) {
		Creature_SetOrientation(liveObj->rockMonster, liveObj->faceDirection.x, liveObj->faceDirection.y);
		Creature_SetPosition(liveObj->rockMonster, xPos, yPos, LegoObject_GetWorldZCallback, _noinline_Lego_GetMap());
	}
}

// <LegoRR.exe @004428a0>

void __cdecl LegoRR::LegoObject_SetPositionAndHeading(LegoObject* liveObj, real32 xPos, real32 yPos, real32 theta, bool32 assignHeading)
{
	// Stock form (0x004428a0): in-place rotate of {0,1,0}, type if-chain with out-of-line Lego_GetMap, inline
	// Scale/Add tail; the (real32)(...) cast keeps VC5 from folding the GetWorldZ argument slot.
	Vector3F dir;
	if (assignHeading) {
		dir.z = 0.0f; dir.x = 0.0f; dir.y = 1.0f;
		Vector3F axis;
		axis.y = 0.0f; axis.x = 0.0f; axis.z = -1.0f;
		Gods98::Maths_Vector3DRotate(&dir, &dir, &axis, theta);
	}
	if (liveObj->type == LegoObject_Vehicle) {
		if (assignHeading) Vehicle_SetOrientation(liveObj->vehicle, dir.x, dir.y, dir.z);
		Vehicle_SetPosition(liveObj->vehicle, xPos, yPos, LegoObject_GetWorldZCallback, noinline(Lego_GetMap)());
	}
	else if (liveObj->type == LegoObject_MiniFigure) {
		if (assignHeading) Creature_SetOrientation(liveObj->miniFigure, dir.x, dir.y);
		Creature_SetPosition(liveObj->miniFigure, xPos, yPos, LegoObject_GetWorldZCallback_Lake, noinline(Lego_GetMap)());
	}
	else if (liveObj->type == LegoObject_RockMonster) {
		if (assignHeading) Creature_SetOrientation(liveObj->rockMonster, dir.x, dir.y);
		Creature_SetPosition(liveObj->rockMonster, xPos, yPos, LegoObject_GetWorldZCallback, noinline(Lego_GetMap)());
	}
	else if (liveObj->type == LegoObject_Building) {
		if (assignHeading) Building_SetOrientation(liveObj->building, dir.x, dir.y);
		Building_SetPosition(liveObj->building, xPos, yPos, LegoObject_GetWorldZCallback, noinline(Lego_GetMap)());
	}
	else if (liveObj->flags3 & LIVEOBJ3_SIMPLEOBJECT) {
		if (assignHeading) Gods98::Container_SetOrientation(liveObj->other, nullptr, dir.x, dir.y, dir.z, 0.0f, 0.0f, -1.0f);
		Gods98::Container_SetPosition(liveObj->other, nullptr, xPos, yPos, (real32)(Map3D_GetWorldZ(noinline(Lego_GetMap)(), xPos, yPos)));
	}
	if (assignHeading) liveObj->faceDirection = dir;
	liveObj->faceDirectionLength = 0.01f;
	Gods98::Maths_Vector3DScale(&liveObj->tempPosition, &liveObj->faceDirection, -liveObj->faceDirectionLength);
	Vector3F newPos = { xPos, yPos, 0.0f };
	Gods98::Maths_Vector3DAdd(&liveObj->tempPosition, &liveObj->tempPosition, &newPos);
}

// <LegoRR.exe @00442b10>
/// Apply this frame's first-person input (turn, strafe, forward) to the object's
/// container, undoing the move if it hits impassable terrain, a seam, or walks into
/// another object. Returns 0 (no input), 1 (moved), 3 (facing a drillable wall)
/// or 4 (reversing without CROSSLAND); clears the input either way.

sint32 __cdecl LegoRR::LegoObject_FP_UpdateMovement(LegoObject* liveObj, real32 elapsed, OUT real32* transSpeed)
{
	// Stock form (0x00442b10): out-of-line Lego_IsNoclipOn/Lego_GetMap, Gods98 helpers for the translation
	// (Normalize/Scale) and the collision test (2D Subtract/Normalize/DotProduct), type if-chain, locals at
	// function scope. Not yet strict (two block-local stack slots).
	Gods98::Container* cont = LegoObject_GetActivityContainer(liveObj);
	sint32 result = 0;
	sint32 bx, by;
	real32 routeSpeed, frameTransSpeed;
	uint32 isBackward;
	Point2F newPos;
	Point2F oldPos2D;
	Vector3F origDir, origUp, origPos;
	bool32 blockedByObject;
	isBackward = (liveObj->forwardSignFP < 0);

	LegoObject_CalculateSpeeds(liveObj, elapsed, &routeSpeed, &frameTransSpeed);
	Gods98::Container_GetOrientation(cont, nullptr, &origDir, &origUp);
	Gods98::Container_GetPosition(cont, nullptr, &origPos);
	oldPos2D.x = origPos.x;
	oldPos2D.y = origPos.y;

	if (0.0f != liveObj->rotateSpeedFP) {
		// When backing up in a vehicle, reverse the direction of rotation for controls.
		real32 sign = 1.0f;
		if (liveObj->type == LegoObject_Vehicle) sign = isBackward ? -1.0f : 1.0f;
		Gods98::Container_AddRotation(cont, Gods98::Container_Combine::Before, 0.0f, 1.0f, 0.0f,
									  sign * elapsed * liveObj->rotateSpeedFP);
		result = 1;
		/// NOTE: Vanilla records the orientation from before this rotation.
		liveObj->faceDirection = origDir;
	}
	if (liveObj->strafeSignFP != 0 || liveObj->forwardSignFP != 0) {
		Vector3F trans;
		trans.x = (real32)liveObj->strafeSignFP;
		trans.y = 0.0f;
		trans.z = (real32)liveObj->forwardSignFP;
		Gods98::Maths_Vector3DNormalize(&trans);
		Gods98::Maths_Vector3DScale(&trans, &trans, routeSpeed);
		Gods98::Container_AddTranslation(cont, Gods98::Container_Combine::Before, trans.x, trans.y, trans.z);
		result = 1;
	}

	if (result != 0) {
		blockedByObject = false;
		LegoObject_GetBlockPos(liveObj, &bx, &by);
		LegoObject_GetPosition(liveObj, &newPos.x, &newPos.y);
		LegoObject* collideObj = LegoObject_FindCollision(liveObj, &newPos, 0.0f, true);
		if (collideObj != nullptr) {
			// Blocked only when moving towards the other object.
			Vector3F away; // Vector3F (not Point2F): VC5 then packs it into trans's 12-byte slot, as stock does
			LegoObject_GetPosition(collideObj, &away.x, &away.y);
			Gods98::Maths_Vector2DSubtract((Point2F*)&away, &newPos, (Point2F*)&away);
			Gods98::Maths_Vector2DSubtract(&oldPos2D, &newPos, &oldPos2D);
			Gods98::Maths_Vector2DNormalize(&oldPos2D);
			Gods98::Maths_Vector2DNormalize((Point2F*)&away);
			if (Gods98::Maths_Vector2DDotProduct((Point2F*)&away, &oldPos2D) <= 0.0f) {
				blockedByObject = true;
			}
		}

		if (!noinline(Lego_IsNoclipOn)() &&
			(!Lego_GetCrossTerrainType(liveObj, bx, by, bx, by, true) || blockedByObject ||
			 Level_Block_IsSeamWall(bx, by)))
		{
			// Undo the move.
			Gods98::Container_SetPosition(cont, nullptr, origPos.x, origPos.y, origPos.z);
			Gods98::Container_SetOrientation(cont, nullptr, origDir.x, origDir.y, origDir.z, origUp.x, origUp.y, origUp.z);
			liveObj->faceDirection = origDir;
		}
		else {
			if (Level_Block_IsWall(bx, by)) {
				// Inside a wall block (e.g. with noclip): adjust the position against the wall.
				Map3D_ProjectToBlockEdge(noinline(Lego_GetMap)(), newPos.x, newPos.y, Level_Block_IsGap(bx, by), 0.0f, &newPos.x, &newPos.y);
			}
			if (liveObj->type == LegoObject_Vehicle)
				Vehicle_SetPosition(liveObj->vehicle, newPos.x, newPos.y, LegoObject_GetWorldZCallback, noinline(Lego_GetMap)());
			else if (liveObj->type == LegoObject_MiniFigure)
				Creature_SetPosition(liveObj->miniFigure, newPos.x, newPos.y, LegoObject_GetWorldZCallback_Lake, noinline(Lego_GetMap)());
			else if (liveObj->type == LegoObject_RockMonster)
				Creature_SetPosition(liveObj->rockMonster, newPos.x, newPos.y, LegoObject_GetWorldZCallback, noinline(Lego_GetMap)());
		}

		if (Level_Block_IsWall(bx, by) && LiveObject_CanDrillBlock(liveObj, bx, by, false, true) &&
			(liveObj->type != LegoObject_MiniFigure || LegoObject_HasToolEquipped(liveObj, LegoObject_ToolType_Drill)))
		{
			result = 3;
		}
		if (isBackward && !(StatsObject_GetStatsFlags1(liveObj) & STATS1_CROSSLAND)) {
			result = 4;
		}
	}

	liveObj->strafeSignFP = 0;
	liveObj->forwardSignFP = 0;
	liveObj->rotateSpeedFP = 0.0f;
	if (result != 0) {
		*transSpeed = frameTransSpeed;
	}
	return result;
}

// <LegoRR.exe @00442f80>

void __cdecl LegoRR::LegoObject_UpdateWorldStickyPosition(LegoObject* liveObj, real32 elapsed)
{


	Vector3F up;

	AITask_LiveObject_ClearPerforming(liveObj);

	if (liveObj->type == LegoObject_Vehicle) {
		real32 xPos, yPos;
		LegoObject_GetPosition(liveObj, &xPos, &yPos);
		Vehicle_SetPosition(liveObj->vehicle, xPos, yPos, LegoObject_GetWorldZCallback, noinline(Lego_GetMap)());
	}
	else if (liveObj->type == LegoObject_Building) {
		real32 xPos, yPos;
		LegoObject_GetPosition(liveObj, &xPos, &yPos);
		Building_SetPosition(liveObj->building, xPos, yPos, LegoObject_GetWorldZCallback, noinline(Lego_GetMap)());
	}
	else if (liveObj->type == LegoObject_RockMonster) {
		real32 xPos, yPos;
		LegoObject_GetPosition(liveObj, &xPos, &yPos);
		Creature_SetPosition(liveObj->rockMonster, xPos, yPos, LegoObject_GetWorldZCallback, noinline(Lego_GetMap)());
	}
	else if (liveObj->type == LegoObject_MiniFigure) {
		Vector3F wPos;
		sint32 bx, by;
		Point2F newPos;
		Gods98::Container* cont = LegoObject_GetActivityContainer(liveObj);
		Gods98::Container_GetPosition(cont, nullptr, &wPos);
		newPos.x = wPos.x;
		newPos.y = wPos.y;

		LegoObject_GetBlockPos(liveObj, &bx, &by);

		if (Level_Block_IsWall(bx, by) && !Level_Block_IsSeamWall(bx, by)) {
			Point2F dir;
			real32 timeValue, dist;
			Map3D_ProjectToBlockEdge(noinline(Lego_GetMap)(), newPos.x, newPos.y, Level_Block_IsGap(bx, by), 0.0f, &dir.x, &dir.y);

			Gods98::Maths_Vector2DSubtract(&dir, &dir, &newPos);

			timeValue = (elapsed / 2.0f);
			if ((dist = Gods98::Maths_Vector2DModulus(&dir)) > timeValue) {
				Gods98::Maths_Vector2DScale(&dir, &dir, (timeValue / dist));
				Gods98::Maths_Vector2DAdd(&newPos, &newPos, &dir);
			}
		}

		up.z = LegoObject_GetWorldZCallback(newPos.x, newPos.y, noinline(Lego_GetMap)());
		if (wPos.x != newPos.x || wPos.y != newPos.y || wPos.z != up.z) {
			Creature_SetPosition(liveObj->miniFigure, newPos.x, newPos.y, LegoObject_GetWorldZCallback_Lake, noinline(Lego_GetMap)());
		}
	}
	else if (liveObj->type == LegoObject_PowerCrystal || liveObj->type == LegoObject_Ore ||
			 liveObj->type == LegoObject_Barrier || liveObj->type == LegoObject_Dynamite ||
			 liveObj->type == LegoObject_ElectricFence || liveObj->type == LegoObject_OohScary)
	{
		if (liveObj->carryingThisObject == nullptr) {
			sint32 bx, by;
			LegoObject_GetBlockPos(liveObj, &bx, &by);

			if (liveObj->type != LegoObject_Barrier && Level_Block_IsRockFallFX(bx, by) &&
				liveObj->cameraNull == nullptr)
			{
				liveObj->cameraNull = Effect_GetTumbleNull_RockFall(bx, by);
				liveObj->targetBlockPos.x = (real32)(uint32)bx;
				liveObj->targetBlockPos.y = (real32)(uint32)by;
				liveObj->flags3 &= ~LIVEOBJ3_ALLOWCULLING_UNK;
			}

			if (liveObj->cameraNull != nullptr &&
				Level_Block_IsRockFallFX((sint32)liveObj->targetBlockPos.x, (sint32)liveObj->targetBlockPos.y))
			{
				Vector3F wPos;
				real32 zPos;
				Gods98::Container_GetPosition(liveObj->cameraNull, nullptr, &wPos);
				zPos = Map3D_GetWorldZ(noinline(Lego_GetMap)(), wPos.x, wPos.y);
				zPos -= 1.2285f;
				if (wPos.z > zPos) wPos.z = zPos;
				Gods98::Container_SetPosition(liveObj->other, nullptr, wPos.x, wPos.y, wPos.z);
				Gods98::Container_SetOrientation(liveObj->other, liveObj->cameraNull, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f);
			}
			else {
				Vector3F wPos;
				real32 zPos;
				Vector3F dir;
				liveObj->cameraNull = nullptr;

				Gods98::Container_GetPosition(liveObj->other, nullptr, &wPos);
				zPos = Map3D_GetWorldZ(noinline(Lego_GetMap)(), wPos.x, wPos.y);
				zPos -= 1.2285f;
				if (wPos.z < (zPos - 0.5f)) {
					wPos.z += elapsed;
					if (wPos.z > zPos) wPos.z = zPos;
					Gods98::Container_SetPosition(liveObj->other, nullptr, wPos.x, wPos.y, wPos.z);
				}
				if (wPos.z > (zPos + 0.5f)) {
					wPos.z -= elapsed;
					if (wPos.z < zPos) wPos.z = zPos;
					Gods98::Container_SetPosition(liveObj->other, nullptr, wPos.x, wPos.y, wPos.z);
				}

				Gods98::Container_GetOrientation(liveObj->other, nullptr, &dir, &up);
				if (dir.z < 0.0f) {
					dir.z -= (elapsed / -20.0f);
					if (dir.z > 0.0f) dir.z = 0.0f;
					Gods98::Container_SetOrientation(liveObj->other, nullptr, dir.x, dir.y, dir.z, 0.0f, 0.0f, -1.0f);
				}
				else if (dir.z > 0.0f) {
					dir.z -= (elapsed / 20.0f);
					if (dir.z < 0.0f) dir.z = 0.0f;
					Gods98::Container_SetOrientation(liveObj->other, nullptr, dir.x, dir.y, dir.z, 0.0f, 0.0f, -1.0f);
				}
			}
		}
	}
}

// Symbol-counter phase for the bodies after the vanilla UpdateWorldStickyPosition (one pad per line).
VC5_SYMPAD_Y(128, 907042); VC5_SYMPAD_Y(128, 957042); VC5_SYMPAD_Y(128, 1007042); VC5_SYMPAD_Y(123, 1057042);




// <LegoRR.exe @00443510>
/// Keep the driver's container glued to the vehicle's driver null (or the
/// vehicle itself), only writing position/orientation when they differ.
void __cdecl LegoRR::LegoObject_UpdateDriverStickyPosition(LegoObject* drivenVehicleObj)
{
	Gods98::Container* driverCont = LegoObject_GetActivityContainer(drivenVehicleObj->driveObject);
	Gods98::Container* vehicleCont;
	if (drivenVehicleObj->type == LegoObject_Vehicle) {
		vehicleCont = Vehicle_GetDriverNull(drivenVehicleObj->vehicle);
		if (vehicleCont != nullptr) {
			goto got_vehicleCont;
		}
	}
	vehicleCont = LegoObject_GetActivityContainer(drivenVehicleObj);
got_vehicleCont:

	Vector3F driverPos, vehiclePos;
	Gods98::Container_GetPosition(driverCont, nullptr, &driverPos);
	Gods98::Container_GetPosition(vehicleCont, nullptr, &vehiclePos);
	if (driverPos.x != vehiclePos.x || driverPos.y != vehiclePos.y || driverPos.z != vehiclePos.z) {
		Gods98::Container_SetPosition(driverCont, nullptr, vehiclePos.x, vehiclePos.y, vehiclePos.z);
	}

	Vector3F driverDir, driverUp, vehicleDir, vehicleUp;
	Gods98::Container_GetOrientation(driverCont, nullptr, &driverDir, &driverUp);
	Gods98::Container_GetOrientation(vehicleCont, nullptr, &vehicleDir, &vehicleUp);
	if (driverDir.x != vehicleDir.x || driverDir.y != vehicleDir.y || driverDir.z != vehicleDir.z ||
		driverUp.x != vehicleUp.x || driverUp.y != vehicleUp.y || driverUp.z != vehicleUp.z)
	{
		Gods98::Container_SetOrientation(driverCont, nullptr, vehicleDir.x, vehicleDir.y, vehicleDir.z,
										 vehicleUp.x, vehicleUp.y, vehicleUp.z);
	}
}

// <LegoRR.exe @00443670>
/// Try up to five random waiting animations if the unit is idle and carries nothing.
bool32 __cdecl LegoRR::LegoObject_TryWaiting(LegoObject* liveObj)
{
	if ((liveObj->flags1 & LIVEOBJ1_CARRYING) != LIVEOBJ1_NONE ||
		LegoObject_IsBusy(liveObj))
	{
		return false;
	}

	for (uint32 attempt = 0; attempt < 5; attempt++) {
		LegoObject_SetActivity(liveObj,
			(Activity_Type)((sint16)Gods98::Maths_Rand() % 0x15 + Activity_Waiting1), 1);
		if (LegoObject_UpdateActivityChange(liveObj)) {
			liveObj->flags1 |= LIVEOBJ1_WAITING;
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @004436f0>
/// Is this a rock monster that is allowed to gather (used all over the creature AI)?
bool32 __cdecl LegoRR::LegoObject_IsRockMonsterCanGather(LegoObject* liveObj)
{
	return liveObj->type == LegoObject_RockMonster &&
		(liveObj->flags3 & LIVEOBJ3_CANGATHER) != LIVEOBJ3_NONE;
}
// <LegoRR.exe @00443710>
/// When blockPos fails LegoObject_IsBlockRoutable, search outward from it for a
/// block that passes and return the end of that route.
bool32 __cdecl LegoRR::LegoObject_FindNearestValidBlock(LegoObject* liveObj, const Point2I* blockPos, OUT Point2I* out_blockPos, undefined4 unused)
{
	bool32 allowWall = false;
	sint32* bxList;
	sint32* byList;
	uint32 count;

	if (!LegoObject_IsBlockRoutable(liveObj, blockPos, &allowWall)) {
		/// NOTE: Vanilla retries the identical search once if the first attempt fails; the
		///       route builder keeps global state, so the second call can succeed.
		if (LegoObject_Route_BuildList(liveObj, blockPos->x, blockPos->y, 0, 0, &bxList, &byList, &count, (LegoObject_RouteChooseBlockCallback)LegoObject_IsBlockRoutable, &allowWall) ||
			LegoObject_Route_BuildList(liveObj, blockPos->x, blockPos->y, 0, 0, &bxList, &byList, &count, (LegoObject_RouteChooseBlockCallback)LegoObject_IsBlockRoutable, &allowWall))
		{
			out_blockPos->x = bxList[count - 1];
			out_blockPos->y = byList[count - 1];
			Gods98::Mem_Free(bxList);
			Gods98::Mem_Free(byList);
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @004437f0>
/// Start a wake-up animation only for a powered-off rock monster that is not
/// already in the wake-up transition.
void __cdecl LegoRR::LegoObject_RockMonster_DoWakeUp(LegoObject* liveObj)
{
	if (liveObj->type == LegoObject_RockMonster &&
		(liveObj->flags3 & LIVEOBJ3_POWEROFF) != LIVEOBJ3_NONE &&
		(liveObj->flags2 & LIVEOBJ2_WAKINGUP) == LIVEOBJ2_NONE)
	{
		liveObj->flags2 |= LIVEOBJ2_WAKINGUP;
		LegoObject_SetActivity(liveObj, Activity_WakeUp, false);
		LegoObject_UpdateActivityChange(liveObj);
	}
}

// <LegoRR.exe @00443840>
/// Check whether a route block has traversable terrain and is free of hazards and foundations.
bool32 __cdecl LegoRR::LegoObject_IsBlockRoutable(
	LegoObject* liveObj, const Point2I* blockPos, bool32* pAllowWall)
{
	bool32 blockCheck;
	int crossTerrain;

	if ((*pAllowWall == 0) && (blockCheck = Level_Block_IsWall(blockPos->x, blockPos->y), blockCheck != 0)) {
		return false;
	}
	crossTerrain = Lego_GetCrossTerrainType(liveObj, blockPos->x, blockPos->y, blockPos->x, blockPos->y, true);
	if (((crossTerrain != 0) &&
		(blockCheck = Level_GetObjectDamageFromSurface(liveObj, blockPos->x, blockPos->y, 0.0f, nullptr),
		blockCheck == 0)) && (blockCheck = Level_Block_IsFoundationOrBusyFloor(blockPos), blockCheck == 0)) {
		return true;
	}
	return false;
}

// <LegoRR.exe @004438b0>
/// Advance an object along its route curve. At the end of a segment, step to the
/// next route block (or, at the final block, apply the block's action flag and end
/// the route). Starts drilling at a wall block, stops early near gather/attack/
/// place targets and on collisions, and keeps the object's position on the curve.

// Stock form (0x004438b0): Gods98-style locals (drill and route-end block locals scoped as in stock),
// switch cases in the disc's code order, routeBlocks NULL test last, noinline Lego_GetMap.
void __cdecl LegoRR::LegoObject_Route_UpdateMovement(LegoObject* liveObj, real32 elapsed)
{
	RoutingBlock* routeBlocks;
	real32 transSpeed = elapsed;
	bool32 useRoutingPos;
	bool32 keepMoving = true;
	real32 routeSpeed;
	Point2F curvePos;
	real32 drillX, drillY;
	sint32 drillBx, drillBy;
	Point2F d;
	LegoObject* collideObj;

	routeBlocks = liveObj->routeBlocks;
	if (routeBlocks != nullptr) {
		if (liveObj->type == LegoObject_Vehicle) {
			liveObj->elapsedTime1 = 0.0f;
		}

		if (!(liveObj->routeCurveCurrDist < liveObj->routeCurveTotalDist)) {
			if (liveObj->flags3 & LIVEOBJ3_UNK_400) {
				RoutingBlock* block = &routeBlocks[liveObj->routeBlocksCurrent];
				liveObj->flags3 &= ~LIVEOBJ3_UNK_400;
				switch (block->actionByte) {
				case ROUTE_ACTION_REINFORCE:   liveObj->flags1 |= LIVEOBJ1_REINFORCING; break;
				case ROUTE_ACTION_GATHERROCK:  liveObj->flags1 |= LIVEOBJ1_GATHERINGROCK; break;
				case ROUTE_ACTION_CLEAR:       liveObj->flags1 |= LIVEOBJ1_CLEARING; break;
				case ROUTE_ACTION_UNK_5:       liveObj->flags1 |= LIVEOBJ1_UNK_800; break;
				case ROUTE_ACTION_REPAIRDRAIN: liveObj->flags1 |= LIVEOBJ1_REPAIRDRAINING; break;
				case ROUTE_ACTION_PLACE:       liveObj->flags1 |= LIVEOBJ1_PLACING; break;
				case ROUTE_ACTION_STORE:       liveObj->flags1 |= LIVEOBJ1_STORING; break;
				case ROUTE_ACTION_UNK_10:      liveObj->flags1 |= LIVEOBJ1_ENTERING_WALLHOLE; break;
				case ROUTE_ACTION_DROP:        LegoObject_DropCarriedObject(liveObj, true); break;
				case ROUTE_ACTION_EAT:         liveObj->flags1 |= LIVEOBJ1_EATING; break;
				case ROUTE_ACTION_UNK_13:      liveObj->flags2 |= LIVEOBJ2_GETTINGTOOL; break;
				case ROUTE_ACTION_UNK_12:      liveObj->flags2 |= LIVEOBJ2_UNK_4; break;
				case ROUTE_ACTION_TRAIN:       liveObj->flags2 |= LIVEOBJ2_TRAINING; break;
				case ROUTE_ACTION_UPGRADE:     liveObj->flags2 |= LIVEOBJ2_UPGRADING; break;
				case ROUTE_ACTION_UNK_16:      liveObj->flags2 |= LIVEOBJ2_ATTACKINGPATH; break;
				case ROUTE_ACTION_RECHARGE:    liveObj->flags2 |= LIVEOBJ2_RECHARGING; break;
				case ROUTE_ACTION_UNK_17:      liveObj->flags2 |= LIVEOBJ2_ATTACKINGMONSTER; break;
				case ROUTE_ACTION_DOCK:        LegoObject_TryDock_AtObject2FC(liveObj); break;
				case ROUTE_ACTION_21:          liveObj->flags2 |= LIVEOBJ2_UNK_80000000; break;
				case ROUTE_ACTION_ATTACK:      AITask_LiveObject_CompleteTask(liveObj, AITask_Type_AttackObject, nullptr, true); break;
				}
				if (block->flagsByte & ROUTE_FLAG_UNK_20) {
					liveObj->flags2 |= LIVEOBJ2_UNK_80000;
				}
				LegoObject_Route_End(liveObj, true);

				if (liveObj->flags1 & LIVEOBJ1_SCAREDBYPLAYER) {
					if (((uint32)(sint32)Gods98::Maths_Rand() % (uint32)(sint32)(10.0f / elapsed)) == 0) {
						liveObj->flags1 &= ~LIVEOBJ1_SCAREDBYPLAYER;
					}
					else {
						LiveObject_UpdateRandomMove(liveObj, 150.0f, true);
					}
				}
				return;
			}

			useRoutingPos = false;
			if (liveObj->routeBlocksTotal > 1) {
				liveObj->routeBlocksCurrent++;
				if ((routeBlocks[liveObj->routeBlocksCurrent].flagsByte & ROUTE_FLAG_UNK_10) &&
					routeBlocks[liveObj->routeBlocksCurrent].actionByte != ROUTE_ACTION_UNK_1)
				{
					useRoutingPos = true;
				}
			}
			else {
				liveObj->flags3 |= LIVEOBJ3_UNK_400;
				routeBlocks[liveObj->routeBlocksCurrent].flagsByte |= ROUTE_FLAG_UNK_8;
			}
			{
				uint32 nextIndex = liveObj->routeBlocksCurrent;
				if (useRoutingPos) nextIndex++;
				if (routeBlocks[nextIndex].actionByte == ROUTE_ACTION_UNK_5) {
					LegoObject_Route_AimCarriedObjectAtTarget(liveObj);
				}
			}
			keepMoving = LegoObject_Route_BuildNextCurve(liveObj, useRoutingPos, (liveObj->flags3 & LIVEOBJ3_CANTURN),
															!(liveObj->flags1 & LIVEOBJ1_CARRYING));
			if (liveObj->routeBlocksCurrent >= liveObj->routeBlocksTotal - 1) {
				liveObj->flags3 |= LIVEOBJ3_UNK_400;
			}
		}
		if (!keepMoving)
			return;

		{
		if (!(liveObj->flags1 & LIVEOBJ1_DRILLING) &&
			routeBlocks[liveObj->routeBlocksCurrent].actionByte == ROUTE_ACTION_UNK_1 &&
			LegoObject_GetDrillNullPosition(liveObj, &drillX, &drillY) &&
			Lego_WorldToBlockPos_NoZ(drillX, drillY, &drillBx, &drillBy) &&
			Level_Block_IsWall(drillBx, drillBy) &&
			drillBx == routeBlocks[liveObj->routeBlocksCurrent].blockPos.x &&
			drillBy == routeBlocks[liveObj->routeBlocksCurrent].blockPos.y)
		{
			if (LiveObject_CanDrillBlock(liveObj, (sint32)liveObj->targetBlockPos.x, (sint32)liveObj->targetBlockPos.y,
												   (liveObj->flags3 & LIVEOBJ3_UNK_2000000), true))
			{
				liveObj->flags1 |= (LIVEOBJ1_DRILLING|LIVEOBJ1_DRILLINGSTART);
			}
			else {
				liveObj->flags1 |= LIVEOBJ1_CANTDO;
			}
		}
		}

		LegoObject_CalculateSpeeds(liveObj, elapsed, &routeSpeed, &transSpeed);
		if (!(liveObj->flags3 & LIVEOBJ3_UNK_4000)) {
			liveObj->routeCurveCurrDist = routeSpeed + liveObj->routeCurveCurrDist;
		}
		if (liveObj->routeCurveCurrDist > liveObj->routeCurveTotalDist) {
			real32 overshoot = liveObj->routeCurveCurrDist - liveObj->routeCurveTotalDist;
			liveObj->routeCurveCurrDist = liveObj->routeCurveTotalDist;
			liveObj->routeCurveInitialDist = overshoot;
		}

		BezierCurve_Interpolate(&liveObj->routingCurve, liveObj->routeCurveCurrDist, &curvePos);
		{
			RoutingBlock* block = &routeBlocks[liveObj->routeBlocksCurrent];
			Point2F targetPos;
			if (block->actionByte == ROUTE_ACTION_GATHERROCK) {
				if (liveObj->routeToObject != nullptr) {
					LegoObject_GetPosition(liveObj->routeToObject, &targetPos.x, &targetPos.y);
					d.x = targetPos.x - curvePos.x;
					d.y = targetPos.y - curvePos.y;
					real32 dist = Gods98::Maths_Vector2DModulus(&d);
					if (dist <= 6.6f) {
						liveObj->flags1 |= LIVEOBJ1_GATHERINGROCK;
						LegoObject_Route_End(liveObj, true);
						if (liveObj->type == LegoObject_MiniFigure && 0.0f != dist) {
							Creature_SetOrientation(liveObj->miniFigure, d.x, d.y);
							liveObj->faceDirection.x = d.x;
							liveObj->faceDirection.y = d.y;
						}
						return;
					}
				}
			}
			else if (block->actionByte == ROUTE_ACTION_UNK_12) {
				if (liveObj->routeToObject != nullptr) {
					LegoObject_GetPosition(liveObj->routeToObject, &targetPos.x, &targetPos.y);
					real32 dist = (real32)std::sqrt((curvePos.x - targetPos.x) * (curvePos.x - targetPos.x) +
											 (curvePos.y - targetPos.y) * (curvePos.y - targetPos.y));
					if (dist <= StatsObject_GetCollRadius(liveObj->routeToObject)) {
						liveObj->flags2 |= LIVEOBJ2_UNK_4;
						LegoObject_Route_End(liveObj, true);
						return;
					}
				}
			}
			else if (block->actionByte == ROUTE_ACTION_PLACE && !(block->flagsByte & (ROUTE_FLAG_GOTOBUILDING|ROUTE_FLAG_UNK_8))) {
				Point2F endPos = liveObj->routingCurve.points[liveObj->routingCurve.count - 1];
				real32 dx = curvePos.x - endPos.x;
				real32 dy = curvePos.y - endPos.y;
				if ((real32)std::sqrt(dx * dx + dy * dy) <= 6.0f) {
					liveObj->flags1 |= LIVEOBJ1_PLACING;
					LegoObject_Route_End(liveObj, true);
					return;
				}
			}
		}

		if (!(liveObj->flags3 & LIVEOBJ3_UNUSED_800)) {
			RouteAction action = routeBlocks[liveObj->routeBlocksCurrent].actionByte;
			if (action != ROUTE_ACTION_STORE && action != ROUTE_ACTION_REPAIRDRAIN &&
				action != ROUTE_ACTION_GATHERROCK && action != ROUTE_ACTION_UNK_5)
			{
				collideObj = LegoObject_FindCollision(liveObj, &curvePos, 0.0f, false);
				if (collideObj != nullptr) {
					if ((StatsObject_GetStatsFlags1(liveObj) & STATS1_BUMPDAMAGE) && collideObj->type == LegoObject_Vehicle) {
						LegoObject_Route_End(liveObj, false);
						LegoObject_SetActivity(liveObj, Activity_Repair, 0);
						LegoObject_UpdateActivityChange(liveObj);
						liveObj->routeToObject = collideObj;
						liveObj->flags2 |= LIVEOBJ2_BUMPDAMAGING;
						return;
					}
					LegoObject_Route_BuildNextCurve(liveObj, false, false, false);
					liveObj->flags3 |= LIVEOBJ3_UNUSED_800;
					liveObj->routeCurveCurrDist = routeSpeed + liveObj->routeCurveCurrDist;
				}
			}
		}

		if (!(liveObj->flags3 & LIVEOBJ3_UNK_4000)) {
			LegoObject_UpdateRoutingVectors(liveObj, curvePos.x, curvePos.y);
		}

		if (routeBlocks[liveObj->routeBlocksTotal - 1].actionByte == ROUTE_ACTION_CLEAR && liveObj->type == LegoObject_Vehicle) {
			Point2I blockPos;
			Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), curvePos.x, curvePos.y, &blockPos.x, &blockPos.y);
			sint32 lx = routeBlocks[liveObj->routeBlocksTotal - 1].blockPos.x, ly = routeBlocks[liveObj->routeBlocksTotal - 1].blockPos.y;
			if (blockPos.x == lx && blockPos.y == ly) {
				liveObj->flags1 |= LIVEOBJ1_CLEARING;
				LegoObject_Route_End(liveObj, true);
			}
		}
	}
	else {
		LegoObject_Route_End(liveObj, false);
	}
}

// <LegoRR.exe @004440a0>
void __cdecl LegoRR::LegoObject_TryDock_AtObject2FC(LegoObject* liveObj)
{
	LegoObject* docksObj = liveObj->routeToObject;
	if (docksObj != nullptr && docksObj->type == LegoObject_Building) {
		liveObj->flags4 |= LIVEOBJ4_DOCKOCCUPIED;
		docksObj->flags4 |= LIVEOBJ4_DOCKOCCUPIED;
		AITask_LiveObject_CompleteTask(liveObj, AITask_Type_Dock, nullptr, true);
	}
}

// <LegoRR.exe @004440f0>
/// Drain carrier health over time, let eligible carriers rest, or drop an unsafe load.
void __cdecl LegoRR::LegoObject_UpdateCarryingEnergy(LegoObject* liveObj, real32 elapsed)
{
	if ((liveObj->flags1 & LIVEOBJ1_CARRYING) &&
		(liveObj->type != LegoObject_RockMonster ||
		 liveObj->carriedObjects[0]->type == LegoObject_Boulder))
	{
		if (StatsObject_GetCarryMinHealth(liveObj) < liveObj->health &&
			!(liveObj->flags4 & LIVEOBJ4_CALLTOARMS))
		{
			const real32 restHealthRatio = StatsObject_GetRestPercent(liveObj) * 0.01f;
			if (0.0f != restHealthRatio && !(liveObj->flags1 & LIVEOBJ1_TURNING) &&
				liveObj->carryRestTimer_33c * 0.04f > restHealthRatio * liveObj->health)
			{
				Point2I blockPos;
				LegoObject_GetBlockPos(liveObj, &blockPos.x, &blockPos.y);
				if (!Level_Block_IsLava(&blockPos) &&
					blockValue(legoGlobs.currLevel, blockPos.x, blockPos.y).terrain != Lego_SurfaceType_Lake &&
					liveObj->routeBlocksCurrent != liveObj->routeBlocksTotal - 1)
				{
					liveObj->carryRestTimer_33c = 0.0f;
					liveObj->flags3 |= LIVEOBJ3_UNK_4000;
					liveObj->flags1 |= LIVEOBJ1_RESTING;
					LegoObject_SetActivity(liveObj, Activity_Rest, false);
					LegoObject_UpdateActivityChange(liveObj);
				}
			}
			liveObj->carryRestTimer_33c += elapsed;
			return;
		}
		LegoObject_DropCarriedObject(liveObj, false);
	}
}

// <LegoRR.exe @00444260>
/// Finds a traversable neighboring block at random and starts a route to a random point inside it.

bool32 __cdecl LegoRR::LegoObject_TryFindRandomRoute(LegoObject* liveObj)
{
	Point2I offsets[8] = {
		{ -1,  0 }, { -1,  1 }, {  0,  1 }, {  1,  1 },
		{  1,  0 }, {  1, -1 }, {  0, -1 }, { -1, -1 },
	};

	if (LegoObject_IsBusy(liveObj))
		return false;

	sint32 bx, by;
	LegoObject_GetBlockPos(liveObj, &bx, &by);

	for (uint32 attempt = 0; attempt < 16; attempt++) {
		sint32 direction = Gods98::Maths_Rand() % 8;
		if (Lego_GetCrossTerrainType(liveObj, bx + offsets[direction].x, by + offsets[direction].y, bx + offsets[direction].x, by + offsets[direction].y, false)) {
			Vector3F vertices[4];
			Map3D_GetBlockVertexPositions(noinline(Lego_GetMap)(), bx + offsets[direction].x, by + offsets[direction].y, vertices);
			Point2F targetPos;
			targetPos.x = Gods98::Maths_RandRange(vertices[0].x + 1.0f, vertices[2].x - 1.0f);
			targetPos.y = Gods98::Maths_RandRange(vertices[0].y + 1.0f, vertices[2].y - 1.0f);

			sint32* bxList;
			sint32* byList;
			uint32 count;
			if (LegoObject_Route_BuildList(liveObj, bx, by, bx + offsets[direction].x, by + offsets[direction].y,
				&bxList, &byList, &count, nullptr, nullptr))
			{
				if (LegoObject_Route_Begin(liveObj, count, bxList, byList, &targetPos)) {
					Gods98::Mem_Free(bxList);
					Gods98::Mem_Free(byList);
					return true;
				}
				Gods98::Mem_Free(bxList);
				Gods98::Mem_Free(byList);
			}
		}
	}
	return false;
}

// <LegoRR.exe @00444460>

void __cdecl LegoRR::LegoObject_TryRunAway(LegoObject* liveObj, const Point2F* dir)
{
	Point2I blockPos;
	sint32* bxList;
	sint32* byList;
	uint32 count;
	LegoObject_GetBlockPos(liveObj, &blockPos.x, &blockPos.y);

	if (!(liveObj->flags1 & LIVEOBJ1_RUNNINGAWAY) && LegoObject_IsActive(liveObj, true) &&
		!Lego_IsFPObject(liveObj) && liveObj->driveObject == nullptr &&
		!Level_Block_IsWall((uint32)blockPos.x, (uint32)blockPos.y))
	{
		LegoObject_Interrupt(liveObj, true, true);

		Point2F wPos;
		LegoObject_GetPosition(liveObj, &wPos.x, &wPos.y);

		Point2F vec;
		Gods98::Maths_Vector2DScale(&vec, dir, legoGlobs.MiniFigureRunAway);
		Gods98::Maths_Vector2DAdd(&wPos, &vec, &wPos);

		Point2I awayBlockPos;
		if (Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), wPos.x, wPos.y, &awayBlockPos.x, &awayBlockPos.y)) {

			if (awayBlockPos.x == blockPos.x && awayBlockPos.y == blockPos.y) {
				bxList = &blockPos.x;
				byList = &blockPos.y;
				count = 1;
			}
			else if (!LegoObject_Route_BuildList(liveObj,
														  (uint32)blockPos.x, (uint32)blockPos.y,
														  (uint32)awayBlockPos.x, (uint32)awayBlockPos.y,
														  &bxList, &byList, &count, nullptr, nullptr))
			{
				return;
			}

			if (LegoObject_Route_Begin(liveObj, count, bxList, byList, &wPos)) {
				liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].flagsByte |= ROUTE_FLAG_RUNAWAY;
			}

			Gods98::Mem_Free(bxList);
			Gods98::Mem_Free(byList);

			liveObj->flags1 |= LIVEOBJ1_RUNNINGAWAY;
			Bubble_ShowBubble(liveObj);
		}
	}
	VC5_SYMPAD_Y(3, 12410);
}

// <LegoRR.exe @00444620>
/// Interrupt normal behavior and start slipping when the unit is not driven.
void __cdecl LegoRR::LegoObject_DoSlip(LegoObject* liveObj)
{
	if ((liveObj->flags1 & LIVEOBJ1_SLIPPING) == LIVEOBJ1_NONE && liveObj->driveObject == nullptr) {
		LegoObject_Interrupt(liveObj, false, true);
		liveObj->flags1 |= LIVEOBJ1_SLIPPING;
		LegoObject_SetActivity(liveObj, Activity_Slip, false);
		LegoObject_UpdateActivityChange(liveObj);
		AITask_DoAnimationWait(liveObj);
	}
}

// <LegoRR.exe @00444680>
/// Build the next movement curve, avoiding wall edges and turning when required.

bool32 __cdecl LegoRR::LegoObject_Route_BuildNextCurve(LegoObject* liveObj, bool32 useRoutingPos, bool32 flags3_8, bool32 notFlags1_10000)
{
	Point2F tempPos;
	Point2F objWorldPos;
	Point2F faceDir;
	Point2F routeWorldPos;
	Point2F routeDir;
	sint32 objBlockX, objBlockY;
	bool32 canContinue;
	Point2F wallOffset;
	uint32 routeBlockX, routeBlockY;
	bool32 wallHandled, targetIsGap;
	real32 curveLength;

	targetIsGap = wallHandled = false;
	canContinue = true;
	routeBlockX = liveObj->routeBlocks[liveObj->routeBlocksCurrent].blockPos.x;
	routeBlockY = liveObj->routeBlocks[liveObj->routeBlocksCurrent].blockPos.y;
	LegoObject_GetBlockPos(liveObj, &objBlockX, &objBlockY);
	LegoObject_GetPosition(liveObj, &objWorldPos.x, &objWorldPos.y);
	faceDir.x = liveObj->faceDirection.x;
	faceDir.y = liveObj->faceDirection.y;

	if (useRoutingPos) {
		Map3D_BlockToWorldPos(noinline(Lego_GetMap)(), liveObj->routeBlocks[liveObj->routeBlocksCurrent].blockPos.x,
							  liveObj->routeBlocks[liveObj->routeBlocksCurrent].blockPos.y, &tempPos.x, &tempPos.y);
		{
			liveObj->routeBlocksCurrent++;
			uint32 bx = liveObj->routeBlocks[liveObj->routeBlocksCurrent].blockPos.x;
			uint32 by = liveObj->routeBlocks[liveObj->routeBlocksCurrent].blockPos.y;
			Map3D_BlockToWorldPos(noinline(Lego_GetMap)(), bx, by, &routeWorldPos.x, &routeWorldPos.y);
		}
		Map3D_BlockToWorldPos(noinline(Lego_GetMap)(), routeBlockX, routeBlockY, &routeDir.x, &routeDir.y);
	}
	else {
		Map3D_BlockToWorldPos(noinline(Lego_GetMap)(), routeBlockX, routeBlockY, &routeWorldPos.x, &routeWorldPos.y);
		Map3D_BlockToWorldPos(noinline(Lego_GetMap)(), objBlockX, objBlockY, &routeDir.x, &routeDir.y);
	}

	if (liveObj->routeBlocks[liveObj->routeBlocksCurrent].actionByte != ROUTE_ACTION_UNK_1) {
		sint32 targetBlockX, targetBlockY;
		Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), routeWorldPos.x, routeWorldPos.y, &targetBlockX, &targetBlockY);
		targetIsGap = Level_Block_IsGap(targetBlockX, targetBlockY);
		if (Level_Block_IsWall(targetBlockX, targetBlockY) && !Level_Block_IsSeamWall(targetBlockX, targetBlockY)) {
			if (Level_Block_IsCornerInner(targetBlockX, targetBlockY)) {
				if (std::fabs(routeWorldPos.x - routeDir.x) > std::fabs(routeWorldPos.y - routeDir.y)) {
					Point2F offsA[4];
					offsA[0].x = 0.0f; offsA[0].y = -0.1f;
					offsA[1].x = 0.0f; offsA[1].y = -0.1f;
					offsA[2].x = 0.0f; offsA[2].y =  0.1f;
					offsA[3].x = 0.0f; offsA[3].y =  0.1f;
					Gods98::Maths_Vector2DAdd(&routeWorldPos, &offsA[Level_Block_GetDirection(targetBlockX, targetBlockY)], &routeWorldPos);
				}
				else {
					Point2F offsB[4];
					offsB[0].x =  0.1f; offsB[0].y = 0.0f;
					offsB[1].x = -0.1f; offsB[1].y = 0.0f;
					offsB[2].x = -0.1f; offsB[2].y = 0.0f;
					offsB[3].x =  0.1f; offsB[3].y = 0.0f;
					Gods98::Maths_Vector2DAdd(&routeWorldPos, &offsB[Level_Block_GetDirection(targetBlockX, targetBlockY)], &routeWorldPos);
				}
			}
			Map3D_ProjectToBlockEdge(noinline(Lego_GetMap)(), routeWorldPos.x, routeWorldPos.y,
							   Level_Block_IsGap(targetBlockX, targetBlockY), 0.05f, &routeWorldPos.x, &routeWorldPos.y);
			wallHandled = true;
		}
	}

	if (!wallHandled) {
		wallOffset.x = (liveObj->routeBlocks[liveObj->routeBlocksCurrent].blockOffset.x - 0.5f) * Map3D_BlockSize(noinline(Lego_GetMap)());
		wallOffset.y = (liveObj->routeBlocks[liveObj->routeBlocksCurrent].blockOffset.y - 0.5f) * Map3D_BlockSize(noinline(Lego_GetMap)());
		routeWorldPos.x += wallOffset.x;
		routeWorldPos.y += wallOffset.y;
	}

	{
		if (liveObj->routeBlocks[liveObj->routeBlocksCurrent].flagsByte & ROUTE_FLAG_GOTOBUILDING) {
			uint16 dir = liveObj->routeBlocks[liveObj->routeBlocksCurrent].flagsByte & ROUTE_DIRECTION_MASK;
			switch (dir) {
			case 0:
				routeDir.x = 0.0f;
				routeDir.y = 1.0f;
				flags3_8 = false;
				break;
			case 1:
				routeDir.x = 1.0f;
				routeDir.y = 0.0f;
				flags3_8 = false;
				break;
			case 2:
				routeDir.x = 0.0f;
				routeDir.y = -1.0f;
				flags3_8 = false;
				break;
			case 3:
				routeDir.x = -1.0f;
				routeDir.y = 0.0f;
			default:
				flags3_8 = false;
				break;
			}
		}
		else {
			if (!(liveObj->routeBlocks[liveObj->routeBlocksCurrent].flagsByte & ROUTE_FLAG_RUNAWAY)) {
				if ((liveObj->routeBlocks[liveObj->routeBlocksCurrent].flagsByte & ROUTE_FLAG_UNK_8) && (0.0f != wallOffset.x || 0.0f != wallOffset.y)) {
					routeDir.x = wallOffset.x;
					routeDir.y = wallOffset.y;
				}
				else {
					routeDir.x = routeWorldPos.x - routeDir.x;
					routeDir.y = routeWorldPos.y - routeDir.y;
					if (wallHandled && !targetIsGap) {
						if (std::fabs(routeDir.x) > std::fabs(routeDir.y)) routeDir.y = 0.0f;
						else routeDir.x = 0.0f;
					}
					else if (0.0f == routeDir.x && 0.0f == routeDir.y) {
						routeDir.x = routeWorldPos.x - objWorldPos.x;
						routeDir.y = routeWorldPos.y - objWorldPos.y;
					}
				}
			}
			else {
				routeDir.x = routeWorldPos.x - objWorldPos.x;
				routeDir.y = routeWorldPos.y - objWorldPos.y;
			}
		}
	}

	if (flags3_8) {
		Vector3F toTarget;
		Vector3F faceNorm;
		Point2F dirNorm;
		real32 dirDot, targetDot;

		toTarget.x = routeWorldPos.x - objWorldPos.x;
		toTarget.y = routeWorldPos.y - objWorldPos.y;
		toTarget.z = 0.0f;
		faceNorm.x = faceDir.x;
		faceNorm.y = faceDir.y;
		faceNorm.z = 0.0f;
		dirNorm = routeDir;
		Gods98::Maths_Vector3DNormalise(&faceNorm);
		Gods98::Maths_Vector3DNormalise(&toTarget);
		Gods98::Maths_Vector2DNormalise(&dirNorm);
		dirDot = (dirNorm.x * faceNorm.x) + (dirNorm.y * faceNorm.y);
		{
			// Stock reads both z terms from memory here: the dot product works on a whole copy of faceNorm.
			const Vector3F faceCopy = faceNorm;
			targetDot = Gods98::Maths_Vector3DDotProduct(&toTarget, &faceCopy);
		}

		if (!notFlags1_10000 || dirDot <= 0.7f || targetDot >= -0.7f) {
			if ((dirDot <= 0.0f && targetDot < 0.7f && std::fabs(targetDot) > 0.1f) ||
				LegoObject_Route_IsBlockedAhead(liveObj))
			{
				if (dirDot < -0.9f) {
					if (liveObj->type != LegoObject_Vehicle) {
						faceDir.x = liveObj->faceDirection.x = -liveObj->faceDirection.x;
						faceDir.y = liveObj->faceDirection.y = -liveObj->faceDirection.y;
					}
					if (liveObj->flags1 & LIVEOBJ1_CARRYING) LegoObject_SetActivity(liveObj, Activity_CarryTurnRight, false);
					else LegoObject_SetActivity(liveObj, Activity_TurnRight, false);
					if (liveObj->type != LegoObject_Vehicle) {
						liveObj->flags1 |= LIVEOBJ1_TURNRIGHT;
					}
				}
				else {
					Vector3F axis;
					Gods98::Maths_Vector3DCrossProduct(&axis, &toTarget, &liveObj->faceDirection);
					Gods98::Maths_Vector3DRotate(&liveObj->faceDirection, &liveObj->faceDirection, &axis, -1.5707964f);
					if (liveObj->type != LegoObject_Vehicle) {
						faceDir.x = liveObj->faceDirection.x;
						faceDir.y = liveObj->faceDirection.y;
					}
					if (axis.z > 0.0f) {
						if (liveObj->flags1 & LIVEOBJ1_CARRYING) LegoObject_SetActivity(liveObj, Activity_CarryTurnRight, true);
						else LegoObject_SetActivity(liveObj, Activity_TurnRight, true);
					}
					else {
						if (liveObj->flags1 & LIVEOBJ1_CARRYING) LegoObject_SetActivity(liveObj, Activity_CarryTurnLeft, true);
						else LegoObject_SetActivity(liveObj, Activity_TurnLeft, true);
					}
				}
				liveObj->flags1 |= LIVEOBJ1_TURNING;
				if (liveObj->type != LegoObject_Vehicle) {
					liveObj->flags1 &= ~LIVEOBJ1_MOVING;
					canContinue = false;
				}
			}
		}
		else {
			faceDir.x = -faceDir.x;
			faceDir.y = -faceDir.y;
			routeDir.x = -routeDir.x;
			liveObj->flags1 |= LIVEOBJ1_LIFTING;
			routeDir.y = -routeDir.y;
		}
	}

	curveLength = Gods98::Maths_Vector2DDistance(&objWorldPos, &routeWorldPos) * 0.2f;
	if (curveLength > 0.1f) {
		if (!_finite(faceDir.x)) {
			faceDir.x = 1.0f;
			faceDir.y = 0.0f;
		}
		BezierCurve_Vector2DChangeLength(&faceDir, curveLength);
		BezierCurve_Vector2DChangeLength(&routeDir, curveLength * 1.6f);
		BezierCurve_BuildPoints(&liveObj->routingCurve, &objWorldPos, &faceDir, &routeWorldPos, &routeDir, 50);
		LegoObject_Route_AvoidSolidAlongCurve(liveObj);
	}
	else {
		liveObj->routingCurve.points[0].x = objWorldPos.x;
		liveObj->routingCurve.points[0].y = objWorldPos.y;
		liveObj->routingCurve.count = 0;
	}
	liveObj->routeCurveTotalDist = BezierCurve_UpdateDistances(&liveObj->routingCurve);
	liveObj->flags3 &= ~LIVEOBJ3_UNUSED_800;
	liveObj->routeCurveCurrDist = liveObj->routeCurveInitialDist;
	liveObj->routeDir = routeDir;
	return canContinue;
}

VC5_SYMPAD_Y(47, 907766);

// <LegoRR.exe: address not established>
/// Start a mini-figure's on-the-spot turn toward a new direction: over 135 degrees
/// flips it round, over 45 degrees rotates a quarter turn, otherwise nothing.
// 80 more pad symbols (128 before the body with the 48 above the marker; 381 after it).
VC5_SYMPAD_Y(80, 907772);



VC5_SYMPAD_Y(5, 12917);
/// Maths_Vector3DDotProduct with folding identities that give stock's x87 order.
static __inline real32 LegoObject_FaceDotProduct(const Vector3F* a, const Vector3F* b)
{
	return ((a->x * b->x) * 1.0f) + ((a->y * 1.0f) * b->y) + ((a->z * 1.0f) * b->z);
}
void __cdecl LegoRR::LegoObject_FaceTowardsCamera(LegoObject* liveObj, const Point2F* newFaceDir)
{
	if (liveObj->type != LegoObject_MiniFigure)
		return;

	Vector3F* face = &liveObj->faceDirection;
	Vector3F target;
	target.x = newFaceDir->x;
	target.y = newFaceDir->y;
	*(uint32*)&target.z = 0;
	Gods98::Maths_Vector2DNormalize((Point2F*)&target);
	{
		const real32 fi = 1.0f / Gods98::Maths_Vector3DModulus(face);
		face->x = (real32)((*(volatile real32*)&face->x) * fi * 1.0);
		face->y = face->y * fi;
		face->z = face->z * fi;
	}
	const real32 angle = (real32)std::acos(LegoObject_FaceDotProduct(&liveObj->faceDirection, &target));
	LegoObject_Route_End(liveObj, false);

	Activity_Type activityType;
	if (angle > 2.3561945f) { // 3*pi/4
		liveObj->flags1 |= LIVEOBJ1_TURNRIGHT;
		liveObj->faceDirection.x = -liveObj->faceDirection.x;
		liveObj->faceDirection.y = -liveObj->faceDirection.y;
		activityType = Activity_TurnRight;
	}
	else if (angle > 0.78539819f) { // pi/4
		Vector3F* fd = &liveObj->faceDirection;
		Vector3F axis;
		// Rotate normalises axis in place; only its sign is used afterwards.
		Gods98::Maths_Vector3DRotate(fd, fd, Gods98::Maths_Vector3DCrossProduct(&axis, &target, fd), -1.5707964f);
		activityType = (axis.z < 0.0f) ? Activity_TurnLeft : Activity_TurnRight;
	}
	else {
		return;
	}

	if (liveObj->flags1 & LIVEOBJ1_CARRYING) {
		activityType = (activityType == Activity_TurnRight) ? Activity_CarryTurnRight : Activity_CarryTurnLeft;
	}
	liveObj->flags1 |= LIVEOBJ1_TURNING;
	LegoObject_SetActivity(liveObj, activityType, 0);
	LegoObject_UpdateActivityChange(liveObj);
}

// 371 pad symbols after the stock-form body: with the 133 before it and the body's 8 extra symbols the module's symbol counter advances
// by 512 here, which leaves every later function on its matching phase.
VC5_SYMPAD_Y(128, 907830); VC5_SYMPAD_Y(128, 957830); VC5_SYMPAD_Y(115, 1007830);



VC5_SYMPAD_Y(2, 13020); // symbol-counter phase for the stock-form Route_CurveSolid body
// <LegoRR.exe @004451e0>
/// Adjust route-curve points away from solid buildings and curve-aware collisions.

// Stock form: flags tested before the route action read, sint32 bx/by scalars (by takes the liveObj home),
// curvePoint normalised in place around blockPos, then scaled by BlockSize * 0.71f.
void __cdecl LegoRR::LegoObject_Route_AvoidSolidAlongCurve(LegoObject* liveObj)
{
	if ((StatsObject_GetStatsFlags1(liveObj) & STATS1_ROUTEAVOIDANCE) == STATS1_NONE)
		return;
	const RouteAction action = liveObj->routeBlocks[liveObj->routeBlocksCurrent].actionByte;
	if (action == ROUTE_ACTION_STORE || action == ROUTE_ACTION_GATHERROCK ||
		action == ROUTE_ACTION_REPAIRDRAIN || action == ROUTE_ACTION_UNK_5)
	{
		return;
	}

	LegoObject* collisionSource = liveObj;
	if ((StatsObject_GetStatsFlags1(liveObj) & STATS1_COLLRADIUS) != STATS1_NONE)
		LegoObject_RunThroughListsSkipUpgradeParts(
			LegoObject_Callback_PushCurveFromObject, &collisionSource);

	for (uint32 i = 0; i < liveObj->routingCurve.count; i++) {
		Point2F* curvePoint = &liveObj->routingCurve.points[i];
		sint32 bx, by;
		Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), curvePoint->x, curvePoint->y,
			&bx, &by);
		if (!Level_Block_IsSolidBuilding(static_cast<uint32>(bx),
			static_cast<uint32>(by), false))
		{
			continue;
		}

		Point2F blockWorldPos;
		Map3D_BlockToWorldPos(noinline(Lego_GetMap)(), static_cast<uint32>(bx),
			static_cast<uint32>(by), &blockWorldPos.x, &blockWorldPos.y);
		curvePoint->x = curvePoint->x - blockWorldPos.x;
		curvePoint->y = curvePoint->y - blockWorldPos.y;
		const real32 inv = 1.0f / Gods98::Maths_Vector2DModulus(curvePoint);
		curvePoint->x = curvePoint->x * inv;
		curvePoint->y = curvePoint->y * inv;
		const real32 scale = Map3D_BlockSize(noinline(Lego_GetMap)()) * 0.71f;
		curvePoint->x = curvePoint->x * scale + blockWorldPos.x;
		curvePoint->y = curvePoint->y * scale + blockWorldPos.y;
	}
}

// <LegoRR.exe @00445340>

bool32 __cdecl LegoRR::LegoObject_Callback_PushCurveFromObject(LegoObject* liveObj, void* pOtherObj)
{
	VC5_SYMPAD_Y(1, 13112); // symbol-counter parity for the dir/livePos add order (the pad after the body is one lower)
	// Stock form: route object re-read through pOtherObj, no count guard, Gods98 2D vector helpers, last point extrapolated.
	LegoObject** pRouteObj = static_cast<LegoObject**>(pOtherObj);
	if (liveObj != *pRouteObj && liveObj->carryingThisObject != *pRouteObj &&
		liveObj->interactObject != *pRouteObj && !(liveObj->flags3 & LIVEOBJ3_UNK_2000))
	{
		if (!(StatsObject_GetStatsFlags1(liveObj) & STATS1_CAUSESLIP)) {
			LegoObject* routeObj = *pRouteObj;
			const real32 routeRadius = StatsObject_GetCollRadius(routeObj);
			Point2F livePos;
			Point2F dir;
			LegoObject_GetPosition(liveObj, &livePos.x, &livePos.y);
			BezierCurve* curve = &routeObj->routingCurve;
			for (uint32 i = 1; i < curve->count - 1; i++) {
				if (Gods98::Maths_Vector2DDistance(&livePos, &curve->points[i]) < StatsObject_GetCollRadius(liveObj) + routeRadius) {
					Gods98::Maths_Vector2DSubtract(&dir, &curve->points[i], &livePos);
					if (0.0f != Gods98::Maths_Vector2DModulus(&dir)) {
						Gods98::Maths_Vector2DNormalise(&dir);
					}
					else {
						dir.x = Gods98::Maths_RandRange(0.0f, 1.0f);
						dir.y = Gods98::Maths_RandRange(0.0f, 1.0f);
						Gods98::Maths_Vector2DNormalise(&dir);
					}
					Gods98::Maths_Vector2DScale(&dir, &dir, StatsObject_GetCollRadius(liveObj) + routeRadius);
					Gods98::Maths_Vector2DAdd(&dir, &dir, &livePos);
					Gods98::Maths_Vector2DAdd(&dir, &dir, &curve->points[i + 1]);
					Gods98::Maths_Vector2DAdd(&dir, &dir, &curve->points[i - 1]);
					Gods98::Maths_Vector2DScale(&dir, &dir, 1.0f / 3.0f);
					curve->points[i] = dir;
				}
			}
			Point2F delta;
			Gods98::Maths_Vector2DSubtract(&delta, &curve->points[curve->count - 2], &curve->points[curve->count - 3]);
			Gods98::Maths_Vector2DAdd(&curve->points[curve->count - 1], &curve->points[curve->count - 2], &delta);
		}
	}
	return false;
}

VC5_SYMPAD_Y(9, 13213); // symbol-counter phase after this stock-form body (1 more inside it)

// <LegoRR.exe: address not established>
/// Check whether a unit's current block or the space directly ahead is blocked.

VC5_SYMPAD_Y(1, 13218);
bool32 __cdecl LegoRR::LegoObject_Route_IsBlockedAhead(LegoObject* liveObj)
{
	sint32 newBX, newBY;
	sint32 bx, by;
	Point2F dir;
	Point2F worldPos;

	LegoObject_GetBlockPos(liveObj, &bx, &by);
	if (!Level_Block_IsWall(static_cast<uint32>(bx), static_cast<uint32>(by))) {
		LegoObject_GetPosition(liveObj, &worldPos.x, &worldPos.y);
		Gods98::Maths_Vector3DMake2D(&dir, &liveObj->faceDirection);
		Gods98::Maths_Vector2DNormalize(&dir);
		Gods98::Maths_Vector2DScale(&dir, &dir, Map3D_BlockSize(noinline(Lego_GetMap)()) * (1.0f / 3.0f));
		Gods98::Maths_Vector2DAdd(&worldPos, &worldPos, &dir);
		Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), worldPos.x, worldPos.y, &newBX, &newBY);
		if (Level_Block_IsWall(static_cast<uint32>(newBX), static_cast<uint32>(newBY)) ||
			Level_Block_IsSolidBuilding(static_cast<uint32>(newBX), static_cast<uint32>(newBY), false))
		{
			return true;
		}
	}
	return false;
}

VC5_SYMPAD_Y(1, 13264); // restores the phase for LegoObject_Route_AimCarriedObjectAtTarget / LegoObject_Hit

// <LegoRR.exe @004456e0>

void __cdecl LegoRR::LegoObject_UpdateSlipAndScare(LegoObject* liveObj, real32 elapsed)
{
	if (liveObj->type == LegoObject_RockMonster) {
		LegoObject_RunThroughListsSkipUpgradeParts(LegoObject_Callback_SlipAndScare, liveObj);
	}

	if ((liveObj->type == LegoObject_Dynamite || liveObj->type == LegoObject_OohScary) &&
		(liveObj->flags3 & LIVEOBJ3_UNK_10000))
	{
		real32 animFrames = (real32)Gods98::Container_GetAnimationFrames(liveObj->other);
		if (Gods98::Container_GetAnimationTime(liveObj->other) > animFrames - (STANDARD_FRAMERATE * 3.0f)) {
			LegoObject_RunThroughListsSkipUpgradeParts(LegoObject_Callback_ScareTrainedMiniFiguresAwayFromTickingDynamite, liveObj);
		}
	}
}

// <LegoRR.exe @00445770>
bool32 __cdecl LegoRR::LegoObject_Callback_ScareTrainedMiniFiguresAwayFromTickingDynamite(LegoObject* liveObj, void* pOtherObj)
{
	// Dynamite or a Sonic Blaster object.
	LegoObject* explosiveObj = (LegoObject*)pOtherObj;

	/// FIXME: Add option for non-explosives expert units to understand the dangers of dynamite.
	///        Note that this also affects Sonic Blasters, so explosives experts shouldn't even apply for that(?)
	if (liveObj->type == LegoObject_MiniFigure && (liveObj->abilityFlags & ABILITY_FLAG_DYNAMITE)) {
		Point2F thisPos;
		Point2F otherPos;
		LegoObject_GetPosition(liveObj, &thisPos.x, &thisPos.y);
		LegoObject_GetPosition(explosiveObj, &otherPos.x, &otherPos.y);

		Point2F dir2D;
		Gods98::Maths_Vector2DSubtract(&dir2D, &thisPos, &otherPos);
		const real32 dist = Gods98::Maths_Vector2DModulus(&dir2D);
		if (dist < legoGlobs.DynamiteDamageRadius) {
			// Normalize dir2D.
			Gods98::Maths_Vector2DScale(&dir2D, &dir2D, (1.0f / dist));
			LegoObject_TryRunAway(liveObj, &dir2D);
			return false;
		}
	}
	return false;
}

// <LegoRR.exe @00445830>

bool32 __cdecl LegoRR::LegoObject_Callback_SlipAndScare(LegoObject* liveObj, void* pOtherObj)
{
	// Stock form: power-off wake test first, normalise only at the TryRunAway calls, the grab ray end point through a separate Point2F.
	LegoObject* monsterObj = (LegoObject*)pOtherObj;
	real32 alertRadius;
	Point2F newPos;
	LegoObject_Type objType;
	LegoObject_ID objID;
	Point2F dir2D;
	Point2F thisPos;
	Point2F otherPos;
	real32 dist;

	LegoObject_GetPosition(monsterObj, &otherPos.x, &otherPos.y);
	LegoObject_GetPosition(liveObj, &thisPos.x, &thisPos.y);

	Gods98::Maths_Vector2DSubtract(&dir2D, &thisPos, &otherPos);
	dist = Gods98::Maths_Vector2DModulus(&dir2D);
	alertRadius = StatsObject_GetAlertRadius(monsterObj);

	if (monsterObj->flags3 & LIVEOBJ3_POWEROFF) {
		if (liveObj->type == LegoObject_MiniFigure || liveObj->type == LegoObject_Vehicle) {
			if (dist < StatsObject_GetWakeRadius(monsterObj)) {
				LegoObject_RockMonster_DoWakeUp(monsterObj);
				return true;
			}
		}
	}
	else if (!(liveObj->flags2 & LIVEOBJ2_THROWN) && !(liveObj->flags2 & LIVEOBJ2_GETTINGUP) &&
		(!(legoGlobs.flags2 & GAME2_CALLTOARMS) || !(liveObj->flags4 & LIVEOBJ4_UNK_4)) &&
		liveObj->driveObject == nullptr)
	{
		if (liveObj->type == LegoObject_MiniFigure) {
			if (StatsObject_GetStatsFlags1(monsterObj) & STATS1_GRABMINIFIGURE) {
				Point2I blockPos;
				Vector3F dir;
				Gods98::Container* cont = LegoObject_GetActivityContainer(monsterObj);
				Gods98::Container_GetOrientation(cont, nullptr, &dir, nullptr);
				Point2F faceDir;
				Gods98::Maths_Vector3DMake2D(&faceDir, &dir);
				Gods98::Maths_Vector2DNormalize(&faceDir);
				Gods98::Maths_Vector2DScale(&faceDir, &faceDir, 15.0f);
				Gods98::Maths_Vector2DAdd(&newPos, &otherPos, &faceDir);
				Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), newPos.x, newPos.y, &blockPos.x, &blockPos.y);
				if (!Level_Block_IsWall((uint32)blockPos.x, (uint32)blockPos.y) &&
					!Level_Block_IsSolidBuilding((uint32)blockPos.x, (uint32)blockPos.y, true))
				{
					const real32 newDist = Gods98::Maths_Vector2DDistance(&thisPos, &newPos);
					if (newDist < StatsObject_GetCollRadius(liveObj)) {
						LegoObject_DoThrowLegoman(monsterObj, liveObj);
						return false;
					}
				}
			}

			if (StatsObject_GetStatsFlags1(monsterObj) & STATS1_CAUSESLIP) {
				const real32 otherCollRadius = StatsObject_GetCollRadius(monsterObj);
				if ((StatsObject_GetCollRadius(liveObj) + otherCollRadius) > dist) {
					LegoObject_DoSlip(liveObj);
					monsterObj->health = -1.0f;
					monsterObj->flags3 |= LIVEOBJ3_REMOVING;
				}
			}

			if ((StatsObject_GetStatsFlags1(monsterObj) & STATS1_CANSCARE) && 0.0f != alertRadius) {
				if (dist < (StatsObject_GetCollRadius(liveObj) + alertRadius)) {
					Gods98::Maths_Vector2DScale(&dir2D, &dir2D, 1.0f / dist);
					LegoObject_TryRunAway(liveObj, &dir2D);
				}
			}
		}

		if (liveObj->type == LegoObject_Vehicle || liveObj->type == LegoObject_MiniFigure) {
			if (!(liveObj->flags1 & LIVEOBJ1_GATHERINGROCK)) {
				if (StatsObject_GetPainThreshold(monsterObj) < monsterObj->health) {
					if (dist < StatsObject_GetStampRadius(monsterObj)) {
						LegoObject_TryStampAtCrystalCarrier(monsterObj, liveObj);
					}
				}
			}
		}

		if (liveObj->type == LegoObject_MiniFigure || liveObj->type == LegoObject_Vehicle) {
			if ((StatsObject_GetStatsFlags1(monsterObj) & STATS1_SCAREDBYPLAYER) &&
				!(monsterObj->flags1 & LIVEOBJ1_SCAREDBYPLAYER))
			{
				if (dist < (StatsObject_GetCollRadius(liveObj) + alertRadius)) {
					if (LegoObject_TryFindRandomRoute(monsterObj)) {
						monsterObj->flags1 |= LIVEOBJ1_SCAREDBYPLAYER;
					}
				}
			}
		}

		if (liveObj->type == LegoObject_MiniFigure) {
			if (StatsObject_GetStatsFlags1(monsterObj) & STATS1_FLOCKS) {
				Point2F flocksPos, diff;
				flocksPos.x = monsterObj->flocks->floatx_18;
				flocksPos.y = monsterObj->flocks->floaty_20;
				Gods98::Maths_Vector2DSubtract(&diff, &thisPos, &flocksPos);
				if (Gods98::Maths_Vector2DModulus(&diff) < (StatsObject_GetCollRadius(liveObj) + alertRadius)) {
					LegoObject_AddDamage2(liveObj, Weapon_GetDamageForObject(Weapon_GetWeaponIDByName("BatAttack"), liveObj), true, 1.0f);
					monsterObj->flags2 |= LIVEOBJ2_FLOCKS_BATATTACKING;
					if (!(monsterObj->flocks->flags & FLOCKS_FLAG_UNK_1)) {
						AITask_PushFollowObject_Group(&monsterObj, 1, liveObj);
						monsterObj->flocks->flags |= FLOCKS_FLAG_UNK_1;
					}
				}
			}
		}

		if (StatsObject_GetStatsFlags1(monsterObj) & STATS1_CANSCARESCORPION) {
			if (Lego_GetObjectByName("Scorpion", &objType, &objID, nullptr) &&
				objType == liveObj->type && objID == liveObj->id && 0.0f != alertRadius)
			{
				if (dist < (StatsObject_GetCollRadius(liveObj) + alertRadius)) {
					Gods98::Maths_Vector2DScale(&dir2D, &dir2D, 1.0f / dist);
					LegoObject_TryRunAway(liveObj, &dir2D);
				}
			}
		}
	}
	return false;
}

VC5_SYMPAD_Y(1, 13619); // symbol-counter phase after this stock-form body

// <LegoRR.exe @00445d70>
/// Run the bounding-box and radius collision callbacks enabled for this object.
LegoRR::LegoObject* __cdecl LegoRR::LegoObject_FindCollision(
	LegoObject* liveObj, const Point2F* point, real32 radius, bool32 skipStoreObjects)
{
	struct SearchCollisionData {
		LegoObject* target;
		const Point2F* point;
		real32 radius;
		LegoObject* result;
		bool32 skipStoreObjects;
	};
	static_assert(sizeof(SearchCollisionData) == 0x14);
	SearchCollisionData search = { liveObj, point, radius, nullptr, skipStoreObjects };

	if ((StatsObject_GetStatsFlags1(liveObj) & STATS1_COLLBOX) != STATS1_NONE)
		LegoObject_RunThroughListsSkipUpgradeParts(
			LegoObject_Callback_CollisionBox, &search);
	if ((StatsObject_GetStatsFlags1(liveObj) & STATS1_COLLRADIUS) != STATS1_NONE)
		LegoObject_RunThroughListsSkipUpgradeParts(
			LegoObject_Callback_CollisionRadius, &search);
	return search.result;
}

// <LegoRR.exe @00445df0>
/// Find objects intersecting a point using their collision radius or transformed box.

bool32 __cdecl LegoRR::LegoObject_Callback_CollisionRadius(LegoObject* liveObj, void* searchData)
{
	struct SearchCollisionData {
		LegoObject* targetObj;
		const Point2F* point;
		real32 radius;
		LegoObject* result;
		bool32 bool_10;
	};
	SearchCollisionData* search = (SearchCollisionData*)searchData;
	real32 targetRadius;
	Gods98::Container* cont;
	LegoObject* targetObj = search->targetObj;
	Point2F objectPos;
	Point2F pointList[5];
	Vector3F vectorList[4];
	uint32 i;

	if (search->bool_10 && (StatsObject_GetStatsFlags1(targetObj) & STATS1_STOREOBJECTS)) return false;
	if (liveObj != targetObj && liveObj->carryingThisObject != targetObj &&
		targetObj->carryingThisObject != liveObj && liveObj != targetObj->driveObject &&
		!(targetObj->flags1 & LIVEOBJ1_TELEPORTINGDOWN) && !(targetObj->flags1 & LIVEOBJ1_TELEPORTINGUP) &&
		!(liveObj->flags1 & (LIVEOBJ1_TELEPORTINGUP | LIVEOBJ1_TELEPORTINGDOWN)))
	{
		if (search->radius < StatsObject_GetCollHeight(liveObj)) {
			LegoObject_GetPosition(liveObj, &objectPos.x, &objectPos.y);
			cont = LegoObject_GetActivityContainer(liveObj);
			Point2F diffv; // stock: named difference vector, length via Maths_Vector2DModulus
			diffv.x = objectPos.x - search->point->x;
			diffv.y = objectPos.y - search->point->y;
			real32 dist = Gods98::Maths_Vector2DModulus(&diffv);
			if (StatsObject_GetStatsFlags1(liveObj) & STATS1_COLLRADIUS) {
				real32 r = StatsObject_GetCollRadius(targetObj);
				if (dist < r + StatsObject_GetCollRadius(liveObj)) {
					search->result = liveObj;
				}
			}
			else if (StatsObject_GetStatsFlags1(liveObj) & STATS1_COLLBOX) {
				real32 r = StatsObject_GetCollRadius(targetObj);
				if (dist < r + StatsObject_GetCollRadius(liveObj)) {
					vectorList[0].x = StatsObject_GetCollBox(liveObj)->width * -0.5f;
					vectorList[0].z = StatsObject_GetCollBox(liveObj)->height * 0.5f;
					vectorList[1].x = StatsObject_GetCollBox(liveObj)->width * 0.5f;
					vectorList[1].z = StatsObject_GetCollBox(liveObj)->height * 0.5f;
					vectorList[2].x = StatsObject_GetCollBox(liveObj)->width * 0.5f;
					vectorList[2].z = StatsObject_GetCollBox(liveObj)->height * -0.5f;
					vectorList[3].x = StatsObject_GetCollBox(liveObj)->width * -0.5f;
					vectorList[3].z = StatsObject_GetCollBox(liveObj)->height * -0.5f;
					vectorList[0].y = vectorList[1].y = vectorList[2].y = vectorList[3].y = 0.0f;

					for (i = 0; i < 4; i++) {
						Gods98::Container_Transform(cont, &vectorList[i], &vectorList[i]);
						pointList[i] = *(Point2F*)&vectorList[i];
					}
					pointList[4] = pointList[0];

					if (Gods98::Maths_PointInsidePoly(search->point, pointList, pointList + 1, 4)) {
						search->result = liveObj;
					}
					else if (Collision_DistanceToPolyOutline(search->point, pointList, pointList + 1, 4) < StatsObject_GetCollRadius(targetObj)) {
						search->result = liveObj;
					}
				}
			}
		}
		if (search->result != nullptr) return true;
	}
	return false;
}

// <LegoRR.exe @004460f0>
/// Find objects intersecting an oriented collision box.

bool32 __cdecl LegoRR::LegoObject_Callback_CollisionBox(LegoObject* liveObj, void* searchData)
{
	struct SearchCollisionData {
		LegoObject* targetObj;
		const Point2F* point;
		real32 radius;
		LegoObject* result;
		bool32 bool_10;
	};
	SearchCollisionData* search = (SearchCollisionData*)searchData;
	LegoObject* targetObj = search->targetObj;
	real32 dist; // named, so the distance keeps its own stack slot as in stock
	// Grouped as arrays (pos[0] target, pos[1] object; conts likewise) and the radius spills kept in objs'
	// memory: this ranks the frame slots as stock does (dist, positions, objs + radius, containers).
	Point2F pos[2];
	LegoObject* objs[2];
	Gods98::Container* conts[2];
	uint32 i, k;

	if ((!search->bool_10 || !(StatsObject_GetStatsFlags1(targetObj) & STATS1_STOREOBJECTS)) &&
		liveObj != targetObj && liveObj->carryingThisObject != targetObj &&
		targetObj->carryingThisObject != liveObj &&
		!(targetObj->flags1 & LIVEOBJ1_TELEPORTINGDOWN) && !(targetObj->flags1 & LIVEOBJ1_TELEPORTINGUP) &&
		!(liveObj->flags1 & (LIVEOBJ1_TELEPORTINGUP | LIVEOBJ1_TELEPORTINGDOWN)) &&
		search->radius < StatsObject_GetCollHeight(liveObj))
	{
		LegoObject_GetPosition(liveObj, &pos[1].x, &pos[1].y);
		LegoObject_GetPosition(targetObj, &pos[0].x, &pos[0].y);
		pos[0].x -= search->point->x;
		pos[0].y -= search->point->y;
		conts[1] = LegoObject_GetActivityContainer(liveObj);
		conts[0] = LegoObject_GetActivityContainer(targetObj);

		if (StatsObject_GetStatsFlags1(liveObj) & STATS1_COLLRADIUS) {
			dist = Gods98::Maths_Vector2DDistance(&pos[1], search->point);
			*(real32*)objs = StatsObject_GetCollRadius(liveObj); // liveObj radius first, as stock calls them
			if (dist < *(real32*)objs + StatsObject_GetCollRadius(targetObj)) {
				Vector3F corners[4];
				Point2F polygon[5];

				corners[0].x = StatsObject_GetCollBox(targetObj)->width * -0.5f;
				corners[0].z = StatsObject_GetCollBox(targetObj)->height * 0.5f;
				corners[1].x = StatsObject_GetCollBox(targetObj)->width * 0.5f;
				corners[1].z = StatsObject_GetCollBox(targetObj)->height * 0.5f;
				corners[2].x = StatsObject_GetCollBox(targetObj)->width * 0.5f;
				corners[2].z = StatsObject_GetCollBox(targetObj)->height * -0.5f;
				corners[3].x = StatsObject_GetCollBox(targetObj)->width * -0.5f;
				corners[3].z = StatsObject_GetCollBox(targetObj)->height * -0.5f;
				corners[0].y = corners[1].y = corners[2].y = corners[3].y = 0.0f;

				for (i = 0; i < 4; i++) {
					Gods98::Container_Transform(conts[0], &corners[i], &corners[i]);
					// One 8-byte copy of the transformed corner's x,y (stock keeps the polygon pointer on .x).
					polygon[i] = *(Point2F*)&corners[i];
					polygon[i].x = pos[0].x + polygon[i].x;
					polygon[i].y = pos[0].y + polygon[i].y;
				}
				polygon[4] = polygon[0];

				if (Gods98::Maths_PointInsidePoly(&pos[1], polygon, polygon + 1, 4)) {
					search->result = liveObj;
				}
				else if (Collision_DistanceToPolyOutline(&pos[1], polygon, polygon + 1, 4) < StatsObject_GetCollRadius(liveObj)) {
					search->result = liveObj;
				}
			}
		}
		else if (StatsObject_GetStatsFlags1(liveObj) & STATS1_COLLBOX) {
			dist = Gods98::Maths_Vector2DDistance(&pos[1], search->point);
			*(real32*)objs = StatsObject_GetCollRadius(liveObj); // liveObj radius first, as stock calls them
			if (dist < *(real32*)objs + StatsObject_GetCollRadius(targetObj)) {
				Vector3F corners[2][4];
				Point2F polygons[2][5];

				objs[0] = liveObj;
				objs[1] = targetObj;
				for (k = 0; k < 2; k++) {
					corners[k][0].x = StatsObject_GetCollBox(objs[k])->width * -0.5f;
					corners[k][0].z = StatsObject_GetCollBox(objs[k])->height * 0.5f;
					corners[k][1].x = StatsObject_GetCollBox(objs[k])->width * 0.5f;
					corners[k][1].z = StatsObject_GetCollBox(objs[k])->height * 0.5f;
					corners[k][2].x = StatsObject_GetCollBox(objs[k])->width * 0.5f;
					corners[k][2].z = StatsObject_GetCollBox(objs[k])->height * -0.5f;
					corners[k][3].x = StatsObject_GetCollBox(objs[k])->width * -0.5f;
					corners[k][3].z = StatsObject_GetCollBox(objs[k])->height * -0.5f;
					corners[k][0].y = corners[k][1].y = corners[k][2].y = corners[k][3].y = 0.0f;
				}

				for (i = 0; i < 4; i++) {
					Gods98::Container_Transform(conts[0], &corners[1][i], &corners[1][i]);
					polygons[1][i] = *(Point2F*)&corners[1][i];
				}
				for (i = 0; i < 4; i++) {
					Gods98::Container_Transform(conts[1], &corners[0][i], &corners[0][i]);
					polygons[0][i] = *(Point2F*)&corners[0][i];
				}
				for (k = 0; k < 2; k++) {
					polygons[k][4] = polygons[k][0];
				}

				for (i = 0; i < 4; i++) {
					if (Gods98::Maths_PointInsidePoly(&polygons[0][i], polygons[1], polygons[1] + 1, 4)) {
						search->result = liveObj;
					}
				}
			}
		}
		if (search->result != nullptr) return true;
	}
	return false;
}

// <LegoRR.exe @00446610>
/// This frame's route (movement) speed and animation translation speed. Route
/// speed comes from stats, slowed while drilling, carrying, lifting or webbed,
/// then by rubble, path and (for mini-figures) lake terrain on ground blocks.
/// Translation speed is route speed over the model's TransCoef.

void __cdecl LegoRR::LegoObject_CalculateSpeeds(LegoObject* liveObj, real32 elapsed, OUT real32* routeSpeed, OUT real32* transSpeed)
{
	real32 transCoef;
	{
	uint32 drilling = liveObj->flags1 & LIVEOBJ1_DRILLING;
	uint32 lifting = liveObj->flags1 & LIVEOBJ1_LIFTING;
	uint32 carrying = liveObj->flags1 & LIVEOBJ1_CARRYING;
	uint32 caughtInWeb = liveObj->flags1 & LIVEOBJ1_CAUGHTINWEB;

	if (liveObj->type == LegoObject_Vehicle) transCoef = Vehicle_GetTransCoef(liveObj->vehicle);
	else if (liveObj->type == LegoObject_MiniFigure) transCoef = Creature_GetTransCoef(liveObj->miniFigure);
	else if (liveObj->type == LegoObject_RockMonster) transCoef = Creature_GetTransCoef(liveObj->rockMonster);
	else if (liveObj->type == LegoObject_Building) transCoef = Building_GetTransCoef(liveObj->building);
	else if ((liveObj->flags3 & LIVEOBJ3_SIMPLEOBJECT) || liveObj->type == LegoObject_UpgradePart) {
		*transSpeed = elapsed;
		return;
	}

	if (drilling) {
		*routeSpeed = StatsObject_GetRouteSpeed(liveObj) * 0.05f;
	}
	else if (carrying && liveObj->type != LegoObject_Vehicle) {
		*routeSpeed = StatsObject_GetRouteSpeed(liveObj) * 0.5f;
	}
	else {
		real32 speed = StatsObject_GetRouteSpeed(liveObj);
		*routeSpeed = speed;
		if (lifting) *routeSpeed = speed * 0.5f;
	}
	if (caughtInWeb) *routeSpeed = *routeSpeed * 0.05f;
	}

	{
	real32 unkZ = 1.0f;
	Point2F wPos;
	Point2I blockPos;
	real32 rubbleFrac, terrainCoef;
	LegoObject_GetPosition(liveObj, &wPos.x, &wPos.y);
	if (Map3D_WorldToBlockPos(noinline(Lego_GetMap)(), wPos.x, wPos.y, &blockPos.x, &blockPos.y, &unkZ)) {
		rubbleFrac = (real32)Level_Block_GetRubbleLayers(&blockPos) * 0.25f;
		terrainCoef = 1.0f - (1.0f - StatsObject_GetRubbleCoef(liveObj)) * rubbleFrac;
		if (Level_Block_IsPath(&blockPos)) terrainCoef = StatsObject_GetPathCoef(liveObj) * terrainCoef;
		if (liveObj->type == LegoObject_MiniFigure &&
			blockValue(legoGlobs.currLevel, blockPos.x, blockPos.y).terrain == Lego_SurfaceType_Lake)
		{
			terrainCoef = (1.0f - unkZ * 0.8f) * terrainCoef;
		}
		if (Level_Block_IsGround(blockPos.x, blockPos.y)) *routeSpeed = *routeSpeed * terrainCoef;
	}
	}

	if (0.0f != transCoef) *transSpeed = *routeSpeed / transCoef;
	else *transSpeed = 1.0f;
	if (liveObj->type == LegoObject_Building && (StatsObject_GetStatsFlags2(liveObj) & STATS2_UPGRADEBUILDING) &&
		(liveObj->flags2 & LIVEOBJ2_UPGRADING))
	{
		*transSpeed = StatsObject_GetFunctionCoef(liveObj) * *transSpeed;
	}
	*transSpeed = *transSpeed * elapsed;
	*routeSpeed = *routeSpeed * elapsed;
}

// <LegoRR.exe @004468c0>
/// Append one adjacent route block while the object is moving.
bool32 __cdecl LegoRR::LegoObject_Route_AppendAdjacentBlock(
	LegoObject* liveObj, uint32 bx, uint32 by)
{
	RoutingBlock* routeBlocks;
	uint32 lastBX, lastBY;
	uint32 oldCount;

	if (liveObj->flags1 & LIVEOBJ1_MOVING) {
		oldCount = liveObj->routeBlocksTotal;
		routeBlocks = liveObj->routeBlocks;
		lastBX = routeBlocks[oldCount - 1].blockPos.x;
		lastBY = routeBlocks[oldCount - 1].blockPos.y;
		if (((bx == lastBX) && (by == lastBY - 1 || by == lastBY + 1)) ||
			((by == lastBY) && (bx == lastBX - 1 || bx == lastBX + 1)))
		{
			routeBlocks = static_cast<RoutingBlock*>(Gods98::Mem_ReAlloc(routeBlocks,
				(oldCount + 1) * sizeof(RoutingBlock)));
			if (routeBlocks != nullptr) {
				liveObj->routeBlocks = routeBlocks;
				liveObj->routeBlocks[liveObj->routeBlocksTotal].blockPos.x = bx;
				liveObj->routeBlocks[liveObj->routeBlocksTotal].blockPos.y = by;
				liveObj->routeBlocks[liveObj->routeBlocksTotal].blockOffset.x = 0.5f;
				liveObj->routeBlocks[liveObj->routeBlocksTotal].blockOffset.y = 0.5f;
				liveObj->routeBlocks[liveObj->routeBlocksTotal].flagsByte = ROUTE_FLAG_NONE;
				liveObj->routeBlocks[liveObj->routeBlocksTotal].actionByte = ROUTE_ACTION_UNK_1;
				liveObj->routeBlocksTotal++;
				liveObj->flags3 &= ~LIVEOBJ3_UNK_400;
				return true;
			}
		}
	}
	return false;
}

// <LegoRR.exe @004469c0>
/// Select a nearby route into the object's current block, optionally scanning wide offsets.

bool32 __cdecl LegoRR::LegoObject_Route_SelectEntryIntoBlock(
	LegoObject* liveObj, uint32 bx, uint32 by, bool32 useWideRange,
	OPTIONAL OUT Direction* direction, bool32 countIs8)
{
	Point2F* directions;
	// Scalars (not Point2I) and a shared exit: see the notes at the bottom of the function.
	sint32 objBx, objBy;
	uint32 bestDir = (uint32)-1;
	uint32 bestCount = (uint32)-1;
	uint32 directDir = (uint32)-1;
	bool32 result = false;
	Point2F blockWorldPos, objWorldPos;
	bool32 routeFound[8] = { 0 };
	Point2F DIRECTIONS_WIDE[8] = {
		{ -1.0f, -2.0f }, {  0.0f, -2.0f }, {  1.0f, -1.0f }, {  1.0f,  0.0f },
		{  0.0f,  1.0f }, { -1.0f,  1.0f }, { -2.0f,  0.0f }, { -2.0f, -1.0f },
	};
	Point2F DIRECTIONS_THIN[4] = {
		{  0.0f, -1.0f }, {  1.0f,  0.0f }, {  0.0f,  1.0f }, { -1.0f,  0.0f },
	};
	sint32* byLists[8];
	sint32* bxLists[8];
	uint32 routeCounts[8];
	uint32 count, i;
	bool32 allowDirect = true;

	if (useWideRange) {
		directions = DIRECTIONS_WIDE;
		count = 8;
	}
	else {
		directions = DIRECTIONS_THIN;
		count = 4;
	}

	LegoObject_GetBlockPos(liveObj, &objBx, &objBy);

	if (!countIs8) {
		Map3D_BlockToWorldPos(noinline(Lego_GetMap)(), bx, by, &blockWorldPos.x, &blockWorldPos.y);
		LegoObject_GetPosition(liveObj, &objWorldPos.x, &objWorldPos.y);
		if (Gods98::Maths_Vector2DDistance(&blockWorldPos, &objWorldPos) < noinline(Lego_GetMap)()->BlockSize) {
			allowDirect = false;
		}
	}

	for (i = 0; i < count; i++) {
		directions[i].x += (real32)bx;
		directions[i].y += (real32)by;
		if (directions[i].x == (real32)objBx && directions[i].y == (real32)objBy && allowDirect &&
			(useWideRange || !Level_Block_IsWall(objBx, objBy)))
		{
			directDir = i;
			break;
		}
	}

	if (directDir != (uint32)-1) {
		if (LegoObject_Route_Begin(liveObj, 1, &objBx, &objBy, nullptr)) {
			if (direction != nullptr) *direction = (Direction)directDir;
			result = true;
		}
		else result = false;
		goto done;
	}

	for (i = 0; i < count; i++) {
		if ((real32)objBx != directions[i].x || (real32)objBy != directions[i].y) {
			uint32 dy = (uint32)directions[i].y;
			uint32 dx = (uint32)directions[i].x;
			if (LegoObject_Route_BuildList(liveObj, objBx, objBy, dx, dy,
										   &bxLists[i], &byLists[i], &routeCounts[i], nullptr, nullptr))
			{
				routeFound[i] = true;
			}
		}
	}

	for (i = 0; i < count * 2; i++) {
		if (bestDir != (uint32)-1 && i == count) break;
		uint32 dir = i % count;
		if (routeFound[dir]) {
			if (i < count) {
				if (Level_Block_IsWall((uint32)directions[dir].x, (uint32)directions[dir].y)) continue;
			}
			if (routeCounts[dir] < bestCount) {
				bestDir = dir;
				bestCount = routeCounts[dir];
			}
		}
	}

	if (bestDir != (uint32)-1) {
		if (LegoObject_Route_Begin(liveObj, routeCounts[bestDir], bxLists[bestDir], byLists[bestDir], nullptr)) {
			if (direction != nullptr) *direction = (Direction)bestDir;
			result = true;
		}
		else result = false;
	}

	for (i = 0; i < count; i++) {
		if (routeFound[i]) {
			Gods98::Mem_Free(bxLists[i]);
			Gods98::Mem_Free(byLists[i]);
		}
	}
	// The direct path jumps here instead of returning: VC5 copies this return into that path and keeps
	// the store and reload of result, as stock does. The route call takes the converted direction
	// through locals so the y conversion happens before the other arguments are pushed.
done:
	return result;
}
// The extra locals above move VC5's symbol counter; one pad symbol keeps the later matches in this
// file (1, 3, 5 and 7 work; 0, 2 and 4 lose Route_AimCarriedObjectAtTarget and LegoObject_Hit).
// (VC5_SYMPAD(1) removed with the CallbackCollisionBox rad local: the combined Object.cpp batch keeps every later row.)

// <LegoRR.exe @00446e40>
/// Extend a route to a dig target and set its dig-specific block offset.

bool32 __cdecl LegoRR::LegoObject_RouteToDig(LegoObject* liveObj, uint32 bx, uint32 by, bool32 tunnelDig)
{
	// Stock form: the three tables are initialised local arrays (built on the stack each call).
	bool32 result = false;
	Direction direction;
	if (LiveObject_CanDrillBlock(liveObj, bx, by, tunnelDig, true) &&
		LegoObject_Route_SelectEntryIntoBlock(liveObj, bx, by, tunnelDig, &direction, true))
	{
		if (tunnelDig) {
			uint32 directionIndexes[8] = { 0, 1, 1, 2, 2, 3, 3, 0 };
			Point2I routeBlockDirections[4] = {
				{-1, -1}, {0, -1}, {0, 0}, {-1, 0},
			};
			Point2F blockOffsets[8] = {
				{ 0.9f, 0.5f }, { 0.1f, 0.5f }, { 0.5f, 0.1f }, { 0.5f, 0.9f },
				{ 0.1f, 0.5f }, { 0.9f, 0.5f }, { 0.5f, 0.9f }, { 0.5f, 0.1f },
			};
			LegoObject_Route_AppendAdjacentBlock(liveObj, bx + routeBlockDirections[directionIndexes[direction]].x,
													   by + routeBlockDirections[directionIndexes[direction]].y);
			liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].blockOffset = blockOffsets[direction];
			liveObj->targetBlockPos.x = (real32)bx;
			liveObj->targetBlockPos.y = (real32)by;
			liveObj->flags3 |= LIVEOBJ3_UNK_2000000;
		}
		else {
			LegoObject_Route_AppendAdjacentBlock(liveObj, bx, by);
			liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].blockOffset.x = Gods98::Maths_RandRange(0.3f, 0.7f);
			liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].blockOffset.y = Gods98::Maths_RandRange(0.3f, 0.7f);
			liveObj->targetBlockPos.x = (real32)bx;
			liveObj->targetBlockPos.y = (real32)by;
			liveObj->flags3 &= ~LIVEOBJ3_UNK_2000000;
		}
		result = true;
	}
	return result;
}

// <LegoRR.exe @004470d0>
/// Rock-monster "gather rock" order: pull a boulder from the nearest wall and route
/// to it without carrying. The boulder is created off-map and hidden until picked up.
bool32 __cdecl LegoRR::LegoObject_PTL_GatherRock(LegoObject* liveObj)
{
	if (!(liveObj->flags3 & LIVEOBJ3_CANGATHER))
		return false;
	if (!(StatsObject_GetCarryMinHealth(liveObj) < liveObj->health))
		return false;

	Point2I wallPos;
	if (!LegoObject_FindNearestWall(liveObj, &wallPos.x, &wallPos.y, true, false, false))
		return false;

	LegoObject* boulderObj = LegoObject_Create(legoGlobs.contBoulder, LegoObject_Boulder, (LegoObject_ID)0);
	LegoObject_SetPositionAndHeading(boulderObj, 10000.0f, 10000.0f, 0.0f, true);
	LegoObject_Hide(boulderObj, true);
	if (LegoObject_RouteToBoulder(liveObj, wallPos.x, wallPos.y, boulderObj)) {
		LegoObject_SetBoulderTexture(boulderObj, Lego_GetBlockDetail_ContainerTexture(&wallPos));
		liveObj->carryRestTimer_33c = 0.0f;
		return true;
	}
	LegoObject_DestroyBoulder_AndCreateExplode(boulderObj);
	return false;
}

// <LegoRR.exe @004471b0>
/// Route a unit to a boulder without carrying anything, then link the interaction.
bool32 __cdecl LegoRR::LegoObject_RouteToBoulder(
	LegoObject* liveObj, uint32 bx, uint32 by, LegoObject* boulderObj)
{
	if ((liveObj->flags1 & LIVEOBJ1_CARRYING) != LIVEOBJ1_NONE ||
		!LegoObject_RouteToFaceBlock(liveObj, bx, by, 4.0f))
	{
		return false;
	}

	liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].actionByte = ROUTE_ACTION_GATHERROCK;
	liveObj->routeToObject = boulderObj;
	boulderObj->interactObject = liveObj;
	return true;
}

// <LegoRR.exe @00447210>
/// Rock-monster "attack building" order: carry the held boulder to one of the 12
/// blocks two steps from the target (random start and direction). The first pass
/// skips foundation/busy blocks; the second pass accepts any block.
bool32 __cdecl LegoRR::LegoObject_PTL_AttackBuilding(LegoObject* liveObj, LegoObject* targetObj)
{
	if (liveObj->type == LegoObject_RockMonster) {
		if (targetObj != nullptr) {
			Point2I OFFSETS[12] = {
				{  2,  0 }, {  0,  2 }, { -2,  0 }, {  0, -2 },
				{  2, -1 }, {  2,  1 }, {  1,  2 }, { -1,  2 },
				{ -2,  1 }, { -2, -1 }, { -1, -2 }, {  1, -2 },
			};
			const sint32 rngStart = (sint32)Gods98::Maths_Rand() % 12;
			const sint32 rngDir = (sint32)Gods98::Maths_Rand() % 2;
			Point2I targetBlock;
			LegoObject_GetBlockPos(targetObj, &targetBlock.x, &targetBlock.y);

			for (uint32 pass = 0; pass < 2; pass++) {
				uint32 index = (uint32)rngStart;
				for (uint32 j = 0; j < 12; j++, index++) {
					uint32 slot = index;
					if (rngDir == 1)
						slot = 24 - index;
					slot %= 12;
					Point2I blockPos;
					blockPos.x = OFFSETS[slot].x + targetBlock.x;
					blockPos.y = OFFSETS[slot].y + targetBlock.y;
					if ((pass == 1 || !Level_Block_IsFoundationOrBusyFloor(&blockPos)) &&
						LegoObject_TryRouteCarryingToObject(liveObj, blockPos.x, blockPos.y, targetObj))
					{
						return true;
					}
				}
			}
			return false;
		}
		LegoObject_DropCarriedObject(liveObj, false);
	}
	return false;
}

// <LegoRR.exe @004473b0>
/// Start a carrier route to a candidate block beside an object, and retain that object as the carried object's target.
bool32 __cdecl LegoRR::LegoObject_TryRouteCarryingToObject(LegoObject* liveObj, sint32 bx, sint32 by, LegoObject* targetObj)
{

	sint32 tx, ty; // stock: two scalars (a Point2I takes another stack slot)
	bool32 result = false;

	if ((liveObj->flags1 & LIVEOBJ1_CARRYING) && !LegoObject_IsBusy(liveObj)) {
		LegoObject_GetBlockPos(targetObj, &tx, &ty);
		if (tx != bx || ty != by) {
			sint32 cx, cy;
			LegoObject_GetBlockPos(liveObj, &cx, &cy);
			if (cx == bx && cy == by) {
				result = LegoObject_Route_Begin(liveObj, 1, &cx, &cy, nullptr);
			}
			else {
				sint32* routeX;
				sint32* routeY;
				uint32 routeCount;
				if (LegoObject_Route_BuildList(liveObj, cx, cy, bx, by, &routeX, &routeY, &routeCount, 0, nullptr)) {
					result = LegoObject_Route_Begin(liveObj, routeCount, routeX, routeY, nullptr);
					Gods98::Mem_Free(routeX);
					Gods98::Mem_Free(routeY);
				}
				else {
					return false;
				}
			}
			if (result) {
				liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].actionByte = ROUTE_ACTION_UNK_5;
				liveObj->carriedObjects[0]->routeToObject = targetObj;
			}
		}
	}
	return result;

}
VC5_SYMPAD_Y(1, 14620); // keeps LegoObject_Route_AimCarriedObjectAtTarget / LegoObject_Hit matching after the extra local above

// <LegoRR.exe @004474f0>

void __cdecl LegoRR::LegoObject_BumpDamageRouteObject(LegoObject* liveObj)
{
	Point2F bumpDir;
	Point2F targetPos;
	float dy2;
	Point2F objectPos;
	float dx2;
	
	LegoObject* routeToObj = liveObj->routeToObject;
	liveObj->routeToObject = nullptr;
	
	if (routeToObj != nullptr) {
		LegoObject_GetPosition(routeToObj, &targetPos.x, &targetPos.y);
		LegoObject_GetPosition(liveObj, &objectPos.x, &objectPos.y);
		
		bumpDir.x = targetPos.x - objectPos.x;
		bumpDir.y = targetPos.y - objectPos.y;
		
		dx2 = bumpDir.x * bumpDir.x;
		dy2 = bumpDir.y * bumpDir.y;
		
		float dist = (float)sqrt(dy2 + dx2);
		float r1 = StatsObject_GetCollRadius(routeToObj);
		float r2 = StatsObject_GetCollRadius(liveObj);
		if (dist < r1 + (r2 + r2)) {
			LegoObject_Hit(routeToObj, &bumpDir, TRUE);
			LegoObject_AddDamage2(routeToObj, 10.0f, TRUE, 1.0f);
		}
	}
}

// <LegoRR.exe @004475c0>
/// Advance repair, power drain, or the final building-upgrade step for the current route target.
bool32 __cdecl LegoRR::LegoObject_UpdateRepairDrain(LegoObject* liveObj)
{
	bool32 complete = false;
	LegoObject* targetObj = liveObj->routeToObject;
	if (targetObj != nullptr && !(targetObj->flags2 & LIVEOBJ2_GETTINGSERVICED)) {
		if (StatsObject_GetStatsFlags2(liveObj) & STATS2_DRAINPOWER) {
			if (!(!LegoObject_IsActive (targetObj, false))) {
    if (!(liveObj->elapsedTime2 < legoGlobs.DrainTime)) {
				LegoObject_AddCrystalDischarge(liveObj, -1, 1.0f);
				liveObj->elapsedTime2 = 0.0f;
			}
  }
  else {
    return true;
  }
		}
		else if (liveObj->flags4 & LIVEOBJ4_UNK_400000) {
			LegoObject_UpgradeBuilding(targetObj);
			liveObj->flags4 &= ~LIVEOBJ4_UNK_400000;
		}
		else {
			if (liveObj->type == LegoObject_RockMonster)
				Info_Send(Info_UnderAttack, nullptr, targetObj, nullptr);

			real32 repairValue = StatsObject_GetRepairValue(liveObj);
			if (repairValue < 0.0f) {
				LegoObject_AddDamage2(targetObj, -repairValue, true, 1.0f);
				targetObj->flags2 |= LIVEOBJ2_DAMAGESHAKING;
			} else {
				targetObj->health = repairValue + targetObj->health;
			}

			if (!(targetObj->health < 100.0f)) {
				targetObj->health = 100.0f;
				complete = true;
			} else {
				AITask_DoRepair_Target(targetObj, false);
			}
		}

		if (targetObj->health > 0.0f)
			goto done;
	}
	complete = true;
done:
	if (complete)
		liveObj->routeToObject = nullptr;
	return complete;
}

// <LegoRR.exe @00447730>
/// Add 25 energy, capped at health, and clear the current route target.
bool32 __cdecl LegoRR::LegoObject_Add25EnergyAndSetHealth(LegoObject* liveObj)
{
	real32 energy = liveObj->energy + 25.0f; // FLOAT_0049f484 is -25.0f.
	liveObj->routeToObject = nullptr;
	liveObj->energy = energy;
	if (energy > liveObj->health) {
		liveObj->energy = liveObj->health;
		return true;
	}
	return false;
}

// <LegoRR.exe @00447780>
/// Release a carried object and resume its gather task when a Rock Monster cannot throw it.
void __cdecl LegoRR::LegoObject_RockMonster_ResumeGatherAfterThrowFailure(LegoObject* liveObj)
{
	if (liveObj->flags1 & LIVEOBJ1_CARRYING) {
		LegoObject* carriedObj = liveObj->carriedObjects[0];
		liveObj->flags1 &= ~LIVEOBJ1_CARRYING;
		liveObj->numCarriedObjects = 0;
		liveObj->carriedObjects[0] = nullptr;
		carriedObj->flags3 |= LIVEOBJ3_UNK_2000;
		AITask_LiveObject_CompleteTask(liveObj, AITask_Type_Gather, carriedObj, true);
	}
}

VC5_SYMPAD_Y(1, 14760);
// <LegoRR.exe @004477d0>
/// Reached the ROUTE_ACTION_UNK_5 block of a LegoObject_TryRouteCarryingToObject route:
/// pull the final block offset 0.1 units toward the carried object's target, then hand
/// the target's world position to the carried object and clear its target reference.

void __cdecl LegoRR::LegoObject_Route_AimCarriedObjectAtTarget(LegoObject* liveObj)
{
	Point2F endPos;
	Point2F dir;
	Point2F targetPos;
	Point2F blockOffset;
	LegoObject* targetObj = liveObj->carriedObjects[0]->routeToObject;

	Map3D_BlockToWorldPos(noinline(Lego_GetMap)(), liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].blockPos.x,
		liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].blockPos.y, &endPos.x, &endPos.y);
	LegoObject_GetPosition(targetObj, &targetPos.x, &targetPos.y);

	Gods98::Maths_Vector2DSubtract(&dir, &targetPos, &endPos);
	Gods98::Maths_Vector2DNormalize(&dir);
	Gods98::Maths_Vector2DScale(&dir, &dir, 0.1f);
	endPos.x += dir.x;
	endPos.y += dir.y;

	Map3D_WorldToBlockOffset(noinline(Lego_GetMap)(), &endPos, nullptr, &blockOffset);
	liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].blockOffset = blockOffset;
	liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].flagsByte |= ROUTE_FLAG_UNK_8;

	liveObj->carriedObjects[0]->targetBlockPos = targetPos;
	liveObj->carriedObjects[0]->routeToObject = nullptr;
}

// <LegoRR.exe @00447900>
/// For a building, find boulders currently attacking it and stop their carriers.
void __cdecl LegoRR::LegoObject_DoBuildingsCallback_AttackByBoulder(LegoObject* liveObj)
{
	if (liveObj->type == LegoObject_Building) {
		LegoObject_RunThroughListsSkipUpgradeParts(
			(int (__cdecl *)(LegoObject*, void*))LegoObject_Callback_StopBoulderAttackOnBuilding, liveObj);
	}
}

// <LegoRR.exe @00447920>
/// RunThroughLists callback: end the carrier's route if its boulder targets this building.
bool32 __cdecl LegoRR::LegoObject_Callback_StopBoulderAttackOnBuilding(
	LegoObject* liveObj, LegoObject* buildingLiveObj)
{
	if (liveObj->type == LegoObject_Boulder && liveObj->routeToObject == buildingLiveObj &&
		liveObj->carryingThisObject != nullptr)
	{
		LegoObject_Route_End(liveObj->carryingThisObject, false);
	}
	return false;
}

VC5_SYMPAD_Y(1, 14841);
// <LegoRR.exe @00447950>
/// Play a hit reaction. With a hit direction, pick front/back/left/right from the
/// angle to the object's facing; without one, HitHard (reactToHit) or Stamp.
/// A thrown mini-figure redirects the hit to whoever threw it.

void __cdecl LegoRR::LegoObject_Hit(LegoObject* liveObj, OPTIONAL const Point2F* dir, bool32 reactToHit)
{
	if ((liveObj->flags2 & LIVEOBJ2_THROWN) && liveObj->throwObject != nullptr) {
		liveObj = liveObj->throwObject;
	}
	if ((liveObj->flags1 & LIVEOBJ1_GETTINGHIT) || !LegoObject_IsActive(liveObj, true))
		return;

	Activity_Type activityType;
	if (dir != nullptr) {
		Point2F face;
		face.x = liveObj->faceDirection.x;
		face.y = liveObj->faceDirection.y;
		Point2F d = *dir;
		Gods98::Maths_Vector2DNormalise(&face);
		const real32 c = (real32)std::cos(0.78539818525314331);
		if (Gods98::Maths_Vector2DDotProduct(&d, &face) > 1.0f - c) {
			activityType = Activity_HitBack;
		}
		else if (Gods98::Maths_Vector2DDotProduct(&d, &face) < -(1.0f - c)) {
			activityType = Activity_HitFront;
		}
		else if (Gods98::Maths_Vector2DCrossProductZ(&d, &face) > 0.0f) {
			activityType = Activity_HitRight;
		}
		else {
			activityType = Activity_HitLeft;
		}
	}
	else {
		activityType = (reactToHit ? Activity_HitHard : Activity_Stamp);
	}

	LegoObject_Interrupt(liveObj, false, true);
	LegoObject_SetActivity(liveObj, activityType, 1);
	if (!LegoObject_UpdateActivityChange(liveObj)) {
		LegoObject_SetActivity(liveObj, Activity_Stand, 1);
		LegoObject_UpdateActivityChange(liveObj);
	}
	LegoObject_MoveAnimation(liveObj, 1.0f);
	liveObj->flags1 |= LIVEOBJ1_GETTINGHIT;
	if (liveObj->type == LegoObject_RockMonster) {
		liveObj->flags3 &= ~LIVEOBJ3_POWEROFF;
	}
}

// <LegoRR.exe @00447b00>
/// Start the building's teleport-down sequence and mark it as descending.
void __cdecl LegoRR::LegoObject_TeleportDownBuilding(LegoObject* liveObj)
{
	LegoObject_SetActivity(liveObj, Activity_Teleport, false);
	LegoObject_UpdateActivityChange(liveObj);
	liveObj->flags1 |= LIVEOBJ1_TELEPORTINGDOWN;
}

// <LegoRR.exe @00447b30>
/// Advance the object's model animation by its current translation speed, and
/// wake any AnimationWait task once the animation loops. Returns the translation speed.
real32 __cdecl LegoRR::LegoObject_MoveAnimation(LegoObject* liveObj, real32 elapsed)
{
	real32 routeSpeed, transSpeed;
	LegoObject_CalculateSpeeds(liveObj, elapsed, &routeSpeed, &transSpeed);

	if (!(liveObj->flags1 & LIVEOBJ1_UNK_4000)) {
		if (liveObj->type == LegoObject_Vehicle) {
			liveObj->animTime = Vehicle_MoveAnimation(liveObj->vehicle, transSpeed, elapsed, liveObj->animRepeat);
		}
		else if (liveObj->type == LegoObject_MiniFigure) {
			liveObj->animTime = Creature_MoveAnimation(liveObj->miniFigure, transSpeed, liveObj->animRepeat);
		}
		else if (liveObj->type == LegoObject_RockMonster) {
			liveObj->animTime = Creature_MoveAnimation(liveObj->rockMonster, transSpeed, liveObj->animRepeat);
		}
		else if (liveObj->type == LegoObject_Building) {
			liveObj->animTime = Building_MoveAnimation(liveObj->building, transSpeed, liveObj->animRepeat);
		}
		else if (liveObj->flags3 & LIVEOBJ3_SIMPLEOBJECT) {
			LegoObject_SimpleObject_MoveAnimation(liveObj, elapsed);
		}
		else if (liveObj->type == LegoObject_UpgradePart) {
			liveObj->animTime = Upgrade_Part_MoveAnimation(liveObj->upgradePart, transSpeed, liveObj->animRepeat);
		}
	}

	if (liveObj->animTime > 0.0f) {
		AITask_LiveObject_FinishAnimationWait(liveObj);
	}
	return transSpeed;
}

// <LegoRR.exe @00447c40>
bool32 __cdecl LegoRR::LegoObject_UpdateActivityChange(LegoObject* liveObj)
{
	bool32 success = false;

	if (liveObj->activityName1 != liveObj->activityName2) {
		const char* actName = liveObj->activityName1;
		if (actName != objectGlobs.activityName[Activity_Stand] &&
			actName != objectGlobs.activityName[Activity_Route] &&
			actName != objectGlobs.activityName[Activity_Drill] &&
			actName != objectGlobs.activityName[Activity_Walk] &&
			actName != objectGlobs.activityName[Activity_Reverse] &&
			actName != objectGlobs.activityName[Activity_Carry] &&
			actName != objectGlobs.activityName[Activity_CarryStand] &&
			actName != objectGlobs.activityName[Activity_RouteRubble])
		{
			AITask_DoAnimationWait(liveObj);
		}

		switch (liveObj->type) {
		case LegoObject_Vehicle:
			success = Vehicle_SetActivity(liveObj->vehicle, liveObj->activityName1, liveObj->animTime);
			liveObj->cameraNull = Vehicle_GetCameraNull(liveObj->vehicle, liveObj->cameraFrame);
			break;
		case LegoObject_MiniFigure:
			success = Creature_SetActivity(liveObj->miniFigure, liveObj->activityName1, liveObj->animTime);
			liveObj->cameraNull = Creature_GetCameraNull(liveObj->miniFigure, liveObj->cameraFrame);
			break;
		case LegoObject_RockMonster:
			success = Creature_SetActivity(liveObj->rockMonster, liveObj->activityName1, liveObj->animTime);
			liveObj->cameraNull = Creature_GetCameraNull(liveObj->rockMonster, liveObj->cameraFrame);
			break;
		case LegoObject_Building:
			success = Building_SetActivity(liveObj->building, liveObj->activityName1, liveObj->animTime);
			liveObj->cameraNull = Building_GetCameraNull(liveObj->building, liveObj->cameraFrame);
			break;
		}

		if ((StatsObject_GetStatsFlags1(liveObj) & STATS1_CANBEDRIVEN) &&
			liveObj->driveObject != nullptr && liveObj->driveObject->type == LegoObject_MiniFigure)
		{
			const char* actPrintName;
			bool32 isRoute = (::_stricmp(objectGlobs.activityName[Activity_Route], liveObj->activityName1) == 0);
			if (isRoute) {
				actPrintName = "Activity_";
			}
			else {
				actPrintName = liveObj->activityName1;
			}
			char actBuff[256];
			std::sprintf(actBuff, "%s%s", actPrintName, Object_GetTypeName(liveObj->type, liveObj->id));

			Creature_SetActivity(liveObj->driveObject->miniFigure, actBuff, 0.0f);
			liveObj->driveObject->cameraNull = Creature_GetCameraNull(liveObj->driveObject->miniFigure, liveObj->driveObject->cameraFrame);
			liveObj->driveObject->activityName1 = liveObj->driveObject->activityName2;
		}

		liveObj->animTime = 0.0f;
		liveObj->activityName2 = liveObj->activityName1;
		liveObj->flags2 &= ~LIVEOBJ2_ACTIVITYCHANGING;
	}
	return success;
}

// <LegoRR.exe: address not established>
/// Per-frame behaviour of simple objects: thrown boulders, spinning crystals,
/// dynamite and bird-scarer countdowns, electric fence placement, and the
/// expand/hold/remove animation cycles of barriers, spider webs and ice cubes.

#define SIMPLE_MOVE_CASE_FIRST(value) if (liveObj->type == (value)) {
#define SIMPLE_MOVE_CASE(value) else if (liveObj->type == (value)) {
#define SIMPLE_MOVE_CASE2(value1, value2) else if (liveObj->type == (value1) || liveObj->type == (value2)) {
#define SIMPLE_MOVE_CASE4(value1, value2, value3, value4) else if (liveObj->type == (value1) || liveObj->type == (value2) || liveObj->type == (value3) || liveObj->type == (value4)) {
#define SIMPLE_MOVE_CASE_END return; }

VC5_SYMPAD_Y(8, 15067); // symbol-counter phase after the stock SimpleObject_MoveAnimation body (keeps UpdateRoutingVectors/UpdatePushing)
void __cdecl LegoRR::LegoObject_SimpleObject_MoveAnimation(LegoObject* liveObj, real32 elapsed)
{
	Point2I blockPos;

	SIMPLE_MOVE_CASE_FIRST(LegoObject_Boulder)
		if (liveObj->flags3 & LIVEOBJ3_UNK_2000) {
			Vector3F currPos, targetPos, dir;
			Point2F pos2D, hitDir;
			real32 dist, height;
			LegoObject* hitObj;

			Gods98::Container_GetPosition(liveObj->other, nullptr, &currPos);
			Gods98::Maths_Vector2DMake3D(&targetPos, &liveObj->targetBlockPos);
			targetPos.z = Map3D_GetWorldZ(noinline(Lego_GetMap)(), targetPos.x, targetPos.y) - StatsObject_GetCollRadius(liveObj);

			Gods98::Maths_Vector3DSubtract(&dir, &targetPos, &currPos);
			dist = Gods98::Maths_Vector3DModulus(&dir);
			Gods98::Maths_Vector3DScale(&dir, &dir, 1.0f / dist);
			Gods98::Maths_Vector3DScale(&dir, &dir, elapsed * 3.5f);
			Gods98::Maths_Vector3DAdd(&currPos, &currPos, &dir);

			if (dist < (elapsed * 3.5f)) {
				liveObj->carryingThisObject = nullptr;
				liveObj->health = -1.0f;
				liveObj->flags3 = (liveObj->flags3 & ~LIVEOBJ3_UNK_2000) | LIVEOBJ3_REMOVING;
			}
			else {
				targetPos = currPos;
			}

			Gods98::Maths_Vector3DMake2D(&pos2D, &targetPos);
			Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), targetPos.x, targetPos.y, &blockPos.x, &blockPos.y);
			height = Map3D_GetWorldZ(noinline(Lego_GetMap)(), targetPos.x, targetPos.y) - targetPos.z;
			hitObj = LegoObject_FindCollision(liveObj, &pos2D, height, true);
			if (hitObj != nullptr) {
				liveObj->carryingThisObject = nullptr;
				liveObj->flags3 &= ~LIVEOBJ3_UNK_2000;
				Gods98::Maths_Vector2DScale(&hitDir, (Point2F*)&dir, 1.0f / Gods98::Maths_Vector2DModulus((Point2F*)&dir));
				Weapon_GenericDamageObject(hitObj, Weapon_GetWeaponIDByName("Boulder"), true, 0.0f, &hitDir);
				liveObj->flags3 |= LIVEOBJ3_REMOVING;
				liveObj->health = -1.0f;
				SFX_Random_PlaySound3DOnContainer(nullptr, SFX_BoulderHit, false, false, &targetPos);
			}
			Gods98::Container_SetPosition(liveObj->other, nullptr, targetPos.x, targetPos.y, targetPos.z);
		}
	SIMPLE_MOVE_CASE_END

	SIMPLE_MOVE_CASE(LegoObject_PowerCrystal)
		if (liveObj->carryingThisObject == nullptr) {
			Gods98::Container_AddRotation(liveObj->other, Gods98::Container_Combine__Before, 0.0f, 1.0f, 0.0f, elapsed * 0.01f);
		}
	SIMPLE_MOVE_CASE_END

	SIMPLE_MOVE_CASE2(LegoObject_Dynamite, LegoObject_OohScary)
		Point2I blockPos2;
		if (liveObj->flags3 & LIVEOBJ3_UNK_10000) {
			// Ticking down: explode when the countdown animation ends (or health runs out).
			if (liveObj->health > 0.0f && Gods98::Container_MoveAnimation(liveObj->other, elapsed) == 0.0f)
				return;

			blockPos.x = (sint32)liveObj->targetBlockPos.x;
			blockPos.y = (sint32)liveObj->targetBlockPos.y;
			if (blockPos.x != 0 && blockPos.y != 0) {
				Level_DestroyWall(noinline(Lego_GetLevel)(), blockPos.x, blockPos.y, false);
			}
			if (liveObj->type == LegoObject_Dynamite) {
				LegoObject_GetBlockPos(liveObj, &blockPos.x, &blockPos.y);
				Level_Block_SetBusyFloor(&blockPos, false);
				LegoObject_DoDynamiteExplosionRadiusCallbacks(liveObj, legoGlobs.DynamiteDamageRadius,
															  legoGlobs.DynamiteMaxDamage, legoGlobs.DynamiteWakeRadius);
				SFX_Random_PlaySoundNormal(SFX_Dynamite, false);
				Effect_Spawn_Explosion(liveObj, nullptr);
				Camera_Shake(legoGlobs.cameraMain, 5.0f, 50.0f);
			}
			else if (liveObj->type == LegoObject_OohScary) {
				Vector3F wPos;
				LegoObject_GetPosition(liveObj, &wPos.x, &wPos.y);
				LegoObject_GetBlockPos(liveObj, &blockPos2.x, &blockPos2.y);
				wPos.z = Map3D_GetWorldZ(noinline(Lego_GetMap)(), wPos.x, wPos.y);
				Effect_Spawn_Particle(MISCOBJECT_BIRDSCARER, &wPos, nullptr);
				Camera_Shake(legoGlobs.cameraMain, 2.0f, 100.0f);
				Level_Block_SetBusyFloor(&blockPos2, false);
			}
			liveObj->health = -1.0f;
			liveObj->flags3 |= LIVEOBJ3_REMOVING;
		}
		else if (liveObj->flags1 & LIVEOBJ1_PLACING) {
			// Just placed: start the countdown.
			liveObj->flags1 &= ~LIVEOBJ1_PLACING;
			liveObj->flags3 |= LIVEOBJ3_UNK_10000;
			Gods98::Container_SetActivity(liveObj->other, "TickDown");
			Gods98::Container_SetAnimationTime(liveObj->other, 0.0f);
			LegoObject_GetBlockPos(liveObj, &blockPos2.x, &blockPos2.y);
			Level_Block_SetBusyFloor(&blockPos2, true);
			Info_Send(Info_DynamitePlaced, nullptr, liveObj, nullptr);
			Map3D_ClearBlockHighlight(noinline(Lego_GetMap)(), (sint32)liveObj->targetBlockPos.x, (sint32)liveObj->targetBlockPos.y);
		}
		else {
			Gods98::Container_MoveAnimation(liveObj->other, elapsed);
		}
	SIMPLE_MOVE_CASE_END

	SIMPLE_MOVE_CASE(LegoObject_ElectricFence)
		if (liveObj->flags1 & LIVEOBJ1_PLACING) {
			liveObj->flags1 &= ~LIVEOBJ1_PLACING;
			ElectricFence_CreateFence(liveObj);
			sint32 bx, by;
			Point2F wPos;
			LegoObject_GetBlockPos(liveObj, &bx, &by);
			Map3D_BlockToWorldPos(noinline(Lego_GetMap)(), bx, by, &wPos.x, &wPos.y);
			// Centre on the block and snap the heading to a right angle.
			const real32 heading = LegoObject_GetHeading(liveObj) + 0.78539819f;
			LegoObject_SetPositionAndHeading(liveObj, wPos.x, wPos.y,
											 heading - (real32)std::fmod((double)heading, 1.5707963705062866), true);
			Level_Block_SetFenceRequest(bx, by, false);
		}
	SIMPLE_MOVE_CASE_END

	SIMPLE_MOVE_CASE(LegoObject_Barrier)
		if (Gods98::Container_MoveAnimation(liveObj->other, elapsed) == 0.0f)
			return;
		if (liveObj->flags1 & LIVEOBJ1_PLACING) {
			liveObj->flags1 = (liveObj->flags1 & ~LIVEOBJ1_PLACING) | LIVEOBJ1_EXPANDING;
			Gods98::Container_SetActivity(liveObj->other, "Expand");
			Gods98::Container_SetAnimationTime(liveObj->other, 0.0f);
		}
		else if (liveObj->flags1 & LIVEOBJ1_EXPANDING) {
			liveObj->flags1 &= ~LIVEOBJ1_EXPANDING;
			liveObj->flags3 |= LIVEOBJ3_UNK_10000;
			Gods98::Container_SetActivity(liveObj->other, "Long");
			Gods98::Container_SetAnimationTime(liveObj->other, 0.0f);
		}
		else if (liveObj->flags3 & LIVEOBJ3_REMOVING) {
			// Cancel the removal and play the teleport-out animation first.
			liveObj->health = 100.0f;
			liveObj->flags3 &= ~LIVEOBJ3_REMOVING;
			liveObj->flags1 |= LIVEOBJ1_TELEPORTINGDOWN;
			Gods98::Container_SetActivity(liveObj->other, "Teleport");
			Gods98::Container_SetAnimationTime(liveObj->other, 0.0f);
		}
		else if (liveObj->flags1 & LIVEOBJ1_TELEPORTINGDOWN) {
			liveObj->flags1 &= ~LIVEOBJ1_TELEPORTINGDOWN;
			liveObj->health = -1.0f;
			liveObj->flags3 |= LIVEOBJ3_REMOVING;
		}
		SIMPLE_MOVE_CASE_END

	SIMPLE_MOVE_CASE(LegoObject_SpiderWeb)
		// A web holding a caught unit stays still (unless it is still expanding).
		if ((((liveObj->flags1 & LIVEOBJ1_CAUGHTINWEB) && !(liveObj->flags1 & LIVEOBJ1_EXPANDING)) ?
				Gods98::Container_MoveAnimation(liveObj->other, 0.0f) :
				Gods98::Container_MoveAnimation(liveObj->other, elapsed)) == 0.0f)
		{
			return;
		}
		if (liveObj->flags1 & LIVEOBJ1_EXPANDING) {
			liveObj->flags1 &= ~LIVEOBJ1_EXPANDING;
			liveObj->flags3 |= LIVEOBJ3_UNK_10000;
			Gods98::Container_SetActivity(liveObj->other, "FlapInWind");
			Gods98::Container_SetAnimationTime(liveObj->other, 0.0f);
		}
		else if (liveObj->flags3 & LIVEOBJ3_REMOVING) {
			liveObj->health = 100.0f;
			liveObj->flags3 &= ~LIVEOBJ3_REMOVING;
			liveObj->flags1 |= LIVEOBJ1_TELEPORTINGDOWN;
			Gods98::Container_SetActivity(liveObj->other, "Disintegrate");
			Gods98::Container_SetAnimationTime(liveObj->other, 0.0f);
		}
		else if (liveObj->flags1 & LIVEOBJ1_TELEPORTINGDOWN) {
			liveObj->flags1 &= ~LIVEOBJ1_TELEPORTINGDOWN;
			liveObj->health = -1.0f;
			liveObj->flags3 |= LIVEOBJ3_REMOVING;
		}
		SIMPLE_MOVE_CASE_END

	SIMPLE_MOVE_CASE(LegoObject_IceCube)
		if (Gods98::Container_MoveAnimation(liveObj->other, elapsed) == 0.0f)
			return;
		if (liveObj->flags1 & LIVEOBJ1_EXPANDING) {
			liveObj->flags1 &= ~LIVEOBJ1_EXPANDING;
			liveObj->flags3 |= LIVEOBJ3_UNK_10000;
			Gods98::Container_SetActivity(liveObj->other, "Normal");
			Gods98::Container_SetAnimationTime(liveObj->other, 0.0f);
		}
		else if (liveObj->flags3 & LIVEOBJ3_REMOVING) {
			liveObj->health = 100.0f;
			liveObj->flags3 &= ~LIVEOBJ3_REMOVING;
			liveObj->flags1 |= LIVEOBJ1_TELEPORTINGDOWN;
			Gods98::Container_SetActivity(liveObj->other, "Melt");
			Gods98::Container_SetAnimationTime(liveObj->other, 0.0f);
		}
		else if (liveObj->flags1 & LIVEOBJ1_TELEPORTINGDOWN) {
			// Melted: remove the cube and unfreeze its monster.
			liveObj->flags1 &= ~LIVEOBJ1_TELEPORTINGDOWN;
			liveObj->health = -1.0f;
			liveObj->flags3 |= LIVEOBJ3_REMOVING;
			liveObj->freezeObject->flags2 &= ~LIVEOBJ2_FROZEN;
		}
		SIMPLE_MOVE_CASE_END

	SIMPLE_MOVE_CASE4(LegoObject_ElectricFenceStud, LegoObject_Pusher, LegoObject_Freezer, LegoObject_LaserShot)
		Gods98::Container_MoveAnimation(liveObj->other, elapsed);
	SIMPLE_MOVE_CASE_END

}
#undef SIMPLE_MOVE_CASE_FIRST
#undef SIMPLE_MOVE_CASE
#undef SIMPLE_MOVE_CASE2
#undef SIMPLE_MOVE_CASE4
#undef SIMPLE_MOVE_CASE_END

// <LegoRR.exe @004487c0>
/// Debug shortcut: release and activate the dynamite currently being carried.
void __cdecl LegoRR::LegoObject_Debug_DropActivateDynamite(LegoObject* liveObj)
{
	if ((liveObj->flags1 & LIVEOBJ1_CARRYING) != LIVEOBJ1_NONE &&
		liveObj->carriedObjects[0]->type == LegoObject_Dynamite)
	{
		liveObj->carriedObjects[0]->targetBlockPos.y = 0.0f;
		liveObj->carriedObjects[0]->targetBlockPos.x = 0.0f;
		LegoObject_DropCarriedObject(liveObj, true);
	}
}

// <LegoRR.exe @00448800>
/// Route a unit to a valid dynamite placement block and target the carried charge.
bool32 __cdecl LegoRR::LegoObject_TryDynamite(
	LegoObject* liveObj, const Point2I* blockPos)
{
	if (liveObj->carriedObjects[0]->type != LegoObject_Dynamite ||
		!LiveObject_CanDynamiteBlockPos(liveObj, blockPos->x, blockPos->y))
	{
		return false;
	}
	if (!LegoObject_RouteToFaceBlock(liveObj, blockPos->x, blockPos->y, 7.0f))
		return false;

	uint32 total = liveObj->routeBlocksTotal;
	LegoObject* pCarried = liveObj->carriedObjects[0];
	liveObj->routeBlocks[total - 1].actionByte = ROUTE_ACTION_PLACE;
	pCarried->targetBlockPos.x = static_cast<real32>(blockPos->x);
	pCarried->targetBlockPos.y = static_cast<real32>(blockPos->y);
	return true;
}

// <LegoRR.exe @00448880>
/// Route a carried bird scarer to a ground block for placement.
bool32 __cdecl LegoRR::LegoObject_PlaceCarriedBirdScarerAt(
	LegoObject* liveObj, const Point2I* blockPos)
{
	if (liveObj->carriedObjects[0]->type != LegoObject_OohScary ||
		!Level_Block_IsGround_alt(liveObj, blockPos->x, blockPos->y))
	{
		return false;
	}

	Point2I liveBlockPos;
	LegoObject_GetBlockPos(liveObj, &liveBlockPos.x, &liveBlockPos.y);
	if (liveBlockPos.x == blockPos->x && liveBlockPos.y == blockPos->y) {
		LegoObject_Route_Begin(liveObj, 1, &blockPos->x, &blockPos->y, nullptr);
		return false;
	}

	sint32* bxList;
	sint32* byList;
	uint32 routeCount;
	if (!LegoObject_Route_BuildList(liveObj,
		static_cast<uint32>(liveBlockPos.x), static_cast<uint32>(liveBlockPos.y),
		static_cast<uint32>(blockPos->x), static_cast<uint32>(blockPos->y),
		&bxList, &byList, &routeCount, nullptr, nullptr))
	{
		return false;
	}
	const bool32 routeStarted = LegoObject_Route_Begin(liveObj, routeCount,
		bxList, byList, nullptr);
	Gods98::Mem_Free(bxList);
	Gods98::Mem_Free(byList);
	if (!routeStarted)
		return false;

	uint32 total = liveObj->routeBlocksTotal;
	LegoObject* pCarried = liveObj->carriedObjects[0];
	liveObj->routeBlocks[total - 1].actionByte = ROUTE_ACTION_PLACE;
	pCarried->targetBlockPos.x = static_cast<real32>(blockPos->x);
	pCarried->targetBlockPos.y = static_cast<real32>(blockPos->y);
	return true;
}

// <LegoRR.exe @004489a0>
/// Drop an Ooh-Scary (bird scarer) at the mini-figure's feet and start its countdown.
bool32 __cdecl LegoRR::LegoObject_PlaceBirdScarer_AndTickDown(LegoObject* liveObj)
{
	if (LegoObject_HasToolEquipped(liveObj, LegoObject_ToolType_BirdScarer)) {
		Point2F wPos;
		Point2I blockPos;
		LegoObject_GetPosition(liveObj, &wPos.x, &wPos.y);
		LegoObject_GetBlockPos(liveObj, &blockPos.x, &blockPos.y);
		LegoObject* scarerObj = LegoObject_CreateInWorld(legoGlobs.contOohScary, LegoObject_OohScary, (LegoObject_ID)0, 0,
														 wPos.x, wPos.y, LegoObject_GetHeading(liveObj));
		Level_Block_SetBusyFloor(&blockPos, true);
		Gods98::Container_SetActivity(scarerObj->other, "TickDown");
		Gods98::Container_SetAnimationTime(scarerObj->other, 0.0f);
		scarerObj->flags3 |= LIVEOBJ3_UNK_10000;
		return true;
	}
	return false;
}

namespace LegoRR {
static bool32 LegoObject_TryRouteToBlock(LegoObject* liveObj, const Point2I* targetBlockPos);
}

// <LegoRR.exe @00448a60>
/// Route a unit carrying an electric fence to its requested placement block.

bool32 __cdecl LegoRR::LegoObject_TryElecFence(
	LegoObject* liveObj, const Point2I* blockPos)
{
	sint32* bxList;
	sint32* byList;
	uint32 routeCount;
	Point2F offsetPos;
	Point2I curBlockPos;
	bool32 result;
	if (liveObj->carriedObjects[0]->type == LegoObject_ElectricFence &&
		ElectricFence_CanPlaceFenceAtBlock(blockPos->x, blockPos->y))
	{
		LegoObject_GetBlockPos(liveObj, &curBlockPos.x, &curBlockPos.y);
		if (curBlockPos.x == blockPos->x && curBlockPos.y == blockPos->y) {
			result = LegoObject_Route_Begin(liveObj, 1, &blockPos->x, &blockPos->y, nullptr);
		}
		else {
			if (!LegoObject_Route_BuildList(liveObj,
				static_cast<uint32>(curBlockPos.x), static_cast<uint32>(curBlockPos.y),
				static_cast<uint32>(blockPos->x), static_cast<uint32>(blockPos->y),
				&bxList, &byList, &routeCount, nullptr, nullptr))
			{
				return false;
			}
			result = LegoObject_Route_Begin(liveObj, routeCount, bxList, byList, nullptr);
			Gods98::Mem_Free(bxList);
			Gods98::Mem_Free(byList);
		}
		if (result) {
			liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].actionByte = ROUTE_ACTION_PLACE;
			if (liveObj->type == LegoObject_Vehicle) {
				real32 offset = Gods98::Maths_RandRange(0.55f, 0.75f);
				sint32 quadrant = Gods98::Maths_Rand() % 4;
				switch (quadrant) {
				case 0: offsetPos.x = 0.5f; offsetPos.y = offset; break;
				case 1: offsetPos.x = offset; offsetPos.y = 0.5f; break;
				case 2: offsetPos.x = 0.5f; offsetPos.y = 1.0f - offset; break;
				case 3: offsetPos.x = 1.0f - offset; offsetPos.y = 0.5f; break;
				}
				liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].blockOffset = offsetPos;
				liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].flagsByte |= ROUTE_FLAG_UNK_8;
			}
			LegoObject* fenceObj = liveObj->carriedObjects[0];
			fenceObj->targetBlockPos.x = static_cast<real32>(blockPos->x);
			fenceObj->targetBlockPos.y = static_cast<real32>(blockPos->y);
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @00448c50>
/// Put the object into its clear activity and flag it to build a path.
bool32 __cdecl LegoRR::LegoObject_TryBuildPath(LegoObject* liveObj)
{
	LegoObject_SetActivity(liveObj, Activity_Clear, false);
	LegoObject_UpdateActivityChange(liveObj);
	liveObj->flags2 |= LIVEOBJ2_BUILDPATH;
	return true;
}

// <LegoRR.exe @00448c90>
/// Route a mini-figure or vehicle to a building to perform its upgrade.

bool32 __cdecl LegoRR::LegoObject_TryUpgrade(
	LegoObject* liveObj, LegoObject* targetObj, sint32 targetObjLevel)
{
	Point2F delta;
	sint32* bxList;
	sint32* byList;
	uint32 count;
	bool32 result = false;
	if (targetObj->type == LegoObject_Building) {
		if (liveObj->type == LegoObject_MiniFigure) {
			if (LegoObject_TryTrain(liveObj, targetObj, true))
				result = true;
		}
		else if (liveObj->type == LegoObject_Vehicle) {
			Point2I depositPos, livePos, buildingPos;
			Vector3F wPos;
			Gods98::Container* cont = LegoObject_GetDepositNull(targetObj);
			Gods98::Container_GetPosition(cont, nullptr, &wPos);
			Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), wPos.x, wPos.y, &depositPos.x, &depositPos.y);
			LegoObject_GetBlockPos(liveObj, &livePos.x, &livePos.y);
			LegoObject_GetBlockPos(targetObj, &buildingPos.x, &buildingPos.y);

			delta.x = (real32)depositPos.x - buildingPos.x;
			delta.y = (real32)depositPos.y - buildingPos.y;
			uint32 direction;
			if (std::fabs(delta.x) > std::fabs(delta.y)) {
				if (delta.x > 0.0f) direction = 1;
				else direction = 3;
			}
			else {
				if (delta.y > 0.0f) direction = 0;
				else direction = 2;
			}

			if (livePos.x == depositPos.x && livePos.y == depositPos.y) {
				result = LegoObject_Route_Begin(liveObj, 1, &depositPos.x, &depositPos.y, nullptr);
			}
			else {
				if (!LegoObject_Route_BuildList(liveObj, livePos.x, livePos.y, depositPos.x, depositPos.y,
												&bxList, &byList, &count, nullptr, nullptr))
				{
					goto fail;
				}
				result = LegoObject_Route_Begin(liveObj, count, bxList, byList, nullptr);
				Gods98::Mem_Free(bxList);
				Gods98::Mem_Free(byList);
			}

			if (result) {
				liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].actionByte = ROUTE_ACTION_UPGRADE;
				liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].flagsByte |= ROUTE_FLAG_GOTOBUILDING;
				liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].flagsByte |= (RouteFlags)(direction & ROUTE_DIRECTION_MASK);
				liveObj->upgradingType = targetObjLevel;
				liveObj->routeToObject = targetObj;
				targetObj->interactObject = liveObj;
			}
		}
	}
	if (0) {
	fail:
		return false;
	}
	return result;
}

// <LegoRR.exe @00448eb0>
/// Route a mini-figure to a training building and select training or upgrade action.

bool32 __cdecl LegoRR::LegoObject_TryTrain(
	LegoObject* liveObj, LegoObject* targetObj, bool32 set_0xE_or0xF)
{
	if (liveObj->type == LegoObject_MiniFigure && targetObj->type == LegoObject_Building) {
		Point2I blockPos;
		Direction direction;
		LegoObject_GetBlockPos(targetObj, &blockPos.x, &blockPos.y);

		if (LegoObject_Route_SelectEntryIntoBlock(liveObj,
			static_cast<uint32>(blockPos.x), static_cast<uint32>(blockPos.y), false,
			&direction, true))
		{
			real32 edgeOffset = 4.0f / Map3D_BlockSize(noinline(Lego_GetMap)());
			real32 crossOffset = Gods98::Maths_RandRange(0.1f, 0.9f);
			Point2F offsets[4] = {
				{ crossOffset, 1.0f - edgeOffset },
				{ 1.0f - edgeOffset, crossOffset },
				{ crossOffset, edgeOffset },
				{ edgeOffset, crossOffset },
			};
			direction = (Direction)((direction - 2) & 3);
			liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].blockOffset = offsets[direction];
			if (set_0xE_or0xF) {
				liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].actionByte = ROUTE_ACTION_UPGRADE;
			}
			else {
				liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].actionByte = ROUTE_ACTION_TRAIN;
			}
			liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].flagsByte |= ROUTE_FLAG_GOTOBUILDING;
			liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].flagsByte |= (RouteFlags)(direction & 3);
			liveObj->routeToObject = targetObj;
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @00449010>
/// Route a mini-figure carrying a powered-off crystal to the nearest registered
/// recharge seam, then tag the final route step as a recharge action.
bool32 __cdecl LegoRR::LegoObject_TryRechargeCarried(LegoObject* liveObj)
{
	if (liveObj->type != LegoObject_MiniFigure ||
		(liveObj->flags1 & LIVEOBJ1_CARRYING) == LIVEOBJ1_NONE ||
		liveObj->carriedObjects[0]->type != LegoObject_PowerCrystal ||
		(liveObj->carriedObjects[0]->flags3 & LIVEOBJ3_POWEROFF) == LIVEOBJ3_NONE)
	{
		return false;
	}

	Point2I blockPos;
	if (!LegoObject_FindNearestRechargeSeam(liveObj, &blockPos))
		return false;
	if (!LegoObject_RouteToFaceBlock(liveObj, blockPos.x, blockPos.y, 3.0f))
		return false;

	liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].actionByte = ROUTE_ACTION_RECHARGE;
	liveObj->targetBlockPos.x = static_cast<real32>(blockPos.x);
	liveObj->targetBlockPos.y = static_cast<real32>(blockPos.y);
	return true;
}

// <LegoRR.exe @004490a0>
/// Route a mini-figure to repair a building or a rock monster to drain its power.

bool32 __cdecl LegoRR::LegoObject_TryRepairDrainObject(
	LegoObject* liveObj, LegoObject* targetObj, bool32 setRouteFlag20, bool32 setLive4Flag400000)
{
	LegoObject_Type objType = liveObj->type;
	if ((objType == LegoObject_MiniFigure || objType == LegoObject_RockMonster) &&
		targetObj->type == LegoObject_Building)
	{

	bool32 centered;
	if (objType == LegoObject_RockMonster &&
		(StatsObject_GetStatsFlags2(liveObj) & STATS2_DRAINPOWER) == STATS2_NONE)
	{
		centered = true;
	}
	else {
		centered = false;
	}

	Point2I blockPos;
	LegoObject_GetBlockPos(targetObj, &blockPos.x, &blockPos.y);
	Direction direction;
	if (LegoObject_Route_SelectEntryIntoBlock(liveObj, (uint32)blockPos.x, (uint32)blockPos.y, false,
		&direction, liveObj->type != LegoObject_RockMonster))
	{

	real32 edge = 4.0f / Map3D_BlockSize(noinline(Lego_GetMap)());
	real32 cross;
	if (centered)
		cross = 0.5f;
	else
		cross = Gods98::Maths_RandRange(0.2f, 0.8f);

	Point2F offsets[4] = {
		{ cross, 1.0f - edge },
		{ 1.0f - edge, cross },
		{ cross, edge },
		{ edge, cross },
	};
	direction = (Direction)((direction - 2) & 3);
	liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].blockOffset = offsets[direction];
	liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].actionByte = ROUTE_ACTION_REPAIRDRAIN;
	liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].flagsByte |= ROUTE_FLAG_GOTOBUILDING;
	liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].flagsByte |= (RouteFlags)(direction & ROUTE_DIRECTION_MASK);
	if (setRouteFlag20)
		liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].flagsByte |= ROUTE_FLAG_UNK_20;
	if (setLive4Flag400000)
		liveObj->flags4 |= LIVEOBJ4_UNK_400000;
	liveObj->routeToObject = targetObj;
	return true;
	}
	}
	return false;
}

// <LegoRR.exe @00449240>
/// Start a route for reinforcing the block when the unit can reinforce it.
bool32 __cdecl LegoRR::LegoObject_TryReinforceBlock(LegoObject* liveObj, const Point2I* blockPos)
{
	if (!LiveObject_CanReinforceBlock(liveObj, blockPos->x, blockPos->y) ||
		!LegoObject_RouteToFaceBlock(liveObj, static_cast<uint32>(blockPos->x),
			static_cast<uint32>(blockPos->y), 3.0f))
	{
		return false;
	}

	liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].actionByte = ROUTE_ACTION_REINFORCE;
	liveObj->targetBlockPos.x = static_cast<real32>(blockPos->x);
	liveObj->targetBlockPos.y = static_cast<real32>(blockPos->y);
	return true;
}

// <LegoRR.exe @004492b0>
/// Route to a rubble block and start its clear action when the unit can clear rubble.

bool32 __cdecl LegoRR::LegoObject_TryClear(
	LegoObject* liveObj, const Point2I* blockPos)
{
	Point2I objBlockPos;
	uint32 routeCount;
	bool32 result;

	if (Level_Block_GetRubbleLayers(blockPos) != 0 &&
		(StatsObject_GetStatsFlags1(liveObj) & STATS1_CANCLEARRUBBLE) != STATS1_NONE)
	{
		LegoObject_GetBlockPos(liveObj, &objBlockPos.x, &objBlockPos.y);
		if (objBlockPos.x == blockPos->x && objBlockPos.y == blockPos->y) {
			result = LegoObject_Route_Begin(liveObj, 1, (sint32*)&blockPos->x, (sint32*)&blockPos->y, nullptr);
		}
		else {
			sint32* routeX;
			sint32* routeY;
			if (!LegoObject_Route_BuildList(liveObj, objBlockPos.x, objBlockPos.y, blockPos->x, blockPos->y,
				&routeX, &routeY, &routeCount, 0, nullptr))
			{
				goto fail;
			}
			result = LegoObject_Route_Begin(liveObj, routeCount, routeX, routeY, nullptr);
			Gods98::Mem_Free(routeX);
			Gods98::Mem_Free(routeY);
		}
		if (result) {
			liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].actionByte = ROUTE_ACTION_CLEAR;
			if (liveObj->type == LegoObject_Vehicle) {
				Level_Block_SetBusyFloor(blockPos, true);
				Level_Block_SetDozerClearing(blockPos, true);
				return true;
			}
		}
		else {
		fail:
			return false;
		}
	}
	return true;
}

// <LegoRR.exe @004493e0>
/// Does this mini-figure carry any of the three beam weapons?
bool32 __cdecl LegoRR::LegoObject_MiniFigureHasBeamEquipped(LegoObject* liveObj)
{
	if (liveObj->type == LegoObject_MiniFigure) {
		if (LegoObject_HasToolEquipped(liveObj, LegoObject_ToolType_Laser) ||
			LegoObject_HasToolEquipped(liveObj, LegoObject_ToolType_PusherGun) ||
			LegoObject_HasToolEquipped(liveObj, LegoObject_ToolType_FreezerGun))
		{
			return true;
		}
	}
	return false;
}

// Route a unit to a block, using the one-block case without allocating a route list.
namespace LegoRR {
static bool32 LegoObject_TryRouteToBlock(LegoObject* liveObj, const Point2I* targetBlockPos)
{
	Point2I startBlockPos = { 0, 0 };
	LegoObject_GetBlockPos(liveObj, &startBlockPos.x, &startBlockPos.y);
	if (startBlockPos.x == targetBlockPos->x && startBlockPos.y == targetBlockPos->y) {
		return LegoObject_Route_Begin(liveObj, 1, &targetBlockPos->x, &targetBlockPos->y, nullptr);
	}

	sint32* routeX = nullptr;
	sint32* routeY = nullptr;
	uint32 routeCount = 0;
	if (!LegoObject_Route_BuildList(liveObj, static_cast<uint32>(startBlockPos.x),
		static_cast<uint32>(startBlockPos.y), static_cast<uint32>(targetBlockPos->x),
		static_cast<uint32>(targetBlockPos->y), &routeX, &routeY, &routeCount, nullptr, nullptr))
	{
		return false;
	}

	const bool32 routeStarted = LegoObject_Route_Begin(liveObj, routeCount, routeX, routeY, nullptr);
	Gods98::Mem_Free(routeX);
	Gods98::Mem_Free(routeY);
	return routeStarted;
}
} // namespace LegoRR

// <LegoRR.exe @00449430>

bool32 __cdecl LegoRR::LegoObject_TryAttackRockMonster(
	LegoObject* liveObj, LegoObject* targetObj)
{
	Point2I blockPos;
	Point2I targetPos;
	sint32* routeX;
	sint32* routeY;
	uint32 routeCount;
	bool32 result;

	LegoObject_GetBlockPos(targetObj, &targetPos.x, &targetPos.y);
	LegoObject_GetBlockPos(liveObj, &blockPos.x, &blockPos.y);
	if (blockPos.x == targetPos.x && blockPos.y == targetPos.y) {
		result = LegoObject_Route_Begin(liveObj, 1, &targetPos.x, &targetPos.y, nullptr);
	}
	else {
		if (LegoObject_Route_BuildList(liveObj, blockPos.x, blockPos.y, targetPos.x, targetPos.y, &routeX, &routeY,
			&routeCount, 0, nullptr))
		{
			result = LegoObject_Route_Begin(liveObj, routeCount, routeX, routeY, nullptr);
			Gods98::Mem_Free(routeX);
			Gods98::Mem_Free(routeY);
		}
		else {
			return false;
		}
	}

	if (result) {
		liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].actionByte = ROUTE_ACTION_UNK_17;
		liveObj->routeToObject = targetObj;
	}
	return result;
}

// <LegoRR.exe @00449520>

bool32 __cdecl LegoRR::LegoObject_TryAttackObject(
	LegoObject* liveObj, LegoObject* targetObj)
{
	Point2I blockPos;
	Point2I targetPos;
	sint32* routeX;
	sint32* routeY;
	uint32 routeCount;
	bool32 result;

	LegoObject_GetBlockPos(liveObj, &blockPos.x, &blockPos.y);
	LegoObject_GetBlockPos(targetObj, &targetPos.x, &targetPos.y);
	if (blockPos.x == targetPos.x && blockPos.y == targetPos.y) {
		result = LegoObject_Route_Begin(liveObj, 1, &targetPos.x, &targetPos.y, nullptr);
	}
	else {
		if (LegoObject_Route_BuildList(liveObj, blockPos.x, blockPos.y, targetPos.x, targetPos.y, &routeX, &routeY,
			&routeCount, 0, nullptr))
		{
			result = LegoObject_Route_Begin(liveObj, routeCount, routeX, routeY, nullptr);
			Gods98::Mem_Free(routeX);
			Gods98::Mem_Free(routeY);
		}
		else {
			return false;
		}
	}

	if (result) {
		liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].actionByte = ROUTE_ACTION_ATTACK;
	}
	return result;
}

// <LegoRR.exe @00449610>

bool32 __cdecl LegoRR::LegoObject_TryAttackPath(
	LegoObject* liveObj, const Point2I* blockPos)
{
	bool32 result;
	sint32* routeY;
	uint32 routeCount;
	Point2I startBlockPos;
	LegoObject_GetBlockPos(liveObj, &startBlockPos.x, &startBlockPos.y);
	if (startBlockPos.x == blockPos->x && startBlockPos.y == blockPos->y) {
		result = LegoObject_Route_Begin(liveObj, 1, &blockPos->x, &blockPos->y, nullptr);
	}
	else {
		sint32* routeX;
		if (LegoObject_Route_BuildList(liveObj, static_cast<uint32>(startBlockPos.x),
			static_cast<uint32>(startBlockPos.y), static_cast<uint32>(blockPos->x),
			static_cast<uint32>(blockPos->y), &routeX, &routeY, &routeCount, nullptr, nullptr))
		{
			result = LegoObject_Route_Begin(liveObj, routeCount, routeX, routeY, nullptr);
			Gods98::Mem_Free(routeX);
			Gods98::Mem_Free(routeY);
		}
		else {
			return false;
		}
	}
	if (result) {
		liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].actionByte = ROUTE_ACTION_UNK_16;
		liveObj->targetBlockPos.x = static_cast<real32>(blockPos->x);
		liveObj->targetBlockPos.y = static_cast<real32>(blockPos->y);
	}
	return result;
}

// <LegoRR.exe @00449700>
/// Route a unit to a wall opening or a registered slug hole, based on its stats.

bool32 __cdecl LegoRR::LegoObject_TryDepart(LegoObject* liveObj)
{
	sint32* bxList;
	sint32* byList;
	uint32 routeCount;
	Point2I blockPos;
	Point2I curBlockPos;
	bool32 result = false;
	if (StatsObject_GetStatsFlags2(liveObj) & STATS2_USEHOLES) {
		if (LegoObject_FindNearestSlugHole(liveObj, &blockPos)) {
			LegoObject_GetBlockPos(liveObj, &curBlockPos.x, &curBlockPos.y);
			if (curBlockPos.x == blockPos.x && curBlockPos.y == blockPos.y) {
				result = LegoObject_Route_Begin(liveObj, 1, &blockPos.x, &blockPos.y, nullptr);
			}
			else if (LegoObject_Route_BuildList(liveObj,
				static_cast<uint32>(curBlockPos.x), static_cast<uint32>(curBlockPos.y),
				static_cast<uint32>(blockPos.x), static_cast<uint32>(blockPos.y),
				&bxList, &byList, &routeCount, nullptr, nullptr))
			{
				result = LegoObject_Route_Begin(liveObj, routeCount, bxList, byList, nullptr);
				Gods98::Mem_Free(bxList);
				Gods98::Mem_Free(byList);
			}
			else {
				result = false;
			}
			if (result) {
				liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].actionByte = ROUTE_ACTION_UNK_10;
				liveObj->targetBlockPos.x = static_cast<real32>(blockPos.x);
				liveObj->targetBlockPos.y = static_cast<real32>(blockPos.y);
			}
		}
	}
	else {
		if (LegoObject_FindNearestWall(liveObj, &blockPos.x, &blockPos.y, true, false, true) &&
			LegoObject_RouteToFaceBlock(liveObj, static_cast<uint32>(blockPos.x),
				static_cast<uint32>(blockPos.y), 3.0f))
		{
			liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].actionByte = ROUTE_ACTION_UNK_10;
			liveObj->targetBlockPos.x = static_cast<real32>(blockPos.x);
			liveObj->targetBlockPos.y = static_cast<real32>(blockPos.y);
			result = true;
		}
	}
	if (result)
		AITask_RemoveAttackRockMonsterReferences(liveObj);
	return result;
}

// <LegoRR.exe @00449880>
/// Route to the closest usable side of a wall block and stop at the requested offset.
bool32 __cdecl LegoRR::LegoObject_RouteToFaceBlock(
	LegoObject* liveObj, uint32 bx, uint32 by, real32 distFrom)
{
	Direction direction;
	if (!Level_Block_IsWall(bx, by) ||
		!LegoObject_Route_SelectEntryIntoBlock(liveObj, bx, by, false, &direction, true))
	{
		return false;
	}

	const real32 offset = distFrom / Map3D_BlockSize(noinline(Lego_GetMap)());
	liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].blockOffset.y = 0.5f;
	liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].blockOffset.x = 0.5f;
	switch (direction) {
	case DIRECTION_UP:    liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].blockOffset.y = offset; break;
	case DIRECTION_RIGHT: liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].blockOffset.x = offset; break;
	case DIRECTION_DOWN:  liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].blockOffset.y = 1.0f - offset; break;
	case DIRECTION_LEFT:  liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].blockOffset.x = 1.0f - offset; break;
	}
	liveObj->routeBlocks[liveObj->routeBlocksTotal - 1].flagsByte |= ROUTE_FLAG_UNK_8;
	return true;
}

// <LegoRR.exe @00449980>
/// Continue the reinforcement animation and apply the block change when it finishes.
bool32 __cdecl LegoRR::LegoObject_Update_Reinforcing(
	LegoObject* liveObj, real32 elapsed, OUT bool32* finished)
{
	Point2I blockPos;

	*finished = false;
	if ((liveObj->flags1 & LIVEOBJ1_REINFORCING) != 0) {
		blockPos.x = (sint32)liveObj->targetBlockPos.x;
		blockPos.y = (sint32)liveObj->targetBlockPos.y;

		if (!LiveObject_CanReinforceBlock(liveObj, (uint32)blockPos.x, (uint32)blockPos.y)) {
			LegoObject_SetActivity(liveObj, Activity_CantDo, 1);
			liveObj->flags1 = (liveObj->flags1 & ~LIVEOBJ1_REINFORCING) | LIVEOBJ1_CANTDO;
			Level_Block_SetBusy(&blockPos, false);
		}
		else if (liveObj->animTime > 0.0f) {
			liveObj->flags1 &= ~LIVEOBJ1_REINFORCING;
			LegoObject_SetActivity(liveObj, Activity_Stand, 0);
			Level_Block_Reinforce((uint32)blockPos.x, (uint32)blockPos.y);
			liveObj->targetBlockPos.y = -1.0f;
			liveObj->targetBlockPos.x = -1.0f;
			*finished = true;
			Level_Block_SetBusy(&blockPos, false);
		}
		return true;
	}
	else {
		return false;
	}
}

// <LegoRR.exe @00449a70>
/// Mark mini-figures for the eating interaction and start the eating activity
/// when the object is not carrying anything.
void __cdecl LegoRR::LegoObject_StartEating(LegoObject* liveObj)
{
	if (liveObj->type == LegoObject_MiniFigure)
		liveObj->flags2 |= LIVEOBJ2_UNK_800;
	if ((liveObj->flags1 & LIVEOBJ1_CARRYING) == LIVEOBJ1_NONE) {
		liveObj->flags1 |= LIVEOBJ1_EATING;
		LegoObject_SetActivity(liveObj, Activity_Eat, false);
		LegoObject_UpdateActivityChange(liveObj);
		AITask_DoAnimationWait(liveObj);
	}
}

// <LegoRR.exe @00449ac0>
/// Route a mini-figure to the selected side of an eating building.

bool32 __cdecl LegoRR::LegoObject_TryGoEat(
	LegoObject* liveObj1, LegoObject* liveObj2)
{
	if (liveObj1->type == LegoObject_MiniFigure && liveObj2->type == LegoObject_Building) {
		Point2I blockPos;
		Direction direction;
		LegoObject_GetBlockPos(liveObj2, &blockPos.x, &blockPos.y);

		if (LegoObject_Route_SelectEntryIntoBlock(liveObj1,
			static_cast<uint32>(blockPos.x), static_cast<uint32>(blockPos.y), false,
			&direction, true))
		{
			real32 offset = 4.0f / Map3D_BlockSize(noinline(Lego_GetMap)());
			Point2F offsets[4] = {
				{ 0.5f, 1.0f - offset },
				{ 1.0f - offset, 0.5f },
				{ 0.5f, offset },
				{ offset, 0.5f },
			};
			direction = (Direction)((direction - 2) & 3);
			liveObj1->routeBlocks[liveObj1->routeBlocksTotal - 1].blockOffset = offsets[direction];
			liveObj1->routeBlocks[liveObj1->routeBlocksTotal - 1].actionByte = ROUTE_ACTION_EAT;
			liveObj1->routeBlocks[liveObj1->routeBlocksTotal - 1].flagsByte |= ROUTE_FLAG_GOTOBUILDING;
			liveObj1->routeBlocks[liveObj1->routeBlocksTotal - 1].flagsByte |= (RouteFlags)(direction & 3);
			liveObj1->routeToObject = liveObj2;
			return true;
		}

		liveObj1->flags2 &= ~LIVEOBJ2_UNK_800;
	}
	return false;
}

// <LegoRR.exe @00449c00>
void __cdecl LegoRR::LegoObject_HideAllCertainObjects(void)
{
	LegoObject_RunThroughLists(LegoObject_Callback_HideCertainObjects, nullptr, false);
}

// <LegoRR.exe @00449c20>
/// Show a flock item only while it is over a visible floor block inside the level.
void __cdecl LegoRR::LegoObject_FlocksCallback_HideCertainObjects(Flocks* flockData, FlocksItem* subdata, void* data)
{
	Gods98::Container* cont = subdata->cont;
	Vector3F wPos;
	Gods98::Container_GetPosition(cont, nullptr, &wPos);

	sint32 bx, by;
	Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), wPos.x, wPos.y, &bx, &by);
	/// NOTE: Vanilla compares unsigned with <= width/height, so one block past the edge passes.
	if ((uint32)bx <= noinline(Lego_GetLevel)()->width && (uint32)by <= noinline(Lego_GetLevel)()->height &&
		!Level_Block_IsMeshHidden(bx, by) && !Level_Block_IsNotWallOrGround(bx, by))
	{
		Gods98::Container_Hide(cont, false);
		return;
	}
	Gods98::Container_Hide(cont, true);
}

// <LegoRR.exe @00449cd0>
/// Set the secondary hidden flag on the object's activity container.
void __cdecl LegoRR::LegoObject_Hide2(LegoObject* liveObj, bool32 hide2)
{
	Gods98::Container* cont = LegoObject_GetActivityContainer(liveObj);
	if (cont != nullptr)
		Gods98::Container_Hide2(cont, hide2);
}

// <LegoRR.exe @00449cf0>
/// Hide objects that are off the map or culled by their block, and set the secondary
/// hidden flag for objects on hidden blocks (buildings: only when every footprint tile is hidden).

bool32 __cdecl LegoRR::LegoObject_Callback_HideCertainObjects(LegoObject* liveObj, void* unused)
{
	bool32 hide = 0;
	uint32 i = 0;

	if (StatsObject_GetStatsFlags1(liveObj) & STATS1_FLOCKS) {
		Flocks_CallbackForAllSubdata(liveObj->flocks, LegoObject_FlocksCallback_HideCertainObjects, nullptr);
		return false;
	}

	uint32 bx, by;
	if (!LegoObject_GetBlockPos(liveObj, (sint32*)&bx, (sint32*)&by)) {
		LegoObject_Hide(liveObj, true);
		return false;
	}

	if (Level_Block_IsGround(bx, by)) {
		liveObj->flags3 &= ~LIVEOBJ3_ALLOWCULLING_UNK;
	}

	if (!Level_Block_IsNotWallOrGround(bx, by) && !(liveObj->flags3 & LIVEOBJ3_ALLOWCULLING_UNK) &&
		(liveObj->type != LegoObject_MiniFigure || liveObj->driveObject == nullptr ||
		 !(StatsObject_GetStatsFlags2(liveObj->driveObject) & STATS2_INVISIBLEDRIVER)))
	{
		LegoObject_Hide(liveObj, 0);
	}
	else {
		LegoObject_Hide(liveObj, 1);
	}

	if (Level_Block_IsMeshHidden(bx, by) || Level_Block_IsNotWallOrGround(bx, by) ||
		(liveObj->flags3 & LIVEOBJ3_ALLOWCULLING_UNK))
	{
		Direction rotation = DIRECTION_RIGHT;
		hide = 1;
		if (liveObj->type == LegoObject_Building) {
			Point2F faceDir;
			Point2I blockPos;
			Point2F wPos;
			uint32 shapeCount;
			LegoObject_GetFaceDirection(liveObj, &faceDir);
			LegoObject_GetBlockPos(liveObj, &blockPos.x, &blockPos.y);
			LegoObject_GetPosition(liveObj, &wPos.x, &wPos.y);

			if (::fabs(faceDir.x) > ::fabs(faceDir.y)) {
				if (faceDir.x <= 0.0f) {
					rotation = DIRECTION_LEFT;
				}
			}
			else if (faceDir.y > 0.0f) {
				rotation = DIRECTION_UP;
			}
			else {
				rotation = DIRECTION_DOWN;
			}

			const Point2I* shape = Building_GetShapePoints(&legoGlobs.buildingData[liveObj->id], &shapeCount);
			const Point2I* pts = SelectPlace_TransformShapePoints(&blockPos, shape, shapeCount, rotation);
			for (i = 0; i < shapeCount; i++) {
				bool32 skip;
				const Point2I* nextPt = &pts[i + 1];
				if (i != shapeCount - 1 && pts[i].x == nextPt->x && pts[i].y == nextPt->y) {
					skip = true;
				}
				else {
					skip = false;
					if (!Level_Block_IsMeshHidden(pts[i].x, pts[i].y)) {
						hide = 0;
						break;
					}
				}
				if (skip) i++;
			}
		}
	}
	LegoObject_Hide2(liveObj, hide);
	return false;
}

// <LegoRR.exe @00449f50>
/// Hide or show every render container belonging to an object.
void __cdecl LegoRR::LegoObject_Hide(LegoObject* liveObj, bool32 hide)
{
	LegoObject_Type objType = liveObj->type;

	if (objType == LegoObject_Vehicle) {
		Vehicle_Hide(liveObj->vehicle, hide);
		return;
	}
	if (objType == LegoObject_MiniFigure) {
		Creature_Hide(liveObj->miniFigure, hide);
		return;
	}
	if (objType == LegoObject_RockMonster) {
		Creature_Hide(liveObj->rockMonster, hide);
		return;
	}
	if (objType == LegoObject_Building) {
		Building_Hide(liveObj->building, hide);
		return;
	}
	if (objType == LegoObject_UpgradePart) {
		Creature_Hide((CreatureModel*)liveObj->upgradePart, hide);
		return;
	}
	if ((liveObj->flags3 & LIVEOBJ3_SIMPLEOBJECT) != 0) {
		Gods98::Container_Hide(liveObj->other, hide);
	}
}

// <LegoRR.exe @00449ff0>
/// Query hidden state through the object's model or simple-object container.

bool32 __cdecl LegoRR::LegoObject_IsHidden(LegoObject* liveObj)
{
	LegoObject_Type objType = liveObj->type;

	if (objType == LegoObject_Vehicle) {
		return Vehicle_IsHidden(liveObj->vehicle);
	}
	if (objType == LegoObject_MiniFigure) {
		return Creature_IsHidden(liveObj->miniFigure);
	}
	if (objType == LegoObject_RockMonster) {
		return Creature_IsHidden(liveObj->rockMonster);
	}
	if (objType == LegoObject_Building) {
		return Creature_IsHidden((CreatureModel*)liveObj->building);
	}
	if (objType == LegoObject_UpgradePart) {
		return Creature_IsHidden((CreatureModel*)liveObj->upgradePart);
	}
	if ((liveObj->flags3 & LIVEOBJ3_SIMPLEOBJECT) != LIVEOBJ3_NONE) {
		objType = (LegoObject_Type)Gods98::Container_IsHidden(liveObj->other);
	}
	return (bool32)objType;
}

// <LegoRR.exe @0044a070>
/// First-person camera position and unit heading from the model's camera null
/// for this frame (cached on the object), flipped for models that face backwards.

void __cdecl LegoRR::LegoObject_FP_GetPositionAndHeading(LegoObject* liveObj, sint32 cameraFrame, OUT Vector3F* worldPos, OPTIONAL OUT Vector3F* dir)
{
	LegoObject_Type objType;
	Gods98::Container* camNull;
	LegoObject* flipDir;
	Vector3F up;

	if ((liveObj->cameraNull != nullptr) && (liveObj->cameraFrame == (uint32)cameraFrame))
		goto LAB_0044a3a2;

	objType = liveObj->type;
	if (objType == LegoObject_Vehicle) {
		camNull = Vehicle_GetCameraNull(liveObj->vehicle, cameraFrame);
		goto LAB_0044a371;
	}
	if (objType == LegoObject_MiniFigure) {
		camNull = Creature_GetCameraNull(liveObj->miniFigure, cameraFrame);
LAB_0044a371:
		liveObj->cameraNull = camNull;
		if (camNull == nullptr)
			goto LAB_0044a3a2;
		goto LAB_0044a39c;
	}
	if (objType != LegoObject_RockMonster)
		goto LAB_0044a3a2;
	camNull = Creature_GetCameraNull(liveObj->rockMonster, cameraFrame);
	liveObj->cameraNull = camNull;
	if (camNull == nullptr)
		goto LAB_0044a3a2;
LAB_0044a39c:
	liveObj->cameraFrame = (uint32)cameraFrame;

LAB_0044a3a2:
	objType = liveObj->type;
	if (objType == LegoObject_Vehicle) {
		flipDir = (LegoObject*)Vehicle_IsCameraFlipDir(liveObj->vehicle);
	}
	else if (objType == LegoObject_MiniFigure) {
		flipDir = (LegoObject*)Creature_IsCameraFlipDir(liveObj->miniFigure);
	}
	else if (objType == LegoObject_RockMonster) {
		flipDir = (LegoObject*)Creature_IsCameraFlipDir(liveObj->rockMonster);
	}

	if (liveObj->cameraNull != nullptr) {
		Gods98::Container_GetPosition(liveObj->cameraNull, nullptr, worldPos);
		Gods98::Container_GetOrientation(liveObj->cameraNull, nullptr, dir, &up);
		Gods98::Maths_Vector3DNormalize(dir);
		if (flipDir != nullptr) {
			Gods98::Maths_Vector3DScale(dir, dir, -1.0f);
		}
	}
}

// <LegoRR.exe @0044a200>
/// The container currently playing this object's activity: per-model for the
/// real object types, the raw "other" container for simple objects, and the
/// object itself as a last resort.
Gods98::Container* __cdecl LegoRR::LegoObject_GetActivityContainer(LegoObject* liveObj)
{
	// The vanilla's single Object_GetActivityContainer is merged per model type
	// in this codebase (all share address 0x00406d60).
	switch (liveObj->type) {
	case LegoObject_Vehicle:     return Vehicle_GetActivityContainer(liveObj->vehicle);
	case LegoObject_MiniFigure:  return Creature_GetActivityContainer(liveObj->miniFigure);
	case LegoObject_RockMonster: return Creature_GetActivityContainer(liveObj->rockMonster);
	case LegoObject_Building:    return Building_GetActivityContainer(liveObj->building);
	case LegoObject_UpgradePart: return Upgrade_Part_GetActivityContainer(liveObj->upgradePart);
	default: break;
	}
	if ((liveObj->flags3 & LIVEOBJ3_SIMPLEOBJECT) != LIVEOBJ3_NONE) {
		return liveObj->other;
	}
	return (Gods98::Container*)*(LegoObject* volatile*)&liveObj;
}
// <LegoRR.exe @0044a2a0>
/// World position of this unit's drill attachment (vehicles, mini-figures and
/// rock monsters only). Returns false for anything else or a missing attachment.
bool32 __cdecl LegoRR::LegoObject_GetDrillNullPosition(LegoObject* liveObj, real32* out_xPos, real32* out_yPos)
{
	Gods98::Container* cont;

	if (liveObj->type == LegoObject_Vehicle) {
		cont = Vehicle_GetDrillNull(liveObj->vehicle);
	}
	else if (liveObj->type == LegoObject_MiniFigure) {
		cont = Creature_GetDrillNull(liveObj->miniFigure);
	}
	else if (liveObj->type == LegoObject_RockMonster) {
		cont = Creature_GetDrillNull(liveObj->rockMonster);
	}
	else {
		return false;
	}

	if (cont == nullptr) {
		return false;
	}
	Vector3F vector;
	Gods98::Container_GetPosition(cont, nullptr, &vector);
	*out_xPos = vector.x;
	*out_yPos = vector.y;
	return true;
}
// <LegoRR.exe @0044a310>
/// Accumulate first-person movement input (on the driven vehicle when driving).
void __cdecl LegoRR::LegoObject_FP_Move(LegoObject* liveObj, sint32 forward, sint32 strafe, real32 rotate)
{
	if (liveObj->type == LegoObject_MiniFigure && liveObj->driveObject != nullptr) {
		liveObj = liveObj->driveObject;
	}
	if (liveObj->flags1 & LIVEOBJ1_MOVING) {
		LegoObject_Route_End(liveObj, false);
	}
	if (!(StatsObject_GetStatsFlags3(liveObj) & STATS3_CANSTRAFE)) {
		strafe = 0;
	}
	liveObj->strafeSignFP += strafe;
	liveObj->forwardSignFP += forward;
	liveObj->rotateSpeedFP = rotate + liveObj->rotateSpeedFP;
}

// <LegoRR.exe @0044a390>
/// Register a recharge seam, retaining the original ten-entry cap.
void __cdecl LegoRR::LegoObject_RegisterRechargeSeam(const Point2I* blockPos)
{
	if (objectGlobs.rechargeSeamCount < 10) {
		objectGlobs.rechargeSeamBlocks[objectGlobs.rechargeSeamCount] = *blockPos;
		objectGlobs.rechargeSeamCount++;
	}
}

// <LegoRR.exe @0044a3d0>
/// Find the nearest registered seam in world space; optionally return its block.

bool32 __cdecl LegoRR::LegoObject_FindNearestRechargeSeam(LegoObject* liveObj, OPTIONAL OUT Point2I* blockPos)
{
	Point2F objectPos;
	Point2F seamPos;
	sint32 foundIndex = -1;
	real32 minDist = 10000.0f;
	uint32 i;

	LegoObject_GetPosition(liveObj, &objectPos.x, &objectPos.y);
	for (i = 0; i < objectGlobs.rechargeSeamCount; i++) {
		uint32 by = objectGlobs.rechargeSeamBlocks[i].y;
		uint32 bx = objectGlobs.rechargeSeamBlocks[i].x;
#pragma inline_depth(0)

		Map3D_BlockToWorldPos(noinline(Lego_GetMap)(), bx, by, &seamPos.x, &seamPos.y);

#pragma inline_depth(255)
		real32 dist = (real32)sqrt((objectPos.x - seamPos.x) * (objectPos.x - seamPos.x) +
								   (objectPos.y - seamPos.y) * (objectPos.y - seamPos.y));
		if (dist < minDist) {
			foundIndex = i;
			minDist = dist;
		}
	}
	if (foundIndex != -1) {
		if (blockPos != nullptr) {
			blockPos->x = objectGlobs.rechargeSeamBlocks[foundIndex].x;
			blockPos->y = objectGlobs.rechargeSeamBlocks[foundIndex].y;
		}
		return true;
	}
	return false;
}

// <LegoRR.exe @0044a4b0>
/// Register a slimy-slug hole, retaining the original twenty-entry cap.
void __cdecl LegoRR::LegoObject_RegisterSlimySlugHole(const Point2I* blockPos)
{
	if (objectGlobs.slugHoleCount < 20) {
		objectGlobs.slugHoleBlocks[objectGlobs.slugHoleCount] = *blockPos;
		objectGlobs.slugHoleCount++;
	}
}

// <LegoRR.exe @0044a4f0>
/// Find the nearest registered slug hole in world space; optionally return its block.

bool32 __cdecl LegoRR::LegoObject_FindNearestSlugHole(LegoObject* liveObj, OPTIONAL OUT Point2I* blockPos)
{
	real32 minDist;
	Point2F objectPos;
	uint32 foundIndex;
	uint32 i;

	foundIndex = (uint32)-1;
	minDist = 10000.0f;
	LegoObject_GetPosition(liveObj, &objectPos.x, &objectPos.y);

	for (i = 0; i < objectGlobs.slugHoleCount; i++) {
		Point2F holePos;
		Map3D_BlockToWorldPos(noinline(Lego_GetMap)(), objectGlobs.slugHoleBlocks[i].x, objectGlobs.slugHoleBlocks[i].y, &holePos.x, &holePos.y);
		real32 dist = (real32)std::sqrt((objectPos.x - holePos.x) * (objectPos.x - holePos.x) + (objectPos.y - holePos.y) * (objectPos.y - holePos.y));
		if (dist < minDist) {
			minDist = dist;
			foundIndex = i;
		}
	}

	if (foundIndex != (uint32)-1) {
		if (blockPos != nullptr) {
			*blockPos = objectGlobs.slugHoleBlocks[foundIndex];
		}
		return true;
	}
	return false;
}

// <LegoRR.exe @0044a5d0>
/// Nearest qualifying wall block within a 20x20 window around the object (up to
/// 100 candidates, sorted by distance from the object's world position).

bool32 __cdecl LegoRR::LegoObject_FindNearestWall(LegoObject* liveObj, OUT sint32* bx, OUT sint32* by, bool32 min1BlockDist, bool32 allowCorner, bool32 allowReinforced)
{
	Map3D* map = noinline(Lego_GetMap)();
	Vector3F candidates[100]; // x, y = block position; z = distance
	uint32 found = 0;

	Point2F objPos;
	Point2I objBlock;
	LegoObject_GetPosition(liveObj, &objPos.x, &objPos.y);
	LegoObject_GetBlockPos(liveObj, &objBlock.x, &objBlock.y);
	Point2I pos;

	for (pos.y = objBlock.y - 10; pos.y < objBlock.y + 10; pos.y++) {
		for (pos.x = objBlock.x - 10; pos.x < objBlock.x + 10; pos.x++) {
			if (!Level_Block_IsWall(pos.x, pos.y) ||
				(!allowReinforced && Level_Block_IsReinforced(pos.x, pos.y)) ||
				(!allowCorner && Level_Block_IsCorner(pos.x, pos.y)))
			{
				continue;
			}
			Point2F blockPos;
			Map3D_BlockToWorldPos(map, pos.x, pos.y, &blockPos.x, &blockPos.y);
			const real32 dist = std::sqrt((blockPos.x - objPos.x) * (blockPos.x - objPos.x) +
										  (blockPos.y - objPos.y) * (blockPos.y - objPos.y));
			
			if (min1BlockDist && dist < map->BlockSize) {
				continue;
			}
			if (found >= 100) {
				continue;
			}
			
			candidates[found].x = (real32)pos.x;
			candidates[found].y = (real32)pos.y;
			candidates[found].z = dist;
			found++;
		}
	}
	if (found != 0) {
		legacy::qsort(candidates, found, sizeof(Vector3F),
					  reinterpret_cast<int (__cdecl*)(const void*, const void*)>(LegoObject_QsortCompareWallDistances));
		*bx = (sint32)candidates[0].x;
		*by = (sint32)candidates[0].y;
		return true;
	}
	return false;
}

// <LegoRR.exe @0044a7a0>
bool32 __cdecl LegoRR::LegoObject_QsortCompareWallDistances(const void* a, const void* b)
{
	const Vector3F* vecA = (const Vector3F*)a;
	const Vector3F* vecB = (const Vector3F*)b;
	// x87 compare order of the original: unordered (NaN) counts as "less"
	if (vecA->z > vecB->z)
		return 1;
	if (!(vecA->z >= vecB->z))
		return -1;
	return 0;
}

// <LegoRR.exe @0044a7d0>
/// Build the mesh-LOD part list for one poly level (one set per first-person
/// camera frame for FPPoly). Parts prefixed '!' are skipped with -reducepromeshes;
/// a value of "NULL" creates an empty part.
LegoRR::MeshLOD* __cdecl LegoRR::LegoObject_LoadMeshLOD(const Gods98::Config* act, const char* gameName, const char* dirname, LOD_PolyLevel polyLOD, uint32 numCameraFrames)
{
	MeshLOD* firstMeshLOD = nullptr;
	MeshLOD* lastMeshLOD = nullptr;
	char buff[256];

	if (polyLOD != LOD_FPPoly) {
		numCameraFrames = 1;
	}
	for (uint32 setID = 0; setID < numCameraFrames; setID++) {
		/// NOTE: For an unknown polyLOD, vanilla leaves buff as it was (uninitialised on the first set).
		if (polyLOD == LOD_FPPoly) {
			std::sprintf(buff, "FPPoly::Camera%i", setID + 1);
		}
		else if (polyLOD == LOD_HighPoly) {
			std::sprintf(buff, "HighPoly");
		}
		else if (polyLOD == LOD_MediumPoly) {
			std::sprintf(buff, "MediumPoly");
		}

		const char* keyPath = Gods98::Config_BuildStringID(gameName, buff, nullptr);
		for (const Gods98::Config* prop = Gods98::Config_FindArray(act, keyPath);
			 prop != nullptr; prop = Gods98::Config_GetNextItem(prop))
		{
			const char* partName = prop->itemName;
			char ch = *partName;
			if (ch == '!') {
				if (Gods98::mainGlobs.flags & Gods98::MainFlags::MAIN_FLAG_REDUCEPROMESHES)
					continue;
			}
			if (ch == '!') {
				partName++;
			}
			if (::_stricmp("NULL", prop->dataString) == 0) {
				lastMeshLOD = MeshLOD_CreateEmpty(lastMeshLOD, partName, setID);
			}
			else {
				lastMeshLOD = MeshLOD_Create(lastMeshLOD, partName, dirname, prop->dataString, setID);
			}
			if (firstMeshLOD == nullptr) {
				firstMeshLOD = lastMeshLOD;
			}
		}
	}
	return firstMeshLOD;
}

// <LegoRR.exe @0044a910>

bool32 __cdecl LegoRR::LegoObject_UpdateBuildingPlacement(LegoObject_Type objType, LegoObject_ID objID, bool32 leftReleased, bool32 rightReleased,
															OPTIONAL const Point2F* mouseWorldPos, uint32 mouseBlockX, uint32 mouseBlockY,
															bool32 execute, SelectPlace* selectPlace)
{

	Point2I mouseBlockPos;
	uint32 shapeCount;
	const Point2I* shapePoints;
	uint32 waterEntrances;
	Point2F wPos;
	Point2F wOff;
	uint32 d;
	const Point2I* shapeBlocks;

	mouseBlockPos.x = mouseBlockX;
	mouseBlockPos.y = mouseBlockY;

	if (objType == LegoObject_Building) {
		if (execute) {
			if (Level_Block_IsGround(mouseBlockX, mouseBlockY)) {
				shapePoints = Building_GetShapePoints(&legoGlobs.buildingData[objID], &shapeCount);
				waterEntrances = Stats_GetWaterEntrances(LegoObject_Building, objID, 0);
				SelectPlace_Hide(selectPlace, false);
				Map3D_BlockToWorldPos(noinline(Lego_GetMap)(), mouseBlockX, mouseBlockY, &wPos.x, &wPos.y);
				Gods98::Maths_Vector2DSubtract(&wOff, mouseWorldPos, &wPos);

				if (wOff.x > 0.0f && ::fabsf(wOff.y) < wOff.x) {
					legoGlobs.placeObjDirection = DIRECTION_RIGHT;
				}
				else if (wOff.x < 0.0f && ::fabsf(wOff.y) < ::fabsf(wOff.x)) {
					legoGlobs.placeObjDirection = DIRECTION_LEFT;
				}
				else if (wOff.y > 0.0f && ::fabsf(wOff.x) < wOff.y) {
					legoGlobs.placeObjDirection = DIRECTION_UP;
				}
				else if (wOff.y < 0.0f && ::fabsf(wOff.x) < ::fabsf(wOff.y)) {
					legoGlobs.placeObjDirection = DIRECTION_DOWN;
				}

				for (d = 0; d < 5; d++) {
					shapeBlocks = SelectPlace_CheckAndUpdate(selectPlace, &mouseBlockPos, shapePoints, shapeCount,
															 DirectionWrap(legoGlobs.placeObjDirection + d), legoGlobs.currLevel->map, waterEntrances);
					if (shapeBlocks != nullptr) {
						if (!rightReleased) {
							Pointer_SetCurrent_IfTimerFinished(Pointer_CanBuild);
							if (leftReleased) {
								uint32 constructHandle;
								LegoObject* oreProcessingObj;
								sint32 studsCost;
								constructHandle = Construction_Zone_StartBuilding(objID, &mouseBlockPos, DirectionWrap(legoGlobs.placeObjDirection + d),
																				  shapeBlocks, shapeCount);
								oreProcessingObj = LegoObject_FindResourceProcessingBuilding(nullptr, &mouseBlockPos, LegoObject_Ore, 0);
								studsCost = Stats_GetCostRefinedOre(LegoObject_Building, objID, 0);
								if (!(Stats_GetStatsFlags1(LegoObject_Building, objID) & STATS1_STOREOBJECTS)) {
									Construction_Zone_RequestBarriers(&mouseBlockPos, shapeBlocks, shapeCount);
								}
								Construction_Zone_RequestResource(&mouseBlockPos, LegoObject_PowerCrystal, (LegoObject_ID)0, 0, Stats_GetCostCrystal(LegoObject_Building, objID, 0));
								if (oreProcessingObj != nullptr && studsCost != 0) {
									Construction_Zone_RequestResource(&mouseBlockPos, LegoObject_Ore, LegoObject_ID_ProcessedOre, 0, studsCost);
								}
								else {
									Construction_Zone_RequestResource(&mouseBlockPos, LegoObject_Ore, LegoObject_ID_Ore, 0, Stats_GetCostOre(LegoObject_Building, objID, 0));
								}
								Construction_Zone_PlaceResource(constructHandle, nullptr);
								SelectPlace_Hide(selectPlace, true);
								Interface_BackToMain();
								Lego_SetPointerSFX(PointerSFX_Okay);
								return false;
							}
						}
						legoGlobs.placeObjDirection = DirectionWrap(legoGlobs.placeObjDirection + d);
						break;
					}
				}
				if (d != 5)
					return true;

				if (!rightReleased) {
					Pointer_SetCurrent_IfTimerFinished(Pointer_CannotBuild);
					if (leftReleased) {
						Lego_SetPointerSFX(PointerSFX_NotOkay);
					}
				}
			}
			else {
				if (!rightReleased) {
					Pointer_SetCurrent_IfTimerFinished(Pointer_CannotBuild);
					if (leftReleased) {
						Lego_SetPointerSFX(PointerSFX_NotOkay);
					}
				}
				SelectPlace_Hide(selectPlace, true);
			}
			Text_DisplayMessage(Text_CannotPlaceBuilding, false, false);
		}
		else {
			SelectPlace_Hide(selectPlace, true);
		}
	}
	return true;
}

// <LegoRR.exe @0044acc0>
/// Load the per-object tooltip sounds from `<gameName>::ObjTtSFXs`.
void __cdecl LegoRR::LegoObject_LoadObjTtsSFX(const Gods98::Config* config, const char* gameName)
{
	LegoObject_Type objType;
	LegoObject_ID objID;

	for (objType = (LegoObject_Type)0; objType < LegoObject_Type_Count; objType = (LegoObject_Type)(objType + 1)) {
		for (objID = (LegoObject_ID)0; objID < LegoObject_ID_Count; objID = (LegoObject_ID)(objID + 1)) {
			objectGlobs.objectTtSFX[objType][objID] = SFX_NULL;
		}
	}

	const char* keyPath = Gods98::Config_BuildStringID(gameName, "ObjTtSFXs", nullptr);
	for (const Gods98::Config* prop = Gods98::Config_FindArray(config, keyPath);
		 prop != nullptr; prop = Gods98::Config_GetNextItem(prop))
	{
		if (Lego_GetObjectByName(prop->itemName, &objType, &objID, nullptr)) {
			if (SFX_GetType(prop->dataString, (SFX_ID*)&gameName)) {
				objectGlobs.objectTtSFX[objType][objID] = (SFX_ID)(uint32)gameName;
			}
		}
	}
}

// <LegoRR.exe @0044ad80>
/// Return the tooltip sound configured for this object's type and ID.
LegoRR::SFX_ID __cdecl LegoRR::LegoObject_GetObjTtSFX(LegoObject* liveObj)
{
	LegoObject_Type objType;
	LegoObject_ID objID;

	LegoObject_GetTypeAndID(liveObj, &objType, &objID);
	return objectGlobs.objectTtSFX[objType][objID];
}

// <LegoRR.exe @0044adc0>
void __cdecl LegoRR::LegoObject_SetLevelEnding(bool32 ending)
{
	if (ending) objectGlobs.flags |= LegoObject_GlobFlags::OBJECT_GLOB_FLAG_LEVELENDING;
	else        objectGlobs.flags &= ~LegoObject_GlobFlags::OBJECT_GLOB_FLAG_LEVELENDING;
}

// <LegoRR.exe @0044ade0>
void __cdecl LegoRR::LegoObject_DropVehicleCrystalCost(LegoObject* liveObj)
{
	LegoObject* routeToObj = nullptr;
	LegoObject* spawnTargetObj;

	if ((((uint8)objectGlobs.flags & 0x20) == 0) && (liveObj->type == LegoObject_Vehicle) &&
		((liveObj->flags4 & LIVEOBJ4_CRYORECOSTDROPPED) == 0)) {
		if ((liveObj->flags4 & LIVEOBJ4_DOCKOCCUPIED) != 0) {
			routeToObj = liveObj->routeToObject;
		}
		spawnTargetObj = routeToObj;
		if (routeToObj == nullptr) {
			spawnTargetObj = liveObj;
		}
		LegoObject_SpawnDropCrystals(spawnTargetObj,
			Stats_GetCostCrystal(LegoObject_Vehicle, liveObj->id, 0),
			(uint32)(routeToObj != nullptr));
		liveObj->flags4 = liveObj->flags4 | LIVEOBJ4_CRYORECOSTDROPPED;
	}
}

// <LegoRR.exe @0044ae50>
/// Spawn crystals scattered up to 5 units around the object (or around a building's
/// entrance null when atEntrance is set) and queue each one for collection.

void __cdecl LegoRR::LegoObject_SpawnDropCrystals(LegoObject* liveObj, sint32 crystalCount, bool32 atEntrance)
{
	Point2F wPos;
	Gods98::Container* entranceNull;
	Vector3F nullPos;
	Point2F offset;
	Point2I blockPos;
	LegoObject* crystalObj;
	uint32 count;

	for (count = (uint32)crystalCount; count > 0; count--) {
		if (atEntrance && liveObj->type == LegoObject_Building &&
			(entranceNull = Building_GetEntranceNull(liveObj->building)) != nullptr) {
			Gods98::Container_GetPosition(entranceNull, nullptr, &nullPos);
			wPos.x = nullPos.x;
			wPos.y = nullPos.y;
		}
		else {
			LegoObject_GetPosition(liveObj, &wPos.x, &wPos.y);
		}

		offset.x = Gods98::Maths_RandRange(-5.0f, 5.0f);
		offset.y = Gods98::Maths_RandRange(-5.0f, 5.0f);
		// Only scatter onto ground; otherwise drop at the source position.
		if (Map3D_WorldToBlockPos_NoZ(LegoRR::noinline(Lego_GetMap)(), offset.x + wPos.x, offset.y + wPos.y, &blockPos.x, &blockPos.y) &&
			Level_Block_IsGround(blockPos.x, blockPos.y))
		{
			wPos.x += offset.x;
			wPos.y += offset.y;
		}

		crystalObj = LegoObject_CreateInWorld(legoGlobs.contCrystal, LegoObject_PowerCrystal, (LegoObject_ID)0, 0,
											  wPos.x, wPos.y, 0.0f);
		AITask_DoCollect(crystalObj, 0.0f);
	}
}

// <LegoRR.exe @0044af90>
/// Drop the stored stolen-crystal count at this object, if its counter exists.
void __cdecl LegoRR::LegoObject_DropStolenCrystals(LegoObject* liveObj)
{
	if (liveObj->stolenCrystalLevels != nullptr) {
		LegoObject_SpawnDropCrystals(liveObj, liveObj->stolenCrystalLevels[0], false);
	}
}

// <LegoRR.exe @0044afb0>
/// Spawn up to three tiny rock monsters or ice monsters when a monster dies.
void __cdecl LegoRR::LegoObject_GenerateTinyRMs(LegoObject* liveObj)
{
	LegoObject_Type tinyType;
	LegoObject_ID tinyID;
	const char* tinyName;
	bool32 found = false;
	if (Lego_GetObjectByName("RockMonster", &tinyType, &tinyID, nullptr) &&
		tinyType == liveObj->type && tinyID == liveObj->id)
	{
		tinyName = "TinyRM";
		found = true;
	}
	if (!found) {
		if (Lego_GetObjectByName("Lavamonster", &tinyType, &tinyID, nullptr) &&
			tinyType == liveObj->type && tinyID == liveObj->id)
		{
			tinyName = "TinyRM";
			found = true;
		}
		if (!found &&
			Lego_GetObjectByName("Icemonster", &tinyType, &tinyID, nullptr) &&
			tinyType == liveObj->type && tinyID == liveObj->id)
		{
			tinyName = "TinyIM";
		}
	}

	ObjectModel* tinyModel;
	if (Lego_GetObjectByName(tinyName, &tinyType, &tinyID, &tinyModel)) {
		Point2F spawnPos;
		LegoObject_GetPosition(liveObj, &spawnPos.x, &spawnPos.y);
		for (uint32 i = 0; i < 3; i++) {
			real32 heading = (real32)(Gods98::Maths_Rand() % 7);
			LegoObject* tinyObj = LegoObject_CreateInWorld(tinyModel, tinyType, tinyID,
				false, spawnPos.x, spawnPos.y, heading);
			tinyObj->health = -1.0f;
			if (!LegoObject_TryDepart(tinyObj)) {
				LegoObject_Remove(tinyObj);
				return;
			}
			liveObj->flags2 |= LIVEOBJ2_DEPARTING;
		}
	}
}

// <LegoRR.exe @0044b140>
/// Spawn 2-5 small spiders at random points inside a block.

void __cdecl LegoRR::LegoObject_GenerateSmallSpiders(uint32 bx, uint32 by, uint32 randSeed)
{
	LegoObject_ID objID;
	LegoObject_Type objType;
	ObjectModel* objModel;
	Point2F genPos;
	Vector3F vertPoses[4];
	uint32 i;
	real32 heading;

	if (Lego_GetObjectByName("SmallSpider", &objType, &objID, &objModel)) {
		i = (randSeed & 0x3) + 2;
		Map3D_GetBlockVertexPositions(noinline(Lego_GetMap)(), bx, by, vertPoses);
		for (; i > 0; i--) {
			heading = (real32)((sint32)Gods98::Maths_Rand() % 7);
			genPos.x = Gods98::Maths_RandRange(vertPoses[0].x - (-1.0f), vertPoses[2].x - 1.0f);
			genPos.y = Gods98::Maths_RandRange(vertPoses[0].y - 1.0f, vertPoses[2].y - (-1.0f));
			LegoObject* spiderObj = LegoObject_CreateInWorld(objModel, objType, objID, 0, genPos.x, genPos.y, heading);
			spiderObj->flags1 |= LIVEOBJ1_SPIDERCANWANDER;
		}
	}
}

// <LegoRR.exe @0044b250>
/// Start a rock monster throwing a mini-figure, when both are free to animate and
/// the monster's health is above its pain threshold.
void __cdecl LegoRR::LegoObject_DoThrowLegoman(LegoObject* liveObj, LegoObject* thrownObj)
{
	if (!LegoObject_IsActive(thrownObj, true) || (thrownObj->flags2 & LIVEOBJ2_GETTINGUP) ||
		(liveObj->flags2 & LIVEOBJ2_THROWING) || (thrownObj->flags2 & LIVEOBJ2_THROWN))
	{
		return;
	}
	if (LegoObject_IsBusy(liveObj))
		return;
	if (!(StatsObject_GetPainThreshold(liveObj) < liveObj->health))
		return;

	Interface_BackToMain_IfUnitIsSelected(thrownObj);
	LegoObject_Interrupt(thrownObj, false, true);
	LegoObject_Interrupt(liveObj, false, true);
	LegoObject_SetActivity(liveObj, Activity_ThrowMan, 1);
	LegoObject_UpdateActivityChange(liveObj);
	LegoObject_SetActivity(thrownObj, Activity_ThrownByRockMonster, 1);
	LegoObject_UpdateActivityChange(thrownObj);
	AITask_DoAnimationWait(liveObj);
	AITask_DoAnimationWait(thrownObj);
	liveObj->flags2 |= LIVEOBJ2_THROWING;
	thrownObj->flags2 |= LIVEOBJ2_THROWN;
	liveObj->throwObject = thrownObj;
	thrownObj->throwObject = liveObj;
}

// <LegoRR.exe @0044b350>
/// Return true for the three tools that fire beam-style projectiles.
bool32 __cdecl LegoRR::LegoObject_Tool_IsBeamWeapon(LegoObject_ToolType toolType)
{
	return (toolType == LegoObject_ToolType_Laser ||
		toolType == LegoObject_ToolType_PusherGun ||
		toolType == LegoObject_ToolType_FreezerGun);
}

// <LegoRR.exe @0044b370>
/// Add a tool to a mini-figure. A beam weapon replaces any beam already carried;
/// otherwise a full tool belt drops its oldest tool.
void __cdecl LegoRR::LegoObject_MiniFigure_EquipTool(LegoObject* liveObj, LegoObject_ToolType toolType)
{
	const uint32 maxTools = StatsObject_GetNumOfToolsCanCarry(liveObj);
	liveObj->field_3f4 = 0;
	if (maxTools == 0)
		return;

	liveObj->flags4 &= ~LIVEOBJ4_UNK_4;
	if (LegoObject_GetEquippedBeam(liveObj) != Weapon_KnownType_None || LegoObject_Tool_IsBeamWeapon(toolType)) {
		liveObj->flags4 |= LIVEOBJ4_UNK_4;
	}

	if (LegoObject_Tool_IsBeamWeapon(toolType)) {
		for (uint32 i = 0; i < liveObj->numCarriedTools; i++) {
			if (LegoObject_Tool_IsBeamWeapon(liveObj->carriedTools[i])) {
				liveObj->carriedTools[i] = toolType;
				return;
			}
		}
	}

	if (maxTools > 0) {
		if (liveObj->numCarriedTools == maxTools) {
			for (uint32 i = 0; i < liveObj->numCarriedTools - 1; i++) {
				liveObj->carriedTools[i] = liveObj->carriedTools[i + 1];
			}
			liveObj->carriedTools[liveObj->numCarriedTools - 1] = toolType;
			return;
		}
		liveObj->carriedTools[liveObj->numCarriedTools] = toolType;
		liveObj->numCarriedTools++;
	}
}

// <LegoRR.exe @0044b480>
/// Does this unit carry the given tool? (Linear search over its carried tools.)
bool32 __cdecl LegoRR::LegoObject_HasToolEquipped(LegoObject* liveObj, LegoObject_ToolType toolType)
{
	for (uint32 i = 0; i < liveObj->numCarriedTools; i++) {
		if (liveObj->carriedTools[i] == toolType) {
			return true;
		}
	}
	return false;
}
// <LegoRR.exe @0044b4c0>
/// Non-mini-figures and tasks without an associated tool pass; mini-figures must
/// carry the tool mapped from the requested task.
bool32 __cdecl LegoRR::LegoObject_HasToolForTask(LegoObject* liveObj, AITask_Type taskType)
{
	if (liveObj->type == LegoObject_MiniFigure) {
		LegoObject_ToolType toolType;
		if (Stats_FindToolFromTaskType(taskType, &toolType))
			return LegoObject_HasToolEquipped(liveObj, toolType);
	}
	return true;
}

// <LegoRR.exe @0044b500>
/// Route a mini-figure standing in a building to that building's null for the tool.

sint32 __cdecl LegoRR::LegoObject_DoGetTool(LegoObject* liveObj, LegoObject_ToolType toolType)
{
	Gods98::Container* toolNull;
	LegoObject* buildingObj;
	LegoObject* unitObj;
	sint32 result;
	uint32 routeCount;
	Point2I unitBlock;
	Point2I toolBlock;
	Vector3F nullPos;
	Point2F toolPos;
	Point2F wPos;

	unitObj = liveObj;
	result = 0;
	if (liveObj->type == LegoObject_MiniFigure) {
		LegoObject_GetPosition(liveObj, &wPos.x, &wPos.y);
		buildingObj = Level_GetBuildingAtPosition(&wPos);
		if (buildingObj != nullptr) {
			toolNull = Building_GetToolNull(buildingObj->building, objectGlobs.toolNullIndex[toolType]);
			Gods98::Container_GetPosition(toolNull, nullptr, &nullPos);
			toolPos.x = nullPos.x;
			toolPos.y = nullPos.y;
			Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), nullPos.x, nullPos.y, &toolBlock.x, &toolBlock.y);
			Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), wPos.x, wPos.y, &unitBlock.x, &unitBlock.y);
			if (unitBlock.x == toolBlock.x && unitBlock.y == toolBlock.y) {
				result = LegoObject_Route_Begin(unitObj, 1, &toolBlock.x, &toolBlock.y, &toolPos);
			}
			else {
				if (LegoObject_Route_BuildList(unitObj, unitBlock.x, unitBlock.y, toolBlock.x, toolBlock.y,
											   (sint32**)&liveObj, (sint32**)&toolType, &routeCount, nullptr, nullptr))
				{
					result = LegoObject_Route_Begin(unitObj, routeCount, (sint32*)liveObj, (sint32*)toolType, &toolPos);
					Gods98::Mem_Free(liveObj);
					Gods98::Mem_Free((void*)toolType);
				}
			}
			if (result != 0) {
				unitObj->routeToObject = buildingObj;
				unitObj->routeBlocks[unitObj->routeBlocksTotal - 1].actionByte = ROUTE_ACTION_UNK_13;
			}
		}
	}
	return result;
}

// <LegoRR.exe @0044b680>
/// Create the flock for a flocks-type object: a root item plus Flocks_Size clones
/// of the object's activity container, all parented under a new world container.
void __cdecl LegoRR::LegoObject_Flocks_Initialise(LegoObject* liveObj)
{
	Vector3F zeroA = { 0.0f, 0.0f, 0.0f };
	Vector3F zeroB = { 0.0f, 0.0f, 0.0f };
	const sint32 size = StatsObject_GetFlocks_Size(liveObj);
	Gods98::Container* activityCont = LegoObject_GetActivityContainer(liveObj);
	Gods98::Container* flockCont = Gods98::Container_Create(activityCont);
	Gods98::Container_SetParent(flockCont, Gods98::Container_GetRoot());

	/// NOTE: Vanilla passes the object itself as the root item's container, then
	///       immediately overwrites it with the flock container.
	liveObj->flocks = Flocks_LiveObject_Flocks_CreateData(nullptr, nullptr,
		StatsObject_GetFlocks_Turn(liveObj), StatsObject_GetFlocks_Speed(liveObj), 0.0f,
		reinterpret_cast<Gods98::Container*>(liveObj));
	liveObj->flocks->flocksSubdata1->cont = flockCont;

	for (sint32 i = size; i > 0; i--) {
		Gods98::Container* itemCont = Gods98::Container_Clone(activityCont);
		Gods98::Container_SetParent(itemCont, flockCont);
		FlocksItem* subdata = Flocks_LiveObject_Flocks_CreateSubdata(&zeroA, &zeroB,
			StatsObject_GetFlocks_Turn(liveObj), StatsObject_GetFlocks_Speed(liveObj),
			StatsObject_GetFlocks_Tightness(liveObj), StatsObject_GetFlocks_GoalUpdate(liveObj), itemCont);
		Flocks_LiveObject_Flocks_AddSubdata(liveObj->flocks, subdata);
	}
}

// <LegoRR.exe @0044b7a0>
/// Rotate a flock matrix around X and move its translation into container space.
void __cdecl LegoRR::LegoObject_Flocks_TransformMatrix(
	Gods98::Container* cont, Matrix4F* matrix, real32 scalar)
{
	const real32 oldY = matrix->m[3][1];
	const real32 oldX = matrix->m[3][0];
	const real32 oldZ = matrix->m[3][2];
	
	real32 finalZ = -oldY - scalar;
	
	matrix->m[3][0] = 0.0f;
	matrix->m[3][1] = 0.0f;
	matrix->m[3][2] = 0.0f;

	Matrix4F rotationX;
	Matrix4F rotatedMatrix;
	Gods98::Matrix_RotX(&rotationX, 1.5707964f);
	Gods98::Matrix_Mult(&rotatedMatrix, &rotationX, matrix);
	Gods98::Matrix_Copy(matrix, &rotatedMatrix);
	
	matrix->m[3][0] = oldX;
	matrix->m[3][1] = oldZ;
	matrix->m[3][2] = finalZ;
	Gods98::Container_AddTransform(cont, Gods98::Container_Combine::Replace, matrix);
}

// <LegoRR.exe @0044b850>
/// Place and orient one flock item's container from its flock matrix, then advance
/// its animation. pElapsed points to a FlocksOrientationAnimData_14.
void __cdecl LegoRR::LegoObject_Flocks_Callback_SubdataOrientationAnim(Flocks* flocksData, FlocksItem* subdata, real32* pElapsed)
{
	const FlocksOrientationAnimData_14* data = reinterpret_cast<const FlocksOrientationAnimData_14*>(pElapsed);
	Gods98::Container* cont = subdata->cont;

	if (!data->onGround) {
		LegoObject_Flocks_TransformMatrix(cont, &subdata->matrix, data->height);
		if (data->smooth) {
			Vector3F dir, up;
			Gods98::Container_GetOrientation(cont, nullptr, &dir, &up);
			Vector3F zAxis = { 0.0f, 0.0f, 1.0f };
			Gods98::Maths_Vector3DSubtract(&up, &up, &zAxis);
			Gods98::Maths_Vector3DScale(&up, &up, 0.5f);
			Gods98::Container_SetOrientation(cont, nullptr, dir.x, dir.y, dir.z, up.x, up.y, up.z);
		}
	}
	else {
		Vector3F v = { 0.0f, 1.0f, 0.0f };
		Vector3F axis = { 0.0f, 0.0f, -1.0f };
		const real32 xPos = subdata->matrix.m[3][0];
		const real32 yPos = subdata->matrix.m[3][2];
		const real32 zPos = Map3D_GetWorldZ(noinline(Lego_GetMap)(), xPos, yPos);

		Vector3F dir, up;
		Map3D_GetWorldNormal(noinline(Lego_GetMap)(), xPos, yPos, &dir);
		Gods98::Maths_Vector3DRotate(&up, &v, &axis, -subdata->rotationY_24);
		Gods98::Container_SetOrientation(cont, nullptr, dir.x, dir.y, dir.z, up.x, up.y, up.z);
		/// NOTE: Vanilla reads the orientation back and sets it again with dir and up swapped.
		Gods98::Container_GetOrientation(cont, nullptr, &dir, &up);
		Gods98::Container_SetOrientation(cont, nullptr, up.x, up.y, up.z, dir.x, dir.y, dir.z);
		Gods98::Container_SetPosition(cont, nullptr, xPos, yPos, zPos);
	}

	if (data->animateByPitch) {
		if (subdata->rotationX_28 < 0.0f) {
			// Pitching down: play the animation out to its loop point, then hold it at the start.
			if (Gods98::Container_GetAnimationTime(cont) != 0.0f) {
				if (Gods98::Container_MoveAnimation(cont, data->elapsed) > 0.0f) {
					Gods98::Container_SetAnimationTime(cont, 0.0f);
				}
			}
		}
		else {
			Gods98::Container_MoveAnimation(cont, data->elapsed);
		}
	}
	else {
		Gods98::Container_MoveAnimation(cont, data->elapsed);
	}
}

// <LegoRR.exe @0044bab0>
/// Detach and remove one flock item's container.
void __cdecl LegoRR::LegoObject_Flocks_Container_ReleaseCallback(Flocks* flockData, FlocksItem* subdata, void* data)
{
	Gods98::Container* cont = subdata->cont;
	if (cont != nullptr) {
		Gods98::Container_SetParent(cont, nullptr);
		Gods98::Container_Remove(cont);
	}
}

// <LegoRR.exe @0044bae0>
/// Remove every container in the flock, then free the flock data.
void __cdecl LegoRR::LegoObject_Flocks_Free(Flocks* flockData)
{
	if (flockData != nullptr) {
		Flocks_CallbackForAllSubdata(flockData, LegoObject_Flocks_Container_ReleaseCallback, nullptr);
		Gods98::Container* flockCont = flockData->flocksSubdata1->cont;
		Gods98::Container_SetParent(flockCont, nullptr);
		Gods98::Container_Remove(flockCont);
		flockData->flocksSubdata1->cont = nullptr;
		Flocks_FreeData(flockData);
	}
}

// <LegoRR.exe @0044bb30>
/// Push the object's flock stats into the flock. Additive mode (the attack burst)
/// doubles most values and boosts item speed and turn further.
void __cdecl LegoRR::LegoObject_Flocks_SetParameters(LegoObject* liveObj, bool32 additive)
{
	Flocks* flocksData = liveObj->flocks;
	if (additive) {
		Flocks_SetParameters1(flocksData, StatsObject_GetFlocks_Turn(liveObj) * 2.0f,
			StatsObject_GetFlocks_Speed(liveObj) * 2.0f, StatsObject_GetFlocks_Tightness(liveObj) * 2.0f);
		Flocks_SetGlobal_AndAllSubdataParameters(flocksData, StatsObject_GetFlocks_Turn(liveObj) * 4.0f,
			StatsObject_GetFlocks_Speed(liveObj) * 3.0f, StatsObject_GetFlocks_Tightness(liveObj) * 2.0f,
			StatsObject_GetFlocks_GoalUpdate(liveObj) * 2.0f);
	}
	else {
		Flocks_SetParameters1(flocksData, StatsObject_GetFlocks_Turn(liveObj),
			StatsObject_GetFlocks_Speed(liveObj), StatsObject_GetFlocks_Tightness(liveObj));
		Flocks_SetGlobal_AndAllSubdataParameters(flocksData, StatsObject_GetFlocks_Turn(liveObj),
			StatsObject_GetFlocks_Speed(liveObj), StatsObject_GetFlocks_Tightness(liveObj),
			StatsObject_GetFlocks_GoalUpdate(liveObj));
	}
}

// <LegoRR.exe @0044bc30>
/// Per-frame flock update: steer the flock toward the object's position and
/// animate every item.
void __cdecl LegoRR::LegoObject_Flocks_UpdateObject(LegoObject* liveObj, real32 elapsed)
{
	if (!(StatsObject_GetStatsFlags1(liveObj) & STATS1_FLOCKS))
		return;

	if (!(StatsObject_GetStatsFlags1(liveObj) & STATS1_FLOCKS_DEBUG) &&
		!Gods98::Container_IsHidden(LegoObject_GetActivityContainer(liveObj)))
	{
		LegoObject_Hide(liveObj, true);
	}

	Flocks* flocks = liveObj->flocks;
	if (flocks->flags & FLOCKS_FLAG_UNK_1) {
		flocks->field_14 += elapsed;
	}
	/// NOTE: Vanilla compares the attack time against this frame's elapsed time,
	///       not the accumulated field_14.
	if (StatsObject_GetFlocks_AttackTime(liveObj) <= elapsed && !(liveObj->flags2 & LIVEOBJ2_FLOCKS_BATATTACKING)) {
		AITask_LiveObject_CompleteTask(liveObj, AITask_Type_Follow, nullptr, true);
		liveObj->flocks->flags &= ~FLOCKS_FLAG_UNK_1;
	}

	Vector3F wPos;
	Gods98::Container_GetPosition(LegoObject_GetActivityContainer(liveObj), nullptr, &wPos);
	const Vector3F goal = { wPos.x, -wPos.z, wPos.y };

	if (!Gods98::Flic_GetWidth(reinterpret_cast<Gods98::Flic*>(liveObj->flocks))) {
		Flocks_SetVector1(liveObj->flocks, &goal);
		Flocks_SetAllSubdataVectorC(liveObj->flocks, &goal);
		Flocks_SetAllSubdataVector0(liveObj->flocks, &goal);
	}

	if (liveObj->flags2 & LIVEOBJ2_FLOCKS_BATATTACKING) {
		LegoObject_Flocks_SetParameters(liveObj, true);
		liveObj->flags2 &= ~LIVEOBJ2_FLOCKS_BATATTACKING;
	}
	else {
		LegoObject_Flocks_SetParameters(liveObj, false);
	}

	Flocks_SetVector2(liveObj->flocks, &goal);
	Flocks_RandomiseAll(liveObj->flocks, StatsObject_GetFlocks_Randomness(liveObj));
	Flocks_Subdata_UpdateMove(liveObj->flocks, elapsed);

	FlocksOrientationAnimData_14 data;
	data.elapsed = elapsed;
	data.height = StatsObject_GetFlocks_Height(liveObj);
	data.smooth = (StatsObject_GetStatsFlags1(liveObj) & STATS1_FLOCKS_SMOOTH) ? 1 : 0;
	data.onGround = (StatsObject_GetStatsFlags1(liveObj) & STATS1_FLOCKS_ONGROUND) ? 1 : 0;
	data.animateByPitch = (StatsObject_GetStatsFlags1(liveObj) & STATS1_FLOCKS_ANIMATEBYPITCH) ? 1 : 0;
	Flocks_CallbackForAllSubdata(liveObj->flocks, (FlocksCallback)LegoObject_Flocks_Callback_SubdataOrientationAnim, &data);
}

// <LegoRR.exe @0044be30>
/// Release a flock. Unless QUICKDESTROY is set, the flock is queued so its items
/// keep flying back to their current goal before being freed.
void __cdecl LegoRR::LegoObject_FlocksDestroy(LegoObject* liveObj)
{
	if (StatsObject_GetStatsFlags1(liveObj) & STATS1_FLOCKS_QUICKDESTROY) {
		LegoObject_Flocks_Free(liveObj->flocks);
		return;
	}

	FlocksDestroyItem* item = (FlocksDestroyItem*)Gods98::Mem_Alloc(sizeof(FlocksDestroyItem));
	if (item == nullptr) {
		LegoObject_Flocks_Free(liveObj->flocks);
		return;
	}

	Flocks* flocks = liveObj->flocks;
	Vector3F goal;
	goal.x = flocks->flocksSubdata1->goalPos.x;
	goal.y = flocks->flocksSubdata1->goalPos.y;
	goal.z = flocks->flocksSubdata1->goalPos.z;
	
	item->flocks = flocks;
	item->sflags1 = StatsObject_GetStatsFlags1(liveObj);
	item->next = objectGlobs.s_FlocksDestroy_c640;
	item->height = StatsObject_GetFlocks_Height(liveObj);
	objectGlobs.s_FlocksDestroy_c640 = item;

	Flocks_SetVector1(liveObj->flocks, &goal);
	Flocks_SetAllSubdataVector0(liveObj->flocks, &goal);
}

// <LegoRR.exe @0044bf00>
/// Animate flocks queued by LegoObject_FlocksDestroy and free each one once all
/// of its items have arrived.

// Stock form: a shared `next` local joined after the if/else wins the counted-use contest (prev ebx, pElapsed ebp).
void __cdecl LegoRR::LegoObject_Flocks_UpdateDestroying(real32* pElapsed)
{
	FlocksDestroyItem* prev = nullptr;
	FlocksDestroyItem* next;
	FlocksDestroyItem* item = objectGlobs.s_FlocksDestroy_c640;
	while (item != nullptr) {
		Flocks_CallbackForAllSubdata(item->flocks, (FlocksCallback)Flocks_Callback_SubdataMoveTowardGoal, pElapsed);

		FlocksOrientationAnimData_14 data;
		data.elapsed = *pElapsed;
		data.height = item->height;
		data.smooth = (item->sflags1 >> 23) & 1;          // STATS1_FLOCKS_SMOOTH
		data.onGround = (item->sflags1 >> 26) & 1;        // STATS1_FLOCKS_ONGROUND
		data.animateByPitch = (item->sflags1 >> 28) & 1;  // STATS1_FLOCKS_ANIMATEBYPITCH
		Flocks_CallbackForAllSubdata(item->flocks, (FlocksCallback)LegoObject_Flocks_Callback_SubdataOrientationAnim, &data);

		if (Flocks_CompareAllVecs_0_c(item->flocks)) {
			next = item;
			item = item->next;
			if (prev != nullptr)
				prev->next = item;
			else
				objectGlobs.s_FlocksDestroy_c640 = item;
			LegoObject_Flocks_Free(next->flocks);
			Gods98::Mem_Free(next);
			next = item;
		}
		else {
			prev = item;
			next = item->next;
		}
		item = next;
	}
}

// <LegoRR.exe: address not established>

// <LegoRR.exe @0044bfd0>
/// Finish a rock monster's crumble animation and run its death side effects.
bool32 __cdecl LegoRR::LegoObject_FinishRockMonsterCrumble(LegoObject* liveObj)
{
	if (liveObj->animTime > 0.0f) {
		liveObj->flags1 &= ~LIVEOBJ1_CRUMBLING;
		LegoObject_GenerateTinyRMs(liveObj);
		LegoObject_DropStolenCrystals(liveObj);
		liveObj->flags3 |= LIVEOBJ3_REMOVING;
		RewardQuota_RockMonsterDestroyed();
		return true;
	}
	return false;
}

bool32 __cdecl LegoRR::LegoObject_Freeze(LegoObject* liveObj, real32 freezerTime)
{
	if (!(liveObj->flags2 & LIVEOBJ2_FROZEN) && liveObj->type == LegoObject_RockMonster) {
		liveObj->flags2 |= LIVEOBJ2_FROZEN;
		liveObj->freezeTimer = freezerTime * STANDARD_FRAMERATE;

		Vector3F wPos;
		LegoObject_GetPosition(liveObj, &wPos.x, &wPos.y);
		real32 heading = LegoObject_GetHeading(liveObj);
		
		LegoObject* iceCubeObj = LegoObject_CreateInWorld(legoGlobs.contIceCube, LegoObject_IceCube, (LegoObject_ID)0, 0, wPos.x, wPos.y, heading);
		Gods98::Container_SetActivity(iceCubeObj->other, "Start");
		Gods98::Container_SetAnimationTime(iceCubeObj->other, 0.0f);
		iceCubeObj->flags1 |= LIVEOBJ1_EXPANDING;

		liveObj->freezeObject = iceCubeObj;
		iceCubeObj->freezeObject = liveObj;

		return true;
	}
	return false;
}

// <LegoRR.exe: no separate copy>
/// End the ice-cube effect after the frozen object's timer expires.
void __cdecl LegoRR::LegoObject_ExpireFreeze(LegoObject* liveObj)
{
	if ((liveObj->freezeObject->flags1 & LIVEOBJ1_TELEPORTINGDOWN) == LIVEOBJ1_NONE) {
		liveObj->freezeObject->health = 100.0f;
		liveObj->freezeObject->flags3 |= LIVEOBJ3_REMOVING;
	}
}

// <LegoRR.exe @0044c150>
/// Interrupt a pushable unit's current task and store the knockback vector.
bool32 __cdecl LegoRR::LegoObject_Push(LegoObject* liveObj, const Point2F* pushVec2D, real32 pushDist)
{
	if (liveObj->type != LegoObject_MiniFigure && liveObj->type != LegoObject_RockMonster &&
		liveObj->type != LegoObject_Vehicle)
	{
		return false;
	}
	LegoObject_Interrupt(liveObj, false, true);
	liveObj->pushingVec2D = *pushVec2D;
	liveObj->pushingDist = pushDist;
	liveObj->flags2 |= LIVEOBJ2_PUSHED;
	return true;
}

// <LegoRR.exe @0044c1b0>
/// Move a pushed object along its knockback vector. If the destination block is
/// impassable or occupied, snap the push to the nearest axis and try once more;
/// if that also fails, the push ends. The push also ends when its distance runs out.

void __cdecl LegoRR::LegoObject_UpdatePushing(LegoObject* liveObj, real32 elapsed)
{
	// Stock form (0x0044c1b0): no moved flag (SetPositionAndHeading in both success branches, tail-merged), Gods98
	// 2D helpers for step/length, block coords as a Point2I. The normalise is spelled out on a local pointer with a
	// volatile read of x (stock multiplies a fresh x load by the stored inverse and keeps the inverse for y).
	Point2F newPos;
	Point2F step;
	Point2I blockPos;

	LegoObject_GetPosition(liveObj, &newPos.x, &newPos.y);
	Gods98::Maths_Vector2DScale(&step, &liveObj->pushingVec2D, elapsed);
	Gods98::Maths_Vector2DAdd(&newPos, &step, &newPos);
	Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), newPos.x, newPos.y, &blockPos.x, &blockPos.y);
	if (Lego_GetCrossTerrainType(liveObj, blockPos.x, blockPos.y, blockPos.x, blockPos.y, true) &&
		!LegoObject_FindCollision(liveObj, &newPos, 0.0f, false))
	{
		LegoObject_SetPositionAndHeading(liveObj, newPos.x, newPos.y, 0.0f, false);
	}
	else {
		const real32 length = Gods98::Maths_Vector2DModulus(&liveObj->pushingVec2D);
		{
			Point2F* r = &liveObj->pushingVec2D;
			real32 f = 1.0f / Gods98::Maths_Vector2DModulus(r);
			r->x = *(volatile real32*)&r->x * f;
			r->y = r->y * f;
		}
		if (liveObj->pushingVec2D.x > 0.5f)       { liveObj->pushingVec2D.x = 1.0f;  liveObj->pushingVec2D.y = 0.0f; }
		else if (liveObj->pushingVec2D.x < -0.5f) { liveObj->pushingVec2D.x = -1.0f; liveObj->pushingVec2D.y = 0.0f; }
		else if (liveObj->pushingVec2D.y > 0.5f)  { liveObj->pushingVec2D.x = 0.0f;  liveObj->pushingVec2D.y = 1.0f; }
		else if (liveObj->pushingVec2D.y < -0.5f) { liveObj->pushingVec2D.x = 0.0f;  liveObj->pushingVec2D.y = -1.0f; }
		Gods98::Maths_Vector2DScale(&liveObj->pushingVec2D, &liveObj->pushingVec2D, length);

		LegoObject_GetPosition(liveObj, &newPos.x, &newPos.y);
		Gods98::Maths_Vector2DScale(&step, &liveObj->pushingVec2D, elapsed);
		Gods98::Maths_Vector2DAdd(&newPos, &step, &newPos);
		Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), newPos.x, newPos.y, &blockPos.x, &blockPos.y);
		if (Lego_GetCrossTerrainType(liveObj, blockPos.x, blockPos.y, blockPos.x, blockPos.y, true) &&
			!LegoObject_FindCollision(liveObj, &newPos, 0.0f, false))
		{
			LegoObject_SetPositionAndHeading(liveObj, newPos.x, newPos.y, 0.0f, false);
		}
		else {
			liveObj->flags2 &= ~LIVEOBJ2_PUSHED;
		}
	}

	if (liveObj->pushingDist <= 0.0f) {
		liveObj->flags2 &= ~LIVEOBJ2_PUSHED;
	}
	/// NOTE: The distance is reduced by this frame's step even when the object did not move.
	liveObj->pushingDist -= Gods98::Maths_Vector2DModulus(&step);
}

// <LegoRR.exe @0044c4a0>
/// Enter laser-tracker mode on a valid double-select and return to the main
/// interface regardless of whether the object qualifies.
void __cdecl LegoRR::LegoObject_TryEnterLaserTrackerMode(LegoObject* liveObj)
{
	if ((liveObj->flags4 & LIVEOBJ4_DOUBLESELECTREADY) != LIVEOBJ4_NONE &&
		(StatsObject_GetStatsFlags2(liveObj) & STATS2_CANDOUBLESELECT) != STATS2_NONE)
	{
		const StatsFlags1 statsFlags1 = StatsObject_GetStatsFlags1(liveObj);
		if ((statsFlags1 & STATS1_CANBEDRIVEN) == STATS1_NONE || liveObj->driveObject != nullptr) {
			legoGlobs.flags1 |= GAME1_LASERTRACKER;
			liveObj->flags4 |= LIVEOBJ4_LASERTRACKERMODE;
		}
	}
	Interface_BackToMain();
}

// <LegoRR.exe @0044c500>
/// Clear both the per-object tracker flag and global mode state.
bool32 __cdecl LegoRR::LegoObject_Callback_ExitLaserTrackerMode(LegoObject* liveObj, void* unused)
{
	if ((liveObj->flags4 & LIVEOBJ4_LASERTRACKERMODE) != LIVEOBJ4_NONE)
		legoGlobs.flags1 &= ~GAME1_LASERTRACKER;
	liveObj->flags4 &= ~LIVEOBJ4_LASERTRACKERMODE;
	return false;
}

// <LegoRR.exe @0044c530>
/// Tracker-side mini-figure beam check, equivalent to the earlier equipment
/// predicate but routed through the selected weapon enum.
bool32 __cdecl LegoRR::LegoObject_MiniFigureHasBeamEquipped2(LegoObject* liveObj)
{
	return liveObj->type == LegoObject_MiniFigure &&
		LegoObject_GetEquippedBeam(liveObj) != Weapon_KnownType_None;
}

// <LegoRR.exe @0044c550>

void __cdecl LegoRR::LegoObject_CameraCycleUnits(void)
{
	// Cycle-able units have now been validated since level-start (once the function exits).
	objectGlobs.flags |= LegoObject_GlobFlags::OBJECT_GLOB_FLAG_CYCLEUNITS;

	bool32 noBuildings;

	if (!LegoObject_RunThroughListsSkipUpgradeParts(LegoObject_Callback_CameraCycleFindUnit, nullptr)) {
		if (objectGlobs.cycleBuildingCount == 0) {
			noBuildings = true;
			if (!LegoObject_RunThroughListsSkipUpgradeParts(LegoObject_Callback_CameraCycleFindUnit, &noBuildings) &&
				objectGlobs.cycleUnitCount != 0)
			{
				objectGlobs.cycleUnitCount = 0;
				objectGlobs.cycleBuildingCount = 0;
				LegoObject_RunThroughListsSkipUpgradeParts(LegoObject_Callback_CameraCycleFindUnit, &noBuildings);
				return;
			}
		}
		else {
			objectGlobs.cycleUnitCount = 0;
			objectGlobs.cycleBuildingCount = 0;
			LegoObject_RunThroughListsSkipUpgradeParts(LegoObject_Callback_CameraCycleFindUnit, nullptr);
		}
	}

}

// <LegoRR.exe @0044c5f0>

bool32 __cdecl LegoRR::LegoObject_Callback_CameraCycleFindUnit(LegoObject* liveObj, OPTIONAL void* pNoBuildings)
{
	Vector3F worldMousePos;
	bool32 noBuildings = false;
	uint32 i;

	if (pNoBuildings != nullptr) {
		noBuildings = *(bool32*)pNoBuildings;
	}

	if (noBuildings != 0) {
		if (liveObj->type != LegoObject_MiniFigure) return false;
	}
	else if (liveObj->type != LegoObject_Building) {
		return false;
	}

	for (i = 0; i < objectGlobs.cycleUnitCount; i++) {
		if (objectGlobs.cycleUnits[i] == liveObj) {
			return false;
		}
	}

	if (objectGlobs.cycleUnitCount < 0x100) {
		objectGlobs.cycleUnits[objectGlobs.cycleUnitCount] = liveObj;
		objectGlobs.cycleUnitCount = objectGlobs.cycleUnitCount + 1;
		if (liveObj->type == LegoObject_Building) {
			objectGlobs.cycleBuildingCount = objectGlobs.cycleBuildingCount + 1;
		}
		Lego_Goto(liveObj, nullptr, false);
		if (Map3D_GetIntersections(legoGlobs.currLevel->map, legoGlobs.viewMain,
								   Gods98::INPUT.msx, Gods98::INPUT.msy,
								   (uint32*)&pNoBuildings, (uint32*)&liveObj, &worldMousePos))
		{
			Gods98::Container_SetPosition(legoGlobs.rootLight, nullptr,
										  worldMousePos.x, worldMousePos.y, worldMousePos.z - 250.0f);
			return true;
		}
	}
	else {
		objectGlobs.cycleUnitCount = 0;
		objectGlobs.cycleBuildingCount = 0;
	}
	return true;
}

#pragma endregion

VC5_SYMPAD_Y(42, 8998);
