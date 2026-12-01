// Dependencies.cpp : 
//

#include "../Gods98/Config.h"
#include "../Gods98/Memory.h"
#include "../Gods98/Utils.h"
#include "Lego.h"
#include "LegoObject.h"
#include "Stats.h"

#include "Dependencies.h"

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @004b8bc8>
Dependencies_Globs dependencyGlobs;
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @0040ab10>
/// Enable or disable dependency checks (debug toggle).
void __cdecl LegoRR::Dependencies_SetEnabled(bool32 on)
{
	dependencyGlobs.disabled = !on;
}

// <LegoRR.exe @0040ab30>
/// Clear the runtime state flags (4, 8, 0x100) of every object level, keeping the config flags.
void __cdecl LegoRR::Dependencies_Reset_ClearAllLevelFlags_10c(void)
{
	for (uint32 i = 0; i < LegoObject_Type_Count; i++) {
		for (uint32 j = 0; j < LegoObject_ID_Count; j++) {
			for (uint32 k = 0; k < OBJECT_MAXLEVELS; k++) {
				dependencyGlobs.table[i][j].levelFlags[k] &= ~(DEPENDENCY_FLAG_UNK_4|DEPENDENCY_FLAG_UNK_8|DEPENDENCY_FLAG_UNK_100);
			}
		}
	}
}

// <LegoRR.exe @0040ab70>
/// Load the Dependencies block: each key "<HitOnceStay|*>:Object[:Level]" lists the
/// objects ("Object[:Level]", comma separated) required before it becomes available.
void __cdecl LegoRR::Dependencies_Initialise(const Gods98::Config* config, const char* gameName)
{

	// Stock body: table indexed in full at every use (no DependencyData pointer); requireObjParts
	// is 3 entries in stock (one unused slot, needed for the frame layout).
	char* targetParts[3];
	char* requireObjParts[3];
	char* requireParts[10];
	const Gods98::Config* prop;
	uint32 numParts, numRequired, numReqParts, objLevel, i, k;
	LegoObject_Type objType, requireObjType;
	LegoObject_ID objID, requireObjID;
	bool32 hitOnceStay;

	for (prop = Gods98::Config_FindArray(config, Config_ID(gameName, "Dependencies"));
		 prop != nullptr; prop = Gods98::Config_GetNextItem(prop))
	{
		numParts = Gods98::Util_Tokenise((char*)prop->itemName, targetParts, ":");
		if (Lego_GetObjectByName(targetParts[1], &objType, &objID, nullptr)) {
			hitOnceStay = (::_stricmp(targetParts[0], "HitOnceStay") == 0);
			if (numParts == 3) {
				objLevel = std::atoi(targetParts[2]);
				Stats_GetLevels(objType, objID);
				if (hitOnceStay) dependencyGlobs.table[objType][objID].levelFlags[objLevel] |= DEPENDENCY_FLAG_HITONCESTAY;
				dependencyGlobs.table[objType][objID].manualLevel = true;
			}
			else {
				objLevel = 0;
				if (hitOnceStay) {
					for (k = 0; k < OBJECT_MAXLEVELS; k++) dependencyGlobs.table[objType][objID].levelFlags[k] |= DEPENDENCY_FLAG_HITONCESTAY;
				}
				dependencyGlobs.table[objType][objID].manualLevel = false;
			}

			numRequired = Gods98::Util_Tokenise((char*)prop->dataString, requireParts, ",");
			dependencyGlobs.table[objType][objID].requirements[objLevel] = (DependencyRequirement*)Gods98::Mem_Alloc(numRequired * sizeof(DependencyRequirement));
			dependencyGlobs.table[objType][objID].numRequirements[objLevel] = numRequired;

			for (i = 0; i < numRequired; i++) {
				numReqParts = Gods98::Util_Tokenise(requireParts[i], requireObjParts, ":");
				if (Lego_GetObjectByName(requireObjParts[0], &requireObjType, &requireObjID, nullptr)) {
					dependencyGlobs.table[objType][objID].requirements[objLevel][numRequired - i - 1].objType = requireObjType;
					dependencyGlobs.table[objType][objID].requirements[objLevel][numRequired - i - 1].objID = requireObjID;
					if (numReqParts == 2) {
						uint32 requireObjLevel = std::atoi(requireObjParts[1]);
						Stats_GetLevels(requireObjType, requireObjID);
						dependencyGlobs.table[objType][objID].requirements[objLevel][numRequired - i - 1].objLevel = requireObjLevel;
						dependencyGlobs.table[objType][objID].requirements[objLevel][numRequired - i - 1].hasLevel = true;
					}
					else {
						dependencyGlobs.table[objType][objID].requirements[objLevel][numRequired - i - 1].hasLevel = false;
					}
				}
			}
		}
	}
	Dependencies_UpdateAll();

}

// <LegoRR.exe @0040aea0>
/// Are all requirements for this object level met by existing objects? A HitOnceStay
/// level stays met once it has been met (flag 2).
bool32 __cdecl LegoRR::Dependencies_Object_AreMet(LegoObject_Type objType, LegoObject_ID objID, uint32 objLevel)
{
	if (!dependencyGlobs.disabled) {
		DependencyFlags* levelFlags = &dependencyGlobs.table[objType][objID].levelFlags[objLevel];
		if (!(*levelFlags & DEPENDENCY_FLAG_UNK_2)) {
			DependencyRequirement* requirements;
			uint32 count;
			Dependencies_Object_GetRequirements(objType, objID, objLevel, &requirements, &count);
			for (uint32 i = 0; i < count; i++) {
				if (!LegoObject_RunThroughListsSkipUpgradeParts(reinterpret_cast<LegoObject_RunThroughListsCallback>(Dependencies_Callback_MeetsRequirement), &requirements[i]))
					return false;
			}
			if (*levelFlags & DEPENDENCY_FLAG_HITONCESTAY) {
				*levelFlags |= DEPENDENCY_FLAG_UNK_2;
			}
		}
	}
	return true;
}

// <LegoRR.exe @0040af40>
/// Does this object satisfy the requirement (passed as the second argument)?
/// Requirements on stored object types (ore, crystals...) always pass.
bool32 __cdecl LegoRR::Dependencies_Callback_MeetsRequirement(LegoObject* liveObj, LegoObject* otherObj)
{
	const DependencyRequirement* requirement = reinterpret_cast<const DependencyRequirement*>(otherObj);

	if (!LegoObject_CanStoredObjectTypeBeSpawned(requirement->objType)) {
		if (requirement->objType != liveObj->type)
			return false;
		if (requirement->objID != liveObj->id)
			return false;
		if (requirement->hasLevel && requirement->objLevel > liveObj->objLevel)
			return false;
	}
	return true;
}

// <LegoRR.exe @0040af90>
/// Get the requirements list for an object (per level when the entry has manual levels).
void __cdecl LegoRR::Dependencies_Object_GetRequirements(LegoObject_Type objType, LegoObject_ID objID, uint32 objLevel, OUT DependencyRequirement** requirements, OUT uint32* count)
{
	if (dependencyGlobs.table[objType][objID].manualLevel) {
		*requirements = dependencyGlobs.table[objType][objID].requirements[objLevel];
		*count = dependencyGlobs.table[objType][objID].numRequirements[objLevel];
		return;
	}
	*requirements = dependencyGlobs.table[objType][objID].requirements[0];
	*count = dependencyGlobs.table[objType][objID].numRequirements[0];
	return;
}

// <LegoRR.exe @0040b000>
/// List every object (and level) that has the given object among its requirements.
void __cdecl LegoRR::Dependencies_Object_Unlock(LegoObject_Type objType, LegoObject_ID objID, uint32 objLevel, DependencyUnlocks* unlocks)
{
	unlocks->count = 0;

	for (uint32 i = 0; i < LegoObject_Type_Count; i++) {
		for (uint32 j = 0; j < LegoObject_ID_Count; j++) {
			DependencyRequirement* requirements;
			uint32 numRequirements;

			if (dependencyGlobs.table[i][j].manualLevel) {
				for (uint32 k = 0; k < OBJECT_MAXLEVELS; k++) {
					Dependencies_Object_GetRequirements((LegoObject_Type)i, (LegoObject_ID)j, k, &requirements, &numRequirements);
					for (uint32 r = 0; r < numRequirements; r++) {
						if (requirements[r].objType == objType && requirements[r].objID == objID &&
							(!requirements[r].hasLevel || requirements[r].objLevel == objLevel))
						{
							unlocks->objTypes[unlocks->count] = (LegoObject_Type)i;
							unlocks->objIDs[unlocks->count] = (LegoObject_ID)j;
							unlocks->objLevels[unlocks->count] = k;
							unlocks->objHasLevels[unlocks->count] = true;
							unlocks->count++;
						}
					}
				}
			}
			else {
				Dependencies_Object_GetRequirements((LegoObject_Type)i, (LegoObject_ID)j, 0, &requirements, &numRequirements);
				for (uint32 r = 0; r < numRequirements; r++) {
					if (requirements[r].objType == objType && requirements[r].objID == objID &&
						(!requirements[r].hasLevel || requirements[r].objLevel == objLevel))
					{
						unlocks->objTypes[unlocks->count] = (LegoObject_Type)i;
						unlocks->objIDs[unlocks->count] = (LegoObject_ID)j;
						unlocks->objHasLevels[unlocks->count] = false;
						unlocks->count++;
					}
				}
			}
		}
	}
}

// <LegoRR.exe @0040b1b0>
/// Re-evaluate every object level's dependencies, tracking newly met (4) and changed (8) states.
void __cdecl LegoRR::Dependencies_UpdateAll(void)
{
	for (uint32 i = 0; i < LegoObject_Type_Count; i++) {
		for (uint32 j = 0; j < LegoObject_ID_Count; j++) {
			for (uint32 k = 0; k < OBJECT_MAXLEVELS; k++) {
				if (k == 1 && dependencyGlobs.table[i][j].manualLevel)
					break;

				DependencyFlags* levelFlags = &dependencyGlobs.table[i][j].levelFlags[k];
				if (!(*levelFlags & DEPENDENCY_FLAG_UNK_8)) {
					const bool32 met = Dependencies_Object_AreMet((LegoObject_Type)i, (LegoObject_ID)j, k);
					if (met) {
						DependencyFlags flags = *levelFlags;
						if (!(flags & DEPENDENCY_FLAG_UNK_4)) {
							*levelFlags = flags | DEPENDENCY_FLAG_UNK_4;
						}
						else {
							*levelFlags = (flags & ~DEPENDENCY_FLAG_UNK_4) | DEPENDENCY_FLAG_UNK_8;
						}
					}
					else {
						DependencyFlags flags = *levelFlags;
						if (flags & DEPENDENCY_FLAG_UNK_4) {
							*levelFlags = (flags & ~DEPENDENCY_FLAG_UNK_4) | DEPENDENCY_FLAG_UNK_8;
						}
					}
				}
			}
		}
	}
}

// <LegoRR.exe @0040b250>
/// Get flag 4 for an object level (level 0 unless the entry has manual levels).
bool32 __cdecl LegoRR::Dependencies_Object_IsLevelFlag4(LegoObject_Type objType, LegoObject_ID objID, uint32 objLevel)
{
	if (dependencyGlobs.table[objType][objID].manualLevel) {
		return (dependencyGlobs.table[objType][objID].levelFlags[objLevel] & DEPENDENCY_FLAG_UNK_4);
	}
	return (dependencyGlobs.table[objType][objID].levelFlags[0] & DEPENDENCY_FLAG_UNK_4);
}

// <LegoRR.exe @0040b2a0>
/// Set flag 0x100 for an object level.
void __cdecl LegoRR::Dependencies_Object_AddLevelFlag_100(LegoObject_Type objType, LegoObject_ID objID, uint32 objLevel)
{
	dependencyGlobs.table[objType][objID].levelFlags[objLevel] |= DEPENDENCY_FLAG_UNK_100;
}

// <LegoRR.exe @0040b2e0>
/// Get flag 0x100 for an object level.
bool32 __cdecl LegoRR::Dependencies_Object_GetLevelFlag_100(LegoObject_Type objType, LegoObject_ID objID, uint32 objLevel)
{
	return (dependencyGlobs.table[objType][objID].levelFlags[objLevel] & DEPENDENCY_FLAG_UNK_100);
}

#pragma endregion
