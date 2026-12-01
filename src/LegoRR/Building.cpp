#if defined(_MSC_VER)
#define VCMATCH_SUPPRESS_BUILDING_CAMERA_NULL_DECL
#endif
// Building.cpp : 
//

#include "../Gods98/Config.h"
#include "../Gods98/Utils.h"
#include "../Gods98/Activities.h"
#include "SelectPlace.h"
#include "LegoObject.h"
#include "Upgrade.h"
#include "Weapons.h"

#include "Building.h"
// Counter compensation for this file's include spellings (VC5_SYMPAD, see common.h).
VC5_SYMPAD_Y(20, 0);

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// Merged function: Object_GetActivityContainer
// <LegoRR.exe @00406e30>
Gods98::Container* __cdecl LegoRR::Building_GetActivityContainer(BuildingModel* building)
{
	return building->contAct;
}

// Merged function: Object_FindNull
// <LegoRR.exe @00406f50>
Gods98::Container* __cdecl LegoRR::Building_FindNull(BuildingModel* building, const char* name, uint32 frameNo)
{
	const char* partName = Gods98::Container_FormatPartName(building->contAct, name, &frameNo);
	return Gods98::Container_SearchTree(building->contAct, partName, Gods98::Container_SearchMode::FirstMatch, nullptr);
}

// <LegoRR.exe @00407d60>

bool32 __cdecl LegoRR::Building_Load(OUT BuildingModel* building, LegoObject_ID objID, Gods98::Container* root, const char* filename, const char* gameName)
{
	Gods98::Config* config;
	char* str;
	uint32 numParts, i;
	char* stringParts[100];
	char buffName[1024];
	char buffPath[1024];

	std::memset(building, 0, sizeof(BuildingModel));

	if (building->contAct = Gods98::Container_Load(root, filename, "ACT", true)) {
		std::strcpy(buffName, filename);
		numParts = Gods98::Util_Tokenise(buffName, stringParts, "\\");
		for (i = 1; i < numParts; i++) stringParts[i][-1] = '\\';
		std::sprintf(buffPath, "%s\\%s.%s", buffName, stringParts[numParts - 1], ACTIVITY_FILESUFFIX);

		if (config = Gods98::Config_Load(buffPath)) {
			if (building->carryNullName = Gods98::Config_GetStringValue(config, Config_ID(gameName, "CarryNullName"))) {
				building->carryNullFrames = std::atoi(Gods98::Config_GetTempStringValue(config, Config_ID(gameName, "CarryNullFrames")) ? Gods98::Config_GetTempStringValue(config, Config_ID(gameName, "CarryNullFrames")) : "");
			}
			else building->carryNullFrames = 0;

			if (building->cameraNullName = Gods98::Config_GetStringValue(config, Config_ID(gameName, "CameraNullName"))) {
				building->cameraNullFrames = std::atoi(Gods98::Config_GetTempStringValue(config, Config_ID(gameName, "CameraNullFrames")) ? Gods98::Config_GetTempStringValue(config, Config_ID(gameName, "CameraNullFrames")) : "");
			}
			else building->cameraNullFrames = 0;

			if (building->toolNullName = Gods98::Config_GetStringValue(config, Config_ID(gameName, "ToolNullName"))) {
				building->toolNullFrames = std::atoi(Gods98::Config_GetTempStringValue(config, Config_ID(gameName, "ToolNullFrames")) ? Gods98::Config_GetTempStringValue(config, Config_ID(gameName, "ToolNullFrames")) : "");
			}
			else building->toolNullFrames = 0;

			building->depositNullName = Gods98::Config_GetStringValue(config, Config_ID(gameName, "DepositNullName"));
			building->fireNullName = Gods98::Config_GetStringValue(config, Config_ID(gameName, "FireNullName"));
			building->entranceNullName = Gods98::Config_GetStringValue(config, Config_ID(gameName, "EntranceNullName"));
			building->yPivot = Gods98::Config_GetStringValue(config, Config_ID(gameName, "yPivot"));
			building->xPivot = Gods98::Config_GetStringValue(config, Config_ID(gameName, "xPivot"));

			if (Gods98::Config_GetTempStringValue(config, Config_ID(gameName, "PivotMaxZ"))) {
				building->weapons.pivotMaxZ = (real32)std::atof(Gods98::Config_GetTempStringValue(config, Config_ID(gameName, "PivotMaxZ")) ? Gods98::Config_GetTempStringValue(config, Config_ID(gameName, "PivotMaxZ")) : "");
			}
			else building->weapons.pivotMaxZ = 1.0f;

			if (Gods98::Config_GetTempStringValue(config, Config_ID(gameName, "PivotMinZ"))) {
				building->weapons.pivotMinZ = (real32)std::atof(Gods98::Config_GetTempStringValue(config, Config_ID(gameName, "PivotMinZ")) ? Gods98::Config_GetTempStringValue(config, Config_ID(gameName, "PivotMinZ")) : "");
			}
			else building->weapons.pivotMinZ = -1.0f;

			Upgrade_Load(&building->upgrades, config, gameName);

			building->shapePoints = (Point2I*)Gods98::Mem_Alloc(sizeof(Point2I) * 10);
			building->shapeCount = 1;
			building->shapePoints[0].x = building->shapePoints[0].y = 0;

			if (str = Gods98::Config_GetStringValue(config, Config_ID(gameName, "Shape"))) {
				numParts = Gods98::Util_Tokenise(str, stringParts, ":");
				for (i = 0; i < numParts; i++) {
					char* s = stringParts[i];
					Point2I* point = &building->shapePoints[building->shapeCount++];
					point->x = std::atoi(s);
					point->y = std::atoi(std::strstr(s, ",") + 1);
				}
				Gods98::Mem_Free(str);
			}

			if (str = (char*)Gods98::Config_GetTempStringValue(config, Config_ID(gameName, "PowerLevelScene"))) {
				std::sprintf(buffPath, "%s\\%s", buffName, str);
				building->contPowerLevel = Gods98::Container_Load(root, buffPath, "LWS", true);
			}

			Gods98::Config_Free(config);
		}

		Gods98::Container_Hide(building->contAct, true);
		building->objID = objID;
		building->flags = BUILDING_FLAG_NONE;
		return true;
	}
	return false;
}

// <LegoRR.exe @004082e0>

void __cdecl LegoRR::Building_ChangePowerLevel(BuildingModel* building, bool32 increment)
{

	if (increment) {
		building->powerLevel = building->powerLevel - (1.0f - building->powerLevel) * -0.10000000149011612f;
	}
	else {
		float level = (building->powerLevel - 0.10000000149011612f) * 10.0f;
		building->powerLevel = level * 0.1111111119389534f;
	}
	if (building->powerLevel < 0.0f) {
		building->powerLevel = 0.0f;
	}

	building->flags |= BUILDING_FLAG_UPDATEPOWERLEVEL; // A call to SetAnimationTime is required.
}

// <LegoRR.exe @00408360>
const Point2I* __cdecl LegoRR::Building_GetShapePoints(BuildingModel* building, OPTIONAL OUT uint32* shapeCount)
{
	if (shapeCount) *shapeCount = building->shapeCount;
	return building->shapePoints;
}

// <LegoRR.exe: address not established>

// Merged function: Object_SetOwnerObject
// <LegoRR.exe @00408380>
void __cdecl LegoRR::Building_SetOwnerObject(BuildingModel* building, LegoObject* liveObj)
{
	Gods98::Container_SetUserData(building->contAct, liveObj);
}

void __cdecl LegoRR::Building_SetUpgradeActivity(BuildingModel* building, OPTIONAL const char* activityName)
{
	LegoObject* upg;
	Upgrade_PartModel* upgradePart;
	Upgrade_PartInfo* partInfo;
	Gods98::Container* partParentCont;
	Gods98::Container* partChildCont;
	const char* partName;
	uint32 i, j, index, zero;

	upg = building->upgrades.firstObject;

	for (i = 0; i < WEAPON_MAXWEAPONS; i++) {
		building->weapons.weaponParts[i] = nullptr;
		building->weapons.yPivotNulls[i] = nullptr;
		building->weapons.xPivotNulls[i] = nullptr;
		for (j = 0; j < WEAPON_MAXFIRES; j++) {
			building->weapons.fireNullPairs[i][j] = nullptr;
		}
	}

	building->weapons.weaponCount = 0;

	for (; upg != nullptr; upg = upgradePart->nextObject) {

		upgradePart = upg->upgradePart;
		partInfo = upgradePart->partInfo;

		partParentCont = Building_FindNull(building, partInfo->nullObjectName, partInfo->nullFrameNo);
		partChildCont = Upgrade_Part_GetActivityContainer(upgradePart);
		Gods98::Container_SetParent(partChildCont, partParentCont);
		Gods98::Container_ClearTransform(partChildCont);
		if (activityName != nullptr) {
			Upgrade_Part_SetActivity(upgradePart, activityName);
		}
		else {
			const char* standName = objectGlobs.activityName[Activity_Stand];
			Gods98::Container_SetActivity(upgradePart->cont, standName);
		}

		if (partInfo->weaponName != nullptr) {
			index = building->weapons.weaponCount;
			zero = 0;

			building->weapons.fireNullPairFrames[index] = 0;

			for (j = 0; j < WEAPON_MAXFIRES; j++) {
				building->weapons.fireNullPairs[index][j] = nullptr;
				partName = Gods98::Container_FormatPartName(building->contAct, building->fireNullName, &building->weapons.fireNullPairFrames[index]);
				building->weapons.fireNullPairs[index][building->weapons.fireNullPairFrames[index]] = Gods98::Container_SearchTree(partChildCont, partName, Gods98::Container_SearchMode::FirstMatch, nullptr);
				if (building->weapons.fireNullPairs[index][building->weapons.fireNullPairFrames[index]++] == nullptr) break;
			}

			partName = Gods98::Container_FormatPartName(building->contAct, building->xPivot, &zero);
			building->weapons.xPivotNulls[index] = Gods98::Container_SearchTree(partChildCont, partName, Gods98::Container_SearchMode::FirstMatch, nullptr);

			partName = Gods98::Container_FormatPartName(building->contAct, building->yPivot, &zero);
			building->weapons.yPivotNulls[index] = Gods98::Container_SearchTree(partChildCont, partName, Gods98::Container_SearchMode::FirstMatch, nullptr);

			building->weapons.weaponParts[index] = partInfo;
			building->weapons.weaponCount++;
		}
	}
}

// <LegoRR.exe @00408570>

bool32 __cdecl LegoRR::Building_SetActivity(BuildingModel* building, const char* activityName, real32 elapsed)
{
	uint32 i;
	bool32 success;

	for (i = 0; i < building->carryNullFrames; i++) {
		building->carryNulls[i] = nullptr;
	}
	for (i = 0; i < building->cameraNullFrames; i++) {
		building->cameraNulls[i] = nullptr;
	}
	building->depositNull = nullptr;
	building->entranceNull = nullptr;
	success = Gods98::Container_SetActivity(building->contAct, activityName);
	Gods98::Container_SetAnimationTime(building->contAct, elapsed);
	Building_SetUpgradeActivity(building, activityName);
	return success;
}

// <LegoRR.exe: address not established>
namespace LegoRR {
} // namespace LegoRR

// <LegoRR.exe @00408620>

void __cdecl LegoRR::Building_Clone(IN BuildingModel* srcBuilding, OUT BuildingModel* destBuilding)
{
	Gods98::Container* contAct;
	int unusedInt;
	BuildingModel* srcModel;
	BuildingModel* destModel;

	srcModel = srcBuilding;
	destModel = destBuilding;
	memcpy(destModel, srcModel, 0x53 * sizeof(uint32));
	destBuilding->flags = destBuilding->flags & ~BUILDING_FLAG_SOURCE;
	contAct = Gods98::Container_Clone(srcBuilding->contAct);
	destBuilding->contAct = contAct;
	if (srcBuilding->contPowerLevel != nullptr) {
		contAct = Gods98::Container_Clone(srcBuilding->contPowerLevel);
		destBuilding->contPowerLevel = contAct;
	}
}

// <LegoRR.exe @00408670>
void __cdecl LegoRR::Building_Hide(BuildingModel* building, bool32 hide)
{
	Gods98::Container_Hide(building->contAct, hide);

	if (building->contPowerLevel != nullptr) {
		Gods98::Container_Hide(building->contPowerLevel, hide);
	}
}

// Merged function: Object_IsHidden
// <LegoRR.exe @004086a0>
bool32 __cdecl LegoRR::Building_IsHidden(BuildingModel* building)
{
	return Gods98::Container_IsHidden(building->contAct);
}

// <LegoRR.exe @004086c0>
void __cdecl LegoRR::Building_SetOrientation(BuildingModel* building, real32 xDir, real32 yDir)
{
	Gods98::Container_SetOrientation(building->contAct, nullptr, xDir, yDir, 0.0f, 0.0f, 0.0f, -1.0f);

	if (building->contPowerLevel != nullptr) {
		Gods98::Container_SetOrientation(building->contPowerLevel, nullptr, xDir, yDir, 0.0f, 0.0f, 0.0f, -1.0f);
	}
}

// <LegoRR.exe @00408710>
void __cdecl LegoRR::Building_SetPosition(BuildingModel* building, real32 xPos, real32 yPos, GetWorldZCallback zCallback, Map3D* map)
{
	const real32 zPos = zCallback(xPos, yPos, map);
	Gods98::Container_SetPosition(building->contAct, nullptr, xPos, yPos, zPos);

	if (building->contPowerLevel != nullptr) {
		Gods98::Container_SetPosition(building->contPowerLevel, nullptr, xPos, yPos, zPos);
	}
}

// <LegoRR.exe @00408770>
Gods98::Container* __cdecl LegoRR::Building_GetCarryNull(BuildingModel* building, uint32 frameNo)
{
	if (building->carryNullName != nullptr) {
		if (building->carryNulls[frameNo] != nullptr) {
			return building->carryNulls[frameNo];
		}
		building->carryNulls[frameNo] = Building_FindNull(building, building->carryNullName, frameNo);
		return building->carryNulls[frameNo];
	}
	return nullptr;
}

// <LegoRR.exe @004087b0>
Gods98::Container* __cdecl LegoRR::Building_GetDepositNull(BuildingModel* building)
{
	if (building->depositNullName != nullptr) {
		if (building->depositNull != nullptr) {
			return building->depositNull;
		}
		building->depositNull = Building_FindNull(building, building->depositNullName, 0);
		return building->depositNull;
	}
	return nullptr;
}

// <LegoRR.exe @004087e0>
Gods98::Container* __cdecl LegoRR::Building_GetEntranceNull(BuildingModel* building)
{
	if (building->entranceNullName != nullptr) {
		if (building->entranceNull != nullptr) {
			return building->entranceNull;
		}
		building->entranceNull = Building_FindNull(building, building->entranceNullName, 0);
		return building->entranceNull;
	}
	return nullptr;
}

// <LegoRR.exe @00408810>
Gods98::Container* __cdecl LegoRR::Building_GetToolNull(BuildingModel* building, uint32 frameNo)
{
	if (building->toolNullName != nullptr) {
		if (building->toolNulls[frameNo] != nullptr) {
			return building->toolNulls[frameNo];
		}
		building->toolNulls[frameNo] = Building_FindNull(building, building->toolNullName, frameNo);
		return building->toolNulls[frameNo];
	}
	return nullptr;
}

// <LegoRR.exe @00408850>
uint32 __cdecl LegoRR::Building_GetCarryNullFrames(BuildingModel* building)
{
	return building->carryNullFrames;
}

// <LegoRR.exe @00408860>
real32 __cdecl LegoRR::Building_MoveAnimation(BuildingModel* building, real32 elapsed, uint32 repeatCount)
{
	real32 overrun = Gods98::Container_MoveAnimation(building->contAct, elapsed);
	real32 result;
	if (repeatCount > 1 && 0.0f != overrun) {
		result = overrun - static_cast<real32>(Gods98::Container_GetAnimationFrames(building->contAct) * (repeatCount - 1));
	} else {
		result = overrun;
	}
	overrun = result;

	if (building->flags & BUILDING_FLAG_UPDATEPOWERLEVEL) {
		if (building->contPowerLevel != nullptr) {
			const uint32 animFrames = Gods98::Container_GetAnimationFrames(building->contPowerLevel);
			const real32 animTime = static_cast<real32>(animFrames) * building->powerLevel;
			Gods98::Container_SetAnimationTime(building->contPowerLevel, animTime);
		}
		building->flags &= ~BUILDING_FLAG_UPDATEPOWERLEVEL;
	}

	return overrun;
}

// <LegoRR.exe @00408930>
real32 __cdecl LegoRR::Building_GetTransCoef(BuildingModel* building)
{
	return 0.0f;
}

// <LegoRR.exe @00408940>

void __cdecl LegoRR::Building_Remove(BuildingModel* building)
{
	// Remove upgrade model part objects.
	Building_SetUpgradeLevel(building, -1);

	if (building->contPowerLevel != nullptr) {
		Gods98::Container_Remove(building->contPowerLevel);
	}
	Gods98::Container_Remove(building->contAct);

}

// When `current` is true, the function returns whether the object can currently get this upgrade.
//  (AKA, has the object not gotten the upgrade yet? And does it support the upgrade type?)
// Otherwise the function returns whether the object type supports the upgrade at all.
// <LegoRR.exe @00408970>
bool32 __cdecl LegoRR::Building_CanUpgradeType(BuildingModel* building, LegoObject_UpgradeType upgradeType, bool32 current)
{
	const LegoObject_UpgradeFlags mask = LegoObject_UpgradeToFlag(upgradeType);

	if (current && (building->upgrades.levelFlags & mask)) {

		return false;
	}
	// Fallback to checking upgrade capabilities, if not currently upgraded.
	return (building->upgrades.levelFlags & mask);
}

// <LegoRR.exe @004089a0>
void __cdecl LegoRR::Building_SetUpgradeLevel(BuildingModel* building, uint32 objLevel)
{

	Upgrade_SetUpgradeLevel(&building->upgrades, objLevel);
	Building_SetUpgradeActivity(building, nullptr);
}

#pragma endregion
