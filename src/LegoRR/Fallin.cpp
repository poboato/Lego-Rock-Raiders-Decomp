// Fallin.cpp : 
//

#include "../Gods98/Maths.h"

#include "SFX.h"
#include "Effects.h"
#include "Info.h"
#include "Lego.h"
#include "Fallin.h"

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @004a1ee4>
Fallin_Globs fallinGlobs = { 4 };
// <LegoRR.exe @004d78c4>
real32 s_fallinUpdateTimer;
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @0040f0e0>

void __cdecl LegoRR::Fallin_Update(real32 elapsedWorld)
{
	Map3D* map = noinline(Lego_GetMap)();

	s_fallinUpdateTimer -= elapsedWorld;
	if (s_fallinUpdateTimer <= 0.0f) {
		for (uint32 i = 0; i < FALLIN_MAXTRIES; i++) {
			Point2I blockPos;
			blockPos.x = (sint32)((uint32)Gods98::Maths_Rand() % map->blockWidth);
			blockPos.y = (sint32)((uint32)Gods98::Maths_Rand() % map->blockHeight);

			if (Fallin_TryGenerateLandSlide(&blockPos, true)) {
				Info_Send(Info_Landslide, nullptr, nullptr, &blockPos);
				break;
			}
		}

		// Set the wait time until next fallin.
		const sint32 extraSeconds = (sint32)Gods98::Maths_Rand() % (STANDARD_FRAMERATEI * 2); // 0 to 2 seconds.
		s_fallinUpdateTimer = (real32)extraSeconds + (STANDARD_FRAMERATE * 30.0f); // 30 + extra seconds.
	}
}

// <LegoRR.exe @0040f190>

bool32 __cdecl LegoRR::Fallin_TryGenerateLandSlide(const Point2I* blockPos, bool32 allowCaveIn)
{
	bool32 notSolidOrReinforced = true;
	DirectionFlags fallinDirs = DIRECTION_FLAG_NONE;
	uint32 flatWallCount = 0; // Number of non-corner walls.
	uint32 i;
	Point2I blockOffPos;
	Point2I DIRECTIONS[DIRECTION__COUNT];

	noinline(Lego_GetMap)(); // Unused.

	DIRECTIONS[0].x =  0; DIRECTIONS[0].y = -1;
	DIRECTIONS[1].x =  1; DIRECTIONS[1].y =  0;
	DIRECTIONS[2].x =  0; DIRECTIONS[2].y =  1;
	DIRECTIONS[3].x = -1; DIRECTIONS[3].y =  0;

	if (Fallin_CanLandSlideAtBlock(blockPos)) {
		for (i = 0; i < DIRECTION__COUNT; i++) {
			blockOffPos.x = DIRECTIONS[i].x + blockPos->x;
			blockOffPos.y = DIRECTIONS[i].y + blockPos->y;

			if (Level_Block_IsWall(blockOffPos.x, blockOffPos.y)) {

				if (Level_Block_IsImmovable(&blockOffPos) ||
					Level_Block_IsReinforced(blockOffPos.x, blockOffPos.y))
				{
					notSolidOrReinforced = false;
				}

				/// FIXME: Don't animate fallins coming from reinforced blocks.
				fallinDirs = (DirectionFlags)(fallinDirs | (1 << i));

				if (!Level_Block_IsCorner(blockOffPos.x, blockOffPos.y)) {
					flatWallCount++;
				}
			}
		}
		if (notSolidOrReinforced && fallinDirs != DIRECTION_FLAG_NONE && flatWallCount != 0) {
			Fallin_GenerateLandSlide(blockPos, fallinDirs, allowCaveIn);
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @0040f2b0>
bool32 __cdecl LegoRR::Fallin_CanLandSlideAtBlock(const Point2I* blockPos)
{
	Lego_Level* level = Lego_GetLevel();
	if (Level_Block_IsGround(blockPos->x, blockPos->y) && !Level_Block_IsBusy(blockPos)) {

		const uint8 terrain = blockValue(level, blockPos->x, blockPos->y).terrain;
		if (terrain != Lego_SurfaceType_Lava &&
			terrain != Lego_SurfaceType_Lake &&
			terrain != Lego_SurfaceType_Water)
		{
			// When SafeCaverns is TRUE, fallins will not occur in starting caverns, only discovered caverns.
			/// FIXME: SafeCaverns prevents explicit Fallin map blocks from working...
			if (level->safeCaverns == BOOL3_FALSE || !Level_Block_IsInitiallyExposed(blockPos)) {
				return true;
			}
		}
	}
	return false;
}

// <LegoRR.exe @0040f330>

void __cdecl LegoRR::Fallin_GenerateLandSlide(const Point2I* blockPos, DirectionFlags fallinDirs, bool32 allowCaveIn)
{
	const Point2F EFFECT_DIRECTIONS[DIRECTION__COUNT] = {
		{  0.0f,  1.0f },
		{  1.0f,  0.0f },
		{  0.0f, -1.0f },
		{ -1.0f,  0.0f },
	};

	// Remove all existing rubble layers so we can overwrite them.
	// This is probably what causes Ore spawns to be removed from rubble.
	while (!Level_Block_ClearRubbleLayer(blockPos));

	AITask_DoClearTypeAction(blockPos, Message_ClearFallInComplete);

	/// TODO: What is ROCKFALL_VTUNNEL used for? Should it be used for NorthSouth/EastWest??
	Direction direction;       // (uninitialised for an invalid fallinDirs)
	RockFallType rockFallType; // (uninitialised for an invalid fallinDirs)
	switch (fallinDirs) {
	case DIRECTION_FLAG_NE:
		direction    = DIRECTION_RIGHT;
		rockFallType = ROCKFALL_OUTSIDECORNER;
		break;
	case DIRECTION_FLAG_SE:
		direction    = DIRECTION_DOWN;
		rockFallType = ROCKFALL_OUTSIDECORNER;
		break;
	case DIRECTION_FLAG_SW:
		direction    = DIRECTION_LEFT;
		rockFallType = ROCKFALL_OUTSIDECORNER;
		break;
	case DIRECTION_FLAG_NW:
		direction    = DIRECTION_UP;
		rockFallType = ROCKFALL_OUTSIDECORNER;
		break;

	case DIRECTION_FLAG_NSE:
	case DIRECTION_FLAG_W:
		direction    = DIRECTION_LEFT;
		rockFallType = ROCKFALL_3SIDES;
		break;
	case DIRECTION_FLAG_E:
	case DIRECTION_FLAG_EW:
	case DIRECTION_FLAG_NSW:
		direction    = DIRECTION_RIGHT;
		rockFallType = ROCKFALL_3SIDES;
		break;
	case DIRECTION_FLAG_N:
	case DIRECTION_FLAG_SEW:
		direction    = DIRECTION_UP;
		rockFallType = ROCKFALL_3SIDES;
		break;
	case DIRECTION_FLAG_S:
	case DIRECTION_FLAG_NS:
	case DIRECTION_FLAG_NEW:
		direction    = DIRECTION_DOWN;
		rockFallType = ROCKFALL_3SIDES;
		break;
	}

	const Point2F* effectDir = &EFFECT_DIRECTIONS[direction];
	real32 xPos, yPos;
	Map3D_BlockToWorldPos(Lego_GetMap(), blockPos->x, blockPos->y, &xPos, &yPos);

	if (Effect_Spawn_RockFall(rockFallType, blockPos->x, blockPos->y, xPos, yPos, Map3D_GetWorldZ(Lego_GetMap(), xPos, yPos),
							  effectDir->x, effectDir->y))
	{
		Vector3F sfxPos;
		sfxPos.x = xPos;
		sfxPos.y = yPos;
		sfxPos.z = Map3D_GetWorldZ(Lego_GetMap(), sfxPos.x, sfxPos.y);

		blockValue(legoGlobs.currLevel, blockPos->x, blockPos->y).flags1 |= BLOCK1_ROCKFALLFX;
		blockValue(legoGlobs.currLevel, blockPos->x, blockPos->y).flags1 |= BLOCK1_LANDSLIDING;
		Level_Block_SetBusy(blockPos, true);

		SFX_Random_PlaySound3DOnContainer(nullptr, SFX_FallIn, false, false, &sfxPos);
	}

	if (allowCaveIn) {
		/// FIXME: Is numLandSlides supposed to reset to zero after a cave-in???
		///        Or maybe it could be used as a modulus numLandSlidesTillCaveIn?
		blockValue(legoGlobs.currLevel, blockPos->x, blockPos->y).numLandSlides++;
		if (blockValue(legoGlobs.currLevel, blockPos->x, blockPos->y).numLandSlides >= fallinGlobs.numLandSlidesTillCaveIn) {
			Fallin_GenerateCaveIn(blockPos, fallinDirs);
			Info_Send(Info_Landslide, nullptr, nullptr, blockPos);
		}
	}

	Level_BlockUpdateSurface(legoGlobs.currLevel, blockPos->x, blockPos->y, 0);
}

// <LegoRR.exe @0040f5e0>
void __cdecl LegoRR::Fallin_Initialise(uint32 numLandSlidesTillCaveIn)
{
	fallinGlobs.numLandSlidesTillCaveIn = numLandSlidesTillCaveIn;

	/// FIXME: Reset update timer between levels.
	///        Should we actually do this? This will nearly always force a landslide on the first tick of a level...
	//s_fallinUpdateTimer = 0.0f;
}

// <LegoRR.exe @0040f5f0>
void __cdecl LegoRR::Fallin_GenerateCaveIn(const Point2I* blockPos, DirectionFlags fallinDirs)
{
	const Point2I ANGLES[8] = {
		{  0,  1 },
		{  1,  1 },
		{  1,  0 },
		{  1, -1 },
		{  0, -1 },
		{ -1, -1 },
		{ -1,  0 },
		{ -1,  1 },
	};

	for (uint32 i = 0; i < _countof(ANGLES); i++) {
		const Point2I blockOffPos = {
			blockPos->x + ANGLES[i].x,
			blockPos->y + ANGLES[i].y,
		};

		if (Map3D_IsInsideDimensions(Lego_GetMap(), blockOffPos.x, blockOffPos.y)) {
			/// TODO: Why is TryGenerateLandSlide and GenerateLandSlide both being used here!???
			if (!Fallin_TryGenerateLandSlide(&blockOffPos, false)) {
				if (Fallin_CanLandSlideAtBlock(&blockOffPos)) {
					Fallin_GenerateLandSlide(&blockOffPos, fallinDirs, false);
				}
			}
		}
	}
}

#pragma endregion
