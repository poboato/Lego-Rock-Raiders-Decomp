// Construction.cpp : 
//

#include "../Gods98/Maths.h"
#include "../Gods98/Utils.h"

#include "Effects.h"
#include "Info.h"
#include "Interface.h"
#include "Message.h"
#include "AITask.h"
#include "LegoObject.h"
#include "Stats.h"
#include "ElectricFence.h"
#include "Lego.h"

#include "Construction.h"
// Counter compensation for this file's include spellings (VC5_SYMPAD, see common.h).
VC5_SYMPAD_Y(51, 0);

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @004b8a20>
Construction_Globs constructionGlobs;
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// Would have looked up the baseName in a list of up to 5 names, and returned the index (or buildingBaseCount on failure).
// No building bases are ever defined, so the function will always return 0 (aka buildingBaseCount).
// <LegoRR.exe @00408c80>
//#define Construction_GetBuildingBase ((uint32 (__cdecl* )(const char* baseName))0x00408bb0)

uint32 __cdecl LegoRR::Construction_GetBuildingBase(const char* baseName)
{
	for (uint32 i = 0; i < constructionGlobs.buildingBaseCount; i++) {

		if (std::strcmp(constructionGlobs.buildingBaseName[i], baseName) == 0)

			return i;
	}
	return constructionGlobs.buildingBaseCount; // Return count on failure.
}

// <LegoRR.exe @00408ce0>

void __cdecl LegoRR::Construction_Zone_PlaceResource(uint32 constructHandle, OPTIONAL LegoObject* placedObj)
{
	Construction_Zone* construct = Construction_Zone_FindByHandleOrAtBlock(nullptr, &constructHandle);
	if (construct != nullptr) {
		if (placedObj != nullptr) {
			placedObj->flags4 |= LIVEOBJ4_USEDBYCONSTRUCTION;
			construct->placedObjects[construct->placedCount2] = placedObj;
			construct->placedCount2++;
			construct->placedCount++;
		}

		if (construct->requestCount == construct->placedCount) {
			// Unused float field, may have been timer for construction delay.
			construct->float_28 = (STANDARD_FRAMERATE * 5.0f); // 5 seconds.
			construct->flags |= CONSTRUCTION_FLAG_READY;
		}
	}
	else {
		if (placedObj->type == LegoObject_PowerCrystal) {
			((void (__cdecl*)(Message_Type, LegoObject*, uint32, const Point2I*))Message_PostEvent)(Message_GenerateCrystalComplete, placedObj, 0, nullptr);
		}
		else {
			((void (__cdecl*)(Message_Type, LegoObject*, uint32, const Point2I*))Message_PostEvent)(Message_GenerateOreComplete, placedObj, 0, nullptr);
		}
	}
}

// <LegoRR.exe @00408d70>

bool32 __cdecl LegoRR::Construction_Zone_NeedsMoreOfResource(uint32 constructHandle, LegoObject_Type objType, LegoObject_ID objID)
{
	Construction_Zone* construct = Construction_Zone_FindByHandleOrAtBlock(nullptr, &constructHandle);
	if (construct != nullptr) {
		uint32 placed = Construction_Zone_CountOfResourcePlaced(construct, objType, objID);
		LegoObject_Type constructObjType = ((construct->flags & CONSTRUCTION_FLAG_LAYPATH) ? LegoObject_Path : LegoObject_Building);
		uint32 cost;
		if (objType == LegoObject_PowerCrystal) {
			cost = Stats_GetCostCrystal(constructObjType, construct->objID, 0);
		}
		else if (objType == LegoObject_Ore) {
			if (objID == LegoObject_ID_Ore) {
				cost = Stats_GetCostOre(constructObjType, construct->objID, 0);
			}
			else {
				cost = Stats_GetCostRefinedOre(constructObjType, construct->objID, 0);
			}
		}
		else {
			return true;
		}
		if (placed < cost) {
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @00408e10>
uint32 __cdecl LegoRR::Construction_Zone_CountOfResourcePlaced(Construction_Zone* construct, LegoObject_Type objType, LegoObject_ID objID)
{
	uint32 count = 0;
	for (uint32 i = 0; i < construct->placedCount; i++) {
		if (objType == construct->placedObjects[i]->type && objID == construct->placedObjects[i]->id) {
			count++;
		}
	}
	return count;
}

// <LegoRR.exe @00408e50>
void __cdecl LegoRR::Construction_Zone_RequestResource(const Point2I* originBlockPos, LegoObject_Type objType, LegoObject_ID objID, uint32 objLevel, uint32 count)
{
	Construction_Zone* construct = Construction_Zone_FindByHandleOrAtBlock(originBlockPos, nullptr);
	if (objType == LegoObject_Ore && objID == LegoObject_ID_ProcessedOre) {
		construct->flags |= CONSTRUCTION_FLAG_USESTUDS;
	}

	for (uint32 i = 0; i < count; i++) {
		construct->requestCount++;
		AITask_DoRequest_ObjectType(objType, objID, objLevel, originBlockPos,
									construct->handleValue, nullptr, false);
	}
}

// <LegoRR.exe @00408ec0>

void __cdecl LegoRR::Construction_Zone_RequestBarriers(const Point2I* originBlockPos, const Point2I* shapeBlocks, uint32 shapeCount)
{
	Construction_Zone* construct = Construction_Zone_FindByHandleOrAtBlock(originBlockPos, nullptr);

	const real32 topLeft = 8.8f / Map3D_BlockSize(noinline(Lego_GetMap)());
	const real32 bottomRight = 1.0f - topLeft;
	Point2I DIRECTIONS[DIRECTION__COUNT] = {
		{  0, -1 },
		{  1,  0 },
		{  0,  1 },
		{ -1,  0 },
	};
	Point2F BARRIER_OFFSETS[DIRECTION__COUNT] = {
		{ 0.5f, bottomRight },
		{ bottomRight, 0.5f },
		{ 0.5f,     topLeft },
		{     topLeft, 0.5f },
	};

	for (uint32 i = 0; i < shapeCount; i++) {
		const Point2I* curI = &shapeBlocks[i];
		const Point2I* nxtI = &shapeBlocks[i + 1];
		if ((i != (shapeCount - 1)) &&
			curI->x == nxtI->x &&
			curI->y == nxtI->y)
		{
			i++;
		}
		else {
			for (uint32 dir = 0; dir < DIRECTION__COUNT; dir++) {
				bool32 innerConnection = false;
				const sint32 bx = shapeBlocks[i].x + DIRECTIONS[dir].x;
				const sint32 by = shapeBlocks[i].y + DIRECTIONS[dir].y;

				for (uint32 j = 0; j < shapeCount; j++) {
					const Point2I* curJ = &shapeBlocks[j];
					const Point2I* nxtJ = &shapeBlocks[j + 1];
					if ((j != (shapeCount - 1)) &&
						curJ->x == nxtJ->x &&
						curJ->y == nxtJ->y)
					{
						j++;
					}
					else if (shapeBlocks[j].x == bx && shapeBlocks[j].y == by) {
						innerConnection = true;
					}
				}
				if (!innerConnection) {
					AITask_DoRequest_ObjectType(LegoObject_Barrier, (LegoObject_ID)0, 0,
												&shapeBlocks[i], construct->handleValue,
												&BARRIER_OFFSETS[dir], true);
					construct->requestCount++;
				}
			}
		}
	}
}

// <LegoRR.exe @004090a0>
bool32 __cdecl LegoRR::Construction_Zone_ExistsAtBlock(const Point2I* originBlockPos)
{
	return (Construction_Zone_FindByHandleOrAtBlock(originBlockPos, nullptr) != nullptr);
}

// <LegoRR.exe @004090c0>
LegoRR::Construction_Zone* __cdecl LegoRR::Construction_Zone_FindByHandleOrAtBlock(OPTIONAL const Point2I* originBlockPos, OPTIONAL const uint32* constructHandle)
{
	Construction_Zone* construct = constructionGlobs.constructList;
	for (; construct != nullptr; construct = construct->next) {

		if (originBlockPos != nullptr) {
			if (originBlockPos->x == construct->originBlockPos.x &&
				originBlockPos->y == construct->originBlockPos.y)
			{
				return construct;
			}
		}
		else if (constructHandle != nullptr) {
			if (*constructHandle == construct->handleValue) {
				return construct;
			}
		}
	}
	return nullptr;
}

// <LegoRR.exe @00409110>
void __cdecl LegoRR::Construction_Zone_CompletePath(const Point2I* originBlockPos)
{
	Construction_Zone* construct = Construction_Zone_FindByHandleOrAtBlock(originBlockPos, nullptr);
	if (construct != nullptr) {
		Interface_BackToMain_IfSelectedGroundOrConstruction_IsBlockPos(originBlockPos);
		Construction_Zone_ConsumePlacedResources(construct);
		Construction_Zone_Free(construct);
	}
}

// <LegoRR.exe @00409150>
void __cdecl LegoRR::Construction_Zone_CancelPath(const Point2I* originBlockPos)
{
	Construction_Zone* construct = Construction_Zone_FindByHandleOrAtBlock(originBlockPos, nullptr);

		Level_Block_SetLayedPath(originBlockPos, false);
	// Unreserve resource objects.

		// Unreserve resource objects and remove barriers.
		for (uint32 i = 0; i < construct->placedCount2; i++) {
			LegoObject* placedObj = construct->placedObjects[i];

				placedObj->flags4 &= ~LIVEOBJ4_USEDBYCONSTRUCTION;
				AITask_DoCollect(placedObj, 0.0f);
			}

		Interface_BackToMain_IfSelectedGroundOrConstruction_IsBlockPos(originBlockPos);
		AITask_Construction_CancelRequests(construct->handleValue, false, LegoObject_None, (LegoObject_ID)0);
		Construction_Zone_Free(construct);

}

// <LegoRR.exe @004091e0>
void __cdecl LegoRR::Construction_UpdateAll(real32 elapsedGame)
{
	Construction_Zone* next = nullptr;
	Construction_Zone* construct = constructionGlobs.constructList;
	for (; construct != nullptr; construct = next) {
		next = construct->next; // Store next here in-case we complete the construction during the loop.

		const Construction_ZoneFlags cflags = construct->flags;
		if ((cflags & CONSTRUCTION_FLAG_LAYPATH) && !(cflags & CONSTRUCTION_FLAG_REQUESTED)) {

			Construction_Zone_RequestPathResources(construct);
		}
		else if (cflags & CONSTRUCTION_FLAG_READY) {

			if (cflags & CONSTRUCTION_FLAG_LAYPATH) {
				// Ready a path construction zone.
				// Tell a unit to go and build the path, now that all resources have been placed.
				AITask_DoBuildPath_AtPosition(&construct->originBlockPos);
				// From here on out its the AI's job to handle completing the path.
				construct->flags &= ~CONSTRUCTION_FLAG_READY;
			}
			else if (Construction_Zone_NoForeignObjectsInside(construct)) {
				// Complete a building construction zone.
				Construction_Zone_ConsumePlacedResources(construct);
				Construction_Zone_CompleteBuilding(construct, true);
				Construction_Zone_Free(construct);
			}
		}
	}
}

// <LegoRR.exe @00409270>
bool32 __cdecl LegoRR::Construction_Zone_NoForeignObjectsInside(Construction_Zone* construct)
{
	return !LegoObject_RunThroughListsSkipUpgradeParts(Construction_Zone_ObjectCallback_IsForeignObjectInside, construct);
}

// <LegoRR.exe @00409290>
bool32 __cdecl LegoRR::Construction_Zone_ObjectCallback_IsForeignObjectInside(LegoObject* liveObj, void* pConstruct)
{
	Construction_Zone* construct = (Construction_Zone*)pConstruct;
	Point2I blockPos;
	uint32 i;

	LegoObject_GetBlockPos(liveObj, &blockPos.x, &blockPos.y);

	// Obstruction only happens in the origin block???
	if (construct->originBlockPos.x == blockPos.x && construct->originBlockPos.y == blockPos.y) {
		for (i = 0; i < construct->placedCount2; i++) {
			if (liveObj == construct->placedObjects[i]) break;
		}
		// Object is not tracked by construction, so it must be a foreign object.
		if (i == construct->placedCount2) return true;
	}
	return false;
}

// <LegoRR.exe @00409300>
bool32 __cdecl LegoRR::Construction_Zone_StartPath(const Point2I* originBlockPos)
{
	if (!Level_Block_IsPath(originBlockPos)) {
		Construction_Zone* construct = Construction_Zone_Create(originBlockPos);
		Level_Block_SetLayedPath(originBlockPos, true);
		construct->flags |= CONSTRUCTION_FLAG_LAYPATH;
		Interface_BackToMain_IfSelectedGroundOrConstruction_IsBlockPos(originBlockPos);
		return true;
	}
	return false;
}

// <LegoRR.exe @00409350>

LegoRR::Construction_Zone* __cdecl LegoRR::Construction_Zone_Create(const Point2I* originBlockPos)
{
	Construction_Zone* construct = (Construction_Zone*)Gods98::Mem_Alloc(0xd4);
	
	int clearCount = 0x35;
	Construction_Zone* clearCursor = construct;
	while (clearCount != 0) {
		clearCursor->objID = 0;
		clearCursor = (Construction_Zone*)&clearCursor->direction;
		clearCount = clearCount - 1;
	}
	
	construct->placedCount = 0;
	construct->requestCount = 0;
	construct->handleValue = constructionGlobs.nextHandleValue;
	constructionGlobs.nextHandleValue = constructionGlobs.nextHandleValue + 1;
	construct->originBlockPos.x = originBlockPos->x;
	construct->originBlockPos.y = originBlockPos->y;
	construct->next = constructionGlobs.constructList;
	constructionGlobs.constructList = construct;
	
	return construct;
}

// <LegoRR.exe @004093b0>

void __cdecl LegoRR::Construction_PowerGrid_PowerAdjacentBlocks(const Point2I* blockPos)
{
	Point2I DIRECTIONS[DIRECTION__COUNT] = {
		{  0, -1 },
		{  1,  0 },
		{  0,  1 },
		{ -1,  0 },
	};
	uint32 i;

	for (i = 0; i < 4; i++) {
		DIRECTIONS[i].x += blockPos->x;
		DIRECTIONS[i].y += blockPos->y;

		if (Level_Block_IsPath(&DIRECTIONS[i]) || Level_Block_IsSolidBuilding(DIRECTIONS[i].x, DIRECTIONS[i].y, true)) {
			if (!Level_Block_IsPowered(&DIRECTIONS[i])) {
				// Add to list, and mark as visited, so that we don't get stuck in an infinite loop.
				Level_PowerGrid_AddPoweredBlock(&DIRECTIONS[i]);
				Construction_PowerGrid_PowerAdjacentBlocks(&DIRECTIONS[i]);
			}
		}
	}
}

// Returns false if a building cannot be powered.
// <LegoRR.exe @00409450>
bool32 __cdecl LegoRR::Construction_PowerGrid_DrainAdjacentBlocks(const Point2I* blockPos, sint32 crystalDrainedAmount)
{
	const bool32 result = Construction_PowerGrid_DrainAdjacentBlocks_Recurse(blockPos, crystalDrainedAmount);
	Level_PowerGrid_ClearDrainPowerBlocks();
	return result;
}

// <LegoRR.exe @00409470>

bool32 __cdecl LegoRR::Construction_PowerGrid_DrainAdjacentBlocks_Recurse(const Point2I* blockPos, sint32 crystalDrainedAmount)
{

	Point2I DIRECTIONS[DIRECTION__COUNT] = {
		{  0, -1 },
		{  1,  0 },
		{  0,  1 },
		{ -1,  0 },
	};

	for (uint32 dir = 0; dir < DIRECTION__COUNT; dir++) {
		DIRECTIONS[dir].x += blockPos->x;
		DIRECTIONS[dir].y += blockPos->y;

		// This condition does not check the temp drainpower flag, is it possible for this to be
		//  hit more than once for the same tile?
		if (Level_Block_IsGeneratePower(&DIRECTIONS[dir])) {
			LegoObject* liveObj = LegoObject_FindPoweredBuildingAtBlockPos(&DIRECTIONS[dir]);
			if (liveObj != nullptr) {
				if (LegoObject_AddThisDrainedCrystals(liveObj, crystalDrainedAmount)) {
					return true;
				}
			}
		}

		if (Level_Block_IsPath(&DIRECTIONS[dir]) || Level_Block_IsSolidBuilding(DIRECTIONS[dir].x, DIRECTIONS[dir].y, true)) {
			if (!Level_PowerGrid_IsDrainPowerBlock(&DIRECTIONS[dir])) {
				// Add to list, and mark as visited, so that we don't get stuck in an infinite loop.
				Level_PowerGrid_AddDrainPowerBlock(&DIRECTIONS[dir]);
				if (Construction_PowerGrid_DrainAdjacentBlocks_Recurse(&DIRECTIONS[dir], crystalDrainedAmount)) {
					return true;
				}
			}
		}
	}
	return false;

}

// Internally used for Paths during `Construction_UpdateAll`. Does NOT use objID field.
// <LegoRR.exe @00409550>

void __cdecl LegoRR::Construction_Zone_RequestPathResources(Construction_Zone* construct)
{
	if (Level_CanBuildPath(&construct->originBlockPos)) {
		const LegoObject_ID pathObjID = (LegoObject_ID)0;

		const LegoObject* oreProcessingObj = LegoObject_FindResourceProcessingBuilding(nullptr, &construct->originBlockPos, LegoObject_Ore, 0);
		const uint32 crystalsCost = Stats_GetCostCrystal(LegoObject_Path, pathObjID, 0);
		const uint32 oreCost = Stats_GetCostOre(LegoObject_Path, pathObjID, 0);
		const uint32 studsCost = Stats_GetCostRefinedOre(LegoObject_Path, pathObjID, 0);

		Construction_Zone_RequestResource(&construct->originBlockPos, LegoObject_PowerCrystal, pathObjID, 0, crystalsCost);

		if (oreProcessingObj != nullptr && studsCost != 0) {
			Construction_Zone_RequestResource(&construct->originBlockPos, LegoObject_Ore, (LegoObject_ID)1, 0, studsCost);
		}
		else {
			Construction_Zone_RequestResource(&construct->originBlockPos, LegoObject_Ore, (LegoObject_ID)0, 0, oreCost);
		}

		construct->flags |= CONSTRUCTION_FLAG_REQUESTED;
	}
}

// <LegoRR.exe @00409600>

void __cdecl LegoRR::Construction_Zone_CancelBuilding(const Point2I* occupiedBlockPos)
{
	Lego_Level* level = legoGlobs.currLevel;
	Construction_Zone* construct = Construction_Zone_FindByHandleOrAtBlock(occupiedBlockPos, false);

	if (construct != nullptr && (construct->requestCount != construct->placedCount)) {
		uint32 count = construct->shapeCount;
		uint32 i = 0;
		if (count > 0) {
			do {
				Point2I* shapePoints;
				int idx;
				if ((i != count - 1) &&
					(shapePoints = construct->shapeBlocks, shapePoints[i].x == shapePoints[i + 1].x) &&
					(shapePoints[i].y == shapePoints[i + 1].y))
				{
					idx = construct->shapeBlocks[i].y * level->width + construct->shapeBlocks[i].x;
					level->blocks[idx].flags1 = level->blocks[idx].flags1 & ~BLOCK1_BUILDINGPATH;
				}
				idx = construct->shapeBlocks[i].y * level->width + construct->shapeBlocks[i].x;
				level->blocks[idx].flags1 = level->blocks[idx].flags1 & ~BLOCK1_FOUNDATION;
				level->blocks[construct->shapeBlocks[i].y * level->width + construct->shapeBlocks[i].x].construct = nullptr;

				Level_BlockUpdateSurface(level, construct->shapeBlocks[i].x, construct->shapeBlocks[i].y, 0);
				Interface_BackToMain_IfSelectedGroundOrConstruction_IsBlockPos(construct->shapeBlocks + i);
				count = construct->shapeCount;
				i = i + 1;
			} while (i < count);
		}

		i = 0;
		if (construct->placedCount2 > 0) {
			LegoObject** pPlacedObj = construct->placedObjects;
			do {
				LegoObject* placedObj = *pPlacedObj;
				if (placedObj->type == LegoObject_Barrier) {
					placedObj->flags3 = placedObj->flags3 | LIVEOBJ3_REMOVING;
					(*pPlacedObj)->health = -1.0f;
				}
				else {
					placedObj->flags4 = placedObj->flags4 & ~LIVEOBJ4_USEDBYCONSTRUCTION;
					AITask_DoCollect(*pPlacedObj, 0.0f);
				}
				i = i + 1;
				pPlacedObj = pPlacedObj + 1;
			} while (i < construct->placedCount2);
		}

		AITask_Construction_CancelRequests(construct->handleValue, false, LegoObject_None, (LegoObject_ID)0);
		Construction_Zone_Free(construct);
	}
}

// <LegoRR.exe @00409790>
uint32 __cdecl LegoRR::Construction_Zone_StartBuilding(LegoObject_ID buildingObjID, const Point2I* originBlockPos, Direction direction, const Point2I* shapeBlocks, uint32 count)
{

	// Stock body: iterates the caller's shapeBlocks, skip flag consumed after the per-block calls.
	Lego_Level* level = Lego_GetLevel();
	Construction_Zone* construct = Construction_Zone_Create(originBlockPos);
	uint32 i;
	bool32 skipPoint;
	const Point2I* next;
	const Point2I* cur;

	construct->objID = buildingObjID;
	construct->direction = direction;
	construct->shapeBlocks = (Point2I*)Gods98::Mem_Alloc(count * sizeof(Point2I));
	std::memcpy(construct->shapeBlocks, shapeBlocks, (count * sizeof(Point2I)));
	construct->shapeCount = count;
	Map3D_FlattenShapeVertices(noinline(Lego_GetMap)(), construct->shapeBlocks, count, 4.0f);

	for (i = 0; i < count; i++) {
		// next before cur, and the flag set by its own if/else before it is tested: this gives stock's
		// pointer update order and its jump-threaded layout (the false case sits after the return).
		next = &shapeBlocks[i + 1];
		cur = &shapeBlocks[i];
		if ((i != (count - 1)) && (cur->x == next->x) && (cur->y == next->y)) skipPoint = true;
		else skipPoint = false;
		if (skipPoint) {
			blockValue(level, cur->x, cur->y).flags1 |= BLOCK1_BUILDINGPATH;
			blockValue(level, cur->x, cur->y).construct = construct;
		}
		blockValue(level, cur->x, cur->y).flags1 |= BLOCK1_FOUNDATION;
		blockValue(level, cur->x, cur->y).construct = construct;
		Level_BlockUpdateSurface(level, cur->x, cur->y, 0);
		Construction_FlattenGround(cur);
		Interface_BackToMain_IfSelectedGroundOrConstruction_IsBlockPos(cur);
		if (skipPoint) i++;
	}
	return construct->handleValue;

}

// <LegoRR.exe @00409940>
void __cdecl LegoRR::Construction_FlattenGround(const Point2I* blockPos)
{
	const Point2I ANGLES[8] = {
		{ -1, -1 },
		{  0, -1 },
		{  1, -1 },
		{  1,  0 },
		{  1,  1 },
		{  0,  1 },
		{ -1,  1 },
		{ -1,  0 },
	};

	for (uint32 i = 0; i < _countof(ANGLES); i++) {
		// I doubt this is just lowering the roof...
		Level_Block_LowerRoofVertices(Lego_GetLevel(),
									  blockPos->x + ANGLES[i].x,
									  blockPos->y + ANGLES[i].y);
	}
}

// <LegoRR.exe @004099d0>
void __cdecl LegoRR::Construction_RemoveAll(void)
{
	Construction_Zone* next = nullptr;
	Construction_Zone* construct = constructionGlobs.constructList;
	for (; construct != nullptr; construct = next) {
		next = construct->next; // Store next here since we're freeing the construction zone.

		Construction_Zone_Free(construct);
	}
}

// <LegoRR.exe @004099f0>
void __cdecl LegoRR::Construction_Zone_Free(Construction_Zone* construct)
{
	Construction_Zone* previous = nullptr;
	Construction_Zone* current = constructionGlobs.constructList;
	for (; current != nullptr; current = current->next) {

		if (current == construct) {
			// Cut this item out of the linked list.
			if (!(previous == nullptr)) {
				previous->next = current->next;
			} else {
				constructionGlobs.constructList = current->next;
			}
			break;
		}

		previous = current;
	}

	Gods98::Mem_Free(construct->shapeBlocks);
	Gods98::Mem_Free(construct);
}

// <LegoRR.exe @00409a40>
void __cdecl LegoRR::Construction_Zone_ConsumePlacedResources(Construction_Zone* construct)
{
	for (uint32 i = 0; i < construct->placedCount2; i++) {
		LegoObject* obj = construct->placedObjects[i];
		obj->flags3 |= 0x800000;
		*(uint32*)&obj->health = 0xbf800000;
	}
}

// <LegoRR.exe @00409a90>
LegoRR::LegoObject* __cdecl LegoRR::Construction_SpawnBuilding(LegoObject_ID objID, const Point2I* originBlockPos, Direction direction, const Point2I* shapeBlocks, uint32 shapeCount, bool32 teleportDown)
{
	Construction_Zone tempConstruct;
	std::memset(&tempConstruct, 0, sizeof(Construction_Zone));

	tempConstruct.objID = objID;
	tempConstruct.originBlockPos = *originBlockPos;
	tempConstruct.direction = direction;

	tempConstruct.shapeBlocks = const_cast<Point2I*>(shapeBlocks);

	tempConstruct.shapeCount = shapeCount;

	// This is only safe because Construction_Zone_CompleteBuilding doesn't free shapeBlocks.

	Map3D_FlattenShapeVertices(noinline(Lego_GetMap)(), shapeBlocks, shapeCount, 4.0f);

	Construction_FlattenGround(originBlockPos);

	LegoObject* liveObj = Construction_Zone_CompleteBuilding(&tempConstruct, teleportDown);

	return liveObj;
}

// <LegoRR.exe @00409b30>
LegoRR::LegoObject* __cdecl LegoRR::Construction_Zone_CompleteBuilding(Construction_Zone* construct, bool32 teleportDown)
{

	// Stock body: no wPos dummy init, unsigned direction, shape blocks indexed in place.
	real32 wy, wx;
	LegoObject* liveObj;
	uint32 i = 0;
	real32 angle = (real32)(uint32)construct->direction * (M_PI / 2.0f);
	Map3D_BlockToWorldPos(noinline(Lego_GetMap)(), (uint32)construct->originBlockPos.x, (uint32)construct->originBlockPos.y, &wx, &wy);
	liveObj = LegoObject_CreateInWorld(&legoGlobs.buildingData[construct->objID], LegoObject_Building, construct->objID, 0, wx, wy, angle);
	if (teleportDown) {
		LegoObject_TeleportDownBuilding(liveObj);
		Info_Send(Info_Constructed, nullptr, liveObj, nullptr);
	}

	for (; i < construct->shapeCount; i++) {
		// A repeated point marks a path tile. The two points are compared through pointers taken
		// after the last-index test (next first, then the current one), while the calls index
		// shapeBlocks again: the original reloads x for the call and addresses the pair as
		// [i*8 + shapeBlocks]. One && chain on shapeBlocks[i] keeps x in a register instead.
		if (i != (construct->shapeCount - 1)) {
			const Point2I* next = &construct->shapeBlocks[i + 1];
			const Point2I* pt = &construct->shapeBlocks[i];
			if ((pt->x == next->x) && (pt->y == next->y)) {
				Level_Block_SetPathBuilding(construct->shapeBlocks[i].x, construct->shapeBlocks[i].y);
				LegoObject_DockQueuedBoatsAtBlock(liveObj, &construct->shapeBlocks[i]);
				i++;
				continue;
			}
		}
		if (StatsObject_GetStatsFlags1(liveObj) & STATS1_TOOLSTORE) {
			Level_Block_SetToolStoreBuilding(&construct->shapeBlocks[i]);
		}
		else {
			Interface_BackToMain_IfSelectedGroundOrConstruction_IsBlockPos(&construct->shapeBlocks[i]);
			Level_Block_SetSolidBuilding(construct->shapeBlocks[i].x, construct->shapeBlocks[i].y);
			if (StatsObject_GetStatsFlags2(liveObj) & STATS2_GENERATEPOWER) {
				Level_Block_SetGeneratePower(&construct->shapeBlocks[i]);
			}
			Construction_DeselectAdjacentWalls(&construct->shapeBlocks[i]);
		}
		ElectricFence_UpdateConnectionEStuds(construct->shapeBlocks[i].x, construct->shapeBlocks[i].y);
	}
	return liveObj;

}

// <LegoRR.exe @00409cd0>
void __cdecl LegoRR::Construction_DeselectAdjacentWalls(const Point2I* blockPos)
{
	Point2I DIRECTIONS[DIRECTION__COUNT] = {
		{  0, -1 },
		{  1,  0 },
		{  0,  1 },
		{ -1,  0 },
	};

	for (uint32 i = 0; i < _countof(DIRECTIONS); i++) {
		DIRECTIONS[i].x += blockPos->x;
		DIRECTIONS[i].y += blockPos->y;
		AITask_RemoveWallReferences(&DIRECTIONS[i], false);
	}
}

// <LegoRR.exe @00409d40>
void __cdecl LegoRR::Construction_DisableCryOreDrop(bool32 disabled)
{
	constructionGlobs.disableCryOreDrop = disabled;
}

// <LegoRR.exe @00409d50>

void __cdecl LegoRR::Construction_CleanupBuildingFoundation(LegoObject* liveObj)
{
	Point2F faceDir;
	LegoObject_GetFaceDirection(liveObj, &faceDir);

	Point2I blockPos;
	LegoObject_GetBlockPos(liveObj, &blockPos.x, &blockPos.y);

	Point2F wPos;
	LegoObject_GetPosition(liveObj, &wPos.x, &wPos.y);

	Direction direction;
	if (std::fabs(faceDir.x) > std::fabs(faceDir.y)) {
		if (faceDir.x > 0.0f)
			direction = DIRECTION_RIGHT;
		else
			direction = DIRECTION_LEFT;
	}
	else {
		if (faceDir.y > 0.0f)
			direction = DIRECTION_UP;
		else
			direction = DIRECTION_DOWN;
	}

	uint32 shapeCount;
	const Point2I* shapePoints = Building_GetShapePoints(&legoGlobs.buildingData[liveObj->id], &shapeCount);
	const Point2I* shapeBlocks = SelectPlace_TransformShapePoints(&blockPos, shapePoints, shapeCount, direction);

	for (uint32 i = 0; i < shapeCount; i++) {
		bool32 skipPoint;
		const Point2I* nextBlock = &shapeBlocks[i + 1];
		if ((i != (shapeCount - 1)) &&
			(shapeBlocks[i].x == nextBlock->x) &&
			(shapeBlocks[i].y == nextBlock->y))
		{
			skipPoint = true;
		}
		else {
			skipPoint = false;
		}

		Level_Block_UnsetBuildingTile(&shapeBlocks[i]);
		Level_Block_UnsetGeneratePower(&shapeBlocks[i]);

		if (!(liveObj->flags4 & LIVEOBJ4_UNK_8)) {
			Vector3F effectPos;
			Map3D_BlockToWorldPos(noinline(Lego_GetMap)(), shapeBlocks[i].x, shapeBlocks[i].y, &effectPos.x, &effectPos.y);
			effectPos.z = Map3D_GetWorldZ(noinline(Lego_GetMap)(), effectPos.x, effectPos.y);

			Vector3F effectDir;
			Gods98::Maths_Vector3DRandom(&effectDir);
			effectDir.z = 0.0f;

			Effect_Spawn_Particle(MISCOBJECT_PATHDUST, &effectPos, &effectDir);
			AITask_DoClearTypeAction(&shapeBlocks[i], Message_ClearBuildingComplete);
		}

		ElectricFence_UpdateConnectionEStuds(shapeBlocks[i].x, shapeBlocks[i].y);

		if (skipPoint) {
			i++;
		}
	}

	Construction_GenerateCryOreDrop(liveObj);
}

// <LegoRR.exe @00409f20>
void __cdecl LegoRR::Construction_GenerateCryOreDrop(LegoObject* liveObj)
{
	uint32 oreCost;
	uint32 crystalsCost;
	Point2I blockPos;
	
	if (!(liveObj->flags4 & LIVEOBJ4_CRYORECOSTDROPPED)) {
		LegoObject_GetBlockPos(liveObj, &blockPos.x, &blockPos.y);
		oreCost = Stats_GetCostOre(LegoObject_Building, liveObj->id, liveObj->objLevel);
		crystalsCost = Stats_GetCostCrystal(LegoObject_Building, liveObj->id, liveObj->objLevel);
		Stats_GetCostRefinedOre(LegoObject_Building, liveObj->id, liveObj->objLevel);
		if (constructionGlobs.disableCryOreDrop == 0) {
			for (; crystalsCost > 0; crystalsCost = crystalsCost - 1) {
				Level_GenerateCrystal(&blockPos, 0, (Point2F *)0x0, FALSE);
			}
			for (; oreCost > 0; oreCost = oreCost - 1) {
				Level_GenerateOre(&blockPos, 0, (Point2F *)0x0, FALSE);
			}
		}
		liveObj->flags4 = liveObj->flags4 | LIVEOBJ4_CRYORECOSTDROPPED;
	}
}

// <LegoRR.exe @00409ff0>
void __cdecl LegoRR::Construction_RemoveBuildingObject(LegoObject* liveObj)
{
	bool32 resetSmallTeleporter;
	bool32 resetBigTeleporter;
	bool32 resetWaterTeleporter;
	StatsFlags1 sflags1;
	Point2F objPos;
	
	resetWaterTeleporter = false;
	resetSmallTeleporter = false;
	resetBigTeleporter = false;
	LegoObject_GetPosition(liveObj, &objPos.x, &objPos.y);
	sflags1 = StatsObject_GetStatsFlags1(liveObj);
	if (((sflags1 & STATS1_SMALLTELEPORTER) != STATS1_NONE) &&
	   (legoGlobs.placeDestSmallTeleporter == liveObj)) {
		resetSmallTeleporter = true;
	}
	sflags1 = StatsObject_GetStatsFlags1(liveObj);
	if (((sflags1 & STATS1_BIGTELEPORTER) != STATS1_NONE) &&
	   (legoGlobs.placeDestBigTeleporter == liveObj)) {
		resetBigTeleporter = true;
	}
	sflags1 = StatsObject_GetStatsFlags1(liveObj);
	if (((sflags1 & STATS1_WATERTELEPORTER) != STATS1_NONE) &&
	   (legoGlobs.placeDestWaterTeleporter == liveObj)) {
		resetWaterTeleporter = true;
	}
	if (resetSmallTeleporter) {
		legoGlobs.placeDestSmallTeleporter = LegoObject_FindSmallTeleporter(&objPos);
	}
	if (resetBigTeleporter) {
		legoGlobs.placeDestBigTeleporter = LegoObject_FindBigTeleporter(&objPos);
	}
	if (resetWaterTeleporter) {
		legoGlobs.placeDestWaterTeleporter = LegoObject_FindWaterTeleporter(&objPos);
	}
	LegoObject_Remove(liveObj);
	LegoObject_RequestPowerGridUpdate();
}

#pragma endregion
