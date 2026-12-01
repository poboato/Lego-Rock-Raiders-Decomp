// ElectricFence.cpp : 
//

#include "../Gods98/Maths.h"
#include "../Gods98/Memory.h"

#include "Effects.h"
#include "LegoObject.h"
#include "Stats.h"
#include "Weapons.h"
#include "Lego.h"
#include "ElectricFence.h"

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @004c7df8>
ElectricFence_Globs efenceGlobs;
}

LegoRR::ElectricFence_ListSet LegoRR::efenceListSet = LegoRR::ElectricFence_ListSet(LegoRR::efenceGlobs);

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @0040cdc0>

void __cdecl LegoRR::ElectricFence_Initialise(Lego_Level* level)
{
	uint32 allocSize = level->width;
	allocSize *= level->height;
	allocSize *= 0x14;
	efenceGlobs.fenceGrid = (ElectricFence_GridBlock*)Gods98::Mem_Alloc(allocSize);
	if (efenceGlobs.fenceGrid != nullptr) {
		uint32 clearSize = level->width;
		clearSize *= level->height;
		clearSize *= 0x14;
		std::memset(efenceGlobs.fenceGrid, 0, clearSize);
	}
	efenceGlobs.level = level;
	std::memset(efenceGlobs.listSet, 0, sizeof(efenceGlobs.listSet));
	efenceGlobs.freeList = nullptr;
	efenceGlobs.listCount = 0;
}

// <LegoRR.exe @0040ce30>
void __cdecl LegoRR::ElectricFence_Shutdown(void)
{

	for (uint32 loop = 0; loop < ELECTRICFENCE_MAXLISTS; loop++) {
		if (efenceGlobs.listSet[loop]) Gods98::Mem_Free(efenceGlobs.listSet[loop]);
	}
	efenceGlobs.freeList = nullptr;

	if (efenceGlobs.fenceGrid != nullptr) {
		Gods98::Mem_Free(efenceGlobs.fenceGrid);
		efenceGlobs.fenceGrid = nullptr;
	}

}

// <LegoRR.exe @0040ce80>
void __cdecl LegoRR::ElectricFence_Restart(Lego_Level* level)
{
	ElectricFence_Shutdown();
	ElectricFence_Initialise(level);
}

// <LegoRR.exe @0040cea0>
void __cdecl LegoRR::ElectricFence_UpdateConnectionEStuds(sint32 bx, sint32 by)
{
	// Going counter-clockwise instead of the standard clockwise.
	const Point2I DIRECTIONS[DIRECTION__COUNT] = {
		{  0,  1 },
		{  1,  0 },
		{  0, -1 },
		{ -1,  0 },
	};

	// The Level_BlockUpdateSurface function will handle adding and removing EStuds.

	Level_BlockUpdateSurface(efenceGlobs.level, bx, by, 0);

	for (uint32 i = 0; i < _countof(DIRECTIONS); i++) {
		const Point2I blockOffPos = {
			bx + DIRECTIONS[i].x,
			by + DIRECTIONS[i].y,
		};

		if (Map3D_IsInsideDimensions(efenceGlobs.level->map, blockOffPos.x, blockOffPos.y)) {
			Level_BlockUpdateSurface(efenceGlobs.level, blockOffPos.x, blockOffPos.y, 0);
		}
	}
}

// Public creation function for electric fences.
// <LegoRR.exe @0040cf50>
LegoRR::ElectricFence_Block* __cdecl LegoRR::ElectricFence_CreateFence(LegoObject* liveObj)
{
	sint32 bx, by;
	LegoObject_GetBlockPos(liveObj, &bx, &by);
	return ElectricFence_Create(liveObj, bx, by);
}

// <LegoRR.exe @0040cf80>

LegoRR::ElectricFence_Block* __cdecl LegoRR::ElectricFence_Create(LegoObject* liveObj, sint32 bx, sint32 by)
{
	if (efenceGlobs.freeList == nullptr)
		ElectricFence_AddList();

	ElectricFence_Block* newEFence = efenceGlobs.freeList;
	efenceGlobs.freeList = newEFence->nextFree;
	std::memset(newEFence, 0, sizeof(ElectricFence_Block));
	newEFence->nextFree = newEFence;

	newEFence->efenceObject = liveObj;
	newEFence->blockPos.x = bx;
	newEFence->blockPos.y = by;

	efenceBlockValue(bx, by).flags = FENCEGRID_FLAG_NONE;
	efenceBlockValue(bx, by).efence = newEFence;

	liveObj->flags2 |= LIVEOBJ2_ACTIVEELECTRICFENCE;

	ElectricFence_UpdateConnectionEStuds(bx, by);
	return newEFence;
}

// <LegoRR.exe @0040d030>

void __cdecl LegoRR::ElectricFence_AddList(void)
{
	ElectricFence_Block* list;
	uint32 loop, count;

	count = 0x00000001 << efenceGlobs.listCount;

	if ((list = efenceGlobs.listSet[efenceGlobs.listCount] = (ElectricFence_Block*)Gods98::Mem_Alloc(sizeof(ElectricFence_Block) * count)) != nullptr) {

		efenceGlobs.listCount++;

		for (loop = 1; loop < count; loop++) {

			list[loop - 1].nextFree = &list[loop];
		}
		list[count - 1].nextFree = efenceGlobs.freeList;
		efenceGlobs.freeList = list;
	}
}

// Public removal function for electric fences.
// <LegoRR.exe @0040d0a0>
void __cdecl LegoRR::ElectricFence_RemoveFence(LegoObject* liveObj)
{
	if (liveObj->flags2 & LIVEOBJ2_ACTIVEELECTRICFENCE) {

		sint32 bx, by;
		LegoObject_GetBlockPos(liveObj, &bx, &by);

		if (efenceBlockValue(bx, by).efence != nullptr) {
			ElectricFence_Remove(efenceBlockValue(bx, by).efence, bx, by);
		}
	}
}

// <LegoRR.exe @0040d100>

void __cdecl LegoRR::ElectricFence_Remove(ElectricFence_Block* efence, sint32 bx, sint32 by)
{
	efence->nextFree = efenceGlobs.freeList;
	efenceGlobs.freeList = efence;

	efenceBlockValue(bx, by).flags = FENCEGRID_FLAG_NONE;
	efenceBlockValue(bx, by).efence = nullptr;

	ElectricFence_UpdateConnectionEStuds(bx, by);
}

// <LegoRR.exe @0040d170>
bool32 __cdecl LegoRR::ElectricFence_Debug_PlaceFence(sint32 bx, sint32 by)
{
	if (ElectricFence_CanPlaceFenceAtBlock(bx, by)) {
		Point2F wPos2D;
		Map3D_BlockToWorldPos(efenceGlobs.level->map, bx, by, &wPos2D.x, &wPos2D.y);

		LegoObject* efenceObj = LegoObject_CreateInWorld(legoGlobs.contElectricFence,
														 LegoObject_ElectricFence, (LegoObject_ID)0, 0,
														 wPos2D.x, wPos2D.y, 0.0f);
		ElectricFence_Create(efenceObj, bx, by);
		return true;
	}
	return false;
}

// <LegoRR.exe @0040d1f0>
bool32 __cdecl LegoRR::ElectricFence_Debug_RemoveFence(sint32 bx, sint32 by)
{
	ElectricFence_Block* efence = efenceBlockValue(bx, by).efence;
	if (efence != nullptr) {
		LegoObject* efenceObj = efence->efenceObject;

		ElectricFence_RemoveFence(efenceObj);
		LegoObject_Remove(efenceObj);
		return true;
	}
	return false;
}

// <LegoRR.exe @0040d240>

bool32 __cdecl LegoRR::ElectricFence_CanPlaceFenceAtBlock(sint32 bx, sint32 by)
{
	const Point2I DIRECTIONS_LONG[4] = { {  0,  2 }, {  2,  0 }, {  0, -2 }, { -2,  0 } };
	const Point2I DIRECTIONS_SHORT[4] = { {  0,  1 }, {  1,  0 }, {  0, -1 }, { -1,  0 } };

	if (!(blockValue(efenceGlobs.level, bx, by).flags1 & BLOCK1_FLOOR) ||
		blockValue(efenceGlobs.level, bx, by).terrain == Lego_SurfaceType_Lava ||
		blockValue(efenceGlobs.level, bx, by).terrain == Lego_SurfaceType_Water ||
		efenceBlockValue(bx, by).efence != nullptr ||
		ElectricFence_HasBuilding(efenceGlobs.level, bx, by, false))
	{
		return false;
	}

	for (uint32 i = 0; i < 4; i++) {
		sint32 x = DIRECTIONS_SHORT[i].x + bx;
		sint32 y = by + DIRECTIONS_SHORT[i].y;
		if (Map3D_IsInsideDimensions(efenceGlobs.level->map, x, y) &&
			(efenceBlockValue(x, y).efence != nullptr || ElectricFence_HasBuilding(efenceGlobs.level, x, y, false)))
		{
			return true;
		}
		x = DIRECTIONS_LONG[i].x + bx;
		y = DIRECTIONS_LONG[i].y + by;
		if (Map3D_IsInsideDimensions(efenceGlobs.level->map, x, y)) {
			if (efenceBlockValue(x, y).efence != nullptr) {
				return true;
			}
			if (ElectricFence_HasBuilding(efenceGlobs.level, x, y, false)) {
				return true;
			}
		}
	}
	return false;
}

// <LegoRR.exe @0040d3f0>
bool32 __cdecl LegoRR::ElectricFence_HasBuilding(Lego_Level* level, sint32 bx, sint32 by, bool32 checkPowered)
{
	Point2I blockPos;
	blockPos.x = bx;
	blockPos.y = by;
	if (Level_Block_IsSolidBuilding(bx, by, true)) {
		if (checkPowered == 0) {
			return true;
		}
		if (Level_Block_IsPowered(&blockPos)) {
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @0040d450>
void __cdecl LegoRR::ElectricFence_UpdateAll(real32 elapsedWorld)
{
	// Reset visited nodes for our upcoming recursive function.
	// Also update the recharge timer of fences.
	ElectricFence_RunThroughLists(ElectricFence_Callback_ResetVisitedAndUpdateTimer, &elapsedWorld);
	LegoObject_RunThroughListsSkipUpgradeParts(ElectricFence_Callback_ResetBuildingVisited, nullptr);

	// Update which fence and fence stud blocks are currently powered.
	// Chain beams originating from buildings.
	LegoObject_RunThroughListsSkipUpgradeParts(ElectricFence_Callback_ChainBeamsFromBuilding, &elapsedWorld);
}

// <LegoRR.exe @0040d490>

void __cdecl LegoRR::ElectricFence_RunThroughLists(ElectricFence_RunThroughListsCallback callback, void* data)
{
	uint32 list, count, loop;
	ElectricFence_Block* item;

	for (list = 0; list < efenceGlobs.listCount; list++) {
		if (efenceGlobs.listSet[list]) {
			count = 0x00000001 << list;
			for (loop = 0; loop < count; loop++) {
				if (item = &efenceGlobs.listSet[list][loop]) {
					if (item->nextFree == item) {
						callback(item, data);
					}
				}
			}
		}
	}
}

// <LegoRR.exe @0040d4f0>

bool32 __cdecl LegoRR::ElectricFence_ChainBeamsFromBuildingOrBlock(OPTIONAL LegoObject* liveObj, uint32 bx, uint32 by)
{
	ElectricFence_RunThroughLists(ElectricFence_Callback_ResetVisitedAndUpdateTimer, nullptr);
	LegoObject_RunThroughListsSkipUpgradeParts(ElectricFence_Callback_ResetBuildingVisited, nullptr);

	if (liveObj != nullptr) {
		Point2F wPos2D;
		LegoObject_GetPosition(liveObj, &wPos2D.x, &wPos2D.y);
		Map3D_WorldToBlockPos_NoZ(efenceGlobs.level->map, wPos2D.x, wPos2D.y, (sint32*)&bx, (sint32*)&by);
		if (!(StatsObject_GetStatsFlags2(liveObj) & STATS2_SELFPOWERED) &&
			!(liveObj->flags3 & LIVEOBJ3_HASPOWER))
		{
			return false;
		}
	}
	else {
		if (efenceBlockValue(bx, by).efence == nullptr &&
			!ElectricFence_HasBuilding(efenceGlobs.level, bx, by, false))
		{
			return false;
		}
	}
	ElectricFence_ChainBeams_Recurse(bx, by, true, 0.0f);
	return true;
}

// DATA: real32* pElapsedWorld
// <LegoRR.exe @0040d5e0>

bool32 __cdecl LegoRR::ElectricFence_Callback_ChainBeamsFromBuilding(LegoObject* liveObj, void* pElapsedWorld)
{
	// Stock 0x0040d5e0: fabs (not int abs via __ftol), uninitialised blockPos, shapeBlocks[i] re-read.
	const real32 elapsedWorld = *reinterpret_cast<real32*>(pElapsedWorld);

	if (liveObj->type == LegoObject_Building) {
		Point2I blockPos;
		LegoObject_GetBlockPos(liveObj, &blockPos.x, &blockPos.y);

		// The building at this block is powered.
		if (ElectricFence_HasBuilding(efenceGlobs.level, blockPos.x, blockPos.y, true)) {

			// Get rotation for building shape.
			Point2F faceDir;
			LegoObject_GetFaceDirection(liveObj, &faceDir);
			Direction direction;
			if (std::fabs(faceDir.x) > std::fabs(faceDir.y)) {
				if (faceDir.x > 0.0f)
					direction = DIRECTION_RIGHT;
				else
					direction = DIRECTION_LEFT;
			}
			else {
				// Note that world coordinate y is flipped from block coordinate y. So -1 y block pos is +1 y world pos.
				if (faceDir.y > 0.0f)
					direction = DIRECTION_UP;
				else
					direction = DIRECTION_DOWN;
			}

			// Transform shape for building.
			uint32 shapeCount;
			const Point2I* shapePoints = Building_GetShapePoints(liveObj->building, &shapeCount);
			const Point2I* shapeBlocks = SelectPlace_TransformShapePoints(&blockPos, shapePoints, shapeCount, direction);

			// Act on solid building shape blocks.
			for (uint32 i = 0; i < shapeCount; i++) {
				const Point2I* next = &shapeBlocks[i + 1]; // stock reads both fields of the next point through one pointer
				// A skip flag set by one if/else and tested by a second (the shape of the matched
				// hide-building callback in Object.cpp). VC5 removes the flag but keeps the call arm
				// ahead of the skip arm, as the original has it; a single if/else on the compare
				// always comes out with the skip arm first, whichever way it is written.
				bool32 skip;
				if ((i != (shapeCount - 1)) && (shapeBlocks[i].x == next->x) && (shapeBlocks[i].y == next->y))
					skip = true;
				else
					skip = false;
				if (!skip) {
					// This is a solid building block.
					ElectricFence_ChainBeams_Recurse(shapeBlocks[i].x, shapeBlocks[i].y, false, elapsedWorld);
				}
				else {
					i++; // Skip the next shape point.
				}
			}
		}
	}

	return false;
}

// <LegoRR.exe @0040d720>
bool32 __cdecl LegoRR::ElectricFence_Callback_ResetBuildingVisited(LegoObject* liveObj, void* unused)
{
	if (liveObj->type == LegoObject_Building) {
		Point2I blockPos;
		LegoObject_GetBlockPos(liveObj, &blockPos.x, &blockPos.y);
		efenceBlockValue(blockPos.x, blockPos.y).flags = FENCEGRID_FLAG_NONE;
	}
	return false;
}

// DATA: real32* pElapsedWorld
// <LegoRR.exe @0040d770>
void __cdecl LegoRR::ElectricFence_Callback_ResetVisitedAndUpdateTimer(ElectricFence_Block* efence, OPTIONAL void* pElapsedWorld)
{
	const Point2I DIRECTIONS[DIRECTION__COUNT] = {
		{  0,  1 },
		{  1,  0 },
		{  0, -1 },
		{ -1,  0 },
	};

	efenceBlockValue(efence->blockPos.x, efence->blockPos.y).flags = FENCEGRID_FLAG_NONE;

	for (uint32 i = 0; i < _countof(DIRECTIONS); i++) {
		const Point2I blockOffPos = {
			efence->blockPos.x + DIRECTIONS[i].x,
			efence->blockPos.y + DIRECTIONS[i].y,
		};

		if (Map3D_IsInsideDimensions(efenceGlobs.level->map, blockOffPos.x, blockOffPos.y)) {
			efenceBlockValue(blockOffPos.x, blockOffPos.y).flags = FENCEGRID_FLAG_NONE;
		}
	}

	if (pElapsedWorld != nullptr) {
		if (efence->timer > 0.0f) {
			efence->timer -= *reinterpret_cast<real32*>(pElapsedWorld);
		}
	}
}

// <LegoRR.exe @0040d850>

void __cdecl LegoRR::ElectricFence_ChainBeams_Recurse(uint32 bx, uint32 by, bool32 forceSpawnBeam, real32 elapsedWorld)
{




	const Point2I DIRECTIONS_LONG[DIRECTION__COUNT] = {
		{  0,  2 },
		{  2,  0 },
		{  0, -2 },
		{ -2,  0 },
	};
	const Point2I DIRECTIONS_SHORT[DIRECTION__COUNT] = {
		{  0,  1 },
		{  1,  0 },
		{  0, -1 },
		{ -1,  0 },
	};

	uint32 i;
	bool32 connectionFound;
	bool32 shortBeam;
	Point2I found;
	uint32 bxS, byS;
	uint32 bxL, byL;
	real32 elapsed;

	efenceBlockValue(bx, by).flags |= FENCEGRID_FLAG_POWERED; // Mark as visited and powered.

	for (i = 0; i < DIRECTION__COUNT; i++) {
		connectionFound = false;

		bxS = bx + DIRECTIONS_SHORT[i].x;
		byS = by + DIRECTIONS_SHORT[i].y;

		if (Map3D_IsInsideDimensions(efenceGlobs.level->map, bxS, byS)) {
			if (efenceBlockValue(bxS, byS).efence != nullptr || (ElectricFence_HasBuilding(efenceGlobs.level, bxS, byS, true) &&
													 !ElectricFence_HasBuilding(efenceGlobs.level, bx, by, false)))
			{
				found.x = bxS;
				found.y = byS;
				connectionFound = true;
				shortBeam = true;
			}
		}

		if (!connectionFound) {
			bxL = bx + DIRECTIONS_LONG[i].x;
			byL = by + DIRECTIONS_LONG[i].y;

			if (Map3D_IsInsideDimensions(efenceGlobs.level->map, bxL, byL)) {
				if (!ElectricFence_HasBuilding(efenceGlobs.level, bxS, byS, false) ||
					!ElectricFence_HasBuilding(efenceGlobs.level, bx, by, false))
				{
					if (efenceBlockValue(bxL, byL).efence != nullptr || (ElectricFence_HasBuilding(efenceGlobs.level, bxL, byL, true) &&
															 !ElectricFence_HasBuilding(efenceGlobs.level, bx, by, false)))
					{
						found.x = bxL;
						found.y = byL;
						connectionFound = true;
						shortBeam = false;
					}
				}
			}
		}

		if (connectionFound) {
			if (!shortBeam) {
				efenceBlockValue(bx + DIRECTIONS_SHORT[i].x, by + DIRECTIONS_SHORT[i].y).flags |= FENCEGRID_FLAG_POWERED;
			}

			if (efenceBlockValue(found.x, found.y).efence == nullptr ||
				efenceBlockValue(found.x, found.y).efence->timer <= 0.0f)
			{
				if (!(efenceBlockValue(found.x, found.y).flags & DirectionToFlag(i))) {
					efenceBlockValue(bx, by).flags |= (ElectricFence_GridFlags)DirectionToFlag(DirectionFlip(i));

					if ((elapsed = elapsedWorld) > 200.0f) elapsed = 200.0f;
					if (forceSpawnBeam || (elapsed != 0.0f && ((uint32)Gods98::Maths_Rand() % (uint32)(200.0f / elapsed)) == 0)) {
						ElectricFence_TrySpawnBeamBetweenBlocks(bx, by, found.x, found.y);
					}
				}

				if (!ElectricFence_HasBuilding(efenceGlobs.level, found.x, found.y, false) &&
					!(efenceBlockValue(found.x, found.y).flags & FENCEGRID_FLAG_POWERED))
				{
					ElectricFence_ChainBeams_Recurse(found.x, found.y, forceSpawnBeam, elapsedWorld);
				}
			}
		}
	}
}

// <LegoRR.exe @0040dc20>

bool32 __cdecl LegoRR::ElectricFence_TrySpawnBeamBetweenBlocks(uint32 bxFrom, uint32 byFrom, uint32 bxTo, uint32 byTo)
{
	const Point2I DIRECTIONS_LONG[4] = { {  0,  2 }, {  2,  0 }, {  0, -2 }, { -2,  0 } };
	const Point2I DIRECTIONS_SHORT[4] = { {  0,  1 }, {  1,  0 }, {  0, -1 }, { -1,  0 } };
	bool32 found = false;
	bool32 shortBeam;

	for (uint32 i = 0; i < 4; i++) {
		if (bxTo == DIRECTIONS_SHORT[i].x + bxFrom && byTo == byFrom + DIRECTIONS_SHORT[i].y) {
			found = true;
			shortBeam = true;
			break;
		}
		if (bxTo == DIRECTIONS_LONG[i].x + bxFrom && byTo == DIRECTIONS_LONG[i].y + byFrom) {
			found = true;
			shortBeam = false;
			break;
		}
	}

	if (found) {
		Vector3F dir;
		ElectricFence_GetDirectionBetweenBlocks(bxFrom, byFrom, bxTo, byTo, &dir);

		Vector3F wPos;
		Map3D_BlockToWorldPos(efenceGlobs.level->map, bxFrom, byFrom, &wPos.x, &wPos.y);
		wPos.z = Map3D_GetWorldZ(efenceGlobs.level->map, wPos.x, wPos.y);

		if (shortBeam) {
			Effect_Spawn_ElectricFenceBeam(false, wPos.x, wPos.y, wPos.z, dir.x, dir.y, dir.z);
			return true;
		}
		else {
			Effect_Spawn_ElectricFenceBeam(true, wPos.x, wPos.y, wPos.z, dir.x, dir.y, dir.z);
			return true;
		}
	}
	return false;
}

// returns parameter: dir
// <LegoRR.exe: no separate copy>
Vector3F* __cdecl LegoRR::ElectricFence_GetDirectionBetweenBlocks(uint32 bxFrom, uint32 byFrom, uint32 bxTo, uint32 byTo, OUT Vector3F* dir)
{
	Vector3F wPosFrom;
	Map3D_BlockToWorldPos(efenceGlobs.level->map, bxFrom, byFrom, &wPosFrom.x, &wPosFrom.y);
	wPosFrom.z = Map3D_GetWorldZ(efenceGlobs.level->map, wPosFrom.x, wPosFrom.y);

	Vector3F wPosTo;
	Map3D_BlockToWorldPos(efenceGlobs.level->map, bxTo, byTo, &wPosTo.x, &wPosTo.y);
	wPosTo.z = Map3D_GetWorldZ(efenceGlobs.level->map, wPosTo.x, wPosTo.y);

	return Gods98::Maths_Vector3DSubtract(dir, &wPosTo, &wPosFrom);
}

// <LegoRR.exe @0040de40>

bool32 __cdecl LegoRR::ElectricFence_TrySparkObject(LegoObject* liveObj)
{
	const Point2I DIRECTIONS[DIRECTION__COUNT] = {
		{  0,  1 },
		{  1,  0 },
		{  0, -1 },
		{ -1,  0 },
	};

	real32 minDist = 0.0f;
	bool32 success = false;
	uint32 dirTarget;
	Point2F wObjectPos;
	uint32 bx, by;
	Point2F wPos;
	uint32 bx2, by2;
	real32 dist;

	LegoObject_GetPosition(liveObj, &wObjectPos.x, &wObjectPos.y);
	Map3D_WorldToBlockPos_NoZ(efenceGlobs.level->map, wObjectPos.x, wObjectPos.y, (sint32*)&bx, (sint32*)&by);

	bx2 = bx;
	by2 = by;

	if ((efenceGlobs.fenceGrid[efenceGlobs.level->width * by + bx].flags & FENCEGRID_FLAG_POWERED) &&
		!ElectricFence_HasBuilding(efenceGlobs.level, bx, by, false))
	{
		if (efenceGlobs.fenceGrid[efenceGlobs.level->width * by + bx].efence == nullptr) {
			for (uint32 i = 0; i < 4; i++) {
				uint32 cx = bx + DIRECTIONS[i].x;
				uint32 cy = by + DIRECTIONS[i].y;
				ElectricFence_Block* efence = efenceGlobs.fenceGrid[efenceGlobs.level->width * cy + cx].efence;
				if (efence != nullptr && efence->timer <= 0.0f) {
					Map3D_BlockToWorldPos(efenceGlobs.level->map, cx, cy, &wPos.x, &wPos.y);
					dist = Gods98::Maths_Vector2DDistance(&wObjectPos, &wPos);
					if (dist < minDist || 0.0f == minDist) {
						minDist = dist;
						dirTarget = i;
						success = true;
					}
				}
			}
			if (success) {
				bx2 += DIRECTIONS[dirTarget].x;
				by2 += DIRECTIONS[dirTarget].y;
			}
		}
		else if (efenceGlobs.fenceGrid[efenceGlobs.level->width * by + bx].efence->timer <= 0.0f) {
			success = true;
		}

		if (success) {
			ElectricFence_SparkObject(liveObj, &wObjectPos, bx, by);
			ElectricFence_ChainBeamsFromBuildingOrBlock(nullptr, bx2, by2);

			const uint32 weaponID = Weapon_GetWeaponIDByName("FenceSpark");
			const real32 rechargeTime = Weapon_GetRechargeTime(weaponID);
			efenceGlobs.fenceGrid[efenceGlobs.level->width * by2 + bx2].efence->timer = rechargeTime;
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @0040e0c0>

void __cdecl LegoRR::ElectricFence_SparkObject(LegoObject* liveObj, const Point2F* objWorldPos, uint32 bx, uint32 by)
{
	Point2F dir2D;
	Vector3F wPos;
	Vector3F dir;
	Vector3F objPos;

	Map3D_BlockToWorldPos(efenceGlobs.level->map, bx, by, &wPos.x, &wPos.y);
	wPos.z = Map3D_GetWorldZ(efenceGlobs.level->map, wPos.x, wPos.y);
	objPos.x = objWorldPos->x;
	objPos.y = objWorldPos->y;
	objPos.z = Map3D_GetWorldZ(efenceGlobs.level->map, objWorldPos->x, objWorldPos->y) - StatsObject_GetCollHeight(liveObj) * 0.5f;
	Gods98::Maths_Vector3DSubtract(&dir, &objPos, &wPos);
	Effect_Spawn_ElectricFenceBeam(false, wPos.x, wPos.y, wPos.z, dir.x, dir.y, dir.z);
	dir2D.x = dir.x;
	dir2D.y = dir.y;
	Weapon_GenericDamageObject(liveObj, Weapon_GetWeaponIDByName("FenceSpark"), true, 0.0f, &dir2D);
	LegoObject_StartCrumbling(liveObj);
}

// <LegoRR.exe @0040e1e0>

bool32 __cdecl LegoRR::ElectricFence_IsBlockBetweenConnection(Lego_Level* level, uint32 bx, uint32 by)
{
	const Point2I DIRECTIONS[DIRECTION__COUNT] = {
		{  0,  1 },
		{  1,  0 },
		{  0, -1 },
		{ -1,  0 },
	};

	if (efenceGlobs.fenceGrid == nullptr ||
		efenceGlobs.fenceGrid[efenceGlobs.level->width * by + bx].efence != nullptr ||
		ElectricFence_HasBuilding(level, bx, by, false))
	{
		return false;
	}

	for (uint32 i = 0; i < _countof(DIRECTIONS); i++) {
		sint32 bxOff = (sint32)bx + DIRECTIONS[i].x;
		sint32 byOff = (sint32)by + DIRECTIONS[i].y;

		if (efenceGlobs.fenceGrid[efenceGlobs.level->width * byOff + bxOff].efence != nullptr ||
			ElectricFence_HasBuilding(level, bxOff, byOff, false))

		{
			uint32 flip = (i - 2) & 3;
			sint32 bx2 = DIRECTIONS[flip].x + (sint32)bx;
			sint32 by2 = DIRECTIONS[flip].y + (sint32)by;

			if (efenceGlobs.fenceGrid[efenceGlobs.level->width * by2 + bx2].efence != nullptr ||
				(ElectricFence_HasBuilding(level, bx2, by2, false) &&
				 !ElectricFence_HasBuilding(level, bxOff, byOff, false)))

			{
				return true;
			}
		}
	}
	return false;
}

// <LegoRR.exe @0040e350>
void __cdecl LegoRR::ElectricFence_AddOrRemoveEStud(Lego_Level* level, uint32 bx, uint32 by, bool32 addNew)
{
	if (efenceGlobs.fenceGrid != nullptr) {
		if (addNew) {
			if (efenceBlockValue(bx, by).estudObject == nullptr) {
				Point2F wPos2D;
				Map3D_BlockToWorldPos(level->map, bx, by, &wPos2D.x, &wPos2D.y);
				efenceBlockValue(bx, by).estudObject = LegoObject_CreateInWorld(legoGlobs.contElectricFenceStud,
																LegoObject_ElectricFenceStud, (LegoObject_ID)0, 0,
																wPos2D.x, wPos2D.y, 0.0f);
			}
		}
		else {
			if (efenceBlockValue(bx, by).estudObject != nullptr) {
				LegoObject_Remove(efenceBlockValue(bx, by).estudObject);
				efenceBlockValue(bx, by).estudObject = nullptr;
				efenceBlockValue(bx, by).flags = FENCEGRID_FLAG_NONE;
			}
		}
	}
}

// <LegoRR.exe @0040e460>
bool32 __cdecl LegoRR::ElectricFence_HasFence(sint32 bx, sint32 by)
{
	return (efenceBlockValue(bx, by).efence != nullptr);
}

#pragma endregion
