// Interface.cpp : 
//

#include "../Gods98/Draw.h"
#include "../Gods98/Input.h"
#include "../Gods98/Keys.h"
#include "../Gods98/Config.h"
#include "../Gods98/Memory.h"
#include "../Gods98/Utils.h"
#include "../Gods98/Fonts.h"
#include "../Gods98/Images.h"
#include "../Gods98/Containers.h"

#include "Lego.h"
#include "SFX.h"
#include "Message.h"
#include "NERPs.h"
#include "NERPs_Functions.h"
#include "AITask.h"
#include "Dependencies.h"
#include "LegoObject.h"
#include "Stats.h"
#include "Construction.h"
#include "ElectricFence.h"
#include "Map3D.h"
#include "Advisor.h"
#include "Encyclopedia.h"
#include "Panels.h"
#include "ToolTip.h"

#include "Interface.h"

using Gods98::Keys;

/**********************************************************************************
 ******** Constants
 **********************************************************************************/

#pragma region Constants

#define INTERFACE_PRERENDER_HOVEROUTLINES		true

#pragma endregion

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @004a2b58>
real32 g_Interface_TIMER_004a3b58 = 25.0f;
// <LegoRR.exe @004a2b5c>
uint32 g_Interface_UINT_004a3b5c = 20;
// used by: Interface_DrawDependencies
// <LegoRR.exe @004dcd50>
__declspec(selectany) LegoObject_ID s_interfaceObjID = LegoObject_ID_Ore;
// <LegoRR.exe @004dcd58>
__declspec(selectany) Interface_Globs interfaceGlobs = { 0 };
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe: no separate copy>
/// Returns the font used by the interface menus.
Gods98::Font* __cdecl LegoRR::Interface_GetFont(void)
{
	return interfaceGlobs.font;
}

// <LegoRR.exe @0041a300>
/// Registers the menu item names, builds the menu icon lists, and sets up the menu slide-in positions.
void __cdecl LegoRR::Interface_Initialise(uint32 x_565, uint32 y_18, Gods98::Font* font)
{
	ToolTip_SetRightAlign(ToolTip_InterfaceMenu, true);

	interfaceGlobs.currMenuPosition.x = (real32)x_565;
	interfaceGlobs.currMenuPosition.y = (real32)y_18;
	interfaceGlobs.font = font;

	/// NOTE: Vanilla names item 0 "Interface_MenuItem_BackToDefault" (not the enum name).
	interfaceGlobs.menuItemName[Interface_MenuItem_Back] = "Interface_MenuItem_BackToDefault";
	Interface_RegisterMenuItemName(Interface_MenuItem_TeleportMan);
	Interface_RegisterMenuItemName(Interface_MenuItem_BuildBuilding);
	Interface_RegisterMenuItemName(Interface_MenuItem_BuildSmallVehicle);
	Interface_RegisterMenuItemName(Interface_MenuItem_BuildLargeVehicle);
	Interface_RegisterMenuItemName(Interface_MenuItem_LayPath);
	Interface_RegisterMenuItemName(Interface_MenuItem_RepairLava);
	Interface_RegisterMenuItemName(Interface_MenuItem_GeologistTest);
	Interface_RegisterMenuItemName(Interface_MenuItem_ClearRubble);
	Interface_RegisterMenuItemName(Interface_MenuItem_Dam);
	Interface_RegisterMenuItemName(Interface_MenuItem_SelectMan);
	Interface_RegisterMenuItemName(Interface_MenuItem_DeleteMan);
	Interface_RegisterMenuItemName(Interface_MenuItem_DeleteVehicle);
	Interface_RegisterMenuItemName(Interface_MenuItem_DeleteBuilding);
	Interface_RegisterMenuItemName(Interface_MenuItem_Attack);
	Interface_RegisterMenuItemName(Interface_MenuItem_SelectVehicle);
	Interface_RegisterMenuItemName(Interface_MenuItem_UnLoadVehicle);
	Interface_RegisterMenuItemName(Interface_MenuItem_UnLoadMinifigure);
	Interface_RegisterMenuItemName(Interface_MenuItem_VehiclePickUp);
	Interface_RegisterMenuItemName(Interface_MenuItem_MinifigurePickUp);
	Interface_RegisterMenuItemName(Interface_MenuItem_GetOut);
	Interface_RegisterMenuItemName(Interface_MenuItem_GetIn);
	Interface_RegisterMenuItemName(Interface_MenuItem_GotoDock);
	Interface_RegisterMenuItemName(Interface_MenuItem_Dig);
	Interface_RegisterMenuItemName(Interface_MenuItem_Reinforce);
	Interface_RegisterMenuItemName(Interface_MenuItem_Dynamite);
	Interface_RegisterMenuItemName(Interface_MenuItem_UpgradeMan);
	Interface_RegisterMenuItemName(Interface_MenuItem_GoFeed);
	Interface_RegisterMenuItemName(Interface_MenuItem_GotoFirstPerson);
	Interface_RegisterMenuItemName(Interface_MenuItem_GotoSecondPerson);
	Interface_RegisterMenuItemName(Interface_MenuItem_TrainSkill);
	Interface_RegisterMenuItemName(Interface_MenuItem_PowerOn);
	Interface_RegisterMenuItemName(Interface_MenuItem_PowerOff);
	Interface_RegisterMenuItemName(Interface_MenuItem_UpgradeBuilding);
	Interface_RegisterMenuItemName(Interface_MenuItem_Repair);
	Interface_RegisterMenuItemName(Interface_MenuItem_SelectBuilding);
	Interface_RegisterMenuItemName(Interface_MenuItem_GotoTopView);
	Interface_RegisterMenuItemName(Interface_MenuItem_GetTool);
	Interface_RegisterMenuItemName(Interface_MenuItem_GetDrill);
	Interface_RegisterMenuItemName(Interface_MenuItem_GetSpade);
	Interface_RegisterMenuItemName(Interface_MenuItem_GetHammer);
	Interface_RegisterMenuItemName(Interface_MenuItem_GetSpanner);
	Interface_RegisterMenuItemName(Interface_MenuItem_TrainDriver);
	Interface_RegisterMenuItemName(Interface_MenuItem_TrainEngineer);
	Interface_RegisterMenuItemName(Interface_MenuItem_TrainGeologist);
	Interface_RegisterMenuItemName(Interface_MenuItem_TrainPilot);
	Interface_RegisterMenuItemName(Interface_MenuItem_TrainSailor);
	Interface_RegisterMenuItemName(Interface_MenuItem_TrainDynamite);
	Interface_RegisterMenuItemName(Interface_MenuItem_Build);
	Interface_RegisterMenuItemName(Interface_MenuItem_PlaceFence);
	Interface_RegisterMenuItemName(Interface_MenuItem_MakeTeleporterPrimary);
	Interface_RegisterMenuItemName(Interface_MenuItem_DeselectDig);
	Interface_RegisterMenuItemName(Interface_MenuItem_ClearSelection);
	Interface_RegisterMenuItemName(Interface_MenuItem_Encyclopedia);
	Interface_RegisterMenuItemName(Interface_MenuItem_EjectCrystal);
	Interface_RegisterMenuItemName(Interface_MenuItem_EjectOre);
	Interface_RegisterMenuItemName(Interface_MenuItem_TrackObject);
	Interface_RegisterMenuItemName(Interface_MenuItem_LegoManGoto);
	Interface_RegisterMenuItemName(Interface_MenuItem_LegoManDig);
	Interface_RegisterMenuItemName(Interface_MenuItem_VehicleGoto);
	Interface_RegisterMenuItemName(Interface_MenuItem_VehicleDig);
	Interface_RegisterMenuItemName(Interface_MenuItem_RemovePath);
	Interface_RegisterMenuItemName(Interface_MenuItem_UpgradeVehicle);
	Interface_RegisterMenuItemName(Interface_MenuItem_UpgradeEngine);
	Interface_RegisterMenuItemName(Interface_MenuItem_UpgardeDrill);
	Interface_RegisterMenuItemName(Interface_MenuItem_UpgardeScan);
	Interface_RegisterMenuItemName(Interface_MenuItem_UpgardeCarry);
	Interface_RegisterMenuItemName(Interface_MenuItem_DeleteElectricFence);
	Interface_RegisterMenuItemName(Interface_MenuItem_GetLaser);
	Interface_RegisterMenuItemName(Interface_MenuItem_GetPusherGun);
	Interface_RegisterMenuItemName(Interface_MenuItem_GetFreezerGun);
	Interface_RegisterMenuItemName(Interface_MenuItem_GetBirdScarer);
	Interface_RegisterMenuItemName(Interface_MenuItem_DropBirdScarer);
	Interface_RegisterMenuItemName(Interface_MenuItem_CancelConstruction);

	Interface_AddAllMenuItems();
	Interface_SetScrollParameters(x_565, y_18, Gods98::mainGlobs.appWidth + 10, y_18, 750.0f);
	Interface_ResetMenu();
}

// <LegoRR.exe @0041a660>
/// Defines the icons shown in each interface menu.
void __cdecl LegoRR::Interface_AddAllMenuItems(void)
{
	Interface_AddMenuItems(Interface_Menu_Main, 4,
						   Interface_MenuItem_TeleportMan, Interface_MenuItem_BuildBuilding,
						   Interface_MenuItem_BuildSmallVehicle, Interface_MenuItem_BuildLargeVehicle);
	Interface_AddMenuItems(Interface_Menu_Ground, 3,
						   Interface_MenuItem_LayPath, Interface_MenuItem_RemovePath, Interface_MenuItem_PlaceFence);
	Interface_AddMenuItems(Interface_Menu_Erode, 1,
						   Interface_MenuItem_RepairLava);
	Interface_AddMenuItems(Interface_Menu_PlaceFence, 1,
						   Interface_MenuItem_PlaceFence);
	Interface_AddMenuItems(Interface_Menu_Construction, 1,
						   Interface_MenuItem_CancelConstruction);
	Interface_AddMenuItems(Interface_Menu_Rubble, 2,
						   Interface_MenuItem_ClearRubble, Interface_MenuItem_PlaceFence);
	Interface_AddMenuItems(Interface_Menu_Wall, 4,
						   Interface_MenuItem_Dig, Interface_MenuItem_Reinforce,
						   Interface_MenuItem_Dynamite, Interface_MenuItem_DeselectDig);
	Interface_AddMenuItems(Interface_Menu_Tracker, 2,
						   Interface_MenuItem_Attack, Interface_MenuItem_TrackObject);
	Interface_AddMenuItems(Interface_Menu_LandVehicle, 7,
						   Interface_MenuItem_UnLoadVehicle, Interface_MenuItem_VehiclePickUp,
						   Interface_MenuItem_UpgradeVehicle, Interface_MenuItem_GetOut,
						   Interface_MenuItem_GotoFirstPerson, Interface_MenuItem_GotoSecondPerson,
						   Interface_MenuItem_DeleteVehicle);
	Interface_AddMenuItems(Interface_Menu_WaterVehicle, 6,
						   Interface_MenuItem_UnLoadVehicle, Interface_MenuItem_VehiclePickUp,
						   Interface_MenuItem_GetOut, Interface_MenuItem_GotoFirstPerson,
						   Interface_MenuItem_GotoSecondPerson, Interface_MenuItem_GotoDock);
	Interface_AddMenuItems(Interface_Menu_UnmannedVehicle, 2,
						   Interface_MenuItem_GetIn, Interface_MenuItem_DeleteVehicle);
	Interface_AddMenuItems(Interface_Menu_LegoMan, 10,
						   Interface_MenuItem_GoFeed, Interface_MenuItem_UnLoadMinifigure,
						   Interface_MenuItem_MinifigurePickUp, Interface_MenuItem_GetTool,
						   Interface_MenuItem_DropBirdScarer, Interface_MenuItem_UpgradeMan,
						   Interface_MenuItem_TrainSkill, Interface_MenuItem_GotoFirstPerson,
						   Interface_MenuItem_GotoSecondPerson, Interface_MenuItem_DeleteMan);
	Interface_AddMenuItems(Interface_Menu_Building, 4,
						   Interface_MenuItem_Repair, Interface_MenuItem_PowerOn,
						   Interface_MenuItem_UpgradeBuilding, Interface_MenuItem_DeleteBuilding);
	Interface_AddMenuItems(Interface_Menu_ElectricFence, 1,
						   Interface_MenuItem_DeleteElectricFence);
	Interface_AddMenuItems(Interface_Menu_FP, 3,
						   Interface_MenuItem_GotoTopView, Interface_MenuItem_GotoSecondPerson,
						   Interface_MenuItem_GotoFirstPerson);
	Interface_AddMenuItems(Interface_Menu_GetTool, 8,
						   Interface_MenuItem_GetDrill, Interface_MenuItem_GetSpade,
						   Interface_MenuItem_GetHammer, Interface_MenuItem_GetSpanner,
						   Interface_MenuItem_GetLaser, Interface_MenuItem_GetPusherGun,
						   Interface_MenuItem_GetFreezerGun, Interface_MenuItem_GetBirdScarer);
	Interface_AddMenuItems(Interface_Menu_TrainSkill, 6,
						   Interface_MenuItem_TrainDriver, Interface_MenuItem_TrainEngineer,
						   Interface_MenuItem_TrainGeologist, Interface_MenuItem_TrainPilot,
						   Interface_MenuItem_TrainSailor, Interface_MenuItem_TrainDynamite);
	Interface_AddMenuItems(Interface_Menu_UpgradeVehicle, 4,
						   Interface_MenuItem_UpgradeEngine, Interface_MenuItem_UpgardeDrill,
						   Interface_MenuItem_UpgardeScan, Interface_MenuItem_UpgardeCarry);
}

// <LegoRR.exe @0041a7d0>
/// Creates a menu's icon list from the variadic list of Interface_MenuItemType values.
void __cdecl LegoRR::Interface_AddMenuItems(Interface_MenuType menuType, uint32 numItems, ...)
{
	/// NOTE: Vanilla copies the arguments into a fixed 30-item buffer first (no bounds check).
	Interface_MenuItemType items[30];

	interfaceGlobs.menuList[menuType].iconCount = numItems;
	Interface_MenuItemType* iconList = (Interface_MenuItemType*)Gods98::Mem_Alloc(numItems * sizeof(Interface_MenuItemType));
	interfaceGlobs.menuList[menuType].iconList = iconList;

	std::va_list args;
	va_start(args, numItems);
	if (numItems > 0) {
		Interface_MenuItemType* dst = items;
		do {
			*dst++ = (Interface_MenuItemType)va_arg(args, sint32);
		} while (--numItems);
	}
	va_end(args);

	std::memcpy(iconList, items, interfaceGlobs.menuList[menuType].iconCount * sizeof(Interface_MenuItemType));
}

// <LegoRR.exe @0041a850>
/// Frees the menu icon lists and the per-vehicle/building interface arrays.
void __cdecl LegoRR::Interface_Shutdown(void)
{
	for (uint32 i = 0; i < _countof(interfaceGlobs.menuList); i++) {
		if (interfaceGlobs.menuList[i].iconList != nullptr) {
			Gods98::Mem_Free(interfaceGlobs.menuList[i].iconList);
		}
	}
	Gods98::Mem_Free(interfaceGlobs.vehicleItemIcons);
	Gods98::Mem_Free(interfaceGlobs.vehicleItemIcons_no);
	Gods98::Mem_Free(interfaceGlobs.vehicleItemIcons_pr);
	Gods98::Mem_Free(interfaceGlobs.vehicleItemClicks);
	Gods98::Mem_Free(interfaceGlobs.vehicleItemF2Keys);
	Gods98::Mem_Free(interfaceGlobs.vehicleItemFlags);
	Gods98::Mem_Free(interfaceGlobs.buildingItemIcons);
	Gods98::Mem_Free(interfaceGlobs.buildingItemIcons_no);
	Gods98::Mem_Free(interfaceGlobs.buildingItemIcons_pr);
	Gods98::Mem_Free(interfaceGlobs.buildingItemClicks);
	Gods98::Mem_Free(interfaceGlobs.buildingItemF2Keys);
	Gods98::Mem_Free(interfaceGlobs.buildingItemFlags);
}

// <LegoRR.exe @0041a920>
/// Clears all icon click counts, icon flags and object bools, and resets the menu to Main.
void __cdecl LegoRR::Interface_ClearStates(void)
{
	interfaceGlobs.flags = INTERFACE_GLOB_FLAG_NONE;
	std::memset(interfaceGlobs.menuItemClicks, 0, sizeof(interfaceGlobs.menuItemClicks));
	std::memset(interfaceGlobs.menuItemFlags, 0, sizeof(interfaceGlobs.menuItemFlags));
	std::memset(interfaceGlobs.vehicleItemClicks, 0, legoGlobs.vehicleCount * sizeof(uint32));
	std::memset(interfaceGlobs.vehicleItemFlags, 0, legoGlobs.vehicleCount * sizeof(Interface_MenuItemFlags));
	std::memset(interfaceGlobs.buildingItemClicks, 0, legoGlobs.buildingCount * sizeof(uint32));
	std::memset(interfaceGlobs.buildingItemFlags, 0, legoGlobs.buildingCount * sizeof(Interface_MenuItemFlags));
	std::memset(interfaceGlobs.objectBools, 0, sizeof(interfaceGlobs.objectBools));
	Interface_ResetMenu();
}

// <LegoRR.exe @0041a990>
void __cdecl LegoRR::Interface_ResetMenu(void)
{
	interfaceGlobs.currMenuType = Interface_Menu_Main;
	interfaceGlobs.currMenuPosition.x = interfaceGlobs.slideEndPosition.x;
	interfaceGlobs.flags |= INTERFACE_GLOB_FLAG_UNK_80 | INTERFACE_GLOB_FLAG_UNK_4;
}

// <LegoRR.exe @0041a9c0>
bool32 __cdecl LegoRR::Interface_GetMenuItemType(const char* menuItemName, OUT Interface_MenuItemType* menuItemType)
{
	Interface_MenuItemType itemType = Interface_MenuItem_Back;
	for (const char* const* name = interfaceGlobs.menuItemName;
		 name < interfaceGlobs.menuItemName + Interface_MenuItem_Type_Count;
		 ++name, itemType = static_cast<Interface_MenuItemType>(itemType + 1))
	{
		if (::_stricmp(*name, menuItemName) == 0) {
			*menuItemType = itemType;
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @0041aa00>
/// Allocates and zeroes the per-vehicle/building click counts, F2 keys and icon flags.
void __cdecl LegoRR::Interface_InitBuildItems(void)
{
	interfaceGlobs.vehicleItemClicks = (uint32*)Gods98::Mem_Alloc(legoGlobs.vehicleCount * sizeof(uint32));
	std::memset(interfaceGlobs.vehicleItemClicks, 0, legoGlobs.vehicleCount * sizeof(uint32));
	interfaceGlobs.vehicleItemF2Keys = (Keys*)Gods98::Mem_Alloc(legoGlobs.vehicleCount * sizeof(Keys));
	std::memset(interfaceGlobs.vehicleItemF2Keys, 0, legoGlobs.vehicleCount * sizeof(Keys));
	interfaceGlobs.vehicleItemFlags = (Interface_MenuItemFlags*)Gods98::Mem_Alloc(legoGlobs.vehicleCount * sizeof(Interface_MenuItemFlags));
	std::memset(interfaceGlobs.vehicleItemFlags, 0, legoGlobs.vehicleCount * sizeof(Interface_MenuItemFlags));

	interfaceGlobs.buildingItemClicks = (uint32*)Gods98::Mem_Alloc(legoGlobs.buildingCount * sizeof(uint32));
	std::memset(interfaceGlobs.buildingItemClicks, 0, legoGlobs.buildingCount * sizeof(uint32));
	interfaceGlobs.buildingItemF2Keys = (Keys*)Gods98::Mem_Alloc(legoGlobs.buildingCount * sizeof(Keys));
	std::memset(interfaceGlobs.buildingItemF2Keys, 0, legoGlobs.buildingCount * sizeof(Keys));
	interfaceGlobs.buildingItemFlags = (Interface_MenuItemFlags*)Gods98::Mem_Alloc(legoGlobs.buildingCount * sizeof(Interface_MenuItemFlags));
	std::memset(interfaceGlobs.buildingItemFlags, 0, legoGlobs.buildingCount * sizeof(Interface_MenuItemFlags));
}

// <LegoRR.exe @0041ab00>
/// Loads the vehicle and building build icons (normal:disabled:pressed:F2key) from InterfaceBuildImages.
void __cdecl LegoRR::Interface_LoadBuildItems(const Gods98::Config* config, const char* gameName)
{
	char* stringParts[20];
	Keys key;

	interfaceGlobs.vehicleItemIcons    = (Gods98::Image**)Gods98::Mem_Alloc(legoGlobs.vehicleCount * sizeof(Gods98::Image*));
	interfaceGlobs.vehicleItemIcons_no = (Gods98::Image**)Gods98::Mem_Alloc(legoGlobs.vehicleCount * sizeof(Gods98::Image*));
	interfaceGlobs.vehicleItemIcons_pr = (Gods98::Image**)Gods98::Mem_Alloc(legoGlobs.vehicleCount * sizeof(Gods98::Image*));
	for (uint32 i = 0; i < legoGlobs.vehicleCount; i++) {
		/// NOTE: Vanilla tokenises the temp string value in place.
		char* str = (char*)Gods98::Config_GetTempStringValue(config, Config_ID(gameName, "InterfaceBuildImages", legoGlobs.vehicleName[i]));
		if (str != nullptr) {
			Gods98::Util_Tokenise(str, stringParts, ":");
			interfaceGlobs.vehicleItemIcons[i]    = Gods98::Image_LoadBMPScaled(stringParts[0], 0, 0);
			interfaceGlobs.vehicleItemIcons_no[i] = Gods98::Image_LoadBMPScaled(stringParts[1], 0, 0);
			interfaceGlobs.vehicleItemIcons_pr[i] = Gods98::Image_LoadBMPScaled(stringParts[2], 0, 0);
			if (Gods98::Key_Find(stringParts[3], &key)) {
				interfaceGlobs.vehicleItemF2Keys[i] = key;
			}
		}
		else {
			interfaceGlobs.vehicleItemIcons[i]    = nullptr;
			interfaceGlobs.vehicleItemIcons_no[i] = nullptr;
			interfaceGlobs.vehicleItemIcons_pr[i] = nullptr;
		}
	}

	interfaceGlobs.buildingItemIcons    = (Gods98::Image**)Gods98::Mem_Alloc(legoGlobs.buildingCount * sizeof(Gods98::Image*));
	interfaceGlobs.buildingItemIcons_no = (Gods98::Image**)Gods98::Mem_Alloc(legoGlobs.buildingCount * sizeof(Gods98::Image*));
	interfaceGlobs.buildingItemIcons_pr = (Gods98::Image**)Gods98::Mem_Alloc(legoGlobs.buildingCount * sizeof(Gods98::Image*));
	for (uint32 i = 0; i < legoGlobs.buildingCount; i++) {
		char* str = (char*)Gods98::Config_GetTempStringValue(config, Config_ID(gameName, "InterfaceBuildImages", legoGlobs.buildingName[i]));
		if (str != nullptr) {
			Gods98::Util_Tokenise(str, stringParts, ":");
			interfaceGlobs.buildingItemIcons[i]    = Gods98::Image_LoadBMPScaled(stringParts[0], 0, 0);
			interfaceGlobs.buildingItemIcons_no[i] = Gods98::Image_LoadBMPScaled(stringParts[1], 0, 0);
			interfaceGlobs.buildingItemIcons_pr[i] = Gods98::Image_LoadBMPScaled(stringParts[2], 0, 0);
			if (Gods98::Key_Find(stringParts[3], &key)) {
				interfaceGlobs.buildingItemF2Keys[i] = key;
			}
		}
		else {
			interfaceGlobs.buildingItemIcons[i]    = nullptr;
			interfaceGlobs.buildingItemIcons_no[i] = nullptr;
			interfaceGlobs.buildingItemIcons_pr[i] = nullptr;
		}
	}
}

// <LegoRR.exe @0041ada0>
/// Loads the menu item icons, tooltip texts/sounds and F2 keys from InterfaceImages, then the build icons
/// and the back button.
/// Format: <normal>:<disabled>:<pressed>:<text>[|sfx]:<disabledText>[|sfx]:<F2key>[:<bool>]
void __cdecl LegoRR::Interface_LoadMenuItems(const Gods98::Config* config, const char* gameName)
{
	char buff[1024];
	char* stringParts[20];
	char* textParts[10];
	Interface_MenuItemType menuItemType;
	Keys key;

	const char* arrayID = Config_ID(gameName, "InterfaceImages");
	const Gods98::Config* prop = Gods98::Config_FindArray(config, arrayID);
	
	if (prop != nullptr) {
		do {
			if (Interface_GetMenuItemType(prop->itemName, &menuItemType)) {
				bool32 unkBool = false;
				std::strcpy(buff, prop->dataString);
				if (Gods98::Util_Tokenise(buff, stringParts, ":") == 7 &&
					Gods98::Util_GetBoolFromString(stringParts[6]) != BoolTri::BOOL3_ERROR)
				{
					unkBool = (Gods98::Util_GetBoolFromString(stringParts[6]) == BoolTri::BOOL3_TRUE);
				}
				interfaceGlobs.menuItemUnkBools[menuItemType] = unkBool;

				interfaceGlobs.menuItemIcons[menuItemType]    = Gods98::Image_LoadBMPScaled(stringParts[0], 0, 0);
				interfaceGlobs.menuItemIcons_no[menuItemType] = Gods98::Image_LoadBMPScaled(stringParts[1], 0, 0);
				interfaceGlobs.menuItemIcons_pr[menuItemType] = Gods98::Image_LoadBMPScaled(stringParts[2], 0, 0);

				uint32 numParts = Gods98::Util_Tokenise(stringParts[3], textParts, "|");
				interfaceGlobs.langMenuItemTexts[menuItemType] = Gods98::Util_StrCpy(textParts[0]);
				if (numParts == 2) {
					SFX_GetType(textParts[1], &interfaceGlobs.sfxMenuItemTexts[menuItemType]);
				}

				numParts = Gods98::Util_Tokenise(stringParts[4], textParts, "|");
				interfaceGlobs.langMenuItemTexts_no[menuItemType] = Gods98::Util_StrCpy(textParts[0]);
				if (numParts == 2) {
					SFX_GetType(textParts[1], &interfaceGlobs.sfxMenuItemTexts_no[menuItemType]);
				}

				if (Gods98::Key_Find(stringParts[5], &key)) {
					interfaceGlobs.menuItemF2keys[menuItemType] = key;
				}
			}
			prop = Gods98::Config_GetNextItem(prop);
		} while (prop != nullptr);
	}

	Interface_LoadBuildItems(config, gameName);
	Interface_LoadBackButton(config, gameName);
}

// <LegoRR.exe @0041afd0>
/// Loads the 11 icon panel surround images (with and without a back button) and their icon offsets.
/// Format: <image|NULL>:<iconX>:<iconY>:<backX>:<backY>:<noBackImage|NULL>:<noBackIconX>:<noBackIconY>
void __cdecl LegoRR::Interface_LoadItemPanels(const Gods98::Config* config, const char* gameName)
{
	char* stringParts[20];
	char numBuff[20];

	for (uint32 i = 0; i < INTERFACE_MENU_MAXICONS; i++) {
		_itoa((sint32)(i + 1), numBuff, 10);
		char* str = (char*)Gods98::Config_GetTempStringValue(config, Config_ID(gameName, "InterfaceSurroundImages", numBuff));
		if (str != nullptr) {
			Gods98::Util_Tokenise(str, stringParts, ":");
			/// NOTE: Vanilla leaves the images untouched (not nulled) when a part is "NULL".
			if (::_stricmp(stringParts[0], "NULL") != 0) {
				interfaceGlobs.iconPanelImages[i] = Gods98::Image_LoadBMPScaled(stringParts[0], 0, 0);
				if (interfaceGlobs.iconPanelImages[i] != nullptr) {
					Gods98::Image_SetupTrans(interfaceGlobs.iconPanelImages[i], 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
				}
				interfaceGlobs.iconPanelIconOffsets[i].x = (real32)std::atoi(stringParts[1]);
				interfaceGlobs.iconPanelIconOffsets[i].y = (real32)std::atoi(stringParts[2]);
				interfaceGlobs.iconPanelBackButtonOffsets[i].x = (real32)std::atoi(stringParts[3]);
				interfaceGlobs.iconPanelBackButtonOffsets[i].y = (real32)std::atoi(stringParts[4]);
			}
			if (::_stricmp(stringParts[5], "NULL") != 0) {
				interfaceGlobs.iconPanelNoBackImages[i] = Gods98::Image_LoadBMPScaled(stringParts[5], 0, 0);
				if (interfaceGlobs.iconPanelNoBackImages[i] != nullptr) {
					Gods98::Image_SetupTrans(interfaceGlobs.iconPanelNoBackImages[i], 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
				}
				interfaceGlobs.iconPanelNoBackIconOffsets[i].x = (real32)std::atoi(stringParts[6]);
				interfaceGlobs.iconPanelNoBackIconOffsets[i].y = (real32)std::atoi(stringParts[7]);
			}
		} else {
			interfaceGlobs.iconPanelImages[i] = nullptr;
		}
	}
}

// <LegoRR.exe @0041b1b0>
/// Loads the back button size, highlight/pressed images and tooltip text.
void __cdecl LegoRR::Interface_LoadBackButton(const Gods98::Config* config, const char* gameName)
{
	char* stringParts[20];

	char* str = (char*)Gods98::Config_GetTempStringValue(config, Config_ID(gameName, "InterfaceBackButton"));
	if (str != nullptr) {
		Gods98::Util_Tokenise(str, stringParts, ":");
		interfaceGlobs.backButtonSize.width  = std::atoi(stringParts[0]);
		interfaceGlobs.backButtonSize.height = std::atoi(stringParts[1]);
		interfaceGlobs.backButtonImage_hl = Gods98::Image_LoadBMPScaled(stringParts[2], 0, 0);
		interfaceGlobs.backButtonImage_pr = Gods98::Image_LoadBMPScaled(stringParts[3], 0, 0);
		interfaceGlobs.backButtonText = Gods98::Util_RemoveUnderscores(stringParts[4]);
		ToolTip_SetContent(ToolTip_InterfaceMenuBackButton, interfaceGlobs.backButtonText);
	}
}

// <LegoRR.exe @0041b270>
/// Loads the dependency plus/minus images (black transparent).
void __cdecl LegoRR::Interface_LoadPlusMinusImages(const char* plusName, const char* minusName)
{
	interfaceGlobs.dependenciesPlusImage = Gods98::Image_LoadBMPScaled(plusName, 0, 0);
	if (interfaceGlobs.dependenciesPlusImage != nullptr) {
		Gods98::Image_SetupTrans(interfaceGlobs.dependenciesPlusImage, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
	}
	interfaceGlobs.dependenciesMinusImage = Gods98::Image_LoadBMPScaled(minusName, 0, 0);
	if (interfaceGlobs.dependenciesMinusImage != nullptr) {
		Gods98::Image_SetupTrans(interfaceGlobs.dependenciesMinusImage, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
	}
}

// <LegoRR.exe @0041b2d0>
/// Opens an interface menu (optionally for a selected block), stopping the current user action.
void __cdecl LegoRR::Interface_OpenMenu(Interface_MenuType menuType, const Point2I* blockPos)
{
	Lego_StopUserAction();
	_Interface_OpenMenu_SelectBlock(menuType, blockPos);
	_Interface_OpenMenu_SetNext(menuType, blockPos);
}

// <LegoRR.exe @0041b300>
/// Restores the highlight of the previously selected block, and highlights the new block for block menus.

void __cdecl LegoRR::_Interface_OpenMenu_SelectBlock(Interface_MenuType menuType, const Point2I* blockPos)
{
	if ((interfaceGlobs.nextMenuType == Interface_Menu_Ground) ||
		(interfaceGlobs.nextMenuType == Interface_Menu_Erode) ||
		(interfaceGlobs.nextMenuType == Interface_Menu_Wall) ||
		(interfaceGlobs.nextMenuType == Interface_Menu_Rubble) ||
		(interfaceGlobs.nextMenuType == Interface_Menu_PlaceFence) ||
		(interfaceGlobs.nextMenuType == Interface_Menu_Construction))
	{
		if (Map3D_GetBlockHighlight(noinline(Lego_GetMap)(), interfaceGlobs.highlightBlockPos.x, interfaceGlobs.highlightBlockPos.y) != WALLHIGHLIGHT_NONE) {
			Map3D_SetBlockHighlight(noinline(Lego_GetMap)(), interfaceGlobs.highlightBlockPos.x, interfaceGlobs.highlightBlockPos.y, interfaceGlobs.origWallHighlight);
		}
		else {
			interfaceGlobs.origWallHighlight = WALLHIGHLIGHT_NONE;
		}
	}
	if ((menuType == Interface_Menu_Ground) ||
		(menuType == Interface_Menu_Erode) ||
		(menuType == Interface_Menu_Wall) ||
		(menuType == Interface_Menu_Rubble) ||
		(menuType == Interface_Menu_PlaceFence) ||
		(menuType == Interface_Menu_Construction))
	{
		const WallHighlightType oldHighlight = Map3D_SetBlockHighlight(noinline(Lego_GetMap)(), blockPos->x, blockPos->y, WALLHIGHLIGHT_SELECTED);
		if (oldHighlight != WALLHIGHLIGHT_SELECTED) {
			interfaceGlobs.origWallHighlight = oldHighlight;
		}
	}
}

// <LegoRR.exe @0041b3c0>
/// Returns the number of icons in a menu (build menus count the buildings/vehicles that belong in them).
sint32 __cdecl LegoRR::Interface_GetMenuIconCount(Interface_MenuType interfaceMenuType)
{
	if (interfaceMenuType == Interface_Menu_BuildBuilding) {
		return (sint32)legoGlobs.buildingCount;
	}
	else if (interfaceMenuType == Interface_Menu_BuildSmallVehicle) {
		uint32 iconCount = 0;
		for (uint32 i = 0; i < legoGlobs.vehicleCount; i++) {
			const LegoObject_ID objID = (LegoObject_ID)i;
			if ((Stats_GetStatsFlags2(LegoObject_Vehicle, objID) & STATS2_USESMALLTELEPORTER) ||
				(Stats_GetStatsFlags2(LegoObject_Vehicle, objID) & STATS2_USEWATERTELEPORTER))
			{
				if (!(Stats_GetStatsFlags3(LegoObject_Vehicle, objID) & STATS3_CLASSASLARGE)) {
					iconCount++;
				}
			}
		}
		return (sint32)iconCount;
	}
	else if (interfaceMenuType == Interface_Menu_BuildLargeVehicle) {
		uint32 iconCount = 0;
		for (uint32 i = 0; i < legoGlobs.vehicleCount; i++) {
			const LegoObject_ID objID = (LegoObject_ID)i;
			if ((Stats_GetStatsFlags2(LegoObject_Vehicle, objID) & STATS2_USEBIGTELEPORTER) ||
				(Stats_GetStatsFlags3(LegoObject_Vehicle, objID) & STATS3_CLASSASLARGE))
			{
				iconCount++;
			}
		}
		return (sint32)iconCount;
	}
	return (sint32)interfaceGlobs.menuList[interfaceMenuType].iconCount;
}

// <LegoRR.exe @0041b470>
bool32 __cdecl LegoRR::Interface_MenuTypeHasBackButton(Interface_MenuType interfaceMenuType)
{
	return (interfaceMenuType != Interface_Menu_Main && interfaceMenuType != Interface_Menu_FP);
}

// <LegoRR.exe @0041b490>
/// Draws the current interface menu: the icon panel surround, the back button, every icon (via
/// Interface_Callback_DrawMenuIcon), the hover outline and the hover tooltip handling.
void __cdecl LegoRR::Interface_DrawCurrentMenu(void)
{
	if (!(interfaceGlobs.flags & INTERFACE_GLOB_FLAG_UNK_4)) return;

	Point2F destPos;
	const uint32 iconCount = (uint32)Interface_GetMenuIconCount(interfaceGlobs.currMenuType);
	const uint32 panel = iconCount - 1;

	if (Interface_MenuTypeHasBackButton(interfaceGlobs.currMenuType)) {
		if (interfaceGlobs.iconPanelImages[panel] != nullptr) {
			destPos.x = interfaceGlobs.iconPanelIconOffsets[panel].x + interfaceGlobs.currMenuPosition.x;
			destPos.y = interfaceGlobs.iconPanelIconOffsets[panel].y + interfaceGlobs.currMenuPosition.y;
			Gods98::Image_DisplayScaled(interfaceGlobs.iconPanelImages[panel], nullptr, &destPos, nullptr);
		}

		const uint32 flash = (interfaceGlobs.menuItemFlags[Interface_MenuItem_Back] & INTERFACE_MENUITEM_FLAG_FLASH);
		Gods98::Image* backImage;
		if (Interface_GetIconFlag8(Interface_MenuItem_Back)) {
			// Pressed (flashes to highlighted).
			if (flash && interfaceGlobs.flashingState) backImage = interfaceGlobs.backButtonImage_hl;
			else                                        backImage = interfaceGlobs.backButtonImage_pr;
		}
		else if (interfaceGlobs.flags & INTERFACE_GLOB_FLAG_UNK_4000) {
			// Hovered (not flashing), or flashing. Split on the hover flag as stock 0x0041b490 does;
			// same truth table as ((hover && !flash) || (flash && flashingState)).
			if (!flash || interfaceGlobs.flashingState) backImage = interfaceGlobs.backButtonImage_hl;
			else backImage = nullptr;
		}
		else {
			if (flash && interfaceGlobs.flashingState) backImage = interfaceGlobs.backButtonImage_hl;
			else backImage = nullptr;
		}

		if (backImage != nullptr) {
			destPos.x = interfaceGlobs.iconPanelBackButtonOffsets[panel].x + interfaceGlobs.currMenuPosition.x;
			destPos.y = interfaceGlobs.iconPanelBackButtonOffsets[panel].y + interfaceGlobs.currMenuPosition.y;
			Gods98::Image_DisplayScaled(backImage, nullptr, &destPos, nullptr);
		}

		Interface_PlaceAdvisorAtIcon(Interface_MenuItem_Back, LegoObject_None, (LegoObject_ID)0, nullptr);
		Interface_SetIconFlag8(Interface_MenuItem_Back, false);
		Interface_UpdateMenuIconDisabled(Interface_MenuItem_Back);
	}
	else {
		if (interfaceGlobs.iconPanelNoBackImages[panel] != nullptr) {
			destPos.x = interfaceGlobs.iconPanelNoBackIconOffsets[panel].x + interfaceGlobs.currMenuPosition.x;
			destPos.y = interfaceGlobs.iconPanelNoBackIconOffsets[panel].y + interfaceGlobs.currMenuPosition.y;
			Gods98::Image_DisplayScaled(interfaceGlobs.iconPanelNoBackImages[panel], nullptr, &destPos, nullptr);
		}
	}

	destPos = interfaceGlobs.currMenuPosition;
	Interface_ForEachMenuIcon(interfaceGlobs.currMenuType, (void*)Interface_Callback_DrawMenuIcon, &destPos);

	if (interfaceGlobs.flags & (INTERFACE_GLOB_FLAG_UNK_1000|INTERFACE_GLOB_FLAG_UNK_200)) {
		Interface_DrawHoverOutline(&interfaceGlobs.areaf_fb4);
	}
	if (!(interfaceGlobs.flags & (INTERFACE_GLOB_FLAG_UNK_2000|INTERFACE_GLOB_FLAG_UNK_1000))) {
		Interface_SetFloatTo25_004df1ec_AndUnsetFlags800_004df1f8();
	}
	else {
		Interface_DrawDependencies(interfaceGlobs.areaf_fb4.x, interfaceGlobs.areaf_fb4.y);
	}
}

// <LegoRR.exe @0041b680>
/// Runs a callback over every icon in a menu, stopping when it returns true. Build menus pass
/// (Interface_MenuItem_Build, objType, objID) for each building/vehicle that belongs in them; other menus pass
/// (menuIcon, 0, 0), with the power icon swapped to match the primary unit.
bool32 __cdecl LegoRR::Interface_ForEachMenuIcon(Interface_MenuType menuIcon, void* callback, void* context)
{
	const Interface_MenuIconCallback iconCallback = (Interface_MenuIconCallback)callback;
	uint32 i = 0;

	if (menuIcon == Interface_Menu_BuildBuilding) {
		for (; i < legoGlobs.buildingCount; i++) {
			if (iconCallback(Interface_MenuItem_Build, LegoObject_Building, (LegoObject_ID)i, context))
				return true;
		}
	}
	else if (menuIcon == Interface_Menu_BuildSmallVehicle) {
		i = 0;
		for (; i < legoGlobs.vehicleCount; i++) {
			const LegoObject_ID objID = (LegoObject_ID)i;
			if ((Stats_GetStatsFlags2(LegoObject_Vehicle, objID) & STATS2_USESMALLTELEPORTER) ||
				(Stats_GetStatsFlags2(LegoObject_Vehicle, objID) & STATS2_USEWATERTELEPORTER))
			{
				if (!(Stats_GetStatsFlags3(LegoObject_Vehicle, objID) & STATS3_CLASSASLARGE)) {
					if (iconCallback(Interface_MenuItem_Build, LegoObject_Vehicle, objID, context))
						return true;
				}
			}
		}
	}
	else if (menuIcon == Interface_Menu_BuildLargeVehicle) {
		i = 0;
		for (; i < legoGlobs.vehicleCount; i++) {
			const LegoObject_ID objID = (LegoObject_ID)i;
			if ((Stats_GetStatsFlags2(LegoObject_Vehicle, objID) & STATS2_USEBIGTELEPORTER) ||
				(Stats_GetStatsFlags3(LegoObject_Vehicle, objID) & STATS3_CLASSASLARGE))
			{
				if (iconCallback(Interface_MenuItem_Build, LegoObject_Vehicle, objID, context))
					return true;
			}
		}
	}
	else {
		for (; i < interfaceGlobs.menuList[menuIcon].iconCount; i++) {
			Interface_MenuItemType* iconPtr = &interfaceGlobs.menuList[menuIcon].iconList[i];
			Interface_MenuItemType itemType = *iconPtr;
			if (itemType == Interface_MenuItem_PowerOn || itemType == Interface_MenuItem_PowerOff) {
				itemType = Interface_GetPrimaryUnit_PowerIcon(iconPtr);
			}
			if (iconCallback(itemType, (LegoObject_Type)0, (LegoObject_ID)0, context))
				return true;
		}
	}
	return false;
}

// <LegoRR.exe @0041b800>
/// Icon callback: updates and draws one menu icon at the position, then advances the position by its height.
bool32 __cdecl LegoRR::Interface_Callback_DrawMenuIcon(Interface_MenuItemType menuIcon, LegoObject_Type objType, LegoObject_ID objID, Point2F* position)
{
	Gods98::Image* image;
	uint32 flash;
	uint32 height;

	if (menuIcon == Interface_MenuItem_Build) {
		Interface_UpdateBuildIconDisabled(objType, objID);
		image = Interface_GetBuildImageByObjectType(objType, objID);
		if (objType == LegoObject_Vehicle) {
			flash = (interfaceGlobs.vehicleItemFlags[objID] & INTERFACE_MENUITEM_FLAG_FLASH);
		}
		else if (objType == LegoObject_Building) {
			flash = (interfaceGlobs.buildingItemFlags[objID] & INTERFACE_MENUITEM_FLAG_FLASH);
		}
		Interface_SetObjectIconFlag8(objType, objID, false);
	}
	else {
		Interface_UpdateMenuIconDisabled(menuIcon);
		image = Interface_GetMenuIconImage(menuIcon);
		flash = (interfaceGlobs.menuItemFlags[menuIcon] & INTERFACE_MENUITEM_FLAG_FLASH);
		Interface_SetIconFlag8(menuIcon, false);
	}

	Interface_PlaceAdvisorAtIcon(menuIcon, objType, objID, position);

	if (image != nullptr) {
		height = image->height;
		if (!flash || interfaceGlobs.flashingState) {
			Gods98::Image_DisplayScaled(image, nullptr, position, nullptr);
		}
	}
	else {
		height = 40;
	}

	if (menuIcon == Interface_MenuItem_TeleportMan) {
		Interface_DrawTeleportQueueNumber(LegoObject_MiniFigure, (LegoObject_ID)0, position);
	}
	else if (menuIcon == Interface_MenuItem_Build) {
		Interface_DrawTeleportQueueNumber(objType, objID, position);
	}

	position->y = (real32)height + position->y;
	return false;
}

// <LegoRR.exe @0041b930>
/// Updates the interface flashing timer (toggles every 15 units), the menu slide, and the float_1494 countdown.
void __cdecl LegoRR::Interface_UpdateFlashAndSlide(real32 elapsedAbs)
{
	interfaceGlobs.timer_fc8 -= elapsedAbs;
	if (interfaceGlobs.timer_fc8 < 0.0f) {
		interfaceGlobs.timer_fc8 = 15.0f;
		interfaceGlobs.flashingState = !interfaceGlobs.flashingState;
	}

	Interface_UpdateMenuSlide(elapsedAbs);

	if (interfaceGlobs.float_1494 > 0.0f) {
		interfaceGlobs.float_1494 -= elapsedAbs;
	}
	else {
		interfaceGlobs.flags |= INTERFACE_GLOB_FLAG_UNK_800;
	}
}

// <LegoRR.exe: no separate copy>
bool32 __cdecl LegoRR::Interface_GetFlashingState(void)
{
	return interfaceGlobs.flashingState;
}

// <LegoRR.exe @0041b9c0>
LegoRR::Interface_MenuItemType __cdecl LegoRR::Interface_GetPrimaryUnit_PowerIcon(Interface_MenuItemType* menuIcon)
{
	LegoObject* primaryUnit = Message_GetPrimarySelectedUnit();
	if (!(interfaceGlobs.flags & INTERFACE_GLOB_FLAG_UNK_80) &&
		(interfaceGlobs.flags & INTERFACE_GLOB_FLAG_UNK_100))
	{
		return *menuIcon;
	}
	if (primaryUnit->flags3 & LIVEOBJ3_POWEROFF) {
		*menuIcon = Interface_MenuItem_PowerOn;
		return Interface_MenuItem_PowerOn;
	}
	*menuIcon = Interface_MenuItem_PowerOff;
	return Interface_MenuItem_PowerOff;
}

// <LegoRR.exe @0041ba10>
/// Plays the queued interface hover sound once it has stayed the same for 25 units of time.
void __cdecl LegoRR::Interface_UpdateHoverSound(real32 elapsedAbs)
{
	if (interfaceGlobs.sfxType_149c != interfaceGlobs.sfxType_14a4) {
		interfaceGlobs.sfxType_14a4 = interfaceGlobs.sfxType_149c;
		g_Interface_TIMER_004a3b58 = 25.0f;
		interfaceGlobs.sfxPlaying = false;
		interfaceGlobs.sfxType_149c = SFX_NULL;
		return;
	}

	g_Interface_TIMER_004a3b58 -= elapsedAbs;
	if (g_Interface_TIMER_004a3b58 <= 0.0f && !interfaceGlobs.sfxPlaying) {
		interfaceGlobs.sfxPlaying = SFX_Random_SetAndPlayGlobalSample(interfaceGlobs.sfxType_149c, nullptr);
	}
	interfaceGlobs.sfxType_149c = SFX_NULL;
}

// <LegoRR.exe @0041ba90>
void __cdecl LegoRR::Interface_SetSFX_004df1f4(SFX_ID sfxType)
{
	interfaceGlobs.sfxType_149c = sfxType;
}

// <LegoRR.exe @0041baa0>
/// Handles the mouse over the interface menu: tooltips (with the unit's custom name substituted for
/// RenameReplace, and ore icons for building upgrades), hover/press states, and performing the clicked
/// icon's action on release. Returns true if the mouse is over the menu.
bool32 __cdecl LegoRR::Interface_DoSomethingWithRenameReplace(uint32 mouseX, uint32 mouseY, sint32 leftButton, sint32 leftButtonLast, sint32 leftReleased)
{
	char buffRename[1024];
	char buffSeparators[512];
	char buffTokenise[512];
	char buffTooltip[512];
	char* stringParts[20];

	const char* tooltipText = nullptr;
	const char* text = nullptr;
	bool32 result = false;
	uint32 oreIconCount = 0;
	uint32 numParts;
	uint32 pixel;

	interfaceGlobs.flags &= ~(INTERFACE_GLOB_FLAG_UNK_200|INTERFACE_GLOB_FLAG_UNK_400|INTERFACE_GLOB_FLAG_UNK_1000|
							  INTERFACE_GLOB_FLAG_UNK_2000|INTERFACE_GLOB_FLAG_UNK_4000);
	if ((interfaceGlobs.flags & INTERFACE_GLOB_FLAG_UNK_4) && (interfaceGlobs.flags & INTERFACE_GLOB_FLAG_UNK_80)) {

	// Mouse over the hovered build icon's dependency requirements?
	LegoObject_Type depObjType;
	LegoObject_ID depObjID;
	uint32 depObjLevel;
	if (Interface_HitTestDependencies(mouseX, mouseY, interfaceGlobs.areaf_fb4.x, interfaceGlobs.areaf_fb4.y, &depObjType, &depObjID, &depObjLevel)) {
		interfaceGlobs.flags |= INTERFACE_GLOB_FLAG_UNK_1000;
		if (!leftButton && !leftReleased && depObjType != LegoObject_Type_Count) {
			const char* levelName = legoGlobs.langUpgradeLevel_name[depObjLevel];
			if (levelName != nullptr) {
				std::sprintf(buffSeparators, "%s (%s)", Object_GetLangName(depObjType, depObjID), levelName);
			}
			else {
				std::sprintf(buffSeparators, "%s", Object_GetLangName(depObjType, depObjID));
			}
			ToolTip_SetContent(ToolTip_InterfaceMenu, buffSeparators);
			ToolTip_Activate(ToolTip_InterfaceMenu);
			ToolTip_ShowInstant(ToolTip_InterfaceMenu);
			if (!(legoGlobs.flags2 & GAME2_DISABLETOOLTIPSOUND)) {
				Interface_SetSFX_004df1f4(objectGlobs.objectTtSFX[depObjType][depObjID]);
			}
		}
		Interface_TrackPressedIcon(Interface_MenuItem_Back, 0, 0, leftButton, leftButtonLast);
		result = true;
	}
	else {

	Interface_MenuItemType menuIcon;
	LegoObject_Type objType;
	LegoObject_ID objID;
	if (!(!Interface_GetMenuIconUnderMouse (mouseX, mouseY, &menuIcon, &objType, &objID))) {
    if (menuIcon == Interface_MenuItem_Back) {
		interfaceGlobs.flags |= INTERFACE_GLOB_FLAG_UNK_4000;
		ToolTip_Activate(ToolTip_InterfaceMenuBackButton);
	}
	else {
		interfaceGlobs.flags |= INTERFACE_GLOB_FLAG_UNK_200;

		if (menuIcon == Interface_MenuItem_Build) {
			interfaceGlobs.flags |= INTERFACE_GLOB_FLAG_UNK_400;
			interfaceGlobs.flags |= INTERFACE_GLOB_FLAG_UNK_2000;
			std::sprintf(buffTooltip, "%s", Object_GetLangName(objType, objID));
			if (!(legoGlobs.flags2 & GAME2_DISABLETOOLTIPSOUND)) {
				Interface_SetSFX_004df1f4(objectGlobs.objectTtSFX[objType][objID]);
			}
			tooltipText = buffTooltip;
		}
		else {
			if (menuIcon == Interface_MenuItem_LayPath || menuIcon == Interface_MenuItem_PlaceFence) {
				interfaceGlobs.flags |= INTERFACE_GLOB_FLAG_UNK_2000;
			}

			if (Interface_IsMenuIconDisabled(menuIcon, false)) {
				// Disabled icon text.
				if (interfaceGlobs.langMenuItemTexts_no[menuIcon] != nullptr) {
					LegoObject* primaryUnit = Message_GetPrimarySelectedUnit();
					if (primaryUnit != nullptr && menuIcon == Interface_MenuItem_UpgradeBuilding &&
						(primaryUnit->objLevel + 1) < Stats_GetLevels(primaryUnit->type, primaryUnit->id) &&
						(uint32)Level_GetOreCount(false) < (uint32)legoGlobs.BuildingUpgradeCostOre &&
						(uint32)Level_GetOreCount(true) < (uint32)legoGlobs.BuildingUpgradeCostStuds &&
						objectGlobs.ToolTipIcon_Ore != nullptr)
					{
						// Not enough ore to upgrade: show the ore required text with an icon for each missing ore.
						if (legoGlobs.langOreRequired_toolTip != nullptr) {
							std::sprintf(buffRename, "%s", legoGlobs.langOreRequired_toolTip);
							text = buffRename;
						}
						oreIconCount = legoGlobs.BuildingUpgradeCostOre - Level_GetOreCount(false);
					}
					else {
						text = interfaceGlobs.langMenuItemTexts_no[menuIcon];
					}
					if (!(legoGlobs.flags2 & GAME2_DISABLETOOLTIPSOUND)) {
						Interface_SetSFX_004df1f4(interfaceGlobs.sfxMenuItemTexts_no[menuIcon]);
					}
				}
			}
			else {
				if (interfaceGlobs.langMenuItemTexts[menuIcon] != nullptr) {
					text = interfaceGlobs.langMenuItemTexts[menuIcon];
					if (!(legoGlobs.flags2 & GAME2_DISABLETOOLTIPSOUND)) {
						Interface_SetSFX_004df1f4(interfaceGlobs.sfxMenuItemTexts[menuIcon]);
					}
				}
			}

			if (text != nullptr) {
				if (interfaceGlobs.menuItemUnkBools[menuIcon] &&
					Message_GetNumSelectedUnits() == 1 &&
					Message_GetPrimarySelectedUnit() != nullptr &&
					Message_GetPrimarySelectedUnit()->customName != nullptr &&
					Message_GetPrimarySelectedUnit()->customName[0] != '\0')
				{
					// Replace the RenameReplace separator with the unit's custom name.
					std::strcpy(buffSeparators, legoGlobs.RenameReplace);
					std::strcpy(buffTokenise, text);
					for (char* s = buffSeparators; *s != '\0'; s++) {
						if (*s == ' ') *s = '_';
					}
					numParts = Gods98::Util_Tokenise(buffTokenise, stringParts, buffSeparators);
					buffTooltip[0] = '\0';
					for (uint32 i = 0; i < numParts; i++) {
						std::strcat(buffTooltip, stringParts[i]);
						if (i < numParts - 1) {
							/// NOTE: Vanilla treats customName as null-terminated here.
							std::strcat(buffTooltip, Message_GetPrimarySelectedUnit()->customName);
						}
					}
					tooltipText = buffTooltip;
				}
				else {
					tooltipText = text;
				}
			}
		}

		if (!leftButton && !leftReleased) {
			if (tooltipText != nullptr) {
				ToolTip_SetContent(ToolTip_InterfaceMenu, tooltipText);
				for (uint32 i = 0; i < oreIconCount; i++) {
					ToolTip_AddIcon(ToolTip_InterfaceMenu, objectGlobs.ToolTipIcon_Ore);
				}
			}
			else {
				std::sprintf(buffTooltip, "Missing config for\n'%s'", interfaceGlobs.menuItemName[menuIcon]);
				ToolTip_SetContent(ToolTip_InterfaceMenu, buffTooltip);
			}
			ToolTip_Activate(ToolTip_InterfaceMenu);
			ToolTip_ShowInstant(ToolTip_InterfaceMenu);
		}
		else {
			Interface_SetSFX_004df1f4(SFX_NULL);
		}
	}

	if (Interface_TrackPressedIcon(menuIcon, objType, objID, leftButton, leftButtonLast) && leftReleased) {
		if (menuIcon == Interface_MenuItem_Build) {
			if (interfaceGlobs.currMenuType == Interface_Menu_BuildSmallVehicle ||
				interfaceGlobs.currMenuType == Interface_Menu_BuildLargeVehicle)
			{
				interfaceGlobs.vehicleItemClicks[objID]++;
			}
			else if (interfaceGlobs.currMenuType == Interface_Menu_BuildBuilding) {
				interfaceGlobs.buildingItemClicks[objID]++;
			}
		}
		else {
			interfaceGlobs.menuItemClicks[menuIcon]++;
		}
		if (Interface_DoMenuIconAction(menuIcon)) Lego_SetPointerSFX(PointerSFX_Okay);
		else Lego_SetPointerSFX(PointerSFX_NotOkay);
	}
	result = true;
  }
  else {
    const uint32 panel = (uint32)Interface_GetMenuIconCount(interfaceGlobs.currMenuType);
		Gods98::Image* panelImage;
		uint32 px, py;
		if (Interface_MenuTypeHasBackButton(interfaceGlobs.currMenuType)) {
			panelImage = interfaceGlobs.iconPanelImages[panel - 1];
			px = mouseX - (sint32)(interfaceGlobs.iconPanelIconOffsets[panel - 1].x + interfaceGlobs.currMenuPosition.x);
			py = mouseY - (sint32)(interfaceGlobs.iconPanelIconOffsets[panel - 1].y + interfaceGlobs.currMenuPosition.y);
		}
		else {
			panelImage = interfaceGlobs.iconPanelNoBackImages[panel - 1];
			px = mouseX - (sint32)(interfaceGlobs.iconPanelNoBackIconOffsets[panel - 1].x + interfaceGlobs.currMenuPosition.x);
			py = mouseY - (sint32)(interfaceGlobs.iconPanelNoBackIconOffsets[panel - 1].y + interfaceGlobs.currMenuPosition.y);
		}
		if (panelImage != nullptr && Gods98::Image_GetPixel(panelImage, px, py, &pixel) && pixel != 0) {
			if (leftReleased) {
				Lego_SetPointerSFX(PointerSFX_NotOkay);
			}
			return true;
		}
  }
	}
	}
	return result;
}

// <LegoRR.exe @0041c1c0>
/// Finds the menu icon under the mouse (the back button, or an icon via Interface_Callback_HitTestMenuIcon).
/// Returns true and outputs the icon (and object type/ID for build icons) if one is hit.
bool32 __cdecl LegoRR::Interface_GetMenuIconUnderMouse(uint32 mouseX, uint32 mouseY, OUT Interface_MenuItemType* menuIcon, OUT LegoObject_Type* objType, OUT LegoObject_ID* objID)
{
	SearchInterfaceIconHit search;
	uint32 count;
	Point2F btn;
	uint32 width, height;

	count = Interface_GetMenuIconCount(interfaceGlobs.currMenuType);
	if (Interface_MenuTypeHasBackButton(interfaceGlobs.currMenuType)) {
		btn.x = interfaceGlobs.iconPanelBackButtonOffsets[count - 1].x + interfaceGlobs.currMenuPosition.x;
		btn.y = interfaceGlobs.iconPanelBackButtonOffsets[count - 1].y + interfaceGlobs.currMenuPosition.y;
		width = (uint32)interfaceGlobs.backButtonSize.width;
		height = (uint32)interfaceGlobs.backButtonSize.height;
		if ((real32)mouseX >= btn.x && (real32)mouseX <= (real32)width + btn.x &&
			(real32)mouseY >= btn.y && (real32)mouseY <= (real32)height + btn.y)
		{
			*menuIcon = Interface_MenuItem_Back;
			return true;
		}
	}

	search.mouseX = mouseX;
	search.mouseY = mouseY;
	search.position = interfaceGlobs.currMenuPosition;
	if (Interface_ForEachMenuIcon(interfaceGlobs.currMenuType, (void*)Interface_Callback_HitTestMenuIcon, &search)) {
		*menuIcon = search.menuIcon;
		*objType = search.objType;
		*objID = search.objID;
		return true;
	}
	return false;
}

// <LegoRR.exe @0041c310>
/// Icon callback: tests the mouse against this icon's area; on a hit stores the icon (and the build object),
/// sets the hover area and returns true. Otherwise advances the position by the icon height.
bool32 __cdecl LegoRR::Interface_Callback_HitTestMenuIcon(Interface_MenuItemType menuIcon, LegoObject_Type objType, LegoObject_ID objID, void* context)
{
	SearchInterfaceIconHit* search = (SearchInterfaceIconHit*)context;

	Gods98::Image* image;
	if (menuIcon == Interface_MenuItem_Build) {
		image = Interface_GetBuildImageByObjectType(objType, objID);
	}
	else {
		image = Interface_GetMenuIconImage(menuIcon);
	}

	uint32 width, height;
	if (image != nullptr) {
		width  = image->width;
		height = image->height;
	}
	else {
		width  = 40;
		height = 40;
	}

	if ((real32)search->mouseX >= search->position.x && 
	    (real32)search->mouseX <= (real32)width + search->position.x &&
	    (real32)search->mouseY >= search->position.y && 
	    (real32)search->mouseY <= (real32)height + search->position.y)
	{
		search->menuIcon = menuIcon;
		Interface_SetDat_004decd8_004decdc(menuIcon, objType, objID);
		if (menuIcon == Interface_MenuItem_Build) {
			search->objType = objType;
			search->objID = objID;
		}
		Interface_SetHoverArea(&search->position, width - 1, height - 1);
		return true;
	}

	search->position.y = (real32)height + search->position.y;
	return false;
}

// <LegoRR.exe @0041c440>

void __cdecl LegoRR::Interface_DoF2InterfaceKeyAction(void)
{
	/// KEYBIND: [F2]+(any)  "F2 configurable interface actions."
	if ((interfaceGlobs.flags & INTERFACE_GLOB_FLAG_UNK_4) &&
		(interfaceGlobs.flags & INTERFACE_GLOB_FLAG_UNK_80) &&
		Gods98::INPUT.Key_Map[Gods98::KEY_F2])
	{
		Interface_ForEachMenuIcon(interfaceGlobs.currMenuType, (void*)Interface_CallbackDoMenuIconKeyAction, nullptr);
	}
}

// <LegoRR.exe @0041c470>

bool32 __cdecl LegoRR::Interface_CallbackDoMenuIconKeyAction(Interface_MenuItemType menuIcon, LegoObject_Type objType, LegoObject_ID objID)
{
	Interface_MenuItemType menuIcon_00 = menuIcon;
	if (menuIcon == Interface_MenuItem_Build) {
		if (objType == LegoObject_Vehicle) {
			*(uint8*)&menuIcon = (uint8)interfaceGlobs.vehicleItemF2Keys[objID];
		}
		else if (objType == LegoObject_Building) {
			*(uint8*)&menuIcon = (uint8)interfaceGlobs.buildingItemF2Keys[objID];
		}
	}
	else {
		*(uint8*)&menuIcon = (uint8)interfaceGlobs.menuItemF2keys[menuIcon];
	}

	if (Gods98::INPUT.Key_Map[menuIcon & 0xff] != false &&
		(Gods98::INPUT.prevKey_Map[menuIcon & 0xff] ^ Gods98::INPUT.Key_Map[menuIcon & 0xff]) != 0)
	{
		Interface_SetDat_004decd8_004decdc(menuIcon_00, objType, objID);
		Interface_DoMenuIconAction(menuIcon_00);
	}
	return 0;
}

// <LegoRR.exe @0041c4f0>
/// When the advisor has been asked to point at this icon (glob flag 0x20), positions and starts the advisor
/// next to it (or next to the back button).
void __cdecl LegoRR::Interface_PlaceAdvisorAtIcon(Interface_MenuItemType menuIcon, LegoObject_Type objType, LegoObject_ID objID, Point2F* position)
{
	bool32 isBack = false;
	if (!(interfaceGlobs.flags & INTERFACE_GLOB_FLAG_UNK_20) || Advisor_IsAnimating()) return;

	bool32 found = false;
	Gods98::Image* image;

	if (interfaceGlobs.menuItemType_fd0 == Interface_MenuItem_Build) {
		if (interfaceGlobs.objType_fd4 == objType && interfaceGlobs.objID_fd8 == objID) {
			image = Interface_GetBuildImageByObjectType(objType, objID);
			found = true;
		}
	}
	else if (menuIcon == interfaceGlobs.menuItemType_fd0) {
		if (menuIcon == Interface_MenuItem_Back) {
			isBack = true;
		}
		else {
			image = Interface_GetMenuIconImage(menuIcon);
		}
		found = true;
	}

	if (!found) return;

	Point2F pos;
	if (isBack) {
		const uint32 panel = (uint32)Interface_GetMenuIconCount(interfaceGlobs.currMenuType);
		real32 x;
		if (!(interfaceGlobs.flags & INTERFACE_GLOB_FLAG_UNK_80)) {
			x = interfaceGlobs.iconPanelBackButtonOffsets[panel - 1].x + interfaceGlobs.slideEndPosition.x;
		}
		else {
			x = interfaceGlobs.iconPanelBackButtonOffsets[panel - 1].x + interfaceGlobs.currMenuPosition.x;
		}
		// (vanilla: - size * -0.5f)
		pos.x = x - (real32)(uint32)interfaceGlobs.backButtonSize.width * -0.5f;
		pos.y = (interfaceGlobs.iconPanelBackButtonOffsets[panel - 1].y + interfaceGlobs.currMenuPosition.y) -
				(real32)(uint32)interfaceGlobs.backButtonSize.height * -0.5f;
	}
	else {
		const uint32 height = (image != nullptr ? image->height : 40);
		pos = *position;
		if (!(interfaceGlobs.flags & INTERFACE_GLOB_FLAG_UNK_80)) {
			pos.x = interfaceGlobs.slideEndPosition.x;
		}
		pos.y = ((real32)height * 0.5f) + pos.y; // parentheses keep stock's +0.5f (no -(-0.5f) folding)
	}

	Point2F origPos;
	Advisor_GetOrigPos(interfaceGlobs.advisorType_fcc, &origPos.x, &origPos.y);
	Advisor_SetParameters(interfaceGlobs.advisorType_fcc, Panel_Type_Count, origPos.x + pos.x, origPos.y + pos.y);
	Advisor_Start(interfaceGlobs.advisorType_fcc, (interfaceGlobs.flags & INTERFACE_GLOB_FLAG_UNK_40));
	interfaceGlobs.flags &= ~INTERFACE_GLOB_FLAG_UNK_20;
}

// <LegoRR.exe @0041c6e0>
/// Tracks the icon the mouse button was pressed on (menuItemType_fa8, Count = none), marking it pressed
/// (flag 8). Returns true if this icon is the one that was pressed.
bool32 __cdecl LegoRR::Interface_TrackPressedIcon(Interface_MenuItemType menuIcon, sint32 objType, sint32 objID, bool32 leftButton, bool32 leftButtonLast)
{
	const Interface_MenuItemType pressedItem = interfaceGlobs.menuItemType_fa8;

	if (leftButton) {
		if (!(interfaceGlobs.flags & INTERFACE_GLOB_FLAG_UNK_1000)) {
			if (interfaceGlobs.menuItemType_fa8 == Interface_MenuItem_Type_Count) {
				if (!leftButtonLast) {
					interfaceGlobs.menuItemType_fa8 = menuIcon;
					interfaceGlobs.pressedObjType = objType;
					interfaceGlobs.pressedObjID = objID;
					if (menuIcon == Interface_MenuItem_Build) {
						Interface_SetObjectIconFlag8((LegoObject_Type)objType, (LegoObject_ID)objID, true);
					}
					else {
						Interface_SetIconFlag8(menuIcon, true);
					}
				}
			}
			else if (interfaceGlobs.menuItemType_fa8 == menuIcon) {
				if (menuIcon == Interface_MenuItem_Build) {
					if ((sint32)interfaceGlobs.pressedObjType == objType && (sint32)interfaceGlobs.pressedObjID == objID) {
						Interface_SetObjectIconFlag8((LegoObject_Type)objType, (LegoObject_ID)objID, true);
					}
				}
				else {
					Interface_SetIconFlag8(menuIcon, true);
				}
			}
		}
	}
	else {
		interfaceGlobs.menuItemType_fa8 = Interface_MenuItem_Type_Count;
	}

	if (pressedItem == menuIcon) {
		if (menuIcon == Interface_MenuItem_Build) {
			if ((sint32)interfaceGlobs.pressedObjType == objType && (sint32)interfaceGlobs.pressedObjID == objID) {
				return true;
			}
		}
		else {
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @0041c7b0>
/// Updates whether a menu icon is disabled (flag 1), using Interface_HandleMenuItem's availability check.
void __cdecl LegoRR::Interface_UpdateMenuIconDisabled(Interface_MenuItemType menuIcon)
{
	uint32 flags = interfaceGlobs.menuItemFlags[menuIcon];
	if (!(flags & INTERFACE_MENUITEM_FLAG_UNK_2) &&
		(interfaceGlobs.flags & INTERFACE_GLOB_FLAG_UNK_80))
	{
		if (Interface_HandleMenuItem(menuIcon)) {
			interfaceGlobs.menuItemFlags[menuIcon] &= ~INTERFACE_MENUITEM_FLAG_UNK_1;
			return;
		}
		flags = interfaceGlobs.menuItemFlags[menuIcon];
	}
	interfaceGlobs.menuItemFlags[menuIcon] = flags | INTERFACE_MENUITEM_FLAG_UNK_1;
}

// <LegoRR.exe @0041c800>
/// Updates whether a vehicle/building build icon is disabled (flag 1): needs a teleporter, the dependencies,
/// and (vehicles only) enough crystals.
void __cdecl LegoRR::Interface_UpdateBuildIconDisabled(LegoObject_Type objType, LegoObject_ID objID)
{
	if (objType == LegoObject_Vehicle) {
		uint32 flags = interfaceGlobs.vehicleItemFlags[objID];
		if (!(flags & INTERFACE_MENUITEM_FLAG_UNK_2) &&
			(interfaceGlobs.flags & INTERFACE_GLOB_FLAG_UNK_80))
		{
			if (Interface_HasTeleporterForObject(LegoObject_Vehicle, objID) &&
				Dependencies_Object_AreMet(LegoObject_Vehicle, objID, 0))
			{
				sint32 cost = Stats_GetCostCrystal(LegoObject_Vehicle, objID, 0);
				if (cost <= Level_GetCrystalCount(true)) {
					interfaceGlobs.vehicleItemFlags[objID] &= ~INTERFACE_MENUITEM_FLAG_UNK_1;
					return;
				}
			}
			interfaceGlobs.vehicleItemFlags[objID] |= INTERFACE_MENUITEM_FLAG_UNK_1;
		}
		else {
			interfaceGlobs.vehicleItemFlags[objID] = flags | INTERFACE_MENUITEM_FLAG_UNK_1;
		}
	}
	else if (objType == LegoObject_Building) {
		uint32 flags = interfaceGlobs.buildingItemFlags[objID];
		if (!(flags & INTERFACE_MENUITEM_FLAG_UNK_2) &&
			(interfaceGlobs.flags & INTERFACE_GLOB_FLAG_UNK_80))
		{
			if (Interface_HasTeleporterForObject(LegoObject_Building, objID) &&
				Dependencies_Object_AreMet(LegoObject_Building, objID, 0))
			{
				interfaceGlobs.buildingItemFlags[objID] &= ~INTERFACE_MENUITEM_FLAG_UNK_1;
				return;
			}
			interfaceGlobs.buildingItemFlags[objID] |= INTERFACE_MENUITEM_FLAG_UNK_1;
		}
		else {
			interfaceGlobs.buildingItemFlags[objID] = flags | INTERFACE_MENUITEM_FLAG_UNK_1;
		}
	}
}

// <LegoRR.exe @0041c8f0>
/// Returns true if a menu icon is disabled. With checkTutorial and the NOICONS tutorial flag, returns true
/// for icons that are not flashing instead. The laser tracker mode disables every icon (except Build).
bool32 __cdecl LegoRR::Interface_IsMenuIconDisabled(Interface_MenuItemType menuIcon, bool32 checkTutorial)
{
	if (menuIcon == Interface_MenuItem_Build) {
		return false;
	}
	if (legoGlobs.flags1 & GAME1_LASERTRACKER) {
		return true;
	}
	if (checkTutorial && (NERPFunc__GetTutorialFlags(nullptr) & TUTORIAL_FLAG_NOICONS)) {
		return ((~interfaceGlobs.menuItemFlags[menuIcon]) >> 2) & 0x1; // not FLASH
	}
	return (interfaceGlobs.menuItemFlags[menuIcon] & INTERFACE_MENUITEM_FLAG_UNK_1);
}

// <LegoRR.exe @0041c950>
/// Returns true if a vehicle/building build icon is disabled (same rules as Interface_IsMenuIconDisabled).
bool32 __cdecl LegoRR::Interface_IsBuildIconDisabled(LegoObject_Type objType, LegoObject_ID objID, bool32 checkTutorial)
{
	if (legoGlobs.flags1 & GAME1_LASERTRACKER) {
		return true;
	}
	if (checkTutorial && (NERPFunc__GetTutorialFlags(nullptr) & TUTORIAL_FLAG_NOICONS)) {
		if (objType == LegoObject_Vehicle) {
			return ((~(uint32)interfaceGlobs.vehicleItemFlags[objID]) >> 2) & 0x1; // not FLASH
		}
		if (objType == LegoObject_Building) {
			return ((~(uint32)interfaceGlobs.buildingItemFlags[objID]) >> 2) & 0x1; // not FLASH
		}
	}
	if (objType == LegoObject_Vehicle) {
		return (interfaceGlobs.vehicleItemFlags[objID] & INTERFACE_MENUITEM_FLAG_UNK_1);
	}
	if (objType == LegoObject_Building) {
		return (interfaceGlobs.buildingItemFlags[objID] & INTERFACE_MENUITEM_FLAG_UNK_1);
	}
	return false;
}

// <LegoRR.exe: no separate copy>
void __cdecl LegoRR::Interface_SetIconFlag8(Interface_MenuItemType menuIcon, bool32 on)
{
	if (on) {
		interfaceGlobs.menuItemFlags[menuIcon] |= INTERFACE_MENUITEM_FLAG_UNK_8;
	}
	else {
		interfaceGlobs.menuItemFlags[menuIcon] &= ~INTERFACE_MENUITEM_FLAG_UNK_8;
	}
}

// <LegoRR.exe: no separate copy>
void __cdecl LegoRR::Interface_SetObjectIconFlag8(LegoObject_Type objType, LegoObject_ID objID, bool32 on)
{
	if (objType == LegoObject_Vehicle) {
		if (on) interfaceGlobs.vehicleItemFlags[objID] |= INTERFACE_MENUITEM_FLAG_UNK_8;
		else interfaceGlobs.vehicleItemFlags[objID] &= ~INTERFACE_MENUITEM_FLAG_UNK_8;
	}
	else if (objType == LegoObject_Building) {
		if (on) interfaceGlobs.buildingItemFlags[objID] |= INTERFACE_MENUITEM_FLAG_UNK_8;
		else interfaceGlobs.buildingItemFlags[objID] &= ~INTERFACE_MENUITEM_FLAG_UNK_8;
	}
}

// <LegoRR.exe: no separate copy>
bool32 __cdecl LegoRR::Interface_GetIconFlag8(Interface_MenuItemType menuIcon)
{
	return interfaceGlobs.menuItemFlags[menuIcon] & INTERFACE_MENUITEM_FLAG_UNK_8;
}

// <LegoRR.exe @0041ca70>
bool32 __cdecl LegoRR::Interface_GetObjectIconFlag8(LegoObject_Type objType, LegoObject_ID objID)
{
	if (objType == LegoObject_Vehicle) {
		return interfaceGlobs.vehicleItemFlags[objID] & INTERFACE_MENUITEM_FLAG_UNK_8;
	}
	if (objType == LegoObject_Building) {
		return interfaceGlobs.buildingItemFlags[objID] & INTERFACE_MENUITEM_FLAG_UNK_8;
	}
	return false;
}

// <LegoRR.exe @0041cab0>
/// Returns the image for a menu icon: disabled, pressed (flag 8) or normal.
Gods98::Image* __cdecl LegoRR::Interface_GetMenuIconImage(Interface_MenuItemType menuIcon)
{
	if (Interface_IsMenuIconDisabled(menuIcon, false)) {
		return interfaceGlobs.menuItemIcons_no[menuIcon];
	}
	if (Interface_GetIconFlag8(menuIcon)) {
		return interfaceGlobs.menuItemIcons_pr[menuIcon];
	}
	return interfaceGlobs.menuItemIcons[menuIcon];
}

// <LegoRR.exe @0041caf0>
/// Returns the image for a vehicle/building build icon: disabled, pressed (flag 8) or normal.
Gods98::Image* __cdecl LegoRR::Interface_GetBuildImageByObjectType(LegoObject_Type objType, LegoObject_ID objID)
{
	if (Interface_IsBuildIconDisabled(objType, objID, false)) {
		if (objType == LegoObject_Vehicle)  return interfaceGlobs.vehicleItemIcons_no[objID];
		if (objType == LegoObject_Building) return interfaceGlobs.buildingItemIcons_no[objID];
	}
	else if (Interface_GetObjectIconFlag8(objType, objID)) {
		if (objType == LegoObject_Vehicle)  return interfaceGlobs.vehicleItemIcons_pr[objID];
		if (objType == LegoObject_Building) return interfaceGlobs.buildingItemIcons_pr[objID];
	}
	else {
		if (objType == LegoObject_Vehicle)  return interfaceGlobs.vehicleItemIcons[objID];
		if (objType == LegoObject_Building) return interfaceGlobs.buildingItemIcons[objID];
	}
	return nullptr;
}

// <LegoRR.exe @0041cb90>
/// Returns the normal (available true) or disabled build image for an object type, also covering
/// minifigures (TeleportMan icon), electric fences (PlaceFence icon) and paths (LayPath icon).
Gods98::Image* __cdecl LegoRR::Interface_GetObjectBuildImage(LegoObject_Type objType, LegoObject_ID objID, bool32 available)
{
	if (available) {
		switch (objType) {
		case LegoObject_MiniFigure:    return interfaceGlobs.menuItemIcons[Interface_MenuItem_TeleportMan];
		case LegoObject_ElectricFence: return interfaceGlobs.menuItemIcons[Interface_MenuItem_PlaceFence];
		case LegoObject_Vehicle:       return interfaceGlobs.vehicleItemIcons[objID];
		case LegoObject_Building:      return interfaceGlobs.buildingItemIcons[objID];
		case LegoObject_Path:          return interfaceGlobs.menuItemIcons[Interface_MenuItem_LayPath];
		}
	}
	else {
		switch (objType) {
		case LegoObject_MiniFigure:    return interfaceGlobs.menuItemIcons_no[Interface_MenuItem_TeleportMan];
		case LegoObject_ElectricFence: return interfaceGlobs.menuItemIcons_no[Interface_MenuItem_PlaceFence];
		case LegoObject_Vehicle:       return interfaceGlobs.vehicleItemIcons_no[objID];
		case LegoObject_Building:      return interfaceGlobs.buildingItemIcons_no[objID];
		case LegoObject_Path:          return interfaceGlobs.menuItemIcons_no[Interface_MenuItem_LayPath];
		}
	}
	return nullptr;
}

// <LegoRR.exe: no separate copy>
/// Remembers the object type/ID that a Build, LayPath or PlaceFence icon action will place.
void __cdecl LegoRR::Interface_SetDat_004decd8_004decdc(Interface_MenuItemType menuIcon, LegoObject_Type objType, LegoObject_ID objID)
{
	if (menuIcon == Interface_MenuItem_Build) {
		interfaceGlobs.objType_f80 = objType;
		interfaceGlobs.objID_f84 = objID;
	}
	else if (menuIcon == Interface_MenuItem_LayPath) {
		interfaceGlobs.objType_f80 = LegoObject_Path;
		interfaceGlobs.objID_f84 = (LegoObject_ID)0;
	}
	else if (menuIcon == Interface_MenuItem_PlaceFence) {
		interfaceGlobs.objType_f80 = LegoObject_ElectricFence;
		interfaceGlobs.objID_f84 = (LegoObject_ID)0;
	}
}

// <LegoRR.exe: no separate copy>
/// Sets the hovered icon area (areaf_fb4) from a position and size.
void __cdecl LegoRR::Interface_SetHoverArea(const Point2F* point, uint32 unkWidth, uint32 unkHeight)
{
	interfaceGlobs.areaf_fb4.x = point->x;
	interfaceGlobs.areaf_fb4.y = point->y;
	interfaceGlobs.areaf_fb4.width = (real32)unkWidth;
	interfaceGlobs.areaf_fb4.height = (real32)unkHeight;
}

// <LegoRR.exe @0041cd30>

// Stock form (0x0041cd30): no pre-rendered outline and no Draw_Begin/End, just two 4-line rectangles
// 1 and 2 pixels outside the area. The statement order of the four edges sets VC5's x87 schedule.
void __cdecl LegoRR::Interface_DrawHoverOutline(const Area2F* area)
{
	// Block 1 reads point 0 back from point 4 through volatile reads (stops VC5 forwarding x1/y1 into it, which
	// changes register allocation). Block 2 recomputes x1/y1 after the point-4 stores instead (same values; VC5
	// merges the recomputation, no code): the redefinition stops VC5 forwarding them into point 0's reads, which
	// gives stock's x87 order (x1/y1 trees first) while point 0's x still comes from eax and only its y is reloaded.
	if (!(legoGlobs.flags1 & GAME1_FREEZEINTERFACE)) {
		Point2F rectLines[5];
		{
			real32 x1, y1, x2, y2;
			x1 = area->x - 1.0f;
			y1 = area->y - 1.0f;
			x2 = area->x + area->width + 1.0f;
			y2 = area->y + area->height + 1.0f;
			rectLines[4].x = x1;
			rectLines[4].y = y1;
			rectLines[1].x = x2;
			rectLines[1].y = y1;
			rectLines[2].x = x2;
			rectLines[2].y = y2;
			rectLines[3].x = x1;
			rectLines[3].y = y2;
			rectLines[0].x = *(volatile real32*)&rectLines[4].x;
			rectLines[0].y = *(volatile real32*)&rectLines[4].y;
			Gods98::Draw_LineListEx(rectLines, rectLines + 1, 4, 0.0f, 1.0f, 0.0f, Gods98::DrawEffect::None);
		}
		{
			real32 x1, y1, x2, y2;
			x1 = area->x - 2.0f;
			y1 = area->y - 2.0f;
			rectLines[4].x = x1;
			rectLines[4].y = y1;
			x1 = area->x - 2.0f; // recomputed on purpose (same value): see the note above
			y1 = area->y - 2.0f;
			x2 = area->x + area->width + 2.0f;
			y2 = area->y + area->height + 2.0f;
			rectLines[0].x = rectLines[4].x;
			rectLines[0].y = rectLines[4].y;
			rectLines[1].y = y1;
			rectLines[3].x = x1;
			rectLines[1].x = x2;
			rectLines[2].x = x2;
			rectLines[2].y = y2;
			rectLines[3].y = y2;
			// Unevaluated: keeps the module's $T numbering where the removed volatile reads left it (no code).
			(void)sizeof(*(volatile real32*)&rectLines[0].x);
			Gods98::Draw_LineListEx(rectLines, rectLines + 1, 4, 0.0f, 1.0f, 0.0f, Gods98::DrawEffect::None);
		}
	}
}

// <LegoRR.exe @0041cea0>
/// When a selected unmanned vehicle gets a driver, switches to the land/water vehicle menu (or main menu
/// with multiple selected units).
void __cdecl LegoRR::Interface_ChangeMenu_IfVehicleMounted_IsLiveObject(LegoObject* liveObj)
{
	if (interfaceGlobs.currMenuType == Interface_Menu_UnmannedVehicle) {
		const uint32 count = Message_GetNumSelectedUnits();
		LegoObject** selectedUnits = Message_GetSelectedUnits();
		for (uint32 i = 0; i < count; i++) {
			if (liveObj == selectedUnits[i]) {
				if (count == 1) {
					if (!(StatsObject_GetStatsFlags1(liveObj) & STATS1_CROSSLAND) &&
						!(liveObj->flags4 & LIVEOBJ4_DOCKOCCUPIED))
					{
						Interface_OpenMenu(Interface_Menu_WaterVehicle, nullptr);
					}
					else {
						Interface_OpenMenu(Interface_Menu_LandVehicle, nullptr);
					}
				}
				else {
					Interface_BackToMain();
				}
			}
		}
	}
}

// <LegoRR.exe @0041cf20>
/// When a driver leaves a selected vehicle, switches to the unmanned vehicle menu (or main menu with
/// multiple selected units).
void __cdecl LegoRR::Interface_ChangeMenu_IfPrimarySelectedVehicle_IsLiveObject(LegoObject* liveObj)
{
	if (interfaceGlobs.currMenuType == Interface_Menu_LandVehicle ||
		interfaceGlobs.currMenuType == Interface_Menu_UpgradeVehicle ||
		interfaceGlobs.currMenuType == Interface_Menu_WaterVehicle)
	{
		const uint32 count = Message_GetNumSelectedUnits();
		LegoObject** selectedUnits = Message_GetSelectedUnits();
		for (uint32 i = 0; i < count; i++) {
			if (liveObj->driveObject == selectedUnits[i]) {
				if (count == 1) {
					Interface_OpenMenu(Interface_Menu_UnmannedVehicle, nullptr);
				}
				else {
					Interface_BackToMain();
				}
			}
		}
	}
}

// <LegoRR.exe @0041cf80>
/// Returns to the main menu if the wall menu is open for this block.
void __cdecl LegoRR::Interface_BackToMain_IfSelectedWall_IsBlockPos(const Point2I* blockPos)
{
	if (interfaceGlobs.currMenuType == Interface_Menu_Wall &&
		interfaceGlobs.selBlockPos.x == blockPos->x && interfaceGlobs.selBlockPos.y == blockPos->y)
	{
		Interface_BackToMain();
	}
}

// <LegoRR.exe @0041cfb0>
/// Returns to the main menu if the ground or construction menu is open for this block.
void __cdecl LegoRR::Interface_BackToMain_IfSelectedGroundOrConstruction_IsBlockPos(const Point2I* blockPos)
{
	if ((interfaceGlobs.currMenuType == Interface_Menu_Ground || interfaceGlobs.currMenuType == Interface_Menu_Construction) &&
		interfaceGlobs.selBlockPos.x == blockPos->x && interfaceGlobs.selBlockPos.y == blockPos->y)
	{
		Interface_BackToMain();
	}
}

// <LegoRR.exe @0041cfe0>
/// Returns to the main menu if the rubble menu is open for this block.
void __cdecl LegoRR::Interface_BackToMain_IfSelectedRubble_IsBlockPos(const Point2I* blockPos)
{
	if (interfaceGlobs.currMenuType == Interface_Menu_Rubble &&
		interfaceGlobs.selBlockPos.x == blockPos->x && interfaceGlobs.selBlockPos.y == blockPos->y)
	{
		Interface_BackToMain();
	}
}

// <LegoRR.exe @0041d010>
/// Returns to the main menu if the unit is selected (not in first person view).
void __cdecl LegoRR::Interface_BackToMain_IfUnitIsSelected(LegoObject* liveObj)
{
	if (legoGlobs.viewMode != ViewMode_FP && Message_IsUnitSelected(liveObj, nullptr)) {
		Interface_BackToMain();
	}
}

// <LegoRR.exe @0041d040>
/// Returns true if a menu icon's action is currently available for the selected block/unit (used to
/// enable/disable icons), also restricting icons while a goto/pickup/dig placement mode is active.
bool32 __cdecl LegoRR::Interface_HandleMenuItem(Interface_MenuItemType menuIcon)
{
	LegoObject* liveObj = Message_GetPrimarySelectedUnit();
	const Point2I* selBlockPos = &interfaceGlobs.selBlockPos;

	LegoObject_ToolType toolType;
	LegoObject_AbilityFlags abilityFlags;
	StatsFlags2 trainFlags;
	LegoObject_RunThroughListsCallback callback;
	void* callbackData;
	uint32 upgradeType;

	// Stock form: the cases are in the original's order and each one is written out in full;
	// VC5 itself merges the identical tails (tool, train, upgrade, callback and dependency checks).
	switch (menuIcon) {
	case Interface_MenuItem_Back:
		if (interfaceGlobs.nextMenuType == Interface_Menu_FP)
			return false;
		break;

	case Interface_MenuItem_TeleportMan:
		{
			/// NOTE: Vanilla reuses the menuIcon argument for the barracks objID (and leaves the type
			///       uninitialised), which only matters if "Barracks" is not found.
			// Stock: both uninitialised; barracksID takes menuIcon's dead argument slot, which is why
			// it starts out holding menuIcon if "Barracks" is not found.
			LegoObject_Type barracksType;
			LegoObject_ID barracksID;
			Lego_GetObjectByName("Barracks", &barracksType, &barracksID, nullptr);
			if (!Interface_HasTeleporterForObject(LegoObject_MiniFigure, (LegoObject_ID)0) ||
				!Dependencies_Object_AreMet(LegoObject_MiniFigure, (LegoObject_ID)0, 0) ||
				!LegoObject_CanSupportOxygenForType(LegoObject_MiniFigure, (LegoObject_ID)0, barracksType, barracksID))
			{
				return false;
			}
		}
		break;

	case Interface_MenuItem_LegoManDig:
		if (!AITask_AnyCandidateHasTool(LegoObject_ToolType_Drill) && !Interface_HasToolStore())
			return false;
		break;

	case Interface_MenuItem_VehicleDig:
		if (!(liveObj->flags3 & LIVEOBJ3_CANDIG) || (liveObj->flags1 & LIVEOBJ1_CARRYING))
			return false;
		break;

	case Interface_MenuItem_DeleteVehicle:
		{
			Point2I blockPos;
			LegoObject_GetBlockPos(liveObj, &blockPos.x, &blockPos.y);
			if (liveObj->driveObject != nullptr && !Lego_GetCrossTerrainType(liveObj->driveObject, blockPos.x, blockPos.y, blockPos.x, blockPos.y, true))
				return false;
			if ((StatsObject_GetStatsFlags3(liveObj) & STATS3_CARRYVEHICLES) &&
				(liveObj->flags1 & LIVEOBJ1_CARRYING) && liveObj->carriedObjects[0] != nullptr &&
				!Lego_GetCrossTerrainType(liveObj->carriedObjects[0], blockPos.x, blockPos.y, blockPos.x, blockPos.y, true))
			{
				return false;
			}
			if (!(StatsObject_GetStatsFlags1(liveObj) & STATS1_CROSSLAND) && !(liveObj->flags4 & LIVEOBJ4_DOCKOCCUPIED))
				return false;
		}
		break;

	case Interface_MenuItem_Dig:
		if (!Interface_Block_IsClearOfBuildings(selBlockPos))
			return false;
		if (Message_AnyUnitSelected()) {
			if ((!AITask_AnyCandidateHasTool(LegoObject_ToolType_Drill) && !Interface_HasToolStore()) ||
				!Level_AnySelectedUnitCanDrill(selBlockPos->x, selBlockPos->y, false))
			{
				return false;
			}
		}
		else {
			if (!Interface_ReqestDigBlock(selBlockPos))
				return false;
		}
		break;

	case Interface_MenuItem_ClearRubble:
		if (!Message_AnyUnitSelected())
			break;
		if (!AITask_AnyCandidateHasTool(LegoObject_ToolType_Spade) && !Interface_HasToolStore())
			return false;
		break;

	case Interface_MenuItem_GetOut:
		if ((liveObj->flags1 & LIVEOBJ1_MOVING) ||
			!(StatsObject_GetStatsFlags1(liveObj) & STATS1_CANBEDRIVEN) ||
			!(StatsObject_GetStatsFlags1(liveObj) & STATS1_CROSSLAND) &&
			!LegoObject_FindGetOutAtLandBlock(liveObj, nullptr) &&
			!(liveObj->flags4 & LIVEOBJ4_DOCKOCCUPIED))
		{
			return false;
		}
		break;

	case Interface_MenuItem_GotoDock:
		if ((liveObj->flags1 & LIVEOBJ1_MOVING) || !(StatsObject_GetStatsFlags1(liveObj) & STATS1_CANBEDRIVEN))
			return false;
		if (liveObj->flags4 & LIVEOBJ4_DOCKOCCUPIED)
			return false;
		if (!LegoObject_FindNearestDocks(liveObj, true))
			return false;
		break;

	case Interface_MenuItem_GetIn:
		abilityFlags = ABILITY_FLAG_SAILOR;
		trainFlags = STATS2_TRAINSAILOR;
		if (StatsObject_GetStatsFlags3(liveObj) & STATS3_NEEDSPILOT) {
			abilityFlags = ABILITY_FLAG_PILOT;
			trainFlags = STATS2_TRAINPILOT;
		}
		else if (StatsObject_GetStatsFlags1(liveObj) & STATS1_CROSSLAND) {
			if (StatsObject_GetStatsFlags1(liveObj) & STATS1_CROSSWATER) {
				abilityFlags = ABILITY_FLAG_PILOT;
				trainFlags = STATS2_TRAINPILOT;
			}
			else {
				abilityFlags = ABILITY_FLAG_DRIVER;
				trainFlags = STATS2_TRAINDRIVER;
			}
		}

		if ((StatsObject_GetStatsFlags3(liveObj) & STATS3_GETINATLAND) && !(liveObj->flags4 & LIVEOBJ4_DOCKOCCUPIED)) {
			if (!LegoObject_FindGetInAtLandBlock(liveObj, nullptr))
				return false;
		}
		else if (abilityFlags == ABILITY_FLAG_SAILOR && !(liveObj->flags4 & LIVEOBJ4_DOCKOCCUPIED)) {
			return false;
		}

		if ((liveObj->flags2 & LIVEOBJ2_FINDINGDRIVER) ||
			(!Interface_HasObjectWithAbilities(abilityFlags) &&
			 (!Interface_HasObjectOfTypeID(LegoObject_MiniFigure, (LegoObject_ID)0) || !Interface_HasStatsFlags2(trainFlags))))
		{
			return false;
		}
		break;

	case Interface_MenuItem_Reinforce:
		if (!Interface_Block_IsClearOfBuildings(selBlockPos))
			return false;
		if (Level_Block_IsReinforced(selBlockPos->x, selBlockPos->y) || Level_Block_IsCorner(selBlockPos->x, selBlockPos->y))
			return false;
		if (!LiveObject_CanReinforceBlock(nullptr, selBlockPos->x, selBlockPos->y))
			return false;
		if (Message_AnyUnitSelected()) {
			if ((!AITask_AnyCandidateHasTool(LegoObject_ToolType_Hammer) && !Interface_HasToolStore()) ||
				!Level_AnySelectedUnitCanReinforce(selBlockPos->x, selBlockPos->y))
			{
				return false;
			}
		}
		else {
			if (!Interface_RequestReinforceBlock(selBlockPos))
				return false;
		}
		break;

	case Interface_MenuItem_Dynamite:
		{
			if (!Interface_Block_IsClearOfBuildings(selBlockPos))
				return false;
			const uint8 terrain = blockValue(Lego_GetLevel(), selBlockPos->x, selBlockPos->y).terrain;
			if (terrain == Lego_SurfaceType_Immovable || terrain == Lego_SurfaceType_RechargeSeam ||
				!Level_Block_IsWall(selBlockPos->x, selBlockPos->y) || Level_Block_IsBusy(selBlockPos) || !Interface_HasToolStore() ||
				(!Interface_HasObjectWithAbilities(ABILITY_FLAG_DYNAMITE) &&
				 (!Interface_HasObjectOfTypeID(LegoObject_MiniFigure, (LegoObject_ID)0) || !Interface_HasStatsFlags2(STATS2_TRAINDYNAMITE))))
			{
				return false;
			}
		}
		break;

	case Interface_MenuItem_GotoFirstPerson:
		if (liveObj == legoGlobs.objectFP && legoGlobs.cameraFP->trackFPCameraFrame == 0)
			return false;
		break;

	case Interface_MenuItem_GotoSecondPerson:
		if (liveObj == legoGlobs.objectFP && legoGlobs.cameraFP->trackFPCameraFrame == 1)
			return false;
		break;

	case Interface_MenuItem_GoFeed:
		if (!Interface_DoSelectedUnits_Callback(Interface_ObjectCallback_IsEnergyBelowMax, nullptr))
			return false;
		break;

	case Interface_MenuItem_UnLoadVehicle:
	case Interface_MenuItem_UnLoadMinifigure:
		if ((liveObj->flags1 & LIVEOBJ1_CARRYING) && liveObj->carriedObjects[0]->type == LegoObject_Barrier)
			return false;
		if ((StatsObject_GetStatsFlags3(liveObj) & STATS3_CARRYVEHICLES) && !LegoObject_CanUnloadCarriedVehicle(liveObj))
			return false;
		if (!Interface_DoSelectedUnits_Callback(Interface_ObjectCallback_IsCarryingButNotStoring, nullptr))
			return false;
		break;

	case Interface_MenuItem_Repair:
		if (!Interface_DoSelectedUnits_Callback(Interface_ObjectCallback_IsHealthBelowMax, nullptr) ||
			(!Interface_HasObjectWithAbilities(ABILITY_FLAG_REPAIR) &&
			 (!Interface_HasObjectOfTypeID(LegoObject_MiniFigure, (LegoObject_ID)0) || !Interface_HasStatsFlags2(STATS2_TRAINREPAIR))))
		{
			return false;
		}
		break;

	case Interface_MenuItem_LayPath:
		if (Construction_Zone_ExistsAtBlock(selBlockPos) || Level_Block_IsPath(selBlockPos) ||
			!Dependencies_Object_AreMet(LegoObject_Path, (LegoObject_ID)0, 0))
		{
			return false;
		}
		break;

	case Interface_MenuItem_RepairLava:
		if (Construction_Zone_ExistsAtBlock(selBlockPos) ||
			blockValue(Lego_GetLevel(), selBlockPos->x, selBlockPos->y).terrain == Lego_SurfaceType_Lava)
		{
			return false;
		}
		break;

	case Interface_MenuItem_RemovePath:
		if (!Level_Block_IsPath(selBlockPos))
			return false;
		break;

	case Interface_MenuItem_CancelConstruction:
		if (!(blockValue(Lego_GetLevel(), selBlockPos->x, selBlockPos->y).flags1 & (BLOCK1_LAYEDPATH|BLOCK1_FOUNDATION)) ||
			Level_Block_IsPathBuilding(selBlockPos) || Level_Block_IsPath(selBlockPos) ||
			Level_Block_IsSolidBuilding(selBlockPos->x, selBlockPos->y, true))
		{
			return false;
		}
		break;

	case Interface_MenuItem_UpgradeMan:
		if (!((liveObj->objLevel + 1) < Stats_GetLevels(liveObj->type, liveObj->id)))
			return false;
		if (liveObj->flags1 & LIVEOBJ1_CARRYING)
			return false;
		if (!Interface_HasToolStore())
			return false;
		break;

	case Interface_MenuItem_UpgradeBuilding:
		if (!LegoObject_GetBuildingUpgradeCost(liveObj, nullptr))
			return false;
		break;

	// Stock form: each Get* case checks the tool store itself (VC5 merges all eight, and GetTool's
	// check, into one tail; GetTool must come first so that its copy is the one merged away).
	case Interface_MenuItem_GetTool:
		if (!Interface_HasToolStore())
			return false;
		break;

#define IHM_GET_TOOL_CASE(item, tool) \
	case item: \
		if (!Interface_DoSelectedUnits_Callback((LegoObject_RunThroughListsCallback)Interface_ObjectCallback_DoesNotHaveToolEquipped, (void*)tool) || \
			!Interface_HasToolStore()) \
			return false; \
		break;
	IHM_GET_TOOL_CASE(Interface_MenuItem_GetDrill,      LegoObject_ToolType_Drill)
	IHM_GET_TOOL_CASE(Interface_MenuItem_GetSpade,      LegoObject_ToolType_Spade)
	IHM_GET_TOOL_CASE(Interface_MenuItem_GetHammer,     LegoObject_ToolType_Hammer)
	IHM_GET_TOOL_CASE(Interface_MenuItem_GetSpanner,    LegoObject_ToolType_Spanner)
	IHM_GET_TOOL_CASE(Interface_MenuItem_GetLaser,      LegoObject_ToolType_Laser)
	IHM_GET_TOOL_CASE(Interface_MenuItem_GetPusherGun,  LegoObject_ToolType_PusherGun)
	IHM_GET_TOOL_CASE(Interface_MenuItem_GetFreezerGun, LegoObject_ToolType_FreezerGun)
	IHM_GET_TOOL_CASE(Interface_MenuItem_GetBirdScarer, LegoObject_ToolType_BirdScarer)
#undef IHM_GET_TOOL_CASE

	case Interface_MenuItem_DropBirdScarer:
		if (!Interface_DoSelectedUnits_Callback((LegoObject_RunThroughListsCallback)Interface_ObjectCallback_HasToolEquipped_2, (void*)LegoObject_ToolType_BirdScarer))
			return false;
		break;

	case Interface_MenuItem_TrainSkill:
		{
			if (!Interface_HasStatsFlags2(STATS2_TRAINPILOT|STATS2_TRAINSAILOR|STATS2_TRAINDRIVER|
										  STATS2_TRAINDYNAMITE|STATS2_TRAINREPAIR|STATS2_TRAINSCANNER))
			{
				return false;
			}
			const LegoObject_AbilityFlags abilities = liveObj->abilityFlags;
			if ((abilities & ABILITY_FLAG_PILOT) && (abilities & ABILITY_FLAG_SAILOR) && (abilities & ABILITY_FLAG_DRIVER) &&
				(abilities & ABILITY_FLAG_DYNAMITE) && (abilities & ABILITY_FLAG_REPAIR) && (abilities & ABILITY_FLAG_SCANNER))
			{
				return false;
			}
		}
		break;

#define IHM_TRAIN_CASE(item, ability, train) \
	case item: \
		if (Interface_CheckPrimaryUnitHasAbility(ability) || !Interface_HasStatsFlags2(train) || \
			!(noinline(Lego_GetTrainTime)() <= liveObj->elapsedTime1)) \
			return false; \
		break;
	IHM_TRAIN_CASE(Interface_MenuItem_TrainDriver,    ABILITY_FLAG_DRIVER,   STATS2_TRAINDRIVER)
	IHM_TRAIN_CASE(Interface_MenuItem_TrainEngineer,  ABILITY_FLAG_REPAIR,   STATS2_TRAINREPAIR)
	IHM_TRAIN_CASE(Interface_MenuItem_TrainGeologist, ABILITY_FLAG_SCANNER,  STATS2_TRAINSCANNER)
	IHM_TRAIN_CASE(Interface_MenuItem_TrainPilot,     ABILITY_FLAG_PILOT,    STATS2_TRAINPILOT)
	IHM_TRAIN_CASE(Interface_MenuItem_TrainSailor,    ABILITY_FLAG_SAILOR,   STATS2_TRAINSAILOR)
	IHM_TRAIN_CASE(Interface_MenuItem_TrainDynamite,  ABILITY_FLAG_DYNAMITE, STATS2_TRAINDYNAMITE)
#undef IHM_TRAIN_CASE

	case Interface_MenuItem_PlaceFence:
		if (Level_Block_IsFenceRequest(selBlockPos->x, selBlockPos->y) ||
			!ElectricFence_CanPlaceFenceAtBlock(selBlockPos->x, selBlockPos->y) ||
			!Dependencies_Object_AreMet(LegoObject_ElectricFence, (LegoObject_ID)0, 0))
		{
			return false;
		}
		break;

	case Interface_MenuItem_MakeTeleporterPrimary:
		if (!LegoObject_IsSmallTeleporter(liveObj) && !LegoObject_IsBigTeleporter(liveObj) && !LegoObject_IsWaterTeleporter(liveObj))
			return false;
		break;

	case Interface_MenuItem_EjectCrystal:
		{
			/// NOTE: Vanilla checks ore as well, and passes a fourth (unused) argument.
			typedef bool32 (__cdecl* CanSpawnFunc)(LegoObject*, LegoObject_Type, LegoObject_ID, sint32);
			if (!((CanSpawnFunc)LegoObject_CanSpawnCarryableObject)(liveObj, LegoObject_PowerCrystal, (LegoObject_ID)0, 0))
				return false;
			if (!((CanSpawnFunc)LegoObject_CanSpawnCarryableObject)(liveObj, LegoObject_Ore, (LegoObject_ID)0, 0))
				return false;
		}
		break;

	case Interface_MenuItem_EjectOre:
		{
			typedef bool32 (__cdecl* CanSpawnFunc)(LegoObject*, LegoObject_Type, LegoObject_ID, sint32);
			if (!((CanSpawnFunc)LegoObject_CanSpawnCarryableObject)(liveObj, LegoObject_Ore, (LegoObject_ID)0, 0))
				return false;
		}
		break;

	case Interface_MenuItem_VehiclePickUp:
	case Interface_MenuItem_MinifigurePickUp:
		if (!Interface_DoSelectedUnits_Callback(Interface_ObjectCallback_CanPickUp, nullptr))
			return false;
		break;

	case Interface_MenuItem_UpgradeVehicle:
		if (!Interface_HasUpgradeStation())
			return false;
		if (LegoObject_HasEnoughOreToUpgrade(liveObj, 1) ||
			LegoObject_HasEnoughOreToUpgrade(liveObj, 0) ||
			LegoObject_HasEnoughOreToUpgrade(liveObj, 2))
		{
			break;
		}
		if (!LegoObject_HasEnoughOreToUpgrade(liveObj, 3))
			return false;
		break;

#define IHM_UPGRADE_CASE(item, type) \
	case item: \
		if (!Interface_HasUpgradeStation() || !LegoObject_HasEnoughOreToUpgrade(liveObj, type)) \
			return false; \
		break;
	IHM_UPGRADE_CASE(Interface_MenuItem_UpgradeEngine, 1)
	IHM_UPGRADE_CASE(Interface_MenuItem_UpgardeDrill,  0)
	IHM_UPGRADE_CASE(Interface_MenuItem_UpgardeScan,   2)
	IHM_UPGRADE_CASE(Interface_MenuItem_UpgardeCarry,  3)
#undef IHM_UPGRADE_CASE

	case Interface_MenuItem_PowerOn:
	case Interface_MenuItem_PowerOff:
		if ((StatsObject_GetStatsFlags2(liveObj) & STATS2_SELFPOWERED) || !(liveObj->flags3 & LIVEOBJ3_HASPOWER))
			return false;
		break;

	default:
		break;
	}

	// While a goto/pickup/dig placement mode is active, only its own icons (and Back) are available.
	// Stock form: nested tests, so the dig check is laid out first and the goto check last.
	if (!(legoGlobs.flags3 & (GAME3_LEGOMANGOTO|GAME3_VEHICLEGOTO))) {
		if (!(legoGlobs.flags3 & (GAME3_PICKUPOBJECT|GAME3_LOADVEHICLE))) {
			if (legoGlobs.flags3 & (GAME3_LEGOMANDIG|GAME3_VEHICLEDIG)) {
				if (menuIcon != Interface_MenuItem_Back &&
					(menuIcon <= (Interface_MenuItem_VehicleDig - 1) || menuIcon > Interface_MenuItem_LegoManDig))
				{
					return false;
				}
			}
		}
		else if (menuIcon != Interface_MenuItem_Back &&
				 (menuIcon <= (Interface_MenuItem_VehiclePickUp - 1) || menuIcon > Interface_MenuItem_MinifigurePickUp))
		{
			return false;
		}
	}
	else if (menuIcon != Interface_MenuItem_Back &&
			 (menuIcon <= (Interface_MenuItem_LegoManGoto - 1) || menuIcon > Interface_MenuItem_VehicleGoto))
	{
		return false;
	}
	return true;
}

// <LegoRR.exe: address not established>
/// Performs a menu icon's action (opening submenus, creating tasks, toggling placement modes, etc.).
/// Returns false if the icon is disabled or the action could not be performed.

namespace LegoRR {
// Back's and GotoTopView's submenu choices as inline helpers, each a switch whose unmatched case is
// the BackToMain tail. With both written as helpers, VC5 keeps the identical OpenMenu blocks of Back,
// SelectMan, SelectBuilding and GotoTopView apart, as on the disc; written in the main switch (or only
// one of them as a helper) they are cross-jumped into each other.
static __inline bool32 Interface_DoAction_Back(LegoObject* liveObj)
{
	switch (interfaceGlobs.currMenuType) {
	case Interface_Menu_UpgradeVehicle:
		if (!(StatsObject_GetStatsFlags1(liveObj) & STATS1_CROSSLAND) && !(liveObj->flags4 & LIVEOBJ4_DOCKOCCUPIED)) {
			Interface_OpenMenu(Interface_Menu_WaterVehicle, nullptr);
			return true;
		}
		Interface_OpenMenu(Interface_Menu_LandVehicle, nullptr);
		return true;
	case Interface_Menu_GetTool:
	case Interface_Menu_TrainSkill:
		Interface_OpenMenu(Interface_Menu_LegoMan, nullptr);
		return true;
	default:
		Interface_BackToMain();
		return true;
	}
}

static __inline bool32 Interface_DoAction_TopView(LegoObject* liveObj)
{
	switch (liveObj->type) {
	case LegoObject_Building:
		Interface_OpenMenu(Interface_Menu_Building, nullptr);
		return true;
	case LegoObject_MiniFigure:
		Interface_OpenMenu(Interface_Menu_LegoMan, nullptr);
		return true;
	case LegoObject_Vehicle:
		if (!(StatsObject_GetStatsFlags1(liveObj) & STATS1_CROSSLAND) && !(liveObj->flags4 & LIVEOBJ4_DOCKOCCUPIED)) {
			Interface_OpenMenu(Interface_Menu_WaterVehicle, nullptr);
			return true;
		}
		Interface_OpenMenu(Interface_Menu_LandVehicle, nullptr);
		return true;
	default:
		Interface_BackToMain();
		return true;
	}
}

}

// Stock form: the switch inside `if (!Interface_IsMenuIconDisabled(...))` with `return false` after it (this
// keeps the shared failure block last, as on the disc), the cases in the disc's code order, plain
// actions ending in `break` to the one BackToMain tail, Back and GotoTopView through the inline helpers
// above, and the train flag left uninitialised outside the six train cases (stock reads it from
// menuIcon's dead home).
bool32 __cdecl LegoRR::Interface_DoMenuIconAction(Interface_MenuItemType menuIcon)
{
	LegoObject* liveObj;
	GameFlags3 modeFlag;
	LegoObject_AbilityFlags trainFlag;
	LegoObject* trainBuilding;

	liveObj = Message_GetPrimarySelectedUnit();
	if (!Interface_IsMenuIconDisabled(menuIcon, true)) {
		switch (menuIcon) {
		case Interface_MenuItem_Back:
			return Interface_DoAction_Back(liveObj);

		case Interface_MenuItem_TeleportMan:
			Lego_TryTeleportObject(LegoObject_MiniFigure, (LegoObject_ID)0);
			break;

		case Interface_MenuItem_SelectMan:
			((void (__cdecl*)(Message_Type, LegoObject*, uint32, const Point2I*))Message_PostEvent)(Message_ClearSelection, nullptr, 0, nullptr);
			((void (__cdecl*)(Message_Type, LegoObject*, uint32, const Point2I*))Message_PostEvent)(Message_Select, liveObj, 0, nullptr);
			Interface_OpenMenu(Interface_Menu_LegoMan, nullptr);
			return true;
		case Interface_MenuItem_SelectVehicle:
			((void (__cdecl*)(Message_Type, LegoObject*, uint32, const Point2I*))Message_PostEvent)(Message_ClearSelection, nullptr, 0, nullptr);
			((void (__cdecl*)(Message_Type, LegoObject*, uint32, const Point2I*))Message_PostEvent)(Message_Select, liveObj, 0, nullptr);
			if (!(StatsObject_GetStatsFlags1(liveObj) & STATS1_CROSSLAND) && !(liveObj->flags4 & LIVEOBJ4_DOCKOCCUPIED)) {
				Interface_OpenMenu(Interface_Menu_WaterVehicle, nullptr);
				return true;
			}
			Interface_OpenMenu(Interface_Menu_LandVehicle, nullptr);
			return true;
		case Interface_MenuItem_SelectBuilding:
			((void (__cdecl*)(Message_Type, LegoObject*, uint32, const Point2I*))Message_PostEvent)(Message_ClearSelection, nullptr, 0, nullptr);
			((void (__cdecl*)(Message_Type, LegoObject*, uint32, const Point2I*))Message_PostEvent)(Message_Select, liveObj, 0, nullptr);
			Interface_OpenMenu(Interface_Menu_Building, nullptr);
			return true;

		case Interface_MenuItem_ClearSelection:
			((void (__cdecl*)(Message_Type, LegoObject*, uint32, const Point2I*))Message_PostEvent)(Message_ClearSelection, nullptr, 0, nullptr);
			break;

		case Interface_MenuItem_DeleteMan:
		case Interface_MenuItem_DeleteBuilding:
		case Interface_MenuItem_DeleteVehicle:
		case Interface_MenuItem_DeleteElectricFence:
			Interface_DoSelectedUnits_Callback(Interface_ObjectCallback_SetFlags4_8_HealthM1, nullptr);
			break;

		case Interface_MenuItem_Dig:
			AITask_DoDig_AtBlockPos(&interfaceGlobs.selBlockPos, false, true);
			interfaceGlobs.origWallHighlight = Map3D_GetBlockHighlight(noinline(Lego_GetMap)(), interfaceGlobs.selBlockPos.x, interfaceGlobs.selBlockPos.y);
			break;

		case Interface_MenuItem_ClearRubble:
			AITask_BoostDuplicateRequests(AITask_Type_Clear, nullptr, &interfaceGlobs.selBlockPos);
			break;

		case Interface_MenuItem_DeselectDig:
			AITask_RemoveWallReferences(&interfaceGlobs.selBlockPos, false);
			interfaceGlobs.origWallHighlight = WALLHIGHLIGHT_NONE;
			Map3D_SetBlockHighlight(noinline(Lego_GetMap)(), interfaceGlobs.selBlockPos.x, interfaceGlobs.selBlockPos.y, WALLHIGHLIGHT_SELECTED);
			break;

		case Interface_MenuItem_GetOut:
			LegoObject_UpdateDriverState(liveObj, false);
			break;
		case Interface_MenuItem_GotoDock:
			LegoObject_UpdateDriverState(liveObj, true);
			break;
		case Interface_MenuItem_GetIn:
			Message_ClearSelectedUnits();
			AITask_DoFindDriver_Target(liveObj);
			break;

		case Interface_MenuItem_Reinforce:
			AITask_DoReinforce_AtBlockPos(&interfaceGlobs.selBlockPos);
			interfaceGlobs.origWallHighlight = Map3D_GetBlockHighlight(noinline(Lego_GetMap)(), interfaceGlobs.selBlockPos.x, interfaceGlobs.selBlockPos.y);
			break;
		case Interface_MenuItem_Dynamite:
			AITask_DoDynamite_AtBlockPos(&interfaceGlobs.selBlockPos, false);
			interfaceGlobs.origWallHighlight = Map3D_GetBlockHighlight(noinline(Lego_GetMap)(), interfaceGlobs.selBlockPos.x, interfaceGlobs.selBlockPos.y);
			break;

		case Interface_MenuItem_GotoFirstPerson:
			((void (__cdecl*)(Message_Type, LegoObject*, uint32, const Point2I*))Message_PostEvent)(Message_FirstPerson, nullptr, 0, nullptr);
			Interface_OpenMenu(Interface_Menu_FP, nullptr);
			return true;
		case Interface_MenuItem_GotoSecondPerson:
			((void (__cdecl*)(Message_Type, LegoObject*, uint32, const Point2I*))Message_PostEvent)(Message_FirstPerson, nullptr, 1, nullptr);
			Interface_OpenMenu(Interface_Menu_FP, nullptr);
			return true;

		case Interface_MenuItem_GotoTopView:
			((void (__cdecl*)(Message_Type, LegoObject*, uint32, const Point2I*))Message_PostEvent)(Message_TopView, nullptr, 0, nullptr);
			return Interface_DoAction_TopView(liveObj);

		case Interface_MenuItem_TrackObject:
			Lego_TrackObjectInRadar(liveObj);
			break;

		case Interface_MenuItem_GoFeed:
			Interface_DoSelectedUnits_Callback(Interface_ObjectCallback_GoEatIfEnergyBelowMax, nullptr);
			break;

		case Interface_MenuItem_UnLoadVehicle:
		case Interface_MenuItem_UnLoadMinifigure:
			Interface_DoSelectedUnits_Callback(Interface_ObjectCallback_DropCarried, nullptr);
			return true;

		case Interface_MenuItem_Repair:
			Interface_DoSelectedUnits_Callback(Interface_ObjectCallback_RequestRepairIfHealthBelowMax, nullptr);
			break;

		case Interface_MenuItem_LayPath:
		case Interface_MenuItem_RepairLava:
			Construction_Zone_StartPath(&interfaceGlobs.selBlockPos);
			break;

		case Interface_MenuItem_RemovePath:
			AITask_DoClearTypeAction(&interfaceGlobs.selBlockPos, Message_ClearRemovePathComplete);
			blockValue(noinline(Lego_GetLevel)(), interfaceGlobs.selBlockPos.x, interfaceGlobs.selBlockPos.y).flags1 &= ~BLOCK1_PATH;
			Level_BlockUpdateSurface(legoGlobs.currLevel, interfaceGlobs.selBlockPos.x, interfaceGlobs.selBlockPos.y, 0);
			break;

		case Interface_MenuItem_CancelConstruction:
			if (blockValue(legoGlobs.currLevel, interfaceGlobs.selBlockPos.x, interfaceGlobs.selBlockPos.y).flags1 & BLOCK1_LAYEDPATH) {
				Construction_Zone_CancelPath(&interfaceGlobs.selBlockPos);
				Interface_BackToMain();
				return true;
			}
			Construction_Zone_CancelBuilding(&interfaceGlobs.selBlockPos);
			break;

		case Interface_MenuItem_UpgradeMan:
			AITask_DoUpgrade(liveObj, 0);
			break;
		case Interface_MenuItem_UpgradeBuilding:
			LegoObject_UpgradeBuilding(liveObj);
			break;

		case Interface_MenuItem_GetTool:
			Interface_OpenMenu(Interface_Menu_GetTool, nullptr);
			return true;
		case Interface_MenuItem_GetDrill:
			Interface_DoSelectedUnits_Callback((LegoObject_RunThroughListsCallback)Interface_ObjectCallback_GoGetToolIfNotEquipped, (void*)LegoObject_ToolType_Drill);
			break;
		case Interface_MenuItem_GetSpade:
			Interface_DoSelectedUnits_Callback((LegoObject_RunThroughListsCallback)Interface_ObjectCallback_GoGetToolIfNotEquipped, (void*)LegoObject_ToolType_Spade);
			break;
		case Interface_MenuItem_GetHammer:
			Interface_DoSelectedUnits_Callback((LegoObject_RunThroughListsCallback)Interface_ObjectCallback_GoGetToolIfNotEquipped, (void*)LegoObject_ToolType_Hammer);
			break;
		case Interface_MenuItem_GetSpanner:
			Interface_DoSelectedUnits_Callback((LegoObject_RunThroughListsCallback)Interface_ObjectCallback_GoGetToolIfNotEquipped, (void*)LegoObject_ToolType_Spanner);
			break;
		case Interface_MenuItem_GetLaser:
			Interface_DoSelectedUnits_Callback((LegoObject_RunThroughListsCallback)Interface_ObjectCallback_GoGetToolIfNotEquipped, (void*)LegoObject_ToolType_Laser);
			break;
		case Interface_MenuItem_GetPusherGun:
			Interface_DoSelectedUnits_Callback((LegoObject_RunThroughListsCallback)Interface_ObjectCallback_GoGetToolIfNotEquipped, (void*)LegoObject_ToolType_PusherGun);
			break;
		case Interface_MenuItem_GetFreezerGun:
			Interface_DoSelectedUnits_Callback((LegoObject_RunThroughListsCallback)Interface_ObjectCallback_GoGetToolIfNotEquipped, (void*)LegoObject_ToolType_FreezerGun);
			break;
		case Interface_MenuItem_GetBirdScarer:
			Interface_DoSelectedUnits_Callback((LegoObject_RunThroughListsCallback)Interface_ObjectCallback_GoGetToolIfNotEquipped, (void*)LegoObject_ToolType_BirdScarer);
			break;

		case Interface_MenuItem_DropBirdScarer:
			Interface_DoSelectedUnits_Callback(Interface_ObjectCallback_PlaceBirdScarerIfEquipped, nullptr);
			break;

		case Interface_MenuItem_TrainSkill:
			Interface_OpenMenu(Interface_Menu_TrainSkill, nullptr);
			return true;
		case Interface_MenuItem_TrainDriver:
		case Interface_MenuItem_TrainEngineer:
		case Interface_MenuItem_TrainGeologist:
		case Interface_MenuItem_TrainPilot:
		case Interface_MenuItem_TrainSailor:
		case Interface_MenuItem_TrainDynamite:
			switch (menuIcon) {
			case Interface_MenuItem_TrainDriver:    trainFlag = ABILITY_FLAG_DRIVER;   break;
			case Interface_MenuItem_TrainEngineer:  trainFlag = ABILITY_FLAG_REPAIR;   break;
			case Interface_MenuItem_TrainGeologist: trainFlag = ABILITY_FLAG_SCANNER;  break;
			case Interface_MenuItem_TrainPilot:     trainFlag = ABILITY_FLAG_PILOT;    break;
			case Interface_MenuItem_TrainSailor:    trainFlag = ABILITY_FLAG_SAILOR;   break;
			case Interface_MenuItem_TrainDynamite:  trainFlag = ABILITY_FLAG_DYNAMITE; break;
			}
			trainBuilding = (LegoObject*)LegoObject_FindTrainingBuilding(liveObj, nullptr, trainFlag);
			if (trainBuilding == nullptr)
				goto fail;
			AITask_DoTrain_Target(trainBuilding, trainFlag, true);
			break;

		case Interface_MenuItem_BuildBuilding:
			Interface_OpenMenu(Interface_Menu_BuildBuilding, nullptr);
			return true;
		case Interface_MenuItem_BuildSmallVehicle:
			Interface_OpenMenu(Interface_Menu_BuildSmallVehicle, nullptr);
			return true;
		case Interface_MenuItem_BuildLargeVehicle:
			Interface_OpenMenu(Interface_Menu_BuildLargeVehicle, nullptr);
			return true;

		case Interface_MenuItem_Build:
			if (Interface_IsBuildIconDisabled(interfaceGlobs.objType_f80, interfaceGlobs.objID_f84, true))
				goto fail;
			Lego_TryTeleportObject(interfaceGlobs.objType_f80, interfaceGlobs.objID_f84);
			if (interfaceGlobs.objType_f80 == LegoObject_Building)
				return true;
			break;

		case Interface_MenuItem_PlaceFence:
			AITask_DoElecFence(&interfaceGlobs.selBlockPos);
			break;

		case Interface_MenuItem_MakeTeleporterPrimary:
			if (LegoObject_IsSmallTeleporter(liveObj)) {
				legoGlobs.placeDestSmallTeleporter = liveObj;
				Interface_BackToMain();
				return true;
			}
			if (LegoObject_IsBigTeleporter(liveObj)) {
				legoGlobs.placeDestBigTeleporter = liveObj;
				Interface_BackToMain();
				return true;
			}
			if (LegoObject_IsWaterTeleporter(liveObj)) {
				legoGlobs.placeDestWaterTeleporter = liveObj;
				Interface_BackToMain();
				return true;
			}
			break;

		case Interface_MenuItem_Encyclopedia:
			if (legoGlobs.flags3 & GAME3_ENCYCLOPEDIA) {
				Lego_StopUserAction();
				Interface_BackToMain();
				return true;
			}
			Lego_StopUserAction();
			legoGlobs.flags3 |= GAME3_ENCYCLOPEDIA;
			Encyclopedia_ClearSelection();
			break;

		case Interface_MenuItem_EjectCrystal:
			LegoObject_SpawnCarryableObject(liveObj, LegoObject_PowerCrystal, (LegoObject_ID)0, 0);
			break;
		case Interface_MenuItem_EjectOre:
			LegoObject_SpawnCarryableObject(liveObj, LegoObject_Ore, (LegoObject_ID)0, 0);
			break;

		// Each toggle written out in full: VC5 gives every modeFlag web ebx (byte tests `test bl,al`), keeps
		// the first four tests separate, cross-jumps the two dig cases and shares one `or` tail, as on the disc.
		case Interface_MenuItem_VehiclePickUp:
			if (StatsObject_GetStatsFlags3(liveObj) & STATS3_CARRYVEHICLES) {
				AITask_DoFindLoad(liveObj);
				return true;
			}
			modeFlag = GAME3_LOADVEHICLE;
			if (legoGlobs.flags3 & modeFlag) {
				Lego_StopUserAction();
			}
			else {
				Lego_StopUserAction();
				legoGlobs.flags3 |= modeFlag;
			}
			return true;
		case Interface_MenuItem_MinifigurePickUp:
			modeFlag = GAME3_PICKUPOBJECT;
			if (legoGlobs.flags3 & modeFlag) {
				Lego_StopUserAction();
			}
			else {
				Lego_StopUserAction();
				legoGlobs.flags3 |= modeFlag;
			}
			return true;
		case Interface_MenuItem_VehicleGoto:
			modeFlag = GAME3_VEHICLEGOTO;
			if (legoGlobs.flags3 & modeFlag) {
				Lego_StopUserAction();
			}
			else {
				Lego_StopUserAction();
				legoGlobs.flags3 |= modeFlag;
			}
			return true;
		case Interface_MenuItem_LegoManGoto:
			modeFlag = GAME3_LEGOMANGOTO;
			if (legoGlobs.flags3 & modeFlag) {
				Lego_StopUserAction();
			}
			else {
				Lego_StopUserAction();
				legoGlobs.flags3 |= modeFlag;
			}
			return true;
		case Interface_MenuItem_LegoManDig:
			modeFlag = GAME3_LEGOMANDIG;
			if (legoGlobs.flags3 & modeFlag) {
				Lego_StopUserAction();
			}
			else {
				Lego_StopUserAction();
				legoGlobs.flags3 |= modeFlag;
			}
			return true;
		case Interface_MenuItem_VehicleDig:
			modeFlag = GAME3_VEHICLEDIG;
			if (legoGlobs.flags3 & modeFlag) {
				Lego_StopUserAction();
			}
			else {
				Lego_StopUserAction();
				legoGlobs.flags3 |= modeFlag;
			}
			return true;

		case Interface_MenuItem_UpgradeVehicle:
			Interface_OpenMenu(Interface_Menu_UpgradeVehicle, nullptr);
			return true;
		case Interface_MenuItem_UpgradeEngine:
			AITask_DoUpgrade(liveObj, 1);
			liveObj->elapsedTime2 = 0.0f;
			break;
		case Interface_MenuItem_UpgardeDrill:
			AITask_DoUpgrade(liveObj, 0);
			liveObj->elapsedTime2 = 0.0f;
			break;
		case Interface_MenuItem_UpgardeScan:
			AITask_DoUpgrade(liveObj, 2);
			liveObj->elapsedTime2 = 0.0f;
			break;
		case Interface_MenuItem_UpgardeCarry:
			AITask_DoUpgrade(liveObj, 3);
			liveObj->elapsedTime2 = 0.0f;
			break;

		case Interface_MenuItem_PowerOn:
			LegoObject_SetPowerOn(liveObj, true);
			break;
		case Interface_MenuItem_PowerOff:
			LegoObject_SetPowerOn(liveObj, false);
			break;
		}

		Interface_BackToMain();
		return true;
	}
fail:
	return false;
}

// <LegoRR.exe @0041e750>
/// Clears the unit selection and returns to the main interface menu.

void __cdecl LegoRR::Interface_BackToMain(void)
{
	((void (__cdecl*)(Message_Type, LegoObject*, uint32, const Point2I*))Message_PostEvent)(Message_ClearSelection, nullptr, 0, nullptr);
	Interface_OpenMenu(Interface_Menu_Main, nullptr);
}

// <LegoRR.exe @0041e770>
/// Turns flashing on or off for a menu item icon.
void __cdecl LegoRR::Interface_SetIconFlash(Interface_MenuItemType menuIcon, bool32 flash)
{
	if (flash) {
		interfaceGlobs.menuItemFlags[menuIcon] |= INTERFACE_MENUITEM_FLAG_FLASH;
	}
	else {
		interfaceGlobs.menuItemFlags[menuIcon] &= ~INTERFACE_MENUITEM_FLAG_FLASH;
	}
}

// <LegoRR.exe @0041e7a0>
/// Turns flashing on or off for a vehicle or building build icon.
void __cdecl LegoRR::Interface_SetSubmenuIconFlash(LegoObject_Type objType, LegoObject_ID objID, bool32 flash)
{
	if (objType == LegoObject_Vehicle) {
		if (flash) interfaceGlobs.vehicleItemFlags[objID] |= INTERFACE_MENUITEM_FLAG_FLASH;
		else interfaceGlobs.vehicleItemFlags[objID] &= ~INTERFACE_MENUITEM_FLAG_FLASH;
	}
	else if (objType == LegoObject_Building) {
		if (flash) interfaceGlobs.buildingItemFlags[objID] |= INTERFACE_MENUITEM_FLAG_FLASH;
		else interfaceGlobs.buildingItemFlags[objID] &= ~INTERFACE_MENUITEM_FLAG_FLASH;
	}
}

// <LegoRR.exe @0041e7e0>
/// Returns the primary selected unit (thunk to Message_GetPrimarySelectedUnit).
LegoRR::LegoObject* __cdecl LegoRR::Interface_GetPrimarySelectedUnit(void)
{
	return Message_GetPrimarySelectedUnit();
}

// <LegoRR.exe @0041e7f0>
/// Sets the click count of a menu item icon, returning the previous count.
sint32 __cdecl LegoRR::Interface_SetIconClicked(Interface_MenuItemType menuIcon, sint32 clickedCount)
{
	const sint32 lastCount = (sint32)interfaceGlobs.menuItemClicks[menuIcon];
	interfaceGlobs.menuItemClicks[menuIcon] = clickedCount;
	return lastCount;
}

// <LegoRR.exe @0041e810>
/// Returns the click count of a menu item icon.
sint32 __cdecl LegoRR::Interface_GetIconClicked(Interface_MenuItemType menuIcon)
{
	return (sint32)interfaceGlobs.menuItemClicks[menuIcon];
}

// <LegoRR.exe @0041e820>
/// Sets the click count of a vehicle or building build icon, returning the previous count (0 for other types).
sint32 __cdecl LegoRR::Interface_SetSubmenuIconClicked(LegoObject_Type objType, LegoObject_ID objID, sint32 clickedCount)
{
	sint32 lastCount = 0;
	if (objType == LegoObject_Vehicle) {
		lastCount = (sint32)interfaceGlobs.vehicleItemClicks[objID];
		interfaceGlobs.vehicleItemClicks[objID] = clickedCount;
	}
	else if (objType == LegoObject_Building) {
		lastCount = (sint32)interfaceGlobs.buildingItemClicks[objID];
		interfaceGlobs.buildingItemClicks[objID] = clickedCount;
	}
	return lastCount;
}

// <LegoRR.exe @0041e860>
/// Returns the click count of a vehicle or building build icon (0 for other types).
sint32 __cdecl LegoRR::Interface_GetSubmenuIconClicked(LegoObject_Type objType, LegoObject_ID objID)
{
	if (objType == LegoObject_Vehicle) {
		return (sint32)interfaceGlobs.vehicleItemClicks[objID];
	}
	if (objType == LegoObject_Building) {
		return (sint32)interfaceGlobs.buildingItemClicks[objID];
	}
	return 0;
}

// <LegoRR.exe @0041e890>
/// Makes the advisor point at a (flashing) menu icon. Always returns true.
bool32 __cdecl LegoRR::Interface_SetAdvisorPointToFashingIcon(Interface_MenuItemType menuIcon, bool32 setFlag40)
{
	interfaceGlobs.flags |= INTERFACE_GLOB_FLAG_UNK_20;
	if (setFlag40) {
		interfaceGlobs.flags |= INTERFACE_GLOB_FLAG_UNK_40;
	}
	interfaceGlobs.advisorType_fcc = Interface_GetAdvisorType_FromIcon(menuIcon);
	interfaceGlobs.menuItemType_fd0 = menuIcon;
	return true;
}

// <LegoRR.exe @0041e8d0>
/// Returns the advisor pointing position to use for a menu icon.
LegoRR::Advisor_Type __cdecl LegoRR::Interface_GetAdvisorType_FromIcon(Interface_MenuItemType menuIcon)
{
	switch (menuIcon) {
	case Interface_MenuItem_Back:
		return Advisor_IconPoint_BackButton;

	/// NOTE: Vanilla lists these icons as "top buttons" (jump table checked).
	case Interface_MenuItem_TeleportMan:
	case Interface_MenuItem_BuildBuilding:
	case Interface_MenuItem_LayPath:
	case Interface_MenuItem_RemovePath:
	case Interface_MenuItem_ClearRubble:
	case Interface_MenuItem_Dig:
	case Interface_MenuItem_Reinforce:
	case Interface_MenuItem_PlaceFence:
	case Interface_MenuItem_VehiclePickUp:
	case Interface_MenuItem_UnLoadVehicle:
	case Interface_MenuItem_UnLoadMinifigure:
	case Interface_MenuItem_GetIn:
	case Interface_MenuItem_GoFeed:
	case Interface_MenuItem_PowerOn:
	case Interface_MenuItem_Repair:
	case Interface_MenuItem_DeleteVehicle:
	case Interface_MenuItem_DeleteElectricFence:
	case Interface_MenuItem_Attack:
	case Interface_MenuItem_GotoTopView:
	case Interface_MenuItem_GotoSecondPerson:
	case Interface_MenuItem_TrackObject:
	case Interface_MenuItem_GetDrill:
	case Interface_MenuItem_GetSpade:
	case Interface_MenuItem_TrainDriver:
	case Interface_MenuItem_TrainEngineer:
	case Interface_MenuItem_UpgradeEngine:
	case Interface_MenuItem_UpgardeDrill:
		return Advisor_IconPoint_TopButtons;

	default:
		return Advisor_IconPoint_Normal;
	}
}

// <LegoRR.exe @0041e990>
/// With the tutorial NOMAP flag set, returns the per-object interface bool; otherwise true.
bool32 __cdecl LegoRR::Interface_IsObjectAllowedInTutorial(LegoObject_Type objType, LegoObject_ID objID)
{
	if (NERPFunc__GetTutorialFlags(nullptr) & TUTORIAL_FLAG_NOMAP) {
		return interfaceGlobs.objectBools[objType][objID];
	}
	return true;
}

// <LegoRR.exe @0041e9d0>
/// Sets the menu slide start/end positions and slide speed.
void __cdecl LegoRR::Interface_SetScrollParameters(uint32 xEnd, uint32 yEnd, uint32 xStart, uint32 yStart, real32 timerFloat_750)
{
	interfaceGlobs.slideStartPosition.x = (real32)xStart;
	interfaceGlobs.slideStartPosition.y = (real32)yStart;
	interfaceGlobs.slideEndPosition.x = (real32)xEnd;
	interfaceGlobs.slideEndPosition.y = (real32)yEnd;
	interfaceGlobs.slideSpeed = timerFloat_750 * 0.04f;
}

// <LegoRR.exe @0041ea50>
/// Queues the next menu to open: if the current menu is already that menu and shown, only updates the selected
/// block; otherwise starts sliding the current menu off screen.
void __cdecl LegoRR::_Interface_OpenMenu_SetNext(Interface_MenuType menuType, OPTIONAL const Point2I* blockPos)
{
	if ((interfaceGlobs.flags & INTERFACE_GLOB_FLAG_UNK_80) && interfaceGlobs.currMenuType == menuType) {
		interfaceGlobs.currMenuType = menuType;
		if (blockPos == nullptr) {
			interfaceGlobs.nextMenuType = menuType;
			return;
		}
		interfaceGlobs.selBlockPos = *blockPos;
	}
	else {
		interfaceGlobs.flags &= ~INTERFACE_GLOB_FLAG_UNK_80;
		interfaceGlobs.flags |= INTERFACE_GLOB_FLAG_UNK_100;
		SFX_Random_PlaySoundNormal(SFX_InterfaceSlideOffScreen, false);
	}
	if (blockPos != nullptr) {
		interfaceGlobs.highlightBlockPos = *blockPos;
	}
	interfaceGlobs.nextMenuType = menuType;
}

// <LegoRR.exe @0041eac0>
/// Slides the menu: off screen to the right (glob flag 0x100) and then switches to the next menu (opening the
/// priority list or encyclopedia panels for those pseudo-menus), or on screen to the left until it is in place.
void __cdecl LegoRR::Interface_UpdateMenuSlide(real32 elapsedAbs)
{
	if (interfaceGlobs.flags & INTERFACE_GLOB_FLAG_UNK_80) return;

	if (interfaceGlobs.flags & INTERFACE_GLOB_FLAG_UNK_100) {
		interfaceGlobs.currMenuPosition.x = elapsedAbs * interfaceGlobs.slideSpeed + interfaceGlobs.currMenuPosition.x;

		// (Interface_Menu_Type_Count is used as the priority list "menu".)
		if (interfaceGlobs.currMenuType == Interface_Menu_Type_Count &&
			(panelGlobs.panelTable[Panel_PriorityList].flags & PANEL_FLAG_OPEN))
		{
			Panel_ToggleOpenClosed(Panel_PriorityList);
			Panel_Button_SetToggled(Panel_TopPanel, PanelButton_TopPanel_Priorities, false);
			interfaceGlobs.currMenuPosition.x = interfaceGlobs.slideStartPosition.x;
		}

		if (!(interfaceGlobs.currMenuPosition.x < interfaceGlobs.slideStartPosition.x)) {
			interfaceGlobs.currMenuPosition.x = interfaceGlobs.slideStartPosition.x;
			interfaceGlobs.flags &= ~INTERFACE_GLOB_FLAG_UNK_100;
			SFX_Random_PlaySoundNormal(SFX_InterfaceSlideOnScreen, false);

			if (interfaceGlobs.nextMenuType == Interface_Menu_Type_Count) {
				interfaceGlobs.flags &= ~INTERFACE_GLOB_FLAG_UNK_4;
				interfaceGlobs.flags |= INTERFACE_GLOB_FLAG_UNK_80;
				Panel_ToggleOpenClosed(Panel_PriorityList);
				Panel_PriorityList_ResetButtons();
				panelGlobs.flags |= PANEL_GLOB_FLAG_PRIORITIES_TOP;
			}
			else if (interfaceGlobs.nextMenuType == Interface_Menu_Encyclopedia) {
				interfaceGlobs.flags &= ~INTERFACE_GLOB_FLAG_UNK_4;
				interfaceGlobs.flags |= INTERFACE_GLOB_FLAG_UNK_80;
				Panel_ToggleOpenClosed(Panel_Encyclopedia);
				legoGlobs.flags3 |= GAME3_ENCYCLOPEDIA;
				Encyclopedia_ClearSelection();
			}
			else {
				interfaceGlobs.flags |= INTERFACE_GLOB_FLAG_UNK_4;
			}
			interfaceGlobs.currMenuType = interfaceGlobs.nextMenuType;
			interfaceGlobs.selBlockPos = interfaceGlobs.highlightBlockPos;
		}
	}
	else if (interfaceGlobs.flags & INTERFACE_GLOB_FLAG_UNK_4) {
		interfaceGlobs.currMenuPosition.x -= elapsedAbs * interfaceGlobs.slideSpeed;
		if (interfaceGlobs.currMenuPosition.x <= interfaceGlobs.slideEndPosition.x) {
			interfaceGlobs.currMenuPosition.x = interfaceGlobs.slideEndPosition.x;
			interfaceGlobs.flags |= INTERFACE_GLOB_FLAG_UNK_80;
		}
	}
}

// <LegoRR.exe @0041ec30>
/// Draws the number of queued teleports for an object type over its build icon.
void __cdecl LegoRR::Interface_DrawTeleportQueueNumber(LegoObject_Type objType, LegoObject_ID objID, const Point2F* screenPt)
{
	sint32 numQueued = 0;
	uint32 i;
	for (i = 0; i < legoGlobs.objTeleportQueue_COUNT; i++) {
		const LegoObject_Type* type = &legoGlobs.objTeleportQueueTypes_TABLE[i];
		if (type[0] == objType && ((const LegoObject_ID*)type)[LegoObject_Type_Count] == objID) {
			numQueued++;
		}
	}
	if (numQueued != 0) {
		Gods98::Font_PrintF(interfaceGlobs.font, (sint32)screenPt->x + 3, (sint32)screenPt->y + 3, "%i", numQueued);
	}
}

// <LegoRR.exe @0041eca0>
/// Draws the dependency requirements of the hovered build icon (once hovered long enough, glob flag 0x800)
/// to the left of the icon: a minus then plus signs between the required object icons (disabled image when
/// missing), with the required upgrade level name.
void __cdecl LegoRR::Interface_DrawDependencies(real32 xScreen, real32 yScreen)
{
	DependencyRequirement* requirements;
	uint32 count;
	Point2F pos;
	Gods98::Image* image;
	uint32 i;

	if (g_Interface_UINT_004a3b5c != (uint32)interfaceGlobs.objType_f80 || s_interfaceObjID != interfaceGlobs.objID_f84) {
		Interface_SetFloatTo25_004df1ec_AndUnsetFlags800_004df1f8();
		g_Interface_UINT_004a3b5c = (uint32)interfaceGlobs.objType_f80;
		s_interfaceObjID = interfaceGlobs.objID_f84;
	}

	if (interfaceGlobs.flags & INTERFACE_GLOB_FLAG_UNK_800) {
		Dependencies_Object_GetRequirements(interfaceGlobs.objType_f80, interfaceGlobs.objID_f84, 0, &requirements, &count);
		if (count > 0) {
			pos.x = xScreen - 15.0f;
			pos.y = yScreen;
			i = 0;
			while (i < count) {
				if (i == 0) {
					if (interfaceGlobs.dependenciesMinusImage != nullptr) {
						pos.x -= (real32)(sint32)interfaceGlobs.dependenciesMinusImage->width;
						Gods98::Image_DisplayScaled(interfaceGlobs.dependenciesMinusImage, nullptr, &pos, nullptr);
					}
					else {
						pos.x -= 20.0f;
					}
				}
				else {
					if (interfaceGlobs.dependenciesPlusImage != nullptr) {
						pos.x -= (real32)(sint32)interfaceGlobs.dependenciesPlusImage->width;
						Gods98::Image_DisplayScaled(interfaceGlobs.dependenciesPlusImage, nullptr, &pos, nullptr);
					}
					else {
						pos.x -= 20.0f;
					}
				}

				{
					bool32 hasObject = LegoObject_RunThroughListsSkipUpgradeParts((LegoObject_RunThroughListsCallback)Dependencies_Callback_MeetsRequirement, &requirements[i]);
					if (hasObject) image = Interface_GetObjectBuildImage(requirements[i].objType, requirements[i].objID, true);
					else image = Interface_GetObjectBuildImage(requirements[i].objType, requirements[i].objID, false);
				}
				if (image != nullptr) {
					pos.x -= (real32)(sint32)image->width;
					Gods98::Image_DisplayScaled(image, nullptr, &pos, nullptr);
					if (requirements[i].hasLevel && requirements[i].objLevel != 0) {
						Gods98::Font_PrintF(interfaceGlobs.font, (sint32)pos.x + 3, (sint32)pos.y + 3, "%s",
											legoGlobs.langUpgradeLevel_name[requirements[i].objLevel]);
					}
				}
				else {
					pos.x -= 40.0f;
				}
				i++;
			}
		}
	}
}

// <LegoRR.exe: no separate copy>
/// Resets float_1494 to 25 and clears glob flag 0x800.
void __cdecl LegoRR::Interface_SetFloatTo25_004df1ec_AndUnsetFlags800_004df1f8(void)
{
	interfaceGlobs.float_1494 = 25.0f;
	interfaceGlobs.flags &= ~INTERFACE_GLOB_FLAG_UNK_800;
}

// <LegoRR.exe @0041ee80>
/// Hit-tests the mouse against the dependency requirements drawn by Interface_DrawDependencies. A plus/minus
/// sign hit outputs objType LegoObject_Type_Count; an object icon hit outputs its type, ID and level.
bool32 __cdecl LegoRR::Interface_HitTestDependencies(uint32 mouseX, uint32 mouseY, real32 x, real32 y, OUT LegoObject_Type* objType, OUT LegoObject_ID* objID, OUT uint32* objLevel)
{
	DependencyRequirement* requirements;
	uint32 count, i, width, height;
	real32 mx;
	Point2F pos;
	Gods98::Image* image;

	if (!(interfaceGlobs.flags & INTERFACE_GLOB_FLAG_UNK_800)) return false;

	Dependencies_Object_GetRequirements(interfaceGlobs.objType_f80, interfaceGlobs.objID_f84, 0, &requirements, &count);
	if (count <= 0) return false;

	pos.x = x - 15.0f;
	pos.y = y;
	mx = (real32)mouseX;

	if (mx >= pos.x && pos.x - -15.0f >= (real64)mx && (real32)mouseY >= pos.y && (real32)mouseY <= pos.y - -40.0f) {
		*objType = LegoObject_Type_Count;
		return true;
	}

	for (i = 0; i < count; i++) {
		image = (i == 0 ? interfaceGlobs.dependenciesMinusImage : interfaceGlobs.dependenciesPlusImage);
		if (image != nullptr) {
			width  = image->width;
			height = image->height;
		}
		else {
			width  = 20;
			height = 40;
		}
		pos.x -= (real32)width;
		if (mx >= pos.x && mx <= pos.x + (real32)width && (real32)mouseY >= pos.y && (real32)mouseY <= (real32)height + pos.y) {
			*objType = LegoObject_Type_Count;
			return true;
		}

		image = Interface_GetObjectBuildImage(requirements[i].objType, requirements[i].objID, false);
		if (image != nullptr) {
			width  = image->width;
			height = image->height;
		}
		else {
			width  = 40;
			height = 40;
		}
		pos.x -= (real32)width;
		if (mx >= pos.x && pos.x + (real32)width >= (real64)mx && (real32)mouseY >= pos.y && (real32)mouseY <= (real32)height + pos.y) {
			*objType  = requirements[i].objType;
			*objID    = requirements[i].objID;
			*objLevel = requirements[i].objLevel;
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @0041f100>
/// Returns true if a teleporter able to send down this object type exists (or the object needs none).
bool32 __cdecl LegoRR::Interface_HasTeleporterForObject(LegoObject_Type objType, LegoObject_ID objID)
{
	SearchInterfaceFindObject search = { LegoObject_None };

	const StatsFlags2 sflags2 = Stats_GetStatsFlags2(objType, objID);
	if (sflags2 & STATS2_USESMALLTELEPORTER)        search.statsFlags1 = STATS1_SMALLTELEPORTER;
	else if (sflags2 & STATS2_USEBIGTELEPORTER)     search.statsFlags1 = STATS1_BIGTELEPORTER;
	else if (sflags2 & STATS2_USEWATERTELEPORTER)   search.statsFlags1 = STATS1_WATERTELEPORTER;
	else if (sflags2 & STATS2_USELEGOMANTELEPORTER) search.statsFlags1 = STATS1_MANTELEPORTER;
	else return true;

	return LegoObject_RunThroughListsSkipUpgradeParts(Interface_Callback_HasObject, &search);
}

// <LegoRR.exe: address not established>
/// Search callback: returns true if the (active) object matches the search's type/ID, abilities and stats flags.
namespace LegoRR {
} // namespace LegoRR

// <LegoRR.exe @0041f230>
/// Returns true if an active upgrade building exists.
bool32 __cdecl LegoRR::Interface_HasUpgradeStation(void)
{
	SearchInterfaceFindObject search = { LegoObject_None };
	search.statsFlags2 = STATS2_UPGRADEBUILDING;
	return LegoObject_RunThroughListsSkipUpgradeParts(Interface_Callback_HasObject, &search);
}

// <LegoRR.exe @0041f270>
/// Returns true if an (active) object with any of the given stats flags 2 exists.
bool32 __cdecl LegoRR::Interface_HasStatsFlags2(StatsFlags2 statsFlags2)
{
	SearchInterfaceFindObject search = { LegoObject_None };
	search.statsFlags2 = statsFlags2;
	return LegoObject_RunThroughListsSkipUpgradeParts(Interface_Callback_HasObject, &search);
}

// <LegoRR.exe @0041f2b0>
/// Returns true if an active tool store exists.
bool32 __cdecl LegoRR::Interface_HasToolStore(void)
{
	SearchInterfaceFindObject search = { LegoObject_None };
	search.statsFlags1 = STATS1_TOOLSTORE;
	return LegoObject_RunThroughListsSkipUpgradeParts(Interface_Callback_HasObject, &search);
}

// <LegoRR.exe @0041f2f0>
/// Returns true if an object of this type and ID exists (buildings must be active).
bool32 __cdecl LegoRR::Interface_HasObjectOfTypeID(LegoObject_Type objType, LegoObject_ID objID)
{
	SearchInterfaceFindObject search = { LegoObject_None };
	search.flags |= 0x1;
	search.objType = objType;
	search.objID = objID;
	return LegoObject_RunThroughListsSkipUpgradeParts(Interface_Callback_HasObject, &search);
}

// <LegoRR.exe @0041f340>
/// Returns true if an object with any of the given trained abilities exists.
bool32 __cdecl LegoRR::Interface_HasObjectWithAbilities(LegoObject_AbilityFlags abilityFlags)
{
	SearchInterfaceFindObject search = { LegoObject_None };
	search.flags |= 0x2;
	search.abilityFlags = abilityFlags;
	return LegoObject_RunThroughListsSkipUpgradeParts(Interface_Callback_HasObject, &search);
}

// <LegoRR.exe @0041f390>
/// Search callback: returns true if this object can dig the block.
bool32 __cdecl LegoRR::Interface_Callback_ReqestDigBlock(LegoObject* liveObj, const Point2I* blockPos)
{
	return (LiveObject_CanDrillBlock(liveObj, blockPos->x, blockPos->y, false, false) != 0);
}

// <LegoRR.exe: no separate copy>
/// Returns true if any object can dig the block.
bool32 __cdecl LegoRR::Interface_ReqestDigBlock(const Point2I* blockPos)
{
	return LegoObject_RunThroughListsSkipUpgradeParts((LegoObject_RunThroughListsCallback)Interface_Callback_ReqestDigBlock, (void*)blockPos);
}

// <LegoRR.exe @0041f3e0>
/// Search callback: returns true if this object can reinforce the block.
bool32 __cdecl LegoRR::Interface_Callback_RequestReinforceBlock(LegoObject* liveObj, const Point2I* blockPos)
{
	return (LiveObject_CanReinforceBlock(liveObj, blockPos->x, blockPos->y) != 0);
}

// <LegoRR.exe: no separate copy>
/// Returns true if any object can reinforce the block.
bool32 __cdecl LegoRR::Interface_RequestReinforceBlock(const Point2I* blockPos)
{
	return LegoObject_RunThroughListsSkipUpgradeParts((LegoObject_RunThroughListsCallback)Interface_Callback_RequestReinforceBlock, (void*)blockPos);
}

// <LegoRR.exe @0041f420>
/// Runs the callback over the selected units, returning true as soon as one returns true.
bool32 __cdecl LegoRR::Interface_DoSelectedUnits_Callback(LegoObject_RunThroughListsCallback callback, void* data)
{
	const uint32 count = Message_GetNumSelectedUnits();
	LegoObject** selectedUnits = Message_GetSelectedUnits();
	for (uint32 i = 0; i < count; i++) {
		if (callback(selectedUnits[i], data)) {
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @0041f470>
/// Unit callback: returns true if the unit is carrying something it is not putting away.
bool32 __cdecl LegoRR::Interface_ObjectCallback_IsCarryingButNotStoring(LegoObject* liveObj, void* unused)
{
	return ((liveObj->flags1 & LIVEOBJ1_CARRYING) && !(liveObj->flags1 & LIVEOBJ1_STORING));
}

// <LegoRR.exe @0041f490>
/// Unit callback: returns true if the unit's energy is below 100.
bool32 __cdecl LegoRR::Interface_ObjectCallback_IsEnergyBelowMax(LegoObject* liveObj, void* unused)
{
	return (liveObj->energy < 100.0f);
}

// <LegoRR.exe @0041f4b0>
/// Unit callback: returns true if the unit's health is below 100.
bool32 __cdecl LegoRR::Interface_ObjectCallback_IsHealthBelowMax(LegoObject* liveObj, void* unused)
{
	return (liveObj->health < 100.0f);
}

// <LegoRR.exe @0041f4d0>
/// Unit callback: returns true if the unit can pick something up (minifigure with free hands, vehicle with
/// free carry slots, or a vehicle carrier whose deposit point is on crossable terrain).

bool32 __cdecl LegoRR::Interface_ObjectCallback_CanPickUp(LegoObject* liveObj, void* unused)
{
	Point2I blockPos;
	Vector3F wPos;

	if (StatsObject_GetStatsFlags3(liveObj) & STATS3_CARRYVEHICLES) {
		if (!(liveObj->flags1 & LIVEOBJ1_CARRYING) && !(liveObj->flags4 & LIVEOBJ4_UNK_10000)) {
			Gods98::Container* depositNull = LegoObject_GetDepositNull(liveObj);
			if (depositNull != nullptr) {
				Gods98::Container_GetPosition(depositNull, nullptr, &wPos);
				if (Map3D_WorldToBlockPos_NoZ(LegoRR::noinline(Lego_GetMap)(), wPos.x, wPos.y, &blockPos.x, &blockPos.y) &&
					Lego_GetCrossTerrainType(nullptr, blockPos.x, blockPos.y, blockPos.x, blockPos.y, true) != 0)
				{
					return true;
				}
			}
		}
	}
	else if (liveObj->type == LegoObject_MiniFigure) {
		if (!(liveObj->flags1 & LIVEOBJ1_CARRYING) &&
			(liveObj->flags3 & LIVEOBJ3_CANCARRY) && (liveObj->flags3 & LIVEOBJ3_CANPICKUP))
		{
			return true;
		}
	}
	else if ((liveObj->flags3 & LIVEOBJ3_CANCARRY) && (liveObj->flags3 & LIVEOBJ3_CANPICKUP)) {
		uint32 maxCarry = liveObj->carryNullFrames;
		uint32 maxCap = StatsObject_GetMaxCarry(liveObj);
		
		if (maxCarry < maxCap) {
			maxCap = maxCarry;
		} else {
			maxCap = StatsObject_GetMaxCarry(liveObj);
		}
		
		if (liveObj->numCarriedObjects < maxCap) {
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @0041f5f0>
/// Unit callback: sets health to -1 and flags4 0x8 (used for deleting units). Always returns false.
bool32 __cdecl LegoRR::Interface_ObjectCallback_SetFlags4_8_HealthM1(LegoObject* liveObj, void* unused)
{
	liveObj->health = -1.0f;
	liveObj->flags4 |= LIVEOBJ4_UNK_8;
	return false;
}

// <LegoRR.exe @0041f610>
/// Unit callback: sends the unit to eat if its energy is below 100. Always returns false.
bool32 __cdecl LegoRR::Interface_ObjectCallback_GoEatIfEnergyBelowMax(LegoObject* liveObj, void* unused)
{
	if (liveObj->energy < 100.0f) {
		LegoObject_StartEating(liveObj);
	}
	return false;
}

// <LegoRR.exe @0041f640>
/// Unit callback: requests a repair of the unit if its health is below 100. Always returns false.
bool32 __cdecl LegoRR::Interface_ObjectCallback_RequestRepairIfHealthBelowMax(LegoObject* liveObj, void* unused)
{
	if (liveObj->health < 100.0f) {
		AITask_DoRepair_Target(liveObj, false);
	}
	return false;
}

// <LegoRR.exe @0041f670>
/// Unit callback: returns true if the unit does not have the tool.
bool32 __cdecl LegoRR::Interface_ObjectCallback_DoesNotHaveToolEquipped(LegoObject* liveObj, LegoObject_ToolType toolType)
{
	return !LegoObject_HasToolEquipped(liveObj, toolType);
}

// <LegoRR.exe @0041f690>
/// Unit callback: creates a get-tool task if the unit does not have the tool. Always returns false.
bool32 __cdecl LegoRR::Interface_ObjectCallback_GoGetToolIfNotEquipped(LegoObject* liveObj, LegoObject_ToolType toolType)
{
	if (!LegoObject_HasToolEquipped(liveObj, toolType)) {
		AITask_DoGetTool(toolType);
	}
	return false;
}

// <LegoRR.exe @0041f6c0>
/// Unit callback: drops what the unit carries (except barriers), or for vehicle carriers unloads the carried
/// vehicle. Always returns false.
bool32 __cdecl LegoRR::Interface_ObjectCallback_DropCarried(LegoObject* liveObj, void* unused)
{
	if (StatsObject_GetStatsFlags3(liveObj) & STATS3_CARRYVEHICLES) {
		if ((liveObj->flags1 & LIVEOBJ1_CARRYING) && liveObj->carriedObjects[0] != nullptr) {
			LegoObject_TryUnloadCarriedOnInvalidTerrain(liveObj->carriedObjects[0]);
		}
	}
	else if (!(liveObj->flags1 & LIVEOBJ1_CARRYING) || liveObj->carriedObjects[0]->type != LegoObject_Barrier) {
		LegoObject_DropCarriedObject(liveObj, false);
	}
	return false;
}

// <LegoRR.exe @0041f720>
/// Returns true if the primary selected unit has any of the given abilities.
bool32 __cdecl LegoRR::Interface_CheckPrimaryUnitHasAbility(LegoObject_AbilityFlags abilityFlag)
{
	return ((Message_GetPrimarySelectedUnit()->abilityFlags & abilityFlag) != 0);
}

// <LegoRR.exe @0041f740>
/// Returns true if the block is not next to solid buildings (corner blocks may touch at most one).
bool32 __cdecl LegoRR::Interface_Block_IsClearOfBuildings(const Point2I* blockPos)
{
	const Point2I DIRECTIONS[4] = {
		{  1,  0 },
		{  0,  1 },
		{ -1,  0 },
		{  0, -1 },
	};

	if (Level_Block_IsCorner(blockPos->x, blockPos->y)) {
		uint32 count = 0;
		for (uint32 i = 0; i < 4; i++) {
			if (Level_Block_IsSolidBuilding(blockPos->x + DIRECTIONS[i].x, blockPos->y + DIRECTIONS[i].y, true)) {
				count++;
			}
		}
		if (count >= 2) {
			return false;
		}
	}
	else {
		for (uint32 i = 0; i < 4; i++) {
			if (Level_Block_IsSolidBuilding(blockPos->x + DIRECTIONS[i].x, blockPos->y + DIRECTIONS[i].y, true)) {
				return false;
			}
		}
	}
	return true;
}

// <LegoRR.exe @0041f820>
/// Unit callback: returns true if the unit has the tool.
bool32 __cdecl LegoRR::Interface_ObjectCallback_HasToolEquipped_2(LegoObject* liveObj, LegoObject_ToolType toolType)
{
	return (LegoObject_HasToolEquipped(liveObj, toolType) != 0);
}

// <LegoRR.exe @0041f840>
/// Unit callback: places a bird scarer if the unit carries one. Always returns false.
bool32 __cdecl LegoRR::Interface_ObjectCallback_PlaceBirdScarerIfEquipped(LegoObject* liveObj, void* unused)
{
	if (LegoObject_HasToolEquipped(liveObj, LegoObject_ToolType_BirdScarer)) {
		LegoObject_PlaceBirdScarer_AndTickDown(liveObj);
	}
	return false;
}

#pragma endregion
