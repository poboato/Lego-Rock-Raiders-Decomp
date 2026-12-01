// Upgrade.cpp : 
//

#include "../Gods98/Config.h"
#include "../Gods98/Memory.h"
#include "../Gods98/Utils.h"
#include "../Gods98/Containers.h"
#include "Lego.h"
#include "LegoObject.h"

#include "Upgrade.h"

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe: address not established>
//void __cdecl LegoRR::Upgrade_Part_Hide(Upgrade_PartModel* upgradePart, bool32 hide);

// <LegoRR.exe: address not established>
//Gods98::Container* __cdecl LegoRR::Upgrade_Part_GetActivityContainer(Upgrade_PartModel* upgradePart);

// <LegoRR.exe: address not established>
//Gods98::Container* __cdecl LegoRR::Upgrade_Part_FindNull(Upgrade_PartModel* upgradePart, const char* name, uint32 frameNo);

// <LegoRR.exe: address not established>
//void __cdecl LegoRR::Upgrade_Part_SetOwnerObject(Upgrade_PartModel* upgradePart, LegoObject* liveObj);

// <LegoRR.exe: address not established>
//bool32 __cdecl LegoRR::Upgrade_Part_IsHidden(Upgrade_PartModel* upgradePart);

// <LegoRR.exe @0046c030>
/// Load an upgrade part model, trying LWO, then ACT, then MESH container types.
void __cdecl LegoRR::Upgrade_Part_Load(OUT Upgrade_PartModel* upgradePart, LegoObject_ID objID, Gods98::Container* root, const char* filename)
{
	std::memset(upgradePart, 0, sizeof(Upgrade_PartModel));

	upgradePart->cont = Gods98::Container_Load(root, filename, "LWO", true);
	if (upgradePart->cont == nullptr) {
		upgradePart->cont = Gods98::Container_Load(root, filename, "ACT", true);
	}
	if (upgradePart->cont == nullptr) {
		upgradePart->cont = Gods98::Container_Load(root, filename, "MESH", true);
	}

	upgradePart->nextObject = nullptr;
	upgradePart->objID = objID;
}

// <LegoRR.exe @0046c0b0>
/// Copy an upgrade part model, giving the copy its own cloned container.
void __cdecl LegoRR::Upgrade_Part_Clone(IN Upgrade_PartModel* srcUpgradePart, OUT Upgrade_PartModel* destUpgradePart)
{
	*destUpgradePart = *srcUpgradePart;
	destUpgradePart->cont = Gods98::Container_Clone(srcUpgradePart->cont);
}

// <LegoRR.exe @0046c0f0>
/// Free the upgrade part's container.
void __cdecl LegoRR::Upgrade_Part_Remove(Upgrade_PartModel* upgradePart)
{
	Gods98::Container_Remove(upgradePart->cont);
}

// <LegoRR.exe @0046c110>
/// Advance the upgrade part's animation.
/// NOTE: Vanilla discards the overrun from Container_MoveAnimation and always returns 0.0f.
real32 __cdecl LegoRR::Upgrade_Part_MoveAnimation(Upgrade_PartModel* upgradePart, real32 elapsed, uint32 unused_unkFrameNo)
{
	Gods98::Container_MoveAnimation(upgradePart->cont, elapsed);
	return 0.0f;
}

// <LegoRR.exe @0046c130>
/// Set the upgrade part's activity, falling back to the Stand activity when it doesn't exist.
bool32 __cdecl LegoRR::Upgrade_Part_SetActivity(Upgrade_PartModel* upgradePart, const char* activityName)
{
	bool32 result = Gods98::Container_SetActivity(upgradePart->cont, activityName);
	if (!result) {
		const char* standActivity = objectGlobs.activityName[Activity_Stand];
		result = Gods98::Container_SetActivity(upgradePart->cont, standActivity);
	}
	return result;
}

// <LegoRR.exe @0046c160>
/// Load the Upgrades block of an object's ae file: one list of parts per "Level%i%i%i%i" key
/// (carry, scan, speed, drill bits), each item being "nullName,nullFrame[,weaponName]".
void __cdecl LegoRR::Upgrade_Load(OUT UpgradesModel* upgrades, const Gods98::Config* act, const char* gameName)
{
	char* stringParts[10];
	char buff[256];

	upgrades->partCount = 0;
	upgrades->parts = (Upgrade_PartInfo*)Gods98::Mem_Alloc(sizeof(Upgrade_PartInfo) * 200);
	std::memset(upgrades->parts, 0, sizeof(Upgrade_PartInfo) * 200);

	for (uint32 level = 0; level < 0x10; level++) {
		std::sprintf(buff, "Level%i%i%i%i", ((level >> 3) & 0x1), ((level >> 2) & 0x1), ((level >> 1) & 0x1), (level & 0x1));

		const Gods98::Config* prop = Gods98::Config_FindArray(act, Config_ID(gameName, "Upgrades", buff));
		if (prop != nullptr) {
			upgrades->levelFlags = (LegoObject_UpgradeFlags)(upgrades->levelFlags | level);
		}
		while (prop != nullptr) {
			Upgrade_PartInfo* partInfo = &upgrades->parts[upgrades->partCount];

			std::strcpy(buff, prop->dataString);
			if (Gods98::Util_Tokenise(buff, stringParts, ",") == 3) {
				partInfo->weaponName = (char*)Gods98::Mem_Alloc(std::strlen(stringParts[2]) + 1);
				std::strcpy(partInfo->weaponName, stringParts[2]);
			}
			partInfo->nullObjectName = Gods98::Util_StrCpy(stringParts[0]);
			partInfo->level = level;
			partInfo->nullFrameNo = std::atoi(stringParts[1]) - 1;
			partInfo->upgradeData = Lego_GetUpgradePartModel(prop->itemName);
			upgrades->partCount++;
			prop = Gods98::Config_GetNextItem(prop);
		}
	}

	if (upgrades->partCount == 0) {
		Gods98::Mem_Free(upgrades->parts);
		upgrades->parts = nullptr;
	}
}

// <LegoRR.exe @0046c340>
/// Replace the upgrade part objects with the parts listed for the given level.
void __cdecl LegoRR::Upgrade_SetUpgradeLevel(UpgradesModel* upgrades, uint32 objLevel)
{
	LegoObject* partObj = upgrades->firstObject;
	Upgrade_PartModel* partModel;

	while (partObj != nullptr) {
		partModel = partObj->upgradePart;
		LegoObject* nextObj = partModel->nextObject;
		LegoObject_Remove(partObj);
		partObj = nextObj;
	}

	upgrades->currentLevel = objLevel;
	upgrades->firstObject = nullptr;

	for (sint32 upgradeID = 0; upgradeID < upgrades->partCount; upgradeID++) { // sint32: GCC has no ++ on an enum (same code: LegoObject_ID is a sint32 enum)
		if (upgrades->parts[upgradeID].level == objLevel) {
			partObj = LegoObject_Create(upgrades->parts[upgradeID].upgradeData, LegoObject_UpgradePart, (LegoObject_ID)upgradeID);

			if (upgrades->firstObject == nullptr) {
				upgrades->firstObject = partObj;
			}
			else {
				partModel->nextObject = partObj;
			}
			partModel = partObj->upgradePart;
			partModel->partInfo = &upgrades->parts[upgradeID];
		}
	}
}

#pragma endregion
