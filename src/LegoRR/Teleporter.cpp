// Teleporter.cpp : 
//

#include "../Gods98/Maths.h"
#include "../Gods98/Memory.h"
#include "LegoObject.h"
#include "Lego.h"
#include "LegoCamera.h"

#include "Teleporter.h"

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @004aa450>
Teleporter_Globs teleporterGlobs = { 0, 40, nullptr, 3.0f };
// <LegoRR.exe @00503188>
bool32 g_Teleporter_BOOL_00504188;
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @0046a370>
/// Free a teleporter service and every service linked after it.
void __cdecl LegoRR::Teleporter_RemoveAll(TeleporterService* teleporter)
{
	if (teleporter != nullptr) {
		Teleporter_RemoveAll(teleporter->next);
		Gods98::Mem_Free(teleporter);
	}
}

// <LegoRR.exe @0046a390>
/// Reset the teleporter count and free all active teleporter services.
void __cdecl LegoRR::Teleporter_Restart(void)
{
	teleporterGlobs.count = 0;
	Teleporter_RemoveAll(teleporterGlobs.current);
	teleporterGlobs.current = nullptr;
}

// <LegoRR.exe @0046a3c0>
/// Mark an object of the searched type as waiting to be teleported, attaching it to the service.
bool32 __cdecl LegoRR::Teleporter_LiveObjectCallback_Service(LegoObject* liveObj, void* search)
{
	SearchTeleporter_10* srch = static_cast<SearchTeleporter_10*>(search);

	if (liveObj->type == srch->objType) {
		liveObj->teleporter_modeFlags = srch->modeFlags;
		liveObj->teleporter_teleportFlags = srch->teleportFlags;
		if (srch->modeFlags & 0x2) {
			liveObj->teleporter = srch->teleporter;
			srch->teleporter->count++;
		}
		teleporterGlobs.count++;
		liveObj->flags4 |= LIVEOBJ4_UNK_8;
	}
	return false;
}

// <LegoRR.exe @0046a420>
/// Get the 2D world position the active camera is looking at.
Point2F __cdecl LegoRR::Teleporter_GetCameraPosition(void)
{
	LegoCamera* cam = legoGlobs.cameraMain;
	if (legoGlobs.viewMode != ViewMode_Top) {
		cam = legoGlobs.cameraFP;
	}

	Vector3F surfPosition;
	Camera_GetTopdownWorldPos(cam, noinline(Lego_GetMap)(), &surfPosition);

	Point2F cameraPos;
	cameraPos.x = surfPosition.x;
	cameraPos.y = surfPosition.y;
	return cameraPos;
}

// <LegoRR.exe @0046a470>
/// Push a teleporter service onto the front of the active list.
void __cdecl LegoRR::Teleporter_Add(TeleporterService* teleporter)
{
	teleporter->next = teleporterGlobs.current;
	teleporterGlobs.current = teleporter;
}

// <LegoRR.exe @0046a490>
/// Clear the all-serviced flag when an object of the given type is still waiting to teleport.
bool32 __cdecl LegoRR::Teleporter_LiveObjectCallback_CheckWaiting(LegoObject* liveObj, void* teleportObjType)
{
	const LegoObject_Type objType = Teleporter_GetServiceObjectType((LegoObject_TypeFlags)reinterpret_cast<uint32>(teleportObjType));
	if (liveObj->type == objType && liveObj->teleporter_modeFlags != 0) {
		g_Teleporter_BOOL_00504188 = false;
	}
	return false;
}

// <LegoRR.exe @0046a4c0>
/// Returns true when all units specified by the flags have been teleported up.
bool32 __cdecl LegoRR::Teleporter_ServiceAll(LegoObject_TypeFlags teleportObjTypes)
{
	for (uint32 i = 0; i < 31; i++) {
		const uint32 teleObjFlag = (1U << i);
		g_Teleporter_BOOL_00504188 = true;
		if (teleportObjTypes & teleObjFlag) {
			LegoObject_RunThroughListsSkipUpgradeParts(Teleporter_LiveObjectCallback_CheckWaiting, reinterpret_cast<void*>(teleObjFlag));
			if (!g_Teleporter_BOOL_00504188)
				return false;
		}
	}
	return true;
}

// <LegoRR.exe @0046a510>
/// Start teleporting all objects of the given type, creating a service to track them when needed.
void __cdecl LegoRR::Teleporter_Start(LegoObject_TypeFlags teleportObjType, uint32 modeFlags, uint32 teleportFlags)
{
	SearchTeleporter_10 search;

	search.objType = Teleporter_GetServiceObjectType(teleportObjType);
	search.modeFlags = modeFlags;
	search.teleportFlags = teleportFlags;

	/// NOTE: Vanilla leaves search.teleporter uninitialised when modeFlags lacks 0x2
	///       (it is only read by the callback when 0x2 is set).
	if (modeFlags & 0x2) {
		search.teleporter = (TeleporterService*)Gods98::Mem_Alloc(sizeof(TeleporterService));
		Teleporter_Add(search.teleporter);
		search.teleporter->count = 0;
		if (teleportFlags & 0x2) {
			search.teleporter->cameraPos = Teleporter_GetCameraPosition();
			search.teleporter->radius = 0.0f;
			search.teleporter->float_c = teleporterGlobs.defaultRadiusGrowth;
		}
		if (teleportFlags & 0x1) {
			search.teleporter->randomChance = teleporterGlobs.defaultRandomChance;
		}
		search.teleporter->flags = teleportFlags;
	}

	LegoObject_RunThroughListsSkipUpgradeParts(Teleporter_LiveObjectCallback_Service, &search);
}

// <LegoRR.exe @0046a5c0>
/// Teleport an object out once its service condition is met (instantly, by random chance,
/// or when the expanding radius around the camera reaches it).

bool32 __cdecl LegoRR::Teleporter_LiveObjectCallback_Update(LegoObject* liveObj, void* data_unused)
{
	if (liveObj->teleporter_modeFlags & 0x1) {
		liveObj->health = -1.0f;
		liveObj->teleporter_teleportFlags = 0;
		liveObj->teleporter_modeFlags = 0x4;
		teleporterGlobs.count--;
		return false;
	}

	if (liveObj->teleporter_modeFlags & 0x2) {
		const uint32 teleportFlags = liveObj->teleporter_teleportFlags;
		if (teleportFlags & 0x2) {
			TeleporterService* teleporter = liveObj->teleporter;
			Point2F position;
			LegoObject_GetPosition(liveObj, &position.x, &position.y);
			Point2F diff;
			if (Gods98::Maths_Vector2DModulus(Gods98::Maths_Vector2DSubtract(&diff, &position, &teleporter->cameraPos)) < liveObj->teleporter->radius) {
				liveObj->health = -1.0f;
				liveObj->teleporter->count--;
				liveObj->teleporter_modeFlags = 0x4;
				liveObj->teleporter = nullptr;
				liveObj->teleporter_teleportFlags = 0;
				teleporterGlobs.count--;
				return false;
			}
			else {
				return false;
			}
		}
		else if (teleportFlags & 0x1) {
			TeleporterService* teleporter = liveObj->teleporter;
			if (static_cast<sint32>(Gods98::Maths_Rand()) % teleporter->randomChance == 0) {
				liveObj->health = -1.0f;
				teleporter->count--;
				liveObj->teleporter_modeFlags = 0x4;
				liveObj->teleporter = nullptr;
				liveObj->teleporter_teleportFlags = 0;
				teleporterGlobs.count--;
				return false;
			}
			else {
				return false;
			}
		}
		else {
			if (teleportFlags & 0x4) {
				/// NOTE: Vanilla leaves the teleporter fields set on this path, unlike the other two.
				liveObj->health = -1.0f;
				liveObj->flags3 |= LIVEOBJ3_REMOVING;
				teleporterGlobs.count--;
			}
			return false;
		}

	}
	return false;
}

// <LegoRR.exe: no separate copy>
/// Grow the teleport radius of each active camera-centred service.
bool32 __cdecl LegoRR::Teleporter_UpdateService(TeleporterService* teleporter, real32 elapsedGame)
{
	for (; teleporter != nullptr; teleporter = teleporter->next) {
		if (teleporter->count != 0 && teleporter->flags == 0x2) {
			teleporter->radius += teleporter->float_c * elapsedGame;
		}
	}
	return (bool32)teleporter;
}

// <LegoRR.exe @0046a730>
/// Update all teleporter services and the objects waiting on them.
void __cdecl LegoRR::Teleporter_Update(real32 elapsedGame)
{
	Teleporter_UpdateService(teleporterGlobs.current, elapsedGame);
	if (teleporterGlobs.count != 0) {
		LegoObject_RunThroughListsSkipUpgradeParts(Teleporter_LiveObjectCallback_Update, nullptr);
	}
}

// <LegoRR.exe @0046a760>
/// Returns the first object type matching the flags (only types up to OohScary).

LegoRR::LegoObject_Type __cdecl LegoRR::Teleporter_GetServiceObjectType(LegoObject_TypeFlags teleportObjType)
{
	if ((teleportObjType & 0x1) != 0) {
		return LegoObject_Vehicle;
	}
	if ((teleportObjType & 0x2) != 0) {
		return LegoObject_MiniFigure;
	}
	if ((teleportObjType & 0x4) != 0) {
		return LegoObject_RockMonster;
	}
	if ((teleportObjType & 0x8) != 0) {
		return LegoObject_Building;
	}
	if ((teleportObjType & 0x10) != 0) {
		return LegoObject_Boulder;
	}
	if ((teleportObjType & 0x20) != 0) {
		return LegoObject_PowerCrystal;
	}
	if ((teleportObjType & 0x40) != 0) {
		return LegoObject_Ore;
	}
	if ((teleportObjType & 0x80) != 0) {
		return LegoObject_Dynamite;
	}
	if ((teleportObjType & 0x100) != 0) {
		return LegoObject_Barrier;
	}
	if ((teleportObjType & 0x200) != 0) {
		return LegoObject_UpgradePart;
	}
	if ((teleportObjType & 0x400) != 0) {
		return LegoObject_ElectricFence;
	}
	if ((teleportObjType & 0x800) != 0) {
		return LegoObject_SpiderWeb;
	}
	return (teleportObjType & 0x1000) ? LegoObject_OohScary : (LegoObject_Type)0;
}

#pragma endregion
