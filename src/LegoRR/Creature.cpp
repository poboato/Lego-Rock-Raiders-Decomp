#if defined(_MSC_VER)
#define VCMATCH_SUPPRESS_CREATURE_CAMERA_NULL_DECL
#endif
// Creature.cpp : 
//

#include "../Gods98/Config.h"
#include "../Gods98/Utils.h"
#include "../Gods98/Activities.h"
#include "MeshLOD.h"
#include "LegoObject.h"

#include "Creature.h"

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @00406980>
bool32 __cdecl LegoRR::Creature_IsCameraFlipDir(CreatureModel* creature)
{
	return creature->cameraFlipDir == BoolTri::BOOL3_TRUE;
}

// <LegoRR.exe @00406990>

BOOL __cdecl LegoRR::Creature_Load(OUT CreatureModel *creature, LegoObject_ID objID, Gods98::Container *root, const char *filename, const char *gameName)
{
	Gods98::Config *prop;
	Gods98::Container *contAct;
	const char *cfgStr;
	BoolTri flipDir;
	MeshLOD *meshLOD;
	uint count;
	char **partPtr;
	int partsLeft;
	volatile BOOL result;
	char *stringParts[100];
	char buffName[1024];
	char buffPath[1024];

	std::strcpy(buffName, filename);
	result = 0;
	count = Gods98::Util_Tokenise(buffName, stringParts, "\\");
	if (1 < count) {
		partPtr = stringParts + 1;
		partsLeft = count - 1;
		do {
			(*partPtr)[-1] = '\\';
			partPtr = partPtr + 1;
			partsLeft = partsLeft - 1;
		} while (partsLeft != 0);
	}
	std::sprintf(buffPath, "%s\\%s.%s", buffName, stringParts[count - 1], "ae");
	prop = Gods98::Config_Load(buffPath);
	if (prop != (Gods98::Config *)0x0) {
		contAct = Gods98::Container_Load(root, filename, "ACT", TRUE);
		creature->contAct = contAct;
		if (contAct != (Gods98::Container *)0x0) {
			cfgStr = Gods98::Config_BuildStringID(gameName, "CameraNullName", 0);
			cfgStr = Gods98::Config_GetStringValue(prop, cfgStr);
			creature->cameraNullName = (char *)cfgStr;
			if (cfgStr != (const char *) 0x0) {
    cfgStr = Gods98::Config_BuildStringID(gameName, "CameraNullFrames", 0);
				cfgStr = Gods98::Config_GetTempStringValue(prop, cfgStr);
				if (cfgStr != (const char *)0x0) {
					cfgStr = Gods98::Config_BuildStringID(gameName, "CameraNullFrames", 0);
					cfgStr = Gods98::Config_GetTempStringValue(prop, cfgStr);
				}
				else {
					cfgStr = "";
				}
				count = std::atoi(cfgStr);
				creature->cameraNullFrames = count;
				cfgStr = Gods98::Config_BuildStringID(gameName, "CameraFlipDir", 0);
				flipDir = Gods98::Config_GetBoolValue(prop, cfgStr);
				creature->cameraFlipDir = flipDir;
  }
  else {
    creature->cameraNullFrames = 0;
  }
			cfgStr = Gods98::Config_BuildStringID(gameName, "DrillNullName", 0);
			cfgStr = Gods98::Config_GetStringValue(prop, cfgStr);
			creature->drillNullName = (char *)cfgStr;
			cfgStr = Gods98::Config_BuildStringID(gameName, "FootStepNullName", 0);
			cfgStr = Gods98::Config_GetStringValue(prop, cfgStr);
			creature->footStepNullName = (char *)cfgStr;
			cfgStr = Gods98::Config_BuildStringID(gameName, "CarryNullName", 0);
			cfgStr = Gods98::Config_GetStringValue(prop, cfgStr);
			creature->carryNullName = (char *)cfgStr;
			cfgStr = Gods98::Config_BuildStringID(gameName, "ThrowNullName", 0);
			cfgStr = Gods98::Config_GetStringValue(prop, cfgStr);
			creature->throwNullName = (char *)cfgStr;
			cfgStr = Gods98::Config_BuildStringID(gameName, "DepositNullName", 0);
			cfgStr = Gods98::Config_GetStringValue(prop, cfgStr);
			creature->depositNullName = (char *)cfgStr;
			creature->objID = objID;
			meshLOD = LegoObject_LoadMeshLOD(prop, gameName, filename, LOD_MediumPoly, 1);
			creature->polyMedium = meshLOD;
			meshLOD = LegoObject_LoadMeshLOD(prop, gameName, filename, LOD_HighPoly, 1);
			creature->polyHigh = meshLOD;
			meshLOD = LegoObject_LoadMeshLOD(prop, gameName, filename, LOD_FPPoly, creature->cameraNullFrames);
			creature->polyFP = meshLOD;
			creature->flags = CREATURE_FLAG_SOURCE;
			result = 1;
		}
		Gods98::Config_Free(prop);
	}
	return result;
}

// <LegoRR.exe @00406c00>
void __cdecl LegoRR::Creature_SwapPolyMedium(CreatureModel* creature, bool32 swap)
{
	MeshLOD_SwapTarget(creature->polyMedium, creature->contAct, !swap, 0);
}

// <LegoRR.exe @00406c30>
void __cdecl LegoRR::Creature_SwapPolyHigh(CreatureModel* creature, bool32 swap)
{
	MeshLOD_SwapTarget(creature->polyHigh, creature->contAct, !swap, 0);
}

// <LegoRR.exe @00406c60>
void __cdecl LegoRR::Creature_SwapPolyFP(CreatureModel* creature, bool32 swap, uint32 cameraNo)
{
	MeshLOD_SwapTarget(creature->polyFP, creature->contAct, !swap, cameraNo);
}

// Merged function: Object_Hide
// <LegoRR.exe @00406c90>
void __cdecl LegoRR::Creature_Hide(CreatureModel* creature, bool32 hide)
{
	Gods98::Container_Hide(creature->contAct, hide);
}

// <LegoRR.exe @00406cb0>
void __cdecl LegoRR::Creature_Clone(IN CreatureModel* srcCreature, OUT CreatureModel* destCreature)
{
	// Directly copy data from source model.
	*destCreature = *srcCreature;

	// This is a cloned model, and doesn't own string memory allocations.
	destCreature->flags &= ~CREATURE_FLAG_SOURCE;

	// Clone MeshLODs.
	destCreature->polyMedium = MeshLOD_Clone(srcCreature->polyMedium);
	destCreature->polyHigh   = MeshLOD_Clone(srcCreature->polyHigh);
	destCreature->polyFP     = MeshLOD_Clone(srcCreature->polyFP);

	// Clone activity containers.
	destCreature->contAct = Gods98::Container_Clone(srcCreature->contAct);
}

// <LegoRR.exe: no separate copy>
void __cdecl LegoRR::Creature_SetAnimationTime(CreatureModel* creature, real32 time)
{
	Gods98::Container_SetAnimationTime(creature->contAct, time);
}

// <LegoRR.exe @00406d30>
real32 __cdecl LegoRR::Creature_MoveAnimation(CreatureModel* creature, real32 elapsed, uint32 repeatCount)
{
	real32 overrun = Gods98::Container_MoveAnimation(creature->contAct, elapsed);
	
	if (repeatCount > 1) {
		if (0.0f != overrun) {
			return overrun - (real32)(Gods98::Container_GetAnimationFrames(creature->contAct) * (repeatCount - 1));
		}
	}
	
	return overrun;
}

// <LegoRR.exe: no separate copy>
real32 __cdecl LegoRR::Creature_GetAnimationTime(CreatureModel* creature)
{
	return Gods98::Container_GetAnimationTime(creature->contAct);
}

// <LegoRR.exe @00406dc0>
void __cdecl LegoRR::Creature_SetOrientation(CreatureModel* creature, real32 xDir, real32 yDir)
{
	Gods98::Container_SetOrientation(creature->contAct, nullptr, xDir, yDir, 0.0f, 0.0f, 0.0f, -1.0f);
}

// <LegoRR.exe @00406df0>
void __cdecl LegoRR::Creature_SetPosition(CreatureModel* creature, real32 xPos, real32 yPos, GetWorldZCallback zCallback, Map3D* map)
{
	const real32 zPos = zCallback(xPos, yPos, map);
	Gods98::Container_SetPosition(creature->contAct, nullptr, xPos, yPos, zPos);
}

// <LegoRR.exe @00406e40>

bool32 __cdecl LegoRR::Creature_SetActivity(CreatureModel* creature, const char* activityName, real32 elapsed)
{
	MeshLOD_RemoveTargets(creature->polyMedium);
	MeshLOD_RemoveTargets(creature->polyHigh);
	MeshLOD_RemoveTargets(creature->polyFP);

	uint32 count = *(uint32*)((char*)creature + 0x24);
	uint32 zero = 0;
	uint32 i = 0;

	// Clear 5 DWORDs
	*(uint32*)((char*)creature + 0x40) = zero;
	*(uint32*)((char*)creature + 0x44) = zero;
	*(uint32*)((char*)creature + 0x48) = zero;
	*(uint32*)((char*)creature + 0x4c) = zero;
	*(uint32*)((char*)creature + 0x50) = zero;

	// Loop if count > 0
	if (count > 0) {
		uint32* p = (uint32*)((char*)creature + 0x54);
		do {
			*p = zero;
			count = *(uint32*)((char*)creature + 0x24);
			i++;
			p++;
		} while (i < count);
	}

	bool32 success = Gods98::Container_SetActivity(creature->contAct, activityName);
	Gods98::Container_SetAnimationTime(creature->contAct, elapsed);
	return success;
}

// <LegoRR.exe @00406ec0>

void __cdecl LegoRR::Creature_Remove(CreatureModel* creature)
{
	// Remove MeshLODs.
	MeshLOD_Free(creature->polyMedium);
	MeshLOD_Free(creature->polyHigh);
	MeshLOD_Free(creature->polyFP);

	// Remove source string allocations.
	if (creature->flags & CREATURE_FLAG_SOURCE) {
		if (creature->drillNullName) {
			Gods98::Mem_Free(creature->drillNullName);
		}
		if (creature->footStepNullName) {
			Gods98::Mem_Free(creature->footStepNullName);
		}
		if (creature->cameraNullName) {
			Gods98::Mem_Free(creature->cameraNullName);
		}
		if (creature->carryNullName) {
			Gods98::Mem_Free(creature->carryNullName);
		}
		if (creature->throwNullName) {
			Gods98::Mem_Free(creature->throwNullName);
		}
	}

	// Remove activity containers.
	Gods98::Container_Remove(creature->contAct);
}

// <LegoRR.exe: address not established>
namespace LegoRR {
} // namespace LegoRR

// <LegoRR.exe @00406fb0>
Gods98::Container* __cdecl LegoRR::Creature_GetDrillNull(CreatureModel* creature)
{

	if (creature->drillNull != nullptr) {
		return creature->drillNull;

		}

	if (creature->drillNullName != nullptr) {
		creature->drillNull = Creature_FindNull(creature, creature->drillNullName, 0);

		return creature->drillNull;
	}
	return nullptr;
}

// <LegoRR.exe: no separate copy>
Gods98::Container* __cdecl LegoRR::Creature_GetCarryNull(CreatureModel* creature)
{
	if (creature->carryNullName != nullptr) {
		if (creature->carryNull != nullptr) {
			return creature->carryNull;
		}
		creature->carryNull = Creature_FindNull(creature, creature->carryNullName, 0);
		return creature->carryNull;
	}
	return nullptr;
}

// <LegoRR.exe @00407010>
Gods98::Container* __cdecl LegoRR::Creature_GetDepositNull(CreatureModel* creature)
{
	if (creature->depositNullName != nullptr) {
		if (creature->depositNull != nullptr) {
			return creature->depositNull;
		}
		creature->depositNull = Creature_FindNull(creature, creature->depositNullName, 0);
		return creature->depositNull;
	}
	return nullptr;
}

// Checks if the model has a throw null, and performs initialisation for the null if not found.
// 
// A more correct name would be Creature_HasThrowNull, but the fact that this performs initialisation is still awkward to convey.
// <LegoRR.exe @00407040>

BOOL __cdecl LegoRR::Creature_CheckThrowNull(CreatureModel* creature)
{
	if ((creature->throwNull == nullptr) && (creature->throwNullName != nullptr)) {
		creature->throwNull = Creature_FindNull(creature, creature->throwNullName, 0);
	}
	if (creature->throwNull != nullptr) {
		if (Container_GetZXRatio(creature->throwNull) != 1.0f) { // the disc's 1.0f at 0x49e058 is this module's own float constant (pool 0.0f, 1.0f)
			return TRUE;
		}
	}
	return FALSE;
}

// <LegoRR.exe @00407090>
real32 __cdecl LegoRR::Creature_GetTransCoef(CreatureModel* creature)
{
	return Gods98::Container_GetTransCoef(creature->contAct);
}

#pragma endregion
