// Water.cpp : 
//

#include "../Gods98/Maths.h"

#include "Lego.h"

#include "Water.h"
VC5_SYMPAD_Y(7, 900009);

// Counter compensation for this file's include spellings (VC5_SYMPAD, see common.h).
VC5_SYMPAD_Y(27, 0);

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @00549520>
__declspec(selectany) Water_Globs waterGlobs = { 0 };
}

VC5_SYMPAD_Y(4, 7301);

#pragma endregion

/**********************************************************************************
 ******** Macros
 **********************************************************************************/

#pragma region Macros

#define WATER_USENEWFLOODFILL	true

/// POINTER MATH: Cast to ptrdiff_t before subtraction to avoid C++ pointer math conversion.
#define poolIndex(pool)			((uint32)((ptrdiff_t)(pool) - (ptrdiff_t)waterGlobs.poolList) / sizeof(Water_Pool))


#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @0046db90>

void __cdecl LegoRR::Water_Initialise(Gods98::Container* contRoot, Lego_Level* level)
{
	uint32 bx, by, i;
	uint32 rowStart, rowEnd;
	Water_Pool* pool;
	Water_Pool* main;
	Water_Pool* removed;

	waterGlobs.poolCount = 0;
	waterGlobs.mergeCount = 0;
	waterGlobs.digDepth = level->DigDepth;

	for (by = 0; by < level->height; by++) {
		rowEnd = 0;
		rowStart = 0;
		for (bx = 0; bx < level->width; bx++) {
			if (level->blocks[by * level->width + bx].terrain == Lego_SurfaceType_Water) {
				if (rowStart == rowEnd) rowStart = bx;
				rowEnd = bx + 1;
			}
			else {
				if (rowStart != rowEnd) {
					if (pool = Water_FindPoolAndMergeRows(by, rowStart, rowEnd)) {
						Water_AddPoolRowBlocks(pool, by, rowStart, rowEnd);
					}
					else {
						Water_AddPool(by, rowStart, rowEnd);
					}
				}
				rowEnd = 0;
				rowStart = 0;
			}
		}
	}

	for (i = 0; i < waterGlobs.mergeCount; i++) {
		main = waterGlobs.mergeList[i].mainPool;
		removed = waterGlobs.mergeList[i].removedPool;
		if (removed->blockCount) {
			std::memcpy(&main->blocks[main->blockCount], removed->blocks, sizeof(Point2F) * removed->blockCount);
			main->blockCount += removed->blockCount;
			removed->blockCount = 0;
		}
	}

	std::qsort(waterGlobs.poolList, waterGlobs.poolCount, sizeof(Water_Pool), Water_QsortComparePools);

	for (i = 0; i < waterGlobs.poolCount; i++) {
		if (waterGlobs.poolList[i].blockCount == 0) waterGlobs.poolCount = i;
	}

	Water_InitPoolDrains(contRoot, level);
	Water_InitVertices(contRoot, level);
}

// <LegoRR.exe @0046dd10>
void __cdecl LegoRR::Water_InitPoolDrains(Gods98::Container* contRoot, Lego_Level* level)
{
	const Point2F DIRECTIONS[4] = {
		{  0.0f, -1.0f },
		{  1.0f,  0.0f },
		{  0.0f,  1.0f },
		{ -1.0f,  0.0f },
	};

	for (uint32 i = 0; i < waterGlobs.poolCount; i++) {
		Water_Pool* pool = &waterGlobs.poolList[i];

		pool->drainCount = 0;

		for (uint32 j = 0; j < pool->blockCount; j++) {

			for (uint32 dir = 0; dir < 4; dir++) {
				/// FIXME: REAL TO INT COORDINATES
				const sint32 bx = static_cast<sint32>(pool->blocks[j].x + DIRECTIONS[dir].x);
				const sint32 by = static_cast<sint32>(pool->blocks[j].y + DIRECTIONS[dir].y);

				if (bx >= 0 && bx < (sint32)level->width &&
					by >= 0 && by < (sint32)level->height &&
					(blockValue(level, bx, by).terrain != Lego_SurfaceType_Water) &&
					(blockValue(level, bx, by).terrain != Lego_SurfaceType_Immovable))
				{
					Error_FatalF(pool->drainCount >= WATER_MAXPOOLDRAINS, "Ran out of water pool drains for pool at index %i", i);
					
					Error_DebugF("Adding drain (%i,%i) %s\n", bx, by, legoGlobs.surfaceName[blockValue(level, bx, by).terrain]);
					
					pool->drainList[pool->drainCount].blockIndex = j;
					pool->drainList[pool->drainCount].direction = (Direction)dir;
					pool->drainCount++;
					break;
				}
			}
		}
	}
}

// <LegoRR.exe @0046de80>

void __cdecl LegoRR::Water_InitVertices(Gods98::Container* contRoot, Lego_Level* level)
{
	Point2F DIRECTIONS[4] = {
		{ 0.0f, 0.0f },
		{ 1.0f, 0.0f },
		{ 1.0f, 1.0f },
		{ 0.0f, 1.0f },
	};
	uint32 FACEDATA[6] = { 0, 1, 3, 1, 2, 3 };
	Vector3F normal = { 0.0f, 0.0f, -1.0f };
	real32 TU_COORDS[4] = { 0.0f, 1.0f, 1.0f, 0.0f };
	real32 TV_COORDS[4] = { 0.0f, 0.0f, 1.0f, 1.0f };
	Vector3F vertPoses[4];
	Vertex vertices[4];
	uint32 i, j, k, groupID;
	Water_Pool* pool;

	for (i = 0; i < waterGlobs.poolCount; i++) {
		pool = &waterGlobs.poolList[i];

		pool->highWaterLevel = -10000.0f;

		for (j = 0; j < pool->blockCount; j++) {
			Map3D_GetBlockVertexPositions(level->map, (uint32)pool->blocks[j].x, (uint32)pool->blocks[j].y, vertPoses);
			for (k = 0; k < 4; k++) {
				if (level->blocks[(sint32)(pool->blocks[j].y + DIRECTIONS[k].y) * level->width + (sint32)(pool->blocks[j].x + DIRECTIONS[k].x)].predug == Lego_PredugType_Wall) {
					if (vertPoses[k].z > pool->highWaterLevel) pool->highWaterLevel = vertPoses[k].z;
				}
				else {
					pool->flags |= WATER_FLAG_VISIBLE;
				}
			}
		}

		pool->currWaterLevel = pool->highWaterLevel;

		pool->contMeshTrans = Gods98::Container_MakeMesh2(contRoot, Gods98::Container_MeshType::Transparent);
		Gods98::Container_Hide(pool->contMeshTrans, !(pool->flags & WATER_FLAG_VISIBLE));

		for (j = 0; j < pool->blockCount; j++) {
			groupID = Gods98::Container_Mesh_AddGroup(pool->contMeshTrans, 4, 2, 3, FACEDATA);
			Gods98::Container_Mesh_SetColourAlpha(pool->contMeshTrans, groupID, 0.0f, 0.3f, 0.8f, 0.6f);

			Map3D_GetBlockVertexPositions(level->map, (uint32)pool->blocks[j].x, (uint32)pool->blocks[j].y, vertPoses);
			for (k = 0; k < 4; k++) {
				vertices[k].position.x = vertPoses[k].x;
				vertices[k].position.y = vertPoses[k].y;
				vertices[k].position.z = pool->highWaterLevel;
				vertices[k].normal = normal;
				vertices[k].colour = 0;
				vertices[k].tu = TU_COORDS[k];
				vertices[k].tv = TV_COORDS[k];
			}
			Gods98::Container_Mesh_SetVertices(pool->contMeshTrans, j, 0, 4, vertices);
		}
	}
}

// <LegoRR.exe @0046e1c0>

void __cdecl LegoRR::Water_ChangeViewMode_removed(bool32 isFPViewMode)
{
	void __cdecl vcm_00484c90(Gods98::Container* cont, int zero, real32 a, real32 b); // File_ErrorFile (logf_removed)
	for (uint32 i = 0; i < waterGlobs.poolCount; i++) {
		if (isFPViewMode) {
			vcm_00484c90(waterGlobs.poolList[i].contMeshTrans, 0, 0.120000005f, 0.32f);
		}
		else {
			vcm_00484c90(waterGlobs.poolList[i].contMeshTrans, 0, 0.0f, 0.0f);
		}
	}
}

// <LegoRR.exe @0046e220>

void __cdecl LegoRR::Water_DestroyWallComplete(Lego_Level* level, uint32 bx, uint32 by)
{
	const Point2I VERT_OFFSETS[4] = {
		{ 0, 1 },
		{ 1, 2 },
		{ 2, 3 },
		{ 3, 0 },
	};

	Vector3F vertPoses[4];

	uint32 drainIndex;
	Water_Pool* pool = Water_FindPoolDrain(bx, by, &drainIndex);
	if (pool != nullptr) {
		pool->flags &= ~WATER_FLAG_SETTLED;
		pool->flags |= WATER_FLAG_VISIBLE;

		Container_Hide(pool->contMeshTrans, false);

		Water_PoolDrain* drain = &pool->drainList[drainIndex];
		drain->active = true;
		drain->elapsedTotal = 0.0f;
		drain->elapsedIdle = 0.0f;

		const uint32 bx_coord = static_cast<uint32>(pool->blocks[drain->blockIndex].x);
		const uint32 by_coord = static_cast<uint32>(pool->blocks[drain->blockIndex].y);
		Map3D_GetBlockVertexPositions(level->map, bx_coord, by_coord, vertPoses);

		const Direction dir = drain->direction;
		float a = -vertPoses[VERT_OFFSETS[dir].x].z;
		float b = -vertPoses[VERT_OFFSETS[dir].y].z;
		drain->drainWaterLevel = -((a < b) ? a : b);
	}
}

// <LegoRR.exe @0046e330>
void __cdecl LegoRR::Water_DamBlock(uint32 bx, uint32 by)
{
	uint32 drainIndex;
	Water_Pool* pool = Water_FindPoolDrain(bx, by, &drainIndex);

	if (pool != nullptr) {
		pool->flags &= ~WATER_FLAG_FULL; // Not draining?
		pool->flags |= WATER_FLAG_VISIBLE;

		Gods98::Container_Hide(pool->contMeshTrans, false);
		pool->drainList[drainIndex].active = false;
	}
}

// <LegoRR.exe @0046e390>

void __cdecl LegoRR::Water_Update(Lego_Level* level, real32 elapsedGame)
{
	uint32 numActiveDrains = 0;
	uint32 i, j, k;
	Water_Pool* pool;
	Water_PoolDrain* drain;
	bool32 lowering, rising, elapseDown;
	real32 lowestWaterLevel, waterLevelDiff;
	Vertex vertices[4];

	for (i = 0; i < waterGlobs.poolCount; i++) {
		pool = &waterGlobs.poolList[i];

		lowering = false;
		lowestWaterLevel = pool->highWaterLevel;
		rising = true;
		if (pool->flags & WATER_FLAG_FULL) rising = false;

		for (j = 0; j < pool->drainCount; j++) {
			drain = &pool->drainList[j];
			elapseDown = false;
			if (!drain->active || pool->currWaterLevel > drain->drainWaterLevel) {
				elapseDown = true;
			}
			else {
				if (lowestWaterLevel < drain->drainWaterLevel) lowestWaterLevel = drain->drainWaterLevel;
				rising = false;
				numActiveDrains++;
				lowering = true;
				if (pool->currWaterLevel == drain->drainWaterLevel) elapseDown = true;
			}

			// Stock 0x0046e390 computes the increment inside the drain loop.
			waterLevelDiff = elapsedGame * 1.5f;
			drain->elapsedTotal += waterLevelDiff;
			if (elapseDown) drain->elapsedIdle = (elapsedGame * 0.5f) + drain->elapsedIdle;

			if (drain->elapsedTotal > 240.0f) drain->elapsedTotal = 240.0f;
			if (drain->elapsedIdle > 240.0f) drain->elapsedIdle = 240.0f;
		}

		if (pool->flags & WATER_FLAG_SETTLED) lowering = false;

		if (lowering || rising) {
			real32 digDepth = level->DigDepth; // stock loads DigDepth before the subtraction
			waterLevelDiff = (pool->currWaterLevel - pool->highWaterLevel) / digDepth;

			if (lowering) {
				pool->flags &= ~WATER_FLAG_FULL;
				pool->currWaterLevel += ((real32)numActiveDrains * elapsedGame * 0.3f) / (waterLevelDiff + 1.0f);
				if (pool->currWaterLevel >= lowestWaterLevel) {
					pool->currWaterLevel = lowestWaterLevel;
					pool->flags |= WATER_FLAG_SETTLED;
				}
			}
			else {
				pool->flags &= ~WATER_FLAG_SETTLED;
				pool->currWaterLevel -= elapsedGame * 0.05f;
				if (pool->currWaterLevel <= lowestWaterLevel) {
					pool->currWaterLevel = lowestWaterLevel;
					pool->flags |= WATER_FLAG_FULL;
				}
			}

			// Stock's multiplier is 0x3ECCCCCE, the single-precision fold of (0.6f - 0.2f), one ulp above 0.4f.
			Gods98::Container_SetColourAlpha(pool->contMeshTrans, 0.0f, 0.3f, 0.8f, 0.6f - waterLevelDiff * (0.6f - 0.2f));

			for (j = 0; j < pool->blockCount; j++) {
				Gods98::Container_Mesh_GetVertices(pool->contMeshTrans, j, 0, 4, vertices);
				for (k = 0; k < 4; k++) {
					vertices[k].position.z = pool->currWaterLevel;
				}
				Gods98::Container_Mesh_SetVertices(pool->contMeshTrans, j, 0, 4, vertices);
			}
		}
	}
	// Stock 0x0046e390 pushes elapsedGame as an extra, unused argument. Passed through a cast so
	// Water.h keeps its prototype (changing it shifts VC5 codegen in Game.cpp).
	((void (__cdecl*)(Lego_Level*, real32))Water_UpdateNotHotBlocks)(level, elapsedGame);
}

// <LegoRR.exe @0046e610>

void __cdecl LegoRR::Water_UpdateNotHotBlocks(Lego_Level* level)
{
	Vector3F DIRECTIONS[4] = { { 0.0f, 1.0f, 0.0f }, { 1.0f, 0.0f, 0.0f }, { 0.0f, -1.0f, 0.0f }, { -1.0f, 0.0f, 0.0f } };
	uint32 VERT_OFFSETS[4][2] = { { 0, 1 }, { 1, 2 }, { 2, 3 }, { 3, 0 } };
	uint32 i, j;
	Water_Pool* pool;
	Water_PoolDrain* drain;
	Vector3F vertPoses[4];
	Vector3F pos, ray;
	sint32 bx, by;
	real32 dist, dist2;

	for (i = 0; i < waterGlobs.poolCount; i++) {
		pool = &waterGlobs.poolList[i];
		for (j = 0; j < pool->drainCount; j++) {
			drain = &pool->drainList[j];

			Map3D_GetBlockVertexPositions(level->map, (uint32)pool->blocks[drain->blockIndex].x, (uint32)pool->blocks[drain->blockIndex].y, vertPoses);
			dist = drain->elapsedTotal;
			Gods98::Maths_Vector3DScale(&ray, &DIRECTIONS[drain->direction], dist);
			Gods98::Maths_Vector3DAdd(&pos, &vertPoses[VERT_OFFSETS[drain->direction][0]], &vertPoses[VERT_OFFSETS[drain->direction][1]]);
			Gods98::Maths_Vector3DScale(&pos, &pos, 0.5f);
			Gods98::Maths_Vector3DAdd(&pos, &pos, &ray);
			Map3D_WorldToBlockPos_NoZ(level->map, pos.x, pos.y, &bx, &by);
			Level_Block_SetNotHot(level, bx, by, true);

			Map3D_GetBlockVertexPositions(level->map, (uint32)pool->blocks[drain->blockIndex].x, (uint32)pool->blocks[drain->blockIndex].y, vertPoses);
			dist2 = drain->elapsedIdle;
			Gods98::Maths_Vector3DScale(&ray, &DIRECTIONS[drain->direction], dist2);
			Gods98::Maths_Vector3DAdd(&pos, &vertPoses[VERT_OFFSETS[drain->direction][0]], &vertPoses[VERT_OFFSETS[drain->direction][1]]);
			Gods98::Maths_Vector3DScale(&pos, &pos, 0.5f);
			Gods98::Maths_Vector3DAdd(&pos, &pos, &ray);
			Map3D_WorldToBlockPos_NoZ(level->map, pos.x, pos.y, &bx, &by);
			Level_Block_SetNotHot(level, bx, by, false);
		}
	}
}
VC5_SYMPAD_Y(1, 847);

// <LegoRR.exe @0046e8a0>
LegoRR::Water_Pool* __cdecl LegoRR::Water_FindPoolDrain(uint32 bx, uint32 by, OPTIONAL OUT uint32* drainIndex)
{
	Point2F DIRECTIONS[4] = {
		{  0.0f, -1.0f },
		{  1.0f,  0.0f },
		{  0.0f,  1.0f },
		{ -1.0f,  0.0f },
	};
	uint32 i, j;
	Water_Pool* pool;

	for (i = 0; i < waterGlobs.poolCount; i++) {
		pool = &waterGlobs.poolList[i];
		for (j = 0; j < pool->drainCount; j++) {
			Point2F pos;
			Water_PoolDrain* drain = &pool->drainList[j];
			const Point2F* dir = &DIRECTIONS[drain->direction];
			const Point2F* blk = &pool->blocks[drain->blockIndex];
			Gods98::Maths_Vector2DAdd(&pos, dir, blk);
			if (bx == (uint32)pos.x && by == (uint32)pos.y)
			{
				if (drainIndex) *drainIndex = j;
				return pool;
			}
		}
	}
	return nullptr;
}

// DATA: const Water_Pool*
// <LegoRR.exe @0046e9a0>
sint32 __cdecl LegoRR::Water_QsortComparePools(const void* a, const void* b)
{
	const Water_Pool* wa = (const Water_Pool*)a;
	const Water_Pool* wb = (const Water_Pool*)b;

	if (wa->blockCount > wb->blockCount)
		return -1;
	if (wa->blockCount < wb->blockCount)
		return 1;
	return 0;
}

// <LegoRR.exe @0046e9d0>

LegoRR::Water_Pool* __cdecl LegoRR::Water_FindPoolAndMergeRows(uint32 by, uint32 bxRowStart, uint32 bxRowEnd)
{
	Water_Pool* mainPool = nullptr;
	if (by > 0) {
		by--;
		for (uint32 bx = bxRowStart; bx < bxRowEnd; bx++) {
			for (uint32 i = 0; i < waterGlobs.poolCount; i++) {
				Water_Pool* pool = &waterGlobs.poolList[i];
				for (uint32 j = 0; j < pool->blockCount; j++) {
					if (static_cast<real32>(bx)     == pool->blocks[j].x &&
						static_cast<real32>(by) == pool->blocks[j].y)
					{
						if (mainPool == nullptr) {
							mainPool = pool;
						}
						else if (mainPool != pool) {
							waterGlobs.mergeList[waterGlobs.mergeCount].mainPool = mainPool;
							waterGlobs.mergeList[waterGlobs.mergeCount].removedPool = pool;
							waterGlobs.mergeCount++;
						}
					}
				}
			}
		}
	}
	return mainPool;
}

// <LegoRR.exe @0046ead0>
void __cdecl LegoRR::Water_AddPoolRowBlocks(Water_Pool* pool, uint32 by, uint32 bxRowStart, uint32 bxRowEnd)
{
	for (uint32 bx = bxRowStart; bx < bxRowEnd; bx++) {
		Error_FatalF(pool->blockCount >= WATER_MAXPOOLBLOCKS, "Ran out of water pool blocks for pool at index %i",
					 poolIndex(pool));

		/// FIXME: REAL TO INT COORDINATES
		pool->blocks[pool->blockCount].x = static_cast<real32>(bx);
		pool->blocks[pool->blockCount].y = static_cast<real32>(by);
		pool->blockCount++;
	}
}

// <LegoRR.exe @0046eb30>
void __cdecl LegoRR::Water_AddPool(uint32 by, uint32 bxRowStart, uint32 bxRowEnd)
{
	Error_Fatal(waterGlobs.poolCount >= WATER_MAXPOOLS, "Ran out of pool entries");

	Water_Pool* pool = &waterGlobs.poolList[waterGlobs.poolCount];
	pool->blockCount = 0;
	Water_AddPoolRowBlocks(pool, by, bxRowStart, bxRowEnd);

	waterGlobs.poolCount++;
}

#pragma endregion
