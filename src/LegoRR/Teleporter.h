// Teleporter.h : 
//

#pragma once

#include "GameCommon.h"

namespace LegoRR
{; // !<---

/**********************************************************************************
 ******** Forward Declarations
 **********************************************************************************/

#pragma region Forward Declarations

#pragma endregion

/**********************************************************************************
 ******** Constants
 **********************************************************************************/

#pragma region Constants

#pragma endregion

/**********************************************************************************
 ******** Enumerations
 **********************************************************************************/

#pragma region Enums

enum TeleportObjectType : uint32 // [LegoRR/Teleporter.c|flags:0x4|type:uint|tags:FLAGASENUM]
{
	TELEPORT_SERVIVE_NONE          = 0,
	TELEPORT_SERVIVE_VEHICLE       = 0x1,
	TELEPORT_SERVIVE_MINIFIGURE    = 0x2,
	TELEPORT_SERVIVE_ROCKMONSTER   = 0x4,
	TELEPORT_SERVIVE_BUILDING      = 0x8,
	TELEPORT_SERVIVE_BOULDER       = 0x10,
	TELEPORT_SERVIVE_POWERCRYSTAL  = 0x20,
	TELEPORT_SERVIVE_ORE           = 0x40,
	TELEPORT_SERVIVE_DYNAMITE      = 0x80,
	TELEPORT_SERVIVE_BARRIER       = 0x100,
	TELEPORT_SERVIVE_UPGRADEPART   = 0x200,
	TELEPORT_SERVIVE_ELECTRICFENCE = 0x400,
	TELEPORT_SERVIVE_SPIDERWEB     = 0x800,
	TELEPORT_SERVIVE_OOHSCARY      = 0x1000,
};
flags_enum(TeleportObjectType); assert_sizeof_at(TeleportObjectType, 0x4, 51);

#pragma endregion

/**********************************************************************************
 ******** Structures
 **********************************************************************************/

#pragma region Structs

struct SearchTeleporter_10 // [LegoRR/search.c|struct:0x10] Teleporter_Creat_FUN_0046a7d0
{
	/*00,4*/	LegoObject_Type objType;
	/*04,4*/	uint32 modeFlags;
	/*08,4*/	uint32 teleportFlags;
	/*0c,4*/	TeleporterService* teleporter;
	/*10*/
};
assert_sizeof_at(SearchTeleporter_10, 0x10, 69);

struct TeleporterService // [LegoRR/Teleporter.c|struct:0x20]
{
	/*00,8*/	Point2F cameraPos; // (init: if flags 0x2)
	/*08,4*/	real32 radius; // (init: 0 if flags 0x2)
	/*0c,4*/	real32 float_c; // (init: 3.0 if flags 0x2)
	/*10,4*/	uint32 count; // (init: 0)
	/*14,4*/	sint32 randomChance; // (init: 40 if flags 0x1)
	/*18,4*/	uint32 flags; // (init: flags)
	/*1c,4*/	TeleporterService* next;
	/*20*/
};
assert_sizeof_at(TeleporterService, 0x20, 83);

struct Teleporter_Globs // [LegoRR/Teleporter.c|struct:0x10|tags:GLOBS]
{
	/*00,4*/	uint32 count;
	/*04,4*/	sint32 defaultRandomChance; // (const: 40)
	/*08,4*/	TeleporterService* current;
	/*0c,4*/	real32 defaultRadiusGrowth; // (const: 3.0)
	/*10*/
};
assert_sizeof_at(Teleporter_Globs, 0x10, 94);

#pragma endregion

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

// <LegoRR.exe @004aa450>
extern Teleporter_Globs teleporterGlobs;

// <LegoRR.exe @00503188>
extern bool32 g_Teleporter_BOOL_00504188;

#pragma endregion

/**********************************************************************************
 ******** Macros
 **********************************************************************************/

#pragma region Macros

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// Previously named Teleporter_Free (old name conflict with "Teleporter_RemoveAll", now Restart).
// <LegoRR.exe @0046a370>
//#define Teleporter_RemoveAll ((void (__cdecl* )(TeleporterService* teleporter))0x0046a630)
void __cdecl Teleporter_RemoveAll(TeleporterService* teleporter);

// Previously named Teleporter_RemoveAll (old name conflict with "Teleporter_Free", now RemoveAll).
// <LegoRR.exe @0046a390>
//#define Teleporter_Restart ((void (__cdecl* )(void))0x0046a650)
void __cdecl Teleporter_Restart(void);

// DATA: SearchTeleporter_10*
// <LegoRR.exe @0046a3c0>
//#define Teleporter_LiveObjectCallback_Service ((bool32 (__cdecl* )(LegoObject* liveObj, void* search))0x0046a680)
bool32 __cdecl Teleporter_LiveObjectCallback_Service(LegoObject* liveObj, void* search);

// Point2F is returned BY VALUE here.
// <LegoRR.exe @0046a420>
//#define Teleporter_GetCameraPosition ((Point2F (__cdecl* )(void))0x0046a6e0)
Point2F __cdecl Teleporter_GetCameraPosition(void);

// <LegoRR.exe @0046a470>
//#define Teleporter_Add ((void (__cdecl* )(TeleporterService* teleporter))0x0046a730)
void __cdecl Teleporter_Add(TeleporterService* teleporter);

// DATA: TeleportObjectType* (or LegoObject_TypeFlags*)
// <LegoRR.exe @0046a490>
//#define Teleporter_LiveObjectCallback_CheckWaiting ((bool32 (__cdecl* )(LegoObject* liveObj, void* teleportObjType))0x0046a750)
bool32 __cdecl Teleporter_LiveObjectCallback_CheckWaiting(LegoObject* liveObj, void* teleportObjType);

// Returns true when all units specified by the flags have been teleported up.
// <LegoRR.exe @0046a4c0>
//#define Teleporter_ServiceAll ((bool32 (__cdecl* )(LegoObject_TypeFlags teleportObjTypes))0x0046a780)
bool32 __cdecl Teleporter_ServiceAll(LegoObject_TypeFlags teleportObjTypes);

// <LegoRR.exe @0046a510>
//#define Teleporter_Start ((void (__cdecl* )(LegoObject_TypeFlags teleportObjType, uint32 modeFlags, uint32 teleportFlags))0x0046a7d0)
void __cdecl Teleporter_Start(LegoObject_TypeFlags teleportObjType, uint32 modeFlags, uint32 teleportFlags);

// <LegoRR.exe @0046a5c0>
//#define Teleporter_LiveObjectCallback_Update ((bool32 (__cdecl* )(LegoObject* liveObj, void* data_unused))0x0046a880)
bool32 __cdecl Teleporter_LiveObjectCallback_Update(LegoObject* liveObj, void* data_unused);

// <LegoRR.exe: address not established>
//#define Teleporter_UpdateService ((bool32 (__cdecl* )(TeleporterService* teleporter, real32 elapsedGame))0x0046a9c0)
bool32 __cdecl Teleporter_UpdateService(TeleporterService* teleporter, real32 elapsedGame);

// <LegoRR.exe @0046a730>
//#define Teleporter_Update ((void (__cdecl* )(real32 elapsedGame))0x0046a9f0)
void __cdecl Teleporter_Update(real32 elapsedGame);

// Returns the first object type matching the flags.
// Only supports object types up to includeing LegoObject_OohScary.
// <LegoRR.exe @0046a760>
//#define Teleporter_GetServiceObjectType ((LegoObject_Type (__cdecl* )(LegoObject_TypeFlags teleportObjType))0x0046aa20)
LegoObject_Type __cdecl Teleporter_GetServiceObjectType(LegoObject_TypeFlags teleportObjType);

#pragma endregion

}
