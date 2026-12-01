// Messages.cpp : 
//

#include "../Gods98/Errors.h"
#include "../Gods98/Maths.h"
#include "../Gods98/Memory.h"
#include "../Gods98/Utils.h"
#include "../Gods98/Input.h"

#include "SFX.h"
#include "Interface.h"
#include "AITask.h"
#include "LegoObject.h"
#include "Stats.h"
#include "Construction.h"
#include "ElectricFence.h"
#include "Lego.h"

#include "PTL.h"
#include "Message.h"


/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @004eaf20>
Message_Globs messageGlobs;
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

using namespace Gods98;

// <LegoRR.exe @00451cd0>
void __cdecl LegoRR::Message_Initialise(void)
{
    Message_RegisterName(Message_Null);
    Message_RegisterName(Message_Select);
    Message_RegisterName(Message_Selected);
    Message_RegisterName(Message_ClearSelection);
    Message_RegisterName(Message_Deselect);
    Message_RegisterName(Message_Goto);
    Message_RegisterName(Message_RockMonsterGoto);
    Message_RegisterName(Message_RockMonsterGotoComplete);
    Message_RegisterName(Message_UserGoto);
    Message_RegisterName(Message_FirstPerson);
    Message_RegisterName(Message_TrackObject);
    Message_RegisterName(Message_TopView);
    Message_RegisterName(Message_PlaySample);
    Message_RegisterName(Message_Dig);
    Message_RegisterName(Message_DigComplete);
    Message_RegisterName(Message_Repair);
    Message_RegisterName(Message_RepairComplete);
    Message_RegisterName(Message_Reinforce);
    Message_RegisterName(Message_ReinforceComplete);
    Message_RegisterName(Message_RockFall);
    Message_RegisterName(Message_RockFallComplete);
    Message_RegisterName(Message_GenerateCrystal);
    Message_RegisterName(Message_GenerateCrystalComplete);
    Message_RegisterName(Message_CollectCrystal);
    Message_RegisterName(Message_CollectCrystalComplete);
    Message_RegisterName(Message_CrystalToRefinery);
    Message_RegisterName(Message_CrystalToRefineryComplete);
    Message_RegisterName(Message_GenerateOre);
    Message_RegisterName(Message_GenerateOreComplete);
    Message_RegisterName(Message_CollectOre);
    Message_RegisterName(Message_CollectOreComplete);
    Message_RegisterName(Message_Clear);
    Message_RegisterName(Message_ClearComplete);
    Message_RegisterName(Message_ClearFallIn);
    Message_RegisterName(Message_ClearFallInComplete);
    Message_RegisterName(Message_GenerateRockMonster);
    Message_RegisterName(Message_GenerateRockMonsterComplete);
    Message_RegisterName(Message_GatherRock);
    Message_RegisterName(Message_GatherRockComplete);
    Message_RegisterName(Message_PickRandomFloor);
    Message_RegisterName(Message_PickRandomFloorComplete);
    Message_RegisterName(Message_AttackBuilding);
    Message_RegisterName(Message_AttackBuildingComplete);
    Message_RegisterName(Message_GetIn);
    Message_RegisterName(Message_ManSelectedAndMonsterClicked);
    Message_RegisterName(Message_FollowAttack);
    Message_RegisterName(Message_CollectTool);
    Message_RegisterName(Message_ReduceSelection);
    Message_RegisterName(Message_BuildPath);
    Message_RegisterName(Message_BuildPathComplete);
    Message_RegisterName(Message_Train);
    Message_RegisterName(Message_TrainComplete);
    Message_RegisterName(Message_GenerateCrystalAndOre);
    Message_RegisterName(Message_GenerateCrystalAndOreComplete);
    Message_RegisterName(Message_GenerateFromCryOre);
    Message_RegisterName(Message_GenerateFromCryOreComplete);
    Message_RegisterName(Message_Upgrade);
    Message_RegisterName(Message_UpgradeComplete);
    Message_RegisterName(Message_ClearBuilding);
    Message_RegisterName(Message_ClearBuildingComplete);
    Message_RegisterName(Message_ClearInitial);
    Message_RegisterName(Message_ClearInitialComplete);
    Message_RegisterName(Message_ClearRemovePath);
    Message_RegisterName(Message_ClearRemovePathComplete);
    Message_RegisterName(Message_Debug_DestroyAll);
}

// <LegoRR.exe @00451f60>
void __cdecl LegoRR::Message_RemoveEventsWithObject(LegoObject* deadObj)
{
	/// FIXME: Should we also be checking events at (1 - ab)???
	// Stock shape: eventAB is re-read at each use, the compare goes through a pointer to the event,
	// and the copy indexes the list again.
	uint32 count = messageGlobs.eventCounts[messageGlobs.eventAB];
	for (uint32 i = 0; i < count; i++) {
		Message_Event* event = &messageGlobs.eventLists[messageGlobs.eventAB][i];
		/// FIXME: We should also be checking message types that use argument2 as an object!!!
		if (deadObj == event->argumentObj) {

			// Replace this removed message with the message at the end of the list.
			count--;
			messageGlobs.eventLists[messageGlobs.eventAB][i] = messageGlobs.eventLists[messageGlobs.eventAB][count];
			messageGlobs.eventCounts[messageGlobs.eventAB] = count;
		}
	}
}

// <LegoRR.exe @00452010>

void __cdecl LegoRR::Message_RegisterHotKeyEvent(Gods98::Keys key, Message_Type messageType, LegoObject* argument1Obj, Message_Argument argument2, OPTIONAL const Point2I* blockPos)
{
	uint32 index;
	Message_Event* ev;
	
	messageGlobs.hotKeyKeyList[messageGlobs.hotKeyCount] = key;
	index = messageGlobs.hotKeyCount;
	ev = &messageGlobs.hotKeyEventList[index];
	ev->type = messageType;
	ev->argumentObj = argument1Obj;
	ev->argument2 = argument2;
	if (blockPos != nullptr) {
		ev->blockPos.x = blockPos->x;
		ev->blockPos.y = blockPos->y;
	}
	messageGlobs.hotKeyCount = messageGlobs.hotKeyCount + 1;
}

// <LegoRR.exe @00452060>
void __cdecl LegoRR::Message_PostEvent(Message_Type messageType, LegoObject* argument1Obj, Message_Argument argument2, OPTIONAL const Point2I* blockPos)
{
	const uint32 index = messageGlobs.eventCounts[messageGlobs.eventAB];
	if (index < MESSAGE_MAXEVENTS) {
		Message_Event* message = &messageGlobs.eventLists[messageGlobs.eventAB][index];
		messageGlobs.eventCounts[messageGlobs.eventAB] = index + 1;

		std::memset(message, 0, sizeof(Message_Event));

		message->type = messageType;
		message->argumentObj = argument1Obj;
		message->argument2 = argument2;
		if (blockPos) {
			message->blockPos = *blockPos;
		}
	}
}

// <LegoRR.exe @004520d0>

void __cdecl LegoRR::Message_Update(void)
{
	if (!(legoGlobs.flags1 & GAME1_FREEZEINTERFACE)) {
		for (uint32 i = 0; i < messageGlobs.hotKeyCount; i++) {
			if (Gods98::INPUT.Key_Map[messageGlobs.hotKeyKeyList[i]]) {
				Message_Event* message = &messageGlobs.hotKeyEventList[i];
				Message_PostEvent(message->type, message->argumentObj, message->argument2, &message->blockPos);
			}
		}
	}

	for (uint32 i = 0; i < messageGlobs.eventCounts[messageGlobs.eventAB]; i++) {
		PTL_TranslateEvent(&messageGlobs.eventLists[messageGlobs.eventAB][i]);
	}

	const uint32 count = messageGlobs.eventCounts[messageGlobs.eventAB];
	Message_Event* list = messageGlobs.eventLists[messageGlobs.eventAB];
	messageGlobs.eventCounts[messageGlobs.eventAB] = 0;
	messageGlobs.eventAB = !messageGlobs.eventAB;
	messageGlobs.eventCounts[messageGlobs.eventAB] = 0;

	for (uint32 i = 0; i < count; i++) {
		const Message_Event* message = &list[i];

		switch (message->type) {
		case Message_ClearSelection: //0x3:
			Message_ClearSelectedUnits();
			break;
		case Message_Select: //0x1:
			Message_SelectObject(message->argumentObj, message->argument2.boolean);
			break;
		case Message_Deselect: //0x4:
			Message_DeselectObject(message->argumentObj);
			break;
		case Message_UserGoto: //0x8:
			AITask_QueueGotoBlock_Group(messageGlobs.selectedUnitList, messageGlobs.selectedUnitCount, &message->blockPos, message->argument2.boolean);
			break;
		case Message_Goto: //0x5:
			AITask_Game_PTL_GotoOrRMGoto(message->argumentObj, &message->blockPos, message->argument2.aiTask);
			break;
		case Message_RockMonsterGoto: //0x6:
			AITask_Game_PTL_GotoOrRMGoto(message->argumentObj, &message->blockPos, message->argument2.aiTask);
			break;
		case Message_FirstPerson: //0x9:
			Message_EnterFirstPersonView(message->argument2.uinteger);
			break;
		case Message_TrackObject: //0xa:
			if (messageGlobs.selectedUnitCount != 0) {
				Lego_TrackObjectInRadar(messageGlobs.selectedUnitList[0]);
			}
			break;
		case Message_TopView: //0xb:
			Lego_SetViewMode(ViewMode_Top, nullptr, 0);
			break;
		case Message_PlaySample: //0xc:
			SFX_Random_PlaySoundNormal(message->argument2.sfxID, false);
			break;
		case Message_RockFall: //0x13:
			Lego_PTL_RockFall(message->blockPos.x, message->blockPos.y,
							  (Direction)(message->argument2.uinteger & 0xffff),
							  (bool32)(message->argument2.uinteger >> 16));
			//				  (Direction)LOWORD(message->argument2),
			//				  (bool32)   HIWORD(message->argument2));
			break;
		case Message_CollectCrystal: //0x17:
			AITask_DoCollect(message->argumentObj, 0.0f);
			break;
		case Message_CollectOre: //0x1d:
			AITask_DoCollect(message->argumentObj, 0.0f);
			break;
		case Message_GenerateCrystal: //0x15:
			Level_GenerateCrystal(&message->blockPos, 0, nullptr, true);
			break;
		case Message_GenerateOre: //0x1b:
			Level_GenerateOre(&message->blockPos, 0, nullptr, true);
			break;
		case Message_GenerateCrystalAndOre: //0x34:
			LegoObject_PTL_GenerateCrystalsAndOre(&message->blockPos, 0);
			break;
		case Message_GenerateFromCryOre: //0x36:
			LegoObject_PTL_GenerateFromCryOre(&message->blockPos);
			break;
		case Message_CrystalToRefinery: //0x19:
			AITask_QueueDepositInObject(message->argumentObj, message->argument2.object);
			break;
		case Message_GenerateRockMonster: //0x1f:
			LegoObject_TryGenerateRMonsterAtRandomBlock();
			break;
		case Message_GatherRock: //0x21:
			LegoObject_PTL_GatherRock(message->argumentObj);
			break;
		case Message_PickRandomFloor: //0x23:
			Message_PickRandomFloorBlock(message->argumentObj);
			break;
		case Message_AttackBuilding: //0x25:
			LegoObject_PTL_AttackBuilding(message->argumentObj, message->argument2.object);
			break;
		case Message_FollowAttack: //0x2b:
			AITask_Game_PTL_FollowAttack(message->argumentObj, message->argument2.object);
			break;
		case Message_ReduceSelection: //0x2d:
			Message_ReduceSelectedUnits();
			break;
		case Message_Debug_DestroyAll: //0x40:
			Message_Debug_DestroySelectedUnits();
			break;
		}
	}
}

// <LegoRR.exe @00452430>

void __cdecl LegoRR::Message_PickRandomFloorBlock(LegoObject* liveObj)
{
	const uint32 blockWidth  = LegoRR::noinline(Lego_GetMap)()->blockWidth;
	const uint32 blockHeight = LegoRR::noinline(Lego_GetMap)()->blockHeight;

	/// OLD: Brute force method, with max of 1000 attempts at finding a valid floor block.
	bool32 success = false;
	Point2I blockPos;

	for (uint32 i = 0; i < 1000; i++) {
		blockPos.x = (sint32)Gods98::Maths_Rand() % (sint32)blockWidth;
		blockPos.y = (sint32)Gods98::Maths_Rand() % (sint32)blockHeight;

		if (Level_Block_IsGround(blockPos.x, blockPos.y)) {
			success = true;
			break;
		}
	}
	if (success) {
		((void (__cdecl*)(Message_Type, LegoObject*, uint32, const Point2I*))Message_PostEvent)(Message_PickRandomFloorComplete, liveObj, 0, &blockPos);
	}
}

// <LegoRR.exe @004524b0>
void __cdecl LegoRR::Message_RemoveObjectReference(LegoObject* deadObj)
{
	Message_RemoveEventsWithObject(deadObj);
	Message_DeselectObject(deadObj);

	// Kick the player out of FP view if needed.
	if (legoGlobs.objectFP == deadObj) {
		Lego_SetViewMode(ViewMode_Top, nullptr, 0);
		legoGlobs.objectFP = nullptr;
	}

	// Stop the radar from tracking this object.
	if (legoGlobs.cameraTrack->trackObj == deadObj) {
		legoGlobs.cameraTrack->trackObj = nullptr;

		// Is this setting a last-known/final position?
		LegoObject_GetPosition(deadObj, &legoGlobs.radarCenter.x, &legoGlobs.radarCenter.y);
		
		legoGlobs.flags1 |= GAME1_RADAR_TRACKOBJECTLOST; // Signal lost flag? (radar feature only found in beta)
	}
}

// Allocates and outputs a copied list of all currently selected units.
// <LegoRR.exe @00452520>
bool32 __cdecl LegoRR::Message_CopySelectedUnits(OUT LegoObject*** unitsList, OUT uint32* unitsCount)
{
    if (messageGlobs.selectedUnitCount != 0) {
        *unitsCount = messageGlobs.selectedUnitCount;
        *unitsList = (LegoObject**)Gods98::Mem_Alloc(messageGlobs.selectedUnitCount * sizeof(LegoObject*));
        std::memcpy(*unitsList, messageGlobs.selectedUnitList, *unitsCount * sizeof(LegoObject*));
        return true;
    }
    return false;
}

// <LegoRR.exe @00452580>
LegoRR::LegoObject** __cdecl LegoRR::Message_GetSelectedUnits2(OPTIONAL OUT uint32* count)
{
    if (messageGlobs.selectedUnitCount != 0) {
        if (count != nullptr) {
            *count = messageGlobs.selectedUnitCount;
        }
        return messageGlobs.selectedUnitList;
    }
    if (count != nullptr) {
        *count = 0;
    }
    return nullptr;
}

// <LegoRR.exe @004525b0>
bool32 __cdecl LegoRR::Message_AnyUnitSelected(void)
{
    return (messageGlobs.selectedUnitCount != 0);
}

// <LegoRR.exe @004525c0>
LegoRR::LegoObject* __cdecl LegoRR::Message_GetPrimarySelectedUnit(void)
{
    if (messageGlobs.selectedUnitCount != 0)
        return messageGlobs.selectedUnitList[0];
    else
        return nullptr;
}

// <LegoRR.exe @004525e0>
LegoRR::LegoObject** __cdecl LegoRR::Message_GetSelectedUnits(void)
{
    return messageGlobs.selectedUnitList;
}

// <LegoRR.exe @004525f0>
uint32 __cdecl LegoRR::Message_GetNumSelectedUnits(void)
{
    return messageGlobs.selectedUnitCount;
}

// <LegoRR.exe @00452600>
void __cdecl LegoRR::Message_CleanupSelectedUnitsCount(void)
{
    messageGlobs.selectedUnitCount = 0;
}

// <LegoRR.exe @00452610>
bool32 __cdecl LegoRR::Message_IsUnitSelected(LegoObject* liveObj, OPTIONAL OUT uint32* index)
{
	// These two checks are slightly different, the first doesn't care about the selected flag,
	//  the other doesn't care about appearing in the list.
	// During normal circumstances, there shouldn't ever be a discrepancy.
	if (index != nullptr) {
		return Message_FindIndexOfObject(messageGlobs.selectedUnitList, messageGlobs.selectedUnitCount, liveObj, index);
	}
	return (liveObj->flags3 & LIVEOBJ3_SELECTED);
}

// <LegoRR.exe @00452650>
bool32 __cdecl LegoRR::Message_FindIndexOfObject(LegoObject** objsTable, uint32 objsCount, LegoObject* thisObj, OPTIONAL OUT uint32* index)
{
    uint32 i = 0;
    for (uint32 i = 0; i < objsCount; i++) {
        if (objsTable[i] == thisObj) {
            if (index) *index = i;
            return true;
        }
    }
    return false;
}

// <LegoRR.exe @00452690>
bool32 __cdecl LegoRR::Message_IsObjectDoubleSelectable(LegoObject* liveObj)
{
	// The double select flag is set during the clear selection operation. That's why we're using an || operator here.
	return Message_IsUnitSelected(liveObj, nullptr) || (liveObj->flags4 & LIVEOBJ4_DOUBLESELECTREADY);
}

// <LegoRR.exe: no separate copy>
bool32 __cdecl LegoRR::Message_SelectObject(LegoObject* liveObj, bool32 noDoubleSelect)
{
	return Message_SelectObject2(liveObj, noDoubleSelect, true);
}

// <LegoRR.exe @004526e0>
bool32 __cdecl LegoRR::Message_SelectObject2(LegoObject* liveObj, bool32 noDoubleSelect, bool32 interrupt) // actually shouldFaceCamera
{
	// An object being carried can't be selected.
	if (liveObj->carryingThisObject != nullptr) {
		liveObj = liveObj->carryingThisObject;
	}

	if (Message_IsObjectSelectable(liveObj)) {
		if (!noDoubleSelect) { // allowDoubleSelect
			if (Message_IsObjectDoubleSelectable(liveObj)) {
				LegoObject_TryEnterLaserTrackerMode(liveObj);
				return false; // Units in laser tracker mode are not considered selected.
			}
		}

		if (!Message_IsUnitSelected(liveObj, nullptr) && messageGlobs.selectedUnitCount < LEGO_MAXMULTISELECT) {
			LegoObject_RunThroughListsSkipUpgradeParts(LegoObject_Callback_ExitLaserTrackerMode, nullptr);

			messageGlobs.selectedUnitList[messageGlobs.selectedUnitCount] = liveObj;
			messageGlobs.selectedUnitCount++;

			liveObj->flags3 |= LIVEOBJ3_SELECTED;

			if (liveObj->type != LegoObject_Building &&
				!(liveObj->flags1 & (LIVEOBJ1_STORING|LIVEOBJ1_SLIPPING|LIVEOBJ1_RESTING)) &&
				!(liveObj->flags2 & LIVEOBJ2_GETTINGUP))
			{
				LegoObject_Route_End(liveObj, false);
				AITask_LiveObject_DropCarriedDeliveryTasks(liveObj);

				if (liveObj->type == LegoObject_MiniFigure && interrupt) {
					Vector3F cameraDir;
					Gods98::Container_GetOrientation(legoGlobs.cameraMain->cont4, nullptr, &cameraDir, nullptr);
					Point2F faceTowardsDir;
					faceTowardsDir.x = -cameraDir.x;
					faceTowardsDir.y = -cameraDir.y;

					LegoObject_Interrupt(liveObj, false, false);
					LegoObject_FaceTowardsCamera(liveObj, &faceTowardsDir);
				}
			}

			if (liveObj->flags3 & LIVEOBJ3_CANYESSIR) {
				StatsFlags1 sflags1 = StatsObject_GetStatsFlags1(liveObj);

				if (!(sflags1 & STATS1_CANBEDRIVEN) || liveObj->driveObject != nullptr) {
					Container* cont = LegoObject_GetActivityContainer(liveObj);
					SFX_Random_PlaySound3DOnContainer(cont, SFX_YesSir, false, true, nullptr);
					return true;
				}
			}
		}
	}
	return false;
}

// <LegoRR.exe @00452870>

bool32 __cdecl LegoRR::Message_IsObjectSelectable(LegoObject* liveObj)
{
	if ((liveObj->flags3 & LIVEOBJ3_CANSELECT) &&
		LegoObject_IsActive(liveObj, true) &&
		!(liveObj->flags2 & (LIVEOBJ2_THROWN|LIVEOBJ2_DRIVING)) &&
		!(liveObj->flags1 & (LIVEOBJ1_SLIPPING|LIVEOBJ1_RESTING)) &&
		(liveObj->type != LegoObject_Vehicle || !(liveObj->flags1 & LIVEOBJ1_CLEARING)))
	{
		return true;
	}
	return false;
}

#if true
// <LegoRR.exe @004528c0>

void __cdecl LegoRR::Message_ReduceSelectedUnits(void)
{
	bool32 hasMiniFigure = false;
	bool32 hasLand = false;
	bool32 hasUnmanned = false;
	bool32 hasWater = false;
	bool32 hasBuilding = false;
	bool32 hasFence = false;
	bool32 hasMain = false;

	for (uint32 i = 0; i < messageGlobs.selectedUnitCount; i++) {
		LegoObject* unit = messageGlobs.selectedUnitList[i];

		if (unit->type == LegoObject_MiniFigure && unit->driveObject == nullptr) {
			hasMiniFigure = true;
			break;
		}
		if (StatsObject_GetStatsFlags1(unit) & STATS1_CANBEDRIVEN) {
			if (unit->driveObject != nullptr) {
				if ((StatsObject_GetStatsFlags1(unit) & STATS1_CROSSLAND) || (unit->flags4 & LIVEOBJ4_DOCKOCCUPIED)) {
					hasLand = true;
				}
				else {
					hasWater = true;
				}
			}
			else {
				hasUnmanned = true;
			}
		}
		else if (unit->type == LegoObject_Vehicle) {
			if ((StatsObject_GetStatsFlags1(unit) & STATS1_CROSSLAND) || (unit->flags4 & LIVEOBJ4_DOCKOCCUPIED)) {
				hasLand = true;
			}
			else {
				hasWater = true;
			}
		}
		else if (unit->type == LegoObject_Building) {
			hasBuilding = true;
		}
		else if (unit->type == LegoObject_ElectricFence && (unit->flags2 & LIVEOBJ2_ACTIVEELECTRICFENCE)) {
			hasFence = true;
		}
	}

	if (hasMiniFigure) {
		Interface_OpenMenu(Interface_Menu_LegoMan, nullptr);
		hasWater = false;
		hasLand = false;
		hasUnmanned = false;
		hasBuilding = false;
		hasFence = false;
	}
	else if (hasLand) {
		Interface_OpenMenu(Interface_Menu_LandVehicle, nullptr);
		hasWater = false;
		hasUnmanned = false;
		hasBuilding = false;
		hasFence = false;
	}
	else if (hasWater) {
		Interface_OpenMenu(Interface_Menu_WaterVehicle, nullptr);
		hasUnmanned = false;
		hasBuilding = false;
		hasFence = false;
	}
	else if (hasUnmanned) {
		Interface_OpenMenu(Interface_Menu_UnmannedVehicle, nullptr);
		hasBuilding = false;
		hasFence = false;
	}
	else if (hasBuilding) {
		Interface_OpenMenu(Interface_Menu_Building, nullptr);
		hasFence = false;
	}
	else if (hasFence) {
		Interface_OpenMenu(Interface_Menu_ElectricFence, nullptr);
	}
	else {
		hasMain = true;
		Interface_OpenMenu(Interface_Menu_Main, nullptr);
	}

	for (uint32 i = 0; i < messageGlobs.selectedUnitCount; i++) {
		LegoObject* unit = messageGlobs.selectedUnitList[i];
		bool32 reduce = false;

		if (hasMiniFigure) {
			if (unit->type != LegoObject_MiniFigure || unit->driveObject != nullptr) goto doReduce;
		}
		if (hasLand) {
			if (StatsObject_GetStatsFlags1(unit) & STATS1_CANBEDRIVEN) {
				if (!(StatsObject_GetStatsFlags1(unit) & STATS1_CROSSLAND) && !(unit->flags4 & LIVEOBJ4_DOCKOCCUPIED)) reduce = true;
				if (unit->driveObject == nullptr) reduce = true;
			}
			else if (unit->type != LegoObject_Vehicle) reduce = true;
		}
		else if (hasWater) {
			if (StatsObject_GetStatsFlags1(unit) & STATS1_CANBEDRIVEN) {
				if ((StatsObject_GetStatsFlags1(unit) & STATS1_CROSSLAND) || (unit->flags4 & LIVEOBJ4_DOCKOCCUPIED)) reduce = true;
				if (unit->driveObject == nullptr) reduce = true;
			}
			else if (unit->type != LegoObject_Vehicle) reduce = true;
		}
		else if (hasUnmanned) {
			if (!(StatsObject_GetStatsFlags1(unit) & STATS1_CANBEDRIVEN)) reduce = true;
			else if (unit->driveObject != nullptr) reduce = true;
		}
		else {
			if (hasBuilding) {
				if (unit->type != LegoObject_Building) goto doReduce;
			}
			if (hasFence) {
				if (unit->type != LegoObject_ElectricFence || !(unit->flags2 & LIVEOBJ2_ACTIVEELECTRICFENCE)) reduce = true;
			}
		}
		goto check;
	doReduce:
		reduce = true;
	check:
		if (reduce || hasMain) {
			messageGlobs.selectedUnitList[i] = messageGlobs.selectedUnitList[--messageGlobs.selectedUnitCount];
			unit->flags3 &= ~LIVEOBJ3_SELECTED;
			i--;
		}
	}
}

#endif

#if true
// <LegoRR.exe @00452be0>
void __cdecl LegoRR::Message_ClearSelectedUnits(void)
{
	LegoObject **pUnit;
	uint32 i;
	
	i = 0;
	if (messageGlobs.selectedUnitCount > 0) {
		pUnit = messageGlobs.selectedUnitList;
		do {
			if (((*pUnit)->flags3 & LIVEOBJ3_SELECTED) != 0) {
				(*pUnit)->flags4 |= LIVEOBJ4_DOUBLESELECTREADY;
			}
			(*pUnit)->flags3 &= ~LIVEOBJ3_SELECTED;
			(*pUnit)->flags4 &= ~LIVEOBJ4_LASERTRACKERMODE;
			i = i + 1;
			pUnit = pUnit + 1;
		} while (i < messageGlobs.selectedUnitCount);
	}
	messageGlobs.selectedUnitCount = 0;
}
#endif

// <LegoRR.exe @00452c50>
bool32 __cdecl LegoRR::Message_DeselectObject(LegoObject* liveObj)
{
	if (messageGlobs.selectedUnitCount > 0) {
		uint32 index;
		if (Message_IsUnitSelected(liveObj, &index)) {
			if (index == 0) {
				Interface_OpenMenu(Interface_Menu_Main, nullptr);
			}

			messageGlobs.selectedUnitList[index] = messageGlobs.selectedUnitList[--messageGlobs.selectedUnitCount];

			liveObj->flags3 &= ~LIVEOBJ3_SELECTED;

			return true;
		}
	}
	return false;
}

// <LegoRR.exe @00452cc0>
uint32 __cdecl LegoRR::Message_Debug_DestroySelectedUnits(void)
{
	uint32 index;
	StatsFlags1 sflags1;
	LegoObject *driveObj;
	
	for (index = messageGlobs.selectedUnitCount; index > 0; index--) {
		sflags1 = StatsObject_GetStatsFlags1(messageGlobs.selectedUnitList[0]);
		if ((sflags1 & STATS1_CANBEDRIVEN) && (driveObj = messageGlobs.selectedUnitList[0]->driveObject, driveObj != nullptr)) {
			driveObj->flags2 &= ~LIVEOBJ2_DRIVING;
			messageGlobs.selectedUnitList[0]->driveObject->driveObject = nullptr;
		}
		
		if (messageGlobs.selectedUnitList[0]->type == LegoObject_Building) {
			Construction_RemoveBuildingObject(messageGlobs.selectedUnitList[0]);
		}
		else {
			if (messageGlobs.selectedUnitList[0]->type == LegoObject_ElectricFence) {
				ElectricFence_RemoveFence(messageGlobs.selectedUnitList[0]);
			}
			LegoObject_Remove(messageGlobs.selectedUnitList[0]);
		}
	}
	
	return messageGlobs.selectedUnitCount;
}

// <LegoRR.exe @00452d60>
bool32 __cdecl LegoRR::Message_EnterFirstPersonView(uint32 cameraFrame)
{
	// If already in an FP view (with a valid unit), then change which FP camera we're using.
	if (legoGlobs.objectFP != nullptr) {
		LegoObject* unit = legoGlobs.objectFP;

		if ((unit->flags3 & LIVEOBJ3_CANFIRSTPERSON) && (unit->type == LegoObject_MiniFigure || unit->driveObject != nullptr)) {
			Lego_SetViewMode(ViewMode_FP, unit, cameraFrame);
			return true;
		}
	}

	// Otherwise find the first selected unit that's a valid FP target.
	uint32 count = messageGlobs.selectedUnitCount;
	uint32 i = 0;
	if (count > 0) {
		do {
			LegoObject* unit = messageGlobs.selectedUnitList[i];

			if (unit->type == LegoObject_MiniFigure && unit->driveObject != nullptr) {
				unit = unit->driveObject;
			}
			if ((unit->flags3 & LIVEOBJ3_CANFIRSTPERSON) && (unit->type == LegoObject_MiniFigure || unit->driveObject != nullptr)) {
				Lego_SetViewMode(ViewMode_FP, unit, cameraFrame);
				return true;
			}
			
			i++;
		} while (i < count);
	}

	return false;
}

#pragma endregion

// Unused by every function on the disc (no name in the exe): the original's unused globals here.
namespace LegoRR
{
// <LegoRR.exe @004ff2a0>
__declspec(selectany) char unused_004ff2a0[1720] = { 0 };
}
