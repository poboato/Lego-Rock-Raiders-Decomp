// SpiderWeb.cpp : 
//

#include "../Gods98/Maths.h"
#include "../Gods98/Memory.h"
#include "../Gods98/Containers.h"
#include "LegoObject.h"
#include "Weapons.h"
#include "Lego.h"
#include "Map3D.h"

#include "SpiderWeb.h"
// Counter compensation for this file's include spellings (VC5_SYMPAD, see common.h).
VC5_SYMPAD_Y(40, 0);

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @005520e8>
__declspec(selectany) SpiderWeb_Globs spiderwebGlobs = { 0 };
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @004661c0>
/// Allocate a zeroed spider web block grid for the level.
void __cdecl LegoRR::SpiderWeb_Initialise(Lego_Level* level)
{
	spiderwebGlobs.webBlocks = (SpiderWeb_Block*)Gods98::Mem_Alloc(level->width * level->height * sizeof(SpiderWeb_Block));
	if (spiderwebGlobs.webBlocks != nullptr) {
		std::memset(spiderwebGlobs.webBlocks, 0, level->width * level->height * sizeof(SpiderWeb_Block));
	}
	spiderwebGlobs.level = level;
}

// <LegoRR.exe @00466210>
/// Free the spider web block grid.
void __cdecl LegoRR::SpiderWeb_Shutdown(void)
{
	if (spiderwebGlobs.webBlocks != nullptr) {
		Gods98::Mem_Free(spiderwebGlobs.webBlocks);
		spiderwebGlobs.webBlocks = nullptr;
	}
}

// <LegoRR.exe @00466230>
/// Recreate the spider web block grid for a new level.
void __cdecl LegoRR::SpiderWeb_Restart(Lego_Level* level)
{
	SpiderWeb_Shutdown();
	SpiderWeb_Initialise(level);
}

// <LegoRR.exe @00466250>
/// Spawn a spider web object on a floor block between two walls, playing its Expand animation.
bool32 __cdecl LegoRR::SpiderWeb_SpawnAt(uint32 bx, uint32 by)
{
	if (!(spiderwebGlobs.webBlocks[spiderwebGlobs.level->width * by + bx].flags & BLOCKWEB_FLAG_ACTIVE)) {
		real32 theta;
		if (SpiderWeb_GetAngle(bx, by, &theta)) {
			Point2F wPos;
			Map3D_BlockToWorldPos(spiderwebGlobs.level->map, bx, by, &wPos.x, &wPos.y);
			LegoObject* webObj = LegoObject_CreateInWorld(legoGlobs.contSpiderWeb, LegoObject_SpiderWeb, (LegoObject_ID)0, 0, wPos.x, wPos.y, theta);
			SpiderWeb_Add(bx, by, webObj);

			spiderwebGlobs.webBlocks[spiderwebGlobs.level->width * by + bx].object->flags1 |= LIVEOBJ1_EXPANDING;
			Gods98::Container_SetActivity(spiderwebGlobs.webBlocks[spiderwebGlobs.level->width * by + bx].object->other, "Expand");
			Gods98::Container_SetAnimationTime(spiderwebGlobs.webBlocks[spiderwebGlobs.level->width * by + bx].object->other, 0.0f);
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @00466380>
/// Register a web object on a block with full health (100).
void __cdecl LegoRR::SpiderWeb_Add(sint32 bx, sint32 by, LegoObject* webObj)
{
	spiderwebGlobs.webBlocks[spiderwebGlobs.level->width * by + bx].object = webObj;
	spiderwebGlobs.webBlocks[spiderwebGlobs.level->width * by + bx].flags |= BLOCKWEB_FLAG_ACTIVE;
	spiderwebGlobs.webBlocks[spiderwebGlobs.level->width * by + bx].health = 100.0f;
}

// <LegoRR.exe @004663f0>
/// Can a web span this floor block? Walls left and right give a 90 degree web,
/// walls above and below give a 0 degree web.
bool32 __cdecl LegoRR::SpiderWeb_GetAngle(sint32 bx, sint32 by, OUT real32* theta)
{
	Lego_Level* level = spiderwebGlobs.level;

	if (blockValue(level, bx, by).flags1 & BLOCK1_FLOOR) {
		if ((blockValue(level, bx + 1, by).flags1 & BLOCK1_WALL) && (blockValue(level, bx - 1, by).flags1 & BLOCK1_WALL)) {
			if (theta) *theta = 1.5707964f; // 1.5707964f (0x3fc90fdb)
			return true;
		}
		if ((blockValue(level, bx, by + 1).flags1 & BLOCK1_WALL) &&
			(blockValue(level, bx, by - 1).flags1 & BLOCK1_WALL))
		{
			if (theta) *theta = 0.0f;
			return true;
		}
	}
	VC5_SYMPAD_Y(2, 110); // keeps the file's symbol counter where the later functions need it
	return false;
}

// <LegoRR.exe @00466490>
/// Catch an object that walks into a web on its block, flagging both as caught.
bool32 __cdecl LegoRR::SpiderWeb_CheckCollision(LegoObject* liveObj)
{
	sint32 bx, by;
	if (LegoObject_GetBlockPos(liveObj, &bx, &by)) {
		if (spiderwebGlobs.webBlocks[spiderwebGlobs.level->width * by + bx].flags & BLOCKWEB_FLAG_ACTIVE) {
			// Vanilla passes 3D vectors with z zeroed.
			Vector3F wPos, faceDir;
			Point2F dir2D;
			Map3D_BlockToWorldPos(spiderwebGlobs.level->map, bx, by, &wPos.x, &wPos.y);
			LegoObject_GetFaceDirection(spiderwebGlobs.webBlocks[spiderwebGlobs.level->width * by + bx].object, &dir2D);
			faceDir.x = dir2D.x;
			faceDir.y = dir2D.y;
			wPos.z = 0.0f;
			faceDir.z = 0.0f;
			if (Weapon_LegoObject_TestCollision(liveObj, reinterpret_cast<Point2F*>(&wPos), reinterpret_cast<Point2F*>(&faceDir), false)) {
				liveObj->flags1 |= LIVEOBJ1_CAUGHTINWEB;
				spiderwebGlobs.webBlocks[spiderwebGlobs.level->width * by + bx].object->flags1 |= LIVEOBJ1_CAUGHTINWEB;
				return true;
			}
		}
	}
	return false;
}

// <LegoRR.exe @004665c0>
/// Update all spider webs and the objects caught in them.
bool32 __cdecl LegoRR::SpiderWeb_Update(real32 elapsedGame)
{
	return LegoObject_RunThroughListsSkipUpgradeParts(reinterpret_cast<LegoObject_RunThroughListsCallback>(SpiderWeb_LiveObjectCallback), &elapsedGame);
}

VC5_SYMPAD_Y(120, 147);
// <LegoRR.exe @004665e0>
/// Per-object web update: remove webs that lost their walls, damage webs holding a caught
/// object (freeing it when the web breaks), and check other objects for new collisions.
bool32 __cdecl LegoRR::SpiderWeb_LiveObjectCallback(LegoObject* liveObj, real32* pElapsedGame)
{
	sint32 bx, by;

	if (liveObj->type == LegoObject_SpiderWeb) {
		// Remove webs whose supporting walls are gone.
		LegoObject_GetBlockPos(liveObj, &bx, &by);
		if ((spiderwebGlobs.webBlocks[spiderwebGlobs.level->width * by + bx].flags & BLOCKWEB_FLAG_ACTIVE) &&
			!SpiderWeb_GetAngle(bx, by, nullptr))
		{
			SpiderWeb_Remove(bx, by);
			return false;
		}
	}
	else if (liveObj->flags1 & LIVEOBJ1_CAUGHTINWEB) {
		LegoObject_GetBlockPos(liveObj, &bx, &by);
		SpiderWeb_Block* webBlock = &spiderwebGlobs.webBlocks[spiderwebGlobs.level->width * by + bx];
		if (webBlock->flags & BLOCKWEB_FLAG_ACTIVE) {
			const real32 damage = Weapon_GetDamageForObject(Weapon_GetWeaponIDByName("SpiderWeb"), liveObj);
			spiderwebGlobs.webBlocks[spiderwebGlobs.level->width * by + bx].health = webBlock->health - damage * (*pElapsedGame);
			if (!(spiderwebGlobs.webBlocks[spiderwebGlobs.level->width * by + bx].health < 0.0f)) {
				return false; // Still caught.
			}
			SpiderWeb_Remove(bx, by);
		}
		liveObj->flags1 &= ~LIVEOBJ1_CAUGHTINWEB;
	}
	else {
		SpiderWeb_CheckCollision(liveObj);
	}
	return false;
}

// <LegoRR.exe: no separate copy>
/// Destroy the web on a block, releasing it from its caught state.
void __cdecl LegoRR::SpiderWeb_Remove(sint32 bx, sint32 by)
{
	spiderwebGlobs.webBlocks[spiderwebGlobs.level->width * by + bx].object->flags3 |= LIVEOBJ3_REMOVING;
	spiderwebGlobs.webBlocks[spiderwebGlobs.level->width * by + bx].object->flags1 &= ~LIVEOBJ1_CAUGHTINWEB;
	spiderwebGlobs.webBlocks[spiderwebGlobs.level->width * by + bx].flags &= ~BLOCKWEB_FLAG_ACTIVE;
}

#pragma endregion

// Unused by every function on the disc (no name in the exe): the original's unused globals here.
namespace LegoRR
{
// <LegoRR.exe @005520f0>
__declspec(selectany) char unused_005520f0[16] = { 0 };
}
