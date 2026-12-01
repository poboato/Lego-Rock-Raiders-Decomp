// ElectricFence.h : 
//

#pragma once

#include "../Gods98/ListSet.hpp"

#include "GameCommon.h"

namespace LegoRR
{; // !<---

/**********************************************************************************
 ******** Forward Declarations
 **********************************************************************************/

#pragma region Forward Declarations

struct ElectricFence_Block;

#pragma endregion

/**********************************************************************************
 ******** Constants
 **********************************************************************************/

#pragma region Constants

#define ELECTRICFENCE_MAXLISTS		32			// 2^32 - 1 possible fences...

#pragma endregion

/**********************************************************************************
 ******** Function typedefs
 **********************************************************************************/

#pragma region Function typedefs

// Unlike other RunThroughLists callbacks, this one does not return a boolean.
typedef void (__cdecl* ElectricFence_RunThroughListsCallback)(ElectricFence_Block* efence, void* data);

#pragma endregion

/**********************************************************************************
 ******** Enumerations
 **********************************************************************************/

#pragma region Enums

enum ElectricFence_GridFlags : uint32 // [LegoRR/Detail.c|flags:0x4|type:uint]
{
	FENCEGRID_FLAG_NONE            = 0,

	FENCEGRID_DIRECTION_FLAG_UP    = 0x1, // see engine/geometry.h -> enum DirectionFlags
	FENCEGRID_DIRECTION_FLAG_RIGHT = 0x2,
	FENCEGRID_DIRECTION_FLAG_DOWN  = 0x4,
	FENCEGRID_DIRECTION_FLAG_LEFT  = 0x8,
	FENCEGRID_DIRECTION_MASK       = (FENCEGRID_DIRECTION_FLAG_UP|FENCEGRID_DIRECTION_FLAG_RIGHT|FENCEGRID_DIRECTION_FLAG_DOWN|FENCEGRID_DIRECTION_FLAG_LEFT),

	FENCEGRID_FLAG_POWERED         = 0x100, // This doubles as a powered flag and visited flag for recursion.
};
flags_enum(ElectricFence_GridFlags); assert_sizeof_at(ElectricFence_GridFlags, 0x4, 63);

#pragma endregion

/**********************************************************************************
 ******** Structures
 **********************************************************************************/

#pragma region Structs

struct ElectricFence_Block // [LegoRR/ElectricFence.c|struct:0x14|tags:LISTSET]
{
	/*00,4*/	LegoObject* efenceObject;
	/*04,8*/	Point2I blockPos;
	/*0c,4*/	real32 timer; // Weapon recharge timer.
	/*10,4*/	ElectricFence_Block* nextFree; // (for listSet)
	/*14*/
};
assert_sizeof_at(ElectricFence_Block, 0x14, 81);

struct ElectricFence_GridBlock // [LegoRR/ElectricFence.c|struct:0xc|tags:BLOCKGRID] Note that the size when allocating fenceGrid is mistakenly 0x14, but lookup is performed with size 0xc
{
	/*0,4*/	ElectricFence_Block* efence;
	/*4,4*/	LegoObject* estudObject; // Glowing lime stud object placed between 2-block-wide connections.
	/*8,4*/	ElectricFence_GridFlags flags;
	/*c*/
};
assert_sizeof_at(ElectricFence_GridBlock, 0xc, 91);

struct ElectricFence_Globs // [LegoRR/ElectricFence.c|struct:0x90|tags:GLOBS]
{
	/*00,4*/	ElectricFence_GridBlock* fenceGrid; // ElectricFence_GridBlock[width * height]
	/*04,4*/	Lego_Level* level;
	/*08,80*/	ElectricFence_Block* listSet[ELECTRICFENCE_MAXLISTS];
	/*88,4*/	ElectricFence_Block* freeList;
	/*8c,4*/	uint32 listCount; // (no listSet flags)
	/*90*/
};
assert_sizeof_at(ElectricFence_Globs, 0x90, 103);

using ElectricFence_ListSet = ListSet::WrapperCollection<ElectricFence_Globs>;

#pragma endregion

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

// <LegoRR.exe @004c7df8>
extern ElectricFence_Globs efenceGlobs;

extern ElectricFence_ListSet efenceListSet;

#pragma endregion

/**********************************************************************************
 ******** Macros
 **********************************************************************************/

#pragma region Macros

/**
 * @brief Gets the 1D index of a level's electric fence grid block at the specified 2D coordinates.
 */
#define efenceBlockIndex(bx, by)		((efenceGlobs.level->width*(by))+(bx))
/**
 * @brief Gets the level's electric fence grid block at the specified 2D coordinates.
 */
#define efenceBlockValue(bx, by)		(efenceGlobs.fenceGrid[efenceBlockIndex((bx),(by))])

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @0040cdc0>
//#define ElectricFence_Initialise ((void (__cdecl* )(Lego_Level* level))0x0040ccf0)
void __cdecl ElectricFence_Initialise(Lego_Level* level);

// <LegoRR.exe @0040ce30>
//#define ElectricFence_Shutdown ((void (__cdecl* )(void))0x0040cd60)
void __cdecl ElectricFence_Shutdown(void);

// <LegoRR.exe @0040ce80>
//#define ElectricFence_Restart ((void (__cdecl* )(Lego_Level* level))0x0040cdb0)
void __cdecl ElectricFence_Restart(Lego_Level* level);

// <LegoRR.exe @0040cea0>
//#define ElectricFence_UpdateConnectionEStuds ((void (__cdecl* )(sint32 bx, sint32 by))0x0040cdd0)
void __cdecl ElectricFence_UpdateConnectionEStuds(sint32 bx, sint32 by);

// Public creation function for electric fences.
// <LegoRR.exe @0040cf50>
//#define ElectricFence_CreateFence ((ElectricFence_Block* (__cdecl* )(LegoObject* liveObj))0x0040ce80)
ElectricFence_Block* __cdecl ElectricFence_CreateFence(LegoObject* liveObj);

// <LegoRR.exe @0040cf80>
//#define ElectricFence_Create ((ElectricFence_Block* (__cdecl* )(LegoObject* liveObj, sint32 bx, sint32 by))0x0040ceb0)
ElectricFence_Block* __cdecl ElectricFence_Create(LegoObject* liveObj, sint32 bx, sint32 by);

// <LegoRR.exe @0040d030>
//#define ElectricFence_AddList ((void (__cdecl* )(void))0x0040cf60)
void __cdecl ElectricFence_AddList(void);

// Public removal function for electric fences.
// <LegoRR.exe @0040d0a0>
//#define ElectricFence_RemoveFence ((void (__cdecl* )(LegoObject* liveObj))0x0040cfd0)
void __cdecl ElectricFence_RemoveFence(LegoObject* liveObj);

// <LegoRR.exe @0040d100>
//#define ElectricFence_Remove ((void (__cdecl* )(ElectricFence_Block* dead, sint32 bx, sint32 by))0x0040d030)
void __cdecl ElectricFence_Remove(ElectricFence_Block* dead, sint32 bx, sint32 by);

// <LegoRR.exe @0040d170>
//#define ElectricFence_Debug_PlaceFence ((bool32 (__cdecl* )(sint32 bx, sint32 by))0x0040d0a0)
bool32 __cdecl ElectricFence_Debug_PlaceFence(sint32 bx, sint32 by);

// <LegoRR.exe @0040d1f0>
//#define ElectricFence_Debug_RemoveFence ((bool32 (__cdecl* )(sint32 bx, sint32 by))0x0040d120)
bool32 __cdecl ElectricFence_Debug_RemoveFence(sint32 bx, sint32 by);

// <LegoRR.exe @0040d240>
//#define ElectricFence_CanPlaceFenceAtBlock ((bool32 (__cdecl* )(sint32 bx, sint32 by))0x0040d170)
bool32 __cdecl ElectricFence_CanPlaceFenceAtBlock(sint32 bx, sint32 by);

// <LegoRR.exe @0040d3f0>
//#define ElectricFence_HasBuilding ((bool32 (__cdecl* )(Lego_Level* level, sint32 bx, sint32 by, bool32 checkPowered))0x0040d320)
bool32 __cdecl ElectricFence_HasBuilding(Lego_Level* level, sint32 bx, sint32 by, bool32 checkPowered);

// <LegoRR.exe @0040d450>
//#define ElectricFence_UpdateAll ((void (__cdecl* )(real32 elapsedWorld))0x0040d380)
void __cdecl ElectricFence_UpdateAll(real32 elapsedWorld);

// <LegoRR.exe @0040d490>
//#define ElectricFence_RunThroughLists ((void (__cdecl* )(ElectricFence_RunThroughListsCallback callback, void* data))0x0040d3c0)
void __cdecl ElectricFence_RunThroughLists(ElectricFence_RunThroughListsCallback callback, void* data);

// If liveObj is null, then bx/by are used, otherwise only liveObj is used.
// This incorrectly only spawns beams through fences connected to a building's origin tile.
// <LegoRR.exe @0040d4f0>
//#define ElectricFence_ChainBeamsFromBuildingOrBlock ((bool32 (__cdecl* )(OPTIONAL LegoObject* liveObj, uint32 bx, uint32 by))0x0040d420)
bool32 __cdecl ElectricFence_ChainBeamsFromBuildingOrBlock(OPTIONAL LegoObject* liveObj, uint32 bx, uint32 by);

// DATA: real32* pElapsedWorld
// <LegoRR.exe @0040d5e0>
//#define ElectricFence_Callback_ChainBeamsFromBuilding ((bool32 (__cdecl* )(LegoObject* liveObj, void* pElapsedWorld))0x0040d510)
bool32 __cdecl ElectricFence_Callback_ChainBeamsFromBuilding(LegoObject* liveObj, void* pElapsedWorld);

// <LegoRR.exe @0040d720>
//#define ElectricFence_Callback_ResetBuildingVisited ((bool32 (__cdecl* )(LegoObject* liveObj, void* unused))0x0040d650)
bool32 __cdecl ElectricFence_Callback_ResetBuildingVisited(LegoObject* liveObj, void* data);

// DATA: OPTIONAL real32* pElapsedWorld
// <LegoRR.exe @0040d770>
//#define ElectricFence_Callback_ResetVisitedAndUpdateTimer ((void (__cdecl* )(ElectricFence_Block* efence, OPTIONAL void* pElapsedWorld))0x0040d6a0)
void __cdecl ElectricFence_Callback_ResetVisitedAndUpdateTimer(ElectricFence_Block* efence, OPTIONAL void* pElapsedWorld);

// Now 100% RECURSION FREE!
// <LegoRR.exe @0040d850>
//#define ElectricFence_ChainBeams_Recurse ((void (__cdecl* )(uint32 bx, uint32 by, bool32 forceSpawnBeam, real32 elapsedWorld))0x0040d780)
void __cdecl ElectricFence_ChainBeams_Recurse(uint32 bx, uint32 by, bool32 forceSpawnBeam, real32 elapsedWorld);

// <LegoRR.exe @0040dc20>
//#define ElectricFence_TrySpawnBeamBetweenBlocks ((bool32 (__cdecl* )(uint32 bxFrom, uint32 byFrom, uint32 bxTo, uint32 byTo))0x0040db50)
bool32 __cdecl ElectricFence_TrySpawnBeamBetweenBlocks(uint32 bxFrom, uint32 byFrom, uint32 bxTo, uint32 byTo);

// returns parameter: dir
// <LegoRR.exe: address not established>
//#define ElectricFence_GetDirectionBetweenBlocks ((Vector3F* (__cdecl* )(uint32 bxFrom, uint32 byFrom, uint32 bxTo, uint32 byTo, OUT Vector3F* dir))0x0040dcc0)
Vector3F* __cdecl ElectricFence_GetDirectionBetweenBlocks(uint32 bxFrom, uint32 byFrom, uint32 bxTo, uint32 byTo, OUT Vector3F* dir);

// <LegoRR.exe @0040de40>
//#define ElectricFence_TrySparkObject ((bool32 (__cdecl* )(LegoObject* liveObj))0x0040dd70)
bool32 __cdecl ElectricFence_TrySparkObject(LegoObject* liveObj);

// <LegoRR.exe @0040e0c0>
//#define ElectricFence_SparkObject ((void (__cdecl* )(LegoObject* liveObj, const Point2F* objWorldPos, uint32 bx, uint32 by))0x0040dff0)
void __cdecl ElectricFence_SparkObject(LegoObject* liveObj, const Point2F* objWorldPos, uint32 bx, uint32 by);

// <LegoRR.exe @0040e1e0>
//#define ElectricFence_IsBlockBetweenConnection ((bool32 (__cdecl* )(Lego_Level* level, uint32 bx, uint32 by))0x0040e110)
bool32 __cdecl ElectricFence_IsBlockBetweenConnection(Lego_Level* level, uint32 bx, uint32 by);

// <LegoRR.exe @0040e350>
//#define ElectricFence_AddOrRemoveEStud ((void (__cdecl* )(Lego_Level* level, uint32 bx, uint32 by, bool32 addNew))0x0040e280)
void __cdecl ElectricFence_AddOrRemoveEStud(Lego_Level* level, uint32 bx, uint32 by, bool32 addNew);

// <LegoRR.exe @0040e460>
//#define ElectricFence_HasFence ((bool32 (__cdecl* )(sint32 bx, sint32 by))0x0040e390)
bool32 __cdecl ElectricFence_HasFence(sint32 bx, sint32 by);

#pragma endregion

}
