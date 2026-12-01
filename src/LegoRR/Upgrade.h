// Upgrade.h : 
//

#pragma once

#include "GameCommon.h"

namespace LegoRR
{; // !<---

/**********************************************************************************
 ******** Forward Declarations
 **********************************************************************************/

#pragma region Forward Declarations

struct LegoObject;
struct Upgrade_PartInfo;
struct Upgrade_PartModel;
struct UpgradesModel;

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

#pragma endregion

/**********************************************************************************
 ******** Structures
 **********************************************************************************/

#pragma region Structs

struct Upgrade_PartInfo // [LegoRR/Upgrade.c|struct:0x14]
{
	/*00,4*/	uint32 level;			// (ae: key Level%i%i%i%i)
	/*04,4*/	uint32 nullFrameNo;		// (ae: value[1])
	/*08,4*/	char* nullObjectName;	// (ae: value[0])
	/*0c,4*/	char* weaponName;		// (ae: value[2], optional)
	/*10,4*/	Upgrade_PartModel* upgradeData;
	/*14*/
};
assert_sizeof_at(Upgrade_PartInfo, 0x14, 56);

struct Upgrade_PartModel // [LegoRR/Upgrade.c|struct:0x10]
{
	/*00,4*/	LegoObject_ID objID;
	/*04,4*/	Gods98::Container* cont; // (LWO|ACT|MESH, true)
	/*08,4*/	LegoObject* nextObject;
	/*0c,4*/	Upgrade_PartInfo* partInfo; // (not too sure about this type match)
	/*10*/
};
assert_sizeof_at(Upgrade_PartModel, 0x10, 67);

struct UpgradesModel // [LegoRR/Upgrade.c|struct:0x14]
{
	/*00,4*/	Upgrade_PartInfo* parts; // always ObjectUpgradePartData[200]
	/*04,4*/	uint32 partCount;
	/*08,4*/	uint32 currentLevel;
	/*0c,4*/	LegoObject_UpgradeFlags levelFlags; // [carry][scan][speed][drill]
	/*10,4*/	LegoObject* firstObject;
	/*14*/
};
assert_sizeof_at(UpgradesModel, 0x14, 79);

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// Merged function: Object_Hide
// <LegoRR.exe: address not established>
#define Upgrade_Part_Hide ((void (__cdecl* )(Upgrade_PartModel* upgradePart, bool32 hide))0x00406c90)
//void __cdecl Upgrade_Part_Hide(Upgrade_PartModel* upgradePart, bool32 hide);

// Merged function: Object_GetActivityContainer
// <LegoRR.exe: address not established>
#define Upgrade_Part_GetActivityContainer ((Gods98::Container* (__cdecl* )(Upgrade_PartModel* upgradePart))0x00406e30)
//Gods98::Container* __cdecl Upgrade_Part_GetActivityContainer(Upgrade_PartModel* upgradePart);

// Not used by Upgrade_Part_*, but should be supported.
// Merged function: Object_FindNull
// <LegoRR.exe: address not established>
#define Upgrade_Part_FindNull ((Gods98::Container* (__cdecl* )(Upgrade_PartModel* upgradePart, const char* name, uint32 frameNo))0x00406f50)
//Gods98::Container* __cdecl Upgrade_Part_FindNull(Upgrade_PartModel* upgradePart, const char* name, uint32 frameNo);

// Not used by Upgrade_Part_*, but should be supported.
// Merged function: Object_SetOwnerObject
// <LegoRR.exe: address not established>
#define Upgrade_Part_SetOwnerObject ((void (__cdecl* )(Upgrade_PartModel* upgradePart, LegoObject* liveObj))0x00408380)
//void __cdecl Upgrade_Part_SetOwnerObject(Upgrade_PartModel* upgradePart, LegoObject* liveObj);

// Merged function: Object_IsHidden
// <LegoRR.exe: address not established>
#define Upgrade_Part_IsHidden ((bool32 (__cdecl* )(Upgrade_PartModel* upgradePart))0x004086a0)
//bool32 __cdecl Upgrade_Part_IsHidden(Upgrade_PartModel* upgradePart);

// <LegoRR.exe @0046c030>
//#define Upgrade_Part_Load ((void (__cdecl* )(OUT Upgrade_PartModel* upgradePart, LegoObject_ID objID, Gods98::Container* root, const char* filename))0x0046c2f0)
void __cdecl Upgrade_Part_Load(OUT Upgrade_PartModel* upgradePart, LegoObject_ID objID, Gods98::Container* root, const char* filename);

// <LegoRR.exe @0046c0b0>
//#define Upgrade_Part_Clone ((void (__cdecl* )(IN Upgrade_PartModel* srcUpgradePart, OUT Upgrade_PartModel* destUpgradePart))0x0046c370)
void __cdecl Upgrade_Part_Clone(IN Upgrade_PartModel* srcUpgradePart, OUT Upgrade_PartModel* destUpgradePart);

// <LegoRR.exe @0046c0f0>
//#define Upgrade_Part_Remove ((void (__cdecl* )(Upgrade_PartModel* upgradePart))0x0046c3b0)
void __cdecl Upgrade_Part_Remove(Upgrade_PartModel* upgradePart);

// <LegoRR.exe @0046c110>
//#define Upgrade_Part_MoveAnimation ((real32 (__cdecl* )(Upgrade_PartModel* upgradePart, real32 elapsed, uint32 unused_unkFrameNo))0x0046c3d0)
real32 __cdecl Upgrade_Part_MoveAnimation(Upgrade_PartModel* upgradePart, real32 elapsed, uint32 unused_unkFrameNo);

// <LegoRR.exe @0046c130>
//#define Upgrade_Part_SetActivity ((bool32 (__cdecl* )(Upgrade_PartModel* upgradePart, const char* activityName))0x0046c3f0)
bool32 __cdecl Upgrade_Part_SetActivity(Upgrade_PartModel* upgradePart, const char* activityName);

// <LegoRR.exe @0046c160>
//#define Upgrade_Load ((void (__cdecl* )(OUT UpgradesModel* upgrades, const Gods98::Config* act, const char* gameName))0x0046c420)
void __cdecl Upgrade_Load(OUT UpgradesModel* upgrades, const Gods98::Config* act, const char* gameName);

// <LegoRR.exe @0046c340>
//#define Upgrade_SetUpgradeLevel ((void (__cdecl* )(UpgradesModel* upgrades, uint32 objLevel))0x0046c600)
void __cdecl Upgrade_SetUpgradeLevel(UpgradesModel* upgrades, uint32 objLevel);

#pragma endregion

}
