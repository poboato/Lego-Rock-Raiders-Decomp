// Erosion.cpp : 
//

#include "../Gods98/Maths.h"

#include "Effects.h"
#include "Info.h"
#include "Construction.h"
#include "Lego.h"

#include "Erode.h"
// Counter compensation for this file's include spellings (VC5_SYMPAD, see common.h).
VC5_SYMPAD_Y(42, 0);

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @004c7eb0>
Erosion_Globs erosionGlobs;
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @0040e930>

void __cdecl LegoRR::Erosion_Initialise(real32 triggerTime, real32 erodeTime, real32 lockTime)
{
	real32 e = erodeTime * STANDARD_FRAMERATE;
	uint32 i;
	VC5_SYMPAD_Y(1, 37);

	erosionGlobs.triggerTime = triggerTime * STANDARD_FRAMERATE;
	erosionGlobs.erodeTime = e * 0.2f;
	erosionGlobs.lockTime = lockTime * STANDARD_FRAMERATE;
	erosionGlobs.lavaBlockCount = 0;
	for (i = 0; i < EROSION_MAXERODEBLOCKS; i++) {
		erosionGlobs.activeUsed[i] = false;
	}
	for (i = 0; i < EROSION_MAXLOCKEDBLOCKS; i++) {
		erosionGlobs.lockedUsed[i] = false;
	}
}

// <LegoRR.exe @0040e990>
bool32 __cdecl LegoRR::Erosion_GetFreeActiveIndex(OUT uint32* index)
{
	for (uint32 i = 0; i < EROSION_MAXERODEBLOCKS; i++) {
		if (!erosionGlobs.activeUsed[i]) {
			*index = i;
			return true;
		}
	}
	return false;
}

VC5_SYMPAD_Y(9, 84);
// <LegoRR.exe: address not established>

VC5_SYMPAD_Y(258, 87);
real32 __cdecl LegoRR::Erosion_GetBlockErodeRate(const Point2I* blockPos)
{
	Lego_Level* level = legoGlobs.currLevel;
	sint32 diff = 6 - level->blocks[level->width * blockPos->y + blockPos->x].erodeSpeed;

	return (real32)diff * erosionGlobs.erodeTime * 25.0f;
}

// The symbol-counter phase picks stock's imul operand order (blockPos->y first) in AddActiveBlock; 15+17 restores it after.
VC5_SYMPAD_Y(15, 108);
// <LegoRR.exe @0040ea10>
void __cdecl LegoRR::Erosion_AddActiveBlock(const Point2I* blockPos, sint32 erodeStage)
{
	Lego_Level* level = Lego_GetLevel(); // stock 0x0040ea10 loads the level before the index search
	uint32 erodeIndex;
	if (Erosion_GetFreeActiveIndex(&erodeIndex)) {
		blockValue(level, blockPos->x, blockPos->y).erodeStage = (uint8)erodeStage;

		erosionGlobs.activeBlocks[erodeIndex] = *blockPos;
		// Set the timer to the beginning of the specified erode stage.

		erosionGlobs.activeTimers[erodeIndex] = (Erosion_GetBlockErodeRate(blockPos) / (real32)(uint32)(erodeStage + 1)); // stock converts erodeStage + 1 as unsigned

		erosionGlobs.activeUsed[erodeIndex] = true;

		// Erosion lava blocks both mark actively eroding blocks, and source blocks for adjacent erosion.
		Erosion_AddOrRemoveLavaBlock(blockPos, true);
	}
}
VC5_SYMPAD_Y(17, 130);

// <LegoRR.exe @0040eab0>
void __cdecl LegoRR::Erosion_Update(real32 elapsedWorld)
{

	// Stock body: (sint16) random start, stage = timer/rate*4 as a signed char (no clamp, no 4-),
	// one Vector3DRandom, stage 0 completes the block.
	Lego_Level* level = Lego_GetLevel();
	sint32 rng = (sint16)Gods98::Maths_Rand();
	uint32 erodeIndex, i;
	Point2I* bp;
	Point2I blockPos;
	char lastStage, nextStage;
	Vector3F effectPos, effectDir;

	if ((erosionGlobs.updateTime += elapsedWorld) > erosionGlobs.triggerTime) {
		if (Erosion_GetFreeActiveIndex(&erodeIndex)) {
			for (i = 0; i < erosionGlobs.lavaBlockCount; i++) {
				if (Erosion_FindAdjacentBlockPos(&erosionGlobs.lavaBlockList[(rng + i) % erosionGlobs.lavaBlockCount], &blockPos)) {
					if (Level_Block_IsPath(&blockPos) && !(blockValue(level, blockPos.x, blockPos.y).flags2 & BLOCK2_ERODEPATHDELAY)) {
						Erosion_AddLockedBlock(&blockPos);
						blockValue(level, blockPos.x, blockPos.y).flags2 |= BLOCK2_ERODEPATHDELAY;
					}
					else {
						blockValue(level, blockPos.x, blockPos.y).flags2 &= ~BLOCK2_ERODEPATHDELAY;
						erosionGlobs.activeBlocks[erodeIndex] = blockPos;
						erosionGlobs.activeTimers[erodeIndex] = Erosion_GetBlockErodeRate(&erosionGlobs.activeBlocks[erodeIndex]);
						erosionGlobs.activeUsed[erodeIndex] = true;
						blockValue(level, blockPos.x, blockPos.y).erodeStage = 0;
						Erosion_AddOrRemoveLavaBlock(&blockPos, true);
						Info_Send(Info_LavaErode, nullptr, nullptr, &blockPos);
						break;
					}
				}
			}
		}
		erosionGlobs.updateTime = 0.0f;
	}

	for (i = 0; i < EROSION_MAXERODEBLOCKS; i++) {
		bp = &erosionGlobs.activeBlocks[i]; // block pointer taken before the used test (sets VC5's induction order)
		if (erosionGlobs.activeUsed[i]) {
			lastStage = (char)((erosionGlobs.activeTimers[i] / Erosion_GetBlockErodeRate(bp)) * 4.0f);
			erosionGlobs.activeTimers[i] -= elapsedWorld;
			nextStage = (char)((erosionGlobs.activeTimers[i] / Erosion_GetBlockErodeRate(bp)) * 4.0f);
			if (nextStage != lastStage) {
				blockValue(level, bp->x, bp->y).erodeStage = 4 - nextStage;
				Map3D_BlockToWorldPos(level->map, bp->x, bp->y, &effectPos.x, &effectPos.y);
				effectPos.z = Map3D_GetWorldZ(level->map, effectPos.x, effectPos.y);
				Gods98::Maths_Vector3DRandom(&effectDir);
				effectDir.z = 0.0f;
				switch (nextStage) {
				case 0:
					erosionGlobs.activeUsed[i] = false;
					blockValue(level, bp->x, bp->y).terrain = Lego_SurfaceType_Lava;
					Effect_Spawn_Particle(MISCOBJECT_LAVAEROSIONSMOKE1, &effectPos, &effectDir);
					break;
				case 1:
					Effect_Spawn_Particle(MISCOBJECT_LAVAEROSIONSMOKE2, &effectPos, &effectDir);
					break;
				case 2:
					Effect_Spawn_Particle(MISCOBJECT_LAVAEROSIONSMOKE3, &effectPos, &effectDir);
					break;
				case 3:
					Effect_Spawn_Particle(MISCOBJECT_LAVAEROSIONSMOKE4, &effectPos, &effectDir);
					break;
				}
				Level_BlockUpdateSurface(level, bp->x, bp->y, 0);
			}
		}
	}

	for (i = 0; i < EROSION_MAXLOCKEDBLOCKS; i++) {
		if (erosionGlobs.lockedUsed[i]) {
			erosionGlobs.lockedTimers[i] -= elapsedWorld;
			if (erosionGlobs.lockedTimers[i] < 0.0f) {
				erosionGlobs.lockedUsed[i] = false;
			}
		}
	}

}

// <LegoRR.exe @0040ee00>
void __cdecl LegoRR::Erosion_AddLockedBlock(const Point2I* blockPos)
{
	for (uint32 i = 0; i < EROSION_MAXLOCKEDBLOCKS; i++) {
		if (!erosionGlobs.lockedUsed[i]) {
			erosionGlobs.lockedBlocks[i] = *blockPos;
			erosionGlobs.lockedTimers[i] = erosionGlobs.lockTime;
			erosionGlobs.lockedUsed[i] = true;
			break;
		}
	}
}

// <LegoRR.exe @0040ee50>

void __cdecl LegoRR::Erosion_AddOrRemoveLavaBlock(const Point2I* blockPos, bool32 add)
{
	// Stock 0x0040ee50: add case first, flag before count, no activeUsed check on removal.
	// The two searches are written as for (;;) with the bound test at the end of the body and an entry
	// pointer: that gives stock's 'jae done; jmp loop' latch and a pointer based on .x.
	Lego_Level* level = Lego_GetLevel();

	if (add) {
		if (!(blockValue(level, blockPos->x, blockPos->y).flags1 & BLOCK1_ERODEACTIVE)) {
			if (erosionGlobs.lavaBlockCount < EROSION_MAXLAVABLOCKS) {
				erosionGlobs.lavaBlockList[erosionGlobs.lavaBlockCount] = *blockPos;
				erosionGlobs.lavaBlockCount++;
				Level_Block_RemovePath(blockPos);
				blockValue(level, blockPos->x, blockPos->y).flags1 |= BLOCK1_ERODEACTIVE;
			}
		}
	}
	else {
		{
			uint32 i = 0;
			if (i < erosionGlobs.lavaBlockCount) for (;;) {
				const Point2I* entry = &erosionGlobs.lavaBlockList[i];
				if (blockPos->x == entry->x && blockPos->y == entry->y) {
					erosionGlobs.lavaBlockCount--;
					erosionGlobs.lavaBlockList[i] = erosionGlobs.lavaBlockList[erosionGlobs.lavaBlockCount];
					blockValue(level, blockPos->x, blockPos->y).flags1 &= ~BLOCK1_ERODEACTIVE;
					break;
				}
				i++;
				if (i >= erosionGlobs.lavaBlockCount) break;
			}
		}
		{
			uint32 i = 0;
			for (;;) {
				const Point2I* entry = &erosionGlobs.activeBlocks[i];
				if (blockPos->x == entry->x && blockPos->y == entry->y) {
					erosionGlobs.activeUsed[i] = false;
					break;
				}
				i++;
				if (i >= EROSION_MAXERODEBLOCKS) break;
			}
		}
		Erosion_AddLockedBlock(blockPos);
	}
}

// <LegoRR.exe @0040efb0>
bool32 __cdecl LegoRR::Erosion_IsBlockLocked(const Point2I* blockPos)
{
	bool32 *pLockState;
	Point2I *pLockBlock;
	
	pLockBlock = erosionGlobs.lockedBlocks;
	pLockState = erosionGlobs.lockedUsed;
	while ((*pLockState == FALSE || (blockPos->x != pLockBlock->x)) || (blockPos->y != pLockBlock->y)) {
		pLockState = pLockState + 1;
		pLockBlock = pLockBlock + 1;
		if (pLockState >= (bool32 *)((int)erosionGlobs.lockedUsed + 4000)) {
			return 0;
		}
	}
	return TRUE;
}

VC5_SYMPAD_Y(24, 900264);

// <LegoRR.exe @0040f000>
bool32 __cdecl LegoRR::Erosion_FindAdjacentBlockPos(const Point2I* blockPos, OUT Point2I* adjacentblockPos)
{
	const Point2I DIRECTIONS[DIRECTION__COUNT] = {
		{  0, -1 },
		{  1,  0 },
		{  0,  1 },
		{ -1,  0 },
	};

	Lego_Level* level = Lego_GetLevel();

	// The block needs to be adjacent to lava.
	if (blockValue(level, blockPos->x, blockPos->y).terrain != Lego_SurfaceType_Lava) {
		return false;
	}

	/// TODO: Consider using RNG to determine the first directions to check.
	//const uint32 rng = (uint32)Gods98::Maths_Rand();

	for (uint32 i = 0; i < _countof(DIRECTIONS); i++) {
		/// TODO: Consider using RNG to determine the first directions to check.
		//const uint32 dirIndex = (rng + i) % _countof(DIRECTIONS);
		const uint32 dirIndex = i;

		adjacentblockPos->x = blockPos->x + DIRECTIONS[dirIndex].x;
		adjacentblockPos->y = blockPos->y + DIRECTIONS[dirIndex].y;

		Lego_Block* block = &blockValue(level, adjacentblockPos->x, adjacentblockPos->y);

		if (!(block->flags1 & BLOCK1_ERODEACTIVE) && (block->flags1 & BLOCK1_FLOOR) &&
			block->erodeSpeed != 0 && !Erosion_IsBlockLocked(adjacentblockPos))
		{
			return true;
		}
	}
	return false;
}

#pragma endregion
